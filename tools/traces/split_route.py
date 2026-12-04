#!/usr/bin/env python3
"""Split a long recorded route at its in-game save prompts into independent sections, each of which
starts from a cold boot and a .sav, so the sections can be replayed (lockstep, digest tests) on
different machines at the same time instead of one after the other.

A route is NAME.trace (inputs by game frame) and NAME.poke (memory writes by game frame), recorded
from power-on with a blank save. A split cuts it where the game offers to save (the bedtime prompt in
Lan's room: "Do you want to save what happened today?"):

  section 1   the route up to the prompt, but with the prompt answered Yes (the recorded player said
              No): the answer is an edit of the inputs (--edit in the spec), then the inputs of the
              route go on until `cut`, and the section runs until `end`, a little after the save
              message ends. Run on the original, it dumps the game's own save memory: section 2's .sav.
  section 2   a cold boot with that .sav, the title screen, Continue (`bringup`), then the route's
              inputs and writes from game frame `resume` (the first frame after the night that is
              the same game state in both runs) on, shifted to this section's own frame numbers:
              route frame f is section frame f - shift, shift = resume - l, where `l` is the
              section frame that matches the route's `resume`. `fixes` adds writes of the game
              variables a reload does not bring back (RNG seeds and the like), and
              `key_repeat_phase` one of the key-repeat phase (see below).

Later splits are more [[section]] tables in the spec: each section but the last ends at a prompt
(`cut`, `edit`), each but the first starts at the `resume` frame after one, from the .sav the section
before it dumps.

The spec is TOML (tools/traces/beastsp.split.toml says what each field means). Commands:

    split_route.py write SPEC            write the sections' .trace and .poke next to the route
    split_route.py sav SPEC [--upto K]   run sections 1..K on the original, in order, and dump each
                                         one's end save as the next one's .sav (host with mgba_run
                                         and the BIOS; the .sav files are git-ignored, never commit
                                         them: they come from running the original game)
    split_route.py seed SPEC K           write section K's start state: run the unsplit route on the
                                         original to its `resume` frame and take the memory ranges listed
                                         as `seed` for K (game variables the save does not restore) into
                                         K's `fixes` file, as pokes landing at the end of section frame
                                         `l`; then run `write` again
    split_route.py check SPEC K DIGESTS [--until G]
                                         digest test: replay section K on the original (digest at the
                                         end of every 20th frame) and compare palette, VRAM and OAM with
                                         DIGESTS, the unsplit route's digest lines (mgba_run
                                         --digest-point end; every 4th frame covers any shift that is a
                                         multiple of 4, the orig.txt of tools/lockstep.sh every 20th),
                                         at the matching route frames
    split_route.py resets TRACE [--verify]
                                         the soft resets in a recorded route: frames where A, B, Select
                                         and Start are all held and one of them is newly pressed (the
                                         key test of main_static_screen_fade_8000454); with --verify,
                                         replay TRACE on the original and keep only those after which
                                         the game really rebooted (see "Soft resets" below)

Key-repeat phase. main_updateJoypad_80003E4 steps eJoypad_LowSensitivityTimer (0..4) once per game
frame, together with the game frame counter, and nothing else writes it, so from a cold boot it reads
(game frame) mod 5 in every run. A section's frames are the route's minus `shift`; with the shift
65536 that keeps the u16 frame counter equal, the section's phase is 65536 mod 5 = 1 behind for good,
and a held direction repeats a frame apart (a menu cursor stops one entry further). A save does not
hold the phase and copying the dumped byte is a frame late (the dump is taken after that frame's
joypad update), so `key_repeat_phase = true` makes `write` set it at `l` to what the unsplit run has
there: resume mod 5.

Stale VRAM. A cold boot and Continue leave VRAM and the game's palette buffers where the game has not
written since as the title screen left them, the unsplit run as New Game and section 1's play did;
their raw digests differ until the game has written over them. Nothing copies them: they are game
graphics and live state of the unsplit run. On beastsp_s2 the last of it (title-screen sprite tiles that
only New Game clears) goes at the recorded player's soft reset (section frame 247085), and no input
before `l` reaches code that clears it (docs/PROCESS.md, "Stale VRAM").

Landing. Every section after the first starts from a save, so its lag frames (game frames that take
two hardware frames) do not fall where they did in the unsplit run, and a write given by game frame
G lands where that section's lag puts it: on the original a frame later than the measured LANDED in
places where the unsplit run lagged and the section does not. Such sections' .poke files therefore
start with a "# poke-live" line: tools/common.sh poke_args then lands every write by LANDED in every
ROM, the original included, which is where the unsplit original's write landed.

Soft resets. main_static_screen_fade_8000454 reboots the game (entryRomInit_800023C,
main_initToolkitAndOtherSubsystems) when A+B+Select+Start are held, one of them is newly pressed,
a screen fade is active and the main mode (i_joGameSubsysSel) is not 0x10; the reboot leaves the
main mode at 0x10 (title) and the u16 frame counter running. A press without a fade does nothing,
so the key test alone over-counts: `resets --verify` reads the main mode 3 frames before and after
each press on the original. They are split points that need no save prompt: the game after one
depends only on the save and the RNG, not on stale VRAM (the reboot clears it).

The pure parts (parsing, key edits, frame shifting) are the functions below and are tested in
tools/traces/test_split_route.py.
"""
from __future__ import annotations

import argparse
import os
import re
import shlex
import subprocess
import sys
import tomllib
from dataclasses import dataclass, field

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))

KEY_BITS = {"A": 0, "B": 1, "Select": 2, "Start": 3, "Right": 4, "Left": 5, "Up": 6, "Down": 7, "R": 8, "L": 9}
IDLE = 0x3FF  # KEYINPUT is active low: all ten bits set is nothing pressed


@dataclass(frozen=True)
class KeyEvent:
    """From game frame `frame` on, the keys read `keys` (KEYINPUT, active low)."""

    frame: int
    keys: int


@dataclass(frozen=True)
class Poke:
    """A line of a .poke file: writes `spec` ("addr=value/size,...") at game frame `frame`; `landed` is
    the frame the original's write landed on (the "G:L" form), for the port, or None."""

    frame: int
    landed: int | None
    spec: str


@dataclass(frozen=True)
class Edit:
    """In game frames [start, stop) of the route, release the `release` keys and hold the `press` keys."""

    start: int
    stop: int
    release: tuple[str, ...] = ()
    press: tuple[str, ...] = ()


def mask(names: tuple[str, ...] | list[str]) -> int:
    """The KEYINPUT bits of the named keys."""
    return sum(1 << KEY_BITS[n] for n in names)


def parse_trace(text: str) -> list[KeyEvent]:
    """The `game_frame,0xKEYS` lines of a trace, in order; comments and the `# end` line are dropped."""
    events: list[KeyEvent] = []
    for line in text.splitlines():
        line = line.strip()
        if not line or line.startswith("#"):
            continue
        frame, _, keys = line.partition(",")
        events.append(KeyEvent(int(frame), int(keys, 0)))
    return events


def parse_poke(text: str) -> list[Poke]:
    """The lines `G1[:G2] addr=value/size,...` of a .poke file, in order."""
    pokes: list[Poke] = []
    for line in text.splitlines():
        line = line.strip()
        if not line or line.startswith("#"):
            continue
        head, _, spec = line.partition(" ")
        first, _, landed = head.partition(":")
        pokes.append(Poke(int(first), int(landed) if landed else None, spec))
    return pokes


def keys_at(events: list[KeyEvent], frame: int) -> int:
    """The keys held during `frame`: the last event at or before it (nothing pressed before the first)."""
    held = IDLE
    for ev in events:
        if ev.frame > frame:
            break
        held = ev.keys
    return held


def apply_edits(events: list[KeyEvent], edits: list[Edit], end: int) -> list[KeyEvent]:
    """The events with each edit applied: frames in [start, stop) have the released keys up (bit set,
    active low) and the pressed keys down. `end` bounds the walk (the last frame that matters)."""
    boundaries = {ev.frame for ev in events} | {e.start for e in edits} | {e.stop for e in edits}
    out: list[KeyEvent] = []
    for frame in sorted(b for b in boundaries if b < end):
        keys = keys_at(events, frame)
        for e in edits:
            if e.start <= frame < e.stop:
                keys = (keys | mask(e.release)) & ~mask(e.press) & IDLE
        out.append(KeyEvent(frame, keys))
    return normalize(out)


def normalize(events: list[KeyEvent]) -> list[KeyEvent]:
    """One event per frame (the last wins) and none that repeats the keys before it (the first one
    stays whatever it is: a trace starts with its frame 0 line)."""
    last_per_frame: dict[int, int] = {}
    for ev in events:
        last_per_frame[ev.frame] = ev.keys
    out: list[KeyEvent] = []
    for frame in sorted(last_per_frame):
        if out and out[-1].keys == last_per_frame[frame]:
            continue
        out.append(KeyEvent(frame, last_per_frame[frame]))
    return out


def cut_trace(events: list[KeyEvent], cut: int) -> list[KeyEvent]:
    """The route's inputs for frames below `cut`, then everything released from `cut` on."""
    kept = [ev for ev in events if ev.frame < cut]
    return normalize(kept + [KeyEvent(cut, IDLE)])


def shifted_trace(events: list[KeyEvent], resume: int, shift: int, bringup: list[KeyEvent]) -> list[KeyEvent]:
    """A section that starts at route frame `resume`: its bringup (title screen, Continue), then the
    route's inputs from `resume` on at frame - shift. The key state of the frame before `resume` is
    carried over to section frame resume - shift - 1 and that of `resume` itself to resume - shift, so a
    key held across `resume` is not a fresh press in the section."""
    l = resume - shift
    if bringup and bringup[-1].frame >= l - 1:
        raise ValueError(f"the bringup runs to frame {bringup[-1].frame}, past l - 1 = {l - 1}")
    out = list(bringup)
    out.append(KeyEvent(l - 1, keys_at(events, resume - 1)))
    out.append(KeyEvent(l, keys_at(events, resume)))
    out.extend(KeyEvent(ev.frame - shift, ev.keys) for ev in events if ev.frame > resume)
    return normalize(out)


def padded_bringup(bringup: list[KeyEvent], pad: int) -> list[KeyEvent]:
    """The bringup with every event after frame 0 delayed by `pad` frames (the game waits at the title
    screen, so this moves where the section's first controllable frame falls)."""
    return [KeyEvent(ev.frame + pad if ev.frame > 0 else 0, ev.keys) for ev in bringup]


def section_pokes(pokes: list[Poke], first: int, last: int, shift: int, fixes: list[Poke]) -> list[Poke]:
    """The route's writes at frames in [first, last) at their section frames (frame - shift, the
    landing frame too), plus the section's own `fixes` (already in section frames), in frame order."""
    out = [
        Poke(p.frame - shift, None if p.landed is None else p.landed - shift, p.spec)
        for p in pokes
        if first <= p.frame < last
    ]
    out.extend(fixes)
    return sorted(out, key=lambda p: p.frame)  # stable: the route's order is kept within a frame


def format_trace(events: list[KeyEvent], comments: list[str]) -> str:
    lines = ["# gbarecomp-keyinput-v1"] + [f"# {c}" for c in comments]
    lines += [f"{ev.frame},0x{ev.keys:03X}" for ev in events]
    return "\n".join(lines) + "\n"


# The first line of the .poke of a section that starts from a save (tools/common.sh poke_args reads it).
POKE_LIVE = (
    "# poke-live: every ROM, the original too, lands each write on its LANDED frame: this section starts "
    "from a save, so the original's lag frames are not where they were in the unsplit run\n"
)


def format_poke(pokes: list[Poke], live: bool = False) -> str:
    """The .poke text; `live` adds the POKE_LIVE line (then every write must have its landing frame)."""
    if live and any(p.landed is None for p in pokes):
        raise ValueError("a poke-live file needs a landing frame on every line")
    return (POKE_LIVE if live else "") + "".join(
        f"{p.frame}{'' if p.landed is None else ':' + str(p.landed)} {p.spec}\n" for p in pokes
    )


# ---- the spec ---------------------------------------------------------------------------------


@dataclass
class Section:
    """One section of a split route, in the route's own frame numbers unless said otherwise."""

    index: int  # 1-based
    name: str  # file stem, next to the route
    first: int  # first route frame whose inputs and writes it takes (0 for section 1)
    resume: int  # route frame matching `l` (the same game state; unused for section 1)
    l: int  # the section's own frame matching `resume` (0 for section 1)
    cut: int  # the route's inputs are kept below this route frame, released from it on
    end: int  # the section runs until this section frame (exclusive, mgba_run --until-game-frame)
    edits: list[Edit] = field(default_factory=list)
    bringup: list[KeyEvent] = field(default_factory=list)
    fixes: list[Poke] = field(default_factory=list)
    seed: list[tuple[int, int]] = field(default_factory=list)  # (address, size) game variables `seed` copies
    key_repeat_phase: bool = False  # set the key-repeat phase at `l` to the unsplit run's (see the docstring)
    fixes_path: str = ""  # the file `fixes` come from (may not exist yet: `seed` writes it)
    last: bool = False  # the final section: no cut, takes the route to its end

    @property
    def shift(self) -> int:
        return self.resume - self.l


def load_spec(path: str) -> tuple[str, list[Section]]:
    """(route stem, sections) from the TOML spec; file names in it are relative to the spec's directory."""
    base = os.path.dirname(os.path.abspath(path))
    with open(path, "rb") as fh:
        spec = tomllib.load(fh)
    bringup = parse_trace("\n".join(spec["bringup"]))
    sections: list[Section] = []
    for i, sp in enumerate(spec["section"], start=1):
        fixes: list[Poke] = []
        fixes_path = os.path.join(base, sp["fixes"]) if "fixes" in sp else ""
        if fixes_path and os.path.exists(fixes_path):
            with open(fixes_path) as fh:
                fixes = parse_poke(fh.read())
        resume = sp.get("resume", 0)
        sections.append(Section(
            index=i,
            name=sp["name"],
            first=resume,
            resume=resume,
            l=sp.get("l", 0),
            cut=sp.get("cut", 0),
            end=sp["end"],
            edits=[
                Edit(e["start"], e["stop"], tuple(e.get("release", ())), tuple(e.get("press", ())))
                for e in sp.get("edit", [])
            ],
            bringup=padded_bringup(bringup, sp.get("pad", 0)) if i > 1 else [],
            fixes=fixes,
            fixes_path=fixes_path,
            seed=[parse_range(r) for r in sp.get("seed", [])],
            key_repeat_phase=sp.get("key_repeat_phase", False),
            last=i == len(spec["section"]),
        ))
    return os.path.join(base, spec["route"]), sections


JOYPAD_REPEAT_PHASE = 0x0200A283  # eJoypad_LowSensitivityTimer (eJoypad 0x0200A270 + 0x13)


def key_repeat_phase_poke(resume: int, l: int) -> Poke:
    """The write that gives the section at the end of its frame `l` the key-repeat phase the unsplit run
    has at the end of route frame `resume`: resume mod 5 (it steps with the frame counter from a cold
    boot and is never reset)."""
    return Poke(l - 1, l, f"0x{JOYPAD_REPEAT_PHASE:x}=0x{resume % 5:x}/1")


def build_section(sec: Section, trace: list[KeyEvent], pokes: list[Poke], route_end: int) -> tuple[str, str]:
    """(trace text, poke text) of one section."""
    if sec.index == 1:
        events = cut_trace(apply_edits(trace, sec.edits, sec.cut), sec.cut)
        last_poke = sec.cut
        comment = f"section 1 of a split of the route: route frames 0..{sec.cut}, edits {sec.edits}, runs to {sec.end}"
    else:
        src = apply_edits(trace, sec.edits, sec.cut) if sec.edits else trace
        if not sec.last:
            src = cut_trace(src, sec.cut)
        events = shifted_trace(src, sec.resume, sec.shift, sec.bringup)
        last_poke = route_end if sec.last else sec.cut
        comment = (
            f"section {sec.index} of a split of the route: cold boot with the previous section's save, "
            f"route frame {sec.resume} = frame {sec.l} here (shift {sec.shift})"
        )
    first_poke = sec.first if sec.index > 1 else 0
    fixes = sec.fixes + ([key_repeat_phase_poke(sec.resume, sec.l)] if sec.index > 1 and sec.key_repeat_phase else [])
    out_pokes = section_pokes(pokes, first_poke, last_poke, sec.shift if sec.index > 1 else 0, fixes)
    return format_trace(events, [comment]), format_poke(out_pokes, live=sec.index > 1)


# ---- running mgba_run -------------------------------------------------------------------------

_DIGEST = re.compile(r"digest game=(\d+) hw=(\d+) (ewram=\S+) (pal=\S+) (vram=\S+) (oam=\S+)")


RESET_KEYS = mask(("A", "B", "Select", "Start"))
TITLE_MODE = 0x10  # i_joGameSubsysSel after a reboot; main_static_screen_fade_8000454 does nothing in it


def soft_reset_presses(events: list[KeyEvent]) -> list[int]:
    """The frames where A, B, Select and Start are all held and at least one of them was not held the
    frame before: the key half of main_static_screen_fade_8000454's reboot test."""
    out: list[int] = []
    prev = IDLE
    for ev in normalize(events):
        held = ~ev.keys & RESET_KEYS
        if held == RESET_KEYS and (~prev & RESET_KEYS) != RESET_KEYS:
            out.append(ev.frame)
        prev = ev.keys
    return out


def rebooted(before: int, after: int) -> bool:
    """A press rebooted the game if the main mode went from something else to TITLE_MODE."""
    return before != TITLE_MODE and after == TITLE_MODE


def elf_symbol(name: str) -> int:
    """The address of `name` in the original's ELF (bn6f.elf next to the ROM)."""
    sys.path.insert(0, os.path.join(ROOT, "tools"))
    import gamepaths

    env = dict(os.environ, PATH=os.path.expanduser("~/arm13/usr/bin") + ":" + os.environ["PATH"])
    out = subprocess.run(["arm-none-eabi-nm", gamepaths.ORIG_ELF], check=True, capture_output=True, text=True,
                         env=env).stdout
    for line in out.splitlines():
        parts = line.split()
        if len(parts) == 3 and parts[2] == name:
            return int(parts[0], 16)
    raise SystemExit(f"{name} not in {gamepaths.ORIG_ELF}")


def _poke_args(rom: str, trace: str) -> list[str]:
    """tools/common.sh's poke_args: --save, --poke-at ... for the trace's sidecars (the one implementation)."""
    cmd = f'ROOT={shlex.quote(ROOT)}; . "$ROOT/tools/common.sh"; poke_args {shlex.quote(rom)} {shlex.quote(trace)}'
    env = dict(os.environ, PATH=os.path.expanduser("~/arm13/usr/bin") + ":" + os.environ["PATH"])
    out = subprocess.run(["bash", "-c", cmd], check=True, capture_output=True, text=True, env=env).stdout
    return out.split()


def run_original(trace: str, until: int, extra: list[str]) -> str:
    """Replay `trace` on the original ROM to game frame `until`; mgba_run's output."""
    sys.path.insert(0, os.path.join(ROOT, "tools"))
    import gamepaths

    cmd = [
        gamepaths.MGBA_RUN, gamepaths.ORIG_ROM, "--quiet", "--frames", "100000000", "--bios", gamepaths.GBA_BIOS,
        "--input", trace, "--game-frame-addr", gamepaths.GAME_FRAME_ADDR, "--until-game-frame", str(until),
        "--digest-point", "end",
    ] + _poke_args(gamepaths.ORIG_ROM, trace) + extra
    return subprocess.run(cmd, check=True, capture_output=True, text=True).stdout


def read_digests(text: str) -> dict[int, tuple[str, ...]]:
    """Game frame -> (pal, vram, oam) of every digest line in `text`."""
    out: dict[int, tuple[str, ...]] = {}
    for m in _DIGEST.finditer(text):
        out[int(m.group(1))] = m.group(4, 5, 6)
    return out


PARTS = ("pal", "vram", "oam")


def compare_digests(section: dict[int, tuple[str, ...]], route: dict[int, tuple[str, ...]], shift: int, first: int,
                    last: int) -> tuple[int, int, list[int], dict[str, int]]:
    """Compare palette/VRAM/OAM of section frame f with route frame f + shift for every section
    frame f in [first, last]: (checkpoints compared, checkpoints with all three equal, section frames
    that differ, how many checkpoints each of pal/vram/oam differs at)."""
    compared = 0
    bad: list[int] = []
    per_part = {p: 0 for p in PARTS}
    for f in sorted(section):
        if f < first or f > last or f + shift not in route:
            continue
        compared += 1
        differing = [p for p, a, b in zip(PARTS, section[f], route[f + shift]) if a != b]
        for p in differing:
            per_part[p] += 1
        if differing:
            bad.append(f)
    return compared, compared - len(bad), bad, per_part


def parse_range(text: str) -> tuple[int, int]:
    """"0x6000000+0x18000" -> (0x6000000, 0x18000): an address and a size in bytes (multiples of 4)."""
    addr, _, size = text.partition("+")
    return int(addr, 0), int(size, 0)


# the regions mgba_run --dump-mem-at-when writes, by the top byte of the address
REGIONS = {0x02: ("ewram", 0x02000000), 0x03: ("iwram", 0x03000000), 0x05: ("pal", 0x05000000),
           0x06: ("vram", 0x06000000), 0x07: ("oam", 0x07000000)}


def seed_pokes(dumps: dict[str, bytes], ranges: list[tuple[int, int]], frame: int, landed: int | None = None,
               words_per_line: int = 600) -> list[Poke]:
    """Pokes of 32-bit words at `frame` (landing on `landed`, see Poke) that write each (address, size)
    range with what `dumps` (by region name) holds there (lines of at most words_per_line words: mgba_run
    reads a line into a 16 KB buffer)."""
    pokes: list[Poke] = []
    for addr, size in ranges:
        name, base = REGIONS[addr >> 24]
        blob = dumps[name][addr - base:addr - base + size]
        if len(blob) != size or addr % 4 or size % 4:
            raise ValueError(f"range 0x{addr:x}+0x{size:x} is outside {name} or not word aligned")
        words = [int.from_bytes(blob[i:i + 4], "little") for i in range(0, size, 4)]
        for start in range(0, len(words), words_per_line):
            chunk = words[start:start + words_per_line]
            spec = ",".join(f"0x{addr + 4 * (start + i):x}=0x{w:x}/4" for i, w in enumerate(chunk))
            pokes.append(Poke(frame, landed, spec))
    return pokes


def cmd_seed(spec_path: str, k: int) -> int:
    route, sections = load_spec(spec_path)
    sec = sections[k - 1]
    if k < 2 or not sec.seed or not sec.fixes_path:
        raise SystemExit(f"section {k} needs a `seed` list and a `fixes` file in the spec (and is not section 1)")
    prefix = os.path.join(os.path.dirname(route), f".seed_{sec.name}")
    # `--dump-mem-at-when G + 1` is the state when frame G's work is done (what a digest at G is)
    at = sec.resume + 1
    run_original(route + ".trace", sec.resume + 2, ["--dump-mem-at-when", str(at), prefix])
    dumps: dict[str, bytes] = {}
    for name in ("ewram", "iwram", "pal", "vram", "oam", "save", "ior"):
        path = f"{prefix}_{at}.{name}.bin"
        if os.path.exists(path):
            with open(path, "rb") as fh:
                dumps[name] = fh.read()
            os.remove(path)
    # The dump is the state when section frame l's work is done, so it must land at main_awaitFrame's
    # entry with the counter reading l (the end of frame l's work): LANDED is l, which the section's
    # "# poke-live" line makes every ROM use. (A plain "l" line landed there on the port but a frame
    # later on the original, which put the RNG and the palette phase one frame back on the original
    # only; the "at=" of mgba_run's poke lines shows where each write landed.)
    with open(sec.fixes_path, "w") as fh:
        fh.write(format_poke(seed_pokes(dumps, sec.seed, sec.l - 1, sec.l)))
    print(f"{sec.fixes_path}: {len(sec.seed)} ranges of route frame {sec.resume} as pokes at frame {sec.l}")
    return 0


def trace_path(route: str, sec: Section, ext: str) -> str:
    return os.path.join(os.path.dirname(route), sec.name + ext)


def cmd_write(spec_path: str) -> int:
    route, sections = load_spec(spec_path)
    with open(route + ".trace") as fh:
        trace = parse_trace(fh.read())
    with open(route + ".poke") as fh:
        pokes = parse_poke(fh.read())
    route_end = max(ev.frame for ev in trace) + 1
    for sec in sections:
        if sec.index == 1:
            late = [p for p in pokes if sec.edits and sec.edits[0].start < p.frame < sec.cut]
            if late:
                print(f"warning: {len(late)} route writes lie between the prompt and the cut of section 1", file=sys.stderr)
        t, p = build_section(sec, trace, pokes, route_end)
        with open(trace_path(route, sec, ".trace"), "w") as fh:
            fh.write(t)
        with open(trace_path(route, sec, ".poke"), "w") as fh:
            fh.write(p)
        print(f"{sec.name}: {t.count(chr(10))} trace lines, {p.count(chr(10))} poke lines, shift {sec.shift}")
    return 0


def cmd_sav(spec_path: str, upto: int | None) -> int:
    route, sections = load_spec(spec_path)
    for sec, nxt in zip(sections, sections[1:]):
        if upto is not None and sec.index > upto:
            break
        out = trace_path(route, nxt, ".sav")
        run_original(trace_path(route, sec, ".trace"), sec.end, ["--dump-save", out])
        print(f"{nxt.name}.sav written by {sec.name} on the original ({os.path.getsize(out)} bytes)")
    return 0


def cmd_check(spec_path: str, k: int, digests_path: str, until: int | None) -> int:
    route, sections = load_spec(spec_path)
    sec = sections[k - 1]
    with open(digests_path) as fh:
        reference = read_digests(fh.read())
    last = until if until is not None else sec.end
    out = run_original(trace_path(route, sec, ".trace"), last + 1, ["--digest-every", "20"])
    mine = read_digests(out)
    compared, matched, bad, per_part = compare_digests(mine, reference, sec.shift, sec.l, last)
    print(f"{sec.name}: {compared} checkpoints compared from frame {sec.l} (route frame {sec.resume}), "
          f"{matched} match, {len(bad)} differ")
    if bad:
        print("differing checkpoints by part: " + ", ".join(f"{p} {n}" for p, n in per_part.items()))
        print(f"first difference at section frame {bad[0]} (route frame {bad[0] + sec.shift}); "
              f"last at {bad[-1]}; first ten: {bad[:10]}")
        return 1
    return 0


def cmd_resets(trace: str, verify: bool) -> int:
    with open(trace) as f:
        presses = soft_reset_presses(parse_trace(f.read()))
    if not verify:
        print("\n".join(map(str, presses)))
        return 0
    if 2 * len(presses) > 64:  # mgba_run --dump-mem-at-when takes at most 64 frames
        raise SystemExit(f"{len(presses)} presses: verify at most 32 at a time")
    mode_off = elf_symbol("i_joGameSubsysSel") - 0x02000000
    frames = [g for f in presses for g in (f - 3, f + 3)]
    import tempfile

    with tempfile.TemporaryDirectory() as tmp:
        run_original(trace, presses[-1] + 4, ["--dump-mem-at-when", ",".join(map(str, frames)), f"{tmp}/d"])

        def mode(g: int) -> int:
            with open(f"{tmp}/d_{g}.ewram.bin", "rb") as f:
                return f.read()[mode_off]

        for f in presses:
            b, a = mode(f - 3), mode(f + 3)
            print(f"{f} main mode {b:#04x} -> {a:#04x}: {'reset' if rebooted(b, a) else 'no reset'}")
    return 0


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    w = sub.add_parser("write")
    w.add_argument("spec")
    s = sub.add_parser("sav")
    s.add_argument("spec")
    s.add_argument("--upto", type=int)
    g = sub.add_parser("seed")
    g.add_argument("spec")
    g.add_argument("section", type=int)
    c = sub.add_parser("check")
    c.add_argument("spec")
    c.add_argument("section", type=int)
    c.add_argument("digests")
    c.add_argument("--until", type=int)
    r = sub.add_parser("resets")
    r.add_argument("trace")
    r.add_argument("--verify", action="store_true")
    a = ap.parse_args(argv)
    if a.cmd == "resets":
        return cmd_resets(a.trace, a.verify)
    if a.cmd == "write":
        return cmd_write(a.spec)
    if a.cmd == "sav":
        return cmd_sav(a.spec, a.upto)
    if a.cmd == "seed":
        return cmd_seed(a.spec, a.section)
    return cmd_check(a.spec, a.section, a.digests, a.until)


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
