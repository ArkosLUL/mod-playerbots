# Polish log: Blood Prince Council (25N, 25H)

Trace slug `blood-prince-council`, raids `iccn` (25n) and `icch` (25h), DC
scenario `icc-blood-prince-council`: no boss set done (the council checks none),
dropped at (4590, 2769, 361.16); the intro starts at 100 yd and the princes
stand up about 15 s later, then DC engages an attackable prince on the main
tank, which pulls all three (confirmed on the first pulls); the room's
Darkfallen despawned, the gallery's (z 384.7) not; the ICC zone buff is off.
Comps: 25 2 tanks, 4 healers; 10 2 tanks, 2 healers. Reader
`tools/botobs/bosses/blood_prince_council.py` (`--summary` is `--swings`,
`--lances`, `--climb` and `--landings`), tests in
`tools/botobs/tests/test_blood_prince_council.py`.
Mechanics and decisions: `docs/raids/icecrown-citadel/blood-prince-council.md`.
Older rounds: `polish/history/blood-prince-council.md`.

## State

**Fight model.** The Invocation sits on Valanar 0:00-0:45, then moves every
46 s to Keleseth or Taldaram at random, the other, Valanar again. Only the
empowered prince takes damage; damage on the others becomes threat, so a DoT
or cleave on one turns him on its caster. 25N roster: the main tank holds
Valanar and Taldaram at his spot, the second tank Keleseth (A: blood DK, B and
C: bear druid). 25H (decision 18): the main tank Valanar, the second tank
Taldaram at his own spot 13.5 yd west, a warlock stand-in (26-31k health)
Keleseth and his nuclei. What kills raids: at 25H the stand-in dies before or
at Keleseth's first phase (0:46 when he is first), then his Empowered Shadow
Lance (95-100k raw, 65% kept per Shadow Resonance stack, every 2.4 s) turns on
healers by healing threat and one-shots each; a nucleus spawns every 10-15 s,
35-60 yd from him, and a held one lives about 40 s, so an owner holds at most
3 at his first phase. Heroic Shadow Prison ticks only on a moving player and
grows each moving second (4-15k on the stand-in), gone after 10 s still. At
25N, once a tank dies or is thrown off his spot, the princes walk into the
raid and their melee takes it apart; a Kinetic Bomb landing throws the tanks
within 50 yd 34-36 yd, out of healer reach. Every damaging hit lifts a bomb; a
pet or bot following one up reaches the gallery's Darkfallen or the
Blood-Queen (z 402), whose engage teleports the raid out.

**Compositions on `4f95646ef`** (10 pulls per design): 25N clean A 8, B 8,
C 10 (meets the done rule; not clean iccn16, iccn19 wipe, iccn8, iccn11);
25H 0 of 30, no kill, wipes at 1:13-4:29.

**Open failures, ranked** (deaths across the 60 pulls on `4f95646ef`):

1. Empowered Shadow Lance 398 (25N 23, 25H 375 on 30 of 30): the first 25H
   stand-in died on every pull, 11 to plain lances (0:20-0:50), 10 to Shadow
   Prison (0:31-1:15), 9 to the first empowered lance (0:48-0:57); then 303
   of 413 empowered lances landed on others. r5 fixes its walk loop; its
   health against the lance is Q3.
2. Prince melee 225 (25N 32, 25H 193), at 25H after the Keleseth chain.
3. Shadow Prison 176 (25H, 30 of 30 pulls).
4. Shadow Lance 75 (25H 73), mostly the stand-in before his phase.
5. Flames 64 (25N 26 on 3 pulls, 25H 38): an Inferno victim tank cannot
   walk off, so the explosion lands on the melee round it.
6. Kinetic Bomb 51 (25H): 2.3 landings a 25N pull, 3.4 at 25H, 20 and 57
   with the duty bot out of reach as its window opened.

**Fixes in place:**

- r1: Keleseth's owner grabs nuclei by a damaging spell, not a taunt. Failed
  alone on `6fb528b18`; with r2, median 3 stacks at 25N on `3a80eba9f`.
- r2: hands off (nucleus the owner's, bomb its shooter's and duty pet's in
  the window), owner's room box pick, Starfall and non-tank Death and Decay
  blocked. Verdict on `3a80eba9f`: held for climb and ESL (25N B 82→23,
  C 76→23); thefts not down; bombs landed twice as often.
- r3: bomb height over its own target, in-reach shooter first, walk into
  reach before the window, DoTs on attackers and Blade Flurry held. Verdict
  on `d98c29b4a`: held at 25N (landings 4.0→2.4 a pull), flat at 25H.
- r4: heroic split (decision 18). Verdict on `4f95646ef`: held at 25H A, B,
  C: one killing double swing in 30 pulls (A) against 18 on 14; Valanar and
  Taldaram on their owners median 90% and 90% (A 90/89, B 90/86, C 90/90)
  against 73-79%; 25H prince melee 501→193.
- r5: a stand-in with a nucleus in reach neither walks to it nor back to its
  spot until its hit lands; decision 23 healer walk on normal. Pending.

**Tried and rejected:**

- Taunting nuclei (pre-r1): a taunt lends one for 3 s, then it drifts to a
  healer.
- Holding Keleseth's tank's area damage (r2 review): a held nucleus loses
  about 2.5% health a second whoever holds it (bear, DK, warlock stand-in,
  thief) against 1% untouched, and no Swipe ever landed on one, so it only
  cost the tank threat.

**User answers in force:** the ICC decisions in `icc-test-runs.PLAN.md`: zone
buff off; 7, two tanks for every boss, no third; 8, four healers at 25 unless
a fifth is shown necessary; 18, heroic splits Valanar and Taldaram over the
two tanks with a warlock on Keleseth, normal keeps one tank on both; 23, on
normal, while that tank is over 20 yd off his spot, the healers at his spot
walk to within 36 yd of him (closes r4's Q2). Done call: 8 of 10 clean per
roster design at 25N and 25H, then the 10N and 10H checks; 25N met it on
`4f95646ef`, 25H not.

**Open questions:**

- Q3 (r5): on heroic, should a DK DPS bot stand in for Keleseth ahead of a
  warlock (decision 18 names the warlock)? The stand-in holds at most 3
  nuclei at his first phase, and his empowered lance keeps 65% of 95-100k a
  stack: 63k at one, 41k at two, 27k at three before resists. On
  `4f95646ef` it killed every warlock (26-31k) that reached his phase, at
  1-3 stacks, and with no taunt the next warlock can't take him back off
  the healers he then kills. A DK DPS bot has 34-36k health, Anti-Magic
  Shell for two lances, and Dark Command to take him back. Recommended: yes,
  DK DPS, then paladin DPS, then warlock.

## Round 5 (build `4f95646ef`)

Read: `w131-blood-prince-council-25n-job1.md`, `w131-…-25h-job2.md`; all 60
traces `631_<1-60>_blood-prince-council_17966665…/66…` by `--tanks`,
`--swings`, `--lances`, `--landings` and the new `--offspot`; scratch scans
of the first 25H stand-in's fate, walks and Shadow Prison, and of nucleus
spawn distances; `631_33`, `631_35`, `631_38`, `631_40`, `631_32` row by row.

Deaths: 25N Flames 26 (3 pulls), ESL 23, Valanar melee 18, Taldaram melee
14, Shadow Lance 2, Empowered Shock Vortex 2; wipe iccn19 (A). 25H ESL 375
(median first 0:50), Shadow Prison 176, Taldaram melee 105, Valanar melee
88, Shadow Lance 73, Kinetic Bomb 51, Flames 38, Shock Vortex 13, Sparks 9,
Empowered Flare 7, Empowered Shock Vortex 1, Divine Sacrifice 1; no kill.

**r4 verdict** (heroic split), per design over `--swings` and `--tanks`:
held at A, B and C. One killing double swing in 30 pulls (`631_54`, icch19,
A) against 18 on 14 pulls; Valanar and Taldaram on their owners median
A 90/89%, B 90/86%, C 90/90% against 73-79%. The 25H prince melee left
(193) mostly follows the Keleseth chain. 25N unchanged by r4 (normal code
untouched): clean A 8, B 8, C 10, melee 122→32.

**Picked: 25H Empowered Shadow Lance (375).** The first stand-in, a warlock
every pull, died before or at Keleseth's first phase on all 30: 11 to plain
lances, 10 to Shadow Prison, 9 to the first empowered lance (1-3 stacks:
`631_32` 0:52.479 49.1k + 12.3k resisted at 1 stack; `631_35` 0:49.500
28.9k + 3.8k absorbed + 8.2k resisted at 2, from full). Keleseth then sat
on healers (on his owner median 45%), 303 of 413 empowered lances on others.

Root cause, the walk loop: before 0:46 the first stand-in moved 11-33 s
and switched between `icc bpc nucleus` and `icc bpc stand` walks up to 63
times (`631_47`; `631_38` 59), Shadow Prison ticks peaking 4-15k. A nucleus
28-30 yd off is both in `NucleusGrab` reach (3D 30 yd) and past
`NucleusToWalkTo`'s 28 yd (`BloodPrincesNuclei.cpp`), and once the walk ends
`GetBpcStandWalk` (`BloodPrincesStands.cpp`) takes it back to its spot
before its Shadow Bolt lands: `631_38` 0:15.2-0:19.2 `bpc.nucleus` `hit 0`
and `walk` alternate every 0.14 s, moves to (4657.14, 2791.31) and back to
(4655, 2789.5). `631_33` Ichbak walked 41 yd to a nucleus at Valanar's
spot at 0:15; its prison ticks grew 756→14.7k and an 11.8k tick killed it
at 0:43.985. Nuclei before 0:46 spawned 13-71 yd from Keleseth's spot
(median 45, 17 of 89 within 30). A bug: the strategy means one walk out,
one hit, one walk back. The lance's damage against a 26-31k warlock at 3
stacks or fewer is the plan: Q3.

**Fix 1:** `InGrabReach` (30 yd and sight): `NucleusToWalkTo` walks a
non-spell owner (a stand-in) only to a nucleus out of it, and
`GetBpcStandWalk` skips a tank stand while `NucleusGrab` has one in reach.
Tanks grab by spell and keep their path, so 25N's Keleseth tank is
unchanged (it loops too: `631_9` 72 switches, 146 s moving of 311, no
prison at normal; left alone, as 25N meets the done rule).

**Fix 2 (decision 23):** `PairTankReach` (`BloodPrincesStands.cpp`): on
normal, once the tank holding Valanar and Taldaram has stood within 20 yd
of Valanar's spot (`pairTankSettled`), while he is over 20 yd off it, a
healer whose node reaches that spot within 36 yd and him not takes a node
stand 34 yd from him on the line to its node (floor from `GetMapHeight`),
re-aimed past 2 yd, never in a scatter or into a vortex; back to its node
once he is within 20 yd. Baseline (`--offspot`, 25N): 71 spans over 20 yd,
24 with no healer within 38 yd for a while, 74 s in all; he died in 7, 5
of those.

Reader: `--offspot` (new) and the owner walk line in `--nucleus` (walks,
flips, time moving, prison peak), with tests; not in `--summary`. Same code
at 10/25 and with or without a player: a human tank takes what the bots
leave, Keleseth at normal, so the pair's tank is a bot. Shared code: none.

**Next window should show:** 25H `--nucleus` the stand-in's flips near 0,
far less moving before 0:46 and prison peaks well under 4-15k; fewer first
stand-in deaths to Shadow Prison (10) and plain lances (11) before his
phase; `--lances` the owner at 2-3 stacks at his first phase. The first
empowered lance may still kill it (Q3). 25N: `--offspot` far fewer spans
with time alone than 24 of 71 and under 74 s, fewer tank deaths in them
(7), and clean A 8, B 8, C 10 kept.
