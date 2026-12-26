from __future__ import annotations

import os
import pathlib
import subprocess
import threading
from typing import Callable

BUILD_IMAGE = "acore/ac-wotlk-build:master"
TOTAL_CORES = 8.0
MOST_EACH = 4.0
BUSY_CORES = 0.5
EVERY_S = 10.0


def docker(*args: str) -> str:
    done = subprocess.run(["docker", *args], capture_output=True, text=True, timeout=30)
    if done.returncode:
        raise OSError(f"docker {args[0]}: {done.stderr.strip() or done.returncode}")
    return done.stdout


def rows(text: str) -> list[list[str]]:
    return [line.split("|") for line in text.splitlines() if line.strip()]


class BuildCap:
    """Keeps all compile work beside the raids within TOTAL_CORES while the server lock is held."""

    def __init__(self, server_lock: pathlib.Path, build_lock: pathlib.Path, say: Callable[[str], None],
                 docker: Callable[..., str] = docker, host_cores: float | None = None):
        self.server_lock = server_lock
        self.build_lock = build_lock
        self.say = say
        self.docker = docker
        self.host_cores = float(host_cores or os.cpu_count() or 1)
        self.given: dict[str, tuple[float, float]] = {}
        self.failed = False
        self.ended = threading.Event()
        self.thread = threading.Thread(target=self.loop, daemon=True)

    def limits(self) -> dict[str, float]:
        ids = [cid for cid, image in rows(self.docker("ps", "--format", "{{.ID}}|{{.Image}}")) if image == BUILD_IMAGE]
        if not ids:
            return {}
        found = rows(self.docker("inspect", "-f", "{{.Id}}|{{.HostConfig.NanoCpus}}", *ids))
        return {cid[:12]: round(int(nano) / 1e9, 2) or self.host_cores for cid, nano in found}

    def busy(self, ids: list[str]) -> int:
        used = rows(self.docker("stats", "--no-stream", "--format", "{{.ID}}|{{.CPUPerc}}", *ids))
        return sum(float(cpu.rstrip("%")) / 100 >= BUSY_CORES for _, cpu in used)

    def step(self) -> None:
        limits = self.limits()
        self.given = {cid: pair for cid, pair in self.given.items() if cid in limits}
        if not limits:
            return
        room = TOTAL_CORES - (MOST_EACH if self.build_lock.is_dir() else 0)
        share = min(MOST_EACH, int(100 * room / max(1, self.busy(list(limits)))) / 100)
        for cid, now in limits.items():
            own, ours = self.given.get(cid, (now, now))
            if now != ours:
                own = now
            want = min(own, share)
            if want != now:
                self.docker("update", "--cpus", f"{want:g}", cid)
            self.given[cid] = (own, want)

    def restore(self) -> None:
        if not self.given:
            return
        limits = self.limits()
        for cid, (own, ours) in self.given.items():
            if limits.get(cid) == ours != own:
                self.docker("update", "--cpus", f"{own:g}", cid)
        self.given = {}

    def tick(self) -> None:
        try:
            self.step() if self.server_lock.is_dir() else self.restore()
        except (OSError, ValueError, subprocess.SubprocessError) as exc:
            if not self.failed:
                self.say(f"build cap: {exc}")
            self.failed = True

    def loop(self) -> None:
        while not self.ended.is_set():
            self.tick()
            self.ended.wait(EVERY_S)

    def __enter__(self) -> "BuildCap":
        self.thread.start()
        return self

    def __exit__(self, *exc) -> None:
        self.ended.set()
        self.thread.join(timeout=60)
        try:
            self.restore()
        except (OSError, ValueError, subprocess.SubprocessError) as error:
            self.say(f"build cap: {error}")
