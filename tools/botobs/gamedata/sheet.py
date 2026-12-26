from __future__ import annotations

import collections
import re

from . import corescript, coresource, gamedata
from .gamedata import DIFFICULTIES

SELECT_METHOD = re.compile(r"SelectTargetMethod::(\w+)")
SELECTOR = re.compile(r"\b(\w+TargetSelector|\w+Selector)\b")
MAX_SPELLS = 300
MAX_DEPTH = 4


def _ms(value) -> str:
    if value is None:
        return "-"
    if value < 0:
        return "until removed"
    return f"{value / 1000:g} s" if value >= 1000 else f"{value} ms"


def _short(text: str, limit: int = 150) -> str:
    text = " ".join(text.split())
    return text if len(text) <= limit else text[:limit - 3] + "..."


def _spell_label(script: corescript.Script, data, token: str) -> str:
    value = script.names.get(token) if not token.isdigit() else int(token)
    if value is None:
        return token
    row = data.spells.get(value) if data else None
    name = row[gamedata.C[gamedata.dbc.SPELL_NAME]] if row else ""
    label = token.removeprefix("SPELL_") if not token.isdigit() else ""
    return " ".join(part for part in (label, str(value), f"({name})" if name else "") if part)


def _targets(items) -> str:
    found = []
    for item in items:
        found += SELECT_METHOD.findall(item.text) + SELECTOR.findall(item.text)
    return ", ".join(dict.fromkeys(found))


def timer_section(script: corescript.Script, data) -> list[str]:
    out = ["## Timers", "",
           "First: where it is first scheduled and when. Repeat: re-scheduled from its own case. "
           "Times are verbatim from the script.", ""]
    for scope, rows in corescript.timers(script).items():
        if not rows:
            continue
        out += [f"### {scope}", "", "| Event | First | Repeat | Casts | Target | Lines |", "|---|---|---|---|---|---|"]
        for row in rows:
            first = "; ".join(f"{time} ({where})" for time, where, _ in row["first"]) or "-"
            repeat = "; ".join(dict.fromkeys(time for time, _, _ in row["repeat"])) or "-"
            spells = dict.fromkeys((token, item.guarded) for item in row["casts"] for token in item.spells)
            casts = ", ".join(_spell_label(script, data, token) + guard for token, guard in spells) or "-"
            lines = sorted(set(row["lines"]))
            span = f"{lines[0]}-{lines[-1]}" if len(lines) > 1 else str(lines[0])
            out.append(f"| {row['event'].removeprefix('EVENT_')} | {first} | {repeat} | {casts} | "
                       f"{_targets(row['targets']) or '-'} | {span} |")
        out.append("")
    return out


def listing(script: corescript.Script, data, kind: str, title: str, skip_timed: bool = False) -> list[str]:
    timed_lines = set()
    if skip_timed:
        for rows in corescript.timers(script).values():
            for row in rows:
                timed_lines.update(row["lines"])
    rows = collections.OrderedDict()
    for item in script.items:
        if item.kind != kind or item.line in timed_lines:
            continue
        if kind == "target" and (not item.function or item.scope.endswith("Selector")):
            continue
        if kind == "health":
            detail = item.times[0]
        elif kind == "cast" and item.spells:
            detail = ", ".join(_spell_label(script, data, token) for token in item.spells)
        else:
            detail = _short(item.text)
        rows.setdefault((item.scope, item.where, detail + item.guarded), []).append(item.line)
    if not rows:
        return []
    out = [f"## {title}", ""]
    for (scope, where, detail), lines in rows.items():
        out.append(f"- {scope} / {where or '-'}: {detail} (L{', L'.join(map(str, lines))})")
    out.append("")
    return out


STRIP = "strip, the caster's plus the target's combat reach each side"


def _cone_label(cones: list) -> list[str]:
    distinct = [cone for cone in dict.fromkeys(cones) if cone]
    parts = []
    for cone in distinct:
        degrees, source, shape = cone
        label = STRIP if shape == "strip" else f"{shape} {degrees % 360 if shape == 'rear cone' else degrees}°"
        label += f" ({source})" if source else ""
        if len(set(cones)) > 1:
            label += " in " + "/".join(d for d, c in zip(DIFFICULTIES, cones) if c == cone)
        parts.append(label)
    return parts


def _duration(duration) -> str:
    if not duration:
        return "none"
    low, high = duration
    return _ms(low) + (f" (max {_ms(high)})" if high and high != low else "")


def _by_difficulty(values: list) -> str:
    if len(set(values)) > 1:
        return " / ".join(f"{d} {v}" for d, v in zip(DIFFICULTIES, values))
    return str(values[0])


def _effect_line(effect: dict, values: list[str], radii: list, cones: list, miscs: list) -> str:
    parts = [f"e{effect['n']} {effect['effect']}"]
    if effect["aura"]:
        parts.append(effect["aura"])
    if len(set(values)) > 1 or values[0] not in ("0", ""):
        parts.append("value " + _by_difficulty(values))
    if effect["targets"]:
        parts.append(f"tgt {effect['targets']}")
    distinct = set(radii)
    for radius in sorted(distinct, key=lambda r: (r is None, r)):
        if radius is None:
            continue
        label = f"r {radius[0]:g} yd" + (f" (max {radius[1]:g})" if radius[1] and radius[1] != radius[0] else "")
        if len(distinct) > 1:
            label += " in " + "/".join(d for d, r in zip(DIFFICULTIES, radii) if r == radius)
        parts.append(label)
    parts += _cone_label(cones)
    if effect["period"]:
        parts.append(f"every {_ms(effect['period'])}")
    if effect["trigger"]:
        parts.append(f"triggers {effect['trigger']}")
    if any(misc not in (0, "-") for misc in miscs):
        parts.append(("summons " if effect["effect_id"] in gamedata.SUMMON_EFFECTS else "misc ") + _by_difficulty(miscs))
    if effect["chain"]:
        parts.append(f"chain {effect['chain']}")
    if effect["multiple"] and effect["multiple"] not in (0, 1):
        parts.append(f"multiple {effect['multiple']:g}")
    if effect["amplitude"] and effect["amplitude"] not in (0, 1):
        parts.append(f"chain amplitude {effect['amplitude']:g}")
    if effect["mechanic"]:
        parts.append(f"mechanic {effect['mechanic']}")
    return "  - " + ", ".join(parts)


def spell_block(data, spell_id: int, label: str, origin: str, mentions: dict) -> list[str]:
    ids = gamedata.per_difficulty(data, spell_id)
    described = [gamedata.describe(data, sid) for sid in ids]
    base = described[0]
    if base is None:
        return [f"### {label or spell_id}: not in Spell.dbc", ""]
    head = f"### {label + ' ' if label else ''}{spell_id} {base['name']}"
    out = [head]
    if origin:
        out.append(f"From {origin}.")
    if len(set(ids)) > 1:
        out.append("Ids: " + ", ".join(f"{d} {sid}" for d, sid in zip(DIFFICULTIES, ids)))
    casts = [_ms(x["cast_ms"]) if x else "-" for x in described]
    durations = [_duration(x["duration_ms"]) if x else "-" for x in described]
    facts = [f"school {base['school']}", "cast " + _by_difficulty(casts)]
    if len(set(durations)) > 1 or base["duration_ms"]:
        facts.append("duration " + _by_difficulty(durations))
    if base["range"] and base["range"][0]:
        facts.append(f"range {base['range'][0]:g} yd")
    if base["speed"]:
        facts.append(f"speed {base['speed']:g} yd/s")
    if base["mechanic"]:
        facts.append(f"mechanic {base['mechanic']}")
    if base["dispel"]:
        facts.append(f"dispel {base['dispel']}")
    if base["max_targets"]:
        facts.append(f"max targets {base['max_targets']}")
    if base["stacks"]:
        facts.append(f"stacks {base['stacks']}")
    if base["proc"]:
        facts.append("proc mask 0x{:x} chance {} charges {}".format(*base["proc"]))
    out.append("- " + ", ".join(facts))
    if base["attributes"]:
        out.append("- attributes " + ", ".join(base["attributes"]))
    for effect in base["effects"]:
        values, radii, cones, miscs = [], [], [], []
        for other in described:
            match = next((e for e in (other or {}).get("effects", []) if e["n"] == effect["n"]), None)
            values.append(match["value"] if match else "-")
            radii.append(match["radius"] if match else None)
            cones.append(match["cone"] if match else None)
            miscs.append(match["misc"] if match else "-")
        out.append(_effect_line(effect, values, radii, cones, miscs))
    notes = []
    for sid in dict.fromkeys(ids):
        notes += gamedata.notes(data, sid)
    for note in dict.fromkeys(notes):
        out.append(f"- {note}")
    seen_mentions = set()
    for sid in dict.fromkeys(ids):
        for hit in mentions.get(sid, []):
            key = (hit["file"], hit["line"])
            if key in seen_mentions:
                continue
            seen_mentions.add(key)
            where = f"{hit['file']}:{hit['line']}" + (f" {hit['function']}" if hit["function"] else "")
            out.append(f"- core {where}: `{_short(hit['text'], 200)}`")
    out.append("")
    return out


def spell_section(script: corescript.Script, data, extra_spells=(), extra_entries=()) -> tuple[list[str], set[int]]:
    roots = corescript.spell_ids(script)
    for spell in extra_spells:
        roots.setdefault(spell, "")
    order: list[tuple[int, str, str]] = []
    seen: set[int] = set()
    summoned: set[int] = set()
    creatures_seen: set[int] = set()
    queue = collections.deque((sid, name, "", 0) for sid, name in sorted(roots.items(), key=lambda kv: kv[1] or "~"))

    def visit_creature(entry: int, depth: int) -> None:
        if entry in creatures_seen or depth >= MAX_DEPTH:
            return
        creatures_seen.add(entry)
        for spell, origin in gamedata.creature_spells(data, entry):
            if spell not in seen:
                queue.append((spell, "", origin, depth + 1))

    for entry in list(corescript.creature_ids(script)) + list(extra_entries):
        visit_creature(entry, 0)
    while queue and len(order) < MAX_SPELLS:
        sid, name, origin, depth = queue.popleft()
        if sid in seen:
            continue
        seen.add(sid)
        order.append((sid, name, origin))
        if depth >= MAX_DEPTH:
            continue
        for variant in dict.fromkeys(gamedata.per_difficulty(data, sid)):
            seen.add(variant)
            for child, kind, relation in gamedata.children(data, variant):
                if kind == "creature":
                    summoned.add(child)
                    visit_creature(child, depth + 1)
                elif kind == "spell" and child not in seen:
                    queue.append((child, "", f"{variant} {relation}", depth + 1))

    every = {variant for sid, _, _ in order for variant in gamedata.per_difficulty(data, sid)}
    mentions = coresource.mentions(every)
    out = ["## Spells", "",
           "Script spells first, then the spells they trigger, link or force. Radii are DBC values. A creature's "
           "area round a source, destination or target reaches exactly that far, centre to centre; a cone, a "
           "ground patch and an area aura on a unit reach further by the target's object size (1.5 yd for a "
           "player). Cones are the full arc, centred on the "
           "caster's facing (a rear cone on its back), `spell_cone` overrides apply to that exact id only, "
           "and a front cone also hits anyone inside the caster's boundary radius. A strip (CONE_LINE in "
           "`spell_custom_attr`) runs straight ahead of the caster and reads no angle. `core` lines are every "
           "mention of the id under src/server/game (corrections, special cases).", ""]
    for sid, name, origin in order:
        out += spell_block(data, sid, name.removeprefix("SPELL_"), origin, mentions)
    if queue:
        out.append(f"(stopped at {MAX_SPELLS} spells; {len(queue)} more children not shown)")
        out.append("")
    return out, summoned


def creature_section(script: corescript.Script, data, summoned: set[int], extra=()) -> list[str]:
    entries = dict(corescript.creature_ids(script))
    for entry in sorted(summoned) + list(extra):
        entries.setdefault(entry, "")
    out = ["## Creatures", "",
           "Health is `ceil(basehp[expansion] x HealthModifier)` at the template's max level, before the "
           "`Rate.Creature.*` multipliers and module hooks. Speeds are template x 2.5 (walk) and x 7 (run).", "",
           "| Entry | Name | Diff | Health | Walk | Run | Swing | Dmg mod | Flags | Movement | Script |",
           "|---|---|---|---|---|---|---|---|---|---|---|"]
    immunities: dict[str, list[str]] = {}
    for entry in sorted(entries):
        info = gamedata.creature(data, entry)
        if info is None:
            out.append(f"| {entry} | not in creature_template | | | | | | | | | |")
            continue
        previous = None
        for per in info["per"]:
            if per["immune"]:
                names = immunities.setdefault(per["immune"], [])
                if f"{info['name']} {per['entry']}" not in names:
                    names.append(f"{info['name']} {per['entry']}")
            key = tuple((k, v) for k, v in per.items() if k != "difficulty")
            if key == previous:
                continue
            previous = key
            health = f"{per['health']:,}" if per["health"] else "?"
            out.append(f"| {per['entry']} | {info['name']} | {per['difficulty']} | {health} | {per['walk']:.2f} | "
                       f"{per['run']:.2f} | {_ms(per['attack_ms'])} | {per['damage_mod']:g} | "
                       f"{', '.join(per['flags']) or '-'} | {per['movement'] or '-'} | {per['script'] or '-'} |")
    out.append("")
    if immunities:
        out += ["Immunities (`creature_immunities`):", ""]
        for immune, names in immunities.items():
            out.append(f"- {', '.join(names)}: {immune}")
        out.append("")
    smart = []
    events, actions = coresource.smart_events(), coresource.smart_actions()
    for entry in sorted(entries):
        for row in gamedata.smart_rows(data, entry):
            event = events.get(int(row["event_type"]), row["event_type"])
            action = actions.get(int(row["action_type"]), row["action_type"])
            params = " ".join(row[f"event_param{n}"] for n in range(1, 5))
            smart.append(f"- {row['entryorguid']} #{row['id']} {event} ({params}) -> {action} "
                         f"{row['action_param1']}: {row['comment'] or ''}")
    if smart:
        out += ["SmartAI rows (`smart_scripts`, event params 1-4 as stored):", ""] + smart + [""]
    return out


def build(script: corescript.Script, data, extra_spells=(), extra_entries=()) -> str:
    relative = script.path.resolve().as_posix()
    core = coresource.CORE_ROOT.resolve().as_posix()
    if relative.startswith(core):
        relative = relative[len(core) + 1:]
    out = [f"# Fact sheet: {script.path.stem}", "",
           f"Script `{relative}`; data {data.source}.", ""]
    out += timer_section(script, data)
    out += listing(script, data, "health", "Health checks")
    out += listing(script, data, "phase", "Phase changes")
    out += listing(script, data, "summon", "Summons in the script")
    out += listing(script, data, "cast", "Casts outside the timers", skip_timed=True)
    out += listing(script, data, "target", "Target picks outside the timers", skip_timed=True)
    out += listing(script, data, "room", "Room and boundary")
    out += listing(script, data, "movement", "Combat movement")
    out += listing(script, data, "state", "Unit states set in the script (aura states, immunities, flags)")
    out += listing(script, data, "delayed", "Delayed events (no cast to observe)")
    out += listing(script, data, "raidmode", "Raid-mode constants")
    spells, summoned = spell_section(script, data, extra_spells, extra_entries)
    out += spells
    out += creature_section(script, data, summoned, extra_entries)
    return "\n".join(out).rstrip() + "\n"
