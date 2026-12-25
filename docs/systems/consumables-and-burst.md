# Burst windows and consumables

The burst gate times every offensive cooldown, potion and tinker a bot owns. Per-boss windows layered
on top of it live in the raid docs. Also here: engineering tinkers, ammo, Ritual of Souls and battle
rez.

## The burst gate

`BurstWindowStrategy` (`src/Ai/Base/Strategy/BurstWindowStrategy.cpp`) registers `getName() == "burst"`,
has **no triggers**, and installs one `HoldBurstUntilTankEngagedMultiplier`. It is in the default
combat list (`AiFactory::AddDefaultCombatStrategies`), so every non-battleground bot has it, and
`strategy -burst` switches it off per bot. It adds the trash hold to a tank wait that raids also run on
their own ([below](#the-tank-wait)).

**Two lists, and a new DPS cooldown goes in both:**

- **This gate**, Custom only, matches the action name
  ([action-selection.md](../engine/action-selection.md#multiplier-semantics)) against
  `burstCooldownNames`, private to `BurstWindowStrategy.cpp` (table below).
- **Every per-boss hold** matches the action class through upstream's
  `EncounterHelpers::IsDpsCooldownAction` ([below](#the-per-boss-list)). Never give raid code a list of
  its own, or the gate's.

| Source | Names in the gate's list |
|---|---|
| raid-wide / racial / item | `bloodlust`, `heroism`, `berserking`, `blood fury`, `use trinket`, `use tinker`, `offensive potion` |
| Warrior | `recklessness`, `death wish` |
| Rogue | `adrenaline rush`, `blade flurry`, `killing spree` |
| Mage | `arcane power`, `icy veins`, `combustion`, `mirror image`, `presence of mind` |
| Warlock | `metamorphosis` |
| Hunter | `rapid fire`, `bestial wrath`, `readiness` |
| Priest | `shadowfiend`, `power infusion` |
| Druid | `berserk`, `force of nature` |
| Paladin | `avenging wrath` |
| Death Knight | `killing machine`, `army of the dead`, `summon gargoyle`, `hysteria` |
| Shaman | `fire elemental totem`, `elemental mastery` |

Deliberately **excluded**: `unbreakable armor` and `dancing rune weapon` (tank mitigation) and
`inner focus` (healer mana). Exemptions inside the multiplier: `use trinket` is the *generic* trinket
action, so for a healer or off-tank it also covers survival and mana trinkets and is left alone for
non-DPS; `avenging wrath` and `power infusion` pass untouched for a healer (`IsHeal`), whose window is
the raid damage, not the pull; `shadowfiend` doubles as a mana return, so it stays available on trash.

**A per-boss `RaidBurstWindow` can only hold, never release.** A kill-race add that is not
boss-flagged gets no burst from the base gate under `BurstOnBossOnly`; two entry-keyed lists in
`BurstWindowStrategy.cpp`, read for DPS bots only, release it:

- `burstAdds`, every burst name: Yogg-Saron's Immortal Guardians and platform tentacles,
  whose phase 2 the Ulduar window still holds
  ([Yogg-Saron](../raids/ulduar/yogg-saron.md#phase-3-cooldowns-and-casts)); Putricide's Volatile
  Ooze and Gas Cloud.
- `personalBurstAdds`, all but lust and `hysteria`: the Gunship's enemy adds (freeze mage,
  `type_flags` 72; gunners, mortars, boarders) and Sindragosa's Ice Tomb. Those two read the main
  tank's victim (below), so an entry a tank holds, as the Gunship boarders are, would release them too.

**Upstream and the PR branches carry neither `BurstWindowStrategy` nor `BurstOnBossOnly`**, so an
encounter window there must hold non-boss targets itself: Yogg-Saron phase 2 spent every cooldown on tentacles
before the portal until its branch held them off anything but the Brain.

### The per-boss list

`IsDpsCooldownAction(bot, action)` differs from the gate's list:

- **DPS bots only** (`IsDps`), except lust and `hysteria`: both buff others, and a healer or a Blood
  tank casts them. Tank and healer cooldowns, trinkets, tinkers and racials are never held.
- **Also** Bladestorm, Starfall, Feral Spirit, Empower Rune Weapon, Deathchill, Kill Command, Cold
  Snap, Cold Blood and Arcane Torrent.
- **Never** Killing Machine or a priest cooldown. Power Infusion is a healer's, by decision.
  Shadowfiend is a mana return, and shadow carries no mana potions: a phase-long hold starves the
  caster (Iron Assembly hard mode vetoed it 19 times in one traced pull and the priest drank a mana
  potion instead). The gate's hold is seconds, so Shadowfiend waits out its dwell there.
- **Racials check no race**: `mod-racial-trait-swap` gives them to other races.
- **A boss that wants one on an add anyway** casts it by a row of its own through `DoSpecificAction`
  (Icehowl's daze, Thorim's giants, Auriaya's Sentries, the Lich King's Val'kyrs): vetoes multiply, so no
  rule lifts this one. That call passes every multiplier, so the row checks the boss's own holds itself.

Tinkers and offensive potions are Custom's addition to upstream's function, so the AQ40 and TBC raids
using it hold them too.

### The tank wait

`EncounterHelpers::TankHoldReleasesBurst` holds a cooldown until a tank has held the boss. This gate
asks it for its names, `RaidTankHoldMultiplier` (`RaidBurstWindow.h`, trace name `raid tank hold`) for
the per-boss list in Ulduar, ToC, Obsidian Sanctum, Eye of Eternity and ICC, so those raids wait for the
tank upstream too. Upstream's own raids wait for `BOSS_ENGAGED_HEALTH_PCT` (95% health) instead; 5% of
a WotLK raid boss is too long a wait (user's call). On Custom the raid multiplier only adds what the
gate's list lacks, Bladestorm or Feral Spirit for one.

- **One timer per bot, the `boss tank hold` value.** The engine stops at the first multiplier that zeroes
  an action, so a second timer would start only once the first is done, doubling the wait. For the same
  reason a raid pushes `RaidTankHoldMultiplier` first: behind a closed phase window its wait would start
  only when the window opens.
- **Both multipliers clear the timer when built**, which is every combat start. The boss keeps its GUID
  over a wipe, so a timer left running would open the next pull at once.
- **`GetBurstTarget` picks the boss**: the bot's own target, or for lust and `hysteria` the main tank's
  victim when that isn't boss-flagged. Both buff others: a healer often has nothing selected, an off-tank
  DK has an add. Deliberately **not** extended to personal cooldowns, which would let DPS burn them on
  trash while a tank holds a boss somewhere else.

### Behaviour by target

| Case | Result |
|---|---|
| Not a burst cooldown | `1.0f` — leaves rotation, mitigation and mana casts untouched |
| Non-boss target, grouped, `BurstOnBossOnly` on | `0.0f` — save it for the boss; `1.0f` for a DPS bot on a `burstAdds` entry, or on a `personalBurstAdds` one bar lust and `hysteria` |
| Non-boss target, solo or config off | `1.0f` — solo bots still burst tough elites |
| Boss target, bot is the main tank (not for `hysteria`) or ungrouped | `1.0f` — never gated on itself |
| `NoTankCanHoldBoss` | `1.0f` (below) |
| Boss target otherwise | `1.0f` once a tank has held the boss for the dwell, else `0.0f` |

"Tank has hold" means the boss's victim has been **any tank in the bot's group** — not only the main
tank — **continuously** for the dwell; `TankHasHeldBoss` zeroes the timer whenever it is not, so a
tank swap or tank death re-arms the gate. The boss predicate is `IsDungeonBoss() || isWorldBoss()`,
the de-facto is-boss check used everywhere (also `ShamanBoostTrigger::IsActive`).

**Bosses no tank can hold skip the dwell** (`NoTankCanHoldBoss`), in the multiplier and
`OffensivePotionTrigger` alike: one on a vehicle (the XT-002 Heart, no threat table), VX-001,
Yogg-Saron and his Brain (their scripts never set a victim: an empty `AttackStart`, or `NullCreatureAI`
for the Brain; ~2,000 samples of each, no victim) and the 28 Faction Champions (their script re-seeds
threat every ~9 s). All but the vehicle key on entry, since the reason lives in the script.

**Any tank counts, deliberately.** A raid that hands a boss-flagged add to its off-tank has
established threat exactly as well as one that gave it to the main tank. Main-tank-only held every
burst cooldown for whole fights — Obsidian Sanctum's drake phase, where the drakes are boss-flagged
and the off-tank holds them, is the case that forced it.

**`hysteria` skips the main-tank exemption**: a main-tank Blood DK waits out the dwell
(`TankHasHeldBoss` accepts it as the holder), or it lands before the DPS cooldowns.

**Exhaustion and Sated outlive a pull**, so a lust spent on one boss is missing on the next within
10 min. In a trace, one applied before it began shows only as its removal; a fresh lust writes the
caster's copy as a removal with full time left, then the member's apply ~10 ms later. Nothing in the
DBC stops a Sated or Exhausted shaman (no `ExcludeCasterAuraSpell`), so `CanCastSpell` passes and the
cast is wasted: check 57723/57724 on the caster.

**A `BurstHoldState` must be `Reset()` on every path that skips `TankHasHeldBoss`**, or its old timer
satisfies the dwell instantly on the next pull. `TankHoldReleasesBurst` does it for the shared one;
`OffensivePotionTrigger` and Vezax's Animus keep their own.

Because every bot's gate opens on the same tick, bursts stack with no cross-bot coordination.
Multipliers multiply, so per-boss lust gates AND with this one.

### Dwell constants and casting order

| Constant | Value | Applies to |
|---|---|---|
| `LUST_TANK_HOLD_MS` | 3000 | `bloodlust` / `heroism` |
| `BURST_TANK_HOLD_MS` | 5000 | every other burst cooldown, and the offensive potion's own trigger |

The stagger exists to get lust out **first**, so personal cooldowns land inside the haste window.
It has to be 2s, not 1s, because of a subtlety that priority alone cannot fix: **the potion is an
item (off-GCD, instant the moment its gate opens) while heroism is a GCD spell**, so a shaman
mid-cast when a 1s-apart gate opened lost the race every time. Heroism/Bloodlust also sit at
relevance 50 — clearly above the rotation, below the emergency band.

The potion's trigger waits on its own because outside the raids above nothing else holds it once the
`burst` strategy is off.

## Offensive potions

Stocking lives inside `PlayerbotFactory::InitPotions()`, so it inherits every existing call site —
`MaintenanceAction` (including the `AltMaintenancePotions` path) and `AutoMaintenanceOnLevelupAction`.
Call it after `InitTalentsTree`: the spec picks the potion.

| Level band | Melee / physical | Caster |
|---|---|---|
| 45-60 | Haste Potion 22838 | Haste Potion 22838 |
| 61-70 | Insane Strength Potion 22828 | Destruction Potion 22839 |
| 71-80 | Potion of Speed 40211 | Potion of Wild Magic 40212 |

Three caster specs use Potion of Speed, then Haste Potion, instead of the caster column: shadow
priest, balance druid and affliction warlock (`AiFactory::GetPlayerSpecTab` tab 2, 0 and 0). Every
other caster spec keeps the caster column. `GetOffensivePotionLadder(bot)` (`PlayerbotAI.cpp`) is
the one place that picks the ladder. Stocking walks it, and the `"offensive potion"` item lookup
(`InventoryAction::parseItems`) sorts the bags by it, so `UseOffensivePotion` drinks the spec's
potion first even when the bags still hold another one. A potion outside the ladder ranks last;
ties go by item level.

Nothing offensive exists below required level 45, so a DPS bot under 45 stocks none — expected, not
a bug. The caster/physical split reuses the same predicate `InitConsumables` uses to choose wizard
oil vs sharpening stone, so the two stay consistent.

`"offensive potion"` in `burstCooldownNames` buys the trash hold, `UseOffensivePotion` in
`IsDpsCooldownAction` every per-boss window. The `OffensivePotionTrigger` expresses "want to" (DPS, in
combat, boss target) behind its own dwell (above); the multipliers decide "not yet". A window that
opens at the pull and again later (Illidan) must hold the potion for the later one.

**An instant consumable doesn't stop a moving bot.** `UseItemAction::UseItem` stops a moving bot and
fails, so on any walk that yields its tick the action re-fired every tick and stopped it every time,
never using the item (Yogg-Saron ranged crossed the brain level at ~3 yd/s that way). Consumables
whose spells all lack a cast time, a channel and an aura that moving breaks (`CanUseOnTheMove`:
healthstones, mana gems, flasks, nearly every potion, elixir and scroll) skip the stop; food, drink
and instant non-consumables keep it
([pitfalls.md](../engine/pitfalls.md#movement-that-silently-no-ops)). Bandages and cast-time items
never reach it: `CanCastSpell` refuses them while the bot walks on.

**Expansion gating.** `RequiredLevel` alone would let a level-68-70 bot drink WotLK potions.
`RandomItemMgr::IsAllowedForLevelExpansion(itemId, level)` is the shared rule: up to level 60 an item
id below 23728 (the first TBC content item), up to 70 below 35570 (the first WotLK one), above that
no cap.

Gated on `Playerbots.LimitGearExpansion`, **not** the server's `CONFIG_EXPANSION`, by decision. In
the ladder loop this must be a `continue`, not a `break` — that is what makes it fall through to the
previous expansion's entry.

**Known limitation, stated not fixed:** 22828/22838/22839 sit *below* the 23728 cutoff, so a level-60
bot still receives these TBC-recipe potions. Fixing that needs a per-item expansion tag rather than
an id threshold, and it matches how gear and ammo already behave.

No use-time gate is needed: `CleanupConsumables()` wipes all potion-subclass items immediately before
`InitPotions()` runs, so stale potions clear themselves on the next restock.

WotLK allows one combat potion per fight, so a DPS that pops an offensive potion cannot also use a
healing potion that fight. Accepted for a DPS role. Role is read at stock time and at use time via
`IsDps`; a spec change reconciles on the next restock.

**Every class carrying its own in-combat mana is carved out of mana potions** for exactly that
reason: the one potion stays free for damage. `SkipsManaPotions(Player*)` (`PlayerbotAI.cpp`) is the
single rule, gating the three sites that would otherwise drift — `UseManaPotion::isUseful`
(drinking), the `SPELL_EFFECT_ENERGIZE` arm of `InitPotions()` (stocking) and
`ItemUsageValue::Calculate` (buying them back).

| Class | Gate | Leans on instead |
|---|---|---|
| Hunter | level 5 | Aspect of the Viper |
| Warlock | level 6 | Life Tap |
| Mage | level 20 | Evocation, Mana Gem from 28 |
| Priest, non-healer | `HasSpell(34433)` | Shadowfiend, Replenishment, Dispersion |
| Shaman, enhancement | `HasSpell(30823)` | Shamanistic Rage (Lightning Shield, so no Water Shield) |
| Shaman, elemental | level 60 | Water Shield, Thunderstorm |
| Shaman, restoration | never | keeps mana potions |

**Level gate versus `HasSpell` is not a style choice.** A player knows only the highest rank
learned, so `HasSpell(<rank 1 id>)` is false for a max-level bot on any multi-rank spell. Only
Shadowfiend (34433) and Shamanistic Rage (30823) are single-rank; everything else gates on the level
the class learns the tool, which is also where the ladder would otherwise start handing it mana
potions. Use `IsHeal(bot, bySpec = true)` for the healer test — the default overload reads
`ContainsStrategy(STRATEGY_TYPE_HEAL)`, not yet reliable inside `InitPotions()` during gear-up.

A bot below its gate still drinks; accepted, that content does not tax a mana bar. Drinking between
pulls is untouched everywhere — `UseManaPotion::isUseful` requires combat and water is a separate
path.

**Elemental shaman is the thinnest kit and the one to watch**: no Mana Tide (resto-only), no
Shamanistic Rage (enhancement-only), just Water Shield and Thunderstorm's 8% per 45 s. It fires
Thunderstorm at `high mana` (< 65%), in a dungeon or raid without the glyph only with no enemy
within 10 yd, so it is not starved today; if it ever runs dry, drop the
elemental arm and leave the rest.

**A spent potion stops being retried.** `UsePotionAction::isPossible` checks the item's spells
against `HasCooldown`, so once the shared cooldown is burnt the node drops out instead of
re-attempting every tick — traced at 10-14 failed attempts per bot per pull, at relevance 90.
IMPOSSIBLE rather than USELESS, so the healthstone → healing potion chain still falls through.

## Engineering tinkers

Scoring a tinker and pressing it are one feature: valuing `USE_SPELL` enchants is only right while
bots actually use them, so the two ship together or not at all.

`UseTinkerAction` walks the equipped gear slots, reads `ITEM_ENCHANTMENT_TYPE_USE_SPELL` off each
enchantment, and fires it with the same `CMSG_USE_ITEM` packet `UseTrinketAction` uses. The reason
that works at all:

- **`WorldSession::HandleUseItemOpcode` does not validate the packet's `spellId` against
  `proto->Spells[]`.** It only requires the spell to exist and the item to be equipped and usable.
- `Player::CastItemUseSpell` then iterates `MAX_ENCHANTMENT_SLOT`, finds the `USE_SPELL` entry,
  checks `HasCooldown` itself, and casts with `m_CastItem = item`. It is reachable for bots —
  `UseTrinketAction` already reaches it.

Both the action and `StatsCollector` share one predicate, `IsUsableTinkerSpell`, so **only tinkers
granting a combat-stat aura count**: positive spell, at least one `SPELL_EFFECT_APPLY_AURA` whose
`ApplyAuraName` is `MOD_RATING`, `MOD_STAT`, `MOD_ATTACK_POWER`, `MOD_RANGED_ATTACK_POWER`,
`MOD_DAMAGE_DONE`, `MOD_HEALING_DONE`, `MOD_INCREASE_HEALTH` or `MOD_RESISTANCE`. Grenades,
parachutes and sprints score 0 and are never pressed.

**Both user-facing ranking rules fall out structurally, with no hardcoded ids:**

- Hyperspeed Accelerators always beats Hand-Mounted Pyro Rocket on gloves, because Pyro Rocket is
  damage-only and fails the predicate.
- Tailoring embroidery always beats an engineering cloak tinker, because the enchant loop skips
  `enchant->requiredSkill == SKILL_ENGINEERING` on `INVTYPE_CLOAK` outright.

Reference ids (not needed by the code): Hyperspeed 54758 (item 41093), Pyro Rocket 54998 (41091),
Flexweave 55002 (41111), Nitro Boosts 55016 (41118), EMP Generator 54736 (40776).

**Watch in testing:** if an enchant spell carries no `RecoveryTime`/`CategoryRecoveryTime`,
`GetRemainingCooldown` returns 0 and the bot retries every tick — the fallback is a fixed cooldown
constant in the action.

Out of scope and deliberately unused: Frag Belt, Personal EMP Generator, Mind Amplification Dish and
the parachute tinkers — all targeted or utility effects needing their own targeting logic.

## Ammo

Thori'dal, the Stars' Fury is `ITEM_SUBCLASS_WEAPON_BOW`, so every ammo path treated it as
arrow-consuming. Its equip aura **46699 ("Requires No Ammo")** makes `Player::CanUseAmmo` return
`EQUIP_ERR_BAG_FULL6`, which maps to the same string as `EQUIP_ERR_BAG_FULL` — hence endless
"My bags are full". The aura also permanently clears `PLAYER_AMMO_ID`, so the bot never converges:
restock, `SetAmmo`, fail, repeat.

`RangedWeaponNeedsAmmo(bot)` = `!bot->HasAura(46699)` guards five entry points: `FindAmmo`,
`InitAmmo`, `QueryItemUsageForAmmo`, `EquipAction`'s `INVTYPE_AMMO` branch, and
`AmmoCountTrigger::IsActive`. **Use the aura, not `Player::CanUseAmmo`** — the latter also fails
while the bot is dead, which would silently disable ammo restocking on corpses.

`FindAmmoVisitor` is left alone: "how much ammo is in the bags" is still a truthful answer, and the
trigger guard is what stops it mattering.

## Ritual of Souls

The mechanic itself (ritual channel, participant count, soulwell spawn, healthstone hand-out) is
server-side. The module supplies three behaviours: the warlock casts, helpers walk to the portal and
click, and anyone lacking a healthstone walks to the soulwell and clicks.

**The interesting part is the strategy-override architecture.** One name, `"ritualofsouls"`, is
registered in two places: a base `RitualOfSoulsStrategy` (join + soulwell, all classes) and a
`WarlockRitualOfSoulsStrategy` (base plus the cast trigger) in the warlock context. Strategy lookup
resolves through the class context first, so the warlock override wins for warlocks and the base
serves everyone else — no duplicated triggers. The fork adds it to every bot's defaults outside
battlegrounds (`AiFactory.cpp`); upstream PR #3007 ships it off (`nc +ritualofsouls` or
`Playerbots.[RandomBot]NonCombatStrategies`), so no default list there carries it.

**The caster is picked, not raced.** `go_soulwell` (core `go_scripts.cpp`) chooses the stone spell
from the *soulwell owner's* Improved Healthstone aura (18693 R2 / 18692 R1), so the talented warlock
must cast. Among nearby warlock bots with the strategy, a shard, and the ritual off cooldown, the
winner is: higher ritual rank (a Fel soulwell beats an improved Master one), then talent rank, then
lowest GUID. Only the winner scans members' bags; the group cast reservation stays as backstop and
must outlast the cached cast decision (8 s vs 5 s), or a stale yes recasts.

**Combat stops the channel.** A helper's portal click casts the ritual spell itself (29893/58887, a
60 s channel, effects ignored), as the warlock does. A bot entering combat while channelling it
interrupts it on that tick (`PlayerbotAI::UpdateAI`); else a click from before the pull channels
into the fight and blocks its walks.

**Nothing else may.** The soulwell needs the warlock and both helpers channelling together for about
5 s. The cast and the click `Clear()` the motion master: `melee` and `queue` formation leave a follow
generator that walks a channelling bot off. `RitualOfSoulsMultiplier` zeroes eating, drinking, the walk
back to a `stay` or `guard` spot and the walk to loot during the channel; never all of
`MovementAction`, since player orders (`follow`, `attack`, `summon`) are ones too. It also holds
`follow` off during a walk to the portal or soulwell. Not covered: a bot leading its own group, whose RPG
movement goes on.

**The soulwell hands out nothing beyond about 8 yd from its warlock**, players included: `go_soulwell`
casts the stone spell from its owner. That is for a core fix, not a workaround here. A bot refused there
keeps trying until the soulwell is gone or its master is over 40 yd from it. That distance counts only
for a master in the bot's group: test-run bots have the driver outside it, and would never get a stone.

**No walk wakes a mob.** The portal join and the soulwell walk are refused (`isUseful`) while the
straight line from the bot to the object passes, in 2D (a mob a floor away counts too), within an
idle hostile's `Creature::GetAggroRange` to the bot + 5 yd (a trailing pet, a bending path):
`"ritual walk wakes hostile"`, qualified by the object value's name, 2 s. Idle: alive, out of
combat, `REACT_AGGRESSIVE`, neither `IMMUNE_TO_PC` nor civilian, hostile to the walker;
`NON_ATTACKABLE` still counts, since Anub'arak drops it for a player inside 80 yd and then pulls on
proximity. The warlock counts only members whose walk to it passes too, else it channels for
nothing; its grid search runs only once the plain count qualifies.
25H 2026-11-25: a tank's walk to the portal passed 22.4 yd from Anub'arak (aggro 23) and pulled him
early in 3 of 6 re-pulls. Not covered: a patrol walking into the line after the check.

**Triggers are O(1); the scans sit behind cached values** (upstream's rule).
`"ritual of souls portal"` and `"ritual of souls soulwell"` (`Base/Value/RitualOfSoulsValues`,
2 s) cache `ObjectGuid`s; the warlock's `"should cast ritual of souls"` (`WarlockValues`, 5 s)
holds the caster pick and the bag count, and its trigger gates on own state first (grouped, no own
portal, ritual ready, shard). The soulwell's healthstone check is `UseSoulwellAction::isUseful`, not
the value: the warlock reads the value too and usually holds a stone. A ritual portal sits on its
caster's GO list (`Unit::AddGameObject`), so the portal value reads same-map warlocks'
`GetGameObject(spellId)` — no grid search, and never another map's lists (other thread). The
soulwell is *not* on that list, so it needs a grid search; each portal sighting stamps the group,
and the soulwell value searches only within 190 s of it (180 s soulwell + slack). A soulwell whose
portal no group bot saw is invisible. Don't use the ritual's cooldown as a "ritual happened" signal:
its on-event timing runs through `Spell::finish(false)` and `Unit::RemoveGameObject` and isn't
provable by reading.

Reusable patterns this established:

- **Move-to-GO then click**: `MoveTo` unless `go->IsWithinDistInMap(bot, go->GetInteractionDistance())`,
  the handler's own check (`IsAtInteractDistance` reaches farther, and that click is dropped), else
  `WorldPacket(CMSG_GAMEOBJ_USE) << go->GetGUID()` → `HandleGameObjectUseOpcode`
  (inline in each `RitualOfSoulsActions.cpp` action: a shared base class breaks SonarCloud's
  depth-5 limit; `EnterTwilightPortalAction` in `OSActions.cpp` does the same). A
  [locked GO](../engine/pitfalls.md#the-core-drops-a-handler-call-a-client-would-never-send) ignores it.
- **Cross-bot reservation** to stop a stampede: static map + mutex + expiry cleanup, keyed on the GO
  GUID for helper slots and on the group GUID so only one warlock casts, the shape of
  `soulstoneReservations` (`WarlockActions.cpp`).

**UX gotchas:** the `ritual of souls` chat command (trigger in `ChatTriggerContext`; other classes
lack the action, so the engine skips it) invokes the cast action directly, bypassing the caster
pick, but helpers only respond with *their* strategy on. It is lost while the warlock sits or moves.
Bots with a saved `nc` string (logged out while grouped with a real player) reload that list, so they
lack the default until sent `nc +ritualofsouls` once.

Ids (DBC-verified): Ritual of Souls 29893 R1 / 58887 R2 (Soul Shard reagent, 300 s category
cooldown, cooldown-on-event); portals 181622 / 193168; soulwells 181621 / 193169. The participant
requirement lives in the portal's `gameobject_template` row (`type = 18`,
`GAMEOBJECT_TYPE_SUMMONING_RITUAL`).

## Battle rez

With `BattleRezBossOnly` on, Druid Rebirth and a shaman's Reincarnation self-res wait for
`AttackersValue::IsInBossFight` (an encounter `IN_PROGRESS`, or a boss-flagged group attacker).
Soulstone self-res is never gated.

**Rebirth skips anyone who can still get up on their own.** It targets
`"party member to battle resurrect"`, which drops a corpse whose `PLAYER_SELF_RES_SPELL` is set
(Soulstone or Reincarnation pending). Two traps:

- The core does not clear that field on spirit release, so a ghost's value is stale: ghosts
  (`PLAYER_FLAGS_GHOST`) stay eligible.
- Filter in the value's predicate, not the trigger: `FindPartyMember` returns the first match, so a
  soulstoned corpse would hide a second one that needs Rebirth.

Out-of-combat rezzes keep the unfiltered `"party member to resurrect"`, deliberately: they cost
nothing, and a human holding an unclicked soulstone would otherwise never get one. Rebirth has no
reach prerequisite: `isUseful` already requires range, and the inherited reach follows the
unfiltered target, so it could walk the druid to a soulstoned corpse.

## Config

| Key | Default | Meaning |
|---|---|---|
| `Playerbots.BurstOnBossOnly` | 1 | Grouped bots hold burst for dungeon/world bosses instead of trash |
| `Playerbots.OffensivePotions` | 1 | Stock and use DPS offensive potions |
| `Playerbots.LimitGearExpansion` | 1 | Also gates the potion ladder by expansion |
| `Playerbots.BattleRezBossOnly` | 1 | Rebirth and Reincarnation self-res wait for a boss fight |
