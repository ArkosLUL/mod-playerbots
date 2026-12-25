#!/usr/bin/env python3
"""One page on a boss for an agent that starts on it: how his bots do, how they walk, and where to read what.

    pack.py <report.md> ... > <scratch>/pack.md     the counted pulls of one boss's reports, newest build
    pack.py --boss the-lich-king                    the map alone, without pulls

The map gives each doc's sections and each code file's functions with their lines, so that the agent reads the few
it needs and never a whole file.
"""
from __future__ import annotations

import argparse
import io
import os
import pathlib
import re
import sys
from collections import Counter
from concurrent.futures import ProcessPoolExecutor

from checks import TITLE, pulls_in
from pulls import LOG_ROOT, boss_reader, canonical_boss, read_facts
from raidobs.corpus import low_priority
from raidobs.walks import UNORDERED
from score import newest_build, render_scoreboard
from server import LOCK_DIR
from walks import rule_table

ROOT = pathlib.Path(__file__).resolve().parents[2]
RAIDS = ROOT / "src" / "Ai" / "Raid"
DOCS = (("raid doc", "docs/raids"), ("polish log", "docs/plans/icc-test-runs/polish"),
        ("facts from the server's data", "docs/plans/icc-test-runs/facts"))
STEP = re.compile(r"^\*\*Next step: .+$", re.MULTILINE)
HEADING = re.compile(r"^(#{1,2}) (.+)$")
DEFINED = re.compile(r"^(?!return\b|namespace\b|using\b|static_assert\b|else\b)[A-Za-z_][\w:<>,*& ]*?[\s*&]((?:\w+::)?\w+)\([^;]*$")
NODE_METHODS = frozenset({"Execute", "IsActive", "GetValue"})
PARTS = frozenset({"Definition", "Classes", "Jobs", "State"})
SECTIONS_SHOWN = 24
FENCE = "```"


def outline(path: pathlib.Path) -> list[str]:
    """`lines a-b, n words: heading` for each section of the first two levels."""
    lines = path.read_text(encoding="utf-8").splitlines()
    starts, fenced = [], False
    for number, line in enumerate(lines, 1):
        if line.startswith(FENCE):
            fenced = not fenced
        heading = None if fenced else HEADING.match(line)
        if heading:
            starts.append((number, heading.group(2)))
    ends = [number - 1 for number, _ in starts[1:]] + [len(lines)]
    return [f"  - lines {start}-{end}, {sum(len(line.split()) for line in lines[start - 1:end])} words: {title}"
            for (start, title), end in zip(starts, ends, strict=True)]


def docs_of(boss: str) -> list[str]:
    out = []
    for label, folder in DOCS:
        for path in sorted((ROOT / folder).rglob(f"{boss}*.md")):
            if "history" in path.parts:
                continue
            sections = outline(path)
            more = [f"  - and {len(sections) - SECTIONS_SHOWN} more"] if len(sections) > SECTIONS_SHOWN else []
            out += [f"- `{path.relative_to(ROOT).as_posix()}` ({label})", *sections[:SECTIONS_SHOWN], *more]
    return out


def functions_of(path: pathlib.Path) -> list[str]:
    """`name:line` for each function a source file defines, a node's method under its class's name."""
    lines = path.read_text(encoding="utf-8", errors="replace").splitlines()
    out = []
    for index, line in enumerate(lines):
        found = DEFINED.match(line)
        if found and next((after for after in lines[index + 1:index + 6] if after[:1] in ("{", "}")), "") == "{":
            owner, _, name = found.group(1).rpartition("::")
            out.append(f"{owner if owner and name in NODE_METHODS else name}:{index + 1}")
    return out


def named_in(folder: pathlib.Path, rule: str) -> list[str]:
    return [f"`{path.relative_to(ROOT).as_posix()}:{number}`" for path in sorted(folder.rglob("*.h"))
            for number, line in enumerate(path.read_text(encoding="utf-8", errors="replace").splitlines(), 1)
            if f'"{rule}"' in line]


def folder_of(boss: str) -> pathlib.Path | None:
    """The boss's folder, by the encounter slug its definition declares: src/Ai/Raid/<raid>/<boss>, or the raid's own
    where it has one boss."""
    votes: Counter = Counter()
    for path in RAIDS.glob("*/*/**/*"):
        if path.suffix in (".h", ".cpp") and f'"{boss}"' in path.read_text(encoding="utf-8", errors="replace"):
            raid, part = path.relative_to(RAIDS).parts[:2]
            votes[RAIDS / raid if part in PARTS else RAIDS / raid / part] += 1
    return votes.most_common(1)[0][0] if votes else None


def code_of(boss: str, rules: list[str]) -> list[str]:
    folder = folder_of(boss)
    if folder is None:
        return [f"No folder under `{RAIDS.relative_to(ROOT).as_posix()}/` names `{boss}`."]
    out = [f"- `{rule}`: {', '.join(named_in(folder, rule)) or 'a class or shared rule'}" for rule in rules]
    out += ["", f"Functions with their lines, under `{folder.relative_to(ROOT).as_posix()}/`:", ""]
    for path in sorted(folder.rglob("*.cpp")):
        functions = functions_of(path)
        if functions:
            out.append(f"- `{path.relative_to(folder).as_posix()}`: {', '.join(functions)}")
    return out


def page(boss: str, diff: str, pulls: list[tuple], out, steps: list[str] = ()) -> None:
    print(f"# {boss} {diff}".rstrip(), file=out)
    walking = [facts.walking for _, facts in pulls if facts.walking]
    if pulls:
        for step in steps:
            print(f"\n{step}", file=out)
        render_scoreboard(boss, diff, pulls, out)
        print(f"\n{len(pulls)} pulls: {', '.join(facts.path.name for _, facts in pulls)}", file=out)
    if walking:
        print("\n## Every walking rule\n\nShares of its walking time; meanings in `docs/systems/raid-test-runs.md`, "
              "Walks.\n", file=out)
        print("\n".join(rule_table(walking)), file=out)
    print("\n## Docs, by section\n", file=out)
    print("\n".join(docs_of(boss)), file=out)
    rules = list(dict.fromkeys(row["rule"] for pull in walking for row in pull["rules"] if row["rule"] != UNORDERED))
    print("\n## Code\n", file=out)
    print("\n".join(code_of(boss, rules)), file=out)
    reader = boss_reader(boss)
    if reader:
        print(f"\n## Trace reader\n\n`python {reader.relative_to(ROOT).as_posix()} <trace> --<section>`; `--help` says "
              "what each section shows.", file=out)


def main(argv: list[str]) -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("reports", nargs="*", type=pathlib.Path)
    parser.add_argument("--boss", help="the map alone, by trace slug")
    parser.add_argument("--jobs", type=int, default=1 if LOCK_DIR.exists() else min(8, os.cpu_count() or 1))
    parser.add_argument("--traces", type=pathlib.Path, default=LOG_ROOT)
    args = parser.parse_args(argv)
    if bool(args.reports) == bool(args.boss):
        print("give reports, or --boss", file=sys.stderr)
        return 2

    if args.boss:
        page(canonical_boss(args.boss), "", [], sys.stdout)
        return 0
    titles, wanted, steps = set(), {}, []
    for report in args.reports:
        text = report.read_text(encoding="utf-8")
        title = TITLE.search(text)
        titles.add(title.groups() if title else None)
        wanted |= {trace: pool for pool, trace in pulls_in(text)}
        steps += STEP.findall(text)
    if len(titles) != 1 or None in titles:
        print("the reports must be of one boss and difficulty", file=sys.stderr)
        return 2
    with ProcessPoolExecutor(max(1, args.jobs), initializer=low_priority) as pool:
        facts = list(pool.map(read_facts, [args.traces / trace for trace in wanted]))
    out = io.StringIO()
    page(*titles.pop(), newest_build(list(zip(wanted.values(), facts, strict=True))), out, steps)
    print(out.getvalue(), end="")
    return 0


if __name__ == "__main__":
    sys.stdout.reconfigure(encoding="utf-8")
    sys.exit(main(sys.argv[1:]))
