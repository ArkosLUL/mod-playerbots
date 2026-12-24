# Polish log: Yogg-Saron (25-man)

Trace slug `yogg-saron`, raid `uld`, DC scenario `uld-yogg`, pools `uld1`-`uld30` (design A/B/C by (n-1) mod 3), item
level 226. Reader `tools/botobs/bosses/yogg_saron.py` (`--survival --window <report>` judges round 2, `--ahead --window
<report>` round 1; `--help` for the rest), tests in `tools/botobs/tests/test_yogg_saron.py` and `test_botobs.py`.
Mechanics and decisions: `docs/raids/ulduar/yogg-saron.md`. Older rounds: [history](history/yogg-saron.md). The 70 rounds
of the loop before this one: `git show 0d6a8c262^:docs/plans/raid-test-runs/polish/yogg-saron.md` and
`.../polish/history/yogg-saron.md`; "r60" below is one of those, "round 1" this loop's.

## State

**Goal** (the user, 2026-12-24, decision 419): beat him with no Keeper. Freya is still in every pull played so far; the
window after the next one pulls him with none.

**Fight model.** Phase 1 (~2 min): Guardians die beside Sara, each death a Shadow Nova. Phase 2 (~5 min): three trips
of ten bots to the brain room, tentacles on the platform. Phase 3 (from Yogg's 30%, a median 194 s): one Immortal
Guardian more every 10 s, none of which dies without Thorim. A Guardian hits by its health (x17.2 full, x6.4 at 30%). Two
tanks hold two piles, the ranged bring Guardians to 30%, the melee stay on Yogg, and from 12% everyone burns him. Shadow
Beacon heals three Guardians at ~+56, 102, 148 and 194 s; marks are dragged away first. The kill is a race: the tanks die
around the fourth beacon, whether Yogg is dead or not. Without Freya there is no Sanity Well, and Sanity only falls: phase
2 costs the raid 862, phase 3 907, of 2500.

**Rosters.** Tanks: A paladin + death knight, B warrior + bear, C paladin + bear. Healers: A paladin, disc priest, shaman,
druid; B paladin, disc and holy priest, shaman; C disc and holy priest, shaman, druid.

**Status** (60 pulls with Freya: 20 on `2cc158057`, 10 on `a6f55f9cc`, 30 on `9aed8c1b4`; the first two 2026-12-06, the
last 2026-12-20): 46 kills, 23 in either half. A 15 of 20, B 15 of 21, C 16 of 19. Only 25-man ran, never without Freya.

**Open failures, ranked**

1. Tanks dead from 60% or more within 4 s in phase 3: 38 deaths in 28 of 60 pulls (A 9, B 11, C 8), the pull's first at
   a median +180 s. Rounds 1 and 2.
2. Without wells, Sanity: replayed over 50 pulls, 4.4 raiders a pull go insane. Round 2.
3. Yogg not under 12% by +150 s: no bug found in the old loop.
4. Before phase 3: Shadow Nova on the melee, the odd wipe to Dark Volley.
5. In phase 3 before the first tank death: a fresh Guardian on a raider.

Leads, not picked: the boss doc's "Open leads". Army of the Dead on the pile (proposal 5) only if the area taunts are not
enough.

**Fixes in place.** The old loop's are in its log.

- Round 1: heals timed to the Guardians' hits. Not yet played.
- Round 2: early turns off the gaze under 17 Sanity without a well, dealers on a Guardian off to the side during a gaze,
  sideways walks past the skulls, area taunts under Hand of Protection, ranged beside Yogg. Not yet played.

**Tried and rejected**

- The old loop's list is in its log.
- In replays (60 pulls, round 1), of heals ahead: one healer (31 of 38 outlived, against 35 with two), a floor of 20 or
  30% (31), 50% (33, 21 casts a minute off the raid against 16), every Guardian counted (33, 20 casts), only those at
  75% or more (32, 12 casts).
- In replays (50 pulls, round 2): ranged on the rings 17, 19 and 21 yd round Yogg (77, 56 and 38% of targets 65° off him,
  against 82-88% at 15.5), or at 45° and more (69%); hunters there (they can't shoot him under ~23 yd); the shout from
  where the warriors stand (65% of the pile in reach, 82% from the new spot).
- Not built: tanks walking 30-40 yd off during a shout, which would add 3-5 s of walk-in to its 6.
- Gone: the bench behind Yogg under 15 Sanity. It took a bot out of the fight for good without wells.

**User answers in force**

- Decision 419 (2026-12-24): proposals 1 to 4 of `docs/plans/yogg-zero-light`, with any number of Keepers; proposal 5
  only if the third isn't enough.
- Decision 415 (2026-12-24): heals ahead in phase 3, "maybe only for those Immortal Guardian hits that are on full HP".
- Thorim stays caged, and his kills are no model for phase 3.
- Every tactic answer of the old loop, listed in its log and written into the boss doc. Among them: three brain room
  trips; ranged take Guardians to 30%, the heavier pile first; under 12% everyone on Yogg, Heroism there; the tanks'
  long buttons and the raid's saves wait until 13%.
- The speedrun study's tactic for him (burn Yogg, leave the Guardians) is not copied: the user's stands.

**Done call.** Done with Freya since 2026-12-06 ("good enough"). Rounds 1 and 2 are the user's orders.

**Open questions.** None.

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
cleared; the taunter's (1996.3, -23.6) lies between them and still wants a probe.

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
Over 1.5 insane, raise `SHORT_SANITY` (17) to 21 first. Judge the tanks with [round 1's table](history/yogg-saron.md) too:
both rounds act on them, and a kill count alone can't say which helped.
