# ToC 25H speed kills against our strategies

The user's ask (2026-12-22): find speedrun kills of Trial of the Crusader 25 heroic, analyze them and compare them
with our current strategy for each boss. The research is done. The user agreed to 1 to 4 and 8 of the
[proposals](#proposals-across-the-raid) the same day; the raid polish loop builds and tests them as decisions 394-398 of
[icc-test-runs](../icc-test-runs/icc-test-runs.PLAN.md) (windows 210 and 211). Each boss doc holds the evidence,
arithmetic, risks, code places and back-out rule of its proposals; read it before building one.

Footage, kill times and landmarks: [toc-speedrun-study.SOURCES.md](toc-speedrun-study.SOURCES.md). Four videos came in after
the boss docs were written (`katsa-disc`, `warmane-tank`, `spriest-beasts`, `anub-qos`); what they change is in the boss docs.

## Result

Our medians are the newest traced 25H builds of 2026-12-20. "At their health" divides ours by 1.3. `navion` is the kill set
nearest to our gear and tank, healer and damage split.

| Boss | Ours | At their health | `navion` | Fastest | What the gap to equal gear is |
|---|---|---|---|---|---|
| [Northrend Beasts](facts/northrend-beasts.md) | 6:44, 30 of 30 kills | 5:17 | 5:27 | 3:20 | none; ~80 s of ours has nobody hitting, 26.5 s of it fixed by the script |
| [Lord Jaraxxus](facts/lord-jaraxxus.md) | 3:46, 30 of 30 | 2:54 | 2:42 | 1:30 | add kills, above all a volcano killed with him at ~7% |
| [Faction Champions](facts/faction-champions.md) | 5:15, 30 of 30 | 4:02 | 3:41 | 2:01 | no DoTs beside the kill target, 3.5 s lost a switch |
| [Twin Val'kyr](facts/twin-valkyr.md) | 4:07, 27 of 28 | 3:10 | 2:31 | 1:34 | melee reach the right twin 34% of the time: ~40 s |
| [Anub'arak](facts/anubarak.md) | 7:44, 22 of 30 | not a division: 1.3 health forces a second submerge | 4:54, about 7:10 on our health | 1:53 | area damage reaches one burrower pair, theirs all four |

The Twins row predates round 5: window 209 has them at 3:23, 29 of 30.

The record kills' remaining lead is raid damage: gear, seven or more death knights, one or two tanks and one to three healers.

## Proposals across the raid

Gains are estimates from the boss docs. One change a boss and window, so an effect can be told apart.

| # | Boss | Change | Gain | Confidence | Risk |
|---|---|---|---|---|---|
| 1 | Jaraxxus | At 12% health or less, damage dealers ignore new adds | ~13 s | high | low |
| 2 | Champions | DoTs on the melee champions our DKs hold in Chains of Ice | 14-25 s | medium-high | medium |
| 3 | Beasts | Last two snobolds wait for the walk-in unless on a healer | 8-10 s | high on direction, medium on size | medium |
| 4 | Beasts | No tank-held check for burst while Icehowl is stunned | ~2 s | high | low |
| 5 | Twins | Stack on the portal (`TWIN_STACK_IN` 4 to 0). Window 209 left neither twin in reach 12% of the time, just over the 10% line | under ~8 s after round 5 | high on cause, low on size | medium |
| 6 | Beasts | Damage dealers walk to the worm's coming spot during a submerge | ~6 s | medium-high | medium |
| 7 | Champions | Ranged move to the next champion ~3 s before a death | 7-14 s | medium | medium |
| 8 | Anub'arak | Burrower pairs ~17 yd apart instead of 28. The distance is seen in videos, turning the pair to his side is our own idea | ~28 s | low-medium | high: side tanks |
| 9 | Jaraxxus | Tank drags him onto the portal and the volcano | ~10 s | medium-low | high: reverses the boss doc |
| 10 | Anub'arak | Army of the Dead at 10% or less with a tank dead | 0-2 wipes in 30 | low | low |
| 11 | Beasts | Dying Acidmaw tanked near Dreadscale | 3-4 s, fewer deaths | low-medium | medium |
| 12 | Jaraxxus | Casters and healers in pairs 13 yd apart | deaths, not time | low-medium | medium: reopens the no-spread decision |

**Recommended first round:** 1, 2, 3 and 4 in one window, then 5 to 7. 8 gets a window of its own.

Checked against the code or a frame before this was written: 1 (`yep-0743-tip`, `GetJaraxxusDpsTarget`), 2 (panels of `yep` and
`ash-tank`, `Unit.cpp:16284` and its three callers, the champions' `RecalculateThreat`), 3 (`seonsu-beasts-0120`,
`GetGormokSnoboldPick`), 4 (`BurstWindowStrategy.cpp:98`), 5 (`navion-1407`), 8 (`joardee-rsham-1438`), 10 (the block in
`AnubarakDefinition.cpp:273`). The gains were not re-derived.

## Raid doc lines to correct when a boss is next touched

- `northrend-beasts.md`: snobolds still on Gormok when he dies are ejected and fight 5 s later
  (`boss_northrend_beasts.cpp:359-370`), they don't despawn; a combat stalker holds the raid in combat through the walk-ins
  (`instance_trial_of_the_crusader.cpp:482`); heroic Frothing Rage can be dispelled since core `69ac8258c` (not re-checked).
- `faction-champions.md`: 25H health is 4.19M and 3.35M (cloth), not 4.64M and 3.71M.
- `lord-jaraxxus.md`: the baseline 3:30 is from before core `bb5f0b584`, when a kick could cancel the volcano.

## Comparing on equal terms

For whoever extends the study with new footage.

- **Our bosses have 1.3 times the health in the videos** (`AC_DUNGEON_SCALE_STAT_MODIFIER_RAID_HEROIC_BOSS_HEALTH`, confirmed on
  `mhp` in our traces; boss damage is 1.0). The setting also covers a boss's direct summons (portal, volcano, snobold, scarab), but not
  the burrowers. 25H here: Gormok 15.41M, each worm 8.70M, Icehowl 23.57M, Jaraxxus 34.44M, twins 50.76M shared, champions
  4.19M and 3.35M, Anub'arak 35.35M.
- **Classic is not our server.** Its kills had Bloodlust on every boss, since a boss kill clears Sated. Where a video relies on a
  mechanic, the core script (`src/server/scripts/Northrend/CrusadersColiseum/TrialOfTheCrusader/`) decides.
- **Traces:** map 649, `"diff":3`. Beasts are filed as `gormok-the-impaler`, champions under the first one engaged. Run
  `tools/botobs/bosses/<boss>.py` and `batch.py` without `-I`.
- **Media:** `G:/DevStuff/GitHub/azerothcore-wotlk-pb/build-toc-wt/_guides/`: `video-raw/`, `img/video/<boss>/`, transcripts in
  `text/video/`.
- **Proof:** a frame for each video claim, `file:line` for each claim on our code, trace names for each figure; **Inference** and
  **Estimate** marked. Camera positions need `navprobe` before anyone builds on them.
