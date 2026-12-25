"""Code that compiles, logs nothing and can never do what it says. Every check here failed on the commit
before a real fix; docs/engine/pitfalls.md tells the stories.

A check takes the files to scan and the World they live in, and returns findings. pblint fails a change
only on findings its base revision did not have, so a message must not carry a line number.
"""
from __future__ import annotations

import ast
import pathlib
import re
from collections import defaultdict

from cpptext import Finding, call_arguments, line_of, literal, strip_comments
from spelldata import SpellData

RE_NUMBER_CONST = re.compile(r"\b([A-Za-z_]\w{3,})\s*=\s*(\d{3,6})\b(?![.\w])")
RE_NUMBER_LIST = re.compile(r"\b([A-Za-z_]\w{3,})\s*(?:\[\w*\]\s*)?(?:=\s*)?\{\s*((?:\d{3,6}\s*,\s*)*\d{3,6})\s*,?\s*\}")
RE_STRATEGY_GROUP = re.compile(r"class\s+(\w+)\s*:\s*public\s+NamedObject(?:Context|Factory)<Strategy>\s*\{")
RE_SIBLINGS = re.compile(r"NamedObject(?:Context|Factory)<Strategy>\s*\(\s*false\s*,\s*true\s*\)")
RE_CREATOR_KEY = re.compile(r'creators\["([^"]+)"\]')
RE_VOID_DEFINITION = re.compile(r"\bvoid\s+(\w+)\s*\(\s*\)\s*\{")


def raid_of(rel: str) -> tuple[str, str]:
    """The raid folder a file is in and its own name, both empty outside a raid."""
    parts = rel.split("/")
    return (parts[3], parts[-1]) if rel.startswith("src/Ai/Raid/") and len(parts) > 4 else ("", "")


class World:
    """What the scanned files are checked against: the whole module, the core and the spell data."""

    def __init__(self, sources, spells: SpellData | None, core: pathlib.Path | None = None):
        self.spells = spells
        self.core = core
        self.numbers: dict[str, set[int]] = defaultdict(set)
        self.lists: dict[str, set[int]] = defaultdict(set)
        self.defined: set[str] = set()
        self.exclusive: list[tuple[str, set[str]]] = []
        self.definition_raids = {folder for folder, name in (raid_of(src.rel) for src in sources) if "Definition" in name}
        for text in (src.text for src in sources):
            for name, number in RE_NUMBER_CONST.findall(text):
                self.numbers[name].add(int(number))
            for name, numbers in RE_NUMBER_LIST.findall(text):
                self.lists[name] |= {int(number) for number in re.findall(r"\d+", numbers)}
            self.defined.update(RE_VOID_DEFINITION.findall(text))
            for match in RE_STRATEGY_GROUP.finditer(text):
                body = text[match.end():text.find("\n};", match.end())]
                if RE_SIBLINGS.search(body):
                    self.exclusive.append((match.group(1), set(RE_CREATOR_KEY.findall(body))))

    def ids(self, token: str, text: str = "", before: int = 0) -> set[int]:
        """The spells a token can stand for: a number, a named constant, or the variable of a range-for over a
        list of numbers that opened shortly before it."""
        token = token.strip().split("::")[-1]
        if token.isdigit():
            found = {int(token)}
        else:
            found = set()
            for loop in re.finditer(r"\bfor\s*\([^;()]*?\b(\w+)\s*:\s*([\w:]+)\s*\)", text[max(0, before - 400):before]):
                if loop.group(1) == token:
                    found = self.lists.get(loop.group(2).split("::")[-1], set())
            found = found or self.numbers.get(token, set())
        return {number for number in found if number in self.spells.spells}

    def named(self, ids: set[int]) -> str:
        return ", ".join(f"{number} {self.spells.spells[number].name}" for number in sorted(ids))


def _each(sources, pattern: re.Pattern, *words: str):
    """Every match in every file that holds one of the words, a plain search being far cheaper than the pattern."""
    for src in sources:
        if any(word in src.text for word in words):
            for match in pattern.finditer(src.text):
                yield src, src.text, match


RE_CAST_READ = re.compile(r"\bFindCurrentSpellBySpellId\s*\(\s*([\w:]+)\s*\)")


def check_instant_cast_read(sources, world: World) -> list[Finding]:
    out = []
    for src, text, match in _each(sources, RE_CAST_READ, "FindCurrentSpellBySpellId"):
        ids = world.ids(match.group(1), text, match.start())
        if ids and all(world.spells.spells[i].instant and not world.spells.spells[i].channeled
                       and not world.spells.spells[i].missile for i in ids):
            out.append(Finding("instant-cast-read", src.rel, line_of(text, match.start()),
                               f"FindCurrentSpellBySpellId({match.group(1)}) is never true: {world.named(ids)} is an "
                               f"instant, and an instant never sits in the current-spell slots. React to its aura, "
                               f"its OnSpellCast hook or the spell that triggers it"))
    return out


RE_AURA_READ = re.compile(r"(?:->|\.)(HasAura|GetAura|HasAuraEffect|GetAuraEffect|GetAuraCount)\s*\(\s*([\w:]+)")


def check_aura_without_effect(sources, world: World) -> list[Finding]:
    out = []
    for src, text, match in _each(sources, RE_AURA_READ, "Aura"):
        ids = world.ids(match.group(2), text, match.start())
        if ids and not any(world.spells.spells[i].aura for i in ids):
            out.append(Finding("aura-without-effect", src.rel, line_of(text, match.start()),
                               f"{match.group(1)}({match.group(2)}) is never true: {world.named(ids)} applies no aura. "
                               f"The debuff is usually the spell it triggers, `fightmodel.py static` lists it"))
    return out


RE_KNOWS_SPELL = re.compile(r"(?:->|\.)HasSpell\s*\(\s*([\w:]+)\s*\)")


def check_has_spell_talent(sources, world: World) -> list[Finding]:
    out = []
    for src, text, match in _each(sources, RE_KNOWS_SPELL, "HasSpell"):
        ids = world.ids(match.group(1), text, match.start())
        if ids and all(world.spells.spells[i].passive and i in world.spells.untrained for i in ids):
            out.append(Finding("has-spell-talent", src.rel, line_of(text, match.start()),
                               f"HasSpell({match.group(1)}) is never true: {world.named(ids)} is a passive talent, which "
                               f"only sits in the talent map. Use HasTalent(id, GetActiveSpec())"))
    return out


RE_CAST_GATE = re.compile(r"\b(\w+)->IsNonMeleeSpellCast\(([^()]*)\)")
RE_PLAYER_NAME = re.compile(r"\bPlayer(?:\s+const)?\s*\*\s*(?:const\s+)?(\w+)")


def check_autorepeat_cast_gate(sources, world: World) -> list[Finding]:
    out = []
    for src in sources:
        text = src.text
        if "IsNonMeleeSpellCast" not in text:
            continue
        players = {"bot"} | set(RE_PLAYER_NAME.findall(text))
        for match in RE_CAST_GATE.finditer(text):
            if match.group(1) in players and len(call_arguments(text, match.end() - len(match.group(2)) - 2)) < 3:
                out.append(Finding("autorepeat-cast-gate", src.rel, line_of(text, match.start()),
                                   f"{match.group(1)}->IsNonMeleeSpellCast({match.group(2)}) counts Auto Shot and wand "
                                   f"Shoot as a cast, so a hunter or a wanding caster reads as busy all fight. Pass "
                                   f"skipAutorepeat, the third argument"))
    return out


RE_CAST_TARGET = re.compile(r"m_targets\.GetUnitTarget\(\)(?!\s*[!=]=)")


def check_cast_target_pointer(sources, world: World) -> list[Finding]:
    """A spell hook's own spell is fresh, so *Scripts.cpp is left out, and a comparison never reads the unit."""
    out = []
    for src, text, match in _each(sources, RE_CAST_TARGET, "GetUnitTarget()"):
        if src.rel.endswith("Scripts.cpp"):
            continue
        line = text[text.rfind("\n", 0, match.start()) + 1:text.find("\n", match.end())].strip()
        out.append(Finding("cast-target-pointer", src.rel, line_of(text, match.start()),
                           f"`{line}` keeps the pointer from the caster's last update, so a target that despawned "
                           f"since is freed memory and reading it crashes the server. Look it up: "
                           f"ObjectAccessor::GetUnit(*caster, spell->m_targets.GetUnitTargetGUID())"))
    return out


RE_ICON_WRITE = re.compile(r'\b(?:SetTargetIcon|SetRtiTarget|SetRtiCcTarget|MarkTargetWith\w*)\s*\('
                           r'|\bSET_AI_VALUE\s*\(\s*std::string\s*,\s*"rti(?: cc)?"'
                           r'|GetValue<std::string>\(\s*(?:"rti"\s*\)\s*->\s*Set\s*\((?!\s*"skull"\s*\))'
                           r'|"rti cc"\s*\)\s*->\s*Set\s*\((?!\s*"moon"\s*\)))')


def check_raid_icon(sources, world: World) -> list[Finding]:
    """Raids built on encounter definitions pick targets in code; the classic ones still mark them."""
    return [Finding("raid-icon", src.rel, line_of(text, match.start()),
                    "a raid icon moves only when its marker acts and outlives its target, so the raid keeps hitting the "
                    "wrong unit. Pick the target per role, Attack() it and declare OwnTargeting; a crowd control duty "
                    "casts itself. The only icon a bot reads is a player's skull")
            for src, text, match in _each(sources, RE_ICON_WRITE, "Icon(", "Rti", "MarkTargetWith", '"rti')
            if raid_of(src.rel)[0] in world.definition_raids
            and "ObjectGuid::Empty" not in text[match.start():text.find(";", match.start())]]


RE_ADD_STRATEGIES = re.compile(r"\baddStrateg(?:ies|iesNoInit)\s*\(")


def check_sibling_strategies(sources, world: World) -> list[Finding]:
    out = []
    for src, text, match in _each(sources, RE_ADD_STRATEGIES, "addStrategies"):
        names = [name for name in map(literal, call_arguments(text, match.end() - 1)) if name]
        for group, members in world.exclusive:
            both = [name for name in names if name in members]
            if len(both) > 1:
                out.append(Finding("sibling-strategies", src.rel, line_of(text, match.start()),
                                   f"{group} strategies replace each other, so of {', '.join(both)} only the last "
                                   f"stays. One that must stack goes in a context without siblings"))
    return out


RE_SCRIPT_DECLARED = re.compile(r"\bvoid\s+(AddSC_\w+)\s*\(\s*\)\s*;")


def check_script_registration(sources, world: World) -> list[Finding]:
    return [Finding("script-registration", src.rel, line_of(text, match.start()),
                    f"{match.group(1)} is declared here and defined nowhere, so the worldserver does not link")
            for src, text, match in _each(sources, RE_SCRIPT_DECLARED, "AddSC_") if match.group(1) not in world.defined]


RE_CAST_BY_NAME = re.compile(r'\b(CastSpell|CanCastSpell|HasSpell|IsSpellCastUseful)\s*\(\s*"([^"]+)"|"spell id"\s*,\s*"([^"]+)"')
RE_CAST_ACTION = re.compile(r':\s*Cast(?!Vehicle)\w*Action\s*\(\s*\w+\s*,\s*"([^"]+)"'
                            r'|\bBEGIN_\w*SPELL_ACTION\s*\(\s*\w+\s*,\s*"([^"]+)"')
RE_AURA_BY_NAME = re.compile(r'\b(HasAura|HasAnyAuraOf|GetAura|RemoveAura|InterruptSpell)\s*\(\s*"([^"]+)"')


def _letters(name: str) -> str:
    return re.sub(r"[^a-z0-9]", "", name.lower())


def check_spell_name(sources, world: World) -> list[Finding]:
    """An action's own name may be anything, so a constructor's is reported only when it is a real spell's: one
    no player can learn, or a class spell's with the punctuation wrong."""
    castable, known = world.spells.class_names(), world.spells.names()
    spelled = {_letters(name): name for name in castable}
    out = []

    def add(src, text, match, name: str, why: str) -> None:
        out.append(Finding("spell-name", src.rel, line_of(text, match.start()), f'"{name}" {why}'))

    for src, text, match in _each(sources, RE_CAST_BY_NAME, "pell"):
        name = (match.group(2) or match.group(3)).lower()
        if name not in castable:
            add(src, text, match, name, "is no spell a player learns, so it resolves to id 0 and is never cast. Use the "
                                        "whole 3.3.5 name with its hyphens, or cast by id")
    for src, text, match in _each(sources, RE_CAST_ACTION, "ACTION", "Action"):
        name = (match.group(1) or match.group(2)).lower()
        if name in castable:
            continue
        if _letters(name) in spelled:
            add(src, text, match, name, f'is written "{spelled[_letters(name)]}" in the spell data, so it resolves to '
                                        f"id 0 and is never cast")
        elif name in known:
            add(src, text, match, name, "is a creature's spell or a name from before 3.3.5, so it resolves to id 0 and "
                                        "is never cast")
    for src, text, match in _each(sources, RE_AURA_BY_NAME, "Aura"):
        if match.group(2).lower() not in known:
            add(src, text, match, match.group(2).lower(), f"is no spell's name, so {match.group(1)} never finds it")
    return out


RE_SPELL_CONST = re.compile(r"\b(\w*SPELL_\w+|AURA_\w+)(?<!_MS)\s*=\s*(\d{4,6})\b")
SMALL_WORDS = {"THE", "AND", "FOR"}


def _words(name: str) -> list[str]:
    return [word for word in re.split(r"[^A-Z0-9]+", re.sub(r"['’]", "", name.upper())) if word]


def check_spell_const(sources, world: World) -> list[Finding]:
    out = []
    for src, text, match in _each(sources, RE_SPELL_CONST, "SPELL_", "AURA_"):
        name, number = match.group(1), int(match.group(2))
        spell = world.spells.spells.get(number)
        if spell is None:
            if number not in world.spells.server_only:
                out.append(Finding("spell-const", src.rel, line_of(text, match.start()),
                                   f"{name} = {number}: no spell has that id"))
            continue
        joined = "".join(_words(name.replace("_", " ")))
        wanted = [word for word in _words(spell.name) if len(word) > 2 and word not in SMALL_WORDS]
        if wanted and not any(word in joined or word.rstrip("S") in joined or word[:4] in joined for word in wanted):
            out.append(Finding("spell-const", src.rel, line_of(text, match.start()),
                               f"{name} = {number} is \"{spell.name}\": a wrong id, or a name that hides the spell. Put a "
                               f"word of the spell's name in the constant"))
    return out


CORE_HEADERS = {
    "Aq40": "temple_of_ahnqiraj.h", "BT": "black_temple.h", "BWL": "blackwing_lair.h", "EoE": "eye_of_eternity.h",
    "Hyjal": "hyjal.h", "ICC": "icecrown_citadel.h", "Kara": "karazhan.h", "MC": "molten_core.h", "Naxx": "naxxramas.h",
    "OS": "obsidian_sanctum.h", "Ony": "onyxias_lair.h", "RS": "ruby_sanctum.h", "SSC": "serpent_shrine.h",
    "SWP": "sunwell_plateau.h", "TK": "the_eye.h", "ToC": "trial_of_the_crusader.h", "Uld": "ulduar.h",
    "VoA": "vault_of_archavon.h", "ZA": "zulaman.h",
}
RE_ENUM = re.compile(r"\benum\b[^{;]*\{(.*?)\}", re.S)
RE_ENUMERATOR = re.compile(r"^(\w+)\s*(?:=\s*(.+))?$", re.S)
RE_COPIED_ID = re.compile(r"(?:^|_)((?:BOSS|DATA|TYPE|GO|NPC|ACTION|EVENT)_\w+)$")


def enumerators(text: str) -> dict[str, int]:
    """Every enumerator a comment-free text defines whose value is a number, an earlier name or implicit."""
    out: dict[str, int] = {}
    for body in RE_ENUM.findall(text):
        value: int | None = -1
        for item in body.split(","):
            match = RE_ENUMERATOR.match(item.strip())
            if not match:
                continue
            if match.group(2):
                raw = match.group(2).strip()
                try:
                    value = int(ast.literal_eval(raw.rstrip("uU")))
                except (ValueError, SyntaxError):
                    value = out.get(raw)
            elif value is not None:
                value += 1
            if value is not None:
                out[match.group(1)] = value
    return out


def check_core_ids(sources, world: World) -> list[Finding]:
    """Not limited to what a change adds: the core renumbers on its own, and then no file here changed."""
    if world.core is None:
        return []
    scripts = world.core / "src" / "server" / "scripts"
    headers = {path.name: path for path in scripts.rglob("*.h")} if scripts.is_dir() else {}
    core_ids: dict[str, dict[str, int]] = {}
    out = []
    for src in sources:
        raid = re.match(r"src/Ai/Raid/(\w+)/.*\.h$", src.rel)
        header = CORE_HEADERS.get(raid.group(1)) if raid else None
        if header not in headers:
            continue
        if header not in core_ids:
            raw = headers[header].read_text(encoding="utf-8", errors="replace")
            core_ids[header] = enumerators("\n".join(strip_comments(raw)))
        text = src.text
        for name, value in enumerators(text).items():
            copied = RE_COPIED_ID.search(name)
            theirs = core_ids[header].get(copied.group(1)) if copied else None
            if theirs is not None and theirs != value:
                out.append(Finding("core-id", src.rel, line_of(text, re.search(rf"\b{name}\b", text).start()),
                                   f"{name} = {value}, but {copied.group(1)} is {theirs} in the core's {header}: a stale "
                                   f"id points the boss's gate at another boss and its strategy never runs"))
    return out


RE_GET_OPTION = re.compile(r"\bGetOption\s*<[^;\"]*?>\s*\(")
RE_DIST_OPTION = re.compile(r"^([A-Za-z][\w.]*)[ \t]*=[ \t]*(.*?)[ \t]*$", re.M)
RE_PLAIN_VALUE = re.compile(r'"[^"]*"|-?[\d.]+f?|true|false')
OWN_OPTION = ("Playerbots.", "AiPlayerbot.")


def _plain(value: str) -> str:
    value = value.strip().strip('"')
    lowered = value.lower()
    if lowered in ("true", "false"):
        return "1.0" if lowered == "true" else "0.0"
    try:
        return str(float(lowered.rstrip("f") or "0"))
    except ValueError:
        return value


def check_config(sources, world: World, dist: str) -> list[Finding]:
    options = dict(RE_DIST_OPTION.findall(dist))
    out = []
    for src, text, match in _each(sources, RE_GET_OPTION, "GetOption"):
        args = call_arguments(text, match.end() - 1)
        name = literal(args[0]) if args else None
        if not name or not name.startswith(OWN_OPTION):
            continue
        if name not in options:
            out.append(Finding("config-option", src.rel, line_of(text, match.start()),
                               f"{name} is not in conf/playerbots.conf.dist, so nobody can know it exists"))
        elif len(args) > 1 and RE_PLAIN_VALUE.fullmatch(args[1]) and _plain(args[1]) != _plain(options[name]):
            out.append(Finding("config-option", src.rel, line_of(text, match.start()),
                               f"{name} defaults to {args[1]} in the code and to {options[name][:40]} in "
                               f"conf/playerbots.conf.dist: a server with an older conf file gets the other behaviour"))
    return out


RE_BOT_TEXT = re.compile(r'\bGet(?:Player)?[Bb]otText(?:OrDefault)?\s*\(\s*"([^"]+)"')


def check_bot_text(sources, world: World, sql: str) -> list[Finding]:
    return [Finding("bot-text", src.rel, line_of(text, match.start()),
                    f'"{match.group(1)}" has no row in data/sql/playerbots, so a non-English client gets the English '
                    f"fallback")
            for src, text, match in _each(sources, RE_BOT_TEXT, "otText")
            if "'" + match.group(1).replace("'", "''") + "'" not in sql and "\\" not in match.group(1)]
