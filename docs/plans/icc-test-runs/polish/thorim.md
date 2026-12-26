# Polish log: Thorim (25-man hard mode)

Trace slug `thorim`, traces `603_*_thorim_*`, raid `uld`: 25-man normal on
pools `uld1`-`uld30` (ilvl 226, design A/B/C by (n-1) mod 3), hard mode (Sif
joins phase 2), DC scenario `uld-thorim`. Reader `tools/botobs/bosses/thorim.py`
(with `--window <report.md>...`: `--novaroots` and `--rebirths` judge round 76,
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

**Status on `b2819878e`** (r76, window 243, 30 pulls): hard kills A 8, B 7, C 9 of 10. The gap to R75 is within chance.

**Status on round 75's code** (`60f627b19` and `aeb1f818d`, 30 pulls each, the same
Thorim code): A and C are at 8 of 10, B isn't.

| Design | Hard kills, R75 (60) | `eda8d51cc` (30) | `24171ceaa` (30) | `0a1cfda74` (30) | `f43c5bc90` (30) | `d7cf9fb65` (62) |
|---|---|---|---|---|---|---|
| A | 20 of 20 | 8 of 10 | 10 of 10 | 9 of 10 | 7 of 10 | 19 of 22 |
| B | 13 of 20 (9, then 4) | 3 of 10 | 4 of 10 | 6 of 10 | 6 of 10 | 9 of 20 |
| C | 17 of 20, 1 more in normal mode | 10 of 10 | 7 of 10 | 7 of 10 | 7 of 10 | 15 of 20 |

10-man never ran.

**Open failures, ranked** (R75's 60 pulls unless noted):

1. B has no battle rez: 3 Rebirths in 20 pulls (A 26, C 30), its damage dealers
   dead 127 s a pull (A 15, C 51). R76 works on it.
2. Chain Lightning: 85 deaths, 65 before the first tank's (A 20, B 23, C 22). 62
   died in casts that crossed groups: camp to camp 25, ring to ring 21, ring and
   camp 14. 14 died at +115-120 s, as the camp leaves Sif's landing. In 239 of 2,152
   Frost Nova steps the point lay in another group's jump; a replay finds none
   clear for most.
3. Lightning Charge on the camp: 39 hits, 31 dead after +40 s. 11 of the dead were
   rooted walking back into Frost Nova. R76 works on that part.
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
  through; a moonkin or cat leaves its form for Rebirth. Not judged yet.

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
- A shorter hold after an avoided strike: 2 of 14 such late holds died, 19 of 133
  swapped ones did. Enraged Regeneration as the warrior's fallback: needs an
  enrage, 30% over 10 s against a 3 s burst.
- Rebirth's form drop in the shared druid code: the user kept that line
  (`docs/classes/druid.md`), so it's per boss, as Yogg-Saron's and Algalon's.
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

**Open question:** should Rebirth itself drop Moonkin and Cat Form on every boss,
for non-tanks, with the 65% mana line left as it is for everything else? Three
bosses now carry their own copy. Recommended: yes. The bear running the hallway in Cat Form with Dash
(~5 s) stays unasked: he could land beside Thorim out of bear form.

## Round 76 (B without a battle rez, the camp rooted on its way back)

**Read:** 60 pulls of round 75's code, 30 on `60f627b19` and 30 on `aeb1f818d`, by
`--opening`, `--campcone`, `--ahead` and the new `--novaroots` and `--rebirths`. The
analyst's figures were rerun. The brief's "B 3 of 10 on `60f627b19`" is `eda8d51cc`'s,
before round 75; `60f627b19` is the 9 of 10.

**How much of B's 9 against 4 is chance:** at B's 13 of 20, two sets of 10 differ by 5 or
more in 3% of cases (Fisher p 0.057). So it may be chance or the server (136 hitches of
0.5 s in the second set, none in the first), and either set alone misleads. B's gap is
real: 13 of 20 against 38 of 40 (p 0.004).

**Verdict on R75: kept.**

| | Aim, out | `60f627b19` | `aeb1f818d` |
|---|---|---|---|
| Off the tank spot after +10 s, s a pull | ≤ 1.5, ≥ 3.9 | 0.2 (B 0.6) | 0.8 (B 1.5) |
| Home after +20 s; `tank face` walks | ≤ 1; 0 | 0; 0 | 0; 0 |
| Swings on a non-tank to +45 s | ≤ 25, ≥ 55 | 11 | 20 |
| Heroism after +20 s, pulls | ≤ 2 | 2 | 4 |
| Camp cone hits / deaths | ≤ 12 / 8, deaths ≥ 22 | 11 / 8 | 28 / 23 |
| Class walks of the camp under a lit orb | ≤ 140 | 102 | 133 |
| Hard kills (B) | ≥ 24 (6) | 27 (9) | 23 (4) |

The second set's 23 camp deaths pass the out line, but the two sets together make 15.5 in
30, and one of the 39 hits followed a class walk. The blocks do their job; what's left
comes from the walk below. They stay.

**What came first in B's seven losses** (s into phase 2). None had a late opening.

| Pull | First | Left |
|---|---|---|
| `603_258` | healer to Frost Nova +117, two ranged by +121 | 1.2% |
| `603_251` | healer to Volley +79, the bear +103 | 20% |
| `603_249` | shaman and three melee to Volley and Blizzard +45, chain +118 (3) | 8.7% |
| `603_244` | hunter to his strike +7, chain +102 | 6.4% |
| `603_319` | Lightning Charge +46, chain +103 (3) | 8.2% |
| `603_323` | melee +18, chain +72, Lightning Charge +76 and +91 | 24% |
| `603_325` | chain +42 (2), chain +193 (5) | 1.1% |

Chain Lightning isn't B's own: before the first tank death it kills 1.00 / 1.15 / 1.10 a
pull. The scoreboard counts failed pulls only, and A has none.

**Root causes:**

1. *No battle rez.* B's one Rebirth besides the bear's is its Balance druid's, and
   `caster form` does nothing at 65% mana or less: 415 failed tries in 9 of 20 pulls, all
   at or under 65%, 8 of them without one cast. A's Balance druid fails too (37 tries), but
   A and C have a Restoration druid.
2. *The camp walks back into Frost Nova.* 97 camp bots were rooted, and 63 of them had
   stood clear of her. As the orb lights 0.7-1.8 s before the root, the step point falls
   in the cone, no other is found, and the shelter walk leads through her. 46 of the 63
   were on it or on the walk home from the opening, 15 on a Blizzard escape, 2 on no walk the trace names.
   The cone hit 19 and killed 11 (A 5, B 3, C 3). `eda8d51cc` had 25 of 52, 5 dead.
   Of 26 with a known orb, 23 could still leave the cone after the root at run speed,
   12 under Sif's slow.

**Built**, all in Thorim's folder:

- `ThorimFrostNovaWalkHeld`: a camp bot clear of her stands while its walk would have it
  within 15.5 yd as the root lands (read off her cast), with no cast started in the lit
  cone. It walks if that ends outside the cone and waiting wouldn't beat it. Bots stand
  up to ~2 s more.
- `thorim rebirth form`: a moonkin or cat, never a tank, drops the form and casts
  Rebirth in one action, with the corpse in reach and sight and the mana for it.
- Review: the healers' own rows (heals ahead, spike and strike heals) escaped the lit
  cone's cast hold and now follow it, and failed tries count the new row's too.

**Result** (window 243, 30 pulls on `b2819878e`): camp cone deaths 7, failed Rebirth tries 9, B's Rebirths 7: met. Rooted 46, back in
after standing clear 22, 2 of them dead: short, 2 under the out. B's damage dealers dead 77 s a pull, 7 hard kills: short. Both changes
stay. In B's 3 losses Chain Lightning took 10 of the first 18 dead, so its camp and ring crossings (item 2) are the next round.

**Next window must show** (30 pulls):

| | R75, per 30 pulls | Aim | Out |
|---|---|---|---|
| Rooted camp bots / back in after standing clear | 48 / 32 | ≤ 28 / 10 | rooted ≥ 48 |
| Of those back in, dead in the cone | 5.5 | ≤ 1 | |
| Camp cone deaths after +40 s | 15.5 | ≤ 10 | ≥ 23 |
| B's Rebirths in 10 pulls | 1.5 | ≥ 7 | |
| Failed Rebirth tries | 226 (B 208) | ≤ 30 | ≥ 200 |
| B's damage dealers dead, s a pull | 127 | ≤ 60 | |
| B's hard kills in 10 | 6.5 | ≥ 8 | |

- **Way out:** rooted or camp deaths at the out line: the hold goes. Failed tries at it:
  the Rebirth row goes.
- **Pointing elsewhere:** both met and B under 8: Chain Lightning's camp and ring
  crossings are what's left (item 2). The rez alone would likely have turned one of the
  seven (`603_325`).

**Shared code:** none but the reader. **Navprobe:** no new coordinate.
**Question:** Rebirth's form drop for every boss (State).
