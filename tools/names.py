#!/usr/bin/env python3
"""Today's name of a symbol: the knowledge layer is keyed by function name, and names move.

    python3 tools/names.py NAME...                # what each name is called today
    python3 tools/names.py --check FILE...        # every name a knowledge-layer file holds resolves
    python3 tools/names.py --stale FILE...        # the names in FILE that are not today's (what --check would rewrite)

The record of a rename is symbols/db: tools/rename_symbol.py writes NEW.yaml, sets its `name` to
NEW, adds OLD to `previous_names` and renames the symbol in bn6f (whose ELF and sources therefore
have no OLD label left). A rename back drops the name again, so `previous_names` maps an old name
straight onto the name its symbol has now, with no chain to follow; one name is claimed by two
entries only once (`oCutsceneCameraInfo_Unk_24`), and a name that is in use today is never moved:
current_name() leaves every name the tables know alone.

Where `previous_names` is silent, the address decides: bn6f's symbol at the same address is the
same function. The address a name stands for comes from its entry's `address` (db), the knowledge
layer's own name/address table (symbols/signatures.tsv, written by the archived tools/sig/write_db.py) or the
imported symbols (symbols/imported_symbols.tsv); a placeholder name that no table holds
(`sub_801BEE0`, `unk_2000FC0`) carries its own address in its last seven hex digits.

The tables themselves move too (build-abi/graph.json is an export, build/sig/*.json are results of
a pass over it, and either can be older than a rename), so a lookup does not trust one name: ByName
wraps a table keyed by symbol names and answers under any name of that symbol, and resolved_graph()
renames the whole export once, on load. Both are what the readers of the knowledge layer use
(the archived tools/sig/subsys_prompt.py, ask.py, sysfarm.py, subsystems.py). The
tables are read once per process, on first use.
"""
from __future__ import annotations

import argparse
import glob
import json
import os
import re
import sys
from collections.abc import Iterable, Iterator, Mapping

import yaml

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
DB = os.path.join(ROOT, "symbols", "db")                     # the symbol database (one YAML per symbol)
IMPORTED = os.path.join(ROOT, "symbols", "imported_symbols.tsv")   # addr, mode, name (STT_FUNC of bn6f's ELF)
SIGNATURES = os.path.join(ROOT, "symbols", "signatures.tsv")  # name, address, ... (archived tools/sig/write_db.py)

# bn6f names a symbol after the last seven hex digits of its address (sub_801BEE0, unk_2000FC0), so
# a name no table holds still says where its symbol is; the region is not in the name, and a name
# that is known to no table decides nothing, so each candidate is only taken when something is there.
PLACEHOLDER = re.compile(r"_([0-9A-Fa-f]{7})$")
REGIONS = (0x08000000, 0x03000000, 0x02000000, 0x00000000)    # ROM, IWRAM, EWRAM, and plain

_CACHE: dict[str, object] = {}


def _yaml(path: str) -> dict:
    loader = getattr(yaml, "CSafeLoader", yaml.SafeLoader)   # the C loader when it is built (10x faster)
    entry = yaml.load(open(path, errors="replace").read(), Loader=loader)
    return entry if isinstance(entry, dict) else {}


def _address(text: object) -> int | None:
    try:
        return int(str(text), 16) & ~1
    except (TypeError, ValueError):
        return None


def _table() -> tuple[dict[str, int], dict[int, list[str]]]:
    """(every known name -> its address, address -> every name of the symbol there, today's first).

    Three tables, read once. symbols/db is the record of renames and of today's names; the address
    comes from the entry's `address` field, and a `previous_names` entry is an older name of that
    same symbol. The two TSVs are the name/address tables of the port itself: signatures.tsv is what
    the knowledge layer knows today (a name it no longer holds may still be listed as the current one
    at its address), imported_symbols.tsv is bn6f's own. A name is today's when a db entry claims it.
    """
    if "names" in _CACHE:
        return _CACHE["names"]                                     # type: ignore[return-value]
    address_of: dict[str, int] = {}
    names_at: dict[int, list[str]] = {}

    def add(address: int, name: str, first: bool = False) -> None:
        known = names_at.setdefault(address, [])
        if name in known:
            return
        if first:
            known.insert(0, name)
        else:
            known.append(name)

    for path in sorted(glob.glob(os.path.join(DB, "*.yaml"))):
        entry = _yaml(path)
        name, address = entry.get("name"), _address(entry.get("address"))
        if not name or address is None:
            continue
        address_of[str(name)] = address
        add(address, str(name), first=True)                         # a db entry's name is today's
        for old in entry.get("previous_names") or []:
            if isinstance(old, str):
                address_of.setdefault(old, address)                 # an old name of the same symbol
                add(address, old)
    for path, column in ((SIGNATURES, 0), (IMPORTED, 2)):          # name, address / address, name
        if not os.path.exists(path):
            continue
        with open(path, errors="replace") as fh:
            next(fh, "")
            for line in fh:
                fields = line.rstrip("\n").split("\t")
                if len(fields) <= column or not fields[column].strip():
                    continue
                address = _address(fields[1] if column == 0 else fields[0])
                if address is None:
                    continue
                address_of.setdefault(fields[column].strip(), address)
                add(address, fields[column].strip())
    _CACHE["names"] = (address_of, names_at)
    return address_of, names_at


def reset() -> None:
    """Forget the tables (a test that points ROOT somewhere else reads them again)."""
    _CACHE.clear()


def aliases(name: str) -> list[str]:
    """Every name the symbol NAME has: today's first, then the ones it had before.

    Empty when nothing knows the name: it may never have existed, or its symbol has no address to
    look it up by (a `nullsub_58` the lifter numbered, a label of its own).
    """
    address_of, names_at = _table()
    address = address_of.get(name)
    if address is None:
        digits = PLACEHOLDER.search(name)
        if digits:
            value = int(digits.group(1), 16)
            for region in REGIONS:
                if (region | value) in names_at:
                    address = region | value
                    break
    return list(names_at.get(address, ())) if address is not None else []


def current_name(name: str) -> str:
    """The name the symbol NAME has today (NAME itself when nothing knows it)."""
    known = aliases(name)
    return known[0] if known else name


def is_current(name: str) -> bool:
    """Whether NAME is a name its symbol has today (an older name is not)."""
    known = aliases(name)
    return bool(known) and known[0] == name


def renamed(names: Iterable[str]) -> dict[str, str]:
    """Only the names that move: OLD -> today's name."""
    out: dict[str, str] = {}
    for name in names:
        today = current_name(name)
        if today != name:
            out[name] = today
    return out


def unresolved(names: Iterable[str]) -> list[str]:
    """The names nothing knows: no symbol, so nothing to resolve them to (reported, never dropped)."""
    return [n for n in names if not aliases(n)]


class ByName(Mapping):
    """A table keyed by symbol names that answers a lookup under any name of that symbol.

    The knowledge layer is a set of tables keyed by the names the symbols had when the table was
    written (build-abi/graph.json's entries, build/sig/final.json's signatures, build/sig/bounds.json),
    and any of them can be older than a rename. Reading one asks for the symbol by whatever name the
    reader has, so the reader may have yesterday's name (the archived tools/sig/subsystems.json's members) or the
    one the table was written with. Both are answered from the same symbol, so a lookup tries the
    name itself first, then every other name of that symbol, today's name first. Keys are unchanged
    (the table's own view of its rows), so iterating it is as cheap as the dict's.
    """

    def __init__(self, table: Mapping) -> None:
        self._table = table

    def __getitem__(self, name: str) -> object:
        if name in self._table:
            return self._table[name]
        for other in aliases(name):
            if other in self._table:
                return self._table[other]
        raise KeyError(name)

    def __contains__(self, name: object) -> bool:
        return isinstance(name, str) and (name in self._table or any(a in self._table for a in aliases(name)))

    def __iter__(self) -> Iterator[str]:
        return iter(self._table)

    def __len__(self) -> int:
        return len(self._table)

    def key_of(self, name: str) -> str | None:
        """The name this table holds the symbol NAME under (None when it holds none of its names)."""
        if name in self._table:
            return name
        return next((a for a in aliases(name) if a in self._table), None)

    def resolve(self, names: Iterable[str]) -> list[str]:
        """NAMES as the keys this table holds them under (a name it holds under none of its own is
        left as it is; the caller reports those)."""
        return [self.key_of(n) or n for n in names]


GRAPH_NAME_FIELDS = (("sites", ("caller", "target")), ("edges", ("site_unit", "target")))


def resolved_graph(graph: Mapping) -> dict:
    """The ABI export (build-abi/graph.json) with every symbol name it holds renamed to today's.

    The export is a build output, so it can be older than the renames: its entries may be keyed by a
    name a symbol has not had for weeks, and a site's caller or target may name one either way. Every
    reader compares those names with names it holds elsewhere (a subsystem's members, a signature), so
    the whole graph is renamed once, on load: the keys of `entries`, each entry's `unit` (the function
    the entry is a way into), and the `caller`/`target`/`site_unit` of the call sites and edges. The
    file on disk is never written (other tools read it, and the export is regenerated by
    tools/lifter/lift.py --export-abi).
    """
    out = dict(graph)
    entries: dict[str, dict] = {}
    for name, entry in graph["entries"].items():
        today = current_name(name)
        unit = entry.get("unit")
        unit_today = current_name(unit) if isinstance(unit, str) else unit
        entries[today] = entry if today == name and unit_today == unit else {**entry, "unit": unit_today}
    out["entries"] = entries
    for section, fields in GRAPH_NAME_FIELDS:
        rows = []
        for row in graph.get(section, ()):
            renamed = {f: current_name(row[f]) for f in fields if isinstance(row.get(f), str)}
            rows.append({**row, **renamed} if renamed else row)
        out[section] = rows
    return out


def names_in(text: str) -> list[str]:
    """The symbol names a piece of C or a prompt holds, in the order they come: the game's own
    symbols (a `Next NAME(void)` adapter, a `/* ── NAME ── */` part, a `call_NAME(` wrapper, an
    `A_NAME`/`L_NAME` label macro) and every whole word that looks like one, so that --check sees a
    stale name wherever one is written."""
    found = re.findall(r"\bNext\s+(\w+)", text)
    found += re.findall(r"\bcall_(\w+)\s*\(", text)
    found += re.findall(r"\bthumb_func_(?:start|end)\s+(\w+)", text)
    found += re.findall(r"/\* ── (\w+) ── \*/", text)
    found += re.findall(r"\b[A-Za-z_]\w*_[0-9A-Fa-f]{7}\b", text)   # sub_801BEE0, unk_2000FC0, battle_x_8030628
    return list(dict.fromkeys(found))


def main() -> None:
    ap = argparse.ArgumentParser(description=(__doc__ or "").split("\n")[0])
    ap.add_argument("names", nargs="*", help="names to resolve")
    ap.add_argument("--check", nargs="*", metavar="FILE",
                    help="every name these knowledge-layer files hold resolves to a symbol (exit 1 otherwise)")
    ap.add_argument("--stale", nargs="*", metavar="FILE",
                    help="list the names these files hold that are not the symbol's name today")
    a = ap.parse_args()
    if a.check or a.stale:
        unknown = 0
        for path in list(a.check or ()) + list(a.stale or ()):
            found = names_in(open(path, errors="replace").read())
            gone = sorted(renamed(found).items())
            lost = unresolved(found)
            unknown += len(lost)
            if gone or lost:
                print(f"{path}: {len(found)} names, {len(gone)} stale, {len(lost)} unknown")
                for old, today in gone[:20]:
                    print(f"  {old} -> {today}")
                for name in lost[:20]:
                    print(f"  {name}: no symbol has that name")
        print("check failed" if unknown else "ok")
        sys.exit(1 if unknown else 0)
    for name in a.names:
        today = current_name(name)
        print(f"{name}\t{today}{'' if today != name else '\t(today)'}\t{'/'.join(aliases(name)[:4])}")


if __name__ == "__main__":
    main()