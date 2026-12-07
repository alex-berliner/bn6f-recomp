#!/usr/bin/env python3
"""Chip scenarios: boss scenarios (tools/traces/scenarios/scn_*.toml, docs/workflows/scenario.md) whose draw pile
holds chips that no route ever launches and whose input (`chip_use`) selects and uses them.

  tools/chip_scenarios.py targets                 the chips behind never-run launch tables (build/never_run_roots.tsv)
  tools/chip_scenarios.py plan [--per N]          which chips each scenario of a batch holds (dry run)
  tools/chip_scenarios.py write NAME ROUTE TRIGGER ID[,ID...] [--length N] [--seed N]
                                                  write tools/traces/scenarios/NAME.toml: the beastsp section ROUTE's boss
                                                  battle whose settings were written at game frame TRIGGER (battles.tsv),
                                                  eBattleFolder replaced one frame after the fill by a pile of those chips

A pile is 30 halfwords (`chipId | code << 9`, the code the first valid code of the chip); the hand is its first 5 and a
turn uses the chips it selects, so the target chips come first and the rest of the pile is filled with the next ones."""
from __future__ import annotations

import argparse
import collections
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
sys.path.insert(0, os.path.join(ROOT, "tools", "verify"))
import never_run_roots as nrr                                  # noqa: E402

BATTLES = os.path.join(ROOT, "tools", "traces", "battles.tsv")
SCENARIOS = os.path.join(ROOT, "tools", "traces", "scenarios")
ROOTS_TSV = os.path.join(ROOT, "build", "never_run_roots.tsv")
PILE = 0x0203CDB0
PILE_SIZE = 30
LIVE_PACK, OBFUSCATED_PACK = 0x02004C20, 0x020008A0           # the pack bytes the custom screen's ownership check compares
FILLER = (1, 0)                                                # Cannon: a chip that does nothing new


def chip_codes() -> dict[int, list[int]]:
    """chip id -> its valid codes (bytes 0-3 of the ChipDataArr entry that are not 0xFF, at most 0x1A)."""
    text = open(os.path.join(ROOT, "bn6f", "data", "ChipDataArr.s")).read()
    out: dict[int, list[int]] = {}
    for index, block in enumerate(re.findall(r"chip_data_struct \[(.*?)\]", text, re.S)):
        codes = int(re.search(r"codes: (0x[0-9A-Fa-f]+)", block).group(1), 16)
        out[index] = [(codes >> shift) & 0xFF for shift in (0, 8, 16, 24) if (codes >> shift) & 0xFF <= 0x1A]
    return out


def launch_key(family: int, subfamily: int) -> tuple[str, int]:
    """The launch table and index a chip's (attack_family, attack_subfamily) runs through."""
    if family == 0x15:
        return ("off_802CCB4", subfamily)
    if family == 0x1B:
        return ("off_802CD5C", subfamily)
    if family == 0x1C:
        return ("off_80EC3F0", subfamily)
    return ("AIAttackJumptable", family - 0x10)


NEVER_FILE: str | None = None                                  # `coverage.py target --list FILE`: the functions still never run


def never_run_counts() -> dict[tuple[str, int], int]:
    """(table, index) -> never-run functions behind it (build/never_run_roots.tsv: tools/never_run_roots.py); with NEVER_FILE only
    the ones that file still lists."""
    counts: dict[tuple[str, int], int] = collections.defaultdict(int)
    still = {line.split("\t")[0] for line in open(NEVER_FILE)} if NEVER_FILE else None
    for line in open(ROOTS_TSV):
        if line.startswith("#"):
            continue
        row = line.rstrip("\n").split("\t")
        if still is not None and row[0] not in still:
            continue
        try:
            counts[(row[7], int(row[8].replace("+", ""), 16) // 4)] += 1
        except ValueError:
            continue
    return counts


def target_chips() -> list[tuple[int, str, int, int, int]]:
    """[(chip id, name, family, subfamily, never-run functions behind its table index)] of the chips with a code."""
    counts, codes = never_run_counts(), chip_codes()
    out = []
    for cid, name, family, subfamily in nrr.chip_table():
        count = counts.get(launch_key(family, subfamily), 0)
        if count and codes.get(cid):
            out.append((cid, name, family, subfamily, count))
    return out


def chip_library_types() -> dict[int, int]:
    text = open(os.path.join(ROOT, "bn6f", "data", "ChipDataArr.s")).read()
    return {i: int(re.search(r"library_type: (0x[0-9A-Fa-f]+)", b).group(1), 16)
            for i, b in enumerate(re.findall(r"chip_data_struct \[(.*?)\]", text, re.S))}


def pile_words(ids: list[int], codes: dict[int, list[int]]) -> list[int]:
    """The 30-halfword pile: the chips of `ids` in order (an id may be `id:code`; else the chip's first valid code),
    then FILLER."""
    words = [(cid | (code if code is not None else codes[cid][0]) << 9) for cid, code in map(split_id, ids[:PILE_SIZE])]
    words += [FILLER[0] | FILLER[1] << 9] * (PILE_SIZE - len(words))
    return words


WILDCARD = 26                                                  # code '*': selectable with any chips
HAND = 5
PA_TABLE = 0x0802BCB0                                          # off_802BCB0: the chip-combination patterns the custom screen scans


def program_advances() -> list[tuple[int, list[int]]]:
    """[(result chip id, ingredient chip ids in selection order)] of the kind-4 patterns of off_802BCB0 (custMenu_matchChipComboPattern:
    count, kind, result, then `count` chip ids; the selected chips' ids are compared with them, whatever their codes)."""
    rom = open(os.path.join(ROOT, "bn6f", "bn6f.gba"), "rb").read()

    def word(address: int) -> int:
        return int.from_bytes(rom[address - 0x08000000:address - 0x08000000 + 4], "little")
    out, index = [], 0
    while word(PA_TABLE + 4 * index):
        entry = word(PA_TABLE + 4 * index) - 0x08000000
        count, kind = rom[entry], rom[entry + 1]
        if kind == 4:
            result = int.from_bytes(rom[entry + 2:entry + 4], "little")
            out.append((result, [int.from_bytes(rom[entry + 4 + 2 * i:entry + 6 + 2 * i], "little") for i in range(count)]))
        index += 1
    return out


def shared_code(ids: list[int], codes: dict[int, list[int]]) -> int | None:
    """A code under which the custom screen takes all of `ids` in one selection: the code every chip that has no '*' lists,
    else '*' (None if there is none). A chip that lists '*' is entered with '*'."""
    plain = [cid for cid in ids if WILDCARD not in codes[cid]]
    if not plain:
        return WILDCARD
    common = set(codes[plain[0]])
    for cid in plain[1:]:
        common &= set(codes[cid])
    return min(common) if common else None


def pa_hand(ingredients: list[int], codes: dict[int, list[int]]) -> list[tuple[int, int]] | None:
    """One hand that forms a Program Advance: the ingredients in order (the pattern is matched on the selected chips in
    selection order), each with the shared code ('*' for the ones that list it), topped up with Cannon ('*')."""
    code = shared_code(ingredients, codes)
    if code is None:
        return None
    hand = [(cid, WILDCARD if WILDCARD in codes[cid] else code) for cid in ingredients]
    return hand + [(FILLER[0], WILDCARD)] * (HAND - len(hand))


def pack_hands(ids: list[int], codes: dict[int, list[int]]) -> list[list[tuple[int, int]]]:
    """Hands of 5 [(chip id, code)] that the custom screen lets a turn select whole: it accepts a chip whose code equals the
    code of the chips already selected, or '*' (26), which every chip that lists it can take; a hand is built around the
    code that most of the remaining chips share, topped up with '*' chips, then with Cannon ('*'), which any hand takes."""
    left = list(dict.fromkeys(ids))
    wild = [cid for cid in left if WILDCARD in codes[cid]]
    plain = [cid for cid in left if WILDCARD not in codes[cid]]
    hands: list[list[tuple[int, int]]] = []
    while plain:
        votes = collections.Counter(code for cid in plain for code in codes[cid])
        code = max(votes, key=lambda c: (votes[c], -c))
        chosen = sorted((cid for cid in plain if code in codes[cid]), key=lambda cid: (len(codes[cid]), cid))[:HAND]
        plain = [cid for cid in plain if cid not in chosen]
        hand = [(cid, code) for cid in chosen]
        while len(hand) < HAND and wild:
            hand.append((wild.pop(0), WILDCARD))
        hands.append(hand + [(FILLER[0], WILDCARD)] * (HAND - len(hand)))
    while wild:
        group, wild = wild[:HAND], wild[HAND:]
        hands.append([(cid, WILDCARD) for cid in group] + [(FILLER[0], WILDCARD)] * (HAND - len(group)))
    return hands


def split_id(item) -> tuple[int, int | None]:                    # noqa: ANN001
    if isinstance(item, tuple):
        return item
    return (int(item), None)


def boss_battle(route: str, trigger: int) -> dict[str, str]:
    for line in open(BATTLES):
        if line.startswith("#") or line.startswith("route\t"):
            continue
        row = line.rstrip("\n").split("\t")
        if row[0] == route and int(row[1]) == trigger:
            return dict(zip(["route", "trigger", "settings", "writer_pc", "source", "start", "folder", "end", "boss",
                             "enemies"], row))
    raise SystemExit(f"no battle of {route} with trigger frame {trigger} in {BATTLES}")


def hands_toml(entries: list) -> str:                           # noqa: ANN001
    """The chips each turn's hand uses, in order (fillers left out; a Program Advance as its result id), as a TOML array of arrays."""
    advances = program_advances()
    groups = []
    for index in range(0, len(entries), HAND):
        ids = [split_id(item)[0] for item in entries[index:index + HAND]]
        for result, ingredients in advances:
            if ids[:len(ingredients)] == ingredients:
                ids = [result] + ids[len(ingredients):]
                break
        groups.append("[" + ", ".join(str(cid) for cid in ids if cid != FILLER[0]) + "]")
    return "[" + ", ".join(groups) + "]"


def scenario_toml(name: str, route: str, trigger: int, ids: list[int], length: int, seed: int) -> str:
    battle = boss_battle(route, trigger)
    codes = chip_codes()
    folder = int(battle["folder"])
    first = (folder - 12) // 20 * 20
    if all(split_id(item)[1] is None for item in ids):                     # plain ids: packed into hands that select whole
        ids = [entry for hand in pack_hands([split_id(item)[0] for item in ids], codes) for entry in hand]
    words = pile_words(ids, codes)
    writes = ",".join(f"{PILE + 2 * index:#x}={word:#x}/2" for index, word in enumerate(words))
    sys.path.insert(0, os.path.join(ROOT, "tools", "verify"))
    import boss_owned                                          # noqa: PLC0415
    owned = boss_owned.usable(route, folder)
    pile_ids = sorted({word & 0x1FF for word in words})
    extra = [cid for cid in pile_ids if cid not in owned]       # ownership bytes of the pile's chips the save does not own
    writes += "".join(f",{LIVE_PACK + cid:#x}=*{OBFUSCATED_PACK + cid:#x}^0x81/1" for cid in extra)
    names = {cid: n for cid, n, _f, _s in nrr.chip_table()}
    held = ", ".join(f"{names[split_id(item)[0]]} ({split_id(item)[0]:#x})" for item in ids[:PILE_SIZE]
                     if split_id(item)[0] != FILLER[0])
    return f"""# {route}'s boss battle (settings written in game frame {trigger}, {battle['enemies'].split(';')[0]}), with a draw pile of chips no route launches written into eBattleFolder one frame after the game fills it (frame {folder + 1}), and chip_use input: each turn selects the first {5} chips of the hand and uses them. docs/workflows/scenario.md
base = "{route}"
kind = "boss"
from = {first}
to = {first + length}
note = "{route} boss battle of game frame {trigger}: eBattleFolder (0x0203CDB0, 30 halfwords) replaced after the fill at {folder} by the chips {held}; chip_use input (seed {seed}) for {length} frames"

[inputs]
generator = "chip_use"
seed = {seed}
length = {length}
chips = {hands_toml(ids)}

[[pokes]]
frame = {folder + 1}
landed = {folder + 1}
writes = "{writes}"
"""


def plan_hands(route: str, trigger: int, skip: set[int] = frozenset(), own_all: bool = False):     # noqa: B008
    """The hands for a boss battle: one per Program Advance of a target chip whose ingredients the save owns, then the owned target
    chips (not already in `skip`) packed 5 to a hand."""
    sys.path.insert(0, os.path.join(ROOT, "tools", "verify"))
    import boss_owned                                          # noqa: PLC0415
    codes = chip_codes()
    battle = boss_battle(route, trigger)
    owned = boss_owned.usable(route, int(battle["folder"]))
    if not own_all:                                            # chips the save does not own need their ownership byte poked
        owned = set(range(412))
    targets = {cid: row for cid, *row in ((t[0], *t[1:]) for t in target_chips())}
    advances = program_advances()
    results = {result for result, _ in advances}
    hands, covered = [], set(skip)
    for result, ingredients in advances:
        if result in targets and result not in covered and all(cid in owned for cid in ingredients):
            hand = pa_hand(ingredients, codes)
            if hand:
                hands.append(hand)
                covered.add(result)
    chain_of = {cid: launch_key(targets[cid][1], targets[cid][2]) for cid in targets}
    done_chains = {chain_of[cid] for cid in covered if cid in chain_of}
    library = chip_library_types()
    best: dict[tuple[str, int], int] = {}
    for cid in sorted(targets):                                 # one chip per launch chain: the lowest library type (megas and gigas are counted)
        if cid in owned and cid not in results and cid not in covered and chain_of[cid] not in done_chains:
            if chain_of[cid] not in best or library[cid] < library[best[chain_of[cid]]]:
                best[chain_of[cid]] = cid
    ordinary = sorted((c for c in best.values() if library[c] == 0), key=lambda c: (-targets[c][3], c))
    heavy = sorted((c for c in best.values() if library[c] != 0), key=lambda c: (library[c], -targets[c][3], c))
    return hands + pack_hands(ordinary, codes), pack_hands(heavy, codes)


# Navi formations whose AI (off_80F23AC / off_80F2668) no route fights: AI index -> (settings record, Navi) (tools/verify/battle_index.py's decoder
# over BattleSettings.s: the records with a Navi enemy)
NAVI_RECORDS = {0x1: (0x080AF2E0, "HeatMan"), 0x2: (0x080AF580, "ElecMan"), 0x3: (0x080AF390, "SlashMan"), 0x4: (0x080AF630, "EraseMan"),
                0x5: (0x080AF6E0, "ChargeMan"), 0x17: (0x080AF600, "Navi 0x185"), 0x13: (0x080AF6F0, "Bass-class 0x16d"),
                0xB: (0x080AEFE0, "ProtoMan-class 0x13d"), 0x8: (0x080AEF50, "TenguMan-class 0x12b"), 0x18: (0x080AF610, "Navi 0x18b"),
                0xE: (0x080AEEA0, "CircusMan-class 0x150"), 0x15: (0x080AF6B0, "Cybeast Falzar 0x179")}


def virus_toml(name: str, base: str, trigger: int, record: int, label: str, length: int, seed: int) -> str:
    first = trigger // 20 * 20 - 20
    live = base.startswith("beastsp")          # a poke-live base: a write lands at the start of its frame, before the game's own write of the
    poke_frame = trigger + 1 if live else trigger    # frame, so the pointer is written one frame later (the battle reads it after)
    return f"""# {base}'s encounter written in game frame {trigger}, with the Navi formation {label}: record {record:#010x} instead of the one the route met; chip_use input (the player's own folder). docs/workflows/scenario.md
base = "{base}"
kind = "virus"
from = {first}
to = {first + length}
note = "{base} frame {trigger} encounter with the battle-settings record {record:#010x} ({label}), then {length} frames of chip_use input"

[inputs]
generator = "chip_use"
seed = {seed}
length = {length}
start = {trigger + 1}                    # the base route's own input goes on to the frame after the encounter roll

[[pokes]]
frame = {poke_frame}
{'landed = ' + str(poke_frame) + chr(10) if live else ''}writes = "0x2001b9c={record:#010x}/4"
"""


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = parser.add_subparsers(dest="cmd", required=True)
    sub.add_parser("targets")
    plan = sub.add_parser("plan")
    plan.add_argument("--per", type=int, default=30)
    batch = sub.add_parser("batch")
    batch.add_argument("prefix")
    batch.add_argument("route")
    batch.add_argument("trigger", type=int)
    batch.add_argument("--length", type=int, default=8000)
    batch.add_argument("--seed", type=int, default=1)
    batch.add_argument("--dry-run", action="store_true")
    batch.add_argument("--never", help="coverage.py target --list FILE: only the launch chains that still have never-run functions")
    batch.add_argument("--skip", default="", help="chip ids (comma separated) that an earlier batch already fires")
    navi = sub.add_parser("navi")
    navi.add_argument("base")
    navi.add_argument("trigger", type=int)
    navi.add_argument("--length", type=int, default=6000)
    navi.add_argument("--prefix", default="scn_n_")
    navi.add_argument("--seed-base", type=int, default=40)
    navi.add_argument("--only", default="", help="comma separated AI indexes (hex) to write; default all")
    write = sub.add_parser("write")
    write.add_argument("name")
    write.add_argument("route")
    write.add_argument("trigger", type=int)
    write.add_argument("ids")
    write.add_argument("--length", type=int, default=8000)
    write.add_argument("--seed", type=int, default=1)
    args = parser.parse_args()
    if args.cmd == "targets":
        for cid, name, family, subfamily, count in sorted(target_chips(), key=lambda t: -t[4]):
            print(f"{cid:#05x} {name:10s} family {family:#04x} sub {subfamily:#04x} {launch_key(family, subfamily)[0]} {count}")
    elif args.cmd == "plan":
        chips = sorted(target_chips(), key=lambda t: (-t[4], t[0]))
        for start in range(0, len(chips), args.per):
            print(" ".join(f"{c[0]:#x}:{c[1]}" for c in chips[start:start + args.per]))
    elif args.cmd == "navi":
        only = {int(x, 16) for x in args.only.split(",") if x}
        for ai, (record, label) in NAVI_RECORDS.items():
            if only and ai not in only:
                continue
            name = f"{args.prefix}{args.base.replace('battles', 'b').replace('beastsp_', '')}_ai{ai:x}"
            open(os.path.join(SCENARIOS, name + ".toml"), "w").write(
                virus_toml(name, args.base, args.trigger, record, label, args.length, args.seed_base + ai))
            print(name)
    elif args.cmd == "batch":
        global NEVER_FILE
        NEVER_FILE = args.never
        skip = {int(part, 0) for part in args.skip.split(",") if part}
        ordinary, heavy = plan_hands(args.route, args.trigger, skip)
        per = PILE_SIZE // HAND
        names = {cid: n for cid, n, _f, _s in nrr.chip_table()}
        # A battle lets MEGA_LIMIT mega chips and GIGA_LIMIT giga chips through the custom screen (the rest become error chip 0x185;
        # measured: 10 and 2): a pile gets two hands of mega/giga chips (a giga chip only in the first), the rest ordinary hands.
        library = chip_library_types()
        groups = []
        heavy_left = list(heavy)
        while ordinary or heavy_left:
            group = []
            gigas = 0
            for _ in range(2):
                if heavy_left:
                    hand = heavy_left.pop(0)
                    gigas += sum(1 for cid, _c in hand if library[cid] == 2)
                    if gigas > 2:                               # too many gigas: leave this hand for the next pile
                        heavy_left.insert(0, hand)
                        break
                    group.append(hand)
            while len(group) < per and ordinary:
                group.append(ordinary.pop(0))
            groups.append(group)
        for index, group in enumerate(groups):
            index *= per
            name = f"{args.prefix}{index // per + 1}"
            print(name, " | ".join(" ".join(names[cid] for cid, _ in hand if cid != FILLER[0]) for hand in group))
            if not args.dry_run:
                entries = [entry for hand in group for entry in hand]
                path = os.path.join(SCENARIOS, name + ".toml")
                open(path, "w").write(scenario_toml(name, args.route, args.trigger, entries, args.length,
                                                    args.seed + index // per))
    else:
        ids = [(int(part.split(":")[0], 0), int(part.split(":")[1], 0) if ":" in part else None) for part in args.ids.split(",")]
        path = os.path.join(SCENARIOS, args.name + ".toml")
        open(path, "w").write(scenario_toml(args.name, args.route, args.trigger, ids, args.length, args.seed))
        print(path)


if __name__ == "__main__":
    main()
