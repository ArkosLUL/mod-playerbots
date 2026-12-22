# Polish log: Lord Jaraxxus (25H)

Trace slug `lord-jaraxxus`, raid `toc`, scenario `totc-jaraxxus`, pools `toc1`-`toc30` (design A/B/C by
(n-1) mod 3). Reader `tools/botobs/bosses/lord_jaraxxus.py`, tests
`tools/botobs/tests/test_lord_jaraxxus.py`. Mechanics and the whole plan:
`docs/raids/trial-of-the-crusader/lord-jaraxxus.md`. No older log exists.

## State

**Fight model.** 34.4M health at 25H. A Nether Portal at 20 s and every 2 minutes from there drops a
Mistress of Pain, an Infernal Eruption (the volcano) 60 s after each portal three or four Infernals: waves
at 0:20, 1:20, 2:20 and 3:20. Heroic portals and volcanoes can be killed, which ends their spawns. Fel
Lightning chains to 5 within 13 yd, Nether Power adds 20% spell damage a stack till a mage steals or a
shaman or priest strips it, Incinerate Flesh must be healed off in 12 s, Legion Flame trails fire behind
its victim, Fel Fireball is kicked. The tank holds him in the middle of the room, casters and healers in
one stack.

**What kills raids.** Nothing wipes them. 25H on `9aed8c1b4`: 22 deaths in 30 pulls, 21 by Fel Lightning in
8 pulls, right after a fresh Nether Power, and 1 by Legion Flame. None by an Infernal.

**Compositions** (25H, `9aed8c1b4`): A 10 of 10 clean, B 10, C 9; 30 kills of 30, median 3:46. Older
medians near 3:30 mix in pulls where a kick cancelled a volcano; the core stopped that with `bb5f0b584`.

**Done call.** Kills with 0/0/1 deaths on first data, 10H passed, then clean 10/10/10. Reopened 2026-12-22
for decision 394 only: the stop rules don't apply, and no other mechanic is picked.

**Open failures, ranked.**

1. Fel Lightning under full Nether Power, faster than anyone can strip it. The boss doc's test for
   reopening the no-spread call (a heroic death by a chain cast at 0 stacks) is unread on these pulls.

**Fixes in place.**

- r1 the finish burn: holds, the kill 16 s sooner (window 210, below).

**User answers in force.** Cooldowns on the boss only, no spread on any difficulty. Decision 394: from 12%
health damage dealers stay on him and start no add, the assist tanks go on picking adds up, the melee
portal hold is off.

**Tried and rejected.** Timing a kick to cancel the volcano: gone with the core fix. Not agreed, so not
built: every other proposal of `docs/plans/toc-speedrun-study/facts/lord-jaraxxus.md`.

**Open questions.** At 10 man there are two tanks, so if one dies before 12% nobody picks adds up in the
burn: the other holds him, and a volcano's Infernals run loose on the healers and damage dealers. Should
damage dealers keep killing adds past 12% when no add tank lives? Recommended: yes. Not built, since
decision 394 doesn't cover it. No tank died in the 66 pulls on disk, all 25H.

## Round 1 (2026-12-22, decision 394)

**Data.** The 30 pulls on `9aed8c1b4` (`649_261` to `649_291`), 35 pulls of older builds, the core script.
All 66 traces on disk are 25H: the 12% can't be checked at 10H or 25N. It should carry over, his health and
the raid's damage scaling together, which makes 12% about 16-20 s of fight at any size. At 10 there is
only one assist tank for the loose adds, so read that first on the first 10-man pull.

**What 12% means today** (`--finish` over the 30 pulls).

- He crosses it at a median 192 s (185-262), 8 s before the last volcano, which comes with him at a median
  6.7% (12% or less in 28 of 30).
- From there the kill takes 33 s, with 45% of the DPS bots' target time on adds, and 1 death falls in it.
- Older pulls that had no wave in that stretch took 18-22 s for the same 12%. So the wave costs about 13 s,
  the study's figure.
- 28 of 30 pulls had no add alive at the crossing. `649_262` had two Infernals and a volcano at 14%,
  `649_268` a fresh portal.

**Fix** (`9e4046a99`; `RefreshFinish` in `State/JaraxxusTick.cpp`, `DpsAdd` in `Jobs/JaraxxusTargets.cpp`,
`ClearsPortal` in `Jobs/JaraxxusPortals.cpp`, `JARAXXUS_FINISH_HEALTH_PCT` in `Jobs/JaraxxusCommon.h`).

- Latched per instance at 12% till he dies or leaves combat, so a heal can't switch it back.
- "Start no add" taken literally: a bot already on an add finishes it, which ends a half-dead portal or
  volcano instead of leaving it to spawn; then it stays on him. The portal hold remains only for a melee
  on that portal.
- Assist tanks, the main tank, healers, interrupts and a player's skull are untouched.

**Expected.** About 20 s from 12% to the kill, a median kill near 3:33, three or four loose Infernals on the
assist tanks for his last 12-13 s. Older pulls lost 8 bots past 12% in 3 of 35, all with a wave up, so
those Infernals are the risk.

**Retune with its back-out.** 12% is the user's number. The burn goes if more than 3 bots die after the
crossing in 30 pulls (1 today), if an Infernal kills anyone in more than 2 pulls (0 today), or if the median
kill isn't under 3:40.

**Reader.** `--finish`: the last wave and the 12% crossing, each with his health, the seconds to the end and
who died in them, when the bots latched it, and the DPS bots' share of target time on adds.

**Next window should show** (25H, 30 pulls): `latched` within a second of the crossing in every pull, DPS on
adds under 10% of the stretch, about 20 s to the end, a median kill near 3:33, clean in at least 8 of 10 per
composition.

**Window 210** (`9840f4b4f`, 25H, 30 kills of 30): median 3:30 from 3:46, 28 of 30 under 3:40, 19 deaths from 22,
all Fel Lightning, none past 12%, clean 10/10/10. From 12% to the kill 19.4 s (18.1-22.9), no DPS time on adds,
latched within 0.3 s. No back-out fires, the burn stays.

**New coordinates for navprobe.** None. **Shared code.** None changed.
