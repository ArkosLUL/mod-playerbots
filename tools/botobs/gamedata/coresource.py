from __future__ import annotations

import functools
import pathlib
import re

CORE_ROOT = pathlib.Path(__file__).resolve().parents[5]
SHARED_DEFINES = CORE_ROOT / "src" / "server" / "shared" / "SharedDefines.h"
AURA_DEFINES = CORE_ROOT / "src" / "server" / "game" / "Spells" / "Auras" / "SpellAuraDefines.h"
GAME_ROOT = CORE_ROOT / "src" / "server" / "game"
CORRECTIONS = GAME_ROOT / "Spells" / "SpellInfoCorrections.cpp"
SMART_SCRIPTS = GAME_ROOT / "AI" / "SmartScripts" / "SmartScriptMgr.h"
CONDITIONS = GAME_ROOT / "Conditions" / "ConditionMgr.h"
SPELL_INFO = GAME_ROOT / "Spells" / "SpellInfo.h"

SCHOOLS = ("physical", "holy", "fire", "nature", "frost", "shadow", "arcane")
ENUM_ENTRY = re.compile(r"^\s*([A-Z][A-Z0-9_]*)\s*=\s*(0x[0-9A-Fa-f]+|\d+)\s*,?", re.M)
FUNCTION_START = re.compile(r"^[A-Za-z_][\w:<>\*&\s,]*?\b([\w~]+::[\w~]+|[\w~]+)\s*\([^;]*$")
FIX_START = re.compile(r"ApplySpellFix\s*\(\s*\{([^}]*)\}")


def _enum_block(path: pathlib.Path, name: str) -> dict[int, str]:
    text = path.read_text(encoding="utf-8", errors="replace")
    start = re.search(rf"^enum\s+{re.escape(name)}\b[^\n]*\n", text, re.M)
    if not start:
        raise KeyError(f"enum {name} not in {path}")
    end = text.find("};", start.end())
    values: dict[int, str] = {}
    for symbol, value in ENUM_ENTRY.findall(text[start.end():end]):
        values.setdefault(int(value, 0), symbol)
    return values


@functools.lru_cache(maxsize=None)
def effects() -> dict[int, str]:
    return {k: v.removeprefix("SPELL_EFFECT_") for k, v in _enum_block(SHARED_DEFINES, "SpellEffects").items()}


@functools.lru_cache(maxsize=None)
def auras() -> dict[int, str]:
    return {k: v.removeprefix("SPELL_AURA_") for k, v in _enum_block(AURA_DEFINES, "AuraType").items()}


@functools.lru_cache(maxsize=None)
def targets() -> dict[int, str]:
    return {k: v.removeprefix("TARGET_") for k, v in _enum_block(SHARED_DEFINES, "Targets").items()}


@functools.lru_cache(maxsize=None)
def mechanics() -> dict[int, str]:
    return {k: v.removeprefix("MECHANIC_") for k, v in _enum_block(SHARED_DEFINES, "Mechanics").items()}


@functools.lru_cache(maxsize=None)
def dispels() -> dict[int, str]:
    return {k: v.removeprefix("DISPEL_") for k, v in _enum_block(SHARED_DEFINES, "DispelType").items()}


@functools.lru_cache(maxsize=None)
def attributes(index: int) -> dict[int, str]:
    prefix = f"SPELL_ATTR{index}_"
    return {k: v.removeprefix(prefix) for k, v in _enum_block(SHARED_DEFINES, f"SpellAttr{index}").items()}


@functools.lru_cache(maxsize=None)
def smart_events() -> dict[int, str]:
    return {k: v.removeprefix("SMART_EVENT_") for k, v in _enum_block(SMART_SCRIPTS, "SMART_EVENT").items()}


@functools.lru_cache(maxsize=None)
def smart_actions() -> dict[int, str]:
    return {k: v.removeprefix("SMART_ACTION_") for k, v in _enum_block(SMART_SCRIPTS, "SMART_ACTION").items()}


@functools.lru_cache(maxsize=None)
def conditions() -> dict[int, str]:
    return {k: v.removeprefix("CONDITION_") for k, v in _enum_block(CONDITIONS, "ConditionTypes").items()}


@functools.lru_cache(maxsize=None)
def custom_attributes() -> dict[int, str]:
    return {k: v.removeprefix("SPELL_ATTR0_CU_") for k, v in _enum_block(SPELL_INFO, "SpellCustomAttributes").items()}


def flag_names(mask: int, names: dict[int, str]) -> list[str]:
    return [names.get(1 << bit, f"0x{1 << bit:x}") for bit in range(32) if mask & (1 << bit)]


def schools(mask: int) -> str:
    return "/".join(name for bit, name in enumerate(SCHOOLS) if mask & (1 << bit)) or "-"


def _function_of(lines: list[str], index: int) -> str:
    for back in range(index, -1, -1):
        line = lines[back]
        if line[:1].isspace() or not line.strip() or line.startswith(("//", "#", "{", "}")):
            continue
        found = FUNCTION_START.match(line)
        if found:
            return found.group(1)
    return ""


def _fix_body(lines: list[str], index: int) -> str:
    body, depth, opened = [], 0, False
    for line in lines[index:index + 40]:
        for char in line:
            if char == "{":
                depth += 1
                opened = True
            elif char == "}":
                depth -= 1
        text = line.strip()
        if opened and text not in ("{", "});", "}"):
            body.append(text)
        if opened and depth <= 0 and line.strip().endswith(");"):
            break
    return " ".join(part for part in body[1:] if not part.startswith("//"))


@functools.lru_cache(maxsize=None)
def _game_sources() -> tuple[tuple[pathlib.Path, tuple[str, ...]], ...]:
    out = []
    for path in sorted(GAME_ROOT.rglob("*")):
        if path.suffix in (".cpp", ".h"):
            out.append((path, tuple(path.read_text(encoding="utf-8", errors="replace").split("\n"))))
    return tuple(out)


def mentions(spell_ids) -> dict[int, list[dict]]:
    wanted = {str(spell) for spell in spell_ids}
    if not wanted:
        return {}
    pattern = re.compile(r"(?<![\w.])(" + "|".join(sorted(wanted, key=len, reverse=True)) + r")(?![\w.])")
    found: dict[int, list[dict]] = {}
    for path, lines in _game_sources():
        for index, line in enumerate(lines):
            if not any(token in line for token in wanted):
                continue
            hits = set(pattern.findall(line))
            if not hits:
                continue
            relative = path.relative_to(CORE_ROOT).as_posix()
            if path == CORRECTIONS and FIX_START.search(line):
                detail = _fix_body(lines, index)
            else:
                detail = line.strip()
            for hit in hits:
                found.setdefault(int(hit), []).append({
                    "file": relative, "line": index + 1, "function": _function_of(lines, index),
                    "text": detail[:220],
                })
    return found
