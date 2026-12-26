"""Where the module checkout and its traces live, worked out once so moving a file cannot break it."""
from __future__ import annotations

import pathlib
import re

REPO = pathlib.Path(__file__).resolve().parents[3]
SRC_ROOT = REPO / "src"
RAID_ROOT = SRC_ROOT / "Ai" / "Raid"
PROC_CATALOGUE = REPO / "tools" / "botobs" / "fixtures" / "untargeted-procs.json"
# env/ belongs to the server checkout two levels up, not to this module
LOG_ROOT = REPO.parents[1] / "env" / "dist" / "logs" / "botobs"
SERVER_LOCK = pathlib.Path("G:/DevStuff/GitHub/.wave-loop/locks/server")


def _only(found: list[pathlib.Path], what: str, raid: str) -> pathlib.Path:
    if len(found) != 1:
        raise FileNotFoundError(f"expected one source {what} under {RAID_ROOT / raid}, found {len(found)}: "
                                f"{', '.join(p.name for p in found)}")
    return found[0]


def raid_source_or_missing(raid: str, name: str) -> pathlib.Path:
    found = sorted((RAID_ROOT / raid).rglob(name))
    if len(found) > 1:
        _only(found, f"named {name}", raid)
    return found[0] if found else RAID_ROOT / raid / name


def raid_sources_defining(raid: str, pattern: str) -> list[pathlib.Path]:
    regex = re.compile(pattern)
    return [path for path in sorted((RAID_ROOT / raid).rglob("*"))
            if path.suffix in (".h", ".cpp") and regex.search(path.read_text(encoding="utf-8", errors="replace"))]


def raid_source_defining(raid: str, pattern: str) -> pathlib.Path:
    return _only(raid_sources_defining(raid, pattern), f"matching {pattern}", raid)


def raid_source_defining_or_missing(raid: str, pattern: str) -> pathlib.Path:
    found = raid_sources_defining(raid, pattern)
    if len(found) > 1:
        _only(found, f"matching {pattern}", raid)
    return found[0] if found else RAID_ROOT / raid / "missing"
