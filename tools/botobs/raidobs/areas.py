"""Ground that hits whoever stands on it, as raidobs.walks judges walks by."""
from __future__ import annotations

import math
from collections.abc import Callable
from dataclasses import dataclass

from .geometry import at, dist2
from .trace import Trace


@dataclass(frozen=True)
class Area:
    """Ground that hits from `start` to `stop`; `covers(point, when)` tells where it is. One that goes wherever its
    `bearer` goes hits the bearer anyway, so it asks no walk of that bot but one away from the others. `hits(guid, when)`
    leaves out whoever stands on the ground in another realm."""
    name: str
    start: int
    stop: int
    covers: Callable[[tuple, int], bool]
    bearer: int = 0
    yards: float = 0.0
    hits: Callable[[int, int], bool] | None = None


def circle(name: str, start: int, stop: int, centre: tuple, radius: float) -> Area:
    return Area(name, start, stop, lambda point, when: dist2(point, centre) <= radius)


def around(trace: Trace, name: str, start: int, stop: int, guid: int, radius: float) -> Area:
    """A circle that follows a unit."""
    def covers(point: tuple, when: int) -> bool:
        centre = at(trace, guid, when)
        return centre is not None and dist2(point, centre) <= radius
    return Area(name, start, stop, covers)


def cone(name: str, when: int, centre: tuple, facing: float, radius: float, degrees: float) -> Area:
    """What lands at `when` in front of a unit, `degrees` wide in all."""
    def covers(point: tuple, _: int) -> bool:
        turn = math.atan2(point[1] - centre[1], point[0] - centre[0]) - facing
        off = abs((turn + math.pi) % (2 * math.pi) - math.pi)
        return dist2(point, centre) <= radius and math.degrees(off) <= degrees / 2
    return Area(name, when, when, covers)
