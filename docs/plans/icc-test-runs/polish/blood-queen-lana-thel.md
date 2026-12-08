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
healing: 24-31% of 25H cast-time heals on `b377e9b0b`, overhealing 38-58%
against 29-44%; r8 spreads them at her fight). Air phase at 2:07, then 100 s
after she reaches the centre (her walk 2.6-3.7 s, Incite Terror at its end,
Bloodbolt Whirl at the top about 7 s later: 3 ticks 2 s apart, bolts landing
up to 2.5 s after the channel; she lands about 11.8 s after the cast). Whirls
at 25 come at 2:17 and 3:59-4:00 (102-103 s apart, under the 2 min cooldown of
Aura Mastery, Divine Sacrifice and Anti-Magic Zone), at 10 at 2:14 and 4:17
(122.5 s). The second was the 25H killer until r6 (deaths per pull within 12 s
4.5, now 1.6; the first 0.4). On 25-man the last Swarming Shadows warning
comes 7.9-9.9 s before the first fear and 1.6-3.1 s before the second. Each
air phase stalls her health about 20 s (~4%). Bites from 0:15 (until r8 the
nearest damage dealer, a median 7-10th by damage done at 25), Berserk at 5:30;
25N kills land at 5:04-5:25 (median 5:14). Boss health is ×1.3 on this server
(`configurationOverrides` `AC_DUNGEON_SCALE_STAT_MODIFIER_RAID_*BOSS_HEALTH`).
Twilight Bloodbolt (4 at 25, 2 at 10) goes to random players but her victim,
the off-tank and Pact members, and splashes 6 yd, never its own target.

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
   of about 1000 deaths), healers dry. Picked r1 (mana) and r6 (covers); r8
   heal spread (decision 45).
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
6. 25H damage: the best pulls end 3-6% short at Berserk. r8 bites by damage
   done (decision 44) and redirects on the main tank (46).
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
- r8, decision 44: a bite goes to the most damage done on her
  (`IccBqlDamageScript`) among those the biter reaches in its Frenzy, nearest
  on a tie. Verdict pending.
- r8, decision 45: `icc bql heal spread` (`bql.healskip`), reader
  `--collisions`. Verdict pending.
- r8, decision 46: `icc bql redirect` on the main tank, generic redirects
  blocked, reader `--redirects`. Verdict pending.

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
tank on cooldown; 44 and 46 at every difficulty. Done call: 25N 8 of 10 clean
per design (met on `98994c87b`, `6e1e78f04`, `71b843665`, `b377e9b0b`), 25H 8
kills of 10 per design, then the 10N (passed on `42a171ef9`) and 10H checks
(clean kills).

**Open questions**, with my recommendation (from round 7, with the user):

1. A healer on the mirror tank: at 25H it dies first, before the main tank,
   its healers spending 0-7 of 15-40 casts in its last 10 s on it. Recommend:
   one direct healer per design keeps the mirror as its first target while
   it lives, at every difficulty; not the disc priest, as an absorb misses
   the mirrored share.

## Round 8 (build `b377e9b0b`)

Read: `w140-blood-queen-lana-thel-25n-job3.md`, `-25h-job4.md`,
`-10h-job5.md`, round 7's window (r7 merged after it); all 90 traces by a
scratch scan for the baselines of decisions 44-46 (per bite the handed damage
dealer's rank by the snapshot's damage done; per cast-time direct heal from a
healer whether another player's cast was on the same target at its start,
its overhealing and the target's health band; each Misdirection and Tricks
target; `bql.brake` time after 0:20; her health at 5:00); row by row
`631_113` (icch13) through the new `--collisions` and `--redirects`.

**r7 verdict: untested** (merged after this window).

**Deaths per pull** (30 pulls each, 25N / 25H / 10H): Shroud 1.7 / 12.4 /
5.0, Blood Mirror 0.6 / 6.6 / 1.1, her melee 0.3 / 3.5 / 1.1, Twilight
Bloodbolt regular and Whirl 0.2 / 3.1 / 1.7, Splash 0.2 / 1.9 / 0.3, Swarming
Shadows 0.3 / 1.5 / 1.4, Delirious Slash 0.1 / 1.4 / 0.4.

**No failure picked** (the brief): the change set is decisions 44, 45, 46.
Same code at 10/25, normal/heroic, with or without a player.

**44, bite order.** `AssignBites` (`Jobs/BloodQueenBites.cpp`) handed the
nearest damage dealer: its median rank by damage done 25N A 9, B 10, C 10 of
14.0-15.4, 25H A 8, B 9, C 7 of 11.4-14.3; top 3 in 8-16 of 175-203 bites at
25N, 15-21 of 134-168 at 25H; 10H 3-4 of 3.2-3.8. Her health at 5:00, median:
25H A 23.1%, B 29.4%, C 30.0%; 25N 10.2, 6.4, 6.3%. Fix:
`IccBqlDamageScript` (`Jobs/BloodQueenDamage.cpp`, `UNITHOOK_ON_DAMAGE`,
after absorbs, pets and charms on their owner) adds each player's damage on
her to `BqlState::damage` through `AddBqlDamage`, reset with the state;
`RankBite` puts those the biter reaches first (3 yd at run speed with 1.5 s
of Frenzy to spare), then the old tier, then damage done (damage dealers
only), then distance. Reader `--bites` ranks each handed damage dealer.

**45, heal collisions.** `PartyMemberToHeal.cpp:85` skips a member under
another heal only outside raids, and the value is recomputed on every read
with no per-raid context, so the fix is a BQL node. Cast-time heals from
healers started on a target another player's was still on, per pull: 25H A
106, B 53, C 75 (31, 24, 28% of them), 25N 93, 63, 65, 10H 1.3-4.3;
overhealing on them at 25H 56, 58, 38% against 44, 43, 29% for the rest. 25H
by spell: Chain Heal 394, 242, 273, Holy Light 346, 209, -, Nourish 186, -,
223; by target: tanks 256, 118, 264, others under 65% 635, 316, 458, others
at or over 65% 172, 98, 25. icch13: 355 such heals, 120 colliding, 61%
against 47% overhealing. Fix: `icc bql heal spread` at `ACTION_MEDIUM_HEAL +
7.45` (over disc's penance on party, +7.4; under group heals, +8): when a
bot healer's shared pick is no tank, holds no `bql.tank` role, is at or over
25% and another player is casting a heal on it, it heals the member under 65%
in heal reach and sight with the least health plus 1% per 10 yd, by the same
test skipping others under such a cast (`bql.healskip`, `SPREAD_HEALS`);
not on side duty, mind controlled, or a shaman owing Tremor Totem. Reader
`--collisions`.

**46, redirects.** The generic `tricks of the trade` node goes to its
`tricks of the trade target`, a melee: per 25H pull Tricks on a melee A 10.7,
B 7.4, C 8.2 (25N 8.8-10.5, 10H 0.8-2.1), on the main tank 8.2-8.9,
Misdirection on the main tank 9.4-12.2; non-hunter ranged braked after 0:20,
summed per 25H pull, A 79, B 42, C 85 s. Fix: `icc bql redirect`
(`IccBqlRedirectAction` on `RaidRedirectThreatAction`, `ACTION_RAID + 2`) on
the BQL roster's main tank, human or bot, a rogue within 20 yd; the generic
redirect nodes blocked (`icc bql generic redirects`), the brake multiplier
exempts it, as at Festergut. Reader `--redirects`.

**Shared code:** `src/Ai/Raid/ICC/Shared/ICCScripts.cpp` registers the damage
hook (one declaration, one call); the hook sees every damage event server-wide
and returns at once unless the victim is her.

**Review fixes:** `AssignBites` hands a held bite again once the biter can no
longer reach it in the Frenzy left (a fear or a dodge on a long walk); the
spread casts Circle of Healing, Wild Growth and Prayer of Mending ahead of its
direct heals (the node outranks them in the holy priest's and druid's health
bands) and tries the next spell when a cast fails (a dry healer's Holy Light).

**Next window should show:** r7's `--loose` items (State); `--bites` handed
damage dealers mostly top 3 by damage at 25 (from a median 7-10th), no more
`frenzy` endings; `--pace` her health at 5:00 lower than 23-30% at 25H;
`--collisions` colliding heals per 25H pull well under 53-106 with
`bql.healskip` handoffs, 25H Shroud deaths under 12.4 per pull, `--mana`
healers dry later; `--redirects` every cast on the main tank near the 30 s
cap, none on a melee; non-hunter ranged braked under 42-85 s per 25H pull;
25N still 8 of 10 clean per design.

Previous verdict: r7 untested.
