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
(25k at 25H), 25-35k from behind. From 2.5 s, every 2.5 s, Blood Mirror links
her victim to the nearest other alive player (70838), who takes each hit again
after the victim's mitigation (70821): the bot mirror tank (A: blood DK, B and
C: bear druid) must be that player all fight. Main tanks: A and C protection
paladin, B warrior. An immune victim loses her (core threat suppression): a
main tank's Divine Shield turns her on the next on threat, a damage dealer,
for up to 12 s, Blood Mirror following her victim. Shroud of Sorrow ticks
every 2 s on the whole raid (25H 4889, about 30% resisted), 69% of the damage
the 25H raid takes before 4:00; 25H healers run dry at 2:10-4:50 (B first),
Divine Plea comes late (first about 2:02), and direct heals collide (in raids
the shared `PartyMemberToHeal` never skips a member another healer is already
healing; Holy Light overheals 46-58%). Air phase at 2:07, then 100 s after she
reaches the centre (her walk 2.6-3.7 s, Incite Terror at its end, Bloodbolt
Whirl at the top about 7 s later: 3 ticks 2 s apart, bolts landing up to 2.5 s
after the channel; she lands about 11.8 s after the cast). Whirls at 25 come
at 2:17 and 3:59-4:00 (102-103 s apart, under the 2 min cooldown of Aura
Mastery, Divine Sacrifice and Anti-Magic Zone), at 10 at 2:14 and 4:17
(122.5 s). The second was the 25H killer until r6 (deaths per pull within
12 s 4.5, now 1.6; the first 0.4). On 25-man the last Swarming Shadows warning
comes 7.9-9.9 s before the first fear and 1.6-3.1 s before the second. Each
air phase stalls her health about 20 s (~4%). Bites from 0:15, Berserk at
5:30; 25N kills land at 5:04-5:25 (median 5:14). Boss health is ×1.3 on this
server (`configurationOverrides`
`AC_DUNGEON_SCALE_STAT_MODIFIER_RAID_*BOSS_HEALTH`). Twilight Bloodbolt (4 at
25, 2 at 10) goes to random players but her victim, the off-tank and Pact
members, and splashes 6 yd, never its own target.

**Compositions on `b377e9b0b`** (10 pulls per design): 25N clean A 9, B 9, C
9 (iccn19 A a kill with 23 deaths, iccn29 B and iccn15 C wipes): 25N meets
its rule a fourth build running. 25H 0 kills of 30, wipes 3:44-5:58; best
icch7: 25 alive at 5:00, her at 3.8% at Berserk. 10N check passed on
`42a171ef9`; 10H 0 of 30, median wipe 3:58 (4:37 on `42a171ef9`; A's deaths
before the first Whirl 6 to 24, 10 in icch16: one build, no regression
called). 25N B over six builds: 9, 7, 9, 10, 9, 9 clean.

**Open failures, ranked** (deaths across the 90 pulls on `b377e9b0b`, 25N /
25H / 10H):

1. Shroud of Sorrow 573 (50 / 372 / 151): the 25H collapse at 4:00-5:30 (753
   of about 1000 deaths), healers dry. Picked r1 (mana) and r6 (covers).
2. Blood Mirror 247 (18 / 197 / 32): at 25H the mirror tank dies first
   (4:14-4:26 in 9 of 30 pulls, 2:36-3:14 in 7, 0:06-0:53 in 3), then the
   main tank, healers spending 0-7 of their 15-40 casts in its last 10 s on
   it (question 4). Picked r1 and r4.
3. Her melee 150 (10 / 106 / 34), Delirious Slash 56 (2 / 43 / 11): the main
   tank's Divine Shield put her on the raid, `--loose` 25H 22 stretches in 9
   pulls, 19 melee and 11 Blood Mirror deaths; 25N iccn15 1. Picked r7.
4. Twilight Bloodbolt regular 89 (3 / 61 / 25), Whirl 59 (2 / 32 / 25);
   Splash 74 (7 / 58 / 9).
5. Swarming Shadows 98 (10 / 45 / 43): at 10H the first fear catches a
   carrier with no guard, and a 10-man roster's one priest keeps no ward.
   Picked r2 and r4; a third failing pick makes it stuck.
6. 25H damage: the best pulls end 3-6% short at Berserk.
7. Singles: Pact 10H 18, 25H 5 or more; Bite 25H 12, 25N 1.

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
  starts (`icc bql main tank bubble hold`); reader `--loose`. Verdict
  pending.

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
each Incite Terror; 30, a change runs at every difficulty unless its
mechanic is heroic-only or a window shows normal loses by it; 34, at every
fear the keeper wards the first fear target without a ward; 35, five melee
groups at every difficulty; 40 (replaces 20's waiver), her 25H target stays
8 kills of 10 per design, deaths not counted; check the strategy against the
guides. Done call: 25N 8 of 10 clean per design (met on `98994c87b`,
`6e1e78f04`, `71b843665`, `b377e9b0b`), 25H 8 kills of 10 per design, then
the 10N (passed on `42a171ef9`) and 10H checks (clean kills).

**Open questions**, each with my recommendation (1-3 from round 6, with the
user):

1. Bite order: the guides bite the top single-target damage dealers first,
   in descending order; the code bites the nearest damage dealer. Recommend:
   the one with the most damage done on her so far that the biter reaches in
   its 10 s, nearest as the tie-break, at every difficulty: the 25H pulls
   end 3-6% short at Berserk.
2. Heal collisions: in raids the shared `PartyMemberToHeal.cpp:85` sends
   every healer to the lowest member. Recommend: raid healers skip a member
   another healer's direct heal is already on, as outside raids, tried for
   one ICC window first since it is shared code.
3. Threat redirection: Misdirection and Tricks on the main tank on cooldown,
   as decision 19 does at Festergut, since 25H ranged sit braked up to
   38-69 s per pull. Recommend yes, at every difficulty.
4. A healer on the mirror tank: at 25H it dies first, before the main tank,
   its healers spending 0-7 of 15-40 casts in its last 10 s on it. Recommend:
   one direct healer per design keeps the mirror as its first target while
   it lives, at every difficulty; not the disc priest, as an absorb misses
   the mirrored share.

## Round 7 (build `b377e9b0b`)

Read: `w140-blood-queen-lana-thel-25n-job3.md`, `-25h-job4.md`,
`-10h-job5.md`; all 90 traces by scratch scans (deaths by mechanic and around
each Whirl, players under 25%, alive per minute, healer mana and casts by
target, overheal by spell, damage taken by source before 4:00, her victim
after each tank death, the main tank's immunity buttons) and `--covers`,
`--defensives`, `--loose` through the reader; row by row `631_113`
(icch13), `631_80` (iccn15), `631_104` (icch27).

**r6 verdict, per design: works.** 25H deaths within 12 s of the second
Whirl per pull A 4.1 to 1.3, B 6.1 to 2.3, C 3.2 to 1.2, of the first 0.7 to
0.4; players under 25% at the second 4.1 to 3.1. Alive at 4:30 A 15.8 to
21.6, B 7.6 to 12.2, C 9.7 to 14.5; at 5:00 A 10.7 to 17.0, B 1.8 to 0.4, C
5.5 to 9.2. `--covers` as designed, e.g. icch1: Divine Hymn, Tranquility and
Divine Sacrifice at the first Whirl, Aura Mastery and Divine Sacrifice at
the second, the saves held. 25N clean 9, 9, 9.

**Deaths by mechanic:**

| Mechanic | 25N | 25H | 10H |
|---|---|---|---|
| Shroud of Sorrow | 50 | 372 | 151 |
| Blood Mirror | 18 | 197 | 32 |
| Her melee | 10 | 106 | 34 |
| Twilight Bloodbolt, regular / Whirl | 3 / 2 | 61 / 32 | 25 / 25 |
| Bloodbolt Splash | 7 | 58 | 9 |
| Swarming Shadows | 10 | 45 | 43 |
| Delirious Slash | 2 | 43 | 11 |
| Vampiric Bite | 1 | 12 | - |
| Pact of the Darkfallen | - | 5+ | 18 |

**The 25H collapse now** comes at 4:00-5:30. Before 4:00 the raid takes
Shroud 68.7% of its damage, Blood Mirror 9.8%, tank melee 7.5%, Bloodbolt
6.3%, Splash 2.9%. The mirror tank dies first (see Open failures 2), with
Beacon of Light on it overhealing 47-62% while the other healers keep off it:
question 4.

**Failure picked: the main tank's Divine Shield.** icch13 (A) row by row:
at 2:34.843 the main tank Ichnaa, a paladin, takes a 25.0k melee hit at
56.9%; at 2:34.970 `bql.defensive` offers Divine Protection, but the generic
critical-health `divine shield` (`GenericPaladinStrategy.cpp:25`,
`ACTION_EMERGENCY`, over the BQL ladder at `ACTION_RAID + 9`) casts first,
Lay on Hands on cooldown; at 2:34.971 Blood Mirror leaves the mirror tank;
from 2:35.686 her victim is the mage Ichnaq, then Ichnak, Ichnar and Ichnao,
the BQL taunt at 2:35.838 holding her about 3 s. `--loose`: four stretches
over 11 s, 3 melee and 3 Blood Mirror deaths. The same at icch27 2:38.9,
iccn15 2:37.8, icch18 2:55 and icch15 2:49; most other bubbles fell at about
10% health at 4:30-5:39. Over the window, under the main tank's Divine
Shield: 25H 22 stretches in 9 pulls, 55.5 s, 19 melee and 11 Blood Mirror
deaths; 25N 3 in iccn15 (C, a wipe), 1 melee death; 10H none. Root cause:
the core suppresses an immune victim's threat, so she turns on the next on
threat until the bubble ends; nothing in the fight held the bubble back.
Precedent: `sartharion main tank bubble hold` (`SartharionDefinition.cpp:116`).

**Fix** (BQL files only): `icc bql main tank bubble hold`
(`BloodQueenDefinition.cpp:84`) blocks the `divine shield` action for the bot
whose `bql.tank` is main (`IsBqlMainTankBubbleHeld`,
`Jobs/BloodQueenTanks.cpp`), a mirror promoted at the main tank's death
included, on the ground and in the air once her Whirl starts (review: a
bubble before the Whirl is about over when she lands 11.8 s after it, and
one 10H main tank bubbled there, at 2:11); Lay on Hands and the
ladder's Divine Protection stay. A shadows carrier's Divine Shield is its own
action (`icc bql carrier fear guard`), cast while she walks passive. Reader
`--loose` with tests. Same code at 10/25, normal/heroic, with or without a
player (a human main tank holds no `bql.tank` role). Shared code: none.

**Next window should show:** `--loose` no stretch under the main tank's
Divine Shield; 25H deaths to her melee and Blood Mirror down (30 inside such
stretches here); `--defensives` Divine Protection or Lay on Hands where the
bubble went; a paladin main tank may now die there instead, the mirror tank
then holding her, so judge by the raid's deaths in the 15 s after; 25N still
8 of 10 clean per design.

Previous verdict: r6 works (above).
