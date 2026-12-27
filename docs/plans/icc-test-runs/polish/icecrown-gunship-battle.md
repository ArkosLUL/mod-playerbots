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
dies). The mage shows 5.4 s before the ice; the board tank jumps to the enemy
deck then, the party right behind him, the melee kill the mage, everyone jumps
home. The enemy captain (36939 Saurfang on Orgrim's Hammer) attacks only
passengers of his own ship on his deck, never dies, stacks Battle Fury per hit
(retreat at +200%) and casts Cleave 15284, which chains to the 2 players
nearest his target within 10 yd of it in his front half. Boarders (from 0:11,
every 60 s), gunners and mortars hit the home deck. Only the captain is
boss-flagged. What kills raids: Cleave and his melee on the boarding party.

**Status.** Every design clears it at both sizes; open for speed and less
walking by decision 456. Round 5 (jumps from where a bot stands) walks less and
is not faster.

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

Compositions A, B, C at 25H on `2a7609eb6`: 10 of 10 each, 1:21, 1:24, 1:31.

**Open failures, ranked.**

1. **Army of the Dead keeps the captain at 22 to 33 stacks**, so the board
   starts the second freeze in `retreat`: 11 of 20 at 25H, 2 of 7 at 25N. The
   tank goes 11 to 18 s late and the freeze lasts 27.7 s instead of 16.3. He was
   on a ghoul before 12 of these 13 and before none of the other 14. Not fixed:
   outside round 5's plan. Fix to build next: hold `army of the dead` while the
   Gunship is live, as Blood Princes and Rotface do.
2. The party walks 21 yd before and 31 after each jump and lands 7.9 s after the
   mage shows (25N 18, 31 and 6.7). R5, not run.
3. A quarter of the jumps are stopped in the air by the ship check, and that
   check decides whom the captain hits first: the tank in 15 of 47 freezes at
   25H, 13 of 35 at 25N. R5, not run.
4. The captain's Cleave on the party: 9 of the 10 dead on `2a7609eb6`.
5. No Heroism: 11 of 120 pulls on `670b6c835`, none in 5 read on `9aed8c1b4`.
   The base gate opens only after a tank held the captain for 3 s.
6. Melee burst on an out-of-reach gunner after the first thaw (25N 246 casts on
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
  below at once. Not run.

**Tried and rejected.**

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

**Open questions.** Shall death knights keep Army of the Dead during this fight
(failure 1)? Recommended, before proposal 6.

## Round 5 (on `2a7609eb6`)

**Read.** Window 249: 30 pulls at 25H, 29 at 25N, and the code. Task:
[build plan](plans/icecrown-gunship-battle-r5-build.md), proposal 4 alone.

**Verdict on R4.** Works in every design, no back-out met; its table is in the
[history](history/icecrown-gunship-battle.md).

**The reader counted flights as walking.** `--walking` now leaves out time under
the flight aura: 2,355 yd a pull at 25H (was 2,944), 2,009 at 25N (2,487). Later
rounds compare with these.

**Gain check before building**, by replaying the places on the recorded pulls:
a freeze 1.9 s shorter at 25H (mean 2.5) and 2.0 at 25N, 345 yd less a pull
(mean 465) and 290 (345). Over the plan's floor of 1 s or 300 yd, under the
study's 3 s and 690 yd.

**Root causes and changes.**

- **Walking around each jump.** Every jump ran between two fixed points 24 yd
  apart, with a pack that reaches 40. Now a bot takes the crossing with the least
  walking before and after it, of equal ones the one that walks before the jump:
  from its place, or from the nearest one that reaches further. In the replay a
  boarder walks 13 yd, flies 38.6 and walks 13 more; home 15 yd (29 now); the
  tank walks 5.5 to 8.6 yd and lands on his spot; healers do not walk (10 now).
- **Where to land.** Nine places on the melee's walk to the mage, 13 yd or more
  from the tank's spot, chosen again every tick: no rocket or pitch, nobody on
  or flying to it, clear of the captain and his target. None was clear at the go
  in 9 of 393 landings at 25H and 8 of 292 at 25N; the 30 s cap covers those.
  When a rocket lies on every clear one, the party waits for it to land.
- **Jumps stopped in the air**, 26% at 25H and 25% at 25N, not only over the
  gap: the periodic ship check meets the other hull under a flying bot and stops
  it. The check is held off in flight, and no dodge starts from launch to
  landing. On landing the bot joins the ship below at
  once, so the tank, 2 to 3 s ahead, is the captain's first target.
- **A refused jump** (no sight of the landing) sends the bot over the old two
  points until its next good jump: note `gsb.jump` `refused`.
- **Reasons to walk**: no landing within 39.5 yd, a rocket on its place, the
  rest of the way to the mage.
- Reader: `--jumps`, whom the captain attacks first in `--freezes`.

**A real player** changes nothing here: he keeps any job he takes, his landing
as tank lets the party go, and his place counts as taken.

**The next pulls must show** (at least 20 each, freezes without a retreat latch
judged apart):

| | 25H | 25N |
|---|---|---|
| Kills | every pull | every pull |
| Kill median | 1:18 or less (1:21) | 1:15 or less (1:16) |
| First freeze | 15.5 s or less (17.3) | 15 s or less (16.5) |
| First hit after the ice | 3.5 s or less (5.2) | 2.5 s or less (3.7) |
| Boarder on foot around the jump | 30 yd or less (52) | 30 or less (49) |
| Boarder on foot to go home | 18 yd or less (29) | 18 or less (29) |
| Yards a pull | 2,050 or less (2,355) | 1,750 or less (2,009) |
| Jumps stopped in the air | under 3% (26%) | under 3% (25%) |
| Captain first on the board tank | 80% of freezes (32%) | 80% (37%) |

**Result** (window 252, 30 pulls a size, all kills):

| | 25H | 25N |
|---|---|---|
| Kill median | 1:44 (1:21) | 1:16 (1:16) |
| Killed before a second full freeze | 14 (17) | 25 (23 of 29) |
| First freeze | 16.4 s (17.3) | 16.7 s (16.5) |
| First hit after the ice | 4.8 s (5.2) | 4.5 s (3.7) |
| Yards a pull | 2,131 (2,355) | 1,594 (2,009) |
| Jumps stopped in the air | 2.4% (26) | 2.0% (25) |
| Captain first on the board tank | 38 of 48 freezes (32%) | 32 of 35 (37%) |
| Deaths | 2 in 1 pull (3) | 0 (7) |

Less walking, whole jumps, fewer dead; the freeze is no shorter at 25N, which is a back-out by the letter, and 25H is slower. The kill time at
25H is two groups, 1:13 to 1:24 without a second full freeze and 1:44 to 2:23 with one: 14 against 17 pulls in the first is chance, and
10 of the 16 long second freezes last 28 to 35 s, Army of the Dead's (open failure 1). It stays for now, and is judged again with the next pulls.

**Back-outs**, each at either size, `git revert` of the round's code commit:
deaths above 1 a pull; Cleave or the captain's melee kill more than 0.5 party
members a pull; yards not under 2,355 / 2,009, or the first freeze not shorter;
stopped jumps above 26%; refused jumps above 10% (the places lack sight); any
fall between the ships.

**Unchecked places**, floor and sight: the ten home and nine enemy places per
side in the boss doc's Coordinates, with their sample counts. The thinnest:
(-376.5, 2009.8) with 3 samples and (-377.1, 2011.4) with 2. The Horde side
rests on the core's crew slots and the Alliance raid's own deck, no pull.

**Shared code.** None.
