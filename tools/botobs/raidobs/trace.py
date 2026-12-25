"""Loading a RaidObs trace: the NDJSON reader, and the guid and spell lookups every view needs.

A trace is one record per line, `t` in milliseconds relative to the pull and negative during the
pre-roll. Schema and field meanings live in docs/systems/observability.md.
"""
from __future__ import annotations

import json
import pathlib
import re
import sys

SUPPORTED_SCHEMA = 20

# Columns of a `cov` row after the node id, in order. Rows are written with trailing zeros trimmed, so
# a short row is padded back out here and a column appended in a later schema reads as zero on an
# older trace.
COVERAGE_COLUMNS = ("checks", "fires", "pushes", "won", "shared", "throttled", "minimal", "dead")

# Old traces stay readable: every addition through v6 is a new field or a new record, so an older file
# only loses the detail those carry. v7 gave an existing column a -1 sentinel, but what it replaces was
# nonsense in older files too, so one render serves both. v8 appends to the end of a snapshot row and
# adds an optional cast field, so a pre-v8 row is just a short one. v10 adds pet rows to the snapshot
# and an owner field on unit, so a pre-v10 file simply has no pets in it. v11 adds hdr.bin and
# hdr.cfg, so a pre-v11 file only cannot say which build or settings produced it. v12 adds the covdef
# and cov records, so --coverage is the one view a pre-v12 trace cannot answer. v13 adds `dmg` rows for
# a ridden vehicle and appends power type and power % to a snapshot row, so an older file has no hull
# damage and reads as short rows for power. v14 adds the `cheat` record and hdr.cfg.iccbuffs, so an
# older file cannot say which cheat fired.
READABLE_SCHEMAS = (4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20)

COMPACT_SCHEMA = 15
CAST_DEFAULTS = {"tgt": 0, "ct": 0}
AURA_DEFAULTS = {"r": 0, "st": 1, "p": 1}


def expand_snap(rec: dict, last_rows: dict, last_hz: list) -> list:
    rows = rec.get("u", [])
    for index, row in enumerate(rows):
        if len(row) == 1:
            full = last_rows.get(row[0])
            if full is not None:
                rows[index] = list(full)
        else:
            last_rows[row[0]] = row
    if "hz" in rec:
        return rec["hz"]
    rec["hz"] = [list(row) for row in last_hz]
    return last_hz


def clock(ms: int) -> str:
    sign = "-" if ms < 0 else ""
    ms = abs(int(ms))
    return f"{sign}{ms // 60000:d}:{(ms % 60000) / 1000:06.3f}"


RE_EVENT = re.compile(r'\{"\w+": ?-?\d+, ?"e": ?"(\w+)"')
DEFINITIONS = frozenset({"hdr", "unit", "spell", "covdef", "mhp", "truncated", "end", "pull"})


class Trace:
    def __init__(self, path: pathlib.Path, events: frozenset[str] | None = None):
        """`events` keeps only those records, plus everything that names units, spells and nodes."""
        self.path = path
        self.wanted = events | DEFINITIONS if events is not None else None
        self.header: dict = {}
        self.records: list[dict] = []
        self.names: dict[int, str] = {}
        # creature_template entry per guid. Names repeat across unrelated creatures and change with
        # locale, so anything keying off "which creature is this" wants the entry instead.
        self.entries: dict[int, int] = {}
        self.spells: dict[int, str] = {}
        self.roles: dict[int, str] = {}
        self.classes: dict[int, int] = {}
        self.specs: dict[int, int] = {}
        # Owner guid per pet/guardian/totem, v10 and up. Pet names are picked at summon time and repeat
        # across owners, so this is the only reliable way to say whose Wolf a row belongs to.
        self.owners: dict[int, int] = {}
        # Max health per guid, for anything that has to turn a percentage back into hit points - the
        # snapshot and every combat row carry hp as a percentage only.
        self.maxhp: dict[int, int] = {}
        self.pools: dict[int, list[tuple[int, int]]] = {}
        self.humans: set[int] = set()
        self.bosses: set[int] = set()
        # Node id -> {node, strategy, engine, alias}, from the covdef dictionary. Empty before v12.
        self.covnodes: dict[int, dict] = {}
        self.truncated = False
        self._load()

    def _load(self) -> None:
        bad = 0
        compact = False
        last_rows: dict = {}
        last_hz: list = []
        with self.path.open("r", encoding="utf-8", errors="replace") as fh:
            for line in fh:
                line = line.strip()
                if not line:
                    continue
                if self.wanted is not None:
                    event = RE_EVENT.match(line)
                    if event and event.group(1) not in self.wanted:
                        continue
                try:
                    rec = json.loads(line)
                except json.JSONDecodeError:
                    # A trace truncated by a crash or the size cap ends mid-line; everything before it
                    # is still good, so keep it rather than failing the whole read.
                    bad += 1
                    continue

                event = rec.get("e")
                if compact:
                    if event == "snap":
                        last_hz = expand_snap(rec, last_rows, last_hz)
                    elif event == "cast":
                        for key, value in CAST_DEFAULTS.items():
                            rec.setdefault(key, value)
                    elif event == "aura":
                        for key, value in AURA_DEFAULTS.items():
                            rec.setdefault(key, value)

                if event == "hdr":
                    self.header = rec
                    compact = (rec.get("v") or 0) >= COMPACT_SCHEMA
                    for member in rec.get("roster", []):
                        self.names[member["g"]] = member["n"]
                        self.roles[member["g"]] = member.get("r", "?")
                        self.player_kind(member)
                        if member.get("h"):
                            self.humans.add(member["g"])
                    continue

                if rec.get("e") == "unit":
                    self.names[rec["g"]] = rec.get("n", "?")
                    if rec.get("en"):
                        self.entries[rec["g"]] = rec["en"]
                    # Players carry a role; a creature does not. Somebody who zoned in after the
                    # header was written only ever appears here.
                    if "r" in rec:
                        self.roles[rec["g"]] = rec["r"]
                        self.player_kind(rec)
                    if rec.get("h"):
                        self.humans.add(rec["g"])
                    if rec.get("own"):
                        self.owners[rec["g"]] = rec["own"]
                    if rec.get("mhp"):
                        self.maxhp[rec["g"]] = rec["mhp"]
                    if rec.get("b"):
                        self.bosses.add(rec["g"])
                    continue

                if rec.get("e") == "spell":
                    self.spells[rec["sp"]] = rec.get("n", "?")
                    continue

                if rec.get("e") == "covdef":
                    # Hoisted like unit and spell: the dictionary is written in chunks and a `cov`
                    # block may refer back to a chunk several records earlier.
                    for row in rec.get("d", []):
                        self.covnodes[row[0]] = {
                            "node": row[1],
                            "strategy": row[2] if len(row) > 2 else "",
                            "engine": row[3] if len(row) > 3 else "?",
                            "alias": row[4] if len(row) > 4 else "",
                        }
                    continue

                if rec.get("e") == "truncated":
                    self.truncated = True
                    continue

                self.records.append(rec)

        # Verdicts are written when the engine pass that produced them ends, so their line order can
        # trail their own timestamps by a tick. Sorting once here keeps every view chronological.
        self.records.sort(key=lambda r: r.get("t", 0))
        for rec in self.records:
            if rec.get("e") == "mhp":
                self.pools.setdefault(rec["g"], []).append((rec.get("t", 0), rec["mhp"]))

        if bad:
            print(f"note: skipped {bad} unparsable line(s) (trace likely cut short)", file=sys.stderr)

        version = self.header.get("v")
        if version is not None and version not in READABLE_SCHEMAS:
            print(
                f"warning: trace schema v{version}, this tool understands v{SUPPORTED_SCHEMA}",
                file=sys.stderr,
            )

    def player_kind(self, rec: dict) -> None:
        if "c" in rec:
            self.classes[rec["g"]] = rec["c"]
        if "s" in rec:
            self.specs[rec["g"]] = rec["s"]

    def name(self, guid) -> str:
        if not guid:
            return "-"
        if guid in self.names:
            owner = self.owners.get(guid)
            # Owner in parentheses, because "Wolf did 40k" is useless and "Wolf (Trueshot)" is not.
            if owner and owner in self.names:
                return f"{self.names[guid]} ({self.names[owner]})"
            return self.names[guid]
        # A guid is a type tag in the high half plus the counter. Printing the bare counter would make
        # a creature and a player that share one look like the same unit.
        return f"#{guid >> 32}:{guid & 0xFFFFFFFF}"

    def role(self, guid) -> str:
        """Tank, heal, melee or ranged, and `?` for anything the roster never placed. An accessor
        because the default is the half that matters and four call sites each re-spelled it."""
        return self.roles.get(guid, "?")

    def spell(self, spell_id) -> str:
        """A spell as a reader recognises it. v4 traces carry no names, so those stay bare numbers."""
        if not spell_id:
            return "melee"
        name = self.spells.get(spell_id)
        return f"{name} {spell_id}" if name else f"spell {spell_id}"

    def of(self, *events: str) -> list[dict]:
        return [r for r in self.records if r.get("e") in events]

    def maxhp_at(self, guid, when) -> int | None:
        pool = self.maxhp.get(guid)
        for stamp, value in self.pools.get(guid, ()):
            if stamp > when:
                break
            pool = value
        return pool

    def guid_by_name(self, needle: str) -> int | None:
        needle = needle.lower()
        for guid, name in self.names.items():
            if name.lower() == needle:
                return guid
        for guid, name in self.names.items():
            if needle in name.lower():
                return guid
        return None


def roster_guids(trace: Trace) -> set:
    return {member["g"] for member in trace.header.get("roster", [])}


def is_player(guid) -> bool:
    return bool(guid) and guid >> 32 == 0


def untargeted_proc(trace: Trace, rec: dict) -> bool:
    if not rec.get("tr") or rec.get("tgt"):
        return False
    caster = rec.get("s", 0)
    return is_player(caster) or is_player(trace.owners.get(caster, 0))


# An aura that kills its owner when it comes off - Yogg's Insane - is stripped by Unit::Kill and calls
# it again, so older recorders wrote that death twice, 0-2 ms apart. The quickest real second death on
# disk, a Reincarnation, took 2 s.
DUPLICATE_DEATH_MS = 50


def death_records(trace: Trace) -> list[dict]:
    """Death records, with a death written twice folded into one.

    The nested kill is written first and carries the blow and the cause, but names the victim as its
    own killer; the outer one names the real killer. Keep the first, with the second's killer.
    """
    kept: list[dict] = []
    last: dict[int, int] = {}
    for rec in trace.of("death"):
        guid = rec.get("g")
        index = last.get(guid)
        if index is not None and rec["t"] - kept[index]["t"] <= DUPLICATE_DEATH_MS:
            if kept[index].get("killer") == guid and rec.get("killer") not in (None, 0, guid):
                kept[index] = {**kept[index], "killer": rec["killer"]}
            continue
        last[guid] = len(kept)
        kept.append(rec)
    return kept


def combat_deaths(trace: Trace) -> list[dict]:
    """Deaths worth reading. The master's `wipe` command kills through Unit::Kill, which never reaches
    DealDamage, so those records carry no blow and name the bot as its own killer - 16 of one Freya
    attempt's 29. Numbering over these keeps --death N pointing at deaths that have a cause."""
    return [d for d in death_records(trace) if d.get("cause") != "reset"]


def own_blow(death: dict) -> bool:
    """The victim landed its own killing blow: a fall, lava, .die or a spell it cast on itself."""
    blow = death.get("blow") or []
    return bool(blow) and blow[0] == death.get("g")


def own_blow_spell(death: dict) -> int:
    """The spell behind an own killing blow, 0 when there's none to name.

    A self-cast tick like Hodir's Biting Cold or Kologarn's Stone Grip ends the rewind with the
    victim's own row for the blow's amount. A fall, lava or .die never reaches the combat log, so it
    leaves no such row."""
    if not own_blow(death):
        return 0
    blow = death["blow"]
    amount = blow[1] if len(blow) > 1 else None
    rewind = sorted((row for row in death.get("rewind") or [] if len(row) >= 4), key=lambda row: row[0])
    landed = [row[2] for row in rewind if row[0] == rewind[-1][0] and row[1] == death["g"] and row[3] == amount]
    return landed[-1] if landed else 0


def first_deaths(trace: Trace) -> dict[int, int]:
    """guid -> `t` of its first death record."""
    dead_at: dict[int, int] = {}
    for rec in trace.of("death"):
        dead_at.setdefault(rec["g"], rec["t"])
    return dead_at


def notes(trace: Trace, key: str) -> list[dict]:
    return [rec for rec in trace.of("note") if rec.get("k") == key]


def cheat_uses(trace: Trace) -> dict[str, dict]:
    """Per cheat key: `n` total uses, `first` use's `t`, `bots` as guid -> uses, and `targets`, the
    units its rows name.

    A row's `n` counts the uses since that bot's previous row for the key, so the total is the sum and
    the first row stamps the first use. Its `tgt` is only the unit of the use that wrote the row, so
    targets say who was acted on, never how often. A row without `tgt` acted on the bot itself: 0 here.
    """
    uses: dict[str, dict] = {}
    for rec in trace.of("cheat"):
        entry = uses.setdefault(rec.get("k", "?"), {"n": 0, "first": rec["t"], "bots": {}, "targets": set()})
        count = int(rec.get("n", 0))
        entry["n"] += count
        entry["first"] = min(entry["first"], rec["t"])
        bot = rec.get("g", 0)
        entry["bots"][bot] = entry["bots"].get(bot, 0) + count
        entry["targets"].add(rec.get("tgt", 0))
    return uses
