#!/usr/bin/env python3
"""What a data label holds, read from the game's own data formats: no model, no guess from the bytes' look.

The original's code walks fixed formats (a song table, encounter tables, animation scripts). This tool walks the same
formats from their roots in bn6f.gba the way that code does, and records for every label it reaches the role, the place
that points to it and the code that reads it. A label is EXPLAINED when
  - every pointer to it in the ROM (all 4-byte positions, aligned or not) is one a walk followed,
  - each of those gives it the same role, and
  - the record parsed there ends at the next symbol, or is followed only by zero padding or data another walk reached.
That is "read from the code and consistent with every use" (symbols/db/README.md, `probable`).

  tools/data_walk.py report                what the walks explain, per format and file
A loc_ or locret_ label of the code inside bn6f/data is explained when every line that names it is a branch.

  tools/data_walk.py why LABEL...          the uses of a label, its role and the check's verdict
  tools/data_walk.py promote [--dry] [--limit N] [--format F]   hypothesis entries of explained labels -> probable
"""
from __future__ import annotations

import argparse
import bisect
import collections
import datetime
import functools
import itertools
import re
import struct
import sys
from dataclasses import dataclass, field
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path[:0] = [str(ROOT / "tools")]
BN6F = ROOT / "bn6f"
BASE = 0x08000000


@dataclass
class Use:
    pos: int                 # address of the pointer (or of the code's literal)
    role: str                # what the pointer says it is: one word, the same for every use
    stem: str                # name without the address suffix
    text: str                # the meaning, one line
    end: int | None          # address after the record as the format parses it (None: the format does not say)
    readers: tuple[str, ...]  # functions that read it in this way
    parent: str              # the label or table that holds the pointer


@dataclass
class Walker:
    rom: bytes
    names: dict[int, list[str]]
    uses: dict[int, list[Use]] = field(default_factory=lambda: collections.defaultdict(list))
    fmt: str = ""
    formats: dict[int, str] = field(default_factory=dict)
    spans: list[tuple[int, int, str, str]] = field(default_factory=list)    # more records with a known end
    stale: dict[int, str] = field(default_factory=dict)    # pointers in unused leftovers: position -> what holds it
    ends_: dict[int, tuple[str, str, str]] = field(default_factory=dict)    # end markers: name, script, its last command

    def u8(self, a: int) -> int: return self.rom[a - BASE]
    def u16(self, a: int) -> int: return struct.unpack_from("<H", self.rom, a - BASE)[0]
    def u32(self, a: int) -> int: return struct.unpack_from("<I", self.rom, a - BASE)[0]
    def inrom(self, a: int) -> bool: return BASE <= a < BASE + len(self.rom)

    def add(self, addr: int, pos: int, role: str, stem: str, text: str, end: int | None, readers: tuple[str, ...], parent: str) -> None:
        if not any(u.pos == pos for u in self.uses[addr]):
            self.uses[addr].append(Use(pos, role, stem, text, end, readers, parent))
            self.formats.setdefault(addr, self.fmt)

    def name(self, addr: int) -> str:
        return self.names.get(addr, [f"0x{addr:08X}"])[0]


@functools.lru_cache(None)
def elf() -> dict[str, int]:
    """name -> address as nm prints it: a data label can be odd (name_data.elf_symbols() clears bit 0 for code)."""
    return {n: a for a, ns in all_symbols()[1].items() for n in ns}


@functools.lru_cache(None)
def all_symbols() -> tuple[list[int], dict[int, list[str]]]:
    """Every symbol address of bn6f.elf (locals too), sorted, and its names: the real ones first."""
    import subprocess
    by: dict[int, list[str]] = collections.defaultdict(list)
    for line in subprocess.run(["arm-none-eabi-nm", "-n", str(BN6F / "bn6f.elf")], capture_output=True, text=True).stdout.splitlines():
        p = line.split()
        if len(p) == 3 and p[2][0] not in "$." and p[1].lower() != "a":
            by[int(p[0], 16)].append(p[2])
    return sorted(by), by


# ── the formats ───────────────────────────────────────────────────────────────────────────────────────────

MAP_GROUPS = {0: "ACDCTown", 1: "CentralTown", 2: "CyberAcademy", 3: "SeasideTown", 4: "GreenTown", 5: "SkyTown", 6: "ExpoSite"}


def encounters(w: Walker) -> None:
    """pickBattleSettingsEntry_80AA5F4: root[internet][group][map] -> 0x10-byte BattleSettings records up to 0xFF;
    word 0xC of a record -> EnemySetup list, 4 bytes each up to a kind byte 0xF?."""
    pick, tried = "pickBattleSettingsEntry_80AA5F4", "SpawnBattleObjectUsingBattleEntityConfig_8007368"
    s = elf()
    lists: dict[int, list[tuple[int, str]]] = collections.defaultdict(list)
    for n, root in enumerate(("off_8020170", "off_8020178", "off_8020180", "off_8020188")):
        if root not in s:
            continue
        for net in (0, 1):
            t = w.u32(s[root] + 4 * net)
            ngroups = 0x15 if net else 0x7
            nxt = next_symbol(t)
            for g in range((nxt - t) // 4):
                p = w.u32(t + 4 * g)
                if not w.inrom(p):
                    break
                gid = g + 0x80 * net
                end = next_symbol(p)
                w.add(p, t + 4 * g, "encounter map table", f"encounterMapTable_group{gid:02X}",
                      f"Random encounter tables of map group 0x{gid:02X}: one pointer per map number, each to that map's list of "
                      "0x10-byte battle settings records.", end, (pick,), w.name(t))
                for m in range((end - p) // 4):
                    q = w.u32(p + 4 * m)
                    if not w.inrom(q):
                        break
                    lists[q].append((p + 4 * m, f"0x{gid:02X}:0x{m:02X}"))
    for q, where in lists.items():
        a, count = q, 0
        while w.inrom(a) and w.u8(a) != 0xFF and count < 200:
            a += 0x10
            count += 1
        maps = list(dict.fromkeys(m for _, m in where))
        one = maps[0]
        stem = "encounterList_map" + one.replace("0x", "").replace(":", "_") if len(maps) == 1 else "encounterList_shared"
        shown = f"map {one}" if len(maps) == 1 else f"{len(maps)} map slots (first {', '.join(maps[:3])})"
        for pos, _ in where:
            w.add(q, pos, "encounter list", stem, f"Random encounter list of {shown}: {count} battle settings records of 0x10 bytes, ended by 0xFF.",
                  a + 1, (pick,), w.name(owner(pos)))
        for k in range(count):
            setup(w, q + 0x10 * k, f"record {k} of the random encounter list of {shown}",
                  ("enemySetup_map" + one.replace("0x", "").replace(":", "_")) if len(maps) == 1 else "enemySetup_encounterShared", tried)


def kind_name(w: Walker, kind: int) -> str:
    """The spawn handler of an EnemySetup kind (off_80073A0, indexed by the high nibble)."""
    n = w.name(w.u32(elf()["off_80073A0"] + (kind >> 2)) & ~1)
    return re.sub(r"_?[0-9A-Fa-f]{7}$", "", n)


def setup(w: Walker, rec: int, what: str, stem: str, reader: str) -> None:
    """The EnemySetup list word 0xC of the BattleSettings record REC points to."""
    p = w.u32(rec + 0xC)
    if not w.inrom(p):
        return
    a, kinds = p, collections.Counter()
    while w.u8(a) & 0xF0 != 0xF0 and a - p < 0x100:
        kinds[w.u8(a) & 0xF0] += 1
        a += 4
    who = ", ".join(f"{kind_name(w, k)} x{n}" for k, n in sorted(kinds.items()))
    w.add(p, rec + 0xC, "enemy setup", stem, f"Battle object setup list of {what}: {sum(kinds.values())} entries of 4 bytes ({who or 'none'}), "
          "ended by a 0xF0 kind.", a + 1, (reader,), w.name(owner(rec)))


def battle_lists(w: Walker) -> None:
    """getBattleSettingsFromList0/1: 0x10-byte BattleSettings records by index; word 0xC as in encounters()."""
    s = elf()
    for root, reader, tag in (("battleSettingsList0", "getBattleSettingsFromList0", "list0"), ("BattleSettingsList1", "getBattleSettingsFromList1", "list1")):
        a, k = s[root], 0
        end = next_symbol(a)
        while a + 0x10 <= end:
            setup(w, a, f"record 0x{k:X} of {root}", f"enemySetup_{tag}_{k:02X}", "SpawnBattleObjectUsingBattleEntityConfig_8007368")
            a, k = a + 0x10, k + 1


SONG_COMMENT = re.compile(r"//\s*0x[0-9A-Fa-f]+ \(0x([0-9A-Fa-f]+)\)\s*(\w+)?")


def music(w: Walker) -> None:
    """The m4a (Sappy) formats: song table, song headers, track streams, voice groups, wave data (libs.s)."""
    s = elf()
    table = s["sound_MusicTable"]
    end = next_symbol(table)
    names: dict[int, str] = {}
    for line in (BN6F / "data" / "dat37.s").read_text().splitlines():
        m = SONG_COMMENT.search(line)
        if m and m[2]:
            names[int(m[1], 16)] = m[2]
    start = ("m4a_SongNumStart", "sound_814F104")
    heads: dict[int, list[int]] = collections.defaultdict(list)
    for k in range((end - table) // 8):
        h = w.u32(table + 8 * k)
        if w.inrom(h):
            heads[h].append(k)
    groups: dict[int, list[tuple[int, str]]] = collections.defaultdict(list)
    voices: dict[int, set[int]] = collections.defaultdict(set)
    for h, songs in heads.items():
        n = w.u8(h)
        k = songs[0]
        song = f"song 0x{k:02X}" + (f" ({names[k]})" if k in names else "")
        more = f", also used by {len(songs) - 1} more song numbers" if len(songs) > 1 else ""
        for j in songs:
            w.add(h, table + 8 * j, "song header", f"musicSong{k:02X}Header", f"m4a song header of {song}{more}: {n} tracks, priority {w.u8(h + 2)}, "
                  f"reverb {w.u8(h + 3)}, then the voice group and the track pointers.", h + 8 + 4 * n if n else h + 4, start, "sound_MusicTable")
        if not n:
            continue
        groups[w.u32(h + 4)].append((h + 4, song))
        for t in range(n):
            tr = w.u32(h + 8 + 4 * t)
            if w.inrom(tr):
                track(w, tr, h + 8 + 4 * t, k, t + 1, song, n, voices[w.u32(h + 4)], w.name(h))
    tones(w, groups, voices)


UNUSED = 0x1000        # song numbers of leftovers(): in no song table
XCMD = {0x00: 4, 0x01: 1, 0x02: 1, 0x03: 1, 0x04: 1, 0x05: 1, 0x06: 1, 0x07: 1, 0x08: 1, 0x09: 1, 0x0A: 1, 0x0B: 1, 0x0C: 2, 0x0D: 4}


def track(w: Walker, start: int, pos: int, k: int, t: int, song: str, n: int, voices: set[int], parent: str) -> None:
    """One track stream, with the command lengths of the m4a player's ply_* handlers; follows GOTO and PATT."""
    readers = ("MPlayMain", "ply_note", "ply_goto", "ply_patt") if k < UNUSED else ()
    base = f"musicSong{k:02X}" if k < UNUSED else f"musicUnusedSong{k - UNUSED:02X}"
    todo, seen = [start], {}
    jumps: list[tuple[int, int, str]] = []
    while todo:
        a = todo.pop()
        first, status = a, 0
        while a not in seen:
            seen[a] = first
            if not w.inrom(a):
                return
            c = w.u8(a)
            if c < 0x80:            # running status
                c, b = status, a
                if c < 0xBD:
                    return           # not a track stream
            else:
                b = a + 1
                if c >= 0xBD:
                    status = c
            if 0x80 <= c <= 0xB0:
                a = b
            elif c == 0xB1:
                a = b
                seen[a - 1] = first
                break
            elif c in (0xB2, 0xB3):
                q = w.u32(b)
                jumps.append((b, q, "loop" if c == 0xB2 else "pattern"))
                a = b + 4
                todo.append(q)
                if c == 0xB2:
                    todo.append(a)     # FINE follows every GOTO
                    break
            elif c == 0xB4:              # ends a pattern; in the track's own stream (level 0) the player goes on
                a = b
                ends.setdefault((start, first), a)
            elif c == 0xB5:
                jumps.append((b + 1, w.u32(b + 1), "loop"))
                todo.append(w.u32(b + 1))
                a = b + 5
            elif c == 0xB9:
                a = b + 3
            elif 0xBA <= c <= 0xC8:
                if c == 0xBD:
                    voices.add(w.u8(b))
                a = b + 1
            elif c == 0xCD:
                if w.u8(b) not in XCMD:
                    return
                a = b + 1 + XCMD[w.u8(b)]
            elif c == 0xCE:
                a = b + (1 if w.u8(b) < 0x80 else 0)
            elif c >= 0xCF:
                a = b
                for _ in range(3):
                    if w.u8(a) >= 0x80:
                        break
                    a += 1
            else:
                return
        ends[(start, first)] = max(a, ends.get((start, first), 0))
    top = max(e for (s0, _), e in ends.items() if s0 == start)
    w.add(start, pos, "track", f"{base}Track{t}", f"Track {t} of {n} of {song}: an m4a command stream (waits, notes, voice, volume, pan).",
          top, readers, parent)
    for b, q, kind in jumps:
        what = "The point where the track loops" if kind == "loop" else "A pattern that the track plays with PATT, ended by PEND"
        w.add(q, b, "track", f"{base}Track{t}{kind.capitalize()}", f"{what}: track {t} of {song}, inside its m4a command stream.",
              None if q == start else ends.get((start, q), None), readers, w.name(start))


ends: dict[tuple[int, int], int] = {}


TONE_TYPES = {k | f for k in (0, 1, 2, 3, 4) for f in (0, 8, 0x10, 0x18, 0x20, 0x28, 0x30, 0x38)}


def tones(w: Walker, groups: dict[int, list[tuple[int, str]]], voices: dict[int, set[int]]) -> None:
    """Voice groups: 12-byte ToneData records by voice number; type bits 0x40 key split, 0x80 rhythm, 3 programmable wave,
    0 (or 8, 0x10, 0x20, 0x30) direct sound with a WaveData pointer at +4."""
    read = ("MPlayMain", "ply_note")
    reached = {a: 0 for a in groups}
    subs: dict[int, list[tuple[int, str, str]]] = collections.defaultdict(list)
    waves: dict[int, list[tuple[int, str, str]]] = collections.defaultdict(list)

    def tone(a: int, of: str) -> int:
        """The record at A; how many bytes it needs."""
        kind = w.u8(a)
        p = w.u32(a + 4)
        if kind & 0xC0:
            if w.inrom(p):
                subs[p].append((a + 4, "drum kit" if kind & 0x80 else "key split voices", of))
            q = w.u32(a + 8)
            if kind & 0x40 and w.inrom(q):
                waves[q].append((a + 8, "key split table", of))
        elif kind & 7 == 3 and w.inrom(p):
            waves[p].append((a + 4, "programmable wave", of))
        elif kind & 7 == 0 and w.inrom(p):
            waves[p].append((a + 4, "wave data", of))
        return 12
    limit = elf()["sound_MusicTable"]
    bounds = sorted(set(groups)) + [limit]

    def room(g: int) -> int:
        """Where the records at G stop: the next voice group, or the first bytes that are no ToneData. The symbols in
        between do not count: the disassembler put labels on addresses that only look used."""
        nonlocal bounds
        top = bounds[bisect.bisect_right(bounds, g)] if g < limit else g
        a = g
        while a + 12 <= top and w.u8(a) & 0x3F in TONE_TYPES and (w.u8(a) & 7 not in (0, 3) or w.inrom(w.u32(a + 4)) or w.u32(a + 4) == 0):
            a += 12
        return a
    for g, where in groups.items():
        top = room(g)
        w.spans.append((g, top, "voice group", w.name(g)))
        used = max(voices[g], default=0)
        for v in range(128):
            a = g + 12 * v
            if (a >= top and v > used) or a + 12 > BASE + len(w.rom):
                break
            if v in voices[g] or a < top:
                tone(a, f"voice {v} of {w.name(g)}")
        for pos, song in where:
            w.add(g, pos, "voice group", "musicVoiceGroup", f"m4a voice group of {song}"
                  + (f" and {len(where) - 1} more songs" if len(where) > 1 else "") + ": 12-byte instrument records by voice number.", None, read, w.name(owner(pos)))
    done = set()
    while set(subs) - done:
        for p in list(set(subs) - done):
            done.add(p)
            bounds = sorted(set(groups) | set(subs)) + [limit]
            top = room(p)
            w.spans.append((p, top, "voice group", w.name(p)))
            kinds = {k for _, k, _ in subs[p]}
            for v in range(128):
                if p + 12 * v >= top:
                    break
                tone(p + 12 * v, f"key {v} of {w.name(p)}")
            for pos, k, of in subs[p]:
                w.add(p, pos, "sub voice group", "musicDrumKit" if k == "drum kit" else "musicKeySplitVoices",
                      f"m4a {k} of {of}: 12-byte instrument records" + (" by key." if k == "drum kit" else " picked by the key split table."), None, read, w.name(owner(pos)))
    for p, where in waves.items():
        for pos, k, of in where:
            if k == "wave data":
                size = w.u32(p + 12)
                if size > 0x80000:
                    continue
                stat = w.u16(p + 2)
                w.add(p, pos, k, "musicWave", f"m4a wave data (DirectSound sample) of {of}" + (f" and {len(where) - 1} more voices" if len(where) > 1 else "")
                      + f": {size} samples, {w.u32(p + 4) // 1024} Hz, {'looped' if stat & 0xC000 else 'not looped'}.", p + 16 + size + 1, read, w.name(owner(pos)))
            elif k == "programmable wave":
                w.add(p, pos, k, "musicProgWave", f"16-byte programmable wave (32 4-bit samples) of {of}, for Game Boy channel 3.", p + 16, ("CgbSound",), w.name(owner(pos)))
            else:
                w.add(p, pos, k, "musicKeySplitTable", f"m4a key split table of {of}: one voice number per key.", None, read, w.name(owner(pos)))


ANIM = re.compile(r"^\s*gfx_anim_(\w+)\s*(.*)$")
ARG = re.compile(r"(\w+)=([\w+]+)")


def gfx_anims(w: Walker) -> None:
    """The graphics animation scripts (bn6f/include/bytecode/gfx_anim_script.inc): a 12-byte command, then 8-byte
    {pointer, delay} frames up to a loop, jump or end. LoadGFXAnim reads the command, ProcessGFXAnims the frames."""
    s = elf()
    readers = ("LoadGFXAnim", "ProcessGFXAnims")
    for p in sorted((BN6F / "maps").rglob("*.s")) + sorted((BN6F / "data").glob("*.s")) + sorted((BN6F / "asm").glob("*.s")):
        place = p.parent.name if "maps" in p.parts else ""
        label, addr, cmd, args, frames, at = "", None, "", {}, [], 0
        for raw in p.read_text(errors="replace").splitlines() + ["end:"]:
            line = raw.split("//")[0]
            m = ANIM.match(line)
            d = re.match(r"^(\w+):", line)
            if (d or (m and m[1] in ("pal_copy", "4bit_tile_copy", "8bit_tile_copy", "manual_pal_transform", "play_sound"))) and frames:
                emit_anim(w, label, cmd, args, frames, place, readers, s)
                frames = []
            if d:
                label, addr = d[1], s.get(d[1])
                at, cmd = addr or 0, ""
                continue
            if not m or addr is None:
                if line.strip() and not m:
                    addr = None if not re.match(r"\s*$", line) else addr
                continue
            a = dict(ARG.findall(m[2]))
            if m[1] == "data_ptr":
                frames.append((at, a.get("ptr", ""), int(a.get("delay", "0"), 0), cmd and label))
                at += 8
            elif m[1] == "data" or m[1].startswith("data_"):
                at += 8
            elif m[1] in ("loop", "end"):
                at += 4
            elif m[1] == "jump":
                at += 8
            else:
                cmd, args = m[1], a
                if "gfx_src" in a and a["gfx_src"] in s:
                    n = int(a.get("num_tiles", "0"), 0)
                    w.add(s[a["gfx_src"]], at, "tile source", f"gfxAnimTiles{place}", f"Tile graphics that the animation script {label}"
                          + (f" of {place}" if place else "") + f" copies {n} tiles at a time from, by the tile numbers in its frames.", None, readers, label)
                at += 12


def emit_anim(w: Walker, label: str, cmd: str, args: dict[str, str], frames: list, place: str, readers: tuple[str, ...], s: dict[str, int]) -> None:
    n = len(frames)
    where = f" in {place}'s map graphics" if place else ""
    for i, (pos, ptr, delay, _) in enumerate(frames):
        if ptr not in s:
            continue
        a = s[ptr]
        if cmd == "pal_copy":
            size = int(args["size"], 0)
            readers = ("sprite_QueueAnimFrameGfxUpload_8001C44", "ProcessGFXAnims")
            w.add(a, pos, "palette frame", f"palAnimFrame{place}", f"Palette animation frame {i + 1} of {n} of the script {label}{where}: 0x{size:X} bytes of "
                  f"15-bit colours copied to {args['dest']} and shown for {delay} frames.", a + size, readers, label)
        elif cmd in ("4bit_tile_copy", "8bit_tile_copy"):
            tiles = int(args["num_tiles"], 0)
            readers = ("gfx_renderAnimTileSheet_8001C94" if cmd[0] == "4" else "buildGFXAnimFrame_8001CFC", "ProcessGFXAnims")
            w.add(a, pos, "tile number frame", f"tileAnimFrame{place}", f"Tile animation frame {i + 1} of {n} of the script {label}{where}: {tiles} halfword tile "
                  f"numbers into {args['gfx_src']}, copied to {args['gfx_dest']} and shown for {delay} frames.", a + 2 * tiles, readers, label)


def voice_tables(w: Walker) -> None:
    """A run of words that are all voice groups the songs use (or 0): the list of voice groups by number that the sound
    tools emit. No code points at it; it only repeats what the song headers say, so its pointers are followed too."""
    vg = {a for a, us in w.uses.items() if any(u.role in ("voice group", "sub voice group") for u in us)}
    lo = min(vg) & ~3
    a = lo - 0x4000
    while a < lo + 0x4000:
        n, b = 0, a
        while w.u32(b) in vg or (n and w.u32(b) == 0 and w.u32(b + 4) in vg | {0}):
            n += w.u32(b) in vg
            b += 4
        if n >= 8:
            for q in range(a, b, 4):
                v = w.u32(q)
                if v in vg:
                    u = w.uses[v][0]
                    w.uses[v].append(Use(q, u.role, u.stem, u.text, None, u.readers, w.name(owner(q)) + " (a list of voice groups)"))
            a = b
        else:
            a += 4


CATS = {0: "battleSprite", 4: "virusBattleSprite", 8: "naviBattleSprite", 0xC: "spriteCat0C", 0x10: "spriteCat10", 0x14: "spriteCat14", 0x18: "npcSprite",
        0x1C: "objSprite", 0x20: "mugshotSprite", 0x24: "guiSprite"}


def leftovers(w: Walker) -> None:
    """The block from LibInfoText_aSramV113_0 to off_81CA450's end: songs, song headers and pointer tables that nothing uses,
    between copies of the library strings. Nothing outside points into it (test: tools/test_data_walk.py), so the tracks
    in it are unused; its voice group pointers do not lead to voice groups but into samples and tracks."""
    s = elf()
    lo, hi = s["LibInfoText_aSramV113_0"], next_symbol(s["off_81CA450"])
    k, a = 0, (lo + 3) & ~3
    while a < hi - 8:
        n, vg = w.u32(a) & 0xFF, w.u32(a + 4)
        tracks = [w.u32(a + 8 + 4 * t) for t in range(n)] if 1 <= n <= 16 else []
        if w.u32(a) & 0xFF00FF00 == 0 and tracks and 0x0814F000 <= vg < lo and all(lo <= t < a for t in tracks):
            for t, q in enumerate(tracks):
                track(w, q, a + 8 + 4 * t, UNUSED + k, t + 1, f"unused song {k} left in the ROM (header at 0x{a:08X}, nothing points at it)", n, set(), w.name(owner(a)))
            w.stale[a + 4] = f"the voice group pointer of unused song {k} left in the ROM (header at 0x{a:08X}, nothing points at it)"
            k, a = k + 1, a + 8 + 4 * n
        else:
            a += 4
    a = (lo + 3) & ~3
    while a < hi:
        b = a
        while b < hi and (0x0814F000 <= w.u32(b) < 0x081CA500 or (b > a and w.u32(b) == 0)):
            b += 4
        if b - a >= 16:
            for q in range(a, b, 4):
                w.stale.setdefault(q, "a pointer table among the unused sound data left in the ROM (nothing points at it)")
        a = max(b, a + 4)


def chance(w: Walker) -> None:
    """Labels the disassembler made from bytes that only look like a pointer: every pointer to the label is inside a sample,
    a track's notes, or the unused leftovers, and the label is inside another record."""
    import numpy as np
    addrs = all_symbols()[0]
    spans = sorted({(a, u.end, u.role, w.name(a)) for a, us in w.uses.items() for u in us if u.end and u.role in ("wave data", "track")} | set(w.spans))
    starts = [x[0] for x in spans]

    def inside(p: int) -> tuple | None:
        i = bisect.bisect_right(starts, p) - 1
        while i >= 0 and p - starts[i] < 0x20000:
            if spans[i][0] < p < spans[i][1]:
                return spans[i]
            i -= 1
        return None
    want = np.array([a for a in addrs if a not in w.uses and 0x0814F000 <= a < 0x081CB000], dtype=np.uint32)
    found: dict[int, list[int]] = collections.defaultdict(list)
    for off in range(4):
        v = np.frombuffer(w.rom, dtype="<u4", count=(len(w.rom) - off) // 4, offset=off)
        for i in np.nonzero(np.isin(v, want))[0]:
            found[int(v[i])].append(BASE + off + 4 * int(i))
    for a, places in found.items():
        home = inside(a)
        if not home:
            continue
        why = [w.stale.get(p) or ((f"bytes of the {x[2]} {x[3]}") if (x := inside(p)) else None) for p in places]
        if all(why):
            for p, y in zip(places, why):
                w.add(a, p, "no label", "", f"Not a real label: an address inside the {home[2]} {home[3]} (at +0x{a - home[0]:X}). What points at it is {y}.", None,
                      (), w.name(owner(p)))


def sprites(w: Walker) -> None:
    """sprite_load: SpritePointersList[category offset] -> list by sprite index; bit 31 marks LZ77 data."""
    root = elf()["SpritePointersList"]
    for cat, stem in CATS.items():
        t = w.u32(root + cat)
        for i in range((next_symbol(t) - t) // 4):
            v = w.u32(t + 4 * i)
            a = v & 0x7FFFFFFF
            if not w.inrom(a):
                break
            w.add(a, t + 4 * i, "sprite", f"{stem}_{i:02X}", f"Sprite 0x{i:02X} of category offset 0x{cat:02X} in SpritePointersList ({w.name(t)})"
                  + (", LZ77 compressed" if v >> 31 else "") + ": frames, tiles, palettes and object layouts that sprite_load reads.", None, ("sprite_load",), w.name(t))


def chips(w: Walker) -> None:
    """ChipData (bn6f/include/rom_structs/ChipData.inc), 0x2C bytes by chip id: icon +0x20, picture +0x24, palette +0x28."""
    t = next(a for n, a in elf().items() if n.startswith("ChipDataArr"))
    for i in range((next_symbol(t) - t) // 0x2C):
        for off, role, stem, what, size in ((0x20, "chip icon", "chipIcon", "icon (16x16, 4 bits per pixel)", 0x80),
                                            (0x24, "chip picture", "chipPicture", "picture tiles", None), (0x28, "chip palette", "chipPalette", "picture palette", 0x20)):
            a = w.u32(t + 0x2C * i + off) & 0x7FFFFFFF
            if w.inrom(a):
                w.add(a, t + 0x2C * i + off, role, f"{stem}_{i:03X}", f"Battle chip 0x{i:03X}: {what}, ChipData field at +0x{off:X}.",
                      a + size if size else None, ("getChip8021DA8",), w.name(t))


def mystery(w: Walker) -> None:
    """mysteryData_processMapGroups_809F9DC: {map group, maps} until 1; maps: one block pointer per map until 0; block:
    12-byte entries {type, ?, flag, placements, contents} until type 0; both are 8-byte weighted lists until 0
    (mysteryData_rollPlacementAndContents_809FA68). GoldMysteryDataEntries: {id, contents, weight} until 0."""
    s = elf()
    proc, roll = "mysteryData_processMapGroups_809F9DC", "mysteryData_rollPlacementAndContents_809FA68"

    def listing(a: int) -> int:
        n = 0
        while w.u8(a + 8 * n) and n < 64:
            n += 1
        return n
    g = s["InternetMysteryDataMapGroupEntries"]
    while w.u32(g) != 1:
        gid, maps = w.u32(g), w.u32(g + 4)
        if gid and w.inrom(maps):
            k = 0
            while w.u32(maps + 4 * k):
                k += 1
            w.add(maps, g + 4, "mystery data map list", f"mysteryDataMaps_group{gid:02X}", f"Mystery data of map group 0x{gid:02X}: one pointer per map number "
                  "to that map's entries, ended by 0.", maps + 4 * k + 4, (proc,), "InternetMysteryDataMapGroupEntries")
            for m in range(k):
                b = w.u32(maps + 4 * m)
                tag, e, n = f"0x{gid:02X}:0x{m:02X}", b, 0
                while w.u8(e):
                    e, n = e + 12, n + 1
                w.add(b, maps + 4 * m, "mystery data entries", f"mysteryDataEntries_map{gid:02X}_{m:02X}", f"Mystery data entries of map {tag}: {n} records of 12 bytes "
                      "(type, event flag, placement list, contents list), ended by a 0 type.", e + 4 if next_symbol(b) == e + 4 else e + 1, (proc,), w.name(maps))
                for i in range(n):
                    r = b + 12 * i
                    for off, role, what in ((4, "mystery data placements", "placement"), (8, "mystery data contents", "contents")):
                        q = w.u32(r + off)
                        if w.inrom(q):
                            c = listing(q)
                            body = ("8 bytes each: id, weight, three halfwords" if off == 4 else "8 bytes each: kind, weight, what it gives")
                            w.add(q, r + off, role, f"mysteryData{what.capitalize()}_map{gid:02X}_{m:02X}_{i}", f"Weighted {what} list of entry {i} (type {w.u8(r)}, flag "
                                  f"0x{w.u16(r + 2):X}) of map {tag}'s mystery data: {c} rows, {body}, ended by 0.", q + 8 * c + 1, (roll,), w.name(b))
        g += 8
    e = s["GoldMysteryDataEntries"]
    while w.u32(e):
        q = w.u32(e + 4)
        c = listing(q)
        w.add(q, e + 4, "mystery data contents", f"goldMysteryDataContents_{w.u32(e):03X}", f"Weighted contents list of the gold mystery data entry of map 0x{w.u32(e) & 0xFF:02X}:0x{w.u32(e) >> 8:02X}: "
              f"{c} rows of 8 bytes (kind, weight, what it gives), ended by 0.", q + 8 * c + 1, ("goldMysteryData_GetEntryDataIfIdMatches_809FE44",), "GoldMysteryDataEntries")
        e += 12


NAVIS = ("MegaMan", "HeatMan", "ElecMan", "SlashMan", "EraseMan", "ChargeMan", "SpoutMan", "TomahawkMan", "TenguMan", "GroundMan", "DustMan", "ProtoMan")


def navi_effects(w: Walker) -> None:
    """pet_reloadCurNaviEffects: pt_8121200[navi] -> {list} -> [value - base] -> {handler offset, argument} pairs until -1."""
    s = elf()
    t, rd = s["pt_8121200"], ("pet_reloadCurNaviEffects", "battle_getCurNaviTableEntry")
    for n in range((next_symbol(t) - t) // 4):
        p = w.u32(t + 4 * n)
        w.add(p, t + 4 * n, "navi effect table pointer", f"naviEffectTablePtr_navi{n:02X}", f"Holder of the effect table pointer of PET navi 0x{n:X}.", p + 4, rd, "pt_8121200")
        q = w.u32(p)
        k = (next_symbol(q) - q) // 4
        w.add(q, p, "navi effect table", f"naviEffectTable_navi{n:02X}", f"Effect table of PET navi 0x{n:X}: {k} pointers to effect lists, indexed by the navi's current value minus its base "
              "(byte_81211B4).", q + 4 * k, rd, w.name(p))
        for i in range(k):
            a = b = w.u32(q + 4 * i)
            if not w.inrom(a):
                break
            while w.u32(b) != 0xFFFFFFFF and b - a < 0x100:
                b += 8
            w.add(a, q + 4 * i, "navi effect list", f"naviEffects_navi{n:02X}_{i:02d}", f"Effect list {i} of PET navi 0x{n:X}: {(b - a) // 8} pairs of a handler offset into off_81211D0 and "
                  "its argument, ended by -1; pet_reloadCurNaviEffects applies them.", b + 4, rd, w.name(q))


def banners(w: Walker) -> None:
    """battle_dispatchKindEffect_801E792: battleBannerTable_801EF84[kind] -> {halfword 0 for word_2036842, handler byte 2, then up to 20
    pointers to 0x40-byte tile columns, cut short by byte_801FDC0}; battle_queueScoreAndTiles_801E838 queues each column's
    upper and lower 8x8 tile. submenu_refreshChipListLine enters the same table at +0x50 (pt_801EFD4)."""
    s = elf()
    t, stop = s["battleBannerTable_801EF84"], s["byte_801FDC0"]
    readers = ("battle_dispatchKindEffect_801E792", "battle_queueScoreAndTiles_801E838")
    n = (min(w.u32(t + 4 * i) for i in range(20)) - t) // 4
    for pool in ("off_801E928", "off_801EB4C"):
        w.add(t, s[pool], "banner table", "battleBannerTable", f"Table of {n} battle banner records by kind: a message or panel drawn from up to 20 tile columns.", None, readers, pool)
    for i in range(n):
        r = w.u32(t + 4 * i)
        q, cols = r + 4, []
        while len(cols) < 20 and w.u32(q) != stop:
            cols.append(q)
            q += 4
        mode = w.u8(r + 2)
        if w.u32(q) == stop:
            q += 4
        w.add(r, t + 4 * i, "banner record", f"battleBanner_{i:02X}", f"Battle banner record of kind 0x{i:02X}: halfword 0x{w.u16(r):X} for the banner's state, handler {mode}, "
              f"then {len(cols)} pointers to 8x16 tile columns" + (", ended by byte_801FDC0." if len(cols) < 20 else "."), q + (4 if mode == 1 else 0), readers, w.name(owner(t + 4 * i)))
        for c in cols:
            a = w.u32(c)
            if w.inrom(a):
                w.add(a, c, "banner tile column", "battleBannerTiles", f"One 8x16 tile column (0x40 bytes: upper and lower 8x8 tile, 4 bits per pixel) of battle banners, first of kind 0x{i:02X}.",
                      a + 0x40, readers, w.name(r))


def lz_end(w: Walker, a: int) -> int | None:
    """Where the LZ77 data (BIOS type 0x10) at A stops, or None when it is not that."""
    if not w.inrom(a + 4) or w.u8(a) != 0x10:
        return None
    want, p, out = w.u32(a) >> 8, a + 4, 0
    if not 0 < want <= 0x40000:
        return None
    while out < want:
        if not w.inrom(p + 17):
            return None
        flags, p = w.u8(p), p + 1
        for bit in range(7, -1, -1):
            if out >= want:
                break
            if flags >> bit & 1:
                if ((w.u8(p) & 0xF) << 8 | w.u8(p + 1)) + 1 > out:      # it would copy from before the start
                    return None
                out += (w.u8(p) >> 4) + 3
                p += 2
            else:
                out += 1
                p += 1
    return p


def where_to(a: int) -> str:
    """A transfer's destination in words."""
    n = all_symbols()[1].get(a)
    if 0x03001960 <= a < 0x03001B60:       # copied to palette RAM 0x05000000 as one 0x200-byte block (asm00_0.s)
        return f"BG palette {(a - 0x03001960) // 0x20} of the palette buffer"
    for lo, hi, what in ((0x05000000, 0x05000400, "palette RAM"), (0x06000000, 0x06010000, "BG VRAM"), (0x06010000, 0x06018000, "OBJ VRAM"), (0x07000000, 0x07000400, "OAM")):
        if lo <= a < hi:
            return f"{what} 0x{a:08X}"
    return n[0] if n else f"0x{a:08X}"


def transfer_list(w: Walker, a: int, fn: str, via: str, pos: int) -> None:
    """{source (bit 31: LZ77), destination, size or buffer} until a 0 source: QueueGFXTransfersInList and decompAndCopyData."""
    e, n = a, 0
    while w.inrom(e) and w.u32(e) and n < 64:
        src, dst, size = w.u32(e), w.u32(e + 4), w.u32(e + 8)
        q = src & 0x7FFFFFFF
        if not (w.inrom(q) or 0x02000000 <= q < 0x04000000) or not (dst == 0 or 0x02000000 <= dst < 0x08000000):
            return                                       # not this format
        e, n = e + 12, n + 1
    if not n or w.u32(e):
        return
    w.add(a, pos, "transfer list", "gfxTransferList", f"Graphics transfer list of {fn}: {n} entries (source, destination, size; bit 31 of the source marks LZ77 data), ended by 0.",
          e + 4, (via,), w.name(owner(pos)))
    for i in range(n):
        src, dst, size = (w.u32(a + 12 * i + 4 * k) for k in range(3))
        q = src & 0x7FFFFFFF
        if not w.inrom(q):
            continue
        if src >> 31:
            stop, what = lz_end(w, q), f"LZ77 data that unpacks to 0x{w.u32(q) >> 8:X} bytes in {where_to(size)}" + (f", then is copied to {where_to(dst)}" if dst else "")
        else:
            stop, what = q + size, f"0x{size:X} bytes copied to {where_to(dst)}"
        w.add(q, a + 12 * i, "graphics source", "gfxData", f"Graphics data: {what}, by entry {i} of the transfer list {w.name(a)} of {fn}.", stop, (via,), w.name(a))


def bg_anim_data(w: Walker, a: int, fn: str, via: str, pos: int) -> None:
    """BGAnimData (rom_structs/BGAnimData.inc), as LoadBGAnimData reads it: palette, graphics and tilemap, each source,
    destination (and size); the sources start with their own small header, then LZ77 data."""
    w.add(a, pos, "background load record", "bgAnimData", f"Animated background load record of {fn}: palette, graphics and tilemap sources and destinations for LoadBGAnimData.",
          a + 0x1C, (via,), w.name(owner(pos)))
    for off, role, stem, what in ((0x10, "background palette", "bgPalette", "palette (a 4-byte header, then colours)"), (0, "background graphics", "bgTiles", "tiles (size, offset, then LZ77 data)"),
                                  (8, "background tilemap", "bgTilemap", "tilemap (a 12-byte header, then LZ77 data)")):
        q = w.u32(a + off)
        if w.inrom(q):
            stop = q + 4 + w.u32(a + 0x18) if off == 0x10 else lz_end(w, q + w.u32(q + 4)) if off == 0 else lz_end(w, q + 0xC)
            w.add(q, a + off, role, stem, f"Background {what} of the load record {w.name(a)}, used by {fn}.", stop, (via,), w.name(a))


def raw_copy(w: Walker, a: int, fn: str, via: str, pos: int, dst: int | None, size: int | None, table: str = "") -> None:
    if size is None or not 0 < size <= 0x10000:
        return
    w.add(a, pos, "graphics source" if "Queue" in via else "copied data", "gfxData" if "Queue" in via else "copiedData",
          f"0x{size:X} bytes that {fn} copies" + (f" to {where_to(dst)}" if dst else "") + (f", picked from the table {table} by index" if table else "") + f" with {via}.",
          a + size, (via, fn), w.name(owner(pos)))


COPIES = {"QueueEightWordAlignedGFXTransfer", "QueueWordAlignedGFXTransfer", "QueueHwordAlignedGFXTransfer", "QueueByteAlignedGFXTransfer", "CopyWords", "CopyByEightWords", "CopyBytes", "CopyHalfwords"}
WORKING_REG = re.compile(r"^(\w+)\s+(r\d+)\b")


def code_loads(w: Walker) -> None:
    """Labels that code loads from a literal pool, or from a pointer table it loads that way, and hands to a routine whose
    arguments say what they are: transfer lists, copies with a known size, LZ77 data, background records, script lists.
    Straight-line code only: every label, call and branch target forgets what the registers held."""
    s = elf()
    for p in sorted((BN6F / "asm").glob("*.s")) + sorted((BN6F / "data").glob("*.s")) + sorted((BN6F / "maps").rglob("*.s")):
        lines = [x.split("//")[0].strip() for x in p.read_text(errors="replace").splitlines()]
        pool: dict[str, str] = {}
        label = ""
        for x in lines:
            if m := re.match(r"^(\w+)::?", x):
                label = m[1]
            elif m := re.match(r"^\.word\s+(\S+)$", x):
                pool.setdefault(label, m[1])
                label = ""
            elif x:
                label = ""
        fn, local = "", False
        regs: dict[str, tuple] = {}
        for x in lines:
            if m := re.match(r"^thumb_func_start\s+(\w+)", x):
                fn, regs, local = m[1], {}, False
                continue
            if x.startswith("thumb_local_start"):
                local, regs = True, {}
                continue
            if m := re.match(r"^(\w+)::?", x):
                if local:
                    fn, local = m[1], False
                regs = {}
                continue
            if m := re.match(r"^ldr\s+(r\d+),\s*(\w+)$", x):
                v = pool.get(m[2], "")
                if re.fullmatch(r"(?:0x[0-9A-Fa-f]+|\d+)", v):
                    regs[m[1]] = ("n", int(v, 0))
                elif v in s and m[2] in s:
                    regs[m[1]] = ("a", s[v], s[m[2]])
                else:
                    regs.pop(m[1], None)
                continue
            if m := re.match(r"^mov\s+(r\d+),\s*#(0x[0-9A-Fa-f]+|\d+)$", x):
                regs[m[1]] = ("n", int(m[2], 0))
                continue
            if m := re.match(r"^mov\s+(r\d+),\s*(r\d+)$", x):
                regs[m[1]] = regs.get(m[2], ("?",))
                continue
            if m := re.match(r"^ldr\s+(r\d+),\s*\[(r\d+),\s*(r\d+)\]$", x):
                b = regs.get(m[2], ("?",))
                b = b if b[0] == "a" else regs.get(m[3], ("?",))
                regs[m[1]] = ("e", b[1]) if b[0] == "a" else ("?",)
                continue
            if m := re.match(r"^bl\s+(\w+)", x):
                call(w, m[1], fn, regs)
                regs = {k: v for k, v in regs.items() if k not in ("r0", "r1", "r2", "r3")}
                continue
            if re.match(r"^(b\w*|pop|bx)\s", x) and not re.match(r"^bic", x):
                if re.match(r"^(b |pop|bx)", x):
                    regs = {}
                continue
            if m := WORKING_REG.match(x):
                if not m[1].startswith(("str", "cmp", "tst", "push")):
                    regs.pop(m[2], None)


def call(w: Walker, to: str, fn: str, regs: dict[str, tuple]) -> None:
    v = regs.get("r0", ("?",))
    if v[0] not in "ae":
        return
    if v[0] == "a":
        targets = [(v[2], v[1])]
        table = ""
    else:
        t = v[1]
        targets = [(t + 4 * i, w.u32(t + 4 * i) & 0x7FFFFFFF) for i in range((next_symbol(t) - t) // 4)] if w.inrom(t) and t % 4 == 0 else []
        table = w.name(t)
    targets = [(p, a) for p, a in targets if w.inrom(a)]
    num = {r: x[1] for r, x in regs.items() if x[0] == "n" or x[0] == "a"}
    for pos, a in targets:
        if to in ("QueueGFXTransfersInList", "decompAndCopyData"):
            transfer_list(w, a, fn, to, pos)
        elif to in COPIES:
            raw_copy(w, a, fn, to, pos, num.get("r1"), num.get("r2") if regs.get("r2", ("?",))[0] == "n" else None, table)
        elif to == "SWI_LZ77UnCompReadNormalWrite8bit" and (e := lz_end(w, a)):
            w.add(a, pos, "graphics source", "lzData", f"LZ77 data that {fn} unpacks" + (f" to {where_to(num['r1'])}" if "r1" in num else "") + f": 0x{w.u32(a) >> 8:X} bytes."
                  + (f" Picked from the table {table} by index." if table else ""), e, (fn,), w.name(owner(pos)))
        elif to == "LoadBGAnimData":
            bg_anim_data(w, a, fn, to, pos)


def panel_animations(w: Walker) -> None:
    """stepPanelTileAnimations_800C192: off_800C1DC -> {counter index, frame count, timer index, pad, destination, {source,
    delay} per frame}, 0x20 bytes per frame."""
    t, rd = elf()["off_800C1DC"], ("stepPanelTileAnimations_800C192",)
    i = 0
    while w.inrom(r := w.u32(t + 4 * i)):
        n = w.u8(r + 1)
        for k in range(n):
            a = w.u32(r + 8 + 8 * k)
            w.add(a, r + 8 + 8 * k, "panel palette frame", "panelPalAnimFrame", f"Frame {k + 1} of {n} of battle panel palette animation {i}: 16 colours copied to {where_to(w.u32(r + 4))}, "
                  f"shown for {w.u32(r + 12 + 8 * k)} ticks.", a + 0x20, rd, w.name(r))
        i += 1


def text_archives(w: Walker) -> None:
    """The compressed text archives of a map: chatbox_selectCompTextByMap_8040730 takes table[world][map group][map][message slot]
    (first pair) or table[world][map group][message slot] (second), chatbox_selectCompTextByMap_8040794 its own pair by index."""
    s = elf()

    def leaf(row: int, tag: str, what: str, reader: str) -> None:
        for i in range((next_symbol(row) - row) // 4):
            v = w.u32(row + 4 * i)
            a = v & 0x7FFFFFFF
            if not w.inrom(a):
                continue
            w.add(a, row + 4 * i, "compressed text archive", f"compText_{tag}_{i}", f"LZ77 text archive {i} of {what}.", lz_end(w, a), (reader, "chatbox_uncompMapTextArchives_803FD08"), w.name(row))
    one, two = "chatbox_selectCompTextByMap_8040730", "chatbox_selectCompTextByMap_8040794"
    for root, first, maps, what, reader in (("off_realWorld_8044470", 0, True, "map 0x{g:02X}:0x{m:02X}, by message slot", one), ("off_internet_80444C4", 0x80, True, "map 0x{g:02X}:0x{m:02X}, by message slot", one),
                                            ("off_realWorld_80444A8", 0, False, "map group 0x{g:02X}, by message slot", one), ("off_internet_804457C", 0x80, False, "map group 0x{g:02X}, by message slot", one),
                                            ("inRealWorld_8044520", 0, False, "map group 0x{g:02X}, by map", two), ("inInternet_8044520", 0x80, False, "map group 0x{g:02X}, by map", two)):
        t = s[root]
        for g in range((next_symbol(t) - t) // 4):
            r = w.u32(t + 4 * g)
            if not w.inrom(r):
                continue
            if not maps:
                leaf(r, f"group{g + first:02X}", what.format(g=g + first), reader)
                continue
            for m in range((next_symbol(r) - r) // 4):
                q = w.u32(r + 4 * m)
                if w.inrom(q):
                    leaf(q, f"map{g + first:02X}_{m:02X}", what.format(g=g + first, m=m), reader)


def coord_events(w: Walker) -> None:
    """decompressCoordEventData_8030aa4: table[internet][map group][map number] -> four offsets, then LZ77 data that holds
    the map's coordinate event tables."""
    for root, net in (("pt_8033530", 0), ("pt_803354C", 0x80)):
        t = elf()[root]
        for g in range((next_symbol(t) - t) // 4):
            m = w.u32(t + 4 * g)
            if not w.inrom(m):
                continue
            w.add(m, t + 4 * g, "coordinate event table", f"mapCoordEvents_group{g + net:02X}", f"Coordinate event data of map group 0x{g + net:02X}: one pointer per map number.", None,
                  ("decompressCoordEventData_8030aa4",), root)
            for k in range((next_symbol(m) - m) // 4):
                a = w.u32(m + 4 * k)
                if w.inrom(a):
                    w.add(a, m + 4 * k, "coordinate event data", f"mapCoordEventData_{g + net:02X}_{k:02X}", f"Coordinate event data of map 0x{g + net:02X}:0x{k:02X}: four table offsets, then LZ77 data "
                          "unpacked to DecompBuf_2027A00.", lz_end(w, a + 0x10), ("decompressCoordEventData_8030aa4",), w.name(m))


def map_backgrounds(w: Walker) -> None:
    """MapBGDescriptor {tileset, palette, tilemap}, 12 bytes by map number, per map group (asm03_0.s, camera setup)."""
    s = elf()
    for root, net in (("realWorldMapBgDescriptors_80329A8", 0), ("internetMapBgDescriptors_80329C4", 0x80)):
        t = s[root]
        for g in range((next_symbol(t) - t) // 4):
            d = w.u32(t + 4 * g)
            if not w.inrom(d):
                continue
            for m in range((next_symbol(d) - d) // 12):
                for off, role in ((0, "tileset"), (4, "palette"), (8, "tilemap")):
                    a = w.u32(d + 12 * m + off) & 0x7FFFFFFF
                    if w.inrom(a):
                        w.add(a, d + 12 * m + off, f"map {role}", f"map{role.capitalize()}_{g + net:02X}_{m:02X}", f"Background {role} of map 0x{g + net:02X}:0x{m:02X}, from the map's "
                              "background descriptor.", None, ("initMapTilesState_803037c",), w.name(d))


SCRIPT_ARGS = (   # macro pattern, role, stem, reader, how it is used
    (r"cs_run_cutscene_camera_script", "cutscene camera script", "cameraScript", "CutsceneCmd_run_or_stop_cutscene_camera_script", "run by the cutscene"),
    (r"ms_start_cutscene", "cutscene script", "cutsceneScript", "MapScriptCmd_start_cutscene", "started by the map script"),
    (r"cs_set_cutscene_skip_script", "cutscene script", "cutsceneSkipScript", "CutsceneCmd_set_cutscene_skip_script", "the skip script (what runs when the player skips) of"),
    (r"cs_spawn_cutscene_process", "cutscene script", "cutsceneProcessScript", "CutsceneCmd_spawn_cutscene_process", "run as a second process by"),
    (r"cs_(?:jump|coordinate|if_in|switch)\w*", "cutscene script", "cutsceneBranch", "MapScriptCutsceneCmd_jump", "a branch target of"),
    (r"ms_(?:jump|coordinate)\w*", "map script", "mapScriptBranch", "MapScriptCutsceneCmd_jump", "a branch target of"),
    (r"cs_warp_cmd_8038040_\d", "warp record", "cutsceneWarp", "CutsceneCmd_warp_cmd_8038040", "the warp destination record of a warp in"),
    (r"cs_decomp_text_archive", "compressed text archive", "compTextArchive", "CutsceneCmd_decomp_text_archive", "the LZ77 text archive decompressed by"),
    (r"[cm]s_load_gfx_anim", "graphics animation script", "gfxAnimScript", "MapScriptCutsceneCmd_load_gfx_anim", "loaded by"),
)
MACRO = re.compile(r"^\s+((?:cs|ccs|ms|gfx_anim)_\w+)\b(.*)$")


@functools.lru_cache(None)
def macro_lines() -> tuple[list[tuple[str, str, dict[str, str]]], dict[str, list[tuple[str, dict[str, str]]]]]:
    """(owner label, macro, arguments) of every script command in bn6f, and each label's own commands."""
    out, body = [], collections.defaultdict(list)
    for p in sorted((BN6F / "maps").rglob("*.s")) + sorted((BN6F / "data").glob("*.s")) + sorted((BN6F / "asm").glob("*.s")):
        label = ""
        for raw in p.read_text(errors="replace").splitlines():
            line = raw.split("//")[0]
            if d := re.match(r"^(\w+):", line):
                label = d[1]
            elif m := MACRO.match(line):
                a = dict(re.findall(r"(\w+)=([\w+|]+)", m[2]))
                out.append((label, m[1], a))
                body[label].append((m[1], a))
    return out, body


def scripts(w: Walker) -> None:
    """Labels that a cutscene, camera or map script command names (bn6f/include/bytecode). The command's macro says what
    the pointer is; its place in the ROM is found inside the command's own script."""
    s = elf()
    lines, body = macro_lines()
    hits: dict[tuple[str, str], list[tuple]] = collections.defaultdict(list)
    for label, macro, args in lines:
        for v in args.values():
            t = v.split("+")[0]
            if t in s and w.inrom(s[t]):
                spec = next((x for x in SCRIPT_ARGS if re.fullmatch(x[0], macro)), None)
                hits[label, t].append((macro, spec))
    for (label, t), uses in hits.items():
        if label not in s:
            continue
        lo, hi = s[label], next_symbol(s[label])
        want = struct.pack("<I", s[t]), struct.pack("<I", s[t] | 0x80000000)
        blob = w.rom[lo - BASE:hi - BASE]
        pos = [lo + i for i in range(len(blob) - 3) if blob[i:i + 4] in want]
        if len(pos) != len(uses):
            continue
        for q, (macro, spec) in zip(pos, uses):
            if spec:
                _, role, stem, reader, how = spec
                cmds = [re.sub(r"^(?:cs|ccs|ms|gfx_anim)_", "", c) for c, _ in body.get(t, [])]
                shown = ", ".join(f"{c} x{len(list(g))}" if 0 else c for c, g in itertools.groupby(cmds))
                texts = sorted({a.split("+")[0] for _, args in body.get(t, []) for a in args.values() if re.match(r"(?:Comp)?Text", a)})
                w.add(s[t], q, role, stem, f"{role[0].upper()}{role[1:]}, {how} {label}." + (f" Commands: {shown[:260]}{'...' if len(shown) > 260 else ''}." if cmds else "")
                      + (f" Text: {', '.join(texts[:3])}." if texts else ""), None, (reader,), label)


def script_ends(w: Walker) -> None:
    """`end_X` labels: the disassembly's marker right after script X, whose last command ends or leaves the script."""
    s = elf()
    for p in sorted((BN6F / "data").glob("*.s")):
        label, last = "", ""
        for raw in p.read_text(errors="replace").splitlines():
            line = raw.split("//")[0]
            if d := re.match(r"^(\w+):", line):
                name = d[1]
                if name.startswith("end_") and name in s and re.search(r"_(?:end|jump|halt|loop)\w*$", last):
                    w.fmt = "script_ends"
                    w.ends_[s[name]] = (name, label, last)
                else:
                    label = name
                last = ""
            elif m := MACRO.match(line):
                last = m[1]


FORMATS = {"encounters": encounters, "battle_lists": battle_lists, "music": music, "voice_tables": voice_tables, "leftovers": leftovers, "chance": chance, "gfx_anims": gfx_anims, "sprites": sprites,
           "chips": chips, "mystery": mystery, "navi_effects": navi_effects, "banners": banners, "panel_animations": panel_animations, "coord_events": coord_events, "text_archives": text_archives, "code_loads": code_loads, "map_backgrounds": map_backgrounds, "scripts": scripts, "script_ends": script_ends}


# ── the check ─────────────────────────────────────────────────────────────────────────────────────────────

def next_symbol(a: int) -> int:
    addrs = all_symbols()[0]
    k = bisect.bisect_right(addrs, a)
    return addrs[k] if k < len(addrs) else BASE + 0x800000


def owner(a: int) -> int:
    addrs = all_symbols()[0]
    return addrs[bisect.bisect_right(addrs, a) - 1]


@functools.lru_cache(None)
def walk() -> Walker:
    rom = (BN6F / "bn6f.gba").read_bytes()
    w = Walker(rom, all_symbols()[1])
    for name, f in FORMATS.items():
        w.fmt = name
        f(w)
    return w


@functools.lru_cache(None)
def pointers() -> dict[int, list[int]]:
    """Every position of the ROM (aligned or not) that holds the address of a symbol the walks reached."""
    import numpy as np
    w = walk()
    want = np.array(sorted(w.uses), dtype=np.uint32)
    out: dict[int, list[int]] = collections.defaultdict(list)
    for off in range(4):
        n = (len(w.rom) - off) // 4
        v = np.frombuffer(w.rom, dtype="<u4", count=n, offset=off) & 0x7FFFFFFF     # bit 31: LZ77 data
        idx = np.nonzero(np.isin(v, want))[0]
        for i in idx:
            out[int(v[i])].append(BASE + off + 4 * int(i))
    return out


# a label of these roles marks the start of one record; more unlabelled records may follow it before the next symbol
SAME = {"copied data": "graphics source", "palette frame": "graphics source", "chip palette": "graphics source", "chip picture": "graphics source"}   # a source of bytes to copy
LEADING = {"copied data", "graphics source", "banner tile column", "banner record", "palette frame", "tile number frame", "track", "enemy setup"}


def verdict(addr: int) -> str | None:
    """None when the label at ADDR is explained, else why not."""
    w = walk()
    uses = w.uses.get(addr)
    if not uses:
        return "no walk reaches it"
    roles = {SAME.get(u.role, u.role) for u in uses}
    if len(roles) > 1:
        return f"the uses disagree on what it is: {', '.join(sorted(roles))}"
    known = {u.pos for u in uses}
    other = [p for p in pointers().get(addr, []) if p not in known and not (p % 4 and blob(p))]
    if other:
        return f"{len(other)} pointers to it are not followed (first at 0x{other[0]:08X}, in {w.name(owner(other[0]))})"
    top = next_symbol(addr)
    ends_ = {u.end for u in uses if u.end is not None}
    for e in ends_:
        if e > top and not all(a in w.uses for a in all_symbols()[0][bisect.bisect_right(all_symbols()[0], addr):bisect.bisect_left(all_symbols()[0], e)]):
            return f"the record ends at 0x{e:08X}, past the next symbol {w.name(top)}"
    if ends_:
        e = max(ends_)
        if e < top and any(w.rom[e - BASE:top - BASE]) and uses[0].role not in LEADING:
            return f"0x{top - e:X} bytes after the record are not zero"
    return None


PLACEHOLDER = re.compile(r"^(?:[a-z]+[A-Za-z]*|CompText|EmptyCompText|TextScript|TextScriptJap|FlagArr|TileIds)_?([0-9A-Fa-f]{6,7})\w*$")


BRANCH = re.compile(r"^(b(?:eq|ne|cs|cc|mi|pl|vs|vc|hi|ls|ge|lt|gt|le|hs|lo)?|bl)\s+(\w+)")
SETS_FLAGS = re.compile(r"^(cmp|cmn|tst|sub|add|and|orr|lsl|lsr|asr|neg|mvn|bic|eor|mov)\b")


@functools.lru_cache(None)
def code_lines() -> dict[str, tuple[Path, list[str]]]:
    """Each bn6f/data file that holds code, comments stripped."""
    return {str(p): (p, [x.split("//")[0].rstrip() for x in p.read_text(errors="replace").splitlines()]) for p in sorted((BN6F / "data").glob("*.s"))}


@functools.lru_cache(None)
def branches() -> dict[str, list[tuple[str, int, str, str]]]:
    """label -> (file, line, instruction, routine) of every line of code that names it, in all of bn6f."""
    import name_data as nd
    out: dict[str, list[tuple[str, int, str, str]]] = collections.defaultdict(list)
    for p in nd.bn6f_sources():
        routine, local = "", False
        for i, raw in enumerate(p.read_text(errors="replace").splitlines()):
            line = raw.split("//")[0].strip()
            if m := nd.FUNC_START.match(raw):
                routine, local = m[1], False
            elif nd.LOCAL_START.match(raw):
                local = True
            elif local and (d := re.match(r"^(\w+):", line)):
                routine, local = d[1], False
            if line and not re.match(r"^\w+:", line):
                for t in set(re.findall(r"\b(?:loc|locret)_[0-9A-F]+\b", line)):
                    out[t].append((str(p), i, line, routine))
    return out


@functools.lru_cache(None)
def data_labels() -> dict[str, tuple[Path, int]]:
    import name_data as nd
    return nd.all_data_labels()


@functools.lru_cache(None)
def routines() -> dict[str, list[str]]:
    """Per bn6f/data file, the routine each line is in (as name_data.enclosing_routine says it)."""
    import name_data as nd
    out = {}
    for f in code_lines():
        cur, local, rows = "", False, []
        for raw in Path(f).read_text(errors="replace").splitlines():
            if m := nd.FUNC_START.match(raw):
                cur, local = m[1], False
            elif nd.LOCAL_START.match(raw):
                local = True
            elif local and (d := re.match(r"^(\w+):", raw)):
                cur, local = d[1], False
            rows.append(cur)
        out[f] = rows
    return out


def code_label(name: str) -> "Explained | str":
    """A loc_/locret_ label of code in a data file: what branches to it, on which condition, and what it does first.
    Explained only when every line that names it is a branch of the routine the label is in (or a tail jump, named)."""
    where = data_labels().get(name)
    if not where:
        return "not defined in bn6f/data"
    routine = routines()[str(where[0])][where[1]]
    if not routine:
        return "no routine around it"
    lines = code_lines()[str(where[0])][1]
    does, i = [], where[1] + 1
    while i < len(lines) and len(does) < 4:
        t = lines[i].strip()
        i += 1
        if not t or re.match(r"^\w+:", t):
            continue
        if t.startswith((".", "thumb_")):
            break
        does.append(re.sub(r"\s+", " ", t))
        if re.match(r"^(b |bx|pop \{.*pc|mov pc)", does[-1]):
            break
    if not does:
        return "no code after it"
    how, away = [], []
    for f, k, line, r in branches().get(name, []):
        m = BRANCH.match(line)
        if not m or m[2] != name or m[1] == "bl":
            return f"named by something that is not a branch: {line[:40]}"
        if r != routine:
            away.append(r)
        src = code_lines().get(f, (None, []))[1]
        cond = ""
        if m[1] != "b":
            for j in range(k - 1, max(k - 6, -1), -1):
                x = src[j].strip() if src else ""
                if SETS_FLAGS.match(x):
                    cond = " after `" + re.sub(r"\s+", " ", x) + "`"
                    break
                if re.match(r"^(bl|\w+:)", x):
                    cond = " after `" + re.sub(r"\s+", " ", x) + "`" if x.startswith("bl ") else ""
                    break
        how.append(f"`{m[1]}`{cond}" + (f" in {r}" if r != routine else ""))
    counted = collections.Counter(how)
    by = ", ".join(f"{h} ({c} times)" if c > 1 else h for h, c in counted.most_common(3)) + (f" and {len(counted) - 3} more" if len(counted) > 3 else "")
    at = f"+0x{(elf()[name] & ~1) - (elf()[routine] & ~1):X}" if routine in elf() and name in elf() else ""
    what = "Return" if does[0].startswith(("pop {", "bx lr", "mov pc")) and "pc" in does[0] + "pc" * does[0].startswith("bx") else "Local branch target"
    reach = f"Reached by {by}." if how else "No branch names it: the code above runs into it."
    if not how and re.match(r"^(b |bx|pop \{.*pc|mov pc)", next((x.strip() for x in reversed(lines[:where[1]]) if x.strip()), "")):
        return "no branch names it and the code above does not run into it"
    return Explained("code", "", f"{what} in {routine} ({at}): {'; '.join(does)}. {reach}", (routine,),
                     f"All {len(how)} lines of bn6f that name it are branches" + (f", {len(away)} of them tail jumps from {', '.join(sorted(set(away))[:3])}" if away else f" inside {routine}")
                     + "; it is no data and no entry of its own.")


@dataclass
class Explained:
    fmt: str
    stem: str
    text: str
    readers: tuple[str, ...]
    detail: str


def explain(name: str) -> Explained | str:
    """What the walks say about the label NAME, or the reason they say nothing."""
    w, addr = walk(), elf().get(name)
    if addr is None and (m := re.search(r"_?([0-9A-Fa-f]{7})$", name)) and 0x08000000 | int(m[1], 16) in all_symbols()[1]:
        addr = 0x08000000 | int(m[1], 16)                # an entry's repro may still say the name from before a rename
    if addr is None:
        return "not in bn6f.elf"
    if name.startswith(("loc_", "locret_")):
        return code_label(name)
    if (e := w.ends_.get(addr)) and e[0] == name:
        if pointers_to(addr) and addr not in w.uses:
            return "an end marker, but the ROM holds pointers to it"
        return Explained("script_ends", "", f"End marker the disassembly puts right after the script {e[1]}, whose last command is {e[2]}. Nothing in the ROM points at it as a script.",
                         (), f"The script {e[1]} ends with {e[2]} in the line before this label, and no pointer in the ROM leads here as a script of its own.")
    v = verdict(addr)
    if v:
        return v
    uses = w.uses[addr]
    u = uses[0]
    more = f" {len(uses)} pointers lead to it; every one is followed and gives it this role." if len(uses) > 1 else " It is the only pointer to it in the ROM."
    top, end = next_symbol(addr), max((x.end for x in uses if x.end is not None), default=None)
    rest = f" The {top - end} bytes after it, up to the next symbol, are not covered." if end and end < top and any(w.rom[end - BASE:top - BASE]) else ""
    return Explained(w.formats[addr], u.stem, u.text, u.readers, f"{', '.join(u.readers) or 'No code'} read{'' if len(u.readers) > 1 else 's'} it. Role: {u.role}. The walk of the "
                     f"{w.formats[addr]} format gets here from the pointer at 0x{u.pos:08X} in {u.parent}.{more}{rest}")


BLOBS = {"sprite", "wave data", "graphics source", "copied data", "palette frame", "compressed text archive", "coordinate event data", "map tileset", "map tilemap", "background graphics",
         "background tilemap", "chip picture"}


def blob(p: int) -> bool:
    """P is an unaligned place inside packed data, where four bytes that spell an address are chance: 40 labels' addresses in
    8 MB of such bytes turn up now and then (byte_80B0B07 in three map tilesets)."""
    us = walk().uses.get(owner(p))
    return bool(us) and us[0].role in BLOBS


def pointers_to(addr: int) -> bool:
    w = walk()
    want = struct.pack("<I", addr)
    i = w.rom.find(want)
    while i >= 0:
        if i % 4 == 0:
            return True
        i = w.rom.find(want, i + 1)
    return False


def hypotheses() -> dict[str, int]:
    """The data labels that stand at level 1 of the north star, with their addresses."""
    sys.path[:0] = [str(ROOT / "tools" / "convert"), str(ROOT / "tools" / "verify")]
    import north_star as ns
    st = ns.statuses()
    labels = {m[1] for p in sorted((BN6F / "data").rglob("*.s")) for m in ns.LABEL.finditer(p.read_text(errors="replace"))}
    return {n: elf()[n] for n in labels if n in elf() and ns.level(n, bool(ns.DATA_PLACEHOLDER.match(n)), st) == 1}


def cmd_report(_: argparse.Namespace) -> None:
    hyp = hypotheses()
    good, why = collections.Counter(), collections.defaultdict(collections.Counter)
    for n, a in hyp.items():
        e = explain(n)
        f = e.fmt if isinstance(e, Explained) else "code" if n.startswith(("loc_", "locret_")) else walk().formats.get(a, "")
        good[f"{f}: explained" if isinstance(e, Explained) else f"{f}: not" if f else "not reached"] += 1
        if not isinstance(e, Explained) and f:
            why[f][re.sub(r"0x[0-9A-F]+|\d+|\(first.*|, past.*", "#", e)[:80]] += 1
    print(f"{len(walk().uses)} labels and places reached; {len(hyp)} hypothesis data labels: {sum(v for k, v in good.items() if k.endswith('explained'))} explained; {dict(good)}")
    for f, c in why.items():
        print(f"  {f}: {c.most_common(6)}")


def cmd_why(a: argparse.Namespace) -> None:
    for n in a.names:
        e = explain(n)
        print(f"{n}: {e.text} {e.detail}" if isinstance(e, Explained) else f"{n}: not explained: {e}")


def cmd_promote(a: argparse.Namespace) -> None:
    """Hypothesis entries of explained labels become probable, with this walk as evidence; names go to the rename queue."""
    import name_data as nd
    import yaml
    today, run = datetime.date.today().isoformat(), datetime.datetime.now().strftime("%Y%m%d-%H%M%S")
    stat = nd.entry_statuses()
    defs = nd.all_data_labels()
    queue = nd.OUT / "queue.tsv"
    taken = nd.load_set(queue, 1) | set(elf())
    queued, done, counts, rows = nd.load_set(queue), 0, collections.Counter(), []

    def dump(x) -> str:
        return yaml.safe_dump(x, sort_keys=False, width=100, allow_unicode=True)
    for n in sorted(hypotheses(), key=lambda x: elf()[x]):
        e = explain(n)
        if not isinstance(e, Explained) or (a.format and e.fmt != a.format) or (a.names and n not in a.names):
            continue
        path = ROOT / "symbols" / "db" / f"{n}.yaml"
        if not path.exists():
            counts["no entry"] += 1
            continue
        if e.fmt != "code" and e.readers and not any(stat.get(r) in ("probable", "confirmed") for r in e.readers):
            counts["no probable reader"] += 1
            continue
        if e.fmt == "code" and a.format != "code":
            counts["code label, left as it is (its text only restates the branch)"] += 1
            continue
        if not (PLACEHOLDER.match(n) or n.startswith("end_")):
            counts["has a name the walk says nothing about"] += 1      # npcSpriteDex: a sprite, but whose?
            continue
        if done >= a.limit:
            break
        done += 1
        text = path.read_text()
        old = yaml.safe_load(text)
        m = PLACEHOLDER.match(n)
        typed = re.match(r"(?:cutscenescript|ccs|end|CompText|EmptyCompText|TextScript|FlagArr|TileIds)", n)     # the name already says the kind
        new = f"{e.stem}_{m[1]}" if m and e.stem and not typed else ""
        if new in taken:
            new = ""
        before = nd.clean(old.get("summary"))
        old_name = re.match(r"Proposed name: (\w+)\. ?", before)
        reading = before[old_name.end():] if old_name else before
        old["status"] = "probable"
        old["summary"] = (f"Proposed name: {new}. " if new else "") + e.text
        if reading and not re.match(r"Unidentified|Code label|Named ", reading):
            old["details"] = (str(old["details"]).rstrip() + "\n" if old.get("details") else "") + f"Earlier reading by a model, not checked: {reading}"
        else:
            old["open_questions"] = []
        old.setdefault("evidence", []).append({"method": "assembly-reading" if e.fmt == "code" else "data-inspection", "date": today, "detail": e.detail, "refs": [str(defs[n][0].relative_to(ROOT)), "tools/data_walk.py"],
                                               "reproduce": f"python3 tools/data_walk.py why {n}", "result": "explained: every line that names it is a branch" if e.fmt == "code" else f"explained by the {e.fmt} walk"})
        old.setdefault("changes", []).append({"date": today, "what": "status hypothesis -> probable: " + ("every branch to the label is read" if e.fmt == "code"
                                               else "the format walk explains every pointer to the label"),
                                              "where": f"recomp (the commit of tools/data_walk.py promote {run})", "tool": "tools/data_walk.py promote"})
        keys = ["name", "address", "kind", "previous_names", "status", "summary", "interface", "details", "evidence", "changes", "readable_c", "coverage", "related",
                "open_questions", "sources"]
        out = {k: old[k] for k in keys if k in old} | {k: v for k, v in old.items() if k not in keys}
        counts[e.fmt] += 1
        if a.dry:
            continue
        path.write_text(dump(out))
        if new:
            taken.add(new)
            if n not in queued:
                rows.append(f"{n}\t{new}\n")
    if rows:
        with open(queue, "a") as f:
            f.writelines(rows)
    print(f"promote {run}: {done} entries {'would change' if a.dry else 'changed'}: {dict(counts)}; {len(rows)} names queued")


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    sub.add_parser("report")
    y = sub.add_parser("why")
    y.add_argument("names", nargs="+")
    q = sub.add_parser("promote")
    q.add_argument("names", nargs="*")
    q.add_argument("--dry", action="store_true")
    q.add_argument("--limit", type=int, default=10**6)
    q.add_argument("--format")
    a = ap.parse_args()
    {"report": cmd_report, "why": cmd_why, "promote": cmd_promote}[a.cmd](a)


if __name__ == "__main__":
    main()
