# The Lich King, round 52: heals ahead in phase three, and a taunt on the Vile Spirits

Two changes the user approved on 2026-12-26 (decision 443 b and d in `docs/plans/icc-test-runs/icc-test-runs.PLAN.md`). Both work in phase
three and run at every size and difficulty.

**Why.** Window 234 pulled round 50 (`be4cc1a46`), 30 pulls at 25N, 5 kills; 23 of the 25 wipes are in phase three. His tank died there 36
times with the raid up, in 17 of 28 pulls, and starts 7 wipes with no other cause; a cast heal is under way at 27% of his hits of 25k or
more, against 59% in phases one and two. Spirit Burst kills 7.6 a pull. Round 51 (`144871173`: the drain's healers, the earlier crossing before a
Harvest Soul) answers the lost Harvests and has not been pulled yet: leave its rules as they are.

## Changes, in the order to build them

1. **Heals ahead of the hits on his tank in phase three (443 d).** 413's rule as it runs in phases one and two, switched on by
   `PredictsHits` in `Jobs/LichKingPredict.cpp`. Work out what else has to follow the phase:
   - `Attackers` counts his haste after a Soul Reaper and the Raging Spirits in phase two only. Raging Spirits outlive the second winter.
   - Who the hits fall on changes: the free tank soaks the Vile Spirits and covers for no Soul Reaper then, so his own bursts matter.
   - `StandsToHeal` holds a healer in place. In phase three the raid changes sides at a Vile Spirits cast or once the old spirits are gone,
     and a Defile moves everybody. A hold for a tank there was rejected once (round 28, "Ideas tried and rejected" in the log): the healer
     must not miss the crossing or stay in a Defile for a cast.
   - Harvest Soul's two healers heal the victim first (round 51), and the shields for a landing of the Vile Spirits come first too.
   - The saves (`AssignSaves`) run from the same code: check what phase three keeps for a Soul Reaper before they spend it.
2. **The free tank taunts Vile Spirits that fly past him (443 b).** Section 5 of `the-lich-king-r50-tactics.md` holds the rule, its source, the
   replay (at most 108 of 483 raid hits spared) and the code lines. In short: with no Raging Spirit needing the taunt, he taunts the woken
   spirit nearest the raid, within 30 yd, not already coming to him, and does not walk after it. `IccLichKingTauntAction` attacks what it
   taunted and must not do that here. Army of the Dead, stuns and knockbacks on them stay out (94).

Each change has to come out alone. One code path for all sizes; what acts on one mode only is named with its reason.

## Next pulls must show

30 at 25N, `--window`, 18 or more alive. "Before" is window 234; window 237 plays round 51 alone and gives the figures to judge against.

| Change | Before | Aim | Back out when |
|---|---|---|---|
| 1 a cast heal under way at his hits of 25k or more, phase three | 27% | 50% | under 35% |
| 1 his tank dead in phase three with the raid up | 36 times in 17 of 28 pulls | 15 | no fall |
| 1 healers left behind at a crossing, or hit by a Defile while casting ahead | count it | none | 3 or more deaths in 30 pulls |
| 2 bursts on a tank before the next cast | 76% | 85% | - |
| 2 the free tank dead by bursts | 4 of 57 waves | no more | over 1 in 8 waves |
| 1, 2 Spirit Burst deaths a pull | 7.6 | under 6 | over 9 |
| pulls at 10% | 5 of 30 | 10 (a guess) | - |

The reader (`tools/botobs/bosses/the_lich_king.py`) prints most of these; add the ones it lacks, with tests.
