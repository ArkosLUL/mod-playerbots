# Gear maintenance: bags, glyphs, and clearing out old gear

What keeps a bot's bags usable over a long-running realm. Scoring and upgrade decisions are in
[itemization.md](itemization.md); what a bot picks up and how it rolls is in [loot.md](loot.md).

## `destroygear` — bulk-destroy outdated gear

```
destroygear <X> [confirm]
dg <X> [confirm]
```

`X` is an item-level margin: `dg 20` destroys bagged gear whose slot-equivalent equipped item is more
than 20 item levels better, `dg 0` anything strictly worse. Without `confirm` it previews. Nothing
else covered this — `destroy [link]` is one item at a time, `smart destroy` only fires autonomously
above 90% bag fill and is disabled whenever the master is a real player, and `s gray` / `s vendor`
need a vendor in range and will not touch soulbound raid gear, which is most of the pile.

**Confirmation is stateless.** `dg 20 confirm` recomputes from scratch, so there is no pending state
per bot and no way for a stale preview to destroy something else. Whisper, party, raid, guild and
custom channels all work without extra code — every entry point converges on
`PlayerbotAI::HandleCommand`, and the party/raid hook already fans out to the whole group.

Per bagged item: keep unless it is `ITEM_CLASS_WEAPON`, `ITEM_CLASS_ARMOR` or openable → apply the
protection gate → destroy openables now → resolve slots with
`sRandomItemMgr->GetViableSlots(proto->InventoryType)`, skipping anything that returns `nullptr` (bags, quivers, ammo, non-equippables) → take the **lowest** `ItemLevel` among
the viable slots that actually hold something → destroy when `baseline - ItemLevel > X`. Taking the
minimum is the conservative choice: a bagged ring only dies if it is worse than the *worse* of the
two equipped rings. An item whose viable slots are all empty is skipped — there is no baseline, so
nothing proves it junk.

**Openables** (`ITEM_FLAG_HAS_LOOT`: sacks, lockboxes, gifts) ignore the margin. Bots open them on
pickup, but `store loot` declines some contents and the core removes an item container only once
fully looted, so it stays forever: every Large Sack of Ulduar Spoils keeps 2 Runed Orbs and a recipe.
Locked lockboxes and never-opened sacks go too, by choice; their contents are lost. `DestroyItem`
already drops the container's `item_loot_storage` rows.

`GetViableSlots` is public in `RandomItemMgr.h` because it is a const lookup into a table built once
at init, so there is nothing to protect. Of the module's five `InventoryType` → slot mappings it is
the only data-driven one that covers cloak and tabard.

| Protected | Why |
|---|---|
| `ITEM_FLAG_NO_USER_DESTROY` | The core refuses to destroy these anyway; skipping avoids a bogus "destroyed" line |
| `ITEM_FLAG_IS_BOUND_TO_ACCOUNT` | Heirlooms — their template `ItemLevel` is low and fixed, so an iLvl rule eats every one |
| `Quality >= ITEM_QUALITY_LEGENDARY` | Covers legendary (5), artifact (6), heirloom (7) |
| `StartQuest != 0` | The item starts a quest |
| `INVTYPE_TABARD`, `INVTYPE_BODY` | Cosmetic; item level is meaningless there |
| `ITEM_USAGE_QUEST` | Needed for a quest the bot is on |

**Deliberately not protected:** unique-equipped items (`ITEM_FLAG_UNIQUE_EQUIPPABLE` covers most raid
trinkets and a lot of rings — precisely what stacks up tier after tier and what this exists to clear),
and BiS-listed items, since something 20+ iLvl below what is already in that slot is by definition not
that bot's BiS any more.

Limits, all accepted: **bags only** — `InventoryAction::IterateItems` tests
`mask == ITERATE_ITEMS_IN_BANK` rather than a bitwise test, so bank cannot be combined with bags
anyway. Comparison is pure item level, so a stat-perfect but lower-iLvl piece can go and the margin is
the only knob; and gear the bot cannot use at all (plate on a rogue) is judged the same way, so a
high-iLvl unusable piece survives.

## `InitBags` upgrades in place

`PlayerbotFactory::InitBags` is the only source of a bot's four bag-slot containers and hardcodes
**51809 "Portable Hole" (24 slots)**. It runs from `MaintenanceAction` (alt bots gated on
`Playerbots.AltMaintenanceBags`) and from `PlayerbotFactory::Randomize`.

`InitBags()` upgrades any plain bag smaller than 51809 and moves the old bag's contents across. A
skip on "slot occupied" never upgrades anything, and destroying the old bag before equipping loses
its contents: both shapes shipped once. **Death Knights are the case that matters**: they start with
four 12-slot Deathweave Bags from `CharStartOutfit`, so every slot is occupied at creation (53,489
characters were still on them against 120 on Portable Holes). Every other class starts bagless.

**A plain bag never replaces a quiver, ammo pouch or profession bag**, in `InitBags` or on the loot path:
`SmallestBagSlot` (`ItemUsageValue.cpp`, used by `EvaluateGear` for both the decision and the swap)
skips any slot whose item is not `ITEM_CLASS_CONTAINER` + `ITEM_SUBCLASS_CONTAINER`, over every bag
slot (a hunter's quiver in slot 19 would otherwise report as the smallest bag and get swapped out).
An empty bag slot comes first; with every slot occupied and none replaceable there is no slot, so
the bag's usage is `ITEM_USAGE_NONE`.

A hunter wears a quiver for a bow or crossbow and an ammo pouch for a gun, through `EvaluateGear`'s
quiver branch: into a free bag slot when it wears none, else into the worn one's slot when the new one
is bigger or the worn one is the wrong type and empty (the core won't swap in a bag the old contents
can't move into). `InitBags` fills every free slot, so a hunter from the factory only gets one after
freeing a slot.

## `maintenance` keeps glyphs

`maintenance` (alt bots gated on `Playerbots.AltMaintenanceGlyphs`) calls `InitGlyphs(true)`: every
slotted glyph stays, hand-placed ones included, and only empty slots fill from
`Playerbots.PremadeSpecGlyph.<class>.<spec>`, skipping a premade glyph already held in another slot.
`InitGlyphs(false)`, from the `talents` spec change and `Randomize`, wipes all six and refills.

`glyph equip <ids>` sets the `custom_glyphs` value, which makes `InitGlyphs` leave glyphs alone in
either mode. It lives in memory only: logout, a server restart or the `talents` command clears it.
