#!/usr/bin/env python3
"""Score a Sartharion pull from a RaidObs trace: waves, corridors, drag, off-tank, realm, targets, windows.

    sartharion.py <file>               every section
    sartharion.py <file> --waves       tsunami waves by side, how many bots each pattern could reach
    sartharion.py <file> --corridor    the profile and hold each bot was sorted into
    sartharion.py <file> --drag        the main tank's south drag, when it latched, how Sartharion stood after it, how
                                       long he stood off his place, who got the pull's Tricks and Misdirections
    sartharion.py <file> --offtank     which drake set the off-tank's anchor, spot, corridor, landing or chase
    sartharion.py <file> --drakes      every stretch a landed drake spent off every tank or on the second off-tank, the
                                       off-tank's chases and his taunts on a drake
    sartharion.py <file> --realm       the portal squad and why each member entered or stayed out
    sartharion.py <file> --targets     where the resolver sent the damage dealers, by branch
    sartharion.py <file> --windows     the burst and Heroism latches, the main tank's windows and their buttons, the
                                       opener's holds
    sartharion.py <file> --overlap     each drake's first damage and death, and how long two of them were alive at once
    sartharion.py <file> --defensives  the tanks' buttons, each main tank button and its wave, what locked his Divine
                                       Protection, a warrior's Demoralizing Shout, calls to a human tank
    sartharion.py <file> --beacon      whose Beacon of Light sat on the main tank while he lived, what it copied onto him
    sartharion.py <file> --portal      realm visits, bots left shifted after the exit call, walks that never got in
    sartharion.py <file> --platform    each realm trip with the healers it left out and the deaths meanwhile, the share of
                                       the fight it took, the acolytes and which of two died first, what the damage dealer
                                       kept out hit, adds on the healers, who was left at the end
    sartharion.py <file> --pace        each drake's health and death, Tenebron's at the first acolyte, the damage a second
                                       on the drakes with the damage dealers out and in the realm, melee out of reach
                                       and under a wave, who entered each trip late, the dead and the retreats in the
                                       realm, Flame Breath under both auras
    sartharion.py <file> --reach       melee with a drake landed: in a drake's reach, else why out of it; the fissure
                                       dodges and how many crossed their fissure; the damage dealers' realm exits and
                                       how many re-engaged at once
    sartharion.py <file> --stretch     from the last drake's death: the health he had, when he reached 10% and died,
                                       what melee and ranged were on, melee in his reach and at a right wave, the
                                       threat brake, the Lava Blazes, what hit the raid, the dead
    sartharion.py <file> --pile        from the last drake's death: each off-tank against the melee pile and him, who
                                       held the Lava Blazes and how often melee stood by them, the off-tanks' threat
                                       brake, the Misdirections and the shots they moved
    sartharion.py <file> --finishes    the kill and its composition; each Gift and Torment while its drake lived: his
                                       health as it came, the trip taken or skipped, the seconds to his death, how long
                                       it lasted, the main tank's lowest health and his death under it; realm entries
                                       with no such acolyte up; from the last drake's death what the ranged were on, who
                                       held the Lava Blazes, the dead
    sartharion.py --across <file>...   the --finishes, --overlap, --pull and --landings figures of many pulls, as medians
                                       per composition
    sartharion.py <file> --ahead       the heals timed before his hits and the instants on a tank they would kill, the
                                       health each Flame Breath left a tank, how much of its forecast it took
    sartharion.py --ahead --window <file>...
                                       the same over window reports or traces, each figure beside what it was
    sartharion.py <file> --mtbreath    Flame Breaths on the main tank by the auras up: how hard, under a button, under
                                       Fire Resistance Aura or Guardian Spirit, how many killed him, the breaths each
                                       button covered, the holy priest's Guardian Spirit calls, and his keep: the
                                       class node held, let go to the off-tank, cast on him at what health, and
                                       whether its save fired
    sartharion.py <file> --bothbreaths each Flame Breath on the main tank under both auras: the wave and how long it
                                       ran, the nearest platform healer, a button, Fire Resistance Aura or Guardian
                                       Spirit, what came through, and the cast a Guardian Spirit priest was in
    sartharion.py <file> --acolytes    Shadron's first acolyte and his later ones: his health, the seconds of Gift, Torment
                                       and both until he or the main tank died, the squad shifted for a later one alone,
                                       what the drakes lose meanwhile and what the damage dealer kept out was on
    sartharion.py <file> --trips       each acolyte of Vesperon's: the squad alive, who entered when, the visits, the dead
                                       in the realm, what hit the squad there, Torment on the healers
    sartharion.py <file> --exits       each death in the realm: when the bot fell under the leave line and was called
                                       out, the acolyte, a left wave and whether it could outrun it, the squad short;
                                       the bots kept out of Vesperon's acolyte or giving up for a short squad, and the
                                       stretches the squad held out to finish Shadron first
    sartharion.py <file> --landings    each drake's touchdown: who it was on, when the off-tank held it, hits on others,
                                       its time to 80% and to its death, who it killed in the first 12 s, the threat brake
                                       on it, its time on the main tank; the redirects that went to the main tank with a
                                       drake still alive, and the squad's wait for Tenebron before the first portal
    sartharion.py <file> --pull        the first 20 s: the Misdirections on the main tank, how long he was on somebody
                                       else, the damage dealers held until he is on the main tank, who left his front
    sartharion.py <file> --whelps      the Twilight Whelps: who they were on, what they dealt to whom, the dead
    sartharion.py <file> --tankheal    each main tank death, the wave live at it and the nearest platform healer
    sartharion.py <file> --wavecover   per wave side, whether a healer stayed in range of the main tank or a button was up
    sartharion.py <file> --wavehots    per right wave, the HoT and shield kinds ticking on the main tank and their
                                       casters, what they healed, the wave node's casts, the healers' mana
    sartharion.py <file> --drakebreath every Shadow Breath that hit someone besides the off-tank
    sartharion.py <file> --flamebreath every Flame Breath on the raid while the main tank lived, who he was on, the threat brake
    sartharion.py <file> --loose       every stretch Sartharion spent off the main tank, and the tank death before it
    sartharion.py <file> --deaths      every death with its killer
    sartharion.py <file> --summary     the banner, windows, realm trips, tank deaths, wave cover, loose drakes, drake and
                                       flame breaths, loose stretches and deaths

What the generic views miss here, and what this reads instead:

- **A wave reaches the trace only as a `haz` row**, one per tsunami, from the tracker bot: it never
  enters combat, so the watch list skips it.
- **`sartharion.wave` and `.corridor` are per bot against its own X**, so bots disagree legitimately;
  two of one group on different holds at once is the split that wipes the raid.
- **The two latches restate on every tick**, so each trace opens on their value: a latch's first
  `1` is when it opened.
- **The main tank's cooldown window is his own `sartharion.mtwindow` note**, `gift` or `torment`
  for a wave under Gift of Twilight or Twilight Torment, `both` under both with or without a wave (a raid with one
  off-tank), `low` under 25%, `none` otherwise; a window
  is matched to the first button aura that went up on him inside it, or to one already running.
  `held` after it: his last button was waiting for the first Torment wave, so none could go (dropped
  while another runs); with one off-tank, `low held` is a paladin keeping Divine Protection under 25% before
  Vesperon's first acolyte while his Ardent Defender save is unspent. `sartharion.tormentwave` is when that wave came.
- **A paladin's Forbearance and Avenging Wrath marker are read off his auras**: either one up as a
  window opens is why it found no button, and the cast on him just before says who put it there. The
  marker goes up with every Forbearance too, so only one without it counts as Avenging Wrath's.
- **A beacon is read off its aura and its copies**, not `sartharion.beacon`: the note is the holy
  paladin's own state, and only the copies say what reached the main tank.
- **A realm visit is the bot's own Twilight Shift 57620 span**, not its `sartharion.realm` note: the
  note is the decision to go, and a bot that walks to a portal it cannot use keeps deciding.
- **A visit's exit wait starts at its first `OK` exit call**, not its first walk: a bot that judges
  itself in use range calls the use without walking, and the server can still refuse it.
- **A pull that resets with bots alive is a raid in the realm**: he evades once nobody living stands on the
  platform, so the end names how many of the living were shifted. A trip is every bot's 57620 span merged,
  spans under 3 s dropped: a squad stripped of its shift at that evade steps in and out several times a second.
- **Who Sartharion is on comes from his snapshot row's target**: no probe says it, and a stretch off the
  main tank is when his breath and cleave turn on the raid. The off-tank counts as off: he is held off
  the boss, so an area taunt that catches him swings the breath through the raid line too.
- **A Flame Breath's holder is his snapshot target just before its first hit**: the cone faces whoever
  he is on when the 2 s cast lands, so a damage dealer topping the main tank's threat for 0.3 s turns
  it onto the raid line, far too short for `--loose`. `sartharion.brake` is who held damage near that.
- **A drake is off every tank when its snapshot target is a raider in no tank role**, and the off-tank
  over 15 yd from it then is the failure `sartharion.chase` answers; read up to the first death of
  either tank. One on the second off-tank is not loose but turns its breath wherever he stands, so it
  is read apart.
- **A taunt on a drake already on the off-tank still costs its diminishing return**: the fifth inside
  15 s of the last finds it immune, so the taunts are counted with who it was on just before.
- **A melee bot dies to a Flame Breath on the main tank by standing behind a drake inside the cone**, so
  each such breath counts the dead whose target was a drake.
- **A drag latched while Sartharion still moves keeps him coming**: he ends on the main tank's walk
  north, 10 yd south of his place and facing the raid line. The latch row says whether he had stopped,
  off the first snapshot after it: the one before still shows the step the latch waited out.
- **His place is (3230, 504.3)**, where every clean drag leaves him within 2 yd: over 3.5 yd from it after the latch he
  followed a moving main tank, and his breath then turns with every walk between the holds. Read up to that tank's death.
- **Two drakes overlap from the later one's first damage to the earlier one's last snapshot alive**: a drake in the air
  is in the snapshots at full health, so its first health under 100% is when it joined the fight.
- **The main tank is whoever was sorted into the `tank` corridor**, the holder of the first
  `sartharion.corridor` note reading `tank`; the off-tank is the holder of `sartharion.offtank`.
- **The drakes' damage is read off their own snapshot health**: `dealt` counts cleaves, whelps and blazes too.
  A rate runs from the first drake under full health to the first death, split by whether half the roster's damage
  dealers were shifted. A melee bot is out of reach over 9 yd from the drake in its snapshot target: its damage
  falls from 7k a second to under 2k there. Under a wave: while its own `sartharion.wave` names a side.
- **The damage dealer kept out of the realm is `sartharion.platformdealer`** (a raid with one off-tank); what he hit
  while an acolyte was up is read off his snapshot target, dead or shifted time left out.
- **Gift of Twilight is `sartharion.gift`, else the Acolyte of Shadron's life up to Shadron's death**: the trace has no
  aura row on Sartharion, the acolyte outlives its drake, and an acolyte is in a snapshot only while a bot is shifted, so
  its life is first seen to last seen.
- **A late entry is a squad member's shift more than 3 s after the acolyte's first snapshot**: a fissure on the
  portal, a wave or a landing kept him out while the others spent their health in the realm.
- **The stretch starts at `sartharion.drakesgone`**; a trace without the note starts it at the last of three drakes'
  last snapshot. Melee are on what their snapshot target names, in reach within 20.83 yd of his centre (his 18 yd
  combat reach), dead or shifted time left out. At a right wave: from its summon to 15 s after it, where melee's damage
  is back. A blaze's victim is its snapshot target. Damage a second on the raid is what got through.
- **The melee pile is the centre of the melee damage dealers on him**, shifted ones left out; an off-tank is at it
  within 8 yd (his stand is 1 yd behind it). The off-tank is the `sartharion.offtank` holder, every other tank but
  the main tank a second off-tank. A Misdirection's shots are the caster's next three casts with a target. A blaze
  counts the living melee within 8 yd of it, whatever they hit, since their area attacks reach it from there.
- **A trip is taken when a bot shifts between the Gift or Torment going up and coming down**, and a Torment is read off
  the main tank. The composition is told by the tanks' classes. An entry for nobody is a shift with
  neither Gift nor Torment up from a living drake. A loose blaze is one whose snapshot target has been a healer or a
  ranged damage dealer for 2 s, the wait the ranged keep before they shoot it.
- **A drake is landed while its snapshot names a target**, and a melee bot is in its reach within 9 yd of any landed
  one. Out of reach, the first cause that holds names it: within 10 s of the bot's own realm exit, within 3 s of its
  fissure dodge's last move, under its own `sartharion.wave` with a drake as target (the drake in a safe lane unless
  its Y is within 8.5 yd of a lethal line of that pattern), then its target. A fissure dodge is the first move per bot
  and fissure, against the nearest fissure seen in the second before within 10 yd: it crossed when it walks toward
  that fissure's centre. A realm exit is a damage dealer's shift ending before the pull's end and not at its death;
  `sartharion.reengage` is the node's call.
- **A breath on the main tank is its damage, absorb and resist together**; what got through says what his healers
  faced. Its auras are Shadron alive, Gift (his acolyte's life) and Torment; under a button means one of his button
  auras was up as it hit, and a button's breaths are the hits inside its aura span.
- **Shadron's later acolytes are every Gift after his first, up to his death**: `sartharion.shadrontrip` is when the
  raid stopped entering for them (a raid with one off-tank). The squad is inside for one alone while a squad bot is
  shifted with no acolyte of Vesperon's up; the health lost is every drake's, with no damage dealer shifted.
- **Vesperon's later acolytes start at `sartharion.vesperontrip`**, once Torment has left the main tank (a raid with one
  off-tank). `sartharion.finishshadron` is a later one that came up with Shadron at 25% or less: the squad stays out
  (`shadron` realm calls) until he dies. `sartharion.guardianspirit` is a holy priest's call while a Flame Breath is cast
  on the main tank under both auras: `due` casts; `up`, `button` (one running or ready on him), `ardent` (his Ardent
  Defender save unspent), `reach` and `unable` hold it; `interrupt` cuts his own cast that would still run when the
  breath lands, so the next tick can cast it. `sartharion.spiritkeep` is his class node on a dying party member while
  he keeps the spirit: `keep` holds it, `offtank` lets it go to the off-tank, under 25% himself, while the main tank
  has a button running or ready and his Ardent Defender save unspent.
- **A trip is an acolyte of Vesperon's, first seen to last seen**, up to the main tank's death: its health in its last
  snapshot, under 8% counting as killed; a visit is one squad member's shift begun in it. A death in the realm reads
  the acolyte's health at the last snapshot before it and the left wave summoned in the 8 s before, which keeps the exit
  shut. What hit the squad is a second of one member's time in there.
- **A realm death reads the bot's snapshots against the leave line the bots use**: 30% plus 1.5% a yard past the
  portal's 7.78 yd use range. A left wave live at the death could be outrun from a snapshot under the line when the walk
  to 1 yd inside that range plus the run north to Y 551, at 7 yd a second with 0.6 s spare, ends before the wave's
  front (8.5 yd ahead of a centre leaving X 3211 at 3.4 s at 14.5 yd a second, the earliest of 482 left waves)
  reaches the exit point. The squad is short once a
  damage dealer of it or all its healers died before.
- **A touchdown is the drake's first snapshot with a raider in its target**, and it is held from the first one with the
  off-tank there. A whelp's victim is its snapshot target, a pet or ghoul counting as `pet`.
- **The brake on a drake is `sartharion.drakebrake`**, the drake's guid per damage dealer, 0 as it lets go. It costs the
  time to 80%, where it ends for good, so read the two together.
- **The pull hold is `sartharion.pullhold`**: a damage dealer waits in the first 20 s until he is on the main tank with
  enough threat behind it. His time off the main tank there is his snapshot target, a stretch under a second included.
- **A wave splits the main tank from every healer**, so a tank death is read against the `haz` wave
  live at it and the nearest healer on the platform, a shifted one not counting.
- **A wave is covered when a healer stays in range of the main tank from the wave's damage aura to its
  end (3.6-11 s) or one of his buttons is up on him**: left waves send two healers to his gap, a
  wave under Gift of Twilight or Twilight Torment spends a button, and an uncovered wave is listed.
- **A HoT counts by its ticks, not its aura**: a kind ticks in a right wave when its heal lands on the main
  tank from 1 s before the summon to 11 s after it (or his death), and its healing is counted from the
  summon, overheal off. Wild Growth is listed but is none of the seven kinds and heals under the rest, as in
  the windows 91-92 figures the section prints. `sartharion.wavehot` is the node's own gate per healer; its
  casts are its `OK` act rows with the cast beside them.
"""
from __future__ import annotations

import collections
import math
import pathlib
import statistics
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from bosses import obsidian_sanctum as os_common  # noqa: E402
from raidobs.cli import open_trace, run_sections  # noqa: E402
from raidobs.healing import Judge, judged_row, judged_window, show_judged  # noqa: E402
from raidobs.hits import health_left, left_text  # noqa: E402
from raidobs.trace import Trace, clock, combat_deaths, notes, roster_guids  # noqa: E402

ENCOUNTER = "sartharion"
SARTHARION_ENTRY = 28860
SPELL_TSUNAMI_AURA = 57492
SPELL_TWILIGHT_SHIFT = 57620
SPELL_TWILIGHT_SHIFT_DOT = 57874
SPELL_SHADOW_BREATH = (57570, 59126)
HEAL_RANGE = 40.0
TRIP_MIN_MS = 3000
TRIPS_LISTED = 5
END_LOOK_MS = 300
ACOLYTE_ENTRIES = (31218, 31219)
ADD_ENTRIES = (30643, 30890)
BREATH_GROUP_MS = 300
BREATH_KILL_MS = 500
ENTER_ACTION = "sartharion enter twilight portal"
EXIT_ACTION = "sartharion exit twilight portal"
PORTAL_WAIT_MS = 3000
PACE_MARKS = (89000, 163000)
MELEE_REACH_YD = 9.0
DRAKE_DEAD_PCT = 2.0
SNAP_GAP_MS = 1000
LATE_ENTRY_MS = 3000
ENTRY_LEAD_MS = 2500
SPELL_TORMENT = 58835
SPELL_TORMENT_PROC = 57988
TRIP_KILLED_PCT = 8.0
EXIT_SHUT_MS = 8000
SPELL_TRICKS = 57934
PULL_WINDOW_MS = 10000
BOSS_PLACE_XY = (3230.0, 504.3)
OFF_PLACE_YD = 3.5
DRAKE_HIT_PCT = 99.95
DRAKE_NAMES = {30452: "Tenebron", 30451: "Shadron", 30449: "Vesperon"}
OVERLAP_MS = 2000
ACOLYTE_OF_SHADRON = 31218
ACOLYTE_OF_VESPERON = 31219
FRESH_PCT = 90.0
SHADRON_ENTRY = 30451
TWILIGHT_WHELP = 30890
LANDING_LOOK_MS = 10000
LANDING_FROM_MS = 20000
FIRE_AURAS = (48947, 27153, 19900, 19899, 19891)
TENEBRON_ENTRY = 30452
VESPERON_ENTRY = 30449
LOOSE_BLAZE_MS = 2000
COMPOSITIONS = {frozenset(classes): letter for letter, classes in (
    ("A", (1, 2, 6)), ("A", (2, 6)), ("B", (1, 2, 11)), ("B", (1, 11)), ("C", (2, 6, 11)), ("C", (2, 11)))}
PORTAL_XY = (3247.29, 529.804)
PORTAL_REACH_YD = 7.78
LEAVE_PCT = 30.0
LEAVE_PCT_PER_YD = 1.5
EXIT_REACH_INSET = 1.0
RAID_LEFT_Y = 551.0
RUN_SPEED = 7.0
OUTRUN_SLACK_S = 0.6
WAVE_MOVES_S = 3.4
WAVE_SPEED = 14.5
WAVE_HALF_YD = 8.5
LEFT_WAVE_X = 3211.0
WAVE_LIFE_MS = 11000
LAVA_BLAZE = 30643
FIRE_CYCLONE = 30648
FLAME_TSUNAMI = 30616
FLOOD_PCT = 10.0
BOSS_REACH_YD = 20.83
RIGHT_WAVE_LOST_MS = 15000
SPELL_TAIL_LASH = (56910, 58957)
SPELL_CLEAVE = (56909,)
LOOSE_MIN_MS = 1000
DRAKE_ENTRIES = (30452, 30451, 30449)
DRAKE_FAR_YD = 15.0
DRAKES_LISTED = 3
SNAP_MOVING = 8
SPELL_TAUNTS = (355, 694, 6795, 49576, 56222, 62124)
DRAG_LOOK_MS = 6000
WARRIOR = 1
SPELL_DEMORALIZE = 47437
DEMORALIZE_MS = 30000
TANK_DEATH_LEAD_MS = 5000
SNAP_TARGET = 7
SNAP_DEALT = 11
NAMED_VICTIMS = 4
WAVE_GROUP_MS = 3000
WAVE_LIVE_FROM_MS = 3600
WAVE_LIVE_TO_MS = 11000
TANK_DEATH_AFTER_WAVE_MS = 2000
UNCOVERED_LISTED = 5
WINDOW_MERGE_MS = 2000
WINDOW_CAST_SLACK_MS = 500
WINDOWS_LISTED = 6
TANK_BUTTON_AURAS = (12976, 871, 498, 22812, 22842, 61336, 48707, 55233, 48792)
SPELL_FORBEARANCE = 25771
SPELL_WRATH_MARKER = 61987
LOCK_AURAS = (SPELL_FORBEARANCE, SPELL_WRATH_MARKER)
FORBEARANCE_CASTS = (498, 642, 1022, 5599, 10278, 633, 2800, 10310, 27154, 48788)
WRATH_CASTS = (31884,)
LOCK_LEAD_MS = 500
LOCKS_LISTED = 5
SPELL_BEACON = 53563
BEACON_COPIES = (53652, 53653, 53654)
SPELL_GUARDIAN_SPIRIT = 47788
SPELL_GUARDIAN_SPIRIT_SAVE = 48153
GUARDIAN_SPIRIT_MS = 10000
SPIRIT_KEEP_CALLS = ("keep", "offtank")

HOT_KINDS = ("Renew", "Rejuvenation", "Lifebloom", "Regrowth", "Riptide", "Earth Shield", "Prayer of Mending")
HOTS_LISTED = HOT_KINDS + ("Wild Growth",)
HOT_TICK_LEAD_MS = 1000
HOT_DEATH_AFTER_MS = 1000
WAVE_HOT_ACTION = "sartharion wave hot"
WAVE_HOT_CAST_SLACK_MS = 100
WAVE_HOT_BASELINE = ("windows 91-92, 948 waves: 4.0-4.2 kinds, 22k, 7k Beacon, 6-8k the rest, 39-42k taken; he died in "
                     "A 1 of 344, B 19 of 267, C 10 of 337")

WAVE_KEY = "sartharion.wave"
CORRIDOR_KEY = "sartharion.corridor"
OFFTANK_KEY = "sartharion.offtank"
TARGET_KEY = "sartharion.target"
DEFENSIVE_KEY = "sartharion.defensive"
OT_DEFENSIVE_KEY = "sartharion.otdefensive"
HUMAN_CALL_KEY = "sartharion.humancall"
DRAG_KEY = "sartharion.drag"
REALM_KEY = "sartharion.realm"
DRAG_DONE_KEY = "sartharion.dragdone"
BURST_KEY = "sartharion.burstwindow"
LUST_KEY = "sartharion.lustwindow"
TANK_WINDOW_KEY = "sartharion.mtwindow"
TORMENT_WAVE_KEY = "sartharion.tormentwave"
BEACON_KEY = "sartharion.beacon"
LONE_KEY = "sartharion.loneofftank"
DRAKES_GONE_KEY = "sartharion.drakesgone"
AURA_KEY = "sartharion.aura"
REALM_DEFENSIVE_KEY = "sartharion.realmdefensive"
WAVE_HOT_KEY = "sartharion.wavehot"
SQUAD_KEY = "sartharion.portalsquad"
DEALER_KEY = "sartharion.platformdealer"
TENEBRON_WAIT_KEY = "sartharion.tenebronwait"
SHADRON_TRIP_KEY = "sartharion.shadrontrip"
SQUAD_SHORT_KEY = "sartharion.squadshort"
VESPERON_TRIP_KEY = "sartharion.vesperontrip"
FINISH_SHADRON_KEY = "sartharion.finishshadron"
FINISH_VESPERON_KEY = "sartharion.finishvesperon"
GUARDIAN_SPIRIT_KEY = "sartharion.guardianspirit"
SPIRIT_KEEP_KEY = "sartharion.spiritkeep"
GIFT_KEY = "sartharion.gift"
WAVE_STAND_KEY = "sartharion.wavestand"
CHASE_KEY = "sartharion.chase"
BRAKE_KEY = "sartharion.brake"
PULL_HOLD_KEY = "sartharion.pullhold"
DRAKE_BRAKE_KEY = "sartharion.drakebrake"
HAUL_KEY = "sartharion.haul"
PULL_FRONT_ACTION = "sartharion pull front"
PULL_FALLBACK_MS = 20000
PULL_AWAY_MS = 2000
PULL_HELD_LATE_MS = 8000
LANDING_DEATH_MS = 12000
DRAKE_BRAKE_END_PCT = 80.0
SPELL_FLAME_BREATH = (56908, 58956)
FLAME_BREATHS_LISTED = 5
SPELL_MISDIRECTION = 34477
MISDIRECTED_SHOTS = 3
PILE_NEAR_YD = 8.0
PILE_CROWD = 3
REENGAGE_KEY = "sartharion.reengage"
FISSURE_ENTRY = 30641
FISSURE_ACTION = "sartharion avoid twilight fissure"
FISSURE_NEAR_YD = 10.0
FISSURE_DODGE_MS = 3000
REALM_EXIT_MS = 10000
EXIT_DEATH_MS = 1000
WAVE_LETHAL_HALF_YD = 8.5
WAVE_LINES = {"left": (476, 484, 492, 524, 532, 540, 572, 580, 588), "right": (500, 508, 516, 548, 556, 564)}
REACH_CAUSES = (("walking", "walking to its drake"), ("realm", "within 10 s of a realm exit"),
                ("fissure", "in a fissure dodge"), ("wave safe", "under a wave, its drake in a safe lane"),
                ("wave", "under a wave, its drake in it"), ("him", "on Sartharion"), ("add", "on an add"),
                ("nobody", "on nobody"))

PROBE_KEYS = (WAVE_KEY, CORRIDOR_KEY, OFFTANK_KEY, TARGET_KEY, DEFENSIVE_KEY, DRAG_KEY, REALM_KEY,
              DRAG_DONE_KEY, BURST_KEY, LUST_KEY, TANK_WINDOW_KEY, TORMENT_WAVE_KEY, SQUAD_KEY, CHASE_KEY,
              WAVE_HOT_KEY, LONE_KEY, DEALER_KEY, WAVE_STAND_KEY, DRAKES_GONE_KEY, TENEBRON_WAIT_KEY, SHADRON_TRIP_KEY,
              GIFT_KEY, SQUAD_SHORT_KEY, VESPERON_TRIP_KEY, FINISH_SHADRON_KEY,
              FINISH_VESPERON_KEY, PULL_HOLD_KEY, DRAKE_BRAKE_KEY, HAUL_KEY, os_common.OPENER_KEY)


def live(trace: Trace) -> bool:
    return os_common.is_pull(trace, ENCOUNTER)


def wave_rows(trace: Trace) -> collections.Counter:
    return collections.Counter(rec.get("side", "?") for rec in trace.of("haz")
                               if rec.get("sp") == SPELL_TSUNAMI_AURA and rec.get("shape") == "wave")


def drag_steps(trace: Trace) -> list[tuple[int, str]]:
    steps = []
    for spans in os_common.values_by_bot(trace, DRAG_KEY).values():
        steps.extend((start, value) for value, start, _ in spans)
    return sorted(steps)


def realm_visits(trace: Trace) -> dict[int, list[dict]]:
    visits: dict[int, list[dict]] = collections.defaultdict(list)
    open_visits: dict[int, dict] = {}
    for rec in trace.records:
        event = rec.get("e")
        if event == "aura" and rec.get("sp") == SPELL_TWILIGHT_SHIFT:
            guid = rec.get("d")
            if rec.get("r"):
                visit = open_visits.pop(guid, None)
                if visit is not None:
                    visit["out"] = rec["t"]
                    visits[guid].append(visit)
            elif guid not in open_visits:
                open_visits[guid] = {"in": rec["t"], "out": None, "exit": None, "walked": False}
        elif event == "move" and rec.get("by") == EXIT_ACTION:
            visit = open_visits.get(rec.get("g"))
            if visit is not None:
                visit["walked"] = True
                if visit["exit"] is None:
                    visit["exit"] = rec["t"]
        elif event == "act" and rec.get("a") == EXIT_ACTION and rec.get("vd") == "OK":
            visit = open_visits.get(rec.get("g"))
            if visit is not None and visit["exit"] is None:
                visit["exit"] = rec["t"]
    end = os_common.pull_end(trace)
    for guid, visit in open_visits.items():
        visit["out"] = end
        visits[guid].append(visit)
    return dict(visits)


def exit_wait(visit: dict) -> int:
    return visit["out"] - visit["exit"] if visit["exit"] is not None else 0


def entry_walks(trace: Trace) -> list[tuple[int, int, int | None]]:
    walks: list[tuple[int, int, int | None]] = []
    pending: dict[int, int] = {}
    shifted: set[int] = set()
    for rec in trace.records:
        event = rec.get("e")
        if event == "aura" and rec.get("sp") == SPELL_TWILIGHT_SHIFT:
            guid = rec.get("d")
            if rec.get("r"):
                shifted.discard(guid)
                continue
            shifted.add(guid)
            if guid in pending:
                walks.append((guid, pending.pop(guid), rec["t"]))
        elif event == "move" and rec.get("by") == ENTER_ACTION and rec.get("g") not in shifted:
            pending.setdefault(rec.get("g"), rec["t"])
        elif event == "note" and rec.get("k") == REALM_KEY and rec.get("txt") != "enter" and rec.get("g") in pending:
            walks.append((rec["g"], pending.pop(rec["g"]), None))
    walks.extend((guid, start, None) for guid, start in pending.items())
    return sorted(walks, key=lambda walk: walk[1])


def realm_trips(trace: Trace) -> list[dict]:
    visits = realm_visits(trace)
    spans = sorted((visit["in"], visit["out"], guid) for guid, held in visits.items() for visit in held
                   if visit["out"] - visit["in"] >= TRIP_MIN_MS)
    trips: list[dict] = []
    for start, end, guid in spans:
        if trips and start <= trips[-1]["out"]:
            trips[-1]["out"] = max(trips[-1]["out"], end)
        else:
            trips.append({"in": start, "out": end, "members": set(), "last": start})
        trips[-1]["last"] = start
        trips[-1]["members"].add(guid)
    deaths = combat_deaths(trace)
    healers = [guid for guid in roster_guids(trace) if trace.role(guid) == "heal"]
    for trip in trips:
        gone = {death["g"] for death in deaths if death["t"] <= trip["last"]}
        trip["healers_in"] = sum(1 for guid in trip["members"] if trace.role(guid) == "heal")
        trip["healers_out"] = sum(1 for guid in healers
                                  if guid not in gone and not shifted_at(visits, guid, trip["last"]))
        trip["dead"] = [(death["t"], death["g"]) for death in deaths if trip["in"] <= death["t"] <= trip["out"]
                        and not shifted_at(visits, death["g"], death["t"])]
    return trips


def realm_share(trace: Trace, start: int, end: int) -> float:
    visits = realm_visits(trace)
    dealers = [guid for guid in roster_guids(trace) if trace.role(guid) in ("melee", "ranged")]
    edges = sorted({start, end} | {edge for guid in dealers for visit in visits.get(guid, [])
                                   for edge in (visit["in"], visit["out"]) if start < edge < end})
    shifted = 0
    for left, right in zip(edges, edges[1:]):
        inside = sum(1 for guid in dealers if shifted_at(visits, guid, (left + right) // 2))
        if 2 * inside >= len(dealers):
            shifted += right - left
    return shifted / max(end - start, 1)


def acolyte_spans(trace: Trace) -> list[tuple[int, int, int]]:
    spans: dict[int, list[int]] = {}
    for snap in trace.of("snap"):
        for row in snap.get("u", []):
            if row and trace.entries.get(row[0]) in ACOLYTE_ENTRIES:
                spans.setdefault(row[0], [snap["t"], snap["t"]])[1] = snap["t"]
    return sorted((start, end, guid) for guid, (start, end) in spans.items())


def shadron_fallen(trace: Trace) -> int:
    return min((drake["dead"] for guid, drake in pace(trace)["drakes"].items()
                if trace.entries[guid] == SHADRON_ENTRY and drake["dead"] is not None), default=1 << 62)


def gift_spans(trace: Trace) -> list[tuple[int, int]]:
    if os_common.notes(trace, GIFT_KEY):
        return [(start, end) for value, start, end in os_common.latch_spans(trace, GIFT_KEY, os_common.pull_end(trace))
                if value == "1"]
    fallen = shadron_fallen(trace)
    return [(start, min(end, fallen)) for start, end, guid in acolyte_spans(trace)
            if trace.entries.get(guid) == ACOLYTE_OF_SHADRON]


def entered_acolytes(trace: Trace) -> list[tuple[int, int, int]]:
    done = os_common.latch_first(trace, SHADRON_TRIP_KEY)
    return [(start, end, guid) for start, end, guid in acolyte_spans(trace)
            if done is None or start < done or trace.entries.get(guid) != ACOLYTE_OF_SHADRON]


def acolyte_pairs(trace: Trace) -> list[tuple[int, int, bool, bool]]:
    spans = acolyte_spans(trace)
    both = [(max(start, other), min(end, last), guid, pair, last < end) for start, end, guid in spans
            for other, last, pair in spans if trace.entries.get(guid) == ACOLYTE_OF_SHADRON
            and trace.entries.get(pair) == ACOLYTE_OF_VESPERON and max(start, other) < min(end, last)]
    rows = rows_at(trace, [start for start, *_ in both])
    return [(start, end, all(rows[start][add][5] >= FRESH_PCT for add in (guid, pair)), vesperon)
            for start, end, guid, pair, vesperon in both]


def platform_dealer(trace: Trace) -> dict | None:
    guid = next(iter(os_common.members_of(trace, DEALER_KEY)), None)
    if guid is None:
        return None
    visits = realm_visits(trace)
    spans = entered_acolytes(trace)
    until = min([death["t"] for death in combat_deaths(trace) if death.get("g") == guid],
                default=os_common.pull_end(trace))
    spent: collections.Counter = collections.Counter()
    dealt = 0
    rows: dict[int, list] = {}
    last = None
    before = None
    for snap in trace.of("snap"):
        for row in snap.get("u", []):
            if len(row) > 5:
                rows[row[0]] = row
        step = min(snap["t"] - last, SNAP_GAP_MS) if last is not None else 0
        last = snap["t"]
        row = rows.get(guid)
        done = row[SNAP_DEALT] if row is not None and len(row) > SNAP_DEALT else None
        if row is not None and row[5] > 0 and 0 <= snap["t"] <= until and not shifted_at(visits, guid, snap["t"]) \
                and any(start <= snap["t"] <= end for start, end, _ in spans):
            entry = trace.entries.get(row[SNAP_TARGET]) if len(row) > SNAP_TARGET else None
            spent["adds" if entry in ADD_ENTRIES else "drakes" if entry in DRAKE_ENTRIES else "other"] += step
            if done is not None and before is not None:
                dealt += done - before
        before = done
    return {"guid": guid, "spent": spent, "dealt": dealt, "visits": len(visits.get(guid, []))}


def adds_on_healers(trace: Trace) -> dict:
    off = off_tank(trace)
    healers = {guid for guid in roster_guids(trace) if trace.role(guid) == "heal"}
    adds = {guid for guid, entry in trace.entries.items() if entry in ADD_ENTRIES}
    until = min([death["t"] for death in combat_deaths(trace)], default=os_common.pull_end(trace))
    held = 0
    last = None
    rows: dict[int, list] = {}
    for snap in trace.of("snap"):
        for row in snap.get("u", []):
            if len(row) > 5:
                rows[row[0]] = row
        if not 0 <= snap["t"] <= until:
            continue
        on = any(row and row[0] in adds and (full := rows.get(row[0])) is not None and len(full) > SNAP_TARGET
                 and full[5] > 0 and full[SNAP_TARGET] in healers for row in snap.get("u", []))
        if on and last is not None:
            held += snap["t"] - last
        last = snap["t"]
    damage: collections.Counter = collections.Counter()
    for rec in trace.of("dmg"):
        if rec.get("s") in adds and rec.get("d") in healers and 0 <= rec["t"] <= until:
            damage[trace.name(rec["s"])] += rec.get("a", 0)
    taunts = sum(1 for rec in trace.of("cast") if rec.get("s") == off and rec.get("sp") in SPELL_TAUNTS
                 and rec.get("tgt") in adds and 0 <= rec["t"] <= until)
    return {"until": until, "held": held, "damage": damage, "taunts": taunts}


def pace(trace: Trace) -> dict:
    visits = realm_visits(trace)
    dealers = [guid for guid in roster_guids(trace) if trace.role(guid) in ("melee", "ranged")]
    melee = [guid for guid in dealers if trace.role(guid) == "melee"]
    drakes = {guid: {"seen": [], "dead": None} for guid, entry in trace.entries.items() if entry in DRAKE_ENTRIES}
    end = os_common.pull_end(trace)
    until = min([death["t"] for death in combat_deaths(trace)], default=end)
    lost = {"out": 0.0, "in": 0.0}
    spent = {"out": 0, "in": 0}
    reach = {"all": 0, "far": 0, "wave": 0, "wave_far": 0}
    waves = {guid: [(start, end) for side, start, end in spans if side != "none"]
             for guid, spans in os_common.values_by_bot(trace, WAVE_KEY).items()}
    rows: dict[int, list] = {}
    last = None
    for snap in trace.of("snap"):
        when = snap["t"]
        before = {guid: rows[guid][5] for guid in drakes if guid in rows}
        for row in snap.get("u", []):
            if len(row) > 5:
                rows[row[0]] = row
                if row[0] in drakes and when >= 0:
                    drakes[row[0]]["seen"].append((when, row[5]))
        step = when - last if last is not None else 0
        last = when
        if not 0 <= when <= until or not any(seen["seen"] and seen["seen"][-1][1] < 100.0 for seen in drakes.values()):
            continue
        inside = sum(1 for guid in dealers if shifted_at(visits, guid, when))
        side = "in" if 2 * inside >= len(dealers) else "out"
        spent[side] += min(step, SNAP_GAP_MS)
        for guid in drakes:
            if guid in before and rows[guid][5] < before[guid]:
                lost[side] += (before[guid] - rows[guid][5]) / 100.0 * trace.maxhp.get(guid, 0)
        for guid in melee:
            row = rows.get(guid)
            drake = rows.get(row[SNAP_TARGET]) if row is not None and len(row) > SNAP_TARGET and row[5] > 0 else None
            if drake is None or drake[0] not in drakes or drake[5] <= DRAKE_DEAD_PCT or shifted_at(visits, guid, when):
                continue
            far = math.hypot(row[1] - drake[1], row[2] - drake[2]) > MELEE_REACH_YD
            kinds = ("all", "far") if far else ("all",)
            if any(start <= when <= end for start, end in waves.get(guid, [])):
                kinds += ("wave", "wave_far") if far else ("wave",)
            for kind in kinds:
                reach[kind] += min(step, SNAP_GAP_MS)
    for seen in drakes.values():
        if seen["seen"] and seen["seen"][-1][1] <= DRAKE_DEAD_PCT and end - seen["seen"][-1][0] > SNAP_GAP_MS:
            seen["dead"] = seen["seen"][-1][0]
    return {"drakes": {guid: seen for guid, seen in drakes.items() if seen["seen"]}, "lost": lost, "spent": spent,
            "reach": reach}


def in_wave(y: float, side: str) -> bool:
    return any(abs(y - line) < WAVE_LETHAL_HALF_YD for line in WAVE_LINES.get(side, ()))


def drake_reach(trace: Trace) -> collections.Counter:
    visits = realm_visits(trace)
    melee = [guid for guid in roster_guids(trace) if trace.role(guid) == "melee"]
    drakes = {guid for guid, entry in trace.entries.items() if entry in DRAKE_ENTRIES}
    boss = sartharion_guid(trace)
    exits = {guid: [visit["out"] for visit in spans] for guid, spans in visits.items()}
    waves = {guid: [(side, start, end) for side, start, end in spans if side != "none"]
             for guid, spans in os_common.values_by_bot(trace, WAVE_KEY).items()}
    dodges: dict[int, list[int]] = collections.defaultdict(list)
    for rec in trace.of("move"):
        if rec.get("by") == FISSURE_ACTION:
            dodges[rec.get("g")].append(rec["t"])
    tally: collections.Counter = collections.Counter()
    rows: dict[int, list] = {}
    last = None
    for snap in trace.of("snap"):
        when = snap["t"]
        landed = []
        for row in snap.get("u", []):
            if len(row) > SNAP_TARGET:
                rows[row[0]] = row
                if row[0] in drakes and row[5] > DRAKE_DEAD_PCT and row[SNAP_TARGET]:
                    landed.append(row)
        step = min(when - last, SNAP_GAP_MS) if last is not None else 0
        last = when
        if when < 0 or not landed:
            continue
        for guid in melee:
            row = rows.get(guid)
            if row is None or row[5] <= 0 or shifted_at(visits, guid, when):
                continue
            tally["all"] += step
            if any(math.hypot(row[1] - drake[1], row[2] - drake[2]) <= MELEE_REACH_YD for drake in landed):
                tally["in reach"] += step
                continue
            target = row[SNAP_TARGET]
            side = next((side for side, start, end in waves.get(guid, []) if start <= when <= end), None)
            if any(out is not None and 0 <= when - out < REALM_EXIT_MS for out in exits.get(guid, [])):
                cause = "realm"
            elif any(0 <= when - moved < FISSURE_DODGE_MS for moved in dodges.get(guid, [])):
                cause = "fissure"
            elif side and target in drakes:
                cause = "wave" if target in rows and in_wave(rows[target][2], side) else "wave safe"
            elif target in drakes:
                cause = "walking"
            elif target and target == boss:
                cause = "him"
            else:
                cause = "add" if target else "nobody"
            tally[cause] += step
    return tally


def fissure_dodges(trace: Trace) -> dict:
    fissures = {guid for guid, entry in trace.entries.items() if entry == FISSURE_ENTRY}
    rows: dict[int, list] = {}
    seen_at: dict[int, int] = {}
    dodged: set[tuple[int, int]] = set()
    moved: dict[int, set[int]] = collections.defaultdict(set)
    across = 0
    for rec in trace.records:
        event = rec.get("e")
        if event == "snap":
            for row in rec.get("u", []):
                if len(row) > 5:
                    rows[row[0]] = row
                    if row[0] in fissures:
                        seen_at[row[0]] = rec["t"]
            continue
        if event != "move" or rec.get("by") != FISSURE_ACTION or rec.get("g") not in rows:
            continue
        bot = rows[rec["g"]]
        live = [rows[guid] for guid, when in seen_at.items() if rec["t"] - when <= SNAP_GAP_MS]
        if not live:
            continue
        fissure = min(live, key=lambda row: math.hypot(row[1] - bot[1], row[2] - bot[2]))
        if math.hypot(fissure[1] - bot[1], fissure[2] - bot[2]) > FISSURE_NEAR_YD or (rec["g"], fissure[0]) in dodged:
            continue
        dodged.add((rec["g"], fissure[0]))
        moved[fissure[0]].add(rec["g"])
        away = (bot[1] - fissure[1]) * (rec["x"] - bot[1]) + (bot[2] - fissure[2]) * (rec["y"] - bot[2])
        across += away < 0
    return {"dodges": len(dodged), "across": across, "moved": sorted(len(bots) for bots in moved.values())}


def realm_exits(trace: Trace) -> tuple[int, int]:
    dealers = {guid for guid in roster_guids(trace) if trace.role(guid) in ("melee", "ranged")}
    end = os_common.pull_end(trace)
    died = {death["g"]: death["t"] for death in combat_deaths(trace)}
    exits = sum(1 for guid, spans in realm_visits(trace).items() if guid in dealers for visit in spans
                if visit["out"] is not None and visit["out"] < end
                and not (guid in died and abs(died[guid] - visit["out"]) <= EXIT_DEATH_MS))
    reengaged = sum(1 for rec in trace.of("note") if rec.get("k") == REENGAGE_KEY and rec.get("g") in dealers)
    return exits, reengaged


def drakes_gone(trace: Trace) -> int | None:
    if any(rec.get("k") == DRAKES_GONE_KEY for rec in trace.of("note")):
        return os_common.latch_first(trace, DRAKES_GONE_KEY)
    drakes = {guid for guid, entry in trace.entries.items() if entry in DRAKE_ENTRIES}
    seen = {row[0]: snap["t"] for snap in trace.of("snap") if snap["t"] >= 0
            for row in snap.get("u", []) if row and row[0] in drakes}
    if len(seen) < len(DRAKE_ENTRIES) or os_common.pull_end(trace) - max(seen.values()) <= SNAP_GAP_MS:
        return None
    return max(seen.values())


def stretch(trace: Trace) -> dict | None:
    start = drakes_gone(trace)
    boss = sartharion_guid(trace)
    if start is None or boss is None:
        return None
    end = os_common.pull_end(trace)
    visits = realm_visits(trace)
    roles = {guid: trace.role(guid) for guid in roster_guids(trace)}
    dealers = [guid for guid, role in roles.items() if role in ("melee", "ranged")]
    blazes = {guid for guid, entry in trace.entries.items() if entry == LAVA_BLAZE}
    right = [when for when, side in wave_starts(trace) if side == "right"]
    braked: dict[int, list[tuple[int, int]]] = {
        guid: [(on, off) for held, on, off in spans if held == "1"]
        for guid, spans in os_common.values_by_bot(trace, BRAKE_KEY).items()}
    tally: collections.Counter = collections.Counter()
    spawned: collections.Counter = collections.Counter()
    victims: collections.Counter = collections.Counter()
    health: list[tuple[int, float]] = []
    born: dict[int, int] = {}
    most = 0
    rows: dict[int, list] = {}
    last = None
    for snap in trace.of("snap"):
        when = snap["t"]
        before = rows[boss][5] if boss in rows else None
        for row in snap.get("u", []):
            if len(row) > 5:
                rows[row[0]] = row
        step = min(when - last, SNAP_GAP_MS) if last is not None else 0
        last = when
        if not start <= when <= end or boss not in rows:
            continue
        him = rows[boss]
        phase = "flood" if him[5] <= FLOOD_PCT else "before"
        health.append((when, him[5]))
        tally[phase, "ms"] += step
        if before is not None and before > him[5]:
            tally[phase, "lost"] += (before - him[5]) / 100.0 * trace.maxhp.get(boss, 0)
        up = [row[0] for row in snap.get("u", []) if row and row[0] in blazes and rows[row[0]][5] > 0]
        tally[phase, "up"] += len(up) * step
        most = max(most, len(up))
        for guid in up:
            if born.setdefault(guid, when) == when:
                spawned[phase] += 1
            full = rows[guid]
            victims[roles.get(full[SNAP_TARGET] if len(full) > SNAP_TARGET else 0, "nobody")] += step
        turned = any(summon <= when <= summon + RIGHT_WAVE_LOST_MS for summon in right)
        for guid in dealers:
            row = rows.get(guid)
            if row is None or len(row) <= SNAP_TARGET or row[5] <= 0 or shifted_at(visits, guid, when):
                continue
            role = roles[guid]
            target = row[SNAP_TARGET]
            on = "him" if target == boss else "blazes" if target in blazes else "nobody" if not target else "other"
            tally[phase, role, "all"] += step
            tally[phase, role, on] += step
            if any(held <= when <= off for held, off in braked.get(guid, [])):
                tally[role, "braked"] += step
            if role == "melee":
                near = math.hypot(row[1] - him[1], row[2] - him[2]) <= BOSS_REACH_YD
                side = "turned" if turned else "still"
                tally["reach", side, "all"] += step
                tally["reach", side, "near"] += step if near and on == "him" else 0
    flood = next((when for when, pct in health if pct <= FLOOD_PCT), None)
    hits: collections.Counter = collections.Counter()
    taken: collections.Counter = collections.Counter()
    for rec in trace.of("dmg"):
        if not start <= rec["t"] <= end or rec.get("d") not in roles:
            continue
        phase = "flood" if flood is not None and rec["t"] >= flood else "before"
        entry = trace.entries.get(rec.get("s"))
        if entry in (FIRE_CYCLONE, LAVA_BLAZE):
            taken[phase, "Lava Strike" if entry == FIRE_CYCLONE else "blazes"] += rec.get("a", 0)
        elif roles[rec["d"]] == "melee":
            for name, spells in (("Tail Lash", SPELL_TAIL_LASH), ("Flame Breath", SPELL_FLAME_BREATH),
                                 ("Cleave", SPELL_CLEAVE)):
                hits[name] += rec.get("s") == boss and rec.get("sp") in spells
            hits["Flame Tsunami"] += entry == FLAME_TSUNAMI
    return {"start": start, "end": end, "health": health, "flood": flood, "tally": tally, "spawned": spawned, "most": most,
            "victims": victims, "hits": hits, "taken": taken,
            "dead": [(death["t"], death["g"]) for death in combat_deaths(trace) if death["t"] >= start]}


def misdirections(trace: Trace, start: int, boss: int, tanks: dict[int, str], blazes: set[int]) -> collections.Counter:
    def kind(guid) -> str:
        return "him" if guid == boss else "blaze" if guid in blazes else "other"

    tally: collections.Counter = collections.Counter()
    owed: dict[int, int] = {}
    for rec in trace.of("cast"):
        if rec["t"] < start:
            continue
        caster = rec.get("s")
        if rec.get("sp") == SPELL_MISDIRECTION:
            tally["cast", tanks.get(rec.get("tgt"), "other")] += 1
            owed[caster] = MISDIRECTED_SHOTS
        elif owed.get(caster) and rec.get("tgt") and trace.role(caster) == "ranged":
            owed[caster] -= 1
            tally["shot", kind(rec.get("tgt"))] += 1
    return tally


def pile(trace: Trace) -> dict | None:
    start = drakes_gone(trace)
    boss = sartharion_guid(trace)
    if start is None or boss is None:
        return None
    end = os_common.pull_end(trace)
    visits = realm_visits(trace)
    main = main_tank(trace)
    first = off_tank(trace)
    roles = {guid: trace.role(guid) for guid in roster_guids(trace)}
    others = sorted(guid for guid, role in roles.items() if role == "tank" and guid not in (main, first))
    tanks = {guid: label for guid, label in ((first, "off-tank"), *((guid, "second off-tank") for guid in others))
             if guid is not None}
    melee = [guid for guid, role in roles.items() if role == "melee"]
    blazes = {guid for guid, entry in trace.entries.items() if entry == LAVA_BLAZE}
    seen: dict[int, collections.Counter] = {guid: collections.Counter() for guid in tanks}
    gaps: dict[int, list[float]] = {guid: [] for guid in tanks}
    reach: dict[int, list[float]] = {guid: [] for guid in tanks}
    held: collections.Counter = collections.Counter()
    crowd: collections.Counter = collections.Counter()
    rows: dict[int, list] = {}
    last = None
    for snap in trace.of("snap"):
        when = snap["t"]
        for row in snap.get("u", []):
            if len(row) > SNAP_TARGET:
                rows[row[0]] = row
        step = min(when - last, SNAP_GAP_MS) if last is not None else 0
        last = when
        him = rows.get(boss)
        if not start <= when <= end or him is None or him[5] <= 0:
            continue
        standing = [rows[guid] for guid in melee if guid in rows and rows[guid][5] > 0
                    and not shifted_at(visits, guid, when)]
        on = [row for row in standing if row[SNAP_TARGET] == boss]
        centre = (sum(row[1] for row in on) / len(on), sum(row[2] for row in on) / len(on)) if on else None
        for row in snap.get("u", []):
            if row and row[0] in blazes and row[0] in rows and rows[row[0]][5] > 0:
                blaze = rows[row[0]]
                victim = blaze[SNAP_TARGET]
                held[tanks.get(victim) or ("main tank" if victim == main else roles.get(victim, "nobody"))] += step
                near = sum(1 for mate in standing if math.hypot(mate[1] - blaze[1], mate[2] - blaze[2]) <= PILE_NEAR_YD)
                crowd["all"] += step
                crowd["one"] += step if near else 0
                crowd["crowd"] += step if near >= PILE_CROWD else 0
        for guid in tanks:
            row = rows.get(guid)
            if row is None or row[5] <= 0 or shifted_at(visits, guid, when):
                continue
            seen[guid]["ms"] += step
            seen[guid]["blaze"] += step if row[SNAP_TARGET] in blazes else 0
            reach[guid].append(math.hypot(row[1] - him[1], row[2] - him[2]))
            if centre is not None:
                gap = math.hypot(row[1] - centre[0], row[2] - centre[1])
                gaps[guid].append(gap)
                seen[guid]["paired"] += step
                seen[guid]["near"] += step if gap <= PILE_NEAR_YD else 0
    anchors: collections.Counter = collections.Counter(
        str(rec.get("txt")) for rec in trace.of("note")
        if rec.get("k") == OFFTANK_KEY and rec["t"] >= start and rec.get("g") in tanks)
    braked = sorted((on, guid) for guid, spans in os_common.values_by_bot(trace, BRAKE_KEY).items() if guid in tanks
                    for value, on, off in spans if value == "1" and off >= start)
    return {"start": start, "tanks": tanks, "seen": seen, "gaps": gaps, "reach": reach, "held": held, "crowd": crowd,
            "anchors": anchors, "braked": braked,
            "misdirections": misdirections(trace, start, boss, {**tanks, **({main: "main tank"} if main else {})},
                                           blazes)}


def composition(trace: Trace) -> str:
    return COMPOSITIONS.get(frozenset(row.get("c") for row in trace.header.get("roster", []) if row.get("r") == "tank"),
                            "?")


def ranged_after(trace: Trace, start: int) -> collections.Counter:
    boss = sartharion_guid(trace)
    roles = {guid: trace.role(guid) for guid in roster_guids(trace)}
    ranged = [guid for guid, role in roles.items() if role == "ranged"]
    blazes = {guid for guid, entry in trace.entries.items() if entry == LAVA_BLAZE}
    tally: collections.Counter = collections.Counter()
    soft: dict[int, int] = {}
    rows: dict[int, list] = {}
    last = None
    for snap in trace.of("snap"):
        when = snap["t"]
        for row in snap.get("u", []):
            if len(row) > SNAP_TARGET:
                rows[row[0]] = row
        step = min(when - last, SNAP_GAP_MS) if last is not None else 0
        last = when
        if when < start or boss not in rows or rows[boss][5] <= 0:
            continue
        phase = "flood" if rows[boss][5] <= FLOOD_PCT else "before"
        tally[phase, "ms"] += step
        up = {row[0] for row in snap.get("u", []) if row and row[0] in blazes and row[0] in rows
              and rows[row[0]][5] > 0}
        soft = {guid: soft.get(guid, when) for guid in up
                if roles.get(rows[guid][SNAP_TARGET]) in ("heal", "ranged")}
        loose = {guid for guid, since in soft.items() if when - since >= LOOSE_BLAZE_MS}
        tally[phase, "loose_ms"] += step if loose else 0
        for guid in up:
            tally[phase, "held", roles.get(rows[guid][SNAP_TARGET], "nobody")] += step
        for guid in ranged:
            row = rows.get(guid)
            if row is None or row[5] <= 0:
                continue
            target = row[SNAP_TARGET]
            on = "him" if target == boss else "loose" if target in loose else "blaze" if target in blazes else "other"
            tally[phase, "all"] += step
            tally[phase, on] += step
    return tally


def longest_outside(come: int, out: int, spans: list[tuple[int, int]]) -> int:
    longest = 0
    for start, stop in sorted(spans):
        if start >= out:
            break
        if stop > come:
            longest = max(longest, start - come)
            come = stop
    return max(longest, out - come)


def finishes(trace: Trace) -> dict:
    tank = main_tank(trace)
    end = os_common.pull_end(trace)
    visits = [(visit["in"], visit["out"]) for held in realm_visits(trace).values() for visit in held]
    drakes = {trace.entries[guid]: seen for guid, seen in pace(trace)["drakes"].items()}
    deaths = combat_deaths(trace)
    health = [(snap["t"], row[5]) for snap in trace.of("snap") for row in snap.get("u", [])
              if len(row) > 5 and row[0] == tank and row[5] > 0]
    torment = [(start, stop) for start, stop, _ in aura_spans(trace, tank, (SPELL_TORMENT,))]
    kept_out = {SHADRON_ENTRY: [], VESPERON_ENTRY: latch_held(trace, FINISH_VESPERON_KEY)}
    stints = []
    for entry, held in ((SHADRON_ENTRY, gift_spans(trace)), (VESPERON_ENTRY, torment)):
        drake = drakes.get(entry)
        fallen = end if drake is None or drake["dead"] is None else drake["dead"]
        for start, stop in held:
            if drake is None or start >= fallen:
                continue
            stints.append({
                "entry": entry, "t": start, "end": stop, "up": min(stop, fallen), "dead": drake["dead"],
                "hp": next((pct for when, pct in reversed(drake["seen"]) if when <= start), 100.0),
                "entered": sum(1 for come, _ in visits if start <= come <= stop),
                "kept_out": any(on < stop and off > start for on, off in kept_out[entry]),
                "lowest": min((pct for when, pct in health if start <= when <= stop), default=None),
                "buried": next((death["t"] for death in deaths if death["g"] == tank and start <= death["t"] <= stop),
                               None)})
    stints.sort(key=lambda stint: stint["t"])
    start = drakes_gone(trace)
    return {"kill": end, "out": os_common.outcome(trace), "composition": composition(trace), "stints": stints,
            "overlaps": drake_overlaps(trace), "pull": pull_start(trace), "landings": landing_fates(trace),
            "redirects": len(drake_redirects(trace)),
            "breaths": [cast["killed"] for cast in flame_breaths(trace) if cast["killed"]],
            "nobody": sum(1 for come, _ in visits if not any(stint["t"] <= come <= stint["up"] for stint in stints)),
            "linger": max((longest_outside(come, out, [(stint["t"], stint["up"]) for stint in stints])
                           for come, out in visits), default=0),
            "start": start, "after": ranged_after(trace, start) if start is not None else None,
            "dead": [] if start is None else [(death["t"], trace.entries.get(death.get("killer")) == LAVA_BLAZE)
                                              for death in deaths if death["t"] >= start]}


def first_acolyte(trace: Trace) -> tuple[int, float] | None:
    spans = acolyte_spans(trace)
    tenebron = next((seen for guid, seen in pace(trace)["drakes"].items()
                     if trace.entries[guid] == TENEBRON_ENTRY), None)
    if not spans or tenebron is None:
        return None
    start = spans[0][0]
    if tenebron["dead"] is not None and tenebron["dead"] <= start:
        return start, 0.0
    return start, next((pct for when, pct in reversed(tenebron["seen"]) if when <= start), 100.0)


def acolyte_entries(trace: Trace) -> list[dict]:
    visits = realm_visits(trace)
    found = []
    for start, end, guid in entered_acolytes(trace):
        entries = sorted(visit["in"] - start for spans in visits.values() for visit in spans
                         if start - ENTRY_LEAD_MS <= visit["in"] <= end and visit["out"] - visit["in"] >= TRIP_MIN_MS)
        already = sum(1 for spans in visits.values() for visit in spans
                      if visit["in"] < start - ENTRY_LEAD_MS and visit["out"] > start)
        found.append({"t": start, "end": end, "acolyte": guid, "entries": entries, "already": already,
                      "late": sum(1 for wait in entries if wait > LATE_ENTRY_MS)})
    return found


def realm_dead(trace: Trace) -> int:
    visits = realm_visits(trace)
    return sum(1 for death in combat_deaths(trace) if shifted_at(visits, death["g"], death["t"] - 1))


def retreats(trace: Trace) -> int:
    return sum(1 for spans in os_common.values_by_bot(trace, REALM_KEY).values() for value, _, _ in spans
               if value == "retreat")


def both_aura_breaths(trace: Trace) -> list[tuple[int, int, bool]]:
    tank = main_tank(trace)
    if tank is None:
        return []
    gift = gift_spans(trace)
    torment = aura_spans(trace, tank, (SPELL_TORMENT,))
    return [(rec["t"], rec.get("a", 0) + rec.get("ab", 0), rec.get("ok", 0) > 0) for rec in trace.of("dmg")
            if rec.get("d") == tank and rec.get("sp") in SPELL_FLAME_BREATH
            and any(on <= rec["t"] <= off for on, off in gift)
            and any(on <= rec["t"] <= off for on, off, _ in torment)]


def tank_breaths(trace: Trace) -> list[dict]:
    tank = main_tank(trace)
    if tank is None:
        return []
    fallen = shadron_fallen(trace)
    gift = gift_spans(trace)
    torment = aura_spans(trace, tank, (SPELL_TORMENT,))
    buttons = aura_spans(trace, tank, TANK_BUTTON_AURAS)
    fire = aura_spans(trace, tank, FIRE_AURAS)
    spirit = aura_spans(trace, tank, (SPELL_GUARDIAN_SPIRIT,))

    def up(spans, when: int) -> bool:
        return any(span[0] <= when <= span[1] for span in spans)

    found = []
    for rec in trace.of("dmg"):
        if rec.get("d") != tank or rec.get("sp") not in SPELL_FLAME_BREATH or rec["t"] < 0:
            continue
        when = rec["t"]
        found.append({"t": when, "gross": rec.get("a", 0) + rec.get("ab", 0) + rec.get("rs", 0), "took": rec.get("a", 0),
                      "shadron": when < fallen, "gift": up(gift, when), "torment": up(torment, when),
                      "button": up(buttons, when), "fire": up(fire, when), "spirit": up(spirit, when),
                      "killed": rec.get("ok", 0) > 0})
    return found


def breath_cover(trace: Trace) -> list[dict]:
    tank = main_tank(trace)
    breaths = [row for row in tank_breaths(trace) if row["gift"] and row["torment"]]
    if tank is None or not breaths:
        return []
    healers = [guid for guid, role in trace.roles.items() if role == "heal"]
    calls = os_common.values_by_bot(trace, GUARDIAN_SPIRIT_KEY)
    priests = sorted(calls)
    casts = {priest: [rec for rec in trace.of("cast") if rec.get("s") == priest and not rec.get("tr")]
             for priest in priests}
    cuts = {priest: [start for value, start, _ in calls[priest] if value == "interrupt"] for priest in priests}
    visits = realm_visits(trace)
    waves = wave_starts(trace)
    rows = rows_at(trace, [row["t"] for row in breaths])
    found = []
    for row in breaths:
        when = row["t"]
        start, side = next(((start, side) for start, side in reversed(waves) if start <= when <= start + WAVE_LIFE_MS),
                           (None, None))
        healer, distance = nearest_healer(rows[when], tank, healers, visits, when)
        casting = {priest: cast_across(casts[priest], cuts[priest], when) for priest in priests}
        found.append({**row, "wave": side, "age": None if start is None else when - start, "healer": healer,
                      "distance": distance, "casting": casting})
    return found


def spirit_keep(trace: Trace) -> dict:
    off = off_tank(trace)
    spans = os_common.values_by_bot(trace, SPIRIT_KEEP_KEY)
    starts = {kind: sorted(start for held in spans.values() for value, start, _ in held if value == kind)
              for kind in SPIRIT_KEEP_CALLS}
    casts = sorted(rec["t"] for rec in trace.of("cast") if rec.get("sp") == SPELL_GUARDIAN_SPIRIT
                   and not rec.get("tr") and off is not None and rec.get("tgt") == off)
    seen = sorted((snap["t"], row[5]) for snap in trace.of("snap") for row in snap.get("u", [])
                  if off is not None and row[0] == off and len(row) > 5)
    saves = [rec["t"] for rec in trace.of("heal") if rec.get("sp") == SPELL_GUARDIAN_SPIRIT_SAVE and rec.get("d") == off]
    return {**starts, "casts": casts,
            "health": [next((pct for when, pct in reversed(seen) if when <= cast), None) for cast in casts],
            "saved": [any(cast <= save <= cast + GUARDIAN_SPIRIT_MS for save in saves) for cast in casts]}


def cast_across(casts: list[dict], cuts: list[int], when: int) -> int | None:
    last = max((rec for rec in casts if rec["t"] <= when), key=lambda rec: rec["t"], default=None)
    if (last is None or not last.get("ct") or last["t"] + last["ct"] < when
            or any(last["t"] <= cut <= when for cut in cuts)):
        return None
    return last["sp"]


def button_breaths(trace: Trace) -> list[tuple[int, int, int]]:
    tank = main_tank(trace)
    if tank is None:
        return []
    hits = [row["t"] for row in tank_breaths(trace)]
    return [(start, spell, sum(1 for when in hits if start <= when <= end))
            for start, end, spell in aura_spans(trace, tank, TANK_BUTTON_AURAS)]


def overlap(left, right) -> int:
    return sum(max(0, min(end, last) - max(start, other)) for start, end, *_ in left for other, last, *_ in right)


def shadron_acolytes(trace: Trace) -> dict | None:
    tank = main_tank(trace)
    spans = acolyte_spans(trace)
    gift = gift_spans(trace)
    shadron = next((seen for guid, seen in pace(trace)["drakes"].items() if trace.entries[guid] == SHADRON_ENTRY), None)
    if tank is None or not gift or shadron is None:
        return None
    visits = realm_visits(trace)
    dealers = [guid for guid in roster_guids(trace) if trace.role(guid) in ("melee", "ranged")]
    dealer = next(iter(os_common.members_of(trace, DEALER_KEY)), None)
    deaths = combat_deaths(trace)
    fallen = shadron["dead"] if shadron["dead"] is not None else os_common.pull_end(trace)
    until = min([fallen, *(death["t"] for death in deaths if death["g"] == tank)])
    buried = min([death["t"] for death in deaths if death["g"] == dealer], default=1 << 62)
    vesperon = [(start, end) for start, end, guid in spans if trace.entries.get(guid) == ACOLYTE_OF_VESPERON]
    later = [(start, min(end, until)) for start, end in gift[1:] if start < until]
    torment = aura_spans(trace, tank, (SPELL_TORMENT,))
    alone = [(max(start, visit["in"]), min(end, visit["out"])) for start, end in later
             for guid in os_common.members_of(trace, SQUAD_KEY) for visit in visits.get(guid, [])
             if visit["in"] < end and visit["out"] > start]
    drakes = {guid for guid, entry in trace.entries.items() if entry in DRAKE_ENTRIES}
    lost, spent = 0.0, 0
    on: collections.Counter = collections.Counter()
    rows: dict[int, list] = {}
    last = None
    for snap in trace.of("snap"):
        when = snap["t"]
        before = {guid: rows[guid][5] for guid in drakes if guid in rows}
        for row in snap.get("u", []):
            if len(row) > 5:
                rows[row[0]] = row
        step = min(when - last, SNAP_GAP_MS) if last is not None else 0
        last = when
        if not any(start <= when <= end for start, end in later) \
                or any(shifted_at(visits, guid, when) for guid in dealers):
            continue
        spent += step
        lost += sum((before[guid] - rows[guid][5]) / 100.0 * trace.maxhp.get(guid, 0) for guid in before
                    if rows[guid][5] < before[guid])
        row = rows.get(dealer)
        if row is not None and len(row) > SNAP_TARGET and when <= buried:
            entry = trace.entries.get(row[SNAP_TARGET])
            on["adds" if entry in ADD_ENTRIES else "drakes" if entry in DRAKE_ENTRIES else "other"] += step

    def health(when: int) -> float:
        return next((pct for seen, pct in reversed(shadron["seen"]) if seen <= when), 100.0)

    clipped = [(start, min(end, until)) for start, end in gift if start < until]
    held = [(start, min(end, until)) for start, end, _ in torment if start < until]
    return {"first": gift[0], "left": health(gift[0][1]), "done": os_common.latch_first(trace, SHADRON_TRIP_KEY),
            "later": later, "alone": sum(end - start for start, end in alone) - overlap(alone, vesperon),
            "gift": sum(end - start for start, end in clipped), "torment": sum(end - start for start, end in held),
            "both": overlap(clipped, held), "until": until, "dead": shadron["dead"],
            "at": [(start, health(start)) for start, _ in vesperon if start < fallen],
            "lost": lost, "spent": spent, "on": on}


def vesperon_trips(trace: Trace) -> list[dict]:
    visits = realm_visits(trace)
    deaths = combat_deaths(trace)
    tank = main_tank(trace)
    until = min([death["t"] for death in deaths if death["g"] == tank], default=os_common.pull_end(trace))
    buried: dict[int, int] = {}
    for death in deaths:
        buried.setdefault(death["g"], death["t"])
    squad = os_common.members_of(trace, SQUAD_KEY)
    left = [when for when, side in wave_starts(trace) if side == "left"]
    trips = []
    for start, last, guid in acolyte_spans(trace):
        if trace.entries.get(guid) != ACOLYTE_OF_VESPERON or start >= until:
            continue
        seen = [(snap["t"], row[5]) for snap in trace.of("snap") for row in snap.get("u", [])
                if row and row[0] == guid and len(row) > 5]
        end = min(last, until)
        entered = {member: [visit["in"] for visit in visits.get(member, []) if start - ENTRY_LEAD_MS <= visit["in"] <= end]
                   for member in squad}
        dead = [(death["t"], death["g"], next((pct for when, pct in reversed(seen) if when <= death["t"]), 100.0),
                 any(wave <= death["t"] <= wave + EXIT_SHUT_MS for wave in left))
                for death in deaths if start <= death["t"] <= end and shifted_at(visits, death["g"], death["t"] - 1)]
        alive = [member for member in squad if buried.get(member, end + 1) > start]
        trips.append({"t": start, "end": last, "hp": next((pct for when, pct in reversed(seen) if when <= end), 100.0),
                      "dealers": sum(1 for member in alive if trace.role(member) != "heal"),
                      "healers": sum(1 for member in alive if trace.role(member) == "heal"),
                      "entries": sorted(times[0] - start for times in entered.values() if times),
                      "visits": sum(len(times) for times in entered.values()), "dead": dead,
                      "tank": until if until <= last else None})
    return trips


def realm_hits(trace: Trace) -> dict:
    visits = realm_visits(trace)
    roles = {guid: trace.role(guid) for guid in roster_guids(trace)}
    spans = [(start, end) for start, end, guid in acolyte_spans(trace) if trace.entries.get(guid) == ACOLYTE_OF_VESPERON]
    spent: collections.Counter = collections.Counter()
    for member, held in visits.items():
        spent[roles.get(member, "?")] += overlap([(visit["in"], visit["out"]) for visit in held], spans)
    hits: collections.Counter = collections.Counter()
    healers: collections.Counter = collections.Counter()
    for rec in trace.of("dmg"):
        role = roles.get(rec.get("d"))
        if role is None or rec["t"] < 0:
            continue
        amount = rec.get("a", 0) + rec.get("ab", 0)
        inside = shifted_at(visits, rec["d"], rec["t"])
        if rec.get("sp") == SPELL_TORMENT_PROC and role == "heal":
            healers["inside" if inside else "outside"] += 1
            healers["dealt"] += amount
        if not inside or not any(start <= rec["t"] <= end for start, end in spans):
            continue
        entry = trace.entries.get(rec.get("s"))
        kind = {SPELL_TWILIGHT_SHIFT_DOT: "Twilight Shift", SPELL_TORMENT_PROC: "Torment"}.get(
            rec.get("sp"), {ACOLYTE_OF_SHADRON: "Acolyte of Shadron", ACOLYTE_OF_VESPERON: "Acolyte of Vesperon"}.get(
                entry, "other"))
        hits[role, kind] += amount
    return {"spent": spent, "hits": hits, "healers": healers}


def leave_line(row: list) -> tuple[float, float]:
    walk = max(math.hypot(row[1] - PORTAL_XY[0], row[2] - PORTAL_XY[1]) - PORTAL_REACH_YD, 0.0)
    return LEAVE_PCT + LEAVE_PCT_PER_YD * walk, walk


def outruns(row: list, age_ms: int) -> bool:
    reach = PORTAL_REACH_YD - EXIT_REACH_INSET
    distance = math.hypot(row[1] - PORTAL_XY[0], row[2] - PORTAL_XY[1])
    share = reach / distance if distance > reach else 1.0
    x = PORTAL_XY[0] + (row[1] - PORTAL_XY[0]) * share
    y = PORTAL_XY[1] + (row[2] - PORTAL_XY[1]) * share
    run = (max(distance - reach, 0.0) + max(RAID_LEFT_Y - y, 0.0)) / RUN_SPEED
    return age_ms / 1000 + run + OUTRUN_SLACK_S < WAVE_MOVES_S + (x - WAVE_HALF_YD - LEFT_WAVE_X) / WAVE_SPEED


def realm_deaths(trace: Trace) -> list[dict]:
    visits = realm_visits(trace)
    deaths = combat_deaths(trace)
    squad = os_common.members_of(trace, SQUAD_KEY)
    left = [when for when, side in wave_starts(trace) if side == "left"]
    calls = os_common.values_by_bot(trace, REALM_KEY)
    rows: dict[int, list[tuple[int, list]]] = collections.defaultdict(list)
    acolytes: list[tuple[int, float]] = []
    for snap in trace.of("snap"):
        for row in snap.get("u", []):
            if not row or len(row) <= 5:
                continue
            rows[row[0]].append((snap["t"], row))
            if trace.entries.get(row[0]) in ACOLYTE_ENTRIES:
                acolytes.append((snap["t"], row[5]))
    found = []
    for death in deaths:
        guid, when = death["g"], death["t"]
        visit = next((visit for visit in visits.get(guid, []) if visit["in"] <= when - 1 <= visit["out"]), None)
        if visit is None:
            continue
        held = [(seen, row) for seen, row in rows.get(guid, []) if visit["in"] <= seen <= when and row[5] > 0]
        under = next(((seen, leave_line(row)[1]) for seen, row in held if row[5] < leave_line(row)[0]), None)
        wave = max((start for start in left if start <= when <= start + WAVE_LIFE_MS), default=None)
        outrun = None
        if wave is not None and under is not None:
            outrun = next((seen for seen, row in held if seen >= max(under[0], wave) and row[5] < leave_line(row)[0]
                           and outruns(row, seen - wave)), None)
        retreat = next((start for value, start, _ in calls.get(guid, []) if value in ("retreat", "giveup")
                        and visit["in"] <= start <= when), None)
        lost = [member for member in squad if member != guid and any(
            other["g"] == member and other["t"] < when for other in deaths)]
        healers = [member for member in squad if trace.role(member) == "heal"]
        short = any(trace.role(member) != "heal" for member in lost) or (healers and set(healers) <= set(lost))
        last = [pct for seen, pct in acolytes if when - SNAP_GAP_MS <= seen <= when]
        found.append({"t": when, "g": guid, "under": under, "retreat": retreat, "acolyte": min(last, default=None),
                      "wave": wave, "outrun": outrun, "short": bool(short)})
    return found


def landings(trace: Trace) -> list[dict]:
    off = off_tank(trace)
    raiders = roster_guids(trace)
    found: dict[int, dict] = {}
    rows: dict[int, list] = {}
    for snap in trace.of("snap"):
        for row in snap.get("u", []):
            if len(row) > 5:
                rows[row[0]] = row
        if snap["t"] < LANDING_FROM_MS:
            continue
        for row in snap.get("u", []):
            if not row or trace.entries.get(row[0]) not in DRAKE_ENTRIES:
                continue
            full = rows.get(row[0])
            victim = full[SNAP_TARGET] if full is not None and len(full) > SNAP_TARGET and full[5] > 0 else 0
            if victim not in raiders:
                continue
            landing = found.get(row[0])
            if landing is None:
                tank = rows.get(off)
                landing = found[row[0]] = {"drake": row[0], "t": snap["t"], "first": victim, "held": None,
                                           "far": math.hypot(tank[1] - full[1], tank[2] - full[2])
                                           if tank is not None else None}
            if landing["held"] is None and victim == off:
                landing["held"] = snap["t"]
    for landing in found.values():
        landing["hits"] = [(rec["t"], rec["d"], rec.get("a", 0) + rec.get("ab", 0)) for rec in trace.of("dmg")
                           if rec.get("s") == landing["drake"] and rec.get("d") != off and not rec.get("sp")
                           and landing["t"] <= rec["t"] <= landing["t"] + LANDING_LOOK_MS]
    return sorted(found.values(), key=lambda landing: landing["t"])


def landing_fates(trace: Trace) -> list[dict]:
    tank = main_tank(trace)
    found = landings(trace)
    deaths = combat_deaths(trace)
    brakes = os_common.values_by_bot(trace, DRAKE_BRAKE_KEY)
    seen: dict[int, list[tuple[int, float, int]]] = {landing["drake"]: [] for landing in found}
    for snap in trace.of("snap"):
        for row in snap.get("u", []):
            if len(row) > SNAP_TARGET and row[0] in seen:
                seen[row[0]].append((snap["t"], row[5], row[SNAP_TARGET]))
    for landing in found:
        drake, start = landing["drake"], landing["t"]
        rows = [row for row in seen[drake] if row[0] >= start]
        landing["name"] = DRAKE_NAMES[trace.entries[drake]]
        landing["to80"] = next((when - start for when, pct, _ in rows if pct < DRAKE_BRAKE_END_PCT), None)
        landing["life"] = next((when - start for when, pct, _ in rows if pct < DRAKE_DEAD_PCT), None)
        landing["on_main"] = sum(min(later[0] - row[0], SNAP_GAP_MS) for row, later in zip(rows, rows[1:])
                                 if row[2] == tank and row[1] > 0)
        landing["killed"] = [(death["t"] - start, death["g"]) for death in deaths if death.get("killer") == drake
                             and 0 <= death["t"] - start <= LANDING_DEATH_MS]
        held = {guid: sum(end - on for value, on, end in spans if value == str(drake))
                for guid, spans in brakes.items()}
        landing["braked"] = {guid: spent for guid, spent in held.items() if spent}
    return found


def drake_redirects(trace: Trace) -> list[tuple[int, int, int]]:
    tank = main_tank(trace)
    last = max((end for _, end in drake_lives(trace).values()), default=0)
    return [(rec["t"], rec["s"], rec["sp"]) for rec in trace.of("cast")
            if rec.get("sp") in (SPELL_TRICKS, SPELL_MISDIRECTION) and rec.get("tgt") == tank
            and PULL_FALLBACK_MS <= rec["t"] < last]


def pull_start(trace: Trace) -> dict:
    boss, tank = sartharion_guid(trace), main_tank(trace)
    until = min([death["t"] for death in combat_deaths(trace) if death.get("g") == tank] + [PULL_FALLBACK_MS])
    away = 0
    last = None
    for snap in trace.of("snap"):
        row = next((row for row in snap.get("u", []) if row and row[0] == boss and len(row) > SNAP_TARGET), None)
        if row is None or snap["t"] < 0:
            continue
        if last is not None and last[0] < until and last[1] and last[1] != tank:
            away += min(snap["t"], until) - last[0]
        last = snap["t"], row[SNAP_TARGET]
    holds = [(start, end) for spans in os_common.values_by_bot(trace, PULL_HOLD_KEY).values()
             for value, start, end in spans if value == "1"]
    return {"misdirected": sum(1 for _, _, spell, target in pull_redirects(trace)
                               if spell == SPELL_MISDIRECTION and target == tank),
            "away": away, "held": len(holds), "free": max((end for _, end in holds), default=None),
            "stepped": len({rec.get("g") for rec in trace.of("move") if rec.get("by") == PULL_FRONT_ACTION})}


def latch_held(trace: Trace, key: str) -> list[tuple[int, int]]:
    return [(start, end) for value, start, end in os_common.latch_spans(trace, key, os_common.pull_end(trace))
            if value == "1"]


def tenebron_waits(trace: Trace) -> list[tuple[int, int]]:
    return latch_held(trace, TENEBRON_WAIT_KEY)


def shadron_holds(trace: Trace) -> list[tuple[int, int]]:
    return latch_held(trace, FINISH_SHADRON_KEY)


def whelps(trace: Trace) -> dict:
    off, tank = off_tank(trace), main_tank(trace)
    dealer = next(iter(os_common.members_of(trace, DEALER_KEY)), None)
    raiders = roster_guids(trace)
    pack = {guid for guid, entry in trace.entries.items() if entry == TWILIGHT_WHELP}

    def who(guid: int) -> str:
        if guid in (off, tank):
            return "off-tank" if guid == off else "main tank"
        if guid not in raiders:
            return "pet"
        return "kept out" if guid == dealer else trace.role(guid)

    spent: collections.Counter = collections.Counter()
    seen: dict[int, list[int]] = {}
    rows: dict[int, list] = {}
    last = None
    for snap in trace.of("snap"):
        step = min(snap["t"] - last, SNAP_GAP_MS) if last is not None else 0
        last = snap["t"]
        for row in snap.get("u", []):
            if len(row) > 5:
                rows[row[0]] = row
            if not row or row[0] not in pack or snap["t"] < 0:
                continue
            full = rows.get(row[0])
            if full is None or full[5] <= 0:
                continue
            seen.setdefault(row[0], [snap["t"], snap["t"]])[1] = snap["t"]
            victim = full[SNAP_TARGET] if len(full) > SNAP_TARGET else 0
            spent[who(victim) if victim else "nobody"] += step
    dealt: collections.Counter = collections.Counter()
    for rec in trace.of("dmg"):
        if rec.get("s") in pack:
            dealt[who(rec["d"])] += rec.get("a", 0)
    return {"seen": seen, "spent": spent, "dealt": dealt,
            "dead": [(death["t"], death["g"], who(death["g"])) for death in combat_deaths(trace)
                     if death.get("killer") in pack]}


def living_at_end(trace: Trace) -> tuple[int, int]:
    when = os_common.pull_end(trace) - END_LOOK_MS
    visits = realm_visits(trace)
    living = [guid for guid, row in rows_at(trace, [when])[when].items()
              if guid in roster_guids(trace) and row[5] > 0]
    return len(living), sum(1 for guid in living if shifted_at(visits, guid, when))


def sartharion_guid(trace: Trace) -> int | None:
    return next((guid for guid, entry in trace.entries.items() if entry == SARTHARION_ENTRY), None)


def main_tank(trace: Trace) -> int | None:
    return next((rec.get("g") for rec in trace.of("note")
                 if rec.get("k") == CORRIDOR_KEY and str(rec.get("txt", "")).startswith("tank")), None)


def off_tank(trace: Trace) -> int | None:
    return next((rec.get("g") for rec in trace.of("note") if rec.get("k") == OFFTANK_KEY), None)


def wave_at(trace: Trace, when: int) -> str | None:
    side = None
    for rec in trace.of("haz"):
        if (rec.get("sp") == SPELL_TSUNAMI_AURA and rec.get("shape") == "wave"
                and rec["t"] <= when <= rec["t"] + rec.get("ttl", 0)):
            side = rec.get("side")
    return side


def rows_at(trace: Trace, times: list[int]) -> dict[int, dict[int, list]]:
    pending = sorted(set(times))
    found: dict[int, dict[int, list]] = {}
    rows: dict[int, list] = {}
    for snap in trace.of("snap"):
        while pending and snap["t"] > pending[0]:
            found[pending.pop(0)] = dict(rows)
        if not pending:
            break
        for row in snap.get("u", []):
            if len(row) > 5:
                rows[row[0]] = row
    for when in pending:
        found[when] = dict(rows)
    return found


def shifted_at(visits: dict[int, list[dict]], guid: int, when: int) -> bool:
    return any(visit["in"] <= when <= visit["out"] for visit in visits.get(guid, []))


def nearest_healer(at: dict[int, list], tank: int, healers: list[int], visits: dict[int, list[dict]],
                   when: int) -> tuple[int | None, float | None]:
    nearest, best = None, None
    tank_row = at.get(tank)
    for healer in healers:
        row = at.get(healer)
        if tank_row is None or row is None or row[5] <= 0 or shifted_at(visits, healer, when):
            continue
        distance = math.hypot(row[1] - tank_row[1], row[2] - tank_row[2])
        if best is None or distance < best:
            nearest, best = healer, distance
    return nearest, best


def tank_deaths(trace: Trace) -> list[tuple[int, str | None, int | None, float | None]]:
    tank = main_tank(trace)
    deaths = [death["t"] for death in combat_deaths(trace) if tank is not None and death.get("g") == tank]
    if not deaths:
        return []
    healers = [guid for guid, role in trace.roles.items() if role == "heal"]
    visits = realm_visits(trace)
    rows = rows_at(trace, deaths)
    return [(when, wave_at(trace, when), *nearest_healer(rows[when], tank, healers, visits, when)) for when in deaths]


def wave_starts(trace: Trace) -> list[tuple[int, str | None]]:
    starts: list[tuple[int, str | None]] = []
    last = None
    for rec in sorted(trace.of("haz"), key=lambda rec: rec["t"]):
        if rec.get("sp") != SPELL_TSUNAMI_AURA or rec.get("shape") != "wave":
            continue
        if last is None or rec["t"] - last > WAVE_GROUP_MS:
            starts.append((rec["t"], rec.get("side")))
        last = rec["t"]
    return starts


def aura_spans(trace: Trace, guid: int, spells) -> list[tuple[int, int, int]]:
    spans: list[tuple[int, int, int]] = []
    opened: dict[int, int] = {}
    for rec in trace.of("aura"):
        if rec.get("d") != guid or rec.get("sp") not in spells:
            continue
        if rec.get("r"):
            start = opened.pop(rec["sp"], None)
            if start is not None:
                spans.append((start, rec["t"], rec["sp"]))
        elif rec["sp"] not in opened:
            opened[rec["sp"]] = rec["t"]
    end = os_common.pull_end(trace)
    spans.extend((start, end, spell) for spell, start in opened.items())
    return sorted(spans)


def tank_windows(trace: Trace) -> list[dict]:
    tank = main_tank(trace)
    if tank is None:
        return []
    windows: list[dict] = []
    for value, start, end in os_common.values_by_bot(trace, TANK_WINDOW_KEY).get(tank, []):
        if value == "none":
            continue
        if windows and windows[-1]["kind"] == value and start - windows[-1]["end"] <= WINDOW_MERGE_MS:
            windows[-1]["end"] = end
        else:
            windows.append({"t": start, "end": end, "kind": value})
    buttons = aura_spans(trace, tank, TANK_BUTTON_AURAS)
    locks = lock_spans(trace, tank)
    for window in windows:
        slack = 0 if window["kind"].endswith(" held") else WINDOW_CAST_SLACK_MS
        window["running"] = next((spell for on, off, spell in buttons if on < window["t"] < off), None)
        window["button"] = next((spell for on, _, spell in buttons
                                 if window["t"] <= on < window["end"] + slack), None)
        window["lock"] = next((spell for on, off, spell in locks if on < window["t"] < off), None)
    return [window for window in windows if not (window["kind"].endswith(" held") and window["running"] is not None)]


def lock_spans(trace: Trace, tank: int) -> list[tuple[int, int, int]]:
    spans = aura_spans(trace, tank, LOCK_AURAS)
    forbearance = [span for span in spans if span[2] == SPELL_FORBEARANCE]
    return forbearance + [span for span in spans if span[2] == SPELL_WRATH_MARKER
                          and all(abs(span[0] - start) > LOCK_LEAD_MS for start, _, _ in forbearance)]


def tank_locks(trace: Trace) -> list[tuple[int, int, int | None]]:
    tank = main_tank(trace)
    if tank is None:
        return []
    casts = [rec for rec in trace.of("cast") if rec.get("tgt") == tank or rec.get("s") == tank]
    found = []
    for start, _, lock in sorted(lock_spans(trace, tank)):
        causes = FORBEARANCE_CASTS if lock == SPELL_FORBEARANCE else WRATH_CASTS
        near = [rec for rec in casts if rec.get("sp") in causes and abs(rec["t"] - start) <= LOCK_LEAD_MS]
        found.append((start, lock, min(near, key=lambda rec: abs(rec["t"] - start))["sp"] if near else None))
    return found


def beacons(trace: Trace) -> list[dict]:
    tank = main_tank(trace)
    if tank is None:
        return []
    fallen = [death["t"] for death in combat_deaths(trace) if death.get("g") == tank]
    until = fallen[0] if fallen else os_common.pull_end(trace)
    if until <= 0:
        return []
    visits = realm_visits(trace)
    waves = [(rec["t"], rec["t"] + rec.get("ttl", 0)) for rec in trace.of("haz")
             if rec.get("sp") == SPELL_TSUNAMI_AURA and rec.get("shape") == "wave" and rec.get("side") == "right"]
    rows = [rec for rec in trace.of("aura") if rec.get("sp") == SPELL_BEACON]
    found = []
    for healer in sorted({rec.get("s") for rec in rows if trace.role(rec.get("s")) == "heal"}, key=trace.name):
        held: collections.Counter = collections.Counter()
        opened: dict[int, int] = {}
        for rec in rows:
            if rec.get("s") != healer:
                continue
            if not rec.get("r"):
                opened.setdefault(rec.get("d"), rec["t"])
            elif rec.get("d") in opened:
                held[rec["d"]] += max(0, min(rec["t"], until) - max(opened.pop(rec["d"]), 0))
        for holder, start in opened.items():
            held[holder] += max(0, until - max(start, 0))
        copies = [rec for rec in trace.of("heal") if rec.get("s") == healer and rec.get("sp") in BEACON_COPIES
                  and rec.get("d") == tank and 0 <= rec["t"] <= until]
        found.append({
            "healer": healer, "until": until, "on_tank": held[tank],
            "on_others": sum(ms for holder, ms in held.items() if holder != tank),
            "casts": [(rec["t"], rec.get("tgt")) for rec in trace.of("cast")
                      if rec.get("s") == healer and rec.get("sp") == SPELL_BEACON and rec["t"] <= until],
            "copied": sum(rec.get("a", 0) - rec.get("oh", 0) for rec in copies),
            "gross": sum(rec.get("a", 0) for rec in copies),
            "right_wave": sum(rec.get("a", 0) - rec.get("oh", 0) for rec in copies
                              if any(on <= rec["t"] <= off for on, off in waves)),
            "realm": sum(max(0, min(visit["out"], until) - visit["in"]) for visit in visits.get(healer, []))})
    return found


def wave_cover(trace: Trace) -> list[dict]:
    tank = main_tank(trace)
    if tank is None:
        return []
    healers = [guid for guid, role in trace.roles.items() if role == "heal"]
    visits = realm_visits(trace)
    buttons = aura_spans(trace, tank, TANK_BUTTON_AURAS)
    deaths = [death["t"] for death in combat_deaths(trace) if death.get("g") == tank]
    waves = wave_starts(trace)
    cover: list[int | None] = [None] * len(waves)
    rows: dict[int, list] = {}
    for snap in sorted(trace.of("snap"), key=lambda snap: snap["t"]):
        for row in snap.get("u", []):
            if len(row) > 5:
                rows[row[0]] = row
        tank_row = rows.get(tank)
        if tank_row is None or tank_row[5] <= 0:
            continue
        for index, (start, _) in enumerate(waves):
            if not start + WAVE_LIVE_FROM_MS <= snap["t"] <= start + WAVE_LIVE_TO_MS:
                continue
            near = sum(1 for healer in healers
                       if (row := rows.get(healer)) is not None and row[5] > 0
                       and not shifted_at(visits, healer, snap["t"])
                       and math.hypot(row[1] - tank_row[1], row[2] - tank_row[2]) <= HEAL_RANGE)
            cover[index] = near if cover[index] is None else min(cover[index], near)
    found = []
    for (start, side), near in zip(waves, cover):
        if near is None or any(death < start for death in deaths):
            continue
        end = start + WAVE_LIVE_TO_MS
        died = next((death for death in deaths if start <= death <= end + TANK_DEATH_AFTER_WAVE_MS), None)
        found.append({"t": start, "side": side, "healers": near, "died": died,
                      "button": any(on < end and off > start for on, off, _ in buttons)})
    return found


def wave_hots(trace: Trace) -> list[dict]:
    tank = main_tank(trace)
    if tank is None:
        return []
    fallen = min((death["t"] for death in combat_deaths(trace) if death.get("g") == tank), default=None)
    heals = [rec for rec in trace.of("heal") if rec.get("d") == tank]
    hits = [rec for rec in trace.of("dmg") if rec.get("d") == tank]
    found = []
    for start, side in wave_starts(trace):
        if side != "right" or (fallen is not None and fallen < start):
            continue
        end = start + WAVE_LIVE_TO_MS
        died = fallen if fallen is not None and fallen <= end + HOT_DEATH_AFTER_MS else None
        end = min(end, fallen) if fallen is not None else end
        wave = {"t": start, "died": died, "hots": 0, "beacon": 0, "rest": 0, "casters": collections.defaultdict(set),
                "taken": sum(rec.get("a", 0) - rec.get("ab", 0) for rec in hits if start <= rec["t"] <= end)}
        for rec in heals:
            if not start - HOT_TICK_LEAD_MS <= rec["t"] <= end:
                continue
            kind = trace.spells.get(rec.get("sp"))
            if kind in HOTS_LISTED:
                wave["casters"][kind].add(rec.get("s"))
            if rec["t"] >= start:
                share = "hots" if kind in HOT_KINDS else "beacon" if rec.get("sp") in BEACON_COPIES else "rest"
                wave[share] += rec.get("a", 0) - rec.get("oh", 0)
        wave["kinds"] = [kind for kind in HOT_KINDS if wave["casters"][kind]]
        found.append(wave)
    return found


def wave_hot_casts(trace: Trace) -> list[tuple[int, int, str | None]]:
    casts: dict[int, list[dict]] = collections.defaultdict(list)
    for rec in trace.of("cast"):
        if not rec.get("tr") and trace.spells.get(rec.get("sp")) in HOTS_LISTED:
            casts[rec.get("s")].append(rec)
    found = []
    for call in trace.of("act"):
        if call.get("a") != WAVE_HOT_ACTION or call.get("vd") != "OK":
            continue
        near = [rec for rec in casts[call.get("g")] if abs(rec["t"] - call["t"]) <= WAVE_HOT_CAST_SLACK_MS]
        found.append((call["t"], call.get("g"), trace.spells[near[0]["sp"]] if near else None))
    return found


def healer_mana(trace: Trace, times: list[int]) -> dict[int, float]:
    lowest: dict[int, float] = {}
    for rows in rows_at(trace, times).values():
        for guid, role in trace.roles.items():
            row = rows.get(guid)
            if role == "heal" and row is not None and row[5] > 0:
                lowest[guid] = min(row[6], lowest.get(guid, row[6]))
    return lowest


def drake_breaths(trace: Trace) -> list[dict]:
    tank = off_tank(trace)
    anchors = sorted((rec["t"], rec.get("txt")) for rec in trace.of("note")
                     if rec.get("k") == OFFTANK_KEY and rec.get("g") == tank)
    casts: list[dict] = []
    open_casts: dict[int, dict] = {}
    for rec in trace.of("dmg"):
        if rec.get("sp") not in SPELL_SHADOW_BREATH:
            continue
        drake = rec.get("s")
        cast = open_casts.get(drake)
        if cast is None or rec["t"] - cast["t"] > BREATH_GROUP_MS:
            cast = {"t": rec["t"], "drake": drake, "victims": []}
            open_casts[drake] = cast
            casts.append(cast)
        cast["victims"].append(rec.get("d"))
    deaths = combat_deaths(trace)
    found = []
    for cast in casts:
        raid = sorted({victim for victim in cast["victims"] if victim != tank})
        if not raid:
            continue
        killed = {death["g"] for death in deaths
                  if death.get("g") in raid and 0 <= death["t"] - cast["t"] <= BREATH_KILL_MS}
        anchor = next((text for when, text in reversed(anchors) if when <= cast["t"]), None)
        found.append({**cast, "raid": raid, "killed": len(killed), "anchor": anchor,
                      "on_tank": tank in cast["victims"]})
    return found


def flame_breaths(trace: Trace) -> list[dict]:
    boss = sartharion_guid(trace)
    tank = main_tank(trace)
    if boss is None or tank is None:
        return []
    fallen = [death["t"] for death in combat_deaths(trace) if death.get("g") == tank]
    alive_until = fallen[0] if fallen else 1 << 62
    casts: list[dict] = []
    for rec in sorted(trace.of("dmg"), key=lambda rec: rec["t"]):
        if rec.get("s") != boss or rec.get("sp") not in SPELL_FLAME_BREATH or rec["t"] > alive_until:
            continue
        if not casts or rec["t"] - casts[-1]["t"] > BREATH_GROUP_MS:
            casts.append({"t": rec["t"], "victims": []})
        casts[-1]["victims"].append(rec.get("d"))
    deaths = combat_deaths(trace)
    on_at = rows_at(trace, [cast["t"] for cast in casts])
    found = []
    for cast in casts:
        raid = sorted({victim for victim in cast["victims"] if victim != tank})
        if not raid:
            continue
        killed = {death["g"] for death in deaths
                  if death.get("g") in raid and 0 <= death["t"] - cast["t"] <= BREATH_KILL_MS}
        row = on_at[cast["t"]].get(boss)
        behind = sum(1 for guid in killed if (held := on_at[cast["t"]].get(guid)) is not None
                     and len(held) > SNAP_TARGET and trace.entries.get(held[SNAP_TARGET]) in DRAKE_ENTRIES)
        found.append({"t": cast["t"], "raid": raid, "killed": len(killed), "behind": behind,
                      "on": row[SNAP_TARGET] if row is not None and len(row) > SNAP_TARGET else None})
    return found


def brake_holds(trace: Trace) -> list[tuple[int, int]]:
    holds = [(start, guid) for guid, spans in os_common.values_by_bot(trace, BRAKE_KEY).items()
             for value, start, _ in spans if value == "1"]
    return sorted(holds)


def loose_spans(trace: Trace) -> list[tuple[int, int, list[int]]]:
    boss = sartharion_guid(trace)
    if boss is None:
        return []
    tank = main_tank(trace)
    spans: list[tuple[int, int, list[int]]] = []
    start = None
    last = None
    victims: list[int] = []
    for snap in trace.of("snap"):
        when = snap.get("t", 0)
        row = next((row for row in snap.get("u", []) if row and row[0] == boss and len(row) > SNAP_TARGET), None)
        if when < 0 or row is None:
            continue
        last = when
        victim = row[SNAP_TARGET]
        held = victim == tank if tank is not None else trace.role(victim) == "tank"
        if held:
            if start is not None and when - start >= LOOSE_MIN_MS:
                spans.append((start, when, victims))
            start = None
            continue
        if start is None:
            start, victims = when, []
        if victim and victim not in victims:
            victims.append(victim)
    if start is not None and last is not None and last - start >= LOOSE_MIN_MS:
        spans.append((start, last, victims))
    return spans


def drag_stand(trace: Trace) -> dict | None:
    boss = sartharion_guid(trace)
    done = os_common.latch_first(trace, DRAG_DONE_KEY)
    if boss is None or done is None:
        return None
    later = rows_at(trace, [done + DRAG_LOOK_MS])[done + DRAG_LOOK_MS].get(boss)
    at = next((row for snap in trace.of("snap") if snap["t"] >= done for row in snap.get("u", [])
               if row and row[0] == boss and len(row) > 5), None)
    if at is None or later is None:
        return None
    return {"moving": bool(at[SNAP_MOVING]) if len(at) > SNAP_MOVING else None,
            "x": later[1], "y": later[2], "facing": math.degrees(later[4]) % 360.0}


def off_place(trace: Trace) -> list[dict]:
    boss = sartharion_guid(trace)
    done = os_common.latch_first(trace, DRAG_DONE_KEY)
    if boss is None or done is None:
        return []
    until = min([when for when, *_ in tank_deaths(trace)], default=os_common.pull_end(trace))
    spans: list[dict] = []
    current = None
    for snap in trace.of("snap"):
        row = next((row for row in snap.get("u", []) if row and row[0] == boss and len(row) > 5), None)
        if row is None or not done <= snap["t"] <= until:
            continue
        away = math.hypot(row[1] - BOSS_PLACE_XY[0], row[2] - BOSS_PLACE_XY[1])
        if away <= OFF_PLACE_YD:
            current = None
            continue
        if current is None:
            current = {"t": snap["t"], "end": snap["t"], "yards": 0.0, "x": row[1], "y": row[2]}
            spans.append(current)
        current["end"] = snap["t"]
        if away > current["yards"]:
            current.update(yards=away, x=row[1], y=row[2])
    return [span for span in spans if span["end"] - span["t"] >= LOOSE_MIN_MS]


def pull_redirects(trace: Trace) -> list[tuple[int, int, int, int]]:
    return [(rec["t"], rec["s"], rec["sp"], rec.get("tgt", 0)) for rec in trace.of("cast")
            if rec.get("sp") in (SPELL_TRICKS, SPELL_MISDIRECTION) and 0 <= rec["t"] < PULL_WINDOW_MS]


def drake_lives(trace: Trace) -> dict[str, tuple[int, int]]:
    names = {guid: DRAKE_NAMES[entry] for guid, entry in trace.entries.items() if entry in DRAKE_NAMES}
    lives: dict[str, tuple[int, int]] = {}
    for snap in trace.of("snap"):
        if snap["t"] < 0:
            continue
        for row in snap.get("u", []):
            name = names.get(row[0]) if row and len(row) > 5 else None
            if name is None or row[5] <= 0.0 or (name not in lives and row[5] >= DRAKE_HIT_PCT):
                continue
            lives[name] = (lives[name][0] if name in lives else snap["t"], snap["t"])
    return lives


def drake_overlaps(trace: Trace) -> dict[tuple[str, str], int]:
    lives = drake_lives(trace)
    names = list(DRAKE_NAMES.values())
    return {(first, second): lives[first][1] - lives[second][0] for first, second in zip(names, names[1:])
            if first in lives and second in lives}


def loose_drakes(trace: Trace) -> list[dict]:
    tank = main_tank(trace)
    off = off_tank(trace)
    tanks = {guid for guid in roster_guids(trace) if trace.role(guid) == "tank"}
    deaths = combat_deaths(trace)
    until = min([death["t"] for death in deaths if death.get("g") in (tank, off)], default=1 << 62)
    drakes = [guid for guid, entry in trace.entries.items() if entry in DRAKE_ENTRIES]
    open_spans: dict[int, dict] = {}
    spans: list[dict] = []
    rows: dict[int, list] = {}
    last = 0
    for snap in trace.of("snap"):
        when = snap.get("t", 0)
        for row in snap.get("u", []):
            if len(row) > 5:
                rows[row[0]] = row
        if when < 0 or when > until:
            continue
        for drake in drakes:
            row = rows.get(drake)
            victim = row[SNAP_TARGET] if row is not None and len(row) > SNAP_TARGET and row[5] > 0 else 0
            span = open_spans.get(drake)
            if row is None or row[5] <= 0 or victim in tanks:
                if span is not None:
                    spans.append({**open_spans.pop(drake), "end": when})
                continue
            if not victim:
                continue
            if span is None:
                span = open_spans[drake] = {"drake": drake, "t": when, "far": 0, "victims": []}
            elif off in rows and math.hypot(rows[off][1] - row[1], rows[off][2] - row[2]) > DRAKE_FAR_YD:
                span["far"] += when - last
            if victim not in span["victims"]:
                span["victims"].append(victim)
        last = when
    spans.extend({**span, "end": last} for span in open_spans.values())
    for span in spans:
        span["killed"] = sum(1 for death in deaths if death.get("killer") == span["drake"]
                             and death.get("g") not in tanks and span["t"] <= death["t"] <= min(span["end"], until))
    return sorted((span for span in spans if span["end"] - span["t"] >= LOOSE_MIN_MS), key=lambda span: span["t"])


def second_tank_spans(trace: Trace) -> list[dict]:
    tank = main_tank(trace)
    off = off_tank(trace)
    others = {guid for guid in roster_guids(trace) if trace.role(guid) == "tank"} - {tank, off}
    deaths = combat_deaths(trace)
    until = min([death["t"] for death in deaths if death.get("g") in (tank, off)], default=1 << 62)
    drakes = {guid for guid, entry in trace.entries.items() if entry in DRAKE_ENTRIES}
    open_spans: dict[int, dict] = {}
    spans: list[dict] = []
    for snap in trace.of("snap"):
        when = snap.get("t", 0)
        if not 0 <= when <= until:
            continue
        for row in snap.get("u", []):
            if not row or row[0] not in drakes or len(row) <= SNAP_TARGET:
                continue
            victim = row[SNAP_TARGET] if row[5] > 0 else 0
            span = open_spans.get(row[0])
            if victim in others and row[5] > 0:
                if span is None:
                    span = open_spans[row[0]] = {"drake": row[0], "t": when, "tank": victim}
                span["end"] = when
            elif span is not None and (victim or row[5] <= 0):
                spans.append(open_spans.pop(row[0]))
    spans.extend(open_spans.values())
    return sorted((span for span in spans if span["end"] - span["t"] >= LOOSE_MIN_MS), key=lambda span: span["t"])


def offtank_taunts(trace: Trace) -> tuple[int, int]:
    off = off_tank(trace)
    drakes = {guid for guid, entry in trace.entries.items() if entry in DRAKE_ENTRIES}
    casts = sorted((rec for rec in trace.of("cast") if rec.get("s") == off and rec.get("sp") in SPELL_TAUNTS
                    and rec.get("tgt") in drakes), key=lambda rec: rec["t"])
    rows = rows_at(trace, [rec["t"] for rec in casts])
    wasted = sum(1 for rec in casts if (row := rows[rec["t"]].get(rec["tgt"])) is not None and len(row) > SNAP_TARGET
                 and row[SNAP_TARGET] == off)
    return len(casts), wasted


def chases(trace: Trace) -> list[tuple[int, int]]:
    return latch_held(trace, CHASE_KEY)


def demoralize_cover(trace: Trace) -> tuple[int, int, int] | None:
    tank = main_tank(trace)
    warriors = {row.get("g") for row in trace.header.get("roster", []) if row.get("c") == WARRIOR}
    if tank not in warriors:
        return None
    until = min([death["t"] for death in combat_deaths(trace) if death.get("g") == tank],
                default=os_common.pull_end(trace))
    casts = sorted(rec["t"] for rec in trace.of("cast") if rec.get("s") == tank and rec.get("sp") == SPELL_DEMORALIZE
                   and 0 <= rec["t"] <= until)
    covered = 0
    upto = 0
    for when in casts:
        end = min(when + DEMORALIZE_MS, until)
        covered += max(0, end - max(when, upto))
        upto = max(upto, end)
    return len(casts), covered, until


def show_banner(trace: Trace) -> None:
    os_common.show_banner(trace, ENCOUNTER, "Sartharion", PROBE_KEYS)


def show_waves(trace: Trace) -> None:
    if not live(trace):
        return
    sides = wave_rows(trace)
    print("waves: " + (", ".join(f"{side} {count}" for side, count in sorted(sides.items())) if sides
                       else "no tsunami haz row"))
    os_common.show_tally(trace, WAVE_KEY, "bots a pattern could reach")


def show_corridor(trace: Trace) -> None:
    if live(trace):
        os_common.show_tally(trace, CORRIDOR_KEY, "corridor holds")


def show_drag(trace: Trace) -> None:
    if not live(trace):
        return
    steps = drag_steps(trace)
    print("drag: " + (" -> ".join(f"{value} {clock(when)}" for when, value in steps) if steps else "no drag note"))
    done = os_common.latch_first(trace, DRAG_DONE_KEY)
    print(f"drag latched: {clock(done)}" if done is not None else "drag latched: never")
    stand = drag_stand(trace)
    if stand is not None:
        state = "unknown" if stand["moving"] is None else "still moving" if stand["moving"] else "stopped"
        print(f"Sartharion at the latch: {state}; {DRAG_LOOK_MS // 1000} s later at "
              f"({stand['x']:.0f}, {stand['y']:.0f}) facing {stand['facing']:.0f} degrees")
    if done is not None:
        spans = off_place(trace)
        print("Sartharion off his place: " + ("; ".join(
            f"{clock(span['t'])[:-4]}-{clock(span['end'])[:-4]} up to {span['yards']:.0f} yd at "
            f"({span['x']:.0f}, {span['y']:.0f})" for span in spans) or "never"))
    print("redirects at the pull: " + (", ".join(
        f"{'Tricks' if spell == SPELL_TRICKS else 'Misdirection'} {clock(when)} {trace.name(caster)} on "
        f"{trace.name(target)} ({trace.role(target)})" for when, caster, spell, target in pull_redirects(trace)) or "none"))


def show_overlap(trace: Trace) -> None:
    if not live(trace):
        return
    lives = drake_lives(trace)
    if not lives:
        print("drakes: none was hit")
        return
    print("drakes: " + "; ".join(f"{name} hit {clock(start)}, last alive {clock(end)}"
                                 for name, (start, end) in lives.items()))
    for (first, second), both in drake_overlaps(trace).items():
        print(f"  {first} and {second} alive together: "
              + (f"{both / 1000:.1f} s" if both > 0 else f"never, {-both / 1000:.1f} s between them"))


def show_offtank(trace: Trace) -> None:
    if live(trace):
        os_common.show_tally(trace, OFFTANK_KEY, "off-tank anchors")


def show_drakes(trace: Trace) -> None:
    if not live(trace):
        return
    spans = loose_drakes(trace)
    ran = chases(trace)
    chase = f"; off-tank chases: {len(ran)}, {sum(end - start for start, end in ran) / 1000:.0f} s" if ran else ""
    second = second_tank_spans(trace)
    taunts, wasted = offtank_taunts(trace)
    print("drakes on the second off-tank: " + (
        f"{len(second)} stretch(es), {sum(span['end'] - span['t'] for span in second) / 1000:.0f} s" if second else "never")
        + f"; off-tank taunts on a drake: {taunts}, {wasted} with it on him already")
    if not spans:
        print("drakes off every tank: never" + chase)
        return
    print(f"drakes off every tank: {len(spans)} stretch(es) of {LOOSE_MIN_MS // 1000} s or more, "
          f"{sum(span['end'] - span['t'] for span in spans) / 1000:.0f} s, "
          f"{sum(span['far'] for span in spans) / 1000:.0f} s of it with the off-tank over {DRAKE_FAR_YD:.0f} yd away, "
          f"{sum(span['killed'] for span in spans)} killed" + chase)
    worst = sorted(spans, key=lambda span: span["t"] - span["end"])[:DRAKES_LISTED]
    for span in sorted(worst, key=lambda span: span["t"]):
        named = ", ".join(trace.name(victim) for victim in span["victims"][:NAMED_VICTIMS])
        more = f" +{len(span['victims']) - NAMED_VICTIMS}" if len(span["victims"]) > NAMED_VICTIMS else ""
        print(f"  {clock(span['t'])}-{clock(span['end'])} {trace.name(span['drake'])} on {named}{more}: "
              f"off-tank far {span['far'] / 1000:.0f} s, {span['killed']} killed")


def show_realm(trace: Trace) -> None:
    if not live(trace):
        return
    squad = os_common.members_of(trace, SQUAD_KEY)
    print(f"portal squad: {len(squad)}" + (": " + ", ".join(trace.name(guid) for guid in squad) if squad else ""))
    healers = [trace.name(guid) for guid in squad if trace.role(guid) == "heal"]
    if healers:
        print("  healers in it: " + ", ".join(healers))
    os_common.show_tally(trace, REALM_KEY, "realm calls")
    os_common.show_tally(trace, REALM_DEFENSIVE_KEY, "buttons in the realm under Torment")


def show_targets(trace: Trace) -> None:
    if live(trace):
        os_common.show_targets(trace, TARGET_KEY)


def show_windows(trace: Trace) -> None:
    if not live(trace):
        return
    opened = os_common.latch_first(trace, BURST_KEY)
    lust = os_common.latch_first(trace, LUST_KEY)
    print("burst window: " + (f"open at {clock(opened)}" if opened is not None else "never opened")
          + (f", Heroism from {clock(lust)}" if lust is not None else ""))
    windows = tank_windows(trace)
    shown = []
    for window in windows[:WINDOWS_LISTED]:
        if window["button"] is not None:
            what = trace.spell(window["button"])
        elif window["running"] is not None:
            what = f"{trace.spell(window['running'])} running"
        elif window["kind"].endswith(" held"):
            what = ""
        else:
            what = f"no button ({trace.spell(window['lock'])})" if window["lock"] is not None else "no button"
        shown.append(f"{window['kind']} {clock(window['t'])} {what}".rstrip())
    more = f", +{len(windows) - WINDOWS_LISTED} more" if len(windows) > WINDOWS_LISTED else ""
    print("main tank windows: " + (", ".join(shown) + more if shown else "never opened"))
    reached = os_common.latch_first(trace, TORMENT_WAVE_KEY)
    if reached is not None:
        print(f"first Torment wave: {clock(reached)}")
    os_common.show_opener(trace)


def main_tank_buttons(trace: Trace) -> list[tuple[int, int, str | None]]:
    tank = main_tank(trace)
    if tank is None:
        return []
    return [(rec["t"], rec["sp"], wave_at(trace, rec["t"])) for rec in sorted(trace.of("aura"), key=lambda rec: rec["t"])
            if rec.get("d") == tank and rec.get("sp") in TANK_BUTTON_AURAS and not rec.get("r")]


def show_defensives(trace: Trace) -> None:
    if not live(trace):
        return
    os_common.show_tally(trace, DEFENSIVE_KEY, "main tank buttons")
    picks = main_tank_buttons(trace)
    if picks:
        print("  up on him: " + ", ".join(f"{trace.spell(spell)} {clock(when)} ({side + ' wave' if side else 'no wave'})"
                                          for when, spell, side in picks))
    locks = tank_locks(trace)
    if locks:
        more = f", +{len(locks) - LOCKS_LISTED} more" if len(locks) > LOCKS_LISTED else ""
        print("  locks on him: " + ", ".join(
            f"{trace.spell(lock)} {clock(when)}" + (f" ({trace.spell(cause)})" if cause is not None else "")
            for when, lock, cause in locks[:LOCKS_LISTED]) + more)
    shout = demoralize_cover(trace)
    if shout is not None:
        casts, covered, until = shout
        print(f"Demoralizing Shout by the main tank: {casts} cast(s), up {100 * covered / max(until, 1):.0f}% "
              f"of {clock(until)}")
    os_common.show_tally(trace, OT_DEFENSIVE_KEY, "off-tank buttons")
    os_common.show_tally(trace, AURA_KEY, "resistance aura duties")
    os_common.show_tally(trace, HUMAN_CALL_KEY, "calls to a human tank")


def show_beacon(trace: Trace) -> None:
    if not live(trace):
        return
    held = beacons(trace)
    if not held:
        print("beacon: no Beacon of Light aura from a healer")
    for row in held:
        share = 100.0 / row["until"]
        casts = len(row["casts"])
        moved = sum(1 for _, holder in row["casts"] if holder != main_tank(trace))
        print(f"beacon {trace.name(row['healer'])}: on the main tank {row['on_tank'] * share:.0f}% of "
              f"{clock(row['until'])} alive, on others {row['on_others'] * share:.0f}%, {casts} cast(s), {moved} on others; "
              f"copied {row['copied'] // 1000}k onto him ({row['gross'] // 1000}k with overheal), "
              f"{row['right_wave'] // 1000}k in right waves; in the realm {row['realm'] / 1000:.0f} s")
    os_common.show_tally(trace, BEACON_KEY, "beacon calls")


def show_portal(trace: Trace) -> None:
    if not live(trace):
        return
    visits = realm_visits(trace)
    if not visits:
        print("realm: no Twilight Shift aura row")
        return
    every = [visit for spans in visits.values() for visit in spans]
    damage = sum(rec.get("a", 0) for rec in trace.of("dmg") if rec.get("sp") == SPELL_TWILIGHT_SHIFT_DOT)
    print(f"realm: {len(every)} visit(s) by {len(visits)} bot(s), {clock(min(v['in'] for v in every))} to "
          f"{clock(max(v['out'] for v in every))}, Twilight Shift damage {damage // 1000}k")
    stuck = sorted(((exit_wait(visit), guid, visit) for guid, spans in visits.items() for visit in spans
                    if exit_wait(visit) > PORTAL_WAIT_MS), key=lambda row: (-row[0], trace.name(row[1])))
    unwalked = [(guid, visit) for _, guid, visit in stuck if not visit["walked"]]
    rows = rows_at(trace, [visit["exit"] for _, visit in unwalked])
    print(f"shifted over {PORTAL_WAIT_MS // 1000} s after the exit call: {len(stuck)} visit(s), "
          f"{sum(wait for wait, _, _ in stuck) / 1000:.0f} s in all, {len(unwalked)} with no walk")
    for wait, guid, visit in stuck:
        where = ""
        if not visit["walked"]:
            row = rows[visit["exit"]].get(guid)
            off = f", {math.hypot(row[1] - PORTAL_XY[0], row[2] - PORTAL_XY[1]):.1f} yd off the portal" if row else ""
            where = f", no walk{off}"
        print(f"  {trace.name(guid)} ({trace.role(guid)}) in {clock(visit['in'])} out {clock(visit['out'])}, "
              f"{wait / 1000:.1f} s at the exit{where}")
    slow = [walk for walk in entry_walks(trace) if walk[2] is None or walk[2] - walk[1] > PORTAL_WAIT_MS]
    print(f"walks to the entry over {PORTAL_WAIT_MS // 1000} s or never in: {len(slow)}")
    for guid, start, got in slow:
        print(f"  {trace.name(guid)} ({trace.role(guid)}) from {clock(start)}, "
              + (f"in at {clock(got)}" if got is not None else "never in"))


def show_platform(trace: Trace) -> None:
    if not live(trace):
        return
    deaths = combat_deaths(trace)
    visits = realm_visits(trace)
    end = os_common.pull_end(trace)
    trips = realm_trips(trace)
    first = deaths[0] if deaths else None
    until = first["t"] if first else end
    share = (f", half the damage dealers or more shifted {100 * realm_share(trace, trips[0]['in'], until):.0f}% of "
             f"{clock(trips[0]['in'])}-{clock(until)}") if trips and trips[0]["in"] < until else ""
    print(f"realm trips: {len(trips)}{share}")
    for trip in trips[:TRIPS_LISTED]:
        dead = ", ".join(f"{trace.name(guid)} ({trace.role(guid)}) {clock(when)}" for when, guid in trip["dead"])
        print(f"  {clock(trip['in'])}-{clock(trip['out'])}: {len(trip['members'])} in, {trip['healers_in']} healer(s); "
              f"{trip['healers_out']} healer(s) left out" + (f"; dead on the platform: {dead}" if dead else ""))
    if len(trips) > TRIPS_LISTED:
        print(f"  +{len(trips) - TRIPS_LISTED} more")
    spans = acolyte_spans(trace)
    if spans:
        print("acolytes up: " + ", ".join(f"{trace.name(guid).removeprefix('Acolyte of ')} {clock(start)} "
                                          f"{(last - start) / 1000:.0f} s" for start, last, guid in spans[:TRIPS_LISTED]))
    pairs = acolyte_pairs(trace)
    if pairs:
        fresh = [vesperon for *_, fresh, vesperon in pairs if fresh]
        print(f"both acolytes up {sum(end - start for start, end, *_ in pairs) / 1000:.0f} s; both fresh {len(fresh)}, "
              f"Vesperon's dead first in {sum(fresh)}")
    dealer = platform_dealer(trace)
    if dealer is not None:
        spent = sum(dealer["spent"].values())
        share = ", ".join(f"{kind} {100 * held / max(spent, 1):.0f}%" for kind, held in dealer["spent"].most_common())
        print(f"kept out: {trace.name(dealer['guid'])}, {spent / 1000:.0f} s with an acolyte up"
              + (f" ({share}; {dealer['dealt'] / max(spent, 1):.1f}k a second)" if spent else "")
              + (f", entered {dealer['visits']}" if dealer["visits"] else ""))
    if first:
        inside = [guid for guid in roster_guids(trace) if shifted_at(visits, guid, first["t"])]
        healers = sum(1 for guid in inside if trace.role(guid) == "heal")
        where = "in the realm" if first["g"] in inside else "on the platform"
        print(f"first death {clock(first['t'])} {trace.name(first['g'])} ({trace.role(first['g'])}) {where}, "
              f"{len(inside)} in the realm, {healers} of them healer(s)")
    adds = adds_on_healers(trace)
    by = "".join(f", {hurt // 1000}k from {name}" for name, hurt in adds["damage"].most_common())
    print(f"an add on a healer {adds['held'] / 1000:.0f} s of {clock(adds['until'])}{by}; "
          f"off-tank taunts on an add: {adds['taunts']}")
    if os_common.outcome(trace) != "kill":
        living, shifted = living_at_end(trace)
        print(f"end: {os_common.outcome(trace)}, {living} alive, {shifted} of them in the realm")


def show_pace(trace: Trace) -> None:
    if not live(trace):
        return
    read = pace(trace)
    if not read["drakes"]:
        print("pace: no drake in the trace")
        return
    end = os_common.pull_end(trace)
    parts = []
    for guid, drake in sorted(read["drakes"].items(), key=lambda item: DRAKE_ENTRIES.index(trace.entries[item[0]])):
        marks = []
        for mark in PACE_MARKS:
            health = [pct for when, pct in drake["seen"] if when <= mark]
            if mark <= (drake["dead"] or end) and health and health[-1] < 100.0:
                marks.append(f"{health[-1]:.0f}% at {clock(mark)[:-4]}")
        marks.append(f"dead {clock(drake['dead'])[:-4]}" if drake["dead"] is not None
                     else f"{drake['seen'][-1][1]:.0f}% at the end")
        parts.append(f"{trace.name(guid)} " + ", ".join(marks))
    opened = first_acolyte(trace)
    print("drakes: " + "; ".join(parts)
          + (f"; Tenebron {opened[1]:.0f}% at the first acolyte {clock(opened[0])[:-4]}" if opened else ""))
    rate = {side: read["lost"][side] / max(read["spent"][side], 1) for side in ("out", "in")}
    reach = read["reach"]
    print(f"drakes lose to the first death: {rate['out']:.1f}k a second, {read['spent']['out'] / 1000:.0f} s damage "
          f"dealers out; {rate['in']:.1f}k, {read['spent']['in'] / 1000:.0f} s in; melee out of reach "
          f"{100 * reach['far'] / max(reach['all'], 1):.0f}%, under a wave "
          f"{100 * reach['wave_far'] / max(reach['wave'], 1):.0f}% of {reach['wave'] / 1000:.0f} s")
    late = [f"{trace.name(row['acolyte']).removeprefix('Acolyte of ')} {clock(row['t'])[:-4]} {row['late']} "
            f"(+{row['entries'][-1] / 1000:.0f} s)" for row in acolyte_entries(trace) if row["late"]]
    print("late entries: " + (", ".join(late) or "none"))
    breaths = both_aura_breaths(trace)
    print(f"died shifted {realm_dead(trace)}, retreats {retreats(trace)}; Flame Breaths on him under both auras "
          f"{len(breaths)}" + (f", largest {max(hit for _, hit, _ in breaths) // 1000}k, "
                               f"{sum(1 for _, _, killed in breaths if killed)} killed him" if breaths else ""))


def show_reach(trace: Trace) -> None:
    if not live(trace):
        return
    tally = drake_reach(trace)
    if tally["all"]:
        out = ", ".join(f"{label} {100 * tally[cause] / tally['all']:.0f}%" for cause, label in REACH_CAUSES
                        if tally[cause])
        print(f"melee with a drake landed, {tally['all'] / 1000:.0f} s: in a drake's reach "
              f"{100 * tally['in reach'] / tally['all']:.0f}%; out of it {out or 'never'}")
    else:
        print("melee with a drake landed: never")
    dodges = fissure_dodges(trace)
    moved = dodges["moved"]
    print(f"fissure dodges: {dodges['dodges']}, {dodges['across']} across the fissure"
          + (f"; a fissure moved a median {moved[len(moved) // 2]} of {len(moved)}" if moved else ""))
    exits, reengaged = realm_exits(trace)
    print(f"realm exits by damage dealers: {exits}, re-engaged at once {reengaged}")


def show_stretch(trace: Trace) -> None:
    if not live(trace):
        return
    read = stretch(trace)
    if read is None:
        print("after the last drake: the drakes never all died")
        return
    tally = read["tally"]
    end = read["end"]
    names = (("before", "over"), ("flood", "under"))

    def share(phase: str, role: str, kind: str) -> str:
        return f"{100 * tally[phase, role, kind] / max(tally[phase, role, 'all'], 1):.0f}%"

    def both(role: str, kind: str) -> str:
        return " / ".join(share(phase, role, kind) for phase, _ in names if tally[phase, role, "all"])

    if not read["health"]:
        print(f"after the last drake {clock(read['start'])}: Sartharion not seen")
        return
    flood = f", {FLOOD_PCT:.0f}% at {clock(read['flood'])[:-4]}" if read["flood"] is not None else ""
    print(f"after the last drake {clock(read['start'])[:-4]}: Sartharion {read['health'][0][1]:.0f}%{flood}, "
          f"{os_common.outcome(trace)} {clock(end)[:-4]}, {(end - read['start']) / 1000:.0f} s; "
          + "; ".join(f"{label} {FLOOD_PCT:.0f}% {tally[phase, 'ms'] / 1000:.0f} s, he loses "
                      f"{tally[phase, 'lost'] / max(tally[phase, 'ms'], 1):.0f}k a second"
                      for phase, label in names if tally[phase, "ms"]))
    print(f"  melee on him {both('melee', 'him')}, on blazes {both('melee', 'blazes')}, on nobody "
          f"{both('melee', 'nobody')} (over / under {FLOOD_PCT:.0f}%); on him and in reach "
          + ", ".join(f"{100 * tally['reach', side, 'near'] / max(tally['reach', side, 'all'], 1):.0f}% {label}"
                      for side, label in (("still", "else"), ("turned", "in a right wave's 15 s"))
                      if tally["reach", side, "all"]))
    alive = {role: max(sum(tally[phase, role, "all"] for phase, _ in names), 1) for role in ("melee", "ranged")}
    print(f"  ranged on blazes {both('ranged', 'blazes')}, on him {both('ranged', 'him')}, on nobody "
          f"{both('ranged', 'nobody')}; threat brake held "
          + ", ".join(f"{role} {100 * tally[role, 'braked'] / held:.0f}%" for role, held in alive.items()))
    total = max(sum(read["victims"].values()), 1)
    on = ", ".join(f"{role} {100 * held / total:.0f}%" for role, held in read["victims"].most_common())
    print("  Lava Blazes: " + "; ".join(
        f"{label} {FLOOD_PCT:.0f}% {read['spawned'][phase]}, {tally[phase, 'up'] / max(tally[phase, 'ms'], 1):.1f} up"
        for phase, label in names if tally[phase, "ms"]) + f"; {read['most']} at most" + (f"; on {on}" if on else ""))
    hits = ", ".join(f"{name} {count}" for name, count in read["hits"].items() if count)
    print("  on the raid a second: " + "; ".join(
        f"{label} {FLOOD_PCT:.0f}% "
        + ", ".join(f"{name} {read['taken'][phase, name] / max(tally[phase, 'ms'], 1):.1f}k"
                    for name in ("Lava Strike", "blazes"))
        for phase, label in names if tally[phase, "ms"]) + f"; hits on melee: {hits or 'none'}")
    dead = collections.Counter(trace.role(guid) for _, guid in read["dead"])
    print(f"  dead after it: {len(read['dead'])}"
          + (" (" + ", ".join(f"{role} {count}" for role, count in dead.most_common()) + ")" if dead else ""))


def show_pile(trace: Trace) -> None:
    if not live(trace):
        return
    read = pile(trace)
    if read is None:
        print("off-tanks at the pile: the drakes never all died")
        return

    def median(values: list[float]) -> str:
        return f"{sorted(values)[len(values) // 2]:.0f}" if values else "-"

    print(f"off-tanks after the last drake {clock(read['start'])[:-4]}: anchors "
          + (", ".join(f"{value} {count}" for value, count in read["anchors"].most_common()) or "none"))
    for guid, label in read["tanks"].items():
        seen = read["seen"][guid]
        if not seen["ms"]:
            print(f"  {label} {trace.name(guid)}: never alive on the platform")
            continue
        print(f"  {label} {trace.name(guid)}: pile {median(read['gaps'][guid])} yd, him {median(read['reach'][guid])} yd "
              f"(medians); within {PILE_NEAR_YD:.0f} yd of the pile "
              f"{100 * seen['near'] / max(seen['paired'], 1):.0f}%, on a blaze {100 * seen['blaze'] / seen['ms']:.0f}%")
    total = max(sum(read["held"].values()), 1)
    print("  Lava Blazes on: " + (", ".join(f"{who} {100 * ms / total:.0f}%" for who, ms in read["held"].most_common()
                                            if ms) or "none"))
    crowd = read["crowd"]
    print(f"  Lava Blaze time with melee within {PILE_NEAR_YD:.0f} yd: 1+ {100 * crowd['one'] / max(crowd['all'], 1):.0f}%, "
          f"{PILE_CROWD}+ {100 * crowd['crowd'] / max(crowd['all'], 1):.0f}%")
    braked = read["braked"]
    print(f"  threat brake on an off-tank: {len(braked)}"
          + (", first " + ", ".join(f"{clock(on)} {trace.name(guid)}" for on, guid in braked[:3]) if braked else ""))
    tally = read["misdirections"]
    casts = ", ".join(f"{who} {count}" for (kind, who), count in tally.most_common() if kind == "cast")
    shots = ", ".join(f"{who} {count}" for (kind, who), count in tally.most_common() if kind == "shot")
    print(f"  Misdirection onto: {casts or 'none'}; its shots on: {shots or 'none'}")


def show_mtbreath(trace: Trace) -> None:
    if not live(trace):
        return
    breaths = tank_breaths(trace)
    if not breaths:
        print("Flame Breaths on the main tank: none")
        return
    kinds: dict[tuple, list[dict]] = collections.defaultdict(list)
    for row in breaths:
        kinds[row["shadron"], row["gift"], row["torment"]].append(row)
    print(f"Flame Breaths on {trace.name(main_tank(trace))}: {len(breaths)}")
    for (shadron, gift, torment), held in sorted(kinds.items(), key=lambda item: (not item[0][0], item[0][1:])):
        auras = [name for name, on in (("Gift", gift), ("Torment", torment)) if on]
        gross = sorted(row["gross"] for row in held)[len(held) // 2]
        took = sorted(row["took"] for row in held)[len(held) // 2]
        killed = sum(1 for row in held if row["killed"])
        spirit = sum(1 for row in held if row["spirit"])
        print(f"  Shadron {'up' if shadron else 'dead'}, {' and '.join(auras) or 'neither aura'}: {len(held)}, median "
              f"{gross / 1000:.0f}k before resist and absorb, {took / 1000:.0f}k through; under a button "
              f"{sum(1 for row in held if row['button'])}, Fire Resistance Aura {sum(1 for row in held if row['fire'])}"
              + (f", Guardian Spirit {spirit}" if spirit else "") + (f", {killed} killed him" if killed else ""))
    covered = ", ".join(f"{trace.spell(spell)} {clock(start)[:-4]} {count}"
                        for start, spell, count in button_breaths(trace))
    print("  breaths each button covered: " + (covered or "no button"))
    calls = collections.Counter(value for spans in os_common.values_by_bot(trace, GUARDIAN_SPIRIT_KEY).values()
                                for value, _, _ in spans)
    if calls:
        print("  Guardian Spirit calls: " + ", ".join(f"{value} {count}" for value, count in calls.most_common()))
    keep = spirit_keep(trace)
    if keep["keep"] or keep["offtank"] or keep["casts"]:
        def firsts(times: list[int]) -> str:
            return f"{len(times)}" + (f", first {clock(times[0])[:-4]}" if times else "")

        def cast(when: int, health: float | None, saved: bool) -> str:
            at = f" at {health:.0f}%" if health is not None else ""
            return f"{clock(when)[:-4]}{at} {'saved him' if saved else 'no save'}"

        print(f"  Guardian Spirit keep: held the class node {firsts(keep['keep'])}; let it go to the off-tank "
              f"{firsts(keep['offtank'])}; cast on the off-tank "
              + (", ".join(cast(*row) for row in zip(keep["casts"], keep["health"], keep["saved"])) or "never"))


def show_bothbreaths(trace: Trace) -> None:
    if not live(trace):
        return
    breaths = breath_cover(trace)
    if not breaths:
        print("Flame Breaths on the main tank under both auras: none")
        return
    print(f"Flame Breaths on {trace.name(main_tank(trace))} under both auras: {len(breaths)}")
    for row in breaths:
        wave = f"{row['wave']} wave {row['age'] / 1000:.0f} s in" if row["age"] is not None else "no wave"
        healer = ("no healer on the platform" if row["healer"] is None
                  else f"nearest healer {trace.name(row['healer'])} {row['distance']:.0f} yd")
        cover = [name for name, on in (("a button", row["button"]), ("Fire Resistance Aura", row["fire"]),
                                       ("Guardian Spirit", row["spirit"])) if on]
        casting = ", ".join(f"{trace.name(priest)} casting {trace.spell(spell)}"
                            for priest, spell in row["casting"].items() if spell)
        print(f"  {clock(row['t'])[:-4]} {wave}, {healer}, under {' and '.join(cover) or 'nothing'}, "
              f"{row['gross'] / 1000:.0f}k before resist and absorb, {row['took'] / 1000:.0f}k through"
              + (", killed him" if row["killed"] else "") + (f"; {casting}" if casting else ""))


def after_shares(tallies: list[collections.Counter]) -> str:
    total = sum(tallies, collections.Counter())
    phases = [phase for phase in ("before", "flood") if total[phase, "ms"]]

    def both(kind, whole) -> str:
        return " / ".join(f"{100 * total[(phase, *kind)] / max(whole(phase), 1):.0f}%" for phase in phases)

    def alive(phase: str) -> int:
        return total[phase, "all"]

    def blazes(phase: str) -> int:
        return sum(held for key, held in total.items() if key[:2] == (phase, "held"))

    holders = sorted({key[2] for key, held in total.items() if key[1] == "held" and held})
    return (f"ranged on him {both(('him',), alive)}, on a loose blaze {both(('loose',), alive)}, on another blaze "
            f"{both(('blaze',), alive)}; blazes on " + (", ".join(
                f"{role} {both(('held', role), blazes)}" for role in holders) or "nobody")
            + f"; one loose {both(('loose_ms',), lambda phase: total[phase, 'ms'])} of the time "
              f"(over / under {FLOOD_PCT:.0f}%)")


def show_finishes(trace: Trace) -> None:
    if not live(trace):
        return
    read = finishes(trace)
    print(f"{read['out']} {clock(read['kill'])[:-4]}, composition {read['composition']}")
    for stint in read["stints"]:
        shadron = stint["entry"] == SHADRON_ENTRY
        fell = f"dead {(stint['dead'] - stint['t']) / 1000:.1f} s later" if stint["dead"] is not None else "never dead"
        lowest = f"{stint['lowest']:.0f}%" if stint["lowest"] is not None else "-"
        print(f"  {'Shadron at Gift' if shadron else 'Vesperon at Torment'} {clock(stint['t'])}: {stint['hp']:.0f}%, "
              + (f"trip taken by {stint['entered']}" if stint["entered"] else "trip skipped")
              + (" (called to finish him)" if stint["kept_out"] else "")
              + f", {fell}; {'Gift' if shadron else 'Torment'} {(stint['end'] - stint['t']) / 1000:.1f} s, main tank's "
              f"lowest {lowest}" + (f", dead under it {clock(stint['buried'])}" if stint["buried"] is not None else ""))
    print(f"  realm entries with no living drake's acolyte up {read['nobody']}, longest stay without one "
          f"{read['linger'] / 1000:.1f} s")
    if read["after"] is None:
        print("  the drakes never all died")
        return
    print(f"  after the drakes {(read['kill'] - read['start']) / 1000:.0f} s: {after_shares([read['after']])}; dead "
          f"{len(read['dead'])}, {sum(blaze for _, blaze in read['dead'])} to a blaze")


def show_across_openings(pulls: list[dict]) -> None:
    starts = [read["pull"] for read in pulls]
    free = [start["free"] for start in starts if start["free"] is not None]
    held = (f"damage dealers held until {statistics.median(free) / 1000:.1f} s ({max(free) / 1000:.1f}), past "
            f"{PULL_HELD_LATE_MS // 1000} s in {sum(1 for end in free if end > PULL_HELD_LATE_MS)}" if free
            else "no damage dealer held")
    print(f"  pull: no Misdirection on the main tank in {sum(1 for start in starts if not start['misdirected'])}; he off "
          f"the main tank over {PULL_AWAY_MS // 1000} s before 0:{PULL_FALLBACK_MS // 1000} in "
          f"{sum(1 for start in starts if start['away'] > PULL_AWAY_MS)}, longest "
          f"{max(start['away'] for start in starts) / 1000:.1f} s; {held}")
    print(f"  Flame Breaths on the raid that killed: {sum(len(read['breaths']) for read in pulls)} in "
          f"{sum(1 for read in pulls if read['breaths'])} pull(s), {sum(sum(read['breaths']) for read in pulls)} dead")


def show_across_landings(pulls: list[dict]) -> None:
    def spread(values: list[int | None]) -> str:
        known = [value / 1000 for value in values if value is not None]
        return f"{statistics.median(known):.1f} s ({max(known):.1f})" if known else "never"

    for name in DRAKE_NAMES.values():
        landed = [landing for read in pulls for landing in read["landings"] if landing["name"] == name]
        if not landed:
            continue
        braked = [spent for landing in landed for spent in landing["braked"].values()]
        brake = f"{len(braked) / len(landed):.1f} braked a landing, {spread(braked)} each" if braked else "nobody braked"
        print(f"  {name}, {len(landed)} landing(s): 80% after {spread([landing['to80'] for landing in landed])}, dead after "
              f"{spread([landing['life'] for landing in landed])}; {sum(len(landing['killed']) for landing in landed)} dead "
              f"to it in {LANDING_DEATH_MS // 1000} s in {sum(1 for landing in landed if landing['killed'])}; {brake}; on "
              f"the main tank over 1 s in {sum(1 for landing in landed if landing['on_main'] > LOOSE_MIN_MS)}")
    print(f"  redirects on the main tank with a drake still alive {sum(read['redirects'] for read in pulls)} in "
          f"{sum(1 for read in pulls if read['redirects'])} pull(s)")


def show_across(reads: list[dict]) -> None:
    median = statistics.median
    for group in sorted({read["composition"] for read in reads}) + ["all"]:
        pulls = [read for read in reads if group in ("all", read["composition"])]
        kills = [read["kill"] for read in pulls if read["out"] == "kill"]
        times = (f" {clock(int(median(kills)))[:-4]} ({clock(min(kills))[:-4]}-{clock(max(kills))[:-4]})" if kills else "")
        print(f"{group}: {len(pulls)} pull(s), {len(kills)} kill(s){times}")
        for entry, name, aura in ((SHADRON_ENTRY, "Shadron", "Gift"), (VESPERON_ENTRY, "Vesperon", "Torment")):
            stints = [stint for read in pulls for stint in read["stints"] if stint["entry"] == entry]
            if not stints:
                continue
            health = [stint["hp"] for stint in stints]
            taken = sum(1 for stint in stints if stint["entered"])
            fell = [(stint["dead"] - stint["t"]) / 1000 for stint in stints if stint["dead"] is not None]
            held = [(stint["end"] - stint["t"]) / 1000 for stint in stints]
            lowest = [stint["lowest"] for stint in stints if stint["lowest"] is not None]
            line = (f"  {name}, {len(stints)} {aura}(s): {median(health):.0f}% ({min(health):.0f}-{max(health):.0f}), "
                    f"trips taken {taken}, skipped {len(stints) - taken}")
            if fell:
                line += f"; dead {median(fell):.1f} s later ({min(fell):.1f}-{max(fell):.1f})"
            line += f"; {aura} {median(held):.1f} s ({min(held):.1f}-{max(held):.1f})"
            if lowest:
                line += f", main tank's lowest {median(lowest):.0f}% ({min(lowest):.0f}%)"
            print(line + f", dead under it in {sum(1 for stint in stints if stint['buried'] is not None)}")
        for pair in zip(DRAKE_NAMES.values(), list(DRAKE_NAMES.values())[1:]):
            both = [read["overlaps"][pair] for read in pulls if pair in read["overlaps"]]
            if both:
                print(f"  {pair[0]} and {pair[1]} alive together in {sum(1 for held in both if held > 0)} of {len(both)}, "
                      f"over {OVERLAP_MS // 1000} s in {sum(1 for held in both if held > OVERLAP_MS)}, longest "
                      f"{max(max(both), 0) / 1000:.1f} s; median {-median(both) / 1000:.1f} s from the first's death to "
                      f"the second's first damage")
        show_across_openings(pulls)
        show_across_landings(pulls)
        print(f"  realm entries with no living drake's acolyte up {sum(read['nobody'] for read in pulls)}, longest stay "
              f"without one {max(read['linger'] for read in pulls) / 1000:.1f} s")
        after = [read for read in pulls if read["after"] is not None]
        if after:
            dead = [blaze for read in after for _, blaze in read["dead"]]
            print(f"  after the drakes {median([read['kill'] - read['start'] for read in after]) / 1000:.0f} s: "
                  f"{after_shares([read['after'] for read in after])}; dead {len(dead)} in "
                  f"{sum(1 for read in after if read['dead'])} pull(s), {sum(dead)} to a blaze")


def show_acolytes(trace: Trace) -> None:
    if not live(trace):
        return
    read = shadron_acolytes(trace)
    if read is None:
        print("Shadron's acolytes: none")
        return
    start, end = read["first"]
    done = f", the raid stops entering for them {clock(read['done'])[:-4]}" if read["done"] is not None else ""
    dead = f"dead {clock(read['dead'])[:-4]}" if read["dead"] is not None else "alive at the end"
    print(f"Shadron's first acolyte {clock(start)[:-4]}-{clock(end)[:-4]}, he at {read['left']:.0f}%{done}; "
          + "".join(f"{pct:.0f}% at Vesperon's {clock(when)[:-4]}, " for when, pct in read["at"]) + dead)
    print(f"  until {clock(read['until'])[:-4]} (Shadron or the main tank dead): Gift {read['gift'] / 1000:.0f} s, Torment "
          f"{read['torment'] / 1000:.0f} s, both {read['both'] / 1000:.0f} s")
    if not read["later"]:
        return
    total = max(sum(read["on"].values()), 1)
    share = ", ".join(f"{kind} {100 * held / total:.0f}%" for kind, held in read["on"].most_common())
    print(f"  later acolytes of his up {sum(off - on for on, off in read['later']) / 1000:.0f} s, squad bots inside for one "
          f"alone {read['alone'] / 1000:.0f} s; no damage dealer shifted {read['spent'] / 1000:.0f} s, the drakes lose "
          f"{read['lost'] / max(read['spent'], 1):.1f}k a second" + (f", the one kept out on {share}" if share else ""))


def show_trips(trace: Trace) -> None:
    if not live(trace):
        return
    trips = vesperon_trips(trace)
    killed = sum(1 for trip in trips if trip["hp"] < TRIP_KILLED_PCT)
    lost = sum(len(trip["dead"]) for trip in trips)
    print(f"Vesperon's acolytes: {len(trips)}" + (f", {killed} killed, {lost} dead in the realm" if trips else ""))
    for trip in trips:
        waits = ", ".join(f"+{max(wait, 0) / 1000:.0f}" for wait in trip["entries"])
        dead = ", ".join(f"{trace.name(guid)} ({trace.role(guid)}) {clock(when)[:-4]} at {pct:.0f}%"
                         + (", left wave" if shut else "") for when, guid, pct, shut in trip["dead"])
        print(f"  {clock(trip['t'])[:-4]} {(trip['end'] - trip['t']) / 1000:.0f} s, {trip['hp']:.0f}% left; alive "
              f"{trip['dealers']} damage dealers, {trip['healers']} healer(s); entered {waits or 'nobody'} s, "
              f"{trip['visits']} visits" + (f"; dead: {dead}" if dead else "")
              + (f"; main tank dead {clock(trip['tank'])[:-4]}" if trip["tank"] is not None else ""))
    read = realm_hits(trace)
    for role, spent in sorted(read["spent"].items()):
        kinds = sorted(((kind, amount) for (hit, kind), amount in read["hits"].items() if hit == role),
                       key=lambda item: -item[1])
        if spent:
            print(f"  {role} in there {spent / 1000:.0f} s: " + ", ".join(f"{kind} {amount / spent:.1f}k a second"
                                                                         for kind, amount in kinds))
    healers = read["healers"]
    print(f"  Torment on a healer's own damage: {healers['inside']} inside, {healers['outside']} outside, "
          f"{healers['dealt'] // 1000}k")


def show_exits(trace: Trace) -> None:
    if not live(trace):
        return
    calls = os_common.values_by_bot(trace, REALM_KEY)

    def callers(value: str) -> int:
        return sum(1 for spans in calls.values() if any(held == value for held, _, _ in spans))

    short = os_common.latch_first(trace, SQUAD_SHORT_KEY)
    print("squad short: " + (f"from {clock(short)}" if short is not None else "never")
          + f"; kept out of Vesperon's acolyte {callers('short')} bot(s), gave up inside {callers('giveup')}")
    holds = ", ".join(f"{clock(start)[:-4]}-{clock(end)[:-4]}" for start, end in shadron_holds(trace))
    print(f"Shadron finished before Vesperon's acolyte: {holds or 'never'}; held out {callers('shadron')} bot(s)")
    found = realm_deaths(trace)
    print(f"realm deaths: {len(found)}; under the leave line first {sum(1 for row in found if row['under'])}, "
          f"called out {sum(1 for row in found if row['retreat'] is not None)}, under a left wave "
          f"{sum(1 for row in found if row['wave'] is not None)} ({sum(1 for row in found if row['outrun'])} could "
          f"outrun it), squad short {sum(1 for row in found if row['short'])}")
    for row in found:
        under = f"under the line {clock(row['under'][0])} {row['under'][1]:.0f} yd out" if row["under"] else "never under the line"
        called = f", called out {clock(row['retreat'])}" if row["retreat"] is not None else ""
        acolyte = f"; acolyte {row['acolyte']:.0f}%" if row["acolyte"] is not None else ""
        wave = ""
        if row["wave"] is not None:
            wave = f"; left wave {clock(row['wave'])}, " + (f"outrun from {clock(row['outrun'])}" if row["outrun"] else "no outrun")
        print(f"  {clock(row['t'])} {trace.name(row['g'])} ({trace.role(row['g'])}): {under}{called}{acolyte}{wave}"
              + ("; squad short" if row["short"] else ""))


def show_pull(trace: Trace) -> None:
    if not live(trace):
        return
    read = pull_start(trace)
    held = (f"{read['held']} hold(s) on damage dealers, the last until {clock(read['free'])}" if read["held"]
            else "no damage dealer held")
    print(f"pull: {read['misdirected']} Misdirection(s) on the main tank, he off the main tank {read['away'] / 1000:.1f} s "
          f"before 0:{PULL_FALLBACK_MS // 1000}, {held}, {read['stepped']} stepped out of his front")


def show_landings(trace: Trace) -> None:
    if not live(trace):
        return
    found = landing_fates(trace)
    off = off_tank(trace)
    for landing in found:
        if landing["first"] == off:
            held = "on the off-tank at once"
        else:
            held = f"on {trace.name(landing['first'])} ({trace.role(landing['first'])}) first, " + (
                f"the off-tank held it {(landing['held'] - landing['t']) / 1000:.1f} s later"
                if landing["held"] is not None else "the off-tank never held it")
        far = f", {landing['far']:.0f} yd off" if landing["far"] is not None else ""
        hits = ", ".join(f"{trace.name(guid)} {dealt // 1000}k" for _, guid, dealt in landing["hits"])
        print(f"{trace.name(landing['drake'])} lands {clock(landing['t'])[:-4]}, off-tank{far}: {held}; hits on others in "
              f"{LANDING_LOOK_MS // 1000} s: {hits or 'none'}")
        killed = ", ".join(f"{trace.name(guid)} ({trace.role(guid)}) at {wait / 1000:.1f} s" for wait, guid in landing["killed"])
        to80 = f"80% after {landing['to80'] / 1000:.1f} s" if landing["to80"] is not None else "never under 80%"
        life = f"dead after {landing['life'] / 1000:.1f} s" if landing["life"] is not None else "never dead"
        braked = landing["braked"]
        brake = (f"{len(braked)} braked on it, {sum(braked.values()) / 1000:.1f} s in all, longest "
                 f"{max(braked.values()) / 1000:.1f} s" if braked else "nobody braked on it")
        print(f"  {to80}, {life}; dead to it in {LANDING_DEATH_MS // 1000} s: {killed or 'nobody'}; {brake}; on the main "
              f"tank {landing['on_main'] / 1000:.1f} s")
    if not found:
        print("landings: none")
    hauls = ", ".join(f"{clock(start)[:-4]}-{clock(end)[:-4]}" for start, end in latch_held(trace, HAUL_KEY))
    print(f"drake hauled out of his front: {hauls or 'never'}; redirects on the main tank with a drake still alive: "
          f"{len(drake_redirects(trace))}")
    waits = tenebron_waits(trace)
    print("squad waited for Tenebron: " + (", ".join(
        f"{clock(start)[:-4]}-{clock(end)[:-4]}" for start, end in waits) or "never"))


def show_whelps(trace: Trace) -> None:
    if not live(trace):
        return
    read = whelps(trace)
    if not read["seen"]:
        print("Twilight Whelps: none")
        return
    total = max(sum(read["spent"].values()), 1)
    share = ", ".join(f"{name} {100 * held / total:.0f}%" for name, held in read["spent"].most_common())
    dealt = ", ".join(f"{name} {amount // 1000}k" for name, amount in read["dealt"].most_common() if amount)
    dead = ", ".join(f"{trace.name(guid)} ({kind}) {clock(when)[:-4]}" for when, guid, kind in read["dead"])
    start = min(first for first, _ in read["seen"].values())
    print(f"Twilight Whelps: {len(read['seen'])}, from {clock(start)[:-4]}, alive "
          f"{sum(last - first for first, last in read['seen'].values()) / 1000 / len(read['seen']):.0f} s each; on {share}")
    print(f"  dealt: {dealt or 'nothing'}; dead to them: {dead or 'nobody'}")


def show_tankheal(trace: Trace) -> None:
    if not live(trace):
        return
    tank = main_tank(trace)
    if tank is None:
        print(f"main tank: no {CORRIDOR_KEY} note reading tank")
        return
    deaths = tank_deaths(trace)
    split = sum(1 for _, wave, _, _ in deaths if wave)
    print(f"main tank {trace.name(tank)}: {len(deaths)} death(s), {split} inside a wave")
    for when, wave, healer, distance in deaths:
        if healer is None:
            reach = "no healer on the platform"
        else:
            reach = f"nearest healer {trace.name(healer)} {distance:.0f} yd"
            if distance > HEAL_RANGE:
                reach += " (out of range)"
        print(f"  {clock(when)} {wave + ' wave' if wave else 'no wave'}, {reach}")


def show_wavecover(trace: Trace) -> None:
    if not live(trace):
        return
    tank = main_tank(trace)
    if tank is None:
        print(f"wave cover: no {CORRIDOR_KEY} note reading tank")
        return
    waves = wave_cover(trace)
    if not waves:
        print("wave cover: no wave with the main tank alive")
        return
    sides = []
    for side in ("left", "right"):
        mine = [wave for wave in waves if wave["side"] == side]
        if mine:
            healed = sum(1 for wave in mine if wave["healers"] > 0)
            buttons = sum(1 for wave in mine if wave["button"])
            sides.append(f"{side} {len(mine)}, a healer in range throughout {healed}, a button up {buttons}")
    print(f"wave cover, main tank {trace.name(tank)}: " + "; ".join(sides))
    bare = [wave for wave in waves if not wave["healers"] and not wave["button"]]
    fatal = [wave for wave in bare if wave["died"] is not None]
    others = [wave for wave in bare if wave["died"] is None][:max(UNCOVERED_LISTED - len(fatal), 0)]
    for wave in sorted(fatal + others, key=lambda wave: wave["t"]):
        died = f", he died {clock(wave['died'])}" if wave["died"] is not None else ""
        print(f"  {clock(wave['t'])} {wave['side']}: no healer in range, no button up{died}")
    if len(bare) > len(fatal) + len(others):
        print(f"  +{len(bare) - len(fatal) - len(others)} more uncovered")


def show_wavehots(trace: Trace) -> None:
    if not live(trace):
        return
    waves = wave_hots(trace)
    if not waves:
        print("wave HoTs: no right wave with the main tank up")
        return
    count = len(waves)
    mean = {key: sum(wave[key] for wave in waves) / count / 1000 for key in ("hots", "beacon", "rest", "taken")}
    print(f"right waves with the main tank up: {count}, he died in {sum(1 for wave in waves if wave['died'] is not None)}; "
          f"{sum(len(wave['kinds']) for wave in waves) / count:.1f} of {len(HOT_KINDS)} HoT and shield kinds ticking on him; "
          f"per wave {mean['hots']:.0f}k from them, {mean['beacon']:.0f}k Beacon, {mean['rest']:.0f}k the rest, "
          f"{mean['taken']:.0f}k taken")
    print(f"  {WAVE_HOT_BASELINE}")
    for kind in HOTS_LISTED:
        casters = collections.Counter(caster for wave in waves for caster in wave["casters"][kind])
        ticked = sum(1 for wave in waves if wave["casters"][kind])
        by = ", ".join(f"{trace.name(caster)} {held}" for caster, held in casters.most_common())
        print(f"  {kind} in {100 * ticked / count:.0f}%" + (f" ({by})" if by else ""))
    casts = wave_hot_casts(trace)
    by_kind = collections.Counter(kind or "unmatched" for _, _, kind in casts)
    print(f"  cast for a wave: {len(casts)}" + (": " if casts else "")
          + ", ".join(f"{kind} {held}" for kind, held in by_kind.most_common()))
    mana = healer_mana(trace, [wave["t"] for wave in waves])
    print("  lowest mana at a right wave: " + ", ".join(
        f"{trace.name(guid)} {low:.0f}%" for guid, low in sorted(mana.items(), key=lambda row: row[1])))
    for wave in waves:
        if wave["died"] is not None:
            print(f"  {clock(wave['t'])} he died {clock(wave['died'])}: {', '.join(wave['kinds']) or 'nothing'} ticking, "
                  f"{wave['hots'] / 1000:.0f}k from them, {wave['beacon'] / 1000:.0f}k Beacon, "
                  f"{wave['rest'] / 1000:.0f}k the rest, {wave['taken'] / 1000:.0f}k taken")
    os_common.show_tally(trace, WAVE_HOT_KEY, "wave HoT gates")


def show_drakebreath(trace: Trace) -> None:
    if not live(trace):
        return
    casts = drake_breaths(trace)
    if not casts:
        print("Shadow Breath on the raid: never")
        return
    print(f"Shadow Breath on the raid: {len(casts)} cast(s), {sum(len(cast['raid']) for cast in casts)} hit(s), "
          f"{sum(cast['killed'] for cast in casts)} killed")
    for cast in casts:
        tank = f"off-tank on '{cast['anchor']}'" if cast["anchor"] else "no off-tank anchor"
        print(f"  {clock(cast['t'])} {trace.name(cast['drake'])}, {tank}{' (hit too)' if cast['on_tank'] else ''}: "
              f"{len(cast['raid'])} hit, {cast['killed']} killed")


def show_flamebreath(trace: Trace) -> None:
    if not live(trace):
        return
    tank = main_tank(trace)
    holds = brake_holds(trace)
    braked = len({guid for _, guid in holds})
    brake = (f"; threat brake held {braked} bot(s), first {clock(holds[0][0])} {trace.name(holds[0][1])}"
             if holds else "; threat brake never held")
    casts = flame_breaths(trace)
    if not casts:
        print("Flame Breath off the main tank: never" + brake)
        return
    print(f"Flame Breath off the main tank: {len(casts)} cast(s), {sum(len(cast['raid']) for cast in casts)} hit(s), "
          f"{sum(cast['killed'] for cast in casts)} killed" + brake)
    shown = [cast for cast in casts if cast["killed"] or cast["on"] != tank]
    for cast in shown[:FLAME_BREATHS_LISTED]:
        on = "on the main tank" if cast["on"] == tank else (
            f"on {trace.name(cast['on'])} ({trace.role(cast['on'])})" if cast["on"] else "on nobody")
        behind = f", {cast['behind']} of them on a drake" if cast["behind"] else ""
        print(f"  {clock(cast['t'])} {on}: {len(cast['raid'])} hit, {cast['killed']} killed{behind}")
    if len(shown) > FLAME_BREATHS_LISTED:
        print(f"  +{len(shown) - FLAME_BREATHS_LISTED} more")


def show_loose(trace: Trace) -> None:
    if not live(trace):
        return
    spans = loose_spans(trace)
    label = "Sartharion off the main tank"
    if not spans:
        print(f"{label}: never" if sartharion_guid(trace) else f"{label}: no unit row for him")
        return
    print(f"{label}: {len(spans)} stretch(es) of {LOOSE_MIN_MS // 1000} s or more, "
          f"{sum(end - start for start, end, _ in spans) / 1000:.0f} s in all")
    fallen = [death for death in combat_deaths(trace) if trace.role(death.get("g")) == "tank"]
    for start, end, victims in spans:
        before = [death for death in fallen if 0 <= start - death["t"] <= TANK_DEATH_LEAD_MS]
        cause = f" after {trace.name(before[-1]['g'])} died at {clock(before[-1]['t'])}" if before else ""
        named = ", ".join(trace.name(victim) for victim in victims[:NAMED_VICTIMS])
        more = f" +{len(victims) - NAMED_VICTIMS}" if len(victims) > NAMED_VICTIMS else ""
        print(f"  {clock(start)}-{clock(end)}{cause}: {named or 'nobody'}{more}")


def show_deaths(trace: Trace) -> None:
    if live(trace):
        os_common.show_deaths(trace)


def ahead_span(trace: Trace) -> tuple[int, int] | None:
    if not live(trace):
        return None
    ends = trace.of("end")
    return 0, ends[-1]["t"] if ends else trace.records[-1].get("t", 0)


def his_blow(trace: Trace, rec: dict) -> bool:
    return rec.get("s") == sartharion_guid(trace)


def his_burst(trace: Trace, death: dict) -> bool:
    return 2 * sum(rec["a"] for rec in death["hits"] if his_blow(trace, rec)) >= death["damage"]


def ahead_own(trace: Trace, row: dict) -> dict:
    """The health each Flame Breath left a tank and, in percent, how much of its forecast (`BREATH_HIT_KEY`) it took."""
    tanks = {guid for guid, role in trace.roles.items() if role == "tank"}
    told = collections.defaultdict(list)
    for rec in notes(trace, BREATH_HIT_KEY):
        if str(rec.get("txt", "")).isdigit():
            told[rec.get("g")].append((rec["t"], int(rec["txt"])))
    left, share = [], []
    for rec in trace.of("dmg"):
        if rec.get("sp") not in SPELL_FLAME_BREATH or rec.get("d") not in tanks or not 0 <= rec["t"] < row["ms"]:
            continue
        health = health_left(trace, rec)
        if health is not None:
            left.append(health)
        sizes = [size for when, size in told[rec["d"]] if rec["t"] - FLAME_BREATH_CAST_MS <= when <= rec["t"]]
        if sizes:
            share.append(100 * (rec.get("a", 0) + rec.get("ab", 0)) / sizes[-1])
    return {"breath_left": left, "breath_share": share}


def ahead_own_lines(rows: list[dict]) -> list[str]:
    share = [value for row in rows for value in row["breath_share"]]
    lines = [f"health a Flame Breath left a tank: {left_text([value for row in rows for value in row['breath_left']])}; "
             f"{AHEAD_WAS['left']}"]
    if share:
        lines.append(f"a Flame Breath took a median {statistics.median(share):.0f}% of its forecast, at most "
                     f"{max(share):.0f}%, over it {sum(value > 100 for value in share)} of {len(share)}; aim none over")
    return lines


FLAME_BREATH_CAST_MS = 2500
BREATH_HIT_KEY = "sartharion.breathhit"
AHEAD_WAS = {"bursts": "was none in 30, aim none",
             "kills": "was 30 of 30, back out under 28",
             "under": "was 36%, aim 45% at least",
             "mana": "was 73%, 65% and 58%, back out under 50% at +180 s",
             "lost": "was none, back out over 0.50 a pull",
             "left": "was lowest tenth 39%, lowest 6%, 26 of 691 under 25%"}
AHEAD = Judge(slug="sartharion", title="HEALS AHEAD", pulls=r"615_\d+_sartharion_\d+\.ndjson",
              blows="his hits of 8k or more on a tank", span=ahead_span, blow=his_blow, burst=his_burst,
              marks=(60, 120, 180), was=AHEAD_WAS, own=ahead_own, lines=ahead_own_lines)


def ahead_row(trace: Trace) -> dict | None:
    return judged_row(trace, AHEAD)


def show_ahead(trace: Trace) -> None:
    if live(trace):
        show_judged(trace, AHEAD)


SECTIONS = (
    ("waves", "tsunami waves by side, how many bots each pattern could reach", show_waves),
    ("corridor", "the profile and hold each bot was sorted into", show_corridor),
    ("drag", "the main tank's south drag, when it latched, how Sartharion stood after it, how long he stood off his place, "
     "who got the pull's Tricks and Misdirections", show_drag),
    ("offtank", "which drake set the off-tank's anchor, spot, corridor, landing or chase", show_offtank),
    ("drakes", "every stretch a landed drake spent off every tank or on the second off-tank, the off-tank's chases and "
     "taunts", show_drakes),
    ("realm", "the portal squad and why each member entered or stayed out", show_realm),
    ("targets", "where the resolver sent the damage dealers, by branch", show_targets),
    ("windows", "the burst and Heroism latches, the main tank's windows and their buttons, the opener's holds",
     show_windows),
    ("overlap", "each drake's first damage and death, and how long two of them were alive at once", show_overlap),
    ("defensives", "the tanks' buttons, each main tank button and its wave, his locks, calls to a human tank",
     show_defensives),
    ("beacon", "whose Beacon of Light sat on the main tank while he lived, what it copied onto him", show_beacon),
    ("portal", "realm visits, bots left shifted after the exit call, walks that never got in", show_portal),
    ("platform", "each realm trip with the healers it left out and the deaths meanwhile, its share of the fight, the "
     "acolytes and which of two died first, what the damage dealer kept out hit, adds on the healers, who was left at the "
     "end", show_platform),
    ("pace", "each drake's health and death, Tenebron's at the first acolyte, the damage a second on them with the damage "
     "dealers out and in, melee out of reach and under a wave, late entries, the dead and retreats in the realm, Flame "
     "Breath under both auras", show_pace),
    ("reach", "melee in a landed drake's reach and why out of it, the fissure dodges that crossed their fissure, the "
     "damage dealers' realm exits and re-engages", show_reach),
    ("stretch", "from the last drake's death: his health and pace, what melee and ranged were on, melee in reach, the "
     "Lava Blazes, what hit the raid, the dead", show_stretch),
    ("pile", "from the last drake's death: each off-tank against the melee pile and him, who held the Lava Blazes, the "
     "off-tanks' threat brake, the Misdirections and the shots they moved", show_pile),
    ("finishes", "the kill and its composition, each Gift and Torment with his health, the trip taken or skipped, the "
     "seconds to his death and the main tank's lowest under it, entries for nobody, and after the drakes what the ranged "
     "were on and who held the blazes", show_finishes),
    ("mtbreath", "Flame Breaths on the main tank by the auras up, under a button, Fire Resistance Aura or Guardian Spirit, "
     "the breaths each button covered, the Guardian Spirit calls and the keep's hold or yield to the off-tank",
     show_mtbreath),
    ("bothbreaths", "each Flame Breath on the main tank under both auras: the wave, the nearest healer, what covered him, "
     "what came through, what the Guardian Spirit priest was casting", show_bothbreaths),
    ("acolytes", "Shadron's first acolyte and his later ones: his health, the seconds of Gift, Torment and both, the squad "
     "shifted for a later one alone, what the drakes lose meanwhile", show_acolytes),
    ("trips", "each acolyte of Vesperon's: the squad alive, who entered when, the visits, the dead in the realm, what hit the "
     "squad there, Torment on the healers", show_trips),
    ("exits", "each death in the realm: when the bot fell under the leave line and was called out, the acolyte, a left "
     "wave and whether it could outrun it, the squad short; the bots kept out or giving up for a short squad, and held "
     "out to finish Shadron", show_exits),
    ("pull", "the first 20 s: the Misdirections on the main tank, how long he was on somebody else, the damage dealers held",
     show_pull),
    ("landings", "each drake's touchdown, who it was on and when the off-tank held it, its time to 80% and to its death, who "
     "it killed first, the threat brake on it, the squad's wait for Tenebron", show_landings),
    ("whelps", "the Twilight Whelps: who they were on, what they dealt, the dead", show_whelps),
    ("ahead", "the heals timed before his hits and the instants on a tank they would kill, how the forecast read his "
     "breath and what it left; with --window <reports or traces> the same over a set of pulls", show_ahead),
    ("tankheal", "each main tank death, the wave live at it and the nearest platform healer", show_tankheal),
    ("wavecover", "per wave side, whether a healer stayed in range of the main tank or a button was up",
     show_wavecover),
    ("wavehots", "per right wave, the HoT kinds ticking on the main tank, their casters and healing, the healers' mana",
     show_wavehots),
    ("drakebreath", "every Shadow Breath that hit someone besides the off-tank", show_drakebreath),
    ("flamebreath", "every Flame Breath on the raid while the main tank lived, who he was on, the threat brake",
     show_flamebreath),
    ("loose", "every stretch Sartharion spent off the main tank, and the tank death before it", show_loose),
    ("deaths", "every death with its killer", show_deaths),
)


def across(paths: list[pathlib.Path]) -> int:
    reads = []
    for path in paths:
        trace = open_trace(path)
        if trace is None:
            return 1
        if live(trace):
            reads.append(finishes(trace))
    if not reads:
        print("no Sartharion pull among them")
        return 1
    show_across(reads)
    return 0


def main() -> int:
    if sys.argv[1:2] == ["--across"]:
        return across([pathlib.Path(name) for name in sys.argv[2:]])
    if "--window" in sys.argv:
        return judged_window(AHEAD, ahead_row, sys.argv[1:])
    return run_sections(__doc__, SECTIONS, show_banner,
                        ("windows", "pull", "platform", "pace", "tankheal", "wavecover", "drakes", "drakebreath", "flamebreath", "loose", "deaths"))


if __name__ == "__main__":
    sys.exit(main())
