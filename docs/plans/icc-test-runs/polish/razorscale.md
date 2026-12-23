# Polish log: Razorscale (25-man normal, no hard mode)

Trace slug `razorscale`, raid `uld`, DC scenario `uld-razorscale`, pools `uld1`-`uld30` (design A/B/C by (n-1) mod
3), item level 226. Reader `tools/botobs/bosses/razorscale.py` (`--help`; for this round `--melee`), tests in
`tools/botobs/tests/test_razorscale.py`. Mechanics and decisions: `docs/raids/ulduar/razorscale.md`. Older rounds:
`history/razorscale.md`.

## State

**Fight model.** Harpoons bring her down from z 457 to one point, (585.401, −173.543, 391.642), every time (core
`RazorLandPos`, `RazorGroundPos`). She is then stunned 30.8 s (Stun Self 62794) facing east (0), turns north (π/2),
breathes (hits at +33.3 s), Wing Buffets at +34 and takes off at +38. Under 50% while chained she stays down for good
and runs to the main tank. A landing she reaches already under 50% has no stun. In the air the raid kills Dark Rune
adds and the crews shoot the harpoons. Permanent ground adds Flame Buffet, a stacking Fire damage taken debuff.

**Status on `9c5770c57`** (window 212, 30 pulls): 30 clean kills, report median 6:22 (6:38), slowest 6:45 (9:42), 2
deaths (11), no third landing (3); ranged moved 17% of the first landing (81%) at 6.9K damage a second each (4.1K).
Round 2's 7K mark is missed by a hair; no back-out met.

**Before round 2, on `9aed8c1b4`** (30 pulls): 30 kills, A 10, B 10, C 10, all clean; median kill 6:31; 11 deaths in 30 pulls.
The kill time is won on the ground: two landings instead of three.

**Open failures, ranked**

1. Melee dodge the breath cone she faces east with while nothing is cast (this round's fix).
2. Melee on a chained boss go 62 s a pull without a hit, 14% of that time: 29 s for Devouring Flame, 22 s closing in
   again, 6 s not moving, 4 s for failure 1. The flame part is not looked into.
3. Adds kill ranged and healers in or just after the first landing: 8 in 4 of 30 pulls on `9aed8c1b4`, 2 in 30 on
   `9c5770c57` (one Guardian, one Sentinel). Not looked into.

**Fixes in place**

| Round | Fix | Verdict |
|---|---|---|
| 1 (`3a3e4866c`) | Each ranged bot walks to its own slot on the ring, off any patch | Holds: Devouring Flame deaths 14 in 3 pulls, then 2 in 30 |
| 2 | Ranged hold on stands 20 yd round the real landing point; chained, they ignore her facing unless she casts | Holds on `9c5770c57` (window 212) |
| 3 | Melee ignore a chained boss's facing the same way | Holds on `f43c5bc90` (window 214): 49 of 49 kills, all clean; under 1 breath step a pull (17.7), 52 s without a hit (62), no breath hit chained, 5 free |

**User answers in force.** Proposal 3 of the Ulduar speedrun study (2026-12-23): ranged stand still while she is
chained, and the landing spot is the core's at every landing. The 5 yd limit on moved stands does not bind these. No
other proposal is agreed for her. ICC plan decision 404 (2026-12-23): melee ignore the empty east cone too; the Flame
Breath and Fuse Armor rules stay.

**Done** by the 8 of 10 rule since `3a3e4866c`; reopened for kill time only.

## Round 3 (decision 404, on `2615b5376`)

**Read.** `w212-razorscale.md` and its 30 traces `603_*_razorscale_1798020[78]*.ndjson` (`9c5770c57`), and round 2's 30 on
`9aed8c1b4`, all by script. Deaths on `9c5770c57`: 2 in 30 pulls, one Dark Rune Guardian, one Dark Rune Sentinel.

**Verdict on round 2:** holds, see State.

**Root cause.** `IsRazorscaleInFlameBreath` let only ranged ignore her facing. For 30.8 s after Stun Self (62794) she
faces east and casts nothing; then she turns north and starts Flame Breath (2.5 s cast) in the same call
(`boss_razorscale.cpp`), so no melee needs to move before that cast.

**What it costs, a pull, from Stun Self to her breath or to 50%** (30 pulls):

| | `9aed8c1b4` | `9c5770c57` |
|---|---|---|
| breath steps by melee | 24.7 | 17.7 |
| melee time in stretches of 1.5 s or more without a hit | 79 s | 62 s (14%, pulls 2-198 s) |
| her breath on a melee, chained / free, all 30 pulls | 7 / 9 | 0 / 2 |

The 62 s: flames 29, closing in again 22, not moving 6, breath steps 4. Bots with a breath step in a first landing and
no flame dodge are idle 9.8% of it, those without 6.5%. So the fix is worth a few seconds a pull, not the 62.

**The fix.** That condition in `RazorscaleHazards.cpp` no longer asks for a ranged bot. Main tank and assist tank 0 are
exempt above it as before; under 50% on the ground, and while she casts (Wing Buffet included), melee dodge as before.
Fuse Armor untouched. Same at 10 and with a human tank. No new coordinate.

**Next window should show** (`--melee`, last line): under 1 breath step a pull before her breath (17.7), and the time
without a hit no higher than 62 s; expect ~58, which one window can't tell apart (±9 s). **Back out** over 2 hits of her
breath on a chained melee in 30 pulls (0), any melee death to it, or over 80 s a pull without a hit.
