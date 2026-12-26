# Mimiron round 46: proposals 1, 3 and 4 of the video study, in one build

25-man Firefighter (scenario `uld-mimiron`, hard mode). The tactic is the user's pick (plan decision 438); build it as
written, and keep each of the three able to come out alone.

**Source, read it first:** `docs/plans/mimiron-video-study/mimiron-video-study.PLAN.md`, § Proposals: what each changes,
"Details for the builder", and the table of what each must show with its back-out. `facts/ours.md` beside it holds the
replays. That text was written before Mimiron was rewritten (`7290ce4da`), so its file names are right but a function
may have another name now: `BuildPriorityList` was not found by that name.

Where things are after the rewrite, all under `src/Ai/Raid/Uld/Mimiron/`:

- 1a targets: `Jobs/MimironTargets.cpp`.
- 1b walk-in and pocket: `Jobs/MimironHandover.cpp`, `Jobs/MimironApproach.cpp`.
- 1c the core: `Jobs/MimironCore.cpp` (about lines 200 and 236) and the constants in `Jobs/MimironCommon.h` (lines
  110-111 and 154 hold the Shock Blast distance, its margin and the core's release percent).
- 3 Shock Blast: `Jobs/MimironDodges.cpp`.
- 4 spray lanes: `Jobs/MimironHazards.cpp`.

**Never build proposal 2:** the phase 4 tank keeps his 20 yd run from Shock Blast and his new spots away from fire, and
the raid follows the boss.

**Baseline:** window 229's 30 pulls of the rewrite: 29 kills, median 8:54, page below. Measure on those pulls the
figures the study's table names (phase 3's median, third landings, the unit's health at its first landing, melee out of
reach a Shock Blast, sidestep yards in phase 3, Water Spray hits a pull) and use them as "Today", as the study's are
from window 214, before the rewrite. If the reader `tools/botobs/bosses/mimiron.py` does not print one of them, add it.

**The beam** (npc 33856 casting 63292, 63295 or 63294) is read by nothing yet. Check in the server script
`boss_mimiron.cpp` that the npc and its cast are there for a bot to see from the first second of phase 3, and which
state it is gone in, before anything keys on it.

New raid places need a probe: name each with map 603 and its height in your report.
