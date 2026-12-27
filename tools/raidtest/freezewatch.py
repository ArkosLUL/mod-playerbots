#!/usr/bin/env python3
from __future__ import annotations

import argparse
import datetime
import pathlib
import subprocess
import sys
import threading
import time

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import soap  # noqa: E402
import winload  # noqa: E402

CONTAINER = "ac-worldserver"
LOCK_OWNER = pathlib.Path("G:/DevStuff/GitHub/.wave-loop/locks/server/owner")
STACKS = pathlib.Path(__file__).resolve().with_name("freezestacks.sh")
WORLD_STACK = pathlib.Path(__file__).resolve().with_name("worldstack.pl")
STARTUP_S = 90
IDLE_WCHANS = ("futex_wait_queue", "ep_poll", "do_epoll_wait", "hrtimer_nanosleep", "do_nanosleep",
               "do_sys_poll", "do_select", "pipe_read", "0")
SAMPLER = r'''
P=$(pgrep -o worldserver) || exit 3
echo "P $P"
while [ -d /proc/$P ]; do
  out="T $EPOCHREALTIME"
  for t in /proc/$P/task/*; do
    read -r line < $t/stat 2>/dev/null || continue
    read -r w < $t/wchan 2>/dev/null
    set -- ${line##*) }
    tid=${t##*/}
    if [ "$tid" = "$P" ] || [ "$1" = R ] || [ "$1" = D ] || { case " IDLE " in *" $w "*) false;; *) true;; esac; }; then
      out="$out|$tid $1 $w ${12} ${13}"
    fi
  done
  for k in cpu io memory; do read -r a b c d e < /proc/pressure/$k; out="$out|psi_$k ${e#total=}"; done
  echo "$out"
  sleep 0.5
done
'''.replace("IDLE", " ".join(IDLE_WCHANS))
DB = ("SELECT id, user, db, command, time, state, LEFT(info, 400) FROM information_schema.processlist "
      "WHERE command <> 'Sleep' AND id <> CONNECTION_ID(); "
      "SELECT trx_id, trx_state, trx_started, trx_wait_started, trx_rows_locked, LEFT(trx_query, 300) "
      "FROM information_schema.innodb_trx; "
      "SELECT * FROM performance_schema.data_lock_waits LIMIT 50;")


def utc(ts: float | None = None) -> str:
    return datetime.datetime.fromtimestamp(ts if ts is not None else time.time(),
                                           datetime.timezone.utc).strftime("%Y-%m-%d %H:%M:%S.%f")[:-3]


def restarting() -> bool:
    try:
        owner = LOCK_OWNER.read_text(encoding="utf-8")
    except OSError:
        return False
    return "rebuild for" in owner or "restart for" in owner


def stacks() -> str:
    try:
        done = subprocess.run(["docker", "exec", "-i", "-u", "root", CONTAINER, "bash", "-s"],
                              input=STACKS.read_text(encoding="utf-8"), capture_output=True, text=True, timeout=60)
        return done.stdout + (("\n[stderr]\n" + done.stderr) if done.stderr.strip() else "")
    except subprocess.TimeoutExpired:
        return "[timed out after 60 s]"


def run(cmd: list[str], timeout: float) -> str:
    try:
        done = subprocess.run(cmd, capture_output=True, text=True, errors="replace", timeout=timeout)
        return done.stdout + (("\n[stderr]\n" + done.stderr) if done.stderr.strip() else "")
    except subprocess.TimeoutExpired:
        return f"[timed out after {timeout} s]"


class Watch:
    def __init__(self, out: pathlib.Path, trigger_ms: int, max_stacks: int, hours: float):
        self.out = out
        self.hours = hours
        self.trigger_ms = trigger_ms
        self.max_stacks = max_stacks
        self.stack_runs = 0
        self.pid: str | None = None
        self.sent: float | None = None
        self.up_since: float | None = None
        self.captured = False
        self.lock = threading.Lock()
        self.client = soap.Client(timeout=300.0)

    def log(self, name: str, text: str) -> None:
        with self.lock, open(self.out / name, "a", encoding="utf-8") as fh:
            fh.write(text if text.endswith("\n") else text + "\n")

    def sampler(self) -> None:
        while True:
            proc = subprocess.Popen(["docker", "exec", "-u", "root", CONTAINER, "bash", "-c", SAMPLER],
                                    stdout=subprocess.PIPE, stderr=subprocess.DEVNULL, text=True)
            with open(self.out / "threads.log", "a", encoding="utf-8") as fh:
                for line in proc.stdout:
                    if line.startswith("P "):
                        self.pid = line.split()[1]
                        fh.write(f"{utc()} worldserver pid {self.pid}\n")
                    else:
                        fh.write(line)
                    fh.flush()
            proc.wait()
            self.pid = None
            time.sleep(5)

    def world_stacks(self) -> None:
        while True:
            with open(WORLD_STACK, "rb") as script:
                proc = subprocess.Popen(["docker", "exec", "-i", "-u", "root", CONTAINER, "perl", "-",
                                         str(self.trigger_ms / 1000), str(self.hours)],
                                        stdin=script, stdout=subprocess.PIPE, stderr=subprocess.DEVNULL, text=True)
            for line in proc.stdout:
                if line.startswith("SHOT "):
                    _, at, _, busy, _ = line.split()
                    line = f"{utc(float(at))} world thread busy for {busy} s\n"
                if line not in ("ALIVE\n", "END\n"):
                    self.log("world.log", line)
            proc.wait()
            time.sleep(5)

    def windows(self) -> None:
        load = winload.WinLoad()
        while True:
            time.sleep(1)
            self.log("windows.log", f"{utc()} {load.line()}")

    def pinger(self) -> None:
        while True:
            self.sent = time.time()
            self.captured = False
            try:
                self.client("server info")
                ok = True
            except Exception:
                ok = False
            back = time.time()
            sent, self.sent = self.sent, None
            ms = int((back - sent) * 1000)
            self.log("pings.log", f"{utc(sent)} {ms if ok else 'down'}")
            if not ok:
                self.up_since = None
            elif self.up_since is None:
                self.up_since = back
            elif ms >= self.trigger_ms:
                self.log("freezes.log", f"{utc(sent)} freeze {ms / 1000:.1f} s, captured: {self.captured}")
            time.sleep(max(0.0, 1.0 - (time.time() - sent)))

    def watchdog(self) -> None:
        while True:
            time.sleep(0.25)
            sent = self.sent
            if sent is None or self.captured or self.pid is None:
                continue
            if self.up_since is None or sent - self.up_since < STARTUP_S:
                continue
            if (time.time() - sent) * 1000 >= self.trigger_ms:
                self.captured = True
                if restarting():
                    self.log("freezes.log", f"{utc(sent)} late ping during a rebuild or restart, no capture")
                    continue
                threading.Thread(target=self.capture, args=(sent,), daemon=True).start()

    def capture(self, sent: float) -> None:
        stamp = datetime.datetime.fromtimestamp(sent, datetime.timezone.utc).strftime("%Y%m%d-%H%M%S")
        base = f"freeze-{stamp}"
        pid = self.pid
        jobs = {
            "db": ["docker", "exec", "ac-database", "sh", "-c",
                   f'mysql -uroot -p"$MYSQL_ROOT_PASSWORD" -t -e "{DB}" 2>&1 | grep -v "Using a password"'],
            "stats": ["docker", "stats", "--no-stream", "--format",
                      "{{.Name}} cpu={{.CPUPerc}} mem={{.MemUsage}} io={{.BlockIO}}"],
            "programs": winload.PROGRAMS,
        }
        results: dict[str, str] = {}
        workers = [threading.Thread(target=lambda k=k, c=c: results.__setitem__(k, run(c, 60)))
                   for k, c in jobs.items()]
        for w in workers:
            w.start()
        if self.stack_runs < self.max_stacks and pid:
            self.stack_runs += 1
            samples = []
            for _ in range(2):
                samples.append(f"===== sample {utc()}\n" + stacks())
                time.sleep(3)
            results["stacks"] = "\n".join(samples)
        for w in workers:
            w.join()
        results["log"] = run(["docker", "logs", "-t", "--tail", "120", CONTAINER], 30)
        for key, text in results.items():
            (self.out / f"{base}-{key}.txt").write_text(f"captured {utc()}, ping sent {utc(sent)}\n{text}",
                                                       encoding="utf-8")


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--out", required=True, type=pathlib.Path)
    ap.add_argument("--trigger-ms", type=int, default=2500)
    ap.add_argument("--max-stacks", type=int, default=40)
    ap.add_argument("--hours", type=float, default=24.0)
    args = ap.parse_args(argv)
    args.out.mkdir(parents=True, exist_ok=True)
    watch = Watch(args.out, args.trigger_ms, args.max_stacks, args.hours)
    for target in (watch.sampler, watch.world_stacks, watch.windows, watch.pinger, watch.watchdog):
        threading.Thread(target=target, daemon=True).start()
    time.sleep(args.hours * 3600)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
