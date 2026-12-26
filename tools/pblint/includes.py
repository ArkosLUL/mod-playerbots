"""The include block at the top of a file, in the order of AzerothCore's code standards.

`.clang-format` sorts the same way. Includes inside an `#if`, inside a `clang-format off` region or below
the first line of code are left alone.
"""
from __future__ import annotations

import pathlib
import re
from typing import NamedTuple

from cpptext import Finding

RE_INCLUDE = re.compile(r'#\s*include\s*([<"])([^>"]+)[>"]')
RE_IF = re.compile(r"#\s*if")
RE_IFNDEF = re.compile(r"#\s*ifndef\b")
RE_ENDIF = re.compile(r"#\s*endif\b")
RE_FORMAT_SWITCH = re.compile(r"clang-format (on|off)\b")

BUNDLED = ("G3D/",)
ORDER = ("AzerothCore reviewers want one block, no blank lines: the .cpp's own header, project headers in ASCII "
         "order, library headers")


class Include(NamedTuple):
    line: int
    written: str
    name: str
    library: bool
    gap: bool


def include_block(src) -> list[Include]:
    out: list[Include] = []
    guard_open = src.path.suffix in (".h", ".hpp")
    depth, gap, off = 0, False, False
    for number, (raw, code) in enumerate(zip(src.raw.splitlines(), src.lines), 1):
        switch = RE_FORMAT_SWITCH.search(raw)
        if switch:
            off = switch.group(1) == "off"
        code = code.strip()
        if not code:
            gap = gap or not raw.strip()
            continue
        if not code.startswith("#"):
            break
        include = RE_INCLUDE.match(code)
        if RE_IFNDEF.match(code) and guard_open and not out:
            guard_open = False
        elif RE_IF.match(code):
            depth, gap = depth + 1, True
        elif RE_ENDIF.match(code):
            depth -= 1
        elif include and not depth and not off:
            quote, name = include.groups()
            written = f'"{name}"' if quote == '"' else f"<{name}>"
            out.append(Include(number, written, name, quote == "<" or name.startswith(BUNDLED), gap))
            gap = False
    return out


def check_include_order(sources, world) -> list[Finding]:
    out = []

    def report(src, include: Include, problem: str) -> None:
        out.append(Finding("include-order", src.rel, include.line, f"{include.written} {problem}. {ORDER}",
                           key="include-order"))

    for src in sources:
        includes = include_block(src)
        own = None
        if src.path.suffix == ".cpp":
            stem = src.path.stem.lower()
            own = next((i for i in includes if not i.library and pathlib.PurePosixPath(i.name).stem.lower() == stem),
                       None)
        if own and own is not includes[0]:
            report(src, own, "is the file's own header and belongs first")
        rest = [include for include in includes if include is not own]
        for before, include in zip(rest, rest[1:]):
            if (include.library, include.name) < (before.library, before.name):
                report(src, include, f"belongs above {before.written}")
        for include in includes[1:]:
            if include.gap:
                report(src, include, "is cut off from the include above it")
    return out
