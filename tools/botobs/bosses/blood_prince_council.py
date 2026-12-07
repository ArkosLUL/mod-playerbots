#!/usr/bin/env python3
"""Read a Blood Prince Council pull from a RaidObs trace: the empowered prince and every bot duty.

    blood_prince_council.py <file>             every section
    blood_prince_council.py <file> --phases    bpc.phase, the prince Invocation of Blood is on
    blood_prince_council.py <file> --targets   per bot: the resolver branches it was handed
    blood_prince_council.py <file> --tanks     per tank: the princes it owned
    blood_prince_council.py <file> --spread    per bot: the lattice nodes it held, its vortex dodges
    blood_prince_council.py <file> --bombs     per duty bot: the Kinetic Bombs it juggled, its shots
    blood_prince_council.py <file> --balls     per bot: ball victim steps and Inferno Flame soaks
    blood_prince_council.py <file> --nucleus   per owner: Keleseth's tank or stand-in collecting Dark Nuclei
    blood_prince_council.py <file> --lances    per Keleseth phase: empowered lances on his owner, its stacks
    blood_prince_council.py <file> --summary   the banner and --lances
    blood_prince_council.py <file> --brake     per bot: threat brake holds on the empowered prince
    blood_prince_council.py <file> --dispels   per dispeller: Glittering Sparks carriers it was dealt
    blood_prince_council.py <file> --defensives  tank buttons and calls to a human tank
    blood_prince_council.py <file> --cheats    this encounter's cheat uses

What the generic views miss here:

- **`bpc.phase` is the empowered prince**: `valanar` from the pull, then `keleseth` or `taldaram` at
  random, then the other, then Valanar again, moving at 45 s and every 46 s after; `none` while the
  Invocation flies to the next one. Per bot, so a step starts at the first bot to note it.
- **`bpc.target` is the resolver branch**: `nucleus` (Keleseth's stand-in hitting one), `owned` (an
  owner on its own prince), `recover` (its prince is on somebody else), `bomb`, `skull`, `brake` (the
  threat brake holds it off the empowered prince), `empowered`, `none`.
- **`bpc.tank` is a bit mask per owner**: 1 Valanar, 2 Keleseth, 4 Taldaram; `0` when it lost them.
  With one tank in the raid a DPS bot holds 2 as Keleseth's stand-in.
- **`bpc.slot` is a lattice node per bot**, 1-41, `0` when it gave it up. Healers keep theirs, the
  ranged follow the empowered prince's side, everyone else holds one only through Empowered Shock
  Vortex; `bpc.hits` is the vortex hits that bot takes on it, its own included, `none` outside the
  cast. `bpc.dodge` is a bot without a node stepping off a Shock Vortex: `melee`, `clear`, `blocked`
  (no clear spot within 20 yd).
- **`bpc.bomb` is the bomb a duty bot juggles**, `0` once it is gone; `bpc.juggle` `shoot` while the
  bomb falls low with nobody's hit on it, `wait` otherwise. `bpc.petbomb` is the bomb the bot's pet
  stays under.
- **`bpc.ball` is a ball's victim**: `plain` or `inferno`, then `clear` (nobody in reach of the
  explosion), `step` (walking clear), `fewest` (walking to the least crowded node) or `none`.
  `bpc.soak` is `1` on a soaker of the live Ball of Inferno Flame; `bpc.flame` is the Inferno victim's
  button, `safe` when the explosion leaves it above a quarter, `none` with nothing to cast, `idle`
  otherwise.
- **`bpc.nucleus` is Keleseth's owner**: `cast N` (a damaging spell on one) or `hit N` (a stand-in
  attacking one) with N Shadow Resonance stacks, `walk` toward one out of reach, `cooldown` (no hit
  ready in reach), `full` at six, `none` with no loose nucleus.
- **`--lances` is what kills in his phase**: a nucleus beams Shadow Resonance (-35% shadow taken each)
  on whoever last hit it directly, so the owner's stacks as each Empowered Shadow Lance lands say whether
  it held them. A taunt holds one for 3 s only.
- **`bpc.brake` is `1` while the brake holds**: 90% of the empowered prince's owner's threat (his
  victim's with no owner on him), freed at 80%.
- **`bpc.dispel` is a Glittering Sparks carrier**, its value the bot dealt to dispel it.
- **`bpc.defensive` is the tank ladder's pick**, a cast name, `idle` outside a window: Keleseth's tank
  through his empowered Shadow Lance, any tank under 40%. `bpc.humancall` is a call to a human tank.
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
from raidobs.probes import emitted_keys, holder_spans, silent_keys  # noqa: E402
from raidobs.trace import Trace, clock, combat_deaths, notes, roster_guids  # noqa: E402

ENCOUNTER = "blood-prince-council"
TITLE = "Blood Prince Council"
PRINCES = ((1, "valanar"), (2, "keleseth"), (4, "taldaram"))
TARGET_BRANCHES = ("nucleus", "owned", "recover", "bomb", "skull", "brake", "empowered", "none")
DEFENSIVE = "bpc.defensive"
HUMAN_CALL = "bpc.humancall"
# a button counts for a window from this long before it opens until this long after it closes
WINDOW_LEAD_MS = 1500
WINDOW_TAIL_MS = 1500
# cast names, any rank
TANK_BUTTONS = frozenset({"Last Stand", "Shield Wall", "Divine Protection", "Barkskin", "Frenzied Regeneration",
                          "Survival Instincts", "Anti-Magic Shell", "Vampiric Blood", "Icebound Fortitude"})
KELESETH_BIT = 2
SHADOW_RESONANCE = 71822
EMPOWERED_LANCES = frozenset({71815, 72809, 72810, 72811})


def mine(trace: Trace) -> bool:
    return encounter_of(trace) == ENCOUNTER


def refuse(trace: Trace, title: str) -> bool:
    print(title)
    if mine(trace):
        return False
    print(f"  not a {TITLE} pull")
    return True


def show_banner(trace: Trace) -> None:
    icc.show_banner(trace)
    if not icc.is_icc(trace):
        return
    if not mine(trace):
        print(f"  not a {TITLE} pull, every section below reads empty")
        return
    gone = [key for key, _, _ in silent_keys(emitted_keys(trace), ENCOUNTER)]
    print(f"probes absent from this trace: {', '.join(gone)}" if gone else "all bpc.* probes present")


def show_phases(trace: Trace) -> None:
    if refuse(trace, "PHASES"):
        return
    steps = icc.phase_steps(trace)
    if not steps:
        print("  bpc.phase never written")
        return
    print("  bpc.phase, each step from the first bot to note it\n")
    print(f"    {'from':>9}  {'held':>9}  empowered")
    for value, start, stop in steps:
        print(f"    {clock(start):>9}  {clock(stop - start):>9}  {value}")


def value_counts(trace: Trace, key: str, word_only: bool = False) -> dict[int, collections.Counter]:
    """Per guid: how many spans each value of `key` started, by its first word when `word_only`."""
    rows: dict[int, collections.Counter] = {}
    for guid, spans in holder_spans(trace, key, icc.pull_end(trace)).items():
        counts: collections.Counter = collections.Counter()
        for value, _, _ in spans:
            counts[value.split(" ")[0] if word_only else value] += 1
        rows[guid] = counts
    return rows


def by_name(trace: Trace, rows: dict) -> list:
    return sorted(rows.items(), key=lambda item: trace.name(item[0]))


def counted(counts: collections.Counter, order: tuple[str, ...] = ()) -> str:
    keys = [key for key in order if counts[key]] + sorted(key for key in counts if key not in order)
    return ", ".join(f"{key} {counts[key]}" for key in keys) or "-"


def show_targets(trace: Trace) -> None:
    if refuse(trace, "TARGETS"):
        return
    rows = value_counts(trace, "bpc.target")
    if not rows:
        print("  bpc.target never written")
        return
    print("  per bot: spans of each resolver branch\n")
    for guid, counts in by_name(trace, rows):
        print(f"    {trace.name(guid)}  {counted(counts, TARGET_BRANCHES)}")


def prince_names(mask: str) -> str:
    bits = int(mask) if mask.isdigit() else 0
    return "+".join(name for bit, name in PRINCES if bits & bit) or "none"


def tank_rows(trace: Trace) -> list[dict]:
    """Per tank that noted bpc.tank: every mask it held in order, as prince names, with its start."""
    rows = []
    for guid, spans in holder_spans(trace, "bpc.tank", icc.pull_end(trace)).items():
        rows.append({"guid": guid, "held": [(prince_names(value), start) for value, start, _ in spans]})
    return sorted(rows, key=lambda row: trace.name(row["guid"]))


def show_tanks(trace: Trace) -> None:
    if refuse(trace, "TANKS"):
        return
    rows = tank_rows(trace)
    if not rows:
        print("  bpc.tank never written")
        return
    print("  per tank: the princes it owned, from when\n")
    for row in rows:
        held = ", ".join(f"{names} {clock(start)}" for names, start in row["held"])
        print(f"    {trace.name(row['guid'])}  {held}")


def spread_rows(trace: Trace) -> list[dict]:
    """Per bot: `nodes` (distinct nodes held), `moves` (node to another node), `released` (back to 0)
    and `dodges` (bpc.dodge spans other than none, by value)."""
    dodges = value_counts(trace, "bpc.dodge")
    rows = {}
    for guid, spans in holder_spans(trace, "bpc.slot", icc.pull_end(trace)).items():
        nodes = {value for value, _, _ in spans if value != "0"}
        moves = released = 0
        last = None
        for value, _, _ in spans:
            if value == "0":
                released += last is not None
                last = None
                continue
            moves += last is not None and last != value
            last = value
        rows[guid] = {"guid": guid, "nodes": len(nodes), "moves": moves, "released": released}
    hits = value_counts(trace, "bpc.hits")
    for guid in set(dodges) | set(hits):
        rows.setdefault(guid, {"guid": guid, "nodes": 0, "moves": 0, "released": 0})
    for guid, row in rows.items():
        counts = dodges.get(guid, collections.Counter())
        row["dodges"] = collections.Counter({key: n for key, n in counts.items() if key != "none"})
        row["hits"] = collections.Counter({key: n for key, n in hits.get(guid, {}).items() if key != "none"})
    return sorted(rows.values(), key=lambda row: trace.name(row["guid"]))


def show_spread(trace: Trace) -> None:
    if refuse(trace, "SPREAD"):
        return
    rows = spread_rows(trace)
    if not rows:
        print("  bpc.slot and bpc.dodge never written")
        return
    print("  per bot: nodes held, node-to-node moves, releases, vortex dodges, scatter windows as hits:count\n")
    for row in rows:
        hits = ", ".join(f"{key}:{row['hits'][key]}" for key in sorted(row["hits"])) or "-"
        print(f"    {trace.name(row['guid'])}  nodes {row['nodes']}  moves {row['moves']}"
              f"  released {row['released']}  dodges {counted(row['dodges'])}  hits {hits}")


def distinct_held(trace: Trace, key: str) -> dict[int, tuple[int, int]]:
    """Per guid: `(distinct units held, straight switches from one to another)` for a unit-valued key."""
    out = {}
    for guid, spans in holder_spans(trace, key, icc.pull_end(trace)).items():
        held = {value for value, _, _ in spans if value != "0"}
        switches = 0
        last = None
        for value, _, _ in spans:
            if value == "0":
                last = None
                continue
            switches += last is not None and last != value
            last = value
        out[guid] = (len(held), switches)
    return out


def bomb_rows(trace: Trace) -> list[dict]:
    """Per duty bot or pet owner: `bombs` (distinct bombs held), `switches` (one bomb straight to
    another), `shots` (bpc.juggle `shoot` spans) and `pet` (distinct bombs its pet stayed under)."""
    shots = value_counts(trace, "bpc.juggle")
    duty = distinct_held(trace, "bpc.bomb")
    pets = distinct_held(trace, "bpc.petbomb")
    rows = []
    for guid in set(duty) | set(pets):
        bombs, switches = duty.get(guid, (0, 0))
        rows.append({"guid": guid, "bombs": bombs, "switches": switches,
                     "shots": shots.get(guid, collections.Counter())["shoot"], "pet": pets.get(guid, (0, 0))[0]})
    return sorted(rows, key=lambda row: (-row["bombs"], -row["pet"], trace.name(row["guid"])))


def show_bombs(trace: Trace) -> None:
    if refuse(trace, "BOMBS"):
        return
    rows = bomb_rows(trace)
    if not rows:
        print("  bpc.bomb and bpc.petbomb never written")
        return
    print("  per duty bot: bombs juggled, bomb-to-bomb switches, shot windows, bombs its pet stayed under\n")
    for row in rows:
        print(f"    {trace.name(row['guid'])}  bombs {row['bombs']}  switches {row['switches']}  shots {row['shots']}"
              f"  pet {row['pet']}")


def show_balls(trace: Trace) -> None:
    if refuse(trace, "BALLS"):
        return
    victims = value_counts(trace, "bpc.ball")
    soaks = value_counts(trace, "bpc.soak")
    flames = {guid: collections.Counter({key: n for key, n in counts.items() if key != "idle"})
              for guid, counts in value_counts(trace, "bpc.flame").items()}
    flames = {guid: counts for guid, counts in flames.items() if counts}
    if not victims and not soaks:
        print("  bpc.ball and bpc.soak never written")
        return
    print("  per bot: ball victim spans by kind and answer, Inferno Flame soaks, Inferno catch buttons\n")
    for guid in sorted(set(victims) | set(soaks) | set(flames), key=trace.name):
        soaked = soaks.get(guid, collections.Counter())["1"]
        print(f"    {trace.name(guid)}  {counted(victims.get(guid, collections.Counter()))}  soaks {soaked}"
              f"  flame {counted(flames.get(guid, collections.Counter()))}")


def show_nucleus(trace: Trace) -> None:
    if refuse(trace, "NUCLEUS"):
        return
    rows = value_counts(trace, "bpc.nucleus", word_only=True)
    if not rows:
        print("  bpc.nucleus never written")
        return
    print("  per owner: spans of each nucleus answer\n")
    for guid, counts in by_name(trace, rows):
        print(f"    {trace.name(guid)}  {counted(counts, ('cast', 'hit', 'walk', 'cooldown', 'full', 'none'))}")


def lance_rows(trace: Trace) -> list[dict]:
    """Per Keleseth phase (`bpc.phase` keleseth, and every lance until the next one): `start`, `owners`
    (who held his bit when a lance hit them, in order), `on_owner` and `on_others` (Empowered Shadow
    Lance hits), `stacks` (the owner's Shadow Resonance beams as each of its hits landed) and `deaths`
    (deaths to the lance)."""
    starts = [start for value, start, _ in icc.phase_steps(trace) if value == "keleseth"]
    if not starts:
        return []
    rows = [{"start": start, "owners": [], "on_owner": 0, "on_others": 0, "stacks": [], "deaths": 0}
            for start in starts]

    def row_at(when: int) -> dict | None:
        held = [row for row in rows if row["start"] <= when]
        return held[-1] if held else None

    masks: dict[int, int] = {}
    beams: dict[int, set] = collections.defaultdict(set)
    for rec in trace.records:
        event = rec.get("e")
        if event == "note" and rec.get("k") == "bpc.tank":
            masks[rec["g"]] = int(rec["txt"]) if str(rec.get("txt", "")).isdigit() else 0
        elif event == "aura" and rec.get("sp") == SHADOW_RESONANCE:
            if rec.get("r"):
                beams[rec["d"]].discard(rec.get("s"))
            else:
                beams[rec["d"]].add(rec.get("s"))
        elif event == "dmg" and rec.get("sp") in EMPOWERED_LANCES:
            row = row_at(rec["t"])
            if row is None:
                continue
            victim = rec.get("d")
            if masks.get(victim, 0) & KELESETH_BIT:
                row["on_owner"] += 1
                row["stacks"].append(len(beams[victim]))
                if victim not in row["owners"]:
                    row["owners"].append(victim)
            else:
                row["on_others"] += 1
    for death in combat_deaths(trace):
        rewind = death.get("rewind") or []
        row = row_at(death["t"])
        if row is not None and rewind and len(rewind[-1]) >= 3 and rewind[-1][2] in EMPOWERED_LANCES:
            row["deaths"] += 1
    return rows


def show_lances(trace: Trace) -> None:
    if refuse(trace, "LANCES"):
        return
    rows = lance_rows(trace)
    if not rows:
        print("  Keleseth was never empowered")
        return
    print("  per Keleseth phase: his owners, Empowered Shadow Lances on them and on others, the owner's"
          " Shadow Resonance\n  stacks as each landed (min/median/max), lance deaths\n")
    for row in rows:
        stacks = sorted(row["stacks"])
        spread = f"{stacks[0]}/{stacks[len(stacks) // 2]}/{stacks[-1]}" if stacks else "-"
        owners = ", ".join(trace.name(guid) for guid in row["owners"]) or "-"
        print(f"    {clock(row['start'])}  {owners}  on owner {row['on_owner']}  on others {row['on_others']}"
              f"  stacks {spread}  deaths {row['deaths']}")


def brake_rows(trace: Trace) -> list[tuple[int, int, int]]:
    """`(guid, holds, held ms)` per bot the threat brake held, by name."""
    rows = []
    for guid, spans in holder_spans(trace, "bpc.brake", icc.pull_end(trace)).items():
        held = [(start, stop) for value, start, stop in spans if value == "1"]
        rows.append((guid, len(held), sum(stop - start for start, stop in held)))
    return sorted(rows, key=lambda row: trace.name(row[0]))


def show_brake(trace: Trace) -> None:
    if refuse(trace, "BRAKE"):
        return
    rows = brake_rows(trace)
    if not rows:
        print("  bpc.brake never written")
        return
    print("  per bot: threat brake holds on the empowered prince and their total\n")
    for guid, holds, held in rows:
        print(f"    {trace.name(guid)}  holds {holds}  held {clock(held)}")


def show_dispels(trace: Trace) -> None:
    if refuse(trace, "DISPELS"):
        return
    dealt: collections.Counter = collections.Counter()
    for _, spans in holder_spans(trace, "bpc.dispel", icc.pull_end(trace)).items():
        for value, _, _ in spans:
            if value.isdigit() and value != "0":
                dealt[int(value)] += 1
    if not dealt:
        print("  bpc.dispel never written")
        return
    print("  per dispeller: Glittering Sparks carriers it was dealt\n")
    for guid, n in sorted(dealt.items(), key=lambda item: trace.name(item[0])):
        print(f"    {trace.name(guid)}  {n}")


def casts_named(trace: Trace, names: frozenset) -> list[tuple[int, int, str]]:
    """`(t, guid, spell name)` for every roster cast of one of `names`, once per ms."""
    roster = roster_guids(trace)
    named = ((rec["t"], rec.get("s"), trace.spells.get(rec.get("sp"), "")) for rec in trace.of("cast")
             if rec.get("s") in roster)
    return sorted({cast for cast in named if cast[2] in names})


def tank_windows(trace: Trace) -> list[tuple[int, int, int, list[str]]]:
    """`(start, stop, tank, values)` per run of non-idle `bpc.defensive` values of one tank."""
    end = icc.pull_end(trace)
    out = []
    for guid, spans in holder_spans(trace, DEFENSIVE, end).items():
        run: list[tuple[str, int, int]] = []
        for span in spans + [("idle", end, end)]:
            if span[0] != "idle":
                run.append(span)
            elif run:
                out.append((run[0][1], run[-1][2], guid, [value for value, _, _ in run]))
                run = []
    return sorted(out)


def show_defensives(trace: Trace) -> None:
    if refuse(trace, "DEFENSIVES"):
        return
    windows = tank_windows(trace)
    if not windows:
        print(f"  {DEFENSIVE} never offered a button")
    casts = casts_named(trace, TANK_BUTTONS)
    for start, stop, tank, values in windows:
        low, high = start - WINDOW_LEAD_MS, stop + WINDOW_TAIL_MS
        spent = [cast for cast in casts if cast[1] == tank and low <= cast[0] <= high]
        offered = ", ".join(dict.fromkeys(values))
        cast = ", ".join(f"{name} {(when - start) / 1000:+.1f}s" for when, _, name in spent) or "none"
        print(f"  {clock(start)}  {trace.name(tank):<10} {clock(stop - start):>9}  offered {offered}; cast {cast}")
    calls = notes(trace, HUMAN_CALL)
    if calls:
        print("  calls to a human tank  " + ", ".join(f"{rec['txt']} {clock(rec['t'])}" for rec in calls))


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
    ("phases", "bpc.phase, the empowered prince", show_phases),
    ("targets", "per bot: the resolver branches it was handed", show_targets),
    ("tanks", "per tank: the princes it owned", show_tanks),
    ("spread", "per bot: lattice nodes held and vortex dodges", show_spread),
    ("bombs", "per duty bot: Kinetic Bombs juggled and shots", show_bombs),
    ("balls", "per bot: ball victim steps and Inferno Flame soaks", show_balls),
    ("nucleus", "per owner: Dark Nucleus collection", show_nucleus),
    ("lances", "per Keleseth phase: empowered lances on his owner, its Shadow Resonance stacks", show_lances),
    ("brake", "per bot: threat brake holds on the empowered prince", show_brake),
    ("dispels", "per dispeller: Glittering Sparks carriers it was dealt", show_dispels),
    ("defensives", "tank buttons and calls to a human tank", show_defensives),
    ("cheats", "this encounter's cheat uses", show_cheats),
)
SUMMARY = ("lances",)


def main() -> int:
    return run_sections(__doc__, SECTIONS, show_banner, SUMMARY)


if __name__ == "__main__":
    sys.exit(main())
