# Silent mistakes in today's code

Found on 2026-12-25 while building the checks in `tools/pblint` and `tools/botobs/suspects.py`
([agent text](../../systems/agent-text.md)). Nothing here is fixed: each changes what bots do or how the server runs, so
the user picks. Delete an entry once it is fixed or refused, the folder with the last one.

`python -I tools/pblint/pblint.py --warnings --only <check>` prints a check's current lines with the fix in each message.

## Can crash the server

`cast-target-pointer`, 19 places: `m_targets.GetUnitTarget()` keeps the pointer from the caster's last update, so a
target that despawned since is freed memory. Fix everywhere:
`ObjectAccessor::GetUnit(*caster, spell->m_targets.GetUnitTargetGUID())`.

| Where | Lines |
|---|---|
| Every raid | `RaidPredictiveHealing.cpp:115,794`, `EncounterHelpers.cpp:1476`, `PlayerbotAI.cpp:374` (the bot's own cast) |
| ICC | `BloodPrincesTargets.cpp:170`, `LichKingActions.cpp:302`, `LichKingPlague.cpp:461`, `SindragosaTargets.cpp:712`, `SindragosaDrakesHazards.cpp:71`, `ValithriaHealers.cpp:210` |
| Ulduar | `FreyaHazards.cpp:185`, `IronAssemblyPredict.cpp:43`, `MimironTanks.cpp:257,348` |
| Other raids | `OnyEncounter.cpp:334`, `BTHelpers.cpp:2113`, `BTTriggers.cpp:64`, `Aq40Helpers.cpp:1887`, `HyjalHelpers.cpp:367` |

## By boss

- **Kologarn**: `KologarnCommon.cpp:60` asks for 62166 and 63981, Stone Grip's cast, which applies no aura, so a gripped
  player is never seen that way. It triggers the debuffs 64290 (10-man) and 64292 (25-man): ask for those.
- **XT-002**: `XT002Common.cpp:63` asks for the aura 37751, which applies none. A unit flag in the same test may cover it.
- **Yogg-Saron**: the brain room writes the shared `rti` value (`YoggSaronActions.cpp:1004,1085,1150,1155,1160,1172`),
  which outlives the fight; pick per role and `Attack()` instead. The cloud orbits in the code are older than the
  measured ones in its doc. Its two healer combat-engine nodes repeat the shared `raid healer engine`.
- **Razorscale**: raid icons at `RazorscaleActions.cpp:216,224,382,383`; a tank stood 2 s under the floor.
- **Mimiron, Algalon, ICC shared code**: one raid icon each at `MimironActions.cpp:1009`, `AlgalonActions.cpp:525`,
  `ICCSharedHelpers.cpp:149`.
- **Algalon**: at 25N a tank sank to z 332 for 26 s at (1602, -279) on `algalon constellation kite action`, trace
  `603_320_algalon-the-observer_1798187109`.
- **Blood Prince Council's trash**: at 25H a ranged bot fell through the floor at (4532, 2736) on `flee` and stood at z
  -37 for 96 s, trace `631_452_blood-prince-trash_1798195846`.
- **The Lich King**: a ranged bot died falling at (466, -2071) on a refused `flee`.
- **Halion**: `hal.burstlet` changes between trinket and tinker every tick since `0a4a3f221`.
- **Zarithrian**: the text `rs_zarithrian_lane` has no SQL row, so other languages read English.
- **Bronjahm (Forge of Souls)**: `FoSActions.cpp:126` waits for 68870 as a cast; it is an instant, so the test is never
  true.
- **Prophet Tharon'ja (Drak'Tharon)**: `slaying strike`, `bone armor` and `touch of life` (`DTKActions.h:50,62,68`) are
  no player spell names, so the skeleton form casts none of them by name.

**Two movers pulling a bot back and forth**, stretches over the newest 12 pulls of each boss, worst first: Razorscale
1731, Yogg-Saron 749, Freya's Elder Stonebark 739, Mimiron 674, Hodir 395, Sartharion 320 (before his rewrite), Iron
Assembly 256. The window report lists the pairs.

**Trace notes that flicker**: `mimiron.flee`, `yogg.p3reach`, `yogg.walk`, `fl.drive`, `hodir.shuttle`, `nb.wormhold`.

## Classes and shared code

- **Death knight**: `anti magic shell` and `anti magic zone` (`DKActions.h:162,165`) lack the hyphen, so those two actions
  never cast.
- **Paladin**: `turn undead` (`PaladinActions.h:287`) is a name from before 3.3.5 and never casts.
- **Fire mages**: `PlayerbotFactory.cpp:5137` tells the PvP build by the aura 64357, which Fiery Payback doesn't apply, so
  it is never picked. 64357 only teaches the talent's passive 44441: ask for that one.
- **Shadow priests**: `StatsWeightCalculator.cpp:46,1319` looks for Shadow Focus as 15835, which no spell has, so its 3%
  spell hit is never counted and they collect that much too much. Its ranks are 15260, 15327 and 15328.
- `SPELL_FROZEN_CANNON` 69704 (`ICCData.h:177`) is no spell either.
- `AiFactory.cpp:816` gives dead bots `stay` and `follow`; the second replaces the first.
- `Playerbots.RaidPredictiveHealingAlternate` is not in the conf file, and 13 options have another default in the code
  than in it (`config-option`).
- `autorepeat-cast-gate`, 84 places, none looked at yet: `IsNonMeleeSpellCast(false)` counts Auto Shot and wands as a
  cast, so a gate meant for real casts never opens for hunters.
- 11 strategy nodes name an action or trigger that doesn't exist, all from upstream (`unresolved`).

## Unused

`ICCScripts.h:81,82,89` (Lich King members of `IccInstanceState`), `ICCScripts.h:109` (`bpcSpreadLockTimers`),
`ICC_BUCKET_MARKERS`, `IccRtiNameForBucket`, `IccEnsureIconOn`, and the Blood-Queen and Council names in `ICCData.h` that
nothing reads.
