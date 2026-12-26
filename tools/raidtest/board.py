#!/usr/bin/env python3
"""Every boss's next step in one list, so that none is forgotten between windows.

    board.py                                                     the list
    board.py note <boss> <diff> "lane r48 runs"                  until a newer build is judged; "" removes it
    board.py close <boss> <diff> "decision 440: fast enough"     the user wants nothing more here
    board.py open <boss> <diff>                                  takes that back

Each report a window writes files its scoreboard's steps here, one row per boss, difficulty and DC scenario
(--scenario tells two of them apart). A row keeps its steps until a newer build has enough pulls to be judged.
A trial job and a boss pulled with another raid's rosters, a gear test, stay off it.
"""
from __future__ import annotations

import argparse
import datetime
import json
import os
import pathlib
import subprocess
import sys
from dataclasses import asdict, dataclass, field
from typing import Callable, TextIO

from pack import ROOT, folder_of
from report import State, newest_build_pulls, older_pulls
from score import cell, designs_of, headline_of, next_steps, seconds_to_win, table, undecided
from server import LOCK_DIR

BOARD = LOCK_DIR.parents[1] / "board"
LANES = ("fix", "positions", "tactics")
LONG_WAIT_H = 24
ROSTERS = {"totc": "toc"}

Run = Callable[..., subprocess.CompletedProcess]


@dataclass
class Row:
    boss: str
    diff: str
    scenario: str
    steps: list[list[str]]
    since: dict[str, str]
    clears: str
    head: str
    built: str
    report: str
    gain_s: float = 0.0
    newer: str = ""
    note: str = ""
    closed: str = ""
    file: pathlib.Path | None = field(default=None, compare=False)

    @property
    def name(self) -> str:
        return f"{self.boss} {self.diff}" + (f" ({self.scenario})" if self.scenario else "")

    @property
    def lanes(self) -> list[str]:
        return [name for name, _ in self.steps if name in LANES]

    def hours(self, step: str, now: datetime.datetime) -> float:
        return (now - datetime.datetime.fromisoformat(self.since[step])).total_seconds() / 3600


def load(file: pathlib.Path) -> Row | None:
    if not file.exists():
        return None
    return Row(**json.loads(file.read_text(encoding="utf-8")), file=file)


def save(row: Row) -> None:
    row.file.parent.mkdir(parents=True, exist_ok=True)
    spare = row.file.with_name(f"{row.file.name}.{os.getpid()}.tmp")
    data = {name: value for name, value in asdict(row).items() if name != "file"}
    spare.write_text(json.dumps(data, indent=1), encoding="utf-8")
    os.replace(spare, row.file)


def on_own_rosters(scenario: str, raid: str) -> bool:
    place = scenario.split("-")[0]
    return raid.startswith(ROSTERS.get(place, place))


def record(state: State, scenario: str, report: str, folder: pathlib.Path, now: datetime.datetime) -> None:
    pulls = newest_build_pulls(state)
    if not pulls:
        return
    file = folder / f"{state.boss}-{state.diff}{f'-{scenario}' if scenario else ''}.json"
    built = pulls[0][1].built
    old = load(file)
    age = (built - datetime.datetime.fromisoformat(old.built)).total_seconds() if old else 1.0
    designs = designs_of(state.boss, pulls)
    if age < 0 or (old and age == 0 and undecided(designs)):
        return
    if old and undecided(designs):
        old.newer = f"{len(pulls)} pulls on a newer build, too few to judge"
        save(old)
        return
    steps = next_steps(designs, state.boss, state.diff, pulls, older_pulls(state, pulls))
    since = {step.name: old.since.get(step.name, now.isoformat()) if old else now.isoformat() for step in steps}
    save(Row(state.boss, state.diff, scenario, [[step.name, step.why] for step in steps], since,
             headline_of(state.boss, pulls), state.head_sha, built.isoformat(), report,
             gain_s=round(seconds_to_win(designs, state.boss, state.diff)),
             note=old.note if old and age == 0 else "", closed=old.closed if old else "", file=file))


def rows_in(folder: pathlib.Path) -> list[Row]:
    return [load(file) for file in sorted(folder.glob("*.json"))]


def new_code(row: Row, run: Run) -> str:
    """The newest commit to the boss's folder that his judged pulls did not have."""
    folder = folder_of(row.boss)
    if folder is None:
        return ""
    result = run(["git", "-C", str(ROOT), "log", "-1", "--no-merges", "--format=%h %s", f"{row.head}..HEAD", "--",
                  str(folder)], capture_output=True, text=True, encoding="utf-8", errors="replace")
    return result.stdout.strip() if result.returncode == 0 else ""


def wait_text(hours: float) -> str:
    return f"{hours:.0f} h" if hours < 48 else f"{hours / 24:.0f} days"


def asked(row: Row, names: list[str], now: datetime.datetime) -> str:
    return ", ".join(f"`{name}` for {wait_text(row.hours(name, now))}" for name in names) or "-"


def show(folder: pathlib.Path, now: datetime.datetime, out: TextIO, run: Run = subprocess.run) -> None:
    rows = rows_in(folder)
    print("# Board: every boss's next step\n", file=out)
    if not rows:
        print("Empty: the next window's reports fill it.", file=out)
        return
    closed = [row for row in rows if row.closed]
    free = [row for row in rows if not row.closed]
    changed = {row.name: commit for row in free if (commit := new_code(row, run))}
    same = [row for row in free if row.name not in changed]
    start = sorted((row for row in same if row.lanes),
                   key=lambda row: (1, -row.gain_s) if "fix" not in row.lanes else (0, row.since[row.lanes[0]]))
    forgotten = [row.name for row in start if not row.note and row.hours(row.lanes[0], now) >= LONG_WAIT_H]
    if forgotten:
        print(f"**Over {LONG_WAIT_H} h without a lane or a note: {', '.join(forgotten)}.** Start a lane, or say why "
              "not with `board.py note`.\n", file=out)
    if start:
        print("## A lane can start\n\nBosses short of 8 of 10 first, the longest wait on top; then those that could "
              "die the most seconds sooner.\n", file=out)
        print("\n".join(table(["boss", "asked", "after it", "clean pulls", "why", "note"], [
            [row.name, asked(row, row.lanes[:1], now), asked(row, row.lanes[1:], now), row.clears,
             cell(dict(row.steps)[row.lanes[0]]), cell("; ".join(filter(None, (row.note, row.newer)))) or "-"]
            for row in start])), file=out)
    if changed:
        print("\n## New code since the judged pulls: pull it before the next lane\n", file=out)
        print("\n".join(table(["boss", "asked before it", "newest change", "note"], [
            [row.name, asked(row, row.lanes or [row.steps[0][0]], now), cell(changed[row.name]),
             cell("; ".join(filter(None, (row.note, row.newer)))) or "-"]
            for row in free if row.name in changed])), file=out)
    more = [row for row in same if row.steps[0][0] == "pull"]
    if more:
        print("\n## More pulls\n", file=out)
        print("\n".join(f"- {row.name}: {row.steps[0][1]}; {row.clears}" for row in more), file=out)
    done = [row.name for row in same if row.steps[0][0] == "done"]
    if done:
        print(f"\nDone: {', '.join(done)}.", file=out)
    if closed:
        print("\nClosed by the user: " + "; ".join(f"{row.name} ({row.closed})" for row in closed) + ".", file=out)


def main(argv: list[str]) -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--board", type=pathlib.Path, default=BOARD, help="folder with the rows")
    commands = parser.add_subparsers(dest="command")
    for name in ("note", "close", "open"):
        sub = commands.add_parser(name)
        sub.add_argument("boss")
        sub.add_argument("diff")
        if name != "open":
            sub.add_argument("text")
        sub.add_argument("--scenario")
    args = parser.parse_args(argv)
    if not args.command:
        show(args.board, datetime.datetime.now(datetime.timezone.utc), sys.stdout)
        return 0
    found = [row for row in rows_in(args.board) if (row.boss, row.diff) == (args.boss, args.diff)
             and args.scenario in (None, row.scenario)]
    if len(found) != 1:
        names = ", ".join(row.name for row in found) or "no row"
        print(f"{args.boss} {args.diff} names {names}: give the boss's trace slug, difficulty and --scenario",
              file=sys.stderr)
        return 2
    if args.command == "close" and not args.text.strip():
        print("say which decision of the user closed it", file=sys.stderr)
        return 2
    row = found[0]
    if args.command == "note":
        row.note = args.text
    else:
        row.closed = args.text if args.command == "close" else ""
    save(row)
    return 0


if __name__ == "__main__":
    sys.stdout.reconfigure(encoding="utf-8")
    sys.exit(main(sys.argv[1:]))
