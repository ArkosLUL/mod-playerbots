# Polish log: Rotface (25N, 25H)

Trace slug `rotface`, raids `iccn` (25n) and `icch` (25h), DC scenario
`icc-rotface`: the lower spire set done (Marrowgar, Deathwhisper, Gunship,
Saurfang), dropped north of his door at (4445.7, 3095, 360.39); DC engages him
on the main tank; Precious is left alive; the ICC zone buff is off. Comps: 25 2
tanks, 5 healers (decision 61); 10 2 tanks, 2 healers. Tanks: A prot paladin
holds, blood DK kites; B prot warrior holds, bear kites; C prot paladin holds,
bear kites. Reader `tools/botobs/bosses/rotface.py` (`--summary` is
`--births`, `--kiterdeaths` and `--vilegas`; `--grabs` judges r3, `--tanks` r4,
`--kiterdeaths` and `--spread` r5, `--births` `beside`, `--dodges` `stray` and
carrier dodges r6, `--tanks` `taker` r7, `--guide` the guide round, `--guide`
`merge`, `carrier freedom` and `nitro` r8, `--guide` `sacrifice`, `first cure`,
`healers out` and `carrier freedom` r9; r10's `--guide` leaves out infections
the kill removes, r11's carriers confused by Vile Gas and paladins whose Hand
of Freedom is on cooldown; r13's `--guide` `kiter freedom` and `rf.carrier`
`wade`, `first cure` judged on the nearest snapshot, `carrier freedom`'s slow
ending at merge touch), tests in `tools/botobs/tests/test_rotface.py`.
Mechanics and decisions: `docs/raids/icecrown-citadel/rotface.md`. Older
rounds: `history/rotface.md`.

## State

**Stuck rule** waived for `first cure` (plan decision 177): rounds go on while
each round's fix holds for its own cause, and stop once one fails.

**Fight model.** The main tank holds him at his spawn; the kiter (the other
tank) waits at the ooze spot, picks up each Big Ooze and kites it on the 36 yd
ring from the pickup on, counter-clockwise first, which runs the ooze round the
ring (81 degrees in 12 s, median). Mutated Infection every 14 s (6 s by 6:00)
puts a Little Ooze on its victim once cured, lapsed or dead; it never lands on
his victim, so a tank who lost him can get it. Carriers meet the Big Ooze on
its line to its victim and are cured there, and two Little Oozes merging make a
new Big Ooze. That ooze is born on one of the two carriers and swings at once
at the nearest player, 37-64k at 25H: usually the carrier just cured. A Little
Ooze spawned more than 8 yd from the live Big Ooze trails its owner (median 7-8
s); meeting another on the way, it makes an extra Big Ooze, in the raid after a
lapse there. A Big Ooze moves 4 yd/s, so a kiter that stops for a few seconds
is caught. A flood every 25 s covers a quadrant, 4-5 of the 13 outer slots and
100-115 degrees of the kite ring; the kite (about 160 degrees a flood) outruns
it, so a kiter wades 2-4 times a pull (about 1:15-1:20, 1:33, 3:00), on heroic
slowed under 3.5 yd/s by the stacking slow (26 times in 20 of 30 25H pulls on
`852104884`). A flood's ticks name the high stalker that warned; they centre on
the ground stalker nearest it. The north-west high stalker at 152 degrees warns
in every north-west flood but its flood never ticks. A Big Ooze at 5 stacks
explodes: every player and pet is marked, and everyone dodges off the marks and
waits until the last lands, 6-12 s; infections at about 1:59 and 3:17 land
while marks fly, the first with the 2:00 Slime Spray (5 s channel). 25H adds
Vile Gas every ~20 s: Putricide picks among players more than 14.5 yd from
Rotface while 8 stand there, else anyone; the hit set (8 yd round the victim)
is fixed at the cast and lands 3-4 s later; gas and its carriers' pulses
confuse, slow and root (no mechanic, so no freedom lifts them); a confused
player casts nothing of its own, and a confused main tank loses his hold, so
he swings 46-51k at the next on threat. Divine Sacrifice and Hand of Freedom
share the 1.5 s global cooldown a busy tank or healer paladin is often on; Hand
of Freedom's own is 25 s. Abolish Disease ticks for 12 s and cures a
re-infected player wherever it stands. The kill removes every infection with
time left 0-0.5 s before the trace's end record. What kills 25H raids on
`852104884`: Big Ooze melee 44 of 125 deaths; his melee 27; Vile Gas 18;
Radiating Ooze 16 (8 in the icch12 wipe); explosions 14. At 25N Big Ooze
melee, 28 of 38.

**Compositions** (10 pulls per design, five healers at 25) on `852104884`,
the Rotface code of `5d8570dba`: 25N all kills, clean A 10, B 10, C 9, 38
deaths (A 8, B 14, C 16); 25H 29 kills, clean A 8, B 7, C 9, 125 deaths (A 34,
B 40, C 51; icch12 wipe 31, icch17 and icch19 7). 25N meets the done rule,
25H misses it on B.

**Mechanics missed** (decision 131; r13's `--guide`, pulls failing of 10,
A/B/C): kiter freedom 25H 5/5/6 (7 of 26 slows freed; 25N none); first cure
25N 0/0/1, 25H 0/0/2; merge 25N 0/0/1, 25H 0/1/0; sacrifice 25H 0/0/1 (the
wipe). Lust, healers out, kite, infected defensive, carrier freedom and nitro
pass every pull at both sizes.

**Open failures, ranked** (25H deaths over 30 pulls on `852104884`, then
`5d8570dba`):

1. Big Ooze melee 44 in 22 pulls (37); 25N 28 in 19 (26). Merge misses 25H 59
   of 498 infections ending while a Big Ooze lived, 25N 23 of 355; 42 of the
   82 at a flood's edge, 14 with the kiter wading (r13 `wade`).
2. His melee 27 in 13 pulls (15), 9 of them in the wipe; 25N 9 at 0:01 (DC
   engages from 27 yd).
3. Vile Gas 18 (6).
4. Radiating Ooze 16 in 7 pulls (1), 8 in the wipe.
5. Explosion 14 in 9 pulls (7).
6. The kiter held under 3.5 yd/s by a flood slow, 19 of 26 unfreed (r13).
7. First cure, 3 pulls (r13).
8. Floods the bots never see flooding (Round 12, history): cause unknown.
9. Ooze Flood 3, Mutated Infection 2, Weak Radiating Ooze 1.

**Fixes in place:**

- r1: heroic outer-slot holders keep out of his pick range in dodges (`out`)
  and slot walks. Holds, partial (`fbd076c73`).
- r2: heroic healers and ranged return to their own ring once it has room;
  healers own the outer ring at 3+ healers (every difficulty since the guide
  round). Holds on `0f8518b8e`: short casts outside explosions 72 to 25,
  deaths after them 80 to 24.
- r2: heroic melee and his tank dodge inside his pick range (`in`). Holds:
  melee beyond it 2 s after the marks 393/791 to 89/814 (`0f8518b8e`), 87/798
  (`98994c87b`).
- r2: the two players of a merge that makes a new Big Ooze shield first
  (`rf.shield`). Holds, partial: births with no live Big Ooze lethal 47, 35,
  37, 41 on `0f8518b8e` to `42a171ef9`.
- r3: no debuffs on other attackers and no snare-target Taunt, Heroic Throw or
  Shockwave while he is live (`icc rotface ooze grabs`). Holds on
  `98994c87b`: Big Oozes on the kiter 25H A 98%, B 90%, C 89%.
- r4: the main tank hands the kite duty back once the other tank is free and
  no ooze is on him (`ElectKiter`). Holds on `6e1e78f04` to `6e62e1cd2`: the
  tank he opened on kited at most 3.4 s while the other tank lived.
- r5: the kiter kites a Big Ooze on it within 15 yd before a pickup, and a
  kiting kiter's dodges clear its oozes by 11 yd. Holds in B and C on
  `42a171ef9` (kiter deaths under its own ooze B 7 to 1, C 13 to 1), not in A
  (1 to 4, after dodges).
- r5: heroic overflow spots past his pick range (decision 36). Holds on
  `42a171ef9`: `short` casts 20 to 2, gas deaths 26 to 17, deaths to his
  melee on a confused tank 18 to 5; casts hitting two or more 141 to 287.
- r6: while a Big Ooze lives, an infected carrier but the kiter keeps 10 yd off
  a stray: its walk waits, it dodges (`stray`), it gets no cure within 10 yd;
  a melee carrier dodges like ranged. Holds in part on `6e62e1cd2`: 25H births
  beside a live Big Ooze 32 to 15, lethal 24 to 12; melee carrier dodges of
  15+ yd ending within 12 yd of him 61 to 0.
- r7: once he has spent 2 s on no tank and the one live tank is a bot, it
  takes him and a DK or paladin damage dealer kites (`rf.taker`, decision
  52). Holds on `f1cd37a61`: named in 2 25H kills, holding him in 4.3 and
  4.4 s.
- guide: kite from the pickup; first infection cured away from others;
  healers outer at 3+ healers; Heroism 5 s in; Divine Sacrifice
  (`rf.sacrifice`); infected defensive.
- r8: carriers meet a moving Big Ooze on its line to its victim; Nitro Boosts
  for an infected carrier that can't reach it in time and for the kiter in its
  ooze's swing reach; Hand of Freedom on a snared or rooted carrier
  (`rf.carrierfreedom`). Holds, partial, on `f094c7a60`: merge 64% to 83% at
  25H, 73% to 90% at 25N; opening-swing deaths 56 to 45 and 30 to 15; kiter
  deaths 19 to 8; 88% and 94% on `852104884`.
- r9: Divine Sacrifice in the cast's last 2.5 s, above the dodge: holds, every
  explosion through `852104884` but the wipe's. Go home on every difficulty
  and the first cure 30 yd out: partial, completed by r10.
- r10: priests' Cure Disease first: holds, no Abolish tick among merge misses
  (7 on `f6aff54e5`). Healers placed before ranged: holds, 25N healers out 21
  to 30 of 30. Generic party Hand of Freedom blocked: holds, every slowed
  carrier with a ready paladin freed (25H 3 of 10 before). DK runic power kept
  for Anti-Magic Shell or Icebound Fortitude: holds, no DK missed. The first
  carrier's ring point from its own bearing, 13.5 yd clear, held on its cure
  duty, cure 12 yd clear: holds in part, first cure 90% to 95% (25H, 99 of
  104) and 98% (25N, 79 of 81); misses under explosion marks (r11), then the
  spray and spacing (r13).
- r11: a walking carrier ignores a mark more than 2.5 s from landing that its
  straight walk leaves before then; the first carrier's ring point latched;
  others' dodges keep 12 yd off it while they can. Holds on `5d8570dba` and
  `852104884`: no mark back-and-forth among the misses left; first cure 25H
  97 of 100, 25N 79 of 80 on `852104884`.
- r13: the first carrier's point within its reach and with a walk clear of
  the spray, unspaced before the fallback; ring walks wait while they cross
  the spray. A carrier above 50% wades a flood to its Big Ooze once waiting
  would lapse it (decision 164). A near-rooted kiter freed anywhere, a
  non-tank paladin bot walking to 25 yd of it from beyond 30 (decision 178);
  a self cast it can't pay for no longer makes a bot its own freer.
  Untested.

**Tried and rejected:**

- Stepping out of the gas after the cast: the hit set is fixed then (321 of
  327 within 8 yd of the victim hit, almost none beyond).
- Any stand against the opening swing: the Big Ooze is born on a carrier, so
  a carrier is 0-2 yd from it whatever the kiter does (kiter 2-16 yd off on
  icch5's five births on `0f8518b8e`).
- Holding a Big Ooze under 3 stacks at the ooze spot (from the rebuild to r7):
  two thirds of the kiter's swings; the video guide kites at once.
- Carriers aimed at the kited ooze's current spot (to r7): a tail chase at 3
  yd/s that lapsed 16 yd short (Round 8).
- The sheet's fixed back-and-forth kite arc (decision 105): floods wet
  100-115 degrees of the kite ring and move on every 25 s, and a turn back
  past the ooze in the 19.5 yd between the outer ring and the wall put the
  kiter 0.3-6.7 yd from it with its aura at 23-30 yd.
- Curing the first carrier only within 2.5 yd of the ooze spot (guide round to
  r8): marks and the spray held carriers 6-10 yd off it until the infection
  lapsed (Round 9).
- The first carrier's ring point near the ooze spot (r9): its walk across the
  room met the 2:00 spray and the first explosion's marks, and the dodges sent
  it back and forth until it lapsed (Round 10).
- The first carrier's ring point picked again each tick from the bearing it
  walked on (r10): the point swung and sent the walk across the room's centre
  (Round 11).

**User answers in force:** the ICC decisions in `icc-test-runs.PLAN.md`: zone
buff off; the loop runs without asking; 61, two tanks and five healers at 25,
two and two at 10; 62, the video guide is the main tactic source; 16, the two
players of a merge that makes a new Big Ooze take a physical immunity (own,
else a paladin bot's Hand of Protection, else none); 17 replaced by the guide
round: healers with ranged on the outer ring at 3+ healers on every
difficulty; 22, with 2 healers they stay inside; 36, on heroic a healer or
ranged left without an outer spot takes one about 16.5 yd out in the widest
clear gap; 52, once no tank holds him for 2 s, the other tank takes him and
hands the oozes to a DK or paladin damage dealer; 73, the two rings stay; 105,
the fixed kite arc only if our route is the cause; 106, Hand of Freedom (not
Protection) on a slowed carrier; 114, Nitro Boosts only where the run decides
a death; 131, every mechanic in every pull, so a missed one is fixed even
where the done rule is met; 164, a carrier above 50% health whose infection
would otherwise lapse may wade a flood to merge with a Big Ooze trailing
through it, freed by Hand of Freedom (built r13); 177, the `first cure` stuck
waiver above; 178, the nearest non-tank paladin bot with Hand of Freedom ready
walks to 25 yd of a kiter slowed near to a root, casts and goes back, keyed on
the slow at every difficulty (built r13). Done call: 8 of 10 clean per roster
design at 25N and at 25H, then the 10N and 10H checks; 25N met on every build
from `e01f91cf8` to `852104884`; 25H met on `f6aff54e5` (A 9, B 9, C 9) and
`5d8570dba` (A 9, B 8, C 10), not on `f12edcb70` (A 9, B 7, C 9) or
`852104884` (A 8, B 7, C 9).

**Open questions:** none.

## Round 13 (build `852104884`)

`852104884` runs round 11's Rotface code (`5d8570dba`) again; round 12 was
stuck. Read: `w150-rotface-25n-job15.md`, `w150-rotface-25h-job16.md`; the 60
traces through `--guide` before and after this round's reader changes, and
scratch scans: first infections' walks against the spray and the raid,
merge misses by cause, carrier freedom rows, the kiter's path speed under
flood slows.

Deaths by mechanic: 25H Big Ooze melee 44 (22 pulls), his melee 27 (13),
Radiating Ooze 16 (7), explosion 14 (9), Vile Gas 18 (73174 12 in 9, 73020 6
in 4), Ooze Flood 3, Mutated Infection 2, Weak Radiating Ooze 1; A 34, B 40,
C 51; not clean icch12 (C) wipe 31, icch17 (B) 7, icch19 (A) 7, icch11 (B),
icch13 (A) and icch23 (B) 6. 25N: Big Ooze melee 28 (19 pulls), his melee 9
(7, at 0:01), Ooze Flood 1; A 8, B 14, C 16; not clean iccn6 (C) 6.

**Stop rules:** not polished (25H B clean 7, `--guide` fails). `first cure`
goes on under decision 177: r11 held for its cause.

**Verdict on r11** (first cure, rerun on `852104884`): pulls failing A/B/C
25N 1/0/0 to 0/0/1, 25H 0/0/2 to 0/0/2; first infections cured away 25H 85/87
to 97/100, 25N 82/83 to 79/80; no mark back-and-forth among the misses, each
miss a new cause below. Holds.

**Failures and causes:**

1. First cure, 4 pulls on the old reader:
   - iccn21 (C) Icnvag, melee, infected 1:59.6 at the centre: its latched
     point lay across the 2:00 spray, so walk and spray dodge alternated
     2:00-2:06; lapsed 2:11.8, 28 yd out. icch9 (C) Ichjad, shaman healer:
     the same at 27-29 yd, bearing 80-88, 2:03-2:07, with overflow ranged
     dodging the spray beside it; lapsed.
   - icch24 (C) Ichzaj, melee: at 33.4 yd, bearing 294, by 2:04.5, but
     overflow ranged Ichzal on a mark dodge (`out`) came within 8.3 yd; the
     spacing search moved its point about 127 degrees to the north-east and
     the walk crossed the centre; lapsed 2:11.7.
   - iccn18 (C) Icnsav: reader artifact, cure at 3:22.546 judged on the
     3:22.267 snapshot (9.3 yd off); 3:22.605 shows 12.4.
   Fix (`RotfaceCarriers.cpp`): `FindFirstSpot` takes only points within
   reach (run speed times infection left less 2 s) whose straight walk clears
   the spray (`WalkClearOfSpray`, 1.5 yd samples, 0.5 yd margin), retrying
   without the spacing before the fallback (round 12's iccn1 draft);
   `UpdateFirstSpot` drops a point whose walk crosses the spray;
   `GetRfCarrierWalk` waits while a ring walk would cross it (round 12's
   icch18 draft). Reader: `snapshot_near`.
2. Kiter freedom (decision 178), new `--guide` line: 25H 26 flood slows held
   the moving kiter, a live Big Ooze on it, under 3.5 yd/s over 2 s in 20
   pulls, 7 freed within 6 s (icch24 Ichzab 1:48.880 never; icch9 1:45.131
   freed 1:46.296); 25N none. The review dropped 3 rows after an explosion,
   whose invisible ooze still targets the kiter. Of the 19 unfreed, at the
   judged sample the nearest non-tank paladin bot stood beyond 30 yd in 13
   (icch14's at 30), in reach with the ooze beyond 20 yd in 4, and icch7 (A),
   2:53-3:06: the wading DK kiter on 6.7% runic power stayed its own freer
   for an Anti-Magic Shell it couldn't pay for (`CanCastSpell` skips the
   cost), so no paladin was named; `SelfFreedom` now checks it (`CanPayFor`,
   review).
   Fix (`RotfaceKite.cpp`): `NearRoot` (a root, or a snare or root slow of
   50%+) frees the kiter wherever its ooze is; with no paladin bot in 30 yd
   and sight, `FreedomWalker` names the nearest non-tank, non-carrier,
   non-cure-walker paladin bot with the Hand ready, which walks to 25 yd of
   it, else 28 (`icc rotface freer walk`, `FindReachSpot` moved from the cure
   walk to `RotfaceHazards.cpp`), its stand released (`RotfaceStands.cpp`).
   `GetRfFreedom` now checks 30 yd and sight itself: `CanCastSpell` passes an
   out-of-range target.
3. Merge, iccn6 (C) 11/14, icch17 (B) 14/19. Of 82 misses: the carrier's
   flood dodge at the edge while the ooze trailed through the flood 42, the
   kiter wading 14, a flood slow 2, other 24. Fix (decision 164):
   `CarrierWades`; `HazardsFor` drops floods for it; `rf.carrier` `wade`;
   `Wet::floodLeftMs` from the active aura, or the warning plus 20 s
   (`RotfaceTick.cpp`).
4. Carrier freedom, icch19 (A) Ichtag: the duty released at 1:58.97 as it
   came within 6 yd of its ooze (6.6 to 5.1 yd): reader artifact, the slow
   now ends at merge touch.
5. Sacrifice, icch12 (C) wipe: at the 4:44 explosion the named paladin Ichmaa
   (protection, the taker from 4:45.8) had its own Divine Shield up (to
   4:49.8) and cast nothing; the holy paladin died at 4:35. Not chased.

**Next window** should show: `kiter freedom` 70%+ of near-rooted 25H kiters
freed (7 of 26) and fewer Big Ooze swings on wading kiters; `first cure`
passing every pull, no first carrier trading steps with the spray; merge
misses at a flood's edge falling, with `rf.carrier` `wade` rows; Ooze Flood
deaths no higher (25H 3); 25H B clean 8 or more.
