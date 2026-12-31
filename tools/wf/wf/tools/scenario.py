"""Scenarios: short test routes that start mid-route just before a battle, change one thing with a poke and play
scripted input, so game code that no recorded route runs gets executed and compared (port against original).

A scenario is tools/traces/scenarios/NAME.toml (docs/workflows/scenario.md). `build` materializes it as an
ordinary route: tools/traces/NAME.trace (the base route's input before the `from` frame, then the scripted input),
NAME.poke (the base's pokes before `from`, then the scenario's), NAME.sav (a symlink to the base route's save, never
committed: the poke's `# needs-sav:` line makes it again on a checkout that lacks it) and a line in routes.tsv with
`from` in the 4th column, which tools/verify/suite.sh runs as `lockstep.sh --from FROM --to END`. `map` builds the route's
execution map for the frames [from, to] only (from one cached state at `from`, never a replay-map of the whole base
route), written where the intervene tool's maps go, so `pick_routes_by_exec_map` can use the scenario.

The scripted input is deterministic: a generator name, a seed and a length (GENERATORS). `chip_use` also takes
`turns`, the game frames at which the custom screen accepts input (`wf scenario calibrate` finds them on the original)."""
from __future__ import annotations

import json
import re
import subprocess
import tomllib
from collections.abc import Callable, Sequence
from pathlib import Path
from typing import Literal

from pydantic import BaseModel, ConfigDict, Field, model_validator

from wf.repo import TRACES
from wf.tools.errors import ToolOutputError
from wf.types import FrameCount, ScenarioName

SCENARIOS = TRACES / "scenarios"
ROUTES_TSV = TRACES / "routes.tsv"
KEYS_RELEASED = 0x3FF
TRACE_HEADER = "# gbarecomp-keyinput-v1"
NAME_PREFIX = "scn_"            # tools/traces/scn_*.sav is git-ignored (the symlinks to the base routes' saves)


class Poke(BaseModel):
    """A write at a game frame, in the .poke syntax (tools/common.sh poke_args): `writes` is
    `ADDR=VALUE/SIZE,...`; `landed` is the LANDED part of a `G:LANDED` line, which a base route with a
    `# poke-live` header needs."""
    model_config = ConfigDict(frozen=True)
    frame: FrameCount
    landed: FrameCount | None = None
    writes: str

    def line(self) -> str:
        return f"{self.frame}{'' if self.landed is None else f':{self.landed}'} {self.writes}"


class Inputs(BaseModel):
    """The scripted input: GENERATORS[generator](seed, from, length)."""
    model_config = ConfigDict(frozen=True)
    generator: Literal["battle_random", "chip_use", "menu_random", "menu_tour", "key_script"]
    seed: int
    length: FrameCount
    k: int = 5                        # chip_use: chips selected per turn (the custom screen skips the ones it refuses)
    chips: tuple[tuple[int, ...], ...] = ()   # chip_use: per turn, the ids of the chips its hand is expected to use, in order
                                              # (a Program Advance as its result id); each gets its recipe after its A press
    cross: tuple[int, ...] = ()       # chip_use: per turn, the cross window's option to pick (UP opens it; 0 = none)
    script: tuple[str, ...] = ()      # key_script: the keys to press, one 4-frame press every `step` frames from `script_from` ("UP+LEFT*90": together, held 90)
    script_from: int = 0
    step: int = 60
    tail: str = "A"                   # key_script: then this key every `tail_every` frames to the end of the input (0 = none)
    tail_every: int = 40
    items: tuple[int, ...] = ()       # menu_tour: the PET main menu entries to visit in order (0 = top)
    bmix: bool = False                # chip_use: 30% of the presses in battle are a B hold (a charged shot or a charged form attack)
    bmix_hold: tuple[int, int] = (60, 160)   # chip_use: the frames of a bmix B hold, drawn from [min, max] (a chip-set B power attack
                                      # charges for up to 200 frames: powerAttackChargeTimes_8020404)
    bleft: bool = False               # chip_use: 20% are B and LEFT held together (the B+LEFT ability of a cross or a link navi)
    ahold: bool = False               # chip_use: 20% are an A hold of 60-160 frames (with a chip in hand in beast form A charges it:
                                      # pwrAtkRelated_readsFromJoypad_8012FC8, PwrAtkState 2 on the release)
    ahold_from: int = 0               # chip_use: the A holds only from this turn on (turn n = the battle after the n-th custom screen),
                                      # so the input before it, and with it the battle up to that custom screen, is that of `ahold = false`
    ahold_first: bool = False         # chip_use: from `ahold_from` on, half of the battle presses are the A hold (checked before the B holds)
    wiggle: bool = True               # chip_use: a chip without a recipe gets UP/DOWN steps after its A press (steering the chip may use)
    turns: tuple[int, ...] = ()       # chip_use: the game frames at which the custom screen is ready for input (calibrate)
    approach: tuple[int, ...] = ()    # chip_use: per turn, steps before its first chip: 1 = LEFT twice (MegaMan to the back column, the
                                      # panel ahead is his own), 2 = RIGHT twice (to the front column, the panel ahead is the enemy's); 0 = none
    select: tuple[int, ...] = ()      # chip_use: per turn, 1 = press SELECT on the custom screen before the picks (custMenuSomeHandler_8028B74)
    start: FrameCount | None = None   # the first frame of scripted input; default `from`. Later than `from` where the base's own input
                                      # must go on up to a poke (an overworld encounter needs the steps that make the game write the pointer)


class Scenario(BaseModel):
    model_config = ConfigDict(frozen=True, populate_by_name=True)
    name: ScenarioName
    base: str                                   # a route of routes.tsv (not itself a scenario)
    kind: Literal["virus", "boss", "menu", "battle", "enemy_hp", "navicust", "script", "story", "object"]
    from_frame: FrameCount = Field(alias="from")   # the handoff game frame, a few frames before the first poke
    to: FrameCount                              # the last game frame
    pokes: tuple[Poke, ...] = ()                # a menu or battle scenario has none
    inputs: Inputs
    note: str

    @property
    def input_start(self) -> int:
        """First game frame of scripted input; the base route's input is kept before it."""
        return int(self.inputs.start if self.inputs.start is not None else self.from_frame)

    @model_validator(mode="after")
    def _consistent(self) -> "Scenario":
        if self.inputs.start is not None and not self.from_frame <= self.inputs.start <= self.to:
            raise ValueError(f"{self.name}: inputs.start ({self.inputs.start}) must lie in [from, to]")
        if not re.fullmatch(NAME_PREFIX + r"[a-z0-9_]+", self.name):
            raise ValueError(f"scenario name {self.name!r}: {NAME_PREFIX} and lower-case letters, digits, underscores")
        if self.from_frame >= self.to:
            raise ValueError(f"{self.name}: from ({self.from_frame}) must be before to ({self.to})")
        if not self.pokes and self.kind not in ("menu", "battle"):
            raise ValueError(f"{self.name}: a scenario changes one thing: it needs a poke")
        for poke in self.pokes:
            if not self.from_frame <= poke.frame <= self.to:
                raise ValueError(f"{self.name}: poke at frame {poke.frame} is outside [{self.from_frame}, {self.to}]")
        if self.kind == "enemy_hp":
            addresses = [address for poke in self.pokes for address in write_addresses(poke.writes)]
            if not any(enemy_hp_slot(address) is not None for address in addresses):
                raise ValueError(f"{self.name}: an enemy_hp scenario writes an enemy's HP (T1 object 1..{T1_SLOTS - 1}, +0x24)")
            stray = [hex(address) for address in addresses if not approved_address(address)]
            if stray:
                raise ValueError(f"{self.name}: enemy_hp allows enemy HP, eBattleFolder, chip ownership and "
                                 f"the encounter pointer writes only, not {', '.join(stray)}")
        if self.kind == "navicust":
            addresses = [address for poke in self.pokes for address in write_addresses(poke.writes)]
            if not any(navicust_address(address) for address in addresses):
                raise ValueError(f"{self.name}: a navicust scenario writes the NaviCust board or program slots")
            stray = [hex(address) for address in addresses if not (navicust_address(address) or boss_or_virus_address(address))]
            if stray:
                raise ValueError(f"{self.name}: navicust allows the NaviCust board and slots, eBattleFolder, chip ownership and "
                                 f"the encounter pointer writes only, not {', '.join(stray)}")
        for kind, own, what in (("script", script_address, "a script in unused RAM, the secondary map script pointer and eChatbox.TextParam1"),
                                ("story", story_address, "event flags"),
                                ("object", object_address, "battle object and menu sprite records")):
            if self.kind == kind:
                addresses = [address for poke in self.pokes for address in write_addresses(poke.writes)]
                if not any(own(address) for address in addresses):
                    raise ValueError(f"{self.name}: a {kind} scenario writes {what}")
                stray = [hex(address) for address in addresses if not (own(address) or boss_or_virus_address(address))]
                if stray:
                    raise ValueError(f"{self.name}: {kind} allows {what}, eBattleFolder, chip ownership and the encounter "
                                     f"pointer writes only, not {', '.join(stray)}")
        return self


# ── the approved pokes (docs/workflows/scenario.md, enemy_hp) ─────────

T1_OBJECTS = 0x0203A9B0            # eT1BattleObjects + 0x10: T1 object n at T1_OBJECTS + n * T1_SIZE (object 0 is MegaMan)
T1_SIZE = 0xD8
T1_SLOTS = 28
T1_ACTIVE = 0x02034000             # eActiveT1BattleObjectsBitfield: object n is bit 31 - n of the first word
HP, MAX_HP, ALLIANCE, NAME_ID = 0x24, 0x26, 0x16, 0x28
BATTLE_FOLDER = 0x0203CDB0         # eBattleFolder, 30 halfwords (the boss draw pile)
CHIP_OWNED = 0x02004C20            # + chip id: the pack's ownership byte
CHIP_IDS = 0x200                   # (chip ids are below 0x200)
CUR_BATTLE_DATA = 0x02001B9C       # eGameState.CurBattleDataPtr (the encounter's battle-settings record)


def write_addresses(writes: str) -> list[int]:
    """The target addresses of a .poke write list `ADDR=VALUE/SIZE,...`."""
    return [int(part.split("=", 1)[0].strip(), 0) for part in writes.split(",") if part.strip()]


def enemy_hp_slot(address: int) -> int | None:
    """The T1 object whose HP halfword is at `address` (1..T1_SLOTS-1), or None (object 0 is MegaMan: not an enemy)."""
    offset = address - T1_OBJECTS - HP
    if offset <= 0 or offset % T1_SIZE or offset // T1_SIZE >= T1_SLOTS:
        return None
    return offset // T1_SIZE


def approved_address(address: int) -> bool:
    return (enemy_hp_slot(address) is not None or BATTLE_FOLDER <= address < BATTLE_FOLDER + 60
            or CHIP_OWNED <= address < CHIP_OWNED + CHIP_IDS or address == CUR_BATTLE_DATA)


NAVICUST_BOARD = 0x0200414C        # u8[7][7] at [y*7+x]: the placed slot + 1 (row 3 is the command line); tools/navicust_scenarios.py
NAVICUST_SLOTS = 0x02004190        # 49 slots x 8 bytes {u16 prog, u8 0, u8 x, u8 y, u8 rot, u8 compressed, u8 0}


def navicust_address(address: int) -> bool:
    """A byte of MegaMan's NaviCust programs: the board or the placed slots (applied by the next EnterMap)."""
    return NAVICUST_BOARD <= address < NAVICUST_BOARD + 49 or NAVICUST_SLOTS <= address < NAVICUST_SLOTS + 49 * 8


def boss_or_virus_address(address: int) -> bool:
    """The writes the boss and virus kinds make: eBattleFolder, a chip ownership byte, the encounter pointer."""
    return (BATTLE_FOLDER <= address < BATTLE_FOLDER + 60 or CHIP_OWNED <= address < CHIP_OWNED + CHIP_IDS
            or address == CUR_BATTLE_DATA)


TEXT_PARAM_1 = 0x02009D1C      # eChatbox.TextParam1
SCRIPT_RAM = range(0x0203F900, 0x02040000)     # EWRAM no symbol covers and no dump shows in use; tools/script_scenarios.py
SECONDARY_MAP_SCRIPT = 0x02011E70              # eMapScriptState.SecondaryContinuousMapScriptPtr
EVENT_FLAGS = range(0x02001C88, 0x02001C88 + 0x480)   # eEventFlags: flag n is bit 7 - n % 8 of byte n / 8


def script_address(address: int) -> bool:
    """A byte of a map, cutscene or text script in the unused RAM, the pointer that makes the game run it, or the pointer two text
    commands read through."""
    return address in SCRIPT_RAM or address in (SECONDARY_MAP_SCRIPT, TEXT_PARAM_1)


def story_address(address: int) -> bool:
    return address in EVENT_FLAGS


# tools/object_scenarios.py: the battle object pools with their list start and active bits, the AIData records, the menu sprite arrays
OBJECT_RAM = (range(0x02036860, 0x02036860 + 32 * 0xC8), range(0x0203A9A0, 0x0203A9A0 + 28 * 0xD8), range(0x0203CFD0, 0x0203CFD0 + 32 * 0xD8),
              range(0x02009380, 0x02009388), range(0x02034000, 0x02034004), range(0x02034F54, 0x02034F58), range(0x02036710, 0x02036714),
              range(0x02034080, 0x02034280), range(0x02008450, 0x02008450 + 15 * 0x58), range(0x02011860, 0x02011860 + 5 * 0x58))


def object_address(address: int) -> bool:
    return any(address in ram for ram in OBJECT_RAM)


def load_scenario(path: Path) -> Scenario:
    """NAME.toml; the name is the file's."""
    data = tomllib.loads(path.read_text())
    return Scenario.model_validate({"name": path.stem, **data})


def scenario_paths() -> tuple[Path, ...]:
    return tuple(sorted(SCENARIOS.glob("*.toml")))


# ── the scripted input ─────────────────────────────────────────────────

def _battle_random(inputs: Inputs, start: int) -> list[tuple[int, int]]:
    """tools/chipsweep.py's biased random battle input (A mostly, moves, L/R, charged B shots)."""
    import random                                  # noqa: PLC0415
    import chipsweep                               # noqa: PLC0415  (tools/ is on sys.path: wf.repo)
    return chipsweep.battle_input(random.Random(inputs.seed), start, int(inputs.length))


BIT = {"A": 0, "B": 1, "SELECT": 2, "START": 3, "RIGHT": 4, "LEFT": 5, "UP": 6, "DOWN": 7, "R": 8, "L": 9}
CUSTOM_SETTLE = 4          # frames after the screen is ready before the first press
SELECT_STEP = 24           # frames per chip of the select program: A, then RIGHT 12 frames later
CONFIRM_FRAMES = 70        # after the OK press: the custom screen closes and the battle starts again


def _keys(*names: str) -> int:
    value = KEYS_RELEASED
    for name in names:
        value &= ~(1 << BIT[name])
    return value


CHIP_INPUTS = TRACES / "chip_inputs.tsv"
WIGGLE = ((10, "UP", 4), (30, "DOWN", 4), (50, "UP", 4), (70, "DOWN", 4))     # default recipe of a chip with none
RECIPE_GAP = 45            # frames after a chip's A press (and its recipe) before the next chip's A


def load_recipes(path: Path = CHIP_INPUTS) -> dict[int, list[tuple[int, int, int]]]:
    """chip id -> [(offset, keys, duration)] from tools/traces/chip_inputs.tsv (written by the chip-input research; none if the file
    is missing). A line: chip id (decimal or 0x), a tab, steps `offset:KEY+KEY:duration` separated by spaces or `;`: the keys are held for
    `duration` frames starting `offset` frames after the A press that uses the chip. `#` lines and unreadable lines are skipped."""
    out: dict[int, list[tuple[int, int, int]]] = {}
    if not path.exists():
        return out
    names = {"A": "A", "B": "B", "START": "START", "R": "R", "L": "L", "RIGHT": "RIGHT", "LEFT": "LEFT", "UP": "UP", "DOWN": "DOWN"}
    for line in path.read_text().splitlines():
        fields = line.split("\t")
        if line.startswith("#") or len(fields) < 2:
            continue
        try:
            chip = int(fields[0].strip(), 0)
            steps = []
            for step in re.split(r"[ ;]+", fields[1].strip()):
                if not step:
                    continue
                offset, keys, duration = step.split(":")
                steps.append((int(offset), _keys(*(names[k.upper()] for k in keys.split("+") if k)), int(duration)))
        except (ValueError, KeyError):
            continue
        out[chip] = steps
    return out


CROSS_OPEN = 50                  # frames the cross window takes to open after UP, and to close after its A
APPROACH_STEP = 16              # frames per approach step: a 4-frame press, then the move finishes
def select_program(ready: int, k: int, cross: int = 0, select: int = 0) -> tuple[list[tuple[int, int]], int]:
    """The custom screen's input from the game frame `ready` (the first frame it accepts input): A and RIGHT
    along the hand k times (a chip the screen refuses stays unselected; the cursor moves on), START (the cursor
    goes to OK), A (confirm). Returns (events, the frame the battle's input may start: the screen has closed)."""
    events: list[tuple[int, int]] = []
    t = ready + CUSTOM_SETTLE
    if select:                                          # SELECT on the custom screen (state 1 -> 3), then on with the picks
        events += [(t, _keys("SELECT")), (t + 4, KEYS_RELEASED)]
        t += CROSS_OPEN
    if cross:                                           # UP opens the cross window, DOWN to option `cross`, A picks it
        events += [(t, _keys("UP")), (t + 4, KEYS_RELEASED)]
        t += CROSS_OPEN
        for _ in range(cross - 1):
            events += [(t, _keys("DOWN")), (t + 4, KEYS_RELEASED)]
            t += 12
        events += [(t, _keys("A")), (t + 4, KEYS_RELEASED)]
        t += CROSS_OPEN
    for _ in range(k):
        events += [(t, _keys("A")), (t + 4, KEYS_RELEASED), (t + 12, _keys("RIGHT")), (t + 16, KEYS_RELEASED)]
        t += SELECT_STEP
    events += [(t, _keys("START")), (t + 4, KEYS_RELEASED),     # the cursor to OK
               (t + 14, _keys("A")), (t + 18, KEYS_RELEASED)]
    return events, t + 14 + CONFIRM_FRAMES


def _chip_use(inputs: Inputs, start: int) -> list[tuple[int, int]]:
    """Each turn: the select program at every frame of `turns` (the custom screen is ready), then battle input until
    the next one: A (uses the next selected chip; selects in the custom screen if it is open), a step UP, DOWN, LEFT
    or RIGHT now and then to line up with the enemy, one charged B shot after the chips (B on the custom screen asks to run away, so never later), and L every 17 frames (it opens
    the custom screen once the gauge is full). Seeded for the choice of the steps."""
    import random                                  # noqa: PLC0415
    rng = random.Random(inputs.seed)
    end = start + int(inputs.length)
    turns = sorted(int(t) for t in inputs.turns)
    recipes = load_recipes()
    events: list[tuple[int, int]] = []
    t = start
    for index in range(len(turns) + 1):
        limit = turns[index] if index < len(turns) else end
        # battle input from t to the next ready frame (L is what opens it)
        next_l = t
        first_event = len(events)
        lead = int(inputs.approach[index - 1]) if 0 < index <= len(inputs.approach) else 0
        for _ in range(2 if lead else 0):                # move to the back (1) or front (2) column before the turn's first chip
            events += [(t, _keys("LEFT" if lead == 1 else "RIGHT")), (t + 4, KEYS_RELEASED)]
            t += APPROACH_STEP
        for chip in (inputs.chips[index - 1] if 0 < index <= len(inputs.chips) else ()):   # after turn index-1's select: each chip: A, then its recipe
            if t >= limit - 8:
                break
            events += [(t, _keys("A")), (t + 3, KEYS_RELEASED)]
            done = t + 3
            steps = recipes.get(int(chip)) or ([(o, _keys(k), d) for o, k, d in WIGGLE] if inputs.wiggle else [])
            for offset, keys, duration in steps:
                events += [(t + offset, keys), (t + offset + duration, KEYS_RELEASED)]
                done = max(done, t + offset + duration)
            for step in range(2):                       # dodge in the gap: a step in a random direction
                events += [(done + 8 + step * 18, _keys(rng.choice(["UP", "DOWN", "LEFT", "RIGHT"]))), (done + 12 + step * 18, KEYS_RELEASED)]
            t = done + RECIPE_GAP
        if 0 < index <= max(len(inputs.chips), len(inputs.cross)) and t < limit - 100:     # the battle is on right after the chips: a charged buster shot
            hold = rng.randint(40, 70) if not (index - 1 < len(inputs.cross) and inputs.cross[index - 1]) else rng.randint(60, 160)   # a cross's charge is longer
            events += [(t, _keys("B")), (t + hold, KEYS_RELEASED)]
            t += hold + 10
        while t < limit - 8:
            if t >= next_l:
                events += [(t, _keys("L")), (t + 3, KEYS_RELEASED)]
                next_l += 17
                t += 5
                continue
            roll = rng.random()
            form = 0 < index <= len(inputs.cross) and inputs.cross[index - 1] > 0
            if inputs.ahold and inputs.ahold_first and index >= inputs.ahold_from and roll < 0.5:
                hold = rng.randint(60, 160)
                if t + hold + 12 < limit - 8:
                    events += [(t, _keys("A")), (t + hold, KEYS_RELEASED)]
                    t += hold + 12
                    continue
            if form and roll < 0.3:                     # in a cross: charge the buster (B held), never into the next custom screen
                hold = rng.randint(70, 170)
                if t + hold + 12 < limit - 8:
                    events += [(t, _keys("B")), (t + hold, KEYS_RELEASED)]
                    t += hold + 12
                    continue
            if inputs.bmix and not form and roll < 0.3:
                hold = rng.randint(*inputs.bmix_hold)
                if t + hold + 12 < limit - 8:
                    events += [(t, _keys("B")), (t + hold, KEYS_RELEASED)]
                    t += hold + 12
                    continue
            if inputs.bleft and 0.3 <= roll < 0.5:
                hold = rng.randint(30, 100)
                if t + hold + 12 < limit - 8:
                    events += [(t, _keys("B", "LEFT")), (t + hold, KEYS_RELEASED)]
                    t += hold + 12
                    continue
            if inputs.ahold and index >= inputs.ahold_from and 0.5 <= roll < 0.7:
                hold = rng.randint(60, 160)
                if t + hold + 12 < limit - 8:
                    events += [(t, _keys("A")), (t + hold, KEYS_RELEASED)]
                    t += hold + 12
                    continue
            if roll < 0.15:
                events += [(t, _keys(rng.choice(["UP", "DOWN", "LEFT", "RIGHT"]))), (t + 4, KEYS_RELEASED)]
            else:
                events += [(t, _keys("A")), (t + 3, KEYS_RELEASED)]
            t += 13
        events[first_event:] = [event for event in events[first_event:] if event[0] < limit]
        if index < len(turns):
            program, t = select_program(turns[index], int(inputs.k), int(inputs.cross[index]) if index < len(inputs.cross) else 0,
                                        int(inputs.select[index]) if index < len(inputs.select) else 0)
            events += program
    events = sorted(((frame, keys) for frame, keys in events if start <= frame < end), key=lambda event: event[0])
    return events


MENU_KEYS = [("A", 34), ("B", 14), ("UP", 12), ("DOWN", 12), ("LEFT", 8), ("RIGHT", 8), ("START", 4), ("SELECT", 3), ("L", 4), ("R", 4)]


def _menu_random(inputs: Inputs, start: int) -> list[tuple[int, int]]:
    """Input for a menu crawl from an overworld frame: START opens the PET menu, then a seeded random press (A most often, B
    to back out, the D-pad to move, START, L and R) every 14-40 frames, held 3 frames. Menus, folder and chip screens, the
    PET network and whatever a press reaches get drawn and run; a walk into a random battle is part of it. `start` is the
    first frame; no pokes."""
    import random                                  # noqa: PLC0415
    rng = random.Random(inputs.seed)
    end = start + int(inputs.length)
    names, weights = zip(*MENU_KEYS)
    events: list[tuple[int, int]] = [(start + 10, _keys("START")), (start + 13, KEYS_RELEASED)]
    t = start + 60
    while t < end:
        key = rng.choices(names, weights)[0]
        events += [(t, _keys(key)), (t + 3, KEYS_RELEASED)]
        t += rng.randint(14, 40)
    return events


def _menu_tour(inputs: Inputs, start: int) -> list[tuple[int, int]]:
    """Visit the PET main menu entries `items` one by one from an overworld frame: START opens the menu (the cursor starts at the
    top), DOWN to the entry, A enters it, a seeded run of presses in the screen (D-pad, A, L, R; never B or START), four B
    to back out (the last closes the menu). Each press is held 3 frames."""
    import random                                  # noqa: PLC0415
    rng = random.Random(inputs.seed)
    end = start + int(inputs.length)
    events: list[tuple[int, int]] = []

    def press(t: int, key: str) -> None:
        events.extend([(t, _keys(key)), (t + 3, KEYS_RELEASED)])

    t = start + 10
    for item in inputs.items:
        press(t, "START")
        t += 55
        if item >= 8:                           # the right column (cursor byte 8 and up): RIGHT, then DOWN
            press(t, "RIGHT")
            t += 14
        for _ in range(item - 8 if item >= 8 else item):
            press(t, "DOWN")
            t += 14
        press(t, "A")
        t += 50
        for _ in range(int(inputs.k)):
            press(t, rng.choice(["UP", "DOWN", "LEFT", "RIGHT", "A", "A", "R", "L"]))
            t += rng.randint(14, 30)
        for _ in range(4):
            press(t, "B")
            t += 25
        t += 40
    return [event for event in events if start <= event[0] < end]


def _key_script(inputs: Inputs, start: int) -> list[tuple[int, int]]:
    """An exact key list: `script` pressed one key per `step` frames from `script_from` (4 frames held), then `tail` every
    `tail_every` frames up to start + length. For screens whose input is known (the Virus Battle machine).
    A key may be `KEY+KEY` (pressed together) and end in `*N` (held N frames; the next key then comes at least N + 4
    frames later), e.g. "UP+LEFT*90" to walk."""
    end = start + int(inputs.length)
    events: list[tuple[int, int]] = []
    t = int(inputs.script_from) or start
    for key in inputs.script:
        names, _, frames = key.partition("*")
        held = int(frames) if frames else 4
        events += [(t, _keys(*names.split("+"))), (t + held, KEYS_RELEASED)]
        t += max(int(inputs.step), held + 4)
    while inputs.tail and inputs.tail_every and t < end:
        events += [(t, _keys(inputs.tail)), (t + 4, KEYS_RELEASED)]
        t += int(inputs.tail_every)
    return [event for event in events if start <= event[0] < end]


GENERATORS: dict[str, Callable[[Inputs, int], list[tuple[int, int]]]] = {"battle_random": _battle_random,
                                                                         "chip_use": _chip_use,
                                                                         "menu_random": _menu_random,
                                                                         "menu_tour": _menu_tour,
                                                                         "key_script": _key_script}


def input_lines(scenario: Scenario) -> list[str]:
    """`frame,0xKEYS` lines of the scripted input from `from` on; a line only where the keys change."""
    events = GENERATORS[scenario.inputs.generator](scenario.inputs, scenario.input_start)
    lines: list[str] = []
    last: int | None = None
    for frame, keys in events:
        if keys != last:
            lines.append(f"{frame},0x{keys:03X}")
            last = keys
    return lines


# ── materializing ──────────────────────────────────────────────────────

def trace_text(scenario: Scenario, base_trace: str) -> str:
    """The base trace's lines before the first scripted frame (`from`, or inputs.start), then the scripted input."""
    head = [line for line in base_trace.splitlines()
            if line[:1].isdigit() and int(line.split(",")[0]) < scenario.input_start]
    spec = scenario.inputs
    return "\n".join([TRACE_HEADER,
                      f"# scenario {scenario.name} ({scenario.name}.toml): {scenario.base}.trace before game frame "
                      f"{scenario.input_start}, then {spec.generator} input (seed {spec.seed}, {spec.length} frames); "
                      "written by `wf scenario build`",
                      *head, *input_lines(scenario)]) + "\n"


def poke_text(scenario: Scenario, base_poke: str | None, base_has_sav: bool) -> str:
    """The base poke's comment lines and its writes before `from`, then the scenario's writes. The save: a
    `# needs-sav:` line that links the base route's, after the base's own (which makes the base's first)."""
    base_lines = (base_poke or "").splitlines()
    live = any(line.startswith("# poke-live") for line in base_lines)
    out = [line for line in base_lines if line.startswith("#")]
    if base_has_sav:
        out.append(f"# needs-sav: ln -sfn {scenario.base}.sav tools/traces/{scenario.name}.sav")
    for line in base_lines:
        head = line.split(maxsplit=1)[0] if line.strip() and not line.startswith("#") else ""
        if head and int(head.split(":")[0]) < scenario.input_start:
            out.append(line)
    for poke in sorted(scenario.pokes, key=lambda poke: int(poke.frame)):
        if live and poke.landed is None:
            raise ValueError(f"{scenario.name}: the base route {scenario.base} is `# poke-live`: "
                             f"the poke at {poke.frame} needs `landed`")
        out.append(poke.line())
    return "\n".join(out) + "\n"


def routes_tsv_text(text: str, scenario: Scenario) -> str:
    """routes.tsv with the scenario's line (name, to, 0, from) added or replaced; every other line as it was."""
    line = f"{scenario.name}\t{scenario.to}\t0\t{scenario.from_frame}"
    lines = text.splitlines()
    for index, existing in enumerate(lines):
        if existing.split("\t")[0] == scenario.name:
            lines[index] = line
            break
    else:
        lines.append(line)
    return "\n".join(lines) + "\n"


def base_route_names(text: str) -> tuple[str, ...]:
    """The routes of a routes.tsv text that are not scenarios."""
    names: list[str] = []
    for line in text.splitlines():
        fields = line.split("\t")
        if line.strip() and not line.startswith("#") and fields[0] != "name" and not (len(fields) > 3 and fields[3].strip()):
            names.append(fields[0])
    return tuple(names)


class Built(BaseModel):
    scenario: ScenarioName
    trace: Path
    poke: Path
    sav: Path | None
    routes_line: str


def build_scenario(scenario: Scenario, traces: Path = TRACES) -> Built:
    """Write NAME.trace, NAME.poke, the NAME.sav link and the routes.tsv line. Writing the same bytes again is
    harmless (an unchanged file keeps its time stamp, so nothing downstream sees a change)."""
    tsv = traces / "routes.tsv"
    if scenario.base not in base_route_names(tsv.read_text()):
        raise ToolOutputError(f"{scenario.name}: base route {scenario.base!r} is not a route of {tsv}")
    base_trace = traces / f"{scenario.base}.trace"
    base_poke = traces / f"{scenario.base}.poke"
    base_sav = traces / f"{scenario.base}.sav"
    poke_in = base_poke.read_text() if base_poke.exists() else None
    base_has_sav = base_sav.exists() or base_sav.is_symlink() or "# needs-sav:" in (poke_in or "")
    trace = traces / f"{scenario.name}.trace"
    poke = traces / f"{scenario.name}.poke"
    _write_if_changed(trace, trace_text(scenario, base_trace.read_text()))
    _write_if_changed(poke, poke_text(scenario, poke_in, base_has_sav))
    sav: Path | None = None
    if base_has_sav:
        sav = traces / f"{scenario.name}.sav"
        if sav.is_symlink() or sav.exists():
            if not (sav.is_symlink() and sav.readlink() == Path(f"{scenario.base}.sav")):
                sav.unlink()
        if not sav.is_symlink():
            sav.symlink_to(f"{scenario.base}.sav")
    _update_routes_tsv(tsv, scenario)
    return Built(scenario=scenario.name, trace=trace, poke=poke, sav=sav,
                 routes_line=f"{scenario.name}\t{scenario.to}\t0\t{scenario.from_frame}")


def _write_if_changed(path: Path, text: str) -> None:
    if not path.exists() or path.read_text() != text:
        path.write_text(text)


def _update_routes_tsv(tsv: Path, scenario: Scenario) -> None:
    """Add or replace the scenario's line under an exclusive lock, written to a temporary file and renamed: builds run in
    parallel (several `wf scenario` processes on the spare) must neither read a half-written file nor lose each other's lines."""
    import fcntl                                                            # noqa: PLC0415
    import os                                                               # noqa: PLC0415
    with open(tsv.with_name(tsv.name + ".lock"), "w") as lock:
        fcntl.flock(lock, fcntl.LOCK_EX)
        text = routes_tsv_text(tsv.read_text(), scenario)
        if tsv.read_text() != text:
            tmp = tsv.with_name(f"{tsv.name}.{os.getpid()}.tmp")
            tmp.write_text(text)
            os.replace(tmp, tsv)


# ── the execution map ──────────────────────────────────────────────────

def segment_windows(frames: Sequence[int], first: int, last: int) -> list[tuple[int, int] | None]:
    """One window per segment of the grid `frames` (the route's cached states, as intervene lists them: frame 1 and
    the multiples of the stride) plus the end: the game frames [start, until) to profile, or None where the
    segment lies before `first`. Segment i of an intervene execution map is [frames[i], frames[i+1]); here the
    first one starts at `first` (the cached state at the handoff frame) rather than at frame 1, so the base route's
    own prefix is never replayed for the map. `last` is the scenario's last frame (inclusive)."""
    edges = [*frames, last + 1]
    windows: list[tuple[int, int] | None] = []
    for index in range(len(edges) - 1):
        start, until = max(edges[index], first), edges[index + 1]
        windows.append((start, until) if start < until else None)
    return windows


class MapResult(BaseModel):
    scenario: ScenarioName
    path: Path
    pcs: int                          # addresses the window executes
    functions: int                    # lifted-ROM function entries among them
    new_pcs: int                      # addresses no other route's execution map has
    new_functions: int                # function entries no other route's execution map has


def build_map(scenario: Scenario) -> MapResult:
    """Cache the states of [from, to] and write the scenario route's execution map (see the module comment)."""
    from concurrent.futures import ThreadPoolExecutor                       # noqa: PLC0415
    from wf.routes import route_named                                       # noqa: PLC0415
    from wf.tools import intervene as it                                    # noqa: PLC0415
    from wf.types import RouteName                                          # noqa: PLC0415
    route = route_named(RouteName(scenario.name))
    if route.from_frame != scenario.from_frame or int(route.length) != int(scenario.to):
        raise ToolOutputError(f"{scenario.name}: routes.tsv is out of date: run `wf scenario build {scenario.name}`")
    mgba_run, bios = it._resolve_mgba_run(), it._resolve_game_bios()
    first, last = int(scenario.from_frame), int(scenario.to)
    out_dir = it.route_states_dir(route)
    out_dir.mkdir(parents=True, exist_ok=True)
    for frame in (1, first):
        _save_state(route, frame, mgba_run, bios)
    stride = it.state_stride(route)
    marker = out_dir / ".grid-pass"
    if not (marker.exists() and marker.read_text() == f"{stride} {last}"):
        prefix = str(out_dir / str(route.name))
        cmd = [str(mgba_run), str(it._origin_rom()), "--quiet", "--frames", str((last - first) * 3 + 1000),
               "--bios", str(bios), "--input", str(route.trace), "--game-frame-addr", it._game_frame_addr(),
               "--load-state", str(it.state_path_at(route, first)), "--resume-game-frame", str(first),
               "--until-game-frame", str(last), "--save-state-every", str(stride), prefix] + it.replay_flags(route)
        done = subprocess.run(cmd, capture_output=True, text=True, check=False, timeout=it.STATE_RUN_TIMEOUT)
        if done.returncode != 0:
            raise ToolOutputError(f"{scenario.name}: the state pass failed ({done.returncode}): {done.stderr[-400:]}")
        # intervene's ensure_route_states finds the grid done (and does not replay the route from its start for the
        # states below `from`, which this pass never has) by this marker, as for the soft-reset sections of beastsp
        marker.write_text(f"{stride} {last}")
    frames = it.ensure_route_states(route, mgba_run=mgba_run, bios=bios, until=last)
    windows = segment_windows(frames, first, last)
    workdir = it.EXEC_MAP_DIR / str(route.name)
    workdir.mkdir(parents=True, exist_ok=True)
    pcs_of: dict[int, int] = {}
    try:
        def profile(index: int) -> list[int]:
            window = windows[index]
            if window is None:
                return []
            return it._profile_pcs(route, window[0], window[1], mgba_run=mgba_run, bios=bios, workdir=workdir)
        with ThreadPoolExecutor(max_workers=it.EXEC_MAP_THREADS) as pool:
            for index, pcs in enumerate(pool.map(profile, range(len(windows)))):
                for pc in pcs:
                    pcs_of.setdefault(pc, index)
    finally:
        import shutil                                                       # noqa: PLC0415
        shutil.rmtree(workdir, ignore_errors=True)
    if not pcs_of:
        raise ToolOutputError(f"{scenario.name}: profiling [{first}, {last}] found no executed address")
    it._write_exec_map(route, pcs_of, len(windows), (*frames, last + 1))
    return _compare_with_other_maps(scenario, pcs_of, it)


def _save_state(route, frame: int, mgba_run: Path, bios: Path) -> None:      # noqa: ANN001
    """The route's state at the start of game frame `frame` (a cold replay of the base's prefix, once; the
    intervene helper's 30 s limit is too short for a long base)."""
    from wf.tools import intervene as it                                    # noqa: PLC0415
    out = it.state_path_at(route, frame)
    if it._state_is_usable(out):
        return
    out.parent.mkdir(parents=True, exist_ok=True)
    if _copy_sibling_state(route, frame, out):
        return
    cmd = [str(mgba_run), str(it._origin_rom()), "--quiet", "--frames", str(frame * 3 + 1000), "--bios", str(bios),
           "--input", str(route.trace), "--game-frame-addr", it._game_frame_addr(), "--until-game-frame", str(frame),
           "--save-state", str(out)] + it.replay_flags(route)
    done = subprocess.run(cmd, capture_output=True, text=True, check=False, timeout=it.STATE_RUN_TIMEOUT)
    if done.returncode != 0 or not it._state_is_usable(out):
        raise ToolOutputError(f"{route.name}: no state at game frame {frame} ({done.returncode}): {done.stderr[-400:]}")


def _copy_sibling_state(route, frame: int, out: Path) -> bool:             # noqa: ANN001
    """The state at `frame` of another scenario with the same base and `from` (same input and pokes before `from`, so
    the same state): copied, so a second scenario on a boss battle does not replay the base's prefix again."""
    import shutil                                                           # noqa: PLC0415
    from wf.routes import route_named                                       # noqa: PLC0415
    from wf.tools import intervene as it                                    # noqa: PLC0415
    from wf.types import RouteName                                          # noqa: PLC0415
    def loaded(path: Path) -> Scenario | None:
        try:
            return load_scenario(path)
        except (ValueError, OSError):                                       # another scenario's file this code cannot read
            return None
    mine = next((sc for sc in map(loaded, scenario_paths()) if sc is not None and sc.name == str(route.name)), None)
    if mine is None or int(mine.from_frame) != frame:
        return False
    for path in scenario_paths():
        other = loaded(path)
        if other is None:
            continue
        if other.name == mine.name or other.base != mine.base or other.from_frame != mine.from_frame:
            continue
        try:
            candidate = it.state_path_at(route_named(RouteName(other.name)), frame)
        except Exception:                                                   # noqa: BLE001  (not built here)
            continue
        if it._state_is_usable(candidate):
            shutil.copyfile(candidate, out)
            return True
    return False


def _compare_with_other_maps(scenario: Scenario, pcs_of: dict[int, int], it) -> MapResult:   # noqa: ANN001
    """How much of the scenario's map no other route's map has (maps of the routes in exec-maps/, the
    scenario's own left out), counted in addresses and in function entries of bn6f.elf."""
    others: set[int] = set()
    for path in it.EXEC_MAP_DIR.glob("*.json"):
        if path.stem == scenario.name:
            continue
        try:
            others.update(int(pc) for pc in json.loads(path.read_text()).get("first", {}))
        except (OSError, ValueError):
            continue
    entries = {address & ~1 for address in it._load_b6f_info().funcs}
    mine = set(pcs_of)
    return MapResult(scenario=scenario.name, path=it.EXEC_MAP_DIR / f"{scenario.name}.json", pcs=len(mine),
                     functions=len(mine & entries), new_pcs=len(mine - others),
                     new_functions=len((mine - others) & entries))


# ── the custom screen's turns ──────────────────────────────────────────

CUSTOM_STATE = 0x020364C0          # the custom screen's state block: byte 0 = 4 and byte 1 = 4 while it accepts input
MAX_TURNS = 40


def custom_ready_frames(watch_lines: Sequence[str]) -> list[int]:
    """The game frames at which the custom screen becomes ready for input, from `--watch 0x020364C0 2` lines
    (`watch game=G hw=H b0 b1`): the first frame of each run in which both bytes read 4."""
    ready: list[int] = []
    before = False
    for line in watch_lines:
        match = re.match(r"watch game=(\d+) hw=\d+ ([0-9a-f]{2}) ([0-9a-f]{2})", line)
        if not match:
            continue
        now = match.group(2) == "04" and match.group(3) == "04"
        if now and not before:
            ready.append(int(match.group(1)))
        before = now
    return ready


def calibrate_turns(scenario: Scenario) -> tuple[int, ...]:
    """The `turns` of a chip_use scenario: replay the original from `from` with the input so far (battle input
    with L taps, plus the select program at each turn found so far), read the first frame after the last turn at
    which the custom screen is ready, add it, and go on until no new turn appears (the battle ended, or the
    scripted length ran out). Writes nothing: the caller puts the result in the TOML."""
    import tempfile                                                         # noqa: PLC0415
    from wf.routes import route_named                                       # noqa: PLC0415
    from wf.tools import intervene as it                                    # noqa: PLC0415
    from wf.types import RouteName                                          # noqa: PLC0415
    if scenario.inputs.generator != "chip_use":
        raise ToolOutputError(f"{scenario.name}: only chip_use scenarios have turns")
    route = route_named(RouteName(scenario.name))
    mgba_run, bios = it._resolve_mgba_run(), it._resolve_game_bios()
    first, last = int(scenario.from_frame), int(scenario.to)
    _save_state(route, first, mgba_run, bios)
    base_trace = (TRACES / f"{scenario.base}.trace").read_text()
    turns: list[int] = []
    with tempfile.TemporaryDirectory() as tmp:
        trace = Path(tmp) / "calibrate.trace"
        while len(turns) < MAX_TURNS:
            probe = scenario.model_copy(update={"inputs": scenario.inputs.model_copy(update={"turns": tuple(turns)})})
            trace.write_text(trace_text(probe, base_trace))
            cmd = [str(mgba_run), str(it._origin_rom()), "--quiet", "--frames", str((last - first) * 3 + 1000),
                   "--bios", str(bios), "--input", str(trace), "--game-frame-addr", it._game_frame_addr(),
                   "--load-state", str(it.state_path_at(route, first)), "--resume-game-frame", str(first),
                   "--until-game-frame", str(last), "--watch", hex(CUSTOM_STATE), "2"] + it.replay_flags(route)
            done = subprocess.run(cmd, capture_output=True, text=True, check=False, timeout=it.STATE_RUN_TIMEOUT)
            if done.returncode != 0:
                raise ToolOutputError(f"{scenario.name}: calibration run failed ({done.returncode}): {done.stderr[-400:]}")
            later = [frame for frame in custom_ready_frames(done.stdout.splitlines())
                     if frame > (turns[-1] + 400 if turns else first)]
            if not later:
                break
            turns.append(later[0])
    return tuple(turns)


def write_turns(path: Path, turns: Sequence[int]) -> None:
    """Put `turns = [...]` into the [inputs] table of the scenario file (replacing a line that is there)."""
    text = path.read_text()
    line = f"turns = [{', '.join(str(int(turn)) for turn in turns)}]"
    if re.search(r"^turns = .*$", text, re.M):
        text = re.sub(r"^turns = .*$", line, text, flags=re.M)
    else:
        text = re.sub(r"^(length = .*)$", lambda m: m.group(1) + "\n" + line, text, count=1, flags=re.M)
    path.write_text(text)


def run_calibrate(scenarios: Sequence[Scenario]) -> list[str]:
    lines: list[str] = []
    for scenario in scenarios:
        build_scenario(scenario)
        turns = calibrate_turns(scenario)
        write_turns(SCENARIOS / f"{scenario.name}.toml", turns)
        lines.append(f"{scenario.name}: {len(turns)} turns {list(turns)}")
    return lines


# ── the enemies of a battle (enemy_hp) ─────────────────────────────────

class EnemySlot(BaseModel):
    """A live T1 battle object of the enemy side at the start of a game frame."""
    model_config = ConfigDict(frozen=True)
    frame: int
    slot: int
    hp: int
    max_hp: int
    name_id: int

    @property
    def hp_address(self) -> int:
        return T1_OBJECTS + self.slot * T1_SIZE + HP

    def line(self) -> str:
        return (f"game {self.frame}: T1 object {self.slot} NameID {self.name_id:#x} HP {self.hp}/{self.max_hp} "
                f"(HP at {self.hp_address:#010x}; half {self.max_hp // 2}: poke {self.hp_address:#x}={self.max_hp // 2 - 1:#x}/2)")


def enemy_slots(ewram: bytes, frame: int) -> list[EnemySlot]:
    """The live enemy-side T1 objects (active bit set, Alliance 1, MaxHP != 0) in an EWRAM image (0x02000000 on)."""
    def u16(address: int) -> int:
        return int.from_bytes(ewram[address - 0x02000000:address - 0x02000000 + 2], "little")
    active = int.from_bytes(ewram[T1_ACTIVE - 0x02000000:T1_ACTIVE - 0x02000000 + 4], "little")
    out: list[EnemySlot] = []
    for slot in range(1, min(T1_SLOTS, 32)):
        base = T1_OBJECTS + slot * T1_SIZE
        if not active >> (31 - slot) & 1 or ewram[base + ALLIANCE - 0x02000000] != 1 or not u16(base + MAX_HP):
            continue
        out.append(EnemySlot(frame=frame, slot=slot, hp=u16(base + HP), max_hp=u16(base + MAX_HP), name_id=u16(base + NAME_ID)))
    return out


def read_enemies(scenario: Scenario, frames: Sequence[int]) -> list[EnemySlot]:
    """Replay the original from the scenario's state at `from` (its own trace and pokes) and read the enemy objects at the
    start of each game frame in `frames` (mgba_run --dump-mem-at-when; the dumps go to a temporary directory)."""
    import tempfile                                                         # noqa: PLC0415
    from wf.routes import route_named                                       # noqa: PLC0415
    from wf.tools import intervene as it                                    # noqa: PLC0415
    from wf.types import RouteName                                          # noqa: PLC0415
    route = route_named(RouteName(scenario.name))
    mgba_run, bios = it._resolve_mgba_run(), it._resolve_game_bios()
    first = int(scenario.from_frame)
    wanted = sorted(int(frame) for frame in frames)
    if not wanted or wanted[0] < first:
        raise ToolOutputError(f"{scenario.name}: frames must be at or after from ({first})")
    _save_state(route, first, mgba_run, bios)
    with tempfile.TemporaryDirectory() as tmp:
        prefix = str(Path(tmp) / "mem")
        cmd = [str(mgba_run), str(it._origin_rom()), "--quiet", "--frames", str((wanted[-1] - first) * 3 + 1000),
               "--bios", str(bios), "--input", str(route.trace), "--game-frame-addr", it._game_frame_addr(),
               "--load-state", str(it.state_path_at(route, first)), "--resume-game-frame", str(first),
               "--until-game-frame", str(wanted[-1] + 1),
               "--dump-mem-at-when", ",".join(str(frame) for frame in wanted), prefix] + it.replay_flags(route)
        done = subprocess.run(cmd, capture_output=True, text=True, check=False, timeout=it.STATE_RUN_TIMEOUT)
        if done.returncode != 0:
            raise ToolOutputError(f"{scenario.name}: the dump run failed ({done.returncode}): {done.stderr[-400:]}")
        out: list[EnemySlot] = []
        for frame in wanted:
            path = Path(f"{prefix}_{frame}.ewram.bin")
            if not path.exists():
                raise ToolOutputError(f"{scenario.name}: no dump at game frame {frame} (the run ended before it)")
            ewram = path.read_bytes()
            mega = T1_OBJECTS + HP - 0x02000000
            print(f"{scenario.name}: game {frame}: MegaMan HP {int.from_bytes(ewram[mega:mega + 2], 'little')}, "
                  f"game state subsystem {ewram[0x1B80]:#x}", flush=True)
            out += enemy_slots(ewram, frame)
        return out


def run_enemies(scenarios: Sequence[Scenario], frames: Sequence[int]) -> list[str]:
    lines: list[str] = []
    for scenario in scenarios:                    # built before (`wf scenario build`): routes.tsv is read at import
        found = read_enemies(scenario, frames)
        lines += [f"{scenario.name}: {slot.line()}" for slot in found] or [f"{scenario.name}: no live enemy object"]
    return lines


# ── the commands ───────────────────────────────────────────────────────

def chosen_scenarios(names: Sequence[str], every: bool) -> tuple[Scenario, ...]:
    if every == bool(names):
        raise ToolOutputError("give scenario names, or --all (not both)")
    paths = scenario_paths() if every else tuple(SCENARIOS / f"{name}.toml" for name in names)
    missing = [str(path) for path in paths if not path.exists()]
    if missing:
        raise ToolOutputError(f"no scenario file: {', '.join(missing)}")
    return tuple(load_scenario(path) for path in paths)


def run_build(scenarios: Sequence[Scenario]) -> list[str]:
    lines: list[str] = []
    for scenario in scenarios:
        built = build_scenario(scenario)
        lines.append(f"{scenario.name}: {built.trace.name}, {built.poke.name}"
                     f"{', ' + built.sav.name + ' -> ' + str(built.sav.readlink()) if built.sav else ''}; "
                     f"routes.tsv: {built.routes_line.replace(chr(9), ' ')}")
    return lines


def run_map(scenarios: Sequence[Scenario]) -> list[str]:
    lines: list[str] = []
    for scenario in scenarios:
        result = build_map(scenario)
        lines.append(f"{scenario.name}: map {result.path}: {result.pcs} addresses, {result.functions} function entries; "
                     f"no other map has {result.new_pcs} addresses, {result.new_functions} function entries")
    return lines


def run_map_on_spare(scenarios: Sequence[Scenario], spare_host: str | None) -> list[str]:
    """`map` on the spare box (heavy: it replays the base to `from` and profiles the window): tools/ copied over,
    `wf scenario build` then `map` there (the spare has no .sav links until build makes them), detached and waited
    on by process id; the maps come back to build/intervene/exec-maps and the log is printed."""
    from wf.repo import REPO                                                  # noqa: PLC0415
    from wf.tools import discover_remote as remote                            # noqa: PLC0415
    spare = remote.spare_named(spare_host or None)
    remote.sync_tools(spare, REPO)
    remote.sync_exec_maps(spare, REPO)      # the other routes' maps: the comparison counts what only this one reaches
    names = " ".join(scenario.name for scenario in scenarios)
    work = "build-wf-runs/scenario-map"
    log = f"{work}/{scenarios[0].name if len(scenarios) == 1 else 'all'}.log"
    pid = remote.start_detached(spare, f"set -e; ./wf scenario build {names}; ./wf scenario map {names}", log)
    print(f"{spare.host}: pid {pid}, log {log}", flush=True)
    remote.wait_for_success(spare, pid, log)
    text = remote.run_ok(spare, f"cat {log}")
    local = REPO / "build/intervene/exec-maps"
    local.mkdir(parents=True, exist_ok=True)
    for scenario in scenarios:
        remote.fetch(spare, f"build/intervene/exec-maps/{scenario.name}.json", local / f"{scenario.name}.json")
    return [line for line in text.splitlines() if line.startswith("scn_")]
