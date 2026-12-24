from __future__ import annotations

import bisect
import dataclasses
import math
import pathlib
import sys

BOTOBS = pathlib.Path(__file__).resolve().parents[1] / "botobs"
if str(BOTOBS) not in sys.path:
    sys.path.insert(0, str(BOTOBS))

from raidobs import overhead  # noqa: E402
from raidobs.subtitles import HP_COLUMN  # noqa: E402
from raidobs.trace import Trace  # noqa: E402

FRAMES = 28
HALF = 2
MARGIN_MS = 4000
STILL_LOOKBACK_MS = (1200, 600)
STILL_LOOKAHEAD_MS = 300
STILL_YD = 0.3
MIN_STANDS = 60
STEP_YD = 0.5
SHIFT_YD = 0.2
SHIFT_STEPS = 4
ROUNDS = 2
NEAR_YD = 3.0
BETTER = 1.10
DIFF_CAP = 80
BLUR_PX = 4

Point = tuple[float, float, float]


class FitError(Exception):
    pass


class Stands:
    def __init__(self, trace: Trace):
        members = set(overhead.bots(trace))
        self.snaps = [(snap["t"], {row[0]: tuple(row[1:4]) for row in snap.get("u", [])
                                   if row[0] in members and len(row) > HP_COLUMN and row[HP_COLUMN] > 0})
                      for snap in trace.of("snap")]
        self.times = [t for t, _ in self.snaps]

    def at(self, t: float) -> dict[int, Point]:
        return self.snaps[max(0, bisect.bisect_right(self.times, t) - 1)][1]

    def still(self, t: float) -> list[Point]:
        here = self.at(t)
        others = [self.at(t - back) for back in STILL_LOOKBACK_MS] + [self.at(t + STILL_LOOKAHEAD_MS)]
        return [spot for guid, spot in here.items()
                if all(guid in other and math.dist(spot, other[guid]) < STILL_YD for other in others)]


def busy_spots(frames: list):
    import cv2
    import numpy as np

    stack = np.stack(frames)
    middle = len(frames) // 2
    background = np.partition(stack, middle, axis=0)[middle].astype(np.int16)
    return [cv2.GaussianBlur(np.minimum(np.abs(frame - background).max(2), DIFF_CAP).astype(np.float32), (0, 0),
                             BLUR_PX) for frame in stack]


def score(camera: overhead.Camera, stands: list[list[Point]], busy: list) -> float:
    total, count = 0.0, 0
    for points, picture in zip(stands, busy):
        for x, y, z in points:
            count += 1
            spot = camera.project(x, y, z + overhead.BODY_LIFT_YD)
            if spot is not None:
                total += float(picture[spot[1] // HALF, spot[0] // HALF])
    return total / count if count else 0.0


def raised(camera: overhead.Camera, limit: float) -> list[overhead.Camera]:
    return [dataclasses.replace(camera, distance=step * STEP_YD) for step in range(int(limit / STEP_YD) + 1)]


def shifted(camera: overhead.Camera, heading: float) -> list[overhead.Camera]:
    return [dataclasses.replace(camera, x=camera.x + step * SHIFT_YD * math.cos(heading),
                                y=camera.y + step * SHIFT_YD * math.sin(heading))
            for step in range(-SHIFT_STEPS, SHIFT_STEPS + 1)]


def best_camera(camera: overhead.Camera, stands: list[list[Point]], busy: list) -> overhead.Camera:
    if sum(len(points) for points in stands) < MIN_STANDS:
        raise FitError("too few bots stand still")

    def fit(tries: list[overhead.Camera]) -> overhead.Camera:
        return max(tries, key=lambda each: score(each, stands, busy))

    def centred(found: overhead.Camera) -> overhead.Camera:
        for _ in range(ROUNDS):
            for heading in (camera.o + camera.yaw, camera.o + camera.yaw + math.pi / 2):
                found = fit(shifted(found, heading))
        return found

    tries = raised(camera, camera.distance)
    best = fit(tries)
    if score(best, stands, busy) < BETTER * score(camera, stands, busy):
        return camera
    return fit([centred(each) for each in tries if abs(each.distance - best.distance) <= NEAR_YD])


def frames_at(video: pathlib.Path, wanted: list[float]) -> list:
    import cv2

    capture = cv2.VideoCapture(str(video))
    out = []
    try:
        for ms in wanted:
            capture.set(cv2.CAP_PROP_POS_MSEC, ms)
            ok, frame = capture.read()
            size = (overhead.VIDEO_WIDTH // HALF, overhead.VIDEO_HEIGHT // HALF)
            out.append(cv2.resize(frame, size, interpolation=cv2.INTER_AREA) if ok else None)
    finally:
        capture.release()
    return out


def fitted(camera: overhead.Camera, trace: Trace, video: pathlib.Path, clip_from: int) -> overhead.Camera:
    try:
        import cv2  # noqa: F401
        import numpy  # noqa: F401
    except ImportError as exc:
        raise FitError(str(exc)) from None

    stands = Stands(trace)
    if not stands.times or stands.times[-1] <= 3 * MARGIN_MS:
        raise FitError("the pull is too short")
    first, last = MARGIN_MS, stands.times[-1] - MARGIN_MS
    times = [first + (last - first) * number / (FRAMES - 1) for number in range(FRAMES)]
    pairs = [(t, frame) for t, frame in zip(times, frames_at(video, [t - clip_from for t in times]))
             if frame is not None]
    if len(pairs) < FRAMES // 2:
        raise FitError(f"{video.name} gave {len(pairs)} of {FRAMES} frames")
    return best_camera(camera, [stands.still(t) for t, _ in pairs], busy_spots([frame for _, frame in pairs]))
