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
C: bear druid) must be that player all fight. Shroud of Sorrow ticks every 2 s
on the whole raid (25H 4889); at 25H healers run dry at 2:03-4:07, and direct
heals collide (in raids the shared `PartyMemberToHeal` never skips a member
another healer is already healing: 85% overheal on raid members at 90% or
more). Air phase at 2:07, then 100 s after she reaches the centre (her walk
2.6-3.7 s, Incite Terror at its end, Bloodbolt Whirl at the top about 7 s
later: 3 ticks 2 s apart, bolts landing up to 2.5 s after the channel; she
lands about 11.8 s after the cast). Whirls at 25 come at 2:17 and 3:59-4:00
(102-103 s apart, under the 2 min cooldown of Aura Mastery, Divine Sacrifice
and Anti-Magic Zone), at 10 at 2:14 and 4:17 (122.5 s). The second is the 25H
killer: 4.5 deaths per pull within 12 s against 0.7 at the first. On 25-man the
last Swarming Shadows warning comes 7.9-9.9 s before the first fear and
1.6-3.1 s before the second. Each air phase stalls her health about 20 s
(~4%). Bites from 0:15, Berserk at 5:30; 25N kills land at 5:04-5:25 (median
5:14). Boss health is ×1.3 on this server (`configurationOverrides`
`AC_DUNGEON_SCALE_STAT_MODIFIER_RAID_*BOSS_HEALTH`). Twilight Bloodbolt (4 at
25, 2 at 10) goes to random players but her victim, the off-tank and Pact
members, and splashes 6 yd, never its own target.

**Compositions on `71b843665`** (10 pulls per design): 25N clean A 10, B 9, C
9 (iccn8 B Berserk at 1.9% with 21 alive, iccn30 C Berserk at 10.4% with 25
alive): 25N meets its rule a third build running. 25H 0 kills of 30, wipes
4:36-5:53; best icch13 and icch22: 25 alive at 5:00, her at 5.2% and 8.3% at
Berserk. 10N and 10H cut short by a server crash (2 valid 10N pulls: a clean
B kill, a C wipe; no 10H). 25N B over five builds: 9, 7, 9, 10, 9 clean.

**Open failures, ranked** (deaths across the 60 pulls on `71b843665`):

1. Shroud of Sorrow 412 (25N 50, the two Berserk wipes; 25H 362): the 25H
   collapse after the second Whirl, healers dry and raid cooldowns spent at
   the pull or the first Whirl. Picked r6.
2. Blood Mirror 159 (25N 3, 25H 156): after the mirror's death. At 25H 5 of
   30 mirrors died at 0:06-0:07 to two mirrored hits (23.6k, 28.7k in 2.5 s
   on about 59k) while healers walked to their nodes, casting only HoTs on
   the main tank.
3. Twilight Bloodbolt 25H 142 (Whirl 89, regular 53), 25N 7; Splash 25H 56.
4. Her melee 25H 102, 25N 9; Delirious Slash 25H 32.
5. Swarming Shadows 25H 49, 25N 5: at 25H's second fear 5 carriers feared
   with no guard or ward died within 12 s (4 to their own shadows), the
   keeper alive and its ward unspent each time; cause unread. Picked r2 and
   r4; a third failing pick makes it stuck.
6. 25H damage: the two pulls alive at 5:00 still ended 5-8% short. Ranged
   braked up to 38-69 s per 25H pull (warlocks; none at 25N).
7. Singles at 25H: Bite 18, Pact 16, mind-controlled vampires' spells 9.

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
  fear and at 25N; partial at 25H (item 5).
- r5, decision 35: five melee groups, `GROUP_SPACING` 7.49, ground nodes
  near a group spot given up. Partial: a bolt on a still melee splashes 1.42
  others at 25N, 1.51 at 25H (from 2.22, 2.09); 25H melee Splash deaths
  outside the Whirls 35 (from 31); 25N kill median unchanged.
- r6: class raid-cover nodes held while a Whirl before Berserk is ahead; a
  dealt cover that would not be back for the next Whirl waits for it unless
  another bot holds a ready one of its kind or it is a channel
  (`bql.coversave`); reader `--covers`. Verdict pending.

**Tried and rejected:**

- Ice Block as a carrier guard: it roots the carrier on its own trail.
- Will of the Forsaken as a guard: its fear immunity lasts 100 ms.
- A keeper ward with no trail margin: carriers with 0.04-0.11 s of trail
  left at the first fear spent the second fear's ward.
- A healer hold on topped-up targets (raid 85%, tank 90%) for 25H mana: by
  replay it holds few casts and loses more effective healing than it saves.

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
`6e1e78f04`, `71b843665`), 25H 8 kills of 10 per design, then the 10N and
10H checks (clean kills).

**Open questions** (from the round 6 guide check), each with my
recommendation:

1. Bite order: the guides bite the top single-target damage dealers first,
   in descending order; the code bites the nearest damage dealer. Recommend:
   the one with the most damage done on her so far that the biter reaches in
   its 10 s, nearest as the tie-break, at every difficulty: the 25H kills are
   5-8% short at Berserk.
2. The mirror takes an air node over the Whirl; the guides keep tanks put.
   Recommend keep: on the main tank each takes the other's bolt splash too,
   and r4 brings it back for the landing.
3. Beacon of Light from two holy paladins, one per tank (Wowhead).
   Recommend no: no design has two holy paladins, and decision 8 keeps four
   healers.
4. Heal collisions: in raids the shared `PartyMemberToHeal.cpp:85` sends
   every healer to the lowest member. Recommend: raid healers skip a member
   another healer's direct heal is already on, as outside raids, tried for
   one ICC window first since it is shared code.
5. Threat redirection: Misdirection and Tricks on the main tank on cooldown,
   as decision 19 does at Festergut, since 25H ranged sit braked up to
   38-69 s per pull. Recommend yes, at every difficulty.

## Round 6 (build `71b843665`)

Read: `w138-blood-queen-lana-thel-25n-job3.md`, `-25h-job4.md`,
`-10n-job5.md`, `-10h-job6.md`; all 60 25-man traces by scratch scans (raid
cooldown casts against the Whirls, deaths and players under 25% per Whirl,
direct-heal overheal by the target's health before it, healer casts in the
first 10 s, brake time, a heal-hold replay, 10-man Whirl gaps) and `--splash`,
`--fear` through the reader; row by row `631_111` (icch13), `631_96`
(icch22), `631_92` (icch2).

**r5 verdict, per design:** decision 34 works at the first fear (no keeper
ward there, 0 of 60) and at 25N (second-fear carriers dead within 12 s 1 of
25); at 25H 13 of 25, 8 in the Whirl collapse (Shroud, bolt, splash), 5
feared with no ward, the keeper alive and unspent. Decision 35 partial
(State); 25N kills 5:04-5:25, median 5:14, unchanged.

**Deaths by mechanic:** 25N Shroud 50, her melee 9, Twilight Bloodbolt 7,
Swarming Shadows 5, Blood Mirror 3, Bite 2, Splash 1, Consecration from a
mind-controlled paladin 1. 25H Shroud 362, Blood Mirror 156, Twilight
Bloodbolt 142 (Whirl 89, regular 53), her melee 102, Splash 56, Swarming
Shadows 49, Delirious Slash 32, Bite 18, Pact 16, vampires' spells 9.

**Guides against the code** (WT = Warcraft Tavern 10/25, WH = Wowhead; paths
under `src/Ai/Raid/ICC/BloodQueen/`; core = `boss_blood_queen_lana_thel.cpp`):

| Tactic | Guide | Strategy (file:line) | Verdict |
|---|---|---|---|
| Pact | pre-picked spot near the middle (WT) | spot 1, 6 yd south of the centre (`Jobs/BloodQueenCommon.h:46`, `Jobs/BloodQueenPact.cpp:31`) | matches |
| Spread | 6 yd always; melee in 2-3 small stacks (WT) | 7.5 yd lattice (`Jobs/BloodQueenCommon.h:69`); five groups (`Jobs/BloodQueenStands.cpp:145`) | matches (five by decision 35) |
| Swarming Shadows | to a room edge, away from the Pact spot (WT, WH) | wall lanes (`Jobs/BloodQueenShadows.cpp:60`) | matches |
| Incite Terror | Tremor; priests Fear Ward self, then Mass Dispel; racials (WT, WH) | `Jobs/BloodQueenStands.cpp:367`; `Jobs/BloodQueenFear.cpp:244`, `:340`, keeper `:127`; racials `src/Ai/Base/Strategy/RacialsStrategy.cpp:66,72` | matches |
| Re-spread for the Whirl | back to 6 yd after the fear (WT, WH) | air nodes until 3 s after the Whirl (`Jobs/BloodQueenStands.cpp:436`) | matches |
| Raid cooldowns | save them for the Whirl (WT); Divine Guardian, Aura Mastery + Shadow Resistance Aura, Divine Hymn (WH) | class nodes held only over the Whirl's lead-in (`BloodQueenDefinition.cpp:84`); 25H Divine Hymn 49 casts outside a Whirl, 1 at one | bug, fixed this round |
| Personal cooldowns | over the Whirl (WH) | `Classes/BloodQueenActions.cpp:186` | matches |
| Shadow resistance | Mark of the Wild (WH) | a druid per design; Shadow Resistance Aura (`Jobs/BloodQueenCommon.cpp:124`) | matches |
| Heroism | at 16 vampires, about 4:30 (WH) | 16 (10-man 8) or 4:40 (`Jobs/BloodQueenCommon.cpp:108`) | matches |
| First bite | highest threat but the tanks (WH); tanks top two on threat (WT) | core skips only her victim and the 70821 holder (core:130); tanks and mirror braked until the first vampire (`Jobs/BloodQueenTargets.cpp:84`) | matches |
| Bite order | top single-target DPS first, descending; ranged slightly ahead; stay near your next biter (WH); never a healer (WT) | damage dealers, then tanks and mirror, then healers, nearest first (`Jobs/BloodQueenBites.cpp:25`, `:83`) | differs, question |
| Tanks in the air phase | stay put (WT, WH) | main tank on the tank spot (`Jobs/BloodQueenStands.cpp:540`); the mirror takes an air node (`:553`) | differs, question |
| Mirror at the landing | nearest the main tank (WH) | mirror stand on the main tank (`Jobs/BloodQueenStands.cpp:558`) | matches |
| Delirious Slash | on the off-tank (WT, WH) | core takes the off-tank within 10 yd (core:410); the mirror stands on the main tank | matches |
| Tank defensives | for the end (WH) | under 40% or the last minute (`Jobs/BloodQueenDefensives.cpp:169`) | matches |
| Beacon of Light | two holy paladins beacon each tank (WH) | the class beacon on a tank (`src/Ai/Class/Paladin/Strategy/HealPaladinStrategy.cpp:29`); at most one holy paladin per design | differs, question |
| Healers | 4-6 at 25, 1-3 at 10 (WT, WH) | 4 and 2 | matches |

**Failure picked: Shroud of Sorrow, the 25H collapse after the second
Whirl.** Per 25H pull, means: deaths within 12 s of the first Whirl 0.70,
players under 25% at its worst snapshot 1.8; at the second 4.47 and 4.1. Raid
cooldowns cast at 25H, outside a Whirl/at one: Divine Hymn 49/1 (two priests
at 0:06-0:14 in most pulls), Divine Sacrifice 70/25, Aura Mastery 40/36, Tranquility 0/21;
at the second Whirl nearly none, e.g. `631_92`: Divine Sacrifice and Aura
Mastery at 2:12-2:13, Aura Mastery alone at the first Whirl, nothing at the
second. Root cause: `IsBqlWhirlCoverHeld` (`Jobs/BloodQueenDefensives.cpp`)
blocked the class cover nodes only between the Whirl aura and its first bolt
(`RaidHitLeadIn`), so the generic healer and paladin nodes spent every cover
on any group damage; and the deal (`RaidDefensive.cpp` `Deal`) hands out
every ready cover at the first Whirl, where a 2 min one cannot come back for
the second 103 s later.

**Fix** (BQL files only):

- `IsBqlClassCoverHeld` blocks the class cover nodes while she is live and a
  Whirl before Berserk is ahead (this one until 3 s after it, or a next one
  estimated before Berserk); after the last one they run free.
- `GetBqlWhirlCover`: a dealt cover waits (`bql.coversave` `1`) when its
  cooldown (talents applied) outlasts the time to the next Whirl
  (`nextWhirlMs`, the Whirl's first sight plus the next air timer plus the
  3 s walk, `BloodQueenTick.cpp`) and that Whirl comes before Berserk, unless
  it is a channel or another living bot holds a ready one of its kind (Divine
  Guardian talent, own Shadow Resistance Aura for Aura Mastery): the deal
  hands out one of each kind per Whirl. At 25 the first Whirl gets the Hymn
  and Tranquility, the second Aura Mastery, Divine Sacrifice, Anti-Magic Zone
  and a second priest's Hymn; at 10 every 2 min cover reaches both.
- Reader `--covers` with tests. Same code at 10/25, normal/heroic, with or
  without a player (a human's covers were never dealt). Shared code: none.

**Next window should show:** `--covers` no raid cooldown outside a Whirl
before the last one, at 25 Aura Mastery and Divine Sacrifice at the second
Whirl with `bql.coversave` at the first; at 10 the 2 min covers at both;
25H deaths within 12 s of the second Whirl under 4.5 per pull and of the
first no worse than 0.7; 25H players alive at 4:30 up (`--pace`); 25N still 8
of 10 clean per design. A first Whirl at 25H much worse without the 2 min
covers argues for splitting them instead.

Previous verdict: r5 keeper fix works except at 25H's second fear; five
melee groups partial (above).
