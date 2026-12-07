#!/usr/bin/env python3
"""Closure of never-run code once some referrer edges are proven dead.

  tools/never_run_kill.py SPEC.json NEVER.tsv      (NEVER.tsv: tools/verify/coverage.py target --spare --list FILE)

SPEC: {"group": [{"kill_words": [["LABEL", off_lo, off_hi], ...],   # words at LABEL+off, lo <= off < hi
                  "kill_sites": ["0x08xxxxxx", ...],              # bl/b/spawn edges at these site PCs
                  "kill_nodes": ["NAME", ...]}]}                  # functions/data labels proven dead outright
A node (a function no route ran, or a data label) is dead when it is killed outright or every referrer edge is
killed or comes from a dead node, an unused function (coverage_exclude.py) or an excluded one; a function also
needs no source mention outside plain .word lines and dead/gone functions' lines (as never_run_roots --unreachable).
Method and uses: docs/reviews/never-run-roots.md, "Proofs (2026-12-05)". Prints, per group, the never-run target functions (not yet excluded) that become dead, and their dead referrers.

  tools/never_run_kill.py --reach SPEC.json NEVER.tsv
With --reach, a node is also dead when run functions reach it forward through the referrer edges but no longer once
the killed edges and killed nodes are removed (unused and excluded nodes are never passed through): this settles referrer cycles (a library function and the switch
table inside it, mutually recursive helpers), which the all-referrers-dead rule leaves alive. Those are marked
"(no live path)". The source-mention rule still applies.
"""
import json
import os
import re
import sys
from collections import defaultdict

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
sys.path.insert(0, os.path.join(ROOT, "tools", "verify"))
sys.path.insert(0, os.path.join(ROOT, "tools", "lifter"))
import coverage  # noqa: E402
import coverage_exclude as ce  # noqa: E402
import never_run_roots as nrr  # noqa: E402

REACH = "--reach" in sys.argv
args = [a for a in sys.argv[1:] if a != "--reach"]
spec = json.load(open(args[0]))
never = [int(l.split("\t")[0], 16) for l in open(args[1]) if l.strip()]
r, unused, _bt, words, falls, mentions, _wo, line_func = ce.analyse()
code_refs, lit_users = ce.decode_code_refs(r)
pred, dlabels, dnames = nrr.build_graph(r, code_refs, lit_users, words, falls)
ran = nrr.load_ran(os.path.join(ROOT, "build", "intervene", "exec-maps-spare"))
ran_funcs = {a for a in r.starts if a in ran}
excl = set(coverage.load_exclusions())
gone = set(unused) | excl


def name(n):
    return r.meta[n][3] if n in r.meta else dnames.get(n, f"0x{n:08X}")


def addr_of(nm):
    if nm in r.by_name:
        return r.by_name[nm]
    if nm in r.info.label_names:
        return r.info.label_names[nm]
    return int(nm, 16)


# the address a source line assembles to: a mention on the line of a killed site (a `bl` proven never taken) does not count
line_addr = {(os.path.relpath(path, ROOT), r.info.lines[addr][1]): addr for addr, path in r.info.line_paths.items()}


def clean(a, D, ks=frozenset()):
    if a not in r.meta:
        return True
    nm = r.meta[a][3]
    for p, no, text in mentions.get(nm, ()):
        if re.match(r"^\s*\.word\s+" + re.escape(nm) + r"(\+1)?\s*(//.*)?$", text):
            continue
        if line_addr.get((p, no)) in ks:
            continue
        if p.endswith("asm00_1.s") and any(lo <= no <= hi for lo, hi in nrr.OBJ_TABLE_LINES):
            continue
        src = line_func.get((p, no))
        if src is None or (src not in gone and src not in D and src != a):
            return False
    return True


neverset = set(never)
total = set()
for gname, groups in spec.items():
    kw, ks, D = [], set(), set()
    for g in groups:
        for lab, lo, hi in g.get("kill_words", []):
            base = addr_of(lab)
            kw.append((base + lo, base + hi))
        ks |= {int(x, 16) for x in g.get("kill_sites", [])}
        D |= {addr_of(x) for x in g.get("kill_nodes", [])}

    def killed(s, k, at):
        if at is None:
            return False
        if k in ("word", "lit") and any(lo <= at < hi for lo, hi in kw):
            return True
        return at in ks

    cand = [n for n in pred if n not in ran_funcs and (n in dlabels or (n in r.meta and n not in gone))]
    changed = True
    via = {}
    while changed:
        changed = False
        for n in cand:
            if n in D:
                continue
            ps = pred.get(n, ())
            if not ps:
                continue
            v = set()
            ok = True
            for s, k, at in ps:
                if killed(s, k, at):
                    v.add(f"{name(s)}@{at:#x}" if at else name(s))
                elif s in D or s in gone:
                    v.add(name(s))
                else:
                    ok = False
                    break
            if ok and (n in dlabels or clean(n, D, ks)):
                D.add(n)
                via[n] = sorted(v)
                changed = True
    if REACH:
        def reach(use_kills):
            succ = defaultdict(list)
            for dst, lst in pred.items():
                for s2, k, at in lst:
                    if not (use_kills and killed(s2, k, at)):
                        succ[s2].append(dst)
            seen = set(ran_funcs)
            stack = list(ran_funcs)
            while stack:
                x = stack.pop()
                for y in succ.get(x, ()):
                    if y not in seen and y not in gone and not (use_kills and y in D):
                        seen.add(y)
                        stack.append(y)
            return seen
        base, seen = reach(False), reach(True)
        changed = True
        while changed:
            changed = False
            for n in cand:
                # only what the kills cut off: a node no run function reaches even without them has no static root
                # (tools/never_run_roots.py) and needs its own proof
                if n in base and n not in seen and n not in D and (n in dlabels or clean(n, D, ks)):
                    D.add(n)
                    via[n] = ["(no live path)"]
                    changed = True
    new = sorted(a for a in D if a in neverset and a not in excl)
    total |= set(new)
    print(f"== {gname}: {len(new)}")
    for a in new:
        print(f"0x{a:08X}\t{name(a)}\t{','.join(via.get(a, ['(seed)']))[:300]}")
print(f"total {len(total)}", file=sys.stderr)
