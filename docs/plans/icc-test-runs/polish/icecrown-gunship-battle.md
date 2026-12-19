# Polish log: Icecrown Gunship Battle (25N, 25H)

Trace slug `icecrown-gunship-battle`, raids `iccn` (25n) and `icch` (25h), DC
scenario `icc-gunship`: Marrowgar and Deathwhisper set done, every member
boarded on the docked raid ship, Muradin's gossip starts the battle. Every pool
is Alliance, so the raid fights from the Skybreaker and boards Orgrim's Hammer;
the Horde side (boarding the Skybreaker) is never pulled. Reader
`tools/botobs/bosses/icecrown_gunship_battle.py` (`--summary` runs `--cleave`:
each Cleave's chain victims by stand and their distance from his target;
`--boarding` per freeze the tank's go, the hold, the party's go, the return;
`--guide` his Cleave target never within 10 yd of a landing-point healer, and
no boarding-party burst before the first mage dies but on him;
`--burst` damage dealers' burst casts by pick, the gate's holds, the boarding
party's casts and holds until the first mage, lust;
`--decks`, `--targets`, `--cannons`, `--dodges`, `--defensives`), tests in
`tools/botobs/tests/test_icecrown_gunship_battle.py`. Mechanics, decisions and
coordinates: `docs/raids/icecrown-citadel/icecrown-gunship-battle.md`; the
server's fight model: `docs/plans/icc-test-runs/facts/icecrown-gunship-battle.md`.
Older rounds: [history](history/icecrown-gunship-battle.md).

## State

**Fight model.** The raid shells the enemy ship from its cannons until Below
Zero freezes them (first near 25 s, then 30-33.5 s after each freeze mage
dies); the board tank rocket-jumps to the enemy deck at once, the party follows,
the melee kill the freeze mage, everyone jumps home. The enemy captain (36939
Saurfang on Orgrim's Hammer) attacks only players on his deck, never dies,
stacks Battle Fury per hit (retreat at +200%) and casts Cleave 15284, which
chains to the 2 players nearest his target within 10 yd of it in his front
half. Boarders (from 0:11, every 60 s), gunners and mortars hit the home deck;
they killed 1 bot in 60 pulls on `8a026e2a0`. Only the captain is
boss-flagged. What kills raids: Cleave and his melee on the boarding party.

**Status on `670b6c835`** (R2). Done rule met at all four difficulties. 25N:
clean A 10, B 10, C 10, kill median 1:40, median deaths 0. 25H: 10, 10, 10,
2:30, 0. 10N 30 of 30 clean, 1:29; 10H 29 of 30 (icch4 A, 7 deaths), 2:13.
`--guide` captain off the landing passes 118 of 120 (fails 25H icch10, 10H
icch4); burst saved for the mage (written in R3, its hold not in this build)
fails 119 of 120.

**Open failures, ranked** (pulls failing on `670b6c835`, 120 pulls):

1. Boarding party's burst spent before the first mage (decision 297): 119 of
   120. Before the first thaw the party cast 25N 525 personal bursts, 38 on
   the mage from his deck (25H 601 and 100, 10N 229 and 36, 10H 226 and 26);
   in 25-man most at 0:05-0:09 on an axethrower out of melee reach. R3 fix.
2. Melee burst on an out-of-reach gunner: a melee dealer on the raid's deck
   with no pick (`gsb.target` `none`) takes an axethrower as generic target,
   and the base gate releases on the current target, not the pick. Before the
   first thaw R3's hold covers it (all melee dealers board); after it, 246
   boarder casts on gunners in 25N (decks not split). Not fixed: outside R3's
   task.
3. Party boards before a tank holds him, at the 15 s no-hold clause: 25N 19 of
   45 freezes, 25H 23 of 59, 10N 16 of 39, 10H 23 of 54 (about 40%, as on
   `81843dbe3`). Most deaths fall in these freezes. Not root-caused.
4. His Cleave and melee on non-tanks: 25N 8 deaths in 5 pulls, 25H 7 in 2, 10N
   3 in 1, 10H 11 in 3 (icch4 7); boarders on his deck in freezes a tank held
   at +22 to +51 s or never. Not root-caused.
5. Lust at the boarding (tactic table assumption 2): Heroism in 11 of 120
   pulls (25N 6 at 1:14-2:34, 25H 0, 10N 3, 10H 2). Not root-caused.
6. Cleave target within 10 yd of the landing point: `--guide` FAIL 2 of 120.

**Fixes in place.**

- R1 near-rail tank spot (decision 286): Hammer (26, 24, 36.1), Skybreaker
  (0, -20.5, 20.6), transport-local. Works: guide 116 of 120 (0 of 54
  before), Cleave deaths 25N 138 to 27, 25H 42 to 12; no board tank fall.
- R1 landing-clear wait (12 yd, cap 30 s): neutral, kept. Party go a median
  12.5-14.8 s after a freeze, the 30 s cap never fired.
- R2 personal burst released (decision 295): the base gate's personal-only add
  list holds both sides' freeze mage, gunners, mortars and boarders; lust and
  Hysteria untouched. Works: every damage dealer casts in every pull, the
  captain took 34 of 2063 casts in 25N (149 of 150 before); Heroism 11 of 120.
- R3 boarding party's burst saved for the first mage (decision 297): the
  Gunship burst window (`IccGunshipBurstWindow`) lets a boarding damage
  dealer's burst but lust through only on the freeze mage from his deck until
  the first freeze ends. Not run yet.

**Tried and rejected.**

- Tank spot on the mage side of the landing point (-x on the Hammer): no trace
  shows a player on that deck, he would be dragged past the landing point from
  his post, and he would face the landing (about 147 degrees local).
- Turning him by hand to face the rail: the spot does it, since he comes from
  his post and faces the rail on arrival (97-126 degrees against the rail's 90
  on the Hammer, 234-264 against 270 on the Skybreaker).
- Releasing the adds through the existing `AllowBurstOnAdds`: it releases lust
  and Hysteria too whenever the main tank's victim is a listed add, and the
  board tank (the main tank) holds the boarders from 0:12, so Heroism would
  leave the boarding.
- Releasing only the mage, gunners and mortars: home ranged would still hold,
  since they pick a gunner 22-31 s of a pull and boarders or nothing the rest.

**User answers in force.**

- 275, 285: Gunship polishes on the boarding party's Cleave deaths.
- 286: the board tank holds the captain on the near rail about 15 yd from the
  landing point `(lane may tune)`, his face toward the rail; the board healers
  keep the landing point.
- Tactic table: home ranged kill boarders on the raid's deck before the
  axethrowers; Heroism at the first boarding.
- 295: personal burst is used in the fight, not held (vetoes assumption 3).
- 297: the boarding party's personal burst waits for the first enemy mage
  instead of the boarders at about 0:12 (amends 295 for the boarding party).
- Done call: done on `81843dbe3`, all four difficulties met the done rule.

**Open questions.** None.

## Round 3 (on `670b6c835`)

**Read.** `w173-icecrown-gunship-battle-25n-job1.md`, `-25h-job2.md`,
`-10n-job3.md`, `-10h-job4.md`: 30 pulls each on `670b6c835`, all traced; every
pull through `--burst`, `--guide`, `--boarding`; each damage dealer's burst
cast against its snapshot target, deck and duty, and each death against the
victim's `gsb.board` and deck (scratch).

**Deaths.** 25N: melee 5, Cleave 3: iccn15 (C) 3, iccn23 (B) 2, iccn5 (B),
iccn7 (A), iccn16 (A) 1. 25H: melee 4, Cleave 3: icch20 (B) 4, icch8 (B) 3.
10N: iccn5 (B) 3. 10H: Cleave 8, melee 3: icch4 (A) 7, icch26 (B) 3, icch28
(A) 1. Every victim was on the enemy deck but iccn7's (Cleave at 1:07, its
deck `falling`), mostly
in freezes a tank held at +22 to +51 s or never (iccn15, icch4); iccn15's
three and icch4's 0:59 deaths came after the party's `back`, under an unheld
captain, none after an Army of the Dead channel.

**Verdict on R2.** The release works, per composition every damage dealer
cast personal burst in every pull (25-man 180 of 180, 10-man 60 of 60); the
captain took 25N 34 of 2063 casts, 25H 22 of 2441, 10N 12 of 603, 10H 12 of
725 (149 of 150 before). Heroism 11 of 120 pulls (8 before). Deaths 25N 39 to
8, 25H 17 to 7, 10N 1 to 3, 10H 8 to 11 (one build, no trend); kill median
25N 1:52 to 1:40, 25H 2:32 to 2:30, 10N 1:32 to 1:29, 10H 2:15 to 2:13. Against
the expected "boarding party on boarders or the mage": in 25-man it mostly
cast on axethrowers out of reach (failure 2).

**Task: decision 297.** The party's burst before the first thaw (failure 1):
in 25-man it goes at 0:05-0:09, before the first boarders. A melee boarder
with no boarder on deck has pick `none` (`ResolveTarget`,
`GunshipTargets.cpp`), the generic target takes an axethrower on the enemy
ship, and the base gate releases on that current target, a listed gunner
(`BurstWindowStrategy.cpp:75`), 400 casts from the raid's deck in 25N, 418 in
25H. In 10-man the first casts go on the first boarders at 0:14.

**Fix.** `IccGunshipBurstWindow` (`GunshipBoarding.cpp`, declared in the new
folder face `Gunship.h`, a `HookRows()` row in `ICCSeams.cpp`): until the
first freeze ends (`GsbState::thawed`, latched in `UpdateFreeze`), a damage
dealer that boards at a freeze (`BoardsAtFreeze`, split out of
`InBoardingParty`: boarder, melee cannoneer, ranged when no melee dealer
exists) gets `allowAll` only while its current target is the freeze mage
(`state.mage`) and it stands on his deck. Lust passes; Hysteria, potions and
trinkets wait with the rest. From the first thaw R2's release holds unchanged.
Shared code: one row in `ICCSeams.cpp`, read only while the Gunship is live,
so no other boss changes. The reader gains `party_burst`, a `--burst` line and
the `--guide` check, with tests.

**Next window should show:** "burst saved for the mage" passing in every
pull, `icc burst window` hold rows on the party, its pre-thaw casts on the
mage; the first freeze shorter than now (median 25N 34.3 s, 25H 35.8, 10N
27.3, 10H 29.9); done rule still met at all four, deaths not up (25N 8, 25H 7,
10N 3, 10H 11), Heroism about 11 of 120.

**Retunes and back-outs.** None: the hold is the user's decision.

**Questions.** None.
