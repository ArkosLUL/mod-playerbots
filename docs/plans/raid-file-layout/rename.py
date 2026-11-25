"""Short file names for src/Ai/Raid/{Uld,ToC,ICC} (raid-file-layout.PLAN.md, "File names").

    python -I docs/plans/raid-file-layout/rename.py check   mapping summary; fails on a name clash
    python -I docs/plans/raid-file-layout/rename.py apply   git mv, then rewrite includes and doc references

Boss folder: <Raid><Kind>_<Stem> -> <Stem><Kind>, <Raid><Rest> -> <Rest> (face, state, tick, jobs, planners);
brains (<Raid>Encounter_/<Raid>Helpers_<Stem>) keep their names. Shared/ and RaidWide/: <Raid><Kind>_<Stem> ->
<Raid><Stem><Kind>. Raid roots stay.
"""
from __future__ import annotations

import collections
import os
import pathlib
import re
import subprocess
import sys

REPO = pathlib.Path(__file__).resolve().parents[3]
RAIDS = ("Uld", "ToC", "ICC")
RAID_LEVEL = ("Shared", "RaidWide")
KIND_FILE = re.compile(r"^(Uld|ToC|ICC)(Actions|Triggers|Multipliers|Definition|Helpers|Encounter)_(\w+)\.(h|cpp)$")
BRAIN_KINDS = ("Helpers", "Encounter")
PREFIXED = re.compile(r"^(Uld|ToC|ICC)([A-Z]\w*)\.(h|cpp)$")
SOURCE_SUFFIXES = (".h", ".hpp", ".cpp")
INCLUDE = re.compile(rb'(#\s*include\s*")([^"]+)(")')

TEXT_TARGETS = ("docs/README.md", "docs/raids", "docs/engine", "docs/systems", "docs/classes",
                "docs/plans/icc-rebuild/icc-rebuild.PLAN.md", "docs/plans/raid-test-runs/raid-test-runs.PLAN.md",
                "docs/plans/raid-file-layout/raid-file-layout.PLAN.md", "docs/plans/raid-file-layout/lane-brief.md",
                "tools")
TEXT_SUFFIXES = (".md", ".py", ".sh")


def git(*args: str) -> str:
    return subprocess.run(["git", "-C", str(REPO), *args], check=True, capture_output=True, text=True).stdout


def new_name(raid: str, folder: str, name: str) -> str:
    kind = KIND_FILE.match(name)
    if not folder:
        return name
    if folder in RAID_LEVEL:
        return f"{raid}{kind.group(3)}{kind.group(2)}.{kind.group(4)}" if kind else name
    if kind:
        return name if kind.group(2) in BRAIN_KINDS else f"{kind.group(3)}{kind.group(2)}.{kind.group(4)}"
    prefixed = PREFIXED.match(name)
    if prefixed and prefixed.group(1) == raid:
        return f"{prefixed.group(2)}.{prefixed.group(3)}"
    raise LookupError(f"{raid}/{folder}: no rule for {name}")


def mapping() -> dict[str, str]:
    out = {}
    for raid in RAIDS:
        for rel in git("ls-files", f"src/Ai/Raid/{raid}").splitlines():
            parts = rel.split("/")
            folder = parts[4] if len(parts) == 6 else ""
            renamed = new_name(raid, folder, parts[-1])
            if renamed != parts[-1]:
                out[rel] = "/".join([*parts[:-1], renamed])
    return out


def outside_headers() -> dict[str, str]:
    core = REPO.parent.parent
    roots = [core / "src"] + [p / "src" for p in REPO.parent.iterdir() if p != REPO]
    out = {}
    for root in roots:
        if root.is_dir():
            for path in root.rglob("*"):
                if path.suffix in (".h", ".hpp"):
                    out.setdefault(path.name.lower(), path.relative_to(core).as_posix())
    return out


def clashes(moves: dict[str, str]) -> list[str]:
    final = collections.defaultdict(list)
    for rel in git("ls-files", "src").splitlines():
        if rel.endswith(SOURCE_SUFFIXES):
            final[moves.get(rel, rel).rsplit("/", 1)[-1].lower()].append(moves.get(rel, rel))
    out = [f"two module files share {name}: {', '.join(paths)}" for name, paths in final.items() if len(paths) > 1]
    outside = outside_headers()
    for new in moves.values():
        name = new.rsplit("/", 1)[-1].lower()
        if name.endswith(".h") and name in outside:
            out.append(f"{new} has the name of {outside[name]}")
    return out


def check() -> int:
    moves = mapping()
    per_folder = collections.Counter(new.rsplit("/", 1)[0] for new in moves.values())
    print(f"{len(moves)} files renamed")
    for folder, count in sorted(per_folder.items()):
        print(f"  {folder}: {count}")
    found = clashes(moves)
    for line in found:
        print(f"clash: {line}")
    return 1 if found else 0


def stems(moves: dict[str, str]) -> dict[str, str]:
    out = {}
    for old, new in moves.items():
        old_stem, new_stem = old.rsplit("/", 1)[-1].rsplit(".", 1)[0], new.rsplit("/", 1)[-1].rsplit(".", 1)[0]
        if out.setdefault(old_stem, new_stem) != new_stem:
            raise LookupError(f"{old_stem} maps to {out[old_stem]} and {new_stem}")
    return out


def rewrite_includes(names: dict[bytes, bytes]) -> int:
    total = 0
    for rel in git("ls-files", "src", "tools").splitlines():
        if not rel.endswith(SOURCE_SUFFIXES):
            continue
        path = REPO / rel
        data = path.read_bytes()
        count = 0

        def swap(found: re.Match) -> bytes:
            nonlocal count
            target = names.get(found.group(2))
            if target is None:
                return found.group(0)
            count += 1
            return found.group(1) + target + found.group(3)

        changed = INCLUDE.sub(swap, data)
        if count:
            path.write_bytes(changed)
            total += count
    return total


def text_files() -> list[pathlib.Path]:
    out = []
    for entry in TEXT_TARGETS:
        path = REPO / entry
        if path.is_file():
            out.append(path)
        elif path.is_dir():
            out += [p for p in path.rglob("*") if p.is_file() and p.suffix in TEXT_SUFFIXES]
    return sorted(set(out))


def stem_patterns(stem_map: dict[str, str]) -> list[tuple[re.Pattern, str]]:
    out = []
    for old, new in sorted(stem_map.items(), key=lambda pair: -len(pair[0])):
        if "_" in old:
            out.append((re.compile(rf"(?<![\w]){re.escape(old)}(?![\w])"), new))
        else:
            out.append((re.compile(rf"(?<![\w]){re.escape(old)}(?=\.(?:h\b|cpp\b|hpp\b|\{{|\*))"), new))
    return out


def rewrite_text(stem_map: dict[str, str]) -> None:
    patterns = stem_patterns(stem_map)
    bare = re.compile(r"(?<![\w])(" + "|".join(re.escape(s) for s in stem_map if "_" not in s) + r")(?![\w.])")
    for path in text_files():
        data = path.read_bytes()
        text = data.decode("utf-8", "surrogateescape")
        total = 0
        for pattern, new in patterns:
            text, count = pattern.subn(new, text)
            total += count
        if total:
            path.write_bytes(text.encode("utf-8", "surrogateescape"))
            print(f"  {total} reference(s) in {path.relative_to(REPO).as_posix()}")
        for number, line in enumerate(text.splitlines(), 1):
            for found in bare.finditer(line):
                print(f"  check by hand: {path.relative_to(REPO).as_posix()}:{number}: {found.group(1)}")


def apply() -> int:
    if git("status", "--porcelain", "--untracked-files=no", "--", "src", "tools", "docs"):
        print("refused: src, tools or docs has uncommitted changes")
        return 1
    moves = mapping()
    found = clashes(moves)
    if found:
        for line in found:
            print(f"clash: {line}")
        return 1
    for old, new in moves.items():
        git("mv", old, new)
    print(f"moved {len(moves)} files")
    names = {old.rsplit("/", 1)[-1].encode(): new.rsplit("/", 1)[-1].encode() for old, new in moves.items()}
    total = rewrite_includes(names)
    if not total:
        print("refused: no include was rewritten")
        return 1
    print(f"rewrote {total} include(s)")
    rewrite_text(stems(moves))
    return 0


def main() -> int:
    if sys.argv[1:] == ["check"]:
        return check()
    if sys.argv[1:] == ["apply"]:
        return apply()
    print(__doc__)
    return 2


if __name__ == "__main__":
    os.chdir(REPO)
    sys.exit(main())
