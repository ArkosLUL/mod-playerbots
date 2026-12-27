import collections
import ctypes
import json
import pathlib
import statistics
import sys
import time

ctypes.windll.kernel32.SetPriorityClass(ctypes.windll.kernel32.GetCurrentProcess(), 0x00100000)
sys.path.insert(0, sys.argv[1])
from raidobs.trace import Trace

BOTOBS = pathlib.Path(sys.argv[2])
DIFF = int(sys.argv[3])
PER_BOSS = int(sys.argv[4])
SLUGS = sys.argv[5].split(",")
ROSTER_PREFIX = sys.argv[6]
IDLE_MS = 3000


def epoch(path):
    return int(path.stem.rsplit("_", 1)[1])


def ended(path):
    with path.open("rb") as fh:
        fh.seek(0, 2)
        size = fh.tell()
        fh.seek(max(0, size - 400))
        tail = fh.read().decode("utf-8", "replace").strip().splitlines()
    try:
        rec = json.loads(tail[-1])
    except (json.JSONDecodeError, IndexError):
        return None
    return rec if rec.get("e") == "end" else None


def newest(slug):
    files = sorted(BOTOBS.glob(f"*_{slug}_*.ndjson"), key=epoch, reverse=True)
    out = []
    for path in files[:400]:
        end = ended(path)
        if not end or end.get("out") not in ("kill", "wipe") or end["t"] < 90000:
            continue
        with path.open("r", encoding="utf-8", errors="replace") as fh:
            head = json.loads(fh.readline())
        names = [m["n"] for m in head.get("roster", [])]
        if head.get("diff") != DIFF or not any(n.startswith(ROSTER_PREFIX) for n in names):
            continue
        out.append((path, end))
        if len(out) >= PER_BOSS:
            break
    return out


def measure(path, end):
    trace = Trace(path)
    dps = {g for g, r in trace.roles.items() if r in ("melee", "ranged")}
    last, idle_start = {}, {}
    sums = collections.Counter()
    on = collections.Counter()
    minute = collections.defaultdict(collections.Counter)
    for rec in trace.records:
        if rec.get("e") != "snap" or rec["t"] < 0 or rec["t"] > end["t"]:
            continue
        t = rec["t"]
        for row in rec.get("u", []):
            guid = row[0]
            if guid not in dps or len(row) < 12:
                continue
            prev = last.get(guid)
            last[guid] = (t, row)
            if prev is None or not 0 < t - prev[0] <= 2000 or prev[1][5] <= 0:
                idle_start[guid] = t
                continue
            dt = t - prev[0]
            gained = max(0, row[11] - prev[1][11])
            sums["alive"] += dt
            sums["dealt"] += gained
            minute[t // 60000]["alive"] += dt
            minute[t // 60000]["dealt"] += gained
            target = prev[1][7]
            on["boss" if target in trace.bosses else "none" if not target else "add"] += gained
            on["t_boss" if target in trace.bosses else "t_none" if not target else "t_add"] += dt
            if prev[1][8]:
                sums["moving"] += dt
                sums["moving_dealt"] += gained
            else:
                sums["still_dealt"] += gained
                sums["still"] += dt
            if gained:
                gap = t - idle_start.get(guid, t)
                if gap >= IDLE_MS:
                    sums["idle"] += gap
                idle_start[guid] = t
    span = end["t"]
    slots = span * len(dps)
    return {
        "file": path.name, "out": end["out"], "s": span / 1000, "n": len(dps),
        "raid": sums["dealt"] / (span / 1000), "per_alive": sums["dealt"] / (sums["alive"] / 1000),
        "alive": sums["alive"] / slots, "moving": sums["moving"] / sums["alive"],
        "move_rate": (sums["moving_dealt"] / max(1, sums["moving"])) / max(1e-9, sums["still_dealt"] / max(1, sums["still"])),
        "idle": sums["idle"] / sums["alive"], "boss_dmg": on["boss"] / max(1, sums["dealt"]),
        "t_none": on["t_none"] / sums["alive"], "t_add": on["t_add"] / sums["alive"],
        "minutes": [round(minute[m]["dealt"] / (minute[m]["alive"] / 1000)) for m in sorted(minute) if minute[m]["alive"] > 60000],
    }


started = time.time()
print("boss                      n k   len  raid    per-alive  range          alive mov  dmg while moving idle3s boss-dmg no-tgt")
for slug in SLUGS:
    mine = [measure(path, end) for path, end in newest(slug)]
    if not mine:
        print(slug, "none")
        continue
    med = lambda key: statistics.median(r[key] for r in mine)
    rates = [r["per_alive"] for r in mine]
    print(f"{slug:25} {len(mine)} {sum(r['out'] == 'kill' for r in mine)} {med('s'):5.0f}s {med('raid')/1000:6.1f}k {med('per_alive'):7.0f} "
          f" {min(rates):6.0f}-{max(rates):6.0f} {med('alive')*100:4.0f}% {med('moving')*100:3.0f}% {med('move_rate')*100:12.0f}% "
          f"{med('idle')*100:9.0f}% {med('boss_dmg')*100:6.0f}% {med('t_none')*100:5.0f}%", flush=True)
    longest = max(mine, key=lambda r: r["s"])
    print("    per minute, longest pull:", longest["minutes"], longest["file"], flush=True)
print(f"{time.time() - started:.0f} s")
