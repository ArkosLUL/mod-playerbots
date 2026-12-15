from __future__ import annotations

import pathlib
import re
import struct

CORE_ROOT = pathlib.Path(__file__).resolve().parents[5]
DBC_FORMATS = CORE_ROOT / "src" / "server" / "shared" / "DataStores" / "DBCfmt.h"

FORMAT_NAMES = {
    "Spell": "SpellEntryfmt",
    "SpellRadius": "SpellRadiusfmt",
    "SpellRange": "SpellRangefmt",
    "SpellCastTimes": "SpellCastTimefmt",
    "SpellDuration": "SpellDurationfmt",
    "SpellDifficulty": "SpellDifficultyfmt",
}

SPELL_LAYOUT = (
    ("ID", 1), ("Category", 1), ("DispelType", 1), ("Mechanic", 1), ("Attributes", 1),
    ("AttributesEx", 1), ("AttributesEx2", 1), ("AttributesEx3", 1), ("AttributesEx4", 1),
    ("AttributesEx5", 1), ("AttributesEx6", 1), ("AttributesEx7", 1), ("ShapeshiftMask", 1),
    ("unk_320_2", 1), ("ShapeshiftExclude", 1), ("unk_320_3", 1), ("Targets", 1),
    ("TargetCreatureType", 1), ("RequiresSpellFocus", 1), ("FacingCasterFlags", 1),
    ("CasterAuraState", 1), ("TargetAuraState", 1), ("ExcludeCasterAuraState", 1),
    ("ExcludeTargetAuraState", 1), ("CasterAuraSpell", 1), ("TargetAuraSpell", 1),
    ("ExcludeCasterAuraSpell", 1), ("ExcludeTargetAuraSpell", 1), ("CastingTimeIndex", 1),
    ("RecoveryTime", 1), ("CategoryRecoveryTime", 1), ("InterruptFlags", 1),
    ("AuraInterruptFlags", 1), ("ChannelInterruptFlags", 1), ("ProcTypeMask", 1),
    ("ProcChance", 1), ("ProcCharges", 1), ("MaxLevel", 1), ("BaseLevel", 1), ("SpellLevel", 1),
    ("DurationIndex", 1), ("PowerType", 1), ("ManaCost", 1), ("ManaCostPerLevel", 1),
    ("ManaPerSecond", 1), ("ManaPerSecondPerLevel", 1), ("RangeIndex", 1), ("Speed", 1),
    ("ModalNextSpell", 1), ("CumulativeAura", 1), ("Totem", 2), ("Reagent", 8),
    ("ReagentCount", 8), ("EquippedItemClass", 1), ("EquippedItemSubclass", 1),
    ("EquippedItemInvTypes", 1), ("Effect", 3), ("EffectDieSides", 3),
    ("EffectRealPointsPerLevel", 3), ("EffectBasePoints", 3), ("EffectMechanic", 3),
    ("ImplicitTargetA", 3), ("ImplicitTargetB", 3), ("EffectRadiusIndex", 3), ("EffectAura", 3),
    ("EffectAuraPeriod", 3), ("EffectMultipleValue", 3), ("EffectChainTargets", 3),
    ("EffectItemType", 3), ("EffectMiscValue", 3), ("EffectMiscValueB", 3),
    ("EffectTriggerSpell", 3), ("EffectPointsPerCombo", 3), ("EffectSpellClassMaskA", 3),
    ("EffectSpellClassMaskB", 3), ("EffectSpellClassMaskC", 3), ("SpellVisualID", 2),
    ("SpellIconID", 1), ("ActiveIconID", 1), ("SpellPriority", 1), ("Name_Lang", 17),
    ("NameSubtext_Lang", 17), ("Description_Lang", 17), ("AuraDescription_Lang", 17),
    ("ManaCostPct", 1), ("StartRecoveryCategory", 1), ("StartRecoveryTime", 1),
    ("MaxTargetLevel", 1), ("SpellClassSet", 1), ("SpellClassMask", 3), ("MaxTargets", 1),
    ("DefenseType", 1), ("PreventionType", 1), ("StanceBarOrder", 1), ("EffectChainAmplitude", 3),
    ("MinFactionID", 1), ("MinReputation", 1), ("RequiredAuraVision", 1),
    ("RequiredTotemCategoryID", 2), ("RequiredAreasID", 1), ("SchoolMask", 1), ("RuneCostID", 1),
    ("SpellMissileID", 1), ("PowerDisplayID", 1), ("EffectBonusMultiplier", 3),
    ("SpellDescriptionVariableID", 1), ("SpellDifficultyID", 1),
)


def _columns(layout) -> dict[str, int]:
    out: dict[str, int] = {}
    index = 0
    for name, count in layout:
        if count == 1:
            out[name] = index
        else:
            for n in range(1, count + 1):
                out[f"{name}_{n}"] = index + n - 1
        index += count
    return out


SPELL_COLUMNS = _columns(SPELL_LAYOUT)
SPELL_NAME = "Name_Lang_1"


def dbc_format(name: str, header: pathlib.Path = DBC_FORMATS) -> str:
    symbol = FORMAT_NAMES.get(name, name)
    found = re.search(rf'\b{re.escape(symbol)}\[\]\s*=\s*"([^"]+)"', header.read_text(encoding="utf-8"))
    if not found:
        raise KeyError(f"{symbol} not in {header}")
    return found.group(1)


class DbcTable:
    def __init__(self, rows: dict[int, list], fmt: str):
        self.rows = rows
        self.fmt = fmt

    def get(self, key: int) -> list | None:
        return self.rows.get(key)

    def overlay(self, records) -> int:
        count = 0
        for record in records:
            if len(record) != len(self.fmt):
                raise ValueError(f"override row has {len(record)} columns, the format {len(self.fmt)}")
            row = [_convert(kind, value) for kind, value in zip(self.fmt, record)]
            self.rows[row[0]] = row
            count += 1
        return count


def _convert(kind: str, value):
    if kind == "s":
        return "" if value in (None, "NULL") else str(value)
    if kind in "xX":
        return value
    if value in (None, "", "NULL"):
        return 0.0 if kind == "f" else 0
    return float(value) if kind == "f" else int(float(value))


def read_dbc(path: pathlib.Path, fmt: str) -> DbcTable:
    data = path.read_bytes()
    magic, count, fields, size, _ = struct.unpack_from("<4s4i", data)
    if magic != b"WDBC":
        raise ValueError(f"{path} is not a DBC file")
    if fields != len(fmt) or size != 4 * fields:
        raise ValueError(f"{path.name}: {fields} fields of {size // max(fields, 1)} bytes, format has {len(fmt)}")
    record = struct.Struct("<" + "".join("f" if kind == "f" else "I" if kind == "s" else "i" for kind in fmt))
    start = 20
    end = start + count * size
    strings = data[end:]
    text_fields = [i for i, kind in enumerate(fmt) if kind == "s"]

    rows: dict[int, list] = {}
    for values in record.iter_unpack(data[start:end]):
        row = list(values)
        for i in text_fields:
            offset = row[i]
            stop = strings.find(b"\0", offset)
            row[i] = strings[offset:stop if stop >= 0 else len(strings)].decode("utf-8", "replace")
        rows[row[0]] = row
    return DbcTable(rows, fmt)


def load(name: str, directory: pathlib.Path) -> DbcTable:
    return read_dbc(directory / f"{name}.dbc", dbc_format(name))
