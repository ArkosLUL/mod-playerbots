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
`healers out` and `carrier freedom` r9), tests in
`tools/botobs/tests/test_rotface.py`. Mechanics and decisions:
`docs/raids/icecrown-citadel/rotface.md`. Older rounds: `history/rotface.md`.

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
and 3:17 land while marks fly. 25H adds Vile Gas every ~20 s: Putricide picks
among players more than 14.5 yd from Rotface while 8 stand there, else anyone;
the hit set (8 yd round the victim) is fixed at the cast and lands 3-4 s later;
gas and its carriers' pulses confuse, slow and root (no mechanic, so no freedom
lifts them), and a confused main tank loses his hold, so he swings 46-51k at
the next on threat. Divine Sacrifice and Hand of Freedom are on the 1.5 s
global cooldown, which a busy tank or healer paladin is often in. What kills
25H raids on `f094c7a60`: Big Ooze melee 65 of 179 deaths (45 a new one's
opening swing); Vile Gas 49; his melee 34; explosions 15. At 25N the opening
swing, 15 of 24.

**Compositions on `f094c7a60`** (10 pulls per design, five healers at 25): 25N
clean A 10, B 10, C 10, all kills, 24 deaths (A 5, B 11, C 8): meets the done
rule. 25H clean A 5, B 9, C 4; 1 wipe (C icch9, 32 deaths), 179 deaths: A 55,
B 38, C 86 (`f1cd37a61`: A 4, B 2, C 9, 1 wipe, 198).

**Mechanics missed** (decision 131; `--guide` with r9's reader, pulls failing
of 10, A/B/C): 25N healers out 5/4/7, sacrifice 6/1/6, first cure 2/5/1, merge
1/0/1, infected defensive 0/0/1, carrier freedom 1 of 6 pulls with a case; 25H
merge 4/5/3, sacrifice 4/4/4, first cure 4/3/8, carrier freedom 4 of 6,
infected defensive 0/0/2. Lust, kite, nitro and 25H healers out pass every
pull. r9 answers all but merge and infected defensive.

**Open failures, ranked** (25H deaths over 30 pulls on `f094c7a60`):

1. A new Big Ooze's opening swing 45 (56 on `f1cd37a61`); 25N 15 (30). Of 140
   25H births 45 lethal: cure 27, littles 9, lapse 6, low cure 3. Merge misses,
   25H 87 of 527 infections ending while a Big Ooze lived: lapse 37 (11 with
   the carrier gassed 2 s+), cured away 35 (8 gassed), purge or other 15; 25N
   purge 19, lapse 15. Not root-caused.
2. Vile Gas 49 (73174 31, 73020 18; 33 on `f1cd37a61`).
3. His melee 34 in 15 pulls, first death median 0:18 (33); 25N 5, all in the
   first 4 s (DC engages from 27 yd).
4. Explosion 15 in 9 pulls, median 4:36 (10); Divine Sacrifice missed 18% of
   explosions (r9).
5. Kiter deaths 8 (19), 3 in the C wipe; Radiating Ooze 9 (16).
6. Infected defensive: frost and unholy DK bots never pressed Anti-Magic Shell
   or Icebound Fortitude all fight (icch24 Ichzam, iccn21 Icnvai), icch18
   Ichsai 3.1 s late. Both cost 20 runic power; whether that is the cause is
   unchecked.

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
  (`rf.sacrifice`); infected defensive. Lust, kite and 25H healers out hold
  on `f1cd37a61` and `f094c7a60`; the rest in part (r9).
- r8: carriers meet a moving Big Ooze on its line to its victim; Nitro Boosts
  for an infected carrier that can't reach it in time and for the kiter in its
  ooze's swing reach; Hand of Freedom on a snared or rooted carrier
  (`rf.carrierfreedom`). Holds, partial, on `f094c7a60`: merge 64% to 83% at
  25H (A 83, B 81, C 85%), 73% to 90% at 25N; opening-swing deaths 56 to 45
  and 30 to 15; nitro PASS everywhere, 104 and 46 carrier uses, 1 kiter;
  kiter deaths 19 to 8. Carrier freedom 2 of 6 and 5 of 6 slows freed: the
  freer check failed on the global cooldown (r9).
- r9: Divine Sacrifice in the cast's last 2.5 s, above the dodge; a freer
  named with Hand of Freedom ready but for the global cooldown; healers and
  ranged go home to their own ring on every difficulty; a carrier bound for
  the ooze spot takes the nearest clear kite ring point within 60 degrees,
  and the first is cured 30 yd or more from his spawn, 11 yd from all but the
  kiter. Pending.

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
`6e62e1cd2`, `f1cd37a61` and `f094c7a60`, 25H not.

**Open questions:** none.

## Round 9 (build `f094c7a60`)

Read: `w145-rotface-25n-job15.md`, `w145-rotface-25h-job16.md`; the 30 25H
and 30 25N traces through `--guide` (before and after the reader fixes),
`--births`, `--kiterdeaths`, `--spread`, `--carriers` and scratch scans:
uncovered explosions against the named paladin's casts, first infections'
carrier positions and cure duties, healers' slots over time, carrier slows
against freer names, infected DKs' casts.

Deaths by mechanic: 25H Big Ooze melee 65 (45 opening swings), Vile Gas 49,
his melee 34, explosion 15, Radiating Ooze 9, Mutated Infection 3, Slime
Spray 2, flood 1, Sticky 1; A 55, B 38, C 86. C fell 9 to 4 clean with no
single cause: the icch9 wipe (32), the rest 6-10 deaths spread over gas, Big
Ooze melee, his melee and explosions. 25N: Big Ooze melee 17 (15 opening
swings), his melee 5 (0:00-0:04), explosion 2.

**Verdict on r8**: holds, partial (State, fixes in place).

**Reader fixes** (`--guide`), each from pulls read by hand: `sacrifice`
counted an explosion still casting at the kill (icch18 5:11) and a paladin
confused by Vile Gas through the window (icch22, icch8); `first cure` counted
infections cut by the kill (icch1, icch2, iccn20) or the carrier's death
(icch9 7:40), and one landing as another ended, cured together (iccn5 3:28,
iccn14); `carrier freedom` counted slows gone within 0.25 s (icch20, iccn21).
Pulls passing, old to new reader: 25N first cure 17 to 22, sacrifice 14 to
17; 25H first cure 14 to 15, sacrifice 16 to 18; carrier freedom pulls with a
case 11 to 6 at each.

**Failures and causes:**

1. Divine Sacrifice, 67% (25N) and 82% (25H) of explosions. 34 uncovered ones
   had a named paladin that never cast: it is on the global cooldown and the
   window was the cast's last 1 s; the named one is mostly the protection main
   tank or a holy paladin mid-rotation (iccn12 Icnmaa: Holy Shield 3:16.848,
   named 3:17.287, the cast ended 3:17.993). The node also ranked below the
   dodge.
2. Healers out at 25N, 16 pulls failing, bot healers outside 59% of the time:
   the go-home rule was heroic only, so a healer swapped inward by the first
   flood stayed there all fight (iccn27 Icodac inside from 0:08, Icodba from
   0:31; `--spread` healers on inner slots 489.5 s).
3. First cure, 88% (25N) and 72% (25H) of first infections.
   `GetRfCarrierWalk` gave no walk while a hazard covered the ooze spot, so
   the carrier stood where it was (icch3 Ichdax 42 yd off 1:59-2:06; iccn17,
   iccn26). A carrier dodging the spray waited 9 yd off the spot while the
   cure wanted 2.5 yd (iccn16 Icnqae 0:21-0:26). In infections landing with
   the first explosion's cast the carrier stood on the spot, but outer-slot
   ranged and healers who dodged marks outward held 6-10 yd from it until the
   marks landed, inside the 10 yd the cure wants clear (review: iccn11 Icnlap
   with Icnlaq 6.8 and Icnlau 9.5 yd off 2:04-2:11, iccn15 Icnpat with Icnpba
   5.9, iccn27 Icodac with Icodak 9.5), so the infection lapsed.
4. Carrier freedom, 2 of 6 (25H) slows freed: `CanFree` (`RotfaceKite.cpp`)
   asked `CanCastSpell`, which fails on the global cooldown, so no paladin was
   named or the duty flickered (icch16 named 3.8 s late).
5. Infected defensive (3 pulls) and merge: open failures 6 and 1.

**Fixes** (every difficulty, 10 and 25; no shared code):

- `SACRIFICE_LEAD_MS` 1000 to 2500 (`RotfaceRaidCooldowns.cpp`); the sacrifice
  node at ACTION_EMERGENCY + 7, above the dodge (`RotfaceDefinition.cpp`).
- `CanFree` reads Hand of Freedom's own cooldown, silence and cost
  (`HandOfFreedomReady`), not the global cooldown; the cast still waits for
  it. It serves the kiter's and the carriers' freers.
- `AssignSlots` (`RotfaceStands.cpp`): the go-home rule on every difficulty.
- `GetRfCarrierWalk` (`RotfaceCarriers.cpp`) walks to `CarrierSpot`: the kite
  ring point nearest the ooze spot in 10-degree steps up to 60 clear of the
  spray and hazards, the first carrier's 12.5 yd from all but the kiter; of a
  step's two sides the one nearer the kiter, so two carriers meet (review),
  the first carrier's the one nearer itself. `FirstCarrierAway`
  (`RotfaceCures.cpp`) cures a bot first carrier 30 yd or more from his spawn
  with no one but the kiter within 11 yd (`IsFirstCarrier` shared by both).

**Next window should show:** `--guide` `sacrifice` 90%+ of explosions;
`first cure` 90%+ of first infections; 25N `healers out` 25 of 30 or more;
`carrier freedom` 70%+ where it has cases; `merge`, the other lines and 25H
clean (A 5, B 9, C 4) no worse; 25N all clean.
