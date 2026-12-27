# Polish log: Thorim (25-man hard mode)

Trace slug `thorim`, traces `603_*_thorim_*`, raid `uld`: 25-man normal on
pools `uld1`-`uld30` (ilvl 226, design A/B/C by (n-1) mod 3), hard mode (Sif
joins phase 2), DC scenario `uld-thorim`. Reader `tools/botobs/bosses/thorim.py`
(with `--window <report.md>...`: `--camp` judges round 77, `--novaroots` and `--rebirths` 76,
`--opening` and `--campcone` 75, `--ahead` 73 and 74, `--doors` the giants), tests in `tools/botobs/tests/test_thorim.py`. Mechanics and decisions:
`docs/raids/ulduar/thorim.md`. Older rounds: [history](history/thorim.md).

## State

**Fight model.** The start pack dies, the bot gauntlet tank casts the gate open
(10 s), Sif casts Touch of Dominion 62507 9.7 s after the gate opens. Phase 2
must start within ~150.5 s of it or she leaves (62565: normal mode). It starts
on a player's hit on Thorim from above z 430 once the Ancient Rune Giant is
dead. The arena squad holds the adds; the gauntlet squad (tank, two healers,
nine damage dealers) kills two corridor packs under the Runic Smash lanes, the
Runic Colossus, the ramp's guards and the Giant, then runs the upper hallway
past two unseen Paralytic Fields (15 s stun) to the balcony.

Phase 2 (27.19M): the holder on the tank spot (2110.75, −252.65), the waiting
tank 3.5 yd west, a swap on every landed Unbalancing Strike (+6 s, then every 20
s). Melee on a 3-slot ring (r 8.8) composed off a lit Lightning Charge cone,
ranged on 6 camp spots with a shelter for each orb. Chain Lightning every 15 s, 8 targets
at ×1.5 a hop, players only. Sif adds Volley, Frostbolt, Blizzard and Frost
Nova. Each Lightning Charge stack (every 15 s) gives him +15% melee damage and
haste.

**What kills raids.** The race against that ramp: a kill needs +185-215 s, the
first tank falls at +160-190 s to 3 s spikes in the tail of its hold, the raid
30-50 s later. On `9aed8c1b4` 8 of 15 hard wipes ended with him at 6.2% or less;
the bear was first to die most often (19 of 37), then the death knight (9).

**Rosters.** Tanks: A paladin + death knight, B warrior + bear, C paladin +
bear; the gauntlet tank is A's death knight, B's and C's bear. Healers: A holy
paladin, disc, resto shaman, resto druid; B holy paladin, disc, resto shaman,
holy priest; C disc, resto shaman, holy priest, resto druid.

**Status on R76's code** (30 pulls each): `b2819878e` hard kills A 8, B 7, C 9 of 10; `177bcd0c2` A 9, B 6, C 9, and A's
tenth in normal mode. The gap to R75 is within chance. R77 (`e71a25d92`) A 9, B 9, C 8, but it met two of its
out lines and is taken out: the code is R76's again, with 452's Rebirth.

**Before it**, on round 75's code (60 pulls): A 20, B 13 (9, then 4), C 17 of 20. Older builds:
[test runs](../../../raids/ulduar/thorim.md#test-runs).

10-man never ran.

**Open failures, ranked** (R75's 60 pulls unless noted):

1. B has no battle rez: 3 Rebirths in 20 pulls (A 26, C 30), its damage dealers
   dead 127 s a pull (A 15, C 51). With R76 7 Rebirths in 10 pulls, 63-77 s.
2. Chain Lightning: 85 deaths, 65 before the first tank's (A 20, B 23, C 22). 62
   died in casts that crossed groups: camp to camp 25, ring to ring 21, ring and
   camp 14. 14 died at +115-120 s, as the camp leaves Sif's landing. In 239 of 2,152
   Frost Nova steps the point lay in another group's jump; a replay finds none
   clear for most.
3. Lightning Charge on the camp: 39 hits, 31 dead after +40 s. 11 of the dead were
   rooted walking back into Frost Nova. With R76 7 and 11 dead in 30 pulls.
4. A tank dead within 4 s from 60% or more with the raid up: 19 of 60 pulls (12 of
   30 before), not B's alone. A cast heal is under way at 41% of his hits (aim 60).
5. Frostbolt Volley: 21 deaths, on top of Frostbolt or a chain. No bot fault found.
6. The bare tail of a late hold (`9aed8c1b4`): Unbalancing Strike is the killing blow
   in 9 of 37 first tank deaths, 40-54k, every cover spent.
7. The camp's Blizzard escape walks back into Frost Nova: 15 rooted, 1 dead. Standing
   costs 4-5k a tick; holding it isn't built, as `avoid aoe` would take over.
8. The end after the last tank: he dies or not at 0-6%.
9. The gauntlet's clock: 72.2 s from the Colossus's death to the tank at the
   jump, accepted by the user.
10. Seen in the gauntlet: healers stand 7-10 yd from the Giant, inside Stomp (26k
   a pull), since their trail stops 15 yd short of the tank with him between. A
   lane change on the walk to a pack costs up to ~3 s. Runic Barrier halves the
   damage on the Colossus for 20 s, and the cooldown row doesn't wait it out.

**Fixes in place** (round: fix, verdict):

- R1-R55, held: Blizzard escape; guardian taunts off; cannot-reach step; swaps
  only within 8 yd of the tank spot; camp cone step 45° off; gauntlet healers
  trail 15 yd; Killing Spree held 5.5-9.0 s after the lit orb; stalled walks
  re-issued; camp casts broken for a lit orb; a strike swap's taker at 50% or
  above the holder; the Giant's sight step; pets recalled off mobs that cannot
  reach them.
- R26-R50: camp and ring walks that would bridge two groups wait for the chain.
  Partly held.
- R56, R59: the smash dodge breaks casts and re-issues refused walks; no flee up
  the arena's rim; a stalled start-pack mob is sought. Held.
- R57-R63: late holds from 6 stacks (a paladin 10) open on a saved cooldown,
  healer externals held for them, a paladin's Hand of Sacrifice and a second
  one, Heroism once the corridor's ranged are down. Held; deaths moved into the
  hold's tail.
- R64: the lever bot's real 10 s cast; inner smash lanes; no crowd control in
  phase 2. Held.
- R65, R66: no melee walk over the smash line in the packs, melee reach the
  Acolyte. Held.
- R67: a lead short of the pull line walks the safe lane to it. Neutral, kept.
- R69: R68's ramp hold reverted. Held: Touch of Dominion to phase 2 142.5 s p50
  (150.9 with the hold), hard mode 76% (57%).
- R70: the balcony wait with boots, and the faster corridor. Held: hard mode
  kept 98% (76%), hard kills 69% (52%), no stun on the run, no two packs up.
- R71: both giants backed up to their doors. Kept by the user: the Giant lives
  longer for it, but his fight and the run to the jump come out even.
- R72: six cooldowns on the giants, the Giant's door spot 4.9 yd down the ramp.
  Half held: the Colossus lives 19.4 s (23.9), the Giant still 30.6.
- R73: heals timed to his swings. Half held: 16 of 30 pulls with a tank burst
  (33 of 60), a heal under way at 43% of his hits (33, aim 60).
- R74: one healer a hit, Lightning Charge in the forecast. Half held: 12 of 30
  pulls with a tank burst (16), two heals on one hit 6.2% (11.9), its big hits
  met 42% (35, aim 50).
- R75: the tow to the tank spot kept free of `tank face`, threat redirected to the
  holder, the camp kept out of the lit cone. Held: B on time in 20 of 20, `tank face`
  walks 0 (181), class walks into the camp's cone hits 1 of 39 (13 of 27).
- R76: a camp bot clear of Sif's Frost Nova waits for its root before it walks back
  through; a moonkin or cat leaves its form for Rebirth. Half held: rooted 46 and 31 in
  30 pulls (48), failed Rebirth tries 9 and 0 (226), B still at 6-7 of 10.
- R77: seven camp spots, all solved together, only a covered one moves. Failed and taken
  out: walking 20.6 s a camp bot (aim 16, out at 20), camp deaths to chains and cones 1.63
  a pull (aim 0.7, out at 1.1). Hard kills 26 of 30 (24).

**Tried and rejected:**

- Camp layouts as a way to fewer deaths (R77, replayed on 60 pulls): none cut the
  crossed chains or the deaths to chains and cones together. Seven spots were built for
  the walking alone, and saved 2.6 s of the replay's 7. [Plan](plans/thorim-r77-positions.md).
- The seventh spot at (2095, -247): on the floor's edge. Walking home after each cone:
  6 s more a camp bot.
- Holding the leader below for the ramp adds (R68, cap 11 s): they outlived the
  cap in 30 of 30 pulls, the walk after it was dead time, and an engage past 20
  s after the last Honor Guard's drew summons.
- Holding the Giant at his doors from the start: the squad would walk 7-8 s
  without a target, as much as the tank's run would shorten.
- Heals ahead by a third healer (a druid), at a floor of 30% or 50%, or for the
  next swing only: replays, Round 73.
- The ranged's trail behind the climbing Giant at 20-30 yd (32) or 11-12 yd short
  of him (14), R71's own retune: replayed on `f43c5bc90`, they shoot no longer.
- A whole-ring rotation off the cone; the tank anchor east; a 10-20 yd Blizzard
  lookahead; a body-clearance pass for the camp cone step: each cost more than
  it saved.
- Divine Plea held off the late holds; a shield at the strike; the Hand or the
  external saved for the tail: replays saved 0-3 tanks of 16-18.
- A swap off a holder under 40%: 39 of B's 66 surviving late holds dip there.
- Kicking Sif's Frostbolt (not selectable); dispelling 62338 or 62942
  (DispelType 0); the death knight for the bear (first to die in 20 of 22).
- A smash dodge to the nearest safe-lane waypoint: pulls melee off their pack.
- A shorter hold after an avoided strike: 2 of 14 such late holds died, 19 of 133
  swapped ones did. Enraged Regeneration as the warrior's fallback: needs an
  enrage, 30% over 10 s against a 3 s burst.
- A chain wait only for bots that don't bridge where they stand: 55 of 1,072 waits,
  one lethal cast, and there every walk crossed two more groups.
- A Blizzard step inside his reach; `reach melee` held; the waiting tank's
  weapon strikes held.

**User answers in force:**

- 2026-11-22/24: the arena group waits at the drop until he's in combat; only
  the waiting tank stands on the off-tank spot; the gauntlet tank waits at the
  lever, pulls the Colossus from his 30 yd stop and walks the Giant down.
- 2026-11-25/27: chain waits for camp and ring walks; ring side slots ±105°;
  camp and healers leave Sif's landing before her Frost Nova.
- 2026-11-26: keep 4 healers; don't ask again without something new.
- 2026-11-28: polished at 8 of 10 hard-mode kills per design on one build,
  whatever the deaths; the waiting tank holds only its auto-attack.
- 2026-11-29/30: the holder is healed first ~3 s before each strike from +88 s;
  the bear stays on Thorim; slow dispels off camp bots in a lit cone; the
  gauntlet squad keeps its burst for phase 2 (but the six of 409 a); the
  late-hold cooldown rules of R57-R63.
- 2026-12-01: the lever is a real cast and the off-tank's job under a player's
  lead too; no Polymorph in phase 2; no balcony bot drawing him up.
- 2026-12-23: boots on the run to him, but whoever arrives first waits for the
  gauntlet tank and starts phase 2 without him only when Sif is about to leave;
  nobody may run into a Paralytic Field; shorter walks in the corridor, never
  two packs up. Divine Guardian for the late strikes (study proposal 19) is for
  a later round.
- 2026-12-23 (plan decision 405): no Nitro Boosts on the gauntlet tanks. The
  tank backs the Colossus up to his doors, and the Giant, pulled down to the
  hold spot first, from the last add's death. R71's order waived the stop rules.
- 2026-12-24 (plan decision 409 a, b): Bladestorm, Starfall, Cold Blood, Kill
  Command, Feral Spirit and Empower Rune Weapon, only these six, are used on the
  two giants by a row in Thorim's code. The Giant's drag stays: his kill and the run
  to the jump take 52.2 s with it, 51.8 without.
- 2026-12-24: the Lich King's predictive healing for every boss whose tank dies
  in a burst, Thorim first.
- 2026-12-27 (plan decision 459): the seven-spot camp, "Try it", for its 8 s of walking a
  camp bot a pull, at the price of healers further off. Out by the table in
  Round 77.
- 2026-12-25 (plan decision 424): its shared part fixed for an upstream PR, then
  30 pulls each with it on and off on one build.

**Done** on 2026-11-30 (R63, `44b8df78f`) and again on 2026-12-05
(`5291dd8a0`); reopened for the speedrun study's proposals only.

**Agreed, not built:** a hunter's Distracting Shot and Deterrence, then a
paladin's Divine Shield, to hold him after the last tank; the holder stepping
1-4 yd out of the Lightning Charge cone after that orb's chain.

**To run:** 30 pulls with `Playerbots.RaidPredictiveHealing` off, against as many
with it on, on one build (decision 424). No fewer tank bursts or no more hard kills
with it on: R73 and R74 go.

Rebirth drops Moonkin and Cat Form on every boss since 452, in the shared druid
code; Thorim's own copy is out. The bear running the hallway in Cat Form with Dash
(~5 s) stays unasked: he could land beside Thorim out of bear form.

## Round 77 (the camp on seven spots, only a covered one moves)

**Read:** the 60 pulls of windows 243 and 245 (`b2819878e`, `177bcd0c2`), by the plan's replay and the new `--camp`. The
page's step was a position study. It asked the user one question, and he said yes (459).

**Verdict on R76: kept.** On window 245 rooted 31 (aim 28, out 48), back in 20 (aim 10), 3 of those dead (aim 1), camp
cone deaths 11 (aim 10, out 23), failed Rebirth tries 0, B's damage dealers dead 63 s (aim 60), B 6 of 10 (aim 8).

**Why the camp walks:** every orb sent a covered bot to its shelter and home again, and about half its walking came
with no orb lit and no Sif landing. 104 walks a pull for the ranged alone.

**Built** ([plan](plans/thorim-r77-positions.md), section 4's second part), all in Thorim's folder:

- `SolveCampSpots`: one answer for all seven spots an instance, in place of the shelter table. A spot moves when the lit cone,
  Sif's landing or Blizzard covers it, when a ring or tank bot stands in its jump before a chain, or when Thorim left
  its range. It goes to the nearest point clear of all that and stays there. Bots stand and cast otherwise.
- The seventh spot, healers one each to slots 1, 3, 5 and 6, and room left for them by whoever comes first.
- The step out of Sif's landing and the Blizzard escape go to the slot's own spot when that one is clear, and search as before
  when it isn't. The nearest-edge exit, the chain waits and the waits for her root are unchanged.
- Each point the solver picks passes the core's floor check from the bot that walks to it.
- A real player in the camp holds no spot and pushes none away. A real tank or melee counts as a body, as a bot does.
- Review: a wipe clears the seven spots (they stayed where the last pull left them). The step out of Sif's landing goes to
  the slot's spot only when the bot gets clear of her before the root and no Blizzard lies on the way. A point whose floor
  isn't the arena's is refused.

**The seventh spot against the plan's** (`reach7.py`, `ci7.py`, three runs a pull):

| | (2095, -247) | (2097, -249) |
|---|---|---|
| Lit cones / Sif landings on it | 3 of 732 / 12 of 447 | 60 / 23 |
| To the nearest other spot; the waiting tank | 36.6; 13.5 yd | 34.7; 10.9 |
| Walking, s a camp bot | 12.8 | 12.9 |
| Expected deaths to chains and cones | 1.09 | 1.12 |

So the walking gain holds, and no other spot was needed.

**The replay of what was built.** It searches 1 yd rings round the walking bot, waits for a chain only under orbs 0-2 (the
ruling), and has no map of where hazards usually fall, which the plan's draft used:

| A pull | Today | Built |
|---|---|---|
| Walking, s a camp bot | 20.8 | 13.4 (-8.3 to -6.6) |
| Expected deaths to chains / cones | 0.83 / 0.27 | 0.71 / 0.44 |
| Both | 1.10 | 1.14 (-0.13 to +0.21) |
| Chains that cross, 60 pulls, one run | 27 | 33 |
| Under two healers in 40 yd | 2% | 13% |

Chains kill fewer because a spot holds two bots, and cones more, at +120-160 s. A replay models no healing, sight or cast
holds.

**Next window must show** (30 pulls, `--camp --window`):

| | Now (60 pulls) | Aim | Out |
|---|---|---|---|
| Walking after the opening, s a camp bot | 23.2, 24.1 | ≤ 16 | ≥ 20 |
| Camp deaths to chains and cones, a pull | 0.87 (0.63, 1.10) | ≤ 0.7 | ≥ 1.1 |
| Hard kills in 30 | 24, 24 | ≥ 25 | ≤ 21 |
| Under two healers in 40 yd | 1.1%, 1.5% | about 13% | |

- **Way out:** any out line: this commit is reverted, and the table of shelters comes back with it.
- **Read the deaths with care:** window 245 stands at the out line on today's code. If only that line is met, and the walking
  aim too, 30 more pulls before it goes.
- **Pointing elsewhere:** cone deaths at +120-160 s up and chain deaths down is what the replay expects.

**Corrections to the plan:** its 25 hard kills are 24 and one normal-mode kill.
**Shared code:** none but the reader. **Navprobe:** (2097.0, -249.0, 420.15), probed by the orchestrator; no other fixed point.
**Questions:** none.

**Result** (window 253, 30 pulls, `--camp --window`): **out, by two lines.**

| | Before (60 pulls) | Aim | Out | Measured |
|---|---|---|---|---|
| Walking after the opening, s a camp bot | 23.2, 24.1 | ≤ 16 | ≥ 20 | 20.6 (A 20.4, B 19.5, C 22.0) |
| Camp deaths to chains and cones, a pull | 0.63, 1.10 | ≤ 0.7 | ≥ 1.1 | 1.63 (21 to chains, 28 to cones) |
| Hard kills in 30 | 24, 24 | ≥ 25 | ≤ 21 | 26 |
| Under two healers in 40 yd | 1.1%, 1.5% | about 13% | | 7.7% |

After +40 s cones hit 40 camp bots and killed 34, against 10 dead of 87 hits in the plan's 60 pulls (its whole phase). A spot moved 65 times a
pull. Not looked into further: the kills stand without the layout, and it was built for the walking alone.
The code and the boss doc's section went back to round 76's; the reader's `--camp` stays.

**With round 76's camp back** (r78, window 255, 30 pulls): hard kills 27 (A 10, B 8, C 9), camp deaths 1.00 a pull (18 to chains, 12 to cones),
walking 24.8 s, under two healers 1.2%.
