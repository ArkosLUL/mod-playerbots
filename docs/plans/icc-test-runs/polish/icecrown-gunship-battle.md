# Polish log: Icecrown Gunship Battle (25N, 25H)

Trace slug `icecrown-gunship-battle`, raids `iccn` (25n) and `icch` (25h), DC
scenario `icc-gunship`: Marrowgar and Deathwhisper set done, every member
boarded on the docked raid ship, Muradin's gossip starts the battle. Every pool
is Alliance, so the raid fights from the Skybreaker and boards Orgrim's Hammer;
the Horde side (boarding the Skybreaker) is never pulled. Reader
`tools/botobs/bosses/icecrown_gunship_battle.py` (`--summary` runs
`--freezes`, `--jumps`, `--walking` and `--cleave`; `--guide` and `--burst` judge the
landing point and the saved burst; every flag: the boss doc, "What a trace
answers"), tests in `tools/botobs/tests/test_icecrown_gunship_battle.py`.
Mechanics, decisions and coordinates:
`docs/raids/icecrown-citadel/icecrown-gunship-battle.md`; the server's fight
model: `docs/plans/icc-test-runs/facts/icecrown-gunship-battle.md`. Older
rounds: [history](history/icecrown-gunship-battle.md).

## State

**Fight model.** The raid shells the enemy ship from its cannons until Below
Zero freezes them (first near 25 s, then 30-33.5 s after each freeze mage
dies, so a shorter freeze brings the next one sooner by as much). The mage shows
5.4 s before the ice; the board tank jumps to the enemy deck then, the party
right behind him, the damage dealers kill the mage, everyone
jumps home. The enemy captain (36939 Saurfang on Orgrim's Hammer) attacks only
passengers of his own ship on his deck, never dies, stacks Battle Fury per hit
(retreat at +200%) and casts Cleave 15284, which chains to the 2 players
nearest his target within 10 yd of it in his front half. Boarders (from 0:11,
every 60 s), gunners and mortars hit the home deck. Only the captain is
boss-flagged. What kills raids: Cleave and his melee on the boarding party.

**Status.** Every design clears it at both sizes; open for speed and less
walking by decision 456, whose last proposal is round 6: not run.

| Build | Size | Kills | Median | Deaths |
|---|---|---|---|---|
| `670b6c835`, captain fights | 25N | 30 of 30 | 1:40 | 8 in 5 pulls |
| | 25H | 30 of 30 | 2:30 | 7 in 2 |
| | 10N, 10H | 60 of 60 | 1:29, 2:13 | 3 and 11 |
| `9aed8c1b4`, captain ignores boarders | 25N | 30 of 30 | 2:03 | 29 in 17 |
| | 25H | 30 of 30 | 2:37 | 0.4 a pull |
| `2a7609eb6`, round 4 | 25N | 30 of 30 | 1:16 | 7 in 5 of 29 pulls |
| | 25H | 30 of 30 | 1:21 | 3 in 3 |
| `3fdde6d96`, round 5 | 25N | 30 of 30 | 1:16 | 0 |
| | 25H | 30 of 30 | 1:44 | 2 in 1 |
| `cd3671c36`, 462 | 25N | 30 of 30 | 1:16 | 1 |
| | 25H | 30 of 30 | 1:42 | 0 |

Compositions A, B, C at 25H on `2a7609eb6`: 10 of 10 each, 1:21, 1:24, 1:31.

**Open failures, ranked.**

1. **A second full freeze costs 25 s at 25H**: 12 of 30 pulls end before it, at
   1:14 to 1:24, the other 18 at 1:41 to 2:04. The next mage counts from the last
   one's death, so shorter freezes never bring a pull under it. Only more cannon
   fire in the 37 s between would: the 18 end a median 10.9 s after the second
   thaw. R6 cuts the freezes themselves. Not run.
2. The party walks 35 yd around the jump out and 26 around the jump home, and the
   first hit on the mage comes 4.2 s after the ice (25N 4.4).
3. The captain's Cleave on the party: 9 of the 10 dead on `2a7609eb6`.
4. No Heroism: 11 of 120 pulls on `670b6c835`, none in 5 read on `9aed8c1b4`.
   The base gate opens only after a tank held the captain for 3 s.
5. Melee burst on an out-of-reach gunner after the first thaw (25N 246 casts on
   `670b6c835`): the base gate releases on the current target, not the pick.

**Fixes in place.**

- R1 near-rail tank spot (decision 286): Hammer (26, 24, 36.1), Skybreaker
  (0, -20.5, 20.6), transport-local. Works: Cleave deaths 25N 138 to 27, 25H 42
  to 12; no board tank fall.
- R1 landing-clear wait (12 yd, cap 30 s): neutral, kept; since R5 per place.
- R2 personal burst released (decision 295). Works: every damage dealer casts in
  every pull, the captain took 34 of 2,063 casts in 25N (149 of 150 before).
- R3 boarding party's burst saved for the first mage (decision 297). Works: 5 of
  5 pulls read pass.
- R4: the passenger fix, bringing back bots whose jump stops over the gap,
  boarding on the mage's run, late steps out of circles, owned seats. Works:
  25H 2:37 to 1:21, first freeze 34.7 to 17.3 s, fourth cannon 15.8 to 1.3 s.
- R5: jumps up to 39.5 yd from where the bot stands to places on the way to the
  mage, the ship check held off in flight, the landed bot moved to the ship
  below at once. Works: stopped jumps 25% to 2%, the captain first on the tank in
  80 of 80 freezes, 25H 2,355 to 2,209 yd, freeze 17.3 to 15.8 s.
- 462, Army of the Dead held. Works: no freeze above 18.7 s (28 to 35 before).
- R6: the home ranged board at a freeze. Not run.

**Tried and rejected.**

- Ranged finish the wave before they cross: 3 to 4 boarders live for the 13 s
  after the mage's appearance, so they would miss the freeze.
- Tank spot on the mage side of the landing point (-x on the Hammer): no trace
  shows a player on that deck, he would be dragged past the landing point from
  his post, and he would face the landing (about 147 degrees local).
- Turning him by hand to face the rail: the spot does it, since he comes from
  his post and faces the rail on arrival (97-126 degrees against the rail's 90
  on the Hammer, 234-264 against 270 on the Skybreaker).
- Landing right beside the mage: the raid's rail is 54 yd from him, a jump 40.
  The nearest landing is 16 yd off.
- Healers landing nearer the mage: from the landing point they already reach
  tank (15.8 yd) and mage (30.6), so they walk nowhere.
- Releasing the adds through the existing `AllowBurstOnAdds`: it releases lust
  and Hysteria too whenever the main tank's victim is a listed add, and the
  board tank (the main tank) holds the boarders from 0:12, so Heroism would
  leave the boarding.
- Releasing only the mage, gunners and mortars: home ranged would still hold,
  since they pick a gunner 22-31 s of a pull and boarders or nothing the rest.
- Waiting for a tank to hold the captain (the 15 s clause): alone on his deck
  the tank waited a median 4.6 s for the first attack, and about 40% of freezes
  ran the full 15 s.
- Six more ideas, each with its reason: the study's "Not proposed" table
  (`docs/plans/gunship-video-study/gunship-video-study.PLAN.md`).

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
- 456: all six proposals of the 25H video study and the passenger fix: 1, 2, 3
  and 5 in one round, then 4, then 6 alone with its yards apart.

- 462: death knights hold Army of the Dead for the whole fight, nothing else.

**Open questions.** None.

## Round 6 (on `7c35375cf`)

**Read.** Window 254: 30 pulls at 25H and 30 at 25N on `cd3671c36`, all kills.
Task: [build plan](plans/icecrown-gunship-battle-r6-build.md), proposal 6 of the
video study alone, the only one expected to add walking.

**Verdict on R5.** Stays, no back-out met: first freeze 15.8 and 16.2 s, first
hit after the ice 4.2 and 4.4 s, 2,209 and 1,627 yd, 0 and 1 dead. Its table is
in the [history](history/icecrown-gunship-battle.md).

**Gain check before building**, on the recorded damage and mage health of every
full freeze. Six ranged stay home (5 or 6) and do 62k a second at 25H and 42k at
25N there, against the party's 130k and 91k on the mage. They can hit him from
the moment the melee do, 5.7 s after the tank lands. At three quarters of their
rate:

| | 25H | 25N |
|---|---|---|
| Saved, first freeze (mean) | 2.6 s (2.4) | 2.6 s (2.4) |
| Saved, second freeze | 3.1 s (18 freezes) | 3.3 s (2) |
| Kill median | 1:37 (now 1:42) | 1:14 (now 1:16) |
| Pulls over before a second full freeze | 12, as now | 28, as now (the plan says 27) |
| Added yards on foot on the way out | 4 a freeze | 3 a freeze |

- **The plan's hope of 25 s is empty**: the next mage is set 30 to 33.5 s after
  the last one's death (core), and 36.7 s pass from a thaw to the next ice. A
  pull that needs a second freeze today needs it after this round too.
- **The 200 to 300 yd of the study** rested on fixed jump points. The pack
  reaches the rail from where 9 of 10 ranged stand; what is open is the walk
  after the jump home.

**The change.**

- Home ranged belong to the boarding party (`BoardsAtFreeze`): they go once the
  tank has landed, retreat and go home with the party. Reason to walk: no landing
  within 39.5 yd, or a rocket on their place.
- They land on seven places of their own between the healers' landing point and
  the melee's places, 21 to 29 yd from the mage, 13 yd or more from the tank's
  spot; the captain stood 14.6 yd or more from each in 95% of snapshots. They stand
  there and shoot; only a mage out of range moves them.
- **Not as planned: the places are not out of his front.** He faces the rail, so
  all seven lay in his front half in 99 to 100% of snapshots, as the landing point
  does. Distance keeps them out of Cleave: it reaches 10 yd from his target, and
  that target never stood within 13 yd of one from 2 s after the ice.
- As boarders they save their burst for the first mage (297), so the first wave
  takes less of it from 0:12.
- **Left on our deck**: home tank, 2 healers, 4 gunners in every design. In these
  pulls the ranged do about half the damage on the wave during a freeze, so expect
  about 0.7M more health on it at the thaw (0.85M now in the first freeze, 1.6M in
  the second). The room is there: the home tank never fell under 84%, a healer
  never under 76%, and the wave is on the tank in 85% of snapshots. The axes that hit
  the ranged (42k a pull at 25H) fall on those seven.
- **They do not finish a wave first** (State, tried and rejected).
- **10-man**: same rule. The first two ranged sit in the cannons, any further one
  crosses, none in a roster with two; a freeze there ends by the same damage race,
  against a wave of 3, not 6. The tank, a healer and the 2 gunners stay. No pull.
- Horde raids: own seven places, never pulled.
- Reader: `--ranged`, in `--summary` too. Its figures for these 60 pulls are the
  "now" below.

**The next pulls must show** (at least 20 each), seconds and yards apart:

| | 25H (now) | 25N (now) |
|---|---|---|
| Kills | every pull | every pull |
| First freeze | 13.5 s or less (15.8) | 14 s or less (16.2) |
| Second full freeze | 13.5 s or less (16.3) | 14.5 or less (17.7, 2 pulls) |
| Kill median, two full freezes | 1:42 or less (1:47) | - |
| Kill median, one | 1:16 or less (1:18) | 1:14 or less (1:16) |
| Ranged's first cast after the mage's appearance | 10 s or less | 10 s or less |
| Ranged's damage on the mage | 400k or more (0) | 280k or more (0) |
| **Yards, ranged, one freeze** | 100 or less (66) | 80 or less (31) |
| **Yards, ranged, a pull** | 450 or less (335) | 350 or less (274) |
| Yards, the others, a pull | not above 1,826 | not above 1,348 |
| Captain on the board tank | 90% (94) | 90% (94) |
| Fourth gunner after the thaw | 1.5 s or less (1.3) | 1.5 or less (1.3) |

**Back-outs**, each at either size, `git revert` of the round's code commit:
first freeze above 14.8 s at 25H or 15.2 at 25N (under 1 s gained); deaths above
0.5 a pull; a home tank or home healer dead in more than 2 of 30 pulls, or more
than 6 attackers alive on our deck at once (5 now); the captain on the tank under
80%, or any freeze above 25 s that starts in `retreat` (pets left on his deck);
the ranged above 230 yd more a pull, the study's low end: then the user decides.

**Unchecked places**, floor and sight: the seven a side in the boss doc's
Coordinates, with their sample counts. The thinnest is (-380.6, 2022.1), 412
samples in 117 pulls. The Horde's rest on the Alliance raid's own Skybreaker.

**Shared code.** None. **Questions.** None.
