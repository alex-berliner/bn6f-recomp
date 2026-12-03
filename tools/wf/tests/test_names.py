"""tools/names.py: how a symbol's name is resolved to today's, which is what keeps the knowledge
layer (tools/sig/subsys_prompt.py, tools/sig/sysfarm.py, tools/sig/ask.py) working across the
renames of 2026-10-18, when about 7000 functions and 110 data labels were renamed and the tables
keyed by name (tools/sig/subsystems.json's members, build-abi/graph.json's entries,
build/sig/final.json, build/sig/bounds.json) kept the old ones.

The tables here are the real ones' shape, written to a temporary directory: symbols/db entries with
`previous_names` and an `address`, the imported symbols (bn6f's own names at an address) and the
knowledge layer's name/address table (symbols/signatures.tsv). No model, no build, no repo."""
from __future__ import annotations

import sys
import textwrap
from pathlib import Path

import pytest

# tools/names.py lives in tools/. The test runner is tools/wf/; add this checkout's tools/ (not the
# main checkout's, which repo.py also puts on the path) so `import names` resolves the tool under test.
_TOOLS = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(_TOOLS))

import names as symnames  # noqa: E402  # pyright: ignore[reportMissingTypeStubs]

DB_ENTRIES = {
    # a function renamed on 2026-10-18: the entry is NEW.yaml and keeps the old name in previous_names
    "battle_dispatchFlaggedUpdates_801BEE0": textwrap.dedent("""
        name: battle_dispatchFlaggedUpdates_801BEE0
        address: '0x0801BEE0'
        kind: function
        previous_names:
        - sub_801BEE0
        status: probable
        summary: Iterates a dispatch mask.
    """),
    # a data label named back to its placeholder: the name in use today is the one that must stay
    "unk_2000FC0": textwrap.dedent("""
        name: unk_2000FC0
        address: '0x02000FC0'
        kind: data
        previous_names:
        - BBSMessageCounts
        status: probable
        summary: A table.
    """),
    # an IWRAM function the port names, whose address only a placeholder used to say
    "t1_dispatchJumpTable": textwrap.dedent("""
        name: t1_dispatchJumpTable
        address: '0x03005CDA'
        kind: function
        previous_names:
        - sub_3005CDA
        status: probable
        summary: Dispatches on a state byte.
    """),
}
IMPORTED = [
    "# addr\tmode\tname",
    "0x03005CDA\tthumb\tsub_3005CDA",       # bn6f before the rename: the address's old name
    "0x0804692C\tthumb\tbattleObject_updateHitboxPanelOverlap_804692C",
    "0x03007FF0\tthumb\tinit_clearSprites",  # IWRAM: the region's low bit is in the name, not the base
]
# the knowledge layer's own table, as tools/sig/write_db.py writes it (a header, then name\taddress)
SIGNATURES = "\n".join([
    "name\taddress\tconfidence\tdecided_by\tc\tregisters\tevidence",
    "unk_2000FC0\t0x02000FC0\tnone\tmechanical\tnone",
    "battle_dispatchFlaggedUpdates_801BEE0\t0x0801BEE0\tconfident\tmechanical\tvoid f(void)",
    "sub_3005CDA\t0x03005CDA\tconfident\tmechanical\tvoid sub_3005CDA(void)",   # written before the rename
    "battleObject_updateHitboxPanelOverlap_804692C\t0x0804692C\tconfident\tmechanical\tvoid f(void)",
]) + "\n"


@pytest.fixture(autouse=True)
def tables(monkeypatch: pytest.MonkeyPatch, tmp_path: Path) -> Path:
    """The symbol tables of a temporary repository, and no cache of another one's."""
    db = tmp_path / "symbols" / "db"
    db.mkdir(parents=True)
    for name, text in DB_ENTRIES.items():
        (db / f"{name}.yaml").write_text(text)
    imported = tmp_path / "symbols" / "imported_symbols.tsv"
    imported.write_text("\n".join(IMPORTED) + "\n")
    (tmp_path / "symbols" / "signatures.tsv").write_text(SIGNATURES)
    monkeypatch.setattr(symnames, "DB", str(db))
    monkeypatch.setattr(symnames, "IMPORTED", str(imported))
    monkeypatch.setattr(symnames, "SIGNATURES", str(tmp_path / "symbols" / "signatures.tsv"))
    symnames.reset()
    yield tmp_path
    symnames.reset()


# ── today's name ──────────────────────────────────────────────────────

class TestCurrentName:
    def test_a_previous_name_moves_to_the_entry_that_lists_it(self) -> None:
        assert symnames.current_name("sub_801BEE0") == "battle_dispatchFlaggedUpdates_801BEE0"

    def test_a_name_in_use_today_is_left_alone(self) -> None:
        assert symnames.current_name("battle_dispatchFlaggedUpdates_801BEE0") == "battle_dispatchFlaggedUpdates_801BEE0"
        assert symnames.is_current("battle_dispatchFlaggedUpdates_801BEE0")
        assert not symnames.is_current("sub_801BEE0")

    def test_a_name_renamed_back_is_the_one_that_stays(self) -> None:
        # unk_2000FC0 is today's name and BBSMessageCounts is what the symbol had before: asking for
        # the old one gives today's, asking for today's gives today's (it is not moved on again).
        assert symnames.current_name("BBSMessageCounts") == "unk_2000FC0"
        assert symnames.current_name("unk_2000FC0") == "unk_2000FC0"

    def test_the_address_decides_where_no_entry_records_the_rename(self) -> None:
        # no db entry, nothing in signatures.tsv: bn6f's symbol at the address the name carries
        assert symnames.current_name("sub_804692C") == "battleObject_updateHitboxPanelOverlap_804692C"

    def test_the_region_is_read_off_the_name(self) -> None:
        # sub_3007FF0 is IWRAM (0x03007FF0), not ROM (0x083007FF0, where nothing is)
        assert symnames.current_name("sub_3007FF0") == "init_clearSprites"
        assert symnames.aliases("sub_3007FF0") == ["init_clearSprites"]

    def test_a_name_nothing_knows_is_reported_not_guessed(self) -> None:
        assert symnames.current_name("nullsub_58_of_the_moon") == "nullsub_58_of_the_moon"
        assert symnames.unresolved(["sub_801BEE0", "nullsub_58_of_the_moon"]) == ["nullsub_58_of_the_moon"]

    def test_renamed_lists_only_what_moves(self) -> None:
        # a name nothing knows is not a rename and not listed as one
        assert symnames.renamed(["sub_801BEE0", "battle_dispatchFlaggedUpdates_801BEE0", "who_knows"]) == \
            {"sub_801BEE0": "battle_dispatchFlaggedUpdates_801BEE0"}


# ── a table keyed by name ─────────────────────────────────────────────

class TestByName:
    TABLE = {"sub_3005CDA": {"addr": "0x03005CDA"}, "sub_801BEE0": {"addr": "0x0801BEE0"}}

    def test_a_lookup_finds_the_row_under_any_name_of_the_symbol(self) -> None:
        table = symnames.ByName(self.TABLE)
        assert table["sub_3005CDA"] == {"addr": "0x03005CDA"}                 # the name it is keyed by
        assert table["t1_dispatchJumpTable"] == {"addr": "0x03005CDA"}         # today's name
        assert table["sub_801BEE0"] == {"addr": "0x0801BEE0"}
        assert table["battle_dispatchFlaggedUpdates_801BEE0"] == {"addr": "0x0801BEE0"}

    def test_a_row_the_table_lacks_is_a_keyerror_as_before(self) -> None:
        with pytest.raises(KeyError):
            symnames.ByName(self.TABLE)["not_a_symbol"]

    def test_the_table_is_unchanged_and_iterable(self) -> None:
        table = symnames.ByName(self.TABLE)
        assert list(table) == list(self.TABLE)
        assert len(table) == len(self.TABLE)
        assert "t1_dispatchJumpTable" in table
        assert "who_knows" not in table

    def test_key_of_and_resolve_report_what_the_table_holds(self) -> None:
        table = symnames.ByName(self.TABLE)
        assert table.key_of("t1_dispatchJumpTable") == "sub_3005CDA"
        assert table.key_of("who_knows") is None
        assert table.resolve(["t1_dispatchJumpTable", "who_knows"]) == ["sub_3005CDA", "who_knows"]


# ── the ABI export ────────────────────────────────────────────────────

class TestResolvedGraph:
    GRAPH = {
        "entries": {
            "sub_3005CDA": {"addr": "0x03005CDA", "unit": "sub_3005CDA", "src": "asm38.s:144"},
            "battle_dispatchFlaggedUpdates_801BEE0": {"addr": "0x0801BEE0", "unit": "sub_801BEE0", "src": "asm00_2.s:1"},
        },
        "sites": [{"addr": "0x03005D00", "caller": "sub_3005CDA", "kind": "call", "target": "sub_801BEE0"}],
        "edges": [{"site": "0x0801BF00", "site_unit": "sub_801BEE0", "target": "sub_3005CDA"}],
    }

    def test_every_name_it_holds_is_todays(self) -> None:
        g = symnames.resolved_graph(self.GRAPH)
        assert sorted(g["entries"]) == ["battle_dispatchFlaggedUpdates_801BEE0", "t1_dispatchJumpTable"]
        assert g["entries"]["t1_dispatchJumpTable"]["unit"] == "t1_dispatchJumpTable"
        assert g["entries"]["battle_dispatchFlaggedUpdates_801BEE0"]["unit"] == "battle_dispatchFlaggedUpdates_801BEE0"
        assert g["entries"]["t1_dispatchJumpTable"]["src"] == "asm38.s:144"    # the rest of the entry is kept
        assert g["sites"][0]["caller"] == "t1_dispatchJumpTable"
        assert g["sites"][0]["target"] == "battle_dispatchFlaggedUpdates_801BEE0"
        assert g["edges"][0]["site_unit"] == "battle_dispatchFlaggedUpdates_801BEE0"
        assert g["edges"][0]["target"] == "t1_dispatchJumpTable"

    def test_the_graph_it_reads_is_not_changed(self) -> None:
        symnames.resolved_graph(self.GRAPH)
        assert sorted(self.GRAPH["entries"]) == ["battle_dispatchFlaggedUpdates_801BEE0", "sub_3005CDA"]
        assert self.GRAPH["entries"]["battle_dispatchFlaggedUpdates_801BEE0"]["unit"] == "sub_801BEE0"


# ── reading a file ────────────────────────────────────────────────────

class TestNamesIn:
    def test_it_finds_the_names_the_port_and_the_prompt_write(self) -> None:
        found = symnames.names_in(
            "Next sub_801BEE0(void) { GUEST_CALL(battle_dispatchFlaggedUpdates_801BEE0); }\n"
            "/* ── sub_801BEE0 ── */\n"
            "static inline u32 call_GetBattleMode(u32 a) { A_OFF_802F350; }\n"
            "#define unk_2000FC0 0x02000FC0\n")
        assert found == ["sub_801BEE0", "GetBattleMode", "battle_dispatchFlaggedUpdates_801BEE0",
                         "A_OFF_802F350", "unk_2000FC0"]