"""The 3.3.5 spell facts pblint checks code against.

Read from mod-spell-tweaks' reference CSVs plus the core's base SQL, and cached in the temp directory,
since the spell CSV is 22 MB. PB_SPELL_REFERENCE names another CSV directory.
"""
from __future__ import annotations

import csv
import os
import pathlib
import pickle
import re
import tempfile
from typing import NamedTuple

PASSIVE = 0x40
CHANNELED = 0x44
APPLY_AURA_EFFECTS = frozenset({6, 27, 35, 65, 119, 128, 129, 143})
CACHE_VERSION = 1


class Spell(NamedTuple):
    name: str
    passive: bool
    channeled: bool
    instant: bool
    missile: bool
    aura: bool


class SpellData(NamedTuple):
    spells: dict[int, Spell]
    server_only: frozenset[int]
    class_spells: frozenset[int]
    untrained: frozenset[int]

    def names(self) -> set[str]:
        return {spell.name.lower() for spell in self.spells.values()}

    def class_names(self) -> set[str]:
        return {self.spells[spell].name.lower() for spell in self.class_spells if spell in self.spells}


def _number(value: str) -> int:
    try:
        return int(float(value))
    except ValueError:
        return 0


def _columns(path: pathlib.Path, names: list[str]) -> list[list[str]]:
    with path.open(newline="", encoding="utf-8") as handle:
        reader = csv.reader(handle)
        head = next(reader)
        at = [head.index(name) for name in names]
        return [[row[i] for i in at] for row in reader if row]


def _sql_ids(path: pathlib.Path, column: int) -> set[int]:
    pattern = re.compile(r"^\(" + r"[^,]*," * column + r"(\d+),", re.M)
    return {int(found) for found in pattern.findall(path.read_text(encoding="utf-8", errors="replace"))}


def _build(reference: pathlib.Path, world: pathlib.Path) -> SpellData:
    casts = {_number(i): _number(base) for i, base in _columns(reference / "spellcasttimes.reference.csv", ["ID", "Base"])}
    spells = {}
    for row in _columns(reference / "spell.reference.csv",
                        ["ID", "Name_Lang_enUS", "Attributes", "AttributesEx", "CastingTimeIndex", "Speed", "Effect_1",
                         "Effect_2", "Effect_3"]):
        spells[_number(row[0])] = Spell(row[1], bool(_number(row[2]) & PASSIVE), bool(_number(row[3]) & CHANNELED),
                                        casts.get(_number(row[4]), 1) == 0, float(row[5] or 0) > 0,
                                        any(_number(effect) in APPLY_AURA_EFFECTS for effect in row[6:9]))
    trained = _sql_ids(world / "trainer_spell.sql", 1)
    lines = [(_number(spell), _number(acquire)) for spell, acquire in
             _columns(reference / "skilllineability.reference.csv", ["Spell", "AcquireMethod"])]
    learned = {spell for spell, acquire in lines if acquire}
    listed = {spell for spell, _ in lines}
    return SpellData(spells, frozenset(_sql_ids(world / "spell_dbc.sql", 0)), frozenset(listed),
                     frozenset(listed - learned - trained))


def load(core: pathlib.Path) -> SpellData:
    """Raises OSError when a source file is missing."""
    reference = pathlib.Path(os.environ.get("PB_SPELL_REFERENCE") or core / "modules" / "mod-spell-tweaks" / "data" /
                             "dbc-reference")
    world = core / "data" / "sql" / "base" / "db_world"
    sources = [reference / name for name in ("spell.reference.csv", "spellcasttimes.reference.csv",
                                             "skilllineability.reference.csv")]
    sources += [world / "trainer_spell.sql", world / "spell_dbc.sql"]
    stamp = (CACHE_VERSION, *((path.as_posix(), path.stat().st_size, path.stat().st_mtime_ns) for path in sources))
    cache = pathlib.Path(tempfile.gettempdir()) / "pblint" / "spelldata.pickle"
    try:
        found, parts = pickle.loads(cache.read_bytes())
        if found == stamp:
            return SpellData({key: Spell(*row) for key, row in parts[0].items()}, *parts[1:])
    except (OSError, ValueError, TypeError, EOFError, pickle.PickleError):
        pass
    data = _build(reference, world)
    try:
        cache.parent.mkdir(parents=True, exist_ok=True)
        partial = cache.with_name(f"{cache.name}.{os.getpid()}")
        partial.write_bytes(pickle.dumps((stamp, ({key: tuple(row) for key, row in data.spells.items()}, *data[1:]))))
        partial.replace(cache)
    except OSError:
        pass
    return data
