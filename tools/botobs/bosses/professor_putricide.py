#!/usr/bin/env python3
"""Read a Professor Putricide pull from a RaidObs trace: the adds, the abomination, the plagues, the dodges.

    professor_putricide.py <file>            every section
    professor_putricide.py <file> --summary  the banner and --bursts
    professor_putricide.py <file> --phases   pp.phase, 1 to 3
    professor_putricide.py <file> --bursts   each Ooze Eruption and Expunged Gas: players hit, deaths, per-hit damage
    professor_putricide.py <file> --adds     each Volatile Ooze victim and its stack, each Gas Cloud bloat
    professor_putricide.py <file> --abom     the driver and its duty, every Regurgitated Ooze cast and its cloud's chase
    professor_putricide.py <file> --plague   Mutated Plague stacks, swaps and sharer models, heroic Unbound Plague
    professor_putricide.py <file> --dodges   each dodge by hazard and how it went
    professor_putricide.py <file> --walks    the encounter's walks refused behind another walk, and the stackers held up
    professor_putricide.py <file> --spread   the boss spot, the rings' hold and the ring slots
    professor_putricide.py <file> --cheats   this encounter's cheat uses

What the generic views miss here:

- **`pp.phase` comes from his health**, the thresholds his own DamageTaken hook tests: 1 above 80%,
  2 above 35%, 3 at 35% and under. It is per bot, so a step starts at the first bot to note it.
- **`pp.target` is per bot**: `skull`, `ooze`, `cloud`, `boss`, `brake` (held off him, nothing else to
  hit), `variable ooze`/`variable cloud`/`variable boss` on a 25H intermission.
- **`pp.stack` is per bot, the rooted Volatile Ooze victim it stands on**, `none` otherwise. Melee stay on
  the ooze and never note one.
- **`pp.kite` is per bloated bot**, the branch of each leg: `away` (straight from the cloud), `wall`
  (clamped to the kite disk's edge), `cross` (through a hazard), `none`, `locked` (the walk was refused).
- **`pp.driver` is the abomination's driver, `pp.abom` its duty**: `drink`, `spit <unit>` (Regurgitated
  Ooze), `eat <puddle>`, `slash <unit>`, `exit` (a riding tank leaving to pick him up), `none`. A damage
  dealer drives when no bot tank is free.
- **`pp.swap` is per tank, sharer or guard**: `take` before the next Mutated Plague, `share` (a damage
  dealer taking one), `back` (a tank taking him back from it), `pickup` off anyone else (a Death Knight or
  paladin damage dealer when no tank is left), `none`. `pp.sharehp` is the health share a would-be sharer's
  model leaves it after one application, in steps of 5; under 25 it is passed over. `pp.brake` holds the
  bots past 90% of the holder's threat.
- **`pp.plague` is per bot**: a carrier's `hold`, `clear` (stepping off everyone), `pass` (walking onto its
  receiver); `receive`, a receiver walking onto a carrier that can't walk (his holder, the rooted ooze
  victim, a rider); `none`. `pp.receiver` is keyed on the carrier, its value the receiver.
- **`pp.dodge` is `<hazard> <branch> <yards>`**: hazard `puddle`, `gas`, `blast`, `goo`, `cloud` (melee off
  a cloud about to re-pick) or `carrier`; branch `move`, `tight` or `cross`; `hold`, `<hazard> none`,
  `<hazard> locked`, `pinned`.
- **A Regurgitated Ooze shows only as its `cast`**: `aura` rows are written for players alone, so the
  slow landing on a cloud leaves none. `--abom` names the bloated player the cloud was chasing at the
  cast, `no victim` when it was still spawning or re-picking, which wastes the 20 s slow.
- **`--bursts` groups `dmg` rows** of one Ooze Eruption or Expunged Gas within 300 ms: an eruption is
  shared among everyone within 10 yd of the ooze, so its players hit is the stack that made it; an
  Expunged Gas names the kiter it caught and the bloat stacks left, which set its damage.
- **`--walks` reads `move` rows refused with `r=wait`**: the bot was still booked on another walk at
  the same priority or higher, named by its last accepted move.
- **`pp.spot` is the boss spot**: 1 the room's centre, 2-9 the ring at 8 yd, 10-17 the ring at 16.
  **`pp.slot` counts from 1**: 1-14 the 12 yd ring, 15-38 the 22 yd one; `0` is a release. **`pp.rings`**
  is `1` while the slots hold: from his first arrival on the spot, let go past 15 yd off it unless a bot
  tank drags him.
"""
from __future__ import annotations

import collections
import pathlib
import sys

# Run as a script from bosses/, so the raidobs package one level up is not on the path yet.
sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from bosses import icecrown_citadel as icc  # noqa: E402
from raidobs.cli import run_sections  # noqa: E402
from raidobs.encounter import encounter_of  # noqa: E402
from raidobs.probes import emitted_keys, holder_spans, latch_spans, resolve_guids, silent_keys  # noqa: E402
from raidobs.trace import Trace, clock, combat_deaths, first_deaths, notes, roster_guids  # noqa: E402

ENCOUNTER = "professor-putricide"
TITLE = "Professor Putricide"
HEROIC = (2, 3)
HEROIC_ONLY = {"pp.receiver"}
ADHESIVE = (70447, 72836, 72837, 72838)
GASEOUS_BLOAT = (70672, 72455, 72832, 72833)
MUTATED_PLAGUE = (72451, 72463, 72671, 72672)
UNBOUND_PLAGUE = (70911, 72854, 72855, 72856)
REGURGITATED_OOZE = (70539, 72457, 72875, 72876)
OOZE_ERUPTION = (70492, 72505, 72624, 72625)
EXPUNGED_GAS = (70701,)
BURST_MS = 300
BLOW_MS = 200
WALK_PREFIX = "icc putricide "
KITE_BRANCHES = ("away", "wall", "cross", "none", "locked")
SWAP_KINDS = ("take", "share", "back", "pickup")
PLAGUE_BRANCHES = ("hold", "clear", "pass")
SHARE_FLOOR = 25
INNER_SLOTS = 14
GAS_CLOUD = 37562


def mine(trace: Trace) -> bool:
    return encounter_of(trace) == ENCOUNTER


def refuse(trace: Trace, title: str) -> bool:
    print(title)
    if mine(trace):
        return False
    print(f"  not a {TITLE} pull")
    return True


def heroic(trace: Trace) -> bool:
    return trace.header.get("diff") in HEROIC


def missing_probes(trace: Trace) -> list[str]:
    gone = [key for key, _, _ in silent_keys(emitted_keys(trace), ENCOUNTER)]
    return [key for key in gone if heroic(trace) or key not in HEROIC_ONLY]


def show_banner(trace: Trace) -> None:
    icc.show_banner(trace)
    if not icc.is_icc(trace):
        return
    if not mine(trace):
        print(f"  not a {TITLE} pull, every section below reads empty")
        return
    gone = missing_probes(trace)
    print(f"probes absent from this trace: {', '.join(gone)}" if gone else "all pp.* probes present")


def show_phases(trace: Trace) -> None:
    if refuse(trace, "PHASES"):
        return
    steps = icc.phase_steps(trace)
    if not steps:
        print("  pp.phase never written")
        return
    print("  pp.phase, each step from the first bot to note it\n")
    print(f"    {'from':>9}  {'held':>9}  phase")
    for value, start, stop in steps:
        print(f"    {clock(start):>9}  {clock(stop - start):>9}  {value}")


def burst_rows(trace: Trace) -> list[dict]:
    """Per Ooze Eruption or Expunged Gas: `when`, `spell`, `source`, the players `hit`, the ones it
    `killed`, the per-hit damage `low`/`high` with absorbs, and `on`, the ooze victim or caught kiter."""
    roster = roster_guids(trace)
    deaths: dict[int, list[int]] = collections.defaultdict(list)
    for death in combat_deaths(trace):
        deaths[death["g"]].append(death["t"])
    bursts: list[dict] = []
    for rec in trace.of("dmg"):
        spell = rec.get("sp")
        if (spell not in OOZE_ERUPTION and spell not in EXPUNGED_GAS) or rec.get("d") not in roster:
            continue
        last = bursts[-1] if bursts else None
        if not last or last["spell"] != spell or rec["t"] - last["when"] > BURST_MS:
            last = {"when": rec["t"], "spell": spell, "source": rec.get("s"), "hit": set(), "killed": set(),
                    "amounts": []}
            bursts.append(last)
        last["hit"].add(rec["d"])
        last["amounts"].append((rec.get("a") or 0) + (rec.get("ab") or 0))
        if any(0 <= when - rec["t"] <= BLOW_MS for when in deaths.get(rec["d"], ())):
            last["killed"].add(rec["d"])
    for burst in bursts:
        burst["low"], burst["high"] = min(burst["amounts"]), max(burst["amounts"])
        burst["on"] = burst_victim(trace, burst)
    return bursts


def burst_victim(trace: Trace, burst: dict) -> tuple[int, int] | None:
    """The eruption's rooted victim `(guid, 0)`, or the kiter an Expunged Gas caught `(guid, stacks)`."""
    if burst["spell"] in OOZE_ERUPTION:
        removed = [rec for rec in trace.of("aura") if rec.get("sp") in ADHESIVE and rec.get("r")
                   and -BLOW_MS <= rec["t"] - burst["when"] <= 50]
        return (removed[-1]["d"], 0) if removed else None
    return bloat_at(trace, burst["source"], burst["when"] - 1)


def kilo(amount: int) -> str:
    return f"{amount / 1000:.1f}k"


def show_bursts(trace: Trace) -> None:
    if refuse(trace, "BURSTS"):
        return
    bursts = burst_rows(trace)
    if not bursts:
        print("  no Ooze Eruption or Expunged Gas hit a player")
        return
    print("  each Ooze Eruption (shared within 10 yd of the ooze) and Expunged Gas (the whole raid)\n")
    for burst in bursts:
        eruption = burst["spell"] in OOZE_ERUPTION
        on = burst["on"]
        if on is None:
            whom = ""
        elif eruption:
            whom = f"on {trace.name(on[0])}"
        else:
            whom = f"caught {trace.name(on[0])} at {on[1]} stacks"
        print(f"    {clock(burst['when']):>9}  {'Ooze Eruption' if eruption else 'Expunged Gas':<13}  "
              f"{len(burst['hit']):>2} hit  {len(burst['killed']):>2} died  "
              f"{kilo(burst['low'])}-{kilo(burst['high'])}  {whom}".rstrip())


def aura_windows(trace: Trace, spells: tuple[int, ...]) -> list[dict]:
    """Per application of one of `spells`: `victim`, `source`, `start`, `stop` (the aura's removal, else the
    pull's end), the most `stacks` seen, and whether the victim `died` inside it."""
    end = icc.pull_end(trace)
    open_at: dict[int, dict] = {}
    rows = []
    for rec in trace.of("aura"):
        if rec.get("sp") not in spells:
            continue
        victim = rec["d"]
        if rec.get("r"):
            if victim in open_at:
                row = open_at.pop(victim)
                row["stop"] = rec["t"]
                rows.append(row)
            continue
        row = open_at.setdefault(victim, {"victim": victim, "source": rec.get("s"), "start": rec["t"], "stacks": 0})
        row["stacks"] = max(row["stacks"], rec.get("st") or 1)
    for row in open_at.values():
        row["stop"] = end
        rows.append(row)
    dead = first_deaths(trace)
    for row in rows:
        row["died"] = row["start"] <= dead.get(row["victim"], -1) <= row["stop"]
    return sorted(rows, key=lambda row: row["start"])


def stackers(trace: Trace, victim: int, start: int, stop: int) -> set[int]:
    """The bots that noted standing on `victim` at some point of the window."""
    return {rec["g"] for rec in notes(trace, "pp.stack")
            if start <= rec["t"] <= stop and str(rec.get("txt", "")) == str(victim)}


def kite_counts(trace: Trace, victim: int, start: int, stop: int) -> collections.Counter:
    return collections.Counter(str(rec.get("txt", "")) for rec in notes(trace, "pp.kite")
                               if rec["g"] == victim and start <= rec["t"] <= stop)


def victim_label(trace: Trace, row: dict) -> str:
    human = " human" if row["victim"] in trace.humans else ""
    died = "  died" if row["died"] else ""
    return f"{trace.name(row['victim'])}{human}{died}"


def show_adds(trace: Trace) -> None:
    if refuse(trace, "ADDS"):
        return
    oozes = aura_windows(trace, ADHESIVE)
    print(f"  {len(oozes)} Volatile Ooze victim(s); stack counts the bots that noted standing on each")
    for row in oozes:
        crowd = stackers(trace, row["victim"], row["start"], row["stop"])
        print(f"    {clock(row['start']):>9}  {clock(row['stop'] - row['start']):>9}  "
              f"{victim_label(trace, row)}  stack {len(crowd)}")
    clouds = aura_windows(trace, GASEOUS_BLOAT)
    print(f"\n  {len(clouds)} Gaseous Bloat(s); legs counts the pp.kite branch switches inside each")
    for row in clouds:
        legs = kite_counts(trace, row["victim"], row["start"], row["stop"])
        shown = ", ".join(f"{branch} {legs[branch]}" for branch in KITE_BRANCHES if legs[branch]) or "-"
        print(f"    {clock(row['start']):>9}  {clock(row['stop'] - row['start']):>9}  "
              f"{victim_label(trace, row)}  {shown}")


def duty_counts(trace: Trace) -> collections.Counter:
    """How often the driver switched into each duty, the unit dropped."""
    counts: collections.Counter = collections.Counter()
    for spans in holder_spans(trace, "pp.abom", icc.pull_end(trace)).values():
        for value, _, _ in spans:
            counts[value.split()[0] if value else "none"] += 1
    return counts


def show_abom(trace: Trace) -> None:
    if refuse(trace, "ABOMINATION"):
        return
    end = icc.pull_end(trace)
    drivers = [f"{'none' if value in ('', '0') else resolve_guids(trace, value)}@{clock(start)}"
               for value, start, _ in latch_spans(trace, "pp.driver", end)]
    print("  driver: " + (", ".join(drivers) if drivers else "never written"))
    counts = duty_counts(trace)
    if counts:
        print("  duty switches: " + ", ".join(f"{duty} {n}" for duty, n in sorted(counts.items())))
    spits = spit_rows(trace)
    if not spits:
        print("  no Regurgitated Ooze cast")
        return
    print(f"  {len(spits)} Regurgitated Ooze cast(s), each with the chase its cloud was on")
    for when, target, chase in spits:
        if target not in trace.entries or trace.entries[target] != GAS_CLOUD:
            shown = "-"
        elif chase is None:
            shown = "no victim"
        else:
            shown = f"chasing {trace.name(chase[0])} at {chase[1]} stacks"
        print(f"    {clock(when):>9}  {trace.name(target)}  {shown}")


def bloat_at(trace: Trace, cloud: int, when: int) -> tuple[int, int] | None:
    """`(victim, stacks)` of the Gaseous Bloat `cloud` had on a player at `when`, None when it had none."""
    held: dict[int, int] = {}
    for rec in trace.of("aura"):
        if rec["t"] > when:
            break
        if rec.get("sp") not in GASEOUS_BLOAT or rec.get("s") != cloud:
            continue
        if rec.get("r"):
            held.pop(rec["d"], None)
        else:
            held[rec["d"]] = rec.get("st") or 1
    return next(iter(held.items()), None)


def spit_rows(trace: Trace) -> list[tuple[int, int, tuple[int, int] | None]]:
    """`(when, target, chase)` per Regurgitated Ooze cast; `chase` is its target cloud's `bloat_at`."""
    return [(rec["t"], rec.get("tgt", 0), bloat_at(trace, rec.get("tgt", 0), rec["t"]))
            for rec in trace.of("cast") if rec.get("sp") in REGURGITATED_OOZE]


def plague_peaks(trace: Trace) -> dict[int, int]:
    """The most Mutated Plague stacks each carrier held."""
    peaks: dict[int, int] = {}
    for row in aura_windows(trace, MUTATED_PLAGUE):
        peaks[row["victim"]] = max(peaks.get(row["victim"], 0), row["stacks"])
    return peaks


def swap_rows(trace: Trace) -> list[tuple[int, int, str]]:
    """`(when, bot, kind)` each time a bot was elected to taunt him."""
    rows = []
    for guid, spans in holder_spans(trace, "pp.swap", icc.pull_end(trace)).items():
        rows += [(start, guid, value) for value, start, _ in spans if value in SWAP_KINDS]
    return sorted(rows)


def share_health(trace: Trace) -> dict[int, tuple[int, int]]:
    """Per would-be sharer, the lowest and highest health share its model predicted after one application."""
    seen: dict[int, list[int]] = collections.defaultdict(list)
    for rec in notes(trace, "pp.sharehp"):
        value = str(rec.get("txt", ""))
        if value.isdigit():
            seen[rec["g"]].append(int(value))
    return {guid: (min(values), max(values)) for guid, values in seen.items()}


def receive_rows(trace: Trace) -> list[tuple[int, int]]:
    """`(when, bot)` each time a receiver started walking onto a carrier that couldn't walk."""
    rows = []
    for guid, spans in holder_spans(trace, "pp.plague", icc.pull_end(trace)).items():
        rows += [(start, guid) for value, start, _ in spans if value == "receive"]
    return sorted(rows)


def show_plague(trace: Trace) -> None:
    if refuse(trace, "PLAGUE"):
        return
    peaks = plague_peaks(trace)
    if peaks:
        ranked = sorted(peaks.items(), key=lambda item: (-item[1], trace.name(item[0])))
        print("  Mutated Plague peak stacks: " + ", ".join(f"{trace.name(guid)} {n}" for guid, n in ranked))
    else:
        print("  no Mutated Plague landed")
    swaps = swap_rows(trace)
    if swaps:
        print(f"  {len(swaps)} swap election(s)")
        for when, guid, kind in swaps:
            print(f"    {clock(when):>9}  {trace.name(guid):<14}  {kind}")
    models = share_health(trace)
    if models:
        shown = ", ".join(f"{trace.name(guid)} {low}-{high}%" + (" (passed over)" if low < SHARE_FLOOR else "")
                          for guid, (low, high) in sorted(models.items(), key=lambda item: trace.name(item[0])))
        print(f"  share health model: {shown}")
    braked = {rec["g"] for rec in notes(trace, "pp.brake") if str(rec.get("txt", "")) not in ("", "0")}
    if braked:
        print("  braked: " + ", ".join(sorted(trace.name(guid) for guid in braked)))
    if not heroic(trace):
        print("  normal mode: no Unbound Plague")
        return
    carriers = aura_windows(trace, UNBOUND_PLAGUE)
    print(f"\n  {len(carriers)} Unbound Plague carrier(s)")
    branches = holder_spans(trace, "pp.plague", icc.pull_end(trace))
    for row in carriers:
        seen = collections.Counter(value for value, start, _ in branches.get(row["victim"], [])
                                   if row["start"] <= start <= row["stop"] and value in PLAGUE_BRANCHES)
        shown = ", ".join(f"{branch} {seen[branch]}" for branch in PLAGUE_BRANCHES if seen[branch]) or "-"
        print(f"    {clock(row['start']):>9}  {clock(row['stop'] - row['start']):>9}  "
              f"{victim_label(trace, row)}  {shown}")
    walks = receive_rows(trace)
    if walks:
        print("  receivers walking in: " + ", ".join(f"{trace.name(guid)}@{clock(when)}" for when, guid in walks))


def dodge_counts(trace: Trace) -> collections.Counter:
    """Dodge outcomes by `<hazard> <branch>`, yards dropped; `hold` rows are a walk already in flight."""
    counts: collections.Counter = collections.Counter()
    for rec in notes(trace, "pp.dodge"):
        words = str(rec.get("txt", "")).split()
        if words and words[0] != "hold":
            counts[" ".join(words[:2])] += 1
    return counts


def show_dodges(trace: Trace) -> None:
    if refuse(trace, "DODGES"):
        return
    counts = dodge_counts(trace)
    if not counts:
        print("  pp.dodge never written")
        return
    for outcome, n in sorted(counts.items(), key=lambda item: (-item[1], item[0])):
        print(f"    {n:>4}  {outcome}")
    per_bot = collections.Counter(rec["g"] for rec in notes(trace, "pp.dodge")
                                  if str(rec.get("txt", "")).split()[:1] not in (["hold"], []))
    print("\n  by bot: " + ", ".join(f"{trace.name(guid)} {n}" for guid, n in per_bot.most_common()))


def short_walk(name: str | None) -> str:
    name = name or "?"
    return name[len(WALK_PREFIX):] if name.startswith(WALK_PREFIX) else name


def refused_walks(trace: Trace) -> list[tuple[int, int, str, str]]:
    """`(when, bot, walk, holder)` per encounter walk refused behind another booking, the holder being
    the walk of the bot's last accepted move."""
    last_ok: dict[int, str] = {}
    rows = []
    for rec in trace.of("move"):
        walk = rec.get("by") or ""
        if rec.get("ok"):
            last_ok[rec["g"]] = walk
        elif rec.get("r") == "wait" and walk.startswith(WALK_PREFIX):
            rows.append((rec["t"], rec["g"], walk, last_ok.get(rec["g"], "?")))
    return rows


def stack_starts(trace: Trace) -> list[tuple[dict, int, int]]:
    """Per Volatile Ooze victim: its `aura_windows` row, the bots whose stack walk started in that
    window, and how many of them had their first one refused."""
    moves = [rec for rec in trace.of("move") if rec.get("by") == WALK_PREFIX + "stack"]
    rows = []
    for window in aura_windows(trace, ADHESIVE):
        first: dict[int, bool] = {}
        for rec in moves:
            if window["start"] <= rec["t"] <= window["stop"]:
                first.setdefault(rec["g"], bool(rec.get("ok")))
        rows.append((window, len(first), sum(1 for ok in first.values() if not ok)))
    return rows


def show_walks(trace: Trace) -> None:
    if refuse(trace, "WALKS"):
        return
    refused = refused_walks(trace)
    if not refused:
        print("  no encounter walk was refused behind another")
    else:
        print("  encounter walks refused behind another booking, by the walk holding the bot")
        holders: dict[str, collections.Counter] = collections.defaultdict(collections.Counter)
        for _, _, walk, holder in refused:
            holders[walk][short_walk(holder)] += 1
        for walk, seen in sorted(holders.items(), key=lambda item: -sum(item[1].values())):
            shown = ", ".join(f"{holder} {n}" for holder, n in seen.most_common())
            print(f"    {short_walk(walk):<12}  {sum(seen.values()):>4}  {shown}")
    starts = [row for row in stack_starts(trace) if row[1]]
    if starts:
        print("\n  stack walks per ooze victim: bots that started one, and how many were first refused")
        for window, walkers, held in starts:
            print(f"    {clock(window['start']):>9}  {trace.name(window['victim'])}  {walkers} walking, {held} held up")


def slot_name(value: str) -> str:
    if not value.isdigit():
        return value
    slot = int(value)
    if slot == 0:
        return "released"
    return f"inner {slot}" if slot <= INNER_SLOTS else f"outer {slot}"


def show_spread(trace: Trace) -> None:
    if refuse(trace, "SPREAD"):
        return
    end = icc.pull_end(trace)
    spots = [f"{value}@{clock(start)}" for value, start, _ in latch_spans(trace, "pp.spot", end)]
    print("  boss spot: " + (", ".join(spots) if spots else "never written"))
    rings = [f"{'held' if value == '1' else 'released'}@{clock(start)}"
             for value, start, _ in latch_spans(trace, "pp.rings", end)]
    print("  rings: " + (", ".join(rings) if rings else "never written"))
    slots = holder_spans(trace, "pp.slot", end)
    if not slots:
        print("  pp.slot never written")
        return
    print("\n  pp.slot per bot, each slot it held")
    for guid, spans in sorted(slots.items(), key=lambda item: trace.name(item[0])):
        held = ", ".join(f"{slot_name(value)}@{clock(start)}" for value, start, _ in spans)
        print(f"    {trace.name(guid):<14}  {held}")


def show_cheats(trace: Trace) -> None:
    if refuse(trace, "CHEATS"):
        return
    if (trace.header.get("v") or 0) < icc.CHEAT_SCHEMA:
        print(f"  schema v{trace.header.get('v') or 0} predates the cheat record (v{icc.CHEAT_SCHEMA})")
        return
    rows = icc.cheat_rows(trace)
    own = [row for row in rows if row["own"]]
    if not own:
        print("  no cheat of this encounter fired")
    for row in own:
        print(f"  {row['key']}  {row['n']} use(s) from {clock(row['first'])}")
        print(f"    by  {icc.ranked(trace, row['bots'])}")
        print(f"    on  {icc.named(trace, row['targets'])}")
    others = sum(row["n"] for row in rows if not row["own"])
    if others:
        print(f"  {others} use(s) under other encounters' keys: icecrown_citadel.py --cheats")


SECTIONS = (
    ("phases", "pp.phase, 1 to 3", show_phases),
    ("bursts", "each Ooze Eruption and Expunged Gas: players hit, deaths, per-hit damage", show_bursts),
    ("adds", "Volatile Ooze victims and stacks, Gas Cloud bloats and kites", show_adds),
    ("abom", "the abomination's driver, duty and each Regurgitated Ooze cast", show_abom),
    ("plague", "Mutated Plague stacks and swaps, heroic Unbound Plague", show_plague),
    ("dodges", "each dodge by hazard and how it went", show_dodges),
    ("walks", "encounter walks refused behind another, stackers held up", show_walks),
    ("spread", "the boss spot, the rings' hold and the ring slots", show_spread),
    ("cheats", "this encounter's cheat uses", show_cheats),
)
SUMMARY = ("bursts",)


def main() -> int:
    return run_sections(__doc__, SECTIONS, show_banner, SUMMARY)


if __name__ == "__main__":
    sys.exit(main())
