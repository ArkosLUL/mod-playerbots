# Loot

## Per-item loot decision

`StoreLootAction::IsLootAllowed` (`src/Ai/Base/Actions/LootAction.cpp`) checks in this order:

1. always-loot whitelist
2. `MaxCount` cap
3. `StartQuest`
4. active-quest required items
5. `lootStrategy->CanLoot(proto, context)`

**Quest items and the whitelist are checked before the strategy**, so a new loot strategy never needs
quest handling of its own.

## Strategies

Defined in `src/Ai/Base/Value/LootStrategyValue.cpp`; base class `LootStrategy` in
`src/Mgr/Item/LootObjectStack.h`. Name → strategy mapping is `LootStrategyValue::instance(name)`.

| Token | Behaviour |
|---|---|
| `normal` | Delegates to `ItemUsageValue` — food, scrolls, reagents and junk all count as useful via SKILL/USE/KEEP plus a SellPrice→AH/VENDOR fallback |
| `gray` | Gray-quality only |
| `disenchant` | Disenchantable items |
| `all` | Everything |
| `equip` (aliases `gear`, `eq`) | Armor and weapons, uncommon quality and up, nothing else |

`equip` deliberately does **not** inherit `NormalLootStrategy`, and deliberately omits its
`lootGuid.IsItem()` short-circuit — so opening a looted container under `equip` skips non-gear
contents. Quest items from containers are still caught by step 4 above.

Set the default with `Playerbots.LootStrategy` (shipped default `normal`). At runtime the master
uses `ll <strategy>`, queries with `ll ?`, and previews a specific item with `ll ?<item>`.

## Roll voting

**One decision, `EvaluateGear` (`ItemUsageValue.cpp`), answers "would this bot wear it, and
where"** for the roll vote (`"item usage"`), auto-equip (trade, item push, won rolls), vendor buys
and `calc`, so a vote and a trade can't disagree. Never add a gear check on one path only. Order:

1. **Eligibility** from the template (usable, armor and weapon proficiency, reputation, slot, Titan's
   Grip type, unique-equipped per target slot), plus binding for a bag item. The template
   `CanUseItem` skips proficiency and reputation: only its `Item` overload checks them.
2. **Fitness**, never overwritten by the comparison: unslotted score > 0, `IsRoleItemizationMismatch`,
   `CanEquipWeapon`, and under `Roll.SmartNeedBySpec` the spec checks (`IsPrimaryForSpec`, else
   `IsFallbackNeedReasonableForSpec`, and an off-spec ring/neck/trinket/cloak only over grey or
   white gear). `RandomItemMgr::CanEquipArmor` is not used: it rejects relics and int-heavy plate.
3. **Placement** (`GearPlacement.h`): wanted when `Σ new > Σ old × threshold` over the slots whose
   occupant changes. The threshold is `EquipUpgradeThreshold`, `Roll.CrossArmorExtraMargin` for a
   lower armor class over the bot's own (`EquipUpgradeThreshold` when BiS-listed or for a leveling
   healer), and 1.0 over a worn item failing the hard checks (score, role, weapon skill). Rings and
   trinkets fill an empty slot first, else replace the weaker worn one.
4. **Result**: EQUIP/REPLACE; an unfit item is BAD_EQUIP into an empty slot only (shirts, tabards,
   a leveling bot's bare slot; never voted on), else NONE, falling to disenchant / AH / vendor.
   A broken worn item is replaced whatever the scores.

`equip <item>`, outfits and the ICC rocket pack pass `force`: no fitness or threshold, best legal
slot even without a gain. "item usage" is recalculated on every read, so `EvaluateGear` must never
read it back for the same item (it would recurse without end).

The cross-armor courtesy (passing on every lower armor class at level cap or in a raid) and its
keys `Roll.StrictCrossArmorAtEndgame`, `Roll.CrossArmorGreedIsPass` and `Roll.UseGroupUsageChecks`
are gone: in WotLK about half of many specs' BiS body armor is a lower class, which the vote passed
on while a trade equipped it.

**`Player::GetItemCount` counts worn items whatever `inBankAlso` says**, so `total > bagOnly` detects
a bank copy, not a worn one. Count worn copies by slot (`CountUnwornCopies`). The roll's
"already owns a copy → GREED" counts only copies not worn, or a second copy for the off hand never
gets a vote; a Unique or Unique-Equipped item owned anywhere never gets NEED.

`FinalizeRollVote` (`ItemUsageValue.cpp`) under `Playerbots.Roll.UpgradesOnly = 1` forces PASS on
everything except a computed NEED whose usage is `ITEM_USAGE_EQUIP`/`REPLACE` (downgraded to GREED).
**So every wrong GREED means the item was misclassified as a genuine equip-upgrade** — the bug is in
the classifier, never in the greed fallback. In practice bots therefore cap at GREED, and the BiS
lists below decide **GREED vs PASS**, not NEED vs GREED. Shipped default is `Roll.UpgradesOnly = 0`.
