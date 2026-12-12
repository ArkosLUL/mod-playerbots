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

**Fight model.** The main tank holds him at his spawn; the kiter (the other
tank) waits at the ooze spot, picks up each Big Ooze and kites it on the 36 yd
ring from the pickup on, counter-clockwise first, which runs the ooze round the
ring (81 degrees in 12 s, median). Mutated Infection every 14 s (6 s by 6:00)
puts a Little Ooze on its victim once cured, lapsed or dead; it never lands on
his victim, so a tank who lost him can get it. Carriers meet the Big Ooze on
its line to its victim and are cured there, and two Little Oozes merging make a
new Big Ooze. That ooze is born on one of the two carriers and swings at once
at the nearest player, 37-64k at 25H: usually the carrier just cured. A Little
Ooze spawned more than 8 yd from the live Big Ooze (a lapse or cure away from
it) trails its owner (median 7-8 s); one that meets another on the way makes an
extra Big Ooze, in the raid when the lapse came in it. A Big Ooze moves 4 yd/s,
so a kiter that stops for a few seconds is caught. A flood every 25 s covers a
quadrant, 4-5 of the 13 outer slots and 100-115 degrees of the kite ring. A Big
Ooze at 5 stacks explodes: every player and pet is marked, and everyone dodges
off the marks and waits until the last lands, 6-12 s; infections at about 1:59
and 3:17 land while marks fly, the first with the 2:00 Slime Spray. 25H adds
Vile Gas every ~20 s: Putricide picks among players more than 14.5 yd from
Rotface while 8 stand there, else anyone; the hit set (8 yd round the victim)
is fixed at the cast and lands 3-4 s later; gas and its carriers' pulses
confuse, slow and root (no mechanic, so no freedom lifts them); a confused
player casts nothing of its own, and a confused main tank loses his hold, so
he swings 46-51k at the next on threat. Divine Sacrifice and Hand of Freedom
are on the 1.5 s global cooldown, which a busy tank or healer paladin is often
in; Hand of Freedom's own cooldown is 25 s. Abolish Disease ticks for 12 s and
cures a re-infected player wherever it stands. The kill removes every
infection with time left 0-0.5 s before the trace's end record. What kills 25H
raids on `f12edcb70`: Big Ooze melee 36 of 85 deaths; Vile Gas 19; his melee
13; explosions 9. At 25N (`2ecfc013c`) Big Ooze melee, 15 of 23.

**Compositions** (10 pulls per design, five healers at 25): 25N on
`2ecfc013c` clean A 10, B 10, C 10, all kills, 23 deaths (A 12, B 8, C 3):
meets the done rule. 25H on `f12edcb70` clean A 9, B 7, C 9, all kills, 85
deaths (A 29, B 27, C 29): B misses it (icch8 7, icch17 6, icch26 6 deaths),
after A 9, B 9, C 9 on `f6aff54e5`.

**Mechanics missed** (decision 131; `--guide` with r11's reader, pulls failing
of 10, A/B/C): 25N first cure 1/1/0; 25H first cure 1/1/2, kite 0/1/0. Lust,
healers out, sacrifice, infected defensive, merge, carrier freedom and nitro
pass every pull at both sizes. r11 answers first cure; kite is open (6).

**Open failures, ranked** (25H deaths over 30 pulls on `f12edcb70`):

1. Big Ooze melee 36 in 21 pulls (38 on `f6aff54e5`); 25N 15 (23). Merge
   misses: 25H 39 of 466 infections ending while a Big Ooze lived (lapse 22,
   cure 17, 14 of them under 35%), 25N 22 of 357 (lapse 21). 18 land at
   1:38-1:40 (25N 10, 25H 8): the ooze trails through the quadrant flooding
   then and flood dodges hold carriers at its edge (question 1).
2. Vile Gas 19 (73174 11, 73020 8; 15).
3. His melee 13 in 10 pulls, first death median 0:17 (15, 0:02); 25N 4 at
   0:01 (DC engages from 27 yd).
4. Explosion 9 (9); 25N 4 in 3 pulls. Divine Sacrifice covered every one.
5. Radiating Ooze 5 (2), Mutated Infection 2 (1), Slime Spray 1.
6. Kite, icch17 (B): bear kiter 9 swings past the openings on 4 oozes: 3
   under Sticky Ooze's slow (no mechanic, no freedom), 3 pickup swings after
   new oozes killed their carriers, 2 standing 4:42.0-4:44.5 after a mark
   dodge (not traced). Sticky-slowed kiter swings: 25H 4 of 81, 25N 6 of 34.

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
  (`rf.sacrifice`); infected defensive. On `f12edcb70` and `2ecfc013c` all
  pass every pull but first cure (6 pulls) and kite (icch17).
- r8: carriers meet a moving Big Ooze on its line to its victim; Nitro Boosts
  for an infected carrier that can't reach it in time and for the kiter in its
  ooze's swing reach; Hand of Freedom on a snared or rooted carrier
  (`rf.carrierfreedom`). Holds, partial, on `f094c7a60`: merge 64% to 83% at
  25H, 73% to 90% at 25N; opening-swing deaths 56 to 45 and 30 to 15; kiter
  deaths 19 to 8; 90% and 92% on `f6aff54e5`.
- r9: Divine Sacrifice in the cast's last 2.5 s, above the dodge: holds, every
  explosion on `f6aff54e5`, `f12edcb70` and `2ecfc013c`. Go home on every
  difficulty and the first cure 30 yd out: partial, completed by r10.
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
  others' dodges keep 12 yd off it while they can. Pending.

**Tried and rejected:**

- Stepping out of the gas after the cast: the hit set is fixed at the cast;
  321 of 327 players within 8 yd of the victim at the cast were hit, almost
  none beyond.
- Any stand against the opening swing: the Big Ooze is born on a carrier, so
  a carrier is 0-2 yd from it whatever the kiter does (kiter 2-16 yd off on
  icch5's five births on `0f8518b8e`).
- Holding a Big Ooze under 3 stacks at the ooze spot (from the rebuild to r7):
  it drew two thirds of the kiter's swings; the video guide kites at once.
- Carriers aimed at the kited ooze's current spot (to r7): a tail chase at 3
  yd/s that lapsed 16 yd short (Round 8).
- The sheet's fixed back-and-forth kite arc (decision 105): floods wet
  100-115 degrees of the kite ring and move on every 25 s, and a turn back
  past the ooze in the 19.5 yd between the outer ring and the wall put the
  kiter 0.3-6.7 yd from it with its aura at 23-30 yd (scratch replay).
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
where the done rule is met. Done call: 8 of 10 clean per roster design at 25N
and at 25H, then the 10N and 10H checks; 25N met on `e01f91cf8`,
`fbd076c73`, `0f8518b8e`, `98994c87b`, `6e1e78f04`, `42a171ef9`,
`6e62e1cd2`, `f1cd37a61`, `f094c7a60`, `f6aff54e5` and `2ecfc013c`; 25H met
on `f6aff54e5` (A 9, B 9, C 9), not on `f12edcb70` (A 9, B 7, C 9).

**Open questions:**

1. (r11) May a carrier wade into a flood to merge with a Big Ooze trailing
   through it? Today a flood is a hazard to every carrier, so 18 of 61 merge
   misses (25N 10, 25H 8) lapse at 1:38-1:40 at its edge, their Little Oozes
   out in the raid. Recommendation: yes, for a carrier above 50% health whose
   infection would otherwise lapse, freed by the r8 Hand of Freedom (a
   flood's slow is a snare); a flood ticks 4.4-6.3k a second.

## Round 11 (builds `f12edcb70` 25H, `2ecfc013c` 25N)

Read: `w148-rotface-25h-job16.md`, `w148b-rotface.md`; the 60 traces
through `--guide` (before and after the reader fix) and scratch scans: first
infections' paths, ring points and dodges, Hand of Freedom casts and
cooldowns, Vile Gas confusion over infections, merge misses by time and end,
kiter swings against Sticky Ooze.

Deaths by mechanic: 25H Big Ooze melee 36 (21 pulls), Vile Gas 19 (73174 11,
73020 8), his melee 13 (10 pulls, median 0:17), explosion 9, Radiating Ooze 5,
Mutated Infection 2, Slime Spray 1; A 29, B 27, C 29; not clean icch13 (A) 6,
icch8 (B) 7, icch17 (B) 6, icch26 (B) 6, icch27 (C) 8. 25N: Big Ooze melee 15
(13 pulls), explosion 4 (3 pulls), his melee 4 (0:01); A 12, B 8, C 3.

**Verdict on r10**: Cure Disease first, healers before ranged, the party Hand
of Freedom block and the DK runic reserve hold; the first carrier's ring point
holds in part (State, fixes in place).

**Reader fix** (`--guide`): three rules counted what no bot could do.
`carrier freedom`: icch12 (C) Ichmae slowed 2:03.095, cured at the merge 0.25
s later; icch16 (A) Ichqav slowed 1:38.066, both paladins in 30 yd (Ichqan,
Ichqaa) had cast Hand of Freedom at 1:19.708 and 1:33.822. Now the slow must
last 1 s within the infection, and a paladin in 30 yd must have no Hand of its
own in the 25 s before. `infected defensive`: icch28 (A) Icieaw infected
5:16.166-5:17.849, confused 5:15.123-5:17.865; now left out when confused
through the 3 s. `merge`: icch21 (C) 12 of 16, Ichwaf confused from 1:53.5
to its end at 1:59.3; now left out when confused through the last 2.5 s (the
sacrifice rule's lead). Pulls failing, old to new: 25H carrier freedom 2 of 6
with a case to 0 of 4, infected defensive 1 to 0, merge 1 to 0.

**Failures and causes:**

1. First cure, 7 misses in 6 pulls (25H 99 of 104, 25N 79 of 81), every one
   under explosion marks (calm first infections 60 of 60 cured away):
   - mark ping-pong (4): `CarrierSpot`'s walk crossed a mark more than 2.5 s
     from landing; the dodge stepped it 4 yd back out and the walk returned:
     icch12 Ichmai 5:17.7-5:22.2 at 11-16.6 yd from his spawn, icch23 Ichyan
     2:05-2:08 at 13-17, icch25 Icibas 2:00-2:03.5 at 24-27, icch25 Icibad
     3:20-3:26 at 25.7-29.2, then cured among others under 35%;
   - the point picked again each tick from the bearing it walked on (3):
     icch25 Icibas (2:03.7) and icch23 Ichyan (2:08) walked through the
     centre, iccn26 Icobax (2:04.3) a long chord north;
   - others' mark dodges parked by the point (2): iccn1 Icnbat at 36 yd, warlock
     Icnbak and shaman Icnbad 8.6 and 9.9 yd off for 2:04-2:11.8; iccn26
     curer Icobae `mark move 10` to 7.9 yd off for 2:04.8-2:10, the duty from
     2:03.388 dropped;
   - icch27 Icidae pinned 5:16.3-5:18.4 at 26%, cured among others under 35%:
     nothing to fix.
2. Kite, icch17 (State, open failure 6): no fix this round, the share under
   Sticky Ooze small and the standing kiter not traced.
3. Merge at 1:38-1:40: a plan change (question 1). iccn3 Icndaj: the ooze in
   the quadrant-3 flood at 26-28 yd, the carrier at its edge at 11-14 yd,
   lapse 1:39.1. Flood dodges in the last 4 s: 14 of 22 25N misses, 37 of 335
   hits.

**Fixes** (every difficulty, 10 and 25; no shared code):

- `GetRfHazardKind` (`RotfaceHazards.cpp`): a mark more than 2.5 s from
  landing fires no dodge for a carrier whose straight carrier walk leaves its
  circle (radius + 0.5) before then at its run speed (`CarrierWalksOut`,
  `Hazard::leftMs`).
- `UpdateFirstSpot` (`RotfaceCarriers.cpp`, from `TickRfEncounter`): the
  first carrier's ring point latched in `RfState::firstSpots`, kept while 0.5
  yd clear of hazards and 12 yd from all but the kiter, else searched again
  from it; `CarrierSpot` returns it.
- `FindRfDodgeSpot`: each attempt first with circles of 12 yd plus its margin
  round another first carrier's latched point, a human's position
  (`FirstSpotsToClear`; not for the kiter), then without.

**Next window should show:** `--guide` `first cure` 97%+ of first infections
at both sizes, no first carrier dodging back and forth across a mark
(`rf.dodge` `mark` rows); 25H B 8 clean or more; the other `--guide` lines
passing every pull, and 25N clean, no worse.
