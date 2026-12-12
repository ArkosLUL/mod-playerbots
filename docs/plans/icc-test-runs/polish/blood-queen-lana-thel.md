# Polish log: Blood-Queen Lana'thel (25N, 25H)

Trace slug `blood-queen-lana-thel`, raids `iccn` (25n) and `icch` (25h), DC
scenario `icc-blood-queen`: the lower spire and the council set done, the
princes and the intro NPC despawned (an evading prince would undo the council's
kill); dropped in her bowl at (4575, 2769, 400.14); DC engages her on the main
tank; she respawns 20 s after a wipe; the ICC zone buff is off. Comps: 25 2
tanks, 5 healers (decision 61); 10 2 tanks, 2 healers. Reader
`tools/botobs/bosses/blood_queen_lana_thel.py` (`--summary` is `--pace`,
`--mirror` and `--whirl`; `--guide` the video guide's tactics), tests in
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
Sorrow ticks every 2 s on the whole raid (25H 4889, about 30% resisted), 69%
of the damage the 25H raid took before 4:00 on `6e62e1cd2`, its healers dry at
2:10-4:50 (B first), Divine Plea late (first about 2:02). Direct heals
collide (24-31% of 25H cast-time heals on `b377e9b0b`, about 26% on
`f1cd37a61`). From the link at 2.5 s the healers walk to their nodes and cast
only instants until about 5.5 s. Air phase at 2:07, then 100 s after she
reaches the centre (her walk 2.6-3.7 s, Incite Terror at its end, Bloodbolt
Whirl at the top about 7 s later: 3 ticks 2 s apart, each bolt landing about
850 ms after its tick, the last up to 2.5 s after the channel; she lands about
11.8 s after the cast). Whirls at 25 come at 2:17 and 3:59-4:00 (102-103 s
apart, under the 2 min cooldown of Aura Mastery, Divine Sacrifice and
Anti-Magic Zone), at 10 at 2:14 and 4:17 (122.5 s); a third after Berserk
(5:40 at 25H). Pacts at 0:20, then every 30 s, 2:34 after the first landing,
each 1.5-7 s. On 25-man the last Swarming Shadows warning comes 7.9-9.9 s
before the first fear and 1.6-3.1 s before the second. Each air phase stalls
her health about 20 s (~4%). Her first bite at 0:15 takes her top threat but
her victim, the mirror and vampires; bot bites go to the most damage done
(r8). Damage done (`st.damage`) counts pets, which make their owner no threat,
and the 4-6 s an opener redirect hands the main tank; a rogue makes 0.71
threat per damage. A hunter's Misdirection can be cooling at the pull (cast
before it). Essence of the Blood Queen lasts 60 s at 25 (75 s at 10),
Frenzied Bloodthirst 10 s at 25 (15 s at 10), a bite on an immune target
misses and leaves the biter frenzied. Berserk at 5:30; 25N kills land at
5:23-5:42 since the upstream merge in `f094c7a60`. Boss health is ×1.3 on
this server (`configurationOverrides`
`AC_DUNGEON_SCALE_STAT_MODIFIER_RAID_*BOSS_HEALTH`). Twilight Bloodbolt (4 at
25, 2 at 10) goes to random players but her victim, the off-tank and Pact
members, and splashes 6 yd, never its own target. Bots carry Nitro Boosts (3
min). Avenging Wrath locks Divine Shield and Divine Protection 30 s (61988,
cleared with the 61987 marker unless Forbearance runs); it comes back about
2:06, just before the first Whirl. Feral druids' Barkskin cools 48 s (their
own cast gaps), 60 s for others. A shaman back from Reincarnation is out of
combat until it acts on the raid, and the shared burst multiplier passes an
out-of-combat bot. The movement gate refuses a move of equal priority until
the last one's time runs out (a forced lane walk held dodges 1.2-4.5 s).

**Compositions on `f6aff54e5`** (r12; before the enchant fix `421df6d8c`:
melee wore Giant Slayer, 2-6% short on damage; 9 25N pulls the instance reset
cut left out): 25N clean A 3 of 7, B 8 of 9, C 2 of 5, 17 kills of 21, the 4
wipes at Berserk with her at 0.2-16%. 25H 0 kills of 30, all wipes at
Berserk; her health at Berserk best A 3.4%,
B 5.7%, C 3.7%, medians 6.8%, 7.1%, 9.2% (11.1%, 9.4%, 11.2% on `f094c7a60`).
No 10-man jobs: 10N check passed on `42a171ef9`; 10H 0 of 30 on `6e62e1cd2`,
median wipe 4:01. 25N B over ten builds: 9, 7, 9, 10, 9, 9, 8, 10, 6, 8
clean.

**Open failures, ranked** (deaths across the 51 pulls on `f6aff54e5`, 25N /
25H; 10H on `6e62e1cd2`):

1. Damage: the raid lives to Berserk and wipes there, 25H her 3.4-9.2% short;
   Shroud of Sorrow 1028 (221 / 807, 10H 130) kills after it. Picked r1
   (mana), r6 (covers), r8 (heal spread, bites, redirects), r10, r11 and r12
   (first-vampire Misdirection, decision 89).
2. Blood Mirror 48 (12 / 36, 10H 57) and her melee 30 (6 / 24): at Berserk.
   Picked r1, r4, r9.
3. Swarming Shadows 22 (5 / 17, 10H 32): 25H in 12 pulls, median 3:55. At 10H
   the first fear catches a carrier with no guard, the lone priest keeps no
   ward. Picked r2, r4 and r5 (partial), r12 (walk back, the trail-end hold).
4. Twilight Bloodbolt: 25H Bloodbolt Splash 17 (9 pulls, median 2:34),
   regular 1 / 12.
5. Singles: Delirious Slash 2 / 1, Vampiric Bite 25H 2, Pact 25H 1, Waterbolt
   25N 1.

**`--guide` misses on `f6aff54e5`** (pulls, r12 reader): first vampire 9 (25N
A 2, C 1; 25H A 3, C 3), picked r10, r11, r12: a fourth window with it
present calls stuck unless question 1 is answered; walk back 4 (25N A 1; 25H
B 1, C 2); saved buttons 1 (25H A); lust 1 (25H B); bite hold 1 (25N B).
Whirl personals, pact cover, nitro, bite timing and bites on immune players
PASS 51 of 51.

**Fixes in place:**

- r1: opening hold (`bql.hold`), mirror walks beside the tank spot, tank
  stance node, druid Innervate on the driest healer. Works.
- r2: the shadows carrier spends its own fear guard on her walk; Mass Dispel
  takes a feared carrier first. Partial, carried by r3 and r4.
- r3: air nodes held until 3 s after the Whirl aura is gone
  (`BQL_WHIRL_TAIL_MS`). Works.
- r3, decisions 21 and 27: Fear Ward keeper (`bql.wardkeeper`); Tremor Totem
  per shaman party. Tremor works.
- r4: the class `fear ward on main tank` blocked for the fight (works); the
  shadow dodge keeps a target only on the ground, the mirror within 5 yd of
  the main tank (partial).
- r5, decision 34: the keeper wards, at any fear, the nearest other carrier
  with no guard whose trail outlasts the fear by 0.5 s. Works at the first
  fear and at 25N; partial at 25H.
- r5, decision 35: five melee groups, `GROUP_SPACING` 7.49, ground nodes
  near a group spot given up. Partial: a bolt on a still melee splashes 1.42
  others at 25N, 1.51 at 25H (from 2.22, 2.09).
- r6: class raid-cover nodes held while a Whirl before Berserk is ahead; a
  dealt cover that would not be back for the next Whirl waits for it unless
  another bot's of its kind is ready or it is a channel (`bql.coversave`);
  reader `--covers`. Works.
- r7: the main tank's Divine Shield blocked on the ground and once her Whirl
  starts (`icc bql main tank bubble hold`); reader `--loose`. Works.
- r8, decision 44: a bite goes to the most damage done on her
  (`IccBqlDamageScript`) among those the biter reaches in its Frenzy. Works.
- r8, decision 45: `icc bql heal spread` (`bql.healskip`), reader
  `--collisions`. Partial: collisions about unchanged, the 25H raid alive to
  Berserk.
- r8, decision 46: `icc bql redirect` on the main tank, generic redirects
  blocked, reader `--redirects`. Works.
- r9, decision 55: mirror healer (`bql.mirrorhealer`, `icc bql mirror heal`
  and `urgent`), a paladin's beacon on the main tank; reader `--mirrorheal`.
  Works.
- guide: bite hold (`bql.bitehold`), no bite pick on a player immune to
  physical, lust after the last Whirl, Whirl personals with a paladin's
  Divine Shield, saved personal buttons, stand walks detouring round shadows;
  reader `--guide`. Misses above.
- r10, decisions 81 and 114: Pact cover (`bql.pactcover`); Nitro Boosts on
  Pact walks past 20 yd and on bite, keeper and mirror walks that decide a
  death. Work: PASS 51 of 51.
- r10, decision 89: first-vampire Misdirection (`bql.firstvampire`); r11
  blocks the hunter's ICC opener redirect. Works: 42 of 51 (0 of 60 before);
  9 misses, 1 a cooling Misdirection (r12), 8 on threat (question 1).
- r11: Whirl personals press any time once the Whirl has ticked (works, 51 of
  51); a paladin's Avenging Wrath held for a Whirl its bubble would be ready
  for (partial: a paladin's Divine Shield at the first Whirl in 46 of 51
  pulls); Charge blocked while she is off the ground and a ground bite hold
  latched off once let go (work: the one bite-hold mind control was a chase).
- r12: the first-vampire hunter latched by Misdirection readiness; a lane
  walk's forced booking cleared at the trail's end or a Frenzy; save and
  Wrath holds count frenzied bots; `icc bql lust hold`; reader saved buttons
  read combat-row health. Verdict pending.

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
  two.
- The video sheet's spread rings, Pact marker, class bite order and
  clock-timed cover stagger: the lattice, Pact spot and damage-done ranking
  hold the same, and covers go by the predicted hit.

**User answers in force:** the ICC decisions in `icc-test-runs.PLAN.md`: zone
buff off; 7, two tanks; 61 (replaces 8's four), five healers at 25, two at 10;
8's druids Innervate healers, not DPS; 21, one priest keeps its Fear Ward for
the shadows carrier; 27, Tremor Totem per shaman party just after each Incite
Terror; 30, a change runs at every difficulty unless its mechanic is
heroic-only or a window shows normal loses by it; 34, at every fear the keeper
wards the first fear target without a ward; 35, five melee groups at every
difficulty; 40 (replaces 20's waiver), her 25H target stays 8 kills of 10 per
design, deaths not counted; check the strategy against the guides; 44, a bite
to the most damage done that the biter reaches, nearest on a tie; 45, at her
fight only, raid healers skip a member another healer's direct heal is on, the
shared heal pick unchanged; 46, Misdirection and Tricks on the main tank on
cooldown, amended by 89, one hunter's first Misdirection on the planned first
vampire; 44 and 46 at every difficulty; 55, one direct healer per design, no
discipline priest, puts the mirror tank first, at every difficulty; 62, the
video guide folded in; 81, Aura Mastery or Divine Sacrifice on each Pact; 114,
Nitro Boosts only where the run decides a death; 135, the enchant fix; 136,
core fixes are the new normal; every mechanic polished until bots do it in
every pull, not some. Done call: 25N 8 of 10 clean per design (met on
`98994c87b`, `6e1e78f04`, `71b843665`, `b377e9b0b`, `6e62e1cd2`, `f1cd37a61`;
missed on `f094c7a60`, `f6aff54e5`), 25H 8 kills of 10 per design, then the
10N (passed on `42a171ef9`) and 10H checks (clean kills).

**Open questions:**

1. First vampire by threat (r12): she bites her top threat, the plan picks
   the top damage done at 8 s, and in 8 of 51 pulls she bit another (a
   rogue 3, a warrior 3, a retribution paladin, a cat). Options: (a) plan
   the eligible damage dealer with the most threat on her at 8 s instead
   (no damage cost; the first vampire is then a top, not the top, damage
   dealer); (b) brake every other eligible damage dealer at 95% of the
   planned player's threat until the bite (certain; up to 7 s of their
   damage); (c) both. Recommended: (a), adding (b) only if a window still
   misses.
2. Bite target waits (r12): a bite target walks on to its stand while its
   biter chases it (iccn26: a 6.8 s chase, the Frenzy ending 3.7 yd short,
   a mind control). Option: a player handed to a frenzied bot, not held,
   over 3 yd off, pauses its stand walk until bitten or handed on; dodges,
   the Pact and shadows still win. Recommended: yes, at every difficulty.

## Round 12 (build `f6aff54e5`)

Read: window reports `w147-blood-queen-lana-thel-25n-job17.md` and
`-25h-job18.md`; the 51 valid traces (9 25N `mapgone` pulls left out)
through `--guide`, `--redirects`, `--bites`, `--fear`; per pull the
first-vampire hunter's casts, the damage done and redirect windows at
8-15 s; move refusals (`"r":"wait"`, `"hpr":"forced"`) after each trail end;
`dmg`/`heal` health around saved-button casts; the icch8 shaman's acts and
vetoes; the iccn26 biter's chase.

**Deaths by mechanic.** 25N (21 pulls): Shroud 221 (at Berserk), Blood
Mirror 12, her melee 6, Swarming Shadows 5, Delirious Slash 2, Twilight
Bloodbolt 1, Waterbolt 1 (iccn26, 3:17). 25H (30): Shroud 807 (every pull,
median 5:32), Blood Mirror 36, her melee 24, Swarming Shadows 17 (12 pulls,
median 3:55), Bloodbolt Splash 17 (9, median 2:34), Twilight Bloodbolt 12,
Vampiric Bite 2, Pact 1, Delirious Slash 1. No trash pull.

**Picked** (every `--guide` line missed, ranked by pulls): first vampire 9,
walk back 4, saved buttons 2 (one the reader's), lust 1, bite hold 1.

**Root causes:**

- First vampire, icch15 C: the lowest-guid hunter's Misdirection was cast
  about 6 s before the pull (its `icc bql redirect` casts at 0:23.9, 0:55.7,
  1:27.4 keep the 30 s cooldown), so it had none at 8-15 s; the other hunter
  spent its own on the main tank at 0:00.2. `FirstVampireHunter` went by
  guid only. Bug.
- First vampire, the other 8 (iccn1, 15, 25; icch1, 6, 13, 18, 25): the
  Misdirection landed on the planned player, but the bite went to her top
  threat: a rogue 3 times (each #1 by damage), a warrior 3, a retribution
  paladin (#6), a cat. In 7 of 8 the planned player's own opener redirect had
  handed its first 4-6 s to the main tank (a second hunter's Misdirection
  1.9-6.2 s, a rogue's Tricks 3.6-10.1 s); pets count in damage done; in 5
  of 8 the bitten player passed the planned on damage after 8 s. No damage
  dealer was braked before 15 s. Plan change: question 1.
- Walk back (icch11 B, icch27 C, icch9 C, iccn28 A): at a trail's end the
  last forced lane walk keeps its booking for its time, so the dodge
  (forced) and stand walk (combat) are refused (icch11 Ichlar: trail end
  2:08.562, dodge refused `hms` 1742 at 2:08.715; icch27 `hms` 4457, icch9
  1164, iccn28 3196 and 4020) and the bot walks on into older shadows; the
  first fear at 2:09.7-2:10.3 then holds the ended carrier there 8-11
  ticks. iccn28's trails ended at 2:58.4 and 4:40.2, no fear. Bug.
- Saved buttons, icch7 A: a cat druid frenzied at 3:26.393 cast Barkskin at
  3:26.490; `IsBqlPersonalSaved` used `OnWhirlPersonalDuty`, which leaves out
  a bot due to bite. Bug. icch1 A: a frost DK's Icebound Fortitude at
  1:52.153 was a last resort (heal rows at 1:52.129 show 23.3% after a bolt
  and its splash), between snapshots. Reader.
- Lust, icch8 B: the elemental shaman died at 2:25.467 and Reincarnated at
  2:25.708, out of combat; `RaidBurstWindowMultiplier` passes an
  out-of-combat bot, so Heroism went at 2:32.835 before the second Whirl;
  its Bloodlust try 9 ms later, in combat after the cast, was vetoed. Bug in
  shared code, held at her fight.
- Bite hold, iccn26 B: a hunter frenzied at 2:23.195, held to the air
  spread's end (2:26.125), then chased a target walking back to its stand
  (moved 7.5 yd at 2:29.4 by a slot reshuffle), was handed on at 2:31.854 to
  another player walking to its stand, and its Frenzy ended at 2:33.198 3.7
  yd short. Plan change: question 2.

**Fix** (Blood-Queen files only; same code at 10/25, normal/heroic, with or
without a player; no shared code touched):

- `FirstVampireHunter` latches from the pull the duty hunter whose
  Misdirection is back soonest after 8 s (`MisdirectionLateMs`), lowest guid
  on a tie.
- `UpdateLane` (now on the bot AI) clears `last movement` once the bot's
  trail is over or it frenzies, when it books a forced walk to a lane point
  (`BookedOnLanePoint`), so the next dodge or stand walk goes out.
- `OnWhirlSaveDuty`: the save and Wrath holds count frenzied bots; Whirl
  personals still skip them.
- `icc bql lust hold` blocks `heroism` and `bloodlust` while
  `IccBloodQueenBurstWindow` holds lust (`IsBqlLustHeld`).
- Reader: saved buttons also take the lowest `hp` of the player's own `dmg`
  and `heal` rows in the 1 s up to the cast; test added; saved buttons now
  fail only icch7.

**Next window should show** (with the enchant fix): `first vampire` PASS in
42 of 51 or more, no hunter with a cooling Misdirection planned; `walk back`
PASS 51, no `hpr` `forced` refusal after a trail end; `saved buttons` and
`lust` PASS 51; `bite hold` still open to a chase (question 2); whirl
personals, pact cover, nitro, bite timing, immune PASS; her health at
Berserk under 3.4-9.2%, 25H kills; 25N 8 of 10 clean per design.

**Previous verdict** (r11, per composition, on `f6aff54e5`): first-vampire
opener hold works in every design: 25N A 5 of 7, B 9 of 9, C 4 of 5; 25H A
7, B 10, C 7 of 10 (0 of 60 before), the misses one cooling Misdirection
and 8 on threat. Whirl personals work in A, B, C at 25N and 25H (51 of 51).
Avenging Wrath hold partial: a paladin's Divine Shield at the first Whirl in
46 of 51 pulls. Charge aloft and the chain-hold latch work: no Charge, no
flip; the one bite-hold mind control (25N B) was a chase. Reader saved
buttons and bite timing work, one more reader miss fixed above.
