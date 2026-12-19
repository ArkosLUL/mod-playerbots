# Polish history: Icecrown Gunship Battle

Older rounds of [the polish log](../icecrown-gunship-battle.md), oldest first.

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
