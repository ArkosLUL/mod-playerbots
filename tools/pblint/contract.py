#!/usr/bin/env python3
"""What a raid folder promises to the engine and the trace readers, compared between two versions of it.

    contract.py [--base <rev>] [--show] <src/Ai/Raid/... folder>...

For a rewrite that must play the same. Compares the folder at <rev> (default: where the branch left
Custom) with the working tree: every definition's rows (trigger, action, priority, mover flag, check
interval, action base), its rules and multipliers in order, the trace note keys, and as hints the
quoted strings, numbers and constants. It can't see a changed condition. Exit 1 on a difference
above the hints. --show prints the working tree's contract instead.
"""
from __future__ import annotations

import argparse
import difflib
import io
import pathlib
import re
import subprocess
import sys
import tarfile
import tempfile
from typing import NamedTuple

REPO = pathlib.Path(__file__).resolve().parents[2]
sys.path[:0] = [str(pathlib.Path(__file__).resolve().parent), str(REPO / "tools" / "botobs")]

from cpptext import RE_STRING, call_arguments, literal, strip_comments  # noqa: E402

BUILDER_CALLS = ("Node", "Block", "OwnMovement", "OwnTargeting", "Exclusive", "Multiplier", "LiveMultiplier", "Tick",
                 "OnFightEnd", "BetweenPulls")
RE_BUILDER = re.compile(r"\bEncounterBuilder&\s+(\w+)|\bRaidRowBuilder\s+(\w+)\s*[({]")
RE_CALL = re.compile(rf"\b(\w+)\.({'|'.join(BUILDER_CALLS)})\s*(?:<([^;(]*?)>)?\s*(?=\()")
RE_DEFINE = re.compile(r"\bvoid\s+(\w+)\s*\(\s*EncounterBuilder&\s*\w+\s*\)\s*\{")
RE_HANDED_ON = re.compile(r"\b(\w+)\s*\(\s*(\w+)\s*\)\s*;")
RE_DEFINITION = re.compile(r"\bEncounterDefinition\s+const\s+\w+\s*(?=\()")
RE_CLASS = re.compile(r"^\s*(?:class|struct)\s+(\w+)\b(?!\s*;)(?:\s+final)?(?:[^:;{]*:\s*(?:public\s+)?([\w:]+))?")
RE_NAME = re.compile(r'\bstatic\s+constexpr\s+(?:char\s+const|const\s+char)\s*\*\s*Name\s*=\s*"([^"]*)"')
RE_CONSTANT = re.compile(r"\bconstexpr\s+[\w:<> ]+?\s(\w+)\s*=\s*([^;]+);")
RE_NUMBER = re.compile(r"(?<![\w.])(\d+(?:\.\d+)?)f?\b")

MAKER_BASE = {
    "MoveTo": "MovementAction", "Walk": "MovementAction", "UsePortal": "MovementAction", "Tank": "AttackAction",
    "AttackPick": "RaidDirectAttackAction", "Redirect": "RaidRedirectThreatAction", "Do": "Action", "Press": "Action",
    "Cast": "Action",
}
KNOWN_BASES = set(MAKER_BASE.values()) | {"Trigger", "Multiplier"}


class Contract(NamedTuple):
    encounters: dict[str, list[str]]
    strings: set[str]
    numbers: set[str]
    constants: dict[str, str]


def squeeze(text: str) -> str:
    return re.sub(r"\s+", " ", text).strip()


def arguments(text: str, open_paren: int) -> list[str]:
    """call_arguments, with the pieces of a template argument (`&For<&OnFissure, SHADRON>`) put back together."""
    found: list[str] = []
    open_angles = 0
    for piece in call_arguments(text, open_paren):
        if open_angles > 0:
            found[-1] += f", {piece}"
        else:
            found.append(piece)
        bare = RE_STRING.sub('""', found[-1])
        open_angles = len(re.findall(r"(?<=\w)<(?![<=])", bare)) - len(re.findall(r"(?<![-=\s])>", bare))
    return found


def body_of(text: str, brace: int) -> tuple[int, int]:
    depth, i = 0, brace
    while i < len(text):
        string = RE_STRING.match(text, i)
        if string:
            i = string.end()
            continue
        depth += {"{": 1, "}": -1}.get(text[i], 0)
        if depth == 0:
            return brace + 1, i
        i += 1
    raise SystemExit("unbalanced braces")


class Classes:
    def __init__(self, texts: list[str]):
        self.base: dict[str, str] = {}
        self.name: dict[str, str] = {}
        self.text: dict[str, str] = {}
        for text in texts:
            current = None
            for line in text.split("\n"):
                opened = RE_CLASS.match(line)
                if opened:
                    current = opened.group(1)
                    if opened.group(2):
                        self.base.setdefault(current, opened.group(2).split("::")[-1])
                if current:
                    self.text[current] = self.text.get(current, "") + line + "\n"
                named = RE_NAME.search(line)
                if named and current:
                    self.name.setdefault(current, named.group(1))

    def chain(self, cls: str) -> list[str]:
        found = [cls]
        while found[-1] in self.base and self.base[found[-1]] not in found:
            found.append(self.base[found[-1]])
        return found

    def shown(self, cls: str) -> str:
        cls = cls.split("::")[-1]
        for each in self.chain(cls):
            if each in self.name:
                return self.name[each]
        handed = re.search(r':\s*\w+\s*\(\s*botAI\s*,\s*"([^"]+)"', self.text.get(cls, ""))
        return handed.group(1) if handed else cls

    def kind(self, cls: str) -> str:
        chain = self.chain(cls.split("::")[-1])
        return next((each for each in chain if each in KNOWN_BASES), chain[-1])

    def interval(self, cls: str) -> str:
        handed = re.search(r":\s*\w+\s*\(\s*botAI\s*,\s*[^,()]+,\s*(\d+|[A-Z][A-Z0-9_]+)\s*\)", self.text.get(cls.split("::")[-1], ""))
        return handed.group(1) if handed else "1"


class Reader:
    def __init__(self, folder: dict[str, str], around: list[str]):
        self.sources = {name: "\n".join(strip_comments(text)) for name, text in folder.items()}
        self.classes = Classes(list(self.sources.values()) + ["\n".join(strip_comments(text)) for text in around])
        self.constants = {name: squeeze(value) for text in self.sources.values()
                          for name, value in RE_CONSTANT.findall(text)}
        self.defines = {}
        for text in self.sources.values():
            for found in RE_DEFINE.finditer(text):
                start, end = body_of(text, found.end() - 1)
                self.defines[found.group(1)] = text[start:end]

    def expand(self, expression: str) -> list[str]:
        parts = []
        for part in (squeeze(p) for p in expression.split("|")):
            known = self.constants.get(part)
            parts += self.expand(known) if known and "::" in known else [part.split("::")[-1]]
        return sorted(set(parts))

    def action_name(self, argument: str) -> str:
        cls = re.fullmatch(r"([\w:]+)::Name", argument)
        return self.classes.shown(cls.group(1)) if cls else literal(argument) or squeeze(argument)

    def made(self, argument: str) -> str:
        built = re.search(r"\bnew\s+([\w:]+)", argument)
        if built:
            return self.classes.kind(built.group(1))
        maker = re.match(r"(?:\w+::)*(\w+)(?:<([\w:]+))?", argument)
        if not maker:
            return squeeze(argument)
        own = re.compile(rf"\b{maker.group(1)}\s*\([^;{{}}]*\)\s*\{{[^}}]*?(?:\bnew\s+|\bMakeRow<)([\w:]+)")
        found = next((hit for hit in map(own.search, self.sources.values()) if hit), None)
        if not found:
            return MAKER_BASE.get(maker.group(1), maker.group(1))
        parameter = re.search(rf"\b(?:class|typename)\s+{found.group(1)}\s*>", found.string)
        return self.classes.kind(maker.group(2) if parameter and maker.group(2) else found.group(1))

    def node(self, classes: list[str], args: list[str]) -> str:
        interval = "1"
        if len(classes) == 2:
            trigger, action = (self.classes.shown(cls) for cls in classes)
            kind, interval, rest = self.classes.kind(classes[1]), self.classes.interval(classes[0]), args
        elif classes:
            trigger, action, kind = self.classes.shown(classes[0]), self.action_name(args[0]), "shared"
            interval, rest = self.classes.interval(classes[0]), args[1:]
        else:
            trigger, action, kind, rest = literal(args[0]), literal(args[2]), self.made(args[3]), args[4:]
            built = re.search(r"\bnew\s+([\w:]+)", args[1])
            when = re.match(r"(?:\w+::)*When\s*(?=\()", args[1])
            if built:
                interval = self.classes.interval(built.group(1))
            elif when:
                interval = (arguments(args[1], when.end()) + ["1"])[1]
        flag = rest[1].split("::")[-1] if len(rest) > 1 else "Plain"
        return f"row: {trigger} -> {action} | {squeeze(rest[0])} | {flag} | every {interval} | {kind}"

    def multiplier(self, kind: str, cls: str, args: list[str]) -> str:
        named = next((literal(arg) for arg in args[1:] if literal(arg)), None)
        return f"{kind}: {named or self.classes.shown(cls)} | {', '.join(self.expand(args[0]))}"

    def rule(self, kind: str, args: list[str]) -> str:
        parts = [literal(args[0]) or squeeze(args[0]), ", ".join(self.expand(args[1]))]
        for arg in args[3:]:
            if arg.startswith("{"):
                parts.append("{" + ", ".join(sorted(map(self.action_name, arguments(arg, 0)))) + "}")
            elif arg != "0":
                parts.append(", ".join(self.expand(arg)))
        return f"{kind}: {' | '.join(parts)}"

    def lines(self, body: str, seen: tuple[str, ...] = ()) -> list[str]:
        builders = {a or b for text in self.sources.values() for a, b in RE_BUILDER.findall(text)}
        found, skip = [], 0
        for match in sorted([*RE_CALL.finditer(body), *RE_HANDED_ON.finditer(body)], key=lambda m: m.start()):
            if match.start() < skip:
                continue
            if match.re is RE_HANDED_ON:
                name, handed = match.groups()
                if handed in builders and name in self.defines and name not in seen:
                    found += self.lines(self.defines[name], (*seen, name))
                continue
            builder, kind, template = match.groups()
            if builder not in builders:
                continue
            args = arguments(body, match.end())
            classes = [squeeze(c) for c in template.split(",")] if template else []
            if kind == "BetweenPulls":
                nested = args[1]
                skip = body.index(nested, match.end()) + len(nested)
                inner = self.defines[nested.lstrip("&")] if nested.lstrip("&") in self.defines else nested
                found += [f"between pulls, {line}" for line in self.lines(inner, seen)]
            elif kind == "Node":
                found.append(self.node(classes, args))
            elif "Multiplier" in kind:
                found.append(self.multiplier(kind, classes[0], args))
            elif kind in ("Tick", "OnFightEnd"):
                found.append(kind)
            else:
                found.append(self.rule(kind, args))
        return found

    def contract(self) -> Contract:
        defined = []
        for text in self.sources.values():
            for found in RE_DEFINITION.finditer(text):
                args = arguments(text, found.end())
                define = args[-1].lstrip("&").split("::")[-1] if args else ""
                if len(args) >= 4 and define in self.defines:
                    defined.append((literal(args[2]) or "raid wide", define))
        traced = [trace for trace, _ in defined]
        encounters = {trace if traced.count(trace) == 1 else f"{trace}, {define}":
                      self.lines(self.defines[define], (define,)) for trace, define in defined}
        joined = "\n".join(self.sources.values())
        strings = {s for s in RE_STRING.findall(joined) if not s.endswith(".h")}
        numbers = {f"{float(n):g}" for n in RE_NUMBER.findall(RE_STRING.sub('""', joined))}
        return Contract(encounters, strings, numbers, self.constants)


def compare(old: Contract, new: Contract) -> tuple[list[str], list[str]]:
    """The differences that count, and the hints."""
    breaks, hints = [], []
    for name in sorted(old.encounters.keys() | new.encounters.keys()):
        lines = [line for line in difflib.unified_diff(old.encounters.get(name, []), new.encounters.get(name, []),
                                                       lineterm="", n=0) if not line.startswith(("---", "+++", "@@"))]
        breaks += [f"[{name}] {line}" for line in lines]
    for title, was, now in (("string", old.strings, new.strings), ("number", old.numbers, new.numbers)):
        hints += [f"-{title} {value}" for value in sorted(was - now)] + [f"+{title} {value}" for value in sorted(now - was)]
    for name in sorted(old.constants.keys() & new.constants.keys()):
        if old.constants[name] != new.constants[name]:
            hints.append(f"constant {name}: {old.constants[name]} -> {new.constants[name]}")
    return breaks, hints


def read_folder(root: pathlib.Path, folders: list[str]) -> dict[str, str]:
    return {path.relative_to(root).as_posix(): path.read_text(encoding="utf-8")
            for folder in folders for path in sorted((root / folder).rglob("*")) if path.suffix in (".h", ".cpp")}


def around(root: pathlib.Path, folders: list[str]) -> list[str]:
    inside = tuple(f"{folder.rstrip('/')}/" for folder in folders)
    return [path.read_text(encoding="utf-8", errors="replace") for path in sorted((root / "src/Ai").rglob("*.h"))
            if not path.relative_to(root).as_posix().startswith(inside)]


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("folders", nargs="+")
    parser.add_argument("--base")
    parser.add_argument("--show", action="store_true")
    options = parser.parse_args()
    folders = [pathlib.PurePosixPath(folder.replace("\\", "/")).as_posix() for folder in options.folders]

    from raidobs.probes import declared_keys

    new = Reader(read_folder(REPO, folders), around(REPO, folders)).contract()
    if options.show:
        for name, lines in new.encounters.items():
            print(f"== {name}", *lines, sep="\n")
        return 0

    def git(*args: str) -> bytes:
        return subprocess.run(["git", "-C", str(REPO), *args], capture_output=True, check=True).stdout

    base = options.base or git("merge-base", "HEAD", "Custom").decode().strip()
    with tempfile.TemporaryDirectory() as scratch:
        root = pathlib.Path(scratch)
        tarfile.open(fileobj=io.BytesIO(git("archive", base, "src/Ai"))).extractall(root, filter="data")
        old = Reader(read_folder(root, folders), around(root, folders)).contract()
        old_keys = {key: shape for folder in folders for key, (shape, _) in declared_keys(root / folder).items()}
    new_keys = {key: shape for folder in folders for key, (shape, _) in declared_keys(REPO / folder).items()}

    breaks, hints = compare(old, new)
    for key in sorted(old_keys.keys() | new_keys.keys()):
        if old_keys.get(key) != new_keys.get(key):
            breaks.append(f"[note key] {key}: {old_keys.get(key, 'none')} -> {new_keys.get(key, 'none')}")
    print(f"{sum(map(len, old.encounters.values()))} rows and rules in {len(old.encounters)} definitions, "
          f"{len(old_keys)} note keys at {base[:9]}")
    print("== differences" if breaks else "== no difference in rows, rules, multipliers or note keys", *breaks, sep="\n")
    print("== hints, each needs a reason", *hints, sep="\n")
    return 1 if breaks else 0


if __name__ == "__main__":
    sys.exit(main())
