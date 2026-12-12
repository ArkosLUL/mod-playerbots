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

**Compositions on `f12edcb70`** (10 pulls per design; Valanar's tank holds
Taldaram at both difficulties): 25N kills 29, clean A 8, B 10, C 10, under
the done rule (also met on `4f95646ef`, `ba0a7ffd7`, `f1cd37a61`). 25H no
kill, closest A 14%, B 21%, C 29% (kills A 4, B 4, C 5 on `f1cd37a61`
under decision 18's split). 25N clean over the builds, oldest first: A 7,
8, 9, 7, 10, 7, 7, 8; B 6, 9, 7, 9, 10, 6, 9, 10; C 6, 10, 8, 10, 8, 9, 7,
10.

**Open failures, ranked by pulls missed** (decision 131; `--guide` FAIL of
30, 25N/25H, on `f12edcb70`; deaths a pull 25N/25H):

1. `vortex spread` 30/30: capacity, about 15 knockbacks a cast (Q14).
2. `kinetic bombs` 29/30; Kinetic Bomb deaths 0.2/1.9.
3. `vortex dodge` 24/22: melee walking back in after a dodge (fixed r13),
   the stack knocked into a vortex by bomb landings; Shock Vortex 0.1/0.6.
4. `shadow prison` -/29; Shadow Prison deaths -/9.1 (rest r13).
5. `lance externals` 15/20, `aura mastery` 21/14, `inferno away` 18/13,
   `hymn on landing` 11/12, `tank jobs` 2/16 (paired swings, Q13),
   `keleseth heals` 4/13, `prince holds` 0/14. Taldaram melee 0.8/7.4,
   Valanar melee 0.4/4.5.
6. `stair-top tanks` 6/10, `nucleus stacks` 6/10, `opening` 6/8 (taunt
   order r13 for 3 of the 25N 6, thin `lead` for the rest), `nucleus
   thefts` 5/11, `stacks` 0/4, `inferno soak` 1/3, `sparks` 0/1; Flames
   0.5/3.0, Empowered Shadow Lance 0.2/2.7.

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
- r12: Misdirection and Tricks of the Trade blocked: held (0 redirect
  balls, 6 before). Inferno keep-out and wait: held (walked-in balls 15 to
  1, 25N Flames deaths 108 to 14). A ball victim moves only for its ball:
  `inferno away` unchanged. `lead`: partial (`opening` 25N 8 to 6).
  Heroic Taldaram on Valanar's tank (decision 137): `tank jobs` 25H 30 to
  16 failing, but paired swings killed him in 14 of 30 (Q13).
- r13: heroic Shadow Prison rest for non-owners (`bpc.rest`); melee dodge
  into melee range, reach held near a vortex, `rejoin` (never cuts a
  cast); idle princes taunted first. Pending.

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
with one living tank; round 12's, keeping the Inferno keep-out that holds
far bots' walks up to 3 s; Q13-Q15 (round 13). None built.

## Round 13 (build `f12edcb70`)

Read: window reports `w148-blood-prince-council-25n-job3.md` and
`-25h-job4.md` (60 pulls), every trace through `--guide`, `--infernos`,
`--swings`, `--spread`, `--nucleus`, `--landings` and the new `--prison`;
the postmortem of every 25H pull; each Shadow Prison tick against the walk
or knockback before it; each Shock Vortex hit against its victim's mover;
slot changes by cause; the opening casts of iccn2 and iccn25.

**Deaths** (25N/25H, 30 pulls each): Shadow Prison -/272 (29 pulls),
Taldaram melee 24 (11)/223, Valanar melee 11/135, Flames 14 (4)/89,
Empowered Shadow Lance 7/82, Kinetic Bomb 7/57, Shadow Lance -/26, Shock
Vortex 2/18, Glittering Sparks 1/13, Empowered Flare -/9.

**Verdict on r12** (by mechanic): redirect block held (0 redirect balls,
6 before); keep-out and wait held (walked-in balls 15 to 1, iccn28 the one:
its mark's melee reach 16.7 to 4.3 yd, 9 dead; 25N Flames 108 to 14);
victim hold no change (`inferno away` 18/29, 13/23 failing); `lead`
partial (`opening` 25N 8 to 6, A 3, B 3, C 0); decision 137 moved `tank
jobs` 25H 30 to 16 failing (A 6, B 6, C 4) but paired swings killed
Valanar's tank in 14 of 30 25H pulls (icch1-6, 16, 20, 21, 23-26, 28),
over the quarter: Q13. 25N clean A 8, B 10, C 10.

**Stuck check:** Prison and vortex dodge were not picked in r11-r12;
opening picked r12 and r13 for different causes (threat lead, then taunt
order); prince melee is the roster question (Q13). Not stuck.

**Picked:**

1. Shadow Prison (25H 29/30, 272 deaths, first at a median 1:41). 224
   deaths took half or more of their damage from it; mover at death:
   ranged stand walk 78, healer stand walk 54, melee reach 47. Prison by
   what moved the member: ranged 61% stand walks, healers 56%, melee 53%
   reach melee; stand walks were slot changes outside a phase change
   36.5% (returns to the stack node as a vortex ends, opening churn),
   phase relocations 31%, returns after a bomb 9%. Non-owners took 40-45%
   of it from walks at 6 stacks or more that no duty forced: `icc bpc
   prison hold` passes reach and every encounter mover at any stack. Fix:
   `icc bpc prison rest` (`IsBpcPrisonResting`, `BloodPrincesStands.cpp`):
   a heroic duty bot owning no prince, at 6 stacks, with no Empowered
   Shock Vortex cast, ball, soak, bomb or nucleus walk due and outside
   12.5 yd of every vortex, moves only by the dodge (spell movers held
   too); `bpc.rest`. Owners left out (Q9, Q15).
2. Vortex dodge (24/22). First hits: 25N ranged and healers standing 346,
   melee after a dodge 136, stand walks 78, melee reach 29; 25H melee after
   a dodge 132, standing 127. After about 90% of melee hits the dodge was
   followed by reach melee (25N also set behind) back in: the dodge took
   spots to the target's reach plus 4 yd (5.75 yd from a prince's centre,
   `MELEE_KEEP`, `BloodPrincesVortex.cpp`) while reach melee fires past
   both reaches plus 0.75 (4 yd). Fix: the melee dodge keeps to melee reach
   less 0.5 yd; `icc bpc melee vortex hold` blocks reach, set behind, rear
   flank, formation moves and charge for a non-tank melee bot owning no
   prince whose prince stands within 12.5 yd plus melee reach of a vortex;
   the dodge node walks such a bot out of range straight to the nearest
   clear spot in range whose path keeps 12.5 yd off every vortex
   (`rejoin`). Standing ranged hits (a bomb landing knocking the stack in,
   iccn1 94.6 s) left open.
3. Opening at 25N (6/30). iccn2: all three on a healer at 0.46 s, the
   warrior owner's Heroic Throw, Charge and Taunt on Valanar (0.6-0.9 s),
   Taldaram on healers until a taunt at 6.24 s; iccn25: Hand of Reckoning
   on Valanar at about 1 s, Taldaram to a healer at 3.02 s, the taunt on
   cooldown. `GetBpcPrinceToTaunt` took the first prince off the owner in
   V, T, K order, Valanar, whom the resolver's `recover` damage brings back
   anyway. Fix: princes without the Invocation first
   (`BloodPrincesTanks.cpp`). Review: this covers iccn2, iccn17 and
   iccn23, where Taldaram was off the owner too when it taunted Valanar.
   In iccn13, iccn25 and iccn28 Taldaram was on the owner then (iccn25
   1.13 s) and turned on a healer 2-3 s later with the taunt on cooldown:
   the thin `lead` of r12, still open.

Not root-caused: `kinetic bombs` (164 landings, mixed: 64 with the duty
bot out of reach as the window opened, in-reach late or missing casts),
`lance externals`, `aura mastery`, `inferno away`, `hymn on landing`,
`keleseth heals`, nucleus stacks and thefts. `vortex spread` is capacity
(Q14).

**Changed** (`src/Ai/Raid/ICC/BloodPrinces/`, nothing shared):
`BloodPrincesStands.cpp`/`.h` (rest), `BloodPrincesVortex.cpp`/`.h`
(dodge reach, hold, `rejoin`), `BloodPrincesTriggers.cpp`,
`BloodPrincesActions.cpp`, `BloodPrincesTanks.cpp` (taunt order),
`BloodPrincesDefinition.cpp` (two rows). Reader: `--prison` (out of
`--summary`), `bpc.dodge` `rejoin`, `bpc.rest`, with tests.

**Next window should show:** `--prison` `rest` time on non-owners, their
Prison mostly knockbacks and duty walks, and 25H Prison deaths far under
272; `--guide` `vortex dodge` passing most pulls and `--spread` `rejoin`
dodges with no melee hit right after a dodge; `opening` failing at most 3
25N pulls, none with Taldaram on a healer as the owner's taunt goes out;
25N at the done rule; 25H prince damage not lower (melee held off a
vortex).

**Questions:**

- Q13: paired swings killed Valanar's tank in 14 of 30 25H pulls,
  decision 137's trigger. Back to decision 18's split (a tank each on
  Valanar and Taldaram, a DK DPS stand-in on Keleseth; 13 kills on
  `f1cd37a61`, 0 since)? Recommend the split at 25H.
- Q14: at 25 only stage nodes 44-46 are free within 28 yd of the melee
  west of Valanar, so 5 of 8 melee runners share ranged nodes in an
  Empowered Shock Vortex. (a) Runners without a free node run past his
  30 yd, (b) more stage nodes once navprobed, (c) ranged farther out in his
  phase. Recommend (a).
- Q15: should a prince's owner rest too? Keleseth's took 33.2M of Prison
  over 30 25H pulls, 73% from walks at 6 stacks or more. Recommend resting
  at 6 stacks outside his phase, nucleus walks included, decided with Q9.
