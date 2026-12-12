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
and the sheet's tactics), tests in
`tools/botobs/tests/test_blood_prince_council.py`. Mechanics and decisions:
`docs/raids/icecrown-citadel/blood-prince-council.md`. Older rounds:
`polish/history/blood-prince-council.md`.

## State

**Fight model.** The Invocation sits on Valanar 0:00-0:45, then moves every
46 s to Keleseth or Taldaram at random, the other, Valanar again. Only the
empowered prince takes damage; damage on the others becomes threat, so a DoT
or cleave on one turns him on its caster, and an owner that never hits an
idle prince holds him on taunts alone against healing threat split over all
three. Roster (decisions 79, 80, 137): the second tank (A: blood DK, B and
C: bear druid) on Keleseth at the stair foot, the main tank on Valanar and
Taldaram on top of the stairs at both difficulties. A stand-in takes
Keleseth only with one living tank: DK DPS, paladin DPS, warlock, other
ranged. Taldaram's swings reach 45-49k, a non-tank's whole health. Keleseth
casts from 10 yd, so he stops about 13 yd off his victim. His Empowered
Shadow Lance (95-100k raw, 65% kept per Shadow Resonance stack, every 2.4 s)
one-shots any non-owner it turns on, and the owner at 2 stacks or under 75%
health at 3. A nucleus spawns every 10-15 s, 35-60 yd from him, lives 75 s
and takes whoever last hit it directly, a cleave or Swipe off Keleseth
included. An immunity to melee drops Keleseth and the nuclei off their
victim. Heroic Shadow Prison ticks only on a moving player and grows each
moving second, gone after 10 s still. A Shock Vortex lands on a random
player, so often on the stack or a tank spot, and knocks back within 12 yd
for 30 s. A Kinetic Bomb landing throws the tanks within 50 yd 34-36 yd,
out of healer reach, and knocks the stack; every damaging hit lifts a bomb,
and a pet or bot following one up reaches the Blood-Queen (z 402), whose
engage teleports the raid out. A Ball of Flame spawns over Taldaram as the
cast starts, marks a player outside 10 yd of him and chases 3 s later by
1000 threat on the mark, which a live Misdirection or Tricks of the Trade
passes on; after that it follows threat, so healing threat switches it, and
it can pass to a totem or pet. Flames hits 15 yd round the victim, so a
stacked victim must walk, and a mark that walks toward the ball before the
chase brings it into the raid.

**Compositions on `f6aff54e5`** (10 pulls per design; Taldaram on the main
tank at normal, on a DPS warrior at heroic): 25N kills A 8, B 9, C 9, clean
A 7, B 9, C 7, under the done rule (met on `4f95646ef`, `ba0a7ffd7`,
`f1cd37a61`); every unclean 25N pull an Inferno ball in the raid. 25H no
kill (A 4, B 4, C 5 on `f1cd37a61`), median 32 deaths. 25N clean over the
builds, oldest first: A 7, 8, 9, 7, 10, 7, 7; B 6, 9, 7, 9, 10, 6, 9; C 6,
10, 8, 10, 8, 9, 7.

**Open failures, ranked by pulls missed** (decision 131; `--guide` FAIL of
30, 25N/25H, on `f6aff54e5`; deaths a pull 25N/25H):

1. `vortex spread` 30/30: 9-31 knockbacks a cast, runners sharing nodes.
2. `kinetic bombs` 27/29; Kinetic Bomb deaths 0.1/1.8.
3. `tank jobs` 0/30, `opening` 8/30: the heroic DPS warrior (backed out
   r12) and Taldaram leaving his owner for a healer in the opening (fixed
   r12). Taldaram melee 1.0/9.6, Valanar melee 0.5/4.4.
4. `shadow prison` -/30; Shadow Prison deaths -/8.1.
5. `prince holds` 0/26, `vortex dodge` 25/16, `aura mastery` 18/15,
   `inferno away` 17/16, `lance externals` 12/22, `hymn on landing` 13/15.
6. Flames 3.6/3.2: every unclean 25N pull (fixed r12 for redirects, marks
   walking in and victims' other walks; heal-threat switches open).
7. `keleseth heals` 2/18, `nucleus thefts` 6/10, `nucleus stacks` 4/10,
   `stair-top tanks` 2/13, `stacks` 1/11, `inferno soak` 2/5; Empowered
   Shadow Lance -/3.2.

**Fixes in place** (each held unless said):

- r1-r2: nuclei grabbed by a damaging spell; hands off (nucleus the
  owner's, bomb its shooter's and duty pet's in the window), room box pick,
  Starfall and non-tank Death and Decay blocked. Thefts not down then.
- r3: bomb height over its own target, in-reach shooter first, walk into
  reach before the window, DoTs on attackers and Blade Flurry held.
- r4: heroic split (decision 18). Replaced in r10 by decisions 79-80.
- r5: a stand-in with a nucleus in reach holds still for its hit.
- r6: Keleseth's melee owner let go at 15 yd; a ball on a bot's totem or
  minion chases that bot.
- r7: stand-in order DK, paladin, warlock (decision 32). Since r10 only
  with one living tank.
- r8: grab casts face the nucleus; no Hand of Protection on an owner; pet
  splash autocasts held within 12 yd of a nucleus.
- r9: Keleseth's owner walks for nuclei in his phase too.
- guide: lance externals, Aura Mastery at Inferno balls, Divine Sacrifice
  at Empowered Shock Vortex, other tanks' area hits held near nuclei, the
  Inferno victim's straight step away, a heroic button on lethal Shadow
  Prison moves. `divine guardian` held (60 of 60 on `f6aff54e5`); the rest
  still fail in a third to most pulls (list above).
- r10: stacks, stair-top tanks, opening spots, Keleseth heal focus, Divine
  Hymn after landings, Nitro Boosts.
- r11: Taldaram on Valanar's tank at normal: held (`tank jobs` 30/30 25N,
  Taldaram melee 5.6 to 1.0 a 25N pull). Stair-top tank at a vortex's edge
  and reader rules: held (`stair-top tanks` 28/30, `stacks` 29/30 25N).
  Hymn stops a moving priest: partial (`hymn on landing` 14 of 27 and 14 of
  29 that had a landing).
- r12: heroic Taldaram on Valanar's tank (decision 137); an owner of two
  hits the idle prince whose threat lead falls under 1.5 (`lead`);
  Misdirection and Tricks of the Trade blocked; a ball victim moves only
  for its ball; nobody walks within 16.5 yd of an Inferno ball before its
  chase. Pending.

**Tried and rejected:**

- Taunting nuclei (pre-r1): a taunt lends one for 3 s, then it drifts to a
  healer.
- Holding Keleseth's tank's area damage (r2 review): a held nucleus loses
  about 2.5% health a second whoever holds it against 1% untouched, and no
  Swipe landed on one on `6fb528b18`, so it only cost the tank threat.
- A DPS warrior on Taldaram (r10, decision 79): one swing of his out-hits
  its health; it died in all 60 pulls on `f094c7a60`. Backed out at normal
  (80, r11) and heroic (137, r12).

**User answers in force:** the ICC decisions in `icc-test-runs.PLAN.md`: zone
buff off; 7, two tanks for every boss but Deathwhisper; 61, five healers at
25, two tanks and two healers at 10; 23, on normal, while the tank holding
Valanar and Taldaram is over 20 yd off his spot, the healers at his spot walk
to within 36 yd of him; 30, a change runs at every difficulty unless its
mechanic is heroic-only or normal loses by it; 32, the stand-in order (now
only with one living tank); 51, the stuck rule waived for 25H Keleseth's
Empowered Shadow Lance while each round's fix holds for its own cause; 77,
healers and ranged stack in Keleseth's and Taldaram's phases; 78, Valanar
and Taldaram tanked on top of the stairs; 79, a tank on Keleseth (the blood
DK where a design has one), the other on Valanar; 80 and 137, Taldaram on
Valanar's tank at normal and heroic, the heroic split back as a question if
paired swings kill that tank in over a quarter of heroic pulls; 111,
opening spots before the pull; 112, healers focus Keleseth's tank early;
113, a priest's Divine Hymn after a bomb landing; 114, Nitro Boosts only
where the run decides a death; 131, every mechanic in every pull: polished
only when the done rule holds and every `--guide` check passes in every pull
it applies to (a wrong check is fixed in the reader).
Done call: 8 of 10 clean per roster design at 25N and 25H, then the 10N and
10H checks.

**Open questions:** Q9 (round 9), the heroic stand-in's walks, now only
with one living tank.

## Round 12 (build `f6aff54e5`)

Read: window reports `w147-blood-prince-council-25n-job3.md` and
`-25h-job4.md` (60 pulls), every trace through `--guide`, `--tanks` and
`--swings`; the casts and heals before Taldaram left his owner in the
opening; every Inferno ball's birth, chase, mark, its distance then and the
redirect auras live on the mark; the walks of ball victims mid-chase.

**Deaths** (25N/25H, 30 pulls each): Flames 108 (7 pulls)/95, Taldaram
melee 31 (10)/288 (30), Shadow Prison -/243, Valanar melee 15/131,
Empowered Shadow Lance 2/96, Kinetic Bomb 2/53, Shadow Lance -/17, Shock
Vortex 1/14, Glittering Sparks -/11.

**Verdict on r11** (per composition): held for its mechanic at 25N. `tank
jobs` 0 to 30 of 30, Taldaram melee 167 to 31; clean A 7 to 7, B 6 to 9, C
9 to 7, kills A 10 to 8, B 7 to 9, C 9 to 9: Flames, not the roster, made
every unclean pull. 25H unchanged (the warrior kept): `tank jobs` 0/30, no
kill.

**Stuck check:** prince melee was picked in r10, r11 and r12, each a user
roster decision (79, 80, 137); this round builds 137, so not stuck.

**Picked:**

1. Tank jobs at 25H (30/30): decision 137, the warrior pick removed.
2. Opening at 25N (8/30). Taldaram left Valanar's tank for a healer
   0.7-3.5 s in, the owner having cast nothing on him in any failing pull
   (3 casts on iccn3 and iccn6, where he stayed). In design A the owner's
   Hand of Reckoning went on Valanar at about 1 s, so it was on cooldown
   when Taldaram left at about 3 s; on
   iccn13 the owner dealt 6.2k, all to Valanar, against healers' 13.7k and
   6.9k of healing. `OwnedPick` sent an owner to an idle prince only once he
   was off it. Fix: an owner of two takes the idle one whose threat lead
   over anyone else is under 1.5, until 2 (`lead`), before the empowered
   one (`BloodPrincesTanks.cpp` `OwnedPick`, `ThreatLead`).
3. Flames (every unclean 25N pull). `--infernos`, new, on all 60 pulls:
   97 25N Inferno balls, 9 deadly. (a) 4 turned at once to a tank in the
   melee, the target of a Misdirection or Tricks of the Trade live on the
   mark (iccn19: MD 75.5 s, 35079 until 79.93, chase 79.8, 9 dead; 25H 2
   more, 25 dead): the core honours a redirect on the ball's 1000 threat.
   Fix: `icc bpc ball redirects` blocks them all fight (the opener's ends by 0:13 in every pull;
   the first ball comes at 0:20). (b) 15 balls (10/5) went off on a mark that walked
   in during the 3 s wait, 97 deaths (75 at 25N): iccn25 Keleseth's tank on
   a nucleus walk 20.1 to 2.7 yd, 22 dead; iccn5 and iccn12 melee reach, 22
   and 9; iccn22 a ranged stand walk, 20. Fix: `icc bpc ball keep out`
   holds bots 16.5 yd or more off a waiting Inferno ball to vortex dodges,
   and `icc bpc ball wait` stops their walk already ending inside
   (`BloodPrincesFlames.cpp`, `bpc.wait`). (c) 559 of 1011 victim chases had
   another walk between ball steps (reach spell, reach melee, stand),
   iccn27's victim alternating its ball walk and reach melee each tick. Fix:
   `icc bpc ball victim hold`. Left open: 77 of 156 Inferno and 130 of 344
   plain balls switched victims, mostly to healers by healing threat
   (iccn27, 13 dead in the stack); no lever short of moving the stack.

Not root-caused this round: `vortex spread`, `kinetic bombs`, `vortex
dodge`, `aura mastery`, `lance externals`, `keleseth heals`, `shadow
prison`, nucleus thefts and stacks.

**Changed** (`src/Ai/Raid/ICC/BloodPrinces/`, nothing shared):
`BloodPrincesTanks.cpp`/`.h` and `BloodPrincesTick.cpp` (warrior pick gone,
`lead`), `BloodPrincesTargets.cpp` (`bpc.target` from the pick),
`BloodPrincesFlames.cpp`/`.h`, `BloodPrincesTriggers.cpp`/`.h`,
`BloodPrincesActions.cpp`/`.h` (`icc bpc ball wait`),
`BloodPrincesDefinition.cpp` (victim hold, keep-out, redirect block).
Reader: `--infernos` (out of `--summary`, already up to 3.3 KB), `lead`,
`tank jobs` on a tank at heroic too, with tests.

**Next window should show:** `--infernos` no `redirect` or `walked in`
ball and `bpc.wait` stops on balls that had a walker; 25N back at 8 of 10
clean per design; `--guide` `opening` every 25N pull, `tank jobs` every
pull at both; `--targets` `lead` spans on Valanar's tank; `--swings`
killing pairs in under a quarter of 25H pulls (else the split question,
decision 137); `inferno away` up with victims moving only for their ball.
