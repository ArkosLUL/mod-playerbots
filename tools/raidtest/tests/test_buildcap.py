from __future__ import annotations

import pathlib
import sys
import tempfile
import unittest

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))
import buildcap  # noqa: E402


class FakeDocker:
    def __init__(self):
        self.limits: dict[str, float] = {}
        self.use: dict[str, float] = {}
        self.images: dict[str, str] = {}
        self.updates: list[tuple[str, float]] = []
        self.broken = False

    def add(self, cid: str, limit: float, use: float = 4.0, image: str = buildcap.BUILD_IMAGE) -> str:
        cid = cid.ljust(12, "0")
        self.limits[cid], self.use[cid], self.images[cid] = limit, use, image
        return cid

    def remove(self, cid: str) -> None:
        del self.limits[cid], self.use[cid], self.images[cid]

    def __call__(self, *args: str) -> str:
        if self.broken:
            raise OSError("docker ps: not running")
        if args[0] == "ps":
            return "".join(f"{cid}|{image}\n" for cid, image in self.images.items())
        if args[0] == "inspect":
            return "".join(f"{cid}ffff|{round(self.limits[cid] * 1e9)}\n" for cid in args[3:])
        if args[0] == "stats":
            return "".join(f"{cid}|{100 * self.use[cid]:.2f}%\n" for cid in args[4:])
        self.limits[args[3]] = float(args[2])
        self.updates.append((args[3], float(args[2])))
        return args[3]


class BuildCapTest(unittest.TestCase):
    def setUp(self):
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.server = pathlib.Path(folder.name) / "server"
        self.build = pathlib.Path(folder.name) / "build"
        self.server.mkdir()
        self.docker = FakeDocker()
        self.said: list[str] = []
        self.cap = buildcap.BuildCap(self.server, self.build, self.said.append, self.docker, host_cores=32)

    def test_two_checks_of_four_cores_keep_them(self):
        self.docker.add("a", 4)
        self.docker.add("b", 4)
        self.cap.tick()
        self.assertEqual(self.docker.updates, [])

    def test_a_build_beside_two_checks_shares_eight_cores_with_them(self):
        ids = [self.docker.add(name, 4) for name in "abc"]
        self.cap.tick()
        self.assertEqual([self.docker.limits[cid] for cid in ids], [2.66] * 3)
        self.docker.remove(ids[0])
        self.cap.tick()
        self.assertEqual([self.docker.limits[cid] for cid in ids[1:]], [4, 4])

    def test_a_build_without_a_limit_gets_one_and_all_cores_back_after_the_raids(self):
        cid = self.docker.add("a", 0, use=20)
        self.cap.tick()
        self.assertEqual(self.docker.limits[cid], 4)
        self.server.rmdir()
        self.cap.tick()
        self.assertEqual(self.docker.limits[cid], 32)

    def test_a_server_build_takes_four_of_the_eight_cores(self):
        ids = [self.docker.add(name, 4) for name in "ab"]
        self.build.mkdir()
        self.cap.tick()
        self.assertEqual([self.docker.limits[cid] for cid in ids], [2, 2])

    def test_idle_containers_take_no_share(self):
        ids = [self.docker.add("a", 4), self.docker.add("b", 4), self.docker.add("c", 3, use=0.1)]
        self.cap.tick()
        self.assertEqual([self.docker.limits[cid] for cid in ids], [4, 4, 3])

    def test_the_raid_server_is_never_capped(self):
        cid = self.docker.add("a", 0, use=16, image="acore/ac-wotlk-worldserver:master")
        self.cap.tick()
        self.assertEqual(self.docker.limits[cid], 0)

    def test_nothing_is_capped_without_raids(self):
        cid = self.docker.add("a", 0, use=20)
        self.server.rmdir()
        self.cap.tick()
        self.assertEqual(self.docker.limits[cid], 0)

    def test_a_limit_its_owner_changed_stays(self):
        ids = [self.docker.add(name, 4) for name in "abc"]
        self.cap.tick()
        self.docker.limits[ids[0]] = 1.0
        self.cap.tick()
        self.assertEqual(self.docker.limits[ids[0]], 1)
        self.server.rmdir()
        self.cap.tick()
        self.assertEqual([self.docker.limits[cid] for cid in ids], [1, 4, 4])

    def test_a_docker_failure_is_said_once_and_does_not_end_the_window(self):
        self.docker.broken = True
        self.cap.tick()
        self.cap.tick()
        self.assertEqual(self.said, ["build cap: docker ps: not running"])

    def test_leaving_gives_the_limits_back(self):
        ids = [self.docker.add(name, 4) for name in "abc"]
        with self.cap:
            for _ in range(500):
                if self.docker.limits[ids[2]] == 2.66:
                    break
                self.cap.ended.wait(0.01)
            self.assertEqual(self.docker.limits[ids[2]], 2.66)
        self.assertEqual([self.docker.limits[cid] for cid in ids], [4, 4, 4])


if __name__ == "__main__":
    unittest.main()
