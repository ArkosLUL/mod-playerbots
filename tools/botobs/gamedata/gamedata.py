from __future__ import annotations

import dataclasses
import math
import pathlib
import re
import tempfile

from . import coresource, dbc, worlddb
from .dbc import SPELL_COLUMNS as C

DIFFICULTIES = ("10N", "25N", "10H", "25H")
WALK_SPEED, RUN_SPEED = 2.5, 7.0
SUMMON_EFFECTS = {28: "creature", 76: "gameobject", 50: "gameobject"}
DEFAULT_CONE = 60
CONE_BACK_VISUAL = 3879
CONE_BACK_ATTR = 0x2
CONE_LINE_ATTR = 0x4
TARGET_CONES = re.compile(r"CONE_ENEMY_(24|54|104)$")
CONDITION_SOURCES = {13: "implicit target", 17: "cast"}
SMART_CAST_ACTIONS = {11, 75, 85, 86, 134, 218}
UNIT_FLAG_NAMES = {0x2: "NON_ATTACKABLE", 0x4: "DISABLE_MOVE", 0x80: "NOT_ATTACKABLE_1",
                   0x100: "IMMUNE_TO_PC", 0x200: "IMMUNE_TO_NPC", 0x20000: "PACIFIED", 0x40000: "STUNNED",
                   0x2000000: "NOT_SELECTABLE"}


@dataclasses.dataclass
class GameData:
    spells: dbc.DbcTable
    radius: dbc.DbcTable
    ranges: dbc.DbcTable
    casts: dbc.DbcTable
    durations: dbc.DbcTable
    difficulty: dict
    overridden: set
    linked: dict
    procs: dict
    scripts: dict
    creatures: dict
    levels: dict
    movement: dict
    immunities: dict
    smart: dict
    template_spells: dict
    addon_auras: dict
    cones: dict
    custom_attrs: dict
    conditions: dict
    source: str


def load(cache: pathlib.Path = worlddb.CACHE, dbc_directory: pathlib.Path | None = None) -> GameData:
    directory = dbc_directory or worlddb.dbc_dir(cache)
    if not (directory / "Spell.dbc").is_file():
        raise worlddb.MissingCache(f"no Spell.dbc in {directory}: run `fightmodel.py refresh` once in a "
                                   f"session that may use Docker, or pass --dbc-dir")
    spells = dbc.load("Spell", directory)
    _, overrides = worlddb.read_table("spell_dbc", cache)
    spells.overlay(overrides)
    difficulty_table = dbc.load("SpellDifficulty", directory)
    _, difficulty_rows = worlddb.read_table("spelldifficulty_dbc", cache)
    difficulty_table.overlay(difficulty_rows)

    linked: dict[int, list] = {}
    for row in worlddb.records("spell_linked_spell", cache):
        linked.setdefault(int(row["spell_trigger"]), []).append((int(row["spell_effect"]), int(row["type"])))
    procs = {int(row["SpellId"]): row for row in worlddb.records("spell_proc", cache)}
    scripts: dict[int, list] = {}
    for row in worlddb.records("spell_script_names", cache):
        scripts.setdefault(int(row["spell_id"]), []).append(row["ScriptName"])
    creatures = {int(row["entry"]): row for row in worlddb.records("creature_template", cache)}
    levels = {(int(row["level"]), int(row["class"])): row for row in worlddb.records("creature_classlevelstats", cache)}
    movement = {int(row["CreatureId"]): row for row in worlddb.records("creature_template_movement", cache)}
    immunities = {int(row["ID"]): row for row in worlddb.records("creature_immunities", cache)}
    smart: dict[int, list] = {}
    for row in worlddb.records("smart_scripts", cache):
        if row["source_type"] == "0" and int(row["entryorguid"]) > 0:
            smart.setdefault(int(row["entryorguid"]), []).append(row)
    template_spells: dict[int, list] = {}
    for row in worlddb.records("creature_template_spell", cache):
        template_spells.setdefault(int(row["CreatureID"]), []).append(int(row["Spell"]))
    addon_auras = {int(row["entry"]): [int(a) for a in (row["auras"] or "").split() if a.isdigit()]
                   for row in worlddb.records("creature_template_addon", cache)}
    cones = {int(row["ID"]): int(row["ConeDegrees"]) for row in worlddb.records("spell_cone", cache)}
    custom_attrs = {int(row["spell_id"]): int(row["attributes"]) for row in worlddb.records("spell_custom_attr", cache)}
    conditions: dict[int, list] = {}
    for row in worlddb.records("conditions", cache):
        conditions.setdefault(int(row["SourceEntry"]), []).append(row)

    return GameData(
        spells=spells,
        radius=dbc.load("SpellRadius", directory),
        ranges=dbc.load("SpellRange", directory),
        casts=dbc.load("SpellCastTimes", directory),
        durations=dbc.load("SpellDuration", directory),
        difficulty=_difficulty_map(difficulty_table),
        overridden={int(row[0]) for row in overrides},
        linked=linked, procs=procs, scripts=scripts, creatures=creatures, levels=levels,
        movement=movement, immunities=immunities, smart=smart, template_spells=template_spells,
        addon_auras=addon_auras, cones=cones, custom_attrs=custom_attrs, conditions=conditions,
        source=f"{_shown(directory)} + world DB cache {_shown(worlddb.db_dir(cache))} "
               f"(refreshed {worlddb.refreshed(cache) or '?'})",
    )


def _shown(path: pathlib.Path) -> str:
    try:
        return "%TEMP%/" + path.resolve().relative_to(pathlib.Path(tempfile.gettempdir()).resolve()).as_posix()
    except ValueError:
        return path.as_posix()


def _difficulty_map(table: dbc.DbcTable) -> dict[int, list[int]]:
    out: dict[int, list[int]] = {}
    for row in table.rows.values():
        ids = [value if value > 0 else 0 for value in row[1:5]]
        if ids[0] <= 0 or ids[1] <= 0:
            continue
        for spell in ids:
            if spell:
                out[spell] = ids
    return out


def per_difficulty(data: GameData, spell_id: int) -> list[int]:
    ids = data.difficulty.get(spell_id)
    if not ids:
        return [spell_id] * 4
    out = []
    for mode in range(4):
        pick = ids[mode]
        if pick <= 0 and mode > 1:
            pick = ids[mode - 2]
        out.append(pick if pick > 0 and data.spells.get(pick) else spell_id)
    return out


def _value_range(base: int, die: int) -> str:
    if die == 0:
        return str(base)
    if die == 1:
        return str(base + 1)
    low, high = sorted((base + 1, base + die))
    return f"{low}..{high}"


def describe(data: GameData, spell_id: int) -> dict | None:
    row = data.spells.get(spell_id)
    if row is None:
        return None
    effect_names, aura_names, target_names = coresource.effects(), coresource.auras(), coresource.targets()
    cast = data.casts.get(row[C["CastingTimeIndex"]])
    duration = data.durations.get(row[C["DurationIndex"]])
    spell_range = data.ranges.get(row[C["RangeIndex"]])
    effects = []
    for n in (1, 2, 3):
        effect = row[C[f"Effect_{n}"]]
        if not effect:
            continue
        aura = row[C[f"EffectAura_{n}"]]
        radius_row = data.radius.get(row[C[f"EffectRadiusIndex_{n}"]])
        target_a, target_b = row[C[f"ImplicitTargetA_{n}"]], row[C[f"ImplicitTargetB_{n}"]]
        effects.append({
            "cone": _cone(data, spell_id, [target_names.get(t, "") for t in (target_a, target_b) if t]),
            "n": n,
            "effect": effect_names.get(effect, str(effect)),
            "effect_id": effect,
            "aura": aura_names.get(aura, str(aura)) if aura else "",
            "targets": "/".join(target_names.get(t, str(t)) for t in (target_a, target_b) if t),
            "radius": (radius_row[1], radius_row[3]) if radius_row else None,
            "value": _value_range(row[C[f"EffectBasePoints_{n}"]], row[C[f"EffectDieSides_{n}"]]),
            "period": row[C[f"EffectAuraPeriod_{n}"]],
            "trigger": row[C[f"EffectTriggerSpell_{n}"]],
            "misc": row[C[f"EffectMiscValue_{n}"]],
            "chain": row[C[f"EffectChainTargets_{n}"]],
            "multiple": row[C[f"EffectMultipleValue_{n}"]],
            "amplitude": row[C[f"EffectChainAmplitude_{n}"]],
            "mechanic": coresource.mechanics().get(row[C[f"EffectMechanic_{n}"]], "") if row[C[f"EffectMechanic_{n}"]] else "",
        })
    attrs = []
    for index, column in enumerate(("Attributes", "AttributesEx") + tuple(f"AttributesEx{i}" for i in range(2, 8))):
        names = coresource.attributes(index)
        attrs += [f"{index}:{name}" for name in coresource.flag_names(row[C[column]], names)]
    return {
        "id": spell_id,
        "name": row[C[dbc.SPELL_NAME]],
        "school": coresource.schools(row[C["SchoolMask"]]),
        "cast_ms": cast[1] if cast else 0,
        "duration_ms": (duration[1], duration[3]) if duration else None,
        "range": (spell_range[3], spell_range[4]) if spell_range else None,
        "speed": row[C["Speed"]],
        "mechanic": coresource.mechanics().get(row[C["Mechanic"]], "") if row[C["Mechanic"]] else "",
        "dispel": coresource.dispels().get(row[C["DispelType"]], str(row[C["DispelType"]])) if row[C["DispelType"]] else "",
        "max_targets": row[C["MaxTargets"]],
        "stacks": row[C["CumulativeAura"]],
        "proc": (row[C["ProcTypeMask"]], row[C["ProcChance"]], row[C["ProcCharges"]]) if row[C["ProcTypeMask"]] else None,
        "attributes": attrs,
        "effects": effects,
    }


def _cone(data: GameData, spell_id: int, target_names: list[str]) -> tuple[int, str, str] | None:
    if not any("CONE" in name for name in target_names):
        return None
    row = data.spells.get(spell_id)
    custom = data.custom_attrs.get(spell_id, 0)
    back = custom & CONE_BACK_ATTR or row and row[C["SpellVisualID_1"]] == CONE_BACK_VISUAL
    if custom & CONE_LINE_ATTR and not back:
        return 0, "", "strip"
    shape = "rear cone" if back else "cone"
    if spell_id in data.cones:
        return data.cones[spell_id], "spell_cone", shape
    for name in target_names:
        fixed = TARGET_CONES.search(name)
        if fixed:
            return int(fixed.group(1)), "", shape
    return DEFAULT_CONE, "", shape


def children(data: GameData, spell_id: int) -> list[tuple[int, str, str]]:
    row = data.spells.get(spell_id)
    out: list[tuple[int, str, str]] = []
    if row is None:
        return out
    for n in (1, 2, 3):
        effect = row[C[f"Effect_{n}"]]
        trigger = row[C[f"EffectTriggerSpell_{n}"]]
        if trigger > 0:
            out.append((trigger, "spell", f"effect {n} trigger"))
        if effect in SUMMON_EFFECTS and row[C[f"EffectMiscValue_{n}"]] > 0:
            out.append((row[C[f"EffectMiscValue_{n}"]], SUMMON_EFFECTS[effect], f"effect {n} summons"))
    for effect, kind in data.linked.get(spell_id, ()):
        relation = {0: "linked on cast", 1: "linked on hit", 2: "linked on aura"}.get(kind, f"linked type {kind}")
        if effect > 0:
            out.append((effect, "spell", relation))
        else:
            out.append((-effect, "spell", relation + " (removes)"))
    for effect, kind in data.linked.get(-spell_id, ()):
        if effect > 0:
            out.append((effect, "spell", "linked on aura removal"))
    return out


def notes(data: GameData, spell_id: int) -> list[str]:
    out = []
    if spell_id in data.overridden:
        out.append("spell_dbc row replaces the DBC")
    proc = data.procs.get(spell_id) or data.procs.get(-spell_id)
    if proc:
        out.append(f"spell_proc: SpellTypeMask {proc['SpellTypeMask']}, ProcFlags {proc['ProcFlags']}, "
                   f"Chance {proc['Chance']}, Cooldown {proc['Cooldown']}")
    names = data.scripts.get(spell_id, []) + data.scripts.get(-spell_id, [])
    if names:
        out.append("script " + ", ".join(sorted(set(names))))
    custom = data.custom_attrs.get(spell_id)
    if custom:
        out.append("spell_custom_attr " + ", ".join(coresource.flag_names(custom, coresource.custom_attributes())))
    kinds = coresource.conditions()
    for row in data.conditions.get(spell_id, []):
        source = CONDITION_SOURCES.get(worlddb.number(row["SourceTypeOrReferenceId"]), row["SourceTypeOrReferenceId"])
        kind = kinds.get(worlddb.number(row["ConditionTypeOrReference"]), row["ConditionTypeOrReference"])
        values = " ".join(row[f"ConditionValue{n}"] for n in (1, 2, 3))
        negated = "NOT " if worlddb.number(row["NegativeCondition"]) else ""
        mask = f" effect mask {row['SourceGroup']}" if source == "implicit target" else ""
        comment = f" ({row['Comment']})" if row.get("Comment") else ""
        out.append(f"conditions {source}{mask}, else group {row['ElseGroup']}: {negated}{kind} {values}{comment}")
    return out


def creature_entries(data: GameData, entry: int) -> list[int]:
    base = data.creatures.get(entry)
    if base is None:
        return [entry]
    extra = [worlddb.number(base.get(f"difficulty_entry_{n}")) for n in (1, 2, 3)]
    return list(dict.fromkeys([entry] + [e for e in extra if e]))


def smart_rows(data: GameData, entry: int) -> list[dict]:
    rows = []
    for picked in creature_entries(data, entry):
        rows += data.smart.get(picked, [])
    return rows


def creature_spells(data: GameData, entry: int) -> list[tuple[int, str]]:
    out: list[tuple[int, str]] = []
    events, actions = coresource.smart_events(), coresource.smart_actions()
    for picked in creature_entries(data, entry):
        for spell in data.template_spells.get(picked, []):
            out.append((spell, f"creature {picked} template spell"))
        for spell in data.addon_auras.get(picked, []):
            out.append((spell, f"creature {picked} permanent aura (creature_template_addon)"))
    for row in smart_rows(data, entry):
        action = int(row["action_type"])
        if action in SMART_CAST_ACTIONS and int(row["action_param1"]) > 0:
            event = events.get(int(row["event_type"]), row["event_type"])
            out.append((int(row["action_param1"]),
                        f"creature {row['entryorguid']} SmartAI {event} {actions.get(action, action)}"))
    return out


def creature(data: GameData, entry: int) -> dict | None:
    base = data.creatures.get(entry)
    if base is None:
        return None
    entries = [entry] + [worlddb.number(base.get(f"difficulty_entry_{n}")) for n in (1, 2, 3)]
    rows = []
    for mode, picked in enumerate(entries):
        row = data.creatures.get(picked) if picked else None
        if row is None and mode > 1:
            fallback = entries[mode - 2]
            row = data.creatures.get(fallback) if fallback else None
        row = row or base
        rows.append((DIFFICULTIES[mode], row))
    out = {"entry": entry, "name": base["name"], "per": []}
    for label, row in rows:
        level = worlddb.number(row["maxlevel"])
        stats = data.levels.get((level, worlddb.number(row["unit_class"])))
        expansion = worlddb.number(row["exp"])
        health = None
        if stats:
            base_hp = worlddb.number(stats.get(f"basehp{expansion}"))
            health = int(math.ceil(base_hp * float(row["HealthModifier"])))
        flags = worlddb.number(row["unit_flags"])
        immune = data.immunities.get(worlddb.number(row.get("CreatureImmunitiesId")))
        move = data.movement.get(worlddb.number(row["entry"]))
        out["per"].append({
            "difficulty": label,
            "entry": worlddb.number(row["entry"]),
            "level": level,
            "health": health,
            "walk": float(row["speed_walk"]) * WALK_SPEED,
            "run": float(row["speed_run"]) * RUN_SPEED,
            "attack_ms": worlddb.number(row["BaseAttackTime"]),
            "damage_mod": float(row["DamageModifier"]),
            "rank": worlddb.number(row["rank"]),
            "flags": [name for bit, name in UNIT_FLAG_NAMES.items() if flags & bit],
            "immune": _immunity(immune) if immune else "",
            "movement": _movement(move) if move else "",
            "script": row.get("ScriptName") or "",
        })
    return out


def _immunity(row: dict) -> str:
    parts = []
    mechanics = worlddb.number(row.get("MechanicsMask"))
    if mechanics:
        names = coresource.mechanics()
        parts.append("mechanics " + ",".join(names.get(bit, str(bit)) for bit in range(64) if mechanics & (1 << bit)))
    school = worlddb.number(row.get("SchoolMask"))
    if school:
        parts.append("school " + coresource.schools(school))
    if row.get("Effects"):
        effects = coresource.effects()
        parts.append("effects " + ",".join(effects.get(int(e), e) for e in row["Effects"].split(",") if e.strip().isdigit()))
    if row.get("Auras"):
        auras = coresource.auras()
        parts.append("auras " + ",".join(auras.get(int(a), a) for a in row["Auras"].split(",") if a.strip().isdigit()))
    if worlddb.number(row.get("ImmuneAoE")):
        parts.append("AoE")
    if worlddb.number(row.get("ImmuneChain")):
        parts.append("chain")
    return "; ".join(parts)


def _movement(row: dict) -> str:
    keys = ("Ground", "Swim", "Flight", "Rooted", "Chase", "Random")
    return ", ".join(f"{key} {row[key]}" for key in keys if row.get(key) not in (None, "0", ""))
