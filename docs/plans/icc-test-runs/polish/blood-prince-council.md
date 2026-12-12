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

**Compositions on `5d8570dba`** (10 pulls per design; Valanar's tank holds
Taldaram at both difficulties): 25N kills 29, clean A 10, B 9, C 10, under
the done rule (also met on `f12edcb70`, `4f95646ef`, `ba0a7ffd7`,
`f1cd37a61`). 25H kills A 1, B 2, C 1, clean B 1 (none on `f12edcb70`;
kills A 4, B 4, C 5 on `f1cd37a61` under decision 18's split). 25H pulls
ran longer (median 4:02, 2:34 on `f12edcb70`). 25N clean over the builds,
oldest first: A 7, 8, 9, 7, 10, 7, 7, 8, 10; B 6, 9, 7, 9, 10, 6, 9, 10, 9;
C 6, 10, 8, 10, 8, 9, 7, 10, 10.

**Open failures, ranked by pulls missed** (decision 131; `--guide` FAIL of
30, 25N/25H, on `5d8570dba`; deaths a pull 25N/25H):

1. `vortex spread` 30/30: capacity, about 15 knockbacks a cast (Q14).
2. `shadow prison` -/29; Shadow Prison deaths -/3.2 (9.1 before the r13
   rest), now mostly owners (Q15) and stand-ins (decision 154, r14).
3. `kinetic bombs` 28/29; Kinetic Bomb deaths -/1.1.
4. `vortex dodge` 21/25: the stack knocked in by bomb landings; Shock
   Vortex -/0.2, Empowered Shock Vortex 0.1/0.3.
5. Prince melee at 25H: `tank jobs` 0/25 and `prince holds` 0/21 read the
   tanks' deaths (paired swings, Q13). Taldaram melee 0.5/9.8, Valanar
   melee 0.4/7.9.
6. `lance externals` 10/24, `aura mastery` 18/20, `inferno away` 21/15,
   `hymn on landing` 19/8, `keleseth heals` 2/15; Empowered Shadow Lance
   0.3/3.0, Flames 0.2/1.7, Shadow Lance -/1.0.
7. `nucleus thefts` 8/12, `nucleus stacks` 7/10, `opening` 5/9 (r14),
   `stair-top tanks` 2/11, `stacks` 1/7, `inferno soak` 1/2, `divine
   guardian` 0/1.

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
- r13: heroic Shadow Prison rest for non-owners (`bpc.rest`): held (25H
  Prison deaths 272 to 96). Melee dodge into melee range, reach held near a
  vortex, `rejoin`: partial (hits a vortex 25N 4.06 to 2.54, 25H 2.83 to
  2.67). Idle princes taunted first: not enough (`opening` 6 to 5, 8 to 9).
- r14: taunts by the spell's reach, waiting for an idle prince walking in;
  a paladin owner's Righteous Defense with its taunt on cooldown; the
  heroic stand-in stays (decision 154). Pending.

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
it applies to (a wrong check is fixed in the reader); 153, the Inferno
keep-out stays; 154, the heroic stand-in with one living tank stays where
its last grab left it, walking only for nuclei and back into healer reach
(built r14).
Done call: 8 of 10 clean per roster design at 25N and 25H, then the 10N and
10H checks.

**Open questions:** none. Answered, to build: Q13 (plan decision 161),
Q14 as (b) more stage nodes, navprobed before the merge (162), Q15 (163).

## Round 14 (build `5d8570dba`)

Read: window reports `w149-blood-prince-council-25n-job3.md` and
`-25h-job4.md` (60 pulls); every trace through `--guide` against
`f12edcb70`'s, `--landings`, `--prison`, `--standins`; prince victims,
positions and taunt casts over the first 15 s of every failing `opening`
pull (now `--opening`).

**Deaths** (25N/25H, 30 pulls each): Taldaram melee 16 (6 pulls, first at a
median 0:04: the opening)/294 (28),
Valanar melee 13 (1, the iccn14 wipe)/237 (29), Shadow Prison -/96 (29),
Empowered Shadow Lance 8/90, Flames 7 (3)/50, Kinetic Bomb -/34, Shadow
Lance -/30, Empowered Shock Vortex 3/10, Glittering Sparks -/9, Shock
Vortex -/7.

**Verdict on r13** (by mechanic): Prison rest held (25H deaths 272 to 96,
non-owners resting 50-71 s each); what is left lands on owners (tanks,
Keleseth's bear up to 51 stacks, 55% of it after nucleus walks: Q15) and
stand-ins. Dodge into melee range partial: hits a vortex 25N 4.06 to 2.54
(`vortex dodge` failing 24 to 21), 25H 2.83 to 2.67 (22 to 25). Taunt
order not enough: `opening` 6 to 5 at 25N, 8 to 9 at 25H. 25N clean A 10,
B 9, C 10; 25H 4 kills, one clean.

**Stuck check:** `opening` is now picked a third round (r12 `lead`, r13
order, r14 reach and cooldown): still failing next round means stuck.
Prison was picked once (r13) and fell by two thirds.

**Picked:**

1. Opening (5/9). Two modes. (a) Design B (iccn17, 23, 29, icch2): healing
   threat (iccn17 Empowered Renew at 0.28 s) turns all three or Valanar and
   Taldaram on a healer at 0.4-0.8 s; the warrior's taunt at about 0.9 s
   goes to Valanar, as Taldaram stands 30.3-33 yd off, 5 yd behind him,
   outside `GetBpcPrinceToTaunt`'s exact 30 yd; Taldaram stays on healers
   until the next taunt at 6-7 s (iccn17: one 51k swing). (b) Design A
   (iccn19, 28; icch1, 4, 10, 13, 16, 19, 28): Valanar turns on the
   enhancement shaman (every 25H A pull) or a felguard at about 1 s, the
   paladin's Hand of Reckoning goes to him, Taldaram leaves for a healer
   1.8-3.8 s in with the taunt on cooldown and stays until 6.2-8.3 s. Fix
   (`BloodPrincesTanks.cpp`): the taunt reads its spell's reach with both
   combat reaches; while an idle prince on the empowered one's victim is
   still moving within 5 yd past that reach, the taunt waits for it;
   with the class taunt on cooldown a paladin owner casts Righteous
   Defense (31789, 8 s, 40 yd) on the member its prince is on, idle first,
   only while every attacker of that member is its own prince (it taunts
   all of them). Warriors' Mocking Blow stays unused (Known gaps).
2. Decision 154 (the user's answer to Q9). 25H stand-ins held Keleseth 63
   times (median 10.8 s); 37 died holding him, 8 to Shadow Prison (icch18
   71.8 s, icch25 162.1 s at 4-6 stacks), 11 to Empowered Shadow Lance.
   Fix (`BloodPrincesStands.cpp`, `BloodPrincesDefinition.cpp`): on heroic
   a non-tank holding Keleseth skips the walk to his spot while a healer
   stands within 36 yd (38 once staying), and `icc bpc stand-in stay`
   blocks its reach and charge; nucleus walks unchanged.

Not root-caused: `kinetic bombs` (landings 25N 67: duty bot in reach and
cast within 2 s 21, out of reach and cast within 2 s 16, out and late 8,
out and no cast 7; 25H 118: out and no cast 32, in reach and no cast 26,
in reach and cast within 2 s 24), `hymn on landing` 25N 11 to 19 (one
build), `lance externals`, `aura mastery`, `inferno away`, `keleseth
heals`, nucleus stacks and thefts. `vortex spread` is capacity (Q14);
25H `tank jobs` and `prince holds` read tank deaths (Q13).

**Changed** (`src/Ai/Raid/ICC/BloodPrinces/`, nothing shared):
`Jobs/BloodPrincesTanks.cpp`/`.h` (reach, wait, `GetBpcDefenseTarget`),
`Jobs/BloodPrincesCommon.h` (the spell id), `Classes/BloodPrincesActions.cpp`
and `BloodPrincesTriggers.cpp` (Righteous Defense through `icc bpc prince
taunt`), `Jobs/BloodPrincesStands.cpp`/`.h` and `BloodPrincesDefinition.cpp`
(decision 154). Reader: `--opening` (out of `--summary`), with tests.

**Next window should show:** `--opening` Taldaram off a tank about 1 s at
most, Righteous Defense casts in A and C openings, `opening` failing at
most 2 pulls a difficulty; `--standins` heroic stand-ins holding longer,
Shadow Prison deaths on them under 8 and `--prison` their walks mostly
nucleus walks; `--flicks` Keleseth not leaving a staying stand-in for a
healer; 25N at the done rule; 25H Prison deaths at most 96.

**Questions** (open since round 13, not built):

- Q13: paired swings killed Valanar's tank in 14 of 30 25H pulls on
  `f12edcb70`, decision 137's trigger; on `5d8570dba` prince melee killed
  531 at 25H. Back to decision 18's split (a tank each on Valanar and
  Taldaram, a DK DPS stand-in on Keleseth)? Recommend the split at 25H.
- Q14: 5 of 8 25-man melee runners share ranged nodes in an Empowered
  Shock Vortex. (a) Runners without a free node run past his 30 yd, (b)
  more stage nodes once navprobed, (c) ranged farther out in his phase.
  Recommend (a).
- Q15: should a prince's owner rest at 6 Shadow Prison stacks too?
  Recommend resting outside his phase, nucleus walks included.

