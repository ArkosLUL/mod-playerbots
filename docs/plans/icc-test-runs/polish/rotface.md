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
of Freedom is on cooldown), tests in `tools/botobs/tests/test_rotface.py`.
Mechanics and decisions: `docs/raids/icecrown-citadel/rotface.md`. Older
rounds: `history/rotface.md`.

## State

**Stuck** on `first cure`: picked in rounds 9, 10 and 11 and still missed in 3
pulls on `5d8570dba`, so round 12 changed nothing; a waiver is question 2.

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
lapse there. A Big Ooze moves 4 yd/s,
so a kiter that stops for a few seconds is caught. A flood every 25 s covers a
quadrant, 4-5 of the 13 outer slots and 100-115 degrees of the kite ring; the
kite (about 160 degrees a flood) outruns it, so a kiter wades 2-4 times a pull
(about 1:15-1:20, 1:33, 3:00), on heroic near-rooted by the stacking slow. A
flood's ticks name the high stalker that warned; they centre on the
ground stalker nearest it. The north-west high stalker at 152 degrees warns in
every north-west flood but its flood never ticks. A Big Ooze at 5 stacks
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
of Freedom's own is 25 s. Abolish Disease ticks for 12 s and
cures a re-infected player wherever it stands. The kill removes every
infection with time left 0-0.5 s before the trace's end record. What kills 25H
raids on `5d8570dba`: Big Ooze melee 37 of 70 deaths; his melee 15; explosions
7; Vile Gas 6. At 25N Big Ooze melee, 26 of 35.

**Compositions** (10 pulls per design, five healers at 25), all kills on
`5d8570dba`: 25N clean A 10, B 10, C 10, 35 deaths (A 15, B 12, C 8); 25H
clean A 9, B 8, C 10, 70 deaths (A 23, B 30, C 17; icch13 8, icch5 7, icch23
6). Both meet the done rule.

**Mechanics missed** (decision 131; `--guide`, pulls failing of 10, A/B/C):
merge 25N 0/0/1, 25H 1/1/1; first cure 25N 1/0/0, 25H 0/0/2; kite 25H 0/0/1;
infected defensive 25H 0/1/0; carrier freedom 25N 1/0/0. Lust, healers out,
sacrifice and nitro pass every pull at both sizes.

**Open failures, ranked** (25H deaths over 30 pulls on `5d8570dba`, then
`f12edcb70`):

1. Big Ooze melee 37 in 21 pulls (36); 25N 26 in 20 (15). Merge misses 25H 50
   of 453 infections ending while a Big Ooze lived, 25N 23 of 354; most at a
   flood's edge with the ooze trailing through it (question 1).
2. His melee 15 in 8 pulls, first death median 1:41 (13, 0:17); 25N 4 at 0:01
   (DC engages from 27 yd).
3. Explosion 7 in 6 pulls (9); 25N 5 in 3.
4. Vile Gas 6 (19).
5. First cure, 3 pulls, stuck (question 2).
6. Floods the bots never see flooding (Round 12): 4 of 30 25H pulls, one of
   them icch21's kite failure; cause unknown.
7. Weak Radiating Ooze 2, Radiating Ooze 1, Mutated Infection 1, Ooze Flood 1.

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
  deaths 19 to 8; 89% and 94% on `5d8570dba`.
- r9: Divine Sacrifice in the cast's last 2.5 s, above the dodge: holds, every
  explosion through `5d8570dba`. Go home on every difficulty and the first
  cure 30 yd out: partial, completed by r10.
- r10: priests' Cure Disease first: holds, no Abolish tick among merge misses
  (7 on `f6aff54e5`). Healers placed before ranged: holds, 25N healers out 21
  to 30 of 30. Generic party Hand of Freedom blocked: holds, every slowed
  carrier with a ready paladin freed (25H 3 of 10 before). DK runic power kept
  for Anti-Magic Shell or Icebound Fortitude: holds, no DK missed. The first
  carrier's ring point from its own bearing, 13.5 yd clear, held on its cure
  duty, cure 12 yd clear: holds in part, first cure 90% to 95% (25H, 99 of
  104) and 98% (25N, 79 of 81); every miss under explosion marks (r11).
- r11: a walking carrier ignores a mark more than 2.5 s from landing that its
  straight walk leaves before then; the first carrier's ring point latched;
  others' dodges keep 12 yd off it while they can. Holds on `5d8570dba`: no
  mark back-and-forth among the misses left, first cure 25H 82 of 84, 25N 82
  of 83.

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
where the done rule is met. No stuck waiver. Done call: 8 of 10 clean per
roster design at 25N and at 25H, then the 10N and 10H checks; 25N met on
`e01f91cf8`, `fbd076c73`, `0f8518b8e`, `98994c87b`, `6e1e78f04`,
`42a171ef9`, `6e62e1cd2`, `f1cd37a61`, `f094c7a60`, `f6aff54e5`,
`2ecfc013c` and `5d8570dba`; 25H met on `f6aff54e5` (A 9, B 9, C 9) and
`5d8570dba` (A 9, B 8, C 10), not on `f12edcb70` (A 9, B 7, C 9).

**Open questions:**

1. (r11, queued) May a carrier wade into a flood to merge with a Big Ooze
   trailing through it? Today a flood is a hazard to every carrier, so most
   merge misses lapse at its edge, their Little Oozes out in the raid.
   Recommendation: yes, for a carrier above 50% health whose infection would
   otherwise lapse, freed by the r8 Hand of Freedom (a flood's slow is a
   snare); a flood ticks 4.4-6.3k a second.
2. (r12) Waive the stuck rule for `first cure` while each round's fix holds
   for its own cause, the rounds stopping once one fails (decision 51's form)?
   Each of rounds 9-11 met a new cause and held: first infections cured away
   25H 72%, 90%, 95%, 98%, 25N 88%, 90%, 98%, 99% (`f094c7a60` to
   `5d8570dba`). Two of the three misses left have a drafted fix (Round 12).
   Recommendation: grant it.
3. (r12) Should the kiter's freer walk to it? On heroic a wading kiter's slow
   stacks to near-root, and no paladin bot frees it from beyond 30 yd (icch21:
   34-57 yd; 23 kiter swings in 9 25H pulls under flood stacks).
   Recommendation: yes, on heroic the nearest non-tank paladin bot with Hand
   of Freedom ready walks to 25 yd of it, casts, and goes back.

## Round 12 (build `5d8570dba`)

Read: `w149-rotface-25n-job15.md`, `w149-rotface-25h-job16.md`; the 60 traces
through `--guide` and scratch scans: first infections' ring search replayed
against floods, marks and spacing, the spray cone over the first carriers'
walks, merge misses by cause, flood ticks per ground stalker against slots and
dodges, kiter swings under flood stacks, the core's flood spells.

Deaths by mechanic: 25H Big Ooze melee 37 (21 pulls), his melee 15 (8, median
1:41), explosion 7 (6), Vile Gas 6 (73020 4, 73174 2), Weak Radiating Ooze 2,
Radiating Ooze 1, Mutated Infection 1, Ooze Flood 1; A 23, B 30, C 17; not
clean icch13 (A) 8, icch5 (B) 7, icch23 (B) 6. 25N: Big Ooze melee 26 (20
pulls), explosion 5 (3), his melee 4 (3, at 0:01); A 15, B 12, C 8.

**Stop rules:** the done rule holds at both sizes, `--guide` fails in 10
pulls. `first cure` was picked in rounds 9, 10 and 11 and still fails 3 pulls:
**stuck**, so no change (question 2). Two fixes were drafted, compiled clean
through pb-check and reverted.

**Verdict on r11** (first cure, pulls failing A/B/C): 25N 1/1/0 to 1/0/0, 25H
1/1/2 to 0/0/2; first infections cured away 25H 99/104 to 82/84, 25N 79/81 to
82/83; no mark back-and-forth among the misses left. Holds; 25H B clean 7 to 8.

**Failures and causes:**

1. Merge, 4 pulls (icch12 C 10/14, icch20 B 11/16, icch22 A 12/16, iccn12 C
   10/13). Of 75 misses in a scratch scan, 48 came at a flood (the kiter
   wading, or the carrier's flood dodge): question 1. Others: low cures 6,
   lapses within 9 yd 8, spray back-and-forth 3 (iccn2 Icncap 4:01-4:07,
   icch14 Ichoaj, icch5 Ichfaq), stray holds 3, gas 2, sticky 1, none 4.
2. First cure, 3 pulls:
   - iccn1 (A) Icnbah, infected 1:59.6 at the centre: replayed, no ring point
     was both clear of the south-east flood and the marks and 13.5 yd from the
     raid (dodged out to 29-32 yd) until 2:06.6, so the fallback point at its
     own bearing lay in the flood and `GetRfCarrierWalk` gave no walk for 6.3
     s; walked 2:06.3, duty 2:11.319, lapsed 2:11.596. A hazard-only search
     found a point at about 238 degrees from 2:00. Draft: `UpdateFirstSpot`
     and `CarrierSpot` retry the search without the spacing before the
     fallback point.
   - icch18 (C) Ichsav, infected 1:59.611: its latched point (about 270
     degrees) lay across the 2:00 spray cone (axis about 250) from the
     carrier, so walk and spray dodge alternated 2:00.3-2:06.8; cured under
     35% at 2:08.6, nearest 6.9 yd. Draft: while he sprays, the first
     carrier's point (kept or searched) needs a straight walk clear of the
     cone (samples every 1.5 yd against `ClearOfSpray` at 0.5 yd), and a
     carrier walk to a ring point waits while its line crosses the spray.
   - icch15 (C) Ichpaj, infected 4:18.134: a flood dodge, then sprayed and a
     20 yd spray dodge, cured under 35% at 4:24.44 with two players 7.5-8.6 yd
     off: no bot fault found.
3. Floods the bots never see flooding, 4 of 30 25H pulls: icch21 (C) 1:27
   north-east 63 degrees, icch9 (C) 1:52 south-west 206, icch22 (A) 1:52
   south-east 297, icch7 (A) 4:07 north-east 25: a ranged held an outer slot
   within 24 yd of the ticking ground stalker through the flood (8, 3, 3 and
   10 ticks on it), which `SpotUsable` forbids for a stalker in `st.wet`. In
   icch21 the raid dodged the warning off that stalker (Ichwad 18.7 to 28.8
   yd), then `AssignSlots` gave Ichwap slot 9, 18.5 yd from it, at 1:32.4 and
   again 1:46.1. In the core the ground stalker casts 69788 on itself from the
   warning's tick, so `Scan`'s `HasAura` should see it; cause unknown, traces
   don't carry stalker auras. Next: a probe of every stalker `Scan` sees
   warned or flooding, and a reader section pinning each flood's ticks to its
   ground stalker against it.
4. Kite, icch21 (C): the bear kiter took a leg at 1:37.2 into that unseen
   north-east flood, stood 1:39.8-1:43.2 under 10 stacks (about 0.7 yd/s),
   5 swings 1:45.6-1:57.3; paladins 34-57 yd off (question 3).
5. Infected defensive, icch2 (B) Ichcas: druid infected 1:27.373 during a 30
   yd flood dodge started 1:27.259, no action evaluated until Barkskin at
   1:31.141. Not root-caused.
6. Carrier freedom, iccn7 (A) Icnhal: slowed 1:38.263, duty to the main-tank
   paladin 1:38.426, lapsed 1:39.300: a 1 s window.

**Fixes:** none (stuck).

**Next window:** none from this round; `5d8570dba` stands until question 2 is
answered.
