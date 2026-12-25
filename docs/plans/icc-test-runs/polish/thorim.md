# Polish log: Thorim (25-man hard mode)

Trace slug `thorim`, traces `603_*_thorim_*`, raid `uld`: 25-man normal on
pools `uld1`-`uld30` (ilvl 226, design A/B/C by (n-1) mod 3), hard mode (Sif
joins phase 2), DC scenario `uld-thorim`. Reader `tools/botobs/bosses/thorim.py`
(`--ahead --window <report.md>...` judges rounds 73 and 74, `--doors --window`
the giants), tests in `tools/botobs/tests/test_thorim.py`. Mechanics and decisions:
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
ranged on 6 camp spots with shelter rows. Chain Lightning every 15 s, 8 targets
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

**Status on `24171ceaa`** (30 pulls, round 73's first): hard mode kept in 30,
hard kills 21. Only A is at 8 of 10.

| Design | Hard kills, `24171ceaa` | `0a1cfda74` (30) | `f43c5bc90` (30) | `d7cf9fb65` (62) |
|---|---|---|---|---|
| A | 10 of 10 | 9 of 10 | 7 of 10 | 19 of 22 |
| B | 4 of 10 | 6 of 10 | 6 of 10 | 9 of 20 |
| C | 7 of 10 | 7 of 10 | 7 of 10 | 15 of 20 |

10-man never ran.

**Open failures, ranked** (counts of 3 and 5 from `9aed8c1b4`):

1. A tank dead within 4 s from 60% or more with the raid up: 16 of 30 pulls on
   `24171ceaa` (B 7 of 10), 33 of the 60 before R73. R74 works on it.
2. B's race: its healers dry by ~+160 s with no paladin damage dealer's second
   Hand to spare.
3. The bare tail of a late hold: Unbalancing Strike is the killing blow in 9 of
   37 first tank deaths, 40-54k, every cover spent.
4. The end after the last tank: he dies or not at 0-6%.
5. Before the first tank death: Chain Lightning 60, Volley 17, Lightning Charge
   16, Blizzard 10 deaths in 61 pulls.
6. The gauntlet's clock: 72.2 s from the Colossus's death to the tank at the
   jump (74.2 without the drags), accepted by the user.
7. Seen in the gauntlet: healers stand 7-10 yd from the Giant, inside Stomp (26k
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
- R74: one healer a hit, Lightning Charge in the forecast. Not judged yet.

**Tried and rejected:**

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
- 2026-12-25 (plan decision 424): its shared part fixed for an upstream PR, then
  30 pulls each with it on and off on one build.

**Done** on 2026-11-30 (R63, `44b8df78f`) and again on 2026-12-05
(`5291dd8a0`); reopened for the speedrun study's proposals only.

**Agreed, not built:** a hunter's Distracting Shot and Deterrence, then a
paladin's Divine Shield, to hold him after the last tank; the holder stepping
1-4 yd out of the Lightning Charge cone after that orb's chain.

**Open question:** none. The bear running the hallway in Cat Form with Dash
(~5 s) stays unasked: he could land beside Thorim out of bear form.

## Round 74 (decision 424: the shared heals ahead, Lightning Charge)

**Read:** `q-thorim-1.md` (30 pulls, `24171ceaa`, round 73's first, no server
freeze), all its traces, by `--ahead --window`; part 4 of `g-predict.PLAN.md`,
measured on the same pulls.

**Verdict on R73.** It helps, no back-out met, two aims missed:

| | Before | Aim, out | `24171ceaa` |
|---|---|---|---|
| Pulls with a tank dead within 4 s | 33 of 60 | ≤ 8 of 30 | 16 of 30 (A 3, B 7, C 6) |
| Cast heal under way at his hits, % | 33 | ≥ 60 | 43 |
| Hard kills | 42 of 60 | ≥ 24 of 30 | 21 (A 10, B 4, C 7) |
| Healer mana at +120 / +160 s, % | 48 / 36 | out < 40 / < 28 | 50 / 33 |
| Raid deaths before the first tank death a minute | 0.89 | out > 1.2 | 0.77 |

27 such deaths, a median 4 hits in 3.0 s for 77k; at the first hit of 11 a heal
was under way. The heals land, and the bursts are still bigger than one heal.

**Root causes** (the brief's, each replayed on the 30 pulls):

- *Two healers for one hit.* `PlanAhead` counted only gains landing before the
  hit, and a heal ahead lands 0.3 s after it: 11.9% of the landed ones came
  within 0.7 s of another healer's, 30% overheal on the second (14%).
- *A later cast taken for the heal ahead*, by spell id: 16 of 1,230, 6 of them
  let go though they were none.
- *Lightning Charge was not in the forecast*: a median 34% of a tank's health,
  the tank at 97% as it lands. Of its 77 big hits 35% met a cast heal, of all
  763 big hits 59%.
- Casts broken for a spike: 13, none on anybody under 25% or dead after it.

**Built.** Shared (`RaidPredictiveHealing`, items 1-4 of the brief): a hit whose
heal is on its way is answered, unless that heal leaves the tank under the floor
as the next hit comes; a healer's cast is followed, not its spell; a spike
breaks no heal on a dying member, else the healthiest target's first; Beacon of
Light copies count where they land. His own: `AddLightningCharge`
(`ThorimPredict.cpp`), the hit due as the lit orb's timer runs out, for each tank
in the 40° half cone. That cone named 137 of 141 tank hits a second before, 9 falsely.

**Replayed** (one healer a hit; nobody freed does anything else, so a floor):

| | Before | After |
|---|---|---|
| Heals ahead landed | 958 | 839 |
| Within 0.7 s of another's, % | 11.9 | 4.9 |
| Overheal, all / the second, % | 16 / 29 | 14 / 22 |
| Big hits with a direct heal under way, % | 57.7 | 57.3 |

What is left are tanks under the floor even with the first heal, which take two on
purpose. Lightning Charge: 77 of 83 big ones would leave the tank under 40% with
a swing beside them, and 26 of those without a heal had a healer free as the orb lit.

**Next window must show** (30 pulls, `--ahead --window`; the lines from "heals
ahead landed" down, each beside its value here):

| | `24171ceaa` | Aim | Out |
|---|---|---|---|
| Heals ahead within 0.7 s of another's, % | 11.9 | < 4 | |
| Big hits with a cast heal under way, % | 59 | no fewer | < 54 |
| Heals followed onto a later cast | 16 | 0 | |
| Broken for a spike on a target under 25% | 0 | 0 | |
| Lightning Charge's big hits with a cast heal under way, % | 35 | ≥ 50 | ≤ 35 |
| Pulls with a tank dead within 4 s | 16 | ≤ 8 | |

R73's mana and raid death lines keep judging the whole.

- **Then the comparison**: the same build with `Playerbots.RaidPredictiveHealing`
  off, 30 pulls, the same number of raids. The reader splits a window by it. No
  fewer such deaths or no more hard kills with it on: the heals go (R73's way out).
- **Way out:** big hits under 54%: one healer a hit (`363a6dacc`). Lightning
  Charge at 35% or less: delete `AddLightningCharge` and its call.
- **Pointing elsewhere:** big hits met as aimed and the bursts still there: 77k in
  3 s is more than the two heals ahead bring, so the holder's saves are next.

**Shared code:** the four items, the switch and the reader, all in the brief.
**Navprobe:** no new coordinate. **Questions:** none.
