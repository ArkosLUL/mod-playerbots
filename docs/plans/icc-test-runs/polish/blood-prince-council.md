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
Keleseth and his nuclei. Keleseth casts from 10 yd, so he stops about 13 yd
off his victim; a melee owner fights him only once let go off its spot. His
Empowered Shadow Lance (95-100k raw, 65% kept per Shadow Resonance stack,
every 2.4 s) one-shots any non-owner it turns on: braked bots whose DoTs and
procs pass a slow owner's threat, healers by healing threat once the owner is
gone. At 25H the stand-in dies at or before his first phase (0:46 when he is
first); a nucleus spawns every 10-15 s, 35-60 yd from him, and a held one
lives about 40 s, so an owner holds at most 3 at his first phase. Heroic
Shadow Prison ticks only on a moving player and grows each moving second
(4-15k on the stand-in), gone after 10 s still. At 25N, once a tank dies or is
thrown off his spot, the princes walk into the raid and their melee takes it
apart; a Kinetic Bomb landing throws the tanks within 50 yd 34-36 yd, out of
healer reach. Every damaging hit lifts a bomb; a pet or bot following one up
reaches the gallery's Darkfallen or the Blood-Queen (z 402), whose engage
teleports the raid out. A Ball of Flame chases its victim by threat, which can
pass to a totem or pet.

**Compositions on `a0320f695`** (10 pulls per design; 25H B 7, three pools
kept their pre-fix pull): 25N clean A 7, B 6, C 6, kills 9, 7, 8 (wipes
iccn19 A, iccn5, iccn11, iccn29 B, iccn12, iccn21 C); 25H 0 of 27, no kill,
median 2:49 (2:12 on `4f95646ef`). 25N clean over the four builds up to
`a0320f695`: A 6, 8, 8, 7; B 6, 5, 8, 6; C 7, 10, 10, 6.

**Open failures, ranked** (deaths across the 57 pulls on `a0320f695`):

1. Empowered Shadow Lance 399 (25N 68 on 15 of 30, 25H 331 on 27 of 27).
   Half land on members other than a living owner (25N 34, 25H 171, 129 of
   them braked) after Keleseth flicks to them (`--flicks`: 25N 55, 45
   braked, owner within 5 yd of him 41% of his hold). r6 lets the 25N melee
   owner melee him. At 25H his first empowered lance kills the warlock
   stand-in (17 of 27 first stand-ins): Q3.
2. Prince melee 298 (25N 131 on 12 pulls, 6 of them wipes; 25H 167).
3. Shadow Prison 186 (25H on 26 of 27; the first stand-in only 2).
4. Flames 65 (25N 42 on 6 pulls, 25H 23): an Inferno victim within 15 yd of
   the melee round Valanar's spot takes them with it, a tank victim cannot
   walk off; a ball on a totem (fixed r6).
5. Shadow Lance 54 (25H 49).
6. Kinetic Bomb 51 (25H 50): 3.0 landings a 25N pull (2.4 on `4f95646ef`).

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
  Taldaram on their owners median 90% and 90% against 73-79%; 25H prince
  melee 501→193.
- r5: a stand-in with a nucleus in reach neither walks to it nor back to its
  spot until its hit lands. Verdict on `a0320f695`: held at 25H A, B, C
  (flips before 0:46 13.6→2.6, 9.5→2.3, 6.5→2.2 a pull; first stand-in
  deaths to Shadow Prison 10→2, plain lances 11→5). Decision 23 healer walk
  on normal: flat (spans with no healer in reach 24 of 71→36 of 86, 74→80 s).
- r6: Keleseth's melee owner let go at 15 yd off his spot, not 12, dragged
  back past 19; a ball on a bot's totem or minion chases that bot. Pending.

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
`4f95646ef`, not on `a0320f695`; 25H not.

**Open questions:**

- Q3 (r5, still open): on heroic, should a DK DPS bot stand in for Keleseth
  ahead of a warlock (decision 18 names the warlock)? The stand-in holds at
  most 3 nuclei at his first phase, and his empowered lance keeps 65% of
  95-100k a stack: 63k at one, 41k at two, 27k at three before resists. On
  `a0320f695` the warlock now reaches his phase (Shadow Prison and plain
  lance deaths 21→7) and his first empowered lance kills it on 17 of 27
  pulls; then 171 of 331 lances land on others, 129 on braked bots whose
  DoTs and procs pass a warlock's threat, and with no taunt the next
  warlock can't take him back. A DK DPS bot has 34-36k health, Anti-Magic
  Shell for two lances, Dark Command to take him back, and as a melee owner
  is let go to fight him at his spot like a tank (r6). Recommended: yes, DK
  DPS, then paladin DPS, then warlock.

## Round 6 (build `a0320f695`)

Read: `w134-blood-prince-council-25n-job1.md`, `w134-…-25h-job2.md` (r5 on a
server with core crash fix `d1a1b5463`, nothing else changed); traces
`631_<1-30>_blood-prince-council_17966772…/73…` (25N) and `631_<31-57>_…`
(25H), against `4f95646ef`'s 60, by `--tanks`, `--lances`, `--nucleus`,
`--offspot`, `--balls`, `--landings` and the new `--flicks`; scratch scans of
Keleseth's distance to his spot and his owner, his victim changes against the
brake, lance deaths by victim, the first 25H stand-in's fate and walks;
`631_85_…_1796673657` row by row for the totem ball.

Deaths: 25N Taldaram melee 77, ESL 68 (15 pulls), Valanar melee 54, Flames
42 (6 pulls), Shadow Lance 5, Kinetic Bomb 1, Sparks 1; six wipes. 25H ESL
331, Shadow Prison 186, Taldaram melee 100, Valanar melee 67, Kinetic Bomb
50, Shadow Lance 49, Flames 23, Sparks 10, Empowered Shock Vortex 7, Shock
Vortex 6, Empowered Flare 5, Shadow Resonance 2; no kill.

**What r5 cost at 25N:** nothing traceable to r5. Fix 1 runs only for an
owner that grabs nuclei by damage: `NucleusGrab` returns none for a tank
(`GrabsBySpell`), so 25N's Keleseth tank walks as before; fix 2 moves only
healers. The drop came with Keleseth leaving his owner more in every design:
flicks A 7→16, B 6→19, C 11→20, 12→33 killed, the owner within 5 yd of him
53/48/49%→42/45/36% of his hold. Its cause predates r5 (below), and 25N
clean has moved 5-10 per design over four builds: one build is no trend.

**r5 verdict.** Fix 1 (stand-in walk loop), by the 25H stand-in's walks:
held at A, B and C. Flips between nucleus and stand walks before 0:46
13.6→2.6, 9.5→2.3, 6.5→2.2 a pull; moving 20.1→14.2 s; first stand-in
deaths to Shadow Prison 10→2, plain lances 11→5, so it reaches his phase and
his first empowered lance kills it, 17 of 27 against 9 of 30 (Q3). Shadow
Prison overall 5.9→6.9 a pull, with pulls 37 s longer. Fix 2 (healer walk),
by `--offspot` at 25N: flat. Spans with no healer within 38 yd 24 of 71→36
of 86, 74→80 s alone, tank deaths in them 7→12; by design A 41.5→21.3 s,
B 16.9→21.9, C 15.8→37.0. Landings rose 2.4→3.0 a pull, hence more spans.

**Picked: Empowered Shadow Lance on members other than a living owner (25N
34 of 68, 25H 171 of 331).** At 25N his melee owner seldom melees him.
Keleseth's AI casts from 10 yd (`AttackStartCaster(who, 10.0f)`), so he
stops about 13 yd off his victim (10 yd plus both combat reaches). With his
tank on its spot he stood 12.5-14.5 yd off the spot 84% of the time it
parked there, past `KELESETH_PARKED` (12 yd): `kelesethParked` stayed false,
the tank kept its stand and held him by Faerie Fire and taunts alone, within
5 yd of him 41% of his hold (pull median about 50% with no flick, 23% with
one). The brake holds DPS at 90% of the owner's threat and frees them at
80%, but their DoTs, bleeds and procs keep landing (Ignite, Explosive Shot,
Wandering Plague, Deep Wounds) past the 110% melee pull: 55 flicks in his
phase, 45 onto braked bots, 33 of them killed. A bug: the strategy means a
melee owner fights him at his spot.

**Fix 1:** `KELESETH_PARKED` 12→15 yd, `KELESETH_DRIFTED` 16→19
(`BloodPrincesTick.cpp`): parked 13 yd off, the melee owner is let go, walks
into melee and holds him by its full rotation; dragged back past 19 yd. A
ranged stand-in keeps the spot, so 25H is unchanged while a warlock holds
him. Same at 10 and 25; a human tank holds him as he likes.

**Fix 2 (asked):** a ball whose victim is a bot's totem or minion chases
that bot (`ChasedPlayer` through `GetCharmerOrOwnerPlayerOrPlayerItself`,
`BloodPrincesFlames.cpp`). Taldaram picks a player, but the ball follows
threat: on `631_85` a Ball of Inferno Flame chased shaman Icidaj's Healing
Stream Totem and its Flames killed him. The owner now walks clear, the totem
counted as a player to clear (`bpc.ball` `… minion …`); soakers line up on
the path to the ball's victim, the owner left out. A pet fighting a prince is
not called back (Known gaps). Review: the Inferno catch button keys on where
the ball lands, so an owner 16.5 yd clear of its totem or minion keeps its
cooldown (`BloodPrincesDefensives.cpp`).

Not picked: Felguard nucleus thefts (150 at 25N after the first phase,
`--thefts`); Flames from Inferno victims near the pair tank (25N 42 on 6
pulls); the brake's margin itself, which at 25H takes Keleseth off the
warlock (Q3 first).

Reader: `--flicks` (new): each time Keleseth's victim leaves a living owner
in his phase, to whom, braked or not, the owner's distance, Empowered Shadow
Lances on that member until he left it, kills; the owner's time within 5 yd
of him; with tests, not in `--summary`. Shared code: none.

**Next window should show:** 25N `--flicks` far fewer than 55 (45 braked)
and the owner within 5 yd of Keleseth most of his hold (41%); lance deaths on
others with an owner alive far under 34 of 68; clean back toward A 8, B 8,
C 10. 25H as on `a0320f695` (ranged stand-in). `--balls` `minion` spans with
the totem's owner stepping clear, and no Flames death to a totem's ball.
