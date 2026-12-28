"""The scoreboard a boss's report opens with: which roster design is weakest and why, each design's clears, kill
time and lost damage, and what the threshold asks for next.

targets.json holds, per boss and difficulty, the Berserk in seconds from the pull and the kill time to aim for:
a real raid's in similar gear on our boss health, the slowest of them where a study found several.
"""
from __future__ import annotations

import collections
import datetime
import functools
import json
import math
import pathlib
import statistics
from dataclasses import dataclass
from typing import TextIO

from pools import COMPOSITIONS, composition
from pulls import DONE_DEATHS, TraceFacts
from raidobs.damage import CURVE_STEP_MS, LOSSES
from raidobs.walks import NEEDLESS, rule_rows, share

DONE_SHARE = 0.8
KILLS_ARE_ENOUGH = frozenset({"algalon", "anub-arak", "mimiron", "thorim", "yogg-saron"})
FIRST_PULLS = 10
STABLE_PULLS = 20
HOPELESS = 0.01
RACE_MIN_MS = 60_000
LAST_PACE_MS = 60_000
PACE_LIMIT_MS = 3_600_000
WALKERS = ("melee", "ranged", "heal")
WALK_COSTLY = 0.05
GAIN_SHARE = 0.05
GAIN_LEFT = 3.0
GAIN_SPEED = 0.03
ROUNDS_WITHOUT_GAIN = 2
RULES_SHOWN = 5
TARGETS = pathlib.Path(__file__).with_name("targets.json")

Pulls = list[tuple[str, TraceFacts]]


def minutes(ms: float | None) -> str:
    if ms is None:
        return "-"
    seconds = max(0, int(ms)) // 1000
    return f"{seconds // 60}:{seconds % 60:02d}"


def clean(facts: TraceFacts) -> bool:
    return facts.outcome == "kill" and len(facts.deaths) <= DONE_DEATHS and facts.hardmode is not False


def meets_done_rule(boss: str, facts: TraceFacts) -> bool:
    if boss in KILLS_ARE_ENOUGH:
        return facts.outcome == "kill" and facts.hardmode is not False
    return clean(facts)


def clean_needed(pulls: int) -> int:
    return math.ceil(DONE_SHARE * pulls - 1e-9)


@functools.lru_cache(maxsize=None)
def targets() -> dict:
    return json.loads(TARGETS.read_text(encoding="utf-8"))


def target_ms(kind: str, boss: str, diff: str) -> int | None:
    seconds = targets()[kind].get(boss, {}).get(diff)
    return None if seconds is None else seconds * 1000


def middle(values) -> float | None:
    known = [value for value in values if value is not None]
    return statistics.median(known) if known else None


def collapse(facts: TraceFacts) -> int | None:
    times = sorted(death.t_ms for death in facts.death_rows)
    return times[DONE_DEATHS] if len(times) > DONE_DEATHS else None


def lost_share(facts: TraceFacts, kind: str, role: str = "") -> float | None:
    """The damage lost to one kind of time, as a share of what the raid would have dealt without that loss."""
    if not facts.damage:
        return None
    lost = sum(part["lost"][kind] for name, part in facts.damage["roles"].items() if role in ("", name))
    whole = facts.damage["dealt"] + lost
    return lost / whole if whole else None


@dataclass
class Race:
    """Where the failed pulls stood at their sixth death, and when the boss would have died at two paces."""
    collapsed_ms: float
    left: float
    whole_pace_ms: float | None
    last_pace_ms: float | None


def race_of(facts: TraceFacts) -> Race | None:
    fell = collapse(facts)
    if facts.outcome == "kill" or fell is None or fell < RACE_MIN_MS or len(facts.curve) < 2:
        return None
    at = min(fell // CURVE_STEP_MS, len(facts.curve) - 1)
    left = facts.curve[at]
    when = at * CURVE_STEP_MS
    back = max(0, at - LAST_PACE_MS // CURVE_STEP_MS)

    def kill_at(before: int) -> float | None:
        taken = facts.curve[before] - left
        return when + left * (when - before * CURVE_STEP_MS) / taken if taken > 0 else None

    return Race(fell, left, kill_at(0), kill_at(back))


@dataclass
class Design:
    name: str
    pulls: list[TraceFacts]
    passed: int

    @property
    def share(self) -> float:
        return self.passed / len(self.pulls)

    @property
    def kills(self) -> list[TraceFacts]:
        return [facts for facts in self.pulls if facts.outcome == "kill"]

    @property
    def kill_ms(self) -> float | None:
        return middle(facts.duration_ms for facts in self.kills)

    def loss(self, kind: str, role: str = "") -> float:
        return middle(lost_share(facts, kind, role) for facts in self.read) or 0.0

    @property
    def read(self) -> list[TraceFacts]:
        return self.kills or self.pulls

    @property
    def largest_loss(self) -> str | None:
        return max(LOSSES, key=self.loss) if any(facts.damage for facts in self.read) else None

    def seconds(self, kind: str) -> float:
        return self.loss(kind) * (middle(facts.damage.get("ms") for facts in self.read) or 0)


def designs_of(boss: str, pulls: Pulls) -> list[Design]:
    out = []
    for name in COMPOSITIONS:
        mine = [facts for pool, facts in pulls if composition(pool) == name]
        if mine:
            out.append(Design(name, mine, sum(meets_done_rule(boss, facts) for facts in mine)))
    return out


def weakest(designs: list[Design]) -> Design:
    return min(designs, key=lambda design: (design.share, -(design.kill_ms or math.inf)))


def chance(passed: int, pulls: int) -> float:
    """How often a design that truly clears 8 of 10 would clear this few or fewer."""
    return sum(math.comb(pulls, good) * DONE_SHARE ** good * (1 - DONE_SHARE) ** (pulls - good)
               for good in range(passed + 1))


def too_few(designs: list[Design]) -> bool:
    return {design.name for design in designs} != set(COMPOSITIONS) or \
        any(len(design.pulls) < FIRST_PULLS for design in designs)


def hopeless(designs: list[Design]) -> list[Design]:
    """The designs that are short whatever their next pulls bring; the weakest when only all pulls together say so."""
    lost = [design for design in designs if chance(design.passed, len(design.pulls)) < HOPELESS]
    every = chance(sum(design.passed for design in designs), sum(len(design.pulls) for design in designs))
    return lost or ([weakest(designs)] if every < HOPELESS else [])


def undecided(designs: list[Design]) -> bool:
    return too_few(designs) and not hopeless(designs)


def stage(designs: list[Design]) -> str:
    """What the threshold asks for next: 8 of 10 in every design, then 16 of 20 on the same build."""
    if undecided(designs):
        absent = [name for name in COMPOSITIONS if name not in {design.name for design in designs}]
        counts = [f"{design.name} {len(design.pulls)}" for design in designs] + [f"{name} 0" for name in absent]
        return (f"Too few pulls to judge: the first bar needs {FIRST_PULLS} valid pulls of each design on one build, "
                f"this has {', '.join(sorted(counts))}.")
    if too_few(designs):
        counts = ", ".join(f"{design.name} {design.passed} of {len(design.pulls)}" for design in designs)
        return (f"Below 8 of 10 before {FIRST_PULLS} pulls a design: {counts} would come up in under 1 of 100 tests "
                f"of a strategy that holds it. Next: fix {names(hopeless(designs))}.")
    short = [design for design in designs if design.passed < clean_needed(len(design.pulls))]
    if stable_count(designs):
        if not short:
            return "Stable: every design holds 16 of 20 on this build. Next: kill time."
        return f"Not stable on {STABLE_PULLS} pulls a design. Next: fix {names(short)}."
    if not short:
        return (f"Every design is at 8 of 10. Next: kill time, and once that is done {FIRST_PULLS} more pulls a "
                f"design on the same build: then all {STABLE_PULLS} count and each design needs 16.")
    if len(short) == 1 and short[0].passed == clean_needed(len(short[0].pulls)) - 1:
        return (f"Only {short[0].name} is short, by one. Next: {FIRST_PULLS} more pulls a design on this same "
                f"build, then all {STABLE_PULLS} count and each design needs 16.")
    return f"Below 8 of 10. Next: fix {names(short)}; more pulls of this build settle nothing."


def names(designs: list[Design]) -> str:
    return ", ".join(design.name for design in sorted(designs, key=lambda design: design.share))


def first_deaths(design: Design, boss: str) -> collections.Counter:
    """What the deaths up to the sixth of its failed pulls came from."""
    tally: collections.Counter = collections.Counter()
    for facts in design.pulls:
        if not meets_done_rule(boss, facts):
            early = sorted(facts.death_rows, key=lambda death: death.t_ms)[:DONE_DEATHS + 1]
            tally.update(death.mechanic for death in early)
    return tally


def main_problem(design: Design, designs: list[Design], boss: str, diff: str) -> str:
    failed = [facts for facts in design.pulls if not meets_done_rule(boss, facts)]
    if not failed:
        kind = design.largest_loss
        return f"no failed pull; its largest loss of damage is {loss_text(design, kind)}" if kind else "no failed pull"
    parts = []
    plural = "" if len(failed) == 1 else "s"
    berserk = target_ms("berserk_s", boss, diff)
    races = [race for race in map(race_of, failed) if race]
    late = [facts for facts in failed if berserk and (facts.duration_ms or 0) >= berserk
            and (collapse(facts) or berserk) >= berserk]
    pace = middle(race.whole_pace_ms for race in races)
    if late:
        parts.append(f"too slow, {len(late)} of its {len(failed)} failed pull{plural} ran into the Berserk at "
                     f"{minutes(berserk)}")
    elif berserk and pace and pace > berserk:
        parts.append(f"too slow, at its pace the kill comes at {minutes(pace)}, past the Berserk at "
                     f"{minutes(berserk)}")
    tally = first_deaths(design, boss)
    if tally:
        mechanic, count = tally.most_common(1)[0]
        others = [other for other in designs if other is not design]
        compared = ""
        if others:
            rate = sum(first_deaths(other, boss)[mechanic] for other in others) / sum(len(o.pulls) for o in others)
            compared = f", {count / len(design.pulls):.1f} a pull against {rate:.1f} in {names(others)}"
        parts.append(f"deaths, most of all to {cell(mechanic)} ({count} of the first {tally.total()} in its "
                     f"{len(failed)} failed pull{plural}{compared})")
    wrong_mode = sum(facts.hardmode is False for facts in failed)
    if wrong_mode:
        parts.append(f"hard mode off in {wrong_mode}")
    return "; ".join(parts) or f"{len(failed)} failed pulls without a death to read"


def loss_text(design: Design, kind: str) -> str:
    text = f"{kind}, {design.loss(kind):.0%}"
    return f"{text} (up to {design.seconds(kind) / 1000:.0f} s of its kill)" if design.kills else text


def cell(text: str) -> str:
    return text.replace("|", "/").replace("\n", " ")


def table(head: list[str], rows: list[list[str]]) -> list[str]:
    return [f"| {' | '.join(head)} |", f"|{'---|' * len(head)}", *(f"| {' | '.join(row)} |" for row in rows)]


def design_table(designs: list[Design], boss: str, diff: str, out: TextIO) -> None:
    berserk, aim = target_ms("berserk_s", boss, diff), target_ms("kill_s", boss, diff)
    rows = []
    for design in designs:
        kill = design.kill_ms
        kind = design.largest_loss
        gap = "-"
        if kill is not None and aim is not None:
            gap = f"{minutes(kill - aim)} over" if kill > aim else "met"
        left = "-"
        if kill is not None and berserk is not None:
            left = minutes(berserk - kill) if kill <= berserk else f"{minutes(kill - berserk)} past it"
        rows.append([design.name, f"{design.passed} of {len(design.pulls)}", str(len(design.kills)), minutes(kill),
                     left, gap, loss_text(design, kind) if kind else "-"])
    word = "kills that count" if boss in KILLS_ARE_ENOUGH else "clean kills"
    goal = f"target {minutes(aim)}" if aim else "target"
    limit = f"left before the Berserk ({minutes(berserk)})" if berserk else "left before the Berserk"
    print("\n".join(table(["design", word, "kills", "kill time (median)", limit, goal, "largest loss of damage"],
                          rows)), file=out)


def loss_table(designs: list[Design], out: TextIO) -> None:
    read = [design for design in designs if design.largest_loss]
    if not read:
        return
    print("\nDamage lost, melee / ranged, as a share of what the raid would have dealt without that loss (median of "
          "each design's kills, or of its pulls up to the sixth death without a kill). Upper limits: the mechanics "
          "force part of it.\n", file=out)
    kinds = sorted(LOSSES, key=lambda kind: -max(design.loss(kind) for design in read))
    rows = [[design.name, *(f"{design.loss(kind, 'melee'):.0%} / {design.loss(kind, 'ranged'):.0%}" for kind in kinds)]
            for design in read]
    print("\n".join(table(["design", *kinds], rows)), file=out)


def walk_lines(pulls: list[TraceFacts]) -> list[str]:
    """How much each role walks, how much of it neither a hit nor reach asked for, and the rules that cost the most."""
    read = [facts.walking for facts in pulls if facts.walking]
    if not read:
        return []
    lines = [f"\nWalking, over {len(read)} pull{'' if len(read) == 1 else 's'}. A walk is not needed when the bot, "
             "standing still, would not have been hit nor out of reach within seconds. Casting time lost is what those "
             "walks cost against standing.\n"]
    areas = sorted({name for pull in read for name in pull["areas"]})
    if areas:
        lines.append(f"Danger areas it knows here: {', '.join(map(cell, areas))}. A dodge of anything else counts as not "
                     "needed.\n")
    else:
        lines.append("It knows no danger area of this boss (`tools/botobs/learn_grounds.py` learns them), so every dodge "
                     "counts as not needed.\n")
    rows = []
    for role in WALKERS:
        mine = [pull["roles"][role] for pull in read if role in pull["roles"]]
        if mine:
            total = {name: sum(part[name] for part in mine) for name in ("n", "alive", "walking", "needless", "lost")}
            rows.append([{"heal": "healers"}.get(role, role), f"{share(total['walking'], total['alive']):.0%}",
                         f"{share(total['needless'], total['walking']):.0%}",
                         " / ".join(f"{middle(part['busy'][index] for part in mine):.0%}" for index in (0, 1)),
                         f"{total['lost'] / total['n'] / 1000:.0f} s"])
    lines += table(["role", "time walking", "of it not needed", "casting while standing / walking",
                    "casting time lost, a bot a pull"], rows)
    costly = [row for row in rule_rows(read) if row["lost"]][:RULES_SHOWN]
    if costly:
        lines += ["\nThe rules whose walks cost the most casting time:\n",
                  *table(["rule", "role", "walks a pull", "not needed", "casting time lost, all bots a pull"],
                         [[cell(row["rule"]), row["role"], f"{row['walks'] / len(read):.0f}",
                           f"{share(sum(row['verdicts'][verdict] for verdict in NEEDLESS), row['verdicts'].total()):.0%}",
                           f"{row['lost'] / len(read) / 1000:.0f} s"] for row in costly])]
    return lines


@dataclass(frozen=True)
class Step:
    """What a boss needs next: `pull` more, `fix` what the bots do not do, work out `positions` or new `tactics`, or
    `done`."""
    name: str
    why: str


def builds_of(pulls: Pulls) -> list[Pulls]:
    """The pulls by build, newest first, without the builds that had too few to compare."""
    builds: dict[datetime.datetime, Pulls] = collections.defaultdict(list)
    for pool, facts in pulls:
        if facts.built:
            builds[facts.built].append((pool, facts))
    return [builds[built] for built in sorted(builds, reverse=True) if len(builds[built]) >= FIRST_PULLS]


def left_at_the_end(boss: str, pulls: Pulls) -> float:
    """The boss's median health in percent where the pulls that failed collapsed; 0 when none did."""
    return middle(race.left for _, facts in pulls if not meets_done_rule(boss, facts) and (race := race_of(facts))) or 0.0


def without_gain(boss: str, pulls: Pulls, better) -> bool:
    """Whether each of the last ROUNDS_WITHOUT_GAIN builds did no better than the one before it."""
    builds = builds_of(pulls)[:ROUNDS_WITHOUT_GAIN + 1]
    return len(builds) > ROUNDS_WITHOUT_GAIN and not any(
        better(boss, new, old) for new, old in zip(builds, builds[1:], strict=False))


def clears_better(boss: str, new: Pulls, old: Pulls) -> bool:
    share_of = [sum(meets_done_rule(boss, facts) for _, facts in pulls) / len(pulls) for pulls in (new, old)]
    return (share_of[0] >= share_of[1] + GAIN_SHARE or
            share_of[0] >= share_of[1] and left_at_the_end(boss, new) <= left_at_the_end(boss, old) - GAIN_LEFT)


def kills_faster(boss: str, new: Pulls, old: Pulls) -> bool:
    kill = [middle(facts.duration_ms for _, facts in pulls if facts.outcome == "kill") for pulls in (new, old)]
    return None not in kill and kill[0] <= kill[1] * (1 - GAIN_SPEED)


def too_slow(design: Design, boss: str, diff: str) -> str | None:
    """Why the design's failed pulls could not have won before the Berserk, at the better of its two paces."""
    berserk = target_ms("berserk_s", boss, diff)
    races = [race for facts in design.pulls if not meets_done_rule(boss, facts) and (race := race_of(facts))]
    paces = [middle(race.whole_pace_ms for race in races), middle(race.last_pace_ms for race in races)]
    known = [pace for pace in paces if pace is not None]
    if not berserk or not known or min(known) <= berserk:
        return None
    return f"{design.name}'s kill would come at {minutes(min(known))} at best, past the Berserk at {minutes(berserk)}"


def walk_step(pulls: Pulls) -> Step | None:
    """A layout to work out, where walks nobody needed cost a role enough of its casting time."""
    read = [facts.walking for _, facts in pulls if facts.walking and facts.walking["areas"]]
    lost = {}
    for role in WALKERS:
        mine = [pull["roles"][role] for pull in read if role in pull["roles"]]
        lost[role] = share(sum(part["lost"] for part in mine), sum(part["alive"] for part in mine))
    role = max(lost, key=lost.get)
    if lost[role] < WALK_COSTLY:
        return None
    rule = next(row["rule"] for row in rule_rows(read) if row["role"] == role)
    return Step("positions", f"walks nobody needed cost the {'healers' if role == 'heal' else role} {lost[role]:.0%} of "
                             f"their time, most of it in `{cell(rule)}`")


def next_steps(designs: list[Design], boss: str, diff: str, pulls: Pulls, earlier: Pulls = ()) -> list[Step]:
    """What to do next and, after it, what else is worth doing."""
    if undecided(designs):
        return [Step("pull", f"fewer than {FIRST_PULLS} valid pulls in a design")]
    more = Step("pull", f"{FIRST_PULLS} more a design on this build")
    if too_few(designs):
        short = hopeless(designs)
    else:
        short = [design for design in designs if design.passed < clean_needed(len(design.pulls))]
        if not stable_count(designs) and len(short) == 1 and \
                short[0].passed == clean_needed(len(short[0].pulls)) - 1:
            return [more]
    walks = walk_step(pulls)
    history = [*pulls, *earlier]
    if short:
        worst = weakest(designs)
        slow = too_slow(worst, boss, diff)
        fix = Step("fix", f"{worst.name}: {main_problem(worst, designs, boss, diff)}")
        if slow:
            steps = [Step("tactics", slow), walks, fix]
        elif without_gain(boss, history, clears_better):
            steps = [Step("tactics", f"{ROUNDS_WITHOUT_GAIN} rounds in a row without a gain in clears or in the boss's "
                                     "health at the collapse"), walks, fix]
        else:
            steps = [fix, walks]
        return [step for step in steps if step]
    faster = faster_steps(designs, boss, diff, history, walks)
    return faster if stable_count(designs) or faster[0].name != "done" else [more]


def stable_count(designs: list[Design]) -> bool:
    return all(len(design.pulls) >= STABLE_PULLS for design in designs)


def faster_steps(designs: list[Design], boss: str, diff: str, history: Pulls, walks: Step | None) -> list[Step]:
    """What would make a boss die sooner whose designs all hold 8 of 10."""
    aim = target_ms("kill_s", boss, diff)
    slowest = max(designs, key=lambda design: design.kill_ms or 0)
    if aim and (slowest.kill_ms or 0) <= aim:
        return [Step("done", f"every design is stable and the slowest, {slowest.name}, kills in "
                             f"{minutes(slowest.kill_ms)}, target {minutes(aim)}")]
    if not aim and without_gain(boss, history, kills_faster):
        return [Step("done", f"stable, and {ROUNDS_WITHOUT_GAIN} rounds in a row saved under {GAIN_SPEED:.0%}")]
    loss = slowest.largest_loss
    faster = Step("tactics", f"kill faster: {slowest.name} needs {minutes(slowest.kill_ms)}"
                             + (f", target {minutes(aim)}" if aim else "")
                             + (f"; its largest loss of damage is {loss_text(slowest, loss)}" if loss else ""))
    return [walks, faster] if walks and loss == "walking" else [step for step in (faster, walks) if step]


def seconds_to_win(designs: list[Design], boss: str, diff: str) -> float:
    """How much sooner the slowest design could kill: its gap to the target, or without one its largest loss."""
    slowest = max(designs, key=lambda design: design.kill_ms or 0)
    aim = target_ms("kill_s", boss, diff)
    if slowest.kill_ms is None:
        return 0.0
    if aim:
        return max(0.0, slowest.kill_ms - aim) / 1000
    return slowest.seconds(slowest.largest_loss) / 1000 if slowest.largest_loss else 0.0


def step_text(steps: list[Step]) -> str:
    first, *others = steps
    text = f"**Next step: `{first.name}`** ({first.why})."
    return text + "".join(f" Then `{step.name}` ({step.why})." for step in others)


def race_lines(designs: list[Design], boss: str, diff: str) -> list[str]:
    berserk = target_ms("berserk_s", boss, diff)
    lines = []
    for design in designs:
        races = [race for race in map(race_of, design.pulls) if race]
        if not races or design.passed >= clean_needed(len(design.pulls)):
            continue
        line = (f"- {design.name}, {len(races)} wipe{'' if len(races) == 1 else 's'}: sixth death at "
                f"{minutes(middle(race.collapsed_ms for race in races))}, the boss at "
                f"{middle(race.left for race in races):.0f}%")
        whole, last = middle(race.whole_pace_ms for race in races), middle(race.last_pace_ms for race in races)
        if whole:
            line += f"; the kill would come at {minutes(whole)} at the pace since the pull"
            line += (f", {minutes(last)} at the pace of the last minute before that death"
                     if last and last < PACE_LIMIT_MS else ", and it lost almost nothing in the last minute before"
                     " that death")
        lines.append(line + (f"; Berserk at {minutes(berserk)}." if berserk else "."))
    return lines


def render_scoreboard(boss: str, diff: str, pulls: Pulls, out: TextIO, earlier: Pulls | None = None) -> None:
    print("\n## Scoreboard\n", file=out)
    designs = designs_of(boss, pulls)
    if not designs:
        print("No valid pull after HEAD.", file=out)
        return
    worst = weakest(designs)
    print(f"**Weakest design: {worst.name}, {worst.passed} of {len(worst.pulls)}.** Main problem: "
          f"{main_problem(worst, designs, boss, diff)}.\n", file=out)
    print(f"{stage(designs)}\n", file=out)
    if earlier is not None:
        print(f"{step_text(next_steps(designs, boss, diff, pulls, earlier))}\n", file=out)
    design_table(designs, boss, diff, out)
    race = race_lines(designs, boss, diff)
    if race:
        print("\nThe race, medians of the failed pulls:\n", file=out)
        print("\n".join(race), file=out)
    loss_table(designs, out)
    print("\n".join(walk_lines([facts for _, facts in pulls])), file=out)


def headline_of(boss: str, pulls: Pulls) -> str:
    designs = designs_of(boss, pulls)
    if not designs:
        return "no valid pull"
    worst = weakest(designs)
    counts = ", ".join(f"{design.name} {design.passed}/{len(design.pulls)}" for design in designs)
    slowest = max((design.kill_ms for design in designs if design.kill_ms is not None), default=None)
    pace = f"; slowest design's kill {minutes(slowest)}" if slowest is not None else ""
    return f"{counts}{pace}; weakest {worst.name}"


def newest_build(pulls: Pulls) -> Pulls:
    newest: datetime.datetime | None = max((facts.built for _, facts in pulls if facts.built), default=None)
    return [(pool, facts) for pool, facts in pulls if newest and facts.built == newest]
