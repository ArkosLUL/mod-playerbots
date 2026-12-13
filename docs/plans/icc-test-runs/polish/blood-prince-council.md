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
three. Roster at normal (decisions 79, 80): the second tank (A: blood DK, B
and C: bear druid) on Keleseth at the stair foot, the main tank on Valanar
and Taldaram on top of the stairs. At 25H (decision 161, r15) the main tank
on Valanar, the second on Taldaram at node 5, a stand-in on Keleseth. The
stand-in (also with one living tank): DK DPS, paladin DPS, warlock, other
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

**Compositions on `852104884`** (10 pulls per design; Valanar's tank holds
Taldaram at both difficulties): 25N kills 30, clean A 10, B 10, C 10, under
the done rule (also met on `5d8570dba`, `f12edcb70`, `4f95646ef`,
`ba0a7ffd7`, `f1cd37a61`). 25H kills A 1, B 0, C 3, none clean (kills 1, 2,
1 on `5d8570dba`; A 4, B 4, C 5 on `f1cd37a61` under decision 18's split,
built again in r15). 25N clean over the builds, oldest first: A 7, 8, 9, 7,
10, 7, 7, 8, 10, 10; B 6, 9, 7, 9, 10, 6, 9, 10, 9, 10; C 6, 10, 8, 10, 8,
9, 7, 10, 10, 10.

**Open failures, ranked by pulls missed** (decision 131; `--guide` FAIL of
30, 25N/25H, on `852104884`; deaths a pull 25N/25H):

1. `vortex spread` 30/30: capacity. Nodes 48-49 (r15, decision 162) are
   all the lattice allows; about half the melee runners share (Q16).
2. `kinetic bombs` 29/30; Kinetic Bomb deaths -/0.7.
3. `vortex dodge` 25/23; Shock Vortex -/0.4, Empowered Shock Vortex
   0.03/0.5.
4. `shadow prison` -/27; deaths -/3.6, owners 30 of 107 (decision 163,
   r15).
5. Prince melee at 25H: `tank jobs` 0/25, `prince holds` 0/20; pairs killed
   Valanar's tank in 14 of 30 25H pulls (decision 161, r15). Taldaram melee
   0.2/9.6, Valanar melee 0.3/8.7.
6. `aura mastery` 22/21, `inferno away` 20/17, `lance externals` 12/22,
   `hymn on landing` 17/13, `keleseth heals` 2/16; Empowered Shadow Lance
   0.03/3.3, Shadow Lance -/1.0, Flames -/0.8.
7. `stair-top tanks` 3/10, `stacks` 0/8, `nucleus thefts` 4/8, `nucleus
   stacks` 5/5, `opening` 2/3 (stuck after r12-r14), `inferno soak` 0/2.

**Fixes in place** (each held unless said):

- r1-r2: nuclei grabbed by a damaging spell; hands off (nucleus the
  owner's, bomb its shooter's and duty pet's in the window), room box pick,
  Starfall and non-tank Death and Decay blocked. Thefts not down then.
- r3: bomb height over its own target, in-reach shooter first, walk into
  reach before the window, DoTs on attackers and Blade Flurry held.
- r4: heroic split (decision 18). Replaced in r10 by decisions 79-80; back
  at 25H in r15 (161).
- r5: a stand-in with a nucleus in reach holds still for its hit.
- r6: Keleseth's melee owner let go at 15 yd; a ball on a bot's totem or
  minion chases that bot.
- r7: stand-in order DK, paladin, warlock (decision 32).
- r8: grab casts face the nucleus; no Hand of Protection on an owner; pet
  splash autocasts held within 12 yd of a nucleus.
- r9: Keleseth's owner walks for nuclei in his phase too.
- guide: lance externals, Aura Mastery at Inferno balls, Divine Sacrifice
  at Empowered Shock Vortex, other tanks' area hits held near nuclei, the
  Inferno victim's straight step away, a heroic button on lethal Shadow
  Prison moves. `divine guardian` held (60 of 60 on `852104884`); the rest
  still fail in a third to most pulls (list above).
- r10: stacks, stair-top tanks, opening spots, Keleseth heal focus, Divine
  Hymn after landings, Nitro Boosts.
- r11: Taldaram on Valanar's tank at normal: held (`tank jobs` 30/30 25N).
  Stair-top tank at a vortex's edge and reader rules: held. Hymn stops a
  moving priest: partial.
- r12: Misdirection and Tricks of the Trade blocked: held. Inferno
  keep-out and wait: held (25N Flames deaths 108 to 14). A ball victim
  moves only for its ball: `inferno away` unchanged. `lead`: partial.
- r13: heroic Shadow Prison rest for non-owners: held (25H Prison deaths
  272 to 96, 107 on `852104884`). Melee dodge into melee range, `rejoin`:
  partial. Idle princes taunted first: not enough.
- r14: taunts by the spell's reach and waiting, Righteous Defense: partial
  (`opening` 5 to 2, 9 to 3; design A 0 at both). Heroic stand-in stays
  (decision 154): held (Prison deaths on stand-ins 6, target under 8).
- r15: decisions 161 (25H split), 162 (stage nodes 48-49), 163 (owners
  rest), reader `tank jobs` counting Keleseth's stand-in. Pending.

**Tried and rejected:**

- Taunting nuclei (pre-r1): a taunt lends one for 3 s, then it drifts to a
  healer.
- Holding Keleseth's tank's area damage (r2 review): a held nucleus loses
  about 2.5% health a second whoever holds it against 1% untouched, and no
  Swipe landed on one on `6fb528b18`, so it only cost the tank threat.
- A DPS warrior on Taldaram (r10, decision 79): one swing of his out-hits
  its health; it died in all 60 pulls on `f094c7a60`. Backed out at normal
  (80, r11) and heroic (137, r12).
- One tank on Valanar and Taldaram at 25H (137, r12-r14): paired swings
  killed it in 14 of 30 pulls on `f12edcb70` and on `852104884`.
- `opening` (r12 `lead`, r13 order, r14 reach and Righteous Defense):
  stuck, 5 of 60 left on `852104884`: Valanar's tank dead under both
  princes at 0:03-0:04 in 4 (the 3 at 25H now split), a taunt-cooldown
  gap in 1 (iccn27).

**User answers in force:** the ICC decisions in `icc-test-runs.PLAN.md`: zone
buff off; 7, two tanks for every boss but Deathwhisper; 61, five healers at
25, two tanks and two healers at 10; 23, on normal, while the tank holding
Valanar and Taldaram is over 20 yd off his spot, the healers at his spot walk
to within 36 yd of him; 30, a change runs at every difficulty unless its
mechanic is heroic-only or normal loses by it; 32, the stand-in order; 51,
the stuck rule waived for 25H Keleseth's Empowered Shadow Lance while each
round's fix holds for its own cause; 77, healers and ranged stack in
Keleseth's and Taldaram's phases; 78, Valanar and Taldaram tanked on top of
the stairs; 79, a tank on Keleseth (the blood DK where a design has one),
the other on Valanar; 80, Taldaram on Valanar's tank at normal; 111,
opening spots before the pull; 112, healers focus Keleseth's tank early;
113, a priest's Divine Hymn after a bomb landing; 114, Nitro Boosts only
where the run decides a death; 131, every mechanic in every pull: polished
only when the done rule holds and every `--guide` check passes in every pull
it applies to (a wrong check is fixed in the reader); 153, the Inferno
keep-out stays; 154, the heroic stand-in stays where its last grab left it,
walking only for nuclei and back into healer reach; 161, 25H split (a tank
each on Valanar and Taldaram, a DK DPS stand-in on Keleseth); 162, more
stage nodes within reach, navprobed before the merge; 163, an owner rests at
6 Prison stacks outside Keleseth's phase, nucleus walks included (all three
built r15).
Done call: 8 of 10 clean per roster design at 25N and 25H, then the 10N and
10H checks.

**Open questions:** none; Q16 (round 15) answered by plan decision 185,
the 10H tanks by 186.

## Round 15 (build `852104884`)

Read: window reports `w150-blood-prince-council-25n-job3.md` and
`-25h-job4.md` (60 pulls); every trace through `--guide`, `--swings`,
`--standins`, the new `--scatter`; `--opening` on the 5 failing pulls;
scratch scans of 25H Prison damage and deaths by owner, lattice holes near
the melee stand and bot ground samples at each.

**Deaths a pull** (25N/25H): Taldaram melee 0.17/9.6, Valanar melee
0.27/8.7, Shadow Prison -/3.6, Empowered Shadow Lance 0.03/3.3, Shadow Lance
-/1.0, Flames -/0.8, Kinetic Bomb -/0.7, Empowered Shock Vortex 0.03/0.5,
Shock Vortex -/0.4. 25H: 26 wipes at 29-33 deaths, kills with 8-13.

**Verdict on r14:** `opening` partial: 25N 5 to 2 (B iccn23 a paired
swing at 0:04; C iccn27 Righteous Defense at 1.3 s, Taldaram on healers
4.5-8.2 s), 25H 9 to 3 (B icch26, icch29 paired swings at 0:03; C icch12
the tank under both princes at 0:04.5); design A clean at both. Decision
154 held: 6 stand-in Prison deaths. 25N clean A 10, B 10, C 10.

**Stuck check:** `opening` picked r12-r14 and still failing: stuck, not
picked; 4 of its 5 are Valanar's tank dying under both princes, the 3 at
25H now split by 161.

**Built** (the user's answers):

1. Decision 161. `--swings`: pairs killed Valanar's tank in 14 of 30 25H
   pulls (A 5, B 5, C 4; icch26 0:03.558 39.2k + 38.7k against 60.7k),
   over the quarter. `AssignTanks` (`Jobs/BloodPrincesTanks.cpp`) takes
   `SplitsPrincePair` (heroic and 25-man): with two living tanks the first
   holds Valanar, the second Taldaram, `PickStandIn` Keleseth unless a third
   tank lives; a lone bot beside a human holds Valanar, the human Taldaram.
   One living tank falls back to both plus the stand-in. 10H keeps one tank
   on both (the decision names 25H). Review: a bot holding Valanar alone
   also keeps node 5 free and in healer reach (`TaldaramOwnSpot`), so a
   human on Taldaram gets the spot a bot would.
2. Decision 162. Holes at least 13.5 yd from every node within 32 yd of
   the melee stand (4675.5, 2762): only (4678.38, 2735.50) and (4701.76,
   2776.00) are lattice points within 28 yd of Valanar's spot; (4701.76,
   2749.00) has no ground sample within 1.5 yd (dais edge), the rest lie
   35.7 yd off. Ground: (4678.67, 2735.52, 362.43) held 2 s on iccn27
   `631_91`, (4678.48, 2735.51, 362.40) on `631_111`; (4702.01, 2776.08,
   364.09) held 1.8 s on icch2 `631_62`, (4701.77, 2776.39, 364.09) on
   `631_86`. In reach at cast start: 48 for 283 of 698 25N and 80 of 607
   25H melee runners, 49 for 205 and 76. Nodes 48 (4678.38, 2735.50,
   362.40) and 49 (4701.76, 2776.00, 364.086) appended to `ICC_BPC_NODES`
   (`Jobs/BloodPrincesCommon.h`); the stage is now every node from
   `BPC_STAGE_FIRST_NODE` 43 (`InMeleeField`, `Jobs/BloodPrincesStands.cpp`),
   so 48 is melee only though not behind his spot.
3. Decision 163. Owners took 20.1M (30%) of 25H Prison damage and 30 of 107
   Prison deaths. `OwnerMayRest` (`Jobs/BloodPrincesStands.cpp`): an owner
   rests outside Keleseth's phase while every prince it owns is on it and a
   healer stands within 38 yd (else 10 s still costs the prince or the
   owner); the rest no longer exempts nucleus walks, which only Keleseth's
   owner has; a resting owner spends no `thrown` Nitro Boosts. Review: the
   rest passes `icc bpc nucleus` with its walk held (`GetBpcNucleusWalk`),
   so a resting spell grabber still casts at a nucleus in reach.
4. Reader: `tank jobs` counts Keleseth on his stand-in (the guide's warlock;
   under 161 it would fail every 25H pull by design); `--scatter` (per
   landing: runners by role, sharing, stage nodes), with tests. Baseline:
   melee runners sharing 367 of 698 (25N), 338 of 607 (25H).

Not root-caused: `kinetic bombs`, `vortex dodge`, `aura mastery`, `inferno
away`, `lance externals`, `hymn on landing`, `keleseth heals`, nucleus
thefts and stacks, 25H `stacks` (8).

**Changed** (`src/Ai/Raid/ICC/BloodPrinces/`, nothing shared):
`Jobs/BloodPrincesTanks.cpp`/`.h`, `State/BloodPrincesTick.cpp`,
`Jobs/BloodPrincesCommon.h`, `Jobs/BloodPrincesStands.cpp`. Reader and
tests as above.

**Next window should show:** 25H `--tanks` Valanar on the main tank,
Taldaram on the second, Keleseth on a DK stand-in from the opening;
`--swings` no killing pair while both tanks live; `tank jobs` and `prince
holds` passing most 25H pulls; more 25H kills than 4. `--scatter` 48 and 49
taken, fewer runners sharing; `vortex spread` still failing (Q16).
`--prison` `rest` on owners outside Keleseth's phase, owner Prison deaths
under 30, 25H Prison deaths under 107. 25N at the done rule.

**Question:**

- Q16: nodes 48-49 are all the lattice fits within reach, so many melee
  runners will still share a node in an Empowered Shock Vortex (53-56% on
  `852104884`); decision 162's aim, none sharing, is out of reach this way.
  The nodes 13.5 yd round Valanar's spot (5, 8, 14, 15; 5 is Taldaram's
  spot at 25H) are ranged nodes and the ones runners share most. (a)
  Runners without a free node run past his 30 yd (only normal's 4.5 s cast
  leaves time), (c) ranged leave those to the melee in his phase, taking
  nodes 20-28 yd off him, or (d) accept the sharing. Recommend (c): 8
  melee then fit on them plus stage nodes 43-49. Answered: plan decision
  185, (c).
