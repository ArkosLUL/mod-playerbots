# Polish log: Rotface (25N, 25H)

Trace slug `rotface`, raids `iccn` (25n) and `icch` (25h), DC scenario
`icc-rotface`: the lower spire set done (Marrowgar, Deathwhisper, Gunship,
Saurfang), dropped north of his door at (4445.7, 3095, 360.39); DC engages him
on the main tank; Precious is left alive; the ICC zone buff is off. Comps: 25 2
tanks, 4 healers; 10 2 tanks, 2 healers. Tanks: A prot paladin holds, blood
DK kites; B prot warrior holds, bear kites; C prot paladin holds, bear kites.
Reader `tools/botobs/bosses/rotface.py` (`--summary` is `--births` and
`--vilegas`; `--grabs` judges r3, `--tanks` r4), tests in
`tools/botobs/tests/test_rotface.py`. Mechanics and decisions:
`docs/raids/icecrown-citadel/rotface.md`. Older rounds:
`history/rotface.md`.

## State

**Fight model.** The main tank holds him at his spawn; the kiter (the other
tank) waits at the ooze spot, picks up each Big Ooze and kites it on the 36 yd
ring. Mutated Infection every 14 s (6 s by 6:00) puts a Little Ooze on its
victim once cured; it never lands on his victim, so a tank who lost him can
get it. Carriers walk to the Big Ooze and are cured there, and two Little
Oozes merging make a new Big Ooze. That ooze is born on one of the two
carriers and swings at once at the nearest player, 37-50k at 25H: usually the
carrier just cured. A flood every 25 s covers a quadrant, 4-5 of the 13 outer
slots. A Big Ooze at 5 stacks explodes: every player and pet is marked, and
everyone dodges off the marks and waits until the last lands, 6-12 s. 25H adds
Vile Gas every ~20 s: Putricide picks among players more than 14.5 yd from
Rotface while 8 stand there, else anyone; the hit set (8 yd round the victim)
is fixed at the cast and lands 3-4 s later; gas and its carriers' pulses
confuse, and a confused main tank loses his hold, so he swings 46-51k at the
next on threat. He follows his victim, so a tank who walks off drags him and
leaves the melee pile in a cast's reach. What kills 25H raids on `98994c87b`:
a new Big Ooze's opening swing, mostly the first after an explosion; casts
whose victim stands inside his pick range, when a flood and a Big Ooze push
healers and ranged onto inner slots and the stack; his melee at the pull and
on confused tanks; rarely the main tank kiting a whole pull after an opening
threat flicker. At 25N the opening swing.

**Compositions on `98994c87b`** (10 pulls per design): 25N clean A 10, B 10,
C 10, all kills: meets the done rule. 25H clean A 10, B 7, C 9; 1 wipe (C), 108
deaths: A 22, B 35, C 51 (`0f8518b8e`: A 9, B 2, C 7, 3 wipes, 254).

**Open failures, ranked** (25H deaths over 30 pulls on `98994c87b`):

1. A new Big Ooze's opening swing, 44 (A 13, B 11, C 20): the pull's first
   birth 8, the first after an explosion 27, a stray merge beside a live Big
   Ooze 9; 25N 27. Shields (r2) answer it in part; no stand does.
2. Vile Gas victims inside his pick range: 4 casts, 22 deaths (icch2 5:07,
   icch9 2:06 and 6:27, icch6 3:06), 5-6 healers and ranged on inner slots at
   each. Outer-ring capacity: Q1 below. Victim beyond but the pile in reach:
   icch26 2:07 (melee `in` dodge found no spot under marks, 3), icch2 0:55
   (he walked to his tank, 2).
3. His melee 24: the pull's first 13 s (DC engages from 27 yd, 8 pulls),
   confused tanks, 9 in icch9's wipe. Generic, not picked.
4. The main tank kiting after an opening flicker onto the assist tank: icch2.
   Fix in r4.
5. icch17 4:14: the bear kiter died under two Big Oozes. Not examined.

**Fixes in place:**

- r1: heroic outer-slot holders keep out of his pick range in dodges (`out`)
  and slot walks. Holds, partial (`fbd076c73`).
- r2: heroic healers and ranged return to their own ring once it has room;
  healers own the outer ring at 3+ healers. Holds on `0f8518b8e`: short casts
  outside explosions 72 to 25, deaths after them 80 to 24.
- r2: heroic melee and his tank dodge inside his pick range (`in`). Holds:
  melee beyond it 2 s after the marks 393/791 to 89/814 (`0f8518b8e`), 87/798
  (`98994c87b`).
- r2: the two players of a merge that makes a new Big Ooze shield first
  (`rf.shield`). Holds, partial: opening-swing deaths 25H 116 to 61 to 44.
- r3: no debuffs on other attackers and no snare-target Taunt, Heroic Throw or
  Shockwave while he is live (`icc rotface ooze grabs`). Holds on
  `98994c87b`: Big Oozes on the kiter 25H A 98%, B 90%, C 89% (93, 77, 75),
  his tank 12 s in B (395), no DoT or Taunt on them.
- r4: the main tank hands the kite duty back once the other tank is free and
  no ooze is on him (`ElectKiter`). Pending.

**Tried and rejected:**

- Stepping out of the gas after the cast: the hit set is fixed at the cast;
  321 of 327 players within 8 yd of the victim at the cast were hit, almost
  none beyond.
- Any stand against the opening swing: the Big Ooze is born on a carrier, so
  a carrier is 0-2 yd from it whatever the kiter does (kiter 2-16 yd off on
  icch5's five births).

**User answers in force:** the ICC decisions in `icc-test-runs.PLAN.md`: zone
buff off; two tanks for every boss, no third; four healers at 25 unless a fifth
is shown necessary; the loop runs without asking; 16, the two players of a
merge that makes a new Big Ooze take a physical immunity (own, else a paladin
bot's Hand of Protection, else none); 17, heroic healers to the outer ring
while early Vile Gas still lands on melee or tanks. Done call: 8 of 10 clean
per roster design at 25N and at 25H, then the 10N and 10H checks; 25N met on
`e01f91cf8`, `fbd076c73`, `0f8518b8e` and `98994c87b`, 25H not.

**Open questions:**

- Q1 (r4), heroic overflow beyond his pick range. At 25, 14 healers and
  ranged share 13 outer slots (21.5 yd); a flood takes 4-5 and a Big Ooze
  within 11.75 yd 1-3 more, so 5-6 stand on inner slots (12 yd) or the stack
  (8 yd), inside his 14.5 yd pick range. With fewer than 8 beyond it the cast
  picks anyone, and on the melee pile it hits 10-12 and confuses his tank: 22
  deaths in 4 casts on `98994c87b`, the C wipe's opener among them. Choice:
  (a) keep the rings; (b) on heroic an overflow healer or ranged takes a spot
  just past his pick range (about 16.5 yd), clear of hazards, in the widest
  gap between the others, instead of an inner slot or the stack; a gas there
  can catch one outer neighbour 6-7 yd off, against 10 on the pile; (c) a
  fixed third ring at 16.5 yd, which can't keep 9.5 yd from the outer slots.
  Recommended: (b).

## Round 4 (build `98994c87b`)

Read: `w132-rotface-25n-job9.md`, `w132-rotface-25h-job10.md`; the 30 25H
(`631_261`-`631_300`) and 30 25N (`631_226`-`631_271`) traces by scratch
scans: gas casts by where the victim stood and the slots held, Rotface's
target over time and each switch off a tank, births by kind, the kite duty
against the tank he opened on (every Rotface trace on disk); `--grabs`,
`--bursts`, `--births`, `--vilegas` on all 30 25H; postmortem of icch2
`631_279`, icch17 `631_278`, icch26 `631_269`, icch9 `631_283`.

Deaths by mechanic (report): 25N Big Ooze melee 30, explosion 6, his melee 3.
25H Big Ooze melee 51 (44 opening swings), his melee 24, Vile Gas 21,
explosion 5, Mutated Infection 3, Radiating Ooze 3. By composition: A 22
(opening 13, his melee 5); B 35 (Big Ooze 14, 11 of them opening; gas 11; his
melee 6); C 51 (icch9's wipe 30; opening 20, his melee 13, gas 9). B's three
unclean pulls: icch2 kill 12 (gas 0:55 and 5:07, his melee 2), icch26 kill 8
(gas under marks 3, two late births), icch17 kill 6 (his melee at 0:01 and
0:06, the bear kiter dead under two Big Oozes at 4:14, a birth at 4:40).

**Verdict on r3**, by its target: holds in every composition. `--grabs` Big
Oozes on the kiter 25H A 97.6%, B 90.3%, C 89.3%, 25N 97.9, 97.2, 97.1%; his
tank 25H B 12 s, C 90 s; no DoT, Taunt, Heroic Throw or Shockwave on them
(left: Starfall A 500, B 556; healers' Shoot and Judgement). Later Big Ooze
melee B 20 to 3, C 15 to 4; Radiating Ooze B 10 to 0; his melee in B 49 to
6; no B wipe.

**Picked: the main tank kiting after an opening threat flicker** (B's worst
pull). Not the top count, but the top B failure that is a bug: the opening
swing is the known gap with shields in place, and the gas victims inside his
pick range are a capacity limit of the rings (Q1).

icch2 `631_279`: he opens on the warrior Ichcaa (0:00.242), flicks to a healer
(0:00.973) and to the bear Ichcab (0:02.246, Feral Charge and Faerie Fire).
`RefreshDuties` (`RotfaceTick.cpp:166-172`) makes the bear the holder, and
`ElectKiter` (`RotfaceKite.cpp:179-199`) skips the holder, so the kite duty
goes to the warrior at 0:02.043 and is kept: a kept tank always stays
(`return kept && (IsTankPlayer(kept) || !tankFree)`). Generic taunts are
blocked for the kiter, so the flagged main tank never takes him back; the bear
holds him 86.6% of the pull. Its threat loses him to the frost DK 0:17-0:22,
0:25-0:31 and 0:37-0:54; off his victim, the bear gets Mutated Infection at
0:47.172 (the infection skips only his victim), walks 45 yd to the Big Ooze,
Growls him over at 0:54.455, and he walks off the melee pile: the 0:55.759 cast
picks Ichcam at 16.2 yd and hits 10 (2 deaths). Later he takes the warlock
twice (4:57, 5:15). On disk, a whole pull with the opening tank kiting while
the other tank lived: 25H 4 of 123 (deaths 3, 33 wipe, 22, 12), 25N 5 of 124
(1-4); every one has him leave the assist tank for a damage dealer within
seconds (icch2 0:04.239, iccn17 0:20.547).

Classified a bug: the duty ranks an assist tank first, and the damage dealer
kiter already yields once a tank other than the main tank is free.

**Fix** (`RotfaceKite.cpp`, every difficulty, 10 and 25): `ElectKiter` lets a
kept main tank yield the duty, like a damage dealer, once a tank other than
the main tank is free, unless a Big Ooze is on him (`Towing`). Once off the
duty, the flagged main tank's own lose-aggro taunt takes Rotface back. Reader:
`--tanks` (his time by target, the tank he opened on and its kite time while
another tank lived, his spans past 10 s on anyone but a tank), tests. Shared
code: none.

Not picked: Q1; melee `in` dodges finding no spot under marks (icch26 2:02:
5 of 9 melee `tight`, `move` or `cross`, inner-ring marks covering the band
inside his pick range); stray merges after an emergency cure under 35% beside
a second carrier (icch5 4:28).

**Next window should show:** `--tanks` no pull where the tank he opened on
kites while the other tank lives (a flick onto the assist tank hands the duty
back at the next span on someone else); 25H B 8 or more clean; A, C and 25N at
least as on `98994c87b`.
