# The Lich King, round 48: the second winter, the Vile Spirits, and heroic's Val'kyrs

Two changes the user picked (decision 433 in `docs/plans/icc-test-runs/icc-test-runs.PLAN.md`), numbered as in
`docs/plans/lich-king-video-study/lich-king-video-study.PLAN.md` § Proposals, and one open cause. 433's order had 8 and 9 next; they
come later, since Infest and tank deaths cost little after round 47. Evidence, replays, code lines and risks of 16 and 17:
`docs/plans/lich-king-video-study/facts/kills-phase3.md` sections 2 to 4 and "Worth copying". Its code lines are older than rounds 45 to
47 and may have moved.

**Why.** Window 226 pulled round 47 (`b41aa01fd`), 30 pulls a size, no kill. 25N loses its sixth raider at 8:34 to 8:37 with him at 39%: 27 pulls
reach the second winter, where Raging Spirits kill 29 and his strip 22; over a whole pull his melee kills 7.7, Spirit Burst 7.3, Defile 6.4.
25H has him at 55 to 59% at the sixth death (7:17 to 7:50) and would kill him at 16:26 to 16:46 against a Berserk at 15:00; there the raid
still goes over the edge, 16.3 a pull.

## Changes, in the order to build them

1. **Study 16: the second winter where he stands.** The three groups go to the side where he is held at 40%, away from a puddle, not
   always north. From 43% a Defile's target runs inward. Touches 232 and 410: three groups, their distances and both tanks'
   places relative to the groups stay, only the side moves.
2. **Study 17: the free tank takes the Vile Spirits.** He stands 20 to 25 yd ahead of the stack and walks to each landing spirit, with a
   button of 12 s or longer and a healer or two; the other tank keeps the Lich King for that Soul Reaper with a strong save;
   shields on everybody from the cast on. Without a soaker the raid stands 6 yd apart. It replaces the immune dealer 10 yd ahead.
3. **Raging Spirits in the second winter.** They kill 29 in 27 pulls at 25N. Say how (first swing, Soul Shriek, no tank on it, a tank dead) and fix
   what is a rule that fails. Round 47's first swing stands at 4 raiders killed at 25H and 10 at 25N; the aim was under 5.
4. **Heroic's Val'kyrs: find the cause, then fix it.** At 25H 77% of full waves fly on one line (25N: 47%), the grabbed stand a median 3.0 yd
   apart, 86% of the damage dealers are on a Val'kyr, 98% of those on the same one, and still 0.64 a wave are freed (25N: 2.73). A
   Val'kyr lets go at a median 70% of her health after 20.3 s. Account for the damage of that 20 s: who deals what to which Val'kyr, how much area damage reaches the
   other two, what the 31% walking melee and the 10% walking ranged lose, whether the first one dies late or the change
   to the second is slow, and what her health is in points against the damage available. If the raid cannot free more
   than one at this gear, say so with the numbers: the user decides about her health modifier with them.
   The first wave of a pull frees 45 of 73, the later ones far fewer: compare the two, dead raiders and cooldowns included.

433's other picks (8, 9, 11 to 13, 15) and the stand from 43% to 40% at 345 degrees (an open question to the user) are not part of this round.

## Judge round 47

From the reader's output for window 226, `window226/ana/lk25h.txt` and `lk25n.txt` in the scratch folder, against the table in the polish log.
The verdict I reached: keep all of it. Write each value into the round log, and name what missed its aim: one line at
25N, freed a wave and over the edge at 25H, first swing at 25N.

## Next pulls must show

30 pulls a size, against window 226 (25H; 25N):

| Change | Good when | Back out when |
|---|---|---|
| 1 | no raider of the second winter dead to a puddle beside the places; deaths of it to his strip under 11 (22) | more deaths a second winter than in window 226 |
| 2 | no Spirit Burst on three or more raiders at once; Spirit Burst deaths under 3 a pull at 25N (7.3) | the free tank dead in a wave of spirits in more than 1 of 4 waves, or his tank dead in the Soul Reaper it covers in more than 1 of 5 |
| 3 | Raging Spirits kill under 10 in 27 second winters (29); first swings under 5 (10) | - |
| 4 | what your cause predicts; at least 1.3 freed a wave and under 8 a pull over the edge at 25H (0.64, 16.3) | fewer freed than in window 226 |
| all | 25N: the sixth death after the second winter in half the pulls, and a first kill | - |

The reader (`tools/botobs/bosses/the_lich_king.py`) prints most of these; add the ones it lacks, with tests.

25H is judged by how far it gets, 25N by kills. The Val'kyrs keep their 1.3 health modifier on the server.
