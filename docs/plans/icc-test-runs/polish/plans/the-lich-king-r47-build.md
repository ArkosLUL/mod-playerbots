# The Lich King, round 47: phase two on one spot

Four changes the user picked (decision 433 in `docs/plans/icc-test-runs/icc-test-runs.PLAN.md`), numbered as in
`docs/plans/lich-king-video-study/lich-king-video-study.PLAN.md` § Proposals, in one build: they all keep the raid in one
place, and the later picks 8 and 9 only work on such a raid. Evidence, replays, code lines and risks:
`docs/plans/lich-king-video-study/facts/kills-phase2.md` sections 1, 2 and 5, and `facts/ours-late.md` sections 3, 4, 6, 8 and
9. The code lines there are older than rounds 45 and 46 and may have moved.

Places are (bearing in degrees, yards from the platform's centre), as in the boss doc's Layout. The platform is a gameobject
floor that navprobe cannot see, so check a new place against the rim and the winter's floor by the distances in the boss doc.

**Why.** 0 of 60 clean on `f31924e91` (window 224). 25H wipes at a median 8:21 with him at 60-63%, and his health falls too slowly to
beat the Berserk (17:34 at the pace so far). 25N loses its sixth raider with him at 39-43%, most of all to Val'kyr drops: 3.3
raiders a pull go over the edge, at 25H 10.8.

## Changes, in the order to build them

1. **Study 4: the camp for the grabs.** For a Val'kyr wave the camp stands about 10 yd out at bearing 250 (tune 8 to 12), not at
   (180, 5), with him beside it and the raid at his back as now, packed as tight as it goes from 2 s before the summon. Carriers
   of one wave then leave on one line (100% of grabs from a pile of 4 yd, 83% from 6 yd, 46% from 8 yd in the replay; 32%
   today). While the carriers are within 8 yd of each other, area spells go into them; single target spells stay on the
   called Val'kyr (416). Without the area spells the shorter flight to the edge gains only 8%, so build both.
2. **Study 7:** while a Val'kyr carries, ranged and healers stand. A ranged walks only once the called Val'kyr is past
   38 yd. Carried players get heals and shields like everybody else. Replaces 416's follow for ranged and healers.
3. **Study 5:** for a Defile only its target runs; whoever stands within 13 yd of the puddle steps off. Replaces 86, 146 and 173
   (everybody but the tanks runs apart 3 s before the cast). The target runs 12 yd: in the replay that hits 0.37 others a
   Defile, running as far as today 0.80. The spread stays for a target that does not run (a player, a stunned bot): all have to
   clear 10 yd in 3 s then. The camp moves away from a puddle that would fill it.
4. **Study 6:** ranged shoot him before a siphoning Val'kyr (25H only: she siphons below half health there). A siphoner comes
   first only while more than 6 are up or it is under 10%.

The other picks of 433 (8, 9, 11 to 13, 15 to 17) are later rounds: build none of them here.

**Also in this round, from round 46's own aims** (window 224, 54 pulls at 25H and 59 at 25N read, voided first pulls included):

5. A Raging Spirit's first swing still killed 14 raiders at 25H and 33 at 25N; the aim was under 5. Of the 157 and 336 spirits
   only 98 and 215 were taunted inside the root, and 3 and 23 of those taunts were lost. Find why the rest got none (no tank in
   reach, taunt on cooldown, no one on the spirit's threat list, two spirits on one tank) and fix it.
6. On the walk into phase two at 25H an Ice Burst hit in 41 of 54 pulls (17 of 59 at 25N); the aim was one pull in three. The deaths there
   met their aim (1.1 and 0.1 a pull), so fix this only if the cause is a rule that did not do what round 46 meant.

## Judge round 46

Its verdict is in the reader's output for window 224: `lk25h.txt` and `lk25n.txt` in the scratch folder's `window224`. Met: deaths into
phase two 1.1 and 0.1 a pull (4.8 and 0.3 before), Soul Shriek hits there 1.0 and 0.4 (4.2 and 3.6), the spirits' tank dead there in 1
and 0 pulls, no second without a healer in the free tank's reach, no phase one wipe. Missed: 5 and 6 above. Keep 1, 2, 3 and 10.
Rounds 43 to 45 are settled by the same pulls: he has no pull on an older build that a freeze did not spoil.

## Next pulls must show

30 pulls a size, against window 224's figures in brackets (25H; 25N):

| Change | Good when | Back out when |
|---|---|---|
| 4 | carriers on one line in 70% of full waves; 1.3 Val'kyrs freed a wave at 25H (measure window 224's first); under 5 raiders a pull over the edge at 25H, under 1.5 at 25N (10.8; 3.3) | fewer freed a wave than in window 224 |
| 5 | yards walked at a Defile down, damage up; no more others hit as it lands than in window 224 (measure) | more than 1.0 others a Defile hit as it lands, or a wipe by a puddle in the camp in 2 of 30 pulls |
| 6 | 60k damage a second on him in phase two at 25H (40k in the study) | Infest deaths a minute of phase two rise with more than 6 siphoners up |
| 7 | Infests 2, 4 and 6 kill as few as 3 and 5 | more tank deaths a minute of phase two than in window 224 |
| 5 of this list, the first swing | under 5 raiders killed by it in 30 pulls (14 in 54; 33 in 59) | - |

The reader (`tools/botobs/bosses/the_lich_king.py`) prints each of these figures; add the ones it lacks, with tests, and
write window 224's value of each into the boss's round log.

25H is judged by how far it gets, 25N by kills. The Val'kyrs keep their 1.3 health modifier on the server until change 4 is tested.
