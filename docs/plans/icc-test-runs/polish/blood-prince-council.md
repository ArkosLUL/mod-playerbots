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
C: bear druid). 25H from r4 (decision 18): the main tank Valanar, the second
tank Taldaram at his own spot 13.5 yd west, a warlock stand-in Keleseth and
his nuclei. What kills raids: once a tank dies or is thrown off his spot, the
princes walk into the raid and their melee (25N 15-31k a swing, 25H 25-43k)
takes it apart. Half the healers sit within 36 yd of each tank spot, the rest
44-62 yd off; a Kinetic Bomb landing throws the tanks within 50 yd 34-36 yd,
out of every healer's reach, and the thrown tank walks back under his princes
on HoTs alone. Keleseth's empowered Shadow Lance (25N 85-90k raw) every 2.4 s
in his phase needs his owner holding nuclei nobody else touches. 25H adds
Shadow Prison, heavier Inferno Flames, and Valanar's and Taldaram's swings
landing within 0.3 s for up to 78k against a 50-62k tank. Every damaging hit
lifts a bomb; a pet or bot following one up reaches the gallery's Darkfallen
or the Blood-Queen (z 402), whose engage teleports the raid out.

**Compositions on `d98c29b4a`** (10 pulls per design): 25N clean A 8, B 5,
C 10; the five B pulls not clean all wiped (iccn5, 14, 20, 26, 29), no reset;
25H 0 of 30, no kill.

**Open failures, ranked** (deaths across the 60 pulls):

1. Prince melee, 623 (25N 122, 25H 501). 25H: the double swing killed the
   tank holding both 18 times on 14 of 30 pulls, 7 by 0:15 (`--swings`): r4.
   25N: the Valanar and Taldaram tank died on 9 pulls (A 2, B 6, C 1), 6
   within 6.5 s of a landing throw (Q2); B's tanks holding both also take
   killing double swings (4 in 3 pulls; none at A or C).
2. Shadow Prison 153 (25H, 29 of 30 pulls), mostly after the tanks fell.
3. Empowered Shadow Lance 138 (25N 34, 25H 104): owner at median 3 stacks
   (25H 2); thefts not read since r2 (Felguards most).
4. Flames 99 (25N 19, 25H 80): an Inferno victim tank cannot walk off, so the
   explosion lands on the melee round it.
5. Kinetic Bomb 29 (25H 24): 2.4 landings a 25N pull, 3.0 at 25H, a third
   with the duty bot out of reach as its window opened.
6. Shadow Lance 44 (25H 39).

**Fixes in place:**

- r1: Keleseth's owner grabs nuclei by a damaging spell, not a taunt. Failed
  alone on `6fb528b18`; with r2, median 3 stacks at 25N on `3a80eba9f`.
- r2: hands off (nucleus the owner's, bomb its shooter's and duty pet's in
  the window), owner's room box pick, Starfall and non-tank Death and Decay
  blocked. Verdict on `3a80eba9f`: held for climb (no teleport or reset) and
  ESL (25N B 82→23, C 76→23); thefts not down; bombs landed twice as often.
- r3: bomb height over its own target, in-reach shooter first, walk into
  reach before the window, DoTs on attackers and Blade Flurry held. Verdict
  on `d98c29b4a`: held at 25N (landings 4.0→2.4 a pull, thrown 146→73, out
  of reach 66→25; Valanar and Taldaram tank dead on 9 pulls, r3 counted 17
  deaths), flat at 25H
  (3.0 a pull; out of reach 56→32, thrown 61→51); no warlock or rogue killed
  by a prince in the first minute.
- r4: heroic split (decision 18): two bot tanks on heroic hold Valanar and
  Taldaram one each, the stand-in Keleseth. Pending.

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
two tanks with a warlock on Keleseth, normal keeps one tank on both (closes
r3's Q1). Done call: 8 of 10 clean per roster design at 25N and 25H, then the
10N and 10H checks; not reached.

**Open questions:**

- Q2 (r4): should healers reach a thrown Valanar and Taldaram tank? Healers
  never move: half sit within 36 yd of his spot, the rest 44-62 yd off. A
  landing bomb throws him 34-36 yd, out of every healer's 40 yd reach, and he
  walks back under both princes on HoTs alone. All five 25N B wipes on
  `d98c29b4a` started so, the warrior dead 5-6 s after the throw. Either keep
  the healers put (fewer landings stays the only lever; r3 halved them and B
  still wiped 5 times), or let the healers dealt to his spot walk to 36 yd of
  an owner more than 20 yd off his spot, and back once he returns.
  Recommended: the walk, since it lasts only the few seconds he is off his
  spot and leaves the vortex spread alone otherwise.

## Round 4 (build `d98c29b4a`)

Read: `w129-blood-prince-council-25n-job3.md`, `w129-…-25h-job4.md`; all 60
traces `631_<instance>_blood-prince-council_17966…` by `--landings`,
`--swings` and `--tanks` (both new this round) and scratch scans of tank
deaths and early prince kills; healer distances around the throws on
`631_69`, `631_64`, `631_71`, `631_61`, `631_118`.

Deaths: 25N Taldaram melee 70 (9/30 pulls, median first 1:46), Valanar melee
52, ESL 34, Flames 19, Kinetic Bomb 5, Shadow Lance 5, Sparks 1, Empowered
Shock Vortex 1; wipes iccn5, 14, 20, 26, 29 (all B). 25H Taldaram melee 288,
Valanar melee 213, Shadow Prison 153, ESL 104, Flames 80, Shadow Lance 39,
Kinetic Bomb 24, Shock Vortex 10, Empowered Shock Vortex 9, Sparks 5,
Empowered Flare 4; no kill.

**r3 verdict, per design** (`--landings`: landings / out of reach as the
window opened / tanks thrown): 25N A 22/8/29, B 35/11/29, C 14/6/15, total
71/25/73 against 121/66/146 on `3a80eba9f`. 25H A 28/9/16, B 29/9/15, C
32/14/20, total 89/32/51 against 89/56/61, over longer pulls (median 2:58
against 2:25). The Valanar and Taldaram tank died at 25N on 9 pulls (r3
counted 17 deaths), 6 within 6.5 s of a throw (5 of them B). In-reach
landings remain:
`631_64` 1:25.651, hunter Icofau at 33 yd after its walk, Auto Shot cast
+0.6 s, its first shot on the ranged timer at +2.6 s, too late; bombs carry
no `dmg` rows, so a hit on one can't be read. Second fix: no warlock or rogue
killed by a prince in the first minute at 25N or 25H; the only early prince
kills are healers at 0:05-0:08 to Taldaram (healing threat), 1 at 25N and 5
at 25H. Verdict: held at 25N, flat at 25H.

**Picked: prince melee (623).** 25H, `--swings` (new): Valanar's and
Taldaram's melee within 0.3 s killed the tank holding both 18 times on 14 of
30 pulls (A 3, B 6, C 5), 7 by 0:15. `631_88` (icch17) 0:02.437 42.9k +
35.6k against a 58.6k pool; `631_62` (icch10) 0:06.911 65.0k against 58.4k;
`631_79` (icch28) 0:03.086 60.8k against 58.2k. Healers then hold Taldaram
(`--tanks` on `631_88`: on healers 43% of the pull). Over all 25H pulls the
princes sat on their owners 73-79% of the time (25N 92-95%). Root cause: the
plan, one tank on both at heroic; decision 18 answers r3's Q1.

25N, the throws: `631_69` Icnoaa (B warrior) thrown 36 yd at 1:36.8, healers
36/36/47/59 yd off before, 80-108 after; he walked back taking 26.9k + 21.7k,
got Lay on Hands, then 27.7k + 30.6k at 1:41.65 against 61.0k, dead. The same
on `631_64`, `631_71`, `631_61`, `631_118` (healers 41-95 yd after the
throw): a plan change, Q2.

**Fix** (decision 18): `AssignTanks` (`BloodPrincesTanks.cpp`) takes the
difficulty. Two bot tanks on heroic: the first holds Valanar, the second
Taldaram, and Keleseth goes to the stand-in (`PickStandIn`: warlock, else DK
or paladin DPS, else ranged DPS) when no other tank is in the raid, the rule
one bot tank already had. The rest existed for three tanks and the one-tank
stand-in: Taldaram's own spot (node 1 off the lattice, healers covering it),
the recovery taunt, the stand-in's nucleus picks, threat dump block and
`icc.personal`. A tank death falls back to one tank on both, the same
stand-in kept. A human tank takes what the bots leave: beside one bot tank
on heroic, Taldaram (the bot holds Valanar alone, the stand-in Keleseth;
review fix, r4 first held both on the bot); as a third tank, Keleseth (no
stand-in). Normal unchanged. Reader: `--swings` (in `--summary`, which stays at 1.9 KB on
`631_101`) and `--tanks` each prince's time on its owner, with tests. Same
code at 10/25 heroic, with or without a player. Shared code: none.

**Next window should show:** 25H `--swings` no killing pair while both tanks
live; `--tanks` Valanar and Taldaram on their owners well above 73-79% and
Keleseth on the warlock from the first seconds; fewer prince melee deaths and
later first deaths at 25H; the warlock's lances by `--lances` (a 25H warlock
has about 28k health; no class taunt, so it takes Keleseth by damage turned
into threat); 25N unchanged.
