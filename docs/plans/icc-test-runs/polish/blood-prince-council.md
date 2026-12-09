# Polish log: Blood Prince Council (25N, 25H)

Trace slug `blood-prince-council`, raids `iccn` (25n) and `icch` (25h), DC
scenario `icc-blood-prince-council`: no boss set done (the council checks none),
dropped at (4590, 2769, 361.16); the intro starts at 100 yd and the princes
stand up about 15 s later, then DC engages an attackable prince on the main
tank, which pulls all three (confirmed on the first pulls); the room's
Darkfallen despawned, the gallery's (z 384.7) not; the ICC zone buff is off.
Comps (decision 61): 25 2 tanks, 5 healers; 10 2 tanks, 2 healers. Reader
`tools/botobs/bosses/blood_prince_council.py` (`--summary` is `--swings`,
`--lances`, `--climb` and `--landings`; `--guide` checks the video guide's
tactics), tests in `tools/botobs/tests/test_blood_prince_council.py`.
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

**Compositions on `6e62e1cd2`** (10 pulls per design, 4 healers at 25):
25N clean A 7, B 9, C 10, kills 9, 10, 10 (wipe iccn10, A); 25H clean A 1,
B 1, C 1, kills 2, 1, 1, median 4:04 (3:22 on `42a171ef9`). 25N clean over
the four builds up to `6e62e1cd2`, oldest first: A 7, 8, 9, 7; B 6, 9, 7, 9;
C 6, 10, 8, 10.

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
- guide: the video guide's lance externals, Aura Mastery at Inferno balls,
  Divine Sacrifice at Empowered Shock Vortex, other tanks' area and chained
  hits held near nuclei, the Inferno victim's straight step away, a heroic
  button on lethal Shadow Prison moves. Pending (`--guide`).

**Tried and rejected:**

- Taunting nuclei (pre-r1): a taunt lends one for 3 s, then it drifts to a
  healer.
- Holding Keleseth's tank's area damage (r2 review): a held nucleus loses
  about 2.5% health a second whoever holds it against 1% untouched, and no
  Swipe landed on one on `6fb528b18`, so it only cost the tank threat. The
  other tanks' are held near a nucleus since round guide.

**User answers in force:** the ICC decisions in `icc-test-runs.PLAN.md`: zone
buff off; 7, two tanks for every boss but Deathwhisper; 61, five healers at
25, two tanks and two healers at 10 (replaces 8); 18, heroic splits Valanar
and Taldaram over the two tanks with a stand-in on Keleseth, normal keeps one
tank on both; 23, on normal, while that tank is over 20 yd off his spot, the
healers at his spot walk to within 36 yd of him; 30, a change runs at every
difficulty unless its mechanic is heroic-only or normal loses by it; 32, the
stand-in is a DK DPS, then a paladin DPS, then a warlock; 51, the stuck rule
is waived for 25H Keleseth's Empowered Shadow Lance while each round's fix
holds for its own cause, and the rounds on it stop once one fails; 62, after
round guide one window for kill data, then no polish round until the user
says. Done call: 8 of 10 clean per roster design at 25N and 25H, then the 10N
and 10H checks; 25N met it on `4f95646ef` and `ba0a7ffd7`, not on
`6e62e1cd2` (A 7); 25H not.

**Open questions:** Q9 (round 9), the heroic stand-in's walks; Qa-Qe (round
guide), the guide tactics left out.

## Round guide (build `6e62e1cd2`, no window)

Read: `_guides/text/blood-prince-council.video.md` (video walkthrough, sheet,
"On our server"), its sheet maps, its section of
`_guides/review/video-guides-review.md`; baseline `--guide` on `631_371`,
`631_372` (25N) and `631_389`, `631_390` (25H), the newest pulls. r9 has had
no window, so no verdict.

**Changed** (same code at 10 and 25, normal and heroic, bots only):

- Lance externals (walkthrough step 4): Pain Suppression, Guardian Spirit or
  Hand of Sacrifice from the nearest ready healer bot in that spell's range
  on an Empowered Shadow Lance that would leave its victim under 25% after
  resists and Shadow Resonance, only an external that keeps the victim alive
  (`GetBpcLanceExternal`).
- Raid covers (sheet, healer tips): the Fire Resistance Aura paladin casts
  Aura Mastery 1.5 s before an Inferno ball lands (fire now goes to a paladin
  with it, `IccBloodPrincesFireWantsMastery`, the one shared line in
  `Shared/ICCSeams.cpp`); the Divine Guardian paladin covering the most
  vortex targets casts Divine Sacrifice in the last 2.5 s of each Empowered
  Shock Vortex; the class nodes for both are blocked all fight.
- Tank nucleus hold (tank tips): tanks other than Keleseth's hold area hits,
  Hammer of the Righteous and Avenger's Shield within 12 yd of a nucleus.
- Inferno victim (walkthrough step 5): steps straight away from the ball
  first (`bpc.ball` `away`), keeping the soak path straight.
- Shadow Prison (DPS tips, heroic only): a moving bot whose next 3 ticks
  would leave it under 25% presses its personal button (`bpc.prison`).

As the guide already: vortex spread and return, Shock Vortex dodge, lust in
Keleseth's phase (sheet), pets and ranged on bombs, nuclei only on Keleseth's
owner, Sparks dispels, plain ball victim walking clear, tank buttons when
thrown, heroic split with a DK stand-in, healers in tank reach. Answers
replaced: none. Dead code: none in the boss's files; the r14 leftovers in
`ICCData.h` and `ICCScripts.h` are shared. Skipped: pre-pull spread (no
opening stands), weekly quest, voice-chat bomb calls, healers watching
Keleseth's tank early (shared heal pick, decision 45), Divine Hymn after a
landing (healer engine).

**Baseline `--guide`** (25N 371, 372; 25H 389, 390; F fails):

| line | 371 | 372 | 389 | 390 |
|---|---|---|---|---|
| vortex spread | 11.7 F | 13.7 F | 7.3 F | 7.4 F |
| vortex dodge | 11.4 F | 2.4 F | 1.6 F | 1.6 F |
| divine guardian | 0/3 F | 0/3 F | 0/3 F | 0/5 F |
| kinetic bombs | 3 F | 0 | 6 F | 9 F |
| prince holds, Keleseth | 99% | 99% | 78% F | 74% F |
| nucleus stacks | 4 | 4 | 2 F | 2 F |
| thefts by tanks | 0 | 0 | 2 F | 8 F |
| lance externals | 1/2 | 0/5 F | 4/23 F | 3/22 F |
| sparks dispels | 0.9 s | 0.9 s | 0.5 s | 1.2 s |
| inferno away | 0/2 F | 1/2 F | 2/2 | 0/2 F |
| aura mastery | 0/1 F | 0/1 F | 0/2 F | 0/3 F |
| inferno soak | 1.0x | 1.0x | 3.7x F | 1.0x |
| heroism | Keleseth | Keleseth | none | none |
| shadow prison | n/a | n/a | 5 F | 6 F |

**Next window should show:** `--guide` passing `divine guardian` (most
landings), `aura mastery` (every Taldaram phase with an explosion), `lance
externals` (half or more of the under-3-stack lances), `inferno away` and,
at 25H, `nucleus thefts` none by a tank; `shadow prison` deaths under 5-6 a
25H pull with `bpc.prison` buttons above 0; the other lines no worse.

**Questions** (each keeps the current tactic until answered):

- Qa: the sheet stacks the raid behind Keleseth in his phase and ranged and
  healers together in Taldaram's. Keep the lattice: a Shock Vortex stays
  30 s, so a stack has to move as one, and each Flare tick on a stack costs
  each member 1.5k every 0.2 s.
- Qb: the sheet tanks Valanar and Taldaram on top of the stairs. Keep the
  stair-foot spots: the stairs need new navprobed spots and line-of-sight
  checks for small gain.
- Qc: the sheet puts a fury warrior on Taldaram and a blood DK tank on
  Keleseth. Keep decision 18: Taldaram hits a non-tank for 50-80k.
- Qd: the video's Keleseth tanks are shadow priest, DK, warlock; decision 32
  is DK DPS, paladin DPS, warlock. Keep 32: a paladin has more health and a
  taunt, and the DKs come first in both.
- Qe: the video splits normal too (one tank per melee prince). Keep 18 at
  normal: Keleseth would need a stand-in facing 85-90k empowered lances.
