# Polish log: Icecrown Gunship Battle (25N, 25H)

Trace slug `icecrown-gunship-battle`, raids `iccn` (25n) and `icch` (25h), DC
scenario `icc-gunship`: Marrowgar and Deathwhisper set done, every member
boarded on the docked raid ship, Muradin's gossip starts the battle. Every pool
is Alliance, so the raid fights from the Skybreaker and boards Orgrim's Hammer;
the Horde side (boarding the Skybreaker) is never pulled. Reader
`tools/botobs/bosses/icecrown_gunship_battle.py` (`--summary` runs `--cleave`:
each Cleave's chain victims by stand and their distance from his target;
`--boarding` per freeze the tank's go, the hold, the party's go, the return;
`--guide` his Cleave target never within 10 yd of a landing-point healer;
`--burst` damage dealers' burst casts by pick, the gate's holds, lust;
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

**Status on `81843dbe3`** (R1). Done rule met at all four difficulties. 25N:
clean A 9, B 9, C 9, kill median 1:52, median deaths 0. 25H: 10, 9, 10, 2:32,
0. 10N and 10H: 30 of 30 clean, 1:32 and 2:15. `--guide` passes 116 of 120
(fails 25N iccn30; 25H icch17, icch18, icch23).

**Open failures, ranked** (pulls failing on `81843dbe3`, 120 pulls):

1. Personal burst held all fight (decision 295 vetoes it): no personal
   cooldown cast on an add in 120 of 120; 149 of 150 burst and potion casts
   (33 pulls) went on the captain, by bots whose pick was `none`. R2 fix.
2. Party boards before a tank holds him, at the 15 s no-hold clause: 25N 18
   of 44 freezes, 25H 24 of 56, 10N 17 of 42, 10H 21 of 52 (R1's wait did not
   change the share). Deaths low; not root-caused.
3. His Cleave and melee on non-tanks: 25N 39 deaths in 5 pulls (35 in iccn4,
   iccn26, iccn30, kills past 4:15), 25H 17 in 4 (11 in icch23), 10H 8 in 5;
   chain victims mostly 0-4 yd from his target. Not root-caused.
4. Lust at the boarding (tactic table assumption 2): Heroism in 8 of 120
   pulls, at 0:53-2:40; the shamans' lust node first arms about 1:10 (iccn1).
   Not root-caused.
5. Cleave target within 10 yd of the landing point: `--guide` FAIL 4 of 120.

**Fixes in place.**

- R1 near-rail tank spot (decision 286): Hammer (26, 24, 36.1), Skybreaker
  (0, -20.5, 20.6), transport-local. Works: guide 116 of 120 (0 of 54
  before), Cleave deaths 25N 138 to 27, 25H 42 to 12; no board tank fall.
- R1 landing-clear wait (12 yd, cap 30 s): neutral, kept. Party go a median
  12.5-14.8 s after a freeze, the 30 s cap never fired.
- R2 personal burst released (decision 295): the base gate's personal-only add
  list holds both sides' freeze mage, gunners, mortars and boarders; lust and
  Hysteria untouched. Not run yet.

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
- Done call: done on `81843dbe3`, all four difficulties met the done rule.

**Open questions.**

- Q1 (R2), the boarding party's burst: it now goes on the first boarders at
  about 0:12 and is mostly still cooling down when the party reaches the first
  freeze mage (about 0:30). Should the boarding party keep its personal burst
  for the mage, everyone else spending theirs on what they fight? Recommended:
  yes. The mage's death ends the freeze, so his kill time is the fight's pace;
  boarders killed 1 bot in 60 pulls.

## Round 2 (on `81843dbe3`)

**Read.** `w164-icecrown-gunship-battle-25n-job1.md`, `-25h-job2.md`,
`w165-icecrown-gunship-battle-10n-job1.md`, `-10h-job2.md`: 30 pulls each on
`81843dbe3`, all traced; every pull through `--guide` and the new `--burst`;
per freeze hold, party go and falls from `boarding()` and `gsb.deck` on all
120 (scratch); `--targets`, `--duties` on 25N iccn1 and iccn26; burst casts'
snapshot targets on the 33 pulls with one.

**Deaths.** 25N: Cleave 27, his melee 12: iccn4 (A) 9, iccn26 (B) 10, iccn30
(C) 16, iccn5 (B) 3, iccn7 (A) 1. 25H: Cleave 12, melee 5: icch23 (B) 11,
icch17 (B) 4, icch18 (C) 1, icch21 (C) 1. 10N: melee 1 (iccn30). 10H: melee
5, Cleave 3: icch20 (B) 3, icch26 (B) 2, icch6 (C), icch17 (B), icch23 (B) 1.

**Verdict on R1.** The spot works, per composition `--guide` pass: 25N A 10,
B 10, C 9; 25H A 10, B 8, C 9; 10N and 10H 10 each. No board tank fell. The
landing-clear wait did not move the hold before the party: the party still
went first at the 15 s clause in about 40% of freezes at every difficulty
(25N 18 of 44, 25H 24 of 56). Neither back-out fired (median go 12.5-14.8 s,
30 s cap 0).

**Task: decision 295.** `HoldBurstUntilTankEngagedMultiplier`
(`BurstWindowStrategy.cpp:63-79` before R2) zeroes every burst action of a
grouped bot whose target is not boss-flagged, under `BurstOnBossOnly`. The
trace's unit rows flag only the captain (`b` 1); the Battle-Mage, Axethrower,
Rocketeer, Reaver and Sergeant are `b` 0. `--burst` on all 120: no personal
cooldown cast on an add; the gate wrote 393-1718 veto rows a 25-man pull
(68-282 at 10) on damage dealers' personal cooldowns, by pick e.g. iccn1
boarder 284, none 134, mage 49, gunner 6. The 150 casts that did go (33
pulls, the first at 0:48-2:13) hit the captain in 149, by bots whose pick was
`none`: the generic target took him.

**Fix.** A second entry list in the shared gate: `AllowPersonalBurstOnAdds`
and `PersonalBurstAllowedOnAdd` (`BurstCooldowns.{h,cpp}`); the gate passes a
DPS bot's burst action on a listed target unless it is lust or Hysteria
(`forOthers`). `AddSC_IccGunshipBotScripts` (`GunshipCommon.cpp`, called from
`ICCScripts.cpp`) lists both sides' freeze mage, gunner, mortar, marine or
reaver and sergeant. Lust stays as it was: it reads the main tank's victim,
and he holds boarders. Offensive potions stay boss-only (their trigger).
Shared code: `BurstCooldowns.{h,cpp}`, `BurstWindowStrategy.cpp`; only units on
the new list change, and only Gunship entries are on it, so no other fight
changes. The reader gains `--burst`.

**Next window should show:** `--burst` in every pull: personal casts on add
picks (25-man most of the 18 damage dealers, the home ranged within 0:15 on
boarders or gunners, the boarding party on boarders or the mage); captain
casts near 0; Heroism in about as few pulls as now (lust unchanged); done rule
still met at all four with deaths not up (25N 39, 25H 17, 10N 1, 10H 8).
Watch: a damage dealer dying on the enemy deck after its party's `back`
(Army of the Dead's 4 s channel).

**Retunes and back-outs.** None: the release is the user's decision.

**Question.** Q1 in State.
