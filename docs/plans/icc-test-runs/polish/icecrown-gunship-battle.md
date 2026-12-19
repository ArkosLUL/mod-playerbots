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
`--decks`, `--targets`, `--cannons`, `--dodges`, `--defensives`), tests in
`tools/botobs/tests/test_icecrown_gunship_battle.py`. Mechanics, decisions and
coordinates: `docs/raids/icecrown-citadel/icecrown-gunship-battle.md`; the
server's fight model: `docs/plans/icc-test-runs/facts/icecrown-gunship-battle.md`.

## State

**Fight model.** The raid shells the enemy ship from its cannons until Below
Zero freezes them (first near 25 s, then 30-33.5 s after each freeze mage
dies); the board tank rocket-jumps to the enemy deck at once, the party follows,
the melee kill the freeze mage, everyone jumps home. The enemy captain (36939
Saurfang on Orgrim's Hammer) attacks only players on his deck, never dies,
stacks Battle Fury per hit (retreat at +200%) and casts Cleave 15284, which
chains to the 2 players nearest his target within 10 yd of it in his front
half. Boarders, gunners and mortars hit the home deck; they killed 1 bot in 60
pulls on `8a026e2a0`. What kills raids: Cleave on the boarding party, then his
melee on non-tanks.

**Status on `8a026e2a0`** (before R1). 25N: 30 kills, clean A 4, B 5, C 8,
median 1:54 and 5 deaths; done rule missed. 25H: 30 kills, clean A 10, B 9, C
10, median 2:37 and 2 deaths; count met. `--guide` (written in R1) fails in
all 27 traced pulls of each, A/B/C 9/9/9.

**Open failures, ranked** (pulls failing, 27 traced each on `8a026e2a0`):

1. Cleave chained onto the landing point: guide FAIL 25N 27, 25H 27. Deaths
   25N 138 in 27 pulls (first death median 0:51, mostly board healers), 25H 42
   in 16. R1 rail spot.
2. Party boards before a tank holds him, at the 15 s cap: 25N 20 of 44
   freezes, 25H 29 of 54.
   R1 landing-clear wait.
3. His melee on non-tanks: 25N 11 deaths in 4 pulls, 25H 6 in 6; his victim
   left the board tank 26 times (25N) and 63 (25H), mostly to boarders after
   the tank went home. Not root-caused.

**Fixes in place.**

- R1 near-rail tank spot (decision 286): Hammer (26, 24, 36.1), Skybreaker
  (0, -20.5, 20.6), transport-local, about 16 yd from the landing point.
  Not run yet.
- R1 landing-clear wait: the party goes once the captain and his target are
  12 yd off the landing point and a tank holds him (or 15 s), from 30 s
  regardless. Not run yet.

**Tried and rejected.**

- Tank spot on the mage side of the landing point (-x on the Hammer): no trace
  shows a player on that deck, he would be dragged past the landing point from
  his post, and he would face the landing (about 147 degrees local).
- Turning him by hand to face the rail: the spot does it, since he comes from
  his post and faces the rail on arrival (97-126 degrees against the rail's 90
  on the Hammer, 234-264 against 270 on the Skybreaker).

**User answers in force.**

- 275, 285: Gunship polishes on the boarding party's Cleave deaths.
- 286: the board tank holds the captain on the near rail about 15 yd from the
  landing point `(lane may tune)`, his face toward the rail; the board healers
  keep the landing point.
- Tactic table assumptions: home ranged kill boarders on the raid's deck
  before the axethrowers; Heroism at the first boarding; personal cooldowns
  stay held on the freeze mage.
- Done call: none. 25H met the count on `8a026e2a0` but fails `--guide`.

**Open questions.** None.

## Round 1 (on `8a026e2a0`)

**Read.** `w162-icecrown-gunship-battle-25n-job1.md` and `-25h-job2.md`, 30
pulls each on `8a026e2a0`, 27 traced each; every traced pull through
`--cleave`, `--boarding`, `--guide`; snapshot sweeps of the captain's and the
board tank's spots, his victims and the deck cells players and crew walked.

**Deaths.** 25N: Cleave 138 in 27 of 27 pulls (first death median 0:51, the
first two nearly always board healers), his melee 11 in 4, Hurl Axe 1; not
clean: A iccn4 9, iccn7 9, iccn10 8, iccn13 7, iccn16 6, iccn22 6; B iccn5 16,
iccn11 8, iccn14 6, iccn23 6, iccn26 8; C iccn15 8, iccn30 7. 25H: Cleave 42 in
16 of 27, his melee 6 in 6; not clean: B icch20 8.

**Root cause 1, Cleave onto the landing point.** The board tank's spot was 6 yd
from the landing point (11.8, 30.9) toward the mage, (12, 25) local
(`GunshipStands.cpp:53-60` and `GSB_TANK_SPOT_DEPTH` at `GunshipCommon.h:62`
before R1). He came from his post (36.4, 0.2) and stood at (16, 21) in nearly
every freeze, facing the tank at about 135 degrees, so the healers on the
landing point stood 6 yd behind his target in his front half. The core chains
Cleave from the target to 2 players within 10 yd in the caster's front half
(`Spell::SearchChainTargets`, `HasInArc(pi)`). `--cleave`: his target within
10 yd of a landing-point bot in nearly every swing of every pull (e.g. iccn10
11 of 11, icch18 11 of 11); chain victims 154 (25N) and 229 (25H) on the
landing point, 78 and 112 elsewhere, mostly melee walking from the landing
point to the mage past the tank.

**Root cause 2, the party boards before the hold.** The party went once a
tank held him or 15 s after the freeze (`GunshipBoarding.cpp:81-83` before
R1). The old spot lay 34.4 yd from his post, past the 30 yd taunt range
(`GSB_TAUNT_RANGE`), so the core's own pick took him to the tank a median 8.5 s
after it landed; in 20 of 44 (25N) and 29 of 54 (25H) freezes the party went
first, at the 15 s cap, and he met them on the landing point; in the rest it
went the moment he was held. `--boarding` gives the hold as his last snapshot
before a tank target, so a go the hold set off reads after it.

**Fix.** Decision 286 at every difficulty: `GsbSide::tankSpot` replaces the
mage area as a transport-local spot on the enemy ship's near rail, on his side
of the landing point: Orgrim's Hammer (26, 24, 36.1), 15.8 yd from the landing
point and 26 yd from his post, 1.3 yd inboard of the axethrower slots, on deck
the axethrowers walked; the Skybreaker (0, -20.5, 20.6), 16.1 yd from the
landing point, 20-24 yd from Muradin's spawns, on the edge-slot row the
Alliance raid stands on its own Skybreaker. Within taunt range of his post, he
walks to it facing the rail; the landing point is about 16 yd and the melee
path to the mage about 14 yd from the tank, outside the 10 yd chain with the
2.5 yd latch slack on both. The party waits at the launch point until he and
his target are both 12 yd off the landing point and a tank holds him (or 15 s);
from 30 s it goes regardless. The reader gains `--cleave`, `--guide` and the
hold and party times in `--boarding`.

**Next window should show:** `--guide` PASS in at least 25 of 27 pulls per
difficulty; chain victims on the landing point near 0; Cleave deaths 25N under
1 a pull; held before the party's go in nearly every freeze, about 2-3 s after
the tank lands; 25N clean at least 8 per design.

**Retunes and back-outs.**

- Spot distance (15.8/16.1 yd): if a board tank or the captain falls near it
  (`falling` in `--decks`, teleport 67335) in more than 1 pull per difficulty,
  move it up to 2 yd inboard; if `--guide` still fails on landing hits in more
  than 3 pulls, move it farther along the rail toward his post.
- Landing-clear wait (12 yd, cap 30 s): drop it if the median freeze to party
  go passes 20 s, or the 30 s cap fires in more than 2 pulls per difficulty.

**Verdict on the previous fix.** None, first round.
