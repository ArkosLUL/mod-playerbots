# Polish log: Blood Prince Council (25N, 25H)

Trace slug `blood-prince-council`, raids `iccn` (25n) and `icch` (25h), DC
scenario `icc-blood-prince-council`: no boss set done (the council checks none),
dropped at (4590, 2769, 361.16); the intro starts at 100 yd and the princes
stand up about 15 s later, then DC engages an attackable prince on the main
tank, which pulls all three (confirmed on the first pulls); the room's
Darkfallen despawned, the gallery's (z 384.7) not; the ICC zone buff off at
25N, 30% on every member and pet at 25H (decision 205, from `72e8bfe59`).
Comps (decision 61): 25 2 tanks, 5 healers; 10 2 tanks, 2 healers. Reader
`tools/botobs/bosses/blood_prince_council.py` (`--changes` the changes under
test with their back-outs, `--window <report>` the same per design over a
window; `--summary` is `--swings`, `--lances`, `--climb` and `--landings`;
`--guide` checks the video guide's and the sheet's tactics), tests in
`tools/botobs/tests/test_blood_prince_council.py`. Mechanics and decisions:
`docs/raids/icecrown-citadel/blood-prince-council.md`. Older rounds:
`polish/history/blood-prince-council.md`.

## State

**Where it stands.** Done by decision 269 on `7f46b4b07`; reopened 2026-12-25 by
the user's picks from the kill video study (decision 427,
`docs/plans/council-video-study/council-video-study.PLAN.md`, Results). Round 22
built 1, 2, 3's first half, 4 and 6: all 60 pulls of `aeb1f818d` killed, every
change kept. Round 23 built 5 (bomb shooters), 3's second half (brake) and
Bloodlust at 25N; no pulls on it yet.

**Fight model.** The Invocation sits on Valanar 0:00-0:45, then moves every
46 s to Keleseth or Taldaram at random, the other, Valanar again. Only the
empowered prince takes damage; damage on the others becomes threat, so a DoT
or cleave on one turns him on its caster, and an owner that never hits an
idle prince holds him on taunts alone against healing threat split over all
three. A taunt lends a prince for 3 s; then threat decides (110% of the
victim's to take him in melee range, 130% at range). Roster at normal
(decisions 79, 80): the second tank (A: blood DK, B and C: bear druid) on
Keleseth at the stair foot, the main tank on Valanar and Taldaram on top of
the stairs. At 25H (161) the main tank on Valanar, the second on Taldaram at
node 5, a stand-in on Keleseth near the room's centre (DK DPS, paladin DPS,
warlock, other ranged; also with one living tank). Healers and ranged stand
where they stand, all fight. Taldaram's swings reach 45-49k, a non-tank's whole
health. Keleseth casts from 10 yd, so he stops about 13 yd off his victim. His
Empowered Shadow Lance (95-100k raw, 65% kept per Shadow Resonance stack, every
2.4 s) one-shots any non-owner it turns on, and the owner at 2 stacks or under
75% health at 3. A nucleus spawns every 10-15 s, 35-60 yd from him, lives 75 s
and takes whoever last hit it directly, a cleave or Swipe off Keleseth included.
An immunity to melee drops Keleseth and the nuclei off their victim. Heroic
Shadow Prison ticks only on a moving player and grows each moving second, gone
after 10 s still. A Shock Vortex lands on a random player and knocks back within
12 yd for 30 s. A Kinetic Bomb landing throws everyone within 50 yd 34-36 yd
(heroic 42), the tanks out of healer reach; every damaging hit lifts a bomb, and
a pet or bot following one up reaches the Blood-Queen (z 402), whose engage
teleports the raid out. A Ball of Flame spawns over Taldaram as the cast starts,
marks a player outside 10 yd of him and chases 3 s later by 1000 threat on the
mark, which a live Misdirection or Tricks of the Trade passes on; after that it
follows threat, so healing threat switches it, mostly to a healer, and it can
pass to a totem or pet. Flames hits 15 yd round the victim, and a mark that
walks toward the ball before the chase brings it into the raid. Each Empowered
Flare hit on a member takes one of an Inferno's 25 stacks (4800 each at 25H):
three soakers on the path, or the spread it flies through, bring it to the plain
12k.

**Compositions** (kills, clean A/B/C, 10 pulls a design). 25N: `7f46b4b07` 30,
9/10/10; at the done rule on every build since `4f95646ef` but `6e62e1cd2`,
`f094c7a60` and `f6aff54e5`. 25H, with the zone buff: `72e8bfe59` 28, 7/8/5;
`490b0daf0` 24, 7/6/7; `50b75b0cb` 30, 5/10/10; `7f46b4b07` 29, 8/10/8;
`9aed8c1b4` 28, 10/9/8 at 60 raids at once, and 25 of 30 at 120, the load. 25H
Empowered Shadow Lance deaths a pull over those five: 2.6, 3.5, 1.6, 1.6, 2.0.
`aeb1f818d`: 30 and 30, 25N 10/10/10, 25H 10/10/9; median kill 25N 3:20 (A 3:19, B
3:14, C 3:26), 25H 3:24 (3:19, 3:23, 3:26).

**Open at 25H, ranked by seconds** (30 kills of `aeb1f818d`):

1. Kinetic Bombs: 101 s of the shooters' cast time and 2.1 landings a pull (r23).
2. Keleseth's phase: 28% of the dealers braked after 0:40, B 43% (r23).
3. Ranged out of the empowered prince's reach 11/10/13% of V/K/T, A 18% in
   Taldaram's: throws, each phase's start, shooters standing for a bomb (r23 in
   part).
4. `--guide` (FAIL of 30, 25H/25N): `kinetic bombs` 26/27, `vortex spread` 25/11,
   `in reach` 19/10, `inferno away` 16 of 28/22, `nucleus thefts` 15/6, `nucleus
   stacks` 13/1, `lance externals` 13 of 20/7 of 7, `stair-top tanks` 6/1,
   `keleseth heals` 4 of 20/0, `heroism` 0/15 (r23).

**Fixes in place** (each held unless said):

- r1-r3: nuclei grabbed by a damaging spell; hands off (nucleus the owner's,
  bomb its shooter's and duty pet's in the window); bomb height over its own
  target, in-reach shooter first, walk into reach before the window; Starfall,
  non-tank Death and Decay, DoTs on attackers and Blade Flurry held.
- r5-r9: a stand-in with a nucleus in reach holds still for its hit; Keleseth's
  melee owner let go at 15 yd; a ball on a bot's totem or minion chases that bot;
  stand-in order DK, paladin, warlock; no Hand of Protection on an owner; pet
  splash autocasts held near a nucleus; nucleus walks in his phase too.
- guide: lance externals, Aura Mastery at Inferno balls, Divine Sacrifice at
  Empowered Shock Vortex, the Inferno victim's straight step away, a heroic
  button on lethal Shadow Prison moves.
- r10-r11: stair-top tanks, opening spots, Keleseth heal focus, Divine Hymn
  after landings, Nitro Boosts, a stair-top tank at a vortex's edge.
- r12: Misdirection and Tricks of the Trade blocked; Inferno keep-out and wait;
  a ball victim moves only for its ball.
- r13-r15: heroic Shadow Prison rest, owners too outside Keleseth's phase;
  melee `rejoin`; taunts by the spell's reach, Righteous Defense; 25H split.
- r16-r17: owners build threat before their first spot walk (`bpc.lead`); the
  25H melee stand-in's walk-in (`bpc.walkin`).
- r18-r20: walks round a live Shock Vortex (`bpc.detour`), waiting where none
  fits; soakers only from bots that reach the path; a turning ball or soak walk
  clears the movement lock; Hymn dealt per landing (partial).
- r21: landing also read off a bomb dead or gone under 6 yd; decision 256
  (`bpc.regain`), 266 (`bpc.massdispel`), 265 (hands off idle princes). Kills and
  clean pulls held (above); its own sections not read since, no lane ran.
- 2026-12-23 (user): a healthstone for the Inferno victim. Pending.
- r22, held: walks end on the floor; Bloodlust with Valanar or Taldaram empowered;
  Beacon of Light, Sacred Shield, Frost Presence and the opener's Misdirection for
  Keleseth's holder; own places, for r10's stacks, r15's and r16's runner nodes
  (162, 185) and decision 23's healer walk.
- r23: below. Pending.

**Tried and rejected:**

- Taunting nuclei (pre-r1): a taunt lends one for 3 s, then it drifts to a
  healer.
- Holding Keleseth's tank's area damage (r2 review): it only cost him threat; no
  Swipe landed on a held nucleus.
- A warlock as the first 25H stand-in (r5-r7): 26-31k health, dead on all 30
  pulls on two builds; decision 32 put the DK first.
- A DPS warrior on Taldaram (r10, 79): one swing out-hits its health, dead in
  all 60 pulls on `f094c7a60`.
- One tank on Valanar and Taldaram at 25H (r12-r14): paired swings killed it in
  14 of 30 pulls on two builds.
- Shared stacks in Keleseth's and Taldaram's phases (r10-r21, 77): 65% of the
  healers' and ranged's walking, the whole stack off each floor vortex.
- Keleseth's stack moved to node 13 (study, 2b): replayed at about half of own
  places' gain; the user picked the version without a stack.
- Bloodlust in Keleseth's phase (sheet): never cast, two rules exclude each
  other there; his phase is also the slowest.

**User answers in force:** the ICC decisions in `icc-test-runs.PLAN.md`: 1, zone
buff off at normal; 205, 25H with the 30% zone buff; 7, two tanks (no lane
proposes a third); 61, healers; 30, a change runs at every difficulty unless its
mechanic is heroic-only or normal loses by it; 32, the stand-in order; 78,
Valanar and Taldaram on top of the stairs; 79, 80, 161, 186, who tanks what; 111,
opening spots; 112, healers focus Keleseth's tank early; 113, Hymn after a
landing; 114, Nitro Boosts only where the run decides a death; 131, every
mechanic in every pull; 153, the Inferno keep-out; 154, the heroic stand-in stays
where its last grab left it; 163, owners rest at 6 Prison stacks outside
Keleseth's phase; 195, its walk-in once per hold; 256, its walk back into taunt
range (5 s lane may tune); 257, 153, 161 and 163 lane may tune; 265, idle princes;
266, Mass Dispel at 3 carriers (lane may tune); 270, done bosses run only after
upstream merges; 274, DC clears cooldowns and Sated before the first pull. The
study's picks (2026-12-25, "Pass all six to the raid polish loop") ended 77, 162,
185, 23 and lust in Keleseth's phase.
Done call: 8 of 10 clean per roster design at 25N and 25H, then the 10N and 10H
checks.

**Open questions:** the splash hold also keeps auras, shouts and Horn of Winter
back near an idle prince (about two bots a pull at 25N), as the shared
`IsRaidAreaDamage` reads area buffs as damage. Exempt them for every raid?
Recommended: yes, there, in a round of its own that reads every raid using it.

## Round 23 (on `aeb1f818d`'s code and pulls)

Read: the plan (decision 427's last two picks and Bloodlust at 25N), 30 pulls a
size of `aeb1f818d`, all kills, clean 10/10/9 at 25H and 10/10/10 at 25N.

**Verdict on round 22: kept whole.** No row past its back-out but one, by a point
(25H, then A/B/C; 25N):

| Row | was | 25H | A/B/C | 25N |
|---|---|---|---|---|
| under the floor | 6 of 30 | 0 | 0 | 0 |
| Bloodlust | 2 of 30 | 30, at 0:07 | 10/10/10 | 15, at 2:30 |
| Keleseth off his holder, kills | 19 of 28 | 4 of 30 | 1/0/3 | 2 of 30 |
| dealers braked from 0:40 | 45-51% | 28% | 25/43/16 | 8% |
| yards a pull | 4,322 | 1,446 | 1,610/1,206/1,521 | 1,146 |
| ranged out of reach V/K/T | 8/27/18% | 11/10/**13**% | T 18/9/12 | 7/7/8% |
| owner short of two healers | 6/17/5% | 7/6/6% | - | 9/4/11% |
| shared hits a cast | 4.1 | 1.2 | 1.1/0.9/1.4 | 0.9 |
| Inferno balls with stacks | 5 of 108 | 5 of 75 | 2/1/2 | 1 of 72 |
| landings a pull | 2.9 | 2.1 | 2.5/1.4/2.5 | 1.7 |
| Beacon, Sacred Shield | neither | 86%, 77% | - | 97%, 97% |
| first owner dead in his phase | 5 of 30 | 2 | 0/0/2 | 0 |

**Reach in Taldaram's phase, 13% against 12.** Own places lowered it from 18%, but
one of their rules costs part of it: spots were searched 45 yd round the bot only,
so ranged thrown 74-100 yd off found none and stood there (`631_363` 1:34, five
of A's for 40 s; `631_362` 2:19, three of C's for 44 s). Mended, `c9816a22f`: over
45 yd off with no spot, walk 20 yd nearer him, look again. The rest is the phase's
start (5.5 points), throws (4.8) and shooters standing for their bomb. Not
mended: a shooter on the stage no spot serves both ways.

**Bloodlust at normal, `85dd02cd6`.** Not the shared rule the plan named (a boss a
tank spec has held): that lets go at about 3.5 s. Then `icc bpc splash` vetoes it
in all 30 pulls: `IsRaidAreaDamage` counts a raid-wide buff as area damage, and an
idle prince stands within 12 yd, as at normal one tank holds two on one spot. At
25H the split keeps them apart. The splash hold and the brake now let Bloodlust and
Heroism through. `Classes/BloodPrincesMultipliers.cpp`.

**Bomb shooters, `7c6950c96`** (`Jobs/BloodPrincesBombs.cpp`, `BloodPrincesPlaces.cpp`,
`bombShots` in the state):

- In reach, a shooter fires from 7 s before the bomb lands, rising or not, if its
  lift will peak under 18 yd. Out of reach still 5 s: the walk starts before it.
- No second cast from its cast's end until its shot has landed.
- Nobody in reach: the ranged bot that arrives first (cast left, walk, 1.5 s for
  its first cast, none for a hunter), no longer the class order; soakers and ball
  victims skipped. Where a vortex covers the straight spot, the nearest one 20-80
  degrees round the bomb.
- A bomb walk goes on once its window opens, urgent then.
- A bomb that went off is dropped once unselectable, 1 s after the blast (`Scan`,
  `State/BloodPrincesTick.cpp`): 12 of 64 landed ones at 25H and 5 of 51 at 25N
  stayed 5 s more, their shooters on them without a cast, and the urgent walk would
  have sent them there.
- The duty pet keeps off a bomb peaking over 18 yd too: imps' Firebolts, not the
  bots, made the climbs (16 of 275 bombs over 25 yd at 25H, highest 34.4).

**Brake, `90bc9eafd`** (`Jobs/BloodPrincesTargets.cpp`): dealers over 3 yd outside
Keleseth's melee range are stopped at 110% of his holder's threat and freed at
100%; inside, and on the other princes, 90% and 80% as before. The core turns him
at 130% at range.

**Reader.** `--changes`: new row `bomb shots`; `bloodlust`, `keleseth threat` and
`own places` measured against `aeb1f818d`; `--climb`'s window is the new one.

**Next pulls should show** (30 a size, `--window <report>`):

| Figure | was 25H / 25N | aim | back out |
|---|---|---|---|
| Bloodlust | 30 at 0:07 / 15 at 2:30 | every pull, 5-10 s in | a dealer killed by Valanar's melee in his first phase |
| landings a pull | 2.1 / 1.7 | 1.5 | over 3.0 |
| shooters' cast time on bombs a pull | 101 / 79 s | no more | - |
| bombs over 25 yd up | 16 of 275 / 4 of 274 | none | any (the plan's) |
| dealers braked from 0:40 | 28% / 8% | 15% / 5% | - |
| Keleseth off his holder, kills | 4 / 2 of 30 | 4 | over 9 of 30 |
| ranged out of reach V/K/T | 11/10/13 / 7/7/8% | 10/9/10 / same | over 12% in one |
| yards a pull | 1,446 / 1,146 | 1,500 / 1,200 | over 2,500 |
| kill time, median | 3:24 / 3:20 | 3:20 / 3:10 | - |

The build before already broke "any bomb over 25 yd up": a few left mean this round
fell short of its aim, over 16 that it made climbs worse.

Retunes: none. New numbers (lane may tune): 7 s, 18 yd, 1.5 s first cast, 20
degree turns, 3 yd melee slack, 20 yd stride.

**To navprobe:** no fixed coordinate is new. Bomb spots are floor points 28 yd
(hunters 33) at most from a live bomb, own places' strides within 8 yd of a lattice
node; height and sight checked in the game (a bomb's straight spot height only),
the path not.

Shared code: none. For every raid: `IsRaidAreaDamage` reads area buffs as damage,
so any raid's splash hold can keep Bloodlust, auras and shouts back. Verdict:
changed.
