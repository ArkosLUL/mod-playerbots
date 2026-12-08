# Polish log: Rotface (25N, 25H)

Trace slug `rotface`, raids `iccn` (25n) and `icch` (25h), DC scenario
`icc-rotface`: the lower spire set done (Marrowgar, Deathwhisper, Gunship,
Saurfang), dropped north of his door at (4445.7, 3095, 360.39); DC engages him
on the main tank; Precious is left alive; the ICC zone buff is off. Comps: 25 2
tanks, 4 healers; 10 2 tanks, 2 healers. Tanks: A prot paladin holds, blood
DK kites; B prot warrior holds, bear kites; C prot paladin holds, bear kites.
Reader `tools/botobs/bosses/rotface.py` (`--summary` is `--births`,
`--kiterdeaths` and `--vilegas`; `--grabs` judges r3, `--tanks` r4,
`--kiterdeaths` and `--spread` r5, `--births` `beside`, `--dodges` `stray` and
carrier dodges r6, `--tanks` `taker` r7), tests in
`tools/botobs/tests/test_rotface.py`. Mechanics and decisions:
`docs/raids/icecrown-citadel/rotface.md`. Older rounds: `history/rotface.md`.

## State

**Fight model.** The main tank holds him at his spawn; the kiter (the other
tank) waits at the ooze spot, picks up each Big Ooze and kites it on the 36 yd
ring. Mutated Infection every 14 s (6 s by 6:00) puts a Little Ooze on its
victim once cured, lapsed or dead; it never lands on his victim, so a tank who
lost him can get it. Carriers walk to the Big Ooze and are cured there, and two
Little Oozes merging make a new Big Ooze. That ooze is born on one of the two
carriers and swings at once at the nearest player, 37-64k at 25H: usually the
carrier just cured. A Little Ooze spawned more than 8 yd from the live Big Ooze
trails its owner (median 7-8 s); one that meets another on the way makes an
extra Big Ooze beside the live one. A Big Ooze moves 4 yd/s, so a kiter that
stops for a few seconds is caught. A flood every 25 s covers a quadrant, 4-5 of
the 13 outer slots. A Big Ooze at 5 stacks explodes: every player and pet is
marked, and everyone dodges off the marks and waits until the last lands, 6-12
s. 25H adds Vile Gas every ~20 s: Putricide picks among players more than 14.5
yd from Rotface while 8 stand there, else anyone; the hit set (8 yd round the
victim) is fixed at the cast and lands 3-4 s later; gas and its carriers'
pulses confuse, and a confused main tank loses his hold, so he swings 46-51k
at the next on threat. What kills 25H raids on `6e62e1cd2`: a new Big Ooze's
opening swing (52 of 163 deaths, 12 from births beside a live one); Vile Gas
25; the kiter caught by its ooze (20 kiter deaths), and after a tank kiter's
death the damage dealer kiters one after another (the one wipe); his melee 22,
11 of them once both tanks were dead; Radiating Ooze 18. At 25N the opening
swing.

**Compositions on `6e62e1cd2`** (10 pulls per design): 25N clean A 10, B 10,
C 10, all kills, 37 deaths (A 12, B 13, C 12): meets the done rule. 25H clean
A 7, B 6, C 9; 1 wipe (B icch11), 163 deaths: A 57, B 74, C 32
(`42a171ef9`: A 5, B 6, C 9, 1 wipe, 170).

**Open failures, ranked** (25H deaths over 30 pulls on `6e62e1cd2`):

1. A new Big Ooze's opening swing 52 (A 20, B 13, C 19); 25N 27. Births beside
   a live Big Ooze 15, 12 lethal (A 5, B 3, C 4), by cause lapse 5, littles 5,
   low cure 4, cure 1; at 25N 6 of 93 births, all lethal (1 of 91 on
   `42a171ef9`): watch. Births with none live: shields (r2) answer them in
   part.
2. Vile Gas 25 (A 14, B 9, C 2; 17 on `42a171ef9`, A 6); casts hitting two or
   more 294 of 477, `short` 5.
3. Kiter deaths 20 (tank 12, damage dealer 8): tank kiters under their own
   ooze after `spray`, `sticky`, `pickup` or `flood` rows; in icch11 the bear
   kiter died with both oozes on it, then three damage dealer kiters in 14 s,
   then the main tank: the wipe.
4. His melee 22 (A 5, B 17, C 0): 11 in icch11 once both tanks were dead, 3 at
   0:01, 7 on confused tanks.
5. Radiating Ooze 18 (A 5, B 10, C 3); explosion 8; Mutated Infection 8.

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
  beside a live Big Ooze 32 to 15, lethal 24 to 12 (A 9 to 5, B 8 to 3, C 7 to
  4; low cure 18 to 4); melee carrier dodges of 15+ yd ending within 12 yd of
  him 61 to 0; Mutated Infection deaths 8 to 8.
- r7: once he has spent 2 s on no tank and the one live tank is a bot, it
  takes him and a DK or paladin damage dealer kites (`rf.taker`, decision
  52). Pending.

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
clear gap; 52, once no tank holds him for 2 s, the other tank takes him and
hands the oozes to a DK or paladin damage dealer. Done call: 8 of 10 clean per
roster design at 25N and at 25H, then the 10N and 10H checks; 25N met on
`e01f91cf8`, `fbd076c73`, `0f8518b8e`, `98994c87b`, `6e1e78f04`, `42a171ef9`
and `6e62e1cd2`, 25H not.

**Open questions:** none.

## Round 7 (build `6e62e1cd2`)

Read: `w142-rotface-25n-job6.md`, `w142-rotface-25h-job7.md`; the 30 25H
(`631_173`-`631_272`) and 30 25N (`631_121`-`631_161`) traces through
`--births`, `--dodges`, `--tanks`, `--kiterdeaths`, `--vilegas` and a scratch
scan of deaths by cause per composition; `postmortem.py` on icch11 and icch25.

Deaths by mechanic (25H): Big Ooze melee 75 (52 opening swings), Vile Gas 25
(15 from carriers' pulses), his melee 22, Radiating Ooze 18, explosion 8,
Mutated Infection 8, Weak Radiating 3, flood 2, Sticky 1, Little Ooze 1. A 57
(opening 20, gas 14, his melee 5, Radiating 5), B 74 (his melee 17, opening
13, Radiating 10, gas 9), C 32 (opening 19). Unclean: A icch19 11, icch22 17,
icch25 12; B icch8 6, icch11 wipe 31, icch17 6, icch29 13; C icch21 8. 25N:
Big Ooze melee 29 (27 opening), explosion 4, his melee 4; all clean.

**Verdict on r6**, by its targets. Births beside a live Big Ooze at 25H 32 to
15, lethal 24 to 12: B (8 to 3) and C (7 to 4) hold, A in part (9 to 5, 6 of
its 8 in icch22). The `low cure` births it aimed at fell 18 to 4, `lapse` 11 to
5; `littles` rose 2 to 5. Misses its "under 10, under 8 lethal" mark. Carrier
dodges of 15+ yd: 13, one ending within 12 yd of him (a healer); melee 2, none
within 12 yd of him (61). `stray` dodges in 27 of 30 pulls. Mutated Infection
deaths 8, unchanged. At 25N births beside a live one 1 to 6 (3 `littles`, 2
`lapse`, 1 `cure`, all 2:47-4:00): one build, no regression call.

**The wipe, icch11** (`631_173`, B): the bear kiter Ichlab died at 4:22.2 with
both Big Oozes on it after `wade`, `pickup` and `flood move 14` rows; the
damage dealer kiters Ichlai 4:22.8, Ichlam 4:30.6 and Ichlan 4:36.0 each died
to one of the two (51-55k in 10 s); the main tank Ichlaa died to his melee at
4:59.9 and, raised, at 5:10.2; he then killed 10 more. Decision 52 could not
act: no tank lived.

**Picked: decision 52** (the prompt's change set): when the main tank dies, the
surviving tank takes him. No case on this build; icch26 on `42a171ef9` (r6) is
the evidence: the main tank died at 3:39, he spent 122.9 s on others, 17
deaths and the wipe. Not picked as a second fix: the opening swing (top, not
small); kiter deaths (20); Vile Gas (A 6 to 14 on one build, no regression
call).

Root cause (code on `6e62e1cd2`): `ElectKiter` (`RotfaceKite.cpp`) excludes
only the tank he hits (`st.holder`), so with the main tank dead the surviving
tank stays the kiter; a kiter's generic taunts are blocked (`icc rotface kiter
taunts`, `RotfaceDefinition.cpp`) and its resolver target is its Big Ooze
(`RotfaceTargets.cpp`), so no bot taunts him.

**Fix** (every difficulty, 10 and 25): `RefreshDuties` (`RotfaceTick.cpp`)
stamps `tankHeldMs` while his victim is a tank, bot or human. `ElectTaker`
(`RotfaceKite.cpp`, `rf.taker`): with exactly one live tank, a bot, after 2 s
off the tanks and with a DK or paladin damage dealer bot alive, that tank is
the taker, kept until another tank lives or it dies. `ElectKiter` skips it, so
the one-tank rule elects a DK, then a paladin damage dealer. Off the kite its
taunts unblock and its target is him, a skull ignored (`RotfaceTargets.cpp`);
the class `lose aggro` taunt fires since he is on a non-tank, and once he is
on it, it is the holder at the tank spot. It gets no cure walk
(`RotfaceCures.cpp`). One live tank only: with two, a main tank confused by
Vile Gas (6 s) taunts him back itself, and naming the kiter would swap the jobs
on every gassed main tank. A raised tank ends the taker; a flagged main tank
then taunts him back and the damage dealer kiter yields to the freed tank.
Shared code: none.

Reader: `--tanks` prints each taker with when he left the tanks and when it
held him; tests.

**Next window should show:** in a pull whose main tank dies while the kiter
lives, a `--tanks` `taker` line holding him within about 5 s of his leaving
the tanks and no span past 10 s on others after it; no `taker` line while both
tanks live; the r6 marks (at 25H under 10 births beside a live Big Ooze, under
8 lethal); 25H at least A 7, B 6, C 9; 25N all clean.
