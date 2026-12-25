#!/usr/bin/env python3
"""Read a Lady Deathwhisper pull from a RaidObs trace: the barrier phase, picks, CC, kicks, dodges and tanks.

    lady_deathwhisper.py <file>              every section
    lady_deathwhisper.py <file> --phases     ldw.phase: 1 while Mana Barrier holds, 2 once it breaks
    lady_deathwhisper.py <file> --barrier    phase 1: the break, her mana drain with and without adds, picks by role
    lady_deathwhisper.py <file> --pickup     phase 2: each span with her off a tank, the ldw.pickup tank, her kills
    lady_deathwhisper.py <file> --targets    what the resolver had the bots on, by add kind
    lady_deathwhisper.py <file> --cc         each Dominate Mind, its ldw.cc caster, the CC chain and the time free
    lady_deathwhisper.py <file> --kicks      her Frostbolts and ldw.interrupter; the adherents' bolts, ldw.kick, blasts
    lady_deathwhisper.py <file> --dodges     ldw.dodge: who walked out of which hazard
    lady_deathwhisper.py <file> --defensives ldw.defensive: the tanks' buttons, and the human tank calls
    lady_deathwhisper.py <file> --brake      ldw.brake, ldw.addcap and ldw.fresh: the damage dealers that held fire
    lady_deathwhisper.py <file> --control    Cult Fanatics stunned on their tank, side Misdirections, Salvations
    lady_deathwhisper.py <file> --adds       each wave's pickup and tanks, the entrance Misdirection, losses, deaths
    lady_deathwhisper.py <file> --shades     each Vengeful Blast, its toll, and the cast that pinned the victim
    lady_deathwhisper.py <file> --kite       each ldw.kite span, the Deformed's melee on its tank, charges while kiting
    lady_deathwhisper.py <file> --cleave     Shadow Cleave hits on bystanders, and their ldw.cleave stand then
    lady_deathwhisper.py <file> --healers    healers within 40 yd of each tank holding adds or her, ldw.heal walks
    lady_deathwhisper.py <file> --platform   phase 1: ranged and healers on her platform, what took them off
    lady_deathwhisper.py <file> --guide      one line per video guide tactic: pass or FAIL against its rule, the value
    lady_deathwhisper.py <file> --backouts   one line per change of the video study: the number it is backed out on
    lady_deathwhisper.py <file> --cheats     this encounter's cheat uses

What the generic views miss here:

- **Phase 2 starts when the barrier breaks, not at 95% health.** The barrier tops her health up every
  second, so health stays full until her mana is gone; `ldw.phase` reads the aura, and the runner's
  boss health (`pull_progress`) her lowest mana until then, ranked behind any phase 2 health.
  `--barrier` reads her mana column: `from 99.9%` is a break with no drain before it, and the drain
  splits snapshot pairs by
  whether an add was alive in the earlier one. On heroic, in phase 1 ranged bots stay on her (`boss`),
  casters taking only a Reanimated or Deformed Fanatic and hunters only a Reanimated Adherent, so their
  pick shares show the rule held. While `ldw.push` reads `1` (her mana at 5% with an add up) nobody
  hits her: a bot with no add to take reads `push`.
- **The break wipes her threat, so phase 2 opens with her on whoever hits her first.** `--pickup` reads
  her rows' victim column from the break: each span of 1 s or more with her victim no tank (a row with
  no victim keeps the state before it), how long until she was on a tank and which, the `ldw.pickup`
  tank latched for it with its yards to her and the adds on it then, the non-tank deaths whose
  last hit was her melee swing inside the span, and the tank she came off with the time she was on it
  (the header counts the spans off a tank she was on under 6 s). `ldw.open` is `1` in phase 2 with a
  tank alive while she is on no tank, for at most 5 s from the break or from her leaving a tank, and
  for the first 3 s after she lands on a tank from no tank: every bot damage dealer holds fire on her
  then, and `ldw.openstop` counts a swing, shot or pet stopped on her for it.
- **`ldw.target` is the kind of unit picked, per bot.** Hunters take the adherents first, melee too once
  the barrier breaks (the fanatics while it holds), casters the fanatics; `boss` is her, `hold` her with
  fire held (build `f12edcb70` only: normal, a platform bot with no add in reach), `pickup` her for the
  tank going to take her, `loose`, `threat` and `held` a tank's add, `entrance` and `misdirect` the add a
  hunter Misdirects onto a tank, `skull` a player's mark, `spot` a melee
  spot interrupter's adherent and `risen` the Reanimated Adherent it took instead (heroic, its own adherent
  casting nothing), `shroud` the shrouded Empowered Adherent of its `ldw.shroudkick` duty, `open` a damage
  dealer with no add to take under `ldw.open`. Melee never take a Deformed Fanatic or one casting Dark
  Transformation (through `347e9b710` only while a tank held it).
- **A Dominate Mind victim takes no damage under Cyclone**, so the area-damage hold lifts once one lands.
  The CC column lists every control aura on the victim inside its 12 s with the offset it landed at,
  and `free` is the time inside the window with none: a second Cyclone can't start until the first
  fades, so an instant CC from another class is what keeps it short. `ldw.splashstop` counts a duty
  bot's Blade Flurry cancelled or Magma Totem pulled near an uncycloned victim.
- **`ldw.interrupter` is `1` only inside a Frostbolt cast**, for the one bot elected to kick; generic
  interrupts on her current target can beat it to the kick. `ldw.kick` names the adherent whose Deathchill
  Bolt (an Empowered Adherent's Deathchill Blast) a bot is to kick, `0` once the cast ends; `ldw.purge` the
  add whose Vampiric Might a bot is to purge or steal. `--kicks` counts the bolts up to the first tank
  death: on a tank, landed (a bolt hit from that adherent within the cast and 1.5 s after), kicked (a class
  interrupt cast on it inside the cast), under a duty, and kicked by the duty's holder. Its wasted kicks are
  class interrupts on her outside a Frostbolt or on an add outside a Deathchill Bolt or Blast (her Shadow
  Bolt has no interrupt flag, a fanatic no kickable cast, and Curse of Torpor is decursed), up to the same
  cut: each one is a kick on cooldown when a bolt comes. Its Deathchill Blast rows run the whole pull:
  each Blast with the adherent's last Shroud of the Occult cast before it (its 50k absorb may be gone by
  then: no trace records a creature's aura), landed or stopped, the kick inside the cast, and the
  `ldw.shroudkick` holder (the rogue or warrior sent to a shrouded Empowered Adherent to kick its next
  Blast) with its yards to the adherent in the snapshot before the cast.
- **`ldw.defensive` is the ladder's answer when a tank asked for a button**: the cast name, `covered`
  while one runs, `none` with nothing off cooldown. `ldw.brake` is `1` while a damage dealer holds fire
  at 90% of the top tank's threat.
- **`ldw.addcap` is `1` while the resolver skipped a fanatic** a tank holds because the bot sat at 90% of
  that tank's threat on it (80% to come back). `ldw.fresh` is `1` while it skipped a Cult Fanatic no
  tank has held yet, for up to 10 s from its first sighting, with a tank other than hers alive.
- **`--control` reads the fanatic jobs from their duty probes and casts**, over the whole pull: a Cult
  Fanatic counts as held while a tank is its victim. No trace records an aura on a creature, so a stun runs
  from a bot's stun cast on it for the spell's full duration (a finisher's at 5 combo points), halved for
  each stun before it in a chain where each lands within 18 s of the last one's end (immune from the
  fourth), cut at the fanatic's next swing. `ldw.stun` names the Cult Fanatic a melee bot or tank is to
  stun (a Deformed one also a warlock's Shadowfury or a hunter's Intimidation, logged without it as target,
  so each is credited to its holder's duty add or dropped), `ldw.mdside` the side tank a hunter is to
  Misdirect onto, `ldw.salv` the capped damage dealer a paladin is to Hand of Salvation; a duty counts as
  done when its holder cast on that unit inside it or 1 s after (the duty drops a tick after the stun
  lands). `ldw.capswap` is a melee bot leaving a fanatic it is capped on: `swap` onto another pick,
  `stop` with none. `ldw.share` names the tank owning a loose fanatic, keyed by the add, so the first
  value per add is the spare's or side tank's share.
- **`--adds` reads the add rows' victim column**, so it needs no probe; it lists the first 5 waves and 3 entrance
  adds (`--shades` the first 4 blasts). A wave is the adds first seen
  within 3 s of each other; an add's spawn is the entrance east of x -560, else the door on its side of
  her y. A wave lists each live tank's distance to the nearer door stand (in front of a side's middle door)
  when it spawned. A stand walk kept past the stand's end is a tank still walking to its `ldw.door` stand
  1 s or more after the stand went `none` (it lost or left its add), which holds its walk to a loose add;
  `released` counts the `ldw.release` notes that stopped one. An entrance add lists its tank
  (`ldw.entrance`) with the other live adds on each tank in the snapshot that first shows it, her tank
  left out from the break (the tank holding the fewest should own it, the nearer on a tie), the hunter on
  its Misdirection duty (`ldw.md`), the first Misdirection cast after it spawned and its first tank hold;
  a line above totals the pull's entrance adds by owner. A loss is a victim change from a tank to a non-tank while that tank
  lived; `hitting it` means the new victim had it targeted. Each fanatic loss also names the tank's own
  `ldw.target` at that moment (`threat` is a held Cult or Deformed Fanatic whose rival threat reached 95%
  of the tank's) and counts the takers whose `ldw.addcap` read 1 in the 6 s before: those pulled it past
  their cap with DoTs, splash or a spell in flight. Losses and deaths stop at the first tank death, where
  the cascade begins. That tank's last 10 s list the damage in its death record's rewind by add kind and
  spell and the healing that landed (amount less overheal); `held until` is each tank's average live
  fanatics and adherents on it up to then, with its first phase 1 `ldw.role` (else its first `ldw.door` stand).
- **`--shades` names a blast's victim from the shade's own victim column**, the last row before the blast.
  A bot mid-cast runs no triggers, so `mid-cast` marks a blast whose victim was in a cast-time spell once
  the shade appeared, begun before or after, and still in it under 1.5 s before the blast; the hold vetoes
  are the `icc lady deathwhisper shade cast hold` rows that kept such a cast from starting, the cast breaks
  the `ldw.castbreak` `shade` notes of a cast broken for the shade's victim. Blink and Disengage leap off
  the caster's target, not the shade, so one cast by a bot a live shade is on can carry it back into reach.
  A victim counts as slowed when a Frostbolt Volley aura was on it 2 s after its shade first showed (the
  unroot; a slow with no removal row runs its 4 s). `ldw.free` names the volley-slowed shade victim a
  paladin or priest is to free, done when the holder cast on it inside the duty or 1 s after; the casts by
  name are Hand of Freedom, Cleanse and Dispel Magic on a victim while its shade lived (to 0.5 s past its
  last row, as a shade can go between two snapshots). `ldw.escape` is a
  victim's own escape (Feign Death, Vanish, Divine Shield, Ice Block), and its shade blasting nobody after
  is the escape working.
- **`--kite` counts a Deformed Fanatic's melee from its Dark Transformation cast**, split by whether the
  victim held `ldw.kite` `1` then, and the charges (Charge, Intercept, Feral Charge) a tank used while
  holding it; an `act` row repeats once per 10 s at most, so two of one tank's charges inside 10 s count once.
  A dead tank writes no `ldw.kite` `0`, so its span ends at its death, in `--guide` too. Its kills (any
  killing hit, spells too, as `--guide` counts them) split at the first tank death, where the cascade begins.
  Its turns onto a non-tank come from its rows' victim column (a row with no victim keeps the state before
  it), each ending once a tank is its victim; melee should never pick it (`ldw.target` `deformed`), and
  non-tanks walk out of its reach (`ldw.dodge` `deformed`). Its swings on a kiting tank are split by that
  tank's last row before each (standing, and 45 yd or more from the room's middle, where the walls and door
  passages corner a kite), beside the `icc lady deathwhisper kite` FAILED rows (one per 10 s at most), each a
  tick with no kite spot. The kite's hops onto her platform (the `--platform` floor, where the raid stands)
  are its OK `move` rows ending there, and a kiting tank's cast-time casts pin it in place. From the
  snapshots: spans of 1 s or more with it on a tank not holding `ldw.kite` `1` (no kite at all; her tank
  after the break never kites, and before `4ca8fd8c3` the note lagged the cast by about 2 s, so older
  traces count nearly every cast), and each
  time a tank came within 9 yd of it while it was on another unit (its swing lands up to about 8 yd off,
  so a taunt or a turn there is a hit). Each kill lists its victim, kiting or not, and the yards between
  them in the snapshot before. `ldw.snare` names the Deformed a ranged bot is to snare while it chases a
  tank; snares (Concussive Shot, Frost Shock, Curse of Exhaustion, Frostbolt, Mind Flay) and stuns count
  on it from its Dark Transformation cast.
- **`--cleave` names a Shadow Cleave's victim from the fanatic's own victim column**, so every other
  player hit is a bystander. `ldw.cleave` is each non-tank bot's stand: `walk` to a spot clear of every
  fanatic's cone, `parked` on it, `blocked` with no clear spot in reach of its target, `clear` in no cone
  a cleave is due from (through `9aed8c1b4` out of every cone), `duty` on a Dominate Mind duty, which takes
  no stand. A cleave is due from 12 s after its fanatic showed, 7.5 s after its last one and while one waits
  for the fanatic's swing. A hit on a bot reading `clear` or `parked` means the cone or the timer model missed it.
- **`--healers` reads positions, not heals**: a tank counts while a live add (her too from the break) has it
  as victim, and a healer is in reach within 40 yd in 2D. `ldw.heal` is each bot healer's stand: `in` within
  38 yd of every live tank, `walk` to a spot nearer them, `blocked` with no clear spot in reach of more tanks
  than where it stands, `yield` while a cleave stand, a Dominate Mind duty or a shade has it. `--adds` names
  the first tank to die with the healers in reach over its last 10 s.
- **`--platform` reads her platform as the floor behind the pillars** (x -625 or less, y 2198-2225), from
  15 s so the walk in from the stairs is left out, and ranged only up to the first push hold, when they leave
  it for the floor; a bot off it is charged to the `by` of its last `move`
  record, and a tank counts out of reach over 35 yd from the ring's centre, named by its `ldw.role`.
- **`--barrier` splits phase 1 picks by role**: melee take a Reanimated Adherent, then fanatics, before
  the other adherents while the barrier holds, so `fanatic` and `deformed` should lead their shares. It
  totals the `ldw.push` holds, on a `7f46b4b07` trace the part `ldw.pushwave` read `1` (her next wave
  due before a push at 0.5%/s plus 2 s could finish, or up to 3 s late), and the `ldw.pushstop` notes: a
  bot's own attack (`self`), its pet's (`pet`) or both (`both`) stopped on her during a hold. `ldw.rush` is `1`
  from a hold ended because her next wave comes about when her last mana can be gone, until the break.
- **`--backouts` gives one pull's share of each number a change of the video study is judged on**, the limit in
  its brackets a sum or a median over 30 pulls at 25H, so add the pulls up first. Bystander hits are a blast's
  hits on anyone but the shade's victim. The ranged stop share leaves the open holds and the first 30 s of phase 2
  out. A spawn counts the older adds alive in the first snapshot of each phase 1 wave but the first. Ranged damage
  on her is each ranged bot's dealt column over snapshot pairs with her targeted, dots left on her while it
  shoots an add missing. Its cleave hits run the whole phase, past a tank death where `--cleave` stops.
  The phase 2 lines count deaths, cleaves on melee and spawns from the break; the second fanatic's time runs from
  the snapshot that first shows a wave of two Cult Fanatics to the second one's first tank hold. `ldw.drop` names
  the Soulshatter, Feign Death or Vanish a bot used on her threat, `ldw.taunt2` the Death Grip, Righteous Defense or
  area taunt a tank took a loose fanatic with while the class taunt was down.
- **On 25-man heroic phase 2 waves come to her** (since the round 25 build): `ldw.wavegroup` is `1` on the 3 ranged
  that shoot the wave's adherents, `ldw.wavehelp` `1` while two fanatics are loose past their fresh hold and everybody
  may take them, `ldw.pack` `1` once the add tank has them gathered at her and steps out. Its `ldw.door` reads `low` or
  `high` at the waiting place 12 yd from the middle, then `gather` and `pack`.
  A redirect is a Misdirection or Tricks of the Trade on a tank inside an open hold, `used` once its caster
  attacks her within 3 s.
- **`--guide` checks the video guide's tactics**, each against the rule in its brackets, from positions,
  casts and auras, so an old trace reads too; only the Dominate Mind hold needs `ldw.dmdue` (`1` from 1 s
  before her next Dominate Mind is due to 2.5 s after). The tank share reads her time on the tank whose
  `ldw.role` was `adds`, on a trace without it the third tank's share. A reanimated add rises at its
  Determination cast and dies at its last live row; a wave's add tank is the nearest live tank she is not on.
  A Vampiric Might owes a purge only if its add lived past the 3 s window: the buff dies with the add.
  The stand line reads each phase 1 `ldw.door` stand's tank (`front` at the Frost Trap spot, `front low` and
  `front high` 5 yd to either side of it; on older traces every tank at `front`, before that the side tanks'
  `low` and `high` platform corners), the Nitro line matches each speed aura to an
  `ldw.nitro` note within 1 s (`shade` or `pickup`, else `other`), a takeover is her victim turning to a
  tank after the break, timed from the snapshot before the one showing it (the turn falls between them, and
  the tank's own tick sees it first), and the kick lines credit a holder of `ldw.spot` or `ldw.rota` at any
  time. The center line reads her tank's row while she is on one, else hers: she stands her melee reach
  (up to about 9 yd) off a tank holding the middle.
"""
from __future__ import annotations

import bisect
import collections
import math
import pathlib
import statistics
import sys

# Run as a script from bosses/, so the raidobs package one level up is not on the path yet.
sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

from raidobs.cli import run_sections  # noqa: E402
from raidobs.encounter import encounter_of, prefix_matches_boss  # noqa: E402
from raidobs.geometry import guids_of_entry  # noqa: E402
from raidobs.probes import holder_spans, latch_spans  # noqa: E402
from raidobs.trace import Trace, cheat_uses, clock, combat_deaths, death_records, roster_guids  # noqa: E402

SLUG = "lady-deathwhisper"
NAME = "Lady Deathwhisper"
PHASE = "ldw.phase"
TARGET = "ldw.target"
CC = "ldw.cc"
INTERRUPTER = "ldw.interrupter"
DODGE = "ldw.dodge"
DEFENSIVE = "ldw.defensive"
BRAKE = "ldw.brake"
ADD_CAP = "ldw.addcap"
FRESH = "ldw.fresh"
HUMAN_CALL = "ldw.humancall"
DOOR = "ldw.door"
DOOR_WALK = "icc lady deathwhisper door"
RELEASE = "ldw.release"
STALE_WALK_MS = 1000
STALE_WALK_OFF = 3.0
STALE_WALK_ARRIVED = 2.5
ENTRANCE_TANK = "ldw.entrance"
MISDIRECT = "ldw.md"
PICKUP = "ldw.pickup"
OFF_TANK_MIN_MS = 1000
OFF_TANK_SHOWN = 5
SHORT_TANK_MS = 6000
MISDIRECTION = 34477
DOOR_STANDS = {"low door": (-598.0, 2179.0), "high door": (-598.0, 2243.26)}
WAIT_STANDS = {"low door": (-598.0, 2199.13), "high door": (-598.0, 2223.13)}
DROP = "ldw.drop"
SECOND_TAUNT = "ldw.taunt2"
ENTRY = 36855
ADDS = {37890: "fanatic", 38135: "deformed", 38009: "reanimated fanatic", 37949: "adherent", 38136: "empowered",
        38010: "reanimated adherent"}
FANATICS = {"fanatic", "deformed", "reanimated fanatic"}
CAP_LOOKBACK_MS = 6000
HOME_Y = 2211.39
ENTRANCE_X = -560.0
WAVE_GAP_MS = 3000
NON_TANK = ("melee", "ranged", "heal")
SPELL_DOMINATE_MIND = 71289
DOMINATE_MS = 12000
FROSTBOLT = {71420, 72007, 72501, 72502}
CONTROL = {
    33786: "Cyclone",
    853: "Hammer of Justice", 5588: "Hammer of Justice", 5589: "Hammer of Justice", 10308: "Hammer of Justice",
    51514: "Hex",
    118: "Polymorph", 12824: "Polymorph", 12825: "Polymorph", 12826: "Polymorph", 28271: "Polymorph",
    28272: "Polymorph", 61305: "Polymorph", 61721: "Polymorph", 61780: "Polymorph",
    20066: "Repentance",
    5782: "Fear", 6213: "Fear", 6215: "Fear",
    2094: "Blind",
}
DIFFICULTIES = {0: "10N", 1: "25N", 2: "10H", 3: "25H"}
SHADE = 38222
BLAST = {71544, 72010, 72011, 72012}
SHADE_HOLD = "icc lady deathwhisper shade cast hold"
CAST_BREAK = "ldw.castbreak"
PINNED_MS = 1500
BACKWARD_ESCAPES = {1953, 781}
CLEAVE = "ldw.cleave"
SHADOW_CLEAVE = {70670, 72006, 72493, 72494}
CLEAVE_CAST_GAP_MS = 300
CLEAVE_SHOWN = 8
HEAL = "ldw.heal"
HEAL_REACH = 40.0
LAST_STRETCH_MS = 10000
BLOWS_SHOWN = 4
WAVES_SHOWN = 5
ENTRANCE_SHOWN = 3
BLASTS_SHOWN = 4
KICK = "ldw.kick"
DEATHCHILL_BOLT = {70594, 72005, 72488, 72489}
KICK_SPELLS = {1766: "Kick", 6552: "Pummel", 72: "Shield Bash", 47528: "Mind Freeze", 2139: "Counterspell",
               57994: "Wind Shear", 19244: "Spell Lock", 19647: "Spell Lock"}
BOLT_FLIGHT_MS = 1500
PUSH = "ldw.push"
DOMINATE_DUE = "ldw.dmdue"
ROLE = "ldw.role"
HEROIC_25 = 3
GUIDE_PICKUP_MS = 10000
THIRD_TANK_SHARE = 0.1
ROOM_CENTER = (-598.0, 2211.13)
CENTER_SETTLE_MS = 10000
CENTER_PASS_YARDS = 8.0
DOOR_PASS_YARDS = 10.0
LUST = {"Heroism", "Bloodlust"}
VAMPIRIC_MIGHT = 70674
PURGES = {"Purge", "Spellsteal", "Dispel Magic", "Tranquilizing Shot"}
PURGE_MS = 3000
PURGE_PASS = 0.8
DEATHCHILL_BLAST = {70906, 72485, 72486, 72487}
RISEN = {71234: "adherent", 71235: "fanatic"}
RISEN_MS = 20000
RISEN_PASS = 0.8
VANISHED_MS = 1000
DOMINATE_GROUP_MS = 1000
DOMINATE_DUE_PASS = 0.8
FROST_AURA = "Frost Resistance Aura"
FROST_AURA_PASS = 0.9
AURA_MASTERY = "Aura Mastery"
VOLLEY = {72905, 72906, 72907, 72908}
MASTERY_LEAD_MS = 3000
MASTERY_LATE_MS = 1000
PHASE_ONE_STANDS = {"low": (-626.0, 2194.0), "high": (-626.0, 2228.8), "front": (-626.0, 2211.4),
                    "front low": (-626.0, 2206.0), "front high": (-626.0, 2216.5)}
PHASE_ONE_ROLES = ("low", "high", "spare")
STAND_PASS_YARDS = 6.0
PLATFORM_FRONT_X = -625.0
PLATFORM_SIDES_Y = (2198.0, 2225.0)
PLATFORM_FROM_MS = 15000
PLATFORM_PASS = 0.7
PLATFORM_STAND = (-641.5, 2211.4)
PLATFORM_HEAL_REACH = 35.0
PLATFORM_MOVERS_SHOWN = 5
FROST_TRAP = 13809
TRAP_MS = 30000
TRAP_PASS = 0.6
DARK_TRANSFORMATION = 70900
KITE = "ldw.kite"
KITE_ACTION = "icc lady deathwhisper kite"
KITE_OPEN_YARDS = 45.0
KITE_NEAR_YARDS = 9.0
UNKITED_MS = 1000
CHARGE_ACTIONS = {"charge", "intercept", "feral charge - bear", "feral charge - cat"}
KITES_SHOWN = 6
SHADE_PASS = 0.02
NITRO_SPEED = 54861
NITRO = "ldw.nitro"
NITRO_MATCH_MS = 1000
TAKEOVER_SPELLS = {31884: "Avenging Wrath", 50334: "Berserk", 49028: "Dancing Rune Weapon", 26297: "Berserking",
                   20572: "Blood Fury", 33697: "Blood Fury", 33702: "Blood Fury"}
TAKEOVER_MS = 10000
SACRIFICE = "Divine Sacrifice"
SACRIFICE_SHADE_YARDS = 12.0
SPOT = "ldw.spot"
ROTA = "ldw.rota"
BOLT_KICK_PASS = 0.8
FROSTBOLT_KICK_PASS = 0.9
STUN = "ldw.stun"
SIDE_MISDIRECT = "ldw.mdside"
SALVATION = "ldw.salv"
CAP_SWAP = "ldw.capswap"
SHARE = "ldw.share"
CULT_FANATIC = 37890
SHADOWFURY = {30283, 30413, 30414, 47846, 47847}
INTIMIDATION = 19577
STUNS = {853: "Hammer of Justice", 5588: "Hammer of Justice", 5589: "Hammer of Justice", 10308: "Hammer of Justice",
         12809: "Concussion Blow", 408: "Kidney Shot", 8643: "Kidney Shot", 5211: "Bash", 6798: "Bash", 8983: "Bash",
         22570: "Maim", 49802: "Maim", INTIMIDATION: "Intimidation", **{rank: "Shadowfury" for rank in SHADOWFURY}}
STUN_MS = {853: 3000, 5588: 4000, 5589: 5000, 10308: 6000, 12809: 5000, 408: 5000, 8643: 6000, 5211: 2000,
           6798: 3000, 8983: 4000, 22570: 5000, 49802: 5000, INTIMIDATION: 3000, **{rank: 3000 for rank in SHADOWFURY}}
UNAIMED_STUNS = SHADOWFURY | {INTIMIDATION}
STUN_DR_MS = 18000
STUN_DR_IMMUNE = 3
STUN_SWING_GRACE_MS = 200
HAND_OF_SALVATION = 1038
DUTY_GRACE_MS = 1000
FREE = "ldw.free"
ESCAPE = "ldw.escape"
SNARE = "ldw.snare"
PUSH_WAVE = "ldw.pushwave"
RUSH = "ldw.rush"
PUSH_STOP = "ldw.pushstop"
SPLASH_STOP = "ldw.splashstop"
OPEN = "ldw.open"
OPEN_STOP = "ldw.openstop"
SHROUD_KICK = "ldw.shroudkick"
SHROUD_OF_THE_OCCULT = 70768
SHADE_ROOT_MS = 2000
SHADE_ROW_SLACK_MS = 500
VOLLEY_SLOW_MS = 4000
FREE_NAMES = {"Hand of Freedom", "Cleanse", "Dispel Magic"}
SNARE_NAMES = {"Concussive Shot", "Frost Shock", "Curse of Exhaustion", "Frostbolt", "Mind Flay"}
TRICKS_OF_THE_TRADE = 57934
REDIRECT_USED_MS = 3000
OPEN_DEATHS_MS = 10000
SETTLED_MS = 30000
FRESH_WAVE_MS = 10000


def pull_end(trace: Trace) -> int:
    ends = trace.of("end")
    if ends:
        return ends[-1]["t"]
    return trace.records[-1].get("t", 0) if trace.records else 0


def mine(trace: Trace) -> bool:
    return encounter_of(trace) == SLUG


def phase_steps(trace: Trace) -> list[tuple[str, int, int]]:
    return latch_spans(trace, PHASE, pull_end(trace))


def boss_guids(trace: Trace) -> set[int]:
    return guids_of_entry(trace, ENTRY)


def target_time(trace: Trace) -> dict[str, tuple[int, int]]:
    """Per picked kind: `(bots, ms held summed over bots)`."""
    bots: dict[str, set[int]] = collections.defaultdict(set)
    held: dict[str, int] = collections.defaultdict(int)
    for guid, spans in holder_spans(trace, TARGET, pull_end(trace)).items():
        for value, start, stop in spans:
            bots[value].add(guid)
            held[value] += stop - start
    return {value: (len(bots[value]), held[value]) for value in held}


def control_chain(auras: list[dict], victim: int, start: int, stop: int) -> tuple[list[tuple[int, str]], int]:
    """`([(t, spell)] per control aura landing in the window, ms of the window with none)`.

    An aura with no removal row runs to the window's end.
    """
    landed = []
    spans = []
    for cc in auras:
        if cc.get("d") != victim or cc.get("sp") not in CONTROL or cc.get("r") or not start <= cc["t"] <= stop:
            continue
        gone = next((end["t"] for end in auras
                     if end.get("d") == victim and end.get("sp") == cc["sp"] and end.get("r") and end["t"] > cc["t"]),
                    stop)
        landed.append((cc["t"], CONTROL[cc["sp"]]))
        spans.append((cc["t"], min(gone, stop)))

    covered = 0
    edge = start
    for begin, end in sorted(spans):
        begin = max(begin, edge)
        if end > begin:
            covered += end - begin
            edge = end
    return landed, stop - start - covered


def dominations(trace: Trace) -> list[tuple[int, int, list[int], list[tuple[int, str]], int]]:
    """`(t, victim, duty casters, [(t, spell) per control aura], ms free)` per Dominate Mind."""
    auras = sorted(trace.of("aura"), key=lambda rec: rec["t"])
    duties = holder_spans(trace, CC, pull_end(trace))
    out = []
    for rec in auras:
        if rec.get("sp") != SPELL_DOMINATE_MIND or rec.get("r"):
            continue
        when, victim = rec["t"], rec["d"]
        stop = min([when + DOMINATE_MS] + [end["t"] for end in auras
                                           if end.get("d") == victim and end.get("sp") == SPELL_DOMINATE_MIND
                                           and end.get("r") and end["t"] > when])
        casters = sorted(caster for caster, spans in duties.items()
                         if any(value == str(victim) and start < stop and end > when
                                for value, start, end in spans))
        chain, free = control_chain(auras, victim, when, stop)
        out.append((when, victim, casters, chain, free))
    return out


def defensive_rows(trace: Trace) -> dict[int, dict[str, int]]:
    """Per tank: how often the ladder answered each way (a cast name, `covered`, `none`)."""
    rows: dict[int, dict[str, int]] = collections.defaultdict(lambda: collections.defaultdict(int))
    for guid, spans in holder_spans(trace, DEFENSIVE, pull_end(trace)).items():
        for value, _, _ in spans:
            rows[guid][value] += 1
    return {guid: dict(row) for guid, row in rows.items()}


def human_calls(trace: Trace) -> list[tuple[int, int, str]]:
    """`(t, sending bot, spell name)` per call to a human tank."""
    return sorted((rec["t"], rec.get("g", 0), str(rec.get("txt", "")))
                  for rec in trace.of("note") if rec.get("k") == HUMAN_CALL)


def brake_holds(trace: Trace, key: str = BRAKE) -> dict[int, tuple[int, int]]:
    """Per damage dealer: `(times the key went to 1, ms it held 1)`: `ldw.brake` on her, `ldw.addcap` and
    `ldw.fresh` on fanatics."""
    deaths = collections.defaultdict(list)
    for death in death_records(trace):
        deaths[death.get("g")].append(death["t"])
    out = {}
    for guid, spans in holder_spans(trace, key, pull_end(trace)).items():
        held = [(start, min([stop] + [when for when in deaths[guid] if start <= when < stop]))
                for value, start, stop in spans if value == "1"]
        if held:
            out[guid] = (len(held), sum(stop - start for start, stop in held))
    return out


def spawn_point(x: float, y: float) -> str:
    if x > ENTRANCE_X:
        return "entrance"
    return "low door" if y < HOME_Y else "high door"


def first_tank_death(trace: Trace) -> int | None:
    stamps = [death["t"] for death in combat_deaths(trace) if trace.role(death.get("g")) == "tank"]
    return min(stamps) if stamps else None


def nearest_door(x: float, y: float) -> tuple[str, int]:
    door, (dx, dy) = min(DOOR_STANDS.items(), key=lambda item: (item[1][0] - x) ** 2 + (item[1][1] - y) ** 2)
    return door, round(((dx - x) ** 2 + (dy - y) ** 2) ** 0.5)


def add_handling(trace: Trace) -> dict:
    """Waves, pickups, losses and non-tank deaths to adds, from the add rows' victim column.

    `waves`: `(first seen, {spawn point: adds}, [ms to the first tank hold, None if never],
    [(tank, nearer door stand, yards)] at the first sighting)`;
    `losses`: `(t, add, tank, new victim, new victim targeted it, tank targeted something else)`;
    `deaths`: `(t, victim, add, add held by a tank before)`; `tank_death`: the first tank death or None;
    `entrance`: `(first seen, add)` per add from the entrance; `holds`: `{add: (t, tank)}` for its first tank;
    `loads`: `{entrance add: {live tank: other live adds on it}}` at the add's first sighting, her tank left
    out from the break.
    Losses and deaths stop at `tank_death`.
    """
    adds = {guid for guid, entry in trace.entries.items() if entry in ADDS}
    bosses = boss_guids(trace)
    broke = next((start for value, start, _ in phase_steps(trace) if value == "2"), None)
    tank_death = first_tank_death(trace)
    cutoff = tank_death if tank_death is not None else 1 << 62
    spawn: dict[int, tuple[int, str]] = {}
    tanks_at: dict[int, list[tuple[int, str, int]]] = {}
    loads: dict[int, dict[int, int]] = {}
    held_at: dict[int, int] = {}
    held_by: dict[int, tuple[int, int]] = {}
    victim: dict[int, int] = {}
    losses = []
    for rec in trace.of("snap"):
        when = rec["t"]
        if when < 0:
            continue
        rows = {row[0]: row for row in rec.get("u", []) if len(row) > 7}
        for guid, row in rows.items():
            if guid not in adds or row[5] <= 0:
                continue
            if guid not in spawn:
                spawn[guid] = (when, spawn_point(row[1], row[2]))
                tanks_at.setdefault(when, sorted((tank, *nearest_door(tank_row[1], tank_row[2]))
                                                 for tank, tank_row in rows.items()
                                                 if trace.role(tank) == "tank" and tank_row[5] > 0))
                if spawn[guid][1] == "entrance":
                    hers = ({boss_row[7] for boss, boss_row in rows.items() if boss in bosses}
                            if broke is not None and when >= broke else set())
                    loads[guid] = {tank: sum(1 for other, other_row in rows.items()
                                             if other in adds and other != guid and other_row[5] > 0
                                             and other_row[7] == tank)
                                   for tank, tank_row in rows.items()
                                   if trace.role(tank) == "tank" and tank_row[5] > 0 and tank not in hers}
            now, before = row[7], victim.get(guid)
            victim[guid] = now
            if trace.role(now) == "tank":
                held_at.setdefault(guid, when)
                held_by.setdefault(guid, (when, now))
            if (when > cutoff or before is None or before == now or trace.role(before) != "tank"
                    or trace.role(now) not in NON_TANK):
                continue
            tank_row = rows.get(before)
            if not tank_row or tank_row[5] <= 0:
                continue
            new_row = rows.get(now)
            losses.append((when, guid, before, now, bool(new_row and new_row[7] == guid), tank_row[7] != guid))

    waves = []
    for guid, (when, point) in sorted(spawn.items(), key=lambda item: item[1][0]):
        if not waves or when - waves[-1][0] > WAVE_GAP_MS:
            waves.append((when, collections.Counter(), [], tanks_at.get(when, [])))
        waves[-1][1][point] += 1
        held = held_at.get(guid)
        waves[-1][2].append(held - when if held is not None else None)

    deaths = []
    for death in combat_deaths(trace):
        add = death.get("killer")
        if add not in adds or death["t"] > cutoff or trace.role(death.get("g")) not in NON_TANK:
            continue
        deaths.append((death["t"], death["g"], add, held_at.get(add, 1 << 62) <= death["t"]))
    entrance = sorted((when, guid) for guid, (when, point) in spawn.items() if point == "entrance")
    return {"waves": [(when, dict(points), holds, tanks) for when, points, holds, tanks in waves],
            "losses": losses, "deaths": deaths, "tank_death": tank_death, "entrance": entrance, "holds": held_by,
            "loads": loads}


def fanatic_losses(trace: Trace, report: dict) -> tuple[dict[str, int], int]:
    """Per fanatic loss in `add_handling`'s report: the losing tank's `ldw.target` at that moment, counted by
    value, and how many went to a bot whose `ldw.addcap` read 1 at some point in the `CAP_LOOKBACK_MS` before."""
    end = pull_end(trace)
    picks = holder_spans(trace, TARGET, end)
    caps = holder_spans(trace, ADD_CAP, end)
    counts: dict[str, int] = collections.Counter()
    capped = 0
    for when, add, tank, taker, _, _ in report["losses"]:
        if ADDS.get(trace.entries.get(add)) not in FANATICS:
            continue
        counts[next((value for value, start, stop in picks.get(tank, []) if start <= when < stop), "none")] += 1
        if any(value == "1" and start <= when and stop >= when - CAP_LOOKBACK_MS
               for value, start, stop in caps.get(taker, [])):
            capped += 1
    return dict(counts), capped


def entrance_misdirects(trace: Trace, report: dict) -> list[tuple]:
    """`(first seen, add, its ldw.entrance tank, [(t, hunter)] ldw.md duties, (t, hunter, tank) of the first
    Misdirection cast, (t, tank) of the first tank hold, {tank: adds on it then})` per entrance add, from
    `add_handling`'s report.

    Duties and casts count from the add's first sighting to its first tank hold, or 20 s with none.
    """
    end = pull_end(trace)
    owners = holder_spans(trace, ENTRANCE_TANK, end)
    duties = holder_spans(trace, MISDIRECT, end)
    casts = sorted((rec["t"], rec.get("s", 0), rec.get("tgt", 0)) for rec in trace.of("cast")
                   if rec.get("sp") == MISDIRECTION)
    out = []
    for when, add in report["entrance"]:
        hold = report["holds"].get(add)
        stop = hold[0] if hold else when + 20000
        owner = next((int(value) for value, _, _ in owners.get(add, []) if value != "0"), None)
        duty = sorted((start, hunter) for hunter, spans in duties.items() for value, start, finish in spans
                      if value != "0" and start <= stop and finish >= when)
        cast = next((row for row in casts if when <= row[0] <= stop), None)
        out.append((when, add, owner, duty, cast, hold, report["loads"].get(add, {})))
    return out


def entrance_owners(rows: list[tuple]) -> tuple[int, int, dict[int, int]]:
    fewest = ties = 0
    owned: dict[int, int] = collections.Counter()
    for _, _, owner, _, _, _, load in rows:
        if not owner:
            continue
        owned[owner] += 1
        if owner in load and load[owner] == min(load.values()):
            fewest += 1
            if list(load.values()).count(load[owner]) > 1:
                ties += 1
    return fewest, ties, dict(owned)


def stale_stand_walks(trace: Trace) -> tuple[list[int], int]:
    """`([ms] per stand walk kept STALE_WALK_MS or more past its stand's end, ldw.release notes)`.

    A tank's `ldw.door` turning `none` while its last walk was the stand walk and it stood over
    `STALE_WALK_OFF` yd from that walk's end keeps walking until it gets within `STALE_WALK_ARRIVED` yd of
    it, its next walk, or the stand's return, whichever comes first.
    """
    end = pull_end(trace)
    walks: dict[int, list[dict]] = collections.defaultdict(list)
    for rec in sorted(trace.of("move"), key=lambda rec: rec["t"]):
        if rec.get("ok"):
            walks[rec["g"]].append(rec)
    places: dict[int, list[tuple[int, float, float]]] = collections.defaultdict(list)
    for rec in trace.of("snap"):
        for guid, row in snap_rows(rec).items():
            if trace.role(guid) == "tank":
                places[guid].append((rec["t"], row[1], row[2]))
    kept = []
    for guid, spans in holder_spans(trace, DOOR, end).items():
        for value, start, stop in spans:
            before = [rec for rec in walks[guid] if rec["t"] <= start]
            if value != "none" or not before or before[-1].get("by") != DOOR_WALK:
                continue
            spot = (before[-1]["x"], before[-1]["y"])
            after = next((rec["t"] for rec in walks[guid] if rec["t"] > start), end)
            limit = min(stop, after)
            here = next(((x, y) for when, x, y in places[guid] if when >= start), None)
            if here is None or math.dist(here, spot) <= STALE_WALK_OFF:
                continue
            arrived = next((when for when, x, y in places[guid]
                            if start <= when <= limit and math.dist((x, y), spot) <= STALE_WALK_ARRIVED), limit)
            if arrived - start >= STALE_WALK_MS:
                kept.append(arrived - start)
    released = sum(1 for rec in trace.of("note") if rec.get("k") == RELEASE)
    return kept, released


def door_sides(trace: Trace) -> dict[int, str]:
    sides: dict[int, str] = {}
    notes = sorted(trace.of("note"), key=lambda rec: rec["t"])
    for key, known in ((ROLE, PHASE_ONE_ROLES), (DOOR, PHASE_ONE_STANDS)):
        for rec in notes:
            if rec.get("k") == key and rec.get("txt") in known:
                sides.setdefault(rec.get("g"), rec["txt"])
    return sides


def barrier_drain(trace: Trace) -> dict:
    end = pull_end(trace)
    broke = next((start for value, start, _ in phase_steps(trace) if value == "2"), None)
    stop = broke if broke is not None else end
    bosses = boss_guids(trace)
    adds = {guid for guid, entry in trace.entries.items() if entry in ADDS}
    left = None
    drain = {True: [0.0, 0], False: [0.0, 0]}
    last = None
    for rec in trace.of("snap"):
        when = rec["t"]
        if when < 0 or when >= stop:
            continue
        rows = rec.get("u", [])
        mana = next((row[6] for row in rows if row[0] in bosses and len(row) > 6), None)
        if mana is None:
            continue
        busy = any(row[0] in adds and len(row) > 5 and row[5] > 0 for row in rows)
        if mana > 0:
            left = mana
            if last is not None:
                bucket = drain[last[2]]
                bucket[0] += last[1] - mana
                bucket[1] += when - last[0]
        last = (when, mana, busy)

    deaths: dict[int, int] = {}
    for death in death_records(trace):
        deaths.setdefault(death.get("g"), death["t"])
    picks: dict[str, dict[str, int]] = {"ranged": collections.Counter(), "melee": collections.Counter()}
    for guid, spans in holder_spans(trace, TARGET, end).items():
        shares = picks.get(trace.role(guid))
        if shares is None:
            continue
        cut = min(stop, deaths.get(guid, stop))
        for value, start, finish in spans:
            if start < cut:
                shares[value] += min(finish, cut) - start
    return {"broke": broke, "left": left, "drain": {busy: tuple(row) for busy, row in drain.items()},
            "ranged": dict(picks["ranged"]), "melee": dict(picks["melee"])}


def push_holds(trace: Trace) -> dict:
    end = pull_end(trace)
    spans = [(start, stop) for value, start, stop in latch_spans(trace, PUSH, end) if value == "1"]
    waves = latch_spans(trace, PUSH_WAVE, end)
    wave = sum(stop - start for value, start, stop in waves if value == "1") if waves else None
    stops = collections.Counter(str(rec.get("txt")) for rec in trace.of("note") if rec.get("k") == PUSH_STOP)
    rush = next((start for value, start, _ in latch_spans(trace, RUSH, end) if value == "1"), None)
    return {"spans": spans, "held": sum(stop - start for start, stop in spans), "wave": wave, "stops": stops,
            "rush": rush}


def open_holds(trace: Trace) -> dict:
    end = pull_end(trace)
    spans = [(start, stop) for value, start, stop in latch_spans(trace, OPEN, end) if value == "1"]
    stops = collections.Counter(str(rec.get("txt")) for rec in trace.of("note") if rec.get("k") == OPEN_STOP)
    return {"spans": spans, "held": sum(stop - start for start, stop in spans), "stops": stops}


def her_melee_kill(death: dict, bosses: set[int]) -> bool:
    rewind = sorted((row for row in death.get("rewind") or [] if len(row) >= 3), key=lambda row: row[0])
    return bool(rewind) and rewind[-1][1] in bosses and not rewind[-1][2]


def off_tank_stretches(trace: Trace) -> list[tuple]:
    end = pull_end(trace)
    broke = next((start for value, start, _ in phase_steps(trace) if value == "2"), None)
    if broke is None:
        return []
    bosses = boss_guids(trace)
    adds = {guid for guid, entry in trace.entries.items() if entry in ADDS}
    latches = [(int(value), start, stop) for value, start, stop in latch_spans(trace, PICKUP, end) if value != "0"]
    spans = []
    open_at = None
    left = None
    tank = None
    tank_at = 0
    for rec in trace.of("snap"):
        when = rec["t"]
        if when < broke:
            continue
        rows = {row[0]: row for row in rec.get("u", []) if len(row) > 7}
        her = next((rows[guid] for guid in bosses if guid in rows), None)
        if not her or not her[7]:
            continue
        on_tank = trace.role(her[7]) == "tank"
        if on_tank and her[7] != tank:
            tank, tank_at = her[7], when
        if open_at is None and not on_tank:
            open_at = when
            left = (tank, when - tank_at) if tank is not None else None
            tank = None
        elif open_at is not None and on_tank:
            spans.append((open_at, when, her[7], left))
            open_at = None
    if open_at is not None:
        spans.append((open_at, None, None, left))

    snaps = [rec for rec in trace.of("snap") if rec["t"] >= broke]
    deaths = [death for death in combat_deaths(trace)
              if trace.role(death.get("g")) != "tank" and her_melee_kill(death, bosses)]
    out = []
    for start, stop, tank, left in spans:
        last = stop if stop is not None else end
        if last - start < OFF_TANK_MIN_MS:
            continue
        pickup = None
        latch = next(((guid, begin) for guid, begin, finish in latches if begin < last and finish > start), None)
        if latch:
            rec = next((rec for rec in snaps if rec["t"] >= latch[1]), None)
            rows = {row[0]: row for row in rec.get("u", []) if len(row) > 7} if rec else {}
            her = next((rows[guid] for guid in bosses if guid in rows), None)
            picked = rows.get(latch[0])
            yards = (round(((picked[1] - her[1]) ** 2 + (picked[2] - her[2]) ** 2) ** 0.5)
                     if her and picked else None)
            held = sum(1 for guid, row in rows.items() if guid in adds and row[5] > 0 and row[7] == latch[0])
            pickup = (latch[0], yards, held)
        dead = sum(1 for death in deaths if start <= death["t"] <= last)
        out.append((start, stop, tank, pickup, dead, left))
    return out


def shade_blasts(trace: Trace) -> dict:
    """Vengeful Shades, their blasts and what pinned the victim, from the shade rows' victim column.

    `shades`: how many were seen; `blasts`: `(t, victim, hits, deaths, pinning cast or None)`, where the
    pinning cast is `(start, spell)` for a cast-time spell the victim was in once the shade appeared (begun
    before or after) and still in within `PINNED_MS` of the blast; `holds`: shade-cast hold vetoes in the
    pull; `breaks`: `ldw.castbreak` `shade` notes, a cast the tick broke for a shade's victim; `escapes`:
    Blink or Disengage cast by a bot while a live shade was on it.
    """
    shades = guids_of_entry(trace, SHADE)
    born: dict[int, int] = {}
    victim_at: dict[int, list[tuple[int, int]]] = collections.defaultdict(list)
    for rec in trace.of("snap"):
        for row in rec.get("u", []):
            if row[0] in shades and len(row) > 7:
                born.setdefault(row[0], rec["t"])
                victim_at[row[0]].append((rec["t"], row[7]))

    hits: dict[int, list[dict]] = collections.defaultdict(list)
    for rec in trace.of("dmg"):
        if rec.get("s") in shades and rec.get("sp") in BLAST:
            hits[rec["s"]].append(rec)
    casts = [rec for rec in trace.of("cast") if rec.get("ct")]

    blasts = []
    for shade, rows in sorted(hits.items(), key=lambda item: item[1][0]["t"]):
        when = rows[0]["t"]
        seen = [target for stamp, target in victim_at.get(shade, []) if stamp < when and target]
        victim = seen[-1] if seen else 0
        start = born.get(shade, when)
        pinning = [(rec["t"], rec["sp"]) for rec in casts
                   if rec.get("s") == victim and rec["t"] <= when and rec["t"] + rec["ct"] >= start
                   and rec["t"] + rec["ct"] >= when - PINNED_MS]
        blasts.append((when, victim, len(rows), sum(1 for rec in rows if rec.get("ok", 0) > 0),
                       pinning[-1] if pinning else None))
    holds = sum(1 for rec in trace.of("veto") if rec.get("m") == SHADE_HOLD)
    breaks = sum(1 for rec in trace.of("note") if rec.get("k") == CAST_BREAK and rec.get("txt") == "shade")

    def chased(caster: int, when: int) -> bool:
        for shade, rows in victim_at.items():
            before = [target for stamp, target in rows if stamp <= when and target]
            last = max([rows[-1][0]] + [rec["t"] for rec in hits.get(shade, [])])
            if before and before[-1] == caster and last >= when:
                return True
        return False

    escapes = sum(1 for rec in trace.of("cast")
                  if rec.get("sp") in BACKWARD_ESCAPES and chased(rec.get("s"), rec["t"]))
    return {"shades": len(shades), "blasts": blasts, "holds": holds, "breaks": breaks, "escapes": escapes}


def volley_spans(trace: Trace) -> dict[int, list[tuple[int, int]]]:
    spans: dict[int, list[tuple[int, int]]] = collections.defaultdict(list)
    since: dict[int, int] = {}
    for rec in sorted(trace.of("aura"), key=lambda rec: rec["t"]):
        if rec.get("sp") not in VOLLEY:
            continue
        member = rec.get("d")
        if member in since:
            start = since.pop(member)
            spans[member].append((start, min(rec["t"], start + VOLLEY_SLOW_MS)))
        if not rec.get("r"):
            since[member] = rec["t"]
    for member, start in since.items():
        spans[member].append((start, start + VOLLEY_SLOW_MS))
    return spans


def shade_frees(trace: Trace) -> dict:
    shades = guids_of_entry(trace, SHADE)
    first: dict[int, tuple[int, int]] = {}
    last: dict[int, int] = {}
    for rec in sorted(trace.of("snap"), key=lambda rec: rec["t"]):
        for row in rec.get("u", []):
            if row[0] in shades and len(row) > 7 and row[7]:
                first.setdefault(row[0], (rec["t"], row[7]))
                last[row[0]] = rec["t"]
    blasted = {rec["s"] for rec in trace.of("dmg") if rec.get("s") in shades and rec.get("sp") in BLAST}
    slows = volley_spans(trace)
    slowed = sum(1 for born, victim in first.values()
                 if any(start <= born + SHADE_ROOT_MS < stop for start, stop in slows.get(victim, [])))

    def chasing(victim: int, when: int) -> list[int]:
        return [shade for shade, (born, target) in first.items()
                if target == victim and born <= when <= last[shade] + SHADE_ROW_SLACK_MS]

    frees = [rec for rec in casts_named(trace, FREE_NAMES) if chasing(rec.get("tgt"), rec["t"])]
    escapes: collections.Counter = collections.Counter()
    clean = 0
    for rec in trace.of("note"):
        if rec.get("k") != ESCAPE:
            continue
        escapes[str(rec.get("txt"))] += 1
        chased = chasing(rec.get("g"), rec["t"])
        clean += 1 if chased and not any(shade in blasted for shade in chased) else 0
    return {"shades": len(first), "slowed": slowed,
            "free": duty_casts(holder_spans(trace, FREE, pull_end(trace)), frees),
            "frees": collections.Counter(trace.spells[rec["sp"]] for rec in frees),
            "escapes": escapes, "clean": clean}


def cleave_hits(trace: Trace) -> dict:
    """Shadow Cleaves up to the first tank death, each cast's victim read off the cleaver's last row before it.

    `cut`: the first tank death or the pull's end; `casts`: cleaves that landed; `bystanders`:
    `(t, guid, dead, state)` per hit on anyone but the victim, `state` being that bot's `ldw.cleave` then
    (`unset` before its first note); `stands`: per `ldw.cleave` value but `clear`, `(entries, bots)`.
    """
    cut = first_tank_death(trace) or pull_end(trace)
    victim_at: dict[int, list[tuple[int, int]]] = collections.defaultdict(list)
    for rec in trace.of("snap"):
        for row in rec.get("u", []):
            if len(row) > 7 and row[7]:
                victim_at[row[0]].append((rec["t"], row[7]))

    spans = holder_spans(trace, CLEAVE, pull_end(trace))

    def state(guid: int, when: int) -> str:
        return next((value for value, start, stop in spans.get(guid, []) if start <= when < stop), "unset")

    rows = sorted((rec for rec in trace.of("dmg") if rec.get("sp") in SHADOW_CLEAVE and rec["t"] <= cut),
                  key=lambda rec: (rec.get("s", 0), rec["t"]))
    casts = 0
    last: dict[int, int] = {}
    bystanders = []
    for rec in rows:
        source = rec.get("s", 0)
        if source not in last or rec["t"] - last[source] > CLEAVE_CAST_GAP_MS:
            casts += 1
        last[source] = rec["t"]
        seen = [victim for stamp, victim in victim_at.get(source, []) if stamp <= rec["t"]]
        target = rec.get("d")
        if seen and target != seen[-1]:
            bystanders.append((rec["t"], target, rec.get("ok", 0) > 0, state(target, rec["t"])))

    entries: dict[str, int] = collections.defaultdict(int)
    bots: dict[str, set[int]] = collections.defaultdict(set)
    for guid, held in spans.items():
        for value, _, _ in held:
            if value != "clear":
                entries[value] += 1
                bots[value].add(guid)
    return {"cut": cut, "casts": casts, "bystanders": sorted(bystanders),
            "stands": {value: (entries[value], len(bots[value])) for value in entries}}


def healer_cover(trace: Trace) -> dict:
    """Live healers within `HEAL_REACH` of each live tank holding an add (her too from the break), per snapshot
    up to the first tank death, each snapshot weighted by the gap since the one before.

    `cut`: the first tank death or the pull's end; `held`: ms summed over tanks; `bare`: of that, ms with no
    healer in reach; `near`: healers in reach times ms; `last`: `(tank, mean, fewest)` healers in reach of the
    first tank to die over its last `LAST_STRETCH_MS`, or None; `stands`: per `ldw.heal` value but `in`,
    `(entries, bots)`.
    """
    tank_death = first_tank_death(trace)
    cut = tank_death if tank_death is not None else pull_end(trace)
    broke = next((start for value, start, _ in phase_steps(trace) if value == "2"), 1 << 62)
    adds = {guid for guid, entry in trace.entries.items() if entry in ADDS}
    bosses = boss_guids(trace)
    dying = next((death["g"] for death in combat_deaths(trace)
                  if death["t"] == tank_death and trace.role(death.get("g")) == "tank"), None)
    held = bare = near = 0
    stretch = []
    last = None
    for rec in trace.of("snap"):
        when = rec["t"]
        if when < 0 or when > cut:
            continue
        gap = when - last if last is not None else 0
        last = when
        rows = {row[0]: row for row in rec.get("u", []) if len(row) > 7}
        healers = [row for guid, row in rows.items() if trace.role(guid) == "heal" and row[5] > 0]
        holders = (adds | bosses) if when >= broke else adds
        for guid, row in rows.items():
            if trace.role(guid) != "tank" or row[5] <= 0:
                continue
            count = sum(1 for healer in healers if math.dist(healer[1:3], row[1:3]) <= HEAL_REACH)
            if guid == dying and when >= cut - LAST_STRETCH_MS:
                stretch.append(count)
            if not any(unit in holders and unit_row[5] > 0 and unit_row[7] == guid for unit, unit_row in rows.items()):
                continue
            held += gap
            near += count * gap
            bare += 0 if count else gap

    entries: dict[str, int] = collections.defaultdict(int)
    bots: dict[str, set[int]] = collections.defaultdict(set)
    for guid, spans in holder_spans(trace, HEAL, pull_end(trace)).items():
        for value, _, _ in spans:
            if value != "in":
                entries[value] += 1
                bots[value].add(guid)
    return {"cut": cut, "held": held, "bare": bare, "near": near,
            "last": (dying, sum(stretch) / len(stretch), min(stretch)) if stretch else None,
            "stands": {value: (entries[value], len(bots[value])) for value in entries}}


def tank_load(trace: Trace) -> list[tuple[int, str, int, int, int]]:
    cut = first_tank_death(trace)
    cut = cut if cut is not None else pull_end(trace)
    sides = door_sides(trace)
    kinds = {guid: ADDS[entry] in FANATICS for guid, entry in trace.entries.items() if entry in ADDS}
    load: dict[int, list[int]] = collections.defaultdict(lambda: [0, 0, 0])
    last = None
    for rec in trace.of("snap"):
        when = rec["t"]
        if when < 0 or when > cut:
            continue
        gap = when - last if last is not None else 0
        last = when
        rows = {row[0]: row for row in rec.get("u", []) if len(row) > 7}
        for guid, row in rows.items():
            if trace.role(guid) != "tank" or row[5] <= 0:
                continue
            on = [kinds[add] for add, add_row in rows.items() if add in kinds and add_row[5] > 0 and add_row[7] == guid]
            load[guid][0] += gap
            load[guid][1] += gap * sum(on)
            load[guid][2] += gap * (len(on) - sum(on))
    return sorted((guid, sides.get(guid, "?"), *row) for guid, row in load.items() if row[0])


def last_blows(trace: Trace) -> tuple[int, int, list[tuple[str, int]], int] | None:
    tank_death = first_tank_death(trace)
    death = next((rec for rec in combat_deaths(trace)
                  if rec["t"] == tank_death and trace.role(rec.get("g")) == "tank"), None)
    if death is None:
        return None
    start = tank_death - LAST_STRETCH_MS
    sources: dict[str, int] = collections.Counter()
    for row in death.get("rewind") or []:
        if len(row) < 4 or row[0] < start:
            continue
        kind = ADDS.get(trace.entries.get(row[1]), trace.name(row[1]))
        sources[f"{kind} {trace.spell(row[2]) if row[2] else 'melee'}"] += row[3]
    healed = sum(rec.get("a", 0) - rec.get("oh", 0) for rec in trace.of("heal")
                 if rec.get("d") == death["g"] and start <= rec["t"] <= tank_death)
    return death["g"], sum(sources.values()), sorted(sources.items(), key=lambda row: -row[1]), healed


def bolt_kicks(trace: Trace) -> dict:
    tank_death = first_tank_death(trace)
    cut = tank_death if tank_death is not None else pull_end(trace)
    casts = trace.of("cast")
    hits: dict[int, list[int]] = collections.defaultdict(list)
    for rec in trace.of("dmg"):
        if rec.get("sp") in DEATHCHILL_BOLT:
            hits[rec.get("s")].append(rec["t"])
    kicks: dict[int, list[tuple[int, int, str]]] = collections.defaultdict(list)
    for rec in sorted(casts, key=lambda rec: rec["t"]):
        if rec.get("sp") in KICK_SPELLS:
            kicks[rec.get("tgt")].append((rec["t"], rec.get("s", 0), KICK_SPELLS[rec["sp"]]))
    duties = holder_spans(trace, KICK, pull_end(trace))
    bolts = []
    for rec in casts:
        if rec.get("sp") not in DEATHCHILL_BOLT or not 0 <= rec["t"] <= cut:
            continue
        when, add = rec["t"], rec.get("s", 0)
        end = when + int(rec.get("ct", 2000))
        landed = any(when <= stamp <= end + BOLT_FLIGHT_MS for stamp in hits.get(add, []))
        kick = next((row for row in kicks.get(add, []) if when <= row[0] <= end), None)
        duty = next((bot for bot, spans in duties.items()
                     if any(value == str(add) and start <= end and stop >= when for value, start, stop in spans)), None)
        bolts.append((when, add, rec.get("tgt", 0), landed, kick, duty))
    return {"cut": cut, "bolts": sorted(bolts)}


def blast_kicks(trace: Trace) -> list[tuple]:
    adds = {guid for guid, entry in trace.entries.items() if entry in ADDS}
    casts = sorted(trace.of("cast"), key=lambda rec: rec["t"])
    hits: dict[int, list[int]] = collections.defaultdict(list)
    for rec in trace.of("dmg"):
        if rec.get("sp") in DEATHCHILL_BLAST:
            hits[rec.get("s")].append(rec["t"])
    shrouds: dict[int, list[int]] = collections.defaultdict(list)
    for rec in casts:
        if rec.get("sp") == SHROUD_OF_THE_OCCULT:
            shrouds[rec.get("s")].append(rec["t"])
    duties = holder_spans(trace, SHROUD_KICK, pull_end(trace))
    snaps = trace.of("snap")
    stamps = [rec["t"] for rec in snaps]
    rows = []
    for rec in casts:
        if rec.get("sp") not in DEATHCHILL_BLAST or rec.get("s") not in adds:
            continue
        when, add = rec["t"], rec["s"]
        end = when + int(rec.get("ct", 2000))
        shroud = max((stamp for stamp in shrouds.get(add, []) if stamp <= when), default=None)
        landed = any(when <= stamp <= end + BOLT_FLIGHT_MS for stamp in hits.get(add, []))
        kick = next(((kick["t"], kick.get("s", 0), KICK_SPELLS[kick["sp"]]) for kick in casts
                     if kick.get("sp") in KICK_SPELLS and kick.get("tgt") == add and when <= kick["t"] <= end), None)
        holder = next((bot for bot, spans in duties.items()
                       if any(value == str(add) and start <= end and stop >= when for value, start, stop in spans)),
                      None)
        yards = None
        index = bisect.bisect_right(stamps, when) - 1
        if holder is not None and index >= 0:
            seen = snap_rows(snaps[index])
            if holder in seen and add in seen:
                yards = round(math.hypot(seen[holder][1] - seen[add][1], seen[holder][2] - seen[add][2]))
        rows.append((when, add, shroud, landed, kick, holder, yards))
    return rows


def frostbolts(trace: Trace) -> list[tuple[int, list[int]]]:
    """`(cast start, bots latched interrupter during it)` per Frostbolt she began."""
    bosses = boss_guids(trace)
    latch = holder_spans(trace, INTERRUPTER, pull_end(trace))
    out = []
    for rec in trace.of("cast"):
        if rec.get("s") not in bosses or rec.get("sp") not in FROSTBOLT:
            continue
        start = rec["t"]
        stop = start + int(rec.get("ct", 2000))
        kickers = sorted(guid for guid, spans in latch.items()
                         if any(value == "1" and begin < stop and end > start for value, begin, end in spans))
        out.append((start, kickers))
    return out


def dodge_counts(trace: Trace) -> dict[str, tuple[int, int]]:
    """Per hazard kind: `(times a bot entered it, bots)`."""
    entries: dict[str, int] = collections.defaultdict(int)
    bots: dict[str, set[int]] = collections.defaultdict(set)
    for guid, spans in holder_spans(trace, DODGE, pull_end(trace)).items():
        for value, _, _ in spans:
            if value != "none":
                entries[value] += 1
                bots[value].add(guid)
    return {value: (entries[value], len(bots[value])) for value in entries}


def own_cheats(trace: Trace) -> list[tuple[str, dict]]:
    rows = [(key, entry) for key, entry in cheat_uses(trace).items()
            if prefix_matches_boss(key.partition(".")[0], SLUG)]
    return sorted(rows, key=lambda row: (row[1]["first"], row[0]))


def names(trace: Trace, guids) -> str:
    return ", ".join(sorted(trace.name(guid) for guid in guids)) or "nobody"


def show_banner(trace: Trace) -> None:
    end = pull_end(trace)
    outcome = trace.of("end")[-1].get("out", "?") if trace.of("end") else "no end record"
    diff = DIFFICULTIES.get(trace.header.get("diff"), "?")
    print(f"{encounter_of(trace)} {diff}  {outcome} at {clock(end)}  {len(combat_deaths(trace))} death(s)")
    if not mine(trace):
        print(f"  not a {NAME} pull, every section below reads empty")


def show_phases(trace: Trace) -> None:
    print("PHASES")
    if not mine(trace):
        return
    steps = phase_steps(trace)
    if not steps:
        print(f"  {PHASE} never written")
        return
    print(f"    {'from':>9}  {'held':>9}  value")
    for value, start, stop in steps:
        print(f"    {clock(start):>9}  {clock(stop - start):>9}  {value}")


def show_barrier(trace: Trace) -> None:
    print("BARRIER")
    if not mine(trace):
        return
    report = barrier_drain(trace)
    if report["left"] is None:
        print("  no snapshot row of hers in phase 1")
        return
    if report["broke"] is not None:
        print(f"  broke at {clock(report['broke'])} from {report['left']:.1f}% mana")
    else:
        print(f"  never broke: {report['left']:.1f}% mana left at {clock(pull_end(trace))}")
    rates = []
    for busy, label in ((True, "adds up"), (False, "no add")):
        lost, ms = report["drain"][busy]
        if ms:
            rates.append(f"{lost / ms * 1000:.2f}%/s with {label} ({clock(ms)})")
    print(f"  drain {', '.join(rates) or 'unmeasured'}")
    holds = push_holds(trace)
    stops = ", ".join(f"{what} {count}" for what, count in sorted(holds["stops"].items()))
    wave = f", {holds['wave'] / 1000:.1f} s of it on {PUSH_WAVE}" if holds["wave"] is not None else ""
    print(f"  {PUSH} held {len(holds['spans'])} time(s) for {holds['held'] / 1000:.1f} s{wave};"
          f" {PUSH_STOP}: {stops or 'none'}")
    if holds["rush"] is not None:
        took = f", {(report['broke'] - holds['rush']) / 1000:.1f} s before the break" if report["broke"] else ""
        print(f"  {RUSH}: let go for the next wave at {clock(holds['rush'])}{took}")
    for role in ("ranged", "melee"):
        picks = report[role]
        total = sum(picks.values())
        if total:
            shares = sorted(picks.items(), key=lambda row: -row[1])
            print(f"  {role} picks in phase 1: " + ", ".join(f"{value} {held * 100 // total}%" for value, held in shares))


def show_pickup(trace: Trace) -> None:
    print("PICKUP")
    if not mine(trace):
        return
    rows = off_tank_stretches(trace)
    if not any(value == "2" for value, _, _ in phase_steps(trace)):
        print("  phase 2 never came")
        return
    end = pull_end(trace)
    total = sum((stop if stop is not None else end) - start for start, stop, _, _, _, _ in rows)
    early = sum(1 for row in rows if row[5] and row[5][1] < SHORT_TANK_MS)
    print(f"  {len(rows)} phase 2 span(s) of 1 s or more with her off a tank, {total / 1000:.1f} s in all,"
          f" {sum(row[4] for row in rows)} non-tank death(s) to her melee in them;"
          f" {early} off a tank she was on under {SHORT_TANK_MS // 1000} s")
    holds = open_holds(trace)
    stops = ", ".join(f"{what} {count}" for what, count in sorted(holds["stops"].items()))
    print(f"  {OPEN} held {len(holds['spans'])} time(s) for {holds['held'] / 1000:.1f} s;"
          f" {OPEN_STOP}: {stops or 'none'}")
    for start, stop, tank, pickup, dead, left in rows[:OFF_TANK_SHOWN]:
        landed = (f"{(stop - start) / 1000:.1f} s, then on {trace.name(tank)}" if stop is not None
                  else f"{(end - start) / 1000:.1f} s to the end")
        latch = (f"pickup {trace.name(pickup[0])}"
                 + (f" {pickup[1]} yd off" if pickup[1] is not None else "") + f" with {pickup[2]} add(s)"
                 if pickup else "no pickup")
        came = f"off {trace.name(left[0])} after {left[1] / 1000:.1f} s" if left else "from the break"
        print(f"  {clock(start)}  {came}; {landed}; {latch}; {dead} dead to her melee")


def show_targets(trace: Trace) -> None:
    print("TARGETS")
    if not mine(trace):
        return
    rows = target_time(trace)
    if not rows:
        print(f"  {TARGET} never written")
        return
    for value, (bots, held) in sorted(rows.items(), key=lambda row: -row[1][1]):
        print(f"  {value:<20} {bots:>3} bot(s)  {clock(held):>9} held in all")


def show_cc(trace: Trace) -> None:
    print("DOMINATE MIND")
    if not mine(trace):
        return
    rows = dominations(trace)
    if not rows:
        print("  nobody was dominated (10N casts none)")
        return
    for when, victim, casters, chain, free in rows:
        human = " human" if victim in trace.humans else ""
        duty = names(trace, casters) if casters else "no duty"
        landed = ", ".join(f"{spell} +{at - when} ms" for at, spell in chain) or "no CC"
        print(f"  {clock(when)}  {trace.name(victim)}{human}  duty {duty}  {landed}  free {free} ms")
    stops = collections.Counter(str(rec.get("txt")) for rec in trace.of("note") if rec.get("k") == SPLASH_STOP)
    print(f"  {SPLASH_STOP}: " + (", ".join(f"{what} {count}" for what, count in sorted(stops.items())) or "none"))


def wasted_kicks(trace: Trace) -> dict[str, collections.Counter]:
    bosses = boss_guids(trace)
    adds = {guid for guid, entry in trace.entries.items() if entry in ADDS}
    tank_death = first_tank_death(trace)
    cut = tank_death if tank_death is not None else pull_end(trace)
    kickable = FROSTBOLT | DEATHCHILL_BOLT | DEATHCHILL_BLAST
    windows: dict[int, list[tuple[int, int]]] = collections.defaultdict(list)
    for rec in trace.of("cast"):
        if rec.get("sp") in kickable and (rec.get("s") in bosses or rec.get("s") in adds):
            windows[rec["s"]].append((rec["t"], rec["t"] + int(rec.get("ct", 2000))))
    wasted = {"her": collections.Counter(), "adds": collections.Counter()}
    for rec in trace.of("cast"):
        target = rec.get("tgt")
        if (rec.get("sp") not in KICK_SPELLS or not 0 <= rec["t"] <= cut
                or (target not in bosses and target not in adds)):
            continue
        if not any(start <= rec["t"] <= stop for start, stop in windows.get(target, [])):
            wasted["her" if target in bosses else "adds"][KICK_SPELLS[rec["sp"]]] += 1
    return wasted


def show_kicks(trace: Trace) -> None:
    print("FROSTBOLT")
    if not mine(trace):
        return
    rows = frostbolts(trace)
    if not rows:
        print("  she began no Frostbolt (phase 2 never came)")
    else:
        unlatched = sum(1 for _, kickers in rows if not kickers)
        print(f"  {len(rows)} cast(s), {unlatched} with nobody latched as interrupter")
        for when, kickers in rows:
            print(f"  {clock(when)}  {names(trace, kickers)}")
    report = bolt_kicks(trace)
    tank_death = first_tank_death(trace)
    until = f"the first tank death at {clock(tank_death)}" if tank_death else f"the end at {clock(report['cut'])}"
    wasted = wasted_kicks(trace)
    print(f"WASTED KICKS (outside a Frostbolt or Deathchill cast, until {until})")
    for kind, label in (("her", "on her"), ("adds", "on adds")):
        spells = ", ".join(f"{spell} {count}" for spell, count in sorted(wasted[kind].items()))
        print(f"  {label}: {sum(wasted[kind].values())}" + (f" ({spells})" if spells else ""))
    print("DEATHCHILL BOLT")
    bolts = report["bolts"]
    if not bolts:
        print(f"  no adherent began one before {until}")
    else:
        kicked = [bolt for bolt in bolts if bolt[4]]
        print(f"  until {until}: {len(bolts)} cast(s),"
              f" {sum(1 for bolt in bolts if trace.role(bolt[2]) == 'tank')} on a tank,"
              f" {sum(1 for bolt in bolts if bolt[3])} landed, {len(kicked)} kicked;"
              f" {KICK} on {sum(1 for bolt in bolts if bolt[5])}, its holder kicked"
              f" {sum(1 for bolt in kicked if bolt[4][1] == bolt[5])}")
        spells = collections.Counter(bolt[4][2] for bolt in kicked)
        if spells:
            print("  kicks: " + ", ".join(f"{spell} {count}" for spell, count in sorted(spells.items())))
    print("DEATHCHILL BLAST")
    blasts = blast_kicks(trace)
    if not blasts:
        print("  no Empowered Adherent began one")
        return
    print(f"  {len(blasts)} cast(s), {sum(1 for row in blasts if row[2] is not None)} after a shroud,"
          f" {sum(1 for row in blasts if row[3])} landed, {sum(1 for row in blasts if row[4])} kicked;"
          f" {SHROUD_KICK} on {sum(1 for row in blasts if row[5] is not None)}")
    for when, add, shroud, landed, kick, holder, yards in blasts:
        shrouded = f"shroud {clock(shroud)}" if shroud is not None else "no shroud"
        outcome = "landed" if landed else "stopped"
        kicker = f"{kick[2]} by {trace.name(kick[1])}" if kick else "no kick"
        duty = (f"{SHROUD_KICK} {trace.name(holder)}" + (f" {yards} yd off" if yards is not None else "")
                if holder is not None else f"no {SHROUD_KICK}")
        print(f"  {clock(when)}  {trace.name(add)}  {shrouded}; {outcome}, {kicker}; {duty}")


def show_dodges(trace: Trace) -> None:
    print("DODGES")
    if not mine(trace):
        return
    rows = dodge_counts(trace)
    if not rows:
        print(f"  {DODGE} never left none")
        return
    for value, (entries, bots) in sorted(rows.items()):
        print(f"  {value:<10} {entries:>4} time(s) by {bots} bot(s)")


def show_defensives(trace: Trace) -> None:
    print("TANK DEFENSIVES")
    if not mine(trace):
        return
    rows = defensive_rows(trace)
    calls = human_calls(trace)
    if not rows and not calls:
        print(f"  {DEFENSIVE} never written")
        return
    for guid, row in sorted(rows.items(), key=lambda item: trace.name(item[0])):
        print(f"  {trace.name(guid):<14}" + ", ".join(f"{value} x{count}" for value, count in sorted(row.items())))
    for when, sender, spell in calls:
        print(f"  {clock(when)}  {trace.name(sender)} told a human tank: {spell}")


def show_brake(trace: Trace) -> None:
    print("THREAT BRAKE")
    if not mine(trace):
        return
    for key, what in ((BRAKE, "on her"), (ADD_CAP, "on a tank's fanatic"),
                      (FRESH, "on a Cult Fanatic no tank has held yet")):
        rows = brake_holds(trace, key)
        if not rows:
            print(f"  {key} never held a damage dealer")
            continue
        print(f"  {key}, {what}:")
        for guid, (times, held) in sorted(rows.items(), key=lambda item: trace.name(item[0])):
            print(f"    {trace.name(guid):<14}{times:>3} hold(s)  {clock(held):>9} held in all")


def duty_aimed(trace: Trace, casts: list[dict]) -> list[dict]:
    """The casts with each Shadowfury (logged with no target) or Intimidation (cast on the hunter) by an `ldw.stun`
    holder aimed at its duty's add; one by nobody on a duty is left out."""
    duties = holder_spans(trace, STUN, pull_end(trace))
    out = []
    for rec in casts:
        if rec.get("sp") in UNAIMED_STUNS:
            add = next((value for value, start, stop in duties.get(rec.get("s"), [])
                        if value != "0" and start <= rec["t"] <= stop + DUTY_GRACE_MS), None)
            if add is None or not add.isdigit():
                continue
            rec = {**rec, "tgt": int(add)}
        out.append(rec)
    return out


def stun_spans(trace: Trace, adds: set[int], stop: int) -> dict[int, list[tuple[int, int]]]:
    roster = roster_guids(trace)
    swings: dict[int, list[int]] = collections.defaultdict(list)
    for rec in trace.of("dmg"):
        if rec.get("s") in adds and not rec.get("sp"):
            swings[rec["s"]].append(rec["t"])
    for times in swings.values():
        times.sort()
    spans: dict[int, list[tuple[int, int]]] = collections.defaultdict(list)
    returns: dict[int, tuple[int, int]] = {}
    for rec in duty_aimed(trace, sorted(trace.of("cast"), key=lambda rec: rec["t"])):
        add, when = rec.get("tgt"), rec["t"]
        if add not in adds or rec.get("sp") not in STUN_MS or rec.get("s") not in roster:
            continue
        count, last = returns.get(add, (0, None))
        if last is None or when - last > STUN_DR_MS:
            count = 0
        if count >= STUN_DR_IMMUNE:
            continue
        after = swings.get(add, [])
        swing = bisect.bisect_right(after, when + STUN_SWING_GRACE_MS)
        until = min(when + (STUN_MS[rec["sp"]] >> count), after[swing] if swing < len(after) else stop, stop)
        if until <= when:
            continue
        if spans[add] and spans[add][-1][1] >= when:
            spans[add][-1] = (spans[add][-1][0], max(spans[add][-1][1], until))
        else:
            spans[add].append((when, until))
        returns[add] = (count + 1, until)
    return spans


def duty_casts(spans: dict[int, list[tuple[str, int, int]]], casts: list[dict]) -> tuple[int, int]:
    duties = [(guid, value, start, stop) for guid, rows in spans.items() for value, start, stop in rows if value != "0"]
    done = sum(1 for guid, value, start, stop in duties
               if any(rec.get("s") == guid and str(rec.get("tgt")) == value
                      and start <= rec["t"] <= stop + DUTY_GRACE_MS for rec in casts))
    return len(duties), done


def fanatic_control(trace: Trace) -> dict:
    end = pull_end(trace)
    roster = roster_guids(trace)
    cult = guids_of_entry(trace, CULT_FANATIC)
    stunned = stun_spans(trace, cult, end)
    held = covered = 0
    last = None
    for rec in sorted(trace.of("snap"), key=lambda rec: rec["t"]):
        if rec["t"] < 0:
            continue
        gap = rec["t"] - last if last is not None else 0
        last = rec["t"]
        for guid, row in snap_rows(rec).items():
            if guid in cult and row[5] > 0 and trace.role(row[7]) == "tank":
                held += gap
                covered += gap if any(start <= rec["t"] < stop for start, stop in stunned.get(guid, [])) else 0
    casts = duty_aimed(trace, [rec for rec in trace.of("cast") if rec.get("s") in roster])
    stuns = [rec for rec in casts if rec.get("sp") in STUNS and rec.get("tgt") in cult]
    misdirects = [rec for rec in casts if rec.get("sp") == MISDIRECTION]
    hands = [rec for rec in casts if rec.get("sp") == HAND_OF_SALVATION]
    caps = holder_spans(trace, ADD_CAP, end)
    capped = sum(1 for rec in hands
                 if any(value == "1" and start <= rec["t"] and stop >= rec["t"] - CAP_LOOKBACK_MS
                        for value, start, stop in caps.get(rec.get("tgt"), [])))
    owners: dict[int, int] = {}
    for rec in sorted(trace.of("note"), key=lambda rec: rec["t"]):
        if rec.get("k") == SHARE and str(rec.get("txt", "0")) != "0":
            owners.setdefault(rec.get("g"), int(rec["txt"]))
    return {"held": held, "stunned": covered,
            "stuns": collections.Counter(STUNS[rec["sp"]] for rec in stuns),
            "stun": duty_casts(holder_spans(trace, STUN, end), [rec for rec in casts if rec.get("sp") in STUNS]),
            "side": duty_casts(holder_spans(trace, SIDE_MISDIRECT, end), misdirects),
            "misdirects": len(misdirects),
            "salv": duty_casts(holder_spans(trace, SALVATION, end), hands),
            "hands": (len(hands), capped),
            "swaps": collections.Counter(str(rec.get("txt")) for rec in trace.of("note") if rec.get("k") == CAP_SWAP),
            "shares": collections.Counter(owners.values())}


def show_control(trace: Trace) -> None:
    print("FANATIC CONTROL")
    if not mine(trace):
        return
    report = fanatic_control(trace)
    held = report["held"]
    stuns = ", ".join(f"{name} {count}" for name, count in sorted(report["stuns"].items()))
    stunned = f", stunned {report['stunned'] / held:.0%} of it" if held else ""
    print(f"  Cult Fanatics on a tank {held / 1000:.0f} s{stunned}; stuns on them: {stuns or 'none'}")
    for key, what, field in ((STUN, "stun", "stun"), (SIDE_MISDIRECT, "side Misdirection", "side"),
                             (SALVATION, "Hand of Salvation", "salv")):
        duties, done = report[field]
        print(f"  {key}: {duties} {what} dut(ies), {done} cast by the holder on its unit")
    hands, capped = report["hands"]
    print(f"  Misdirections cast {report['misdirects']}; Hands of Salvation {hands}, {capped} on a dealer whose"
          f" {ADD_CAP} read 1 in the {CAP_LOOKBACK_MS // 1000} s before")
    swaps = ", ".join(f"{value} {count}" for value, count in sorted(report["swaps"].items()))
    print(f"  {CAP_SWAP}: {swaps or 'never written'}")
    shares = ", ".join(f"{trace.name(tank)} {count}"
                       for tank, count in sorted(report["shares"].items(), key=lambda item: trace.name(item[0])))
    print(f"  {SHARE}, loose fanatics first owned per tank: {shares or 'never written'}")


def show_adds(trace: Trace) -> None:
    print("ADDS")
    if not mine(trace):
        return
    report = add_handling(trace)
    if not report["waves"]:
        print("  no add rows in the snapshots")
        return
    tank_death = report["tank_death"]
    if tank_death is not None:
        cover = healer_cover(trace)["last"]
        healed = (f" ({trace.name(cover[0])}, {cover[1]:.1f} healer(s) in {HEAL_REACH:.0f} yd over its last"
                  f" {LAST_STRETCH_MS // 1000} s, {cover[2]} at the fewest)" if cover else "")
        print(f"  first tank death {clock(tank_death)}{healed}: losses and deaths below stop there")
        blows = last_blows(trace)
        if blows:
            tank, taken, sources, landed = blows
            top = ", ".join(f"{source} {amount // 1000}k" for source, amount in sources[:BLOWS_SHOWN])
            print(f"  {trace.name(tank)} took {taken // 1000}k over its last {LAST_STRETCH_MS // 1000} s"
                  f" ({top or 'no hit recorded'}), healed {landed // 1000}k")
    load = tank_load(trace)
    if load:
        print("  held until " + ("then" if tank_death is not None else "the end") + ": "
              + "; ".join(f"{trace.name(tank)} ({side}) {fanatic / alive:.2f} fanatic(s), {adherent / alive:.2f}"
                          f" adherent(s)" for tank, side, alive, fanatic, adherent in load))
    for when, points, holds, tanks in report["waves"][:WAVES_SHOWN]:
        spread = ", ".join(f"{count} {point}" for point, count in sorted(points.items()))
        taken = sorted(hold for hold in holds if hold is not None)
        never = len(holds) - len(taken)
        pickup = (f"first tank hold median {taken[len(taken) // 2] / 1000:.1f} s, slowest {taken[-1] / 1000:.1f} s"
                  if taken else "no tank hold")
        standing = ", ".join(f"{trace.name(tank)} {yards} yd from {door}" for tank, door, yards in tanks)
        print(f"  wave {clock(when)}  {len(holds)} adds: {spread}  {pickup}, {never} never held"
              + (f"; tanks {standing}" if standing else ""))
    if len(report["waves"]) > WAVES_SHOWN:
        print(f"  ... {len(report['waves']) - WAVES_SHOWN} more wave(s)")
    kept, released = stale_stand_walks(trace)
    print(f"  stand walks kept past the stand's end: {len(kept)} of {STALE_WALK_MS / 1000:.0f} s or more"
          + (f", median {statistics.median(kept) / 1000:.1f} s" if kept else "") + f"; {released} released")
    entrance = entrance_misdirects(trace, report)
    if entrance:
        fewest, ties, owned = entrance_owners(entrance)
        sides = door_sides(trace)
        spread = ", ".join(f"{trace.name(tank)} ({sides.get(tank, '?')}) {count}"
                           for tank, count in sorted(owned.items()))
        print(f"  entrance adds {len(entrance)}, on the tank holding fewest {fewest} ({ties} tied): {spread or 'none'}")
    for when, add, owner, duty, cast, hold, load in entrance[:ENTRANCE_SHOWN]:
        kind = ADDS.get(trace.entries.get(add), "?")
        others = ", ".join(f"{trace.name(tank)} {held}" for tank, held in sorted(load.items()) if tank != owner)
        holding = (f" holding {load[owner]}" + (f" ({others})" if others else "")) if owner in load else ""
        duty_text = ", ".join(f"{trace.name(hunter)} +{(start - when) / 1000:.1f} s" for start, hunter in duty)
        cast_text = (f"cast by {trace.name(cast[1])} on {trace.name(cast[2])} +{(cast[0] - when) / 1000:.1f} s"
                     if cast else "no Misdirection cast")
        hold_text = (f"held by {trace.name(hold[1])} +{(hold[0] - when) / 1000:.1f} s" if hold else "never held")
        print(f"  entrance {kind} {clock(when)}: its tank {trace.name(owner) if owner else 'none'}{holding};"
              f" duty {duty_text or 'none'}; {cast_text}; {hold_text}")
    losses = report["losses"]
    hitting = sum(1 for loss in losses if loss[4])
    elsewhere = sum(1 for loss in losses if loss[5])
    roles = collections.Counter(trace.role(loss[3]) for loss in losses)
    lost_kinds = collections.Counter(ADDS.get(trace.entries.get(loss[1]), "?") for loss in losses)
    print(f"  lost by a tank {len(losses)}x ({', '.join(f'{n} {kind}' for kind, n in sorted(lost_kinds.items()))};"
          f" {', '.join(f'{n} to {role}' for role, n in sorted(roles.items()))}):"
          f" {hitting} to the unit hitting it, tank on another target in {elsewhere}")
    picks, capped = fanatic_losses(trace, report)
    if picks:
        print(f"  fanatic losses by the tank's pick: {', '.join(f'{v} {n}' for v, n in sorted(picks.items()))};"
              f" to a bot capped on a fanatic in the {CAP_LOOKBACK_MS // 1000} s before: {capped}")
    deaths = report["deaths"]
    lost = sum(1 for death in deaths if death[3])
    kinds = collections.Counter(ADDS.get(trace.entries.get(death[2]), "?") for death in deaths)
    print(f"  non-tank deaths to adds: {len(deaths) - lost} never held, {lost} lost by a tank"
          + (f" ({', '.join(f'{n} {kind}' for kind, n in sorted(kinds.items()))})" if deaths else ""))


def show_shades(trace: Trace) -> None:
    print("SHADES")
    if not mine(trace):
        return
    report = shade_blasts(trace)
    if not report["shades"]:
        print("  no Vengeful Shade (phase 2 never came)")
        return
    blasts = report["blasts"]
    pinned = sum(1 for blast in blasts if blast[4])
    print(f"  {report['shades']} shade(s), {len(blasts)} blast(s): {sum(blast[2] for blast in blasts)} hit(s),"
          f" {sum(blast[3] for blast in blasts)} death(s); victim mid-cast in {pinned};"
          f" {report['holds']} shade-cast hold veto(es), {report['breaks']} cast break(s),"
          f" {report['escapes']} Blink or Disengage while chased")
    for when, victim, hits, dead, pinning in blasts[:BLASTS_SHOWN]:
        cast = f"mid-cast {trace.spell(pinning[1])} from {clock(pinning[0])}" if pinning else "free"
        print(f"  {clock(when)}  {trace.name(victim)} ({trace.role(victim)})  {hits} hit, {dead} dead  {cast}")
    if len(blasts) > BLASTS_SHOWN:
        print(f"  ... {len(blasts) - BLASTS_SHOWN} more")
    frees = shade_frees(trace)
    duties, done = frees["free"]
    names = ", ".join(f"{name} {count}" for name, count in sorted(frees["frees"].items()))
    print(f"  victims slowed by a volley at the unroot: {frees['slowed']} of {frees['shades']};"
          f" {FREE}: {duties} dut(ies), {done} cast by the holder; on a chased victim: {names or 'none'}")
    escapes = ", ".join(f"{name} {count}" for name, count in sorted(frees["escapes"].items()))
    print(f"  {ESCAPE}: {escapes or 'none'}; {frees['clean']} with no blast from the shade after")


def kite_spans(trace: Trace) -> list[tuple[int, int, int]]:
    deaths = collections.defaultdict(list)
    for rec in trace.of("death"):
        deaths[rec.get("g")].append(rec["t"])
    spans = []
    for guid, rows in holder_spans(trace, KITE, pull_end(trace)).items():
        for value, start, stop in rows:
            if value == "1":
                spans.append((start, min([stop] + [when for when in deaths[guid] if start <= when < stop]), guid))
    return sorted(spans)


def kite_watch(trace: Trace) -> dict:
    born = {rec.get("s"): rec["t"] for rec in trace.of("cast") if rec.get("sp") == DARK_TRANSFORMATION}
    spans = kite_spans(trace)

    def kiting(guid, when: int) -> bool:
        return any(holder == guid and start <= when < stop for start, stop, holder in spans)

    charges = [(rec["t"], rec.get("g"), rec["a"]) for rec in trace.of("act")
               if rec.get("a") in CHARGE_ACTIONS and rec.get("vd") == "OK" and kiting(rec.get("g"), rec["t"])]
    swings = [(rec["t"], rec.get("d"), kiting(rec.get("d"), rec["t"]), rec.get("ok", 0) > 0)
              for rec in trace.of("dmg")
              if rec.get("s") in born and rec["t"] >= born[rec["s"]] and not rec.get("sp")]
    kills = [(rec["t"], rec.get("d")) for rec in trace.of("dmg")
             if rec.get("s") in born and rec["t"] >= born[rec["s"]] and rec.get("ok", 0) > 0]
    stalls = [(rec["t"], rec.get("g")) for rec in trace.of("act")
              if rec.get("a") == KITE_ACTION and rec.get("vd") == "FAILED"]
    hops = [rec for rec in trace.of("move") if rec.get("by") == KITE_ACTION and rec.get("ok")]
    casts = [rec for rec in trace.of("cast")
             if rec.get("ct", 0) > 0 and not rec.get("tr") and kiting(rec.get("s"), rec["t"])]
    near, unkited = kite_exposure(trace, born, kiting)
    roster = roster_guids(trace)
    snares = [rec for rec in trace.of("cast")
              if rec.get("tgt") in born and rec.get("s") in roster
              and trace.spells.get(rec.get("sp"), "") in SNARE_NAMES and rec["t"] >= born[rec["tgt"]]]
    stuns = [rec for rec in duty_aimed(trace, trace.of("cast"))
             if rec.get("sp") in STUNS and rec.get("tgt") in born and rec["t"] >= born[rec["tgt"]]]
    return {"snare": duty_casts(holder_spans(trace, SNARE, pull_end(trace)), snares),
            "snares": collections.Counter(trace.spells[rec["sp"]] for rec in snares),
            "stuns": collections.Counter(STUNS[rec["sp"]] for rec in stuns),
            "born": born, "spans": spans, "charges": charges, "swings": swings, "kills": kills,
            "turns": deformed_turns(trace, born), "stalls": stalls,
            "kited_swings": kited_swing_spots(trace, [(when, victim) for when, victim, kiting, _ in swings if kiting]),
            "hops": len(hops), "platform_hops": sum(1 for rec in hops if on_platform_at(rec.get("x", 0.0),
                                                                                        rec.get("y", 0.0))),
            "kite_casts": len(casts), "near": near, "unkited": unkited,
            "kill_rows": deformed_kill_rows(trace, born, kiting)}


def kite_exposure(trace: Trace, born: dict[int, int], kiting) -> tuple[int, int]:
    tanks = {guid for guid in roster_guids(trace) if trace.role(guid) == "tank"}
    bosses = boss_guids(trace)
    broke = break_ms(trace)
    her = None
    near_open: set[tuple[int, int]] = set()
    near = 0
    unkited_open: dict[int, int] = {}
    unkited = 0
    for rec in trace.of("snap"):
        when = rec["t"]
        rows = snap_rows(rec)
        boss = her_row(rows, bosses)
        her = boss[7] if boss and boss[7] else her
        holds_her = her if broke is not None and when >= broke else None
        for add, birth in born.items():
            row = rows.get(add)
            if row is None or when < birth:
                continue
            victim = row[7] if row[5] > 0 else 0
            for tank in tanks:
                other = rows.get(tank)
                close = (row[5] > 0 and other is not None and other[5] > 0 and victim != tank
                         and math.hypot(row[1] - other[1], row[2] - other[2]) <= KITE_NEAR_YARDS)
                if close and (tank, add) not in near_open:
                    near_open.add((tank, add))
                    near += 1
                elif not close:
                    near_open.discard((tank, add))
            if victim in tanks and victim != holds_her and not kiting(victim, when):
                unkited_open.setdefault(add, when)
            elif add in unkited_open and when - unkited_open.pop(add) >= UNKITED_MS:
                unkited += 1
    end = pull_end(trace)
    unkited += sum(1 for start in unkited_open.values() if end - start >= UNKITED_MS)
    return near, unkited


def deformed_kill_rows(trace: Trace, born: dict[int, int], kiting) -> list[tuple[int, int, str, bool, float | None]]:
    kills = [rec for rec in trace.of("dmg")
             if rec.get("s") in born and rec["t"] >= born[rec["s"]] and rec.get("ok", 0) > 0]
    tracks: dict[int, list[tuple[int, list]]] = collections.defaultdict(list)
    wanted = {rec.get("s") for rec in kills} | {rec.get("d") for rec in kills}
    for rec in trace.of("snap"):
        for guid, row in snap_rows(rec).items():
            if guid in wanted:
                tracks[guid].append((rec["t"], row))

    def last(guid: int, when: int) -> list | None:
        track = tracks.get(guid, [])
        index = bisect.bisect_right([stamp for stamp, _ in track], when) - 1
        return track[index][1] if index >= 0 else None

    out = []
    for rec in kills:
        add, victim = last(rec.get("s"), rec["t"]), last(rec.get("d"), rec["t"])
        yards = math.hypot(add[1] - victim[1], add[2] - victim[2]) if add and victim else None
        spell = trace.spell(rec["sp"]) if rec.get("sp") else "melee"
        out.append((rec["t"], rec.get("d"), spell, kiting(rec.get("d"), rec["t"]), yards))
    return out


def kited_swing_spots(trace: Trace, swings: list[tuple[int, int]]) -> list[tuple[bool, float]]:
    victims = {victim for _, victim in swings}
    rows: dict[int, list[tuple[int, list]]] = collections.defaultdict(list)
    for rec in trace.of("snap"):
        for row in rec.get("u", []):
            if row[0] in victims and len(row) > 8:
                rows[row[0]].append((rec["t"], row))
    out = []
    for when, victim in swings:
        track = rows.get(victim, [])
        index = bisect.bisect_right([stamp for stamp, _ in track], when) - 1
        if index < 0:
            continue
        row = track[index][1]
        out.append((not row[8], math.hypot(row[1] - ROOM_CENTER[0], row[2] - ROOM_CENTER[1])))
    return out


def deformed_turns(trace: Trace, born: dict[int, int]) -> list[tuple[int, int | None, int, int | None]]:
    open_at: dict[int, tuple[int, int]] = {}
    turns = []
    for rec in trace.of("snap"):
        for row in rec.get("u", []):
            add = row[0]
            if add not in born or rec["t"] < born[add] or len(row) <= 7 or not row[7]:
                continue
            role = trace.role(row[7])
            if role in NON_TANK and add not in open_at:
                open_at[add] = (rec["t"], row[7])
            elif role == "tank" and add in open_at:
                start, victim = open_at.pop(add)
                turns.append((start, rec["t"], victim, row[7]))
    turns += [(start, None, victim, None) for start, victim in open_at.values()]
    return sorted(turns, key=lambda turn: turn[0])


def show_kite(trace: Trace) -> None:
    print("KITE")
    if not mine(trace):
        return
    report = kite_watch(trace)
    if not report["born"]:
        print("  no Deformed Fanatic")
        return
    held = sum(stop - start for start, stop, _ in report["spans"])
    print(f"  {len(report['born'])} Deformed, {KITE} held {held / 1000:.0f} s over {len(report['spans'])} span(s)")
    groups = collections.defaultdict(lambda: [0, 0])
    for _, victim, kiting, dead in report["swings"]:
        group = "a kiting tank" if kiting else "another tank" if trace.role(victim) == "tank" else "others"
        groups[group][0] += 1
        groups[group][1] += dead
    print("  its melee: " + (", ".join(f"{count} on {group} ({dead} dead)" for group, (count, dead)
                                       in sorted(groups.items())) or "no swing landed"))
    spots = report["kited_swings"]
    print(f"  on a kiting tank: {sum(1 for standing, _ in spots if standing)} of {len(spots)} swing(s) while it stood,"
          f" {sum(1 for _, yards in spots if yards >= KITE_OPEN_YARDS)} {KITE_OPEN_YARDS:.0f} yd or more from the"
          f" room's middle; kite spot not found {len(report['stalls'])} time(s)")
    print(f"  kite hops onto her platform: {report['platform_hops']} of {report['hops']};"
          f" cast-time casts while kiting: {report['kite_casts']}")
    print(f"  on a tank not holding {KITE}: {report['unkited']} time(s) for {UNKITED_MS // 1000} s or more;"
          f" a tank within {KITE_NEAR_YARDS:.0f} yd of it on another: {report['near']} time(s)")
    tank_death = first_tank_death(trace)
    early = [victim for when, victim in report["kills"] if tank_death is None or when <= tank_death]
    roles = collections.Counter(trace.role(victim) for victim in early)
    print(f"  its kills: {len(early)} before the first tank death"
          + (" (" + ", ".join(f"{role} {count}" for role, count in sorted(roles.items())) + ")" if roles else "")
          + f", {len(report['kills']) - len(early)} after")
    kinds = collections.Counter(action for _, _, action in report["charges"])
    print(f"  charges while kiting: {len(report['charges'])}"
          + (" (" + ", ".join(f"{action} {count}" for action, count in sorted(kinds.items())) + ")" if kinds else ""))
    turns = report["turns"]
    taken = [stop - start for start, stop, _, tank in turns if tank]
    print(f"  on a non-tank: {len(turns)} time(s)"
          + (f", back on a tank in {len(taken)} after a median {statistics.median(taken) / 1000:.1f} s" if taken else ""))
    picks = sum(1 for rec in trace.of("note")
                if rec.get("k") == TARGET and rec.get("txt") == "deformed" and trace.role(rec.get("g")) == "melee")
    walks, walkers = dodge_counts(trace).get("deformed", (0, 0))
    breaks = sum(1 for rec in trace.of("note") if rec.get("k") == CAST_BREAK and rec.get("txt") == "deformed")
    print(f"  non-tanks: melee picked it {picks} time(s), walked out of its reach {walks} time(s) by {walkers} bot(s),"
          f" {breaks} cast(s) broken")
    duties, done = report["snare"]
    snares = ", ".join(f"{name} {count}" for name, count in sorted(report["snares"].items()))
    stuns = ", ".join(f"{name} {count}" for name, count in sorted(report["stuns"].items()))
    print(f"  {SNARE}: {duties} dut(ies), {done} cast by the holder; snares on it: {snares or 'none'};"
          f" stuns on it: {stuns or 'none'}")
    for start, stop, tank in report["spans"][:KITES_SHOWN]:
        hits = [dead for when, victim, _, dead in report["swings"] if victim == tank and start <= when < stop]
        charged = sum(1 for when, guid, _ in report["charges"] if guid == tank and start <= when < stop)
        print(f"  {clock(start)}  {trace.name(tank)}  kite {(stop - start) / 1000:.1f} s  {len(hits)} swing(s)"
              f"{'  dead' if any(hits) else ''}{f'  {charged} charge(s)' if charged else ''}")
    if len(report["spans"]) > KITES_SHOWN:
        print(f"  ... {len(report['spans']) - KITES_SHOWN} more")
    for when, victim, spell, kited, yards in report["kill_rows"][:KITES_SHOWN]:
        off = f"  {yards:.1f} yd" if yards is not None else ""
        print(f"  kill {clock(when)}  {trace.name(victim)} ({trace.role(victim)},"
              f" {'kiting' if kited else 'not kiting'})  {spell}{off}")
    if len(report["kill_rows"]) > KITES_SHOWN:
        print(f"  ... {len(report['kill_rows']) - KITES_SHOWN} more kill(s)")


def show_cheats(trace: Trace) -> None:
    print("CHEATS")
    if not mine(trace):
        return
    rows = own_cheats(trace)
    if not rows:
        print("  no ldw.* or icc.* cheat fired")
        return
    for key, entry in rows:
        targets = entry["targets"] - {0}
        print(f"  {key}  {entry['n']} use(s) from {clock(entry['first'])}  by {names(trace, entry['bots'])}"
              f"  on {names(trace, targets) if targets else 'self'}")


def show_cleave(trace: Trace) -> None:
    print("CLEAVE")
    if not mine(trace):
        return
    report = cleave_hits(trace)
    tank_death = first_tank_death(trace)
    until = f"the first tank death at {clock(tank_death)}" if tank_death else f"the end at {clock(report['cut'])}"
    hits = report["bystanders"]
    if not report["casts"]:
        print(f"  no Shadow Cleave landed before {until}")
        return
    roles = collections.Counter(trace.role(guid) for _, guid, _, _ in hits)
    split = ", ".join(f"{role} {roles[role]}" for role in sorted(roles)) or "none"
    print(f"  until {until}: {report['casts']} cleave(s), {len(hits)} bystander hit(s) ({split}),"
          f" {sum(1 for hit in hits if hit[2])} dead")
    if hits:
        states = collections.Counter(hit[3] for hit in hits)
        print("  the bystander's ldw.cleave at the hit: "
              + ", ".join(f"{value} {count}" for value, count in sorted(states.items())))
    stands = ", ".join(f"{value} {entries} time(s) by {bots} bot(s)"
                       for value, (entries, bots) in sorted(report["stands"].items()))
    print(f"  {CLEAVE}: {stands or 'never left clear'}")
    for when, guid, dead, held in hits[:CLEAVE_SHOWN]:
        print(f"  {clock(when)}  {trace.name(guid)} ({trace.role(guid)})  {held}{'  dead' if dead else ''}")
    if len(hits) > CLEAVE_SHOWN:
        print(f"  ... {len(hits) - CLEAVE_SHOWN} more")


def show_healers(trace: Trace) -> None:
    print("HEALERS")
    if not mine(trace):
        return
    report = healer_cover(trace)
    tank_death = first_tank_death(trace)
    until = f"the first tank death at {clock(tank_death)}" if tank_death else f"the end at {clock(report['cut'])}"
    if report["held"]:
        print(f"  until {until}: tanks held adds or her {clock(report['held'])} in all,"
              f" {report['bare'] * 100 // report['held']}% of it with no healer in {HEAL_REACH:.0f} yd,"
              f" {report['near'] / report['held']:.1f} healer(s) in {HEAL_REACH:.0f} yd on average")
    else:
        print(f"  until {until}: no tank held an add or her")
    if report["last"]:
        tank, mean, fewest = report["last"]
        print(f"  {trace.name(tank)}, the first tank to die: {mean:.1f} healer(s) in {HEAL_REACH:.0f} yd"
              f" over its last {LAST_STRETCH_MS // 1000} s, {fewest} at the fewest")
    stands = ", ".join(f"{value} {entries} time(s) by {bots} bot(s)"
                       for value, (entries, bots) in sorted(report["stands"].items()))
    print(f"  {HEAL}: {stands or 'never left in'}")


def show_platform(trace: Trace) -> None:
    print("PLATFORM")
    if not mine(trace):
        return
    report = platform_stay(trace)
    if not report["snaps"]:
        print(f"  no phase 1 snapshot from {PLATFORM_FROM_MS // 1000} s")
        return
    shares = ", ".join(f"{role} {report['on'][role] * 100 // total}%"
                       for role, total in sorted(report["total"].items()))
    print(f"  phase 1 from {PLATFORM_FROM_MS // 1000} s, {report['snaps']} snapshots: on her platform {shares}")
    off = sum(report["off_by"].values())
    for (role, mover), count in report["off_by"].most_common(PLATFORM_MOVERS_SHOWN):
        print(f"    off, {role}, last moved by {mover}: {count * 100 // off}% of off snapshots")
    if report["heal_far"]:
        print(f"  healers off it with a tank over {PLATFORM_HEAL_REACH:.0f} yd from it: {report['heal_far']} snapshot(s)")
    for holder, count in report["far"].most_common():
        print(f"  tank over {PLATFORM_HEAL_REACH:.0f} yd from it, {ROLE} {holder}:"
              f" {count * 100 // report['snaps']}% of snapshots")


def break_ms(trace: Trace) -> int | None:
    return next((start for value, start, _ in phase_steps(trace) if value == "2"), None)


def pull_progress(trace: Trace) -> tuple[float, str] | None:
    hers = guids_of_entry(trace, ENTRY)
    broke = break_ms(trace)
    health, mana = [], []
    for rec in trace.of("snap"):
        if rec["t"] < 0:
            continue
        for row in rec.get("u", []):
            if row[0] not in hers or len(row) <= 6:
                continue
            if broke is not None and rec["t"] >= broke:
                health.append(row[5])
            else:
                mana.append(row[6])
    if health:
        return float(min(health)), f"{min(health):.0f}%"
    if broke is not None:
        return 100.0, "barrier broken"
    if mana:
        return 100.0 + min(mana), f"barrier up, {min(mana):.0f}% mana"
    return None


def snap_rows(rec: dict) -> dict[int, list]:
    return {row[0]: row for row in rec.get("u", []) if len(row) > 7}


def her_row(rows: dict[int, list], bosses: set[int]) -> list | None:
    return next((rows[guid] for guid in bosses if guid in rows), None)


def verdict(ok: bool) -> str:
    return "pass" if ok else "FAIL"


def casts_named(trace: Trace, wanted: set[str]) -> list[dict]:
    roster = roster_guids(trace)
    return sorted((rec for rec in trace.of("cast")
                   if rec.get("s") in roster and trace.spells.get(rec.get("sp"), "") in wanted),
                  key=lambda rec: rec["t"])


def guide_pickup(trace: Trace) -> tuple[str, str]:
    broke = break_ms(trace)
    if broke is None:
        return "n/a", "no phase 2"
    bosses = boss_guids(trace)
    for rec in trace.of("snap"):
        if rec["t"] < broke:
            continue
        her = her_row(snap_rows(rec), bosses)
        if her and her[7] and trace.role(her[7]) == "tank":
            took = rec["t"] - broke
            return verdict(took <= GUIDE_PICKUP_MS), f"{trace.name(her[7])} after {took / 1000:.1f} s"
    return "FAIL", "never on a tank"


def role_at(spans: list[tuple[str, int, int]], when: int) -> str | None:
    return next((value for value, start, stop in spans if start <= when < stop), None)


def phase_two_holds(trace: Trace, broke: int,
                    roles: dict[int, list[tuple[str, int, int]]]) -> tuple[dict[int, int], int]:
    bosses = boss_guids(trace)
    snaps = [rec for rec in trace.of("snap") if rec["t"] >= broke]
    held: dict[int, int] = collections.Counter()
    on_adds = 0
    for rec, after in zip(snaps, snaps[1:]):
        her = her_row(snap_rows(rec), bosses)
        if her and her[5] > 0 and trace.role(her[7]) == "tank":
            gap = after["t"] - rec["t"]
            held[her[7]] += gap
            on_adds += gap if role_at(roles.get(her[7], []), rec["t"]) == "adds" else 0
    return dict(held), on_adds


def guide_two_tanks(trace: Trace) -> tuple[str, str]:
    tanks = sorted(guid for guid in roster_guids(trace) if trace.role(guid) == "tank")
    if len(tanks) < 3:
        return "n/a", f"{len(tanks)} tank(s)"
    broke = break_ms(trace)
    if broke is None:
        return "n/a", "no phase 2"
    roles = holder_spans(trace, ROLE, pull_end(trace))
    held, on_adds = phase_two_holds(trace, broke, roles)
    total = sum(held.values())
    if not total:
        return "FAIL", "never on a tank"
    shares = sorted(((held.get(tank, 0) / total, tank) for tank in tanks), reverse=True)
    text = ", ".join(f"{trace.name(tank)} {share:.0%}" for share, tank in shares)
    if roles:
        share = on_adds / total
        return verdict(share < THIRD_TANK_SHARE), f"on the add tank {share:.0%}; {text}"
    third = sum(share for share, _ in shares[2:])
    return verdict(third < THIRD_TANK_SHARE), text


def guide_center(trace: Trace) -> tuple[str, str]:
    broke = break_ms(trace)
    if broke is None:
        return "n/a", "no phase 2"
    bosses = boss_guids(trace)
    yards = []
    for rec in trace.of("snap"):
        if rec["t"] < broke + CENTER_SETTLE_MS:
            continue
        rows = snap_rows(rec)
        her = her_row(rows, bosses)
        if her and her[5] > 0:
            tank = rows.get(her[7]) if trace.role(her[7]) == "tank" else None
            anchor = tank or her
            yards.append(math.hypot(anchor[1] - ROOM_CENTER[0], anchor[2] - ROOM_CENTER[1]))
    if not yards:
        return "n/a", f"phase 2 under {CENTER_SETTLE_MS // 1000} s"
    middle = statistics.median(yards)
    return verdict(middle <= CENTER_PASS_YARDS), f"median {middle:.0f} yd off it over {len(yards)} snapshots"


def phase_two_waves(trace: Trace, broke: int) -> list[tuple[int, str, dict[int, list]]]:
    adds = {guid for guid, entry in trace.entries.items() if entry in ADDS}
    seen: set[int] = set()
    waves: list[tuple[int, str, dict[int, list]]] = []
    for rec in trace.of("snap"):
        rows = snap_rows(rec)
        fresh = [row for guid, row in rows.items() if guid in adds and guid not in seen and row[5] > 0]
        seen.update(row[0] for row in fresh)
        doors = [spawn_point(row[1], row[2]) for row in fresh]
        doors = [door for door in doors if door != "entrance"]
        if rec["t"] < broke or not doors:
            continue
        if waves and rec["t"] - waves[-1][0] <= WAVE_GAP_MS:
            continue
        waves.append((rec["t"], max(set(doors), key=doors.count), rows))
    return waves


def guide_add_door(trace: Trace) -> tuple[str, str]:
    if trace.header.get("diff") != HEROIC_25:
        return "n/a", "25-man heroic only"
    broke = break_ms(trace)
    if broke is None:
        return "n/a", "no phase 2"
    bosses = boss_guids(trace)
    yards = []
    for _, door, rows in phase_two_waves(trace, broke):
        her = her_row(rows, bosses)
        near = [min(math.hypot(row[1] - x, row[2] - y) for x, y in (WAIT_STANDS[door], DOOR_STANDS[door]))
                for guid, row in rows.items()
                if trace.role(guid) == "tank" and row[5] > 0 and (not her or her[7] != guid)]
        if near:
            yards.append(min(near))
    if not yards:
        return "n/a", "no phase 2 wave"
    middle = statistics.median(yards)
    each = ", ".join(f"{value:.0f}" for value in yards)
    return verdict(middle <= DOOR_PASS_YARDS), f"median {middle:.0f} yd ({each}) over {len(yards)} wave(s)"


def guide_push(trace: Trace) -> tuple[str, str]:
    broke = break_ms(trace)
    if broke is None:
        return "n/a", "no phase 2"
    adds = {guid for guid, entry in trace.entries.items() if entry in ADDS}
    before = [rec for rec in trace.of("snap") if rec["t"] < broke]
    rows = snap_rows(before[-1]) if before else {}
    live = sum(1 for guid, row in rows.items() if guid in adds and row[5] > 0)
    held = sum(stop - start for value, start, stop in latch_spans(trace, PUSH, pull_end(trace)) if value == "1")
    text = f"{live} add(s) up" + (f", {PUSH} held {held / 1000:.1f} s" if held else "")
    return verdict(live == 0), text


def guide_lust(trace: Trace) -> tuple[str, str]:
    casts = casts_named(trace, LUST)
    broke = break_ms(trace)
    if not casts:
        return ("n/a", "none cast, no phase 2") if broke is None else ("FAIL", "none cast")
    first = casts[0]
    when = first["t"]
    bosses = boss_guids(trace)
    before = [rec for rec in trace.of("snap") if rec["t"] <= when]
    her = her_row(snap_rows(before[-1]), bosses) if before else None
    on_tank = bool(her) and trace.role(her[7]) == "tank"
    after = broke is not None and when >= broke
    where = f"{(when - broke) / 1000:.1f} s after the break" if after else "in phase 1"
    text = f"{trace.spells.get(first['sp'])} {clock(when)}, {where}, her on {'a tank' if on_tank else 'no tank'}"
    return verdict(after and on_tank), text


def guide_purge(trace: Trace) -> tuple[str, str]:
    adds = {guid for guid, entry in trace.entries.items() if entry in ADDS}
    mights = [(rec["t"], rec.get("s")) for rec in trace.of("cast")
              if rec.get("sp") == VAMPIRIC_MIGHT and rec.get("s") in adds and not rec.get("tr")]
    if not mights:
        return "n/a", "no Vampiric Might"
    answers = [rec for rec in casts_named(trace, PURGES) if rec.get("tgt") in adds]
    last_seen: dict[int, int] = {}
    for rec in trace.of("snap"):
        for guid, row in snap_rows(rec).items():
            if guid in adds and row[5] > 0:
                last_seen[guid] = rec["t"]
    used: dict[str, int] = collections.Counter()
    answered = owed = 0
    for when, add in mights:
        answer = next((rec for rec in answers if rec.get("tgt") == add and when <= rec["t"] <= when + PURGE_MS),
                      None)
        if answer:
            answered += 1
            used[trace.spells.get(answer["sp"], "?")] += 1
        if answer or last_seen.get(add, 0) >= when + PURGE_MS:
            owed += 1
    if not owed:
        return "n/a", f"{len(mights)} cast, every add dead within {PURGE_MS // 1000} s"
    spells = ", ".join(f"{name} {count}" for name, count in sorted(used.items()))
    gone = len(mights) - owed
    return (verdict(answered / owed >= PURGE_PASS), f"{answered}/{owed}" + (f" ({spells})" if spells else "")
            + (f", {gone} on an add dead within {PURGE_MS // 1000} s" if gone else ""))


def guide_blast(trace: Trace) -> tuple[str, str]:
    adds = {guid for guid, entry in trace.entries.items() if entry in ADDS}
    casts = [rec for rec in trace.of("cast") if rec.get("sp") in DEATHCHILL_BLAST and rec.get("s") in adds]
    if not casts:
        return "n/a", "no Deathchill Blast"
    hits: dict[int, list[int]] = collections.defaultdict(list)
    for rec in trace.of("dmg"):
        if rec.get("sp") in DEATHCHILL_BLAST:
            hits[rec.get("s")].append(rec["t"])
    kicks = [rec for rec in trace.of("cast") if rec.get("sp") in KICK_SPELLS]
    landed = kicked = 0
    for rec in casts:
        when, add = rec["t"], rec.get("s")
        stop = when + int(rec.get("ct", 2000))
        landed += any(when <= stamp <= stop + BOLT_FLIGHT_MS for stamp in hits.get(add, []))
        kicked += any(kick.get("tgt") == add and when <= kick["t"] <= stop for kick in kicks)
    return verdict(landed == 0), f"{landed}/{len(casts)} landed, {kicked} kicked"


def guide_risen(trace: Trace) -> tuple[str, str]:
    rises = [(rec["t"], rec.get("s"), RISEN[rec["sp"]]) for rec in trace.of("cast") if rec.get("sp") in RISEN]
    if not rises:
        return "n/a", "no add rose"
    end = pull_end(trace)
    last_seen: dict[int, int] = {}
    for rec in trace.of("snap"):
        for guid, row in snap_rows(rec).items():
            if row[5] > 0:
                last_seen[guid] = rec["t"]
    alive: dict[str, list[int]] = collections.defaultdict(list)
    quick = 0
    for when, add, kind in rises:
        dead = last_seen.get(add)
        if dead is None or dead < when or end - dead < VANISHED_MS:
            continue
        alive[kind].append(dead - when)
        quick += dead - when <= RISEN_MS
    share = quick / len(rises)
    medians = ", ".join(f"{kind} median {statistics.median(times) / 1000:.0f} s"
                        for kind, times in sorted(alive.items()))
    return verdict(share >= RISEN_PASS), f"{quick}/{len(rises)}" + (f" ({medians})" if medians else "")


def dominate_windows(trace: Trace) -> list[tuple[int, int, int]]:
    auras = sorted(trace.of("aura"), key=lambda rec: rec["t"])
    out = []
    for rec in auras:
        if rec.get("sp") != SPELL_DOMINATE_MIND or rec.get("r"):
            continue
        victim, when = rec["d"], rec["t"]
        stop = min([when + DOMINATE_MS] + [end["t"] for end in auras
                                           if end.get("d") == victim and end.get("sp") == SPELL_DOMINATE_MIND
                                           and end.get("r") and end["t"] > when])
        out.append((victim, when, stop))
    return out


def guide_dominate_due(trace: Trace) -> tuple[str, str]:
    bosses = boss_guids(trace)
    casts = sorted(rec["t"] for rec in trace.of("cast")
                   if rec.get("s") in bosses and rec.get("sp") == SPELL_DOMINATE_MIND)
    starts = [when for index, when in enumerate(casts) if not index or when - casts[index - 1] > DOMINATE_GROUP_MS]
    if not starts:
        return "n/a", "no Dominate Mind"
    if not any(rec.get("k") == DOMINATE_DUE for rec in trace.of("note")):
        return "n/a", f"{len(starts)} Dominate Mind(s), no {DOMINATE_DUE} in this trace"
    spans = [(start, stop) for value, start, stop in latch_spans(trace, DOMINATE_DUE, pull_end(trace))
             if value == "1"]
    inside = sum(1 for when in starts if any(start <= when <= stop for start, stop in spans))
    return verdict(inside / len(starts) >= DOMINATE_DUE_PASS), f"{inside}/{len(starts)}"


def guide_dominated_deaths(trace: Trace) -> tuple[str, str]:
    windows = dominate_windows(trace)
    if not windows:
        return "n/a", "no Dominate Mind"
    roster = roster_guids(trace)
    deaths = sum(1 for death in death_records(trace)
                 if any(death.get("g") == victim and start <= death["t"] <= stop for victim, start, stop in windows))
    friendly = sum(rec.get("a", 0) for rec in trace.of("dmg")
                   if rec.get("s") in roster and rec.get("s") != rec.get("d")
                   and any(rec.get("d") == victim and start <= rec["t"] <= stop for victim, start, stop in windows))
    return verdict(deaths == 0), f"{deaths} in {len(windows)} dominations, {friendly / 1000:.0f}k raid damage on them"


def guide_frost_aura(trace: Trace) -> tuple[str, str]:
    broke = break_ms(trace)
    if broke is None:
        return "n/a", "no phase 2"
    end = pull_end(trace)
    if end <= broke:
        return "n/a", "phase 2 empty"
    spans = []
    since: dict[int, int] = {}
    for rec in sorted(trace.of("aura"), key=lambda rec: rec["t"]):
        if trace.spells.get(rec.get("sp"), "") != FROST_AURA:
            continue
        member = rec.get("d")
        if not rec.get("r"):
            since.setdefault(member, rec["t"])
        elif member in since:
            spans.append((since.pop(member), rec["t"]))
    spans += [(start, end) for start in since.values()]
    covered = 0
    edge = broke
    for start, stop in sorted(spans):
        start, stop = max(start, edge), min(stop, end)
        if stop > start:
            covered += stop - start
            edge = stop
    share = covered / (end - broke)
    return verdict(share >= FROST_AURA_PASS), f"{share:.0%} of phase 2"


def guide_mastery(trace: Trace) -> tuple[str, str]:
    broke = break_ms(trace)
    if broke is None:
        return "n/a", "no phase 2"
    bosses = boss_guids(trace)
    volleys = sorted(rec["t"] for rec in trace.of("cast") if rec.get("s") in bosses and rec.get("sp") in VOLLEY)
    masteries = [rec["t"] for rec in casts_named(trace, {AURA_MASTERY}) if rec["t"] >= broke]
    if not masteries:
        return "n/a", f"none cast, {len(volleys)} volley(s)"
    timed = sum(1 for when in masteries
                if any(volley - MASTERY_LEAD_MS <= when <= volley + MASTERY_LATE_MS for volley in volleys))
    return verdict(timed == len(masteries)), f"{timed}/{len(masteries)}, {len(volleys)} volley(s)"


def phase_one_end(trace: Trace) -> int:
    broke = break_ms(trace)
    return broke if broke is not None else pull_end(trace)


def guide_stands(trace: Trace) -> tuple[str, str]:
    stop = phase_one_end(trace)
    sides = holder_spans(trace, DOOR, pull_end(trace))
    yards = []
    for rec in trace.of("snap"):
        if not 0 <= rec["t"] < stop:
            continue
        rows = snap_rows(rec)
        for guid, spans in sides.items():
            side = role_at(spans, rec["t"])
            if side in PHASE_ONE_STANDS and guid in rows and rows[guid][5] > 0:
                stand = PHASE_ONE_STANDS[side]
                yards.append(math.hypot(rows[guid][1] - stand[0], rows[guid][2] - stand[1]))
    if not yards:
        return "n/a", "no phase 1 stand"
    middle = statistics.median(yards)
    return verdict(middle <= STAND_PASS_YARDS), f"median {middle:.0f} yd over {len(yards)} snapshots"


def on_platform_at(x: float, y: float) -> bool:
    return x <= PLATFORM_FRONT_X and PLATFORM_SIDES_Y[0] <= y <= PLATFORM_SIDES_Y[1]


def on_platform(row: list) -> bool:
    return on_platform_at(row[1], row[2])


def platform_stay(trace: Trace) -> dict:
    stop = phase_one_end(trace)
    pushed = min((start for start, _ in push_holds(trace)["spans"]), default=stop)
    moves = collections.defaultdict(list)
    for rec in sorted(trace.of("move"), key=lambda rec: rec["t"]):
        if rec.get("ok"):
            moves[rec["g"]].append((rec["t"], rec.get("by") or "unnamed"))
    starts = {guid: [when for when, _ in walks] for guid, walks in moves.items()}
    roles = holder_spans(trace, ROLE, pull_end(trace))
    tanks = {guid for guid in roster_guids(trace) if trace.role(guid) == "tank"}
    report = {"snaps": 0, "on": collections.Counter(), "total": collections.Counter(),
              "off_by": collections.Counter(), "far": collections.Counter(), "heal_far": 0}
    for rec in trace.of("snap"):
        if not PLATFORM_FROM_MS <= rec["t"] < stop:
            continue
        rows = snap_rows(rec)
        report["snaps"] += 1
        far = [guid for guid in tanks if guid in rows and rows[guid][5] > 0 and math.hypot(
            rows[guid][1] - PLATFORM_STAND[0], rows[guid][2] - PLATFORM_STAND[1]) > PLATFORM_HEAL_REACH]
        for guid in far:
            report["far"][role_at(roles.get(guid, []), rec["t"]) or trace.name(guid)] += 1
        for guid, row in rows.items():
            role = trace.role(guid)
            if role not in ("ranged", "heal") or row[5] <= 0 or (role == "ranged" and rec["t"] >= pushed):
                continue
            report["total"][role] += 1
            if on_platform(row):
                report["on"][role] += 1
                continue
            last = bisect.bisect_right(starts.get(guid, []), rec["t"]) - 1
            report["off_by"][(role, moves[guid][last][1] if last >= 0 else "no move")] += 1
            report["heal_far"] += role == "heal" and bool(far)
    return report


def guide_platform(trace: Trace) -> tuple[str, str]:
    report = platform_stay(trace)
    inside = sum(report["on"].values())
    total = sum(report["total"].values())
    if not total:
        return "n/a", "no phase 1"
    share = inside / total
    return verdict(share >= PLATFORM_PASS), f"{share:.0%} of ranged and healer snapshots"


def guide_frost_trap(trace: Trace) -> tuple[str, str]:
    stop = phase_one_end(trace)
    if stop <= 0:
        return "n/a", "no phase 1"
    roster = roster_guids(trace)
    casts = sorted(rec["t"] for rec in trace.of("cast")
                   if rec.get("sp") == FROST_TRAP and rec.get("s") in roster and 0 <= rec["t"] < stop)
    covered = sum(min(TRAP_MS, after - when) for when, after in zip(casts, casts[1:] + [stop]))
    share = covered / stop
    return verdict(share >= TRAP_PASS), f"{len(casts)} cast(s), down {share:.0%} of phase 1"


def guide_deformed(trace: Trace) -> tuple[str, str]:
    born = {rec.get("s"): rec["t"] for rec in trace.of("cast") if rec.get("sp") == DARK_TRANSFORMATION}
    if not born:
        return "n/a", "no Deformed Fanatic"
    kills = sum(1 for rec in trace.of("dmg")
                if rec.get("s") in born and rec["t"] >= born[rec["s"]] and rec.get("ok", 0) > 0)
    kited = sum(stop - start for start, stop, _ in kite_spans(trace))
    return verdict(kills == 0), f"{kills} killed by {len(born)} Deformed, {KITE} held {kited / 1000:.0f} s"


def guide_shades(trace: Trace) -> tuple[str, str]:
    report = shade_blasts(trace)
    if not report["shades"]:
        return "n/a", "no shade"
    blasts = report["blasts"]
    rate = len(blasts) / report["shades"]
    hits = sum(blast[2] for blast in blasts)
    deaths = sum(blast[3] for blast in blasts)
    return verdict(rate <= SHADE_PASS), f"{len(blasts)}/{report['shades']} blasted, {hits} hit, {deaths} died"


def guide_nitro(trace: Trace) -> tuple[str, str]:
    roster = roster_guids(trace)
    uses = [(rec["t"], rec.get("d")) for rec in trace.of("aura")
            if rec.get("sp") == NITRO_SPEED and not rec.get("r") and rec.get("d") in roster]
    if not uses:
        return "n/a", "none used"
    notes = [(rec["t"], rec.get("g"), (rec.get("txt") or "other").split()[0])
             for rec in trace.of("note") if rec.get("k") == NITRO]
    kinds: dict[str, int] = collections.Counter()
    for when, who in uses:
        kinds[next((kind for stamp, guid, kind in notes if guid == who and abs(stamp - when) <= NITRO_MATCH_MS),
                   "other")] += 1
    text = ", ".join(f"{kind} {count}" for kind, count in sorted(kinds.items()))
    return verdict(not kinds["other"]), f"{len(uses)} used: {text}"


def guide_takeover(trace: Trace) -> tuple[str, str]:
    tanks = {guid for guid in roster_guids(trace) if trace.role(guid) == "tank"}
    casts = [rec for rec in trace.of("cast") if rec.get("sp") in TAKEOVER_SPELLS and rec.get("s") in tanks]
    if not casts:
        return "n/a", "none cast"
    broke = break_ms(trace)
    bosses = boss_guids(trace)
    took: list[tuple[int, int, int]] = []
    last = seen = None
    for rec in trace.of("snap"):
        her = her_row(snap_rows(rec), bosses)
        if broke is None or not her:
            continue
        if rec["t"] >= broke:
            if her[7] != last and her[7] in tanks:
                took.append((max(broke, rec["t"] if seen is None else seen), rec["t"], her[7]))
            last = her[7]
        seen = rec["t"]
    timed = sum(1 for rec in casts if any(guid == rec.get("s") and start <= rec["t"] <= shown + TAKEOVER_MS
                                          for start, shown, guid in took))
    return verdict(timed == len(casts)), f"{timed}/{len(casts)} within {TAKEOVER_MS // 1000} s of taking her"


def guide_sacrifice(trace: Trace) -> tuple[str, str]:
    casts = casts_named(trace, {SACRIFICE})
    if not casts:
        return "n/a", "none cast"
    shades = guids_of_entry(trace, SHADE)
    snaps = sorted(trace.of("snap"), key=lambda rec: rec["t"])
    stamps = [rec["t"] for rec in snaps]
    timed = 0
    for rec in casts:
        index = bisect.bisect_right(stamps, rec["t"]) - 1
        rows = snap_rows(snaps[index]) if index >= 0 else {}
        timed += any(guid in shades and row[5] > 0 and row[7] in rows
                     and math.hypot(row[1] - rows[row[7]][1], row[2] - rows[row[7]][2]) <= SACRIFICE_SHADE_YARDS
                     for guid, row in rows.items())
    return (verdict(timed == len(casts)),
            f"{timed}/{len(casts)} with a shade within {SACRIFICE_SHADE_YARDS:.0f} yd of its victim")


def guide_bolt_kicks(trace: Trace) -> tuple[str, str]:
    bolts = bolt_kicks(trace)["bolts"]
    if not bolts:
        return "n/a", "no Deathchill Bolt"
    spotters = set(holder_spans(trace, SPOT, pull_end(trace)))
    kicked = sum(1 for bolt in bolts if bolt[4])
    by_spot = sum(1 for bolt in bolts if bolt[4] and bolt[4][1] in spotters)
    return (verdict(kicked / len(bolts) >= BOLT_KICK_PASS),
            f"{kicked}/{len(bolts)} kicked, {by_spot} by a spot interrupter")


def guide_frostbolt_rota(trace: Trace) -> tuple[str, str]:
    bosses = boss_guids(trace)
    casts = [rec for rec in trace.of("cast") if rec.get("s") in bosses and rec.get("sp") in FROSTBOLT]
    if not casts:
        return "n/a", "no Frostbolt"
    kicks = [rec for rec in trace.of("cast") if rec.get("sp") in KICK_SPELLS and rec.get("tgt") in bosses]
    rota = set(holder_spans(trace, ROTA, pull_end(trace)))
    kicked = by_rota = 0
    for rec in casts:
        stop = rec["t"] + int(rec.get("ct", 2000))
        kick = next((row for row in kicks if rec["t"] <= row["t"] <= stop), None)
        if kick:
            kicked += 1
            by_rota += kick.get("s") in rota
    return (verdict(kicked / len(casts) >= FROSTBOLT_KICK_PASS),
            f"{kicked}/{len(casts)} kicked, {by_rota} by the {ROTA} rotation")


def dealt_on_her(trace: Trace, stop: int) -> int:
    bosses = boss_guids(trace)
    ranged = {guid for guid in roster_guids(trace) if trace.role(guid) == "ranged"}
    total = 0
    before: dict[int, list] = {}
    for rec in trace.of("snap"):
        if rec["t"] < 0:
            continue
        rows = {guid: row for guid, row in snap_rows(rec).items() if guid in ranged and len(row) > 11}
        for guid, row in rows.items():
            if guid in before and before[guid][7] in bosses:
                total += max(0, row[11] - before[guid][11])
        before = rows
        if rec["t"] >= stop:
            break
    return total


def ranged_stopped(trace: Trace, broke: int, opens: list[tuple[int, int]]) -> tuple[int, int]:
    end = pull_end(trace)
    braked = holder_spans(trace, BRAKE, end)
    ranged = [guid for guid in roster_guids(trace) if trace.role(guid) == "ranged"]
    snaps = [rec for rec in trace.of("snap") if broke + SETTLED_MS <= rec["t"] <= end]
    held = total = 0
    for rec, after in zip(snaps, snaps[1:]):
        when, gap = rec["t"], after["t"] - rec["t"]
        if any(start <= when < stop for start, stop in opens):
            continue
        rows = snap_rows(rec)
        for guid in ranged:
            if guid in rows and rows[guid][5] > 0:
                total += gap
                held += gap * (role_at(braked.get(guid, []), when) == "1")
    return held, total


def adds_at_spawns(trace: Trace, stop: int, start: int = 0) -> list[int]:
    adds = {guid for guid, entry in trace.entries.items() if entry in ADDS}
    born: dict[int, int] = {}
    wave = None
    out = []
    for rec in trace.of("snap"):
        when = rec["t"]
        if not 0 <= when < stop:
            continue
        live = [guid for guid, row in snap_rows(rec).items() if guid in adds and row[5] > 0]
        fresh = [guid for guid in live if guid not in born]
        if fresh and (wave is None or when - wave > WAVE_GAP_MS):
            if wave is not None and when >= start:
                out.append(len(live) - len(fresh))
            wave = when
        born.update(dict.fromkeys(fresh, when))
    return out


def open_redirects(trace: Trace, opens: list[tuple[int, int]]) -> tuple[int, int]:
    bosses = boss_guids(trace)
    casts = trace.of("cast")
    redirects = [rec for rec in casts if rec.get("sp") in (MISDIRECTION, TRICKS_OF_THE_TRADE)
                 and trace.role(rec.get("tgt")) == "tank" and any(start <= rec["t"] < stop for start, stop in opens)]
    used = sum(1 for cast in redirects
               if any(rec.get("s") == cast.get("s") and rec.get("tgt") in bosses
                      and cast["t"] <= rec["t"] <= cast["t"] + REDIRECT_USED_MS for rec in casts))
    return len(redirects), used


def second_fanatics(trace: Trace, broke: int) -> list[int | None]:
    """Per phase 2 wave of two Cult Fanatics or more: ms from its spawn to the second one's first tank hold."""
    fanatics = {guid for guid, entry in trace.entries.items() if entry == CULT_FANATIC}
    waves: list[tuple[int, list[int]]] = []
    seen: set[int] = set()
    held: dict[int, int] = {}
    for rec in trace.of("snap"):
        for guid, row in snap_rows(rec).items():
            if guid not in fanatics or row[5] <= 0:
                continue
            if guid not in seen:
                seen.add(guid)
                if rec["t"] < broke:
                    continue
                if not waves or rec["t"] - waves[-1][0] > WAVE_GAP_MS:
                    waves.append((rec["t"], []))
                waves[-1][1].append(guid)
            if trace.role(row[7]) == "tank":
                held.setdefault(guid, rec["t"])
    out = []
    for spawned, guids in waves:
        if len(guids) < 2:
            continue
        holds = sorted(held[guid] for guid in guids if guid in held)
        out.append(holds[1] - spawned if len(holds) > 1 else None)
    return out


def ranged_from_her(trace: Trace, broke: int) -> float | None:
    before = [rec for rec in trace.of("snap") if 0 <= rec["t"] <= broke]
    if not before:
        return None
    rows = snap_rows(before[-1])
    her = her_row(rows, boss_guids(trace))
    yards = [math.hypot(row[1] - her[1], row[2] - her[2]) for guid, row in rows.items()
             if her and trace.role(guid) == "ranged" and row[5] > 0]
    return statistics.median(yards) if yards else None


def phase_two_work(trace: Trace, broke: int) -> dict:
    end = pull_end(trace)
    kinds = {guid: ADDS[entry] for guid, entry in trace.entries.items() if entry in ADDS}
    killers = [kinds.get(death.get("killer")) for death in combat_deaths(trace)
               if death["t"] >= broke and trace.role(death.get("g")) in NON_TANK]
    notes = [rec for rec in trace.of("note") if rec["t"] >= broke]
    return {
        "ms": end - broke,
        "drops": collections.Counter(str(rec.get("txt")) for rec in notes if rec.get("k") == DROP),
        "taunts": collections.Counter(str(rec.get("txt")) for rec in notes if rec.get("k") == SECOND_TAUNT),
        "salvations": sum(1 for rec in trace.of("cast") if rec.get("sp") == HAND_OF_SALVATION and rec["t"] >= broke),
        "second": second_fanatics(trace, broke),
        "fanatic_dead": sum(1 for kind in killers if kind in FANATICS),
        "add_dead": sum(1 for kind in killers if kind),
        "cleaved": sum(1 for rec in trace.of("dmg") if rec.get("sp") in SHADOW_CLEAVE and rec["t"] >= broke
                       and trace.role(rec.get("d")) == "melee"),
        "at_spawns": adds_at_spawns(trace, end, broke),
        "ranged_yards": ranged_from_her(trace, broke),
    }


def change_checks(trace: Trace) -> dict:
    broke = break_ms(trace)
    stop = phase_one_end(trace)
    bosses = boss_guids(trace)
    opens = open_holds(trace)["spans"]
    blasts = shade_blasts(trace)["blasts"]
    fanatics = {guid for guid, entry in trace.entries.items() if ADDS.get(entry) in FANATICS}
    deaths = combat_deaths(trace)
    hers = [death["t"] - broke for death in deaths
            if broke is not None and death["t"] >= broke and trace.role(death.get("g")) != "tank"
            and her_melee_kill(death, bosses)]
    waves = [when for when, *_ in add_handling(trace)["waves"] if broke is not None and when <= broke]
    walks = sum(1 for spans in holder_spans(trace, HEAL, pull_end(trace)).values()
                for value, start, _ in spans if value == "walk" and start < stop)
    return {
        "blasts": len(blasts),
        "bystanders": sum(max(0, hits - 1) for _, _, hits, _, _ in blasts),
        "blast_dead": sum(dead for _, _, _, dead, _ in blasts),
        "open_dead": sum(1 for after in hers if after < OPEN_DEATHS_MS),
        "late_dead": sum(1 for after in hers if after >= SETTLED_MS),
        "stopped": ranged_stopped(trace, broke, opens) if broke is not None else (0, 0),
        "broke": broke,
        "wave_age": broke - waves[-1] if waves else None,
        "redirects": open_redirects(trace, opens),
        "at_spawns": adds_at_spawns(trace, stop),
        "tank_dead": sum(1 for death in deaths if death["t"] < stop and trace.role(death.get("g")) == "tank"
                         and death.get("killer") in fanatics),
        "ranged_on_her": dealt_on_her(trace, stop),
        "heal_walks": walks,
        "cleaved": sum(1 for rec in trace.of("dmg") if rec.get("sp") in SHADOW_CLEAVE and rec["t"] < stop
                       and trace.role(rec.get("d")) in NON_TANK),
        "push_held": push_holds(trace)["held"],
        "phase_two": phase_two_work(trace, broke) if broke is not None else None,
    }


def counted(counts: collections.Counter) -> str:
    return ", ".join(f"{name} {count}" for name, count in counts.most_common()) or "none"


def phase_two_lines(report: dict) -> tuple[tuple[str, str, str], ...]:
    work = report["phase_two"]
    if work is None:
        return ()
    held, total = report["stopped"]
    second = ", ".join("never" if ms is None else f"{ms / 1000:.1f} s" for ms in work["second"]) or "no such wave"
    yards = f"{work['ranged_yards']:.0f} yd" if work["ranged_yards"] is not None else "unread"
    return (
        ("10 ranged off her platform", f"{report['open_dead']} non-tank death(s) to her melee within"
         f" {OPEN_DEATHS_MS // 1000} s of the break, ranged a median {yards} from her at it; push held"
         f" {report['push_held'] / 1000:.1f} s", "15 deaths or more, or a median hold over 24 s"),
        ("3b threat drops at the stop", f"{report['late_dead']} non-tank death(s) to her melee from"
         f" {SETTLED_MS // 1000} s; ranged stopped {held * 100 / total if total else 0:.1f}%; drops:"
         f" {counted(work['drops'])}; {work['salvations']} Salvation(s)", "over 8 deaths in the kills, or over 8%"),
        ("7 both fanatics on the add tank", f"second fanatic on a tank after {second}; second taunts:"
         f" {counted(work['taunts'])}; {work['fanatic_dead']} non-tank death(s) to a fanatic",
         "over 12 deaths in the kills, or a median second fanatic past 6 s"),
        ("2a waves come to her", f"phase 2 {work['ms'] / 1000:.0f} s; {work['cleaved']} cleave hit(s) on melee;"
         f" {', '.join(map(str, work['at_spawns'])) or 'no'} add(s) left at its spawns; {work['add_dead']} non-tank"
         " death(s) to adds",
         "a median over 189 s, a mean over 5 hits, over 5 waves with adds left, or over 12 deaths in the kills"))


def show_backouts(trace: Trace) -> None:
    print("BACK-OUTS")
    if not mine(trace):
        return
    report = change_checks(trace)
    held, total = report["stopped"]
    redirects, used = report["redirects"]
    spawns = report["at_spawns"]
    broke = f"broke at {clock(report['broke'])}" if report["broke"] is not None else "never broke"
    age = report["wave_age"]
    fresh = ", into a fresh wave" if age is not None and age < FRESH_WAVE_MS else ""
    wave = f", {age / 1000:.1f} s after a spawn{fresh}" if age is not None else ""
    print("  this pull's share of each change's number [backed out when 30 pulls at 25H pass this]")
    for change, value, limit in (
            ("1 bystanders wait for the unroot", f"{report['blasts']} shade blast(s), {report['bystanders']} bystander"
             f" hit(s), {report['blast_dead']} dead", "over 24 blasts, 90 hits or 4 dead"),
            ("3a ranged stop at 100%", f"{report['late_dead']} non-tank death(s) to her melee from"
             f" {SETTLED_MS // 1000} s after the break; ranged stopped"
             f" {held * 100 / total if total else 0:.1f}% of that time", "over 8 deaths in the kills, or over 8%"),
            ("4 push hold ends for the wave", broke + wave, "over 5 breaks under 10 s, or a median past 3:10"),
            ("5 redirects free of the open hold", f"{report['open_dead']} non-tank death(s) to her melee within"
             f" {OPEN_DEATHS_MS // 1000} s of the break; {redirects} redirect(s) in the hold, {used} used",
             "18 deaths or more"),
            ("6 melee wait for the adds", f"{', '.join(map(str, spawns)) or 'no'} add(s) left at the next phase 1"
             f" spawns; {report['tank_dead']} tank death(s) to a fanatic there",
             "a mean over 1.2, or deaths in over 2 pulls"),
            ("8 platform walks only for reach", f"ranged dealt {report['ranged_on_her'] / 1e6:.2f}M on her in phase 1;"
             f" {report['heal_walks']} healer walk(s)", "a median over 3% down, or more walks"),
            ("9 cones left only when due", f"{report['cleaved']} cleave hit(s) on non-tanks in phase 1",
             "a mean over 13"),
            ("11 adherents first in the hold", f"push held {report['push_held'] / 1000:.1f} s", "a median over 24 s"),
            *phase_two_lines(report)):
        print(f"    {change:<35} {value} [{limit}]")


GUIDE = (
    ("phase 2 pickup", f"her on a tank within {GUIDE_PICKUP_MS // 1000} s of the break", guide_pickup),
    ("two tanks share her",
     f"3 tanks: the {ROLE} add tank (none read: the third) under {THIRD_TANK_SHARE:.0%} of phase 2", guide_two_tanks),
    ("tanked at the center",
     f"her tank (else her) median within {CENTER_PASS_YARDS:.0f} yd after {CENTER_SETTLE_MS // 1000} s", guide_center),
    ("add tank at the next door", f"25H: a free tank median {DOOR_PASS_YARDS:.0f} yd from the wave's stand",
     guide_add_door),
    ("wave cleared before the push", "no live add at the break", guide_push),
    ("lust in phase 2", "after the break, her on a tank", guide_lust),
    ("Vampiric Might purged", f"{PURGE_PASS:.0%} within {PURGE_MS // 1000} s", guide_purge),
    ("Deathchill Blast kicked", "none lands", guide_blast),
    ("reanimated adds die fast", f"{RISEN_PASS:.0%} within {RISEN_MS // 1000} s", guide_risen),
    ("area damage held for Mind", f"{DOMINATE_DUE_PASS:.0%} of casts inside {DOMINATE_DUE}", guide_dominate_due),
    ("no dominated player dies", "none", guide_dominated_deaths),
    ("Frost Resistance Aura", f"up {FROST_AURA_PASS:.0%} of phase 2", guide_frost_aura),
    ("Aura Mastery on volleys",
     f"each cast {MASTERY_LEAD_MS // 1000} s before to {MASTERY_LATE_MS // 1000} s after one", guide_mastery),
    ("tanks at their phase 1 stand",
     f"phase 1: each tank on its {DOOR} stand median within {STAND_PASS_YARDS:.0f} yd", guide_stands),
    ("raid on her platform",
     f"phase 1 from {PLATFORM_FROM_MS // 1000} s: {PLATFORM_PASS:.0%} of ranged and healers between the pillars,"
     " behind them", guide_platform),
    ("Frost Trap at the add stand", f"phase 1: down {TRAP_PASS:.0%} of it", guide_frost_trap),
    ("Deformed Fanatic kited", "kills nobody", guide_deformed),
    ("shades outrun", f"blasts from at most {SHADE_PASS:.0%} of shades", guide_shades),
    ("Nitro on deciding walks", "every use a shade escape or her pickup", guide_nitro),
    ("tank cooldowns on takeover", f"each within {TAKEOVER_MS // 1000} s of a tank taking her", guide_takeover),
    ("Divine Sacrifice on blasts",
     f"each cast with a shade within {SACRIFICE_SHADE_YARDS:.0f} yd of its victim", guide_sacrifice),
    ("Deathchill Bolts kicked", f"{BOLT_KICK_PASS:.0%} before the first tank death", guide_bolt_kicks),
    ("Frostbolt rotation", f"{FROSTBOLT_KICK_PASS:.0%} of her Frostbolts kicked", guide_frostbolt_rota),
)


def guide_rows(trace: Trace) -> list[tuple[str, str, str, str]]:
    return [(name, rule, *measure(trace)) for name, rule, measure in GUIDE]


def show_guide(trace: Trace) -> None:
    print("GUIDE")
    if not mine(trace):
        return
    print("  each guide tactic: pass or FAIL against its rule [in brackets], then what the pull measured")
    for name, rule, result, measured in guide_rows(trace):
        print(f"    {name:<29} {result:<4}  [{rule}] {measured}")


SECTIONS = (
    ("phases", "ldw.phase: 1 while Mana Barrier holds, 2 once it breaks", show_phases),
    ("barrier", "phase 1: the break and her mana before it, the drain with and without adds, picks by role",
     show_barrier),
    ("pickup", "phase 2: each span with her off a tank, the ldw.pickup tank, deaths to her melee, the ldw.open"
     " holds", show_pickup),
    ("targets", "what the resolver had the bots on, by add kind", show_targets),
    ("cc", "each Dominate Mind, its ldw.cc caster, the CC chain and the time free", show_cc),
    ("kicks", "her Frostbolts and who held ldw.interrupter; the adherents' Deathchill Bolts, kicks and ldw.kick;"
     " each Deathchill Blast, its shroud and ldw.shroudkick", show_kicks),
    ("dodges", "ldw.dodge: who walked out of which hazard", show_dodges),
    ("defensives", "ldw.defensive: the tanks' buttons, and the human tank calls", show_defensives),
    ("brake", "ldw.brake, ldw.addcap and ldw.fresh: the damage dealers that held fire", show_brake),
    ("control", "Cult Fanatics stunned on their tank, side Misdirections, Hands of Salvation, cap swaps, shares",
     show_control),
    ("adds", "each wave's pickup and tanks, the entrance Misdirection, losses, deaths", show_adds),
    ("shades", "each Vengeful Blast, its toll, and the cast that pinned the shade's victim", show_shades),
    ("kite", "each ldw.kite span, the Deformed Fanatic's melee on its tank, and charges while kiting", show_kite),
    ("cleave", "Shadow Cleave hits on bystanders, and their ldw.cleave stand then", show_cleave),
    ("healers", "healers within 40 yd of each tank holding adds or her, and the ldw.heal walks", show_healers),
    ("platform", "phase 1: ranged and healers on her platform, the mover that took them off, tanks out of reach",
     show_platform),
    ("guide", "one line per video guide tactic: pass or FAIL against its rule, the value", show_guide),
    ("backouts", "one line per change of the video study: the number it is backed out on", show_backouts),
    ("cheats", "this encounter's cheat uses", show_cheats),
)
SUMMARY = ("barrier", "pickup", "adds", "shades")


def main() -> int:
    return run_sections(__doc__, SECTIONS, show_banner, SUMMARY)


if __name__ == "__main__":
    sys.exit(main())
