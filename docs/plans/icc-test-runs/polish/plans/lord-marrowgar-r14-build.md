# Lord Marrowgar, round 14: the raid stays inside him through Bone Storm

Decision 435 in `docs/plans/icc-test-runs/icc-test-runs.PLAN.md`: the five changes of
`docs/plans/marrowgar-video-study/marrowgar-video-study.PLAN.md` § Proposals, all in this one round. That file holds each change, its replayed numbers
and its risks (§ Details for the builder); `facts/ours.md` beside it holds our side with the rule behind each walk. The scripts and the 30 parsed 25H
pulls are in `D:/OBSRecordings/marrowgar-study/replay/` (`README.md` there).

**Where he stands.** 60 pulls on `9aed8c1b4`, the study's "window 199": 25H 30 of 30 clean at a median 3:12, 25N clean in 10, 9 and 10 of 10. No
kill is at stake: the round is for a shorter fight with less walking, and nothing may get worse.

## Changes, in the order to build them

1. **3, outside places round his fixed spot,** and none on a floor more than a few yards off. It fixes bots sinking through the floor, and 4 stands on it.
2. **5, no "set behind" for inside melee,** as other ICC bosses hold it.
3. **4, two hunters outside at 31 yd,** at 70 and 290 degrees, the bearings of their soak places. Without a hunter the next ranged takes the place.
4. **1, the storm:** the raid stays on its inside places; soaks at 20 yd round his spot, both tanks at 180, a hunter each at 70 and 290. A soak dodges
   Coldflame along the ring and never inward. Nobody but the soaks stands more than 11 yd from his spot.
5. **2, healers fill the raid up in the storm's cast and a Divine Sacrifice is up as it lands,** another paladin's each storm. 2 falls with 1.

Decisions 28, 63 and 145 stay; the eight Coldflame baits of 62 become two. A raid of 10 has fewer hunters and tanks: run the same tactic with whoever
fills the soak places, and say in the summary who does when a hunter or the second tank is missing or dead.

The study's floor check covers the rings at 18, 20, 21 and 22 yd (all headings, sight to his spot clear) and 31 yd (solid but for 140 to 240 degrees).
Any other new place needs map 631, x, y and height in the summary, for a floor check before the merge.

## Next pulls must show

Judge each change alone by the study's "Works if" and "Back out if" table, at 25H and at 25N (its figures are 25H's; read 25N's from the reports named
in the brief). `tools/botobs/bosses/lord_marrowgar.py` gets one line per change: melee time in his reach during a storm, covers up as a storm lands and
bots under 35% at the first hit, bots under the floor, bots outside and the walking between storms, and moves by `set behind` on inside melee.

Adds that are summoned have their own level again since `3d49bc45e`, so spike health differs from those 60 pulls.
