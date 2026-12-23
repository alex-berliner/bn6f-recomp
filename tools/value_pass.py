#!/usr/bin/env python3
"""The value types of tools/value_types.py over the whole game tree, with tests (no model). Runs after tools/param_pass.py.

  tools/value_pass.py apply [-j N]     open the address macros, type the values, declare the data labels, turn the accesses into
                                       fields (struct_pass), close the macros; the parts before the run are kept in STATE/pre.pkl
  tools/value_pass.py test [-j N]      param_pass.py's test of every changed part (results are kept per text)
  tools/value_pass.py objects          the parts whose GBA object code differs from --ref

  tools/value_pass.py hold             add the parts that fail only now (STATE/bad.txt) to the skip file

STATE is build/value-pass. tools/value_pass_skip.tsv lists the parts that keep their LDn/STn and G(u8, x), with the reason:
their values are typed like all others. --before DIR is the worktree with the C before the run: it says what failed before. The libclang bindings come from PYTHONPATH and LIBCLANG (tools/value_types.py says how to get them).
"""
from __future__ import annotations

import argparse
import multiprocessing as mp
import os
import pickle
import re
import subprocess
import sys
import time
from collections import Counter, defaultdict
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path[:0] = [str(ROOT / d) for d in ("tools", "tools/abi", "tools/verify", "tools/convert")]
import data_types  # noqa: E402
import param_pass as pp  # noqa: E402
import struct_pass as sp  # noqa: E402
import value_types  # noqa: E402

SKIP = ROOT / "tools" / "value_pass_skip.tsv"
pp.STATE = ROOT / "build" / "value-pass"


LOAD = {"u8": "LD8", "s8": "LDS8", "u16": "LD16", "s16": "LDS16", "u32": "LD32"}
CAST = re.compile(r"(?<![\w.])G\(\s*(u8|s8|u16|s16|u32)\s*,\s*")


def as_loads(text: str) -> str:
    """`G(u8, row + i)` -> `&LD8(row + i)`, marked, in the typed functions: struct_pass then finds the field or element there."""
    import lint
    b = sp.blank(text)
    edits: list[tuple[int, int, str]] = []                       # casts nest: only insertions and the cast's own text
    spans = [fn.body for fn in lint.scan_file("part.c", text) if fn.body and fn.kind == "typed" and not fn.name.startswith("call_")]
    for m in CAST.finditer(b):
        z = sp.match_paren(b, b.index("(", m.start()))
        if z > 0 and not any(value_types.hardware(b[x:y]) for x, y in sp.sum_terms(b, m.end(), z) or []) and any(lo <= m.start() <= hi for lo, hi in spans):
            sub = re.match(r"\s*(?:\[|->)", b[z + 1:])                       # `G(u8, x)[i]`
            whole = "*" if sp.IDENT.fullmatch(b[m.end():z].strip()) else ""           # all of the object, not its first field
            edits.append((m.start(), m.end(), ("(" if sub else "") + f"&/*G {m[1]}{whole}*/{LOAD[m[1]]}("))
            if sub:
                edits.append((z + 1, z + 1, ")"))
    for lo, hi, new in sorted(edits, reverse=True):
        text = text[:lo] + new + text[hi:]
    return text


MARK = r"&/\*G (\w+)\*/"


def as_casts(text: str) -> str:
    """The marked addresses as C: `&x[0]` is `x`, `*&x` is `x`; what struct_pass left becomes the cast again."""
    text = re.sub(r"&/\*G (\w+)\*\*/(?=LD)", r"&/*G \1*/", text)
    text = re.sub(rf"\({MARK}(LDS?\d+)\(", r"(G(\1, ", text)
    text = re.sub(rf"{MARK}LDS?\d+\(", r"G(\1, ", text)
    for m in reversed(list(re.finditer(r"(?<![\w)\]])\(G\(\w+, ", text))):              # `(G(u8, x))[i]` had no parentheses of its own
        z = sp.match_paren(text, m.start() + 2)
        if text[z + 1:z + 2] == ")" and re.match(r"\s*(?:\[|->)", text[z + 2:]):
            text = text[:m.start()] + text[m.start() + 1:z + 1] + text[z + 2:]

    text = re.sub(r"\*&/\*G (\w+)\*\*/", r"*&/*G \1*/", text)                     # `*G(u8, p)` does read the first field
    text = re.sub(r"&/\*G (\w+)\*\*/(?:\(\w+\)(?:\(uintptr_t\))?)?(\w+)->\w+(?:\[0\])?(?![\w\[.(]|->)", r"(\1 *)\2", text)
    text = re.sub(r"&/\*G (\w+)\*\*/", r"&/*G \1*/", text)

    def cast(m: re.Match) -> str:                    # `&(u32)obj->Z`: the field has another type than the address had
        return "&" if m[2] == "u32" and m[1] in ("u8", "u16") and not m[3] else f"({m[1]} *)&"
    text = re.sub(rf"{MARK}\((\w+)\)(\(uintptr_t\))?", cast, text)
    text = re.sub(rf"(?<!\w)\*{MARK}(?=\w)", "", text)
    text = re.sub(rf"\({MARK}(\w+)\[0\]\)(?=\s*\[)", r"\2", text)
    text = re.sub(rf"{MARK}(\w+)\[0\](?!\s*(?:\w|\[|\.|->))", r"\2", text)
    return re.sub(MARK, "&", text)


def skips() -> set[str]:
    return {l.split("\t")[0] for l in SKIP.read_text().splitlines() if l and l[0] != "#"} if SKIP.exists() else set()


def hold() -> None:
    """The parts of bad.txt, with what the test says, into the skip file."""
    done = pickle.loads((pp.STATE / "tested.pkl").read_bytes())
    rows = SKIP.read_text().splitlines() if SKIP.exists() else ["# parts whose accesses tools/value_pass.py leaves as they are: part, why"]
    have = skips()
    for n in (pp.STATE / "bad.txt").read_text().split():
        r = done[n][3]
        why = next((w for k, w in REASONS if re.search(k, r)), re.sub(r"\s+", " ", r)[-160:])
        if n in have:
            raise SystemExit(f"{n} is on the list and still fails: {why}")
        rows.append(f"{n}\t{why}")
    SKIP.write_text("\n".join(rows) + "\n")
    print(Counter(l.split("\t")[1] for l in rows if l[0] != "#").most_common())


REASONS = [("compile error", "does not compile"), ("byte offset divided", "a byte offset is divided into an index"),
           (r"captured calls:[^\n]*\bFAIL", "a captured or synthetic call"), (r"filled-in calls[^\n]*\bFAIL", "a filled-in call"),
           (r"random inputs:[^\n]*\bFAIL", "random inputs only")]


def number_tables() -> int:
    """`G(u8, A_x)` handed on or indexed: X is an array of bytes, not one byte. Declared here when every other access of the
    label in the tree has that width and the bare name is free; tools/data_types.py declares the others."""
    casts: dict[str, set[str]] = defaultdict(set)
    widths: dict[str, set[int]] = defaultdict(set)
    text = "\n".join(sp.blank(t) for t in pp.texts().values())
    for m in re.finditer(r"&/\*G (\w+)\*?\*/LDS?\d+\(\s*A_(\w+)", "\n".join(pp.texts().values())):
        casts[m[2]].add(m[1])
    for m in re.finditer(r"\b(?:LDS?|ST)(8|16|32)\(\s*A_(\w+)", text):
        widths[m[2]].add(int(m[1]))
    words = set(re.findall(r"[A-Za-z_]\w*", text))
    header = ROOT / "cport/include/bn6f_data.h"
    have = set(re.findall(r"^#define (\w+)", header.read_text(), re.M)) | set(sp.model().globals)
    at, lines = data_types.label_addresses(), []
    for x, ts in casts.items():
        t = next(iter(ts))
        if len(ts) == 1 and x not in have and x not in words and widths[x] <= {sp.SCALAR[t][0]} and (a := at.get("A_" + x) or at.get(x)) \
                and a >> 24 in (2, 3, 8, 9):                          # no hardware register: those are volatile
            lines.append(f"#define {x} (({t} *)(uintptr_t)A_{x})   /* 0x{a:08X} array, unsized */")
    header.write_text(header.read_text().rstrip("\n") + "\n" + "\n".join(sorted(lines)) + "\n")
    header.write_text(data_types.render([], header))
    sp._MODEL = None                                             # it holds the labels of the header as it was
    return len(lines)


def fields(text: str) -> tuple[str, Counter, list[str]]:
    try:
        new, rep = sp.rewrite_part(text)
        new = as_casts(new)
        return new, Counter(dict(rep.converted)), [sp.category(x[1]) for x in rep.left]
    except Exception as e:  # noqa: BLE001  (the part keeps its text)
        return as_casts(text), Counter(), [f"the pass crashed: {type(e).__name__}"]


def tool(*args: str) -> None:
    print(time.strftime("%H:%M:%S"), *args[:4], flush=True)
    r = subprocess.run([sys.executable, *args], cwd=ROOT, capture_output=True, text=True)
    print("\n".join(l[:300] for l in r.stdout.splitlines()[-4:]), flush=True)
    if r.returncode:
        raise SystemExit(f"STOP: {args[0]} failed\n{r.stdout[-1500:]}\n{r.stderr[-2500:]}")


def apply(jobs: int) -> None:
    pp.STATE.mkdir(parents=True, exist_ok=True)
    pre = pp.texts()
    own = {p.owner: f for f, p in sp.game_parts(sp.GAME)}
    (pp.STATE / "pre.pkl").write_bytes(pickle.dumps(pre))
    tool("tools/address_macros.py", "open")
    tool("tools/value_types.py", "apply", "-j", str(jobs))
    now, skip = pp.texts(), skips()
    pp.write({o: new.rstrip() for o, t in now.items() if o not in skip and (new := as_loads(t)) != t}, own)
    print("tables of numbers declared:", number_tables(), flush=True)
    tool("tools/data_types.py", "header", "--write")
    sp.use_infer(sp.GAME)
    now = {n: t for n, t in pp.texts().items() if n not in skip}
    done, left = Counter(), Counter()
    with ProcessPoolExecutor(jobs, mp_context=mp.get_context("fork")) as ex:
        res = dict(zip(now, ex.map(fields, now.values(), chunksize=40)))
    for _, k, why in res.values():
        done += k
        left.update(why)
    pp.write({o: r[0].rstrip() for o, r in res.items() if r[0] != now[o]}, own)
    print("fields", dict(done), "left", left.most_common(8), flush=True)
    tool("tools/address_macros.py", "close")
    import north_star as ns
    names = [n for n in pp.texts() if n in ns.typed_parts() and ns.idiomatic_without_casts(n)]
    print("parts for the cast pass:", len(names), flush=True)
    for i in range(0, len(names), 400):                                       # the casts that nothing needs any more (same object code)
        tool("tools/cast_pass.py", "apply", *names[i:i + 400])
    post = pp.texts()
    changed = sorted(n for n in post if post[n] != pre.get(n))
    (pp.STATE / "changed.txt").write_text("\n".join(changed))
    print("changed", len(changed))


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("cmd", choices=("apply", "test", "hold", "objects"))
    ap.add_argument("-j", type=int, default=max(1, (os.cpu_count() or 8) // 2))
    ap.add_argument("--before", type=Path)
    ap.add_argument("--ref", default="HEAD", help="objects: the commit to compare with")
    a = ap.parse_args()
    if a.cmd == "apply":
        apply(a.j)
    elif a.cmd == "test":
        sys.exit(1 if pp.test(a.j, a.before and a.before.resolve()) else 0)
    elif a.cmd == "hold":
        hold()
    else:
        pp.objects(a.j, a.ref)


if __name__ == "__main__":
    main()
