#!/usr/bin/env python3
"""Static sweep for the failures this engine produces without an error message.

Everything here is wired by string and resolved at runtime, so a misspelled trigger name is not a
compile error - `Engine::ProcessTriggers` skips the node with `continue` and says nothing. Two Ulduar
nodes were dead from the day they were written and were found only by reading the registration tables
side by side; three Zul'Aman bosses and one Sunwell node still are. The catalogue this checks against
is docs/engine/pitfalls.md.

    pblint.py [path ...]         default: the whole src tree
    pblint.py --warnings         also print the advisory findings
    pblint.py --only CHECK[,...] run the named checks only
    pblint.py --base REV         revision a change is compared with (default: HEAD)
    pblint.py --repo DIR         check another checkout, such as an upstream branch without pblint
    pblint.py --spell-difficulty also sweep raid spell ids against the world DB plus the client
                                 SpellDifficulty CSV in mod-spell-tweaks (needs the DB)

Exit status is 1 if any error-level finding is reported; warnings alone exit 0.

**The whole tree is not clean.** Dead nodes older than the checks that find them still count as errors,
so this gates a commit only when pointed at the paths that commit touches - which is what a path
argument is for. The checks in silent.py, includes.py and naming.py go further: they fail only on
what --base did not have, and print the rest as warnings.

Parsing is over comment-stripped source, in the style of apps/codestyle/codestyle-cpp.py. That is
enough because every pattern here is a literal in a registration table, but it does mean a name built
at runtime is invisible - see KNOWN_DYNAMIC.
"""
from __future__ import annotations

import argparse
import bisect
import csv
import functools
import os
import pathlib
import re
import shlex
import subprocess
import sys
from collections import Counter, defaultdict
from typing import NamedTuple

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import includes  # noqa: E402
import naming  # noqa: E402
import silent  # noqa: E402
import spelldata  # noqa: E402
from cpptext import RE_STRING, Finding, call_arguments, literal, strip_comments  # noqa: E402

REPO = pathlib.Path(__file__).resolve().parents[2]
SRC = REPO / "src"

# Names assembled at runtime rather than written as a literal, so no creators[] key can match them by
# inspection. TwoTriggers' key must equal getName() = "<name1> and <name2>"; the resistance and burst
# nodes take a boss name as a constructor argument.
KNOWN_DYNAMIC = re.compile(r" and $|^$")

RE_CLASS_CTX = re.compile(r"\bclass\s+\w+\s*:\s*public\s+NamedObject(?:Context|Factory)<(\w+)>")
RE_CLASS_DECL = re.compile(r"^\s*class\s+(\w+)")
RE_BASE = re.compile(r":\s*public\s+(\w+)")
RE_CREATOR = re.compile(r'\bcreators\[\s*"([^"]*)"\s*\]')
RE_NEXT_ACTION = re.compile(r'\bNextAction\(\s*"([^"]*)"')
RE_TRIGGER_NODE = re.compile(r'\bTriggerNode\(\s*"([^"]*)"')
RE_ADD_STRATEGY = re.compile(r'\baddStrategies?\w*\s*\(\s*"([^"]*)"')
RE_ADD_STRATEGY_LIST = re.compile(r'"([^"]+)"')
# `: Action(botAI, "name")` / `: Trigger(botAI, "name", 200)` in a member-init list.
RE_SELF_NAME = re.compile(r':\s*(?:public\s+)?(\w+)\s*\(\s*\w+\s*,\s*"([^"]*)"')
# A base whose getName() appends to the name a subclass hands it: CastSnareSpellAction(botAI, "concussive shot")
# is named "concussive shot on snare target".
RE_NAME_SUFFIX = re.compile(r'\bgetName\(\)\s*override\s*\{\s*return\s+spell\s*\+\s*"([^"]*)"\s*;')

# Encounter definitions (Raid/RaidEncounter.h). A class there spells its name once, as a `Name`
# constant, and a row registers both creators and the node from it, so none of the literals above
# ever appear.
RE_NAME_CONST = re.compile(r'\bstatic\s+constexpr\s+(?:char\s+const|const\s+char)\s*\*\s*Name\s*=\s*"([^"]*)"')
RE_CLASS_OPEN = re.compile(r"^\s*(?:class|struct)\s+(\w+)\b(?!\s*;)(?:[^:]*:\s*(?:public\s+)?(\w+))?")
RE_ROW_TEMPLATE = re.compile(r"\bNode\s*<\s*(\w+)\s*,\s*(\w+)\s*>\s*\(")
RE_ROW_SHARED = re.compile(r"\bNode\s*<\s*(\w+)\s*>\s*\(")
RE_ROW_EXPLICIT = re.compile(r"\.Node\s*\(")
RE_RULE_CALL = re.compile(r"\.(?:OwnMovement|Block|Exclusive)\s*\(")


class Source:
    def __init__(self, path: pathlib.Path, raw: str | None = None):
        self.path = path
        self.rel = path.relative_to(REPO).as_posix()
        self.raw = path.read_text(encoding="utf-8", errors="replace") if raw is None else raw
        self.lines = strip_comments(self.raw)
        self.text = "\n".join(self.lines)


def collect(paths: list[pathlib.Path]) -> list[Source]:
    files: list[pathlib.Path] = []
    for path in paths:
        # A path given on the command line is relative to the caller's cwd, not to the repo.
        path = path.resolve()
        if path.is_file():
            files.append(path)
        else:
            files += [p for p in path.rglob("*") if p.suffix in (".h", ".hpp", ".cpp")]
    return [Source(p) for p in sorted(set(files))]


def creators_by_kind(sources: list[Source]) -> dict[str, dict[str, tuple[str, int]]]:
    """Every creators[] key, bucketed by the NamedObject{Context,Factory}<K> class that holds it.
    Both layers matter: NextAction resolves against an Action creator or an ActionNode alias, and the
    ActionNode factories are where "taunt spell" and the other per-class aliases live. Bucketing
    matters: an action name registered only in a trigger context is exactly the bug being looked for,
    and one pooled set of names would call it resolved."""
    found: dict[str, dict[str, tuple[str, int]]] = defaultdict(dict)
    for src in sources:
        kind = None
        for number, line in enumerate(src.lines, 1):
            match = RE_CLASS_CTX.search(line)
            if match:
                kind = match.group(1)
                continue
            for key in RE_CREATOR.findall(line):
                if kind:
                    found[kind].setdefault(key, (src.rel, number))
    return found


class Row(NamedTuple):
    trigger: str
    action: str
    rel: str
    line: int
    shared: bool = False  # the action comes from a shared context; the row registers only the trigger


class Registry(NamedTuple):
    creators: dict[str, dict[str, tuple[str, int]]]
    rows: list[Row]
    rule_names: list[tuple[str, str, int]]  # an action name a rule lists, where it is listed
    name_constants: dict[str, tuple[str, str, int]]  # class -> its Name, where it is declared

    def row_triggers(self) -> set[str]:
        return {row.trigger for row in self.rows}

    def row_actions(self) -> set[str]:
        return {row.action for row in self.rows if not row.shared}


def name_constants(sources: list[Source]) -> dict[str, tuple[str, str, int]]:
    """class -> (Name, file, line), including a Name a class only inherits: `T::Name` compiles for a
    subclass that declares none of its own, and means the base's."""
    own: dict[str, tuple[str, str, int]] = {}
    base_of: dict[str, str] = {}
    for src in sources:
        current = None
        for number, line in enumerate(src.lines, 1):
            opened = RE_CLASS_OPEN.match(line)
            if opened:
                current = opened.group(1)
                if opened.group(2):
                    base_of.setdefault(current, opened.group(2))
            match = RE_NAME_CONST.search(line)
            if match and current:
                own.setdefault(current, (match.group(1), src.rel, number))

    found = dict(own)
    for cls in base_of:
        seen, walk = set(), cls
        while walk not in own and walk in base_of and walk not in seen:
            seen.add(walk)
            walk = base_of[walk]
        if walk in own:
            found.setdefault(cls, own[walk])
    return found


def row_name(arg: str, names: dict[str, tuple[str, str, int]]) -> str | None:
    """A name a row spells out, as a string or as `SomeTrigger::Name`."""
    constant = re.fullmatch(r"(?:\w+::)*(\w+)::Name", arg.strip())
    return names.get(constant.group(1), (None,))[0] if constant else literal(arg)


def registry(sources: list[Source]) -> Registry:
    names = name_constants(sources)
    rows: list[Row] = []
    rule_names: list[tuple[str, str, int]] = []
    for src in sources:
        text = "\n".join(src.lines)

        def line_of(pos: int) -> int:
            return text.count("\n", 0, pos) + 1

        for match in RE_ROW_TEMPLATE.finditer(text):
            trigger, action = names.get(match.group(1)), names.get(match.group(2))
            if trigger and action:
                rows.append(Row(trigger[0], action[0], src.rel, line_of(match.start())))
        for match in RE_ROW_SHARED.finditer(text):
            trigger = names.get(match.group(1))
            args = call_arguments(text, match.end() - 1)
            if trigger and args and literal(args[0]) is not None:
                rows.append(Row(trigger[0], literal(args[0]), src.rel, line_of(match.start()), shared=True))
        for match in RE_ROW_EXPLICIT.finditer(text):
            args = call_arguments(text, match.end() - 1)
            trigger, action = (row_name(arg, names) for arg in args[:3:2]) if len(args) >= 3 else (None, None)
            if trigger is not None and action is not None:
                rows.append(Row(trigger, action, src.rel, line_of(match.start())))
        for match in RE_RULE_CALL.finditer(text):
            # The first argument is the rule's own name; only a brace list holds action names.
            for arg in call_arguments(text, match.end() - 1)[1:]:
                if arg.startswith("{") or arg.startswith("std::vector"):
                    for string in RE_STRING.finditer(arg):
                        rule_names.append((string.group(1), src.rel, line_of(match.start())))
    return Registry(creators_by_kind(sources), rows, rule_names, names)


def base_name(name: str) -> str:
    """What create() actually looks up. It splits at "::" and passes the tail to Qualified::Qualify,
    so `say::taunt` resolves the creator `say` (NamedObjectContext.h:54)."""
    head, sep, _ = name.partition("::")
    return head if sep else name


def references(sources: list[Source]) -> tuple[list, list]:
    """Every name a node asks for. Matched over the whole file rather than line by line: 705 of the
    1,942 TriggerNode calls put the name on the line after the paren, and a per-line scan sees none of
    them - which is how the Yogg-Saron typo stayed visible only from the creators side."""
    actions, triggers = [], []
    for src in sources:
        text = "\n".join(src.lines)
        for pattern, sink in ((RE_NEXT_ACTION, actions), (RE_TRIGGER_NODE, triggers)):
            for match in pattern.finditer(text):
                number = text.count("\n", 0, match.start()) + 1
                sink.append((base_name(match.group(1)), src.rel, number))
    return actions, triggers


# --- checks -------------------------------------------------------------------


def name_suffixes(sources: list[Source]) -> dict[str, str]:
    """Per base class, the text its getName() appends to the name a subclass hands it."""
    out = {}
    for src in sources:
        current = None
        for line in src.lines:
            decl = RE_CLASS_DECL.match(line)
            if decl:
                current = decl.group(1)
            match = RE_NAME_SUFFIX.search(line)
            if match and current:
                out[current] = match.group(1)
    return out


def action_self_names(sources: list[Source]) -> set[str]:
    """The names action constructors hand their base, `: CastBuffSpellAction(botAI, "tree of life")`, with the
    base's getName() suffix when it adds one. A rule matches getName(), which can differ from the creators[] key:
    "tree form" builds "tree of life", "concussive shot" builds "concussive shot on snare target"."""
    suffixes = name_suffixes(sources)
    names = set()
    for src in sources:
        # the init list may start on the line after the colon
        for match in RE_SELF_NAME.finditer("\n".join(src.lines)):
            if match.group(1).endswith("Action"):
                names.add(match.group(2))
                if match.group(1) in suffixes:
                    names.add(match.group(2) + suffixes[match.group(1)])
    return names


def check_unresolved(sources, reg: Registry) -> list[Finding]:
    """A node naming something no context can build. The engine skips it silently and forever. A rule
    listing an action nothing registers is the same failure: it blocks or passes nothing, and says
    nothing."""
    out = []
    creators = reg.creators
    actions, triggers = references(sources)
    known = set(creators.get("Action", {})) | set(creators.get("ActionNode", {})) | reg.row_actions()
    rule_known = known | action_self_names(sources)
    for name, rel, number in actions:
        if name and name not in known and not KNOWN_DYNAMIC.search(name):
            out.append(Finding("unresolved-action", rel, number,
                               f'NextAction("{name}") has no creators[] entry in any action context'))
    known_triggers = set(creators.get("Trigger", {})) | reg.row_triggers()
    for name, rel, number in triggers:
        if name and name not in known_triggers and not KNOWN_DYNAMIC.search(name):
            out.append(Finding("unresolved-trigger", rel, number,
                               f'TriggerNode("{name}") has no creators[] entry in any trigger context'))
    for row in reg.rows:
        if row.shared and row.action not in known and not KNOWN_DYNAMIC.search(row.action):
            out.append(Finding("unresolved-action", row.rel, row.line,
                               f'a row runs "{row.action}", which no action context registers'))
    for name, rel, number in reg.rule_names:
        if name not in rule_known:
            out.append(Finding("unresolved-rule-action", rel, number,
                               f'a rule lists "{name}", which no action context or row registers'))
    return out


def check_orphan_creators(sources, reg: Registry) -> list[Finding]:
    """Registered and never referenced: a behaviour somebody wrote that nothing can run."""
    out = []
    actions, triggers = references(sources)
    used_actions = {name for name, _, _ in actions} | {row.action for row in reg.rows}
    used_triggers = {name for name, _, _ in triggers} | reg.row_triggers()
    for kind, used in (("Action", used_actions), ("Trigger", used_triggers)):
        for name, (rel, number) in reg.creators.get(kind, {}).items():
            if name not in used:
                out.append(Finding(f"orphan-{kind.lower()}", rel, number,
                                   f'creators["{name}"] is never named by any node', error=False))
    return out


def check_definition_rows(sources, reg: Registry) -> list[Finding]:
    """A creators[] entry left behind for a name a definition row now registers. The row's creator is
    the gated one; which of the two a bot builds depends on registration order, so a missed delete
    during a migration can quietly ungate a trigger."""
    out = []
    rows = {}
    for row in reg.rows:
        rows.setdefault(row.trigger, row)
        if not row.shared:
            rows.setdefault(row.action, row)
    for kind in ("Action", "Trigger"):
        for name, (rel, number) in reg.creators.get(kind, {}).items():
            row = rows.get(name)
            if row:
                out.append(Finding("row-duplicate", rel, number,
                                   f'creators["{name}"] duplicates the definition row at '
                                   f"{row.rel}:{row.line}; delete this entry"))
    return out + two_boss_rows(reg)


def two_boss_rows(reg: Registry) -> list[Finding]:
    """One name in the definitions of two bosses of a raid: an ASSERT stops the server at start. Told apart by
    file, so two bosses in one file and a name built at runtime get past this."""
    files: dict[tuple[str, str, str], dict[str, Row]] = defaultdict(dict)
    for row in reg.rows:
        raid = row.rel.partition("/Raid/")[2].partition("/")[0]
        files[raid, "trigger", row.trigger].setdefault(row.rel, row)
        if not row.shared:
            files[raid, "action", row.action].setdefault(row.rel, row)
    return [Finding("row-two-bosses", row.rel, row.line,
                    f'{other.rel}:{other.line} registers the {kind} "{name}" too; two bosses of a raid with one name '
                    "stop the server at start")
            for (_, kind, name), found in files.items() for row in found.values() for other in found.values()
            if other is not row]


def check_ctor_name(sources, reg: Registry) -> list[Finding]:
    """A leaf class whose own name string is registered nowhere. Both halves have to match for a node
    to run, so a name that appears only in the constructor is a behaviour nothing can build.

    Base classes are exempt and there are many: `cure party member` names itself that and leaves its
    subclasses to register under spell names. A class anybody derives from is therefore skipped -
    without that the check reports 28 findings of which 4 are real."""
    out = []
    creators = reg.creators
    registered = (set(creators.get("Action", {})) | set(creators.get("Trigger", {})) | reg.row_actions()
                  | reg.row_triggers())
    bases = {b for src in sources for line in src.lines for b in RE_BASE.findall(line)}

    # The Name form: a class nothing derives from, whose constant no row or creator uses.
    reported: set[tuple[str, int]] = set()
    for cls, (name, rel, number) in reg.name_constants.items():
        if cls in bases or name in registered or (rel, number) in reported:
            continue
        reported.add((rel, number))
        out.append(Finding("unregistered-class", rel, number,
                           f'{cls} names itself "{name}" and nothing registers that name', error=False))

    for src in sources:
        current = None
        for number, line in enumerate(src.lines, 1):
            declared = RE_CLASS_DECL.match(line)
            if declared:
                current = declared.group(1)
            match = RE_SELF_NAME.search(line)
            if not match:
                continue
            base, name = match.group(1), match.group(2)
            # A trailing space is a concatenation prefix - the real name is built at runtime.
            if base not in ("Action", "Trigger") or not name or name.endswith(" "):
                continue
            if KNOWN_DYNAMIC.search(name) or current in bases:
                continue
            if name not in registered:
                out.append(Finding("unregistered-class", src.rel, number,
                                   f'{current or base} names itself "{name}" and nothing registers '
                                   f"that name", error=False))
    return out


def check_strategy_activation(sources, reg: Registry) -> list[Finding]:
    """Registration is not activation. A strategy with a creator that no addStrategies* call ever
    names can never run - DpsAoeStrategy is the standing example."""
    out = []
    added: set[str] = set()
    for src in sources:
        for line in src.lines:
            if "addStrateg" not in line:
                continue
            added.update(RE_ADD_STRATEGY_LIST.findall(line))
    # The lists are often built across several lines; sweep whole-file for any quoted token that sits
    # inside an addStrategies argument list, which the line sweep above misses on a wrapped call.
    for src in sources:
        for block in re.findall(r"addStrateg\w*\s*\((.*?)\)", "\n".join(src.lines), re.S):
            added.update(RE_ADD_STRATEGY_LIST.findall(block))

    for name, (rel, number) in reg.creators.get("Strategy", {}).items():
        if name and name not in added:
            out.append(Finding("strategy-never-added", rel, number,
                               f'strategy "{name}" has a creator but no addStrategies* call adds it',
                               error=False))
    return out


def check_raid_sites(sources, reg: Registry) -> list[Finding]:
    """The four raid registration sites are pure name lists, so a merge that drops one side
    unregisters a raid strategy with nothing failing to compile."""
    out = []
    text = {src.rel: "\n".join(src.lines) for src in sources}

    ai = next((t for r, t in text.items() if r.endswith("Bot/PlayerbotAI.cpp")), None)
    if ai is None:
        return out

    # Every strategy context, not just the raid one: the five-man keys live in DungeonStrategyContext.
    keys = set(reg.creators.get("Strategy", {}))
    rel = "src/Bot/PlayerbotAI.cpp"

    table = re.search(r"InstanceStrategyByMap\(\)\s*\{(.*?)\n\}", ai, re.S)
    if not table:
        out.append(Finding("raid-sites", rel, 1,
                           "InstanceStrategyByMap() not found, so the map to strategy table goes "
                           "unchecked"))
        return out
    mapped = set(re.findall(r'\{\s*\w+\s*,\s*"([^"]+)"\s*\}', table.group(1)))

    # GetInstanceStrategies() is the table plus a seed list of strategies added by name.
    seed = re.search(r"allInstanceStrategies\s*=.*?names\s*=\s*\{(.*?)\}", ai, re.S)
    listed = mapped | (set(RE_ADD_STRATEGY_LIST.findall(seed.group(1))) if seed else set())

    # A raid-wide strategy is added by name rather than through the table.
    added = set()
    apply = re.search(r"void PlayerbotAI::ApplyInstanceStrategies\(.*?\n\}", ai, re.S)
    if apply:
        added = set(re.findall(r'addStrategy\(\s*"([^"]+)"', apply.group(0)))

    for name in sorted(added - listed):
        out.append(Finding("raid-sites", rel, 1,
                           f'ApplyInstanceStrategies adds "{name}" but GetInstanceStrategies() '
                           f"omits it, so it is applied and never removed on a zone change"))
    for name in sorted(listed - mapped - added):
        out.append(Finding("raid-sites", rel, 1,
                           f'GetInstanceStrategies() lists "{name}" but nothing ever applies it',
                           error=False))
    for name in sorted((mapped | added) - keys):
        out.append(Finding("raid-sites", rel, 1,
                           f'"{name}" is applied on a map but no strategy context has a creator '
                           f"for it"))
    return out


def check_trigger_interval(sources) -> list[Finding]:
    """Trigger's checkInterval is normalised as `< 100 ? value * 1000 : value`, so 2..99 silently
    means seconds. A positioning trigger throttled to 5 s is not a positioning trigger."""
    out = []
    pattern = re.compile(r':\s*Trigger\s*\(\s*\w+\s*,\s*(?:"[^"]*"|Name)\s*,\s*(\d+)\s*\)')
    for src in sources:
        for number, line in enumerate(src.lines, 1):
            match = pattern.search(line)
            if match and 2 <= int(match.group(1)) <= 99:
                out.append(Finding("trigger-interval", src.rel, number,
                                   f"checkInterval {match.group(1)} means {match.group(1)} SECONDS, "
                                   f"not ms - pass 100+ for milliseconds or 1 for every tick",
                                   error=src.rel.startswith("src/Ai/Raid/")))
    return out


def check_arc_defaults(sources) -> list[Finding]:
    """isInFront and isInBack both default to arc = M_PI, so front-half plus back-half is the whole
    circle and the test is always true.

    Only the defaulted pair is wrong. Passing an arc to both narrows each cone and leaves real side
    wedges, which is the fix, so a call with two arguments is deliberate and not reported.
    """
    out = []
    pattern = re.compile(
        r"isInFront\s*\((?P<front>[^;()]*(?:\([^()]*\)[^;()]*)*)\)\s*\|\|"
        r"\s*[\w>.\-]*isInBack\s*\((?P<back>[^;()]*(?:\([^()]*\)[^;()]*)*)\)"
    )
    for src in sources:
        for number, line in enumerate(src.lines, 1):
            match = pattern.search(line)
            if match and not ("," in match.group("front") and "," in match.group("back")):
                out.append(Finding("arc-always-true", src.rel, number,
                                   "isInFront() || isInBack() covers the whole circle - always true"))
    return out


def check_move_inside_zero(sources) -> list[Finding]:
    """MoveInside returns false only when the bot is already within `distance`, so at 0 it succeeds
    every tick, outranks combat and pins every melee on one coordinate."""
    out = []
    pattern = re.compile(r"\bMoveInside\s*\([^;]*,\s*0(?:\.0*f?)?\s*[,)]")
    for src in sources:
        for number, line in enumerate(src.lines, 1):
            if pattern.search(line):
                out.append(Finding("moveinside-zero", src.rel, number,
                                   "MoveInside(..., 0) never returns false and stacks the raid on one point"))
    return out


def check_assist_index(sources) -> list[Finding]:
    """ignoreDeadPlayers defaults to false, which deletes a role the moment its holder dies."""
    out = []
    pattern = re.compile(r"\bIsAssist(?:Tank|Heal|RangedDps)OfIndex\s*\(([^;]*?)\)")
    for src in sources:
        for number, line in enumerate(src.lines, 1):
            match = pattern.search(line)
            if match and match.group(1).count(",") < 2:
                out.append(Finding("assist-index-default", src.rel, number,
                                   "IsAssist*OfIndex without ignoreDeadPlayers: the role vanishes when "
                                   "its holder dies", error=False))
    return out


RAID_DIFFICULTY_OK = "pblint: raid-difficulty-ok"
RE_PLAYER_DIFFICULTY = re.compile(r"\bGet(?:Raid|Dungeon)Difficulty\s*\(\s*\)")


def check_raid_difficulty(sources) -> list[Finding]:
    """A player's own raid difficulty is the group's setting, not the instance's. A group left on 25
    Heroic entering a raid that has no heroic mode keeps reporting 25 Heroic while the map runs 25
    Normal, so a check against RAID_DIFFICULTY_25MAN_NORMAL reads as 10-man for the whole pull and
    nothing says so.

    Encounter and dungeon code only: a comment carrying `pblint: raid-difficulty-ok` on the line or
    the one above exempts it."""
    out = []
    for src in sources:
        if not re.match(r"src/Ai/(?:Raid|Dungeon)/", src.rel):
            continue

        raw = src.raw.splitlines()
        for number, line in enumerate(src.lines, 1):
            if not RE_PLAYER_DIFFICULTY.search(line):
                continue
            if any(1 <= n <= len(raw) and RAID_DIFFICULTY_OK in raw[n - 1] for n in (number - 1, number)):
                continue

            out.append(Finding("raid-difficulty", src.rel, number,
                               "GetRaidDifficulty is the group's setting, not the instance's: use "
                               "IsRaid25Man or GetRaidMapDifficulty from RaidDifficulty.h"))
    return out


def check_shared_base_cast(sources) -> list[Finding]:
    """A veto must dynamic_cast to the concrete redirect action. BuffOnMainTankAction is also paladin
    Beacon, shaman Earth Shield and druid Thorns - casting to it vetoes all of them."""
    out = []
    for src in sources:
        for number, line in enumerate(src.lines, 1):
            if "dynamic_cast<BuffOnMainTankAction" in line.replace(" ", ""):
                out.append(Finding("shared-base-cast", src.rel, number,
                                   "dynamic_cast to BuffOnMainTankAction also catches Beacon, Earth "
                                   "Shield and Thorns - cast to the concrete action", error=False))
    return out


class SpellDifficulty(NamedTuple):
    rows: dict[int, tuple[int, ...]]  # row id -> its distinct spell ids, in difficulty order
    row_of: dict[int, int]            # every member spell id -> its row id


def merge_spell_difficulty(dbc_rows, db_rows) -> SpellDifficulty:
    """The table GetSpellIdForDifficulty really reads, from rows of [row id, 4 difficulty ids].

    Same steps as the core: the DB overlays the DBC by row id, the DB winning (DBCDatabaseLoader),
    then a row is skipped unless its first two ids are set, and every id of what is left maps to its
    row (DBCStores.cpp). So the lookup resolves from any member, not only the 10-man base."""
    merged = {row[0]: tuple(row[1:]) for row in dbc_rows}
    merged.update({row[0]: tuple(row[1:]) for row in db_rows})

    rows: dict[int, tuple[int, ...]] = {}
    row_of: dict[int, int] = {}
    for row_id in sorted(merged):
        ids = merged[row_id]
        if len(ids) < 2 or ids[0] <= 0 or ids[1] <= 0:
            continue
        kept = tuple(dict.fromkeys(spell for spell in ids if spell > 0))
        if len(kept) < 2:
            continue
        rows[row_id] = kept
        # ascending row id, last write wins, same order the core fills its lookup map in
        for spell in kept:
            row_of[spell] = row_id
    return SpellDifficulty(rows, row_of)


def _cell(value: str) -> int:
    value = value.strip()
    return int(value) if value.lstrip("-").isdigit() else 0


def _world_db_rows() -> list[list[int]]:
    command = os.environ.get(
        "PB_MYSQL",
        "docker exec ac-database mysql -uroot -ppassword -N -B acore_world",
    )
    query = ("SELECT ID,DifficultySpellID_1,DifficultySpellID_2,DifficultySpellID_3,"
             "DifficultySpellID_4 FROM spelldifficulty_dbc")
    try:
        out = subprocess.run(shlex.split(command) + ["-e", query],
                             capture_output=True, text=True, timeout=60)
    except (OSError, subprocess.SubprocessError) as err:
        raise RuntimeError(f"could not reach the world DB ({err}); set PB_MYSQL") from err
    if out.returncode != 0:
        raise RuntimeError(f"world DB query failed: {out.stderr.strip() or out.stdout.strip()}")
    rows = [[_cell(c) for c in line.split("\t")] for line in out.stdout.splitlines() if line.strip()]
    if not rows:
        raise RuntimeError("world DB returned no spelldifficulty_dbc rows; set PB_MYSQL")
    return rows


def _client_csv_rows() -> list[list[int]]:
    path = pathlib.Path(os.environ.get("PB_SPELL_DIFFICULTY_CSV") or REPO.parents[1] / "modules" /
                        "mod-spell-tweaks" / "data" / "dbc-reference" /
                        "spelldifficulty.reference.csv")
    try:
        with path.open(newline="", encoding="utf-8") as handle:
            rows = [[_cell(c) for c in record] for record in csv.reader(handle)
                    if record and record[0].strip().isdigit()]
    except OSError as err:
        raise RuntimeError(f"could not read the client spell difficulty CSV ({err}); "
                           f"set PB_SPELL_DIFFICULTY_CSV") from err
    if not rows:
        raise RuntimeError(f"{path} holds no rows; set PB_SPELL_DIFFICULTY_CSV")
    return rows


def spell_difficulty_table() -> SpellDifficulty:
    """World DB spelldifficulty_dbc merged over the client SpellDifficulty.dbc, as the core loads it.

    Neither source is enough alone: they share no row. The DB's 604 are keyed by base spell id and
    hold Mimiron's Plasma Blast 62997 -> 64529 and Valithria's Emerald Vigor 70873 -> 71941; the
    client's 581 (mod-spell-tweaks' reference CSV) keep their DBC ids and hold every ToC combat remap
    and the rest of ICC's. Either one alone reads the other's remaps as "none", so a missing source is
    an error, never a one-source sweep."""
    return merge_spell_difficulty(_client_csv_rows(), _world_db_rows())


# Creature entries, gameobjects, items and map ids share the numeric range with spell ids, and a few
# collide with a real spell difficulty row: NPC_ICEHOWL is 34797, which is also a remapped spell.
NOT_A_SPELL = re.compile(
    r"(?i)(npc|entr(?:y|ies)|creature|gameobject|go_|item|map|area|zone|faction|quest)")

SPELL_DIFFICULTY_OK = "pblint: spell-difficulty-ok"

# 4-6 digits standing alone, so the integer part of a float coordinate is not an id.
RE_ID_LITERAL = re.compile(r"(?<![\w.])(\d{4,6})(?![\w.])")
RE_NAMED_ID = re.compile(r"\b([A-Za-z_]\w{3,})\s*=\s*(\d{4,6})(?![\w.])")
RE_REMAP_CALL = re.compile(r"\bGetSpellIdForDifficulty\s*\(")
RE_REMAP_TOKEN = re.compile(r"[A-Za-z_]\w*|(?<![\w.])\d{4,6}(?![\w.])")
RE_BRACE_INIT = re.compile(r"\b([A-Za-z_]\w*)\s*(\[[^\]\n]*\]\s*)?(=\s*)?\{")
RE_WORD_BEFORE = re.compile(r"(\w+|[>*&])\s+$")
NOT_A_DECLARED_NAME = {"namespace", "struct", "class", "enum", "union", "else", "do", "try",
                       "return", "const", "override", "final", "noexcept", "mutable"}
NOT_A_DECLARATION = {"namespace", "struct", "class", "enum", "union", "public", "protected",
                     "private", "virtual", "return", "new", "throw"}


def brace_initializers(text: str) -> list[tuple[int, int, str]]:
    """(open, close, name) of every `name = {...}`, `name[] = {...}` and `Type name{...}`, so a
    literal in a list takes the list's name. Class, enum and namespace bodies are not lists."""
    spans = []
    for match in RE_BRACE_INIT.finditer(text):
        name = match.group(1)
        if name in NOT_A_DECLARED_NAME:
            continue
        if not (match.group(2) or match.group(3)):
            before = RE_WORD_BEFORE.search(text, max(0, match.start() - 64), match.start())
            if not before or before.group(1) in NOT_A_DECLARATION:
                continue
        start = match.end() - 1
        depth = 0
        for end in range(start, len(text)):
            if text[end] == "{":
                depth += 1
            elif text[end] == "}":
                depth -= 1
                if depth == 0:
                    spans.append((start, end, name))
                    break
    return spans


def remap_arguments(text: str) -> set[str]:
    """Every identifier and id literal in the first argument of each GetSpellIdForDifficulty call,
    read up to the top-level comma, so `ToCSpells::SPELL_X` and `static_cast<uint32>(SPELL_X)`
    count as much as a bare `SPELL_X`."""
    tokens: set[str] = set()
    for match in RE_REMAP_CALL.finditer(text):
        depth = 0
        end = match.end()
        while end < len(text):
            char = text[end]
            if char in "([{":
                depth += 1
            elif char in ")]}":
                if depth == 0:
                    break
                depth -= 1
            elif char == "," and depth == 0:
                break
            end += 1
        tokens.update(RE_REMAP_TOKEN.findall(text, match.end(), end))
    return tokens


def check_spell_difficulty(sources, table: SpellDifficulty) -> list[Finding]:
    """A raid handling only some difficulties of a remapped spell. The rule is built on the wrong id
    half the time it matters, and a clean lookup on one id proves nothing about the others.

    Works per row, within one raid directory: a row is reported once, at its first referenced
    member, when some of its ids appear nowhere and no referenced member is handled. Handled means
    the constant or literal sits in the first argument of a GetSpellIdForDifficulty call, the
    constant is declared and never used, its name (or its brace list's name) says it is not a
    spell, or a comment on its line or the one above carries `pblint: spell-difficulty-ok`."""
    out = []
    by_raid: dict[str, list[Source]] = defaultdict(list)
    for src in sources:
        match = re.match(r"src/Ai/Raid/([^/]+)/", src.rel)
        if match:
            by_raid[match.group(1)].append(src)

    for raid, files in sorted(by_raid.items()):
        # literal -> every (file, line, enclosing brace list name) it appears at
        occurrences: dict[int, list[tuple[Source, int, str | None]]] = defaultdict(list)
        declared: dict[int, list[str]] = defaultdict(list)
        remapped: set[str] = set()
        used: set[str] = set()

        for src in files:
            text = "\n".join(src.lines)
            line_starts = [0] + [i + 1 for i, char in enumerate(text) if char == "\n"]
            spans = brace_initializers(text)
            for match in RE_NAMED_ID.finditer(text):
                if match.group(1) not in declared[int(match.group(2))]:
                    declared[int(match.group(2))].append(match.group(1))
            remapped |= remap_arguments(text)
            for match in re.finditer(r"\b([A-Za-z_]\w{3,})\b(?!\s*=\s*\d)", text):
                used.add(match.group(1))
            for match in RE_ID_LITERAL.finditer(text):
                pos = match.start()
                holders = [s for s in spans if s[0] < pos < s[1]]
                holder = max(holders)[2] if holders else None
                number = bisect.bisect_right(line_starts, pos)
                occurrences[int(match.group(1))].append((src, number, holder))

        def marked(src: Source, number: int) -> bool:
            raw = src.raw.splitlines()
            return any(1 <= n <= len(raw) and SPELL_DIFFICULTY_OK in raw[n - 1]
                       and SPELL_DIFFICULTY_OK not in src.lines[n - 1]
                       for n in (number - 1, number))

        def handled(spell: int) -> bool:
            names = declared.get(spell, [])
            if str(spell) in remapped or any(name in remapped for name in names):
                return True
            if names and not any(name in used for name in names):
                return True
            holders = [holder for _, _, holder in occurrences[spell] if holder]
            if any(NOT_A_SPELL.search(name) for name in names + holders):
                return True
            return any(marked(src, number) for src, number, _ in occurrences[spell])

        referenced: dict[int, list[int]] = defaultdict(list)
        for spell in occurrences:
            if spell in table.row_of:
                referenced[table.row_of[spell]].append(spell)

        for row_id, members in sorted(referenced.items()):
            ids = table.rows[row_id]
            missing = [spell for spell in ids if spell not in occurrences]
            if not missing or any(handled(spell) for spell in members):
                continue

            first = min(members, key=lambda s: (occurrences[s][0][0].rel, occurrences[s][0][1]))
            src, number, holder = occurrences[first][0]
            name = (declared.get(first) or [holder])[0]
            label = f"{name} ({first})" if name else str(first)
            out.append(Finding("spell-difficulty", src.rel, number,
                               f"{label} is in spell difficulty row {row_id} "
                               f"({'/'.join(str(s) for s in ids)}); {raid} never references "
                               f"{', '.join(str(s) for s in missing)} and passes no member through "
                               f"GetSpellIdForDifficulty, so the rule may run on one difficulty only",
                               error=False))
    return out


SHAPE_RAIDS = ("Uld", "ToC", "ICC", "OS", "RS", "Naxx")
SIZE_WARN = 1500
SIZE_FAIL = 3000
BASE_REV = "HEAD"

RE_GUARD_IFNDEF = re.compile(r"^\s*#\s*ifndef\s+(\w+)\s*$")
RE_GUARD_DEFINE = re.compile(r"^\s*#\s*define\s+(\w+)\s*$")
RE_STATE_WRITE_INCLUDE = re.compile(r'^\s*#\s*include\s*"(\w+)StateWrite\.h"')
RE_NAMESPACE_HEAD = re.compile(r"\bnamespace\s*([\w:]*)\s*$")
RE_TYPE_HEAD = re.compile(r"\b(?:class|struct|union|enum)\b")
RE_LITERAL = re.compile(r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'')
RE_MUTABLE = re.compile(r"\bmutable\b")
RE_PATH_INCLUDE = re.compile(r'^\s*#\s*include\s*"[^"]*/[^"]*"')


def raid_layout_parts(rel: str) -> list[str] | None:
    parts = rel.split("/")
    if len(parts) >= 5 and parts[:3] == ["src", "Ai", "Raid"] and parts[3] in SHAPE_RAIDS:
        return parts[3:]
    return None


BRAIN_PREFIXES = ("UldEncounter_", "ToCHelpers_", "ICCHelpers_")


@functools.lru_cache(maxsize=None)
def _split_folder(raid: str, folder: str) -> bool:
    path = SRC / "Ai" / "Raid" / raid / folder
    return (folder not in ("Shared", "RaidWide") and path.is_dir()
            and not any(file.name.startswith(BRAIN_PREFIXES) for file in path.rglob("*")))


@functools.lru_cache(maxsize=None)
def definition_stems(raid: str, folder: str) -> tuple[str, ...]:
    return tuple(sorted(path.name.removesuffix("Definition.cpp")
                        for path in (SRC / "Ai" / "Raid" / raid / folder).rglob("*Definition.cpp")))


LAYOUT_ROLES = (("State", ("State", "StateWrite", "Tick")), ("Classes", ("Actions", "Triggers", "Multipliers")))


def boss_layout_path(raid: str, folder: str, file_name: str) -> str:
    name = file_name.rsplit(".", 1)[0]
    stems = [stem for stem in definition_stems(raid, folder) if stem != folder and name.startswith(stem)]
    parts = [max(stems, key=len)] if stems else []
    if name != folder and not name.endswith("Definition"):
        parts.append(next((role for role, endings in LAYOUT_ROLES if name.endswith(endings)), "Jobs"))
    return "/".join([*parts, file_name])


def shaped_folder(rel: str) -> str | None:
    parts = raid_layout_parts(rel)
    if parts and len(parts) >= 3 and _split_folder(parts[0], parts[1]):
        return parts[1]
    return None


def _base_paths_named(name: str) -> list[str]:
    listed = subprocess.run(["git", "-C", str(REPO), "ls-tree", "-r", "--name-only", BASE_REV, "--", "src/Ai/Raid"],
                            capture_output=True, text=True)
    return [path for path in listed.stdout.splitlines() if path.rsplit("/", 1)[-1] == name]


def base_line_count(rel: str) -> int:
    for path in (rel, *_base_paths_named(rel.rsplit("/", 1)[-1])):
        shown = subprocess.run(["git", "-C", str(REPO), "show", f"{BASE_REV}:{path}"], capture_output=True)
        if shown.returncode == 0:
            return len(shown.stdout.decode("utf-8", "replace").splitlines())
    return 0


def check_file_size(sources) -> list[Finding]:
    out = []
    for src in sources:
        if raid_layout_parts(src.rel) is None:
            continue
        lines = len(src.raw.splitlines())
        if lines <= SIZE_WARN:
            continue
        if lines > SIZE_FAIL:
            before = base_line_count(src.rel)
            if lines > before:
                out.append(Finding("file-size", src.rel, 1,
                                   f"{lines} lines, up from {before} at {BASE_REV}: a file over {SIZE_FAIL} "
                                   f"lines may not grow, split it by job first"))
                continue
        out.append(Finding("file-size", src.rel, 1, f"{lines} lines, over {SIZE_WARN}: split it by job",
                           error=False))
    return out


def check_include_guards(sources) -> list[Finding]:
    owners: dict[str, list[Source]] = defaultdict(list)
    for src in sources:
        if src.path.suffix not in (".h", ".hpp"):
            continue
        lines = src.raw.splitlines()
        for number, line in enumerate(lines):
            opened = RE_GUARD_IFNDEF.match(line)
            if opened:
                defined = RE_GUARD_DEFINE.match(lines[number + 1]) if number + 1 < len(lines) else None
                if defined and defined.group(1) == opened.group(1):
                    owners[opened.group(1)].append(src)
                break
    out = []
    for guard, holders in owners.items():
        if len(holders) > 1:
            for src in holders:
                others = ", ".join(other.rel for other in holders if other is not src)
                out.append(Finding("include-guard", src.rel, 1,
                                   f"include guard {guard} is also {others}'s: whichever is included second "
                                   f"is skipped"))
    return out


def outside_headers() -> dict[str, str]:
    core = REPO.parent.parent
    roots = []
    if (core / "src" / "server").is_dir() and (core / "src" / "common").is_dir():
        roots.append(core / "src")
    if REPO.parent.name == "modules":
        roots += [p / "src" for p in REPO.parent.iterdir() if p.is_dir() and p != REPO]
    out: dict[str, str] = {}
    for root in roots:
        if root.is_dir():
            for path in root.rglob("*"):
                if path.suffix in (".h", ".hpp"):
                    out.setdefault(path.name.lower(), path.relative_to(core).as_posix())
    return out


def check_file_names(sources) -> list[Finding]:
    by_name: dict[str, list[Source]] = defaultdict(list)
    for src in sources:
        by_name[src.path.name.lower()].append(src)
    out = []
    for holders in by_name.values():
        if len(holders) > 1:
            for src in holders:
                others = ", ".join(other.rel for other in holders if other is not src)
                out.append(Finding("file-name", src.rel, 1,
                                   f"{src.path.name} is also {others}: includes are bare names, so either may "
                                   f"be picked"))
    outside = outside_headers()
    for src in sources:
        if src.path.suffix in (".h", ".hpp") and src.path.name.lower() in outside:
            out.append(Finding("file-name", src.rel, 1,
                               f"{src.path.name} is also {outside[src.path.name.lower()]}: includes are bare "
                               f"names, so either may be picked"))
    return out


def check_state_write(sources) -> list[Finding]:
    out = []
    for src in sources:
        for number, line in enumerate(src.lines, 1):
            included = RE_STATE_WRITE_INCLUDE.match(line)
            if not included:
                continue
            prefix, name = included.group(1), src.path.name
            if name in (f"{prefix}State.cpp", f"{prefix}StateWrite.h") or (
                    name.startswith(f"{prefix}Tick") and name.endswith(".cpp")):
                continue
            out.append(Finding("state-write", src.rel, number,
                               f"{prefix}StateWrite.h is for {prefix}State.cpp and {prefix}Tick*.cpp only: "
                               f"read state through the const accessor, write it through a named setter"))
    return out


def scope_text(src: Source) -> str:
    kept = ["" if line.lstrip().startswith("#") else line for line in src.lines]
    return RE_LITERAL.sub('""', "\n".join(kept))


def function_name(head: str) -> str | None:
    depth = 0
    for i, ch in enumerate(head):
        if ch == "<":
            depth += 1
        elif ch == ">":
            depth -= 1
        elif ch == "=" and depth == 0:
            return None
        elif ch == "(" and depth <= 0:
            match = re.search(r"(::)?\s*(~?\w+)\s*$", head[:i])
            if not match or match.group(1) or match.group(2) == "operator":
                return None
            return match.group(2)
    return None


BUILTIN_TYPE_WORDS = {"bool", "char", "double", "float", "int", "long", "short", "signed", "unsigned", "void"}


def split_top_level(text: str) -> list[str]:
    parts, depth, start = [], 0, 0
    for i, ch in enumerate(text):
        if ch in "<([{":
            depth += 1
        elif ch in ">)]}":
            depth -= 1
        elif ch == "," and depth == 0:
            parts.append(text[start:i])
            start = i + 1
    parts.append(text[start:])
    return [part for part in parts if part.strip()]


def parameter_type(param: str) -> str:
    param = re.sub(r"\s+", " ", param.split("=", 1)[0]).strip()
    named = re.match(r"^(.*[\w*&>\]])\s*\b([A-Za-z_]\w*)$", param)
    if named and re.search(r"[A-Za-z_]", named.group(1)) and named.group(2) not in BUILTIN_TYPE_WORDS:
        param = named.group(1)
    return re.sub(r"\s*([*&<>,:()])\s*", r"\1", param).strip()


def parameter_types(head: str) -> tuple[str, ...]:
    opened = head.find("(")
    depth = 0
    for i in range(opened, len(head)):
        depth += {"(": 1, ")": -1}.get(head[i], 0)
        if depth == 0:
            return tuple(parameter_type(p) for p in split_top_level(head[opened + 1:i]))
    return ()


class NamespaceFunction(NamedTuple):
    line: int
    namespaces: tuple[str, ...]
    name: str
    params: tuple[str, ...]
    internal: bool


@functools.lru_cache(maxsize=None)
def namespace_functions(src: Source) -> list[NamespaceFunction]:
    text = scope_text(src)
    starts = [0] + [i + 1 for i, ch in enumerate(text) if ch == "\n"]
    stack: list[tuple[str, str]] = []
    head_start = 0
    out = []
    for i, ch in enumerate(text):
        if ch == ";":
            head_start = i + 1
        elif ch == "}":
            if stack:
                stack.pop()
            head_start = i + 1
        elif ch == "{":
            head = text[head_start:i]
            namespace = RE_NAMESPACE_HEAD.search(head)
            at_namespace_scope = all(kind == "namespace" for kind, _ in stack)
            if namespace:
                stack.append(("namespace", namespace.group(1)))
            elif at_namespace_scope and not RE_TYPE_HEAD.search(head):
                name = function_name(head)
                if name:
                    internal = bool(re.search(r"\bstatic\b", head)) or any(not ns for _, ns in stack)
                    out.append(NamespaceFunction(bisect.bisect_right(starts, i), tuple(ns for _, ns in stack),
                                                 name, parameter_types(head), internal))
                stack.append(("block", ""))
            else:
                stack.append(("block", ""))
            head_start = i + 1
    return out


@functools.lru_cache(maxsize=None)
def folder_names(raid: str, folder: str) -> tuple[str, ...]:
    return (folder, *(stem for stem in definition_stems(raid, folder) if stem and folder not in stem))


def free_functions_outside(src: Source, names: tuple[str, ...]) -> list[tuple[int, str]]:
    return [(fn.line, fn.name) for fn in namespace_functions(src)
            if not fn.internal and not any(n in ns for ns in fn.namespaces for n in names)
            and not any(n in fn.name for n in names)]


def check_boss_shape(sources) -> list[Finding]:
    out = []
    defined: dict[tuple, list[tuple[Source, int]]] = defaultdict(list)
    for src in sources:
        folder = shaped_folder(src.rel)
        if not folder:
            continue
        for fn in namespace_functions(src):
            if not fn.internal:
                defined[(folder, fn.namespaces, fn.name, fn.params)].append((src, fn.line))
        names = folder_names(raid_layout_parts(src.rel)[0], folder)
        for number, name in free_functions_outside(src, names):
            out.append(Finding("boss-namespace", src.rel, number,
                               f"{name} has external linkage, no {' or '.join(names)} in its name and no "
                               f"namespace naming it: another boss's helper of the same name collides at link "
                               f"time"))
        for number, line in enumerate(src.lines, 1):
            for found in RE_MUTABLE.finditer(line):
                before, after = line[:found.start()].rstrip(), line[found.end():].lstrip()
                if before.endswith(")") and (after.startswith(("{", "->", "noexcept")) or not after):
                    continue
                out.append(Finding("boss-shape", src.rel, number,
                                   "mutable in a boss folder: a reader must not write state"))
            if "const_cast" in line:
                out.append(Finding("boss-shape", src.rel, number,
                                   "const_cast in a boss folder: a reader must not write state"))
    for (_, _, name, _), sites in defined.items():
        if len(sites) > 1:
            for src, line in sites:
                others = ", ".join(f"{other.rel}:{other_line}" for other, other_line in sites if other is not src
                                   or other_line != line)
                out.append(Finding("boss-namespace", src.rel, line,
                                   f"{name} is defined again at {others} in the same namespace: the link fails"))
    return out


def check_boss_layout(sources) -> list[Finding]:
    out = []
    for src in sources:
        parts = raid_layout_parts(src.rel)
        if not parts:
            continue
        folder = shaped_folder(src.rel)
        if folder:
            want = boss_layout_path(parts[0], folder, src.path.name)
            if "/".join(parts[2:]) != want:
                out.append(Finding("boss-layout", src.rel, 1,
                                   f"belongs at src/Ai/Raid/{parts[0]}/{folder}/{want}: a boss folder groups its "
                                   f"files by stem, then State/, Classes/ and Jobs/"))
        for number, line in enumerate(src.lines, 1):
            if RE_PATH_INCLUDE.match(line):
                out.append(Finding("boss-layout", src.rel, number,
                                   "include with a path: raid includes are bare names, and a subfolder name like "
                                   "State/ exists in every boss folder"))
    return out


CHECKS = {
    "unresolved": (check_unresolved, True),
    "orphan-creators": (check_orphan_creators, True),
    "definition-rows": (check_definition_rows, True),
    "ctor-name": (check_ctor_name, True),
    "strategy-activation": (check_strategy_activation, True),
    "raid-sites": (check_raid_sites, True),
    "trigger-interval": (check_trigger_interval, False),
    "arc-defaults": (check_arc_defaults, False),
    "move-inside-zero": (check_move_inside_zero, False),
    "assist-index": (check_assist_index, False),
    "raid-difficulty": (check_raid_difficulty, False),
    "shared-base-cast": (check_shared_base_cast, False),
    "file-size": (check_file_size, False),
    "include-guard": (check_include_guards, False),
    "file-name": (check_file_names, False),
    "state-write": (check_state_write, False),
    "boss-shape": (check_boss_shape, False),
    "boss-layout": (check_boss_layout, False),
}


CONFIG_DIST = "conf/playerbots.conf.dist"

NEW_ONLY = {
    "instant-cast-read": silent.check_instant_cast_read,
    "aura-without-effect": silent.check_aura_without_effect,
    "has-spell-talent": silent.check_has_spell_talent,
    "autorepeat-cast-gate": silent.check_autorepeat_cast_gate,
    "cast-target-pointer": silent.check_cast_target_pointer,
    "raid-icon": silent.check_raid_icon,
    "sibling-strategies": silent.check_sibling_strategies,
    "script-registration": silent.check_script_registration,
    "spell-name": silent.check_spell_name,
    "spell-const": silent.check_spell_const,
    "config-option": silent.check_config,
    "bot-text": silent.check_bot_text,
    "include-order": includes.check_include_order,
    "private-member": naming.check_private_member,
}
NEEDS_SPELLS = {"instant-cast-read", "aura-without-effect", "has-spell-talent", "spell-name", "spell-const"}


def base_blobs(paths: list[str]) -> dict[str, str]:
    """Each path's text at BASE_REV, in one git call; a path missing there is left out."""
    asked = "".join(f"{BASE_REV}:{path}\n" for path in paths).encode()
    got = subprocess.run(["git", "-C", str(REPO), "cat-file", "--batch"], input=asked, capture_output=True).stdout
    out, at = {}, 0
    for path in paths:
        end = got.find(b"\n", at)
        if end < 0:
            break
        head = got[at:end].split()
        at = end + 1
        if len(head) == 3 and head[1] == b"blob":
            size = int(head[2])
            out[path] = got[at:at + size].decode("utf-8", "replace")
            at += size + 1
    return out


def moved_from(rels: set[str]) -> dict[str, str]:
    renamed = subprocess.run(["git", "-C", str(REPO), "diff", "-M", "--name-status", "--diff-filter=R", BASE_REV, "--",
                              "src"], capture_output=True, text=True).stdout
    rows = [line.split("\t") for line in renamed.splitlines()]
    return {new: old for _, old, new in rows if new in rels}


def check_new_only(world, scope, only: set[str] | None = None) -> list[Finding]:
    """Findings that BASE_REV already had come back as warnings, so old code never blocks a change to its file."""
    core = REPO.parents[1]
    names = [name for name in NEW_ONLY if not only or name in only]
    try:
        spells = spelldata.load(core) if NEEDS_SPELLS & set(names) else None
    except OSError as err:
        print(f"spell checks skipped, no spell data: {err}", file=sys.stderr)
        spells, names = None, [name for name in names if name not in NEEDS_SPELLS]
    facts = silent.World(world, spells, core)
    dist_path = REPO / CONFIG_DIST
    dist = dist_path.read_text(encoding="utf-8", errors="replace") if dist_path.is_file() else ""
    sql_dir = REPO / "data" / "sql" / "playerbots"
    sql = "\n".join(path.read_text(encoding="utf-8", errors="replace") for path in sorted(sql_dir.rglob("*.sql"))
                    if "text" in path.name) if "bot-text" in names else ""
    extra = {"config-option": (dist,), "bot-text": (sql,)}

    def run(name, sources, more=()):
        return NEW_ONLY[name](sources, facts, *(more or extra.get(name, ())))

    whole = scope is None or CONFIG_DIST in scope
    mine = world if scope is None else [src for src in world if src.rel in scope]
    found = {name: run(name, world if whole and name == "config-option" else mine) for name in names}
    rels = {finding.rel for findings in found.values() for finding in findings}
    if not rels:
        return []

    was_at = moved_from(rels)
    texts = base_blobs([CONFIG_DIST, *sorted(was_at.get(rel, rel) for rel in rels)])
    old_dist = texts.pop(CONFIG_DIST, dist)
    old = {rel: Source(REPO / rel, texts[was_at.get(rel, rel)]) for rel in rels if was_at.get(rel, rel) in texts}
    out = []
    for name, findings in found.items():
        before, known = Counter(), set()
        if findings:
            sources = [old[rel] for rel in sorted({finding.rel for finding in findings}) if rel in old]
            had = run(name, sources, (old_dist,) if name == "config-option" else ())
            before.update((finding.rel, finding.key) for finding in had)
            known.update((finding.rel, finding.message) for finding in had)
        for finding in sorted(findings, key=lambda f: (f.rel, f.message) not in known):
            key = (finding.rel, finding.key)
            finding.error = before[key] <= 0
            before[key] -= 1
            out.append(finding)
    return out


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("paths", nargs="*", type=pathlib.Path,
                        help="files or directories to check (default: the whole src tree)")
    parser.add_argument("--warnings", action="store_true", help="also print advisory findings")
    known = sorted([*CHECKS, *NEW_ONLY, "core-id"])
    parser.add_argument("--only", metavar="CHECK[,...]", help=f"any of: {', '.join(known)}")
    parser.add_argument("--spell-difficulty", action="store_true",
                        help="also sweep raid spell ids against spelldifficulty_dbc merged over "
                             "the client SpellDifficulty CSV (needs the DB; override the mysql "
                             "command with PB_MYSQL, the CSV path with PB_SPELL_DIFFICULTY_CSV)")
    parser.add_argument("--base", default="HEAD", metavar="REV",
                        help="revision a change is compared with: a file over the size limit may not have grown since, "
                             "and the checks for silent mistakes fail only on what it did not have (default: HEAD)")
    parser.add_argument("--repo", type=pathlib.Path, metavar="DIR",
                        help="the mod-playerbots checkout to check (default: the one this file is in)")
    args = parser.parse_args()

    global BASE_REV, REPO, SRC
    BASE_REV = args.base
    if args.repo:
        REPO = args.repo.resolve()
        SRC = REPO / "src"

    only = set(args.only.split(",")) if args.only else set()
    if only - set(known):
        print(f"unknown check {', '.join(sorted(only - set(known)))}; known: {', '.join(known)}", file=sys.stderr)
        return 2

    # The name checks need every context in the module, not only the paths under review: a raid node
    # resolves against creators registered in Ai/Base. Narrowing happens when findings are reported.
    world = collect([SRC])
    scope = {src.rel for src in collect(args.paths)} if args.paths else None
    reg = registry(world) if not only or only & set(CHECKS) else None

    findings: list[Finding] = []
    for name, (func, needs_creators) in CHECKS.items():
        if only and name not in only:
            continue
        findings += func(world, reg) if needs_creators else func(world)

    if args.spell_difficulty and not only:
        try:
            findings += check_spell_difficulty(world, spell_difficulty_table())
        except RuntimeError as err:
            print(f"spell-difficulty: {err}", file=sys.stderr)
            return 2

    if scope is not None:
        findings = [f for f in findings if f.rel in scope]
    if not only or only & set(NEW_ONLY):
        findings += check_new_only(world, scope, only)
    if not only or "core-id" in only:
        findings += silent.check_core_ids(world if scope is None else [src for src in world if src.rel in scope],
                                          silent.World([], None, REPO.parents[1]))

    errors = [f for f in findings if f.error]
    warnings = [f for f in findings if not f.error]

    for finding in sorted(errors, key=lambda f: (f.rel, f.line)):
        print(finding)
    if args.warnings:
        for finding in sorted(warnings, key=lambda f: (f.rel, f.line)):
            print(finding)

    shown = len(errors) + (len(warnings) if args.warnings else 0)
    hidden = 0 if args.warnings else len(warnings)
    summary = f"\n{len(errors)} error(s)"
    summary += f", {len(warnings)} warning(s)" + (" (--warnings to show)" if hidden else "")
    print(summary if shown or warnings else "\nclean")

    return 1 if errors else 0


if __name__ == "__main__":
    sys.exit(main())
