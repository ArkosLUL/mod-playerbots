#!/usr/bin/env python3
"""Read a Festergut pull from a RaidObs trace: stands, spores, goo, the tanks, defensives, cheats.

    festergut.py <file>               every section
    festergut.py <file> --phases      fg.phase, the spore cycle
    festergut.py <file> --stands      each bot's roster stand and how long it held each kind
    festergut.py <file> --spores      each spore window: carriers, where each was sent, who stacked where, shifts
    festergut.py <file> --flips       each far anchor flip and stack shift inside a spore window: how long
                                      before the burst, and the bots on that stack its Blighted Spores missed
    festergut.py <file> --healers     bot healers walking with no heal cast: the pull, each spore window to 8 s
                                      past its end with its far anchor, and the tank's lowest health then
    festergut.py <file> --bursts      the 8 s after each spore burst: his stacks, the tank he was on at its
                                      lowest, the healing it got of all, healers walking, tank deaths
    festergut.py <file> --goo         heroic Malleable Goo: impacts and when each lands against its window's
                                      burst, each bot's dodges, the leg flips
    festergut.py <file> --pins        stand walks begun 1.5 s or more after their stand, past goo on its spot
                                      and a gas hold, with the bot's last spell cast before (a channel holding
                                      it there)
    festergut.py <file> --opening     the bot healers until the pets go loose: nearest yards to him, spells
                                      begun inside his reach, his melee on them, his non-tank targets and
                                      which of them stopped where it stood
    festergut.py <file> --targets     what the resolver had the bots on, by rule
    festergut.py <file> --tanks       who held him, swaps, bubbles, the brake, drags, peak Gastric Bloat
    festergut.py <file> --drags       each drag: the holder, his yards off his spot before and after, how far
                                      past it he ended, his walk, the gap to the next one
    festergut.py <file> --defensives  tank buttons, each stretch at 3 Inhaled Blight, calls to a human tank,
                                      Pungent Blight cover and buttons
    festergut.py <file> --race        raid damage against the berserk, by role and spore window, non-tanks hit,
                                      how far he walked
    festergut.py <file> --vilegas     each Vile Gas: his stacks, how many stood past its range, its target,
                                      the players its gas hit
    festergut.py <file> --redirects   each hunter's and rogue's Misdirection or Tricks of the Trade, by target
    festergut.py <file> --guide       one line per video guide tactic: pass or FAIL against its rule, the value
    festergut.py <file> --cheats      this encounter's cheat uses
    festergut.py <file> --ahead       the members Pungent Blight killed and the health it left the rest, and tank
                                      deaths and healing as on a boss the raid heals ahead (nobody does here)
    festergut.py --ahead --window <report or trace>...  the same over a set of pulls, against the old ones

What the generic views miss here:

- **His trace opens on the engage**, named by the encounter credit: his boss state moves only once
  Putricide reaches his balcony, about 7 s in, and nothing the bots do reads it.
- **`fg.slot` counts from 1.** 1-18 are the Vile Gas slots, 19 the melee legs, 20 and 21 the tank spots;
  `0` is a release. A melee bot on a slot is a fill: too few ranged stood out for Vile Gas (3 on 10-man,
  8 on 25-man).
- **`fg.stand` is the stand a bot holds right now**: `slot`, `leg`, `tank`, `close`, `far` or `far2` for a
  spore stack, `drag` for the holder walking him back, `gas` for a step 12 yd clear of a Vile Gas victim's
  spot (inside a spore wave only while the gas ends 3 s before the spores burst), `gassed` for a ranged or
  healer victim held on the spot it was cast at, `victim` for a non-tank he is on before the pets go loose,
  stopped where it stood, `none` while it holds nothing (the legs release once he stands 3.5 yd off his
  spot).
- **`fg.gasdue` is raid-wide**: `1` from 5.5 to 11.5 s after a spore burst until a Vile Gas cast (it lands
  20 s after the Gas Spore cast, 8 s past the burst). A ranged or healer bot then starts no stand walk while
  nobody and no held stand is within 8.5 yd of it: `fg.gashold` notes `hold`, `crowded` when it walks
  anyway, `none` outside the window.
- **`fg.holderheal` is `due` for a holy paladin or discipline priest bot** while the tank he is on is under
  50% within 8 s of a spore burst at 2 or 3 Inhaled Blight, once the pets go loose; it heals that tank first.
- **`fg.openwait` is the opening gate at the engage**: `0` ready, `1` a dead member, `2` a fresh login,
  `3` a paladin's blessing, `4` a ritual portal, `5` never checked before the engage; the guide's opening
  line names it when a bot was off its slot. `fg.openlead` is how many ms it had been ready by the engage,
  `fg.openheld` the last wait before that in `fg.openwait`'s numbers (`0` ready at its first check).
- **`fg.carrier` is the group a Gas Spore carrier was sent to**, 1 the tanks and melee, 2 the ranged and
  healers (on 25-man the south half, slot 1 with it), 3 the north half on 25-man (slot 8 with it), dealt
  once a wave and again after a swap inside it.
- **`fg.leg`, `fg.sporespot` and `fg.sporespot2` are raid-wide**: the melee leg (1 south-east, 2
  north-east), group 2's spore stack (10-man 1 east, behind him, 2 north; 25-man 1 on slot 4, 2 on slot 11)
  and group 3's (25-man only, 1 on slot 5, 2 on slot 12), each flipped once goo lands on the one in use; a
  far stack doesn't flip in the last `FG_FLIP_CUTOFF_MS` before its burst, where its shift takes the goo.
  `--flips` reads each flip and shift inside a window against its burst: the bots holding that stack's
  stand then that took no Blighted Spores within 1.5 s of it missed it.
- **`fg.closeshift`, `fg.farshift` and `fg.farshift2` are raid-wide**: `1` while goo has moved that spore
  group onto one clear spot with its fixed player (the holder, or the player it rings) still in the burst,
  `2` without him, `0` otherwise; `fg.farshift2` is 25-man only.
- **Misdirection and Tricks of the Trade go to the tank he is on**, or the tank taking him over at a swap;
  `--redirects` reads them off the cast records, a cast on the tank he turns to within 3 s counting as the
  one taking over.
- **`fg.drag` is raid-wide**: `1` from him standing 3.5 yd off his spot until he has stopped within 2.5 yd
  of it, or stopped, not mid-cast, with the holder parked on the drag spot fixed as it began. `--race` counts the drags
  and the yards he walked from 0:30, past the opener's pickup: a clean pull shows none and about 0.
  `--drags` measures each against his spawn (4267.92, 3137.26): `past` positive is an overshoot.
- **`fg.bloatclear` goes `1` on a paladin holder at 9 Gastric Bloat with nobody to take him**; its
  Divine Shield cast is the bubble, cancelled as it lands.
- **`fg.goo` is a dodge's branch**: `stand` back to a clear stand, `spread` to a spot 8.5 yd from everyone
  (12 for a Vile Gas victim),
  `tight` to the nearest clear one, `goo` to one clear of the goo alone when the Vile Gas keepout (12 yd off
  another victim's spot) left none, `none` when nothing cleared; `out` between dodges. A throw's `haz` record
  is its target spot; `--goo` lands it flying `FG_GOO_SPEED` from `ICC_FG_GOO_SOURCE`. Inside a spore wave
  the bots ignore one landing past its burst by `FG_GOO_BURST_LEAD_MS` until the burst.
- **`--pins` reads stand walks off the `move` records** (`by` the stand action) against the `fg.stand` note
  that sent them; a raid-wide flip or shift, the bot's own `fg.goo` or `fg.gashold`, its last sample within
  2.5 yd of the walk's spot or the end of a goo throw's 8.5 s within 7.5 yd of that spot restarts the clock,
  so a bot knocked off its stand and walking straight back, or waiting out goo on it, shows none. A
  raid-wide key restates its value whenever another bot runs the tick, which is no flip. The label is the
  last spell cast, since a channel lets other actions (Destroy Soul Shard) run.
- **`--opening` measures his reach as the core does**: his 8 yd combat reach, the player's 1.5, 4/3, the
  2.66 yd moving leeway and `FG_OPENING_MARGIN`, inside which a duty bot healer holds its spells until
  `fg.petsfree`.
- **The swap is one elected taunt at 9 Gastric Bloat** (row 2198: 72219/72551/72552/72553). `fg.swap` goes
  `1` for the elected tank; the taunt is its `icc festergut bloat swap` act row. `fg.brake` holds a tank
  not holding him past 90% of the holder's threat, until under 80%, and a damage dealer past 100% in his
  melee range or 120% out of it, until 10 points under.
- **The race reads `dealt` off the snapshots**, each roster bot's damage less its pre-roll value, against
  his health from the `unit` record; a non-tank he hit counts only before the first tank death, since
  after one the next on his threat list takes him by design, and a pet or guardian counts apart.
- **`fg.defensive` is the tank ladder's pick**, a cast name, `idle` outside a window: the holder from 2
  Inhaled Blight once a cycle, from 3 every time one ends, any tank under 40%; `kept` while its last
  ready button waits for 3 and a hit taking it under 70%.
- **Vile Gas's range grows with his stacks**: he picks a player past his melee by 5 yd, his 8 yd reach
  20% more a stack (14.5 yd from his centre, 19.3 at three), and anyone once fewer than 8 (25) or 3 (10)
  stand there. `--vilegas` counts the living roster past it from the snapshot before the cast. Its victim
  is disoriented for 6 s, wandering up to 2.8 yd, and pulses 8 yd around itself every 2 s.
- **A healer walking a stand or a goo dodge heals nothing**: the walk claims every engine pass until it
  arrives. `--healers` counts a bot healer moving with no targeted cast for 1.5 s off the snapshots, so a
  heal cast the walk let through still breaks it.
- **A spore burst is a spore window's end**: the carriers' Gas Spore runs out and everyone stacked with one
  takes Blighted Spores for 6 s, the tank he is on included, while the stacks walk back to their stands.
  `--bursts` reads the 8 s after each; a tank death counts against the burst whose 8 s it fell in.
- **A stretch at 3 Inhaled Blight runs from the third Inhale Blight landing** (its cast record plus the
  3.5 s cast; the boss's own aura isn't recorded) to the Pungent Blight cast that clears it.
- **`fg.external` is the external a bot is due to put on the tank he is on**: `pain suppression`,
  `hand of sacrifice` or `guardian spirit`, in that order, one bot at a time while he has 3 Inhaled Blight
  and that tank carries none of them; priest healers and paladins that aren't tanks note it, a paladin
  only from 70% health, a retribution one before a holy one; `none` otherwise. A spell its other talent
  spec holds counts as missing.
- **`--guide` checks the video guide's tactics**, each against the rule in its brackets. The stack points are
  the far anchors' home slots, 4 and 5 on 25-man and 1 on 10-man, where the healers who stand still to cast
  sit. A healer counts as off its point past `FG_SPORE_RING` less `FG_STAND_PARK` from the slot's spot in
  `ICC_FG_SLOTS`, where none parked on the spore ring can stand; that time counts only inside spore windows
  while the anchor is home and the healer holds no `gas` stand, so a goo flip or a Vile Gas step doesn't
  fail it. The externals line
  adds what `fg.external` called in each stretch, once a trace carries the key. The covers and the
  raid heal are read off cast records from the Pungent Blight cast on, an Aura Mastery passing only from a
  paladin whose `icc.aura` read `shadow`; a cast the pull's end cut off before it landed doesn't count.
- **Opening spots are taken before the pull**, so `fg.stand` never shows them: the trace re-notes each
  `fg.slot` as it opens, and `--guide` checks every bot whose first slot lies 23 yd (his aggro range for a
  level 80) plus `FG_OPENING_MARGIN` from his spot against its position at the engage, within
  `FG_STAND_UNPARK`. It fails a non-tank bot or pet within 23 yd of his spot in a snapshot before the engage,
  and names the nearest. It also wants his melee only on tanks until the pets go loose (`fg.petsfree`, or a
  tank taking him if later): a non-tank he turns to in that time (threat off a healer's proc does that for a
  moment) passes unless his melee lands on it, but one he was on before the engage pulled him. A pet he
  turns to before a tank always fails: the trace records no hits on pets.
- **`fg.petsfree` goes `1` once a tank has held him 2 s, or 5 s into the pull**: bot pets stay passive
  until then, so they can't take him off the tank at the pull. Their buff autocasts (Furious Howl, Rabid,
  Fire Shield) stay off with it, since a buff's threat turns him to the pet: `fg.petbuffs` notes `held` as
  the owner turns them off and `free` as it turns them back on.
- **The Sacrifice line takes each stretch's first Hand of Sacrifice on the tank he was on** and counts the
  other healers' Renew, Rejuvenation or Riptide on its paladin until the Hand's removal record, 12 s
  without one. A stretch without one names each paladin's `fg.handwhy`: why its Hand wasn't ready
  while he had 3 Inhaled Blight and the tank carried no external (`health`, `spell`, `range`,
  `cooldown`, `mana`, `los`, `tank`, `dead`, or `ready`, with the spell id if the name resolved to
  another), `idle` otherwise. The Nitro line reads 54861 casts from the engage, each against the
  farthest yards its bot got from where it boosted within 5 s, `FG_NITRO_FROM` less `FG_STAND_UNPARK`
  at least; a use whose 5 s the pull's end, the bot's death or its own goo dodge cuts short or turns
  doesn't count to the length, and only a tank he was on counts as his.
- **The Inoculated line counts stacks as Pungent Blight lands**, its cast record plus its 3 s: a spore
  wave bursting inside the cast still counts, and a cast the kill cut off never landed. The blight's own
  removal of Inoculated can be recorded a few ms before that, so a removal inside the cast doesn't count.
"""
from __future__ import annotations

import bisect
import collections
import functools
import math
import pathlib
import re
import sys

# Run as a script from bosses/, so the raidobs package one level up is not on the path yet.
sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from bosses import icecrown_citadel as icc  # noqa: E402
from raidobs.cli import run_sections  # noqa: E402
from raidobs.encounter import encounter_of  # noqa: E402
from raidobs.geometry import NUMBER, anchor, at, dist2, frames, guids_of_entry, radius, track  # noqa: E402
from raidobs.healing import Judge, judged_row, judged_window, show_judged  # noqa: E402
from raidobs.hits import health_left, left_text  # noqa: E402
from raidobs.paths import raid_source_or_missing  # noqa: E402
from raidobs.probes import emitted_keys, holder_spans, latch_spans, silent_keys  # noqa: E402
from raidobs.trace import Trace, clock, combat_deaths, notes, roster_guids  # noqa: E402

ENCOUNTER = "festergut"
TITLE = "Festergut"
NPC_FESTERGUT = 36626
SPELL_GAS_SPORE = 69279
GASTRIC_BLOAT = (72219, 72551, 72552, 72553)
PUNGENT_BLIGHT = (69195, 71219, 73031, 73032)
PUNGENT_CAST_MS = 3000
INHALE_BLIGHT = 69165
INHALE_CAST_MS = 3500
MAJOR_INHALES = 3
# Putricide's own Malleable Goo and the balcony one he throws on heroic, both difficulty-free
GOO_SPELLS = (70852, 72296)
BLOAT_SWAP = 9
SLOT = "fg.slot"
STAND = "fg.stand"
CARRIER = "fg.carrier"
LEG = "fg.leg"
SPORESPOT = "fg.sporespot"
SPORESPOT2 = "fg.sporespot2"
CLOSESHIFT = "fg.closeshift"
FARSHIFT = "fg.farshift"
FARSHIFT2 = "fg.farshift2"
DRAG = "fg.drag"
GOO = "fg.goo"
GOO_OUT = "out"
TARGET = "fg.target"
SWAP = "fg.swap"
BLOATCLEAR = "fg.bloatclear"
DIVINE_SHIELD = 642
CLASS_PALADIN = 2
BRAKE = "fg.brake"
DEFENSIVE = "fg.defensive"
HUMAN_CALL = "fg.humancall"
COVER = "icc.cover"
PERSONAL = "icc.personal"
SWAP_ACTION = "icc festergut bloat swap"
FIRST_LEG = 19
FIRST_TANK_SPOT = 20
GROUPS = {"1": "close", "2": "far", "3": "far2"}
STACKS = tuple(GROUPS.values())
SHIFTS = ((CLOSESHIFT, "close"), (FARSHIFT, "far"), (FARSHIFT2, "far2"))
FLIPS = ((SPORESPOT, "far"), (SPORESPOT2, "far2"))
BLIGHTED_SPORES = "Blighted Spores"
BURST_HIT_MS = 1500
HEROIC = (2, 3)
HEROIC_ONLY = {GOO}
TWENTY_FIVE = (1, 3)
TWENTY_FIVE_ONLY = {SPORESPOT2, FARSHIFT2}
MISDIRECTION = 34477
TRICKS = 57934
REDIRECTS = {MISDIRECTION: "Misdirection", TRICKS: "Tricks"}
REDIRECT_COOLDOWN_MS = 30000
TAKE_OVER_MS = 3000
# a button counts for a window from this long before it opens until this long after it closes
WINDOW_LEAD_MS = 1500
WINDOW_TAIL_MS = 1500
# cast names, any rank
TANK_BUTTONS = frozenset({"Last Stand", "Shield Wall", "Divine Protection", "Barkskin", "Frenzied Regeneration",
                          "Survival Instincts", "Anti-Magic Shell", "Vampiric Blood", "Icebound Fortitude"})
NO_PICK = {"none", "idle", "covered", "channel", "free", ""}
BERSERK_MS = 300000
RACE_MARKS_MS = (60000, 120000, 180000, 240000)
RACE_ROLES = ("melee", "ranged", "tank")
DEALT = 11
RACE_NAMED_HITS = 4
WALK_FROM_MS = 30000
BOSS_SPOT = (4267.92, 3137.26)
DRAG_SETTLED_YD = 2.5
DRAG_CHAIN_MS = 1000
VILE_GAS = "Vile Gas"
VILE_GAS_CASTS = (69240, 71218, 73019, 73020)
VILE_GAS_PAST_YD = 5.0
VILE_GAS_HIT_MS = 9000
GUIDE_LUST_MS = 10000
LUST = frozenset({"Heroism", "Bloodlust"})
INOCULATED = (69291, 72101, 72102, 72103)
INOCULATED_FULL = 3
INOCULATED_PASS = 0.9
INOCULATED_LAG_MS = 6000
GASTRIC_EXPLOSION = (72227, 72228, 72229, 72230)
STACK_POINTS_25 = ((4, SPORESPOT), (5, SPORESPOT2))
STACK_POINTS_10 = ((1, SPORESPOT),)
PLANTED_OFF_MS = 1000
PLANTED_YD = radius("FG_SPORE_RING") - radius("FG_STAND_PARK")
FG_COMMON = raid_source_or_missing("ICC", "FestergutCommon.h")
SLOT_TABLE = re.compile(r"\bICC_FG_SLOTS\[\]\s*=\s*\{(.*?)\};", re.S)
SLOT_ROW = re.compile(r"\{\s*" + NUMBER + r"\s*,\s*" + NUMBER + r"\s*,\s*" + NUMBER + r"\s*\}")
EXTERNAL_CASTS = {33206: "Pain Suppression", 47788: "Guardian Spirit", 6940: "Hand of Sacrifice"}
EXTERNALS = frozenset(EXTERNAL_CASTS.values())
EXTERNAL = "fg.external"
BUTTON_COVER_PASS = 0.75
COVER_LATE_MS = 5000
RAID_HEAL_MS = 8000
RAID_HEALS = frozenset({"Divine Hymn", "Tranquility"})
RESIST = "icc.aura"
BOSS_REACH = 8.0
REACH_PER_STACK = 0.2
PLAYER_REACH = 1.5
HP = 5
TARGET_COL = 7
MOVING = 8
HEAL_GAP_MS = 1500
WALK_BACK_MS = 8000
BURST_TAIL_MS = 8000
AGGRO_YD = 23.0
OPENING_YD = AGGRO_YD + radius("FG_OPENING_MARGIN")
PARKED_YD = radius("FG_STAND_UNPARK")
SACRIFICE = 6940
SACRIFICE_MS = 12000
HANDWHY = "fg.handwhy"
PETSFREE = "fg.petsfree"
SACRIFICE_HOTS = frozenset({"Renew", "Rejuvenation", "Riptide"})
NITRO = 54861
NITRO_FROM = radius("FG_NITRO_FROM")
NITRO_WALK_MS = 5000
LEEWAY_YD = 2.66
HOLD_YD = BOSS_REACH + PLAYER_REACH + 4 / 3 + LEEWAY_YD + radius("FG_OPENING_MARGIN")
PIN_MS = 1500
GASHOLD = "fg.gashold"
GOO_CLEARANCE_YD = 7.5
GOO_HAZARD_MS = 8500
OPENWAIT = "fg.openwait"
OPENWAIT_NAMES = {"0": "ready", "1": "a dead member", "2": "a fresh login", "3": "a blessing", "4": "a ritual",
                  "5": "never checked"}
OPENLEAD = "fg.openlead"
OPENHELD = "fg.openheld"
STAND_MOVE = "icc festergut stand"
UNWALKED = frozenset({"none", "tank", "drag", "victim"})
FLIP_KEYS = frozenset({LEG, SPORESPOT, SPORESPOT2, CLOSESHIFT, FARSHIFT, FARSHIFT2})
GOO_SOURCE = anchor("ICC_FG_GOO_SOURCE")
GOO_SPEED = radius("FG_GOO_SPEED")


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


def paladin_tank(trace: Trace) -> bool:
    """fg.bloatclear is noted on paladin tanks only. The roster carries the class id."""
    return any(row.get("r") == "tank" and row.get("c") == CLASS_PALADIN for row in trace.header.get("roster") or [])


def missing_probes(trace: Trace) -> list[str]:
    gone = [key for key, _, _ in silent_keys(emitted_keys(trace), ENCOUNTER)]
    twenty_five = trace.header.get("diff") in TWENTY_FIVE
    return [key for key in gone
            if (heroic(trace) or key not in HEROIC_ONLY) and (twenty_five or key not in TWENTY_FIVE_ONLY)
            and (paladin_tank(trace) or key != BLOATCLEAR)]


def show_banner(trace: Trace) -> None:
    icc.show_banner(trace)
    if not icc.is_icc(trace):
        return
    if not mine(trace):
        print(f"  not a {TITLE} pull, every section below reads empty")
        return
    gone = missing_probes(trace)
    print(f"probes absent from this trace: {', '.join(gone)}" if gone else "all fg.* probes present")


def show_phases(trace: Trace) -> None:
    if refuse(trace, "PHASES"):
        return
    steps = icc.phase_steps(trace)
    if not steps:
        print("  fg.phase never written")
        return
    print("  fg.phase, each step from the first bot to note it\n")
    print(f"    {'from':>9}  {'held':>9}  phase")
    for value, start, stop in steps:
        print(f"    {clock(start):>9}  {clock(stop - start):>9}  {value}")


def stand_name(stand: int) -> str:
    if stand >= FIRST_TANK_SPOT:
        return f"tank {stand - FIRST_TANK_SPOT + 1}"
    return "leg" if stand == FIRST_LEG else f"slot {stand}"


def stand_rows(trace: Trace) -> dict[int, dict]:
    """Per bot: `roster`, every fg.slot it held in order, and `held`, ms per fg.stand kind."""
    end = icc.pull_end(trace)
    rows: dict[int, dict] = collections.defaultdict(lambda: {"roster": [], "held": collections.Counter()})
    for guid, spans in holder_spans(trace, SLOT, end).items():
        rows[guid]["roster"] = [int(value) for value, _, _ in spans if value.isdigit() and value != "0"]
    for guid, spans in holder_spans(trace, STAND, end).items():
        for value, start, stop in spans:
            rows[guid]["held"][value] += stop - start
    return dict(rows)


def show_stands(trace: Trace) -> None:
    if refuse(trace, "STANDS"):
        return
    rows = stand_rows(trace)
    if not rows:
        print(f"  {SLOT} and {STAND} never written")
        return
    for guid, row in sorted(rows.items(), key=lambda item: (item[1]["roster"][:1], icc.who(trace, item[0]))):
        roster = ", then ".join(stand_name(stand) for stand in row["roster"]) or "no roster stand"
        held = ", ".join(f"{kind} {clock(ms)}" for kind, ms in row["held"].most_common() if ms)
        print(f"  {trace.name(guid):<14} {roster:<16} {held}")


def spore_windows(trace: Trace) -> list[tuple[int, int]]:
    return [(start, stop) for value, start, stop in icc.phase_steps(trace) if value == "spore"]


def window_rows(trace: Trace) -> list[dict]:
    """Per spore window: `start`, `stop`, the `carriers` that gained a spore inside it with the group each
    was sent to, the `spots` and `spots2` of groups 2 and 3 in use, first written first, how many bots
    `stood` in each stack, and the groups goo `shifts` onto one spot."""
    end = icc.pull_end(trace)
    applied = [(rec["t"], rec["d"]) for rec in trace.of("aura")
               if rec.get("sp") == SPELL_GAS_SPORE and not rec.get("r")]
    sent = holder_spans(trace, CARRIER, end)
    stands = holder_spans(trace, STAND, end)
    spots = latch_spans(trace, SPORESPOT, end)
    spots2 = latch_spans(trace, SPORESPOT2, end)
    shift_spans = [(group, latch_spans(trace, key, end)) for key, group in SHIFTS]
    rows = []
    for start, stop in spore_windows(trace):
        carriers = []
        for guid in sorted({guid for when, guid in applied if start - 1000 <= when < stop},
                           key=lambda guid: trace.name(guid)):
            groups = [GROUPS.get(value, value) for value, low, _ in sent.get(guid, [])
                      if start - 1000 <= low < stop and value != "0"]
            carriers.append((guid, groups[-1] if groups else "-"))
        stood = collections.Counter(value for spans in stands.values() for value, low, high in spans
                                    if value in STACKS and low < stop and high > start)
        shifts = [group if value == "1" else f"{group} (fixed out)" for group, spans in shift_spans
                  for value, low, high in spans if value != "0" and low < stop and high > start]
        rows.append({"start": start, "stop": stop, "carriers": carriers,
                     "spots": [value for value, low, high in spots if low < stop and high > start],
                     "spots2": [value for value, low, high in spots2 if low < stop and high > start],
                     "stood": dict(stood), "shifts": list(dict.fromkeys(shifts))})
    return rows


def show_spores(trace: Trace) -> None:
    if refuse(trace, "SPORES"):
        return
    rows = window_rows(trace)
    if not rows:
        print("  no spore window: fg.phase never read spore")
        return
    print(f"  {len(rows)} window(s); carriers gained Gas Spore from 1 s before the window opened\n")
    print(f"    {'from':>9}  {'held':>9}  {'spot':<5}  {'spot2':<5}  {'close':>5}  {'far':>4}  {'far2':>4}  carriers")
    for row in rows:
        spot = "->".join(row["spots"]) or "-"
        spot2 = "->".join(row["spots2"]) or "-"
        stood = "  ".join(f"{row['stood'].get(stack, 0):>{max(len(stack), 4)}}" for stack in STACKS)
        carriers = ", ".join(f"{trace.name(guid)} ({group})" for guid, group in row["carriers"]) or "-"
        shifted = f"; shifted {', '.join(row['shifts'])}" if row["shifts"] else ""
        print(f"    {clock(row['start']):>9}  {clock(row['stop'] - row['start']):>9}  {spot:<5}  {spot2:<5}  "
              f"{stood}  {carriers}{shifted}")


def flip_rows(trace: Trace) -> list[dict]:
    end = icc.pull_end(trace)
    stands = holder_spans(trace, STAND, end)
    hits: dict[int, list[int]] = collections.defaultdict(list)
    for rec in trace.of("aura"):
        if trace.spells.get(rec.get("sp")) == BLIGHTED_SPORES and not rec.get("r"):
            hits[rec["d"]].append(rec["t"])
    changes = []
    for key, group in FLIPS:
        spans = latch_spans(trace, key, end)
        changes += [(low, f"{group} flip {before}->{value}", group)
                    for (before, _, _), (value, low, _) in zip(spans, spans[1:])]
    for key, group in SHIFTS:
        changes += [(low, f"{group} shift" + (" (fixed out)" if value == "2" else ""), group)
                    for value, low, _ in latch_spans(trace, key, end) if value != "0"]
    out = []
    for start, stop in spore_windows(trace):
        if stop >= end:
            continue
        living = snap_at(trace, stop)
        for when, kind, group in sorted(changes):
            if not start < when < stop:
                continue
            stood = sorted((guid for guid, spans in stands.items()
                            if any(value == group and low <= stop < high for value, low, high in spans)
                            and (guid not in living or living[guid][HP] > 0)), key=trace.name)
            missed = [guid for guid in stood if not any(abs(at - stop) <= BURST_HIT_MS for at in hits[guid])]
            out.append({"t": when, "burst": stop, "kind": kind, "stood": stood, "missed": missed})
    return out


def show_flips(trace: Trace) -> None:
    if refuse(trace, "FLIPS"):
        return
    rows = flip_rows(trace)
    if not rows:
        print("  no far anchor flip or stack shift inside a spore window")
        return
    missing = sum(1 for row in rows if row["missed"])
    print(f"  {len(rows)} change(s) inside a spore window, {missing} with a stack member missing its "
          f"{BLIGHTED_SPORES};")
    print("  each against its burst: how long before it, of the living bots on that stack then those it missed\n")
    print(f"    {'burst':>9}  {'change':<24}  {'lead':>5}  missed")
    for row in rows:
        names = "".join(f" {trace.name(guid)}" for guid in row["missed"])
        print(f"    {clock(row['burst']):>9}  {row['kind']:<24}  {(row['burst'] - row['t']) / 1000:>4.1f}s  "
              f"{len(row['missed'])}/{len(row['stood'])}{names}")


def bot_healers(trace: Trace) -> list[int]:
    return sorted((guid for guid in roster_guids(trace) if trace.role(guid) == "heal" and guid not in trace.humans),
                  key=lambda guid: trace.name(guid))


def healer_frames(trace: Trace, healers: list[int], end: int):
    bosses = sorted(guids_of_entry(trace, NPC_FESTERGUT))
    casts = {guid: sorted(rec["t"] for rec in trace.of("cast") if rec.get("s") == guid and rec.get("tgt"))
             for guid in healers}
    snaps = [snap for snap in frames(trace) if 0 <= snap["t"] < end]
    for snap, after in zip(snaps, snaps[1:] + [{"t": end}]):
        when = snap["t"]
        rows = {row[0]: row for row in snap.get("u", [])}
        held, living = [], 0
        for guid in healers:
            row = rows.get(guid)
            if not row or row[HP] <= 0:
                continue
            living += 1
            index = bisect.bisect_right(casts[guid], when) - 1
            if len(row) > MOVING and row[MOVING] and (index < 0 or when - casts[guid][index] > HEAL_GAP_MS):
                held.append(guid)
        boss = rows.get(bosses[0]) if bosses else None
        victim = rows.get(boss[TARGET_COL]) if boss and len(boss) > TARGET_COL else None
        tank_hp = victim[HP] if victim and trace.role(victim[0]) == "tank" and victim[HP] > 0 else None
        yield when, after["t"] - when, held, bool(held) and len(held) == living, tank_hp


def healer_rows(trace: Trace) -> dict:
    """Bot healers walking with no targeted cast for HEAL_GAP_MS, off the snapshots' moving flag: `healers`,
    `pull` ms per healer over the pull and `all` ms every living one walked so at once, `windows` per spore
    window `start`, `stop`, `spots` group 2's anchors, `held` ms per healer and `all` from its start to
    WALK_BACK_MS past its end, `low` the lowest health of a tank he was on then (None unsampled)."""
    healers = bot_healers(trace)
    end = icc.pull_end(trace)
    windows = [{"start": row["start"], "stop": row["stop"], "spots": row["spots"],
                "held": dict.fromkeys(healers, 0), "all": 0, "low": None} for row in window_rows(trace)]
    out = {"healers": healers, "pull": dict.fromkeys(healers, 0), "all": 0, "windows": windows}
    for when, span, held, every, tank_hp in healer_frames(trace, healers, end):
        for guid in held:
            out["pull"][guid] += span
        out["all"] += span if every else 0
        for window in windows:
            if not window["start"] <= when < min(window["stop"] + WALK_BACK_MS, end):
                continue
            for guid in held:
                window["held"][guid] += span
            window["all"] += span if every else 0
            if tank_hp is not None:
                window["low"] = tank_hp if window["low"] is None else min(window["low"], tank_hp)
    return out


def show_healers(trace: Trace) -> None:
    if refuse(trace, "HEALERS"):
        return
    rows = healer_rows(trace)
    if not rows["healers"]:
        print("  no bot healer")
        return

    def held(spent: dict) -> str:
        return ", ".join(f"{trace.name(guid)} {spent[guid] / 1000:.1f}" for guid in rows["healers"])

    print(f"  seconds each bot healer walked with no heal cast for {HEAL_GAP_MS / 1000:.1f} s, and every one "
          f"at once;\n  each spore window to {WALK_BACK_MS // 1000} s past its end, with the lowest health of the "
          f"tank he was on\n")
    print(f"  pull: {held(rows['pull'])}; all at once {rows['all'] / 1000:.1f}")
    for window in rows["windows"]:
        spot = "->".join(window["spots"]) or "-"
        low = f"{window['low']:.0f}%" if window["low"] is not None else "-"
        print(f"    {clock(window['start']):>9}  spot {spot:<5}  {held(window['held'])}; all at once "
              f"{window['all'] / 1000:.1f}; tank low {low}")


def burst_rows(trace: Trace) -> dict:
    end = min(icc.pull_end(trace), BERSERK_MS)
    starts = [stop for _, stop in spore_windows(trace) if stop < end]
    tails = [(start, min(start + BURST_TAIL_MS, end)) for start in starts]
    steps = blight_steps(trace)
    bosses = sorted(guids_of_entry(trace, NPC_FESTERGUT))
    runs = victim_runs(trace, bosses[0]) if bosses else []
    run_starts = [start for _, start, _ in runs]

    def holder_at(when: int) -> int | None:
        index = bisect.bisect_right(run_starts, when) - 1
        return runs[index][0] if index >= 0 else None

    def tail_of(when: int) -> dict | None:
        return next((row for row in rows if row["t"] <= when < row["stop"]), None)

    rows = [{"t": start, "stop": stop, "stacks": next((s for at, s in reversed(steps) if at <= start), 0),
             "holder": holder_at(start) or None, "low": None, "holder_heal": 0, "heal": 0, "walked": 0,
             "deaths": []} for start, stop in tails]
    healers = bot_healers(trace)
    for when, span, held, _, tank_hp in healer_frames(trace, healers, end):
        row = tail_of(when)
        if not row:
            continue
        row["walked"] += span * len(held)
        if tank_hp is not None:
            row["low"] = tank_hp if row["low"] is None else min(row["low"], tank_hp)
    for rec in trace.of("heal"):
        row = tail_of(rec["t"]) if rec.get("s") in healers else None
        if not row:
            continue
        landed = max(rec.get("a", 0) - rec.get("oh", 0), 0)
        row["heal"] += landed
        target = rec.get("d")
        if target == holder_at(rec["t"]) and trace.role(target) == "tank":
            row["holder_heal"] += landed
    deaths = [(death["t"], death.get("g")) for death in combat_deaths(trace)
              if trace.role(death.get("g")) == "tank" and 0 <= death["t"] < end]
    for when, guid in deaths:
        row = tail_of(when)
        if row:
            row["deaths"].append((when, guid))
    spanned = sum(stop - start for start, stop in tails)
    return {"bursts": rows, "tank_deaths": len(deaths), "after": sum(len(row["deaths"]) for row in rows),
            "share": spanned / end if end > 0 else 0.0}


def show_bursts(trace: Trace) -> None:
    if refuse(trace, "BURSTS"):
        return
    out = burst_rows(trace)
    if not out["bursts"]:
        print("  no spore burst before the berserk")
        return
    tail = BURST_TAIL_MS // 1000
    print(f"  {out['tank_deaths']} tank death(s) before the berserk, {out['after']} within {tail} s of a spore burst, "
          f"{100 * out['share']:.0f}% of the pull")
    print(f"  each burst's {tail} s: his stacks, the tank he was on at its lowest, the bot healers' healing on it "
          f"of all,\n  their seconds walking with no heal cast, summed\n")
    for row in out["bursts"]:
        low = f"{row['low']:.0f}%" if row["low"] is not None else "-"
        died = ", ".join(f"{trace.name(guid)} {clock(when)}" for when, guid in row["deaths"])
        print(f"    {clock(row['t']):>9}  {row['stacks']} stack(s)  {trace.name(row['holder']):<12} low {low:>4}  "
              f"healed {row['holder_heal'] / 1000:.0f}k of {row['heal'] / 1000:.0f}k  walked "
              f"{row['walked'] / 1000:.1f}" + (f"; tank deaths {died}" if died else ""))


def goo_rows(trace: Trace) -> dict[int, collections.Counter]:
    """Per bot that dodged: how many times it took each branch."""
    out: dict[int, collections.Counter] = {}
    for guid, spans in holder_spans(trace, GOO, icc.pull_end(trace)).items():
        branches = collections.Counter(value for value, _, _ in spans if value != GOO_OUT)
        if branches:
            out[guid] = branches
    return out


def goo_landings(trace: Trace) -> list[tuple[int, int, int | None]]:
    """`(thrown, lands, burst)` per impact: when it lands flying from the balcony at GOO_SPEED, and the burst
    of the spore window it was thrown in, None outside one."""
    windows = spore_windows(trace)
    out = []
    for rec in trace.of("haz"):
        if rec.get("sp") not in GOO_SPELLS:
            continue
        flight = math.dist(GOO_SOURCE, (rec.get("x", 0.0), rec.get("y", 0.0), rec.get("z", 0.0))) / GOO_SPEED
        burst = next((stop for start, stop in windows if start <= rec["t"] <= stop), None)
        out.append((rec["t"], rec["t"] + round(flight * 1000), burst))
    return out


def show_goo(trace: Trace) -> None:
    if refuse(trace, "GOO"):
        return
    if not heroic(trace):
        print("  normal mode: Putricide throws no goo at Festergut")
        return
    impacts = goo_landings(trace)
    print(f"  {len(impacts)} impact(s); the bots dodge 6.5 yd round each, to a spot 7.5 yd out")
    for thrown, lands, burst in impacts:
        lead = f", {(lands - burst) / 1000:+.1f} s on its window's burst" if burst is not None else ""
        print(f"    thrown {clock(thrown)}, lands {clock(lands)}{lead}")
    legs = [value for value, _, _ in latch_spans(trace, LEG, icc.pull_end(trace))]
    if len(legs) > 1:
        print(f"  melee leg {' -> '.join(legs)}")
    rows = goo_rows(trace)
    if not rows:
        print("  nobody dodged")
        return
    print(f"\n    {'bot':<14}  branches")
    for guid, branches in sorted(rows.items(), key=lambda item: (-sum(item[1].values()), trace.name(item[0]))):
        print(f"    {trace.name(guid):<14}  " + ", ".join(f"{value} {n}" for value, n in branches.most_common()))


def pin_rows(trace: Trace) -> list[dict]:
    """Per stand walk that began PIN_MS or more after its reason: the bot (`guid`), its `stand`, the reason's
    time `set` (the stand's note, restarted by a raid-wide flip or shift changing its value, by the bot's own
    `fg.goo` or `fg.gashold`, by its last sample parked on the walk's spot and by the end of a goo throw's
    GOO_HAZARD_MS within GOO_CLEARANCE_YD of that spot), how `late` the walk began, and the `last` spell the
    bot cast before it but Nitro Boosts."""
    end = icc.pull_end(trace)
    pending: dict[int, list] = {}
    last: dict[int, str] = {}
    flips: dict[str, str] = {}
    late = []
    for rec in trace.records:
        when = rec.get("t")
        if when is None or when < 0 or when > end:
            continue
        guid, kind, key = rec.get("g"), rec.get("e"), rec.get("k")
        if kind == "cast" and not rec.get("tr") and rec.get("sp") != NITRO:
            last[rec.get("s")] = trace.spells.get(rec.get("sp"), str(rec.get("sp")))
        elif kind == "note" and key == STAND:
            if rec.get("txt") in UNWALKED:
                pending.pop(guid, None)
            else:
                pending[guid] = [when, rec.get("txt")]
        elif kind == "note" and key in FLIP_KEYS and flips.get(key) != str(rec.get("txt", "")):
            flips[key] = str(rec.get("txt", ""))
            for row in pending.values():
                row[0] = when
        elif kind == "note" and key in (GOO, GASHOLD) and guid in pending:
            pending[guid][0] = when
        elif kind == "move" and rec.get("by") == STAND_MOVE and guid in pending:
            since, stand = pending.pop(guid)
            if when - since >= PIN_MS:
                late.append(({"set": since, "guid": guid, "stand": stand, "late": when - since,
                              "last": last.get(guid)}, (rec.get("x", 0.0), rec.get("y", 0.0))))
    paths = track(trace, {row["guid"] for row, _ in late}, ("t", "x", "y"))
    goo = [(rec["t"], (rec.get("x", 0.0), rec.get("y", 0.0))) for rec in trace.of("haz") if rec.get("sp") in GOO_SPELLS]
    out = []
    for row, spot in late:
        walked = row["set"] + row["late"]
        since = max((t for t, x, y in paths.get(row["guid"], [])
                     if row["set"] <= t <= walked and dist2((x, y), spot) <= PARKED_YD), default=row["set"])
        since = max([since] + [min(thrown + GOO_HAZARD_MS, walked) for thrown, impact in goo
                               if thrown <= walked and dist2(impact, spot) < GOO_CLEARANCE_YD])
        if walked - since >= PIN_MS:
            out.append({**row, "set": since, "late": walked - since})
    return out


def show_pins(trace: Trace) -> None:
    if refuse(trace, "PINS"):
        return
    rows = pin_rows(trace)
    if not rows:
        print(f"  every stand walk began within {PIN_MS / 1000:.1f} s of its stand")
        return
    print(f"  {len(rows)} stand walk(s) began {PIN_MS / 1000:.1f} s or more after the stand was set (a flip, a "
          f"shift, goo on its spot or the bot's own goo dodge or gas hold restarts the clock), with the bot's last "
          f"spell cast before it\n")
    print(f"    {'set':>9}  {'bot':<14}  {'stand':<5}  {'late':>5}  after")
    for row in rows:
        print(f"    {clock(row['set']):>9}  {trace.name(row['guid']):<14}  {row['stand']:<5}  "
              f"{row['late'] / 1000:4.1f}s  {row['last'] or '-'}")


def target_time(trace: Trace) -> dict[str, tuple[int, int]]:
    """Per rule: `(bots, ms held summed over bots)`."""
    bots: dict[str, set[int]] = collections.defaultdict(set)
    held: dict[str, int] = collections.defaultdict(int)
    for guid, spans in holder_spans(trace, TARGET, icc.pull_end(trace)).items():
        for value, start, stop in spans:
            bots[value].add(guid)
            held[value] += stop - start
    return {value: (len(bots[value]), held[value]) for value in held}


def show_targets(trace: Trace) -> None:
    if refuse(trace, "TARGETS"):
        return
    rows = target_time(trace)
    if not rows:
        print(f"  {TARGET} never written")
        return
    for value, (bots, held) in sorted(rows.items(), key=lambda row: -row[1][1]):
        print(f"  {value:<8} {bots:>3} bot(s)  {clock(held):>9} held in all")


def victim_runs(trace: Trace, guid: int) -> list[tuple[int, int, int]]:
    """`(victim, start, stop)` per run of a unit's target column, 0 for no target."""
    runs: list[list[int]] = []
    for when, target in track(trace, {guid}, ("t", "target")).get(guid, []):
        if runs and runs[-1][0] == target:
            runs[-1][2] = when
            continue
        if runs:
            runs[-1][2] = when
        runs.append([target, when, when])
    return [tuple(run) for run in runs]


def peak_stacks(trace: Trace, spells) -> dict[int, int]:
    peaks: dict[int, int] = collections.defaultdict(int)
    for rec in trace.of("aura"):
        if rec.get("sp") in spells and not rec.get("r"):
            peaks[rec["d"]] = max(peaks[rec["d"]], int(rec.get("st") or 1))
    return dict(peaks)


def elections(trace: Trace) -> list[tuple[int, int, int | None]]:
    """`(t, elected tank, t of its swap taunt or None)` per time fg.swap went 1."""
    end = icc.pull_end(trace)
    taunts = sorted((rec["t"], rec.get("g")) for rec in trace.of("act")
                    if rec.get("a") == SWAP_ACTION and rec.get("vd") == "OK")
    out = []
    for guid, spans in holder_spans(trace, SWAP, end).items():
        for value, start, stop in spans:
            if value != "1":
                continue
            taunt = next((when for when, who in taunts if who == guid and start <= when <= stop + 500), None)
            out.append((start, guid, taunt))
    return sorted(out)


def bloat_clears(trace: Trace) -> list[tuple[int, int, int | None]]:
    """`(t, paladin holder, t of its Divine Shield or None)` per time fg.bloatclear went 1."""
    end = icc.pull_end(trace)
    bubbles = sorted((rec["t"], rec.get("s")) for rec in trace.of("cast") if rec.get("sp") == DIVINE_SHIELD)
    out = []
    for guid, spans in holder_spans(trace, BLOATCLEAR, end).items():
        for value, start, stop in spans:
            if value != "1":
                continue
            bubble = next((when for when, who in bubbles if who == guid and start <= when <= stop + 500), None)
            out.append((start, guid, bubble))
    return sorted(out)


def drag_spans(trace: Trace) -> list[tuple[int, int]]:
    return [(start, stop) for value, start, stop in latch_spans(trace, DRAG, icc.pull_end(trace)) if value == "1"]


def drag_rows(trace: Trace) -> list[dict]:
    """Per drag: `start`, `stop`, `holder` he was on as it began (None if nobody), `off` and `left` his
    yards off his spot as it began and ended, `past` how far he ended beyond his spot along the line he
    was dragged on (negative short of it, None without a sample), `walked` the yards he walked in it,
    `gap` ms from its end to the next drag (None for the last). Where it left him is the first sample from
    its end: a drag that runs its course ends once he has stopped, and the sample before can catch him
    still walking."""
    bosses = sorted(guids_of_entry(trace, NPC_FESTERGUT))
    if not bosses:
        return []
    points = track(trace, {bosses[0]}, ("t", "x", "y")).get(bosses[0], [])
    stamps = [point[0] for point in points]
    runs = [run for run in victim_runs(trace, bosses[0]) if run[0]]

    def at(ms: int) -> tuple[float, float] | None:
        index = bisect.bisect_right(stamps, ms) - 1
        return points[index][1:] if index >= 0 else None

    spans = drag_spans(trace)
    out = []
    for index, (start, stop) in enumerate(spans):
        settled = bisect.bisect_left(stamps, stop)
        began = at(start)
        ended = points[settled][1:] if settled < len(points) else at(stop)
        off = math.dist(began, BOSS_SPOT) if began else None
        past = None
        if began and ended and off:
            past = ((ended[0] - BOSS_SPOT[0]) * (BOSS_SPOT[0] - began[0])
                    + (ended[1] - BOSS_SPOT[1]) * (BOSS_SPOT[1] - began[1])) / off
        inside = points[bisect.bisect_left(stamps, start):settled + 1]
        out.append({
            "start": start, "stop": stop,
            "holder": next((victim for victim, since, _ in reversed(runs) if since <= start), None),
            "off": off, "left": math.dist(ended, BOSS_SPOT) if ended else None, "past": past,
            "walked": sum(math.hypot(b[1] - a[1], b[2] - a[2]) for a, b in zip(inside, inside[1:])),
            "gap": spans[index + 1][0] - stop if index + 1 < len(spans) else None,
        })
    return out


def show_drags(trace: Trace) -> None:
    if refuse(trace, "DRAGS"):
        return
    rows = drag_rows(trace)
    if not rows:
        print("  no drag")
        return
    left_off = sum(1 for row in rows if row["left"] is not None and row["left"] > DRAG_SETTLED_YD)
    chained = sum(1 for row in rows if row["gap"] is not None and row["gap"] <= DRAG_CHAIN_MS)
    print(f"  {len(rows)} drag(s); {left_off} ended over {DRAG_SETTLED_YD} yd off his spot, {chained} followed "
          f"by another within {DRAG_CHAIN_MS / 1000:.0f} s\n")
    print(f"    {'from':>9}  {'held':>9}  {'holder':<14}  {'off':>5}  {'left':>5}  {'past':>5}  {'walked':>6}  next")
    for row in rows:
        holder = trace.name(row["holder"]) if row["holder"] else "nobody"
        off, left, past = (f"{row[key]:.1f}" if row[key] is not None else "-" for key in ("off", "left", "past"))
        gap = clock(row["gap"]) if row["gap"] is not None else "-"
        print(f"    {clock(row['start']):>9}  {clock(row['stop'] - row['start']):>9}  {holder:<14}  {off:>5}  "
              f"{left:>5}  {past:>5}  {row['walked']:>6.1f}  {gap}")


def boss_walk(trace: Trace) -> tuple[float, int]:
    """`(yards he walked, drags begun)` from WALK_FROM_MS to the pull's end."""
    bosses = sorted(guids_of_entry(trace, NPC_FESTERGUT))
    if not bosses:
        return 0.0, 0
    end = icc.pull_end(trace)
    points = [point for point in track(trace, {bosses[0]}, ("t", "x", "y")).get(bosses[0], [])
              if WALK_FROM_MS <= point[0] <= end]
    yards = sum(math.hypot(b[1] - a[1], b[2] - a[2]) for a, b in zip(points, points[1:]))
    return yards, sum(1 for start, _ in drag_spans(trace) if start >= WALK_FROM_MS)


def brake_time(trace: Trace) -> dict[int, tuple[int, int]]:
    """Per bot: `(times braked, ms held)`."""
    out: dict[int, tuple[int, int]] = {}
    for guid, spans in holder_spans(trace, BRAKE, icc.pull_end(trace)).items():
        held = [(start, stop) for value, start, stop in spans if value == "1"]
        if held:
            out[guid] = (len(held), sum(stop - start for start, stop in held))
    return out


def show_tanks(trace: Trace) -> None:
    if refuse(trace, "TANKS"):
        return
    bosses = sorted(guids_of_entry(trace, NPC_FESTERGUT))
    if not bosses:
        print("  Festergut never sampled")
        return
    runs = [run for run in victim_runs(trace, bosses[0]) if run[0]]
    tanks = [victim for victim, _, _ in runs if trace.role(victim) == "tank"]
    swaps = sum(1 for before, after in zip(tanks, tanks[1:]) if before != after)
    print(f"  who he hit, each run; {swaps} swap(s) between tanks, at {BLOAT_SWAP} Gastric Bloat by design\n")
    for victim, start, stop in runs:
        print(f"    {clock(start):>9}  {clock(stop - start):>9}  {trace.name(victim)} ({trace.role(victim)})")
    for when, guid, taunt in elections(trace):
        landed = f"taunted {(taunt - when) / 1000:.1f} s after" if taunt is not None else "no taunt"
        print(f"  {clock(when)}  {trace.name(guid)} elected, {landed}")
    for when, guid, bubble in bloat_clears(trace):
        landed = f"bubbled {(bubble - when) / 1000:.1f} s after" if bubble is not None else "no bubble"
        print(f"  {clock(when)}  {trace.name(guid)} at 9 with nobody to take him, {landed}")
    for guid, (times, held) in sorted(brake_time(trace).items(), key=lambda item: trace.name(item[0])):
        print(f"  {trace.name(guid)} braked {times} time(s), {clock(held)} in all")
    drags = drag_spans(trace)
    if drags:
        print(f"  dragged back to his spot {len(drags)} time(s), {clock(sum(b - a for a, b in drags))} in all")
    peaks = peak_stacks(trace, GASTRIC_BLOAT)
    if peaks:
        print("\n  Gastric Bloat peak: " + ", ".join(
            f"{trace.name(guid)} {stacks}" for guid, stacks in sorted(peaks.items(), key=lambda item: -item[1])))


def race_rows(trace: Trace) -> dict:
    """The race against his berserk: `hp` his health (0 unknown), `end` the pull's last ms, `marks`
    `(ms, raid damage by then)` per minute before both the end and the berserk, `last` the raid's
    damage by the berserk or the end, `roles` damage per second by roster role, `spore` and `normal`
    the raid's damage per second inside and outside spore windows, `hits` `(t, unit)` per run of him
    on a non-tank player before any tank died, `pets` the runs on a pet or guardian before then,
    `braked` `(damage dealers, ms)` held by the brake, `walk` boss_walk's `(yards, drags)`."""
    end = icc.pull_end(trace)
    roster = roster_guids(trace)
    windows = spore_windows(trace)
    base: dict[int, int] = {}
    dealt: dict[int, int] = {}
    totals: list[tuple[int, int]] = []
    rate = {"spore": [0, 0], "normal": [0, 0]}
    last_t = None
    for snap in frames(trace):
        when = snap["t"]
        gained = 0
        for row in snap.get("u", []):
            if row[0] not in roster or len(row) <= DEALT or not row[DEALT]:
                continue
            if when < 0:
                base[row[0]] = row[DEALT]
                continue
            previous = dealt.get(row[0], base.get(row[0], 0))
            if row[DEALT] > previous:
                gained += row[DEALT] - previous
                dealt[row[0]] = row[DEALT]
        if when < 0:
            continue
        if last_t is not None:
            middle = (when + last_t) / 2
            kind = "spore" if any(start <= middle < stop for start, stop in windows) else "normal"
            rate[kind][0] += gained
            rate[kind][1] += when - last_t
        last_t = when
        totals.append((when, sum(value - base.get(guid, 0) for guid, value in dealt.items())))

    def by(ms: int) -> int:
        return max((total for when, total in totals if when <= ms), default=0)

    roles: dict[str, float] = collections.defaultdict(float)
    seconds = max(end, 1) / 1000
    for guid, value in dealt.items():
        roles[trace.role(guid)] += (value - base.get(guid, 0)) / seconds

    bosses = sorted(guids_of_entry(trace, NPC_FESTERGUT))
    tank_deaths = [death["t"] for death in combat_deaths(trace) if trace.role(death.get("g")) == "tank"]
    first_tank_death = min(tank_deaths, default=end)
    runs = victim_runs(trace, bosses[0]) if bosses else []
    early = [(start, victim) for victim, start, _ in runs
             if victim and start < first_tank_death and trace.role(victim) != "tank"]
    hits = [(start, victim) for start, victim in early if victim not in trace.owners]
    braked = [held for guid, (_, held) in brake_time(trace).items() if trace.role(guid) != "tank"]
    return {
        "hp": max((trace.maxhp.get(guid, 0) for guid in bosses), default=0),
        "end": end,
        "marks": [(mark, by(mark)) for mark in RACE_MARKS_MS if mark <= min(end, BERSERK_MS)],
        "last": by(min(end, BERSERK_MS)),
        "roles": dict(roles),
        "spore": 1000 * rate["spore"][0] / rate["spore"][1] if rate["spore"][1] else 0.0,
        "normal": 1000 * rate["normal"][0] / rate["normal"][1] if rate["normal"][1] else 0.0,
        "hits": hits,
        "pets": len(early) - len(hits),
        "braked": (len(braked), sum(braked)),
        "walk": boss_walk(trace),
    }


def show_race(trace: Trace) -> None:
    if refuse(trace, "RACE"):
        return
    row = race_rows(trace)
    hp = row["hp"]
    print(f"  his health {hp / 1e6:.2f}M, berserk at {clock(BERSERK_MS)[:4]}" if hp else "  his health unknown")
    upto = "the berserk" if row["end"] >= BERSERK_MS else f"the end at {clock(row['end'])}"
    share = f" ({100 * row['last'] / hp:.1f}% of his health)" if hp else ""
    marks = "".join(f"{clock(mark)[:4]} {total / 1e6:.1f}M, " for mark, total in row["marks"])
    print(f"  raid damage by {marks}{row['last'] / 1e6:.1f}M{share} by {upto}")
    roles = ", ".join(f"{role} {row['roles'].get(role, 0) / 1000:.1f}k" for role in RACE_ROLES)
    raid = sum(row["roles"].values())
    print(f"  per second: raid {raid / 1000:.1f}k, {roles}; in spore windows {row['spore'] / 1000:.1f}k, "
          f"outside {row['normal'] / 1000:.1f}k")
    hits = row["hits"]
    named = ", ".join(f"{clock(when)} {trace.name(guid)} ({trace.role(guid)})"
                      for when, guid in hits[:RACE_NAMED_HITS])
    more = f" and {len(hits) - RACE_NAMED_HITS} more" if len(hits) > RACE_NAMED_HITS else ""
    pets = f"; a pet {row['pets']} time(s)" if row["pets"] else ""
    print(f"  he hit a non-tank {len(hits)} time(s) before a tank died" + (f": {named}{more}" if hits else "")
          + pets)
    bots, held = row["braked"]
    print(f"  damage dealers braked: {bots} bot(s), {clock(held)} in all")
    yards, drags = row["walk"]
    print(f"  he walked {yards:.0f} yd from {clock(WALK_FROM_MS)[:4]}, dragged back {drags} time(s)")


def casts_named(trace: Trace, names: frozenset) -> list[tuple[int, int, str]]:
    """`(t, guid, spell name)` for every roster cast of one of `names`, once per ms."""
    roster = roster_guids(trace)
    named = ((rec["t"], rec.get("s"), trace.spells.get(rec.get("sp"), "")) for rec in trace.of("cast")
             if rec.get("s") in roster)
    return sorted({cast for cast in named if cast[2] in names})


def tank_windows(trace: Trace) -> list[tuple[int, int, int, list[str]]]:
    """`(start, stop, tank, values)` per run of non-idle `fg.defensive` values of one tank."""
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


def pungent_casts(trace: Trace) -> list[int]:
    return sorted({rec["t"] for rec in trace.of("cast") if rec.get("sp") in PUNGENT_BLIGHT})


def pungent_lands(trace: Trace) -> list[int]:
    return sorted({rec["t"] + int(rec.get("ct") or PUNGENT_CAST_MS) for rec in trace.of("cast")
                   if rec.get("sp") in PUNGENT_BLIGHT})


def landed_pungent_casts(trace: Trace) -> list[int]:
    end = icc.pull_end(trace)
    return sorted({rec["t"] for rec in trace.of("cast")
                   if rec.get("sp") in PUNGENT_BLIGHT and rec["t"] + int(rec.get("ct") or PUNGENT_CAST_MS) <= end})


def blight_steps(trace: Trace) -> list[tuple[int, int]]:
    """`(t, stacks)` each time his Inhaled Blight count changes: an Inhale Blight lands INHALE_CAST_MS
    after its cast record, a Pungent Blight cast takes them all."""
    bosses = guids_of_entry(trace, NPC_FESTERGUT)
    events = []
    for when, spell in {(rec["t"], rec.get("sp")) for rec in trace.of("cast") if rec.get("s") in bosses}:
        if spell in PUNGENT_BLIGHT:
            events.append((when, 0))
        elif spell == INHALE_BLIGHT:
            events.append((when + INHALE_CAST_MS, 1))
    steps, stacks = [], 0
    for when, added in sorted(events):
        stacks = min(stacks + 1, MAJOR_INHALES) if added else 0
        steps.append((when, stacks))
    return steps


def vile_gas_quota(trace: Trace) -> int:
    return 8 if trace.header.get("diff") in TWENTY_FIVE else 3


def vile_gas_rows(trace: Trace) -> list[dict]:
    """Per Vile Gas cast: `t`, `stacks` his Inhaled Blight, `radius` the yards from his centre a player
    stands past his melee by 5 yd at, `past` the roster players alive past it, `target`, `gap` the
    target's yards from him (None unsampled), `hit` the players its gas hit within VILE_GAS_HIT_MS."""
    bosses = sorted(guids_of_entry(trace, NPC_FESTERGUT))
    if not bosses:
        return []
    boss = bosses[0]
    roster = roster_guids(trace)
    snaps = frames(trace)
    stamps = [snap["t"] for snap in snaps]
    steps = blight_steps(trace)
    hits = [(rec["t"], rec.get("d")) for rec in trace.of("dmg")
            if rec.get("s") == boss and trace.spells.get(rec.get("sp")) == VILE_GAS]
    out = []
    for rec in sorted(trace.of("cast"), key=lambda rec: rec["t"]):
        if rec.get("s") != boss or rec.get("sp") not in VILE_GAS_CASTS:
            continue
        when = rec["t"]
        stacks = next((count for at, count in reversed(steps) if at <= when), 0)
        radius = VILE_GAS_PAST_YD + BOSS_REACH * (1 + REACH_PER_STACK * stacks) + PLAYER_REACH
        index = bisect.bisect_right(stamps, when) - 1
        rows = {row[0]: row for row in snaps[index].get("u", [])} if index >= 0 else {}
        centre = rows.get(boss)

        def gap(guid: int) -> float | None:
            row = rows.get(guid)
            return math.hypot(row[1] - centre[1], row[2] - centre[2]) if row and centre else None

        out.append({
            "t": when, "stacks": stacks, "radius": radius, "target": rec.get("tgt"), "gap": gap(rec.get("tgt")),
            "past": sum(1 for guid in roster if guid in rows and rows[guid][HP] > 0 and (gap(guid) or 0) > radius),
            "hit": len({guid for at, guid in hits if when <= at <= when + VILE_GAS_HIT_MS}),
        })
    return out


def show_vile_gas(trace: Trace) -> None:
    if refuse(trace, "VILE GAS"):
        return
    rows = vile_gas_rows(trace)
    if not rows:
        print("  no Vile Gas cast")
        return
    quota = vile_gas_quota(trace)
    short = sum(1 for row in rows if row["past"] < quota)
    inside = sum(1 for row in rows if row["gap"] is not None and row["gap"] <= row["radius"])
    print(f"  {len(rows)} cast(s); {short} with fewer than {quota} past his melee by 5 yd, where he takes "
          f"anyone; {inside} on a player inside it")
    for row in rows:
        where = "out" if row["gap"] is None or row["gap"] > row["radius"] else "IN"
        target = f"{trace.name(row['target'])} ({trace.role(row['target'])})" if row["target"] else "?"
        print(f"    {clock(row['t'])}  {row['stacks']} stack(s), {row['radius']:.1f} yd: {row['past']:>2} past; "
              f"on {target} {where}, {row['hit']} hit")


def major_rows(trace: Trace) -> list[dict]:
    """Per stretch at 3 Inhaled Blight: `start`, `stop`, `holder` who he was on as it opened (None if
    nobody), `cast` `(t, name)` of the holder's tank buttons from WINDOW_LEAD_MS before it to its end,
    `deaths` `(t, tank)` of the tanks who died in it or WINDOW_TAIL_MS after."""
    bosses = set(guids_of_entry(trace, NPC_FESTERGUT))
    if not bosses:
        return []
    end = icc.pull_end(trace)
    pungent = pungent_casts(trace)
    starts, inhales = [], 0
    for when, spell in sorted({(rec["t"], rec.get("sp")) for rec in trace.of("cast") if rec.get("s") in bosses}):
        if spell in PUNGENT_BLIGHT:
            inhales = 0
        elif spell == INHALE_BLIGHT:
            inhales += 1
            if inhales == MAJOR_INHALES and when + INHALE_CAST_MS < end:
                starts.append(when + INHALE_CAST_MS)
    runs = victim_runs(trace, min(bosses))
    casts = casts_named(trace, TANK_BUTTONS)
    deaths = [(death["t"], death.get("g")) for death in combat_deaths(trace) if trace.role(death.get("g")) == "tank"]
    out = []
    for start in starts:
        stop = next((when for when in pungent if when > start), end)
        holder = next((victim for victim, began, _ in reversed(runs) if began <= start), 0) or None
        out.append({
            "start": start, "stop": stop, "holder": holder,
            "cast": [(when, name) for when, guid, name in casts
                     if guid == holder and start - WINDOW_LEAD_MS <= when <= stop],
            "deaths": [(when, guid) for when, guid in deaths if start <= when <= stop + WINDOW_TAIL_MS],
        })
    return out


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
    for row in major_rows(trace):
        cast = ", ".join(f"{name} {(when - row['start']) / 1000:+.1f}s" for when, name in row["cast"]) or "nothing"
        died = ", ".join(f"{trace.name(guid)} {clock(when)}" for when, guid in row["deaths"]) or "none"
        holder = trace.name(row["holder"]) if row["holder"] else "nobody"
        print(f"  3 Inhaled Blight {clock(row['start'])} for {clock(row['stop'] - row['start'])}: {holder} cast "
              f"{cast}; tank deaths {died}")
    calls = notes(trace, HUMAN_CALL)
    if calls:
        print("  calls to a human tank  " + ", ".join(f"{rec['txt']} {clock(rec['t'])}" for rec in calls))
    for when in pungent_casts(trace):
        near = [rec for key in (COVER, PERSONAL) for rec in notes(trace, key)
                if when - 4000 <= rec["t"] <= when + 1000 and str(rec.get("txt", "")).lower() not in NO_PICK]
        picks = ", ".join(f"{rec['txt']} {trace.name(rec.get('g'))}" for rec in near) or "nothing spent"
        print(f"  Pungent Blight {clock(when)}: {picks}")


def redirect_rows(trace: Trace) -> list[dict]:
    """Per roster bot that cast Misdirection or Tricks of the Trade: `guid`, `spell`, `casts`, `cap` how
    many its 30 s cooldown allows over the pull, and its casts by target: `holder` the tank he was on,
    `taker` the tank he turned to within TAKE_OVER_MS, `tank` another tank, `other` anyone else."""
    bosses = sorted(guids_of_entry(trace, NPC_FESTERGUT))
    runs = [run for run in victim_runs(trace, bosses[0]) if run[0]] if bosses else []
    roster = roster_guids(trace)
    cap = icc.pull_end(trace) // REDIRECT_COOLDOWN_MS + 1
    rows: dict[int, dict] = {}
    for rec in sorted(trace.of("cast"), key=lambda rec: rec["t"]):
        spell, guid, target, when = rec.get("sp"), rec.get("s"), rec.get("tgt"), rec["t"]
        if spell not in REDIRECTS or guid not in roster:
            continue
        row = rows.setdefault(guid, {"guid": guid, "spell": REDIRECTS[spell], "casts": 0, "cap": cap,
                                     "holder": 0, "taker": 0, "tank": 0, "other": 0})
        row["casts"] += 1
        holder = next((victim for victim, start, _ in reversed(runs) if start <= when), None)
        takers = {victim for victim, start, _ in runs if when < start <= when + TAKE_OVER_MS and victim != holder}
        if target == holder:
            row["holder"] += 1
        elif target in takers and trace.role(target) == "tank":
            row["taker"] += 1
        elif trace.role(target) == "tank":
            row["tank"] += 1
        else:
            row["other"] += 1
    return sorted(rows.values(), key=lambda row: (row["spell"], trace.name(row["guid"])))


def show_redirects(trace: Trace) -> None:
    if refuse(trace, "REDIRECTS"):
        return
    rows = redirect_rows(trace)
    if not rows:
        print("  no Misdirection or Tricks of the Trade cast")
        return
    print(f"  casts against the {REDIRECT_COOLDOWN_MS // 1000} s cooldown, by target: the tank he was on, the "
          f"tank he turned to within {TAKE_OVER_MS // 1000} s, another tank, anyone else\n")
    print(f"    {'bot':<14}  {'spell':<12}  {'casts':>5}  {'cap':>3}  {'holder':>6}  {'taker':>5}  {'tank':>4}  other")
    for row in rows:
        print(f"    {trace.name(row['guid']):<14}  {row['spell']:<12}  {row['casts']:>5}  {row['cap']:>3}  "
              f"{row['holder']:>6}  {row['taker']:>5}  {row['tank']:>4}  {row['other']:>5}")


def snap_at(trace: Trace, when: int) -> dict[int, list]:
    snaps = frames(trace)
    index = bisect.bisect_right([snap["t"] for snap in snaps], when) - 1
    return {row[0]: row for row in snaps[index].get("u", [])} if index >= 0 else {}


def clipped(spans: list[tuple[int, int]], low: int, high: int) -> int:
    total, reach = 0, low
    for start, stop in sorted(spans):
        start, stop = max(start, reach), min(stop, high)
        if stop > start:
            total += stop - start
            reach = stop
    return total


def aura_spans(trace: Trace, names: frozenset) -> dict[int, list[tuple[int, int]]]:
    end = icc.pull_end(trace)
    held: dict[tuple, int] = {}
    out: dict[int, list[tuple[int, int]]] = collections.defaultdict(list)
    for rec in sorted(trace.of("aura"), key=lambda rec: rec["t"]):
        if trace.spells.get(rec.get("sp"), "") not in names:
            continue
        key = (rec["d"], rec.get("sp"), rec.get("s"))
        if rec.get("r"):
            if key in held:
                out[rec["d"]].append((held.pop(key), rec["t"]))
        else:
            held.setdefault(key, rec["t"])
    for (guid, _, _), start in held.items():
        out[guid].append((start, end))
    return dict(out)


@functools.lru_cache(maxsize=1)
def slot_spots() -> tuple[tuple[float, float], ...]:
    """Each `fg.slot`'s ground spot, slot 1 first, off `ICC_FG_SLOTS`; empty without the source."""
    try:
        found = SLOT_TABLE.search(FG_COMMON.read_text(encoding="utf-8", errors="replace"))
    except OSError:
        return ()
    return tuple((float(x), float(y)) for x, y, _ in SLOT_ROW.findall(found.group(1))) if found else ()


def off_point_ms(trace: Trace, guid: int, spot: tuple[float, float], spans: list[tuple[int, int]]) -> int:
    """ms inside `spans` the guid stood more than PLANTED_YD from `spot`, each snapshot holding till the next."""
    snaps = frames(trace)
    total = 0
    for snap, after in zip(snaps, snaps[1:]):
        inside = sum(max(0, min(after["t"], stop) - max(snap["t"], start)) for start, stop in spans)
        if not inside:
            continue
        row = next((row for row in snap.get("u", []) if row[0] == guid), None)
        if row and len(row) > 2 and dist2(row[1:3], spot) > PLANTED_YD:
            total += inside
    return total


def guide_lust(trace: Trace) -> tuple[str, str]:
    roster = roster_guids(trace)
    casts = sorted((rec["t"], trace.spells.get(rec.get("sp"), "")) for rec in trace.of("cast")
                   if rec.get("s") in roster and trace.spells.get(rec.get("sp"), "") in LUST)
    if not casts:
        return "FAIL", "none cast"
    when, name = casts[0]
    return ("pass" if when <= GUIDE_LUST_MS else "FAIL"), f"{name} {clock(when)}"


def overlap(spans: list[tuple[int, int]], others: list[tuple[int, int]]) -> list[tuple[int, int]]:
    return [(max(low, start), min(high, stop)) for low, high in spans for start, stop in others
            if max(low, start) < min(high, stop)]


def stack_point_rows(trace: Trace) -> list[dict]:
    """Per stack point: its `slot`, the `guid` holding that slot longest, the ms it stood `off` the slot's spot
    inside spore windows while the anchor was home, its `gas` steps left out, and how many `windows` the
    anchor was home in."""
    end = icc.pull_end(trace)
    seats = holder_spans(trace, SLOT, end)
    windows = spore_windows(trace)
    spots = slot_spots()
    points = STACK_POINTS_25 if trace.header.get("diff") in TWENTY_FIVE else STACK_POINTS_10
    stands = holder_spans(trace, STAND, end)
    rows = []
    for slot, key in points:
        held = {guid: sum(stop - start for value, start, stop in spans if value == str(slot))
                for guid, spans in seats.items()}
        guid = max((guid for guid in held if held[guid]), key=lambda guid: held[guid], default=None)
        home = [(start, stop) for value, start, stop in latch_spans(trace, key, end) if value == "1"]
        spans = overlap(windows, home)
        gas = overlap(spans, [(start, stop) for value, start, stop in stands.get(guid, []) if value == "gas"])
        rows.append({"slot": slot, "guid": guid,
                     "off": off_point_ms(trace, guid, spots[slot - 1], spans)
                     - off_point_ms(trace, guid, spots[slot - 1], gas) if guid else 0,
                     "windows": sum(1 for low, high in windows if any(start < high and stop > low
                                                                    for start, stop in home))})
    return rows


def guide_stack_points(trace: Trace) -> tuple[str, str]:
    if len(slot_spots()) < max(slot for slot, _ in STACK_POINTS_25 + STACK_POINTS_10):
        return "n/a", f"no ICC_FG_SLOTS in {FG_COMMON.name}"
    rows = stack_point_rows(trace)
    seated = all(row["guid"] and trace.role(row["guid"]) == "heal" for row in rows)
    windows = sum(row["windows"] for row in rows)
    off = sum(row["off"] for row in rows) / windows if windows else 0.0
    named = ", ".join(f"slot {row['slot']} {trace.name(row['guid'])} ({trace.role(row['guid'])})" if row["guid"]
                      else f"slot {row['slot']} nobody" for row in rows)
    verdict = "pass" if seated and off < PLANTED_OFF_MS else "FAIL"
    return verdict, f"{named}; off the point {off / 1000:.1f} s a window on the home anchor"


def inoculated_rows(trace: Trace) -> list[tuple[int, int, int, int]]:
    roster = roster_guids(trace)
    records = sorted((rec["t"], rec["d"], 0 if rec.get("r") else int(rec.get("st") or 1))
                     for rec in trace.of("aura") if rec.get("sp") in INOCULATED)
    bursts = [stop for _, stop in spore_windows(trace)]
    out = []
    end = icc.pull_end(trace)
    for when in (land for land in pungent_lands(trace) if land <= end):
        due = INOCULATED_FULL - sum(1 for burst in bursts if when - INOCULATED_LAG_MS < burst <= when)
        stacks: dict[int, int] = {}
        for at, guid, count in records:
            if at >= when:
                break
            if count or at < when - PUNGENT_CAST_MS:
                stacks[guid] = count
        living = [guid for guid, row in snap_at(trace, when).items() if guid in roster and row[HP] > 0]
        out.append((when, len(living), sum(1 for guid in living if stacks.get(guid, 0) >= due), due))
    return out


def guide_inoculated(trace: Trace) -> tuple[str, str]:
    rows = inoculated_rows(trace)
    if not rows:
        return "n/a", "no Pungent Blight cast"
    full = all(living and stacked >= INOCULATED_PASS * living for _, living, stacked, _ in rows)
    return ("pass" if full else "FAIL"), ", ".join(
        f"{clock(when)[:4]} {stacked}/{living}" + (f" at {due}" if due != INOCULATED_FULL else "")
        for when, living, stacked, due in rows)


def guide_swap(trace: Trace) -> tuple[str, str]:
    peaks = peak_stacks(trace, GASTRIC_BLOAT)
    peak = max(peaks.values(), default=0)
    exploded = any(rec.get("sp") in GASTRIC_EXPLOSION for rec in trace.of("cast", "dmg"))
    bosses = sorted(guids_of_entry(trace, NPC_FESTERGUT))
    tanks = [victim for victim, _, _ in (victim_runs(trace, bosses[0]) if bosses else [])
             if victim and trace.role(victim) == "tank"]
    swaps = sum(1 for before, after in zip(tanks, tanks[1:]) if before != after)
    value = f"peak {peak}, {swaps} swap(s)" + (", Gastric Explosion" if exploded else "")
    return ("pass" if peak <= BLOAT_SWAP and not exploded else "FAIL"), value


def button_cover_rows(trace: Trace) -> list[tuple[int, float]]:
    bosses = sorted(guids_of_entry(trace, NPC_FESTERGUT))
    runs = victim_runs(trace, bosses[0]) if bosses else []
    spans = aura_spans(trace, TANK_BUTTONS | EXTERNALS)
    out = []
    for row in major_rows(trace):
        start, stop = row["start"], row["stop"]
        covered = sum(clipped(spans.get(victim, []), max(low, start), min(high, stop))
                      for victim, low, high in runs if victim and trace.role(victim) == "tank")
        out.append((start, covered / (stop - start) if stop > start else 0.0))
    return out


def guide_buttons(trace: Trace) -> tuple[str, str]:
    rows = button_cover_rows(trace)
    if not rows:
        return "n/a", "never at 3 Inhaled Blight"
    verdict = "pass" if all(share >= BUTTON_COVER_PASS for _, share in rows) else "FAIL"
    return verdict, ", ".join(f"{clock(start)[:4]} {100 * share:.0f}%" for start, share in rows)


def external_rows(trace: Trace) -> list[tuple[int, list[str], list[str] | None]]:
    bosses = sorted(guids_of_entry(trace, NPC_FESTERGUT))
    runs = victim_runs(trace, bosses[0]) if bosses else []
    roster = roster_guids(trace)
    casts = sorted((rec["t"], rec.get("tgt"), EXTERNAL_CASTS[rec["sp"]]) for rec in trace.of("cast")
                   if rec.get("s") in roster and rec.get("sp") in EXTERNAL_CASTS)
    calls = holder_spans(trace, EXTERNAL, icc.pull_end(trace)) if EXTERNAL in emitted_keys(trace) else None
    out = []
    for row in major_rows(trace):
        low, high = row["start"] - WINDOW_LEAD_MS, row["stop"]
        names = [name for when, target, name in casts if low <= when <= high
                 and target == next((victim for victim, since, _ in reversed(runs) if since <= when), None)]
        called = None if calls is None else sorted({value for spans in calls.values() for value, start, stop in spans
                                                    if value != "none" and start < high and stop > low})
        out.append((row["start"], names, called))
    return out


def guide_externals(trace: Trace) -> tuple[str, str]:
    rows = external_rows(trace)
    if not rows:
        return "n/a", "never at 3 Inhaled Blight"

    def named(start: int, names: list[str], called: list[str] | None) -> str:
        text = f"{clock(start)[:4]} {' + '.join(names) or 'none'}"
        if called is None:
            return text
        return text + (f" (called {' + '.join(called)})" if called else " (none called)")

    verdict = "pass" if all(names for _, names, _ in rows) else "FAIL"
    return verdict, ", ".join(named(*row) for row in rows)


def cover_rows(trace: Trace) -> list[dict]:
    roster = roster_guids(trace)
    schools = holder_spans(trace, RESIST, icc.pull_end(trace))
    casts = sorted((rec["t"], rec.get("s"), trace.spells.get(rec.get("sp"), "")) for rec in trace.of("cast")
                   if rec.get("s") in roster)

    def school(guid: int, when: int) -> str:
        return next((value for value, start, stop in schools.get(guid, []) if start <= when < stop), "none")

    def casters(name: str, low: int, high: int) -> list[int]:
        return list(dict.fromkeys(guid for at, guid, cast in casts if cast == name and low <= at <= high))

    out = []
    for when in landed_pungent_casts(trace):
        out.append({"t": when,
                    "mastery": [(guid, school(guid, when))
                                for guid in casters("Aura Mastery", when, when + COVER_LATE_MS)],
                    "sacrifice": casters("Divine Sacrifice", when, when + COVER_LATE_MS),
                    "heals": [name for at, _, name in casts
                              if name in RAID_HEALS and when <= at <= when + RAID_HEAL_MS]})
    return out


def guide_covers(trace: Trace) -> tuple[str, str]:
    rows = cover_rows(trace)
    if not rows:
        return "n/a", "no Pungent Blight landed"
    shadow = all(any(held == "shadow" for _, held in row["mastery"]) and row["sacrifice"] for row in rows)

    def named(row: dict) -> str:
        parts = [f"Aura Mastery {trace.name(guid)} ({held})" for guid, held in row["mastery"]]
        parts += [f"Divine Sacrifice {trace.name(guid)}" for guid in row["sacrifice"]]
        return f"{clock(row['t'])[:4]} {', '.join(parts) or 'nothing'}"

    return ("pass" if shadow else "FAIL"), "; ".join(named(row) for row in rows)


def guide_raid_heals(trace: Trace) -> tuple[str, str]:
    rows = cover_rows(trace)
    if not rows:
        return "n/a", "no Pungent Blight landed"
    verdict = "pass" if all(row["heals"] for row in rows) else "FAIL"
    return verdict, ", ".join(f"{clock(row['t'])[:4]} {' + '.join(dict.fromkeys(row['heals'])) or 'none'}"
                              for row in rows)


def guide_vile_gas(trace: Trace) -> tuple[str, str]:
    rows = vile_gas_rows(trace)
    if not rows:
        return "n/a", "no Vile Gas cast"
    worst = max(row["hit"] for row in rows)
    shared = sum(1 for row in rows if row["hit"] > 1)
    return ("pass" if worst <= 1 else "FAIL"), f"{len(rows)} cast(s), {shared} hit more than one, most {worst}"


def opening_marks(trace: Trace, runs) -> tuple[int | None, int | None, int | None]:
    """`(taken, freed, cut)`: a tank first on him, the pets going loose, and the later of the two."""
    taken = next((start for victim, start, _ in runs if victim and trace.role(victim) == "tank"), None)
    freed = next((rec["t"] for rec in notes(trace, PETSFREE) if rec.get("txt") == "1"), None)
    return taken, freed, max((when for when in (taken, freed) if when is not None), default=None)


def opening_rows(trace: Trace) -> list[tuple[int, int, float | None]]:
    """`(guid, slot, yd)` per bot whose first `fg.slot` lies OPENING_YD or more from his spot: its yards off
    that slot at the engage, None if it wasn't sampled by then."""
    spots = slot_spots()
    out = []
    for guid, spans in holder_spans(trace, SLOT, icc.pull_end(trace)).items():
        slot = next((int(value) for value, _, _ in spans if value.isdigit() and value != "0"), 0)
        if not 1 <= slot <= len(spots) or dist2(spots[slot - 1], BOSS_SPOT) < OPENING_YD:
            continue
        where = at(trace, guid, 0)
        out.append((guid, slot, dist2(where, spots[slot - 1]) if where else None))
    return sorted(out, key=lambda row: (row[1], row[0]))


def preroll_nearest(trace: Trace) -> tuple[int, float] | None:
    best = None
    for snap in frames(trace):
        if snap["t"] >= 0:
            break
        for row in snap.get("u", []):
            if len(row) < 3 or trace.role(trace.owners.get(row[0], row[0])) in ("?", "tank"):
                continue
            yd = dist2(row[1:3], BOSS_SPOT)
            if best is None or yd < best[1]:
                best = (row[0], yd)
    return best


def opening_note(trace: Trace, key: str) -> str | None:
    return next((rec.get("txt", "") for rec in notes(trace, key) if rec["t"] >= 0), None)


def guide_opening(trace: Trace) -> tuple[str, str]:
    if not slot_spots():
        return "n/a", f"no ICC_FG_SLOTS in {FG_COMMON.name}"
    rows = opening_rows(trace)
    if not rows:
        return "n/a", "nobody held a slot past his aggro range"
    on = sum(1 for _, _, yd in rows if yd is not None and yd <= PARKED_YD)
    bosses = sorted(guids_of_entry(trace, NPC_FESTERGUT))
    runs = victim_runs(trace, bosses[0]) if bosses else []
    first = next((victim for victim, _, _ in runs if victim), None)
    pulled = next((victim for victim, start, _ in runs if victim and start < 0), None)
    taken, freed, cut = opening_marks(trace, runs)
    early = sorted({rec["d"] for rec in trace.of("dmg") if rec.get("s") in bosses and not rec.get("sp")
                    and trace.role(rec.get("d")) != "tank" and (cut is None or rec["t"] < cut)})
    pets = sorted({victim for victim, start, _ in runs
                   if victim and trace.role(victim) == "?" and (taken is None or start < taken)})
    named = f"{trace.name(first)} ({trace.role(first)})" if first else "nobody"
    held = f"a tank on him from {clock(taken)}" if taken is not None else "no tank on him"
    hit = f", his melee on {', '.join(trace.name(guid) for guid in early)}" if early else ""
    hit += f" before {clock(cut)}" if early and cut is not None else ""
    pet = f", on pet {', '.join(trace.name(guid) for guid in pets)} before it" if pets else ""
    loose = f", pets loose from {clock(freed)}" if freed is not None else ""
    near = preroll_nearest(trace)
    close = f", nearest before it {trace.name(near[0])} {near[1]:.1f} yd" if near else ""
    gate = opening_note(trace, OPENWAIT)
    waited = f", opening gate {OPENWAIT_NAMES.get(gate, gate)}" if gate is not None and on < len(rows) else ""
    lead = opening_note(trace, OPENLEAD)
    if waited and gate == "0" and lead is not None and lead.isdigit():
        held = opening_note(trace, OPENHELD)
        after = f" after {OPENWAIT_NAMES.get(held, held)}" if held not in (None, "0") else ", never held"
        waited += f" {int(lead) / 1000:.1f} s before the engage{after}"
    clean = taken is not None and not early and not pets and (pulled is None or trace.role(pulled) == "tank")
    verdict = "pass" if on == len(rows) and clean and (not near or near[1] >= AGGRO_YD) else "FAIL"
    return verdict, (f"{on}/{len(rows)} on their slot at the engage, first on {named}, {held}{hit}{pet}{loose}"
                     f"{close}{waited}")


def opening_heal_rows(trace: Trace) -> tuple[int | None, list[dict]]:
    """The opening's end (`opening_marks`' cut, else the pull's end; None for no boss) and per bot healer
    from the engage to it: its first `slot`, the `nearest` yards it got to him, the untriggered `casts` it
    began within HOLD_YD of him in the snapshot before or after as `(t, spell)`, and his melee `hits` on it."""
    bosses = sorted(guids_of_entry(trace, NPC_FESTERGUT))
    if not bosses:
        return None, []
    boss = bosses[0]
    cut = opening_marks(trace, victim_runs(trace, boss))[2]
    end = cut if cut is not None else icc.pull_end(trace)
    slots = holder_spans(trace, SLOT, icc.pull_end(trace))
    rows = {guid: {"guid": guid, "nearest": None, "casts": [], "hits": 0,
                   "slot": next((int(value) for value, _, _ in slots.get(guid, []) if value.isdigit()), 0)}
            for guid in bot_healers(trace)}
    for snap in frames(trace):
        if snap["t"] < 0 or snap["t"] > end:
            continue
        units = {row[0]: row for row in snap.get("u", []) if len(row) >= 3}
        if boss not in units:
            continue
        for guid, row in rows.items():
            if guid in units:
                yd = dist2(units[guid][1:3], units[boss][1:3])
                row["nearest"] = yd if row["nearest"] is None else min(row["nearest"], yd)
    snaps = frames(trace)
    stamps = [snap["t"] for snap in snaps]

    def gap(guid: int, when: int) -> float | None:
        index = bisect.bisect_right(stamps, when)
        yards = []
        for snap in snaps[max(index - 1, 0):index + 1]:
            units = {row[0]: row for row in snap.get("u", []) if len(row) >= 3}
            if guid in units and boss in units:
                yards.append(dist2(units[guid][1:3], units[boss][1:3]))
        return min(yards, default=None)

    for rec in trace.of("cast"):
        row = rows.get(rec.get("s"))
        if row is None or rec.get("tr") or not 0 <= rec["t"] < end:
            continue
        yd = gap(row["guid"], rec["t"])
        if yd is not None and yd < HOLD_YD:
            row["casts"].append((rec["t"], rec.get("sp")))
    for rec in trace.of("dmg"):
        if rec.get("s") == boss and not rec.get("sp") and rec.get("d") in rows and rec["t"] < end:
            rows[rec["d"]]["hits"] += 1
    return end, sorted(rows.values(), key=lambda row: (row["slot"], trace.name(row["guid"])))


def show_opening(trace: Trace) -> None:
    if refuse(trace, "OPENING"):
        return
    end, rows = opening_heal_rows(trace)
    if end is None:
        print("  no Festergut sampled")
        return
    print(f"  the bot healers from the engage to {clock(end)}, the later of a tank on him and the pets going loose;")
    print(f"  within {HOLD_YD:.1f} yd of him a healer holds its spells, since a heal's threat there turns him to it\n")
    print(f"    {'healer':<14}  slot  nearest  hits  casts within {HOLD_YD:.1f} yd")
    for row in rows:
        near = f"{row['nearest']:5.1f} yd" if row["nearest"] is not None else "      -"
        casts = ", ".join(f"{trace.spells.get(spell, spell)} {clock(when)}" for when, spell in row["casts"]) or "-"
        print(f"    {trace.name(row['guid']):<14}  {row['slot']:>4}  {near}  {row['hits']:>4}  {casts}")
    bosses = sorted(guids_of_entry(trace, NPC_FESTERGUT))
    turns = [(victim, start) for victim, start, _ in victim_runs(trace, bosses[0])
             if victim and trace.role(victim) != "tank" and start < end]
    stopped = {rec["g"] for rec in notes(trace, STAND) if rec.get("txt") == "victim" and rec["t"] <= end}
    print("  he turned to " + (", ".join(f"{trace.name(victim)} {clock(start)}"
                                         f"{' (stopped)' if victim in stopped else ''}" for victim, start in turns)
                               if turns else "tanks only"))


def hand_blockers(trace: Trace, start: int, stop: int) -> str:
    seen: dict[int, str] = {}
    for rec in notes(trace, HANDWHY):
        if start <= rec["t"] <= stop and rec.get("txt") != "idle":
            seen[rec["g"]] = rec.get("txt", "")
    return ", ".join(f"{trace.name(guid)} {why}" for guid, why in sorted(seen.items(), key=lambda kv: trace.name(kv[0])))


def sacrifice_rows(trace: Trace) -> list[dict]:
    """Per stretch at 3 Inhaled Blight: its `start`, the first Hand of Sacrifice on the tank he was on, from
    WINDOW_LEAD_MS before it to its end, as its `paladin`, the other `hots` (healers) on that paladin while
    it ran, and whether the paladin `died` by WINDOW_TAIL_MS past the stretch."""
    bosses = sorted(guids_of_entry(trace, NPC_FESTERGUT))
    runs = victim_runs(trace, bosses[0]) if bosses else []
    roster = roster_guids(trace)
    casts = sorted((rec["t"], rec.get("s"), rec.get("tgt")) for rec in trace.of("cast")
                   if rec.get("s") in roster and rec.get("sp") == SACRIFICE)
    ends = [(rec["t"], rec["d"]) for rec in trace.of("aura") if rec.get("sp") == SACRIFICE and rec.get("r")]
    hots = [(rec["t"], rec["d"], rec.get("s")) for rec in trace.of("aura")
            if not rec.get("r") and trace.spells.get(rec.get("sp"), "") in SACRIFICE_HOTS]
    deaths = [(death["t"], death.get("g")) for death in combat_deaths(trace)]

    def holder(when: int) -> int | None:
        return next((victim for victim, since, _ in reversed(runs) if since <= when), None)

    out = []
    for row in major_rows(trace):
        high = row["stop"]
        cast = next(((when, source, target) for when, source, target in casts
                     if row["start"] - WINDOW_LEAD_MS <= when <= high and target == holder(when)), None)
        if not cast:
            out.append({"start": row["start"], "paladin": None, "hots": 0, "died": False,
                        "blocked": hand_blockers(trace, row["start"] - WINDOW_LEAD_MS, high)})
            continue
        when, paladin, target = cast
        end = min((stamp for stamp, guid in ends if guid == target and stamp >= when), default=when + SACRIFICE_MS)
        healers = {source for stamp, guid, source in hots
                   if guid == paladin and source != paladin and when <= stamp <= end}
        out.append({"start": row["start"], "paladin": paladin, "hots": len(healers),
                    "died": any(guid == paladin and when <= stamp <= high + WINDOW_TAIL_MS for stamp, guid in deaths)})
    return out


def guide_sacrifice(trace: Trace) -> tuple[str, str]:
    rows = sacrifice_rows(trace)
    if not rows:
        return "n/a", "never at 3 Inhaled Blight"

    def named(row: dict) -> str:
        if not row["paladin"]:
            why = row.get("blocked")
            return f"{clock(row['start'])[:4]} none" + (f" ({why})" if why else "")
        dead = ", died" if row["died"] else ""
        return f"{clock(row['start'])[:4]} {trace.name(row['paladin'])}, {row['hots']} HoT(s){dead}"

    held = all(row["paladin"] and row["hots"] and not row["died"] for row in rows)
    return ("pass" if held else "FAIL"), "; ".join(named(row) for row in rows)


def nitro_rows(trace: Trace) -> list[tuple[int, int, bool, float | None, bool]]:
    """`(t, guid, held, yd, cut)` per roster Nitro Boosts from the engage on: whether he was on that bot, the
    farthest yards it got from where it boosted within NITRO_WALK_MS (None unsampled), and whether the pull's
    end, the bot's death or its own goo dodge fell inside that window and cut or turned its walk."""
    bosses = sorted(guids_of_entry(trace, NPC_FESTERGUT))
    runs = victim_runs(trace, bosses[0]) if bosses else []
    roster = roster_guids(trace)
    uses = sorted({(rec["t"], rec.get("s")) for rec in trace.of("cast")
                   if rec.get("sp") == NITRO and rec.get("s") in roster and rec["t"] >= 0})
    end = icc.pull_end(trace)
    deaths: dict[int, int] = {}
    for rec in sorted(trace.of("death"), key=lambda rec: rec["t"]):
        deaths.setdefault(rec.get("g"), rec["t"])
    dodges = collections.defaultdict(list)
    for rec in notes(trace, GOO):
        if rec.get("txt") != GOO_OUT:
            dodges[rec.get("g")].append(rec["t"])
    paths = track(trace, {guid for _, guid in uses}, ("t", "x", "y"))
    out = []
    for when, guid in uses:
        held = next((victim for victim, since, _ in reversed(runs) if since <= when), None) == guid
        stop = when + NITRO_WALK_MS
        died = deaths.get(guid)
        turned = any(when <= dodge < stop for dodge in dodges[guid])
        cut = end < stop or (died is not None and when <= died < stop) or turned
        start = at(trace, guid, when)
        spots = [(x, y) for t, x, y in paths.get(guid, []) if when <= t <= stop] + [at(trace, guid, stop)]
        yd = max((dist2(start, spot) for spot in spots if spot), default=None) if start else None
        out.append((when, guid, held, yd, cut))
    return out


def guide_nitro(trace: Trace) -> tuple[str, str]:
    rows = nitro_rows(trace)
    if not rows:
        return "FAIL", "none used"
    roles = collections.Counter(trace.role(guid) for _, guid, _, _, _ in rows)
    held = sum(1 for _, guid, holder, _, _ in rows if holder and trace.role(guid) == "tank")
    whole = [yd for _, _, _, yd, cut in rows if not cut]
    walks = [yd for yd in whole if yd is not None]
    shortest = min(walks, default=0.0)
    long_enough = not walks or shortest >= NITRO_FROM - PARKED_YD
    verdict = "pass" if not held and len(walks) == len(whole) and long_enough else "FAIL"
    by_role = ", ".join(f"{count} {role}" for role, count in sorted(roles.items()))
    cuts = len(rows) - len(whole)
    tail = f", {cuts} cut short by the pull's end, a death or a goo dodge" if cuts else ""
    return verdict, (f"{len(rows)} use(s): {by_role}; {held} by the tank he was on, "
                     f"shortest walk {shortest:.0f} yd{tail}")


GUIDE = (
    ("opening spots", f"each slot {OPENING_YD:.0f} yd out held at the engage, no non-tank or pet within "
                      f"{AGGRO_YD:.0f} yd before it, his melee only on tanks until the pets go loose",
     guide_opening),
    ("lust on the pull", f"by {clock(GUIDE_LUST_MS)[:4]}", guide_lust),
    ("stack points planted", f"a healer on each, off it under {PLANTED_OFF_MS / 1000:.1f} s a window",
     guide_stack_points),
    ("Inoculated at Pungent Blight", f"{100 * INOCULATED_PASS:.0f}% of the living at {INOCULATED_FULL}, "
     f"less a burst under {INOCULATED_LAG_MS // 1000} s before it", guide_inoculated),
    ("swap before 10 Gastric Bloat", f"peak {BLOAT_SWAP} or under, no explosion", guide_swap),
    ("tank buttons at 3 Inhaled", f"{100 * BUTTON_COVER_PASS:.0f}% of each stretch covered", guide_buttons),
    ("externals at 3 Inhaled", "one on the holder each stretch", guide_externals),
    ("Sacrifice at 3 Inhaled", "a paladin's Hand on the holder each stretch, HoTs on it, it lives",
     guide_sacrifice),
    ("Pungent Blight covers", "Aura Mastery on shadow and Divine Sacrifice each cast", guide_covers),
    ("raid heal after Pungent", f"Divine Hymn or Tranquility within {RAID_HEAL_MS // 1000} s", guide_raid_heals),
    ("Vile Gas spread", "one player a cast", guide_vile_gas),
    ("Nitro Boosts on long walks", f"used, each on a {NITRO_FROM:.0f} yd walk, none by the tank he is on",
     guide_nitro),
)


def guide_rows(trace: Trace) -> list[tuple[str, str, str, str]]:
    return [(name, rule, *measure(trace)) for name, rule, measure in GUIDE]


def show_guide(trace: Trace) -> None:
    if refuse(trace, "GUIDE"):
        return
    print("  each guide tactic: pass or FAIL against its rule [in brackets], then what the pull measured\n")
    for name, rule, verdict, measured in guide_rows(trace):
        print(f"    {name:<29} {verdict:<4}  [{rule}] {measured}")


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


def ahead_span(trace: Trace) -> tuple[int, int] | None:
    return (0, icc.pull_end(trace)) if mine(trace) else None


def his_hit(trace: Trace, rec: dict) -> bool:
    return trace.entries.get(rec.get("s")) == NPC_FESTERGUT


def ahead_own(trace: Trace, row: dict) -> dict:
    """The health each Pungent Blight hit left the member it was on, 0 for one it killed, by blight."""
    members = roster_guids(trace)
    left: dict[int, list[float]] = collections.defaultdict(list)
    for rec in trace.of("dmg"):
        if rec.get("sp") in PUNGENT_BLIGHT and rec.get("d") in members and rec["t"] <= row["start"] + row["ms"]:
            health = health_left(trace, rec)
            if health is not None:
                left[max((when for when in pungent_casts(trace) if when <= rec["t"]), default=0)].append(health)
    return {"blights": list(left.values())}


def ahead_own_lines(rows: list[dict]) -> list[str]:
    blights = [blight for row in rows for blight in row["blights"]]
    left = [health for blight in blights for health in blight]
    killed = [sum(health == 0 for blight in row["blights"] for health in blight) for row in rows]
    return [f"members Pungent Blight killed: {sum(killed)} of {len(left)} it hit, in {sum(map(bool, killed))} of "
            f"{len(rows)} pulls; {AHEAD_WAS['killed']}",
            f"health it left a member: {left_text(left)}; {AHEAD_WAS['left']}"]


AHEAD_WAS = {"bursts": "was none in 60 at 25N and in 60 at 25H",
             "kills": "was 60 of 60 at both sizes",
             "killed": "was none of 1550 at 25N and of 1500 at 25H, replayed none at item level 245 and 226 either; "
                       "over 2 in 30 pulls there it needs heals before it lands",
             "left": "was lowest 44% at 25N, replayed 42% at 245 and 37% at 226; 30% at 25H, replayed 27% and 20%",
             "under": "was 35% at 25N, 31% at 25H",
             "mana": "was 78% and 72% at 25N, 69% and 65% at 25H",
             "lost": "was none at both sizes"}
AHEAD = Judge(slug="fg", title="PUNGENT BLIGHT ON THE RAID (nobody heals ahead here)",
              pulls=r"631_\d+_festergut_\d+\.ndjson", blows="his hits of 8k or more on a tank", span=ahead_span,
              blow=his_hit, marks=(120, 220), was=AHEAD_WAS, own=ahead_own, lines=ahead_own_lines)


def ahead_row(trace: Trace) -> dict | None:
    return judged_row(trace, AHEAD)


def show_ahead(trace: Trace) -> None:
    if mine(trace):
        show_judged(trace, AHEAD)
    else:
        refuse(trace, "HEALS AHEAD")


SECTIONS = (
    ("phases", "fg.phase, the spore cycle", show_phases),
    ("stands", "each bot's roster stand and how long it held each kind", show_stands),
    ("spores", "each spore window: carriers, where each was sent, who stacked where, shifts", show_spores),
    ("flips", "each far anchor flip and stack shift inside a spore window: its lead on the burst, who it missed",
     show_flips),
    ("healers", "bot healers walking without a heal cast, per spore window with the tank's lowest health",
     show_healers),
    ("bursts", "the 8 s after each spore burst: the tank he was on, its healing, healers walking, tank deaths",
     show_bursts),
    ("goo", "heroic Malleable Goo: impacts and their landing on the burst, dodges, leg flips", show_goo),
    ("pins", "stand walks begun 1.5 s or more late, with the spell the bot cast before", show_pins),
    ("opening", "the bot healers until the pets go loose: nearest to him, casts in his reach, his melee", show_opening),
    ("targets", "what the resolver had the bots on, by rule", show_targets),
    ("tanks", "who he hit, swaps, bubbles, the brake, drags, peak Gastric Bloat", show_tanks),
    ("drags", "each drag back to his spot: the holder, his yards off it before and after, his walk", show_drags),
    ("defensives", "tank buttons, each stretch at 3 Inhaled Blight, calls to a human tank, Pungent Blight cover",
     show_defensives),
    ("race", "raid damage against the berserk, by role and spore window, non-tanks hit, the brake, his walk",
     show_race),
    ("vilegas", "each Vile Gas: his stacks, how many stood past its range, its target and the players hit",
     show_vile_gas),
    ("redirects", "each hunter's and rogue's Misdirection or Tricks of the Trade, by target", show_redirects),
    ("guide", "one line per video guide tactic, pass or fail against its rule", show_guide),
    ("cheats", "this encounter's cheat uses", show_cheats),
    ("ahead", "the members Pungent Blight killed and the health it left the rest, tank deaths and healing beside them; "
              "with --window <reports or traces> the same over a set of pulls", show_ahead),
)
SUMMARY = ("race", "vilegas", "bursts")


def main() -> int:
    if "--window" in sys.argv:
        return judged_window(AHEAD, ahead_row, sys.argv[1:])
    return run_sections(__doc__, SECTIONS, show_banner, SUMMARY)


if __name__ == "__main__":
    sys.exit(main())
