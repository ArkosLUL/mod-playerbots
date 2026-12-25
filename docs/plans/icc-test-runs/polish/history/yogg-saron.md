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

## Round 3 (HEAD `3d49bc45e`, judged on 30 pulls with no Keeper and 30 with Freya, changed)

**Read.** Both window reports, the analyst's tables, all 60 traces (phases 2 and 3), 50 older Freya pulls for the
same counts, the core's taunt, threat and immunity code, r68's log.

**Deaths** (no Keeper | Freya): Guardian melee 619 | 279, nearly all after the first tank's; Shadow Nova 17 | 15; Drain Life
9 | 4; Death Ray 9 | 4; Lunatic Gaze 8 | 5; Crush 6 | 3; Deafening Roar 6 | 0.

**Verdict on round 2**, no Keeper | Freya (was)

- Skull hits walking 67 | 63 (142), standing 39 | 40 (41): works. Phase 3 at 493 s crosses the walks' line of 450 only by
  the fourth trips (422 s with three).
- Gaze hits on the ranged 0.43 | 0.59 (1.18): works. Early turns 3.7% of the dealers' time, insane 0.30 a pull | none.
- Ranged dead before the first tank 2.03 | 1.70 (0.50): **past the places' back-out line of 1.0**. Kept all the same: the
  root is below, the places only add to it, and with no wells they carry the Sanity.
- Area taunts 0 of 2.27 asked | 0 of 1.93. First tank +201 s in 22 | +193 s in 10 (+181 in 33 of 60).

**Root causes**

1. **The shout never went out.** The pair is picked, the protection lands, then `CanCastSpell(shout, self)` refuses each
   time: a player is immune to taunts and the shout is aimed at its caster.
2. **A taunt leaves the tank next to no threat, and nobody builds it.** Guardians turn off a tank onto the ranged 7.0 |
   7.3 times a pull (3.6 before round 2), and 1.23 | 1.10 die within 4 s (0.26). 416 of 430 such Guardians were under 20 s
   old, held a median 3.0 s, a taunt's length. The tank had hit it with nothing direct in 263 of 404: his target rule
   leaves the current Guardian only past a 1.5 lead. The gate asks 0.8 of the tank's threat, so nearly zero passes
   everyone, and one ranged landing (90% under 14-17k) is over 110%. The new places are inside melee reach, which lowers
   the line from 130% and takes the walk away.
3. **Tank life.** Seconds the wipes were short of, at their own pace: no Keeper 4, 9, 13, 18, 22, 27, 33, 34, 40, 45, 45,
   46, 56, 61, 78, 102, 106; Freya 17, 25, 32, 34, 122, 208. Two area taunts give ~12 s, 2 or 3 of 17. **So not enough:
   proposal 5 is built**; two armies add 3-6 s each.
4. The fourth trip: question 1.

**The fix**

1. `YoggSaronAreaTaunt.cpp`: the shout skips that check; the warrior too has his rage before the protection; a cast the core
   turns down notes `yogg.arearefused`.
2. `YoggSaronActions.cpp`, `YoggSaronThreatGate.h`: a tank attacks the Guardian on him nearest to a takeover until its
   margin is 20k. Nobody else starts on one while a 15k hit would take it.
   **r68 was that margin alone** (20k): such kills 23 → 4, but Guardians fuller and kills 45 → 41 → 36 with r67 beside it,
   both backed out. Different now: the tank builds first, a smaller margin, and the deaths are four times what they were.
3. `YoggSaronArmy.cpp`, `YoggSaronArmyTurn.h`: Army of the Dead under 10% of Yogg on a pile deadly by the area taunts' rule,
   one knight at a time. Held all fight otherwise, its Empower Rune Weapon through phase 3; tanks leave Guardians on ghouls.
   Its old use in the first brain trip bought no damage.
4. Probes `yogg.flip` (threat at each turn), `army`, `armyturn`; the reader's `--survival` reads them, with both baselines.

No new coordinates on map 603. Shared code: none (one paragraph in `docs/engine/pitfalls.md`). The same refused shout is in
`FreyaTanks.cpp`, `AlgalonActions.cpp`, `AnubarakActions.cpp`, `HalionAdds.cpp` and `RSMiniboss.cpp`: theirs to fix.

**Next window should show** (30 pulls each, `--survival --window <report>`)

| No Keeper / Freya | Was | Aim | Back out |
|---|---|---|---|
| Kills | 13 / 24 | 24 each, 8 a design | fix 2 first: under 13 / 20 |
| Area taunts a pull | 0 of 2.27 / 0 of 1.93 | 1.5, no run lost to `arearefused` | - |
| Guardians back on a tank 2 s after one | - | 80% | the taunts: under 50%, or a raider dead to one in 1 of 4 |
| Turns onto the ranged, dead in 4 s | 7.0, 1.23 / 7.3, 1.10 | 3.6, 0.3 | - |
| Ranged dead before the first tank | 2.03 / 1.70 | 0.5 | the places, for good: over 1.0 |
| Guardians at 90%+ before the first tank death | 20 / 19% | the same | the margin: 24% |
| Yogg at 12% | +158 / +143 s | the same | the margin: after +165 / +150 s |
| First tank death | +201 / +193 s | +210 s | - |
| Armies; Guardian-seconds on each one's ghouls | 0 | 1 where Yogg got under 10% on a deadly pile; 20 | the Army: under 10 |
| Brain lost in the first trip | 25 / 26% | the same | the Army's hold there: under 23 / 24% |

**The next build's summons have 3-10% less health** (their own level again). The lines on the Guardians' health, Yogg at 12%
and the Brain's trip are 2 points, 5 s and 1 point tighter for it, and some of a rise in kills is the build's. Turns, deaths
to them, area taunts and armies hang on threat and time, not health: untouched.
