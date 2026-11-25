"""Phase 1 of raid-file-layout.PLAN.md: move src/Ai/Raid/{Uld,ToC,ICC} into one folder per boss.

    python -I docs/plans/raid-file-layout/move.py check           mapping summary, fails on an unmapped file
    python -I docs/plans/raid-file-layout/move.py faces [--write] brain headers included across folders; --write
                                                                  adds each folder's face and repoints them
    python -I docs/plans/raid-file-layout/move.py apply RAID      git mv one raid, then rewrite path references
"""
from __future__ import annotations

import os
import pathlib
import re
import subprocess
import sys
from collections import defaultdict

REPO = pathlib.Path(__file__).resolve().parents[3]
RAIDS = ("Uld", "ToC", "ICC")
LAYERS = ("Action", "Trigger", "Multiplier", "Definition", "Util")
STEM_FILE = re.compile(r"^(Uld|ToC|ICC)(Actions|Triggers|Multipliers|Definition|Encounter|Helpers)_(\w+)\.(h|cpp)$")
BRAIN_FILE = re.compile(r"^(?:UldEncounter|ToCHelpers|ICCHelpers)_(?!Shared\.h$)(\w+)\.h$")

ROOT = {
    "Uld": {"UldActionContext.h", "UldStrategy.h", "UldStrategy.cpp", "UldTriggerContext.h", "UldValueContext.h",
            "UldActions.h", "UldTriggers.h", "UldMultipliers.h", "UldDefinitions.h"},
    "ToC": {"ToCRaidActionContext.h", "ToCRaidStrategy.h", "ToCRaidStrategy.cpp", "ToCRaidTriggerContext.h",
            "ToCDefinitions.h"},
    "ICC": {"ICCActionContext.h", "ICCStrategy.h", "ICCStrategy.cpp", "ICCTriggerContext.h",
            "ICCActions.h", "ICCTriggers.h", "ICCMultipliers.h", "ICCDefinitions.h"},
}
NAMED = {
    "Uld": {"UldEncounterGate.h": "Shared", "UldBotScripts.cpp": "Shared", "UldData.h": "Shared",
            "UldHardMode.h": "Shared", "UldHardMode.cpp": "Shared", "UldScripts.h": "Shared",
            "UldTargets.h": "Shared", "UldTargets.cpp": "Shared", "UldYoggSaronPile.h": "YoggSaron"},
    "ToC": {"ToCAnubarakKitePlanner.h": "Anubarak", "ToCAnubarakPursuit.h": "Anubarak",
            "ToCFactionChampionsGripChain.h": "FactionChampions", "ToCData.h": "Shared", "ToCData.cpp": "Shared",
            "ToCEncounterGate.h": "Shared", "ToCEncounterGate.cpp": "Shared"},
    "ICC": {"ICCData.h": "Shared", "ICCEncounterGate.h": "Shared", "ICCScripts.h": "Shared",
            "ICCScripts.cpp": "Shared", "ICCSeams.h": "Shared", "ICCSeams.cpp": "Shared"},
}
STEM_FOLDER = {
    "Uld": {},
    "ToC": {"FactionChampionsBall": "FactionChampions", "FactionChampionsDefence": "FactionChampions",
            "Gormok": "NorthrendBeasts", "Icehowl": "NorthrendBeasts", "Jormungars": "NorthrendBeasts",
            "Staging": "RaidWide", "Opener": "RaidWide", "ResistAura": "RaidWide"},
    "ICC": {"LichKingLate": "LichKing", "SindragosaAdds": "Sindragosa", "SindragosaDrakes": "Sindragosa",
            "SindragosaGauntlet": "Sindragosa", "SvalnaGauntlet": "Svalna", "HeroicBuffs": "RaidWide"},
}
FACE = re.compile(r"^(Uld|ToC|ICC)(\w+)\.h$")
LICENSE_SOURCE = REPO / "src" / "Ai" / "Raid" / "RaidEncounter.h"

PERMANENT_DOCS = ("docs/README.md", "docs/raids", "docs/engine", "docs/systems", "docs/classes")
LIVE_PLANS = ("docs/plans/icc-rebuild/icc-rebuild.PLAN.md", "docs/plans/raid-test-runs/raid-test-runs.PLAN.md")
REWRITE_TOOLS = ("tools",)
LEFTOVER = re.compile(r"\b(?:Uld|ToC|ICC)/(?:Action|Trigger|Multiplier|Definition|Util)\b[^\s`)\]]*"
                      r"|\b(?:Action|Trigger|Multiplier|Definition|Util)/(?:Uld|ToC|ICC)[^\s`)\]]*"
                      r"|src/Ai/Raid/(?:Uld|ToC|ICC)/\*/[^\s`)\]]*")
LAYER_REF = re.compile(r"\b(Action|Trigger|Multiplier|Definition|Util)/((Uld|ToC|ICC)\w+)(?![\w<])")
ICC_CODE_GLOB = re.compile(r"src/Ai/Raid/ICC/\*/ICC\*_([A-Za-z]+?)\*?\.\*")


def git(*args: str) -> str:
    return subprocess.run(["git", "-C", str(REPO), *args], check=True, capture_output=True, text=True).stdout


def tracked(raid: str) -> list[str]:
    listed = git("ls-files", "--cached", "--others", "--exclude-standard", f"src/Ai/Raid/{raid}")
    return sorted({line for line in listed.splitlines() if line})


def folder_for(raid: str, name: str, faces: set[str]) -> str:
    if name in ROOT[raid]:
        return ""
    if name in NAMED[raid]:
        return NAMED[raid][name]
    stem = STEM_FILE.match(name)
    if stem:
        if stem.group(3) == "Shared":
            return "Shared"
        return STEM_FOLDER[raid].get(stem.group(3), stem.group(3))
    face = FACE.match(name)
    if face and face.group(2) in faces:
        return face.group(2)
    raise LookupError(f"{raid}: no folder for {name}")


def folders(raid: str) -> set[str]:
    out = set()
    for rel in tracked(raid):
        stem = STEM_FILE.match(rel.rsplit("/", 1)[-1])
        if stem and stem.group(3) != "Shared":
            out.add(STEM_FOLDER[raid].get(stem.group(3), stem.group(3)))
    return out


def mapping(raid: str) -> dict[str, str]:
    known = folders(raid)
    out = {}
    for rel in tracked(raid):
        name = rel.rsplit("/", 1)[-1]
        folder = folder_for(raid, name, known)
        out[rel] = "/".join(part for part in (f"src/Ai/Raid/{raid}", folder, name) if part)
    targets = defaultdict(list)
    for old, new in out.items():
        targets[new].append(old)
    clashes = {new: olds for new, olds in targets.items() if len(olds) > 1}
    if clashes:
        raise LookupError(f"{raid}: several files land on one path: {clashes}")
    return out


def check() -> int:
    for raid in RAIDS:
        moves = mapping(raid)
        per_folder = defaultdict(int)
        for new in moves.values():
            rest = new[len(f"src/Ai/Raid/{raid}/"):]
            per_folder[rest.rsplit("/", 1)[0] if "/" in rest else "(root)"] += 1
        print(f"{raid}: {len(moves)} files, {sum(1 for o, n in moves.items() if o != n)} move")
        for folder, count in sorted(per_folder.items()):
            print(f"  {folder}: {count}")
    return 0


def includes(path: pathlib.Path) -> list[str]:
    text = path.read_text(encoding="utf-8", errors="replace")
    return re.findall(r'^\s*#\s*include\s*"([^"]+)"', text, re.M)


def cross_folder_brains() -> tuple[dict[str, set[tuple[str, str]]], dict[str, str]]:
    where = {}
    for raid in RAIDS:
        for old, new in mapping(raid).items():
            where[old.rsplit("/", 1)[-1]] = new
    needed = defaultdict(set)
    for path in sorted((REPO / "src").rglob("*")):
        if path.suffix not in (".h", ".cpp"):
            continue
        rel = path.relative_to(REPO).as_posix()
        own = where.get(path.name, rel).rsplit("/", 1)[0]
        for name in includes(path):
            target = where.get(name.rsplit("/", 1)[-1])
            brain = BRAIN_FILE.match(name.rsplit("/", 1)[-1])
            if target and brain and target.rsplit("/", 1)[0] != own:
                raid, folder = target.split("/")[3], target.split("/")[4]
                needed[f"{raid}{folder}.h"].add((rel, name))
    current = {name: old for raid in RAIDS for old in tracked(raid) for name in [old.rsplit("/", 1)[-1]]}
    return needed, current


def face_text(face: str, brains: list[str], license_lines: list[bytes], eol: bytes) -> bytes:
    guard = f"PLAYERBOTS_{face[:-2].upper()}_H".encode()
    lines = [*license_lines, b"", b"#ifndef " + guard, b"#define " + guard, b""]
    lines += [f'#include "{brain}"'.encode() for brain in sorted(brains)]
    lines += [b"", b"#endif", b""]
    return eol.join(lines)


def _bare(line: bytes) -> bytes:
    return line.rstrip(b"\r").strip()


def repoint_text(data: bytes, brains: set[str], face: str, own: str | None) -> bytes | None:
    lines = data.split(b"\n")
    wanted = {f'#include "{brain}"'.encode() for brain in brains}
    face_line = f'#include "{face}"'.encode()
    hits = [i for i, line in enumerate(lines) if _bare(line) in wanted]
    if not hits:
        return None
    ending = b"\r" if lines[hits[0]].endswith(b"\r") else b""
    out = [line for i, line in enumerate(lines) if i not in set(hits)]
    if any(_bare(line) == face_line for line in out):
        return b"\n".join(out)
    start = end = hits[0]
    while start > 0 and _bare(out[start - 1]).startswith(b'#include "'):
        start -= 1
    while end < len(out) and _bare(out[end]).startswith(b'#include "'):
        end += 1
    if own and start < end and _bare(out[start]) == f'#include "{own}"'.encode():
        start += 1
    insert = start
    while insert < end and _bare(out[insert]).lower() < face_line.lower():
        insert += 1
    out.insert(insert, face_line + ending)
    return b"\n".join(out)


def repoint(path: pathlib.Path, brains: set[str], face: str) -> bool:
    own = f"{path.stem}.h" if path.suffix == ".cpp" else None
    data = repoint_text(path.read_bytes(), brains, face, own)
    if data is None:
        return False
    path.write_bytes(data)
    return True


def faces(write: bool) -> int:
    needed, current = cross_folder_brains()
    for face, users in sorted(needed.items()):
        print(face)
        for rel, name in sorted(users):
            print(f"  {rel} -> {name}")
    if not write:
        return 0
    brains_of = defaultdict(list)
    for raid in RAIDS:
        for old, new in mapping(raid).items():
            name = old.rsplit("/", 1)[-1]
            if BRAIN_FILE.match(name):
                brains_of[f"{raid}{new.split('/')[4]}.h"].append(name)
    existing = {name for name in current if name in brains_of}
    for face in sorted(set(needed) | existing):
        users = needed.get(face, set())
        brains = sorted(brains_of[face])
        home = REPO / current[brains[0]]
        target = REPO / current[face] if face in current else home.parent / face
        eol = b"\r\n" if b"\r\n" in home.read_bytes() else b"\n"
        license_lines = [line.rstrip(b"\r") for line in LICENSE_SOURCE.read_bytes().split(b"\n")[:5]]
        if not license_lines[0].startswith(b"/*") or not license_lines[4].startswith(b" */"):
            raise LookupError(f"{LICENSE_SOURCE.name} does not open with the 5-line license header")
        target.write_bytes(face_text(face, brains, license_lines, eol))
        for rel, _ in sorted(users):
            repoint(REPO / rel, set(brains), face)
        print(f"wrote {target.relative_to(REPO).as_posix()}")
    return 0


def rewrite_targets() -> list[pathlib.Path]:
    out = []
    for entry in (*PERMANENT_DOCS, *LIVE_PLANS, *REWRITE_TOOLS):
        path = REPO / entry
        if path.is_file():
            out.append(path)
        elif path.is_dir():
            out += [p for p in path.rglob("*") if p.is_file() and p.suffix in (".md", ".py", ".sh", ".cpp", ".h")]
    return sorted(set(out))


def apply(raid: str) -> int:
    if git("status", "--porcelain", "--", f"src/Ai/Raid/{raid}"):
        print(f"refused: src/Ai/Raid/{raid} has uncommitted changes")
        return 1
    moves = {old: new for old, new in mapping(raid).items() if old != new}
    for old, new in moves.items():
        (REPO / new).parent.mkdir(parents=True, exist_ok=True)
        git("mv", old, new)
    for layer in LAYERS:
        folder = REPO / "src" / "Ai" / "Raid" / raid / layer
        if folder.is_dir() and not any(folder.iterdir()):
            folder.rmdir()
    print(f"{raid}: moved {len(moves)} files")

    pairs = sorted(((old[len("src/Ai/Raid/"):], new[len("src/Ai/Raid/"):]) for old, new in moves.items()),
                   key=lambda pair: -len(pair[0]))
    homes = {}
    for old, new in moves.items():
        layer, name = old.split("/")[-2], old.rsplit("/", 1)[-1].split(".", 1)[0]
        homes[(layer, name)] = new.split("/")[4] if new.count("/") > 4 else ""

    def layer_ref(found: re.Match) -> str:
        if found.group(3) != raid or (found.group(1), found.group(2)) not in homes:
            return found.group(0)
        folder = homes[(found.group(1), found.group(2))]
        return f"{folder}/{found.group(2)}" if folder else found.group(2)

    def code_glob(found: re.Match) -> str:
        stem = found.group(1)
        return f"src/Ai/Raid/ICC/{STEM_FOLDER['ICC'].get(stem, stem)}/"

    for path in rewrite_targets():
        data = path.read_bytes()
        total = 0
        for old, new in pairs:
            count = data.count(old.encode())
            if count:
                data = data.replace(old.encode(), new.encode())
                total += count
        text = data.decode("utf-8", "surrogateescape")
        text, refs = LAYER_REF.subn(layer_ref, text)
        globs = 0
        if raid == "ICC":
            text, globs = ICC_CODE_GLOB.subn(code_glob, text)
        changed = text.encode("utf-8", "surrogateescape")
        if changed != data or total:
            path.write_bytes(changed)
            print(f"  rewrote {total} path(s), {refs} layer ref(s), {globs} code glob(s) in "
                  f"{path.relative_to(REPO).as_posix()}")

    leftovers = []
    for path in rewrite_targets():
        text = path.read_text(encoding="utf-8", errors="replace")
        for number, line in enumerate(text.splitlines(), 1):
            for found in LEFTOVER.finditer(line):
                if raid in found.group(0):
                    leftovers.append(f"{path.relative_to(REPO).as_posix()}:{number}: {found.group(0)}")
    if leftovers:
        print(f"  {len(leftovers)} layer-folder reference(s) left to fix by hand:")
        for line in leftovers:
            print(f"    {line}")
    return 0


def main() -> int:
    if len(sys.argv) >= 2 and sys.argv[1] == "check":
        return check()
    if len(sys.argv) >= 2 and sys.argv[1] == "faces":
        return faces(write=sys.argv[2:] == ["--write"])
    if len(sys.argv) == 3 and sys.argv[1] == "apply" and sys.argv[2] in RAIDS:
        return apply(sys.argv[2])
    print(__doc__)
    return 2


if __name__ == "__main__":
    os.chdir(REPO)
    sys.exit(main())
