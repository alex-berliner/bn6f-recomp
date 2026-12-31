#!/usr/bin/env python3
"""Object scenarios: battle and menu scenarios (tools/traces/scenarios/scn_u3_*.toml, docs/workflows/scenario.md, kind `object`)
that run handlers of the object state machines no route enters, by writing the object records the handlers belong to.

  tools/object_scenarios.py write [NAME ...]   write tools/traces/scenarios/NAME.toml (default: all of SCENARIOS)

How it works. A battle object is a record of a pool (T1, T3 or T4), chosen by its Index in T1BattleObjectJumptable and its two
siblings, and stepped by its CurState, CurAction and CurPhase. A wave writes a record into a free slot at the end of its pool, as
SpawnBattleObjectCommon leaves one (zero, then index, panel, coordinates, alliance, related object), sets the pool's active bit
and links the record in front of MegaMan, the first object of the list. The game's own init handler (CurState 0) runs next.
Three frames later the wave writes the state, action and phase whose table entry leads to the target function. The next wave
links its records in the same place, which drops what is left of the wave before it.

An actor step writes CurAction of MegaMan or of the boss, the actor type and AI index that choose its attack table, and the first
word of its attack variables, the step. A sprite wave writes a menu sprite record (index, CurState) into a free slot.

These states are SYNTHETIC: the spawners of most of these objects have no caller, and the entries belong to other enemies, so
no save reaches them. What the scenario tests is each handler on a well-formed record, in the running game.
"""
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SPECS = ROOT / "tools/traces/scenarios/scn_u3_specs.json"      # the chosen table entries, by scenario
LIST_START = 0x02009380                 # eBattleObjectsLinkedListStart; the next pointer is at +4
MEGAMAN, BOSS = 0x0203A9B0, 0x0203AA88
MEGAMAN_AI, BOSS_AI = 0x02034080, 0x02034180      # their AIData
# type: (first slot's list node, slot size, active bitfield, Flags of a new object, bytes SpawnBattleObjectCommon clears, last slot)
POOLS = {1: (0x0203A9A0, 0xD8, 0x02034000, 0x19, 0x8C, 27), 3: (0x0203CFD0, 0xD8, 0x02034F54, 0x09, 0x8C, 31),
         4: (0x02036860, 0xC8, 0x02036710, 0x19, 0x7C, 31)}


def new_object(kind: int, index: int, params: int) -> tuple[int, list[str]]:
    """The list node of the pool's last slot, and the writes that fill it as a new object on panel (5, 1), MegaMan's side."""
    base, size, bitfield, flags, cleared, slot = POOLS[kind]
    node = base + slot * size
    at = node + 0x10
    record = bytearray(cleared)
    for offset, value, length in ((0x04, params, 4), (0x12, 5, 1), (0x13, 1, 1), (0x14, 5, 1), (0x15, 1, 1),   # Params, Panel, FuturePanel
                                  (0x2C, 1, 2), (0x34, 60 << 16, 4), (0x38, 16 << 16, 4),      # Damage, X, Y
                                  (0x4C, MEGAMAN, 4)):                                         # RelatedObject1Ptr
        record[offset:offset + length] = value.to_bytes(length, "little")
    return node, [f"{at:#x}={flags:#x}/1", f"{at + 1:#x}={index:#x}/1",
                  *(f"{at + i:#x}={int.from_bytes(record[i:i + 4], 'little'):#x}/4" for i in range(4, cleared, 4))]


def object_waves(specs: list, start: int, gap: int) -> list[tuple[int, str]]:
    """Up to one object per pool in each wave. The low byte of an active bitfield is slots 24 to 31, which the battle itself does not
    reach: writing it sets this wave's slot and nothing else."""
    queues = {kind: [s for s in specs if s[0] == kind] for kind in POOLS}
    pokes, frame = [], start
    while any(queues.values()):
        wave = [queue.pop(0) for queue in queues.values() if queue]
        writes, states, chain = [], [], [LIST_START]
        for kind, index, state, action, phase, params in wave:
            node, filled = new_object(kind, index, params)
            chain.append(node)
            writes += [*filled, f"{POOLS[kind][2]:#x}={1 << 31 - POOLS[kind][5]:#x}/1"]
            if (state, action, phase) != (0, 0, 0):
                states.append(f"{node + 0x18:#x}={state | action << 8 | phase << 16:#x}/4")
        chain.append(MEGAMAN - 0x10)
        for a, b in zip(chain, chain[1:]):
            writes += [f"{a + 4:#x}={b:#x}/4", f"{b:#x}={a:#x}/4"]
        pokes.append((frame, ",".join(writes)))
        if states:
            pokes.append((frame + 3, ",".join(states)))
        frame += gap
    return pokes


def actor_steps(specs: list, start: int, gap: int) -> list[tuple[int, str]]:
    """(actor type, AI index, action, step) per step: type 2 (player) on MegaMan; 1 (navi) and 0 (virus) on the boss."""
    pokes = []
    for n, (actor, ai, action, step) in enumerate(specs):
        at, data = (MEGAMAN, MEGAMAN_AI) if actor == 2 else (BOSS, BOSS_AI)
        variables = [f"{data + 0xA0 + i:#x}={0 if i else step:#x}/4" for i in range(0, 0x50, 4)]
        pokes.append((start + n * gap, ",".join([f"{at + 8:#x}={4 | action << 8:#x}/4", f"{data:#x}={actor}/1",
                                                 f"{data + 1:#x}={ai}/1", *variables])))
    return pokes


def sprite_waves(table: list[int], array: int, slots: list[int], start: int) -> list[tuple[int, str]]:
    """Records of a menu sprite array (0x58 bytes each) in CurState 8, the free handler."""
    pokes, frame = [], start
    for i in range(0, len(table), len(slots)):
        pokes.append((frame, ",".join(f"{array + s * 0x58:#x}=1/1,{array + s * 0x58 + 1:#x}={index:#x}/1,"
                                      f"{array + s * 0x58 + 4:#x}=0/4,{array + s * 0x58 + 8:#x}=8/4"
                                      for s, index in zip(slots, table[i:]))))
        frame += 3
    return pokes


HP = (66990, f"{MEGAMAN + 0x24:#x}=0x270f/2,{MEGAMAN + 0x26:#x}=0x270f/2")
BOSS_NOTE = "beastsp_r11's boss battle, no input after the custom screen, MegaMan's HP at 9999 so that he lives; "
SPEC = json.loads(SPECS.read_text()) if SPECS.exists() else {}


def battle(name: str, what: str, pokes: list, tail: int = 150) -> dict:
    return dict(base="beastsp_r11", frm=66820, to=pokes[-1][0] + tail, note=BOSS_NOTE + what, pokes=[HP, *pokes],
                inputs='script = ["START", "A"]\nscript_from = 66980\nstep = 30\ntail_every = 0\n')


def scenarios() -> dict[str, dict]:
    out = {}
    for name, spec in SPEC.items():
        if spec["kind"] == "objects":
            pokes = object_waves(spec["specs"], 67405, spec["gap"])
            for own in spec["alone"]:            # they stop the time for the other objects: a longer wave of their own, at the end
                pokes += object_waves([own], pokes[-1][0] + spec["gap"], 0)
            out[name] = battle(name, f"{len(spec['specs'] + spec['alone'])} battle objects written into free slots, one per pool and wave: the game's init "
                               "handler runs, then the state, action and phase whose table entry no route takes (tools/object_scenarios.py). "
                               "SYNTHETIC: most of their spawners have no caller", pokes)
        elif spec["kind"] == "actors":
            out[name] = battle(name, f"{len(spec['specs'])} attack steps of navi, virus and shared attack tables no route takes, set on the boss or "
                               "MegaMan (CurAction, AI index, step; tools/object_scenarios.py). SYNTHETIC: the steps belong to other "
                               "enemies", actor_steps(spec["specs"], 67405, spec["gap"]))
        else:
            pokes = sprite_waves(spec["indexes"], spec["array"], spec["slots"], spec["start"])
            out[name] = dict(base=spec["base"], frm=spec["from"], to=pokes[-1][0] + 60, note=spec["note"], pokes=pokes, inputs=spec["inputs"])
    return out


def toml(name: str, s: dict) -> str:
    return (f"# written by tools/object_scenarios.py write {name}; docs/workflows/scenario.md, kind `object`\n"
            f'base = "{s["base"]}"\nkind = "object"\nfrom = {s["frm"]}\nto = {s["to"]}\nnote = "{s["note"]}"\n\n'
            f'[inputs]\ngenerator = "key_script"\nseed = 1\nlength = {s["to"] - s["frm"]}\n{s["inputs"]}'
            + "".join(f'\n[[pokes]]\nframe = {f}\nlanded = {f}\nwrites = "{w}"\n' for f, w in s["pokes"]))


def main() -> None:
    if len(sys.argv) < 2 or sys.argv[1] != "write":
        raise SystemExit(__doc__)
    every = scenarios()
    for name in sys.argv[2:] or every:
        path = ROOT / "tools/traces/scenarios" / f"{name}.toml"
        path.write_text(toml(name, every[name]))
        print(path)


if __name__ == "__main__":
    main()
