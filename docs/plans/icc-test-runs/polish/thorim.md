# Polish log: Thorim (25-man hard mode)

Trace slug `thorim`, traces `603_*_thorim_*`, raid `uld`: 25-man normal on
pools `uld1`-`uld30` (ilvl 226, design A/B/C by (n-1) mod 3), hard mode (Sif
joins phase 2), DC scenario `uld-thorim`. Reader `tools/botobs/bosses/thorim.py`
(with `--window <report.md>...`: `--opening` and `--campcone` judge round 75,
`--ahead` 73 and 74, `--doors` the giants), tests in `tools/botobs/tests/test_thorim.py`. Mechanics and decisions:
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

**Status on `eda8d51cc`** (30 pulls, round 74's first): hard mode kept in 29,
hard kills 21. A and C are at 8 of 10, B isn't.

| Design | Hard kills, `eda8d51cc` | `24171ceaa` (30) | `0a1cfda74` (30) | `f43c5bc90` (30) | `d7cf9fb65` (62) |
|---|---|---|---|---|---|
| A | 8 of 10 | 10 of 10 | 9 of 10 | 7 of 10 | 19 of 22 |
| B | 3 of 10 | 4 of 10 | 6 of 10 | 6 of 10 | 9 of 20 |
| C | 10 of 10 | 7 of 10 | 7 of 10 | 7 of 10 | 15 of 20 |

A's ninth kill was in normal mode.

10-man never ran.

**Open failures, ranked** (on `eda8d51cc`, 4 on `9aed8c1b4`):

1. B's healers and then its bear: 4 of B's 7 wipes lost a healer before the first
   tank, which was the bear each time, at +147-203 s; 5 of 7 with 230.
2. B's late openings: 5 of 10 pulls, 4-5 points of his health, three wipes at
   0.5-5%. R75 works on it.
3. A tank dead within 4 s from 60% or more with the raid up: 12 of 30 pulls (A 1,
   B 8, C 3), 88k in 2.8 s; 16 before R74, 33 of the 60 before R73.
4. The bare tail of a late hold: Unbalancing Strike is the killing blow in 9 of
   37 first tank deaths, 40-54k, every cover spent.
5. Chain Lightning: 44 deaths in 24 of 266 chains, 13 of them at +117 s, while the
   raid moves for Sif's Frost Nova and Blizzard.
6. Lightning Charge on the camp: 27 hits, 22 dead after +40 s (B 15). R75 works
   on it.
7. The end after the last tank: he dies or not at 0-6%.
8. The gauntlet's clock: 72.2 s from the Colossus's death to the tank at the
   jump (74.2 without the drags), accepted by the user.
9. Seen in the gauntlet: healers stand 7-10 yd from the Giant, inside Stomp (26k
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
  holder, the camp kept out of the lit cone. Not judged yet.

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

**Open question:** none. The bear running the hallway in Cat Form with Dash
(~5 s) stays unasked: he could land beside Thorim out of bear form.

## Round 75 (why B wins 3 of 10 where A and C win)

**Read:** the window's 30 pulls on `eda8d51cc` by `--ahead`, `--doors`, the new
`--opening` and `--campcone`, each B pull's opening and deaths. 10 / 10 / 10
pulls, heals ahead on.

**Verdict on R74: kept.** No back-out met, most aims missed:

| | `24171ceaa` | Aim, out | `eda8d51cc` (A / B / C) |
|---|---|---|---|
| Heals ahead within 0.7 s of another's, % | 11.9 | < 4 | 6.2 (7.6 / 9.2 / 0) |
| Big hits with a cast heal under way, % | 59 | out < 54 | 55 (64 / 62 / 39) |
| Heals followed onto a later cast | 16 | 0 | 5 of 952, none let go |
| Broken for a spike on a target under 25% | 0 | 0 | 0 |
| Lightning Charge's big hits with a cast heal, % | 35 | ≥ 50, out ≤ 35 | 42 (60 / 56 / 29) |
| Pulls with a tank dead within 4 s | 16 | ≤ 8 | 12 (1 / 8 / 3) |

Healer mana 50 / 33% and 0.81 raid deaths a minute pass R73's lines. B meets more
of its big hits than C, so more healing isn't what B lacks. The comparison with the
setting off is still to be run.

**Root causes.** B's seven wipes are two kinds:

1. *A late opening* (219, 230, 236; also the kills 224, 239). Thorim stood over
   10 yd off the tank spot for 9.3 s a pull after +10 s in B, 1.0 in A and 1.2 in C.
   Heroism came at +25-32 s, he kept 4-5 points more health to +150 s, and the
   three wipes ended with him at 0.5, 5 and 2%. B's other five kept A's pace to
   +150 s (24.8% left, A 24.9), so this is B's damage gap.
   - `tank face` took back each step of the tow, 0.1-0.3 s after it: 48 orders
     from +10 to +33 s in 239, 17 in 224. B's warrior suffers most, as he taunts
     from melee range far out.
   - Melee took him back as the taunt ran out (a death knight held him from +13
     to +31 s in 219). The class redirects are off here, and 31 of 88 Tricks and
     Misdirections went to damage dealers.
   - In 230 he stood 8.1 yd from the spot, 0.1 past the wait's radius.
2. *A healer dead first, then the bear* (221, 222, 228, 234; the healer in 230 too):
   the bear was B's first tank to die in all four, at +147-203 s. None of B's three
   kills lost a healer before that. The five pulls' healers fell to Lightning Charge
   (2), Chain Lightning (2), Sif's Frostbolt, Volley and Frost Nova (1 each).

*The camp in the cone, every design*: 27 hits, 22 dead. 13 came after an `avoid
aoe`, `flee` or reach walk, 11 as Frost Nova's step ended under a lit orb and sent
the bot home across the cone (three at once in 230).

**Built**, all in Thorim's folder:

- Tanks: `tank face` blocked in phase 2, reach and charge blocked while he hits the
  bot off the spot.
- Rogues and hunters redirect to the holder, or the anchor tank (the main tank
  without one), from his landing to +40 s; the class Tricks held from the balcony
  release on.
- The ranged's opening ends with him within 10 yd of the spot (8).
- Under a lit orb: no `avoid aoe` or `flee` for the camp, no reach walk from inside
  the cone, no walk home across it (`thorim.conestay`), and a Frost Nova step
  crosses it only if it beats it. Bots stand and cast more, walk less.
- Review: a step still under way as its 6 s window ends is walked on, if it's the
  nearer way out of the cone. 230's three were 16-33° off the orb on their way out,
  still moving, when it turned them back through it; `conestay` holds only a bot
  that stands outside.

**Next window must show** (30 pulls, `--opening` and `--campcone`):

| | `eda8d51cc` (A / B / C) | Aim | Out |
|---|---|---|---|
| Off the tank spot after +10 s, s a pull | 3.9 (1.0 / 9.3 / 1.2) | ≤ 1.5 each | ≥ 3.9 |
| Home after +20 s, pulls | 5 (0 / 4 / 1) | ≤ 1 | |
| `tank face` walks | 181 | 0 | |
| His swings on a non-tank to +45 s | 55 (0 / 25 / 30) | ≤ 25 | ≥ 55 |
| Heroism after +20 s, pulls | 7 | ≤ 2 | |
| Lightning Charge hits / deaths in the camp | 27 / 22 (B 19 / 15) | ≤ 12 / 8 | deaths ≥ 22 |
| Class walks of the camp under a lit orb | 289, 138 of them reach walks from outside the cone, not blocked | ≤ 140 | |
| Hard kills | 21 (8 / 3 / 10) | B ≥ 6, all ≥ 24 | |

- **Way out:** off the spot or non-tank swings at the out line: the redirect node
  and `thorim tricks hold` go. Camp cone deaths at it, or Blizzard kills 5
  or more ranged and healers in 30 pulls (0 now): the two camp blocks and `conestay` go. Over 4
  chain deaths before +30 s (1 now): the radius back to 8.
- **Pointing elsewhere:** B's openings on time and still under 6 kills: the second
  kind is what's left, B's healers first, then the bear's holds.

**Looked at, not built:** the swap (after an avoided strike 2 of 14 longer holds
died, 19 of 133 swapped ones did); the holder's own saves (at the first tank deaths
only 234's bear had some unused; B's warrior had Enraged Regeneration in 219, 236
and 239, but it needs an enrage and heals 30% over 10 s against 88k in 3 s); the
chains at +117 s (7 lethal, 13 dead, no one cause); a chain wait that stops a bot
where it already bridges (228, two dead).

**Shared code:** none but the reader. **Navprobe:** no new coordinate.
**Questions:** none.
