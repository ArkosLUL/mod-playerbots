# Sunwell Plateau (map 580)

Strategy key `sunwell`, files in `src/Ai/Raid/SWP/`, upstream's (#3111) with no Custom changes: a
merge takes upstream's side. Cross-raid conventions are in [README.md](README.md).

## Target exclusions

`RaidSwpStrategy` overrides `HasTargetExclusions()` / `AppendTargetExclusions(GuidSet&,
TargetValueExclusionType)`, the `Strategy` API for keeping units out of target values; BWL, Kara, MC,
SSC, Ulduar and the Magisters' Terrace and Underbog dungeon strategies use it too. What it costs per raid is in
[../engine/raid-mechanics-lessons.md](../engine/raid-mechanics-lessons.md#what-a-strategy-costs-per-raid).
