# Trial of the Crusader (map 649)

Strategy key **`trialofthecrusader`**, one strategy for all five encounters. Cross-raid conventions
are in [../README.md](../README.md). Mechanics source:
`src/server/scripts/Northrend/CrusadersColiseum/TrialOfTheCrusader/`.

**`wotlk-toc` is Trial of the *Champion*** (the 5-man dungeon, map 650), **not the raid.**

| Boss | Doc | Code stems | Trace slug | Note-key prefix |
|---|---|---|---|---|
| Northrend Beasts | [northrend-beasts.md](northrend-beasts.md) | `Gormok`, `Jormungars`, `Icehowl`, `NorthrendBeasts` | `northrend-beasts` | `nb.` |
| Lord Jaraxxus | [lord-jaraxxus.md](lord-jaraxxus.md) | `Jaraxxus` | `lord-jaraxxus` | `jaraxxus.` |
| Faction Champions | [faction-champions.md](faction-champions.md) | `FactionChampions`, `FactionChampionsDefence`, `FactionChampionsBall` | `faction-champions` | `fc.` |
| Twin Val'kyr | [twin-valkyr.md](twin-valkyr.md) | `TwinValkyr` | `val-kyr-twins` | `tv.` |
| Anub'arak | [anubarak.md](anubarak.md) | `Anubarak` | `anub-arak` | `anub.` |

Raid-wide notes use `toc.`.

## Instance script

`instance_trial_of_the_crusader.cpp` keeps boss state since core #28117 (`SetBossNumber(5)`: Beasts
0, Jaraxxus 1, Faction Champions 2, Twins 3, Anub'arak 4), so RaidObs closes a ToC trace on boss
state like any other raid's ([observability.md](../../systems/observability.md#lifecycle)). The module
reads three things:

- **Stage**, `GetData(TYPE_INSTANCE_PROGRESS = 1)`. A wipe never lowers it.

  | Stage | State | Encounter |
  |---|---|---|
  | 0 | before the intro | Beasts |
  | 1 | intro done | Beasts |
  | 2 | Beasts dead, Fizzlebang intro (Jaraxxus not attackable) | Jaraxxus |
  | 3 | Jaraxxus released; after a wipe he respawns at the centre chained, unattackable and passive till Barrett's gossip | Jaraxxus |
  | 4 | Jaraxxus dead | Faction Champions |
  | 6 | champions dead | Twin Val'kyr |
  | 8 | twins dead, Lich King scene | none |
  | 9 | floor broken, Anub'arak spawned | Anub'arak |
  | 10 | done | none |

- **`IsEncounterInProgress()`**, `InstanceScript`'s own: true while any boss state is `IN_PROGRESS`.
  It goes true before most pulls: from the end of the Beasts intro (stage 1) through every walk-in
  until the last beast dies, at the champions' release, 3.25 s before the twins turn aggressive.
  Jaraxxus and Anub'arak set it on engage. An evade (`TYPE_FAILED`) or an all-dead cleanup sets every
  `IN_PROGRESS` boss to `FAIL` (RaidObs closes the trace `wipe`).
- **`GetGuidData`** reads the script's object-data registry, `TrialOfTheCrusaderObjectData` (implicit
  values, mirrored as `TOC_DATA_*`; recheck them when the core adds an entry): Gormok 5, Dreadscale
  6, Acidmaw 7, Icehowl 8, Jaraxxus 10, Fjola 11, Eydis 12, Anub'arak 14 (also while submerged).
  Champions only by entry. A guid empties once its creature leaves the world, a despawned corpse
  included. Resolve with
  `map->GetCreature(GetGuidData(type))`. A guid resolves map-wide, so an "encounter running" test also
  needs the unit in combat ([pitfalls.md](../../engine/pitfalls.md)).

## Arena floor

Every encounter before Anub'arak stands on gameobject 195527 (Argent Coliseum Floor, display 9059
`Coliseum_Intact_Floor.wmo`, destroyed for Anub'arak). The static mesh and vmaps have nothing there
(unplaced, rings read only the stands, Z 417-458), so **navprobe reads the arena only placed**:
`--gameobject 9059,563.535,177.309,398.572,1.5708`, plus the shut gates 195647-195649 from their
`gameobject` rows. Placed, the floor settles at 393.9-394.75 out to 44 yd from `ARENA_CENTER` and
395.21 on the rim past that, and reaches 46 yd toward the main gate (+y), 48-52 yd within 30° of it
and 54-60 yd elsewhere, each point in sight of the centre. Live, the object's collision gives Z, so
`FindNearestPositionClearOfHazards` and `MoveTo` work: a move takes `PathGenerator`'s player
shortcut (`PATHFIND_NORMAL|PATHFIND_NOT_USING_PATH`, a straight line), and
`CheckCollisionAndGetValidCoords` clips a point at the wall with the static LOS ray.

## Spell ids by difficulty

ToC's remaps live only in the client DBC
(`modules/mod-spell-tweaks/data/dbc-reference/spelldifficulty.reference.csv`), not in
`acore_world.spelldifficulty_dbc`; the core merges both. The `Spell` constructor remaps every cast
to the map's difficulty, so auras, current spells and stack counts carry the difficulty's id while
the script names the 10N one. Read one through `sSpellMgr->GetSpellIdForDifficulty(SPELL_X, unit)`
(any unit on the map) or list all four.

| Spell | 10N | 25N | 10H | 25H | Notes |
|---|---|---|---|---|---|
| Impale (Gormok) | 66331 | 67477 | 67478 | 67479 | stacking bleed on the tank |
| Sweep | 66794 | 67644 | 67645 | 67646 | worm cast, 1.5 s, 15 yd knockback |
| Paralytic Toxin | 66823 | 67618 | 67619 | 67620 | player debuff |
| Massive Crash | 66683 | 67660 | 67661 | 67662 | |
| Frothing Rage | 66759 | 67657 | 67658 | 67659 | on Icehowl |
| Arctic Breath | 66689 | 67650 | 67651 | 67652 | `spell_cone` row on 10N only |
| Fel Fireball | 66532 | 66963 | 66964 | 66965 | 2.5 s cast |
| Incinerate Flesh | 66237 | 67049 | 67050 | 67051 | heal absorb |
| Nether Power | 66228 | 67106 | 67107 | 67108 | on Jaraxxus |
| Legion Flame | 66197 | 68123 | 68124 | 68125 | |
| Light Essence | 65686 | 67222 | 67223 | 67224 | |
| Dark Essence | 65684 | 67176 | 67177 | 67178 | |
| Light Vortex | 66046 | 67206 | 67207 | 67208 | Fjola, 8 s cast |
| Dark Vortex | 66058 | 67182 | 67183 | 67184 | Eydis, 8 s cast |
| Touch of Light | 65950 | 67296 | 67297 | 67298 | heroic only, so 67297/67298 |
| Touch of Darkness | 66001 | 67281 | 67282 | 67283 | heroic only, so 67282/67283 |
| Twin's Pact | 65876 | 67306 | 67307 | 67308 | Fjola, 15 s cast |
| Twin's Pact | 65875 | 67303 | 67304 | 67305 | Eydis |
| Penetrating Cold | 66013 | 67700 | 68509 | 68510 | |
| Impale (spike) | 65919 | 67858 | 67859 | 67860 | |
| Leeching Swarm | 66118 | 67630 | 68646 | 68647 | on players only, see [anubarak.md](anubarak.md) |
| Permafrost | 66193 | 67855 | 67856 | 67857 | never on a sphere, see [anubarak.md](anubarak.md) |

No row, one id everywhere: Burning Bile 66869, Pursued by Anub'arak (Mark) 67574, Submerge 65981,
Frost Sphere 67539, Freezing Slash 66012.

Nodes keyed on these, each live on a difficulty only through the remap or all four ids:

| Node | Keys on |
|---|---|
| `gormok tank swap needed` | Impale stacks |
| `northrend worms misplaced` | Paralytic Toxin, Burning Bile, Sweep cast, Spew cone |
| `icehowl frothing rage` | Frothing Rage |
| `icehowl breath spread` | the remapped Arctic Breath's cone width |
| `jaraxxus incinerate flesh on raid` | Incinerate Flesh |
| `jaraxxus fel fireball interruptible` | Fel Fireball cast |
| `jaraxxus nether power active` | Nether Power |
| `jaraxxus legion flame nearby` | Legion Flame |
| `twin valkyr needs camp essence`, `… vortex requires essence`, `… camp stand` | essences, Vortex casts |
| `twin valkyr vortex defensive` | Vortex casts |
| `twin valkyr pact interrupt duty` | Twin's Pact cast |
| `anubarak dps target` | Permafrost on the burrower |
| `anubarak penetrating cold on raid` | Penetrating Cold |
| Anub'arak burst row | Leeching Swarm, lust only in phase 3, latched per instance; heroic holds the rest from 40% |

## Code layout

`src/Ai/Raid/ToC/` has a folder per encounter holding its stems' files
([shape](../README.md#boss-folder-shape)): `NorthrendBeasts/` holds `Gormok/`, `Jormungars/` and
`Icehowl/` too, the `NorthrendBeasts` stem what the three share (its definition their rules);
`FactionChampions/` holds `FactionChampionsDefence/` and `FactionChampionsBall/`; `RaidWide/` the
raid-wide stems; `Shared/` what
several encounters use. A definition takes gate `ToCGate`, its encounter's `ToCEncounter` id and
trace slug: Gormok, Jormungars and Icehowl share the Beasts', the Faction Champions `Defence` and
`Ball` stems the champions'. The raid-wide stems `Staging`, `ResistAura` ([below](#pre-pull-staging))
and `Opener` ([below](#opener-hold)) belong to no encounter: their triggers carry their own window,
and their definitions take `ToCRaidWideGate` (always open, never live), id `ToCEncounter::None` and
no trace name.

**Seams.** A boss gains a node, multiplier or rule in its stem's definition only:

- rows first, then `e.Multiplier`/`e.LiveMultiplier`, then rules, since a trace credits the first
  rule or multiplier that zeroes an action. A `RaidRowBuilder` row
  ([row helpers](../README.md#row-helpers)) gives its trigger and action their names, a row class of
  its own carries its `Name`;
- a multiplier's families must cover every action it can zero (`Family::AnyAction` for a filter by
  name or on a plain `Action`);
- burst row: the `NorthrendBeasts`, `FactionChampions`, `TwinValkyr` and `Anubarak` stems answer
  `ToC<Stem>BurstWindow` with a `RaidBurstWindow`, and `ToCLiveBurstWindow`
  (`Shared/ToCSharedMultipliers.{h,cpp}`) picks the live encounter's, the default (all allowed) for
  Jaraxxus.
  `RaidBurstWindowMultiplier` (`src/Ai/Raid/RaidBurstWindow.{h,cpp}`, named `toc burst window`)
  applies that row to in-combat `IsDpsCooldownAction` cooldowns: `allowLust` to
  Bloodlust/Heroism, `allowAll` to the rest.
  Every row ANDs with the shared tank-held-boss gate.

The root only dispatches: `ToCEncounterDefinitions()` (`ToCDefinitions.h`) lists every
definition, and `ToCRaidStrategy.cpp` and both root contexts walk it. The chain request's node rides
the chat command's `pull` trigger, which no row can register, so the strategy adds it after the list
and the action context registers its action. The four registration sites name only the root classes.
**List order is behaviour**: equal relevances pop in insertion order.

**Encounter gate** (`Shared/ToCEncounterGate.{h,cpp}`), read from the instance script once per
instance per ms. Off map 649 the gate is open (ungated beats dead) and nothing is live. `ToCGate`
adapts both to an `EncounterGate` (id `static_cast<uint32>(ToCEncounter::X)`).

- **Open** (`ToCEncounterGateOpen`, gates triggers and Definition rules): the stage's encounter is
  this one, pulled or not, so pre-pull prep (an essence before the twins) runs. Beasts at stage 2
  and Jaraxxus at stage 4 also stay open until the next encounter is live: the kill moves the stage
  while adds can live on (snobolds riding players when Gormok dies last; Jaraxxus's Mistresses and
  Infernals despawn with him), and each trigger tests its own units.
- **Live** (`ToCEncounterIsLive`, `ToCLiveEncounter`, gates multipliers and burst rows): also
  `IsEncounterInProgress()` and one of its units alive and in combat, which keeps walk-ins, the
  Fizzlebang intro and the Lich King scene closed. Icehowl, Jaraxxus and the champions are found by
  entry within 200 yd of the bot, since the arena reaches about 80 yd from `ARENA_CENTER` (gate 77,
  stands 64).
- Encounter trigger and action names lead with `gormok`, `northrend worms`, `icehowl`, `jaraxxus`,
  `faction champions`, `twin valkyr` or `anubarak`: RaidObs coverage files nodes by it, and the beast
  move guards (`ToCEncounterOfName`) let a beast's own movers through. Raid-wide names take none. No
  prefix is a prefix of another, so the first match wins.
- A gated row trigger firing while live calls `RaidObs::NamePull` with its definition's trace slug. The
  engage hook names every ToC trace first, so this only renames one it left under the map name.
- Not `BossStateGate`, though core #28117 gave ToC boss states: the core marks a boss `IN_PROGRESS`
  through the walk-ins and the champions' release, and Jaraxxus's adds outlive his `DONE`.

**Constraints.**

- pblint reads a `creators["..."]` key only after a one-line `class X : public NamedObjectContext<…>`
  in the same file, so a stem context keeps its constructor inline in its header. A trigger's
  `: Trigger(botAI, "name")` stays on one line for the same reason.
- `src/Ai/Dungeon/TOC/TOC*` (Trial of the Champion) would collide case-insensitively with raid `ToC*`
  names, which breaks the Windows and macOS builds. Hence every raid root file is `ToCRaid*`
  (`ToCRaidStrategy.{h,cpp}`, `ToCRaid{Action,Trigger}Context.h`). A new file needs a name no dungeon
  file has, ignoring case.
- `Shared/ToCData.h` holds only raid-wide values: map id, `ARENA_CENTER`, the `ToCNpcs` and `SPELL_*`
  mirrors. A new boss-specific id goes in its boss folder. Spell constants are plain
  `inline constexpr uint32 SPELL_*`; remap one as
  `sSpellMgr->GetSpellIdForDifficulty(SPELL_X, unit)` at the call, never inside a new wrapper:
  pblint's remap check reads that bare identifier, so it warns falsely on constants that only pass
  through `ToCAura` or the Twin Val'kyr's `KITS`.
- Shared bases (`Shared/ToCSharedActions.h`): `ToCMainTankHoldAction::DragBossToAnchor` backs the
  tank 5 yd at a time (`TOC_DRAG_STEP`) toward an anchor while it tanks the boss and stands more than
  12 yd (`TOC_DRAG_DONE`) from it;
  the boss follows, so it settles up to melee reach past that, possibly on a hazard. Where the spot
  matters, measure arrival on the boss (Anub'arak's pre-submerge drag). `ToCTankAction` derives from
  it and hands its moves and attacks to one function, a tank row's whole decision.
- Raid-wide helpers in `src/Ai/Raid/` ([below](#targeting-is-direct-no-raid-icons)):
  - `RaidDirectTargeting`: `RaidDirectAttackAction` is the base of every resolver action,
    `GetRaidHumanSkull` reads the human skull, `RaidPetOffPick` is the resolver triggers' pet clause,
    `RaidRestoreLegacyRti` resets old `rti` tags.
  - `RaidCombatHelpers`: `IsRaidDpsBot` (not a tank by role or spec, not a healer) is the role every
    DPS resolver and its rule test; also `IsRaidAreaDamage` and `CastRaidThroughputHeal`.
  - `Shared/ToCSharedHelpers.h` aliases `IsToCDpsBot`, `GetToCHumanSkull` and `ToCPetOffPick` to the
    raid-wide names, and holds `IsToCTank` (by role or spec), `ToCFighters` (the living raiders, a
    groupless bot alone), `ToCAura` (remapped by difficulty), `ToCCanPayFor` and
    `PressToCDefensive`. `ToCFactVeto` (`Shared/ToCSharedMultipliers.h`) is a veto that tests each
    action object once.
  - `RaidDefensive`, `RaidOpener` and `RaidResistAura` take map 649 and their `toc.` keys from ToC
    configs: `TOC_DEFENSIVE_SCOPE` (`Shared/ToCData.cpp`), `TOC_OPENER` (plus the live encounter's
    bosses, `RaidWide/ToCOpenerHelpers.h`), `TOC_RESIST_AURA` (plus the wanted schools and whether fire
    wants Aura Mastery, `RaidWide/ToCResistAuraHelpers.h`). The `Opener` and `ResistAura` stems hold
    only that config and the rows that build the raid-wide classes under ToC's names.
- **Group walks** a trigger or multiplier reaches run in the encounter's tick, once per bot tick
  (`RaidTickViews`), or once per instance, group and ms through `ToCGroupMemo`
  (`Shared/ToCSharedHelpers.h`), for upstream's O(1) trigger rule: guids only, keyed by the unit the
  answer depends on (boss, kill target), a groupless bot's answer kept to itself. A member's change
  between two bots' ticks in one ms shows a tick later. A fill never reads its own memo: the refresh
  rebuilds the answer in place.
- `IsBotInFrontalCone` and `CastClassTaunt` live in `src/Util/EncounterHelpers.{h,cpp}`; ToC keeps no
  copies.

## Targeting is direct, no raid icons

Every encounter picks each bot's target in code and attacks it ([ignis.md](../ulduar/ignis.md)).
Bots place no raid icon.

- **Resolver.** One function per encounter returns the bot's pick, or null outside its window or
  role, and notes it through `RaidObs::NoteDerived` (change-only, per bot). Its trigger fires while
  the pick exists and isn't `current target`, or the pet is off it (`RaidPetOffPick`); its action
  derives from `RaidDirectAttackAction` and calls `AttackDirect(pick)`.
- **Rule.** The encounter's DPS `OwnTargeting` predicate is `resolver(botAI) != nullptr`, so rule
  and resolver cover the same window by construction. This breaks the raid-wide
  [whole fight](../README.md#targeting-the-whole-fight) rule on purpose: no ToC resolver ends in a
  terminal fallback, so a wider rule would leave a bot with no target source. Where the resolver
  has nothing, `dps assist` takes over: Anub'arak's phase 2 with no scarab within 30 yd, and the
  1.5 s between the two worms' submerges.
- **Settling and pets.** `AttackDirect` commands the pet on every call, since no generic strategy
  wires `pet attack`, then returns false once the bot is on the pick so lower nodes run. The
  trigger's pet clause sends back a resummoned, revived or drawn-off pet at no tick's cost.
- **Pre-pull.** Every resolver branch needs an in-combat unit: `Attack()` has no out-of-combat guard
  and reaches 100 yd ([kologarn.md](../ulduar/kologarn.md)).
- **Human skull.** Each resolver's first branch is `GetRaidHumanSkull`: the group skull on a unit of
  the encounter that is alive, in combat, selectable and attackable by the bot: a player's, unless a
  bot runs `mark rti`. `attack rti target` is wired into no generic strategy, so without this read a
  player's mark does nothing.
- **CC.** `rti cc` is the generic class CC pipeline's only input
  (`RtiCcTrigger`, `RtiTriggers.cpp:25-36`; `CcTargetValue.cpp:29`) and never drives DPS target
  choice; Faction Champions zeroes that pipeline while live and casts its own CC duty.
- **Legacy `rti`.** `rti` is saved per bot, so the strategy's first `OnTick` on map 649 resets the
  tags older builds set (`cross`, `square`, `triangle`, `diamond`) to `skull`
  (`RaidRestoreLegacyRti`). Once per strategy object, so a player's later `rti` order sticks until
  the strategy is rebuilt.
- **No icon clear at a pull.** Group icons live in memory only (`Group::SetTargetIcon` never writes
  the DB), so no icon from an older build survives a restart, and a clear could only remove a
  player's marks.

## Pre-pull staging

Where each boss turns hostile (`trial_of_the_crusader.h` `Locs[]`, `FactionChampionLoc[]`;
`instance_trial_of_the_crusader.cpp`):

| Arrival | Release point | Engage |
|---|---|---|
| Gormok | `Locs[1]` (563.9, 178.4), the gate front | forced: `AttackStart(SelectNearestTarget(200))` 11.35 s after his summon, 49.65 s from the first gossip, 24.15 s on a retry |
| Dreadscale (mobile), Acidmaw (stationary) | `Locs[2]` (575.7, 171.5), `Locs[3]` (549.9, 171.5) | forced, 14.8 s after Gormok dies; heroic on the 150 s timer |
| Icehowl | `Locs[1]` | forced, 11.3 s after the second worm dies |
| Jaraxxus | (563.7, 129.6), 10 yd south of `Locs[4]` | forced, 71.8 s from the gossip. A wipe respawns him on `Locs[4]` chained and unattackable; the retry gossip frees him with a forced attack at once |
| Faction Champions | `FactionChampionLoc[10..19]`, x 520-536 for an Alliance raid, mirrored about `Locs[4]` x for Horde | proximity, from 4 s after the jump; the first engaged pulls all (`TYPE_FACTION_CHAMPIONS_START`) |
| Twins | Fjola `Locs[9]` (585.5, 170), Eydis `Locs[10]` (545.5, 170), 6 yd up | proximity, from 25.5 s after the gossip |
| Anub'arak | `Locs[17]` (785.9, 133.4) | attackable 7 s after his chamber areatrigger 5475 (a client's or a bot's, [anubarak.md](anubarak.md)), at once after a wipe, then proximity |

- **Forced** is `StartAttack`'s `SelectNearestTarget(200)`, which picks any attackable unit, totems
  and pets too, and isn't the nearest ([pitfalls.md](../../engine/pitfalls.md)): grid order decides
  among everyone within the tank's distance + the boss's reach + their own. In the 2026-10-15/16
  traces each boss turned hostile within 1-3 yd of its point, the raid waited 37-70 yd off, and
  Gormok, Dreadscale and Icehowl opened on non-tanks, Icehowl twice on a Stoneskin Totem.
- **Proximity** is `Creature::GetAggroRange`: `detection_range` 20 plus the level gap, so 23 yd from
  83 against 80 and 20 from the level-80 champions, 3D centre to centre.
- **Barrett** is summoned per stage (core #28136) at (559.2, 90.6): 34816 Beasts, 35909 heroic
  Beasts, 35035 Jaraxxus, 35766 champions, 35770 twins, 35771 Anub'arak. "We are ready!" drops
  `UNIT_NPC_FLAG_GOSSIP`, walks him out and despawns him. The next comes at the done scene (9 s
  after the Beasts, 50.5 s after Jaraxxus, 2.5 s after the champions and twins) and on a wipe's
  `InstanceCleanup`. So no Barrett gossip spans the encounter, walk-ins included, and the gap after
  a kill.
- **Floor**: players stood up to y 187.6 by the main gate (GO 195647, y 198.7) and 49-60 yd out on
  every other bearing. Anub'arak's room is navprobe-clean with `--nav 0x09` at 22 and 30 yd round
  `ANUBARAK_ROOM_CENTER` and at its tank side points.
- Players drop combat 1-3 s after a beast dies (a drink lands 1.6 s after the worms in a 2026-10-17
  25N trace), so the worms leave about 13 s to stage and Icehowl about 9. A live Slime Pool keeps
  `IsInCombat` up far longer ([pitfalls.md](../../engine/pitfalls.md)).

**Window** (`RaidWide/ToCStagingHelpers`, read once per instance per ms), with nothing live:

- Opens at the gossip, not before, so bots stay with the player while they buff, eat or talk: no
  Barrett gossip after one was seen at this stage. The latch keeps the gap after a kill closed until
  the next stage's Barrett shows. He is searched for within 250 yd (he stands ~50 yd from the centre), a lost one at once, else every 500 ms, so a gossip
  picked as he spawns is still seen.
- Stage 3 (a Jaraxxus retry) opens during the gossip too, since it frees him at once. Stage 9 opens
  with no Barrett test.
- The next beast by guid slot, newest first, since a slot empties once its corpse despawns (Gormok's
  after 30 s, a worm's 10 s) and each next beast shows up before that: Icehowl (8) while his slot
  resolves, else the worms (6, 7), alive ones meaning worms and none Icehowl, else Gormok (5), alive
  meaning Gormok and dead the worms; all empty means Gormok. A wipe despawns them all.
- Per bot: alive, fighting nothing it could attack (no unsuppressed PvP ref, no PvE ref to a live
  unit neither `NOT_SELECTABLE` nor `NON_ATTACKABLE`), and in the arrival's room (the arena: within
  80 yd 2D of `ARENA_CENTER`, z > 380; Anub'arak's: x > 661.6, z < 200) with its master, else the
  group leader, so a leader who walks out releases it (Naxx Thaddius). Combat ends it, so the engage releases
  everyone and a leftover snobold beats a stand. Plain `IsInCombat` lost the Icehowl stands on 25H
  (2026-10-29): a pool from the worms outlived them, its combat spread through the raid's heals, 9
  bots never got a stand and `follow` took them to the player, the tank among them, and Icehowl
  opened on a healer and killed it.

**Stands**, dealt per instance on an arrival change and every second, so a dead or new bot settles
within one. Bots only, by guid: duty stands first, then healers (`IsHeal`), ranged (`IsRangedDps`)
and melee (the rest, off-duty tanks included), each role taking the least taken slot first in its own
order, so an overflow doubles up. Arena slots past 44 yd of the centre are dropped. A stand that moves
over 0.5 yd drops the park and is floor-checked once with `ValidateFloorPoint`, kept if it lands
within 3 yd, else the raw stand; park within 1 yd, walk back past 2.5.

- **Forced arrivals**: the duty tank 3 yd from the release point; every other non-tank stand past the
  release clearance, `ReleaseClearance(reach)` = 3 + 5 + boss reach + 1.5 + 0.5. The 5 covers a 1 yd
  park either side and a pet 3 yd off its owner, the 0.5 the 3D gap (`static_assert`ed). Clearances:
  Gormok 20.5, Dreadscale 22 (released mobile), Acidmaw 15 (stationary), Icehowl 24, Jaraxxus 15.
  A tank inside one (Gormok's swap, Jaraxxus's add tanks) may take the pull, which Beasts pass 1
  keeps. 2026-11-09 25H, on 8 / 9 yd stands: Gormok skipped his tank and one-shot a melee, Jaraxxus
  opened on an add tank. Beasts duties come from the Beasts roster
  ([northrend-beasts.md](northrend-beasts.md#stage-model-and-tank-duties)), as pass 2 deals them with
  nothing engaged. Melee walk 7-14 yd in after the release, inside the [opener hold](#opener-hold).
  - Gormok: roster[0] `tank` toward the centre, roster[1] `swap` 9 yd out; melee 20.5 yd out 80° off
    the line to the centre (90° sits on the floor's edge); casters on 25/33/40 yd arcs 25-80° off it:
    out of Stomp (clearance 24), off the drag.
  - Worms: roster[0] `mobile` 3 yd east of Dreadscale, so his Spew faces away from the raid,
    roster[1] `stationary` 3 yd west of Acidmaw; melee 22 yd from Dreadscale 54° and 90° south of his
    line to Acidmaw (22 and 34 from her; north lands past the floor); casters on a 10.5 yd lattice
    19+ yd from Acidmaw (Sweep), 22.3-36 from Dreadscale and off his Spew cone, 10 slots on 25-man, 8
    on 10N; healers by the farther tank stand, ranged by Dreadscale.
  - Icehowl: roster[0] `tank` 3 yd toward the gate, so the raid stands behind him (guide: the tank's
    back to a wall); melee 24, ranged 26.5 (in their spread band), healers 29 yd on the breath
    bearings, 7 / 9 / 9 slots on 25-man. Melee and healers walk into their bands after the release,
    8.5 s before Ferocious Butt.
  - Jaraxxus, on his intro spot (stage 2) or on him (the stage 3 retry): the `IsMainTank` bot `tank`
    3 yd north, assist tanks 0 and 1 (`addtank0`/`addtank1`) 8 yd to his sides, melee 15 yd south,
    healers and ranged on a 3 yd lattice 21 yd north (edge 15), the no-spread stack. A human main
    tank gets no stand, and no bot takes it.
- **Proximity arrivals**: nobody inside 28 yd (23 + 5) of a boss or landing slot, so the pull stays
  with the player. One `PROXIMITY_AGGRO` serves all, so the level-80 champions' stands keep 3 yd
  more than their 20 yd needs.
  - Champions: bot tanks (`tank`, forced) on the line from the landing centroid to `ARENA_CENTER`,
    at the first 0.5 yd step 25.5+ yd (23 + the 2.5 yd unpark) from every slot, extras 3 yd to
    alternate sides; non-tank DK bots knowing Death Grip (`grip`) 54 yd out on it, the grip chain's
    post; the rest on a 10 yd lattice 28+ yd from all ten slots and 3+ yd farther from each than the
    nearest tank stand, 44 slots. Healers and ranged take slots off the grip lane (10 yd either side of the line from the
    landing centroid out to the player's post, 78 yd) first: healers nearest a point 12 yd past the
    first tank stand (any human's absent, the stand a bot tank would take), so tanks and melee are in
    heal reach at the pull (23-28 yd); ranged farthest from the slots; melee nearest. So the first
    engage's nearest pick is a tank. A warlock parked here casts Demonic Circle: Summon
    ([faction-champions.md](faction-champions.md), Escapes). 25H 2026-10-23 evening, farthest-first:
    healers 40-53 yd behind the tanks walked 25-31 yd at the pull, and the gripped healer landed
    among them.
  - Twins: every bot on its job's stand, `GetTwinCampStand`
    ([twin-valkyr.md](twin-valkyr.md#strategy)): the Dark camp's, 38+ yd from both twins, and the
    soakers' by Light 1, 46.7+. None until the twins and
    their portals appear (16 s after the gossip), so bots follow the player through the speech; a
    bot due an essence walk gets no stand until it has it.
  - Anub'arak, from `GetAnubarakPrepullTanks` (bots before humans, a human on the side point he
    stands at): `pickup` (the main tank, else the first bot side tank) on `GetAnubarakPickupStand`,
    `side0`/`side1` on the side points; melee 8 yd west of
    `ANUBARAK_ROOM_CENTER`, casters on 22 and 30 yd rings west of it, all 40.9+ yd from him. Each tank
    stand steps toward the centre to `PROXIMITY_TANK_CLEARANCE` (23 + 2.5) off him: only heroic's move.

**Hold.** `toc staging stand` → `toc move to staging stand` (`ACTION_RAID`) walks at
`MOVEMENT_NORMAL`, latched, never attacks, and returns false once parked, so lower nodes buff and
heal. The park latch moves in the strategy's `OnTick` (`UpdateToCStagingPark`), before the trigger
reads it, never inside `IsActive`. Rules (`ToCStagingDefinition.cpp`):

- `toc staging hold` zeroes follow, formation, set behind, tank face, rear flank, move random,
  `return` and `return to stay position` (a player's `stay` too), and tank and dps assist: out of
  combat they pull on a skull, and Anub'arak turns attackable before the pull.
- `toc staging rest guard` blocks food and drink while walking or on a forced arrival's duty stand
  (eating blinds 12-18 s). A parked bot elsewhere may eat and drink: a player-pulled wait has no time
  limit.
- `toc staging tank form guard` blocks `caster form` for tanks: a druid tank drops bear form out of
  combat and nothing shifts it back.
- `toc staging ritual guard` blocks `ritual of souls`, `join ritual of souls` and `use soulwell`.
  The hold's walk waits out a helper's movement lock
  ([pitfalls.md](../../engine/pitfalls.md#movement-that-silently-no-ops)), so the helper reached the
  portal and was then walked back, which breaks the channel the ritual needs
  (`GameObject::CheckRitualList`): no ritual completed, helpers took turns walking all settle, and
  on 25H 2026-11-25 a side tank's walk pulled Anub'arak. A human warlock's portal gets no bot helper
  either.

**Resistance.** Fire, Frost and Shadow Resistance Aura rank 5 (48947, 48945, 48943) and Aspect of the
Wild rank 4 (49071, nature) are `APPLY_AREA_AURA_RAID` + `MOD_RESISTANCE_EXCLUSIVE` 130: one holder
per school covers the raid. A spell of several schools resists by the lowest
(`Unit::GetResistance(SpellSchoolMask)`), so Fel Lightning (fire + nature) needs both. 130 against
a level 83 caster averages 20%, against the level-80 champions 25% (`GetEffectiveResistChance`).

| Encounter | Magic damage by school |
|---|---|
| Gormok | fire: Fire Bomb |
| Worms | Dreadscale all fire (Fire Spit, Molten Spew, Burning Bite, Spray, Bile); Acidmaw all nature |
| Icehowl | frost: Arctic Breath |
| Jaraxxus | fire: Fel Fireball, Legion Flame, Incinerate Flesh, Burning Inferno, Fel Inferno; fire + nature: Fel Lightning; shadow: Mistress' Kiss |
| Faction Champions | mostly physical; magic spread over arcane, frost, shadow, fire (Hunter, Warlock, Enhancement) and nature |
| Twins | Light fire, Dark shadow |
| Anub'arak | frost: Penetrating Cold, Freezing Slash (physical + frost); nature: Leeching Swarm, scarab Acid-Drenched Mandibles; heroic shadow: Shadow Strike |

Sanctified and Swift Retribution work under any of the paladin's auras
(`spell_pal_sanctified_retribution_effect`); Improved Devotion and Improved Concentration only under
their own.

The `ResistAura` stem picks:

- **Schools**: Gormok fire; worms fire + nature; Icehowl frost; Jaraxxus fire + nature; champions
  fire; Twins fire, then shadow (the raid starts Dark and takes Light's fire); Anub'arak frost, plus
  nature in phases 2 and 3 (scarab Mandibles, then Leeching Swarm; a 2026-10-26 main tank died at
  24.9k Mandible ticks). The live encounter's set (Beasts by stage mask, unioned in a heroic overlap;
  an empty mask keeps the last set, since the mask can trail the gate's own Icehowl search for a
  moment and an empty set would drop every holder), else the staged arrival's, else none, so
  paladins go back to their own aura between pulls.
- **Paladins**: one bot holder per school, fire, frost, shadow in that order, re-elected every second
  and at once when the set changes. A school a human paladin holds on himself is skipped. Holders
  that still qualify are kept first; each empty school then takes the lowest of: own aura strategy
  already that school, another unelected paladin on the same aura strategy (so the raid keeps
  Devotion), cost (resistance or `bspeed` 0, `baoe` or none 1, `bcast` 2, `barmor` 3), guid. On
  Jaraxxus and the Twins fire goes first to a paladin who knows Aura Mastery, heroic Anub'arak's phase
  3 frost (`frostWantsMastery`). A kept holder gives way, mid-fight too, to a free paladin who knows the
  school and ranks strictly lower on that order less the guid, Aura Mastery first when wanted: only
  toward the cheaper aura, so the two never swap back (2026-11-04 CF's wipe handed frost to side tank
  Bulwark, kept all of CG and CH to phase 3 instead of Devotion). A school that stops wanting
  Aura Mastery drops its kept holder once, so frost goes back to the cheaper aura (a Retribution
  paladin over Concentration) instead of carrying into the next pull.
- **Hunter**: Aspect of the Wild for `GetNatureResistanceHunter` while nature is wanted; it hands the
  duty on by mana, through Viper. In 2026-10-22 traces it held the aura on the worms, Jaraxxus and
  Anub'arak only (nature 7%, 45% with Fel Lightning, 58% of damage taken).
- `toc resistance aura` → `toc raise resistance aura` (`ACTION_RAID + 1`, above the staging walk,
  which holds the tick while in flight; the aura is instant) casts through `DoSpecificAction`,
  outside the queue, never `ChangeStrategy`: `toc resistance aura hold` zeroes all eight paladin aura
  nodes on the holder, the resistance auras too since the raise casts outside the queue (the aura
  slot is exclusive, so the paladin's own buff strategy would trade it back on the next GCD), and
  `toc nature aspect hold` the hunter's other six aspects, every one since a vetoed node still
  pushes its alternatives (the buff chain runs Dragonhawk, Hawk, Monkey). A paladin's own aura is
  read by its application
  ([pitfalls.md](../../engine/pitfalls.md#detection-that-never-fires)).

**Known gaps.**

- Totems and pets left near a release point aren't moved, and a forced attack takes them too.
- Humans hold no stand. One inside a release clearance can take the forced attack.
- The champions' first engage (`instance_trial_of_the_crusader.cpp` 298) and the second twin
  (`boss_twin_valkyr.cpp` 225) use the same search: `CHAMPION_TANK_LEAD` 3 is under a champion's
  2.25 + 1.5 plus park slack (6.075 for Narrhok and Broln). 2026-11 champion pulls opened on a tank.
- A stand is floor-checked from wherever its bot stands when dealt: one landing more than 3 yd off
  falls back to the raw stand.
- A heroic raid out of its 50 attempts keeps the window open: no Barrett comes back.
- Shaman resistance totems don't count toward a school; Aura Mastery is called only as a Jaraxxus
  cover and on heroic Anub'arak's Penetrating Cold; with no hunter at or
  above 30% mana the one wearing Aspect of the Wild stays pinned in it and loses Viper
  (`GetNatureResistanceHunter`'s last fallback).
- A holder already covered by another paladin's aura of its school fires its trigger every tick
  without casting (the class action reads that aura by name) and keeps its own aura meanwhile.

## Opener hold

Every encounter but the champions: a DPS bot holds its damage on a boss (Gormok, Acidmaw,
Dreadscale, Icehowl, Jaraxxus, Fjola, Eydis, Anub'arak) until a group tank has been its victim for
2 s straight, or 5 s after it came into combat (`RaidOpener`, bosses from `ToCOpenerBosses`). Once a
boss is free it stays free until it leaves combat.

- `toc opener hold` zeroes spells and attacks on a held boss and area damage within 30 yd of one.
  The first pick of the boss goes through, so melee walk in; `toc opener stop swing` ends the swing
  that pick started, and a repeat pick stays zeroed. It sits at `ACTION_RAID + 2`, above the
  resistance aura, since the swing lands on the next attack timer, not the next GCD.
- A hunter or rogue whose Misdirection (34477, 35079) or Tricks of the Trade (57934, 59628) is
  running is free. `toc opener redirect` casts it on the tank holding the boss.
- Pets aren't held. Probe `toc.opener` per DPS bot (`hold`, `free`); vetoes show as `toc opener hold`.

## Test runs

Every ToC scenario ([raid test runs](../../systems/raid-test-runs.md)) sets the earlier bosses done
in stage order (`preDone`: each DONE moves the stage on). All but Anub'arak's drop the raid on
Barrett's spot, on the floor and in sight of the centre ([arena floor](#arena-floor)), with nothing
south of the portcullis at y 78, and start each pull, first or retry, on that stage's Barrett
gossip, so the bots stage as for a player ([pre-pull staging](#pre-pull-staging)). Jaraxxus' DONE
summons the next Barrett 50.5 s later, and a gossip picked before then leaves a second Barrett,
gossip up, mid-intro, which ends the bots' staging early: the champions' and twins' first pull waits
60 s, Anub'arak's 140 s for the Lich King's scene the twins' DONE starts.

## What a trace answers

Boss notes are in each boss doc. Raid-wide, under `postmortem.py <file> --notes toc.`:

| Key | Shape | Says |
|---|---|---|
| `progress` | latch | The stage per the [instance script](#instance-script) table, per instance, restated at each trace's start and then noted on change, attributed to the bot whose tick read it |
| `stage` | per bot | Its stand, `<arrival>.<role> x,y,z` rounded to the yard, ` human` on a duty stand with a human inside its release clearance (champions: nearer the release than the stand); `none` in a window with no stand. Change-only, and a trace opens at the engage, so for 2 s after an arrival closes any bot's tick notes every bot's last label again |
| `aura` | per paladin and hunter bot | Its resistance duty: `fire`, `frost`, `shadow`, `nature`, `none`. No reader section |

`tools/botobs/bosses/trial_of_the_crusader.py <file> --staging`, over a trace of any ToC encounter:
per release (a unit's first snapshot with a target, or its first hit on the raid when sooner, since a
first-swing kill is gone by the next snapshot; of the champions only the first), the victim, the duty
holder, ms until it targets a tank, its hits on non-tanks in the first 5 s (`killed` on overkill),
and each bot's stand from its latest `stage` up to 2 s past the release, with its 2D distance from
it at the release, flagged past 3 yd. The banner says when the trace never wrote `stage`.

## What it costs

Raid-wide code in `src/Ai/Raid/`:

- **Rule bits**: all of one engine's `CaresTable`s (`RaidEncounter.cpp`)
  share a `CaresActionIndex`. The engine asks its multipliers about one action
  at a time, so the first definition to see an action pays the one hash
  lookup; the rest read their bits by index.
- **`IsRaidDpsBot`** looks the bot's AI up once for both strategies. It still
  pays `PlayerbotAI::IsTank(bot, true)`: that call's own lookup and
  `AiFactory::GetPlayerSpecTab`, which locks one mutex every map thread
  shares.
