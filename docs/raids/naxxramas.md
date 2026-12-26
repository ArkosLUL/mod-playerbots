# Naxxramas (map 533)

Cross-raid conventions are in [README.md](README.md). Strategy key `naxx`, auto-applied by map id.
Every boss is declared in `<Boss>/<Boss>Definition.cpp`, behind its encounter gate;
`NaxxThreatRedirectMultiplier` and `NaxxBurstWindowMultiplier` span bosses, so they stay raid-wide.

Rebuilt bosses have their own doc, and their burst holds are rules in their own definition:
[Anub'Rekhan](naxxramas/anub-rekhan.md), [Gluth](naxxramas/gluth.md),
[Grand Widow Faerlina](naxxramas/grand-widow-faerlina.md), [Grobbulus](naxxramas/grobbulus.md),
[Kel'Thuzad](naxxramas/kel-thuzad.md), [Loatheb](naxxramas/loatheb.md), [Maexxna](naxxramas/maexxna.md),
[Noth the Plaguebringer](naxxramas/noth-the-plaguebringer.md), [Patchwerk](naxxramas/patchwerk.md),
[Sapphiron](naxxramas/sapphiron.md), [Thaddius](naxxramas/thaddius.md).

Heigan and Gothik were once fully commented out and were rebuilt rather than un-commented: the
disabled code of each held a fatal detection bug.

## Threat redirect

Per-boss verdicts, against the rubric in [README.md](README.md#threat-redirect--the-rubric):

| Boss | Verdict |
|---|---|
| **Four Horsemen** | Dedicated action, **pull-only** — the attractor rotation afterwards makes every later redirect land on the wrong player. Index → (horseman, tank) mapping; only the two melee horsemen get one, since Zeliek and Blaumeux belong to the rotation. |
| **Instructor Razuvious** | **Keep the veto.** Mind-controlled Understudies tank him; any player-targeted redirect rips him off the Understudy and wipes the raid. |
| **Gothik** | Keeps the blanket veto. |
| **Heigan** | Generic node. The multiplier zeroes both generic redirects while Heigan is `REACT_PASSIVE` on his ledge, so the charges are available for the arena return — the moment the tank has to rebuild through. |

## Burst windows

`NaxxBurstWindowMultiplier` is one multiplier holding all the helpers, not one per boss — the
shared `IsDpsCooldownAction` early-out then runs once per action, and the
result is cached per millisecond so a tick with several queued cooldowns sweeps the bosses once.

| Boss | Suppress while | Release when |
|---|---|---|
| Gothik | balcony / add waves (`UNIT_FLAG_DISABLE_MOVE`) | phase 2, boss landed |

Four Horsemen deliberately get nothing — a pure enrage race, so "burst once the MT has hold" is
already correct. Heigan and Razuvious have no meaningful DPS check.

## Four Horsemen

| Fact | Detail |
|---|---|
| Marks | 28832 Korth'azz / 28833 Blaumeux / 28834 Rivendare / 28835 Zeliek. **Same ids in both difficulties**; damage is script-computed per stack (0/500/1500/4000/12500/20000/…). |
| Cadence | First mark 24s after that boss reaches its corner, then 15s (Lady/Sir) / 12s (Thane/Baron). **Per-boss timers — deltas self-sync per corner only.** |
| Lady/Sir | Stationary; victim is `SelectNearestPlayer(300yd)` **every tick**. ≤45 yd → bolt at the victim, else **raid-wide punish every tick**. Threat is irrelevant — baiting *is* being nearest, so both rear corners must always be covered. |
| Void Zone | 28863 summons NPC **16697**, which casts Consumption via SmartAI every 2.5s. Victim-targeted, so it spawns at the baiter's feet. `AvoidAoeAction` **cannot see it**. |
| Corners | Thane (2542.9, −3015.0), Lady (2469.4, −2947.6), Baron (2583.9, −2971.6), Sir (2517.8, −2896.6), z ≈ 241.3 |

The bait anchors' midpoint is ≤41 yd from both rear bosses, so crossing never triggers the punish.

Wipe vectors the strategy is built against: baiters eating 4-5 stacks before a wall-clock timer
flipped; per-bot `_combat_start_ms` desync leaving a corner briefly empty; the 75s mark aura
outliving the 67.5s away-time so a returning baiter ratchets; no front tank swap; Void Zones never
dodged; and dead baiters never replaced because `ignoreDeadPlayers` defaults to `false`.

Swaps are **mark-stack-driven**, not timer-driven: capture a baseline on arrival, flip at
delta ≥ 3, and re-baseline when `stacks < baseline` (the aura expired while away). Mid-cross
applications fold into the next arrival baseline. Front tanks hold at their corner and taunt on a
30 yd **boss-proximity** gate rather than a spot gate, because Thane and Baron chase.

**Open gap:** `FourhorsemanGenericMultiplier` keys on `find target "sir zeliek"`, which resolves only
with the bot on his threat list, so a bot parked on Thane keeps generic targeting and threat checks.

## Heigan

Both detection traps the disabled code shipped — the dance keyed on a boss Eruption cast that never
happens, and the positional phase check that fired at the pull — are in
[../engine/pitfalls.md](../engine/pitfalls.md#detection-that-never-fires). The positional check also
false-positives after every phase 2: `StartFightPhase(PHASE_SLOW_DANCE)` does not teleport the boss
down, it flips him to `REACT_AGGRESSIVE` and lets him walk off the ledge.

**The eruption schedule carries no RNG** — only Spell Disruption and Decrepit Fever are randomised —
so the safe zone follows arithmetically from a phase-start edge (#2671): `SafeIndex()` reads the
*next* eruption tick off `HeiganBossHelper`'s fight clock (`tick % 6`, mirrored past 3), so bots step
into the new zone the moment the previous one has landed.

| Phase | First eruption | Period | Ticks | Length | Safe index sequence |
|---|---|---|---|---|---|
| 1 (slow, arena) | +15s | 10s | 8 | 90s | `0,1,2,3,2,1,0,1` |
| 2 (fast, ledge) | +7s | 4s | 10 | 45s | `0,1,2,3,2,1,0,1,2,3` |

Phase discriminator: `GetReactState() == REACT_PASSIVE` or Plague Cloud (29350) on the boss, exact
and lag-free. The clock lives per instance (`PhaseStateFor`), re-anchored on every react-state edge
and after 10 s unwatched. Only a pull (slow phase, boss above 99%) or an observed edge gives a
trustworthy anchor; without one a bot does not guess a zone: ranged and non-main-tank melee wait on
the ledge, where nothing erupts, while Heigan is down in the arena, and the main tank stays put
(dragging Heigan up the ramp would evade the encounter). Ranged also hold the ledge through the slow
dance and leave 12 s before it ends (`LedgeDepartureMs`): the ramp is a long walk and Plague Cloud
lands on the ledge a second after Heigan teleports up.

The four waypoints map `idx ↔ 3 − section` against the core's `GetEruptionSection` classifier
(`instance_naxxramas.cpp`). Their clearance to the nearest section divider is 12.0 / 3.9 / 11.6 /
8.8 yd, so the off-centre park `MoveInside` gives each bot stays under index 1's (`SafeZoneSpread`
3 yd, 2 for the main tank). Decrepit Fever is dispelled by its 10- and 25-man ids at
`ACTION_RAID + 5`, main tank first.

## Gothik

| Fact | Source |
|---|---|
| Living side is `Y < -3360.78` | `IN_LIVE_SIDE` |
| Boss takes **zero damage** until phase 2 | `DamageTaken` |
| `UNIT_FLAG_DISABLE_MOVE` set on pull, removed at phase 2 | the phase discriminator |
| Phase 2 starts after the 24-wave table (~4:45) and teleports him to the **living** side first | |
| In phase 2 he teleports side-to-side every 20s until below 30% | |
| Gate opens at 30% HP **or** at the 2-minute check if the raid is *not* split | |
| Entry 16060 | |

**Consequence of the living-side-only tactic**: `CheckGroupSplitted()` returns false when everyone
stands on one side, so **the gate opens ~2 minutes in** and every dead-side add walks over at once,
long before phase 2. The strategy therefore has to handle mixed living/dead adds — which is why the
kill-priority table covers all seven entries:

| Prio | Entry | Add | Why |
|---|---|---|---|
| 70 | 16150 | Dead Rider | Drain Life self-heal + Unholy Frenzy snowball |
| 60 | 16126 | Living Rider | Shadow Bolt Volley, biggest P1 raid damage |
| 50 | 16148 | Dead Knight | Whirlwind |
| 40 | 16149 | Dead Horse | Stomp |
| 30 | 16125 | Living Knight | Shadow Mark |
| 20 | 16127 | Dead Trainee | Arcane Explosion |
| 10 | 16124 | Living Trainee | Death Plague |

Add selection walks `"possible targets no los"` — the **no-los** variant, because the gate wall would
otherwise hide adds the bot is about to face; side bookkeeping is done on coordinates anyway, so an
add that crosses becomes a valid target automatically with no gate-state lookup.

`"find target"` resolves him from the pull despite `REACT_PASSIVE` on the balcony, because
`JustEngagedWith` calls `SetInCombatWithZone()`. Fall back to `GetFirstAliveUnitByEntry` for a bot
that battle-rezzed and never made the threat list.

The old `GothikGenericMultiplier` referenced `boss_botAI->GetEvents()` and `Action::GetTarget()`,
neither of which exists — **it never compiled. Dead code, not a reference.**

Deliberately out of scope: skull-marking the priority add (adds die every few seconds, so the mark
would thrash) and any side-splitting.

