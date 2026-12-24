# Polish log: Thorim (25-man hard mode)

Trace slug `thorim`, traces `603_*_thorim_*`, raid `uld`: 25-man normal on
pools `uld1`-`uld30` (ilvl 226, design A/B/C by (n-1) mod 3), hard mode (Sif
joins phase 2), DC scenario `uld-thorim`. Reader `tools/botobs/bosses/thorim.py`
(`--doors --window <report.md>...` judges rounds 71 and 72), tests in
`tools/botobs/tests/test_thorim.py`. Mechanics and decisions:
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

**Status on `f43c5bc90`** (30 pulls, round 72 not in it): hard mode kept in 30,
hard kills 20. Below 8 of 10 in every design.

| Design | Hard kills, `f43c5bc90` | `d7cf9fb65` (62 pulls) |
|---|---|---|
| A | 7 of 10 | 19 of 22 |
| B | 6 of 10 | 9 of 20 |
| C | 7 of 10 | 15 of 20 |

10-man never ran.

**Open failures, ranked** (counts of 2 and 5 from `9aed8c1b4`):

1. B's race: 11 of its 20 pulls on `d7cf9fb65` wipe, its healers dry by ~+160 s
   with no paladin damage dealer's second Hand to spare.
2. The bare tail of a late hold: Unbalancing Strike is the killing blow in 9 of
   37 first tank deaths, 40-54k, every cover spent.
3. The end after the last tank: he dies or not at 0-6%.
4. The gauntlet's clock: 70.9 s from the Colossus's death to the tank at the
   jump (74.2 without the drag). R72 works on it.
5. Before the first tank death: Chain Lightning 60, Volley 17, Lightning Charge
   16, Blizzard 10 deaths in 61 pulls.
6. Seen in the gauntlet: healers stand 7-10 yd from the Giant, inside Stomp (26k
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
- R71: both giants backed up to their doors. On trial: on `f43c5bc90` they die
  11 and 15 yd off their doors (28, 54), but live 23.9 s (19.7) and 30.2 s (24.6),
  over both back-outs, and the clock is only 3 s shorter. `9481747bb` had taken the
  cooldowns off them at the same time, so the user gave it one more test.
- R72: six cooldowns on the giants, the Giant's door spot 4.9 yd down the ramp.
  Not judged yet.

**Tried and rejected:**

- Holding the leader below for the ramp adds (R68, cap 11 s): they outlived the
  cap in 30 of 30 pulls, the walk after it was dead time, and an engage past 20
  s after the last Honor Guard's drew summons.
- Holding the Giant at his doors from the start: the squad would walk 7-8 s
  without a target, as much as the tank's run would shorten.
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
  two giants by a row in Thorim's code. The giants are still dragged, the Giant's
  stop up to 5 yd down the ramp: one more test, and with no gain the drag goes.

**Done** on 2026-11-30 (R63, `44b8df78f`) and again on 2026-12-05
(`5291dd8a0`); reopened for the speedrun study's proposals only.

**Agreed, not built:** a hunter's Distracting Shot and Deterrence, then a
paladin's Divine Shield, to hold him after the last tank; the holder stepping
1-4 yd out of the Lightning Charge cone after that orb's chain.

**Open question:** none. The bear running the hallway in Cat Form with Dash
(~5 s) stays unasked while the drag is judged: he could land beside Thorim out
of bear form.

## Round 72 (decision 409 a and b, on `3cb359172`, judged on `f43c5bc90`)

**Read:** `w214-thorim.md` (30 valid pulls) and all its traces, against the 62
of `d7cf9fb65`, by `--doors --window` and scripts of the tank's track, the
melee's distance and damage by distance, and the cooldowns cast. Round 71's
verdict: State.

**Why the giants live longer:**

1. **Cooldowns.** On `d7cf9fb65` the squad used 2.8 a pull on the giants, none on
   `f43c5bc90`: on the Colossus Bladestorm 0.9, Cold Blood 0.8 and Kill Command
   0.6, on the Giant only Kill Command 0.5. Starfall 0.7 went on the ramp's guards
   between them. So this is the Colossus's 4 s, hardly the Giant's 6.
2. **Ranged behind the climbing Giant** (review). After the last ramp add they
   stand with a target 66 dealer-seconds a pull (85), walk 17 (3) and are blind 20
   (2): he passes the crest, they are below it. The largest loss, and neither fix
   touches it; a shorter trail doesn't either (State, rejected).
3. **Melee off the Giant.** Up to 11 yd they deal 5-7k a second, past 13 yd 1.7k
   in the drag and 2.1k at the doors. The figure of 9 yd in the last verdict was
   too tight: at 9-11 yd they still hit in full. Lost: 7.2 melee-seconds a pull in
   the drag, 5.3 at the doors. Within 11 yd 68.7% of his life (84.4%).

**Fix a, the cooldowns.** `thorim giant cooldown trigger` / `action`
(`Jobs/ThorimCooldowns.cpp`) at `ACTION_MOVE - 1`, under every mover and safety
row: a living damage dealer of the gauntlet squad whose target is the Colossus or
the Giant, in combat and in reach, casts its class's one of the six through
`DoSpecificAction`. That passes every multiplier, so the row keeps the fight's own
blocks: phase 1 only, past the portcullis, no balcony wait, no Runic Barrier bail,
no Runic Smash dodge due. Note `thorim.burst`.

**Fix b, the Giant's door spot:** (2142.0, −425.5, 438.247) to **(2146.2, −428.0,
438.247)**, 4.9 yd down the ramp, 15 yd from the doors. In all 30 pulls the tank
walked over it. What hangs on it: the ranged's spot is 24 yd from it (29), so they
stand ~18 yd from the Giant, outside Stomp's 10; the camp there is taken at the
same point of the climb; the unreachable step's 12 yd move along; the walk to
`BALCONY_1` is 3 yd longer (20.7).

**Reader:** `--doors` has the melee's share within 11 yd of the Giant, the ranged's
standing with a target and the cooldowns on both giants, and counts the tank at the
doors within 19 yd (14).

**New coordinate** (for navprobe): (2146.2, −428.0, 438.247). Walks: (2187.79,
−432.78, 426.39) to it, and it to (2141, −408), `BALCONY_1`.

**Next window must show** (30 pulls, `--doors --window`, p50 unless it says a pull):

| | No drag | Drag, no cooldowns | Aim | The drag goes |
|---|---|---|---|---|
| Colossus dead to the tank at the jump, s | 74.2 | 70.9 | ≤ 66 | > 70, both |
| Colossus alive, s | 19.7 | 23.9 | ≤ 20 | > 22, his |
| Giant alive, s | 24.6 | 30.2 | ≤ 25 | > 27, his |
| Gauntlet deaths before phase 2 a pull | 0.08 | 0.17 | ≤ 0.1 | > 0.25, both |
| Hard mode kept, % | 98 | 100 | ≥ 95 | < 90, both |
| Melee within 11 yd of the Giant, % | 84.4 | 68.7 | ≥ 75 | |
| Ranged standing with a target on the Giant, % | 93.6 | 67.4 | ≥ 85 | |
| Cooldowns on both giants a pull | 2.8 | 0 | ≥ 3 | |
| Hard-mode kills of 30 | 21 | 20 | ≥ 24 | |

- The Giant's two aims may well be missed: his ranged lose as long on the climb as
  before. Then his drag goes and the Colossus's is judged by its own row.
- The drag out: revert R71's review commit, then its own. Giant `4ea374c8d`,
  `41c3196d6`, tried on this round: one conflict in `ThorimCommon.cpp`, drop both
  spot lines. Colossus `50680f647`, `ef642c116`: clean.
- The cooldown row out: hard kills under 17 of 30 with the clock at 70 s or
  better. Phase 2 starts 20-95 s after such a cast, so Empower Rune Weapon (5
  min), Feral Spirit and Cold Blood (3 min) are missing from its opening.
