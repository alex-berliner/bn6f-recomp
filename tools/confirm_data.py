#!/usr/bin/env python3
"""Data labels whose claim the original game itself proves: probable -> confirmed (docs/PROCESS.md section 6).

tools/data_walk.py says what a label is from the game's formats (read, not run). tools/data_flow.py records what the
original did with the same bytes while the recorded routes ran. A label is confirmed when every part of its text that
could be wrong was seen to happen; each role's rule is one function below, and its docstring says what would refute it.

  tools/confirm_data.py judge [-j N]       judge every label by each route of tools/data_flow.py run alone, and by all together
  tools/confirm_data.py report             per rule: confirmed, refuted, not tested
  tools/confirm_data.py check [--route R] LABEL...   what the runs show for a label and the verdict (an entry's repro command)
  tools/confirm_data.py promote [--rule R] [--dry]   write the confirmed ones into symbols/db

Verdicts: confirmed; refuted (the game did something the text rules out); untested (no route does it, or only a part).
"""
from __future__ import annotations

import argparse
import collections
import datetime
import functools
import itertools
import re
import sys
from dataclasses import dataclass, field
from pathlib import Path

import numpy as np

ROOT = Path(__file__).resolve().parent.parent
sys.path[:0] = [str(ROOT / "tools")]
import data_flow as df  # noqa: E402
import data_walk as dw  # noqa: E402

BASE = 0x08000000
F = df.F


@dataclass
class Verdict:
    status: str                       # confirmed, refuted, untested
    why: str                          # what was seen, or what is missing
    routes: list[str] = field(default_factory=list)     # the routes that show it, shortest first
    text: str = ""                    # what was seen, when the walk's text says less or something else


def no(why: str) -> Verdict:
    return Verdict("untested", why)


def bad(why: str, routes: list[str] | None = None) -> Verdict:
    return Verdict("refuted", why, routes or [])


def yes(why: str, routes, text: str = "") -> Verdict:
    length = {n: e for n, (e, _) in df.routes().items()}
    return Verdict("confirmed", why, sorted(set(routes), key=lambda r: length.get(r, 0)), text)


# ── what the runs showed ──────────────────────────────────────────────────────────────────────────────────

@functools.lru_cache(None)
def total() -> np.ndarray:
    """The flags of every ROM byte over all routes."""
    out = np.zeros(0x800000, dtype=np.uint32)
    for r in df.done():
        out |= route_bits(r, keep=False)
    return out


def route_bits(r: str, keep: bool = True) -> np.ndarray:
    return _kept(r) if keep else _load(r)


def _load(r: str) -> np.ndarray:
    import gzip
    w = np.frombuffer(gzip.open(df.OUT / f"{r}.bits.gz").read(), dtype="<u4").reshape(-1, 2)
    out = np.zeros(0x800000, dtype=np.uint32)
    out[w[:, 0]] = w[:, 1]
    return out


_kept = functools.lru_cache(8)(_load)


@functools.lru_cache(None)
def uses() -> tuple[dict, dict, dict]:
    """label address -> {(function, kind)} , {destination: bytes}, {route: [frames]}"""
    import gzip
    u, d, t = collections.defaultdict(lambda: collections.defaultdict(set)), collections.defaultdict(collections.Counter), collections.defaultdict(dict)
    at = df.label_list()
    for r in df.done():
        for line in gzip.open(df.OUT / f"{r}.use.gz", "rt"):
            p = line.split()
            a = at[int(p[1])]
            if p[0] == "U":
                u[a][df.function_at(int(p[2], 16)), int(p[3])].add(r)
            elif p[0] == "D":
                d[a][int(p[2], 16)] = max(d[a][int(p[2], 16)], int(p[3]))
            else:
                t[a][r] = [int(x) for x in p[2:]]
    return u, d, t


def flags(a: int, n: int) -> np.ndarray:
    return total()[a - BASE:a - BASE + n]


def has(a: int, n: int, bit: str) -> int:
    """How many of the n bytes at a carry the flag."""
    return int(np.count_nonzero(flags(a, n) & F[bit]))


def followed(pos: int) -> bool:
    """The pointer stored at POS was loaded and memory was read through it. Bit 31 marks LZ77 data: such a word is loaded, then
    the bit is cleared, so only the load shows here."""
    w = dw.walk().u32(pos)
    return has(pos, 4, "DEREF") == 4 or (w >> 31 == 1 and has(pos, 4, "READ") == 4)


def names_of(a: int) -> dict[tuple[str, int], set[str]]:
    return uses()[0].get(a, {})


def used_by(a: int, *who: str, kind: int | None = None) -> set[str]:
    """The routes in which a function whose name starts with one of WHO read the label's bytes (kind 0) or a copy (1)."""
    out: set[str] = set()
    for (f, k), rs in names_of(a).items():
        if (kind is None or k == kind) and f.startswith(who):
            out |= rs
    return out


def went_to(a: int, dest: int) -> int:
    """How many bytes were stored so that the label's first byte lands on DEST."""
    return uses()[1].get(a, {}).get(dest, 0)


def events(a: int, *who: str) -> list:
    return [e for e in df.events().get(a, []) if not who or df.function_at(e.pc).startswith(who) or df.function_at(e.site).startswith(who)]


def plain(text: str) -> str:
    """The walk's text without what no run here shows: the song names of bn6f's comments, and whether a sample loops."""
    text = re.sub(r"of battle banners, first of kind (0x\w+)\.", r"of battle banners, used by kind \1.", text)      # other kinds may use it too
    return re.sub(r" Hz, (?:not )?looped\.", " Hz.", re.sub(r"(song 0x[0-9A-F]+) \([A-Z]\w+\)", r"\1", text))


MAP = re.compile(r"map 0x([0-9A-F]{2}):0x([0-9A-F]{2})")


def on_map(text: str, evs: list) -> list | None:
    """The events that happened on the map the text names; None when it names none."""
    m = MAP.search(text)
    if not m:
        return None
    g, n = int(m[1], 16), int(m[2], 16)
    return [e for e in evs if (e.group, e.map) == (g, n)]


def zero_or(a: int, n: int, bit: str) -> bool:
    return has(a, n, bit) == n


# ── one rule per role ────────────────────────────────────────────────────────────────────────────────────

def enemy_setup(a: int, u) -> Verdict:
    """Claim: this battle record's setup list, with these spawns. Shown when the battle that runs is that very record (the game's battle settings
    pointer, or the battle's own copy) and the spawn routine reads the list to its end mark. Refuted by a battle with another record reading it."""
    evs = events(a, "SpawnBattleObjectUsingBattleEntityConfig")
    if not evs:
        return no("no battle spawns from it on a route")
    rec = u.pos - 0xC
    mine = [e for e in evs if rec in (e.settings, e.battle)]
    if not mine:
        return no("spawned only for another record that shares the list") if len(dw.walk().uses[a]) > 1 else bad("spawned while another battle record was set")
    if any(not has(x, 1, "INDEX") for x in range(a, u.end - 1, 4)) or not has(u.end - 1, 1, "TEST"):
        return bad("not every entry's kind byte picked a spawn routine, or the end mark was not reached")
    kinds = {dw.walk().u8(x) for x in range(a, u.end - 1, 4)}
    unseen = [k for k in re.findall(r"(spawn\w+) x\d", u.text) if not used_by(a, k)]
    if unseen:
        return no(f"{', '.join(unseen)} did not read it")
    here = on_map(u.text, mine)
    if here is not None:
        if not here:
            return no("its battle ran, but on another map (a scenario set it)")
        mine = here
    e = mine[0]
    return yes(f"battle settings 0x{rec:08X} set, map {e.group:02X}:{e.map:02X}: SpawnBattleObjectUsingBattleEntityConfig_8007368 picks a spawn routine for each of the {(u.end - a) // 4} entries "
               f"({len(kinds)} kinds) and the end mark", [e.route for e in mine])


def encounter_list(a: int, u) -> Verdict:
    """Claim: the random encounters of this map. Shown when the encounter pick reads every record's weight and the end mark while the player is on the
    map. Refuted when the pick reads it on a map that does not list it."""
    evs = events(a, "pickBattleSettingsEntry")
    if not evs:
        return no("the encounter pick never reads it")
    maps = set()
    for x in dw.walk().uses[a]:
        t = dw.owner(x.pos)
        up = [y for y in dw.walk().uses.get(t, []) if y.role == "encounter map table"]
        maps |= {(int(re.search(r"group 0x(\w\w)", y.text)[1], 16), (x.pos - t) // 4) for y in up}
    if not {(int(g, 16), int(n, 16)) for g, n in MAP.findall(u.text)} <= maps:
        return bad("the text names a map whose table does not point here")
    wrong = [e for e in evs if (e.group, e.map) not in maps]
    if wrong:
        return bad(f"picked from on map {wrong[0].group:02X}:{wrong[0].map:02X}, which does not point to it", [wrong[0].route])
    n = (u.end - 1 - a) // 0x10
    if not has(u.end - 1, 1, "READ") or any(not has(a + 0x10 * k, 0x10, "READ") for k in range(n)):
        return no("not every record was looked at")
    e = evs[0]
    return yes(f"on map {e.group:02X}:{e.map:02X} pickBattleSettingsEntry_80AA5F4 goes through all {n} records to the 0xFF", [e.route for e in evs])


def pointer_table(a: int, u, who: str) -> Verdict:
    """Claim: the pointers of this map group, one per map number. Shown when, on a map of the group, the reader loads the word of that map number and
    memory is read through it. Refuted when words are used that belong to maps the player was not on (checked for the group)."""
    if not used_by(a, who, kind=0):
        return no(f"{who} never reads it")
    m = re.search(r"map group 0x(\w\w)", u.text)
    g = int(m[1], 16)
    evs = [e for e in events(a, who) if GAME_STATE in e.r]
    if not evs:
        return no(f"{who} read it for another map than the one the player is on")
    if any(e.group != g for e in evs):
        return bad(f"read on map group {evs[0].group:02X}", [evs[0].route])
    words = [k for k in range((dw.next_symbol(a) - a) // 4) if has(a + 4 * k, 4, "DEREF") == 4 and (g, k) in maps_seen()]
    if not words:
        return bad("no pointer of a map the routes stand on was followed")
    return yes(f"on maps of group 0x{g:02X} {who} reads it and follows the pointers of map numbers {', '.join(map(str, words))}, where the routes stand", [e.route for e in evs])


GAME_STATE = 0x02001B80      # eGameState: a reader that has it in a register took the map from it


@functools.lru_cache(None)
def maps_seen() -> set[tuple[int, int]]:
    return {(e.group, e.map) for es in df.events().values() for e in es}


def header_song(h: int, songs: set[int]) -> list:
    return [e for e in events(h, "sound_814F104") if e.song in songs]


def song_header(a: int, u) -> Verdict:
    """Claim: the header of this song number: n tracks, priority, reverb, voice group, tracks. Shown when m4a_SongNumStart was last called with one of
    the song numbers that point here and the player start reads exactly 8 + 4n bytes. Refuted by another number, or by reads past the last track."""
    w = dw.walk()
    table = dw.elf()["sound_MusicTable"]
    songs = {(x.pos - table) // 8 for x in w.uses[a] if x.role == "song header"}
    evs = events(a, "sound_814F104")
    if not evs:
        return no("no route plays it")
    mine = header_song(a, songs)
    if not mine:
        return bad(f"started as song 0x{evs[0].song:X}, not one of {sorted(map(hex, songs))}", [evs[0].route])
    k = int(re.search(r"song 0x(\w+)", u.text)[1], 16)
    if k not in {e.song for e in mine}:
        return no("played only under another song number")
    n = w.u8(a)
    size = 8 + 4 * n if n else 4
    if not n:
        return no("an empty song: nothing follows")
    if has(a + 8, 4 * n, "READ") != 4 * n or not has(a, 1, "READ") or has(a + 2, 2, "READ") != 2 or has(a + 4, 4, "READ") != 4:
        return no("not every field was read")
    if not all(followed(a + 8 + 4 * t) for t in range(n)):
        return no("not every track was played")
    mine = [e for e in mine if e.song == k]
    return yes(f"m4a_SongNumStart(0x{k:X}) makes the player read its {size} bytes, and the player goes through all {n} track pointers", [e.route for e in mine])


def song_track(a: int, u) -> Verdict:
    """Claim: track t of this song. Shown when MPlayMain reads commands at the label for a player whose current song header is the one that points here
    from that track slot, and that header was started under the song number. Refuted when the player's header is another one."""
    w = dw.walk()
    m = re.search(r"[Tt]rack (\d+)(?: of \d+)? of song 0x(\w+)", u.text)
    if not m:
        return no("an unused song: no route can play it")
    t, k = int(m[1]), int(m[2], 16)
    heads = [h for h in [w.u32(dw.elf()["sound_MusicTable"] + 8 * k)]]
    h = heads[0]
    evs = events(a, "MPlayMain")
    if not evs:
        return no("no route plays it to here")
    mine = [e for e in evs if e.at_r[7] == h]
    if not mine:
        other = [e for e in evs if w.inrom(e.at_r[7])]
        known = {dw.owner(x.pos) for x in w.uses[a]}
        if other and other[0].at_r[7] not in known and len(w.uses[a]) == 1 and "Track" in u.text:
            return bad(f"played by the song at {w.name(other[0].at_r[7])}", [other[0].route])
        return no("played only as part of another song that shares it")
    if not header_song(h, {k}):
        return no("the song was played only under another number")
    if not followed(h + 4 + 4 * t):
        return bad(f"track slot {t} of the header was never followed")
    if "loops" in u.text or "PATT" in u.text:
        if has(u.pos, 4, "READ") != 4:
            return no("the song never got to the jump")
        what = f"the player reads the jump at 0x{u.pos:08X} and goes on here"
    else:
        what = f"slot {t} of the header at 0x{h:08X} points here"
    return yes(f"while song 0x{k:X} plays, MPlayMain reads its commands here ({what})", [e.route for e in mine])


def voice_group(a: int, u) -> Verdict:
    """Claim: 12-byte instrument records by voice number for this song. Shown when the song plays and its voice commands read whole 12-byte records
    through the header's pointer, for the voice numbers in the song's tracks only. Refuted by a record that is off that grid."""
    w = dw.walk()
    m = re.search(r"voice group of song 0x(\w+)", u.text)
    if not m:
        return no("not tied to a song number")
    k = int(m[1], 16)
    h = w.u32(dw.elf()["sound_MusicTable"] + 8 * k)
    if not header_song(h, {k}):
        return no("its song is not played on a route")
    if w.u32(h + 4) != a:
        return bad("the song header points to another group")
    if has(h + 4, 4, "READ") != 4 or not used_by(a, "loadNextQueuedParams_814E190", kind=0) and not any(has(a + 12 * v, 12, "READ") for v in song_voices(k)):
        return no("no voice command of the song was run")
    voices = [v for v in range(128) if has(a + 12 * v, 12, "READ") >= 11]
    want = song_voices(k)
    hit = [v for v in want if v in voices]
    if not hit:
        return bad(f"voices {sorted(want)} of the song were not read as records")
    if len(hit) < len(want):
        return no("only some of the song's voices were used")
    return yes(f"song 0x{k:X} plays: the player reads the records of voices {', '.join(map(str, hit[:6]))} (all its tracks name) through the header's pointer, 12 bytes each",
               [e.route for e in header_song(h, {k})])


@functools.lru_cache(None)
def song_voices(k: int) -> set[int]:
    w = dw.walk()
    h = w.u32(dw.elf()["sound_MusicTable"] + 8 * k)
    out: set[int] = set()
    scratch = dw.Walker(w.rom, w.names)
    for t in range(w.u8(h)):
        dw.track(scratch, w.u32(h + 8 + 4 * t), 0, k, t + 1, "", w.u8(h), out, "")
    return out


def wave(a: int, u) -> Verdict:
    """Claim: a sample of this many bytes for this voice. Shown when the player follows that voice's pointer and the mixer reads the samples up to the
    last one. Refuted when the mixer reads samples past the stated size (into bytes no other wave explains)."""
    size = dw.walk().u32(a + 12)
    if not used_by(a, "SoundMainRAM", kind=0):
        return no("no route plays it")
    if not followed(u.pos):
        return no("played through another voice")
    got = has(a + 16, size, "READ")
    if got < size * 0.98:
        return no(f"only {got} of {size} samples were played")
    if has(a + 5, 3, "READ") + has(a + 12, 4, "READ") < 7:
        return bad("the header was not read as one")
    return yes(f"the mixer reads the header and {got} of its {size} samples, reached through the pointer at 0x{u.pos:08X}", used_by(a, "SoundMainRAM", kind=0))


def prog_wave(a: int, u) -> Verdict:
    """Claim: 16 bytes of wave RAM for this voice. Shown when CgbSound reads them and they reach the sound registers. Refuted by fewer bytes."""
    if not used_by(a, "CgbSound", kind=0) or not followed(u.pos):
        return no("no route plays it through this voice")
    n = has(a, 16, "SOUND")
    return yes("CgbSound copies its 16 bytes to the wave RAM registers", used_by(a, "CgbSound", kind=0)) if n == 16 else bad(f"{n} of 16 bytes reach the sound registers")


def not_a_label(a: int, u) -> Verdict:
    """Claim: an address inside another record. Shown when the player reads the byte there as part of that record, whose own rule is confirmed, and the
    words that look like pointers to it are never followed. Refuted when one is."""
    m = re.search(r"inside the (wave data|track|voice group) (\w+) \(at \+0x(\w+)\)", u.text)
    home = a - int(m[3], 16)
    if any(followed(x.pos) for x in dw.walk().uses[a]):
        return bad("a pointer to it was followed")
    if not has(a, 1, "READ"):
        return no("that part of the record is not played")
    who = {"wave data": "SoundMainRAM", "track": ("MPlayMain", "ply_"), "voice group": "loadNextQueuedParams"}[m[1]]
    rs = used_by(a, *([who] if isinstance(who, str) else who), kind=0)
    if not rs:
        return no("not read by the player of that kind of record")
    v = check(home)
    if v.status != "confirmed":
        return no(f"{m[2]} itself is not confirmed")
    return yes(f"read as the bytes at +0x{m[3]} of {m[2]} (confirmed by its own rule); no route follows the words that look like pointers to it", rs,
               f"Not a real label: an address inside the {m[1]} {m[2]} (at +0x{m[3]}).")


def shown_for(a: int, u, delay: int) -> tuple[bool, str]:
    """Whether the next frame of the animation came DELAY game frames after this one. Record at u.pos: {pointer, delay}, the next one 8 bytes on."""
    w = dw.walk()
    nxt = w.u32(u.pos + 8)
    if not w.inrom(nxt):                         # the last frame: the animation starts again
        p = u.pos
        while dw.owner(p) == dw.owner(u.pos) and w.inrom(w.u32(p - 8)) and w.u32(p - 4) < 0x1000 and p - 8 >= dw.owner(u.pos) + 12:
            p -= 8
        nxt = w.u32(p)
    if nxt == a:
        return True, ""
    t0, t1 = uses()[2].get(a, {}), uses()[2].get(nxt, {})
    for r in t0:
        after = sorted(t1.get(r, []))
        for x in t0[r]:
            if x + delay in after:
                return True, f"{w.name(nxt)} follows {delay} frames later ({r}, frame {x})"
    return False, ""


def palette_frame(a: int, u) -> Verdict:
    """Claim: a palette of SIZE bytes, copied to DEST, shown for D frames. Shown when the game stores all its bytes at DEST, they reach palette RAM
    unchanged, and the animation's next frame is loaded D game frames after this one. Refuted by another destination."""
    m = re.search(r"0x(\w+) bytes of 15-bit colours copied to (\w+) and shown for (\w+) frames", u.text)
    size = int(m[1], 16)
    dest = dw.elf().get(m[2]) or int(m[2], 0)
    if not used_by(a, "SWI_Cpu", "Copy", "copy") and not has(a, 1, "READ"):
        return no("no route shows this animation")
    if went_to(a, dest) < size:
        d = [f"0x{x:08X}" for x in uses()[1].get(a, {})]
        return bad(f"copied to {', '.join(d[:3])}, not to {m[2]}") if len(dw.walk().uses[a]) == 1 else no("used through another script")
    if has(a, size, "PAL_SAME") < size:
        return no("not all its colours reached palette RAM unchanged")
    ok, when = shown_for(a, u, int(m[3], 0))
    if not ok:
        return no("the next frame of the animation was not seen after the stated delay")
    return yes(f"0x{size:X} bytes copied to 0x{dest:08X} and on to palette RAM; {when or 'the only frame'}", uses()[2].get(a, {}))


def panel_palette(a: int, u) -> Verdict:
    """Claim and rule as palette_frame, for the battle panels."""
    m = re.search(r"16 colours copied to (.*), shown for (\d+) ticks", u.text)
    dest = next((d for d in uses()[1].get(a, {}) if dw.where_to(d) == m[1] and (d & 0x1F) == 0), None)
    if not has(a, 1, "READ"):
        return no("no route shows it")
    if dest is None:
        return bad(f"never copied to {m[1]}")
    if has(a, 0x20, "PAL_SAME") < 0x20:
        return no("not all its colours reached palette RAM unchanged")
    ok, when = shown_for(a, u, int(m[2]))
    return yes(f"0x20 bytes copied to {m[1]} and on to palette RAM; {when}", uses()[2].get(a, {})) if ok else no("the next frame was not seen after the stated delay")


def tile_frame(a: int, u) -> Verdict:
    """Claim: n tile numbers into a tile sheet, shown for D frames. Shown when every halfword takes part in an address of the sheet, whose tiles reach
    VRAM, and the next frame comes D game frames later. Refuted when halfwords are left out."""
    m = re.search(r": (\d+) halfword tile numbers into (\w+), copied to (\w+) and shown for (\w+) frames", u.text)
    n, sheet = int(m[1]), dw.elf().get(m[2]) or int(m[2], 0)
    rs = used_by(a, "gfx_renderAnimTileSheet", "buildGFXAnimFrame", kind=0)
    if not rs:
        return no("no route shows this animation")
    if has(a, 2 * n, "READ") < 2 * n or sum(1 for k in range(n) if has(a + 2 * k, 1, "INDEX")) < n:
        return bad("not every halfword was used as a tile number")
    if not (has(sheet, dw.next_symbol(sheet) - sheet, "BG") or has(sheet, dw.next_symbol(sheet) - sheet, "OBJ")):
        return no("the tile sheet does not reach VRAM")
    ok, when = shown_for(a, u, int(m[4], 0))
    return yes(f"all {n} halfwords pick tiles of {m[2]}, which reach VRAM; {when or 'the only frame'}", rs) if ok else no("the next frame was not seen after the stated delay")


def sprite(a: int, u) -> Verdict:
    """Claim: a sprite (tiles, palettes, object layouts) at this index. Shown when the list word of the index is loaded and, from the same data, tiles reach
    OBJ VRAM, colours palette RAM, and layouts OAM. Refuted when its bytes reach BG VRAM."""
    rs = used_by(a, "_sprite_", "sprite_load")
    if not rs or not has(u.pos, 4, "READ"):
        return no("no route loads it")
    m = re.search(r"Sprite 0x(\w+) of category offset 0x(\w+)", u.text)
    if dw.walk().u32(dw.elf()["SpritePointersList"] + int(m[2], 16)) + 4 * int(m[1], 16) != u.pos:
        return bad("the pointer is at another index of the lists")
    n = sprite_end(a) - a
    c = {k: has(a, n, k) for k in ("OBJ", "PAL", "OAM", "BG")}
    if c["BG"] and not c["OBJ"]:
        return bad("its bytes go to BG VRAM")
    missing = [k for k in ("OBJ", "PAL", "OAM") if not c[k]]
    if missing:
        return no(f"loaded, but nothing of it reached {', '.join(missing)}")
    return yes(f"loaded through the list word at 0x{u.pos:08X}; {c['OBJ']} bytes reach OBJ VRAM, {c['PAL']} palette RAM, {c['OAM']} OAM", rs)


def sprite_end(a: int) -> int:
    addrs = dw.all_symbols()[0]
    import bisect
    k = bisect.bisect_right(addrs, a)
    while k < len(addrs) and addrs[k] not in dw.walk().uses and addrs[k] - a < 0x20000:
        k += 1
    return addrs[k]


def chip_gfx(a: int, u) -> Verdict:
    """Claim: this chip's icon, picture or palette. Shown when the chip record's field is loaded and all the bytes reach VRAM (tiles) or palette RAM
    (colours) unchanged. Refuted when they reach the other kind of memory."""
    if not has(u.pos, 4, "READ") or not has(a, 1, "READ"):
        return no("no route shows this chip's picture")
    table = next(x for n, x in dw.elf().items() if n.startswith("ChipDataArr"))
    if int(re.search(r"chip 0x(\w+)", u.text)[1], 16) != (u.pos - table) // 0x2C:
        return bad("the pointer is in another chip's record")
    size = u.end - a if u.end else dw.next_symbol(a) - a
    pal, tiles = has(a, size, "PAL_SAME"), int(np.count_nonzero(flags(a, size) & (F["BG_SAME"] | F["OBJ_SAME"])))
    if "palette" in u.role:
        if tiles and not pal:
            return bad("its bytes reach VRAM as tiles")
        if pal < size:
            return no(f"{pal} of {size} bytes reached palette RAM unchanged")
        what = f"all {size} bytes reach palette RAM"
    else:
        if pal and not tiles:
            return bad("its bytes reach palette RAM")
        if tiles < size:
            return no(f"{tiles} of {size} bytes reached VRAM")
        what = f"all {size} bytes reach VRAM"
    return yes(f"loaded through the chip record's field at 0x{u.pos:08X}; {what} unchanged", {r for rs in names_of(a).values() for r in rs})


def mystery_entries(a: int, u) -> Verdict:
    """Claim: the mystery data records of this map. Shown when a mystery data object is set up (or taken) on that very map from these records and the
    roll walks them to the 0 type. Refuted when an object on another map uses them."""
    evs = events(a, "mysteryData_registerNpcVisit", "mysteryData_lookupForNavi")
    if not evs:
        return no("no route stands on its map with mystery data")
    here = on_map(u.text, evs)
    if len(here) < len(evs):
        e = next(e for e in evs if e not in here)
        return bad(f"used on map {e.group:02X}:{e.map:02X}", [e.route])
    n = int(re.search(r": (\d+) records", u.text)[1])
    if any(has(a + 12 * i, 1, "READ") == 0 for i in range(n)) or not has(a + 12 * n, 1, "READ"):
        return no("not every record was walked")
    return yes(f"on map {here[0].group:02X}:{here[0].map:02X} the game sets up its mystery data from these records; the roll walks all {n} to the 0 type", [e.route for e in here])


def mystery_list(a: int, u) -> Verdict:
    """Claim: the weighted placement or contents list of entry i of this map. Shown when the map's records are confirmed, the entry's pointer is followed,
    every weight is read and the walk stops at the 0. Refuted when bytes past the 0 are read as a row."""
    if u.stem.startswith("goldMysteryData"):
        return gold_list(a, u)
    parent = dw.owner(u.pos)
    if not followed(u.pos):
        return no("the entry was not rolled")
    n = int(re.search(r": (\d+) rows", u.text)[1])
    if n == 1 and (v := one_row(a, u)):
        return v
    rs = used_by(a, "mysteryData_rollPlacementAndContents", "pickWeightedIndex", kind=0)
    if not rs:
        return no("not rolled from")
    if any(not has(a + 8 * k + 1, 1, "READ") for k in range(n)):
        return no("not every weight was read")
    if not has(a + 8 * n, 1, "READ"):
        return no("the end mark was not read")
    v = check(parent)
    if v.status != "confirmed":
        return no(f"the map's records are not confirmed: {v.why}")
    return yes(f"mysteryData_rollPlacementAndContents_809FA68 follows the entry's pointer at 0x{u.pos:08X} and reads all {n} weights and the 0; the map: {v.why}", rs)


def one_row(a: int, u) -> Verdict | None:
    """A list of one row that no roll reads: the object of the entry takes it directly, on the map the text names."""
    place = "placements" in u.role
    who = "NPCCommand_init_mystery_data" if place else "mysteryData_lookupForNavi"
    evs = events(a, who)
    here = on_map(u.text, evs)
    if not here or used_by(a, "mysteryData_rollPlacementAndContents", "pickWeightedIndex", kind=0):
        return None
    if len(here) < len(evs):
        return bad(f"used on map {evs[0].group:02X}:{evs[0].map:02X}", [evs[0].route])
    row = "id, weight, three halfwords" if place else "kind, weight, what it gives"
    text = re.sub(r"^Weighted (placement|contents) list", lambda m: m[1].capitalize() + " row", u.text)
    text = re.sub(r": 1 rows, 8 bytes each.*$", f": one row of 8 bytes ({row}).", text)
    return yes(f"on map {here[0].group:02X}:{here[0].map:02X} the mystery data object takes its " + ("place" if place else "contents") + f" from the row ({who})", [e.route for e in here], text)


def gold_list(a: int, u) -> Verdict:
    evs = events(a)
    here = on_map(u.text, evs)
    if not here:
        return no("no route meets the gold mystery data of its map")
    n = int(re.search(r": (\d+) rows", u.text)[1])
    if any(not has(a + 8 * k + 1, 1, "READ") for k in range(n)) or not has(a + 8 * n, 1, "READ"):
        return no("not every weight was read")
    return yes(f"rolled from on map {here[0].group:02X}:{here[0].map:02X}, all {n} weights and the 0 read", [e.route for e in here])


def text_archive(a: int, u) -> Verdict:
    """Claim: a compressed text archive of this map (and slot), or the one this script unpacks. Shown when the BIOS unpacks it through that pointer (on that
    map; for a script, while the script's own pointer is in a register) and the chatbox reads the unpacked text. Refuted when another map or script does."""
    evs = [e for e in df.events().get(a, []) if df.function_at(e.site).startswith("SWI_LZ77")]
    if not evs:
        return no("never unpacked")
    if not has(u.pos, 4, "READ"):
        return no("unpacked only through another pointer")
    shown = used_by(a, "chatbox_runScript", "chatbox_8040C44", "chatbox_blitGlyph", "chatbox_interpretTextScript", kind=1)
    if m := re.search(r"decompressed by (\w+)\.", u.text):
        lo = dw.elf()[m[1]]
        mine = [e for e in evs if any(lo <= x < dw.next_symbol(lo) + 1 for x in e.r)]
        if not mine:
            return no("unpacked while another script ran")
        how = f"the script {m[1]} has it unpacked"
    else:
        g = re.search(r"archive (\d+) of map group 0x(\w\w), by (map|message slot)", u.text)
        if g:
            mine = [e for e in evs if e.group == int(g[2], 16) and (g[3] != "map" or e.map == int(g[1]))]
        else:
            mine = on_map(u.text, evs) or []
        if not mine:
            return bad(f"unpacked on map {evs[0].group:02X}:{evs[0].map:02X}", [evs[0].route]) if len(dw.walk().uses[a]) == 1 else no("unpacked only for another map that shares it")
        mine = [e for e in mine if u.pos in e.r]
        if not mine:
            return no("unpacked through another table word")
        how = f"unpacked on map {mine[0].group:02X}:{mine[0].map:02X} through the table word at 0x{u.pos:08X}"
    rs = {e.route for e in mine} & shown
    if not rs:
        return no("unpacked, but no text of it was shown")
    return yes(f"{how}, and the chatbox interpreter reads the text", rs)


@functools.lru_cache(None)
def macro_sizes() -> dict[str, int]:
    size = {"byte": 1, "hword": 2, "word": 4}
    out: dict[str, int] = {}
    for p in (ROOT / "bn6f/include/bytecode").glob("*_script.inc"):
        cur = ""
        for raw in p.read_text().splitlines():
            line = raw.split("//")[0].strip()
            if m := re.match(r"\.macro (\w+)", line):
                cur = m[1]
                out[cur] = 0
            elif line == ".endm":
                cur = ""
            elif cur and (m := re.match(r"\.(byte|hword|word) (.*)", line)):
                out[cur] += size[m[1]] * len(m[2].split(","))
            elif cur and line.startswith("nybble"):
                out[cur] += 1
    return out


LAST = re.compile(r"_(?:end|jump|halt|loop|abort|return)\w*$")


@functools.lru_cache(None)
def script_layout() -> dict[str, tuple[list[tuple[int, str]], int, bool]]:
    """label -> ((offset, command) in order, bytes they take, whether the commands before the label can run on into it)"""
    out: dict[str, tuple[list, int, bool]] = {}
    for p in sorted((ROOT / "bn6f/data").glob("*.s")) + sorted((ROOT / "bn6f/maps").rglob("*.s")):
        label, prev, items, at, into, clean = "", "", [], 0, False, True
        for raw in p.read_text(errors="replace").splitlines() + ["_end_of_file:"]:
            line = raw.split("//")[0]
            if d := re.match(r"^(\w+):", line):
                if label and clean:
                    out[label] = (items, at, into)
                into = bool(prev) and not LAST.search(prev)
                label, items, at, clean = d[1], [], 0, True
            elif m := re.match(r"^\s+((?:cs|ccs)_\w+)\b", line):
                if m[1] not in macro_sizes():
                    clean = False
                    continue
                items.append((at, m[1]))
                at += macro_sizes()[m[1]]
                prev = m[1]
            elif line.strip():
                prev = ""
                if not re.match(r"^\s*\.balign|^\s*$", line):
                    clean = False
    return out


def script(a: int, u, camera: bool) -> Verdict:
    """Claim: a cutscene (camera) script with these commands, started by this one. Shown when the script interpreter reads the label as a command, uses the
    byte at each command's place as the command number (every one of them), and the starting command's pointer was read. Refuted when a byte that
    is no command's place in the listing was used as a command number by the camera interpreter, or the first byte was not a command."""
    who = "RunCutsceneCameraCommand" if camera else "RunCutscene"
    name = dw.walk().name(a)
    evs = [e for e in df.events().get(a, []) if df.function_at(e.pc) == who]
    if not evs:
        return no("no route runs it") if not has(a, 1, "READ") else no("read, but not run as a script of its own")
    if has(u.pos, 4, "READ") < 4:
        return no("run, but not started by this command")
    if name not in script_layout():
        return no("the listing has something else than commands in it")
    items, size, into = script_layout()[name]
    said = re.search(r"Commands: (.*?)(\.\.\.)?\.(?: Text:|$)", u.text)
    listed = ", ".join(re.sub(r"^(?:cs|ccs)_", "", c) for c, _ in itertools.groupby(c for _, c in items))
    if said and not listed.startswith(said[1]):
        return bad("the text gives other commands than the listing")
    if size != dw.next_symbol(a) - a and any(dw.walk().rom[a + size - BASE:dw.next_symbol(a) - BASE]):
        return no("the listing's commands do not fill the record")
    if into:
        return no("the script before it runs on into it, so its start by this command does not show")
    ran = [c for off, c in items if has(a + off, 1, "INDEX")]
    if len(ran) < len(items):
        return no(f"{len(ran)} of its {len(items)} commands ran")
    return yes(f"{who} takes all {len(items)} command bytes from it, at the places the listing gives, and the pointer at 0x{u.pos:08X} was read to start it", [e.route for e in evs])


def warp(a: int, u) -> Verdict:
    """Claim: the destination record of that script's warp. Shown when the warp command's pointer is read, the record is copied to the warp state and the map
    change reads its map and position there. Refuted when no map change uses it."""
    if has(u.pos, 4, "READ") < 4 or not has(a, 1, "READ"):
        return no("no route warps with it")
    if went_to(a, dw.elf().get("eWarp2011bb0", 0x02011BB0)) < 0x10:
        return no("no full copy to the warp state was seen")
    rs = used_by(a, "map_triggerEnterMapOnWarp", kind=1) & used_by(a, "EnterMap", kind=1)
    if not rs:
        return no("copied, but the warp did not end in a map change on a route")
    return yes(f"copied to the warp state at 0x02011BB0; map_triggerEnterMapOnWarp_8005C04 and EnterMap take the new map from it", rs)


def coord_data(a: int, u) -> Verdict:
    """Claim: this map's coordinate event tables. Shown when they are unpacked on that map to DecompBuf_2027A00 and the coordinate checks read them.
    Refuted when unpacked on a map that does not point to them."""
    evs = [e for e in events(a, "decompressCoordEventData") if GAME_STATE in e.r]
    if not evs:
        return no("no route enters the map")
    here = on_map(u.text, evs)
    if not here:
        return no("used for another map that shares it") if len(dw.walk().uses[a]) > 1 else bad(f"unpacked on map {evs[0].group:02X}:{evs[0].map:02X}", [evs[0].route])
    if has(a, 0x10, "READ") < 0x10 or not any(0x02027A00 in e.r for e in here):
        return bad("not read as four offsets and unpacked to DecompBuf_2027A00")
    rs = used_by(a, "checkCoordinateTrigger", "checkCollision_8030b6a", "checkLayerPriority", kind=1) & {e.route for e in here}
    if not rs:
        return no("unpacked, but no coordinate check read it")
    return yes(f"unpacked on map {here[0].group:02X}:{here[0].map:02X} to DecompBuf_2027A00 after its four offsets are read; the coordinate checks read the result", rs)


def map_gfx(a: int, u) -> Verdict:
    """Claim: the map's background tiles, palette or tilemap. Shown when the map's descriptor word is loaded on that map and the data reaches tile VRAM,
    palette RAM or a screen block. Refuted when it reaches another of the three."""
    want = {"map tileset": "CHAR", "map palette": "PAL", "map tilemap": "MAP"}[u.role]
    rs = {r for x in names_of(a).values() for r in x}
    if not rs or has(u.pos, 4, "READ") < 4:
        return no("no route loads it through this map's descriptor")
    evs = df.events().get(a, [])
    here = on_map(u.text, evs)
    if not evs and u.role == "map palette":       # read from its fifth byte on: the tileset of the same descriptor tells the map
        t = dw.walk().u32(u.pos - 4) & 0x7FFFFFFF
        evs, here = df.events().get(t, []), on_map(u.text, [e for e in df.events().get(t, []) if u.pos - 4 in range(u.pos - 4, u.pos)])
    if not evs:
        return no("its first bytes were not read")
    if not here:
        return no("loaded for another map that shares it") if len(dw.walk().uses[a]) > 1 else bad(f"loaded on map {evs[0].group:02X}:{evs[0].map:02X}", [evs[0].route])
    n = dw.next_symbol(a) - a
    c = {k: has(a, n, k) for k in ("CHAR", "PAL", "MAP")}
    if not c[want]:
        return bad(f"does not reach it: {c}") if any(c.values()) else no("loaded, but did not reach the screen memory")
    if want != "PAL" and c["PAL"] > c[want] or want == "PAL" and c["CHAR"] + c["MAP"]:
        return no(f"its bytes reach more than one kind of memory: {c}")
    if want == "CHAR" and c["CHAR"] < c["MAP"]:
        return bad(f"its bytes are a tilemap: {c}")
    place = {"CHAR": "tile VRAM", "PAL": "palette RAM", "MAP": "a BG screen block"}[want]
    return yes(f"loaded on map {here[0].group:02X}:{here[0].map:02X} through the descriptor word at 0x{u.pos:08X}; {c[want]} bytes reach {place}", [e.route for e in here])


def graphics(a: int, u) -> Verdict:
    """Claim: SIZE bytes copied (or unpacked) to DEST by this list entry or function. Shown when all SIZE bytes were stored at DEST (for LZ77 data: the BIOS
    unpacks it to the stated buffer), and the list word was read. Refuted when the copy reads fewer bytes than stated; a whole copy
    that went elsewhere gets the text of what was seen."""
    rs = {r for x in names_of(a).values() for r in x}
    if not rs:
        return no("no route loads it")
    code = "transfer list" not in u.text and "picked from the table" not in u.text and "Picked from the table" not in u.text
    if not code and has(u.pos, 4, "READ") < 4:
        return no("loaded through another pointer")
    if len(dw.walk().uses[a]) > 1 and code:
        return no("several places load it, and which one ran does not show")
    if m := re.search(r"unpacks to 0x(\w+) bytes in ([^,]+)(?:, then is copied to ([^,]+))?, by entry", u.text):
        evs = [e for e in df.events().get(a, []) if dw.where_to(e.r[1]) == m[2]]
        if not evs:
            return bad(f"not unpacked to {m[2]}")
        if m[3]:
            n = (u.end or dw.next_symbol(a)) - a
            bit = "OBJ" if "OBJ VRAM" in m[3] else "BG" if "BG VRAM" in m[3] else "PAL" if "palette" in m[3] else "RAM"
            if not has(a, n, bit):
                return no(f"unpacked, but nothing reached {m[3]}")
            place = {"OBJ": "OBJ VRAM", "BG": "BG VRAM", "PAL": "the palettes", "RAM": ""}[bit]      # the exact address does not show for LZ77 data
            after = f", then is copied to {place}" if place else ""
            return yes(f"the BIOS unpacks it to {m[2]}" + (f", and the bytes reach {place}" if place else ""), [e.route for e in evs],
                       u.text.replace(f", then is copied to {m[3]}", after))
        return yes(f"the BIOS unpacks it to {m[2]}", [e.route for e in evs])
    if m := re.search(r"(?:Graphics data: )?0x(\w+) bytes (?:copied|that \w+ copies)(?: to (.+?))?(?:, by entry|, picked| with )", u.text):
        size, where = int(m[1], 16), m[2]
        d = uses()[1].get(a, {})
        if where:
            hit = [x for x, n in d.items() if dw.where_to(x) == where and n >= size and (x & 0x1F == 0 or "palette" not in where)]
            full = [x for x, n in d.items() if n >= size and (x >= 0x05000000 or "palette buffer" in dw.where_to(x))]
            if not hit and full and len(full) <= 6 and len(dw.walk().uses[a]) == 1 and has(a, size, "READ") == size \
                    and not (a + size < dw.next_symbol(a) and has(a + size, 4, "READ")):
                at = " and ".join(dict.fromkeys(dw.where_to(x) for x in sorted(full)))
                return yes(f"all 0x{size:X} bytes copied to {at}", rs, re.sub(r" to " + re.escape(where), "", u.text).rstrip(".") + f"; seen copied to {at}.")
            if not hit and full:
                return no("copied whole, but to other places than the text says")
            if not hit and any(dw.where_to(x) == where for x in d):
                return no("the copy to the stated place was not seen whole")
            if not hit:
                return no("no plain copy of all of it was seen")
        else:
            hit = [x for x, n in d.items() if n >= size]
            if not hit:
                return no("no full copy of it was seen")
        if has(a, size, "READ") < size:
            return bad("fewer bytes were read than stated")
        after = has(a + size, 4, "READ") if a + size < dw.next_symbol(a) else 0
        if after:
            return no("other code also reads past the stated size")
        return yes(f"all 0x{size:X} bytes copied to {dw.where_to(hit[0])}", rs)
    if m := re.search(r"LZ77 data that (\w+) unpacks(?: to (.+?))?: 0x", u.text):
        evs = [e for e in df.events().get(a, []) if df.function_at(e.site).startswith("SWI_LZ77") and (not m[2] or dw.where_to(e.r[1]) == m[2])]
        return yes(f"the BIOS unpacks it" + (f" to {m[2]}" if m[2] else ""), [e.route for e in evs]) if evs else no("not unpacked as stated")
    return no("the text has no checkable copy")


def bg_part(a: int, u) -> Verdict:
    """Claim: the palette, tiles or tilemap of an animated background. Shown when LoadBGAnimData reads it through the record and it reaches palette RAM, tile
    VRAM or a screen block. Refuted when it reaches another of the three."""
    want = {"background palette": "PAL", "background graphics": "CHAR", "background tilemap": "MAP"}[u.role]
    rs = used_by(a, "LoadBGAnimData") if want != "PAL" else {r for x in names_of(a).values() for r in x}
    if not rs or has(u.pos, 4, "READ") < 4:
        return no("no route loads the background")
    n = dw.next_symbol(a) - a
    c = {k: has(a, n, k) for k in ("CHAR", "PAL", "MAP")}
    if not c[want]:
        return bad(f"it does not reach it: {c}") if any(c.values()) else no("loaded, but did not reach the screen memory")
    if max(c, key=c.get) != want:
        return no(f"its bytes reach more than one kind of memory: {c}")
    rec = dw.owner(u.pos)
    if len(dw.walk().uses.get(rec, [])) != 1:
        return no("several functions load the record, and which one ran does not show")
    return yes(f"loaded through the record word at 0x{u.pos:08X}; {c[want]} bytes reach " + {"CHAR": "tile VRAM", "PAL": "palette RAM", "MAP": "a BG screen block"}[want], rs)


def banner_record(a: int, u) -> Verdict:
    """Claim: the banner of this kind: a halfword, a handler number, tile column pointers. Shown when the table word of the kind is followed, the handler byte
    picks an address, and every column pointer is followed. Refuted when a column is not."""
    if not followed(u.pos):
        return no("no route shows this banner")
    n = int(re.search(r"then (\d+) pointers", u.text)[1])
    if not has(a + 2, 1, "INDEX"):
        return no("the handler byte was not used")
    got = sum(1 for k in range(n) if has(a + 4 + 4 * k, 4, "READ") == 4)
    if got < n:
        return no(f"{got} of {n} column pointers were read")
    tiles = [dw.walk().u32(a + 4 + 4 * k) for k in range(n)]
    if any(has(t, 0x40, "OBJ_SAME") < 0x40 for t in tiles):
        return no("not every column reached OBJ VRAM")
    return yes(f"battle_dispatchKindEffect_801E792 follows the table word at 0x{u.pos:08X}, the handler byte picks an address, and all {n} columns reach OBJ VRAM",
               used_by(a, "battle_dispatchKindEffect", kind=0) or {r for x in names_of(a).values() for r in x})


def banner_tiles(a: int, u) -> Verdict:
    """Claim: a 0x40-byte tile column of the banners. Shown when a banner record's word is read and exactly 0x40 bytes reach OBJ VRAM unchanged, the lower tile
    0x20 bytes after the upper. Refuted by fewer bytes or another memory."""
    if has(u.pos, 4, "READ") < 4 or not has(a, 1, "READ"):
        return no("no route shows this banner")
    n = has(a, 0x40, "OBJ_SAME")
    return yes(f"read through the banner record word at 0x{u.pos:08X}; all 0x40 bytes reach OBJ VRAM", {r for x in names_of(a).values() for r in x}) if n == 0x40 else bad(f"{n} of 0x40 bytes reach OBJ VRAM")


def anim_script(a: int, u) -> Verdict:
    """Claim: a graphics animation script loaded by that script. Shown when LoadGFXAnim reads its command and the frame routine its frames, and the loading
    command's pointer was read. Refuted when no frame of it is used."""
    rs = used_by(a, "LoadGFXAnim", kind=0) & used_by(a, "ProcessGFXAnims", "sprite_gfxAnimState", kind=0)
    if not rs or has(u.pos, 4, "READ") < 4:
        return no("no route loads it by this command")
    return yes(f"the pointer at 0x{u.pos:08X} is read, LoadGFXAnim takes the command and ProcessGFXAnims the frames", rs)


def tile_source(a: int, u) -> Verdict:
    """Claim: tiles that this animation script copies from by tile number. Shown when the frame builder reads whole tiles from it and they reach BG VRAM
    unchanged, and the script's pointer word was followed. Refuted when they reach no VRAM."""
    rs = used_by(a, "gfx_renderAnimTileSheet", "gfx_copy32ByteBlock", "copyStruct_64bytes", "buildGFXAnimFrame", kind=0)
    if not rs or has(u.pos, 4, "READ") < 4:
        return no("no route shows the animation")
    n = has(a, dw.next_symbol(a) - a, "BG_SAME")
    if len({x.parent for x in dw.walk().uses[a]}) > 1:
        return no("several scripts use it, and the text names one")
    return yes(f"{n} bytes reach BG VRAM, copied by the frame builder tile by tile", rs) if n >= 0x20 else bad("no tile of it reaches BG VRAM")


def transfers(a: int, u) -> Verdict:
    """Claim: a list of n transfers. Shown when the list routine reads all n entries and the 0 that ends it. Refuted when it stops earlier."""
    n = int(re.search(r": (\d+) entries", u.text)[1])
    rs = used_by(a, "QueueGFXTransfersInList", "decompAndCopyData", kind=0)
    if not rs:
        return no("no route uses it")
    return yes(f"the list routine reads all {n} entries and the ending 0", rs) if has(a, 12 * n + 4, "READ") >= 12 * n + 4 else bad("not read to its end")


def navi_list(a: int, u) -> Verdict:
    """Claim: effects that pet_reloadCurNaviEffects applies: (handler offset, argument) pairs until -1. Shown when it walks all pairs to the -1 and each offset picks
    a handler address. Refuted when an offset does not."""
    rs = used_by(a, "pet_reloadCurNaviEffects", kind=0)
    if not rs or not followed(u.pos):
        return no("no route applies it")
    n = int(re.search(r": (\d+) pairs", u.text)[1])
    if any(not has(a + 8 * k, 1, "INDEX") for k in range(n)) or has(a, 8 * n + 4, "READ") < 8 * n + 4:
        return bad("not walked as pairs up to the -1")
    return yes(f"pet_reloadCurNaviEffects takes all {n} pairs up to the -1; each offset picks a handler", rs)


RULES = {
    "enemy setup": enemy_setup, "encounter list": encounter_list, "encounter map table": lambda a, u: pointer_table(a, u, "pickBattleSettingsEntry_80AA5F4"),
    "coordinate event table": lambda a, u: pointer_table(a, u, "decompressCoordEventData_8030aa4"),
    "song header": song_header, "track": song_track, "voice group": voice_group, "wave data": wave, "programmable wave": prog_wave, "no label": not_a_label,
    "palette frame": palette_frame, "panel palette frame": panel_palette, "tile number frame": tile_frame, "tile source": tile_source, "graphics animation script": anim_script,
    "sprite": sprite, "chip icon": chip_gfx, "chip picture": chip_gfx, "chip palette": chip_gfx,
    "mystery data entries": mystery_entries, "mystery data placements": mystery_list, "mystery data contents": mystery_list,
    "compressed text archive": text_archive, "cutscene script": lambda a, u: script(a, u, False), "cutscene camera script": lambda a, u: script(a, u, True), "warp record": warp,
    "coordinate event data": coord_data, "map tileset": map_gfx, "map palette": map_gfx, "map tilemap": map_gfx,
    "graphics source": graphics, "copied data": graphics, "background palette": bg_part, "background graphics": bg_part, "background tilemap": bg_part,
    "banner record": banner_record, "banner tile column": banner_tiles, "transfer list": transfers, "navi effect list": navi_list,
}


@functools.lru_cache(None)
def judged(a: int) -> tuple[Verdict, "dw.Use | None"]:
    """The verdict on a label and the use it is about: a label that several places point to is confirmed for the first place whose claim is shown."""
    us = dw.walk().uses.get(a, [])
    if not us:
        return no("no format walk reaches it"), None
    roles = {u.role for u in us}
    out = None
    for u in us:
        if u.role not in RULES:
            continue
        v = bad(x) if (x := wrong_place(u)) else RULES[u.role](a, u)
        if v.status == "confirmed" and len(roles - {u.role}) and not all(dw.SAME.get(r, r) == dw.SAME.get(u.role, u.role) for r in roles):
            v = no("the walks disagree on what it is")
        if v.status == "confirmed":
            text = v.text or u.text
            if (m := re.search(r" in (\w+)'s map graphics", text)) and not {e.group for e in df.events().get(a, [])} <= groups_named(m[1]):
                v.text = text.replace(m[0], "")        # shown on other maps than the ones the text names
            return v, u
        if out is None or (v.status == "refuted" and out[0].status == "untested"):
            out = v, u
    return out or (no(f"no rule for {', '.join(sorted(roles))}"), None)


@functools.lru_cache(None)
def group_names() -> dict[str, int]:
    text = (ROOT / "bn6f/constants/enums/GameAreas.inc").read_text()
    return {n.replace("_", "").lower(): int(g, 16) for n, g in re.findall(r"new_group (\w+) // 0x(\w+)", text) if not n.startswith("UNUSED")}


def groups_named(words: str) -> set[int]:
    """The map groups that the area words of a name can mean: GreenTown 0x04, Green 0x04 and 0x92, HomepagesComp 0x88."""
    w = re.sub(r"[_\W]", "", words).lower()
    w = w.replace("homepages", "homepage").replace("homepage", "homepages")
    return {g for n, g in group_names().items() if n == w or n.startswith(w) or (g >= 0x80 and n + "comp" == w)}


def wrong_place(u) -> str:
    """The numbers in the text that only say where the followed pointer lies: worked out again from its address."""
    w, s = dw.walk(), dw.elf()
    if m := re.search(r"record 0x(\w+) of (\w+)", u.text):
        return "" if u.pos - 0xC == s[m[2]] + 0x10 * int(m[1], 16) else "another record of the list points here"
    if m := re.search(r"record (\d+) of the random encounter list", u.text):
        lists = [a for a in w.uses if w.uses[a][0].role == "encounter list" and a <= u.pos - 0xC < w.uses[a][0].end]
        return "" if any(u.pos - 0xC == a + 0x10 * int(m[1]) for a in lists) else "another record of the list points here"
    if m := re.search(r"list of entry (\d+) \(type (\d+), flag 0x(\w+)\)", u.text):
        r = dw.owner(u.pos) + 12 * int(m[1])
        ok = u.pos in (r + 4, r + 8) and w.u8(r) == int(m[2]) and w.u16(r + 2) == int(m[3], 16)
        return "" if ok else "the pointer is in another entry"
    if m := re.search(r"of (\w+ \d+ )of \w+.*?: (\d+) samples, (\d+) Hz", u.text):
        a = w.u32(u.pos)
        return "" if (w.u32(a + 12), w.u32(a + 4) // 1024) == (int(m[2]), int(m[3])) else "the wave has another size or rate"
    if m := re.search(r"of the load record (\w+), used by", u.text):
        return "" if s.get(m[1]) == dw.owner(u.pos) else "the pointer is in another record"
    if m := re.search(r"banner record of kind 0x(\w+): halfword 0x(\w+)", u.text):
        a = w.u32(u.pos)
        return "" if u.pos == s["battleBannerTable_801EF84"] + 4 * int(m[1], 16) and w.u16(a) == int(m[2], 16) else "another kind's record"
    return ""


def check(a: int) -> Verdict:
    return judged(a)[0]


# ── the name ─────────────────────────────────────────────────────────────────────────────────────────────

FITS = {      # role -> what a name that is not a placeholder must say to be right about it
    "enemy setup": r"[eE]nemySetup", "encounter list": r"encounterList", "encounter map table": r"encounterMapTable", "song header": r"(?i)song|musicTrackHeader|MusicTrackHeader|TrackTable|TrackPointer",
    "track": r"(?i)track|sequence|pattern", "voice group": r"(?i)voice", "wave data": r"(?i)wave", "programmable wave": r"(?i)wave", "no label": r"^$",
    "palette frame": r"(?i)pal", "panel palette frame": r"(?i)pal", "tile number frame": r"(?i)(tile|anim).*(frame|tile)", "tile source": r"(?i)tile|gfx", "graphics animation script": r"(?i)anim",
    "sprite": r"^sprite_", "chip icon": r"^chipIcon(?!Pal)", "chip picture": r"(?i)chip(image|picture)", "chip palette": r"(?i)chip.*pal",
    "mystery data entries": r"mysteryDataEntries|MapRecords$", "mystery data placements": r"mysteryDataPlacement", "mystery data contents": r"(?i)mysteryDataContents",
    "compressed text archive": r"^(Empty)?CompText|^TextScript", "cutscene script": r"^(?!end_).*([sS]cript|cutscene)", "cutscene camera script": r"^(?!end_)(ccs_|.*[cC]amera)", "warp record": r"^(?!end_).*[wW]arp",
    "coordinate event data": r"Map.*(Data|Comp)|CoordEvent", "coordinate event table": r"Map.*(Table|Pointers)|CoordEvent", "map tileset": r"(?i)tile(?!map)", "map palette": r"(?i)pal", "map tilemap": r"(?i)tilemap",
    "background palette": r"(?i)pal", "background graphics": r"(?i)tile(?!map)|gfx", "background tilemap": r"(?i)tilemap|screenmap", "banner record": r"(?i)banner", "banner tile column": r"(?i)banner|tile",
    "transfer list": r"(?i)transfer", "navi effect list": r"(?i)effect",
}
ENTRY = re.compile(r"^(?:byte|word|dword|off|pt|unk)_[0-9A-Fa-f]{6,8}(?:_\w+)?$")


def name_fits(n: str, u, a: int) -> bool:
    if u.role in ("graphics source", "copied data"):
        size = (u.end or dw.next_symbol(a)) - a
        pal = has(a, size, "PAL") > has(a, size, "BG") + has(a, size, "OBJ")
        return bool(re.search(r"(?i)pal", n) if pal else re.search(r"(?i)gfx|tile(?!map)|^comp_", n)) and not n.startswith("TextScript")
    song = re.search(r"song 0x(\w+)", u.text)
    said = re.search(r"(?:Song|Header|Track|SoundSelect|EntryA|HeaderB|HeaderC|HeaderD)([0-9A-F]{2,3})(?=Header|Track|_|$)", re.sub(r"_[0-9A-F]{7}$", "", n)) if song else None
    if said and int(said[1], 16) not in songs_of(a, u):       # many names count the songs from 1; m4a_SongNumStart counts from 0
        return False
    return bool(re.search(FITS.get(u.role, "$^"), n))


GENERIC = set("""music song sound track data sequence stream channel part seq slot pattern section block record table entry entries header pointer pointers voice group
wave sample sprite gfx comp tile tiles tileset tilemap tilemaps palette palettes graphics image picture obj bg background map maps anim animation frame frames list script
scripts set colors index chip icon mystery contents placement encounter enemy setup cutscene cutscenescript skip ccs camera warp text archive transfer digit column banner
coordinate event compressed blob raw pal variant""".split())      # words that say no more than the rules check
BY_ROLE = {"panel palette frame": "panel battle", "enemy setup": "battle", "encounter list": "battle", "banner record": "battle", "banner tile column": "battle", "chip picture": "battle"}
AREA = re.compile(r"(?i)(acdc|central|cyber_?academy|seaside|green|sky_?acdc|sky|expo_?site|robot_?control|aquarium|judge_?tree|mr_?weather|pavilion|home_?pages?|undernet|underground"
                  r"|graveyard(?:immortal)?)_?(town|area)?")


@functools.lru_cache(None)
def confirmed_words() -> dict[str, set[str]]:
    """confirmed function -> the words of its name"""
    import name_data as nd
    st = nd.entry_statuses()
    return {f: {w.lower() for w in re.findall(r"[A-Z]+(?![a-z])|[A-Z]?[a-z]+", re.sub(r"_[0-9A-Fa-f]{7}$", "", f)) if len(w) > 2}
            for f in df.functions()[1] if st.get(f) == "confirmed"}


WORDS: dict[int, dict[str, str]] = {}


def shown_words(labels) -> None:
    """Fill WORDS: label address -> word -> how the runs show it. A word counts only when it holds for every recorded read of the label, on
    all routes: a confirmed function with the word in its name read it or called the reader, or every read was on one map number.
    One read without it refutes the word. The battle settings of an event are no proof: they stay after the battle."""
    assert not df.SELECT
    for a in labels:
        evs = df.events().get(a, [])
        if not evs:
            continue
        per = []
        for e in evs:
            by = {w: f for q in (e.lr, e.site, e.pc) if q for f in [df.function_at(q)] for w in confirmed_words().get(f, ())}
            per.append(by)
        got = {w: f"every recorded read is by or for a confirmed function with that word, as {per[0][w]}" for w in per[0] if all(w in q for q in per)}
        if len({(e.group, e.map) for e in evs}) == 1:
            got[f"map{evs[0].map}"] = f"every recorded read is on map 0x{evs[0].group:02X}:0x{evs[0].map:02X}"
        WORDS[a] = got


def name_shown(n: str, u, a: int) -> str:
    """"" when the runs show all that the name says, else the word they don't show. A single letter or an address tells variants apart and says nothing."""
    base = re.sub(r"_[0-9A-Fa-f]{7}$", "", n)
    if ENTRY.match(n) or u.stem in (base, n) or re.match(r"(Empty)?CompText[0-9A-F]{7}$|(sprite|comp|ccs|cutscenescript)$", n if n.startswith(("Comp", "Empty")) else base):
        return ""
    if m := AREA.search(base):
        seen = {int(g, 16) for g, _ in MAP.findall(u.text)} or {int(g, 16) for g in re.findall(r"map group 0x(\w+)", u.text)} or {e.group for e in df.events().get(a, [])}
        if not seen or not seen <= groups_named(m[1] + (m[2] or "")):
            return m[0]
        base = base.replace(m[0], "_", 1)
    for t in re.findall(r"[A-Z]+(?![a-z])|[A-Z]?[a-z]+|\d+[A-F]*", base):
        w = t.lower()
        if u.role == "track" and (k := re.search(r"Track (\d+) of", u.text)) and w in (k[1], ["zero", "one", "two", "three", "four", "five", "six", "seven"][min(int(k[1]), 7)]):
            continue
        if w in BY_ROLE.get(u.role, "").split() or w == "pos" and "set_camera_pos" in u.text:
            continue
        if w in WORDS.get(a, {}) or w.isdigit() and f"map{w}" in WORDS.get(a, {}) and re.search(rf"(?i)map_?{w}(?!\d)", base):
            continue
        if w not in GENERIC and len(w) > 1 or w.isdigit():
            return t
    return ""


def songs_of(a: int, u) -> set[int]:
    """The numbers of every song whose header, voice group or track the label is."""
    return {int(k, 16) for x in dw.walk().uses[a] for k in re.findall(r"song 0x(\w+)", x.text)}


# ── routes one by one, and the entries ───────────────────────────────────────────────────────────────────

VERDICTS = df.OUT / "verdicts.tsv"


def judge_route(r: str) -> list[tuple[str, str, str, str]]:
    """The verdicts on what one route alone shows ("" = all of them together): so the entry's repro command replays that route only."""
    df.SELECT[:] = [r] if r else []
    out = []
    for n, a in df.data_labels().items():
        v, u = judged(a)
        if v.status != "untested" or not r:
            out.append((f"{a:08X}", r, v.status, v.why))
    return out


def cmd_judge(a: argparse.Namespace) -> None:
    import multiprocessing as mp
    dw.walk(), dw.all_symbols(), df.functions(), script_layout(), df.data_labels(), df.label_list()      # shared by the workers
    df.done.cache_clear()
    routes = [*df.done(), ""]
    df.done.cache_clear()
    with mp.get_context("fork").Pool(a.j, maxtasksperchild=1) as pool, open(VERDICTS, "w") as f:
        for rows in pool.imap_unordered(judge_route, routes, chunksize=1):
            f.writelines("\t".join(x) + "\n" for x in rows)
    print(f"{len(routes) - 1} routes judged: {VERDICTS.relative_to(ROOT)}")


def verdicts() -> dict[str, dict[str, tuple[str, str]]]:
    """label -> {route or "": (status, why)}. The file has addresses, so a rename needs no new judging."""
    out: dict[str, dict[str, tuple[str, str]]] = collections.defaultdict(dict)
    names = collections.defaultdict(list)
    for n, a in df.data_labels().items():
        names[f"{a:08X}"].append(n)
    for line in VERDICTS.read_text().splitlines():
        a, r, st, why = line.split("\t")
        for n in names.get(a, []):
            out[n][r] = st, why
    return out


def cmd_report(a: argparse.Namespace) -> None:
    vs, lv = verdicts(), levels()
    rows = collections.defaultdict(collections.Counter)
    why = collections.defaultdict(collections.Counter)
    for n, x in df.data_labels().items():
        us = dw.walk().uses.get(x)
        role = us[0].role if us else "no rule"
        st, w = settle(vs[n])[:2]
        rows[role][st] += 1
        if st == "confirmed":
            rows[role]["was " + lv.get(n, "none")] += 1
        else:
            why[role][f"{st}: " + re.sub(r"0x\w+|\d+|\{.*\}|\[.*\]|(?<=map )\w\w:\w\w", "#", w)[:90]] += 1
        if a.refuted and st == "refuted":
            print(f"  REFUTED {n} ({role}): {w}")
    for r, c in sorted(rows.items(), key=lambda x: -sum(x[1].values())):
        print(f"{r}: {dict(c)}   {why[r].most_common(a.why)}")
    print("total", {k: sum(c[k] for c in rows.values()) for k in ("confirmed", "refuted", "untested")})


def settle(v: dict[str, tuple[str, str]]) -> tuple[str, str, str]:
    """(status, why, route): refuted when any route refutes it, else confirmed by the shortest route that shows all of it, else by all together."""
    for r, (st, why) in v.items():
        if st == "refuted":
            return st, why + (f" ({r})" if r else ""), r
    length = {n: e for n, (e, _) in df.routes().items()}
    good = sorted((length.get(r, 0), r, why) for r, (st, why) in v.items() if st == "confirmed" and r)
    if good:
        return "confirmed", good[0][2], good[0][1]
    st, why = v.get("", ("untested", "not judged"))
    return st, why, ""


def levels() -> dict[str, str]:
    import north_star as ns
    return ns.statuses()


def cmd_check(a: argparse.Namespace) -> None:
    if a.route:
        df.SELECT[:] = a.route.split(",")
    for n in a.names:
        v, u = judged(df.data_labels()[n])
        print(f"{n}: {plain(v.text or u.text) if u else ''}\n  {v.status}: {v.why}" + (f" (routes: {', '.join(v.routes[:4])})" if v.routes else ""))


def cmd_promote(a: argparse.Namespace) -> None:
    import yaml

    import name_data as nd
    today, run = datetime.date.today().isoformat(), datetime.datetime.now().strftime("%Y%m%d-%H%M%S")
    vs, lv, defs = verdicts(), levels(), nd.all_data_labels()
    taken = set(dw.elf())
    done, misfits, more, listed, counts = 0, [], [], [], collections.Counter()
    by_route = collections.defaultdict(list)
    for n, x in df.data_labels().items():
        st, why, route = settle(vs[n])
        if st == "confirmed" and lv.get(n) in ("probable", "hypothesis"):
            by_route[route].append(n)
    shown_words(df.data_labels()[n] for names in by_route.values() for n in names)
    for route, names in sorted(by_route.items()):
        df.SELECT[:] = [route] if route else []
        for f in (df.done, df.events, total, uses, judged, song_voices, maps_seen):
            f.cache_clear()
        for n in sorted(names, key=lambda x: df.data_labels()[x]):
            x = df.data_labels()[n]
            v, u = judged(x)
            assert v.status == "confirmed", n
            if (a.rule and u.role != a.rule) or done >= a.limit:
                continue
            path = ROOT / "symbols/db" / f"{n}.yaml"
            old = yaml.safe_load(path.read_text())
            text = plain(v.text or u.text)
            fits, named = name_fits(n, u, x), not ENTRY.match(n)
            words = "".join(f"; {w}: {why}" for w, why in WORDS.get(x, {}).items() if named and w in n.lower().replace("_", "") and w not in GENERIC)
            if named and (word := name_shown(n, u, x)):
                counts[f"{u.role}: left, the name says more than the runs show"] += 1
                more.append((n, word, u.role))
                continue
            if named and not fits:
                counts[f"{u.role}: left, the name is wrong"] += 1
                misfits.append((n, f"{u.stem}_{x:07X}" if u.stem else "", u.role))
                continue
            new = ""
            if not fits and u.stem:
                new = f"{u.stem}_{x:07X}"
                if new in taken and new != n:
                    new = ""
            before = nd.clean(old.get("summary"))
            m = re.match(r"Proposed name: (\w+)\. ?", before)
            reading = before[m.end():] if m else before
            done += 1
            listed.append((n, u.role, route, ("Proposed name: " + new + ". " if new and new != n else "") + text, v.why))
            counts[f"{u.role}: {old['status']} -> confirmed"] += 1
            if a.dry:
                continue
            was, old["status"] = old["status"], "confirmed"
            old["summary"] = (f"Proposed name: {new}. " if new and new != n else "") + text
            if plain(reading) not in text and reading not in str(old.get("details", "")) and not re.match(r"Unidentified|Code label|Named ", reading):
                old["details"] = (str(old["details"]).rstrip() + "\n" if old.get("details") else "") + f"Earlier reading, before the runs: {reading}"
            old["open_questions"] = []
            old.setdefault("evidence", []).append({
                "method": "runtime", "date": today,
                "detail": f"The original game, route {route or '(all recorded routes)'} replayed with every value traced back to the ROM byte it came from: {v.why}{words}.",
                "refs": [str(defs[n][0].relative_to(ROOT)), "tools/confirm_data.py", "tools/data_flow.c"],
                "reproduce": f"python3 tools/data_flow.py run {route} && python3 tools/confirm_data.py check " + (f"--route {route} " if route else "") + n,
                "result": f"confirmed by the rule for: {u.role}"})
            old.setdefault("changes", []).append({"date": today, "what": f"status {was} -> confirmed: the original was seen doing what the entry says",
                                                  "where": f"recomp (the commit of tools/confirm_data.py promote {run})", "tool": "tools/confirm_data.py promote"})
            keys = ["name", "address", "kind", "previous_names", "status", "summary", "interface", "details", "evidence", "changes", "readable_c", "coverage", "related", "open_questions", "sources"]
            out = {k: old[k] for k in keys if k in old} | {k: w for k, w in old.items() if k not in keys}
            path.write_text(yaml.safe_dump(out, sort_keys=False, width=100, allow_unicode=True))
    (df.OUT / "misfits.tsv").write_text("".join(f"{n}\t{new}\t{r}\n" for n, new, r in misfits))
    (df.OUT / "promoted.tsv").write_text("".join("\t".join(x) + "\n" for x in listed))
    (df.OUT / "more.tsv").write_text("".join("\t".join(x) + "\n" for x in more))
    print(f"promote {run}: {done} entries {'would be' if a.dry else ''} confirmed; {len(misfits)} names say something else (build/data-flow/misfits.tsv)")
    for k, c in sorted(counts.items()):
        print(f"  {k}: {c}")


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    p = sub.add_parser("judge"); p.add_argument("-j", type=int, default=5)
    p = sub.add_parser("report"); p.add_argument("--refuted", action="store_true"); p.add_argument("--why", type=int, default=3)
    p = sub.add_parser("check"); p.add_argument("--route", default=""); p.add_argument("names", nargs="+")
    p = sub.add_parser("promote"); p.add_argument("--rule"); p.add_argument("--dry", action="store_true"); p.add_argument("--limit", type=int, default=10**6)
    a = ap.parse_args()
    {"judge": cmd_judge, "report": cmd_report, "check": cmd_check, "promote": cmd_promote}[a.cmd](a)


if __name__ == "__main__":
    main()
