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
the user's picks from the kill video study
(`docs/plans/council-video-study/council-video-study.PLAN.md`, Results). Round 22
built 1, 2, 3's first half, 4 and 6; 5 (bomb shooters) and 3's second half (brake
at 110% for dealers outside his melee reach) come after its window.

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

**Open failures at 25H, ranked by seconds and deaths** (study, 30 pulls of
`9aed8c1b4`; what answers each):

1. Changes of prince, 7.7 s of damage lost each: ranged and healers walked
   21-35 yd to a new node first (own places, r22).
2. Keleseth's phase at 60-66% of Taldaram's pace: half the dealers braked on
   the DK's thin threat after 45 s; he sat on a member not holding him in 19 of
   28 kills; Empowered Shadow Lance 59 deaths in 12 pulls (presence and
   Misdirection r22, then 3's second half).
3. Kinetic Bombs, 2.9 landings a pull, 16 of 39 deaths in kills within 12 s
   after one (proposal 5, next round).
4. Empowered Shock Vortex, 12 deaths in 7 pulls, nearly all at the first cast of the
   second Valanar phase (own places).
5. Falls through the dais, 6 pulls (2 by only 7-8 yd), 3 holders dead, the start of a
   wipe (r22).
6. No Bloodlust in 28 of 30 pulls (r22).
7. `--guide` on `50b75b0cb` (FAIL of 30, 25N/25H), older than these builds:
   `vortex spread` 30/30, `hymn on landing` 19/16, `inferno away` 12/11,
   `lance externals` 12/9, `nucleus thefts` 9/22, `nucleus stacks` 7/13,
   `keleseth heals` 5/6, `vortex dodge` 5/7, `stair-top tanks` 3/10, `shadow
   prison` 0/5.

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
- r22: below. Pending. Own places replace r10's stacks, r15's and r16's runner
  nodes (162, 185) and decision 23's healer walk.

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

**Open questions:** none. (r21's, on cooldowns and Sated before a pull, was
answered by 274; nobody was Sated: the shared lust also waits for a boss a tank
spec has held, and a DPS holds Keleseth.)

## Round 22 (on `9aed8c1b4`'s code and pulls, no new ones)

Read: the study's Results, `facts/ours.md` and `facts/walks.md`; its cache of the
30 25H pulls (window 199, 28 kills), replayed again with this build's numbers.
Steps 2 to 4 and the stop rules waived by the task; one commit per proposal.

**1, `293d9d87e`: falls through the floor.** `GetBpcNucleusWalk`
(`Jobs/BloodPrincesNuclei.cpp`) kept the walker's height for its goal; the dais
is up to 3 yd higher, and of 117 walks ending over 2 yd under it 12 sank. The
goal now takes the room floor's height (`OnRoomFloor`), as do soak, bomb and own
place goals. No floor there: no walk.

**4, `2401585e9`: Bloodlust with Valanar or Taldaram empowered.** One line in
`Jobs/BloodPrincesCommon.cpp`; the shared burst code is untouched.

**6, `c8a3cf63e`: Beacon of Light and Sacred Shield on Keleseth's owner** while he
is empowered (`icc bpc holder buff`), the class picks blocked meanwhile. In every
mode; at normal his owner is a tank and mostly had one of the two.

**3, first half, `de23ecf54`:** Frost Presence for a DK dealer holding him, the
rotation's presences blocked; the opener's Misdirection from the nearest hunter
to the holder. Two things the study didn't say: that hunter must shoot Keleseth
while it runs, idle or not (hands off exempts it), and one left unspent is taken
off at 0:15, before the first ball at 0:20. No hunter in the raid: none.

**2, `f0040a154`: own places** (`Jobs/BloodPrincesPlaces.cpp`, `bpc.place`): the
rules are in the boss doc's Layout. Gone: both stacks, the live node deal, the
runner nodes, the healers' walk to a thrown tank at normal (their reach rule
covers him in every mode). Kept: opening nodes before the pull. The review made a
called-off walk stop (`IsBpcPlaceWalkOver`): it ran on into the vortex cast.

Replay, 30 pulls, played against this build's rules:

| | played | own places |
|---|---|---|
| healers' and ranged's yards a pull | 4,466 | 1,612 |
| ranged out of reach V/K/T | 8/27/17% | 9/8/11% |
| two healers on the empowered owner V/K/T | - | 93/93/94% |
| shared vortex hits a cast, healers and ranged | 4.3 | 1.2 |
| the same, melee | - | 4.5 |
| Flames hits a pull | 50 | 13 |
| Inferno balls going off with stacks | 0 of 94 | 1 of 73 |
| Shadow Prison on them a pull | 2,074k | 716k |
| bomb shots out of reach | 6% | 12% |

With a 1.0 s reaction instead of 0.25 s nearly the same (shared 1.0, melee 6.5).
Not in the replay: totems, auras and group heals over a spread raid, and whether
the walked seconds turn into damage.

**Reader.** `--changes` (one row per change, value, was, aim, back-out) and
`--window`; `--climb` sees falls; `--guide` `heroism` fails when never cast, `in
reach` replaces `stacks`, `vortex spread` names the first cast of Valanar's second
phase; `idle princes` says what it can't see; `bpc.ball` goes back to `none`.

**Next window should show** (25N and 25H; `--window <report>`, 25H numbers), with
the back-out over 30 pulls:

| Row | was | aim | back out |
|---|---|---|---|
| `nucleus floor` | 6 pulls, 3 holders dead | none | any fall |
| `bloodlust` | 2 pulls | every pull, 5-10 s in | a dealer killed by Valanar's melee in the first phase |
| `keleseth threat`, on a member not holding him | 19 of 28 kills | 9 | over 19 |
| `own places`, yards a pull | 4,322 | 1,560 | over 2,500 |
| ranged out of reach V/K/T | 8/27/18% | 9/7/10% | over 12% in one |
| owner short of two healers V/K/T | 6/17/5% | 7/6/7% | over 10% in one |
| shared hits a cast, healers and ranged | 4.1 | 1.0 | over 2.5 |
| Inferno balls with stacks | 5 of 108 | - | over 1 in 10 |
| bombs landing a pull | 2.9 | - | over 3.5 |
| `holder buffs`, Beacon and Sacred Shield | neither | 90%, 60% | holder dead in his phase in over 5 pulls, or over 5 other tanks |

The last row's back-out and "over 3.5" are not in the study's Results: mine, and
`facts/walks.md`'s. "Was" is the reader's own method, a few off the replay's.

Retunes: none. New numbers (lane may tune): 8 s to cast and 15 s to drop the
Misdirection, 5 s left to refresh a buff, 2 s inside a vortex before a walk turns
urgent, 8 yd round a lattice node.

**To navprobe:** no fixed coordinate is new. Own places are points of the live
floor within 8 yd of a lattice node or Keleseth's spot, height and sight checked
in the game, the path not. Nodes 43 (4690.07, 2742.25), 44 (4690.07, 2755.75), 45
(4690.07, 2769.25), 46 (4690.07, 2782.75) and 47 (4701.76, 2762.50), z 364.09,
were never probed: probe them with an 8 yd ring each.

Shared code: none. Verdict: changed.
