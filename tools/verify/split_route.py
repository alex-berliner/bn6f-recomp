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
                                         them: they come from running the original game); a soft-reset
                                         section's .sav is instead the unsplit run's save memory at its
                                         reset (a replay of the route per section, side by side),
                                         section 1's a copy of the route's .sav
    split_route.py seed SPEC [K ...]     write the start state of sections K (default: every section
                                         with a `seed` list): run the unsplit route on the original once
                                         and take the memory ranges listed as `seed` (game variables the
                                         save does not restore) at each one's `resume` into its `fixes`
                                         file, as pokes landing at the end of section frame `l` (frame 0
                                         for a soft-reset section); then run `write` again
    split_route.py check SPEC K DIGESTS [--until G]
                                         digest test: replay section K on the original (digest at the
                                         end of every 20th frame) and compare palette, VRAM and OAM with
                                         DIGESTS, the unsplit route's digest lines (mgba_run
                                         --digest-point end; every 4th frame covers any shift that is a
                                         multiple of 4, the orig.txt of tools/verify/lockstep.sh every 20th),
                                         at the matching route frames
    split_route.py stale SPEC [K ...] [--samples N]
                                         where the digest test differs: dump palette, VRAM and OAM of
                                         soft-reset sections K (default all) and of the unsplit run at N
                                         frames spread over each section, and count the differing bytes
                                         that are stale (unchanged in both runs since the section's
                                         first frame: left from before the reset in the unsplit run,
                                         from the cold boot in the section); exit 1 if any is not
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

Soft-reset sections (`reset = true`, tools/traces/beastsp.resets.toml). A route can be split at its soft
resets instead: section 1 is the route from power-on up to and including the first reset frame, and
every later section starts right after a reset and ends with the next one. `resume` is the route frame
whose work runs the reboot: the press `resets` lists + 1 (keys are read a frame before the work they
drive); `cut` is the route frame after the section's last (the next press + 2). Such a section is a cold boot with the unsplit run's save memory at
the reset (`sav`), nothing pressed in frame 0 (the cold boot's init, which is the reboot's init plus
SeedRNG), and at the end of frame 0 (main_awaitFrame's first entry) writes that make it the unsplit
run's state after the reset frame: the u16 frame counter set to l = resume mod 65536 (the reboot does
not clear it; mgba_run's unwrapped counter jumps from 0 to l, so section frame f is route frame
f + shift with shift = resume - l, a multiple of 65536, and the counter, the key-repeat phase's partner,
reads the same in both runs), and its `seed` game variables (the RNG words, which the reboot leaves
running, the reset cooldown, the joypad state). Then the route's keys of frame `resume` and its inputs
and writes after it, shifted. The recorded player's own title screen and Continue load the save; no
bringup, no edit, no stale VRAM (the reboot clears it in both runs).

The pure parts (parsing, key edits, frame shifting) are the functions below and are tested in
tools/verify/test_split_route.py.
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
    held, i = IDLE, 0  # walk the sorted events once: the keys held at `frame` are the last event at or before it
    for frame in sorted(b for b in boundaries if b < end):
        while i < len(events) and events[i].frame <= frame:
            held = events[i].keys
            i += 1
        keys = held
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
    seed: list[tuple[int, int, int]] = field(default_factory=list)  # (address, size, k): game variables `seed`
    # copies from the unsplit run's dump at route frame resume + k (see parse_seed)
    key_repeat_phase: bool = False  # set the key-repeat phase at `l` to the unsplit run's (see the docstring)
    fixes_path: str = ""  # the file `fixes` come from (may not exist yet: `seed` writes it)
    last: bool = False  # the final section: no cut, takes the route to its end
    reset: bool = False  # starts right after the route's soft reset at route frame `resume` (see the docstring)

    @property
    def shift(self) -> int:
        return self.resume - self.l


def load_spec(path: str) -> tuple[str, list[Section]]:
    """(route stem, sections) from the TOML spec; file names in it are relative to the spec's directory."""
    base = os.path.dirname(os.path.abspath(path))
    with open(path, "rb") as fh:
        spec = tomllib.load(fh)
    bringup = parse_trace("\n".join(spec.get("bringup", [])))
    sections: list[Section] = []
    for i, sp in enumerate(spec["section"], start=1):
        if sp.get("reset", False):
            sections.append(reset_section(i, sp, base, last=i == len(spec["section"])))
            continue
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
            seed=[parse_seed(r) for r in sp.get("seed", [])],
            key_repeat_phase=sp.get("key_repeat_phase", False),
            last=i == len(spec["section"]),
        ))
    return os.path.join(base, spec["route"]), sections


def read_fixes(path: str) -> list[Poke]:
    if path and os.path.exists(path):
        with open(path) as fh:
            return parse_poke(fh.read())
    return []


COUNTER_WRAP = 65536  # iCurrFrame is a u16


def reset_section(index: int, sp: dict, base: str, last: bool) -> Section:
    """A section that starts right after the route's soft reset at route frame `resume` (see "Soft-reset
    sections" in the docstring): l = resume mod 65536, the shift a multiple of 65536; `cut` is the route
    frame after the section's last one (the next reset + 1, or the route's end), `end` follows from it."""
    resume = sp["resume"]
    l = resume % COUNTER_WRAP
    fixes_path = os.path.join(base, sp["fixes"]) if "fixes" in sp else ""
    return Section(
        index=index,
        name=sp["name"],
        first=resume + 1,
        resume=resume,
        l=l,
        cut=sp["cut"],
        end=sp["cut"] - (resume - l),
        edits=[
            Edit(e["start"], e["stop"], tuple(e.get("release", ())), tuple(e.get("press", ())))
            for e in sp.get("edit", [])
        ],
        bringup=[KeyEvent(0, IDLE)],
        fixes=read_fixes(fixes_path),
        fixes_path=fixes_path,
        seed=[parse_seed(r) for r in sp.get("seed", [])],
        last=last,
        reset=True,
    )


def reset_trace(events: list[KeyEvent], resume: int, shift: int) -> list[KeyEvent]:
    """A soft-reset section's inputs: nothing at frame 0 (the cold boot's init; the counter write at its
    end makes the next frame l + 1), then the route's keys of `resume` at l = resume - shift and the
    route's inputs after it, shifted."""
    l = resume - shift
    out = [KeyEvent(0, IDLE), KeyEvent(l, keys_at(events, resume))]
    out.extend(KeyEvent(ev.frame - shift, ev.keys) for ev in events if ev.frame > resume)
    return normalize(out)


GAME_FRAME = 0x0200A210  # iCurrFrame (the toolkit's CurFramePtr, mgba_run --game-frame-addr 0x020093D4 points at it)


def frame_counter_poke(l: int) -> Poke:
    """The write at the end of a soft-reset section's frame 0 (main_awaitFrame's first entry, the cold
    boot's init done) that sets the u16 frame counter to l, what the unsplit run's reads after its reset
    frame; mgba_run's unwrapped counter then jumps from 0 to l (a forward step is taken as is)."""
    return Poke(0, 0, f"0x{GAME_FRAME:x}=0x{l:x}/2")


JOYPAD_REPEAT_PHASE = 0x0200A283  # eJoypad_LowSensitivityTimer (eJoypad 0x0200A270 + 0x13)


def key_repeat_phase_poke(resume: int, l: int) -> Poke:
    """The write that gives the section at the end of its frame `l` the key-repeat phase the unsplit run
    has at the end of route frame `resume`: resume mod 5 (it steps with the frame counter from a cold
    boot and is never reset)."""
    return Poke(l - 1, l, f"0x{JOYPAD_REPEAT_PHASE:x}=0x{resume % 5:x}/1")


def build_section(sec: Section, trace: list[KeyEvent], pokes: list[Poke], route_end: int) -> tuple[str, str]:
    """(trace text, poke text) of one section."""
    if sec.reset:
        # `edit`s answer a save prompt of the section's own end (the section after it starts from that save)
        src = apply_edits(trace, sec.edits, sec.cut) if sec.edits else trace
        if not sec.last:
            src = cut_trace(src, sec.cut)
        events = reset_trace(src, sec.resume, sec.shift)
        out_pokes = section_pokes(pokes, sec.first, sec.cut, sec.shift, [frame_counter_poke(sec.l)] + sec.fixes)
        comment = (
            f"section {sec.index} of a split of the route at its soft resets: cold boot with the route's save at "
            f"its reboot in route frame {sec.resume}, frame 0's counter set to {sec.l} = the route's mod 65536 "
            f"(shift {sec.shift}), route frames {sec.resume + 1}..{sec.cut - 1}"
        )
        return format_trace(events, [comment]), format_poke(out_pokes, live=True)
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


def parse_seed(text: str) -> tuple[int, int, int]:
    """A `seed` entry: "0x2001120+4" -> (0x2001120, 4, 1), taken from the unsplit run's dump at route frame
    resume + 1 (mgba_run --dump-mem-at-when resume + 1: frame `resume`'s work done); "0x200a270+0x14@0" ->
    (0x200a270, 0x14, 0), the dump at `resume` itself, taken right after frame resume's joypad update and
    before the rest of its work (for the joypad state, which the next frame's update has moved on in the
    + 1 dump)."""
    rng, _, k = text.partition("@")
    addr, size = parse_range(rng)
    return addr, size, int(k, 0) if k else 1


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


DUMP_REGIONS = ("ewram", "iwram", "pal", "vram", "oam", "save", "ior")


def dump_run(trace: str, frames: list[int], tmpdir: str) -> dict[int, dict[str, bytes]]:
    """Replay `trace` on the original and return mgba_run --dump-mem-at-when's dumps at the given game
    frames (frame -> region name -> bytes): the state right after the counter was incremented to that
    frame."""
    frames = sorted(set(frames))
    if len(frames) > 64:  # mgba_run --dump-mem-at-when takes at most 64 frames
        raise SystemExit(f"{len(frames)} dump frames: at most 64 per replay")
    import tempfile

    out: dict[int, dict[str, bytes]] = {}
    with tempfile.TemporaryDirectory(dir=tmpdir) as tmp:
        run_original(trace, frames[-1] + 1, ["--dump-mem-at-when", ",".join(map(str, frames)), f"{tmp}/d"])
        for g in frames:
            out[g] = {}
            for name in DUMP_REGIONS:
                path = f"{tmp}/d_{g}.{name}.bin"
                if os.path.exists(path):
                    with open(path, "rb") as fh:
                        out[g][name] = fh.read()
    return out


def dump_unsplit(route: str, frames: list[int]) -> dict[int, dict[str, bytes]]:
    """dump_run of the unsplit route."""
    return dump_run(route + ".trace", frames, os.path.dirname(route))


def section_seed_pokes(sec: Section, dumps: dict[int, dict[str, bytes]]) -> list[Poke]:
    """Section `sec`'s `seed` ranges, each from the dump at route frame resume + k, as writes at the end
    of section frame l (frame 0 for a soft-reset section, where the frame counter write makes it l)."""
    frame, landed = (0, 0) if sec.reset else (sec.l - 1, sec.l)
    pokes: list[Poke] = []
    for addr, size, k in sec.seed:
        pokes += seed_pokes(dumps[sec.resume + k], [(addr, size)], frame, landed)
    return pokes


def cmd_seed(spec_path: str, ks: list[int]) -> int:
    route, sections = load_spec(spec_path)
    chosen = [sections[k - 1] for k in ks] if ks else [s for s in sections if s.seed]
    for sec in chosen:
        if sec.index < 2 or not sec.seed or not sec.fixes_path:
            raise SystemExit(f"section {sec.index} needs a `seed` list and a `fixes` file in the spec (and is not section 1)")
    # one replay for all of them; `--dump-mem-at-when G + 1` is the state when frame G's work is done
    dumps = dump_unsplit(route, [sec.resume + k for sec in chosen for _, _, k in sec.seed])
    for sec in chosen:
        # The dump is the state when route frame `resume`'s work is done, so it lands at main_awaitFrame's
        # entry with the counter reading l (the end of frame l's work; frame 0 of a soft-reset section):
        # LANDED is l, which the section's "# poke-live" line makes every ROM use. (A plain "l" line
        # landed there on the port but a frame later on the original, which put the RNG and the palette
        # phase one frame back on the original only; the "at=" of mgba_run's poke lines shows where each
        # write landed.)
        with open(sec.fixes_path, "w") as fh:
            fh.write(format_poke(section_seed_pokes(sec, dumps)))
        print(f"{sec.fixes_path}: {len(sec.seed)} ranges of route frame {sec.resume} as pokes at frame "
              f"{0 if sec.reset else sec.l}")
    return 0


NEEDS_SAV = "# needs-sav: "  # then the command that makes the section's .sav (run from the repo root; tools/common.sh poke_args, tools/verify/suite.sh)


def needs_sav(sec: Section, sections: list[Section], route_has_sav: bool) -> bool:
    """Whether the section replays from a .sav that `sav` makes (git-ignored, so absent on a fresh checkout):
    every section after the first, and section 1 of a soft-reset split when the route has a .sav (a copy)."""
    return sec.index > 1 or (route_has_sav and any(s.reset for s in sections))


def needs_sav_line(spec_path: str) -> str:
    """The .poke header line naming the command that makes the .sav, with repo-relative paths."""
    rel = os.path.relpath(os.path.abspath(spec_path), ROOT)
    return f"{NEEDS_SAV}python3 tools/verify/split_route.py sav {rel}\n"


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
        if needs_sav(sec, sections, os.path.exists(route + ".sav")):
            p = needs_sav_line(spec_path) + p
        with open(trace_path(route, sec, ".trace"), "w") as fh:
            fh.write(t)
        with open(trace_path(route, sec, ".poke"), "w") as fh:
            fh.write(p)
        print(f"{sec.name}: {t.count(chr(10))} trace lines, {p.count(chr(10))} poke lines, shift {sec.shift}")
    return 0


def cmd_sav(spec_path: str, upto: int | None, only: list[str] | None = None) -> int:
    route, sections = load_spec(spec_path)
    resets = [s for s in sections if s.reset and (upto is None or s.index <= upto + 1)
              and (only is None or s.name in only)]
    if resets:
        # A soft-reset section's save is the unsplit run's save memory at its reset (the reboot does not
        # touch it; the title's Continue loads it): one replay of the route per section, to the frame after
        # the reset, run side by side. (Not from --dump-mem-at-when: its "save" region is read a word at a
        # time, and SRAM's 8-bit bus returns the word's first byte four times.) Section 1 of such a split
        # starts from the route's own .sav.
        from concurrent.futures import ThreadPoolExecutor

        def one(sec: Section) -> str:
            out = trace_path(route, sec, ".sav")
            run_original(route + ".trace", sec.resume + 1, ["--dump-save", out])
            return f"{sec.name}.sav: the unsplit run's save memory after route frame {sec.resume} ({os.path.getsize(out)} bytes)"

        with ThreadPoolExecutor(max_workers=os.cpu_count() or 1) as pool:
            for line in pool.map(one, resets):
                print(line)
        if os.path.exists(route + ".sav"):
            import shutil

            shutil.copyfile(route + ".sav", trace_path(route, sections[0], ".sav"))
            print(f"{sections[0].name}.sav: a copy of {os.path.basename(route)}.sav")
    for sec, nxt in zip(sections, sections[1:]):
        if nxt.reset or (upto is not None and sec.index > upto) or (only is not None and nxt.name not in only):
            continue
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
        for i, part in enumerate(PARTS):
            frames = [f for f in bad if mine[f][i] != reference[f + sec.shift][i]]
            if frames:
                print(f"  {part}: first {frames[0]}, last {frames[-1]} (route {frames[-1] + sec.shift})")
        print(f"first difference at section frame {bad[0]} (route frame {bad[0] + sec.shift}); "
              f"last at {bad[-1]}; first ten: {bad[:10]}")
        return 1
    return 0


def stale_report(mine: dict[int, dict[str, bytes]], route: dict[int, dict[str, bytes]], shift: int,
                 parts: tuple[str, ...] = PARTS) -> list[tuple[int, str, int, int]]:
    """For every dumped section frame f (and route frame f + shift) after the first: (f, part, bytes that
    differ, how many of them are stale: unchanged since the first dumped frame in both runs, i.e. left
    from before the section's start and not written since)."""
    frames = sorted(mine)
    f0 = frames[0]
    out: list[tuple[int, str, int, int]] = []
    for f in frames[1:]:
        for part in parts:
            a, b = mine[f][part], route[f + shift][part]
            a0, b0 = mine[f0][part], route[f0 + shift][part]
            diff = [i for i in range(len(a)) if a[i] != b[i]]
            out.append((f, part, len(diff), sum(a[i] == a0[i] and b[i] == b0[i] for i in diff)))
    return out


def cmd_stale(spec_path: str, ks: list[int], samples: int) -> int:
    """Where a section's palette, VRAM and OAM differ from the unsplit run's, at `samples` frames spread
    over the section, and whether every differing byte is stale (see stale_report): one replay of the
    unsplit route for all the sections, and one of each section, side by side."""
    route, sections = load_spec(spec_path)
    chosen = [sections[k - 1] for k in ks] if ks else [s for s in sections if s.reset]
    plan: dict[int, list[int]] = {}
    for sec in chosen:
        first, last = sec.l + 1, sec.end - 1  # the title's first frame; the frame before the next reboot's
        plan[sec.index] = sorted({first + (last - first) * i // (samples - 1) for i in range(samples)})
    route_dumps = {}
    from concurrent.futures import ThreadPoolExecutor

    with ThreadPoolExecutor(max_workers=os.cpu_count() or 1) as pool:
        unsplit = pool.submit(dump_unsplit, route, [f + sections[i - 1].shift for i, fs in plan.items() for f in fs])
        mine = {sec.index: pool.submit(dump_run, trace_path(route, sec, ".trace"), plan[sec.index],
                                       os.path.dirname(route)) for sec in chosen}
        route_dumps = unsplit.result()
        bad = 0
        for sec in chosen:
            rows = stale_report(mine[sec.index].result(), route_dumps, sec.shift)
            for f, part, n, stale in rows:
                bad += n - stale
                print(f"{sec.name} frame {f} (route {f + sec.shift}) {part}: {n} bytes differ, {stale} stale")
    print(f"{bad} differing bytes that are not stale")
    return 1 if bad else 0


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
    s.add_argument("--only", nargs="+", help="make only these sections' .sav (names)")
    g = sub.add_parser("seed")
    g.add_argument("spec")
    g.add_argument("section", type=int, nargs="*")
    c = sub.add_parser("check")
    c.add_argument("spec")
    c.add_argument("section", type=int)
    c.add_argument("digests")
    c.add_argument("--until", type=int)
    st = sub.add_parser("stale")
    st.add_argument("spec")
    st.add_argument("section", type=int, nargs="*")
    st.add_argument("--samples", type=int, default=5)
    r = sub.add_parser("resets")
    r.add_argument("trace")
    r.add_argument("--verify", action="store_true")
    a = ap.parse_args(argv)
    if a.cmd == "resets":
        return cmd_resets(a.trace, a.verify)
    if a.cmd == "write":
        return cmd_write(a.spec)
    if a.cmd == "sav":
        return cmd_sav(a.spec, a.upto, a.only)
    if a.cmd == "seed":
        return cmd_seed(a.spec, a.section)
    if a.cmd == "stale":
        return cmd_stale(a.spec, a.section, a.samples)
    return cmd_check(a.spec, a.section, a.digests, a.until)


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
