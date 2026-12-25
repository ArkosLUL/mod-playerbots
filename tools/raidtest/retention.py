from __future__ import annotations

import datetime
import json
import pathlib
import shutil
from collections import Counter, defaultdict
from dataclasses import dataclass, field

GB = 10 ** 9
MAX_BYTES = 100 * GB
MAX_PER_BOSS = 5
PAIR = 2
MKV_DAYS = 3
KEEP = "KEEP"
GOING = "_deleting-"


@dataclass
class Recording:
    folder: pathlib.Path
    boss: str
    diff: str
    view: str
    date: datetime.datetime
    kept: bool
    size: int
    mkvs: dict[pathlib.Path, int]
    place: int = 0


@dataclass
class Plan:
    folders: list[Recording] = field(default_factory=list)
    mkvs: dict[pathlib.Path, int] = field(default_factory=dict)
    left: int = 0

    @property
    def freed(self) -> int:
        return sum(each.size for each in self.folders) + sum(self.mkvs.values())


def read(folder: pathlib.Path) -> Recording | None:
    if folder.is_symlink() or folder.name.startswith("_"):
        return None
    try:
        info = json.loads((folder / "index.json").read_text(encoding="utf-8"))
        date = datetime.datetime.strptime(info["date"], "%Y%m%d-%H%M")
        boss, diff, view, pulls = info["boss"], info["diff"], info["view"], info["pulls"]
        sizes = {path: path.stat().st_size for path in folder.iterdir()}
        watchable = {folder / pull["file"] for pull in pulls if sizes.get(folder / (pull.get("mp4") or ""))}
    except (OSError, ValueError, KeyError, TypeError):
        return None
    return Recording(folder, boss, diff, view, date, (folder / KEEP).exists(), sum(sizes.values()),
                     {path: size for path, size in sizes.items() if path in watchable and path.suffix == ".mkv"})


def recordings(root: pathlib.Path) -> list[Recording]:
    found = [each for each in map(read, root.iterdir()) if each]
    found.sort(key=lambda each: (each.date, each.folder.name), reverse=True)
    seen: Counter = Counter()
    for each in found:
        if not each.kept:
            each.place = seen[each.boss, each.diff, each.view]
            seen[each.boss, each.diff, each.view] += 1
    return found


def plan(found: list[Recording], now: datetime.datetime) -> Plan:
    out = Plan()
    bosses = defaultdict(list)
    for each in found:
        if not each.kept:
            bosses[each.boss].append(each)
    for group in bosses.values():
        out.folders += sorted(group, key=lambda each: min(each.place, PAIR))[MAX_PER_BOSS:]

    going = {each.folder for each in out.folders}
    staying = [each for each in found if each.folder not in going]
    old = now - datetime.timedelta(days=MKV_DAYS)
    dropped = {each.folder: each.mkvs if each.date < old and not each.kept else {} for each in staying}
    sizes = {each.folder: each.size - sum(dropped[each.folder].values()) for each in staying}
    out.left = sum(sizes.values())
    for each in reversed(staying):
        if out.left <= MAX_BYTES:
            break
        if not each.kept and each.place >= PAIR:
            out.folders.append(each)
            out.left -= sizes[each.folder]
            dropped[each.folder] = {}
    out.mkvs = {path: size for each in dropped.values() for path, size in each.items()}
    return out


def remove(folder: pathlib.Path) -> None:
    # rename first: Windows refuses it while a file in there is playing, rmtree would stop halfway
    going = folder.rename(folder.with_name(GOING + folder.name))
    shutil.rmtree(going, ignore_errors=True)


def prune(root: pathlib.Path, now: datetime.datetime, dry: bool = False) -> list[str]:
    if not dry:
        for leftover in root.glob(f"{GOING}*"):
            shutil.rmtree(leftover, ignore_errors=True)
    wanted = plan(recordings(root), now)
    lines = []
    for each in wanted.folders:
        lines.append(delete(each.folder, each.size, dry, remove))
    for path, size in wanted.mkvs.items():
        lines.append(delete(path, size, dry, pathlib.Path.unlink))
    if wanted.left > MAX_BYTES:
        lines.append(f"recordings: {wanted.left / GB:.0f} GB stay, over the {MAX_BYTES / GB:.0f} GB limit, but each is "
                     f"one of the newest {PAIR} of its boss, difficulty and view, or marked {KEEP}")
    return lines


def delete(path: pathlib.Path, size: int, dry: bool, how) -> str:
    name = path.name if path.suffix != ".mkv" else f"{path.parent.name}/{path.name}"
    if not dry:
        try:
            how(path)
        except OSError as exc:
            return f"kept {name} for now: {exc.strerror or exc}"
    return f"{'would delete' if dry else 'deleted'} {name}, {size / GB:.1f} GB"
