# Polish history: Lord Marrowgar

Older rounds of [the polish log](../lord-marrowgar.md), oldest first.

## Round 1 (baseline `e01f91cf8`)

**Read:** `w126-lord-marrowgar-25n-job1.md`, `w126-lord-marrowgar-25h-job2.md`
(30 valid pulls each); every 25h trace through scratch scripts, now
`--slices`; `postmortem.py --bot/--track/--vetoes/--probes lm.stand` on icch12
(`631_37_…005`), icch21 (`631_52_…020`), icch30 (`631_55_…066`), icch14
(`631_46_…025`).

**Deaths:** 25n: Bone Slice 58 (13 pulls, median first 1:32), his melee 5
(iccn26's wipe). 25h: Bone Slice 753 (30 of 30), Impaled 37, Coldflame 23, his
melee 19, Bone Storm 15; the first death is the main tank in 26 of 30 pulls.
Kills icch14 (B, 4), icch16 (A, 6), icch9 (C, 14), icch19 (A, 16).

**`--slices` over the 30 25h pulls:** 926 swings at a tank: the other tank
in reach (within 5 yd, or hit by the same swing) 570, farther 191 (on a spike
56, no stand 52), dead 165; non-tanks hit beside a tank 170 (143 killed);
swings at a non-tank 309 (485 killed). 25n: in reach 790, farther 187 (spike
44, no stand 38); 25 killed beside a tank, 20 under non-tank swings (iccn26).

**Picked:** the main tank dies to a Bone Slice it takes alone. Root cause, two
paths that take the off-tank out of the stack:

- `GetLmTarget` returned nothing for tanks (`MarrowgarTargets.cpp:106`, DPS
  only), so `icc lm targeting` let `tank assist` run and it picked Bone Spikes;
  `icc lm stand hold` keeps `Reach`, so `reach melee` walked the off-tank to
  them. icch12: Ichmab `tank assist` 0:15.782, Bone Spike 36619 at 0:15.99,
  `reach melee` to (-404.6, 2226.2); again 0:32.67-0:39; Ichmaa took a lone
  82k at 0:40.154 with Ichmab 8.3 yd off and died, he turned on Ichmax at
  0:40.48. icch30: Icigab on a spike 0:20.0-0:24.2; the stand walk back was
  `held by combat` 2.7 s behind the `reach melee` booking.
- The off-tank stand dropped whenever the main tank moved
  (`MarrowgarStands.cpp:154`, `mainTank->isMoving()`): on the walk-in and
  after storms the off-tank had no stand, generic movers booked long walks
  (`tank face` 4.4 s on icch30 at 0:08.455), and the stand walk failed `held
  by combat`. icch21: Ichwab parked at (-383.2, 2201.5) 0:04.8-0:08 while
  Ichwaa walked him to the spot; Ichwaa took lone 71k (absorbed) and 77k at
  0:10.049 and 0:11.412, Ichwab 19.3 and 8.2 yd off, and died.

**Fix (bug):** `GetLmTarget` gives main-tank and off-tank duty bots him, so
`tank assist` is blocked and `icc lm attack target` holds them on him; the
off-tank stand follows the main tank's live position, moving or not (relatch
past 2 yd). Marrowgar files only; no shared code.

**Next window should show:** 25h `--slices` farther well under 191 per 30
pulls with on a spike 0 and no stand near 0, first tank deaths with the other
tank within 5 yd, fewer swings at non-tanks; 25n still 8+ clean per design.
Watch `--probes lm.stand` on the off-tank for relatch churn while the main
tank walks (it follows in hops: its own booked walk holds the next one).

**Previous fix:** none (round 1).
