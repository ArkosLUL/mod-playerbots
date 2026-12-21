# Polish history: Sartharion

Older rounds of [the polish log](../sartharion.md), oldest first.

## Round 1 (2026-12-21, on `9aed8c1b4`)

**Read**: window 198's report (30/30 valid, `os1`-`os30`) and its six
summaries; `--drag` on all 30; `--loose` on the five pulls where he stood off
his place; `--flamebreath` and the boss path on `os17`; the investigation
behind decision 353 (windows 197-198); the new `--pile` on all 30.

**Deaths by mechanic**: Flame Breath 21 (`os17` 20, `os23` the main tank);
melee from Sartharion 9 (4 pulls, `os17` 5 after the main tank died); melee
from Tenebron 8 (7 pulls, 0:30-0:36); melee from Vesperon 4 (3 pulls); own
Twilight Shift 4 and Torment 2 (`os17`); Shadow Breath 3 (`os21`).

**1. Decision 353, the off-tanks at the pile.** `--pile` over the 29 pulls
with the drakes dead (medians per pull): the off-tank 47 yd from the pile and
62 from him, within 8 yd of the pile 10% of the time; the second off-tank 26
and 40 yd, 14%; blazes on the off-tank 32%, the second 27%, ranged 30%. After
the drakes 66 Misdirections went onto the main tank and 133 onto the off-tank.
Root: `OffTankAnchor` falls back to `OFFTANK_IDLE_SPOT` once no drake is
landed; the second off-tank has no hold and chases by `rear flank`;
`RedirectTarget` names the off-tank whenever a blaze or whelp is up, else the
main tank. Fix: `OffTankAtPile` (an assist tank on the platform once
`DrakesGone`) runs `sartharion offtank hold` under the off-tank movement rule
and the tank charge hold; its anchor is `OffTankPileStand`, the melee flank
stand 4.5 yd further out (`OFFTANK_PILE_BACK`), pushed east along a wave's
corridor Y to stay 23.3 yd from him; `CorridorGroupFor` gives assist tanks the
melee corridors after the drakes; `PileAddFor` picks the nearest blaze or
whelp within 30 yd not on the other off-tank, loose first, and the hold
class-taunts it; its tank target drops the other off-tank's adds and him; the
threat brake covers assist tanks; `BlazeTankFor` and `RedirectDumpTarget` give
Misdirection its tank and dump shot.

**2. Hunters taking him at 0:10-0:15** (`os6` 0:12.5-0:15.3, `os8`
0:10.2-0:15.2, `os24` 0:10.7-0:15.5, `os30` 0:12.7-0:15.2, each a hunter). On
`os8` Obsiau's brake held at 0:08.546, an Explosive Shot tick (0:09.553) and an
Auto Shot (0:09.611) still landed, and he was on the hunter at 0:10.201. A
bug: the
brake means to keep every damage dealer under the main tank. Fix:
`UpdateSartharionThreatBrake` interrupts a held bot's auto-repeat spell aimed
at him; the `auto shot` action stays zeroed by the brake multiplier.

**Not picked**: Tenebron's landing (first by pulls) and the `os17` walk, left
for the next round: `--landings` and `--drakes` on `os10`, `os12`, `os14`,
`os21`, `os22`, `os26`.

**Next window should show**: in `--pile`, each off-tank within 8 yd of the
pile at least 70% of the time with the pile 7 yd or less and him 22-25 yd
(medians), blazes on the off-tanks 70% or more, no Misdirection onto the main
tank after the drakes and its shots mostly on blazes; in `--loose`, no stretch
on a hunter at 0:10-0:15 (was 4 of 30) and none on an off-tank after the last
drake's death (before it, the bear already held him at 0:07-0:12 in 3 pulls).

**Back-outs**: the pile goes if `--loose` shows him on an off-tank after the
last drake's death in 2 or more pulls; the Auto Shot interrupt goes if
hunters still take him at 0:10-0:15 in 2 or more of 30 or the kill's median
comes 10 s later with no fewer such stretches. No number retuned.

**New coordinates to navprobe (map 615)**, the pile stand for him at (3230,
504) and (3228.5, 504.7): no wave (3246.85, 520.15), (3246.20, 519.90); left
wave (3251.53, 513.00), (3250.31, 513.00); right wave (3246.85, 535.50),
(3246.20, 535.50). For him at (3238.8, 518): (3232.36, 540.43), (3232.36,
551.00), (3227.00, 535.50).

**Verdict on the previous fix**: none, round 1.
