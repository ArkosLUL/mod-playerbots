# The Lich King, round 46: the change to phase two, and the free tank's spot

Four changes the user picked (decision 433 in `docs/plans/icc-test-runs/icc-test-runs.PLAN.md`), numbered as in
`docs/plans/lich-king-video-study/lich-king-video-study.PLAN.md` § Proposals. Evidence, code lines and replays:
`docs/plans/lich-king-video-study/facts/ours-early.md` sections 1, 5 and 7. The code lines there may have moved.

Places are (bearing in degrees, yards from the platform's centre), as in the boss doc's Layout.

**Why.** From 7 s before phase two to 20 s after it starts the raid loses 6 (`9bf26f496`) to 10 (round 45: `0cbe79887`, `7a4835dc6`) players, and three
phase one wipes came from a free tank out of its healers' reach. Every raid watched on video leads its spirits in on
their own line and loses nobody there.

## Changes, in the order to build them

1. **Study 1: one tank takes the spirits in on its own.** At the Quake cast, not later, the tank that will not hold him in phase
   two takes every living Raging Spirit and waits at (180, 38) until each has shrieked once since the cast. Then it
   brings them to the place beside him, as today (324 keeps that place, only the arrival changes). It gets a cooldown for the
   wait: two nearly full spirits killed one such tank in the winter. (180, 38) lies on the ring where the raid waits
   today, so it is floor until the Quake lands and after it. The mirror place (290, 38) is out of the healers' reach.
   `WinterTankFor` counts a Shambling as two, so in 9 of 16 pulls his next tank holds a spirit: settle who takes it.
2. **Study 2, only together with 1:** everybody else stays at the winter places 3 s longer and walks straight in, without
   the stop at 38 yd. Ranged stop to shoot while an Ice Sphere is within 25 yd. Straight in at the cast without the 3 s and the
   stop nearly triples the Ice Bursts in the replay.
3. **Study 3:** the spirit's tank taunts it 0.5 to 1 s before its 3 s root ends, not after (`LichKingTanks.cpp`, the duty skips a
   rooted spirit). A taunt sticks only if somebody is already on the spirit's threat list (111 of 116 had someone) and lasts
   3 s. It stays off a spirit a player tank holds.
4. **Study 10:** the free tank's spot in phase one never lies more than 5 yd from its place on the ring (`AddTankStand` in
   `LichKingStands.cpp` creeps with the foremost Shambling, up to 19 yd). Not replayed: whether a Shambling's Shockwave
   cone then covers the camp. Check that on recorded pulls first; if it does, choose the nearest spot that keeps the cone off.

The other picks of 433 (4 to 9, 11 to 13, 15 to 17) are later rounds: build none of them here.

## Next pulls must show

On a server without freezes, 30 pulls a size, against the figures in brackets (`9bf26f496` and round 45's builds):

| Change | Good when | Back out when |
|---|---|---|
| 1, 2, 3 together | under 3 deaths from 7 s before to 20 s after phase two starts (5.7); under 3 Soul Shriek hits on non-tanks there; Ice Bursts there under 1 in 3 pulls (3 in 4) | the spirits' tank dies there in more than 1 of 5 pulls |
| 3 alone | raiders killed by a spirit's first swing under 5 in 30 pulls (34 in 45) | taunts lost to the root's end in more than 1 of 5 spirits |
| 4 | no second in phase one with no healer in the free tank's reach (2.6 a pull) | more phase one deaths to Shockwave than on `9bf26f496` |

The reader (`tools/botobs/bosses/the_lich_king.py`) prints each of these figures; add the ones it lacks, with tests.

25H is judged by how far it gets, 25N by kills.

## Judge first

Rounds 43 to 45 have no verdict yet. Their newest pulls: 25H on `7a4835dc6`, half of the raids with predictive healing off (the trace
header says which), 25N on `9e5afc2f4`. Server freezes spoiled most of them. Use the stretches away from a gap in the
snapshots for what the bots do, and leave kills and deaths to the next pulls.

Known on the next build: summoned adds have their own level again. Val'kyrs, ghouls, Ice Spheres and Vile Spirits have 9.7% less
health than on every build so far. He, Shamblings and Raging Spirits stay as they are.
