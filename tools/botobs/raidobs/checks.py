"""Every boss reader's guide checks in one shape, whichever way its --guide section builds them.

A reader gives finished rows from guide_lines(trace) or guide_rows(trace), or a GUIDE table of entries
holding a name and a function to run. In each row the name comes first, and one other field is the verdict: a
word out of VERDICTS, or True, False or None.
"""
from __future__ import annotations

from .trace import Trace

PASS, FAIL, NONE = "PASS", "FAIL", "n/a"
VERDICTS = {"pass": PASS, "fail": FAIL, "n/a": NONE, "-": NONE}


def has_checks(reader) -> bool:
    return any(hasattr(reader, name) for name in ("guide_lines", "guide_rows", "GUIDE"))


def rows_of(reader, trace: Trace) -> list[tuple]:
    for name in ("guide_lines", "guide_rows"):
        if hasattr(reader, name):
            return [tuple(row) for row in getattr(reader, name)(trace)]
    source = reader.guide_figures(trace) if hasattr(reader, "guide_figures") else trace
    return [(entry[0], *next(part for part in entry if callable(part))(source)) for entry in reader.GUIDE]


def verdict_of(row: tuple) -> str:
    for part in row[1:]:
        if part is None or isinstance(part, bool):
            return NONE if part is None else PASS if part else FAIL
        if isinstance(part, str) and part.lower() in VERDICTS:
            return VERDICTS[part.lower()]
    raise ValueError(f"no verdict in the guide row {row!r}")


def guide_checks(reader, trace: Trace) -> dict[str, str]:
    return {row[0]: verdict_of(row) for row in rows_of(reader, trace)}
