# Skulls, the ranged place in phase 3, and the extra portal wave

Measured by the raid polish loop session on the 60 newest `uld-yogg` pulls (25N, Freya alone, 46 kills, 14 wipes), 2026-12-24. Adds to
[ours.md](ours.md), whose Sanity totals and insane count it confirms. **Estimate** marks a replay or a model. Nothing here is built.

## Laughing Skulls: most hits land while walking, and a sideways walk avoids them

- The skull turn (`Classes/YoggSaronActions.cpp:1314`) returns false while `bot->isMoving()`, so it never works on the way through a room.
- A pull takes ~175 skull hits: 139 walking, ~36 standing.
- Of the 139: **109 (78%) are avoidable by walking the same path at full speed with the body turned sideways**, another 18% only by walking
  backwards, and 4.9 hits a pull by neither.
- A real player strafes at full run speed, so this is ordinary play. On the server a spline keeps its start facing with
  `MoveSplineInit::SetOrientationFixed(true)`, which is how `MotionMaster::MovePointBackwards` works.
- Phase 3 then starts with the brain team at 74 Sanity instead of 56 (**Estimate**).

## Where the raid stands decides who pays for Yogg's gaze

First ticks a pull in phase 3, by what the victim was doing:

| Bots | Ticks |
|---|---|
| Ranged shooting Guardians | 71.6, all of them with the Guardian less than 65° off Yogg |
| Melee on Yogg before 12% / in the burn | 49 / 18.6 |
| Ranged on Yogg in the burn | 20.6 |
| Melee on Guardians | ~12 |
| Tanks | ~10 |

- The ranged stand 39 yd east of Yogg, with the Guardian piles (1998, −15.4) and (1998, −30.4) between them and him.
- From about (1996, −21 to −30), 16 yd from Yogg and outside his 14 yd knockback, a Guardian is 65° or more off Yogg 80% of the time, so a
  ranged bot can shoot it with its back to him.
- Drawback: 45-55% of the time the Guardian is then under 8 yd away, inside a hunter's minimum range. (1990, −39) and (1993, −15) do worse.
  **Not navprobed.**
- A gaze also costs damage: 34.8 casts start inside gaze windows against 71.6 expected, and the raid deals 143K/s there against 175K/s outside.

## Insane raiders a pull without wells (**Estimate**, same hits replayed)

| Rules, added one after another | Phase 3 as long as now | 10% longer, with a fourth portal wave |
|---|---|---|
| As today | 2.7 | 7.3 |
| Sideways walk past the skulls | 1.4 | 4.0 |
| Ranged place beside Yogg | 0.6 | 1.7 |
| Look away early when Sanity won't cover the gazes left | 0.1 | 0.1 |

With all three, 91% of pulls have nobody insane, for 11.6 early turns a pull.

## Without Freya's 10% damage the Brain needs a fourth portal wave

- It drops 28.5, 24.8 and 16.9 points a wave today, and 54 pulls end phase 2 in three waves.
- With damage divided by 1.1 and the door 1.5 s later, **54 of 59 pulls need a fourth wave**: +80 s of phase 2 and of Psychosis.
- Winning that wave back takes the same +10% inside the brain room, so a stronger brain team or cooldowns kept for the last wave are worth
  a look.

## The phase 3 race, second model

Kaplan-Meier on the first tank death, 23 s of grace, fitted to today's 77%:

| Case | Wins |
|---|---|
| 10% slower | 53% |
| the same, tanks also die 5% / 10% sooner | 39% / 25% |
| 10% slower, +4% damage from the ranged place | 64% |
| that, and 3 healers with a 20th damage dealer | 75% |
| 10% slower, tanks last 10% longer | 75% |
| that, and +4% damage | 82% |

Healing the tanks before a full-health Guardian's hits land is being built for Yogg-Saron now (branch `rt/predict-r2`, decision 415 in
[icc-test-runs](../../icc-test-runs/icc-test-runs.PLAN.md)). Its first pulls with Freya come in test window 218, and show whether tanks last longer.
