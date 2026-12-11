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
`merge`, `carrier freedom` and `nitro` r8), tests in
`tools/botobs/tests/test_rotface.py`. Mechanics and decisions:
`docs/raids/icecrown-citadel/rotface.md`. Older rounds: `history/rotface.md`.

## State

**Fight model.** The main tank holds him at his spawn; the kiter (the other
tank) waits at the ooze spot, picks up each Big Ooze and kites it on the 36 yd
ring from the pickup on, counter-clockwise first, which runs the ooze round the
ring (81 degrees in 12 s, median). Mutated Infection every 14 s (6 s by 6:00)
puts a Little Ooze on its victim once cured, lapsed or dead; it never lands on
his victim, so a tank who lost him can get it. Carriers walk to the Big Ooze
and are cured there, and two Little Oozes merging make a new Big Ooze. That
ooze is born on one of the two carriers and swings at once at the nearest
player, 37-64k at 25H: usually the carrier just cured. A Little Ooze spawned
more than 8 yd from the live Big Ooze (a lapse or cure away from it) trails its
owner (median 7-8 s); one that meets another on the way makes an extra Big
Ooze, in the raid when the lapse came in it. A Big
Ooze moves 4 yd/s, so a kiter that stops for a few seconds is caught. A flood
every 25 s covers a quadrant, 4-5 of the 13 outer slots and 100-115 degrees of
the kite ring. A Big Ooze at 5 stacks explodes: every player and pet is marked,
and everyone dodges off the marks and waits until the last lands, 6-12 s. 25H
adds Vile Gas every ~20 s: Putricide picks among players more than 14.5 yd
from Rotface while 8 stand there, else anyone; the hit set (8 yd round the
victim) is fixed at the cast and lands 3-4 s later; gas and its carriers'
pulses confuse, slow and root (no mechanic, so no freedom lifts them), and a
confused main tank loses his hold, so he swings 46-51k at the next on threat.
What kills 25H raids on `f1cd37a61`: Big Ooze melee 92 of 198 deaths (56 a
new one's opening swing, most born in the raid; 19 on the kiter); his melee
33; Vile Gas 33; Radiating Ooze 16. At 25N the opening swing.

**Compositions on `f1cd37a61`** (10 pulls per design, five healers at 25): 25N
clean A 10, B 10, C 10, all kills, 36 deaths (A 16, B 12, C 8): meets the done
rule. 25H clean A 4, B 2, C 9; 1 wipe (B icch5), 198 deaths: A 63, B 104, C 31
(`6e62e1cd2`: A 7, B 6, C 9, 1 wipe, 163).

**Open failures, ranked** (25H deaths over 30 pulls on `f1cd37a61`):

1. A new Big Ooze's opening swing 56; 25N 30. Of 150 25H births 87 came in the
   raid, 37 lethal (littles 17, lapse 10, cure 6, low cure 4; 30 on
   `6e62e1cd2`). Root: lapses away from a live Big Ooze 54 to 132 at 25H (in
   the raid 33 to 92), carriers tail-chasing the kited ooze (Round 8). r8
   answers it.
2. Vile Gas 33 (73174 20, 73020 13; 25 on `6e62e1cd2`).
3. His melee 33 in 13 pulls, first death median 0:06 (22 on `6e62e1cd2`).
4. Kiter deaths 19, Big Oozes never picked up 10, off the kiter 5. In the
   wipe (icch5) the bear kiter died at 2:23 and two damage dealer kiters at
   3:39 and 3:43. r8's kiter Nitro answers the catch.
5. Radiating Ooze 16; explosion 10; Weak Radiating Ooze 6.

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
- guide: kite from the pickup; first infection cured at the ooze spot away
  from others; healers outer at 3+ healers; Heroism 5 s in; Divine Sacrifice
  (`rf.sacrifice`); infected defensive. On `f1cd37a61` (Round 8): lust,
  kite, infected defensive and 25H healers out hold; 25N healers out, first
  cure and Divine Sacrifice in part. Kiting from the pickup doubled the lapses
  (open failure 1).
- r8: carriers meet a moving Big Ooze on its line to its victim; Nitro
  Boosts for an infected carrier that can't reach it in time and for the
  kiter in its ooze's swing reach; Hand of Freedom on a snared or rooted
  carrier (`rf.carrierfreedom`). Pending (`--guide` `merge`, `nitro`,
  `carrier freedom`).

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
a death. Done call: 8 of 10 clean per roster design at 25N and at 25H, then
the 10N and 10H checks; 25N met on `e01f91cf8`, `fbd076c73`, `0f8518b8e`,
`98994c87b`, `6e1e78f04`, `42a171ef9`, `6e62e1cd2` and `f1cd37a61`, 25H not.

**Open questions:** none.

## Round 8 (build `f1cd37a61`)

Read: `w144-rotface-25n-job7.md`, `w144-rotface-25h-job8.md`; the 30 25H
(`631_204`-`631_276`) and 30 25N traces, and the 60 of `6e62e1cd2`, through
`--tanks`, `--kiterdeaths`, `--guide` and scratch scans: deaths by cause,
births by place, infection ends, carrier-to-ooze chases, auras on carriers,
flood stalker positions, a kite-reversal replay.

Deaths by mechanic (25H): Big Ooze melee 92 (56 opening swings, 19 on the
kiter, 10 never picked up, 5 off the kiter, 2 other), his melee 33, Vile Gas
33, Radiating Ooze 16, explosion 10, Weak Radiating 6, Mutated Infection 3,
Sticky 2, flood 2, Slime Spray 1; A 63, B 104, C 31. 25N: Big Ooze melee 31
(30 opening swings), his melee 3, explosion 2. On the two rings (decision 73)
25H 104 deaths (opening swings 33, 24 of them carriers; gas 19), 25N 18 (all
opening swings, 16 carriers): the same root as 105.

**Verdict on the guide round** (`--guide`, pulls passing, A/B/C at 25H, all
at 25N, of 10 and 30 unless named): lust 10/10/10, 30; healers out 10/10/10,
14 (A 7, B 4, C 3); first cure 6/5/6, 18; kite 10/9/8, 30; sacrifice 2/8 of
9/3, 18; infected defensive 10/9 of 9/6 of 9, 27 of 29. Lust, kite, infected
defensive and 25H healers out hold, the rest in part; but 25H clean fell A 7
to 4, B 6 to 2 (C 9) and deaths rose 163 to 198 (the failure below).

**Failure (105, 73): Big Oozes born in the raid.** 87 of 150 25H births came
in the raid (r < 28 yd), 37 lethal; 30 on `6e62e1cd2`. Infections ending while
a Big Ooze lived ended beside one (8 yd) 64% at 25H, 73% at 25N (`6e62e1cd2`
70%, 84%); lapses away from it 54 to 132 (in the raid 33 to 92); 126 of the
131 lapsing carriers never came within 6 yd of it. Single-ooze lapses at 25H
(93): carrier 36 yd off at the infection (median), 16 yd short at its end,
having walked 71 yd while the
ooze walked 43 and swept 81 degrees; cured ones the ooze swept 41. Cause: kiting
from the pickup (guide round) runs the ooze round the ring, and
`GetRfCarrierWalk` (`RotfaceCarriers.cpp`) aimed at its current spot,
re-aimed past 2 yd: a tail chase closing 3 yd/s. Example icch16: Ichqax held
at him by `stray` dodges, its infection lapsed 1.5 yd from his spawn, the
birth at 2:19 killed it; icch11 Ichlac's walk `blocked` 5 s under gas, then
17 yd short.

The route is a cause, but the sheet's fixed arc can't be built here (stalkers
37013 at 37-40 and ~50 yd: a flood wets 100-115 degrees of the kite ring and
moves on every 25 s; a reversal replay put the kiter 0.3-6.7 yd from its ooze
and the aura at 23-30 yd). So the carrier side is fixed.

**Fixes** (every difficulty, 10 and 25):

- Meet, not chase: `InterceptPoint` (`RotfaceCarriers.cpp`) walks a carrier
  to the first point on a Big Ooze's line to its victim, short of its melee
  range, it reaches within 4 yd no later than the ooze at their run speeds,
  else the line's end; its own ooze, a still one or a Little Ooze target keep
  the old aim. The walk stops within 4 yd of the ooze, not the point.
- Nitro Boosts (114), none spent on `f1cd37a61`: an infected carrier whose
  run to that point outlasts its infection less 2 s (`IsRfCarrierRush`); the
  kiter in `kite`/`wade` with its ooze in swing reach, melee range plus 1 yd
  (`IsRfKiteRush`). Both after the walk (`RushAfter`, `RotfaceActions.cpp`).
- Hand of Freedom (106): `UpdateCarrierFreedom` (`RotfaceKite.cpp`) names, per
  carrier (players included) with a snare or root, no Hand of Freedom and its
  target past 6 yd, a bot itself (own Freedom, Every Man for Himself, Escape
  Artist) or the nearest paladin bot in 30 yd and sight, not the kiter or its
  freer, one carrier each, kept while valid (`rf.carrierfreedom`). Carrier
  slows on `f1cd37a61` (infections): 25H gas slow 50, gas root 46, flood 11,
  Sticky 1; 25N flood 15, Sticky 3. Freedom's immunity strips only snare and
  root mechanics (`Unit::RemoveAurasWithMechanic`), so it lifts the flood's
  alone; generic party Freedom already reached 3 of 7 and 8 of 10.

No new coordinates: every point is read off live units.

**Next window should show:** `--guide` `merge` 80%+ (64% / 73% now), lapses
away from a live Big Ooze back toward 54 and fewer than 37 lethal births in
the raid at 25H; `nitro` PASS with uses on carriers and kiters, kiter deaths
under 19; `carrier freedom` 70%+ where it has cases; 25H at least A 7, B 6,
C 9; 25N all clean; the guide round's lines no worse.
