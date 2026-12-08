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
C: bear druid). 25H (decisions 18, 32): the main tank Valanar, the second tank
Taldaram at his own spot 13.5 yd west, a stand-in Keleseth and his nuclei: a
DK DPS (34-36k health), else a paladin DPS (32-35k), else a warlock (26-31k),
else other ranged. The same order fills in at 25N once a tank dies (the
roster counts living tanks). Keleseth casts from 10 yd, so he stops about
13 yd off his victim; a melee owner fights him only once let go off its spot.
His Empowered Shadow Lance (95-100k raw, 65% kept per Shadow Resonance stack,
every 2.4 s) one-shots any non-owner it turns on, and the owner at 2 stacks
or under 75% health at 3: braked bots whose DoTs and procs pass a slow
owner's threat, the next stand-in at 0 stacks, healers by healing threat once
the owner is gone. A nucleus spawns every 10-15 s, 35-60 yd from him, lives
75 s and follows its victim at about 10 yd/s; its victim is whoever last hit
it directly, a cleave or Swipe off Keleseth included, so an owner holds at
most 3 at his first phase (0:46 when he is first), and one that only holds
through his 46 s phase loses one every 10-15 s. An immunity to melee (Hand of
Protection) drops Keleseth and the nuclei off their victim. Heroic Shadow
Prison ticks only on a moving player and grows each moving second (up to 16k
a tick on the stand-in), gone after 10 s still; the DK stand-in, walking for
nuclei, after Keleseth and back to its spot, takes a median 255k of it a pull.
At 25N, once a tank dies or is thrown off his spot, the princes walk into the
raid and their melee takes it apart; a Kinetic Bomb landing throws the tanks
within 50 yd 34-36 yd, out of healer reach. Every damaging hit lifts a bomb;
a pet or bot following one up reaches the gallery's Darkfallen or the
Blood-Queen (z 402), whose engage teleports the raid out. A Ball of Flame
chases its victim by threat, which can pass to a totem or pet.

**Compositions on `6e62e1cd2`** (10 pulls per design): 25N clean A 7, B 9,
C 10, kills 9, 10, 10 (wipe iccn10, A); 25H clean A 1, B 1, C 1, kills 2, 1,
1, median 4:04 (3:22 on `42a171ef9`). 25N clean over the four builds up to
`6e62e1cd2`, oldest first: A 7, 8, 9, 7; B 6, 9, 7, 9; C 6, 10, 8, 10.

**Open failures, ranked** (deaths across the 60 pulls on `6e62e1cd2`):

1. Empowered Shadow Lance 250 (25N 14 on 3 pulls, 25H 236). At 25H the
   first DK stand-in died holding him on 26 of 30 (his lance 13, Shadow
   Prison 9, plain Shadow Lance 3), then each next stand-in died at 0 stacks
   within 2-3 s and flicks took healers (119, 101 killed, none off the first
   DK). Causes left: its stacks age out through his phase (r9), Shadow
   Prison from its walks (Q9).
2. Prince melee 268 (25N 32, 25H 236), mostly after a tank or stand-in fell.
3. Shadow Prison 182 (25H).
4. Flames 96 (25N 39 on 5 pulls, 10-16 on each of A's three unclean ones;
   25H 57): an Inferno victim within 15 yd of the melee round Valanar's spot
   takes them with it, a tank victim cannot walk off.
5. Shadow Lance 48 (25H), Kinetic Bomb 42.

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
  C: one killing double swing in 30 pulls against 18 on 14; 25H prince
  melee 501→193.
- r5: a stand-in with a nucleus in reach neither walks to it nor back to its
  spot until its hit lands. Verdict on `a0320f695`: held at 25H A, B, C
  (flips before 0:46 13.6→2.6, 9.5→2.3, 6.5→2.2 a pull). Decision 23 healer
  walk on normal: flat.
- r6: Keleseth's melee owner let go at 15 yd off his spot, not 12, dragged
  back past 19; a ball on a bot's totem or minion chases that bot. Verdict on
  `ba0a7ffd7`: held at 25N A, B, C (flicks 16, 19, 20→4, 1, 0; ESL deaths
  68→13); ball fix untested.
- r7: Keleseth's stand-in a DK DPS, then paladin DPS, then warlock, then other
  ranged (decision 32). Verdict on `42a171ef9`: partial at 25H A, B, C. DK
  first 30 of 30, alive at his first phase 26 (warlock 21); ESL deaths flat
  356→359.
- r8: grab casts face the nucleus; no Hand of Protection on a prince's
  owner; a bot pet's splash autocasts held within 12 yd of a nucleus.
  Verdict on `6e62e1cd2`: held at 25H A, B, C (grab casts FAILED 205 of 534
  →1, 8, 6 of about 150 each; pet thefts 82→6, 15, 9; Hand of Protection on
  a holder 0) and 25N A (197 of 366→4 of 189); 25H ESL deaths 359→236.
- r9: Keleseth's owner walks for nuclei in his phase too. Pending.

**Tried and rejected:**

- Taunting nuclei (pre-r1): a taunt lends one for 3 s, then it drifts to a
  healer.
- Holding Keleseth's tank's area damage (r2 review): a held nucleus loses
  about 2.5% health a second whoever holds it against 1% untouched, and no
  Swipe landed on one on `6fb528b18`, so it only cost the tank threat. On
  `6e62e1cd2` tanks still took 23 25H beams off a living owner outside his
  phase (`--beams` taken), the totems a few more: worth another look.

**User answers in force:** the ICC decisions in `icc-test-runs.PLAN.md`: zone
buff off; 7, two tanks for every boss, no third; 8, four healers at 25 unless
a fifth is shown necessary; 18, heroic splits Valanar and Taldaram over the
two tanks with a stand-in on Keleseth, normal keeps one tank on both; 23, on
normal, while that tank is over 20 yd off his spot, the healers at his spot
walk to within 36 yd of him; 30, a change runs at every difficulty unless its
mechanic is heroic-only or normal loses by it; 32, the stand-in is a DK DPS,
then a paladin DPS, then a warlock; 51, the stuck rule is waived for 25H
Keleseth's Empowered Shadow Lance while each round's fix holds for its own
cause, and the rounds on it stop once one fails. Done call: 8 of 10 clean per
roster design at 25N and 25H, then the 10N and 10H checks; 25N met it on
`4f95646ef` and `ba0a7ffd7`, not on `6e62e1cd2` (A 7); 25H not.

**Open questions:** Q9 (round 9), the heroic stand-in's walks.

## Round 9 (build `6e62e1cd2`)

Read: `w142-blood-prince-council-25n-job12.md`, `w142-…-25h-job13.md` (r8);
all 60 traces `631_<313-390>_blood-prince-council_17967…` by `--standins`,
`--nucleus`, `--thefts`, `--lances`, `--flicks` and the new `--beams`;
scratch scans of the first DK stand-in's health, stacks, Shadow Prison and
heals at each lance, its Shadow Prison by the move before each tick, and the
nuclei spawned in his phase against the owner's distance.

Deaths: 25N Flames 39 (5 pulls), Taldaram melee 21, ESL 14 (3 pulls), Valanar
melee 11, Empowered Shock Vortex 2, Kinetic Bomb 1; wipe iccn10 (A: Flames
from 1:51, ESL 8 after both tanks fell); unclean A iccn1 (Flames 11), iccn22
(tank to Taldaram at 2:16, Flames 10), B iccn26 (tank to a double swing at
0:59). 25H ESL 236, Shadow Prison 182, Taldaram melee 124, Valanar melee 112,
Flames 57, Shadow Lance 48, Kinetic Bomb 41, Empowered Shock Vortex 14;
kills icch13 (A, 1), icch25 (A, 13), icch2 (B, 3), icch18 (C, 2).

Stop rules: 25N A 7, B 9, C 10, 25H 1, 1, 1 of 10: not polished. Stuck rule
waived by decision 51: r8 held for each of its causes (below), so this round
goes on with ESL.

**r8 verdict** (by mechanic, `--nucleus`, `--thefts`, `--standins`): held.
DK grab casts FAILED 205 of 534 spans→15 of 461 (A 1, B 8, C 6); the 25N A
DK tank 197 of 366→4 of 189. Pet thefts 82→30 (A 6, B 15, C 9; this count
also takes nuclei drifting off a dead owner). Hand of Protection on a holder
0 (a mage stand-in's own Ice Block 6, a paladin's Divine Shield 1). ESL
deaths 359→236 (A 86, B 91, C 59); the first DK died holding him 28→26 of
30, alive at his first phase 26→28.

**Picked: 25H ESL (236), the first DK stand-in's stacks in his phase.** It
starts his phase at 3-4 stacks and ends at 0-2: lance rows like `631_350`
Ichvai 4, 4, 3 … 2, 1 (died at 1 stack, 39k), `631_370` Icigai down to 0.
Root cause, a bug: `NucleusToWalkTo` (`Jobs/BloodPrincesNuclei.cpp`, the
`EmpoweredPrince` check) returned no walk while Keleseth is empowered, so the
owner only held. A nucleus lives 75 s and spawns 35-60 yd off him, out of
the 30 yd grab: of 172 nuclei spawned in his 25H phases, 20 spawned within
30 yd of the owner, owners took 21 (25N 19 of 130). `--beams` over the 30
25H traces: in his phases a living owner lost 123 beams, 70 aged out (median
75.0 s), 27 taken, 14 out of 15 yd, 12 other (25N: 98 aged out). 10 of the
first DK's 13 lance deaths came after one aged out in that phase, 7 within
3 s (`631_352` 1:44.2→1:44.5, `631_373` 1:53.2→1:55.7, `631_374`
1:53.5→1:56.2, `631_370` 2:17.1→2:18.4, `631_389` 1:28.7→1:29.2, `631_387`
3:08.7→3:09.6, `631_390` 1:58.8→2:00.4); the other 3 at 2-3 stacks, low on
health (Shadow Prison in `631_342`, no heal in 3 s in `631_341`). A walk
costs no held beam (nuclei follow at about 10 yd/s against 7). Its threat
cost is untested: it takes a melee owner off him (r6's cause), and none
walked in his phase before.

**Change:** `NucleusToWalkTo` drops the empowered-Keleseth check: the owner
walks to 28 yd of a loose nucleus in his phase too, with a 30 yd hit ready
(spell grabbers) and under 6 stacks, as outside it. Same code at 10 and 25,
normal and heroic (decision 30: nuclei age out at every difficulty), tanks
and stand-ins; a human owner is never walked. Shared code: none.

Reader: `--beams` (per Keleseth phase, then outside them: beams that left a
holder of his bit by cause, gone with the median age, taken, out of 15 yd,
owner died; nuclei spawned in his phase and how many a holder took), with
tests; not in `--summary`.

Left: Shadow Prison on the stand-in (Q9); tanks' and totems' thefts (25H 27
in his phases, 25 outside); a mage stand-in's own Ice Block.

**Q9 (heroic stand-in walks).** The first DK stand-in took a median 255k of
Shadow Prison a pull on `6e62e1cd2` (33-534k, ticks up to 16k against 34-36k
health), 42% after nucleus walks, 27% after its melee reach to Keleseth, 13%
after walks back to his spot, and 9 of its 26 deaths were to it; it is
rarely still the 10 s that clears the stacks. The choice: on heroic, the
stand-in stays where its last grab left it and lets Keleseth come to it
(he stops 10 yd off), walking only for nuclei and back into healer reach,
instead of walking back to his spot and into melee; or keep his spot. It
matters because walking is what both kills it outright and leaves it under
75% for a lance at 3 stacks; the cost is its melee on him, so its threat
lead over healers' healing threat grows slower (no flick off it on
`6e62e1cd2`). Recommend: stay put on heroic (Shadow Prison is heroic-only,
decision 30), walking back only once no healer reaches it.

**Next window should show:** 25H `--beams` owners taking most nuclei spawned
in his phase (was 21 of 172) and far fewer beams aged out on a living owner
there (was 70 of 123); `--lances` the first DK's stacks holding through his
phase instead of falling 2-3; fewer first-DK lance deaths (13) and none just
after an age-out; `--flicks` still none off the first DK; ESL deaths under
236. 25N `--beams` likewise (19 of 130 taken), `--flicks` near 5 (owner
within 5 yd of him 61% of his hold), clean B 9 and C 10 kept; A hinges on
Flames.
