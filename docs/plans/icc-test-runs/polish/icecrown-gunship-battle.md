# Polish log: Icecrown Gunship Battle (25N, 25H)

Trace slug `icecrown-gunship-battle`, raids `iccn` (25n) and `icch` (25h), DC
scenario `icc-gunship`: Marrowgar and Deathwhisper set done, every member
boarded on the docked raid ship, Muradin's gossip starts the battle. Every pool
is Alliance, so the raid fights from the Skybreaker and boards Orgrim's Hammer;
the Horde side (boarding the Skybreaker) is never pulled. Reader
`tools/botobs/bosses/icecrown_gunship_battle.py` (`--summary` runs
`--freezes`, `--walking` and `--cleave`; `--guide` and `--burst` judge the
landing point and the saved burst; every flag: the boss doc, "What a trace
answers"), tests in `tools/botobs/tests/test_icecrown_gunship_battle.py`.
Mechanics, decisions and coordinates:
`docs/raids/icecrown-citadel/icecrown-gunship-battle.md`; the server's fight
model: `docs/plans/icc-test-runs/facts/icecrown-gunship-battle.md`. Older
rounds: [history](history/icecrown-gunship-battle.md).

## State

**Fight model.** The raid shells the enemy ship from its cannons until Below
Zero freezes them (first near 25 s, then 30-33.5 s after each freeze mage
dies). The mage shows 5.4 s before the ice; the board tank jumps to the enemy
deck then, the party right behind him, the melee kill the mage, everyone jumps
home. The enemy captain (36939 Saurfang on Orgrim's Hammer) attacks only
passengers of his own ship on his deck, never dies, stacks Battle Fury per hit
(retreat at +200%) and casts Cleave 15284, which chains to the 2 players
nearest his target within 10 yd of it in his front half. Boarders (from 0:11,
every 60 s), gunners and mortars hit the home deck. Only the captain is
boss-flagged. What kills raids: Cleave and his melee on the boarding party.

**Status.** Reopened for speed and less walking by decision 456; the done rule
was met at all four difficulties on `670b6c835`.

| Build | Size | Kills | Median | Deaths |
|---|---|---|---|---|
| `670b6c835`, captain fights | 25N | 30 of 30 | 1:40 | 8 in 5 pulls |
| | 25H | 30 of 30 | 2:30 | 7 in 2 |
| | 10N, 10H | 60 of 60 | 1:29, 2:13 | 3 and 11 |
| `9aed8c1b4`, captain ignores boarders | 25N | 30 of 30 | 2:03 | 29 in 17 |
| | 25H | 30 of 30 | 2:37 | 0.4 a pull |
| `2a7609eb6`, round 4 | 25N | 30 of 30 | 1:16 | 7 in 5 of 29 pulls |
| | 25H | 30 of 30 | 1:21 | 3 in 3 |

Compositions A, B, C at 25H on `9aed8c1b4`: 10 of 10 kills each. Round 4 has no
pull yet.

**Where 25H's time and yards went** (`9aed8c1b4`, 30 pulls): a freeze 34.7 s,
the tank landing at +4.9 s and the party at +16.1; the fourth cannon manned
15.8 s after the thaw by `--freezes`, and in 19 of 59 freezes never; 5,812 yd a
pull, 1,767 of them dodges.

**Open failures, ranked.**

1. Party late on the mage: +16.1 s into a 34.7 s freeze. R4, not run.
2. Cannons empty after the thaw: 15.8 s to the fourth seat. R4, not run.
3. Walking: 5,812 yd at 25H. R4 takes dodges, walks back and gunners; the jump's
   fixed starting point (about 690 yd) is proposal 4.
4. The captain's Cleave and melee on the party, hidden since `2b308c666`, come
   back with the passenger fix. Before it: 25N 8 deaths, 25H 7, 10N 3, 10H 11 in
   30 pulls each. He may now pick a boarder first, since the party lands 2 to 4
   s behind the tank.
5. No Heroism: 11 of 120 pulls on `670b6c835`, none in 5 of 5 read on
   `9aed8c1b4`. The base gate opens only after a tank held the captain for 3 s,
   which he could not while he ignored him.
6. Melee burst on an out-of-reach gunner after the first thaw (25N 246 casts on
   `670b6c835`): the base gate releases on the current target, not the pick.
7. A marker on the launch point holds the party up to 6 s: the jump has no
   second starting place. Proposal 4 would end it.

**Fixes in place.**

- R1 near-rail tank spot (decision 286): Hammer (26, 24, 36.1), Skybreaker
  (0, -20.5, 20.6), transport-local. Works: Cleave deaths 25N 138 to 27, 25H 42
  to 12; no board tank fall.
- R1 landing-clear wait (12 yd, cap 30 s): neutral, kept.
- R2 personal burst released (decision 295). Works: every damage dealer casts in
  every pull, the captain took 34 of 2,063 casts in 25N (149 of 150 before).
- R3 boarding party's burst saved for the first mage (decision 297). Works: 5 of
  5 pulls read pass (R4, below).
- R4: the passenger fix, bringing back bots whose jump stops over the gap,
  boarding on the mage's run, late steps out of circles, owned seats. Not run.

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

**Open questions.** None.

## Round 4 (on `9aed8c1b4`)

**Read.** The study's 30 pulls at 25H and the 30 at 25N from the same evening,
the 32 pulls before `2b308c666` for the captain and the jumps, and the code.
Task: [build plan](plans/icecrown-gunship-battle-r4-build.md), proposals 1, 2, 3
and 5.

**Verdict on R3.** The burst is saved: `--guide` passes in the 5 pulls read, 3
at 25H and 2 at 25N, with 15 to 18 burst casts on the first mage and none
elsewhere (119 of 120 failed before). The other half cannot be judged: the first
freeze did not get shorter while the party landed at +16 s. No Heroism in any of
the 5.

**Root causes and changes**, one commit each:

- `eda197f8a`, **the captain ignores boarders.** Upstream's #3057 skips the ship
  check for every passenger of a moving ship, and a rocket jump leaves a bot a
  passenger of its own ship. The skip now holds only outside instances. Once a
  second again on ships in an instance: the lookup during and after a rocket
  jump, for a bot thrown off or rescued, on the docked and flying ship before
  the battle, on Halls of Reflection's, Isle of Conquest's and Saurfang's ships.
  All as before the merge. Axethrowers lose their throws at boarders.
- `de9102fca`, **found while checking that.** The lookup finds no deck between
  the ships and stops the jump there: 28 of 1,501 jumps before the merge, 0 of
  1,539 after. The bot's walk to its target then led it below the deck, since
  a path without a ship ends on the ground (z 434, the deck is at 467). Now
  nothing else moves such a bot and the jump action sends it on with `JumpTo`,
  which asks for no path. Its first version used `MoveTo` and would have led it
  down the same way; the review changed it.
- `7d3327b6b`, **party late.** It waited for the ice, then for a tank's hold or
  15 s. The mage is known as he spawns, by his home slot; the tank goes then,
  the party once a tank has landed and the landing point is clear.
- `4d7435b60`, **walking.** A circle moved bots 11 s before the hit and they
  walked back to an exact place, often through another one. Now the marker moves
  them (about 6 s left), they stay where the step ended, and a walk goes round
  marked circles. Reason to walk again: a target out of range.
- `2f1a801b7`, **empty cannons.** Gunners went to an edge place and dodged when
  they should sit. Each owns a seat through the freeze and waits within 8 yd of
  it; near the thaw the seat goes before a dodge, for one rocket a freeze.
- `849b1b65e`, the reader's `--freezes` and `--walking`.

**A real player** keeps a cannon he sat in from the mage's run until 10 s after
the thaw, and his landing as tank lets the party go like a bot's.

**The next pulls must show** (at least 20 each):

| | 25H | 25N |
|---|---|---|
| Kills | every pull | every pull |
| Kill median | 2:00 or less (2:37) | under 2:03, aim 1:40 |
| Freeze | 20 s or less (34.7) | 20 s or less (34.2) |
| Yards a pull | 3,500 or less (5,812) | under 4,250 (4,250) |
| Fourth cannon after the thaw | 4 s or less (15.8) | 4 s or less (18.2) |
| Captain on the board tank | over half of every freeze | the same |
| Rocket hits a pull | not above 10.7 | not above 5.5 |
| Falls between the ships | 0 (0.9 before the merge) | 0 |

**Result** (window 249, 30 pulls at 25H and 29 at 25N read): every aim met, no
back-out, all of it stays.

| | 25H | 25N |
|---|---|---|
| Kill median | 1:21 | 1:16 |
| First freeze | 17.3 s | 16.5 s |
| First hit on the mage after the ice | 5.2 s | 3.7 s |
| Yards a pull | 2,944 | 2,487 |
| Fourth cannon after the thaw | 1.3 s | 1.4 s |
| Captain on the board tank | 75% of a freeze | 78% |
| Rocket hits a pull | 2.4 | 0.9 |
| Attackers on the home deck at once | 5 at most | 5 at most |
| Falls between the ships | 0 | 0 |

At 25H the captain was on the board tank for less than half of 14 of 50
freezes. The fourth cannon came later than 4 s after 1 of 43 freezes (7 more
lasted until the kill). Cleave killed the 3 dead at 25H and 6 of the 7 at 25N.

**Back-outs.** All of it: deaths above 1 a pull at either size (0.4 at 25H, 29
in 30 at 25N), or a wave that overruns the home deck: more than 6 attackers
alive on it at once by `--walking` (never above 5 now). By change, each with
`git revert`, newest first where they overlap (`2f1a801b7`, `4d7435b60`,
`7d3327b6b`):

- `7d3327b6b`: Cleave or the captain's melee kill party members who landed
  before he attacked the tank, more than 0.5 a pull.
- `4d7435b60`: rocket hits above 10.7 a pull at 25H or 5.5 at 25N, or home
  ranged without a target for more than 50% of a pull (40% now).
- `2f1a801b7`: a gunner hit by two rockets in one freeze, or the fourth seat
  still later than 6 s.
- `eda197f8a`: more than 0.9 falls between the ships a pull. Comes out alone;
  the captain then ignores boarders again. `de9102fca` does nothing without it.

**Unchecked places.** No new fixed point on either deck. Gunners wait where the
eject drops them, 6.4 yd (0 to 8.3) from the own cannon in 492 ejects, most
often (-376, 2053) 47 times, (-385, 2045) 21, (-403, 2041) 19 and (-396, 2050)
18. The 4 yd step-in place beside each cannon, and every place a step ends, is
computed inside the hull box: unchecked for sight past the masts and cabin. The
Skybreaker as enemy ship was never pulled.

**Shared code.** `src/Bot/PlayerbotAI.cpp` (`eda197f8a`).

**Questions.** None. Next in order: proposal 4, which also ends failure 7.
