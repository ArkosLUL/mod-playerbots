# Polish log: Yogg-Saron (25-man)

Trace slug `yogg-saron`, raid `uld`, DC scenario `uld-yogg`, pools `uld1`-`uld30` (design A/B/C by (n-1) mod 3), item
level 226. Reader `tools/botobs/bosses/yogg_saron.py` (`--survival --window <report>` judges rounds 2 and 3, `--ahead
--window <report>` round 1; `--help` for the rest), tests in `tools/botobs/tests/test_yogg_saron.py` and
`test_botobs.py`. Mechanics and decisions: `docs/raids/ulduar/yogg-saron.md`. Older rounds:
[history](history/yogg-saron.md). The 70 rounds of the loop before this one:
`git show 0d6a8c262^:docs/plans/raid-test-runs/polish/yogg-saron.md` and `.../polish/history/yogg-saron.md`; "r68" below
is one of those, "round 1" this loop's.

## State

**Goal** (the user, decisions 419 and 428): 8 kills of 10 per design with no Keeper, and the same with Freya alone. Deaths
don't count against him.

**Fight model.** Phase 1 (~2 min): Guardians die beside Sara, each death a Shadow Nova. Phase 2 (~5 min): three trips
of ten bots to the brain room, tentacles on the platform; a trip takes 19-26% off the Brain, which has to reach 30%.
Phase 3: one Immortal Guardian more every 10 s, none of which dies without Thorim. A Guardian hits by its health (x17.2
full, x6.4 at 30%). Two tanks hold two piles, the ranged bring Guardians to 30%, the melee stay on Yogg, and from 12%
everyone burns him. Shadow Beacon marks at about +45, 92, 137, 182 and 227 s, its heals land 10.6 s later; marks are
dragged away first. The kill is a race: the first tank dies around +200 s, wherever Yogg stands, and the raid lives
about 50 s from there. Without Freya there is no Sanity Well, and Sanity only falls.

**Rosters.** Tanks: A paladin + death knight, B warrior + bear, C paladin + bear. Healers: A paladin, disc priest, shaman,
druid; B paladin, disc and holy priest, shaman; C disc and holy priest, shaman, druid.

**Status**

| | Pulls | Kills | A | B | C |
|---|---|---|---|---|---|
| No Keeper, `9e5afc2f4`, 2026-12-25 | 30 | 13 | 6 | 4 | 3 |
| Freya, `7a4835dc6`, 2026-12-25 | 30 | 24 | 7 | 8 | 9 |
| Freya, before rounds 1 and 2 | 60 | 46 | 15 of 20 | 15 of 21 | 16 of 19 |

Only 25-man ran.

**Open failures, ranked**

1. The end race: the first tank dies before Yogg does. 17 wipes with no Keeper, 6 with Freya. Rounds 1 to 3.
2. With no Keeper, a fourth trip to the Brain: 17 of 30 pulls, 13 of the 17 wipes. Open question below.
3. In phase 3 before the first tank death: a fresh Guardian turns off a tank and kills a ranged raider, 1.1-1.2 a pull.
   Round 3.
4. Before phase 3: Shadow Nova on the melee, 0.5 deaths a pull.

Leads, not picked: the boss doc's "Open leads".

**Fixes in place.** The old loop's are in its log.

- Round 1, heals timed to the Guardians' hits: works with Freya (tanks dead in 4 s from 60%+ in 5 of 30 pulls, 28 of 60
  before), less with no Keeper (12 of 30, B 7).
- Round 2: early turns off the gaze under 17 Sanity without a well (works), sideways walks past the skulls (works, 63-67
  hits against an aim of 45), ranged beside Yogg (gaze hits work; its deaths over the back-out line, round 3), area
  taunts under Hand of Protection (never fired: a bug, round 3).
- Round 3: that bug, the tank's build-up and the threat margin, Army of the Dead at the end. Not yet played.

**Tried and rejected**

- The old loop's list is in its log. Its r68, the threat margin alone, is back in round 3 in another form (there).
- In replays (60 pulls, round 1), of heals ahead: one healer (31 of 38 outlived, against 35 with two), a floor of 20 or
  30% (31), 50% (33, 21 casts a minute off the raid against 16), every Guardian counted (33, 20 casts), only those at
  75% or more (32, 12 casts).
- In replays (50 pulls, round 2): ranged on the rings 17, 19 and 21 yd round Yogg (77, 56 and 38% of targets 65° off him,
  against 82-88% at 15.5), or at 45° and more (69%); hunters there (they can't shoot him under ~23 yd); the shout from
  where the warriors stand (65% of the pile in reach, 82% from the new spot).
- Not built: tanks walking 30-40 yd off during a shout, which would add 3-5 s of walk-in to its 6.
- Gone: the bench behind Yogg under 15 Sanity. It took a bot out of the fight for good without wells.
- Not built: leaving the brain room later than 4.4 s before Induce Madness ends. The user's 1.0× of the walk, and a second
  is only 1% of the Brain.

**User answers in force**

- Decision 419 (2026-12-24): proposals 1 to 4 of `docs/plans/yogg-zero-light`, with any number of Keepers; proposal 5
  (Army of the Dead) only if the third isn't enough. Round 3 found it isn't and built it.
- Decision 415 (2026-12-24): heals ahead in phase 3, "maybe only for those Immortal Guardian hits that are on full HP".
- Thorim stays caged, and his kills are no model for phase 3.
- Every tactic answer of the old loop, listed in its log and written into the boss doc. Among them: three brain room
  trips; ranged take Guardians to 30%, the heavier pile first; under 12% everyone on Yogg, Heroism there; the tanks'
  long buttons and the raid's saves wait until 13%.
- The speedrun study's tactic for him (burn Yogg, leave the Guardians) is not copied: the user's stands.

**Done call.** Done with Freya since 2026-12-06 ("good enough"); reopened by decision 419.

**Open questions**

1. **Heroism in the third brain trip when the Brain is behind?** Today Heroism goes when Yogg drops under 12%. With no
   Keeper, 17 of 30 pulls missed the Brain's 30% in the third trip, most by a hair (12 by 0.6-4.3%), and had to make a
   fourth: phase 3 then opened 82 s later with 2.6M health of tentacles left over, and 4 of those 17 pulls won, against
   9 of 13 with three trips. The change: with the Brain over 53% as the third portals open, cast it at the Brain. That
   line picks 15 of those 17 pulls and 1 of the other 13. Replayed with 20% more damage in that trip, 12 of the 17 need
   no fourth (11 at 15%, 8 at 10%). The price: no Heroism at 12%, about 9 s more on a burn of 48 s. Rough guess: 3 to 5
   more kills of 30. **Recommended: yes**, with Heroism at 12% in every other pull.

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
