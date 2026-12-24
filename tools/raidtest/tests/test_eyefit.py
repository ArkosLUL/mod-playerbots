from __future__ import annotations

import json
import math
import pathlib
import sys
import tempfile
import unittest
from unittest import mock

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

import eyefit  # noqa: E402
from raidobs import overhead  # noqa: E402
from raidobs.trace import Trace  # noqa: E402

try:
    import cv2  # noqa: F401
    import numpy as np
except ImportError:
    np = None

SAVED = overhead.Camera(0.0, 0.0, 60.0, 0.0, 15.0, math.radians(88.4))
WALK = [[(3.0 * bot - 12 + step, 2.0 * bot - 9 - step, 0.0) for bot in range(10)] for step in range(8)]


def busy(camera: overhead.Camera, stands: list) -> list:
    size = (overhead.VIDEO_HEIGHT // eyefit.HALF, overhead.VIDEO_WIDTH // eyefit.HALF, 3)
    frames = []
    for points in stands:
        frame = np.zeros(size, np.uint8)
        for x, y, z in points:
            spot = camera.project(x, y, z + overhead.BODY_LIFT_YD)
            column, line = spot[0] // eyefit.HALF, spot[1] // eyefit.HALF
            frame[line - 4:line + 5, column - 4:column + 5] = 200
        frames.append(frame)
    return eyefit.busy_spots(frames)


@unittest.skipIf(np is None, "needs numpy and cv2")
class BestCamera(unittest.TestCase):
    def test_an_eye_pulled_in_by_a_ceiling_is_found(self):
        real = overhead.Camera(0.0, 0.0, 60.0, 0.0, 2.0, math.radians(88.4))
        found = eyefit.best_camera(SAVED, WALK, busy(real, WALK))
        self.assertAlmostEqual(found.distance, 2.0, delta=1.0)

    def test_an_eye_pulled_in_and_aside_is_found(self):
        real = overhead.Camera(0.8, -0.6, 60.0, 0.0, 1.0, math.radians(88.4))
        found = eyefit.best_camera(SAVED, WALK, busy(real, WALK))
        for x, y in ((12.0, 9.0), (-12.0, -9.0), (0.0, 0.0)):
            self.assertLess(math.dist(found.project(x, y, 0.0), real.project(x, y, 0.0)), overhead.MARK_PX / 2)
            self.assertGreater(math.dist(SAVED.project(x, y, 0.0), real.project(x, y, 0.0)), overhead.MARK_PX / 2)

    def test_an_eye_where_it_belongs_stays(self):
        self.assertEqual(eyefit.best_camera(SAVED, WALK, busy(SAVED, WALK)), SAVED)

    def test_too_few_standing_bots_are_no_ground_for_a_fit(self):
        with self.assertRaises(eyefit.FitError):
            eyefit.best_camera(SAVED, WALK[:2], busy(SAVED, WALK[:2]))


class Standing(unittest.TestCase):
    def test_only_living_bots_that_have_not_moved_count(self):
        def row(guid, x, hp=100):
            return [guid, x, 0.0, 0.0, 0.0, hp]

        records = [{"v": 20, "e": "hdr", "ts": 1, "roster": [{"g": g, "n": str(g), "c": 5, "s": 1, "r": "heal"}
                                                             for g in (1, 2, 3)]}]
        records += [{"t": t, "e": "snap", "u": [row(1, 5.0), row(2, t / 200), row(3, 9.0, 0)]}
                    for t in range(0, 4000, 200)]
        with tempfile.TemporaryDirectory() as folder:
            path = pathlib.Path(folder) / "pull.ndjson"
            path.write_text("".join(json.dumps(rec) + "\n" for rec in records), encoding="utf-8")
            stands = eyefit.Stands(Trace(path))
        self.assertEqual(stands.still(2000), [(5.0, 0.0, 0.0)])


class Fitted(unittest.TestCase):
    def test_a_host_without_the_picture_libraries_says_so(self):
        with mock.patch.dict(sys.modules, {"cv2": None}), self.assertRaises(eyefit.FitError):
            eyefit.fitted(SAVED, None, pathlib.Path("pull1.mkv"), 0)


if __name__ == "__main__":
    unittest.main()
