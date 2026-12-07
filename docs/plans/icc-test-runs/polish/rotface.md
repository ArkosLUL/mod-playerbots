# Polish log: Rotface (25N, 25H)

Trace slug `rotface`, raids `iccn` (25n) and `icch` (25h), DC scenario
`icc-rotface`: the lower spire set done (Marrowgar, Deathwhisper, Gunship,
Saurfang), dropped north of his door at (4445.7, 3095, 360.39); DC engages him
on the main tank; Precious is left alive; the ICC zone buff is off. Comps: 25 2
tanks, 4 healers; 10 2 tanks, 2 healers. Tanks: A prot paladin holds, blood
DK kites; B prot warrior holds, bear kites; C prot paladin holds, bear kites.
Reader `tools/botobs/bosses/rotface.py` (`--summary` is `--births`,
`--kiterdeaths` and `--vilegas`; `--grabs` judges r3, `--tanks` r4,
`--kiterdeaths` and `--spread` r5), tests in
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
carrier just cured. A Big Ooze moves 4 yd/s, so a kiter that stops for a few
seconds is caught. A flood every 25 s covers a quadrant, 4-5 of the 13 outer
slots. A Big Ooze at 5 stacks explodes: every player and pet is marked, and
everyone dodges off the marks and waits until the last lands, 6-12 s. 25H adds
Vile Gas every ~20 s: Putricide picks among players more than 14.5 yd from
Rotface while 8 stand there, else anyone; the hit set (8 yd round the victim)
is fixed at the cast and lands 3-4 s later; gas and its carriers' pulses
confuse, and a confused main tank loses his hold, so he swings 46-51k at the
next on threat. What kills 25H raids on `6e1e78f04`: his melee (at the pull,
on confused tanks, and on the raid once kiters die); a new Big Ooze's opening
swing; the tank kiter caught by the ooze it kites, which starts a chain of
kiter deaths and opened both wipes; casts whose victim stands inside his pick
range, landing on the melee pile or the stack. At 25N the opening swing.

**Compositions on `6e1e78f04`** (10 pulls per design): 25N clean A 10, B 10,
C 10, all kills, 28 deaths (A 5, B 13, C 10): meets the done rule. 25H clean
A 7, B 7, C 6; 2 wipes (B icch20, C icch15), 186 deaths: A 40, B 66, C 80
(`98994c87b`: A 10, B 7, C 9, 1 wipe, 108).

**Open failures, ranked** (25H deaths over 30 pulls on `6e1e78f04`):

1. His melee 53 (A 11, B 25, C 17): the pull's first seconds (DC engages from
   27 yd), confused tanks, and the raid after the kiters die (both wipes).
   Generic, not picked.
2. A new Big Ooze's opening swing 50 (A 11, B 19, C 20); 25N 19 (A 5, B 6,
   C 8). Shields (r2) answer it in part; no stand does.
3. The tank kiter caught by the ooze it kites: tank kiter deaths in 6 pulls
   (icch5, icch1, icch20, icch24, icch15, icch9), the ooze it was kiting in 5;
   each starts a chain through the next kiters. Fix in r5.
4. Vile Gas 26 (A 12, B 7, C 7): about 21 after 5 casts that picked the melee
   pile or the stack (icch5, icch1, icch2, icch30, icch25), 6-8 beyond his
   pick range at each; icch20 hit 10 with 12 beyond. Overflow spots (r5,
   decision 36) answer the capacity side.
5. Radiating Ooze 11, explosion 9.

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
  (`rf.shield`). Holds, partial: opening-swing deaths 25H 116 to 61 to 44
  (50 on `6e1e78f04`).
- r3: no debuffs on other attackers and no snare-target Taunt, Heroic Throw or
  Shockwave while he is live (`icc rotface ooze grabs`). Holds on
  `98994c87b`: Big Oozes on the kiter 25H A 98%, B 90%, C 89%.
- r4: the main tank hands the kite duty back once the other tank is free and
  no ooze is on him (`ElectKiter`). Holds on `6e1e78f04`, cost nothing: no
  opening-tank kite past 4.8 s while the other tank lived.
- r5: the kiter kites a Big Ooze on it within 15 yd before a pickup, and a
  kiting kiter's dodges clear its oozes by 11 yd. Pending.
- r5: heroic overflow spots past his pick range (decision 36). Pending.

**Tried and rejected:**

- Stepping out of the gas after the cast: the hit set is fixed at the cast;
  321 of 327 players within 8 yd of the victim at the cast were hit, almost
  none beyond.
- Any stand against the opening swing: the Big Ooze is born on a carrier, so
  a carrier is 0-2 yd from it whatever the kiter does (kiter 2-16 yd off on
  icch5's five births on `0f8518b8e`).

**User answers in force:** the ICC decisions in `icc-test-runs.PLAN.md`: zone
buff off; two tanks for every boss, no third; four healers at 25 unless a fifth
is shown necessary; the loop runs without asking; 16, the two players of a
merge that makes a new Big Ooze take a physical immunity (own, else a paladin
bot's Hand of Protection, else none); 17, heroic healers to the outer ring
while early Vile Gas still lands on melee or tanks; 36, on heroic a healer or
ranged left without an outer spot takes one about 16.5 yd out in the widest
clear gap. Done call: 8 of 10 clean per roster design at 25N and at 25H, then
the 10N and 10H checks; 25N met on `e01f91cf8`, `fbd076c73`, `0f8518b8e`,
`98994c87b` and `6e1e78f04`, 25H not.

**Open questions:** none.

## Round 5 (build `6e1e78f04`)

Read: `w135-rotface-25n-job7.md`, `w135-rotface-25h-job8.md`; the 30 25H
(`631_203`-`631_240`) and 30 25N (`631_177`-`631_222`) traces by scratch
scans: deaths by cause and composition, kiter elections and swaps against the
tank he opened on, each kiter death with the oozes on it and its duty and
dodge rows before, pickups with an ooze already on the kiter, the kiter's
track against its oozes in icch20 `631_225`, icch9 `631_232`, icch24
`631_227`, icch15 `631_224`; `--tanks` and `--vilegas` on all 30 25H.

Deaths by mechanic (report): 25N Big Ooze melee 22 (19 opening swings),
explosion 4, his melee 2; A 5, B 13, C 10. 25H Big Ooze melee 83 (50
opening), his melee 53, Vile Gas 26, Radiating Ooze 11, explosion 9,
Mutated Infection 2. Unclean: A icch1 kill 9, icch10 kill 6, icch25 kill 8;
B icch2 kill 8, icch8 kill 6, icch20 wipe 30; C icch9 kill 15, icch15 wipe
31, icch24 kill 13, icch30 kill 6.

**Verdict on r4**, by its target: holds in A, B and C and cost nothing. Its
yield fired in 3 of 30 25H pulls, all inside the first 12 s, and he went back
to the main tank within 1-2 s; `--tanks` shows no pull where the tank he
opened on kited past 4.8 s while the other tank lived (25N 3.2 s). The drop
from 10/7/9 to 7/7/6 comes from tank kiter deaths (6 pulls, both wipes) and
gas casts on the pile; tank kiter deaths per build run 10 (`0f8518b8e`), 3
(`98994c87b`) and 6 pulls, so that is variance in a standing failure, not r4.
No shared code changed between the two builds.

**Picked: the tank kiter caught by the ooze it kites** (both wipes' opener).
The opening swing is the known gap with shields in place; his melee is
mostly downstream of kiter deaths and gas.

- icch20 `631_225`: the bear Ichvab tows the 0:32 ooze; the 2:13 birth turns
  `rf.bigooze` to `pickup` with flood dodges in between, the 0:32 ooze swings
  from 2:18.97 and kills it at 2:21.05; kiters die in turn to the wipe.
- icch9 `631_232`: Ichjab `pickup` from 2:10.7 for the 2:10.5 birth; the 0:34
  ooze swings from 2:18.7 and kills it at 2:20.75.
- icch15 `631_224`: Ichpab towing the 2:22 ooze dodges `sticky` 3:01-3:03
  beside it; swings from 2:56.65, dead at 3:05.99; the wipe follows.
- icch24 `631_227`: Ichzab's spray dodge at 4:00.8 lands between two oozes;
  dead at 4:06.34.
- Across builds a pull's first tank kiter death came from the ooze it was
  kiting in 5 of 6 such pulls here, 3 of 3 on `98994c87b`, 7 of 10 on
  `0f8518b8e`.

Root cause: `ModeOf` (`RotfaceKite.cpp:229-236`) returns `Pickup` for the
loose ooze `DutyOoze` (`:217`) prefers whatever ooze is on the kiter, so the
pickup walk ends the kite while the towed ooze closes at 4 yd/s; and the
kiter's dodge (`RotfaceHazards.cpp:165-203`) counts no Big Ooze as a hazard,
so a sticky or spray dodge can end beside its own ooze. Classified a bug: the
strategy already kites any Big Ooze on the kiter.

**Fix** (every difficulty, 10 and 25): `ModeOf` kites the nearest Big Ooze on
the kiter (`TowedOozes`) instead of a pickup while that ooze is within
`KiteGo` (15 yd, 9 for a damage dealer kiter carrying a Little Ooze) and it
would kite it, not hold it; the taunt on the loose ooze still fires from
30 yd. A kiting kiter's dodge spots clear every ooze on it by 11 yd plus the
margin, its walk crosses none it stands 11 yd from, and the 32.5 yd keep-out
holds while it kites one. On 25N pickups with such an ooze within 15 yd add up
to 23 s over 30 pulls, so normal barely sees it.

**Decision 36** (`RotfaceStands.cpp`, heroic): a healer or ranged whose own
ring is the outer and finds no usable outer slot takes an overflow spot
(`rf.slot` 21): one of 36 points 17.25 yd round him, within 21.5 yd of the
spawn, at least 16.5 yd from him, clear like a slot, in the widest gap to held
stands (gaps over 9.75 yd alike), then the nearest; kept while it stays so,
left for a free outer slot. Not the lone healer; hunters too. Its holders keep
out of his pick range in dodges and walks like outer-slot holders.

Reader: `--kiterdeaths` (each kiter death: Big Oozes on it, their damage in
the 10 s before, its last duty and dodge rows), in `--summary`; `--spread`
time on overflow spots; tests. Shared code: none.

Not picked: the opening swing (known gap); his melee at the pull (generic).

**Next window should show:** `--kiterdeaths` no tank kiter killed by the ooze
it kites after a `pickup`, `sticky` or `spray` row; at 25H `--spread` time on
overflow spots, fewer `short` casts in `--vilegas` and gas deaths under 26;
no wipe opened by a kiter death; 25H at least A 7, B 7, C 6; 25N as on
`6e1e78f04`.
