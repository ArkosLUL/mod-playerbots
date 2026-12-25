# Polish history: Yogg-Saron

Older rounds of [the polish log](../yogg-saron.md), oldest first. The 70 rounds of the loop before it:
`git show 0d6a8c262^:docs/plans/raid-test-runs/polish/history/yogg-saron.md`.

## Round 1 (HEAD `9b29c1e7d`, judged on the 60 pulls above, changed)

**Task.** `g-predict.PLAN.md` part 2: the shared predictive tank healing at Yogg-Saron, phase 3.

**Read.** The 60 newest traces (`--ahead --window <traces>`) and a replay of heals ahead and instants on them.

**The failure.** 38 times a tank went from 60% or more to dead within 4 s with 70% of the raid up: a median 5 hits in 2.8
s for 83k, 36 times off two Guardians or more. Tanks have 48-61k, a full Guardian hits for up to 29k every ~2.45 s. A
cast heal was under way at 37% of the Guardians' hits, and at the first hit of 13 of the 38 deaths. Healers had 53% mana
two minutes in.

**The fix.** `Jobs/YoggSaronPredict.cpp`, rows at `ACTION_CRITICAL_HEAL + 14` (spike) and `+ 13` (ahead).

- Guardians at 50% health or more count, on every tank on the platform.
- Two healers ahead (paladin, shaman, druid, priest), one with two or three healers; the rest answer spikes.
- An Insane raider takes no place and gets no heal (review).
- Floor 40%, only each Guardian's next swing: a second never comes within a heal's cast.
- Replay: 35 of 38 deaths outlived (18 on spikes alone), 29 casts a minute, 16 of them off the raid; hits with a cast
  heal under way 54%.

**Next window should show** (30 pulls, `yogg_saron.py --ahead --window <report>`)

| | Was (60 pulls) | Aim | Back out |
|---|---|---|---|
| Pulls with a tank dead in 4 s in phase 3 | 28 (13 of 30, then 15) | 8 of 30 at most | 14 or more |
| Kills | 46 (23, 23) | 25 of 30 at least | under 20 |
| Guardian hits of 8k or more with a cast heal under way | 37% | 50% at least | - |
| Healer mana at +60 / +120 s of phase 3 | 63 / 53% | the same | under 50 / 38% |
| Raid deaths a minute to the first tank death | 0.44 | the same | over 0.60 |

If mana or raid deaths meet their line, the second healer goes back to the raid first; the spikes stay either way.

## Round 2 (HEAD `7e04dab67`, judged on the 60 pulls above, changed)

**Task.** Proposals 1 to 4 of `docs/plans/yogg-zero-light/yogg-zero-light.PLAN.md`, for any number of Keepers.

**Read.** Its four facts sheets, the core's spline, taunt and immunity code, the 60 newest traces (`--survival --window`),
and replays of each proposal on 50 of them (the 30 of `9aed8c1b4`, 20 of the older ones).

**Verdict on round 1.** None: no pull has played it.

**The failures.** 142 of 183 skull hits a pull landed on a walking bot, since a walk faces its path. Lunatic Gaze hits a
ranged raider 1.18 times a gaze: from the ranged spot no Guardian is ever 65° off Yogg, so they turned away and stopped
(`away`), and that claimed the tick above the rule that would have given them another target. The first tank died at a
median +181 s in 33 pulls, under a pile no button covers.

**The fix**

1. `YoggSaronGazeTurn.h`: dealers under 17 Sanity, no well up, turn from 13 s after the last gaze began. Dealers take a
   Guardian 65° off for a gaze, and keep the angled heading between gazes when they have one.
2. `YoggSaronSkullWalk.h`: a walk in the brain room is relaunched facing the way with the fewest skulls in front, at full
   speed, ending on the target.
3. `YoggSaronAreaTaunt.cpp`, `YoggSaronShoutTurn.h`: Hand of Protection on a warrior or druid, then his shout, on a tank
   under 25% with 500 pile weight or, under 13% of Yogg, 600 with 4 s of cover or less left. No tank button, save or heal
   ahead goes to a tank meanwhile. Both casts wait while a beacon's mark is up or dragged; in replay that loses no shout.
4. Ranged except hunters stand 15.5 yd from Yogg at 0, 15 and 30° north of east. In replay the place costs no damage:
   Guardians in reach 99% (97% before), Yogg always. A loose Guardian goes for one of them 5.5 times a pull, a median 0.3 s.

New coordinates, z 324.889: (1995.78, -25.587), (1995.252, -21.575) and (1993.703, -17.837) are on the ring navprobe
cleared, and so is the taunter's (1996.3, -23.6) between them.

**Next window should show** (30 pulls with Freya, `yogg_saron.py --survival --window <report>`)

| | Was (60 pulls) | Aim | Back out |
|---|---|---|---|
| Kills | 46 (23, 23) | 25 of 30 at least | under 20 |
| Skull hits walking / standing, a pull | 142 / 41 | 45 / 45 at most | the walks: over 100, or phase 3 opening after +450 s (418) |
| Gaze hits a raider and gaze, ranged but hunters | 1.18 | 0.4 at most | the places: over 0.9 |
| Those ranged dead before the first tank, a pull | 0.50 | 0.5 | the places: over 1.0 |
| Yogg at 12% | +148 s | +148 s or sooner | the places: after +165 s |
| Area taunts a pull, hits each kept off | 0 | 1.5, 15 at least | - |
| Guardians back on a tank 2 s after one | - | 80% at least | the taunts: under 50%, or a raider dead to one in 1 of 4 |
| First tank death | +181 s, in 33 | later, in 12 of 30 at most | - |
| Insane, drained | 0.03 | 0 | - |

With no Keeper (the window after), beside those: 0.5 insane a pull at most and early turns under 6% of the dealers' time.
Over 1.5 insane, raise `SHORT_SANITY` (17) to 21 first. Judge the tanks with round 1's table too:
both rounds act on them, and a kill count alone can't say which helped.
