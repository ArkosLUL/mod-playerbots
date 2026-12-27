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

## Round 4 (on `9aed8c1b4`)

**Read.** The study's 30 pulls at 25H and the 30 at 25N from the same evening,
the 32 pulls before `2b308c666` for the captain and the jumps, and the code.
Task: [build plan](../plans/icecrown-gunship-battle-r4-build.md), proposals 1, 2, 3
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

**Judged again** on `cd3671c36` (decision 462 added; window 254, 30 pulls a size, all kills): it stays, no
back-out met. Aims met: stopped jumps, the captain on the tank first, yards and deaths at 25N. Missed: the
landing still leaves 35 yd on foot, and the freeze is 1.5 s shorter at 25H and 0.3 s at 25N, not 2 to 3.

| | 25H (aim) | 25N (aim) |
|---|---|---|
| Kill median | 1:42 (1:18) | 1:16 (1:15) |
| First freeze | 15.8 s (15.5) | 16.2 s (15) |
| First hit after the ice | 4.2 s (3.5) | 4.4 s (2.5) |
| Boarder on foot around the jump | 35 yd (30) | 36 (30) |
| Boarder on foot to go home | 26 yd (18) | 26 (18) |
| Yards a pull | 2,209 (2,050) | 1,627 (1,750) |
| Jumps stopped in the air | 2.0% (3) | 2.1% (3) |
| Captain first on the board tank | 48 of 48 freezes (80%) | 32 of 32 (80%) |
| Deaths; refused jumps | 0; 1 of 1,230 | 1; 0 of 800 |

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
