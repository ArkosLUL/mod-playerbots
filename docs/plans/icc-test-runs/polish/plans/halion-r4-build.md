# Halion, round 4: keep the tanks alive in both realms

Five changes the user picked (decision 439 in `docs/plans/icc-test-runs/icc-test-runs.PLAN.md`), numbered as in
`docs/plans/halion-video-study/halion-video-study.PLAN.md` § Proposals. That study is the plan: its § Details for the builder holds
the wiring, the code to touch and the traps, its § What each must show the figures, `facts/ours.md` the evidence. Read those three
first; this file only sets the order, the limits and what the study leaves open.

**Why.** No kill in 34 heroic pulls, best 15% left. They end when a tank dies, mostly the first one inside, from 80% to dead in 3 s.
Real raids take the same hits; their tank is full again when the next one comes.

## Changes, in the order to build them

1. **Study 5: Earth Shield and Beacon of Light go to the tank of the caster's own realm.** First, because 1 and 2 count on it.
2. **Study 2: the holy paladin goes inside for phase two, Discipline stays out.** They change places again at 50%. A raid without
   that pair keeps today's duties.
3. **Study 1: predictive tank healing, one prediction a realm, heroic only**, from the entry at 75% on. Heroic only because the
   mechanic it answers is: on normal no tank dies in one burst. The hits no heal can stop press the tank's button, then an
   external of the same realm; round 2's and 3's health limits stay as the fallback.
4. **Study 4: the tank inside rests 45 to 50 degrees ahead of the next beam**, not 30, proven in `halion_plan_test.cpp`.
5. **Study 3, the shout half only: a warrior tank keeps Demoralizing Shout up on a single boss** while no equal debuff is on it.
   This one is in the warrior tank's class strategy and runs on every boss.

Not in this round: 6 and 7 of the study, any talent template (`Playerbots.PremadeSpecLink`), Halion's health, the raid's roster.

## Limits

- Shared code changes only where the study names it: the shout, a realm check in the two target choices of change 1 (or the choice
  made in Halion's own folder, which is better if it costs no more), and what predictive healing needs. Each must leave every
  other boss exactly as it is, except the shout.
- Lay on Hands stays exactly as it is, out of the saves of change 3 too (the user, 2026-12-25: "Let's wait for now, I don't think
  Lay on Hands is a make or break change"). That settles open question 2 of Halion's polish log.
- Halion's first hit outside comes 0.2 s after the way out opens at 50%, so Discipline must already stand in reach of the outside
  tank with a shield on him, and that tank opens with a strong button.
- Round 3 changed the entry, the externals and the exits. Build on it, undo nothing of it without a pull that shows it wrong: its own
  pulls are in window 227 and may be read while this round is built.

## Next pulls must show

The study's table, against window 227's pulls of round 3, 30 a size. On top of it:

- 25N stays at 8 of 10 clean kills a design. Changes 1, 2, 4 and 5 run there too.
- 25H is judged by how far it gets: the first tank inside alive at 50% in 9 of 10 pulls, then kills.
- The reader (`tools/botobs/bosses/halion.py`) prints each figure of the table; add the ones it lacks, with tests, and write round
  3's value of each into the round's log.
