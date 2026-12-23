# Polish log: Thorim (25-man hard mode)

Trace slug `thorim`, traces `603_*_thorim_*`, raid `uld`: 25-man normal on
pools `uld1`-`uld30` (ilvl 226, design A/B/C by (n-1) mod 3), hard mode (Sif
joins phase 2), DC scenario `uld-thorim`. Reader `tools/botobs/bosses/thorim.py`
(`--doors --window <report.md>...` judges this round), tests in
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

**Status on `d7cf9fb65`** (62 pulls): hard mode kept in 61, hard kills 43.

| Design | Pulls | Hard mode kept | Hard kills | Hard wipes |
|---|---|---|---|---|
| A | 22 | 22 | 19 | 3 |
| B | 20 | 20 | 9 | 11 |
| C | 20 | 19 | 15 | 4 |

10-man never ran.

**Open failures, ranked** (counts of 2 and 5 from `9aed8c1b4`):

1. B's race: 11 of its 20 pulls wipe, its healers dry by ~+160 s with no paladin
   damage dealer's second Hand to spare.
2. The bare tail of a late hold: Unbalancing Strike is the killing blow in 9 of
   37 first tank deaths, 40-54k, every cover spent.
3. The end after the last tank: he dies or not at 0-6%.
4. The gauntlet's walks: 74.2 s from the Colossus's death to the tank at the
   jump, 27 of them the last run. R71 works on it.
5. Before the first tank death: Chain Lightning 60, Volley 17, Lightning Charge
   16, Blizzard 10 deaths in 61 pulls.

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
- R71: both giants backed up to their doors. On `f43c5bc90` (window 214, 30
  pulls): hard mode kept in 30, hard kills 20 (A 7, B 6, C 7 of 10). They die 11
  and 15 yd off their doors (28, 54), but live 23.9 s (19.7) and 30.2 s (24.6),
  over both back-outs; the Colossus's death to the jump 70.9 s (74.2; aim 66).
  Two causes. Melee within 9 yd of the Giant 30-60% of the drag (70-90%). And
  `9481747bb` put Bladestorm, Starfall, Cold Blood and Kill Command on the Ulduar
  burst window, shut in the gauntlet: 1.0, 0.7, 0.8 and 1.5 uses a pull on the two
  giants before, none now; the Colossus's melee reach him as before, so his 4 s
  are mostly that. Keep, retune or back out: asked.

**Tried and rejected:**

- Holding the leader below for the ramp adds (R68, cap 11 s): they outlived the
  cap in 30 of 30 pulls, the walk after it was dead time, and an engage past 20
  s after the last Honor Guard's drew summons.
- Holding the Giant at his doors from the start: the squad would walk 7-8 s
  without a target, as much as the tank's run would shorten.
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
  gauntlet squad keeps its burst for phase 2; the late-hold cooldown rules of
  R57-R63.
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

**Done** on 2026-11-30 (R63, `44b8df78f`) and again on 2026-12-05
(`5291dd8a0`); reopened for the speedrun study's proposals only.

**Agreed, not built:** a hunter's Distracting Shot and Deterrence, then a
paladin's Divine Shield, to hold him after the last tank; the holder stepping
1-4 yd out of the Lightning Charge cone after that orb's chain.

**Open question:** none. The bear running the hallway in Cat Form with Dash
(~5 s) stays unasked while R71 is judged: he could land beside Thorim out of
bear form.

## Round 71 (the two Thorim points of plan decision 405)

**Read:** window reports `w213-thorim-25n-job3.md` and `-job8.md` (62 valid
pulls, `d7cf9fb65`), all 62 traces through the new `--doors`; 355 traces for the
floor and the sight lines on the ramp.

**Deaths** (62 pulls): Thorim's melee 478, Chain Lightning 98, Lightning Charge
68, Volley 31, Unbalancing Strike 30, Blizzard 19, Frostbolt 17. Five in the
gauntlet squad before phase 2.

**Verdict on R70:** held in all three designs (State).

**Fix, the Colossus** (`ef642c116`). Once he hits the bot leader, the leader
walks to 5 yd off his doors: forward past him, then backwards facing him.

- The corridor smash is off from his engage, so lanes and dodge are done with.
- His Smash cone points at the leader (cast in 27 of 64 pulls). Healers stop 15
  yd short of the leader, ~10 yd behind the giant, as before.
- The side doors summon nobody in this core. The ramp's guards idle behind shut
  doors, 28 yd or more from the spot.

**Fix, the Giant** (`41c3196d6`). He's pulled down as today. With the last ramp
add dead the leader backs him up ~48 yd, 11-12 s at 4.5 yd/s of the ~19 s he
still lives, to 10 yd off his doors.

- Casters on the ramp often lose sight of him over its crest, so ranged climb
  behind him, 14 yd short, to a spot 29 yd from the tank's, outside Stomp's 10
  yd. Melee follow by reach.
- The balcony walk opens only at his death, though the squad then stands on its
  side already.

**Under a real player's lead** (review) the gauntlet's bot tank walks both too:
the holds are keyed on it, the ranged's climb on any tank holding the Giant, and
healers trail that tank meanwhile. The Colossus stays put while a corridor pack
still fights (a player's early pull; 0 of 355 bot pulls). A raid of bots alone
plays as before the review.

To back out one giant, revert its review commit and then its own, tried without a
conflict: Colossus `50680f647`, `ef642c116`; Giant `4ea374c8d`, `41c3196d6`. Both
need `5012a58c0`, the backpedal, which does nothing by itself. Nothing has run on
a server yet.

**New coordinates** (for navprobe):

- Colossus's door spot (2227.7, −408.0, 412.1348): bots stood there in 60 pulls.
- Giant's door spot (2142.0, −425.5, 438.247): on the bots' line to the balcony.
- Ranged's spot (2168.0, −438.0, 438.1): bots stood there in 96 pulls.
- Walks: (2227.7, −389) to the Colossus's spot; (2187.79, −432.78, 426.39) to
  the Giant's; the ramp's foot (2207, −430) to the ranged's; the Giant's spot to
  (2141, −408), `BALCONY_1`.

**Next window must show** (`--doors --window`, p50 unless it says a pull):

| | Now | Aim | Back out |
|---|---|---|---|
| Colossus dead, yd from his doors | 27.8 | ≤ 12 | |
| Colossus alive, s | 19.7 | ≤ 20 | > 22 |
| No target in it, s a damage dealer | 0.0 | ≤ 1 | |
| His death to the Giant on the tank, s | 16.5 | ≤ 13.5 | > 15.5 |
| Colossus Smash hits a pull | 0.40 | no more | > 0.8 |
| Corridor Runic Smash hits a pull | 1.69 | no more | |
| Giant dead, yd from his doors | 53.7 | ≤ 22 | |
| Giant alive, s | 24.6 | ≤ 25 | > 27 |
| No target in it, s a damage dealer | 0.6 | ≤ 2 | > 4 |
| Last add dead to the tank at his doors, s | - | ≤ 14 | |
| His death to the tank at the jump, s | 27.0 | ≤ 21.5 | > 25 |
| Stomp hits on ranged and healers a pull | 3.89 | no more | > 6 |
| Colossus dead to the tank at the jump, s | 74.2 | ≤ 66 | |
| Tank's steps facing Colossus / Giant, % | 85 / 87 | ≥ 90 | |
| Gauntlet deaths before phase 2 a pull | 0.08 | no more | > 0.25 |
| Hard mode kept, % (61 of 62) | 98 | ≥ 95 | < 90 |
| Hard-mode kills, % (43 of 62, window report) | 69 | no fewer | < 55 |

A giant's own row takes out that giant's commit. The last three rows take out
the giant the deaths or the lost seconds came from, both if that can't be told.

**Retune first:** `ULDUAR_THORIM_RUNE_GIANT_TRAIL_RANGE` 32 down to 28 if ranged
stand without a target on the climb; the Giant's door spot up to 5 yd down the
ramp if melee lose him.

**Seen, not fixed here,** ranked:

1. Healers stand 7-10 yd from the Giant, inside Stomp (26k a pull): their trail
   stops 15 yd short of the tank, and he's between them.
2. A lane change on the walk to a pack costs up to ~3 s: the smash dodge goes to
   the waypoint the leader stands at, his walk to the next.
3. Healers may lose sight of the tank for ~2 s as he backs over the crest. Not
   seen yet, watch his health there.
4. Lightning Shock from a Charge Orb by the trigger hits a waiting bot for ~2.2k
   a tick. A shorter tank run makes that wait shorter.
