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
every 2.4 s) one-shots any non-owner it turns on: braked bots whose DoTs and
procs pass a slow owner's threat, healers by healing threat once the owner is
gone. A nucleus spawns every 10-15 s, 35-60 yd from him, and lives about
75 s; its victim is whoever last hit it directly, a cleave or Swipe off
Keleseth included, so an owner holds at most 3 at his first phase (0:46 when
he is first); at 4-5 stacks a warlock outlasted up to 30 lances. An immunity
to melee (Hand of Protection) drops Keleseth and the nuclei off their victim.
Heroic Shadow Prison ticks only on a moving player and grows each moving
second (2-23k on a stand-in), gone after 10 s still. At 25N, once a tank dies
or is thrown off his spot, the princes walk into the raid and their melee
takes it apart; a Kinetic Bomb landing throws the tanks within 50 yd 34-36
yd, out of healer reach. Every damaging hit lifts a bomb; a pet or bot
following one up reaches the gallery's Darkfallen or the Blood-Queen (z 402),
whose engage teleports the raid out. A Ball of Flame chases its victim by
threat, which can pass to a totem or pet.

**Compositions on `42a171ef9`** (10 pulls per design): 25N clean A 9, B 7,
C 8, kills 10, 8, 10 (wipes iccn17, iccn29, both B); 25H 0 of 30, no kill,
median 3:26 (2:38 on `ba0a7ffd7`). 25N clean over the four builds up to
`42a171ef9`, oldest first: A 8, 7, 8, 9; B 8, 6, 9, 7; C 10, 6, 10, 8.

**Open failures, ranked** (deaths across the 60 pulls on `42a171ef9`):

1. Empowered Shadow Lance 392 (25N 33 on 8 pulls, 25H 359). At 25H the DK
   stand-in died holding him on 28 of 30 (22 to his lance, 6 to Shadow
   Prison). Its stacks stay low: 205 of 534 DK grab cast spans failed (Death
   Coil on a nucleus behind it), and 158 nuclei went off a living owner, 82
   to pets' Cleave and Swipe, 67 to tanks' area hits. r8 targets the grabs
   and the pets.
2. Prince melee 321 (25N Taldaram 41, Valanar 32; 25H 248).
3. Shadow Prison 177 (25H).
4. Flames 55 (25N 20 on 4 pulls, 25H 35): an Inferno victim within 15 yd of
   the melee round Valanar's spot takes them with it, a tank victim cannot
   walk off.
5. Shadow Lance 56 (25H 54).
6. Kinetic Bomb 39 (25H 38).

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
  first 30 of 30, alive at his first phase 26 (warlock 21), past 14 s of a
  0:46 phase 6 of 16 (0 of 10); flicks 206→170, owner within 5 yd 11→53%;
  ESL deaths flat 356→359.
- r8: grab casts face the nucleus; no Hand of Protection on a prince's
  owner; a bot pet's splash autocasts held within 12 yd of a nucleus.
  Pending.

**Tried and rejected:**

- Taunting nuclei (pre-r1): a taunt lends one for 3 s, then it drifts to a
  healer.
- Holding Keleseth's tank's area damage (r2 review): a held nucleus loses
  about 2.5% health a second whoever holds it against 1% untouched, and no
  Swipe landed on one on `6fb528b18`, so it only cost the tank threat. On
  `42a171ef9` tanks' area hits took 67 nuclei off a 25H stand-in: a tank's
  hold is worth another look once r8's are read.

**User answers in force:** the ICC decisions in `icc-test-runs.PLAN.md`: zone
buff off; 7, two tanks for every boss, no third; 8, four healers at 25 unless
a fifth is shown necessary; 18, heroic splits Valanar and Taldaram over the
two tanks with a stand-in on Keleseth, normal keeps one tank on both; 23, on
normal, while that tank is over 20 yd off his spot, the healers at his spot
walk to within 36 yd of him; 32, the stand-in is a DK DPS, then a paladin
DPS, then a warlock. Done call: 8 of 10 clean per roster design at 25N and
25H, then the 10N and 10H checks; 25N met it on `4f95646ef` and `ba0a7ffd7`,
not on `42a171ef9` (B 7); 25H not.

**Open questions:** Q8 (round 8), the stuck rule.

## Round 8 (build `42a171ef9`)

Read: `w139-blood-prince-council-25n-job9.md`, `w139-…-25h-job10.md` (r7);
all 60 traces `631_<405-536>_blood-prince-council_17967…` by `--standins`,
`--flicks`, `--lances`, `--nucleus`, `--thefts`; scratch scans of the DK grab
casts against facing (the nucleus's angle off the caster's orientation at the
cast), immunity auras on owners, thefts by thief role.

Deaths: 25N Taldaram melee 41, Valanar melee 32, ESL 33 (8 pulls), Flames
20 (4 pulls), Shadow Lance 2, Kinetic Bomb 1; wipes iccn17 (bear tank to ESL
at 1:32, the main tank at 2:18, then prince melee) and iccn29 (Flames from
1:06), both B. 25H ESL 359, Shadow Prison 177, Taldaram melee 142, Valanar
melee 106, Shadow Lance 54, Kinetic Bomb 38, Flames 35; no kill.

Stop rules: 25N A 9, B 7, C 8, 25H 0 of 30: not polished. Stuck rule
borderline: ESL is the pick for the fourth round running (r5-r8). Each round
fixed a different cause and r5-r7 held for theirs; r8's causes are new bugs
with direct evidence, so this round changes code and asks Q8.

**r7 verdict** (25H `--standins`, `--flicks`, `--lances`): partial at A, B,
C. A DK DPS stood in first on 30 of 30 and was alive at his first phase on
26 (warlock 21); where it opened at 0:46 the DK lived past 14 s on 6 of 16
(warlock 0 of 10). Flicks 206→170 (braked 132→106), owner within 5 yd of him
11→53% of his hold, lances on others 296 of 605→262 of 632. ESL deaths flat
356→359: the first DK died holding him on 28 of 30, 22 to his lance, 6 to
Shadow Prison (its prison peak median 7.6k, max 23k; the warlock's 2-23k).
25N: a stand-in only after a tank died, a DK where one lived.

**Picked: 25H ESL (359), the stand-in's stacks.** It holds too few nuclei
when his phase opens. Three causes, all bugs:

1. Death Coil fails on a nucleus behind the DK. `--nucleus` grab cast spans
   at 25H: DK stand-ins OK 313, FAILED 205; the 25N A DK tank OK 169, FAILED
   197; bear tanks (Faerie Fire) OK 324, FAILED 6. Of 62 failed DK casts at
   25H read against facing, 57 had the nucleus behind (over 90° off); of 49
   OK, 37 in front. The core's Death Coil check wants the target in front
   and `CastSpell` does not turn the bot (`631_420` Icidai: OK 1, FAILED 6).
2. Hand of Protection on the stand-in. `hand of protection on party` takes
   `party member to protect no tank`, the stand-in under a lance; immune to
   melee, it loses Keleseth and its nuclei to the healers (`631_406` Ichcai,
   DK, HoP at 1:02.252, dead to his lance at 1:04.538; three more stand-ins
   dead in the next 28 s).
3. Pets' splash: of 158 nuclei taken off a living owner at 25H, 82 by pets.
   A felguard's Cleave on Keleseth takes the nucleus beside him with no cast
   at it (`631_418` Haadhun 7 thefts every 6 s, `--thefts` casts `-`); hands
   off holds a pet's attacks on a nucleus, not a cleave off its target.

**Change** (all in `src/Ai/Raid/ICC/BloodPrinces/`):

- `IccBpcNucleusAction::Execute` (`Classes/BloodPrincesActions.cpp`) faces
  the nucleus (`ServerFacade::SetFacingTo`) before the grab cast.
- `icc bpc owner protection hold` (`BloodPrincesDefinition.cpp`) blocks
  `hand of protection on party` while its pick owns a prince
  (`IsBpcProtectOnOwner`, `Jobs/BloodPrincesDefensives.cpp`).
- `HoldPetSplash` (`Jobs/BloodPrincesTargets.cpp`, from the tick): a bot's
  pet within 12 yd of a nucleus other than its victim, or with its victim
  within 12 yd of one, has its splash autocasts (area or chained: Cleave,
  Swipe) switched off, and back once clear and at fight end
  (`ReleasePetSplash`). Algalon's star hold, same core call. `bpc.petsplash`
  `held`, `free`, `none`.

Same code at 10 and 25, normal and heroic; a human's pet is never touched.
Shared code: none.

Reader: `--nucleus` grab cast spans by the action's verdict; `--standins`
Hand of Protection, Divine Shield or Ice Block on a holder; `--thefts` pet
splash holds. Tests added; not in `--summary`.

Left: tanks' area hits (67 thefts at 25H); a mage stand-in's own Ice Block
(`631_406` 3:26.472).

**Q8 (stuck rule).** ESL has been the pick four rounds running, each time
for a newly found cause, and r5-r7 each held for theirs. Strictly read, the
rule stops the loop on it now. Recommend: waive it for 25H Keleseth while
each round's fix holds for what it targeted, and stop once a round's fix
fails.

**Next window should show:** 25H `--nucleus` DK grab casts FAILED near 0
(was 205 of 534 spans), `--lances` the stand-in at 3 stacks or more for most
of his first phase, `--standins` no Hand of Protection on a holder and the
DK alive past 14 s of a 0:46 phase on more than 6 of 16, `--thefts` pet
thefts near 0 with `bpc.petsplash` `held` in his phases, ESL deaths under
359. 25N: the A DK tank's FAILED near 0 (was 197 of 366), clean A 9 and C 8
kept, B back to 8.
