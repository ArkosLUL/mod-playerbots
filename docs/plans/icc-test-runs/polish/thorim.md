# Polish log: Thorim (25-man hard mode)

Trace slug `thorim`, traces `603_*_thorim_*`, raid `uld`: 25-man normal on
pools `uld1`-`uld30` (ilvl 226, design A/B/C by (n-1) mod 3), hard mode (Sif
joins phase 2), DC scenario `uld-thorim`. Reader `tools/botobs/bosses/thorim.py`
(`--pace` judges this round), tests in `tools/botobs/tests/test_thorim.py`.
Mechanics and decisions: `docs/raids/ulduar/thorim.md`. Rounds 1-69 and their
evidence: `git show 0d6a8c262^:docs/plans/raid-test-runs/polish/thorim.md` and
`history/thorim.md` beside it.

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
30-50 s later. 8 of the 15 hard wipes on `9aed8c1b4` ended with him at 6.2% or
less. The bear is first to die most often (19 of 37), then the death knight (9).

**Rosters.** Tanks: A paladin + death knight, B warrior + bear, C paladin +
bear; the gauntlet tank is A's death knight, B's and C's bear. Healers: A holy
paladin, disc, resto shaman, resto druid; B holy paladin, disc, resto shaman,
holy priest; C disc, resto shaman, holy priest, resto druid.

**Status on `9aed8c1b4`** (63 pulls): hard mode kept in 48, hard kills 33.

| Design | Pulls | Hard mode kept | Hard kills | Hard wipes |
|---|---|---|---|---|
| A | 22 | 21 | 18 | 3 |
| B | 20 | 16 | 8 | 8 |
| C | 21 | 11 | 7 | 4 |

10-man never ran.

**Open failures, ranked:**

1. The late gauntlet: 13 of 61 pulls reached him after Sif had left, 7 of them
   by 4 s or less. R70 works on it.
2. The bare tail of a late hold: Unbalancing Strike is the killing blow in 9 of
   37 first tank deaths, 40-54k, every cover spent.
3. The end after the last tank: he dies or not at 0-6%.
4. B's healers dry by ~+160 s, no paladin damage dealer's second Hand to spare.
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
- R70: the balcony wait with boots, and the faster corridor. Pending.

**Tried and rejected:**

- Holding the leader below for the ramp adds (R68, cap 11 s): they outlived the
  cap in 30 of 30 pulls, the walk after it was dead time, and an engage past 20
  s after the last Honor Guard's drew summons.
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

**Done** on 2026-11-30 (R63, `44b8df78f`) and again on 2026-12-05
(`5291dd8a0`); reopened for the speedrun study's proposals only.

**Agreed, not built:** a hunter's Distracting Shot and Deterrence, then a
paladin's Divine Shield, to hold him after the last tank; the holder stepping
1-4 yd out of the Lightning Charge cone after that orb's chain.

**Open question:** the bear gauntlet tank running the hallway in Cat Form with
Dash (below).

## Round 70 (proposals 5 and 6 of `ulduar-speedrun-study.PLAN.md`)

**Read:** the 63 traces of `9aed8c1b4` (the reader's `--gauntlet` and
`--corridor`, per-leader timelines), window reports `w197-thorim.md` (4 valid
pulls of 37, the server froze) and `w198-thorim.md` (26 pulls, all valid), the
study's `facts/thorim.md`. Its figures repeat: gate to pack 1 13.1 s, pack 1
dead to pack 2 6.0, pack 2 dead to the Colossus 10.4, the tank 8.7 s late to the
arena.

**Deaths** (`w198`): Thorim's melee 169, Chain Lightning 36, Lightning Charge
23, Unbalancing Strike 11, Frostbolt 8, Blizzard 7, Volley 6, Frost Nova 4.

**Verdict on R69:** held (State).

**Proposal 5, what was measured.**

- The tank reached the jump 26.9 s after the Giant's death in every design, the
  rogue or cat the trigger at 17.5. The first bot now waits for the tank.
- From a bot's arrival to phase 2 it's 3.1 s p50 and 5.4 s at most, so the wait
  ends 6 s before Touch of Dominion does.
- 2 bots were stunned by a Paralytic Field in 61 pulls: a walk turning 6 yd
  before `BALCONY_2` passes 13.6-14.5 yd from the bunny, and the field reaches
  13.6. Corners 2 and 4 now turn within 2 yd, which leaves 15.5 yd or more.
- Speed doesn't change the path: each leg is one pathed walk to a waypoint, the
  next is ordered inside that waypoint's tolerance.
- Sprint and Dash were on cooldown when the Giant died (last used 169 s and 24
  s before, p50). `thorim gauntlet sprint hold` saves them for the run.

**Proposal 6, what was measured.**

- The squad was at the gate as it opened, then trailed 16-25 yd: it only walked
  once the leader was 25 yd ahead.
- The tank stood where a pack met him. With him at y −290 or deeper when pack 1
  died, pack 2 took its first hit after 4.7 s, else after 7.7 s; pack life was
  the same, 15.4 and 15.5 s.
- `603_405` had two packs up for 9.4 s. In `603_306` a guard on a ranged bot was
  still alive as the leader walked on.
- The gather before the Colossus cost 1.2-2.1 s.

**Fix.** Followers walk once 5 yd behind the leader (corridor only). A tank with
every engaged guard on him walks on to the pack's own spot. An idle pack may be
opened by the leader, or by a ranged damage dealer no nearer to it than he is.
The leader stands while any corridor mob near him is in combat. The gather
before the Colossus is gone.

**Review.** A timed release nobody used before Sif left is taken back: it stayed
open for good, so the next bot there would have started phase 2 without the tank.
`thorim balcony wait` also blocks reaches (`reach spell` turned a healer or
ranged bot back in the hallway in 21 of 54 pulls) and the harmful area spells the
core flags positive. A damage dealer drops an idle pack once the leader is behind
him or fighting. Watch in the next window that no gauntlet healer stands out of
heal range during the wait.

**New coordinates** (for navprobe): left (2235.4, −338.0, 412.1348) and right
(2221.6, −338.0, 412.1348), the second pack's spot, a new pair before the pull
line, 9 yd past the old sixth. Bots stood within a yard or two of both in the
traces. None moved.

**The next window should show** (`--pace`, p50): gate to pack 1 ≤ 10.5 s, pack 1
dead to pack 2 ≤ 4.5, pack 2 dead to the Colossus ≤ 7.5; Giant dead to the tank
at the jump ~18-21 s (26.9); the tank in the arena within ~2 s of phase 2 unless
the timer released it; nobody in a Paralytic Field; hard mode kept in 90%. The
first gap may stop near 11.5 s: a lane change on that walk still costs ~3 s
(below).

**Back out:**

- Proposal 5 if hard mode is kept in fewer than 76%, or if a squad member is
  caught in a Paralytic Field on the run.
- Proposal 6 if phase 1 deaths pass 0.3 a pull (0.11 now), or if two packs are
  up in more than 1 pull in 30.
- Retune first: `ULDUAR_THORIM_DOMINION_LEAD_MS` 6000 up to 8000 if a timed
  release starts phase 2 past 150 s; `ULDUAR_THORIM_CORRIDOR_FOLLOW_DISTANCE` 5
  up to 10 if followers take pack aggro.

**Seen, not fixed here:**

- The leader's walk and his Runic Smash dodge pull against each other: the dodge
  goes to the waypoint he stands at, the walk to the next, so they alternate and
  a lane change costs up to ~3 s. It's most of what is left between 13.1 and 9 s
  to pack 1 (9.0-9.3 without a lane change, 12.1-12.6 with one).
- Lightning Shock from a Charge Orb beside the trigger hits a waiting bot for
  ~2.2k a tick, 46 ticks in 63 pulls. A longer wait takes more of them.

**Question for the user:** may the bear tank of B and C run the hallway in Cat
Form with Dash? It would save ~5 s more, but he could land beside Thorim out of
bear form. Recommended: not now, look at the boots first.

**Verdict** (window 213 on `d7cf9fb65`, 62 pulls; 63 of windows 197 and 198 in
brackets): hard mode kept in 61 (48), hard-mode kills 43 (33): A 19 of 22 (18 of
22), B 9 of 20 (8 of 20), C 15 of 20 (7 of 21). `--pace` p50: gate to pack 1 10.8
s, pack 1 to 2 5.5, to the Colossus 8.6, each short of its mark by 0.3-1.1 s;
the first bot at the trigger 6 s sooner, the tank at the jump still 27.0 s (mark
18-21), so the bot waits 16 s for it; the tank in the arena 2.8 s after phase 2
(8.7). No stun on the run, no two packs up, 0.09 deaths a pull before phase 2.
**Both proposals hold, no back-out met.**

**Why the tank still needs 27 s:** it runs the whole way at 7.0 yd/s. The 30
rosters' gauntlet tanks (20 bears, 10 DKs) wear a stamina boot enchant (1075, two
2793), none Nitro Boosts (3606), though every one has Engineering 450. With them
the run should take about 19.5 s (5 s at +150%), the mark this round set. A roster
gear change, so the user's call: **no** (plan decision 405). He drags the Runic
Colossus back to his doors instead. The Cat Form question stays unasked.
