"""Which walks the bots needed, and what the rest cost them in casting time.

A walk is a run of steps of one living bot on foot under one movement rule, the action that owns its last
accepted `move` order. Throws, charges and blinks are no walks. Each walk is judged by standing still: had the
bot stayed where the walk began, would it have been hit, or out of reach of what it then had to hit or heal?

    hit     inside an enemy area within LOOK_MS, and the walk's end was not; or caught by an enemy that chases the bot;
            or about to bring an area down on more of the others than where the walk ended
    reach   out of reach within REACH_SOON_MS, for longer than the walk took, and the walk brought it nearer
    job     the rule is one of the reader's WALK_JOBS, or its walk_job_of(trace) names a reason for this walk
    early   hit or out of reach only later, before its next walk
    not     none of these

The areas are those raidobs.grounds learned from pulls, the enemy ones among the swept dynamic objects, and what the
boss reader's walk_areas(trace) adds. A dodge of anything else reads as not needed. A bot's target is taken as given, so
a walk to a badly chosen one counts as needed. Tanks are not judged: where a tank stands moves the boss.
"""
from __future__ import annotations

import bisect
import statistics
from collections import Counter, defaultdict
from dataclasses import dataclass, field
from typing import Callable

from .areas import Area, circle
from .damage import CASTING, DEALT, HEALTH, STEP_LIMIT_MS, TARGET, VEHICLE_TAG
from .geometry import at, dist2, frames
from .grounds import areas_of
from .trace import Trace, clock, is_player, roster_guids

HIT, REACH, JOB, EARLY, NOT, UNJUDGED = "hit", "reach", "job", "early", "not", "unjudged"
NEEDED = (HIT, REACH, JOB)
NEEDLESS = (EARLY, NOT)
VERDICTS = (*NEEDED, *NEEDLESS, UNJUDGED)
UNORDERED = "no order"

MIN_YD = 0.7
STILL_YD_S = 1.0
THROWN_YD_S = 12.0
PAUSE_MS = 600
LOOK_MS = 8000
REACH_SOON_MS = 3000
FAR_LOOK_MS = 30_000
REACH_HOLD_MS = 1200
NO_SAFER_MS = 500
SAMPLE_MS = 250

HUNTER = 3
HEAL_YD = 38.5
SPELL_YD = 33.5
HUNTER_YD = 38.5
MELEE_YD = 5.6
MELEE_LEAST_YD = 5.0
MELEE_SLACK_YD = 4.0
REACH_CASTS = 20
CAST_MS = 1250
CAUGHT_YD = 5.0
CHASE_YD = 3.0


@dataclass
class Walk:
    guid: int
    rule: str
    start: int
    stop: int
    origin: tuple
    end: tuple
    yards: float
    verdict: str = NOT
    why: str = ""

    @property
    def ms(self) -> int:
        return self.stop - self.start


@dataclass
class Bot:
    """One roster member's steps on foot while alive, and the walks among them."""
    guid: int
    role: str
    times: list[int] = field(default_factory=list)
    spots: list[tuple] = field(default_factory=list)
    targets: list[int] = field(default_factory=list)
    walks: list[Walk] = field(default_factory=list)
    standing: list[int] = field(default_factory=lambda: [0, 0])
    walking: list[int] = field(default_factory=lambda: [0, 0])


def orders_of(trace: Trace) -> dict[int, tuple[list[int], list[str]]]:
    out: dict[int, tuple[list[int], list[str]]] = defaultdict(lambda: ([], []))
    for rec in trace.of("move"):
        if rec.get("ok"):
            times, rules = out[rec["g"]]
            times.append(rec["t"])
            rules.append(rec.get("by") or UNORDERED)
    return out


def busy_spans(trace: Trace) -> dict[int, tuple[list[int], list[int]]]:
    """guid -> the starts and ends of its own casts, an instant one lasting its global cooldown."""
    out: dict[int, tuple[list[int], list[int]]] = defaultdict(lambda: ([], []))
    for rec in trace.of("cast"):
        if not rec.get("tr"):
            starts, stops = out[rec["s"]]
            starts.append(rec["t"])
            stops.append(rec["t"] + max(rec.get("ct") or 0, CAST_MS))
    return out


def bots_of(trace: Trace, stop_ms: int) -> dict[int, Bot]:
    roster = roster_guids(trace) - trace.humans
    bots = {guid: Bot(guid, trace.role(guid)) for guid in roster}
    orders, busy = orders_of(trace), busy_spans(trace)
    last: dict[int, tuple[int, list]] = {}
    running: dict[int, Walk] = {}
    riders: set = set()

    def close(guid: int) -> None:
        walk = running.pop(guid, None)
        if walk and walk.yards >= MIN_YD:
            bots[guid].walks.append(walk)

    for snap in frames(trace):
        when = snap["t"]
        if not 0 <= when <= stop_ms:
            continue
        rows = snap.get("u", [])
        rode, riders = riders, {trace.owners.get(row[0]) for row in rows if row[0] >> 32 == VEHICLE_TAG}
        for row in rows:
            guid = row[0]
            if guid not in roster or len(row) <= DEALT:
                continue
            before, last[guid] = last.get(guid), (when, row)
            bot = bots[guid]
            if row[HEALTH] > 0:
                bot.times.append(when)
                bot.spots.append((row[1], row[2]))
                bot.targets.append(row[TARGET])
            if before is None:
                continue
            start, old = before
            ms = when - start
            if old[HEALTH] <= 0 or guid in rode or not 0 < ms <= STEP_LIMIT_MS:
                close(guid)
                continue
            yards = dist2(old[1:3], row[1:3])
            speed = yards * 1000 / ms
            if speed > THROWN_YD_S:
                close(guid)
                continue
            starts, stops = busy.get(guid, ((), ()))
            cast = bisect.bisect_right(starts, start + ms // 2) - 1
            casting = bool(old[CASTING]) or (cast >= 0 and stops[cast] > start + ms // 2)
            walk = running.get(guid)
            if speed < STILL_YD_S:
                bot.standing[0] += ms
                bot.standing[1] += ms * casting
                if walk and when - walk.stop >= PAUSE_MS:
                    close(guid)
                continue
            bot.walking[0] += ms
            bot.walking[1] += ms * casting
            times, rules = orders.get(guid, ((), ()))
            order = bisect.bisect_right(times, when) - 1
            rule = rules[order] if order >= 0 else UNORDERED
            if walk and walk.rule != rule:
                close(guid)
                walk = None
            if walk is None:
                walk = running[guid] = Walk(guid, rule, start, when, tuple(old[1:3]), tuple(row[1:3]), 0.0)
            walk.stop, walk.end = when, tuple(row[1:3])
            walk.yards += yards
    for guid in list(running):
        close(guid)
    return bots


class Reach:
    """How far each role reaches each kind of target, middle to middle. For damage dealers it is learned from where
    they stood when they hit it, since a large enemy is reached from further off."""

    def __init__(self, trace: Trace):
        self.trace = trace
        seen = defaultdict(list)
        for rec in trace.of("cast"):
            guid, target = rec["s"], rec.get("tgt")
            role = trace.role(guid)
            if role not in ("melee", "ranged") or not target or is_player(target) or rec.get("tr"):
                continue
            here, there = at(trace, guid, rec["t"]), at(trace, target, rec["t"])
            if here and there:
                seen[self.kind(guid), trace.entries.get(target)].append(dist2(here, there))
        self.known = {key: self.learned(key[0], yards) for key, yards in seen.items() if len(yards) >= REACH_CASTS}

    def kind(self, guid: int) -> str:
        role = self.trace.role(guid)
        return "hunter" if role == "ranged" and self.trace.classes.get(guid) == HUNTER else role

    @staticmethod
    def usual(kind: str) -> float:
        return {"melee": MELEE_YD, "hunter": HUNTER_YD}.get(kind, SPELL_YD)

    def learned(self, kind: str, yards: list[float]) -> float:
        """Melee casts well past the middle one are charges and ranged spells, not melee reach."""
        if kind != "melee":
            return max(self.usual(kind), statistics.quantiles(yards, n=50)[48])
        close = [each for each in yards if each <= statistics.median(yards) + MELEE_SLACK_YD]
        return max(MELEE_LEAST_YD, statistics.quantiles(close, n=10)[8])

    def of(self, guid: int, target: int) -> float:
        kind = self.kind(guid)
        return self.known.get((kind, self.trace.entries.get(target)), self.usual(kind))


class Judge:
    def __init__(self, trace: Trace, stop_ms: int, areas: list[Area] = (), jobs: dict[str, str] | None = None,
                 job_of: Callable[[Walk], str | None] | None = None):
        self.trace = trace
        self.stop_ms = stop_ms
        self.bots = bots_of(trace, stop_ms)
        self.areas = sorted([*areas, *swept_areas(trace)], key=lambda area: area.start)
        self.jobs = jobs or {}
        self.job_of = job_of
        self.reach = Reach(trace)
        self.hunters = hunters_of(trace)
        self.heals = defaultdict(list)
        for rec in trace.of("cast"):
            target = rec.get("tgt")
            if trace.role(rec["s"]) == "heal" and is_player(target) and target != rec["s"] and not rec.get("tr"):
                self.heals[rec["s"]].append((rec["t"], target))

    def spot(self, guid: int, when: int) -> tuple | None:
        """Where a living roster member stood, or None."""
        bot = self.bots.get(guid)
        index = bisect.bisect_right(bot.times, when) - 1 if bot else -1
        return bot.spots[index] if index >= 0 and when - bot.times[index] <= STEP_LIMIT_MS else None

    def hit_at(self, point: tuple, start: int, stop: int, guid: int = 0) -> tuple[int, str] | None:
        """When and by what a bot standing at `point` is first hit."""
        first = None
        for area in self.areas:
            if area.start > stop:
                break
            since, until = max(start, area.start), min(stop, area.stop)
            if since > until or first and since >= first[0] or area.bearer and area.bearer == guid:
                continue
            for when in range(since, until + 1, SAMPLE_MS):
                if area.covers(point, when) and (area.hits is None or area.hits(guid, when)):
                    if first is None or when < first[0]:
                        first = (when, area.name)
                    break
        return first

    def carried(self, walk: Walk) -> tuple[int, str] | None:
        """What this bot is about to bring down on itself and more of the others where the walk began than where it
        ended."""
        for area in self.areas:
            if area.bearer == walk.guid and walk.start <= area.start <= walk.start + LOOK_MS:
                others = [spot for other in self.bots if other != walk.guid and (spot := self.spot(other, area.start))]
                before, after = (sum(dist2(point, spot) <= area.yards for spot in others)
                                 for point in (walk.origin, walk.end))
                if before > after:
                    return area.start, f"{area.name} on others"
        return None

    def chased(self, walk: Walk) -> tuple[int, str] | None:
        """The enemy that would have caught the bot where the walk began, going straight there at its own pace."""
        for name, times, spots, targets in self.hunters.get(walk.guid, ()):
            first = bisect.bisect_left(times, walk.start)
            last = bisect.bisect_right(times, walk.start + LOOK_MS) - 1
            if first >= last or targets[first] != walk.guid:
                continue
            run = sum(dist2(spots[index], spots[index + 1]) for index in range(first, last))
            away = dist2(spots[first], walk.origin) - CAUGHT_YD
            if away > 0 and run >= max(CHASE_YD, away):
                return times[first] + int(away * (times[last] - times[first]) / run), f"chased by {name}"
        return None

    def gap(self, guid: int, point: tuple, when: int) -> float | None:
        """Yards a damage dealer standing at `point` is short of the target it had then; None without one."""
        bot = self.bots[guid]
        index = bisect.bisect_right(bot.times, when) - 1
        target = bot.targets[index] if index >= 0 else 0
        there = at(self.trace, target, when) if target and target != guid else None
        return dist2(point, there) - self.reach.of(guid, target) if there else None

    def heal_gap(self, guid: int, point: tuple, when: int) -> float | None:
        """Yards a healer standing at `point` is short of the middle one of the living raid."""
        spots = [self.spot(other, when) for other in self.bots if other != guid]
        far = sorted(dist2(point, spot) for spot in spots if spot)
        return far[len(far) // 2] - HEAL_YD if far else None

    def short_at(self, guid: int, point: tuple, start: int, stop: int, hold: int) -> int | None:
        """When a bot standing at `point` first is out of reach for `hold` ms, or a healer out of reach of most of
        what it healed from then on, within LOOK_MS."""
        healer = self.bots[guid].role == "heal"
        gap = self.heal_gap if healer else self.gap
        first = since = None
        for when in range(start, stop + 1, SAMPLE_MS):
            short = gap(guid, point, when)
            if short is None or short <= 0:
                since = None
                continue
            since = when if since is None else since
            if when - since >= hold:
                first = since
                break
        if healer:
            healed = [(when, there) for when, target in self.heals[guid] if start <= when <= min(stop, start + LOOK_MS)
                      and (there := self.spot(target, when))]
            far = [when for when, there in healed if dist2(point, there) > HEAL_YD]
            if len(far) * 2 > len(healed):
                return far[0] if first is None else min(first, far[0])
        return first

    def nearer(self, walk: Walk) -> bool:
        """Whether its end is a yard nearer to what the bot had to reach than its start."""
        gap = self.heal_gap if self.bots[walk.guid].role == "heal" else self.gap
        after, before = gap(walk.guid, walk.end, walk.stop), gap(walk.guid, walk.origin, walk.stop)
        return after is None or before is None or after <= max(0.0, before - 1)

    def judge(self, walk: Walk, following: int) -> tuple[str, str]:
        if self.bots[walk.guid].role not in ("melee", "ranged", "heal"):
            return UNJUDGED, ""
        job = self.jobs.get(walk.rule) or (self.job_of(walk) if self.job_of else None)
        if job:
            return JOB, job
        stop = min(max(walk.start + LOOK_MS, following), walk.start + FAR_LOOK_MS, self.stop_ms)
        found = []
        for threat in (self.carried(walk), self.chased(walk)):
            if threat:
                found.append((threat[0], HIT, threat[1]))
        hit = self.hit_at(walk.origin, walk.start, stop, walk.guid)
        if hit:
            after = self.hit_at(walk.end, walk.stop, max(stop, walk.stop), walk.guid)
            if after is None or after[0] > hit[0] + NO_SAFER_MS or after[1] != hit[1]:
                found.append((hit[0], HIT if hit[0] - walk.start <= LOOK_MS else EARLY, hit[1]))
        short = self.short_at(walk.guid, walk.origin, walk.start, stop, max(REACH_HOLD_MS, walk.ms))
        if short is not None and (short > walk.stop or self.nearer(walk)):
            found.append((short, REACH if short - walk.start <= REACH_SOON_MS else EARLY, "out of reach"))
        needed = [entry for entry in found if entry[1] != EARLY]
        return min(needed or found)[1:] if found else (NOT, "")

    def run(self) -> list[Walk]:
        for bot in self.bots.values():
            for index, walk in enumerate(bot.walks):
                following = bot.walks[index + 1].start if index + 1 < len(bot.walks) else self.stop_ms
                walk.verdict, walk.why = self.judge(walk, following)
        return sorted((walk for bot in self.bots.values() for walk in bot.walks), key=lambda walk: walk.start)


def hunters_of(trace: Trace) -> dict[int, list[tuple]]:
    """guid -> (name, times, spots, targets) of each enemy but the bosses that ever had that roster member as target."""
    roster, out = roster_guids(trace), defaultdict(list)
    seen: dict[int, tuple[list, list, list]] = defaultdict(lambda: ([], [], []))
    for snap in frames(trace):
        for row in snap.get("u", []):
            guid = row[0]
            if len(row) > TARGET and row[HEALTH] > 0 and not (is_player(guid) or guid in trace.bosses or
                                                             trace.owners.get(guid)):
                times, spots, targets = seen[guid]
                times.append(snap["t"])
                spots.append((row[1], row[2]))
                targets.append(row[TARGET])
    for guid, (times, spots, targets) in seen.items():
        for victim in set(targets) & roster:
            out[victim].append((trace.names.get(guid, "an enemy"), times, spots, targets))
    return out


def swept_areas(trace: Trace) -> list[Area]:
    """The enemy dynamic objects of the snapshots that do not help who stands in them, one area for as long as one stays
    where it is."""
    helpful = {rec.get("sp") for rec in trace.of("aura") if rec.get("p")}
    out, open_at = [], {}
    for snap in frames(trace):
        now = {(row[0], round(row[1], 1), round(row[2], 1)): row for row in snap.get("hz") or []
               if row[5] and row[0] not in helpful}
        for key in [key for key in open_at if key not in now]:
            start, last, row = open_at.pop(key)
            out.append(circle(trace.spell(row[0]), start, last, (row[1], row[2]), row[4]))
        for key, row in now.items():
            open_at[key] = (open_at[key][0] if key in open_at else snap["t"], snap["t"], row)
    return out + [circle(trace.spell(row[0]), start, last, (row[1], row[2]), row[4])
                  for start, last, row in open_at.values()]


def judge_of(reader, trace: Trace, stop_ms: int) -> Judge:
    areas = areas_of(trace) + (reader.walk_areas(trace) if hasattr(reader, "walk_areas") else [])
    job_of = reader.walk_job_of(trace) if hasattr(reader, "walk_job_of") else None
    return Judge(trace, stop_ms, areas, getattr(reader, "WALK_JOBS", {}), job_of)


def share(part: float, whole: float) -> float:
    return part / whole if whole else 0.0


def walking_of(reader, trace: Trace, stop_ms: int) -> dict:
    """`areas`, the names of those laid over this pull; per role `n`, `alive` and `walking` ms, the share of standing and
    of walking time with a cast under way (`busy`), `needless` walking ms and the casting ms it cost (`lost`); and per
    rule and role, costliest first, `walks`, `yards`, `lost`, and ms by verdict and by reason (`verdicts`, `why`)."""
    judge = judge_of(reader, trace, stop_ms)
    judge.run()
    roles: dict[str, dict] = {}
    for bot in judge.bots.values():
        if bot.times:
            mine = roles.setdefault(bot.role, {"n": 0, "standing": [0, 0], "walking": [0, 0], "needless": 0})
            mine["n"] += 1
            for index in (0, 1):
                mine["standing"][index] += bot.standing[index]
                mine["walking"][index] += bot.walking[index]
            mine["needless"] += sum(walk.ms for walk in bot.walks if walk.verdict in NEEDLESS)
    out: dict = {"areas": sorted({area.name for area in judge.areas}), "roles": {}, "rules": []}
    price = {}
    for role, mine in roles.items():
        busy = [share(mine[name][1], mine[name][0]) for name in ("standing", "walking")]
        price[role] = max(0.0, busy[0] - busy[1])
        out["roles"][role] = {"n": mine["n"], "alive": mine["standing"][0] + mine["walking"][0],
                              "walking": mine["walking"][0], "busy": [round(part, 3) for part in busy],
                              "needless": mine["needless"], "lost": round(mine["needless"] * price[role])}
    rules: dict[tuple, dict] = {}
    for bot in judge.bots.values():
        for walk in bot.walks:
            row = rules.setdefault((walk.rule, bot.role), {"rule": walk.rule, "role": bot.role, "walks": 0, "yards": 0.0,
                                                           "lost": 0.0, "verdicts": Counter(), "why": Counter()})
            row["walks"] += 1
            row["yards"] += walk.yards
            row["lost"] += walk.ms * price[bot.role] * (walk.verdict in NEEDLESS)
            row["verdicts"][walk.verdict] += walk.ms
            if walk.why:
                row["why"][walk.why] += walk.ms
    for row in sorted(rules.values(), key=lambda row: -row["lost"]):
        out["rules"].append({**row, "yards": round(row["yards"]), "lost": round(row["lost"]),
                             "verdicts": dict(row["verdicts"]), "why": dict(row["why"])})
    return out


def rule_rows(pulls: list[dict]) -> list[dict]:
    """The rules of one or more walking_of results, summed, costliest first."""
    rows: dict[tuple, dict] = {}
    for rule in (rule for pull in pulls for rule in pull["rules"]):
        row = rows.setdefault((rule["rule"], rule["role"]), {**rule, "walks": 0, "yards": 0, "lost": 0,
                                                             "verdicts": Counter(), "why": Counter()})
        for name in ("walks", "yards", "lost"):
            row[name] += rule[name]
        for name in ("verdicts", "why"):
            row[name].update(rule[name])
    return sorted(rows.values(), key=lambda row: -row["lost"])


def show_walks(judge: Judge, rule: str) -> None:
    for walk in judge.run():
        if walk.rule == rule:
            print(f"  {clock(walk.start):>9}  {judge.trace.name(walk.guid):<14} {judge.bots[walk.guid].role:<6} "
                  f"{walk.yards:5.1f} yd {walk.ms / 1000:4.1f} s  ({walk.origin[0]:.1f}, {walk.origin[1]:.1f}) -> "
                  f"({walk.end[0]:.1f}, {walk.end[1]:.1f})  {walk.verdict} {walk.why}")
