# Polish log: Blood-Queen Lana'thel (25N, 25H)

Trace slug `blood-queen-lana-thel`, raids `iccn` (25n) and `icch` (25h), DC
scenario `icc-blood-queen`: the lower spire and the council set done, the
princes and the intro NPC despawned (an evading prince would undo the council's
kill); dropped in her bowl at (4575, 2769, 400.14); DC engages her on the main
tank; she respawns 20 s after a wipe; the ICC zone buff is off. Comps: 25 2
tanks, 4 healers; 10 2 tanks, 2 healers. Reader
`tools/botobs/bosses/blood_queen_lana_thel.py` (`--summary` is `--pace`,
`--mirror` and `--whirl`), tests in
`tools/botobs/tests/test_blood_queen_lana_thel.py`. Mechanics and decisions:
`docs/raids/icecrown-citadel/blood-queen-lana-thel.md`.

## State

**Fight model.** Her melee lands about 20k on a tank from the front at 25N
(25k at 25H, 28-35k seen in the opening), 25-35k from behind. From 2.5 s,
every 2.5 s, Blood Mirror links her victim to the nearest other alive player
(70838), who takes each hit again after the victim's mitigation (70821): the
bot mirror tank (A: blood DK, B and C: bear druid) must be that player all
fight; at 25H one mirrored hit takes 40-50% of a bear's health. Main tanks: A
and C protection paladin, B warrior. An immune victim loses her (core threat
suppression), so the main tank's Divine Shield is blocked (r7). Shroud of
Sorrow ticks every 2 s on the whole raid (25H
4889, about 30% resisted), 69% of the damage the 25H raid takes before 4:00;
25H healers run dry at 2:10-4:50 (B first), Divine Plea comes late (first about
2:02), and direct heals collide (24-31% of 25H cast-time heals on
`b377e9b0b`; r8 spreads them). From the link at 2.5 s the healers walk to
their nodes and cast only instants until about 5.5 s. Air phase at 2:07, then
100 s after she reaches the centre (her walk 2.6-3.7 s, Incite Terror at its
end, Bloodbolt Whirl at the top about 7 s later: 3 ticks 2 s apart, bolts
landing up to 2.5 s after the channel; she lands about 11.8 s after the cast).
Whirls at 25 come at 2:17 and 3:59-4:00 (102-103 s apart, under the 2 min
cooldown of Aura Mastery, Divine Sacrifice and Anti-Magic Zone), at 10 at 2:14
and 4:17 (122.5 s). On 25-man the last Swarming Shadows warning comes 7.9-9.9 s
before the first fear and 1.6-3.1 s before the second. Each air phase stalls
her health about 20 s (~4%). Bites from 0:15 (r8: to the most damage done),
Berserk at 5:30; 25N kills land at 5:06-5:32 (median 5:15). Boss health is
×1.3 on this server (`configurationOverrides`
`AC_DUNGEON_SCALE_STAT_MODIFIER_RAID_*BOSS_HEALTH`). Twilight Bloodbolt (4 at
25, 2 at 10) goes to random players but her victim, the off-tank and Pact
members, and splashes 6 yd, never its own target.

**Compositions on `6e62e1cd2`** (r7; 10 pulls per design): 25N clean A 8, B 8,
C 9 (A iccn7, B iccn8, C iccn18 wipes, A iccn25 and B iccn26 6-death kills):
25N meets its rule a fifth build running. 25H 1 kill of 30 (icch10 A, after
Berserk at 1.2%, 27 deaths), wipes 2:40-5:58, the best 8-9% short at Berserk;
her health at 5:00 median A 21%, B 23%, C 23% where alive. 10N check passed on
`42a171ef9`; 10H 0 of 30, median wipe 4:01 (3:58 on `b377e9b0b`). 25N B over
seven builds: 9, 7, 9, 10, 9, 9, 8 clean.

**Open failures, ranked** (deaths across the 90 pulls on `6e62e1cd2`, 25N /
25H / 10H):

1. Shroud of Sorrow 568 (49 / 389 / 130): the 25H collapse at 4:00-5:30,
   healers dry. Picked r1 (mana) and r6 (covers); r8 heal spread (decision
   45) untested.
2. Blood Mirror 232 (20 / 155 / 57): at 25H the mirror dies first in 25 of 30
   pulls (medians A 5:25, B 3:27, C 4:05; main tank A 5:30, B 3:44, C 4:28),
   two B mirrors at 0:07; healers spent 11-13% of their casts in its last 10 s
   on it. Picked r1, r4; r9 mirror healer (decision 55).
3. Her melee 148 (8 / 99 / 41), Delirious Slash (25H 36, 10H 17): now once the
   main tank is dead. Picked r7.
4. Twilight Bloodbolt regular 109 (7 / 68 / 34), Whirl 81 (6 / 56 / 19; 25H
   32 on `b377e9b0b`, one build); Splash 80 (11 / 61 / 8).
5. Swarming Shadows 82 (13 / 37 / 32): at 10H the first fear catches a carrier
   with no guard, and a 10-man roster's one priest keeps no ward. Picked r2
   and r4; a third failing pick makes it stuck.
6. 25H damage: the best wipes end 8-9% short at Berserk. r8 bites by damage
   done (decision 44) and redirects on the main tank (46), untested.
7. Singles: Pact 10H 14, 25H 6; Bite 25H 10, 10H 2.

**Fixes in place:**

- r1: opening hold (`bql.hold`), mirror walks beside the tank spot, tank
  stance node, druid Innervate on the driest healer. Works.
- r2: the shadows carrier spends its own fear guard on her walk; Mass Dispel
  takes a feared carrier first. Partial, carried by r3 and r4.
- r3: air nodes held until 3 s after the Whirl aura is gone
  (`WHIRL_BOLT_TAIL_MS`). Works.
- r3, decisions 21 and 27: Fear Ward keeper (`bql.wardkeeper`); Tremor Totem
  per shaman party. Tremor works.
- r4: the class `fear ward on main tank` blocked for the fight. Works.
- r4: the shadow dodge keeps a target only on the ground, the mirror within
  5 yd of the main tank. Partial.
- r5, decision 34: the keeper wards, at any fear, the nearest other carrier
  with no guard whose trail outlasts the fear by 0.5 s. Works at the first
  fear and at 25N; partial at 25H.
- r5, decision 35: five melee groups, `GROUP_SPACING` 7.49, ground nodes
  near a group spot given up. Partial: a bolt on a still melee splashes 1.42
  others at 25N, 1.51 at 25H (from 2.22, 2.09).
- r6: class raid-cover nodes held while a Whirl before Berserk is ahead; a
  dealt cover that would not be back for the next Whirl waits for it unless
  another bot holds a ready one of its kind or it is a channel
  (`bql.coversave`); reader `--covers`. Works: deaths within 12 s of the
  second Whirl per 25H pull A 4.1 to 1.3, B 6.1 to 2.3, C 3.2 to 1.2.
- r7: the main tank's Divine Shield blocked on the ground and once her Whirl
  starts (`icc bql main tank bubble hold`); reader `--loose`. Works on
  `6e62e1cd2`: no stretch under an immunity in any design (25H 22 in 9
  pulls before).
- r8, decision 44: a bite goes to the most damage done on her
  (`IccBqlDamageScript`) among those the biter reaches in its Frenzy, nearest
  on a tie. Verdict pending.
- r8, decision 45: `icc bql heal spread` (`bql.healskip`), reader
  `--collisions`. Verdict pending.
- r8, decision 46: `icc bql redirect` on the main tank, generic redirects
  blocked, reader `--redirects`. Verdict pending.
- r9, decision 55: mirror healer (`bql.mirrorhealer`, `icc bql mirror heal`
  and `urgent`), a paladin's beacon on the main tank, class beacon nodes
  blocked for it; reader `--mirrorheal`. Verdict pending.

**Tried and rejected:**

- Ice Block as a carrier guard: it roots the carrier on its own trail.
- Will of the Forsaken as a guard: its fear immunity lasts 100 ms.
- A keeper ward with no trail margin: carriers with 0.04-0.11 s of trail
  left at the first fear spent the second fear's ward.
- A healer hold on topped-up targets (raid 85%, tank 90%) for 25H mana: by
  replay it holds few casts and loses more effective healing than it saves.
- Both tanks put over the air phase (the guides): on the main tank each
  would take the other's bolt splash; the mirror keeps an air node, back on
  the main tank for the landing.
- A Beacon of Light per tank from two holy paladins (Wowhead): no design has
  two, and decision 8 keeps four healers.

**User answers in force:** the ICC decisions in `icc-test-runs.PLAN.md`: zone
buff off; 7, two tanks; 8, four healers at 25 (keep making them perform, mana
included), druids Innervate healers, not DPS; 21, one priest keeps its Fear
Ward for the shadows carrier; 27, Tremor Totem per shaman party just after
each Incite Terror; 30, a change runs at every difficulty unless its mechanic
is heroic-only or a window shows normal loses by it; 34, at every fear the
keeper wards the first fear target without a ward; 35, five melee groups at
every difficulty; 40 (replaces 20's waiver), her 25H target stays 8 kills of
10 per design, deaths not counted; check the strategy against the guides; 44,
a bite to the most damage done that the biter reaches, nearest on a tie; 45,
at her fight only, raid healers skip a member another healer's direct heal is
on, the shared heal pick unchanged; 46, Misdirection and Tricks on the main
tank on cooldown; 44 and 46 at every difficulty; 55, one direct healer per
design, no discipline priest, puts the mirror tank first, at every
difficulty. Done call: 25N 8 of 10 clean per design (met on `98994c87b`,
`6e1e78f04`, `71b843665`, `b377e9b0b`, `6e62e1cd2`), 25H 8 kills of 10 per
design, then the 10N (passed on `42a171ef9`) and 10H checks (clean kills).

**Open questions:** none.

## Round 9 (build `6e62e1cd2`)

Read: `w142-blood-queen-lana-thel-25n-job3.md`, `-25h-job4.md`,
`-10h-job5.md` (r7's build; r8 merged after it); all 90 traces through
`--loose` and the new `--mirrorheal`, a scratch scan of the main and mirror
tanks' death times and `--pace` at 4:00 and 5:00; `631_100` (icch20) and
`631_88` (icch26) from 0 to 8 s row by row.

**r7 verdict: works.** `--loose`: no stretch she struck a non-tank fell under
the main tank's Divine Shield, Hand of Protection or Ice Block, in A, B or C,
at any difficulty (25H 22 stretches in 9 pulls with 19 melee and 11 Blood
Mirror deaths on `b377e9b0b`). With the main tank alive only her first swing
at 0:01 on a healer (25H 8 pulls, 10H 13, about 0.5 s, no death) and two
0.1-0.2 s stretches; the rest after the main tank died. 25H her melee 3.3
per pull (3.5).

**Deaths per pull** (30 pulls each, 25N / 25H / 10H): Shroud 1.6 / 13.0 /
4.3, Blood Mirror 0.7 / 5.2 / 1.9, her melee 0.3 / 3.3 / 1.4, Twilight
Bloodbolt regular 0.2 / 2.3 / 1.1 and Whirl 0.2 / 1.9 / 0.6, Splash 0.4 / 2.0
/ 0.3, Swarming Shadows 0.4 / 1.2 / 1.1, Delirious Slash - / 1.2 / 0.6.

**Picked:** the change set is decision 55 (Blood Mirror, ranked second).
Shroud, ranked first, is r8's heal spread, untested and in the same code: no
second fix.

**Evidence** (`--mirrorheal`). 25H: the mirror died in 30 of 30 pulls,
before the main tank in 25 (10H 21). Healers' casts on a player in its last
10 s on it: A 54 of 430, B 44 of 416, C 74 of 597. The holy paladin (A, B) put
24-33% of its effective healing on the mirror, mostly as beacon copies:
Beacon of Light sat on the mirror a median 96% (A) and 82% (B) of its life,
`PaladinTankToBeaconValue` keeping it on the lower tank; a heal on the
beacon target itself is not copied. C's four healers 10-20% each. 10H mirror
medians A 3:56, B 3:18, C 3:35; last 10 s 14 of 45, 26 of 85, 31 of 126;
beacon on it 89-91% (A, B). Openings: icch20 (B) the bear mirror died at
0:07.1 to two mirrored hits (28.5k at 4.7 s, from 91% to about 50%; 33.2k at
7.1 s) with no heal on it; icch26 (B) both tanks died at 0:07, the warrior to
a 35.4k hit. Between 2.2 and 5.5 s the healers walked from 13 yd to 21-37 yd
of the main tank (`icc bql stand` at `ACTION_RAID + 3`, a mover, over every
heal), casting instants only (Seal of Wisdom, Sacred Shield on the mirror,
Prayer of Mending on others).

**Fix** (`Jobs/BloodQueenHeals.cpp`, decision 55, same code at 10/25,
normal/heroic, with or without a player; a human healer is never assigned, a
human main tank still gets the beacon):

- `AssignMirrorHealer` (tick): one bot healer, latched, the first of holy
  paladin, holy priest (`AiFactory::GetPlayerSpecTab`), restoration shaman,
  restoration druid, lowest guid on a tie, as at Saurfang's marks; no
  discipline priest. 25-man A and B the holy paladin, C the holy priest;
  10-man (the first two healers by roster order) A and B the holy paladin, C
  the restoration shaman. Probe `bql.mirrorhealer`.
- `icc bql mirror heal urgent` at `ACTION_RAID + 3.2` (over the stand walk):
  the mirror (`bql.tank` 2) under `MediumHealth` (65%) on the ground, in heal
  reach and sight; `CastRaidThroughputHeal`, stopping a walk for a cast-time
  heal once no instant lands.
- `icc bql mirror heal` at `ACTION_RAID + 2.5` (under the stand walk, over the
  class heals and r8's spread): the same under `AlmostFullHealth` (92% here);
  first, a paladin's Beacon of Light on the main tank, recast under 5 s left,
  any phase. Neither on side duty, mind controlled, under `LowMana` (15%, so
  the class mana buttons run) or a shaman owing Tremor Totem.
- `icc bql mirror beacon hold`: the class `beacon of light on tank` and `on
  main tank` blocked for the mirror healer.
- Reader `--mirrorheal` with tests.

**Shared code:** none (`CastRaidThroughputHeal` called, unchanged).

**Next window should show** (r8 rides the same window; judge 55 by these):
`--mirrorheal` the marked healer's casts in the mirror's last 10 s mostly on
it (all healers 11-13% now), a paladin's beacon mostly on the main tank (82-96%
on the mirror now); the 25H mirror dying later (medians above) and first in
fewer than 25 of 30, no mirror death in the first 10 s, Blood Mirror deaths
under 5.2 (25H) and 1.9 (10H) per pull; the main tank no sooner (25H medians
A 5:30, B 3:44, C 4:28); 25H Shroud deaths no higher with one healer on the
mirror; 25N still 8 of 10 clean per design.

Previous verdict: r7 works (above).
