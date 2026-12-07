#!/usr/bin/env python3
"""Where the never-run coverage-target functions hang off the code that does run.

  tools/never_run_roots.py [--maps DIR] [--never FILE] [--out TSV] [--top N] [--why NAME_OR_ADDR]
                           [--table LABEL] [--groups] [--unreachable]

For every never-run target function (tools/verify/coverage.py target --list FILE, default: computed from the
maps the same way), walk the reference graph of bn6f backwards until a live node is met:

  - a function whose start PC is in some route's execution map (build/intervene/exec-maps-spare/*.json,
    {pc: segment}) is live;
  - a data label is live when a live function holds a word pointing into it (literal pool) or a live
    data label does (fixpoint over data -> data words).

Graph edges (the referrer graph of tools/verify/coverage_exclude.py, extended to data):
  bl/b/b<cond> from a function's code; a 4-aligned ROM word pointing at or into a function or a data label
  (its source is the function that loads it, if it lies in a literal pool, else the data label it lies in,
  with the byte offset); a word at any byte offset pointing exactly at a function start (cutscene
  bytecode); the previous function falling into the next one.

The root edge of a never-run function is the first edge (in breadth-first order backwards) whose source
is live: (live function, call/branch site PC, whether that PC ever ran) or (live data label, byte offset of
the word). Functions with no such edge have no static root (reached only from never-run code with no
live ancestor, or by computed jumps).

Output: per function a TSV row (address, file, name, root kind, root name, root offset/site, distance,
every root edge) to --out (default build/never_run_roots.tsv) and a summary: the root nodes ranked by how
many never-run functions they root (a root table that only data references is lifted to the table run code
references: the anchor). --why X prints X's root edges; --table LABEL prints the per-index breakdown of one
anchor; --groups prints every anchor with the index meanings (chip family/subfamily names, navi and virus AI)
and how many functions the battle and chip sweep profiles reached; --unreachable prints the no-root functions
whose every referrer is unused, excluded or itself unreachable (symbols/coverage-exclude.tsv class unreachable).
Method and findings: docs/reviews/never-run-roots.md.
"""
import argparse
import bisect
import glob
import json
import os
import sys
from collections import Counter, defaultdict, deque

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
sys.path.insert(0, os.path.join(ROOT, "tools", "verify"))
sys.path.insert(0, os.path.join(ROOT, "tools", "lifter"))
import coverage  # noqa: E402
import coverage_exclude as ce  # noqa: E402


# compressed graphics, text and sound blobs: their words that happen to look like code pointers are noise
NOISY_FILES = ("libs.s",)
NOISY_FROM = 0x08150000      # libs.s past its last function (0x0814FE76: m4a/RFU code): only asset blobs
DATA_NAME = __import__("re").compile(r"^(off|dword|byte|word|unk|jt|JumpTable|Jumptable|T\dBattleObjectJumptable|pt|ptr|tbl|table)_?", __import__("re").I)


# ── feature groups: what the anchor table's index means ─────────────────────────────────────────────
NAVI_AI = {1: "HeatMan", 2: "ElecMan", 3: "SlashMan", 4: "EraseMan", 5: "ChargeMan", 6: "SpoutMan",
           7: "TomahawkMan", 8: "TenguMan", 9: "GroundMan", 0xA: "DustMan", 0xB: "ProtoMan", 0xC: "BlastMan",
           0xD: "DiveMan", 0xE: "CircusMan", 0xF: "JudgeMan", 0x10: "ElementMan", 0x12: "Colonel", 0x13: "Bass",
           0x14: "Cybeast Gregar", 0x15: "Cybeast Falzar"}


# per-AI-index tables that hang off a per-actor-type table (off_800F388, off_800F3F8: virus, navi, player):
# the AI index is the useful meaning, so the walk up stops at them
STOP_ANCHORS = {"off_80F2668", "off_80F27F8", "off_81092D0", "off_81094D0", "off_80EAB94"}


def chip_table():
    """[(id, name, attack_family, attack_subfamily)] from bn6f/data/ChipDataArr.s and the chip-name text archives."""
    import re
    names = []
    for f in ("TextScriptChipNames0.s", "TextScriptChipNames1.s"):
        t = open(os.path.join(ROOT, "bn6f", "data", "textscript", f)).read()
        for b in re.split(r"def_text_script", t)[1:]:
            names.append("".join(re.findall(r'\.string "([^"]*)"', b)).replace("@", "").strip() or "-")
    txt = open(os.path.join(ROOT, "bn6f", "data", "ChipDataArr.s")).read()
    out = []
    for i, b in enumerate(re.findall(r"chip_data_struct \[(.*?)\]", txt, re.S)):
        d = dict(re.findall(r"(\w+): (\S+?),", b))
        out.append((i, names[i] if i < len(names) else "?", int(d["attack_family"], 16), int(d["attack_subfamily"], 16)))
    return out


def index_meaning(anchor: str, off: int, chips) -> str:
    i = off // 4
    if anchor == "off_802CCB4":
        return "subfamily %#x: %s" % (i, "/".join(n for _c, n, f, sf in chips if f == 0x15 and sf == i)[:60])
    if anchor == "off_802CD5C":
        return "subfamily %#x: %s" % (i, "/".join(n for _c, n, f, sf in chips if f == 0x1B and sf == i)[:60])
    if anchor == "AIAttackJumptable":      # its first word is action 0x10 (RunAIAttack: CurAction - 0x10)
        i += 0x10
        return "family %#x: %s" % (i, "/".join(n for _c, n, f, _s in chips if f == i)[:60] or "no chip: enemy action")
    if anchor in ("off_80F23AC", "off_80F2668", "off_80F27F8"):
        return "navi AI %#x %s" % (i, NAVI_AI.get(i, "(unnamed)"))
    if anchor in ("off_8109050", "off_81092D0", "off_81094D0"):
        sys.path.insert(0, os.path.join(ROOT, "tools", "verify"))
        from battle_index import FAMILY
        return "virus AI %#x %s" % (i, FAMILY.get(i, "?"))
    if anchor == "PlayerObjectAIAttackJumptables":
        return "NaviStats.NaviIndex %#x" % i
    if anchor == "JumpTable811F7A0":
        return "pause submenu %#x" % i
    return "+%#x" % off


def load_ran(maps_dir: str) -> set[int]:
    maps = coverage.load_maps(maps_dir)
    return set().union(*maps.values()) if maps else set()


def build_graph(r: ce.Rom, code_refs, lit_users, words, falls):
    """pred[dst] = [(src, kind, at)] with nodes = function starts or data label addresses.
    kind: bl/b/bcc (at = site pc), word (at = word address), fall (at = None)."""
    info = r.info
    func_starts = set(r.starts)
    file_of = ce.target_files_of(r)

    # labels inside a function's range that name data (jump tables the assembler did not mark with $d)
    inner = sorted(a for a in info.labels if a not in func_starts and r.func_at(a) is not None)
    inner_data = {a for a in inner if DATA_NAME.match(info.labels[a])}

    def is_data(addr):
        k = bisect.bisect_right(r.map_addrs, addr) - 1
        if k >= 0 and info.mapping[k][1] == "d":
            return True
        f = r.func_at(addr)
        i = bisect.bisect_right(inner, addr) - 1
        return f is not None and i >= 0 and inner[i] > f and inner[i] in inner_data

    # data labels: labels outside every function, or inside one in an assembler data ($d) region
    # (jump tables placed inside a function's range), in ROM
    dlabels = sorted(a for a in info.labels if a not in func_starts
                     and 0x08000000 <= a < 0x08000000 + len(r.rom)
                     and (r.func_at(a) is None or is_data(a)))
    dnames = {a: info.labels[a] for a in dlabels}
    noisy = {a for a in dlabels if file_of(a) in NOISY_FILES and a >= NOISY_FROM}

    def node_of(addr):
        f = r.func_at(addr & ~1)
        if f is not None and not is_data(addr & ~1):
            return f
        i = bisect.bisect_right(dlabels, addr) - 1
        if i >= 0 and (f is None or dlabels[i] >= f):
            return dlabels[i]
        return f

    pred = defaultdict(list)
    for src, kind, tgt, at in code_refs:
        if is_data(at):
            continue                     # a table word decoded as an instruction
        f = r.func_at(tgt & ~1)
        if f is not None and f != src:
            pred[f].append((src, kind, at))
    # aligned words pointing anywhere into ROM: data -> X and literal -> X
    import numpy as np
    rom = r.rom
    lo, hi = 0x08000000, 0x08000000 + len(rom)
    ws = np.frombuffer(rom, dtype="<u4", count=len(rom) // 4)
    seen = set()
    for idx in np.nonzero((ws >= lo) & (ws < hi))[0]:
        waddr = lo + 4 * int(idx)
        p = int(ws[idx])
        dst = node_of(p)
        if dst is None:
            continue
        srcs = lit_users.get(waddr)
        if srcs:
            for s in srcs:
                if s != dst:
                    pred[dst].append((s, "lit", waddr))
            continue
        s = node_of(waddr)
        if s is None or s == dst or s in noisy:
            continue
        pred[dst].append((s, "word", waddr))
        seen.add((dst, waddr))
    # unaligned exact function-start words (script bytecode)
    for f, lst in words.items():
        for waddr, exact in lst:
            if exact and waddr % 4:
                s = node_of(waddr)
                if s is not None and s != f and s not in noisy:
                    pred[f].append((s, "word", waddr))
    for a, (ft, prev) in falls.items():
        if ft and prev is not None:
            pred[a].append((prev, "fall", None))
    spawn_edges(r, code_refs, pred, is_data)
    return pred, set(dlabels), dnames


# Battle objects run through RunBattleObjectLogic's two-level table: type (1, 3, 4) -> T<type>BattleObjectJumptable
# -> index. The live table says nothing about what creates an object; its spawner does: a bl to one of these
# with r0 = the object index (mov r0, #imm before the call).
SPAWNERS = {
    "object_spawnType1": 1, "sub_800333C": 1,
    "object_spawnType3": 3, "sub_8003374": 3, "spawnBattleObjectType3": 3,
    "object_spawnType4": 4, "spawnBattleObject4": 4, "spawnBattleObjectTypeFour": 4,
}
OBJ_TABLES = {1: "T1BattleObjectJumptable", 3: "T3BattleObjectJumptable", 4: "T4BattleObjectJumptable"}
SPAWN_INFO = {}       # (type, index) -> [(spawner function, site)]; filled by spawn_edges


def writes_r0(h: int):
    """None if the THUMB halfword does not write r0, else ('imm', v) for mov r0,#v or ('other', None)."""
    if h & 0xFF00 == 0x2000:
        return ("imm", h & 0xFF)
    if h < 0x2000 and h & 7 == 0:                                   # shifts, add/sub reg/imm3
        return ("other", None)
    if 0x3000 <= h < 0x4000 and (h >> 8) & 7 == 0 and h & 0xF800 != 0x2800:
        return ("other", None)                                       # add/sub r0, #imm8
    if 0x4000 <= h < 0x4400 and h & 7 == 0 and (h >> 6) & 0xF not in (8, 0xA, 0xB):
        return ("other", None)                                       # ALU (not tst/cmp/cmn)
    if 0x4400 <= h < 0x4700 and (h >> 8) & 3 in (0, 2) and h & 7 == 0 and not h & 0x80:
        return ("other", None)                                       # add/mov r0, hi
    if h & 0xF800 == 0x4800 and (h >> 8) & 7 == 0:
        return ("other", None)                                       # ldr r0, [pc]
    if 0x5000 <= h < 0x6000 and h & 7 == 0 and ((h >> 9) & 7) in (3, 4, 5, 6, 7):
        return ("other", None)                                       # ldrsb/ldr/ldrh/ldrb/ldrsh reg
    if 0x6000 <= h < 0x9000 and h & 0x800 and h & 7 == 0:
        return ("other", None)                                       # ldr/ldrb/ldrh imm
    if (h & 0xF800 in (0x9800, 0xA000, 0xA800)) and (h >> 8) & 7 == 0:
        return ("other", None)
    if h & 0xFF00 in (0xBC00, 0xBD00) and h & 1:
        return ("other", None)                                       # pop {r0, ..}
    if h & 0xF800 == 0xC800 and h & 1:
        return ("other", None)                                       # ldmia {r0}
    return None


def const_r0_before(r, func, site):
    """The value mov r0, #imm puts in r0 before the call at site (scanning back in the function), else None."""
    pc = site - 2
    while pc >= func and site - pc <= 40:
        h = r.u16(pc)
        if pc >= func + 2:
            h0 = r.u16(pc - 2)
            if h0 is not None and h0 & 0xF800 == 0xF000 and h & 0xE800 == 0xE800:
                return None                                          # an earlier call clobbers r0
        w = writes_r0(h)
        if w is not None:
            return w[1] if w[0] == "imm" else None
        pc -= 2
    return None


def spawn_edges(r, code_refs, pred, is_data):
    by_name = r.by_name
    sp = {by_name[n]: t for n, t in SPAWNERS.items() if n in by_name}
    entries = {}
    for t, lab in OBJ_TABLES.items():
        base = r.info.label_names[lab]
        k = 0
        while True:
            w = r.info.u32(base + 4 * k)
            if w is None or not (0x08000000 <= w < 0x0A000000) or (k and (base + 4 * k) in r.info.labels):
                break
            entries[(t, k)] = w & ~1
            k += 1
    for src, kind, tgt, at in code_refs:
        t = sp.get(tgt & ~1)
        if t is None or kind != "bl" or is_data(at):
            continue
        idx = const_r0_before(r, src, at)
        SPAWN_INFO.setdefault((t, idx), []).append((src, at))
        if idx is not None and (t, idx) in entries:
            f = entries[(t, idx)]
            pred[f].append((src, "spawn", at))
    # an object whose spawner is known no longer hangs off the shared table
    for (t, k), f in entries.items():
        if any(i == k and tt == t for (tt, i) in SPAWN_INFO if i is not None):
            base = r.info.label_names[OBJ_TABLES[t]]
            pred[f] = [e for e in pred[f] if not (e[1] in ("word", "lit") and e[2] == base + 4 * k)]
    return entries


def live_data(pred, dlabels, ran_funcs):
    """Data labels reachable forward from run functions through words."""
    succ = defaultdict(list)
    for dst, lst in pred.items():
        if dst in dlabels:
            for s, _k, _at in lst:
                succ[s].append(dst)
    live = set()
    dq = deque(d for f in ran_funcs for d in succ.get(f, ()))
    while dq:
        d = dq.popleft()
        if d in live:
            continue
        live.add(d)
        dq.extend(succ.get(d, ()))
    return live


def roots_of(f, pred, is_live, limit=400):
    """BFS backwards from f; returns [(dist, src, kind, at, child)] of edges whose src is live."""
    out = []
    seen = {f}
    dq = deque([(f, 0)])
    while dq and len(seen) < limit:
        n, d = dq.popleft()
        for s, k, at in pred.get(n, ()):
            if is_live(s):
                out.append((d + 1, s, k, at, n))
            elif s not in seen:
                seen.add(s)
                dq.append((s, d + 1))
    return out


# bn6f/asm/asm00_1.s lines of the T1, T3 and T4 object tables: spawn edges stand for their words
OBJ_TABLE_LINES = ((2081, 2175), (2285, 2497), (2608, 2753))


def unreachable(r, rows, pred, dlabels, dead, mentions, line_func, name):
    """Fixpoint over the no-root functions: one is unreachable when every referrer is an unused function
    (tools/verify/coverage_exclude.py), an excluded one, an unreachable one, or a data label all of whose referrers
    are; and no source line names it other than plain `.word NAME` pointer words (the byte scan has
    those), the object tables, and lines of such functions."""
    import re
    gone = set(dead) | set(coverage.load_exclusions())
    none = sorted(x[0] for x in rows if x[1] == "none")
    U, via = set(), {}

    def clean(a):
        nm = r.meta[a][3]
        for p, no, text in mentions.get(nm, ()):
            if re.match(r"^\s*\.word\s+" + re.escape(nm) + r"(\+1)?\s*(//.*)?$", text):
                continue
            if p.endswith("asm00_1.s") and any(lo <= no <= hi for lo, hi in OBJ_TABLE_LINES):
                continue
            src = line_func.get((p, no))
            if src is None or (src not in gone and src not in U and src != a):
                return False
        return True

    changed = True
    while changed:
        changed = False
        for a in none:
            if a in U or not clean(a):
                continue
            ok, v = True, set()
            for s, _k, _at in pred.get(a, ()):
                if s in gone or s in U:
                    v.add(name(s))
                elif s in dlabels and pred.get(s) and all(d in gone or d in U for d, _k2, _a2 in pred[s]):
                    v.add(name(s))
                else:
                    ok = False
                    break
            if ok:
                U.add(a)
                via[a] = sorted(v)
                changed = True
    for a in sorted(U):
        print(f"0x{a:08X}\t{name(a)}\t{','.join(via[a])}")
    print(f"{len(U)} of {len(none)} no-root functions are unreachable", file=sys.stderr)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--maps", default=os.path.join(ROOT, "build", "intervene", "exec-maps-spare"))
    ap.add_argument("--never")
    ap.add_argument("--out", default=os.path.join(ROOT, "build", "never_run_roots.tsv"))
    ap.add_argument("--top", type=int, default=60)
    ap.add_argument("--why")
    ap.add_argument("--table")
    ap.add_argument("--unreachable", action="store_true",
                    help="list the no-root functions whose every referrer is unused, excluded or itself listed")
    ap.add_argument("--groups", action="store_true",
                    help="per anchor table: functions, how many the battle and chip sweeps reached, per index")
    opt = ap.parse_args()

    r, dead, _bt, words, falls, mentions, _wo, line_func = ce.analyse()
    code_refs, lit_users = ce.decode_code_refs(r)
    pred, dlabels, dnames = build_graph(r, code_refs, lit_users, words, falls)
    ran = load_ran(opt.maps)
    ran_funcs = {a for a in r.starts if a in ran}
    ldata = live_data(pred, dlabels, ran_funcs)

    def is_live(n):
        return n in ran_funcs or n in ldata

    def name(n):
        return r.meta[n][3] if n in r.meta else dnames.get(n, f"0x{n:08X}")

    file_of = ce.target_files_of(r)
    if opt.never:
        never = [int(l.split("\t")[0], 16) for l in open(opt.never) if l.strip()]
    else:
        excl = coverage.load_exclusions()
        group = {f for fs in coverage.TARGET_FILES.values() for f in fs}
        never = [a for a in r.starts if a >= 0x08000000 and file_of(a) in group and a not in ran and a not in excl]

    if opt.why:
        a = r.by_name.get(opt.why)
        a = a if a is not None else int(opt.why, 16) & ~1
        for d, s, k, at, child in sorted(roots_of(a, pred, is_live)):
            site = f"0x{at:08X}" if at is not None else "-"
            extra = ""
            if k in ("word",) and s in dlabels:
                extra = f" +0x{at - s:X}"
            elif k in ("bl", "b", "bcc"):
                extra = f" site {'ran' if at in ran else 'never ran'}"
            print(f"d{d} {name(s)} --{k} {site}{extra}--> {name(child)}")
        return

    def anchor_of(d, waddr):
        """For a live data root d (word at waddr leads on): the data label a live function references
        that d hangs from (through data -> data words), and the word in it that leads towards d."""
        seen = {d}
        dq = deque([(d, waddr)])
        while dq:
            x, w = dq.popleft()
            if any(src in ran_funcs for src, _k, _at in pred.get(x, ())) or name(x) in STOP_ANCHORS:
                return x, w
            for src, k, at in pred.get(x, ()):
                if src in ldata and src not in seen and k == "word":
                    seen.add(src)
                    dq.append((src, at))
        return d, waddr

    def ancestors(a, limit=400):
        """Never-run, non-live nodes with no referrers at all (the tops of a dead referrer closure)."""
        seen = {a}
        dq = deque([a])
        tops = []
        while dq and len(seen) < limit:
            n = dq.popleft()
            ps = pred.get(n, ())
            if not ps:
                tops.append(n)
            for s2, _k, _at in ps:
                if s2 not in seen:
                    seen.add(s2)
                    dq.append(s2)
        return tops, len(seen)

    rows = []
    for a in never:
        rs = roots_of(a, pred, is_live)
        if not rs:
            rows.append((a, "none", None, None, None, 0, [], None, None))
            continue
        rs.sort(key=lambda t: (t[0], t[1] in dlabels and 0 or 1))
        d, s, k, at, child = rs[0]
        if s in dlabels:
            an, aw = anchor_of(s, at)
        else:
            an, aw = s, at
        rows.append((a, "data" if s in dlabels else "func", s, k, at, d, rs, an, aw))

    with open(opt.out, "w") as fh:
        fh.write("# address\tfile\tname\troot kind\troot\troot offset or site\tdistance\tanchor\t"
                 "anchor offset or site\tall roots (or, for none: the referrer-less tops of its dead closure)\n")
        for a, kind, s, k, at, d, rs, an, aw in rows:
            if kind == "none":
                tops, size = ancestors(a)
                fh.write(f"0x{a:08X}\t{file_of(a)}\t{name(a)}\tnone\t-\t-\t-\t-\t-\t"
                         f"{','.join(name(t) for t in tops[:6])} ({size} nodes)\n")
                continue
            off = (f"+0x{at - s:X}" if kind == "data" else
                   (f"0x{at:08X}:{'ran' if at in ran else 'never'}" if at is not None else "fall"))
            aoff = (f"+0x{aw - an:X}" if an in dlabels and aw is not None else
                    (f"0x{aw:08X}:{'ran' if aw in ran else 'never'}" if aw is not None else "fall"))
            allr = sorted({f"{name(s2)}{'+0x%X' % (at2 - s2) if s2 in dlabels and at2 else ''}"
                           for _d, s2, _k, at2, _c in rs})
            fh.write(f"0x{a:08X}\t{file_of(a)}\t{name(a)}\t{kind}:{k}\t{name(s)}\t{off}\t{d}\t"
                     f"{name(an)}\t{aoff}\t{','.join(allr[:12])}\n")
    if opt.table:
        t = r.info.label_names.get(opt.table)
        if t is None:
            t = int(opt.table, 16)
        c = Counter()
        ex = defaultdict(list)
        for a, kind, s, k, at, d, rs, an, aw in rows:
            if an == t:
                c[aw - t] += 1
                ex[aw - t].append(name(a))
        for off in sorted(c):
            print(f"+0x{off:X}\t{c[off]}\t{' '.join(ex[off][:6])}")
        return
    if opt.unreachable:
        unreachable(r, rows, pred, dlabels, dead, mentions, line_func, name)
        return
    if opt.groups:
        sweeps = {}
        for prof in ("battlesweep", "chips"):
            pcs = set()
            for line in open(os.path.join(ROOT, "tools", "traces", "coverage", f"{prof}.prof")):
                if line[0] != "#":
                    pcs.add(int(line.split()[0], 16) & ~1)
            sweeps[prof] = pcs
        chips = chip_table()
        grp = defaultdict(lambda: defaultdict(list))
        for a, kind, s, k, at, d, rs, an, aw in rows:
            key = name(an) if kind != "none" else "(no static root)"
            sub = (index_meaning(key, aw - an, chips) if kind == "data" and aw is not None
                   else (f"site 0x{aw:08X}" if aw is not None else "-"))
            grp[key][sub].append(a)
        for key, subs in sorted(grp.items(), key=lambda kv: -sum(len(v) for v in kv[1].values())):
            fs = [a for v in subs.values() for a in v]
            print(f"{len(fs):5d}  {key}  battlesweep {sum(a in sweeps['battlesweep'] for a in fs)}"
                  f"  chips {sum(a in sweeps['chips'] for a in fs)}")
            if len(fs) >= 20:
                for sub, v in sorted(subs.items(), key=lambda kv: -len(kv[1])):
                    print(f"         {len(v):4d}  {sub}  [bs {sum(a in sweeps['battlesweep'] for a in v)},"
                          f" ch {sum(a in sweeps['chips'] for a in v)}]  {' '.join(name(x) for x in v[:3])}")
        return
    by = Counter()
    for a, kind, s, k, at, d, rs, an, aw in rows:
        by[(kind, an)] += 1
    print(f"{len(rows)} never-run target functions; live functions {len(ran_funcs)}, live data labels {len(ldata)}")
    print(f"no static root: {by[('none', None)]}")
    for (kind, s), n in by.most_common(opt.top):
        if kind == "none":
            continue
        print(f"{n:5d}  {kind:4s}  {name(s)}  (0x{s:08X}, {file_of(s)})")


if __name__ == "__main__":
    main()
