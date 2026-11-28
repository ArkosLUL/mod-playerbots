# Live-only encounter gate

## Context

An upstream maintainer flagged a hole in the raid encounter framework (draft PR #2876): the default gate
`BossStateGate` keeps every boss not yet killed open whenever no boss is `IN_PROGRESS`, so all trash runs
every unkilled boss's triggers, rules, multipliers and ticks. Upstream Gruul (#2751) gates on
`IsEncounterInProgress()` and measured that as making its triggers "invisible" on trash. The rule lives in
`RaidEncounterRules::GateOpen` (`src/Ai/Raid/RaidEncounterRules.h`), read by `BossStateGateOpen`
(`src/Ai/Raid/RaidEncounter.cpp`).

Goal: definition items run only during their boss's fight by default. The few that must run outside it opt
in explicitly, and only where they are needed, so behaviour near a boss stays as it is today.

An audit of all 45 definitions on `BossStateGate` (955 items: 500 rows, 336 rules, 91 multipliers, 28
ticks) found 77 items that do work on purpose outside `IN_PROGRESS`. They fall into four kinds, each with its
own fix below:

- the boss state is wrong or late (34 items);
- wipe resets in ticks or rows (14 items);
- real pre-pull staging (22 items);
- trash mechanics hosted in a boss definition (5 items).

Two more are Malygos's, already covered by his own gate. 59 items fire outside the fight by accident; several
of them are harmful today (Thaddius taunting marked pets, Hodir's Frozen Blows taunt, the XT-002 and Iron
Assembly Misdirection rows opening the pull, Freya's Righteous Defense hold on all trash), and a fight-only
default fixes those with no extra work. Line numbers below are as of `0e27a9932`.

## Framework design (`RaidEncounterRules.h`, `RaidEncounter.h`, `RaidEncounter.cpp`)

- Split `Rules::GateOpen` in two:
  - `FightLive(states, id)`: the bit is in progress and not done. It stays true outside an instance and for
    ids the script lacks, as today.
  - `BetweenPulls(states, id)`: today's rule, unchanged.
- `EncounterGate` gains a third pointer, `bool (*betweenPulls)(PlayerbotAI*, uint32) = nullptr`. Existing
  two-member aggregate inits stay valid.
- Add `BossStateGateBetweenPulls`, which applies `BetweenPulls` to the same per-pass cached read.
  `BossStateGate` becomes `{&BossStateGateOpen, &BossStateGateLive, &BossStateGateBetweenPulls}`.
- `BossStateGateOpen` switches to `FightLive` (stage 3). Change its **body**, never repoint the struct:
  `MalygosGateOpen` (`EoEDefinition_Malygos.cpp:43`) and `VdGateOpen` (`ValithriaCommon.cpp:65`) call it
  directly and must inherit the change.
- Builder `BetweenPulls(Predicate where, void (*define)(EncounterBuilder&))`. Every row, rule, `Multiplier`
  and `Tick` declared inside `define` is open when either of these holds:
  - `gate.open(...)`;
  - `gate.betweenPulls(...) && where(botAI)`, with `where` tested last.

  Store `where` on `Row`, on both multiplier classes and on the tick. `EncounterGatedTrigger::Check` and
  `IsActive`, `EncounterRuleMultiplier`, `EncounterGatedMultiplier` and `OnTick` all go through one helper
  for this test. Assert on each of these:
  - a `LiveMultiplier` inside `BetweenPulls`;
  - a `BetweenPulls` item on a gate whose `betweenPulls` is null;
  - one trigger name used in rows of both scopes (`RegisterTriggers` registers by name).
- Builder `OnFightEnd(TickFn reset)`: it runs once per instance when the definition's `live` goes from true
  to false (wipe or kill).
  - `EncounterDefinition::OnTick` evaluates `_gate.live` every tick. It keeps a
    `mutable RaidInstanceState<bool>` "was live" flag (`RaidInstanceState.h`) and calls `reset` with the first
    bot that sees the falling edge.
  - The store is touched only when the definition has a reset.
  - This works because raid strategies run in both the combat and non-combat engines
    (`PlayerbotAI::ApplyInstanceStrategies`), so living bots tick between pulls.
- Update the existing comments that would become false: `RaidEncounter.h:26-27` and `:34-35`, and the
  `GateOpen` comment. Add no others.
- Native tests, `tools/nativetest/raid_encounter_rules_test.cpp:54-65`:
  - keep today's table as the `BetweenPulls` cases;
  - add a `FightLive` table: this one live, nothing engaged, another live, done, done and live, outside an
    instance, unknown id.

## Raid-local gates (same pattern as `MalygosGate`/`VdGate`; each gets `betweenPulls = &BossStateGateBetweenPulls`)

- **Flame Leviathan:** open and live while the boss state is `SPECIAL`. His script sets `SPECIAL` on engage and
  never `IN_PROGRESS` (core `boss_flame_leviathan.cpp:284`; the other states are `NOT_STARTED` at :327 and
  `DONE` at :649).
- **Festergut and Rotface:** open and live while the boss is `IN_PROGRESS` **or** the boss creature, looked up
  by instance guid data, is alive and in combat. Reuse `BossInCombat` (`FestergutCommon.cpp:43`) and its
  Rotface twin (`RotfaceCommon.cpp:153-160`). Their `IN_PROGRESS` comes about 7 s after the pull, once
  Putricide reaches his balcony (core `boss_professor_putricide.cpp:425-450`).
- **Algalon:** the same "or in combat" test. `IN_PROGRESS` comes 14 s after engage on a first pull and 1.5 s on
  a re-pull (core `boss_algalon_the_observer.cpp:531`, `:705-707`). Find him through instance guid data;
  verify the key in `instance_ulduar.cpp`. This also settles the open Tricks-block question
  (`AlgalonDefinition.cpp:181`): the block keeps today's timing.
- **Valithria:** `VdGate` only gains `betweenPulls`.

## Item assignments

`where` predicates must be cheap: a position against a constant, or the bot's own aura, vehicle or flag.
Never a search.

- Build them from constants already in the boss code, or from the boss's spawn row in `acore_world.creature`.
- The radius must contain every spot the scoped items send bots to before the pull. Check this by computing
  the distances, not by estimating.
- A trigger and its hold multiplier share one scope.
- A reset's per-instance part goes to `OnFightEnd`.
- A reset's per-bot part, an undo of something done to that bot, stays a `BetweenPulls` item whose `where`
  is "this bot still carries the change".

| Definition | `BetweenPulls` items (`where`) | `OnFightEnd` | Gate |
|---|---|---|---|
| Uld FlameLeviathan | rows :64, :65, :66 and the tick's seat dealing, :76 (at base camp or seated in a salvaged vehicle) | the tick's out-of-combat clear | Leviathan |
| Uld Ignis / Razorscale | fire resistance rows :57 / :78 (near the boss) | | |
| Uld XT002 | `XT002BurstWindowMultiplier` :98 (in the Scrapyard) | | |
| Uld IronAssembly | reset row :98 (the bot holds spread slots) | the tick's cleanup: `engagedAtMs`, `meltdownRunners`, rez picks, `tankUpAtMs` | |
| Uld Kologarn | nature resistance :44 with hold :59; fall-from-floor :49 (near the boss) | | |
| Uld Auriaya | fall-from-floor :26 (near the boss) | | |
| Uld Hodir | | the tick's `HodirState` reset | |
| Uld Freya | resistance rows :205, :210 with hold :256; Iron Roots :217; Unstable Sun Beam dodge :218 (in the Conservatory) | | |
| Uld Thorim | nature resistance :123 with hold :211; fall-from-floor :143 (near the arena); reset row :157 (the bot's `follow master` was stripped) | the stale-state reset (`ThorimState.cpp:152-232`), including writing `resetDone`, which :157 reads | |
| Uld Mimiron | fire resistance :224 (near his room); reset row :251 (the bot's disperse distance is set) | | |
| Uld Vezax | shadow resistance :47 (near the boss); pet restore row :40 (the bot has a hushed pet) | the work of reset row :32; drop that row | |
| Uld Algalon | row :145, rules :198, :201, tick :209 (the bot is in his room) | the tick's wipe reset (`AlgalonTick.cpp:57-65`) | Algalon |
| ICC Marrowgar | | the `lmStates` reset (`MarrowgarTick.cpp:280-285`) | |
| ICC Deathwhisper | Dark Reckoning row :35 and rule :47 (on the Deathspeaker approach) | | |
| ICC Gunship | cannon near :37, rocket pack setup :41, tick :57 (aboard or at boarding; reuse the "aboard" test in `GunshipTick.cpp:282-299`) | the tick's `wasLive` reset | |
| ICC Saurfang | army rule :57 (in his room: the rule's own clause, `SaurfangCommon.cpp:62`) | the `dbsStates` reset (`SaurfangTick.cpp:207`) | |
| ICC Festergut / Rotface | | the tick resets (`FestergutTick.cpp:213-217`, `RotfaceTick.cpp:241-246`) | Festergut / Rotface |
| ICC Putricide / BloodPrinces / BloodQueen | | the store resets (`PutricideTick.cpp:216-221`, `BloodPrincesTick.cpp:114-119`, `BloodQueenTick.cpp:137-143`) | |
| ICC Svalna | rows :29, :30, :32, :33, rules :35, :37, tick :40 (within the 100 yd `IsSsLive` uses, `SvalnaCommon.cpp:177-184`) | | |
| ICC Valithria | landing row :40 (`LandingPending`) | the `vdStates` reset (`ValithriaTick.cpp:144-149`) | `VdGate` + `betweenPulls` |
| ICC Sindragosa | stand row :89, rules :102, :103, :107, tick :110 (on her platform) | | |
| ICC LichKing | stand row :59, rule :72, tick :82 (on the Frozen Throne) | the wipe resets (`LichKingTick.cpp:456-460`, `:516-520`) | |
| Naxx Thaddius | prepull split row :22 and `ThaddiusPrepullMultiplier` :33 (in his room; they share `LatchedPrimarySide`) | | |

Every other item becomes fight-only. Malygos needs no edit. The resistance rows stay `BetweenPulls` because
`docs/raids/README.md:379-382` documents "when the boss comes into range" as the intended shape.

## Stages

Close each stage per `CLAUDE.local.md`: run `pb-check` on every changed path, then commit.

1. **Framework plumbing and native tests.** `BossStateGateOpen` keeps today's rule, so behaviour doesn't
   change.
2. **Raid-local gates and the table above, per raid (Ulduar, ICC, Naxx).**
   - While the open rule is still wide, the `BetweenPulls` scopes are inert.
   - The resets move to `OnFightEnd` now.
   - The four raid-local gates already go fight-only in this stage, together with their scoped items.
3. **Switch `BossStateGateOpen` to `FightLive`, and apply the docs.** Use `/compact-docs-writer` for these:
   - `docs/raids/README.md`: the encounter definitions section, including the gate paragraph at :59 and
     :64-69, plus `BetweenPulls` and `OnFightEnd`;
   - `docs/engine/raid-mechanics-lessons.md:560-565`;
   - the "Before live" table in `docs/raids/icecrown-citadel/README.md:79-90`;
   - every boss doc that states gate-open-between-pulls behaviour. Find them with a grep for "gate" plus
     "between pulls", "pre-pull" or "trash" under `docs/raids/`. Known ones: `ulduar/freya.md:845`,
     `ulduar/yogg-saron.md:2218-2219`, `ulduar/thorim.md:204`, `ulduar/flame-leviathan.md:221`.

## Verification

- `pb-check` on each stage (strict compile, lint, codestyle, native tests including the new `FightLive`
  cases).
- After stage 3, grep each changed tick for any reset branch still keyed on "not live" or "out of combat".
  Every one must have moved to `OnFightEnd` or sit in a `BetweenPulls` item.
- **On the user's go only** (worldserver rebuild per the `worldserver-rebuild` memory, raid test windows):
  - Ulduar pulls of FL, XT-002, Iron Assembly, Hodir, Freya, Thorim, Mimiron, Vezax and Algalon;
  - ICC pulls of Gunship, Festergut, Rotface, Svalna, Valithria, Sindragosa, the Lich King and the
    Blood-Queen;
  - Thaddius.

  In the traces, check that:
  - staging still happens before the pull (Algalon formation, Thaddius split, cannons manned, fly-in and
    intro stands);
  - resistance auras are up before the pull;
  - state resets after a forced wipe (Thorim, Blood-Queen, Iron Assembly);
  - no boss item fires on trash away from its boss.

  A pmon before/after on a trash segment gives the number for the maintainer; the recorder needs the user's
  explicit go.

## Out of scope

- Porting to the PR branches (#2876 framework, #2877 EoE, #2986 Ulduar re-export, #3064 ToC) and any PR or
  maintainer text: on the user's word.
- ToC (its own stage gate), `UnitGate` and raid-wide definitions, and multipliers registered outside
  definitions (`UlduarBurstWindowMultiplier`, `NaxxBurstWindowMultiplier` and the like).
