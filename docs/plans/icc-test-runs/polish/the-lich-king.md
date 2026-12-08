# Polish log: The Lich King (25N, 25H)

Trace slug `the-lich-king`, raids `iccn` (25n) and `icch` (25h), DC scenario
`icc-lich-king`: every earlier boss set done, dropped at the core's Frozen
Throne landing point (529.3, -2124.49, 840.86), a gameobject floor navprobe
can't see; DC picks Tirion's gossip, his intro (about 60 s) replays every pull
and ends with the Lich King attacking; Tirion respawns 20 s after a wipe; the
ICC zone buff is off. Comps: 25 2 tanks, 4 healers; 10 2 tanks, 2 healers.
Reader `tools/botobs/bosses/the_lich_king.py` (sections in its docstring;
`--summary` prints `--shamblings`, `--shockwave`, `--spirits`, `--shriek`
and `--infest`), tests in `tools/botobs/tests/test_the_lich_king.py`.
Mechanics and decisions: `docs/raids/icecrown-citadel/the-lich-king.md`.
Older rounds: `history/the-lich-king.md`.

## State

**Done rule:** 8 of 10 clean kills (at most 5 deaths) per roster design at 25n
and at 25h on one build, then the 10n and 10h checks. No done call yet.

**Fight model** (builds `71cd04ca2` to `42a171ef9`):

- Phase one: the holder at L1 (180°, 12), him at (179°, 19.5). Ghouls spawn
  beside him (155-205°, 20-24 yd) at 10 s then every 30 s; Shamblings spawn in
  front of him among the raid (2-18 yd from C) at about 0:16, then every
  60.4-61.1 s. Each is in zone combat from its spawn, passive 5 s, then
  attacks its top threat, else a random non-tank (core
  `boss_the_lich_king.cpp` `StartMovementEvent`). A ghoul wave emerges about
  5 s before each Shambling.
- Health: him 79.3M (25n) and 134.1M (25h), a Shambling 5.2M and 7.8M. With
  every DPS on him the raid takes him to 76-79% by 1:20 at 25n and 86-93% at
  25h. Since r4 the DPS start on a Shambling once it stands at its tank: at
  25n 99 of 104 die, 8-55 s after the DPS start (median 29 s); at 25h 16 of
  59, in 38-68 s.
- A Shambling's swing on a non-tank is 30-78k and kills in under half a
  second. Its Shockwave (every 20-25 s, 1.25 s cast) goes at its victim from
  wherever it stands and hits the cone plus anyone within 2 yd of its centre
  at any bearing; a victim change mid-cast turns the cone. Class stuns still
  pin one away from its tank now and then.
- Misdirection and Tricks of the Trade move all their caster's threat, on any
  unit, to the recipient for 4 s and 6 s, past every brake; rogues pick the
  main tank within 20 yd in the first 10 s or while their threat on their
  target tops half the tank's, else their top-AP melee
  (`src/Ai/Class/Rogue/RogueValues.cpp:15-73`). Unheld until r8: at 25n on
  `42a171ef9` a Shambling turned onto a recipient 15 times, a spirit 39, him
  onto a melee 15; at 25h him onto a melee 23 times, in 18 of 30 pulls before
  0:20.
- Infest lands at about 0:07, 0:30, 0:52 and 1:15, at 25h on 24-25 members
  for 13.3k (median), half a non-tank's 26-34k; its ticks (2k, +15% a tick)
  then kill a cloth member in about 5 s. The first two clear. The third hits
  24.1 a pull and kills 8.3 with it on, the fourth 15.3 and 8.0
  (`42a171ef9`); then the tanks fall and his melee and the adds finish the
  raid: wipes 1:20-2:21, never out of phase one. Healers cast all the time
  and move 6% of it; Power Word: Shield on members in the 12 s before each
  Infest 1.5, 3.3, 4.1, 4.5 a pull. Throughput, not mana; four healers stay
  (decision 39).
- At 25n each winter a Raging Spirit (2.66M) spawns every 20 s, rooted 3 s,
  then attacks its top threat; a taunt only matches that top threat and
  forces it for 3 s. Since r6 DPS wait until it has stood 3 s at a tank. A
  killed spirit lives a median 36-40 s, so the third and often the second
  outlive the winter of about 70 s.
- Soul Shriek, a 15 yd cone at its victim, turns on the raid wherever a spirit
  tank walks through its spirit: at the Quake hold the spirit tanks walk from
  the rim in to 38 yd beside the raid (first winter: 64 died on
  `42a171ef9`), and on phase two's walk in. Since r7 phase two's leftovers
  sit 16 yd north of the free tank's spot: phase two 75 casts, 53 past the
  victim, 279 hit, 91 died (`26d4d4ec6`: 73, 62, 547, 207).
- Phase two's entry at 25n (`42a171ef9`): tanks die mostly 1-10 s in, before
  the first Soul Reaper (his melee 38, spirit melee 22, Soul Reaper 6, Soul
  Shriek 5); 105 non-tanks then die to his melee after a tank death, 11
  before one.

**Compositions on `42a171ef9`** (10 pulls each, all wipes, 0 of 10 clean):

| | 25n | 25h |
|---|---|---|
| A | 4:31-10:35, phase two 10 (alive 9-25), winter2 2; his melee 82, Infest 61, Soul Shriek 59, Raging Spirit 57 | 1:32-2:21; Infest 148, Shambling 62, ghouls 51, his melee 41 |
| B | 3:55-7:36, phase two 6 (alive 8-24), 4 phase-one wipes; his melee 84, Shockwave 53, Soul Shriek 47, Raging Spirit 39 | 1:20-2:14; Infest 123, his melee 74, Shambling 53, ghouls 46 |
| C | 4:28-11:28, phase two 9 (alive 6-24), winter2 2; Soul Shriek 80, Raging Spirit 61, Shockwave 42, his melee 31 | 1:27-2:09; Infest 112, his melee 62, ghouls 54, Shambling 53 |

**Open failures**, ranked by deaths over the 60 pulls on `42a171ef9`:

1. Infest: 383 at 25h (open question 1), 111 at 25n (phase two 103).
2. His melee: 197 at 25n (phase one 37; phase two 154, after its entry's
   tank deaths), 177 at 25h.
3. Shamblings: melee 168 and Shockwave 69 at 25h; Shockwave 95 and melee 42
   at 25n, most in B's four phase-one wipes. Redirects: built r8.
4. Soul Shriek at 25n: 186 (phase two 98, first winter 64).
5. Raging Spirit melee at 25n: 157 (phase two 95).
6. Drudge Ghoul melee: 151 at 25h.

**Fixes in place:**

- r1: no non-tank on-attacker DoTs, no healer target pickers, no Army of the
  Dead in phase one and the winters; the free tank taunts Shamblings first,
  holds its taunt off ghouls while one emerges, picks its own Shambling first.
  Verdict: works in all six comps.
- r2: the free tank taunts and picks a Shambling in its emerge's last 1.5 s
  (`emerge`), and spares ghouls its taunt 55.5-63 s after the last Shambling
  appeared. Verdict: works at 25n and for 25h's first Shambling.
- r3 (decision 11): DPS kill each held Shambling, lowest first, ranged within
  30 yd; a per-Shambling threat brake (`lk.addbrake`); every non-holder off him
  at 72% while a Shambling lives (`lk.line`). Verdict: works at 25n; at 25h
  kills stay rare.
- r4: a Shambling is killable only once held at its tank, and melee DPS step
  out of its 2 yd boundary (`lk.boundary`). Verdict: works.
- r5: winter healers first in the tank cluster; DPS threat brake on held
  Raging Spirits (`lk.spiritbrake`). Verdict: works in A and C, partial in B.
- r6: DPS take a Raging Spirit only once settled: its victim a tank player in
  its melee reach for 3 s, braked off it till then (`lk.spiritwait`).
  Verdict: works in all three (first-winter spirit melee 111 to 47).
- r7 (decision 33): while a spirit lives in phase two the free tank holds it
  16 yd north of its (20, 4) spot (`lk.stack` `p2 leftover`); melee DPS stand
  3 yd behind their spirit from its victim; ranged pick a spirit within 30 yd
  only. Verdict: works in A and C, partial in B: phase two's Soul Shriek
  deaths 204 to 98 (A 92 to 35, B 48 to 32, C 64 to 31); cost: his melee
  there 129 to 154.
- r8: Misdirection and Tricks of the Trade only on the holder while the
  caster's pick is him (`--redirects`). Verdict: pending.

**Ideas tried and rejected:**

- Taunting 2.5 s before the emerge (reasoned in r2, never pulled): the 3 s
  aura fades first, and a taunt only matches top threat, so healing threat
  retakes it before the free tank hits it.
- A threat brake alone against spirit flips (r5): the taunt matches only the
  threat DPS built before it, and spells in flight, procs and DoTs carry a
  braked DPS past 130% by the aura's end.

**User answers in force:** the ICC decisions in
`docs/plans/icc-test-runs/icc-test-runs.PLAN.md`: zone buff off, loop order,
two tanks only (7), druids Innervate healers (8), DPS kill each Shambling once
the add tank holds it, him above 70% while one lives (11, in since r3;
"holds" read as "stands at its tank" since r4), phase two's leftover spirits
held 12+ yd north of the spare tank's spot (33, built r7 at 16 yd), four
healers at 25 and every tactic checked against the cached guides each round
(39).

**Open questions** (r8's guide check; Round 8 has the table):

1. Power Word: Shield over the raid before each Infest (WH)? The strategy
   leaves shields to the priests' generic nodes: 1.5-4.5 members shielded in
   the 12 s before an Infest at 25h, where Infest kills 383. Recommendation:
   yes: in phase one each priest bot shields members without Weakened Soul,
   lowest health first, from 8 s before each Infest, ahead of its other
   heals.
2. Planned externals on each Soul Reaper (WH: Hand of Sacrifice, Divine
   Guardian, Aura Mastery, Pain Suppression, Guardian Spirit)? The strategy
   has the tank's own buttons and the swap. Recommendation: yes, but after
   phase two's entry: Soul Reaper killed 12 at 25n, the tanks there die
   before the first one.
3. Spread for each Defile (WT; WH: spread and regroup)? The strategy stacks
   and only the target runs. Recommendation: keep the stack: Defile killed 2
   at 25n, and the stack keeps the Val'kyrs together (WH).
4. Drag him to the Val'kyrs to cleave them (WH)? The holder stays at
   (0, 3). Recommendation: no: his frontal and the spirits' cones would move
   with him through the stack.
5. Warlocks and hunters near the edge, so a Val'kyr drops them sooner and
   they port or Disengage back (WH)? Recommendation: no: no bot code takes
   them back up.
6. Anesthetic Poison on an Enrage (WH)? Hunters only. Recommendation: no:
   bots don't manage weapon poisons.

**Watch next:**

- r8 (`--redirects`): windows on the holder only; the only turns him back
  onto the holder; at 25h no flip of him onto a melee before 0:20 (18 pulls
  on `42a171ef9`); `--shockwave` no cast on the holder from the pile (8
  killed 47 at 25n on `42a171ef9`); fewer than B's four phase-one wipes.
  Cost: `lk.brake` time not up, Shamblings killed at 25n not down.
- Phase two's entry: tank deaths in its first 10 s; next failure candidate.
- The Quake hold's Soul Shriek (64 in the first winter).
- 25h Infest per question 1.

## Round 8

**Read:** `w139-the-lich-king-25n-job5.md` and
`w139-the-lich-king-25h-job6.md` (head `42a171ef9`, 30 pulls each, one per
pool); all 60 traces through the reader (`--shriek`, `--shockwave`,
`--infest`, `--spirits`) and scratch scripts (deaths per phase and
composition; phase-two tank deaths against the first Soul Reaper; healer
casts, moves and shields around each Infest; Shambling and his victim changes
against Misdirection and Tricks windows), then the new `--redirects`; the
three cached guides against the code (decision 39). Rows cited from 25n
`631_302_…_1796718417` (iccn20, B) and 25h `631_307_…_1796718457` (icch18,
C).

**Deaths by mechanic:** 25n his melee 197, Soul Shriek 186, Raging Spirit
melee 157, Infest 111, Shockwave 95, Shambling melee 42, Ice Burst 33,
Remorseless Winter 27; by phase one 158 (Shockwave 69, his melee 37, Shambling
29, ghouls 19; 133 of them B's), first winter 167, two 483 (his melee 154,
Infest 103, Soul Shriek 98, spirit melee 95), second winter 71, three 38.
Reached: first winter 26, phase two 25, second winter 4, three 4. 25h all in
phase one: Infest 383, his melee 177, Shambling melee 168, ghouls 151,
Shockwave 69.

**Verdict on r7** (phase two, `26d4d4ec6` to `42a171ef9`): works in A and C,
partial in B. Soul Shriek deaths in phase two 204 to 98 (A 92 to 35, B 48 to
32, C 64 to 31; pulls reaching phase two A 10, B 7 to 6, C 9); `--shriek`
phase two 75 casts, 53 past the victim, 279 hit, 91 dead within 1 s (73, 62,
547, 207); the median victim spot (4, 20) in most pulls, the free tank on its
leftover spot. Spirit melee in phase two 131 to 95 (A 35 to 32, B 42 to 29,
C 54 to 34). Cost: his melee in phase two 129 to 154 (A 35 to 79, B 34 to 50,
C 60 to 25), with more alive into it. The first winter's Soul Shriek 61 to
64: the Quake hold is untouched.

**Guides against the code** (WT = Warcraft Tavern 10/25, WH = Wowhead; paths
under `src/Ai/Raid/ICC/LichKing/`; core = `boss_the_lich_king.cpp`, which
wins: Infest every 22-23 s, not 20):

| Tactic | Guide | Strategy (file:line) | Verdict |
|---|---|---|---|
| Holder | him near the centre, faced off the raid (WT, WH) | L1 (180°, 12), raid round C (`Jobs/LichKingStands.cpp:34-41`, `:105-109`) | matches |
| Adds | off-tank picks up ghouls and Shamblings, faced off the raid (WT, WH) | free tank's taunts and emerge (`Jobs/LichKingTanks.cpp:240-270`) at AT (90, 22) (`Jobs/LichKingCommon.h:116`, `Jobs/LichKingStands.cpp:111-116`); Misdirection and Tricks turned Shamblings onto the holder | bug, fixed this round |
| Ghouls | ignored, plague fodder (WT, WH) | area damage held near them (`Classes/LichKingMultipliers.cpp:79-103`) | matches |
| Shamblings | tanked, not killed (WT, WH) | DPS kill held ones (`Jobs/LichKingTargets.cpp:271-289`, `Jobs/LichKingTanks.cpp:285-288`) | differs, user decision 11 |
| Enrage | Tranquilizing Shot or Anesthetic Poison (WH) | hunters only (`Jobs/LichKingControl.cpp:151`) | differs, question 6 |
| Frenzy | stun the Shambling (WH) | heroic stun chain (`Jobs/LichKingControl.cpp:184`), melee kill it (`Jobs/LichKingTargets.cpp:262-269`) | matches |
| Necrotic Plague | dispel onto an add, or isolated (WT, WH) | carrier walks to the pile or isolates (`Jobs/LichKingPlague.cpp:29`, `:90`), one curer (`Jobs/LichKingDispels.cpp:119`, `:138`) | matches |
| Plague Siphon | the holder kept topped as his swing ramps (WT, WH) | healers' engine; the holder's buttons from 15 stacks (`Jobs/LichKingTanks.cpp:40`, `:453-454`) | matches |
| Infest | heal everyone past 90% (WT, WH) | healers' engine | matches |
| Infest | Power Word: Shield over the raid first (WH) | none: priests' generic nodes | differs, question 1 |
| Shadow Trap | step away (WT, WH) | dodge and reach (`Jobs/LichKingTraps.cpp:108`, `:161`) | matches |
| Remorseless Winter | to the ice past 45 yd; kill the adds, then cure the plague isolated (WT, WH) | winter radii 51/57 (`Jobs/LichKingStands.cpp:43-48`); leftover adds (`Jobs/LichKingTargets.cpp:160-181`); isolate (`Jobs/LichKingPlague.cpp:90`) | matches |
| Pain and Suffering | spread off its cone (WT) | two clusters (`Jobs/LichKingStands.cpp:203-288`) | matches |
| Raging Spirits | tanked at once, faced out, burned (WT, WH) | one per spirit tank (`Jobs/LichKingSpirits.cpp:82-131`), taunts (`Jobs/LichKingTanks.cpp:215-226`), DPS after the settle (`:357-361`) | matches |
| Soul Shriek | dispel the silence (WH) | `Jobs/LichKingDispels.cpp:182` | matches |
| Ice Spheres | ranged, hunters first (WH) | sphere guards (`Jobs/LichKingStands.cpp:242-250`), nearest to its victim (`Jobs/LichKingTargets.cpp:129-142`) | matches |
| Quake | back in before the edge falls (WT, WH) | `Jobs/LichKingWalks.cpp:45`, `:216` | matches |
| Phase two stack | him at the centre, raid stacked at his back (WT, WH) | holder (0, 3), stack (180, 5) (`Jobs/LichKingStack.cpp:32-34`, `:91`) | matches |
| Leftover spirits | off-tank holds them on top of him, cleaved (WT) | 16 yd north of the free tank's spot (`Jobs/LichKingStack.cpp:39`, `:55`) | differs, user decision 33 |
| Defile | target runs out; spread for each cast (WT), regroup (WH) | target runs, Nitro past 15 yd (`Jobs/LichKingDefile.cpp:39`, `:235`; `Classes/LichKingActions.cpp:29-50`); the stack stays | differs, question 3 |
| Soul Reaper | tank swap, planned externals (WH) | swap and the tank's buttons (`Jobs/LichKingTanks.cpp:204-206`, `:443-475`) | differs, question 2 |
| Val'kyrs | stuns, slows, focus; heroic: off at 50% (WT, WH) | buckets, stuns, slows (`Jobs/LichKingValkyrs.cpp:87`, `:165`); siphon taunts (`:318`) | matches |
| Val'kyrs | him dragged to them for cleave (WH) | holder stays (`Jobs/LichKingStack.cpp:32`) | differs, question 4 |
| Val'kyrs | warlocks and hunters by the edge (WH) | they stack (`Jobs/LichKingStack.cpp:170`) | differs, question 5 |
| Vile Spirits | raid to the far side, a soaker pops them (WT, WH) | side flip, soaker, Frost Trap (`Jobs/LichKingVile.cpp:89`, `:110`, `:185`) | matches |
| Harvest Soul | kill the warden, kick Soul Rip, heal Terenas (WH) | `Jobs/LichKingFrostmourne.cpp:163` | matches |
| Heroic Frostmourne | one group, Wicked Spirits killed, bombs dodged (WH) | leader dodge (`Jobs/LichKingFrostmourne.cpp:97`), Wicked Spirits (`Jobs/LichKingTargets.cpp:459-486`) | matches |
| Return | spread off the Defile on landing (WH) | Defile run (`Jobs/LichKingDefile.cpp:235`) | matches |
| Composition | 2 tanks, healers per raid size (WT, WH) | 2 tanks, 4 healers at 25 (decision 39) | matches |

**Picked:** threat redirects. Infest, the top killer, shows no bug: healers
cast all the time, and the missing shield blanket is question 1. The
redirects are a bug behind the Shamblings (237 at 25h, 137 at 25n) and B's
phase-one wipes.

**Root cause:** Misdirection (`misdirection on main tank`) and both Tricks of
the Trade actions (`tricks of the trade on main tank`; `tricks of the trade`
on the rogue's target value, its top-AP melee after 10 s) ran unheld; the
recipient takes its caster's threat on any unit, and the brakes
(`Classes/LichKingMultipliers.cpp:39-65`) hold the caster, not the recipient.
`--redirects` on `42a171ef9`, windows: 25n Misdirection holder 501, other
tank 91, Tricks holder 212, melee 322, other tank 30; 25h Misdirection
holder 152, other tank 13, Tricks holder 45, melee 78, other tank 4. Turns
onto a recipient: 25n a Shambling 15 (holder 7, free tank 5, melee 3), a
spirit 39 (holder 28), him onto a melee 15; 25h him onto a melee 23, a
Shambling 14 (holder 8). A Shambling at AT turned onto the holder at L1 fires
Shockwave across the raid: 8 such casts killed 47 at 25n. iccn20: 1:39.758
Shambling 688's Shockwave on the holder Icnuaa 21.1 yd off, 11 in the cone,
11 died, the turn inside Icnuar's Tricks; the same in iccn26 at 0:40 (13
died), iccn17 1:40 (10), iccn21 1:41 (7), and iccn9 1:41 onto a melee with
Tricks (8). icch18: him onto Ichsam (melee) at 0:09.429 inside Ichsag's
Tricks and 0:11.686 inside Ichsat's; Ichsam dead at 0:13.56 to a 44.7k swing.

**Fix:**

- `Classes/LichKingMultipliers.{h,cpp}` `IccLichKingRedirectMultiplier`,
  live (`LichKingDefinition.cpp`): zeroes `CastMisdirectionOnMainTankAction`,
  `CastTricksOfTheTradeOnMainTankAction` and `CastTricksOfTheTradeAction`
  unless the recipient is the holder and the caster's resolver pick is him.
  The pull's redirect onto the holder stays.
- Reader `--redirects` (not in `--summary`): windows by recipient, `holder`
  off `lk.tank`; each turn of him, a Shambling or a Raging Spirit onto a
  window's recipient. Tests.
- Boss doc: Rules, Decisions, Test runs, What a trace answers.

Not fixed: Infest at 25h (question 1); phase two's entry, its tank deaths in
the first 10 s not yet traced to a cause; the Quake hold.

Shared code: none.

**Next window should show:** see Watch next r8.
