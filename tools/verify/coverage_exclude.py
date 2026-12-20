#!/usr/bin/env python3
"""Find the coverage-target functions nothing in bn6f can reach (the `unused` class of
symbols/coverage-exclude.tsv).

  tools/verify/coverage_exclude.py [--all] [--why NAME_OR_ADDR] [--write] [--symdb]

A function (bn6f.elf FUNC symbol in ROM) counts as unused when, after a fixpoint that ignores
references made from inside unused functions, none of these is true:

  1. a THUMB bl/blx pair, b or b<cond> (ARM b/bl for ARM code) decoded from the code of a live
     function lands anywhere inside it (calls and branches to inner labels count);
  2. its address (|1 for THUMB, plain for ARM) appears as a little-endian word at any byte offset
     in bn6f.gba (script bytecode such as cs_call_native_with_return_value stores unaligned
     pointers), the IWRAM code image and data included; a word that lies in a function's
     own literal pool and is loaded only by that function (ldr rX, [pc, #n]) is dropped when that
     function is unused; every other word counts, wherever it lies;
  3. any 4-aligned word in bn6f.gba points inside its body (a pointer to an inner label, or to a
     THUMB function's start without bit 0, for code that sets the bit itself);
  4. the previous function can fall into it: the last instruction before it (skipping the
     literal pool, assembler data regions ($d mapping symbols) and alignment padding) is not pop {..pc}, bx, mov pc or an unconditional b, and
     the previous function is live;
  5. its name occurs in the bn6f sources (*.s, *.inc, *.ld outside tools/) anywhere other than its
     own definition (name:, thumb_func_start/_end), comments and instructions of unused functions
     (by the DWARF line table); this catches symbolic arithmetic such as `.word name - base` that
     no byte pattern shows.

Only target functions (tools/verify/coverage.py TARGET_FILES) are reported. Default output: one line per
unused target function (address, file, name, the referrers that are themselves unused);
--all reports every unused ROM function; --why X prints the evidence for one function;
--write replaces the `unused:` lines of symbols/coverage-exclude.tsv (other lines are kept);
--symdb gives every function of symbols/coverage-exclude.tsv (any class) that has a symbols/db entry
an evidence item with its reason (once: an entry that already has it is left alone).

Regenerate: tools/verify/coverage_exclude.py --write && tools/verify/coverage_exclude.py --symdb
"""
import argparse
import bisect
import os
import re
import struct
import sys
from collections import defaultdict

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, os.path.join(ROOT, "tools", "lifter"))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import elfinfo  # noqa: E402
from coverage import TARGET_FILES, EXCLUDE  # noqa: E402

TERMINATORS = "pop {pc}, bx rN, mov pc, rN, b <uncond>"


def is_terminator(h: int) -> bool:
    if h & 0xFF00 == 0xBD00:                      # pop {..., pc}
        return True
    if h & 0xFF87 == 0x4700:                      # bx rN
        return True
    if h & 0xFF87 == 0x4687:                      # mov pc, rN
        return True
    if h & 0xF800 == 0xE000:                      # b <11-bit>
        return True
    return False


def sx(v: int, bits: int) -> int:
    return v - (1 << bits) if v & (1 << (bits - 1)) else v


class Rom:
    def __init__(self):
        self.info = elfinfo.load(os.path.join(ROOT, "bn6f"))
        self.rom = self.info.rom
        fs = sorted((a, m, s, n) for a, (m, s, n) in self.info.funcs.items())
        self.funcs = fs
        self.starts = [f[0] for f in fs]
        self.by_name = {f[3]: f[0] for f in fs}
        self.meta = {f[0]: f for f in fs}
        self.map_addrs = [m[0] for m in self.info.mapping]   # $t/$a/$d mapping symbols, sorted

    def func_at(self, addr: int):
        i = bisect.bisect_right(self.starts, addr) - 1
        if i < 0:
            return None
        a, _m, s, _n = self.funcs[i]
        return a if addr < a + max(s, 2) else None

    def u16(self, addr):
        return self.info.u16(addr)


def decode_code_refs(r: Rom):
    """(src_func, kind, target_addr, src_addr) from every function's instructions, plus
    literal-pool ownership: {pool word addr: set of functions loading it}."""
    refs = []
    lit_users = defaultdict(set)
    for a, mode, size, _n in r.funcs:
        if mode == "t":
            pc = a
            end = a + size
            while pc + 2 <= end:
                h = r.u16(pc)
                if h is None:
                    break
                if h & 0xF800 == 0xF000 and pc + 4 <= end:
                    lo = r.u16(pc + 2)
                    if lo is not None and lo & 0xE800 == 0xE800:
                        off = (sx(h & 0x7FF, 11) << 12) | ((lo & 0x7FF) << 1)
                        refs.append((a, "bl", (pc + 4 + off) & 0xFFFFFFFF, pc))
                        pc += 4
                        continue
                if h & 0xF800 == 0xE000:
                    refs.append((a, "b", pc + 4 + (sx(h & 0x7FF, 11) << 1), pc))
                elif h & 0xF000 == 0xD000 and (h >> 8) & 0xF < 0xE:
                    refs.append((a, "bcc", pc + 4 + (sx(h & 0xFF, 8) << 1), pc))
                elif h & 0xF800 == 0x4800:                     # ldr rd, [pc, #imm]
                    lit = ((pc + 4) & ~3) + (h & 0xFF) * 4
                    lit_users[lit].add(a)
                pc += 2
        else:
            for pc in range(a, a + size, 4):
                w = r.info.u32(pc)
                if w is None:
                    break
                if (w >> 25) & 7 == 5 and w >> 28 != 0xF:      # b/bl
                    refs.append((a, "arm-b", pc + 8 + (sx(w & 0xFFFFFF, 24) << 2), pc))
                elif w & 0x0F7F0000 == 0x051F0000:             # ldr rd, [pc, #+-imm]
                    off = w & 0xFFF
                    lit = pc + 8 + (off if w & (1 << 23) else -off)
                    lit_users[lit].add(a)
    return refs, lit_users


def word_refs(r: Rom):
    """{func: [(word addr in ROM space, exact start?)]} for every ROM word (any byte offset) pointing at
    a function start (|1 for THUMB) or inside a function body (4-aligned words only)."""
    out = defaultdict(list)
    rom = r.rom
    fstart = {}
    for a, mode, _s, _n in r.funcs:
        fstart[a | 1 if mode == "t" else a] = a
    import numpy as np
    lo_rom, hi_rom = 0x08000000, 0x08000000 + len(rom)
    keys = np.array(sorted(fstart), dtype=np.uint32)
    for k in range(4):
        n = (len(rom) - k) // 4
        ws = np.frombuffer(rom, dtype="<u4", count=n, offset=k)
        for idx in np.nonzero(np.isin(ws, keys))[0]:
            out[fstart[int(ws[idx])]].append((0x08000000 + k + 4 * int(idx), True))
        if k == 0:                       # inner pointers: aligned words into a function body
            cand = np.nonzero(((ws >= lo_rom) & (ws < hi_rom)) | ((ws >= 0x03000000) & (ws < 0x03008000)))[0]
            for idx in cand:
                w = int(ws[idx])
                if w in fstart:
                    continue
                f = r.func_at(w & ~1)
                if f is not None and w != f + 1:     # inner label, or a THUMB start without bit 0
                    out[f].append((0x08000000 + 4 * int(idx), False))
    return out


def source_mentions(r: Rom, names: set[str]):
    """{name: [(path, line no, text)]} for mentions other than the definition and comments."""
    out = defaultdict(list)
    word = re.compile(r"[A-Za-z_.$][\w.$]*")
    skip = re.compile(r"^\s*(thumb_func_start|thumb_func_end|arm_func_start|arm_func_end)\s+(\S+)")
    bn6f = os.path.join(ROOT, "bn6f")
    for root, dirs, files in os.walk(bn6f):
        dirs[:] = [d for d in dirs if d not in (".git", "tools", "toolchain")]
        for f in files:
            if not f.endswith((".s", ".inc", ".ld")):
                continue
            p = os.path.join(root, f)
            with open(p, encoding="utf-8", errors="replace") as fh:
                for no, line in enumerate(fh, 1):
                    code = line.split("//")[0].split("@")[0]
                    if not code.strip():
                        continue
                    m = skip.match(code)
                    if m:
                        continue
                    for tok in word.findall(code):
                        if tok in names:
                            if re.match(r"^\s*" + re.escape(tok) + r"::?\s*$", code):
                                continue
                            out[tok].append((os.path.relpath(p, ROOT), no, line.strip()))
    return out


def prev_falls_through(r: Rom, a: int, lit_owner: dict) -> tuple[bool, int | None]:
    """(can the code before `a` run into it, the previous function's start)."""
    i = r.starts.index(a)
    if i == 0:
        return False, None
    pa, pmode, psize, _ = r.funcs[i - 1]
    if r.meta[a][1] != "t" or pmode != "t":
        return True, pa                  # ARM: not analysed, stay conservative
    pc = a - 2
    # walk back over the literal pool words and 0-padding
    while pc >= pa:
        k = bisect.bisect_right(r.map_addrs, pc) - 1
        if k >= 0 and r.info.mapping[k][1] == "d":   # assembler data ($d): pools, tables, .byte
            pc = r.map_addrs[k] - 2
            continue
        if (pc & ~3) in lit_owner:
            pc = (pc & ~3) - 2
            continue
        h = r.u16(pc)
        if h == 0 and pc & 3 == 2:       # .balign 4, 0 after a terminator
            pc -= 2
            continue
        break
    if pc < pa:
        return True, pa
    h = r.u16(pc)
    return (not is_terminator(h)), pa


def analyse():
    r = Rom()
    code_refs, lit_users = decode_code_refs(r)
    words = word_refs(r)
    # code refs grouped by target function
    by_target = defaultdict(list)
    for src, kind, tgt, at in code_refs:
        f = r.func_at(tgt & ~1)
        if f is not None and f != src:
            by_target[f].append((src, kind, at))
    falls = {}
    for a in r.starts:
        falls[a] = prev_falls_through(r, a, lit_users)

    def word_owner(addr):
        """The function whose own literal this word is, if only that function loads it."""
        users = lit_users.get(addr & ~3) if addr % 4 == 0 else None
        if users and len(users) == 1:
            return next(iter(users))
        return None

    rom_funcs = [a for a in r.starts if a >= 0x08000000]
    names = {r.meta[a][3] for a in r.starts}
    mentions = source_mentions(r, names)
    # the function whose instruction a source line assembles to (None for lines without code)
    line_func = {}
    for addr, path in r.info.line_paths.items():
        f = r.func_at(addr)
        if f is not None:
            line_func[(os.path.relpath(path, ROOT), r.info.lines[addr][1])] = f
    dead = set()
    changed = True
    while changed:
        changed = False
        for a in rom_funcs:
            if a in dead:
                continue
            live_ref = False
            for src, _k, _at in by_target.get(a, ()):
                if src not in dead:
                    live_ref = True
                    break
            if not live_ref:
                for waddr, _exact in words.get(a, ()):
                    own = word_owner(waddr)
                    if own == a:
                        continue          # its own literal pointing at itself does not count
                    if own is None or own not in dead:
                        live_ref = True
                        break
            if not live_ref:
                ft, prev = falls[a]
                if ft and prev is not None and prev not in dead:
                    live_ref = True
            if not live_ref:
                for p, no, _text in mentions.get(r.meta[a][3], ()):
                    src = line_func.get((p, no))
                    if src is None or (src not in dead and src != a):
                        live_ref = True
                        break
            if not live_ref:
                dead.add(a)
                changed = True
    return r, dead, by_target, words, falls, mentions, word_owner, line_func


def target_files_of(r: Rom):
    starts = sorted(a for a in r.info.lines if a >= 0x08000000)

    def file_of(addr):
        i = bisect.bisect_right(starts, addr) - 1
        return os.path.basename(r.info.lines[starts[i]][0]) if i >= 0 else "?"
    return file_of


EVIDENCE_TAG = "Coverage exclusion (symbols/coverage-exclude.tsv): "
DATE = "2026-12-05"


def add_symdb_evidence() -> None:
    """Append the exclusion reason as an evidence item to each excluded function's db entry."""
    import yaml
    db = os.path.join(ROOT, "symbols", "db")
    added = 0
    for line in open(EXCLUDE):
        if line.startswith("#") or not line.strip():
            continue
        _addr, name, reason = line.rstrip("\n").split("\t", 2)
        path = os.path.join(db, f"{name}.yaml")
        if not os.path.exists(path):
            continue
        text = open(path).read()
        if EVIDENCE_TAG in text:
            continue
        cls = reason.split(":", 1)[0]
        item = {
            "method": "caller-analysis" if cls == "unused" else "assembly-reading",
            "date": DATE,
            "detail": EVIDENCE_TAG + reason + (
                ". A single player of the Falzar version cannot run it, so it is left out of the"
                " coverage target"),
            "reproduce": f"python3 tools/verify/coverage_exclude.py --why {name}",
            "result": ("UNUSED: no live referrer" if cls == "unused"
                       else "the referrers listed are the gates named in the detail"),
        }
        dumped = yaml.safe_dump([item], sort_keys=False, allow_unicode=True, width=110)
        lines = text.splitlines(keepends=True)
        try:
            i = next(k for k, l in enumerate(lines) if l.startswith("evidence:"))
        except StopIteration:
            continue
        j = i + 1
        while j < len(lines) and (lines[j].startswith((" ", "-")) or not lines[j].strip()):
            j += 1
        if lines[i].strip() == "evidence: []":
            lines[i] = "evidence:\n"
        lines[j:j] = [dumped]
        with open(path, "w") as fh:
            fh.write("".join(lines))
        added += 1
    print(f"added an evidence item to {added} symbols/db entries")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--all", action="store_true")
    ap.add_argument("--why")
    ap.add_argument("--write", action="store_true")
    ap.add_argument("--symdb", action="store_true")
    opt = ap.parse_args()
    if opt.symdb:
        add_symdb_evidence()
        return
    r, dead, by_target, words, falls, mentions, word_owner, line_func = analyse()
    file_of = target_files_of(r)
    group = {f for fs in TARGET_FILES.values() for f in fs}
    if opt.why:
        a = r.by_name.get(opt.why)
        if a is None:
            a = int(opt.why, 16) & ~1
        print(f"0x{a:08X} {r.meta[a][3]} {'UNUSED' if a in dead else 'live'} ({file_of(a)})")
        for src, k, at in by_target.get(a, ()):
            print(f"  {k} at 0x{at:08X} from {r.meta[src][3]}{' (unused)' if src in dead else ''}")
        for waddr, exact in words.get(a, ()):
            own = word_owner(waddr)
            print(f"  word at 0x{waddr:08X} ({'start' if exact else 'inner'})"
                  + (f", literal of {r.meta[own][3]}{' (unused)' if own in dead else ''}" if own else ""))
        ft, prev = falls[a]
        if prev is not None:
            print(f"  previous {r.meta[prev][3]}: {'may fall through' if ft else 'ends in a terminator'}")
        for p, no, text in mentions.get(r.meta[a][3], ()):
            src = line_func.get((p, no))
            where = f" (in {r.meta[src][3]}{', unused' if src in dead else ''})" if src is not None else ""
            print(f"  source {p}:{no}: {text}{where}")
        return
    rows = []
    for a in sorted(dead):
        f = file_of(a)
        if not opt.all and f not in group:
            continue
        via = sorted({r.meta[s][3] for s, _k, _at in by_target.get(a, ())}
                     | {r.meta[o][3] for w, _e in words.get(a, ()) if (o := word_owner(w)) is not None and o != a})
        rows.append((a, f, r.meta[a][3], via))
    if opt.write:
        keep = []
        header = []
        for line in open(EXCLUDE):
            if line.startswith("#"):
                header.append(line)
            elif line.strip() and "\tunused:" not in line:
                keep.append(line)
        new = []
        hand = {int(l.split("\t")[0], 16) for l in keep}
        for a, f, n, via in rows:
            if a in hand:
                continue                 # already excluded by a hand-curated line (link, wireless, gregar)
            how = ("no bl/b to it, no pointer to it or into it in the ROM outside its own literals, no fallthrough"
                   " into it, no source mention" if not via
                   else "its only referrers are unused: " + ", ".join(via))
            new.append(f"0x{a:08X}\t{n}\tunused: {how} "
                       f"(tools/verify/coverage_exclude.py --why {n})\n")
        allrows = sorted(keep + new, key=lambda l: int(l.split("\t")[0], 16))
        with open(EXCLUDE, "w") as fh:
            fh.writelines(header + allrows)
        print(f"wrote {len(new)} unused lines ({len(keep)} other lines kept) to {EXCLUDE}")
        return
    for a, f, n, via in rows:
        print(f"0x{a:08X}\t{f}\t{n}\t{','.join(via)}")
    print(f"{len(rows)} unused functions", file=sys.stderr)


if __name__ == "__main__":
    main()
