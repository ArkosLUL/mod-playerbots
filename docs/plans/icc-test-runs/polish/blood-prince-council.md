# Polish log: Blood Prince Council (25N, 25H)

Trace slug `blood-prince-council`, raids `iccn` (25n) and `icch` (25h), DC
scenario `icc-blood-prince-council`: no boss set done (the council checks none),
dropped at (4590, 2769, 361.16); the intro starts at 100 yd and the princes
stand up about 15 s later, then DC engages an attackable prince on the main
tank, which pulls all three (confirmed on the first pulls); the room's
Darkfallen despawned, the gallery's (z 384.7) not; the ICC zone buff is off.
Comps (decision 61): 25 2 tanks, 5 healers; 10 2 tanks, 2 healers. Reader
`tools/botobs/bosses/blood_prince_council.py` (`--summary` is `--swings`,
`--lances`, `--climb` and `--landings`; `--guide` checks the video guide's
and the sheet's tactics), tests in
`tools/botobs/tests/test_blood_prince_council.py`. Mechanics and decisions:
`docs/raids/icecrown-citadel/blood-prince-council.md`. Older rounds:
`polish/history/blood-prince-council.md`.

## State

**Fight model.** The Invocation sits on Valanar 0:00-0:45, then moves every
46 s to Keleseth or Taldaram at random, the other, Valanar again. Only the
empowered prince takes damage; damage on the others becomes threat, so a DoT
or cleave on one turns him on its caster, and an owner that never hits an
idle prince holds him on taunts alone against healing threat split over all
three. A taunt lends a prince for 3 s; then threat decides (110% of the
victim's to take him in melee range, 130% at range). Roster at normal
(decisions 79, 80): the second tank (A: blood DK, B and C: bear druid) on
Keleseth at the stair foot, the main tank on Valanar and Taldaram on top of
the stairs. At 25H (decision 161, r15) the main tank on Valanar, the second
on Taldaram at node 5, a stand-in on Keleseth. The stand-in (also with one
living tank): DK DPS, paladin DPS, warlock, other ranged. Taldaram's swings
reach 45-49k, a non-tank's whole health. Keleseth casts from 10 yd, so he
stops about 13 yd off his victim. His Empowered Shadow Lance (95-100k raw,
65% kept per Shadow Resonance stack, every 2.4 s) one-shots any non-owner it
turns on, and the owner at 2 stacks or under 75% health at 3. A nucleus
spawns every 10-15 s, 35-60 yd from him, lives 75 s and takes whoever last
hit it directly, a cleave or Swipe off Keleseth included. An immunity to
melee drops Keleseth and the nuclei off their victim. Heroic Shadow Prison
ticks only on a moving player and grows each moving second, gone after 10 s
still. A Shock Vortex lands on a random player, so often on the stack or a
tank spot, and knocks back within 12 yd for 30 s. A Kinetic Bomb landing
throws the tanks within 50 yd 34-36 yd, out of healer reach, and knocks the
stack; every damaging hit lifts a bomb, and a pet or bot following one up
reaches the Blood-Queen (z 402), whose engage teleports the raid out. A Ball
of Flame spawns over Taldaram as the cast starts, marks a player outside
10 yd of him and chases 3 s later by 1000 threat on the mark, which a live
Misdirection or Tricks of the Trade passes on; after that it follows threat,
so healing threat switches it, and it can pass to a totem or pet. Flames
hits 15 yd round the victim, so a stacked victim must walk, and a mark that
walks toward the ball before the chase brings it into the raid.

**Compositions on `eb505e4c1`** (10 pulls per design; 25H split, decision
161): 25N kills A 9, B 10, C 9, clean A 9, B 10, C 8, under the done rule
(also met on `ab30657c7`, `347e9b710`, `852104884`, `5d8570dba`,
`f12edcb70`, `4f95646ef`, `ba0a7ffd7`, `f1cd37a61`). 25H kills A 3, B 4,
C 0, clean B 3 (2, 0, 1, clean A 2 on `ab30657c7`; 4, 4, 5 on `f1cd37a61`
under decision 18's split); closest C 4%. 25N clean over the builds, oldest
first: A 7, 8, 9, 7, 10, 7, 7, 8, 10, 10, 9, 10, 9; B 6, 9, 7, 9, 10, 6,
9, 10, 9, 10, 9, 10, 10; C 6, 10, 8, 10, 8, 9, 7, 10, 10, 10, 10, 9, 8.

**Open failures, ranked by pulls missed** (decision 131; `--guide` FAIL of
30, 25N/25H, on `eb505e4c1`; deaths a pull 25N/25H):

1. `vortex spread` 30/30: capacity; decisions 162 and 185 built, one node
   short even so.
2. `kinetic bombs` 24/30; Kinetic Bomb 0.07/1.5. 61 of 151 25H landings
   had the duty bot out of reach as the window opened, 41 of those dealt
   the bomb at its spawn 2-4 s before the window.
3. `vortex dodge` 26/25: stand walks through live vortices (picked r18).
   Shock Vortex -/0.2, Empowered Shock Vortex -/0.57.
4. `lance externals` 12/23, `keleseth heals` 2/21, `nucleus thefts` 6/22,
   `nucleus stacks` 4/18; Empowered Shadow Lance 0.4/7.4 (25H 222),
   Shadow Lance 0.03/0.87. The first 25H stand-in died to it in 21 of 30,
   a landing throwing it off its nuclei first in 9; replacements start at
   0 stacks.
5. `inferno away` 14/17, `aura mastery` 2/9 of 5/14 pulls with a stacked
   explosion (reader fixed r18); Flames 0.93/1.9.
6. `shadow prison` -/27; deaths -/3.9.
7. `hymn on landing` 12/7, `stair-top tanks` 2/16.
8. Prince holds at 25H: `prince holds` 1/11, `tank jobs` 0/9, each on
   Keleseth. Taldaram melee 0.7/4.9, Valanar melee 0.6/3.7.
9. `stacks` 0/2, `opening` 1/1. `divine guardian`, `inferno soak`,
   `sparks dispels`, `nitro boosts` pass every pull.

**Fixes in place** (each held unless said):

- r1-r2: nuclei grabbed by a damaging spell; hands off (nucleus the
  owner's, bomb its shooter's and duty pet's in the window), room box pick,
  Starfall and non-tank Death and Decay blocked. Thefts not down then.
- r3: bomb height over its own target, in-reach shooter first, walk into
  reach before the window, DoTs on attackers and Blade Flurry held.
- r4: heroic split (decision 18). Replaced in r10 by decisions 79-80; back
  at 25H in r15 (161).
- r5: a stand-in with a nucleus in reach holds still for its hit.
- r6: Keleseth's melee owner let go at 15 yd; a ball on a bot's totem or
  minion chases that bot.
- r7: stand-in order DK, paladin, warlock (decision 32).
- r8: grab casts face the nucleus; no Hand of Protection on an owner; pet
  splash autocasts held within 12 yd of a nucleus.
- r9: Keleseth's owner walks for nuclei in his phase too.
- guide: lance externals, Aura Mastery at Inferno balls, Divine Sacrifice
  at Empowered Shock Vortex, other tanks' area hits held near nuclei, the
  Inferno victim's straight step away, a heroic button on lethal Shadow
  Prison moves. `divine guardian` held (60 of 60 on `852104884` and
  `347e9b710`); the rest still fail in a third to most pulls (list above).
- r10: stacks, stair-top tanks, opening spots, Keleseth heal focus, Divine
  Hymn after landings, Nitro Boosts.
- r11: Taldaram on Valanar's tank at normal: held (`tank jobs` 30/30 25N).
  Stair-top tank at a vortex's edge and reader rules: held. Hymn stops a
  moving priest: partial.
- r12: Misdirection and Tricks of the Trade blocked: held. Inferno
  keep-out and wait: held (25N Flames deaths 108 to 14). A ball victim
  moves only for its ball: `inferno away` unchanged. `lead`: partial.
- r13: heroic Shadow Prison rest for non-owners: held (25H Prison deaths
  272 to 96; 138 on `347e9b710`). Melee dodge into melee range, `rejoin`:
  partial. Idle princes taunted first: not enough.
- r14: taunts by the spell's reach and waiting, Righteous Defense: partial.
  Heroic stand-in stays (decision 154): held for Prison, but it lands no
  threat on Keleseth (Q17).
- r15: 161 (25H split): held for its cause (`tank jobs` 25H fails 25 to 14,
  Valanar and Taldaram melee deaths 548 to 246), Empowered Shadow Lance
  deaths 98 to 270. 162 (stage nodes 48-49): taken, sharing barely down.
  163 (owners rest): owner Prison deaths 30 to 26. Reader `tank jobs`
  counts Keleseth's stand-in.
- r16: owners build threat before their first spot walk (`bpc.lead`):
  held (`opening` 0/30 both, 25H Taldaram off a tank 1.2 s at most).
  Decision 185 (ranged 20-28 yd off Valanar in his phase): built as meant,
  sharing partial (25N up, 25H down).
- r17: decision 195, the 25H melee stand-in's walk into Keleseth's melee
  reach once per hold in his phase (`bpc.walkin`): held for its cause
  (within 5 yd of him 6% to 23% of his phase, flicks 153 to 137, `tank
  jobs` 17 to 9, `prince holds` 19 to 11); his lance deaths unchanged (217
  to 222): the stand-in still dies of low stacks.
- r18: stand walks go round a live Shock Vortex, hopping where no one
  point clears both legs (review) (`bpc.detour`). Reader:
  `aura mastery` judges stacked balls only, `inferno away` stops at the
  ball's switch. Pending.

**Tried and rejected:**

- Taunting nuclei (pre-r1): a taunt lends one for 3 s, then it drifts to a
  healer.
- Holding Keleseth's tank's area damage (r2 review): a held nucleus loses
  about 2.5% health a second whoever holds it against 1% untouched, and no
  Swipe landed on one on `6fb528b18`, so it only cost the tank threat.
- A warlock as the first 25H stand-in (r5-r7): 26-31k health, it died
  holding Keleseth on all 30 pulls on `4f95646ef` and `ba0a7ffd7`; decision
  32 put the DK first.
- A DPS warrior on Taldaram (r10, decision 79): one swing of his out-hits
  its health; it died in all 60 pulls on `f094c7a60`. Backed out at normal
  (80, r11) and heroic (137, r12).
- One tank on Valanar and Taldaram at 25H (137, r12-r14): paired swings
  killed it in 14 of 30 pulls on `f12edcb70` and on `852104884`.
- `opening` (r12 `lead`, r13 order, r14 reach and Righteous Defense):
  stuck on its old causes, Valanar's tank dead under both princes at
  0:03-0:04 and a taunt-cooldown gap; split away at 25H by 161.

**User answers in force:** the ICC decisions in `icc-test-runs.PLAN.md`: zone
buff off; 7, two tanks for every boss but Deathwhisper (no lane proposes a
third); 61, five healers at 25, two tanks and two healers at 10; 23, on
normal, while the tank holding Valanar and Taldaram is over 20 yd off his
spot, the healers at his spot walk to within 36 yd of him; 30, a change runs
at every difficulty unless its mechanic is heroic-only or normal loses by
it; 32, the stand-in order; 51, the stuck rule waived for 25H Keleseth's
Empowered Shadow Lance while each round's fix holds for its own cause; 77,
healers and ranged stack in Keleseth's and Taldaram's phases; 78, Valanar
and Taldaram tanked on top of the stairs; 79, a tank on Keleseth (the blood
DK where a design has one), the other on Valanar; 80, Taldaram on Valanar's
tank at normal; 111, opening spots before the pull; 112, healers focus
Keleseth's tank early; 113, a priest's Divine Hymn after a bomb landing;
114, Nitro Boosts only where the run decides a death; 131, every mechanic in
every pull: polished only when the done rule holds and every `--guide` check
passes in every pull it applies to (a wrong check is fixed in the reader);
153, the Inferno keep-out stays; 154, the heroic stand-in stays where its
last grab left it, walking only for nuclei and back into healer reach; 161,
25H split (a tank each on Valanar and Taldaram, a DK DPS stand-in on
Keleseth); 162, more stage nodes within reach, navprobed before the merge;
163, an owner rests at 6 Prison stacks outside Keleseth's phase, nucleus
walks included (all three built r15); 185, while Valanar is empowered,
ranged leave nodes 5, 8, 14 and 15 to melee runners and take nodes 20-28 yd
off him (built r16); 186, 10H keeps one tank on Valanar and Taldaram; 195,
in his phase Keleseth's heroic stand-in walks into his melee reach once per
hold and fights him there, 154 still holding outside his phase (built r17
for melee stand-ins).
Done call: 8 of 10 clean per roster design at 25N and 25H, then the 10N and
10H checks.

**Open questions:** none.

## Round 18 (build `eb505e4c1`)

Read: window reports `w153-blood-prince-council-25n-job3.md` and
`-25h-job4.md` (60 pulls); every trace through `--guide`, `--standins`,
`--flicks`, `--beams`, `--landings`; scratch scans of Shock Vortex hits
against each member's last walk, of Inferno Flames sizes, of the Inferno
victim's step up to the ball's switch, of bomb duty bots' reach at their
window, and of the beams the first stand-in lost before its death.

**Deaths a pull** (25N/25H): Empowered Shadow Lance 0.4/7.4, Taldaram
melee 0.7/4.9, Shadow Prison -/3.9, Valanar melee 0.6/3.7, Flames
0.93/1.9, Kinetic Bomb 0.07/1.5, Shadow Lance 0.03/0.87, Empowered Shock
Vortex -/0.57, Shock Vortex -/0.2. 25N: wipes iccn1 (A, Flames at 4:14,
then the raid) and iccn18 (C, Taldaram's tank dead at 1:57); iccn21 (C) a
kill with 12. 25H: 23 wipes at 30-34 deaths; kills icch13, 19, 25 (A),
icch29 and three clean (B); closest icch6 (C) 4%.

**Verdict on r17 (decision 195):** held for its cause. `--standins` walked
in for nearly every walk started (a replacement stand-in now and then 0 of
1). Stand-in within 5 yd of Keleseth in his phase, per-pull median 23% (6%):
A 36.5%, B 14%, C 30.5%. Flicks 137 (153), 102 onto braked bots, 91
killed; `prince holds` fails 19 to 11, `tank jobs` 17 to 9. Lance deaths
222 (217), Prison 117 (109): the stand-in dies of its stacks, not its hold.
The first DK stand-in died to the lance in 21 of 30 (Prison 6, alive 3);
245 of 893 lances on stand-ins came under 3 stacks; beams lost in his
phases: aged out 134, holder died 123, out of 15 yd 49, taken 41. A landing
threw the first stand-in out of its nuclei's 15 yd before 9 of its 21
deaths (icch23: 49 yd at 1:59.5, 5 beams lost, dead at 0 stacks at 2:02).
Replacements start at 0 stacks and die to one lance. 25N held the done rule.

**Stuck check:** `vortex spread` was picked in r15 and r16 (plan
decisions), not this round; Empowered Shadow Lance waived (51); nothing else
picked three rounds running.

**Picked: `vortex dodge`** (51 of 60 failed). Shock Vortex hits on members:
637 at 25N (ranged 297, healers 163, melee 127, owners 50), 508 at 25H. On
slotted ranged and healers that were no ball victim, 315 and 177: 314 and
173 while moving, the last walk `icc bpc stand` in 305 and 172; 253 and 130
of those started outside the vortex and walked in (226 and 129 after it was
up), 62 and 47 started inside; spread over the phases. No node was within
14.25 yd of a vortex: the pick is right, the walk to it takes the straight
line through a live vortex (a phase change to the shared stack node, a node
re-dealt off a new vortex).

Change (`Jobs/BloodPrincesVortex.cpp` `FindBpcVortexDetour`,
`Classes/BloodPrincesActions.cpp` `IccBpcStandAction`): a stand walk whose
straight line cuts deeper into a vortex's 14.25 yd than either end walks via
the cheapest of 16 points 15.75 yd (then 19.25) off the nearest such vortex,
both legs clear of every vortex by the same rule, on floor within 2.5 yd of
the ends' heights and in sight of both; re-picked each tick, so it rounds
the vortex point by point and goes straight once clear; with no point it
walks straight (`bpc.detour` `around`, `blocked`, `none`). A walk starting
inside leaves outward first, since no leg may go deeper than where it
starts. Every mode: Shock Vortex is in all four. Reader: `--spread` counts
detours per bot; tests.

Review fix: no one point rounds a vortex from its edge to its far side, so
that walk went `blocked` and straight in. A 2D replay of 168 stand-walk
hits on 12 traces (5 25H, 7 25N): one point left 45 of the 156 starting
outside walking in. Now, with no such point, the walk hops to the ring
point whose clear first leg opens the line to the stand most, at least
0.5 yd over the straight line, its second leg clear of every other vortex
(`hop`): 23 walked in, each with a second vortex up, every walk arrived (a
hop past other vortices too looped in 15).

**Reader rules fixed:**

- `aura mastery` judged every Inferno explosion, but the bots cast it only
  for a stacked ball, and a soaked one hits for the plain base (largest raw
  hit 8.3-10.0k at 25N against a 10k base, 8.1-12.4k at 25H against 12k;
  stacked ones 15.5k up). Now only explosions over the base plus half a
  stack: fails 15 to 2 (25 n/a) and 25 to 9 (16 n/a).
- `inferno away` read the first victim's step to the ball's last sample,
  after the ball had switched and the victim walked back. Now up to the
  first sample on another victim: fails 17 to 14 and 22 to 17. The rest
  (tanks already clear, melee victims, steps at right angles) not
  root-caused.

Not root-caused: `kinetic bombs` (the last window to the explosion a median
3.3-4.3 s, under the 5 s meant, partly the explosion's reach above the bomb
target; another free ranged bot looked in reach in about 30 of 55 far cases,
but only in 2D), `lance externals`, `keleseth heals`, nucleus thefts and
stacks, `hymn on landing`, `stair-top tanks`, `shadow prison`.

**Next window should show:** `--spread` `detours around` and `hop` on
ranged and healers, few `blocked`; Shock Vortex hits on slotted ranged and healers well
under 315 (25N) and 177 (25H), `vortex dodge` passing well over 4 and 5 of
30; no more Empowered Shock Vortex sharing or late runners (`--scatter`);
`aura mastery` and `inferno away` near 2/9 and 14/17 fails on the new
reader. 25N at the done rule.

Shared code: none.
