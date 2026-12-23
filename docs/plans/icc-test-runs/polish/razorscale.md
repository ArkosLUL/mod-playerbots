# Polish log: Razorscale (25-man normal, no hard mode)

Trace slug `razorscale`, raid `uld`, DC scenario `uld-razorscale`, pools `uld1`-`uld30` (design A/B/C by (n-1) mod
3), item level 226. Reader `tools/botobs/bosses/razorscale.py` (`--help`; for this round `--landings`), tests in
`tools/botobs/tests/test_razorscale.py`. Mechanics and decisions: `docs/raids/ulduar/razorscale.md`. Round 1: `git
show 0d6a8c262^:docs/plans/raid-test-runs/polish/razorscale.md`.

## State

**Fight model.** Harpoons bring her down from z 457 to one point, (585.401, −173.543, 391.642), every time (core
`RazorLandPos`, `RazorGroundPos`). She is then stunned 30.8 s (Stun Self 62794) facing east (0), turns north (π/2),
breathes (hits at +33.3 s), Wing Buffets at +34 and takes off at +38. Under 50% while chained she stays down for good
and runs to the main tank. A landing she reaches already under 50% has no stun. In the air the raid kills Dark Rune
adds and the crews shoot the harpoons. Permanent ground adds Flame Buffet, a stacking Fire damage taken debuff.

**Status on `9c5770c57`** (window 212, 30 pulls): 30 clean kills, report median 6:22 (6:38), slowest 6:45 (9:42), 2
deaths (11), no third landing (3); ranged moved 17% of the first landing (81%) at 6.9K damage a second each (4.1K).
Failures 1 and 2 are settled. The round's 7K mark is missed by a hair; no back-out met.

**Before round 2, on `9aed8c1b4`** (30 pulls): 30 kills, A 10, B 10, C 10, all clean; median kill 6:31; 11 deaths in 30 pulls.
The kill time is won on the ground: two landings instead of three.

**Open failures, ranked**

1. Ranged walk through her landings (this round's fix).
2. A third landing in 3 of 30 pulls: `603_1025` (uld19), `603_1026` (uld23), `603_1030` (uld25) took off at 50.6, 54.7
   and 50.2%. Same cause.
3. Adds kill 8 ranged and healers in 4 pulls, all in or just after the first landing (2:02-2:55): 1008 and 1011 one
   each, 1025 and 1026 three each. Not looked into.
4. Melee dodge the breath cone she faces east with while nothing is cast: 4,743 issued steps in 30 pulls' chained
   parts. They move 26-28% of the time there, so the cost is small. Not agreed, not built.

**Fixes in place**

| Round | Fix | Verdict |
|---|---|---|
| 1 (`3a3e4866c`) | Each ranged bot walks to its own slot on the ring, off any patch | Holds: Devouring Flame deaths 14 in 3 pulls, then 2 in 30 |
| 2 | Ranged hold on stands 20 yd round the real landing point; chained, they ignore her facing unless she casts | Holds on `9c5770c57` (window 212) |

**User answers in force.** Proposal 3 of the Ulduar speedrun study (2026-12-23): ranged stand still while she is
chained, and the landing spot is the core's at every landing. The 5 yd limit on moved stands does not bind these. No
other proposal is agreed for her.

**Done** by the 8 of 10 rule since `3a3e4866c`; reopened for kill time only.

**Open questions.** Should melee ignore the empty east cone too? *Recommended:* yes, after the ranged change is judged;
it is one condition in `IsRazorscaleInFlameBreath`.

## Round 2 (base 6239f6846)

**Data.** The 30 baseline pulls on `9aed8c1b4`, traces `603_*_razorscale_1797771[67]*.ndjson`, all 30 read by script,
1008, 1025 and 1030 also singly.

**What the study said, checked.** It holds: first landing 195 of 287 ranged moving over 60% (here 203 of 288, or 205 of
289 with the descent and take-off in), 3.8K a second for movers against 8.1K for standers (here 3.7K and 7.2K).

| Part, by `--landings` | Bots | Ranged moving, median | Over 60% | Damage a second each |
|---|---|---|---|---|
| First landing, 46 s | 289 | 80% | 205 | 4.1K |
| Second, chained part, 35 s | 259 | 77% | 166 | 3.7K |
| Second, on permanent ground, 44 s | 259 | 29% | 42 | 8.5K |

**Root causes.** Issued ranged moves in the first landing: `razorscale grounded` 3,066, `flee` 3,008, `razorscale flame
breath action` 994, avoid sentinel 404, flames 332, reach spell 188.

1. The code's first landing spot, (588, −166), is 8 yd off the real one with 2 yd tolerance, so its stack never held
   and ranged always took the 12 yd ring round the arena centre, 2.6 yd from her. Nearly all of that ring (9.4-14.6
   yd from her) is inside the 13.5 yd at which generic `flee` sends a caster away: out, back, out.
2. She faces east while stunned, so the breath dodge cleared a cone in which nothing is ever cast.

**The fix** (Razorscale files only).

- `RAZORSCALE_LANDING_*` is the core's point. While she is chained (on the ground side of z 440 and not
  `IsGroundPhaseFor`), a ranged bot or healer 14.5-25 yd from it and outside the north cone holds. Any other walks to
  the nearest of 17 stands with no patch on it or on the way (`FindRazorscaleStand`).
- On permanent ground the same stands apply off her live spot and facing while she is within 5 yd of the point (6 of
  30 pulls: 1008, 1011, 1015, 1017, 1021, 1031, where ranged moved 59%). Past that the old ring, unchanged.
- Ranged ignore a chained boss's facing unless she is casting (`IsRazorscaleInFlameBreath`).

**New stands, for the navprobe.** All 20.0 yd from her, floor z 391.52. Farthest pair 40 yd apart, inside a 40 yd heal
plus both reaches. Every one was stood on by bots in the baseline traces (175 to 6,557 samples each).

| Bearing | Spot | Bearing | Spot | Bearing | Spot |
|---|---|---|---|---|---|
| 150 | 568.1, −163.5 | 240 | 575.4, −190.9 | 330 | 602.7, −183.5 |
| 165 | 566.1, −168.4 | 255 | 580.2, −192.9 | 345 | 604.7, −178.7 |
| 180 | 565.4, −173.5 | 270 | 585.4, −193.5 | 0 | 605.4, −173.5 |
| 195 | 566.1, −178.7 | 285 | 590.6, −192.9 | 15 | 604.7, −168.4 |
| 210 | 568.1, −183.5 | 300 | 595.4, −190.9 | 30 | 602.7, −163.5 |
| 225 | 571.3, −187.7 | 315 | 599.5, −187.7 | | |

Permanent ground reads her live facing, so there the north arc can come up too, the circle shifted up to 5 yd with her:
45 (599.5, −159.4), 60 (595.4, −156.2), 75 (590.6, −154.2), 90 (585.4, −153.5), 105 (580.2, −154.2), 120 (575.4,
−156.2), 135 (571.3, −159.4). Bots stood on each of those (129 to 1,254 samples, z 391.52) and 21.5-26 yd out on
every bearing.

Replayed on the baseline positions: 14% of ranged and healers already stand in the band 5 s before the stun, the
others walk 19 yd (median; p90 33). Tanks with two healers in range 94.2 → 98.3%, ranged 97.7 → 100%, melee 99.2 →
99.5%.

**Next window should show** (`--landings`): ranged moving under 30% of the first landing, over 7K damage a second each,
no third landing, kills faster than 6:31. **Back out** if ranged and healer deaths to fire or adds rise over 2 and 8 in
30 pulls.
