from __future__ import annotations

import dataclasses
import pathlib
import re

KEYWORDS = {"if", "for", "while", "switch", "return", "catch", "sizeof", "else", "do", "case", "new", "delete"}
NAMED_PREFIXES = ("SPELL", "NPC", "GO", "EVENT", "PHASE", "DATA", "ACTION", "POINT")

TYPE_DECL = re.compile(r"^\s*(?:template\s*<[^>]*>\s*)?(?:class|struct)\s+(\w+)\b(?!\s*;)")
FUNC_DECL = re.compile(
    r"^\s*(?:[\w:<>,\*&~]+\s+)*?(~?\w+)\s*\([^;{}]*\)\s*(?:const\s*)?(?:override\s*)?(?:final\s*)?"
    r"(?:->\s*[\w:<>]+\s*)?(?:\{.*)?$")
CASE_LABEL = re.compile(r"\bcase\s+([A-Za-z_][\w:]*|-?\d+)\s*:(?!:)")
ENUM_VALUE = re.compile(r"\b((?:" + "|".join(NAMED_PREFIXES) + r")_\w+)\s*=\s*(-?\d+)\b")
DEFINE_VALUE = re.compile(r"^\s*#\s*define\s+((?:" + "|".join(NAMED_PREFIXES) + r")_\w+)\s+(-?\d+)\b", re.M)
INCLUDE = re.compile(r'^\s*#\s*include\s+"([^"]+)"', re.M)

SCHEDULE = re.compile(r"\b(?:ScheduleEvent|RescheduleEvent)\s*\(")
EVENT_REPEAT = re.compile(r"\bevents\.Repeat\s*\(")
TASK_SCHEDULE = re.compile(r"\.Schedule\s*\(")
TASK_REPEAT = re.compile(r"\b\w+\.Repeat\s*\(")
DELAYED = re.compile(r"\b(?:AddEventAtOffset|AddEvent)\s*\(")
CAST = re.compile(r"\b(DoCast\w*|CastSpell|CastCustomSpell|DoCastToAllHostilePlayers)\s*\(")
SELECT = re.compile(r"\b(SelectTarget(?:List)?|SelectTargetFromPlayerList)\s*\(")
SELECTOR_CLASS = re.compile(r"\b(\w*TargetSelector|\w*Selector)\b")
HEALTH = re.compile(r"\b(HealthBelowPct(?:Damaged)?|HealthAbovePct(?:Healed)?)\s*\(\s*([^,)]+)")
HEALTH_COMPARE = re.compile(r"\bGetHealthPct\s*\(\s*\)\s*(<=|>=|<|>)\s*([\d.]+)")
SUMMON = re.compile(r"\b(SummonCreature|DoSummon|DoSpawnCreature|SummonCreatureGroup|SummonGameObject)\s*\(")
PHASE = re.compile(r"\b(?:events\.)?SetPhase\s*\(")
BOUNDARY = re.compile(r"\bSetBoundary\s*\(")
COMBAT_MOVE = re.compile(r"\bSetCombatMovement\s*\(")
UNIT_STATE = re.compile(r"\b(ModifyAuraState|ApplySpellImmune|SetImmuneTo\w+|SetUnitFlag\w*|RemoveUnitFlag\w*|"
                        r"SetControlled|SetDisableGravity|SetCanFly|SetHover)\s*\(")
RAID_MODE = re.compile(r"\bRAID_MODE\s*(?:<[^>]*>)?\s*\(")
ROOM_TEST = re.compile(r"\b(GetExactDist\w*|GetDistance\w*|GetPosition[XYZ]|IsWithinDist\w*|IsInBoundary|CheckBoundary)\b")
REGISTER = re.compile(r"\b(RegisterSpellScript|RegisterSpellAndAuraScriptPair|RegisterCreatureAI|"
                      r"RegisterSpellScriptWithArgs|RegisterCreatureAIWithFactory)\s*\(\s*(\w+)")
LOADER = re.compile(r"\bnew\s+(\w+)\s*\(\s*\)")
CHRONO = re.compile(r"^(\d+(?:\.\d+)?)(ms|s|min|h)$")
TIME_LIKE = re.compile(r"\d+(?:ms|s|min|h)\b|\brandtime\b|\burand\b|\bMilliseconds\b|\bSeconds\b|\bMinutes\b")
SPELL_TOKEN = re.compile(r"\bSPELL_\w+\b|\b\d{4,6}\b")
ROOM_FUNCTIONS = {"CanAIAttack", "CheckInRoom", "IsInRoom"}
DIFFICULTY_TEST = re.compile(r"\b(?:IsHeroic\w*|Is25Man\w*|Is10Man\w*|GetDifficulty|GetSpawnMode|"
                             r"\w*DIFFICULTY_\w+)\b")
IF_HEAD = re.compile(r"^\s*\}?\s*(?:else\s+)?if\s*\(")
ELSE_HEAD = re.compile(r"^\s*\}?\s*else\s*$")


@dataclasses.dataclass
class Item:
    scope: str
    function: str
    case: str
    kind: str
    text: str
    line: int
    event: str = ""
    times: tuple = ()
    spells: tuple = ()
    guard: str = ""

    @property
    def where(self) -> str:
        return f"{self.function} / {self.case}" if self.case else self.function

    @property
    def guarded(self) -> str:
        return f" [{self.guard}]" if self.guard else ""


@dataclasses.dataclass
class Script:
    path: pathlib.Path
    items: list
    names: dict
    raw: list
    code: list

    def used(self, prefix: str) -> dict[int, str]:
        tokens = set(re.findall(rf"\b{prefix}_\w+\b", "\n".join(self.code)))
        found: dict[int, str] = {}
        for name in sorted(tokens):
            value = self.names.get(name)
            if value is not None and value > 0:
                found.setdefault(value, name)
        return found


def case_events(case: str) -> set[str]:
    return set(re.findall(r"[A-Za-z_][\w:]*|-?\d+", case))


def strip_code(text: str) -> str:
    out: list[str] = []
    i, n = 0, len(text)
    while i < n:
        char = text[i]
        nxt = text[i + 1] if i + 1 < n else ""
        if char == "/" and nxt == "/":
            stop = text.find("\n", i)
            stop = n if stop < 0 else stop
            out.append(" " * (stop - i))
            i = stop
        elif char == "/" and nxt == "*":
            stop = text.find("*/", i + 2)
            stop = n if stop < 0 else stop + 2
            out.append("".join("\n" if c == "\n" else " " for c in text[i:stop]))
            i = stop
        elif char in "\"'":
            j = i + 1
            while j < n and text[j] != char and text[j] != "\n":
                j += 2 if text[j] == "\\" else 1
            j = min(j, n)
            closed = j < n and text[j] == char
            out.append(char + " " * (j - i - 1) + (char if closed else ""))
            i = j + 1 if closed else j
        else:
            out.append(char)
            i += 1
    return "".join(out)


def call_args(code_lines: list[str], index: int, start: int) -> tuple[list[str], str]:
    text = code_lines[index][start:]
    depth, j, extra = 0, 0, index
    while True:
        while j < len(text):
            char = text[j]
            if char in "([{":
                depth += 1
            elif char in ")]}":
                depth -= 1
                if depth == 0:
                    inner = text[1:j]
                    return split_top(inner), inner
            j += 1
        extra += 1
        if extra >= len(code_lines) or extra > index + 6:
            return [], text
        text += " " + code_lines[extra].strip()


def split_top(text: str) -> list[str]:
    parts, depth, current = [], 0, []
    for char in text:
        if char in "([{":
            depth += 1
        elif char in ")]}":
            depth -= 1
        if char == "," and depth == 0:
            parts.append("".join(current).strip())
            current = []
        else:
            current.append(char)
    if "".join(current).strip():
        parts.append("".join(current).strip())
    return parts


def time_args(args: list[str], first_is_time: bool) -> tuple:
    out = []
    for index, arg in enumerate(args):
        if arg.lstrip().startswith("[") or "{" in arg:
            break
        if index == 0 and first_is_time:
            out.append(arg)
        elif TIME_LIKE.search(arg):
            out.append(arg)
        else:
            break
    return tuple(out)


def seconds(token: str) -> float | None:
    found = CHRONO.match(token.strip())
    if not found:
        return None
    value, unit = float(found.group(1)), found.group(2)
    return value * {"ms": 0.001, "s": 1, "min": 60, "h": 3600}[unit]


def resolve_names(path: pathlib.Path, seen: set | None = None) -> dict[str, int]:
    seen = seen if seen is not None else set()
    if path in seen or not path.is_file():
        return {}
    seen.add(path)
    text = path.read_text(encoding="utf-8", errors="replace")
    names: dict[str, int] = {}
    for include in INCLUDE.findall(text):
        candidate = path.parent / include
        if candidate.suffix == ".h":
            names.update(resolve_names(candidate, seen))
    code = strip_code(text)
    for name, value in ENUM_VALUE.findall(code):
        names[name] = int(value)
    for name, value in DEFINE_VALUE.findall(code):
        names[name] = int(value)
    return names


def condition_of(text: str) -> str:
    head = IF_HEAD.match(text)
    if not head:
        return ""
    depth = 0
    for position in range(head.end() - 1, len(text)):
        if text[position] == "(":
            depth += 1
        elif text[position] == ")":
            depth -= 1
            if depth == 0:
                return " ".join(text[:position + 1].strip().lstrip("}").split())
    return " ".join(text.strip().lstrip("}").split())


def parse(path: pathlib.Path) -> Script:
    text = path.read_text(encoding="utf-8", errors="replace")
    raw = text.split("\n")
    code = strip_code(text).split("\n")
    names = resolve_names(path)
    items: list[Item] = []

    scopes: list[tuple[str, str, int]] = []
    cases: list[tuple[str, int]] = []
    pending: tuple[str, str] | None = None
    pending_tasks: list[str] = []
    depth = 0
    last_case_line = -2

    def scope_name() -> str:
        for kind, name, _ in scopes:
            if kind == "type":
                return name
        return "(file)"

    def function_name() -> str:
        for kind, name, _ in reversed(scopes):
            if kind in ("func", "task"):
                return name
        return ""

    def case_label() -> str:
        if not cases:
            return ""
        task_depth = max((d for kind, _, d in scopes if kind == "task"), default=-1)
        return " > ".join(label for label, d in cases if d > task_depth)

    def previous_line(index: int) -> str | None:
        for back in range(index - 1, -1, -1):
            if code[back].strip():
                return code[back]
        return None

    def guard_of(index: int, start: int | None) -> str:
        found = [header for kind, header, _ in scopes if kind == "block" and DIFFICULTY_TEST.search(header)]
        prefix = code[index] if start is None else code[index][:start]
        own = condition_of(code[index]) if IF_HEAD.match(prefix) else ""
        if own:
            if DIFFICULTY_TEST.search(own):
                found.append(own)
        else:
            before = previous_line(index)
            if (before is not None and not before.rstrip().endswith((";", "{", "}"))
                    and DIFFICULTY_TEST.search(condition_of(before))):
                found.append(condition_of(before))
        return "; ".join(found)

    def block_header(index: int, column: int) -> str:
        header = code[index][:column].strip()
        if not header:
            header = (previous_line(index) or "").strip()
        if ELSE_HEAD.match(header) and closed[0]:
            return f"else of {closed[0]}"
        return condition_of(header)

    def add(kind, index, start=None, **fields):
        items.append(Item(scope_name(), function_name(), case_label(), kind, raw[index].strip(), index + 1,
                          guard=guard_of(index, start), **fields))

    closed = [""]
    for index, line in enumerate(code):
        stripped = line.strip()
        type_match = TYPE_DECL.match(line)
        if type_match and not stripped.endswith(";"):
            pending = ("type", type_match.group(1))
        else:
            func_match = FUNC_DECL.match(line)
            if func_match and func_match.group(1) not in KEYWORDS and "=" not in line.split("(")[0]:
                pending = ("func", func_match.group(1))

        labels = CASE_LABEL.findall(line)
        if labels:
            label = "/".join(labels)
            if cases and cases[-1][1] == depth and last_case_line == index - 1:
                label = cases[-1][0] + "/" + label
            cases = [(lbl, d) for lbl, d in cases if d < depth]
            cases.append((label, depth))
            last_case_line = index

        for match in SCHEDULE.finditer(line):
            args, _ = call_args(code, index, match.end() - 1)
            event = args[0] if args else ""
            add("schedule", index, match.start(), event=event, times=time_args(args[1:], True))
        for match in EVENT_REPEAT.finditer(line):
            args, _ = call_args(code, index, match.end() - 1)
            add("repeat", index, match.start(), times=time_args(args, True))
        for match in TASK_SCHEDULE.finditer(line):
            args, _ = call_args(code, index, match.end() - 1)
            label = f"task L{index + 1}"
            pending_tasks.append(label)
            add("task", index, match.start(), event=label, times=time_args(args, True))
        for match in TASK_REPEAT.finditer(line):
            if match.group(0).startswith("events."):
                continue
            args, _ = call_args(code, index, match.end() - 1)
            task = next((name for kind, name, _ in reversed(scopes) if kind == "task"), "")
            add("repeat", index, match.start(), event=task, times=time_args(args, True))
        if DELAYED.search(line):
            add("delayed", index)
        for match in CAST.finditer(line):
            args, inner = call_args(code, index, match.end() - 1)
            spells = tuple(dict.fromkeys(SPELL_TOKEN.findall(inner)))
            add("cast", index, match.start(), spells=spells)
        if SELECT.search(line) or "TargetSelector" in line:
            add("target", index)
        for match in HEALTH.finditer(line):
            add("health", index, match.start(), times=(f"{match.group(1)} {match.group(2).strip()}",))
        for match in HEALTH_COMPARE.finditer(line):
            add("health", index, match.start(), times=(f"GetHealthPct {match.group(1)} {match.group(2)}",))
        for match in SUMMON.finditer(line):
            args, _ = call_args(code, index, match.end() - 1)
            add("summon", index, match.start(), spells=tuple(args[:1]))
        if PHASE.search(line):
            add("phase", index)
        if BOUNDARY.search(line):
            add("room", index)
        if COMBAT_MOVE.search(line):
            add("movement", index)
        if RAID_MODE.search(line):
            add("raidmode", index)
        state = UNIT_STATE.search(line)
        if state:
            add("state", index, state.start())
        if function_name() in ROOM_FUNCTIONS and ROOM_TEST.search(line):
            add("room", index)
        for match in REGISTER.finditer(line):
            add("register", index, event=match.group(2))
        for match in LOADER.finditer(line):
            if match.group(1).startswith(("spell_", "boss_", "npc_", "achievement_", "at_")):
                add("register", index, event=match.group(1))

        for column, char in enumerate(line):
            if char == "{":
                depth += 1
                if pending_tasks:
                    scopes.append(("task", pending_tasks.pop(0), depth))
                elif pending:
                    scopes.append((pending[0], pending[1], depth))
                else:
                    scopes.append(("block", block_header(index, column), depth))
                pending = None
            elif char == "}":
                while scopes and scopes[-1][2] >= depth:
                    kind, header, _ = scopes.pop()
                    if kind == "block":
                        closed[0] = header
                depth -= 1
                cases = [(lbl, d) for lbl, d in cases if d <= depth]
            elif char == ";" and pending and pending[0] == "func":
                pending = None

    return Script(path, items, names, raw, code)


def timers(script: Script) -> dict[str, list[dict]]:
    per_scope: dict[str, dict[str, dict]] = {}
    for item in script.items:
        if item.kind not in ("schedule", "repeat", "task"):
            continue
        labels = case_events(item.case)
        event = item.event
        if item.kind == "repeat" and not event:
            event = next((label for label in reversed(item.case.replace(">", "/").split("/"))
                          if label.strip().startswith("EVENT_")), "")
            event = event.strip()
        if not event:
            continue
        rows = per_scope.setdefault(item.scope, {})
        row = rows.setdefault(event, {"event": event, "first": [], "repeat": [], "casts": [], "targets": [], "lines": []})
        is_repeat = item.kind == "repeat" or (item.kind == "schedule" and event in labels)
        entry = ((" .. ".join(item.times) if item.times else "same") + item.guarded, item.where, item.line)
        (row["repeat"] if is_repeat else row["first"]).append(entry)
        row["lines"].append(item.line)
    for item in script.items:
        if item.kind not in ("cast", "target") or not item.case:
            continue
        rows = per_scope.get(item.scope, {})
        for label in case_events(item.case):
            if label in rows:
                rows[label]["casts" if item.kind == "cast" else "targets"].append(item)
                rows[label]["lines"].append(item.line)
    task_rows = [(scope, label) for scope, rows in per_scope.items() for label in rows if label.startswith("task L")]
    for item in script.items:
        if item.kind not in ("cast", "target"):
            continue
        task = item.function if item.function.startswith("task L") else ""
        if task and (item.scope, task) in task_rows:
            per_scope[item.scope][task]["casts" if item.kind == "cast" else "targets"].append(item)
            per_scope[item.scope][task]["lines"].append(item.line)
    return {scope: list(rows.values()) for scope, rows in per_scope.items()}


def spell_ids(script: Script) -> dict[int, str]:
    found = script.used("SPELL")
    for item in script.items:
        for token in item.spells:
            if token.isdigit():
                found.setdefault(int(token), "")
    return found


def creature_ids(script: Script) -> dict[int, str]:
    return script.used("NPC")
