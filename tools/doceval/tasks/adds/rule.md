# Targeting in a raid fight

### Targeting: the whole fight

A boss that owns target selection must zero `DpsAssist` and `TankAssist` **for the whole fight**, not
only inside the phase that motivated it.

**The failure mode**: a `choose target` action conventionally returns `false` once the bot already
holds its pick, which `DoNextAction` treats as FAILED (see
[../engine/action-selection.md](../engine/action-selection.md)) — so every settled tick keeps
draining the queue down to `dps assist` at relevance 50. `GeneralFindTargetSmartStrategy`
(`Value/DpsTargetValue.cpp`) ranks by attack range then remaining lifetime with **no current-target
preference**, so a fresh low-health add always outranks a boss. The bot takes the add, the boss
action yanks it back next tick, and it flips forever without landing a cast — in-game it reads as
bots jiggling on the spot. Noth is the case study.

**Whole fight** also rules out the subtler gate: zeroing only while the encounter's own target lookup
returns non-null. That reopens the hole exactly where the encounter node has nothing to say — on
Freya's lasher waves generic assist took over and the off-tank towed ten detonating adds into the
raid stack. Suppressing unconditionally is safe only if the ladder ends in a **terminal fallback**
(the boss), so no role is left nodeless — Freya's main tank had none and held her only because it
pulled her. Without one, an unconditional rule strands the bot with no target source, so gate the
rule on exactly `resolver != nullptr` and list the windows `dps assist` takes as known gaps (ToC,
[trial-of-the-crusader/README.md](trial-of-the-crusader/README.md#targeting-is-direct-no-raid-icons)).

**Healers are the exception: a ladder may give them nothing.** A targetless healer drops to the
non-combat engine (no mana cooldowns, potions, shields or Beacon) and only `dps assist` brings it
back. `raid healer engine` (`RaidHealerEngine.h`, its own strategy context without siblings, or the
raid's strategy would remove it, [pitfalls.md](../engine/pitfalls.md#names-fail-silently-at-runtime)),
added on every raid map by `ApplyInstanceStrategies`, keeps a bot healer on the combat engine in combat while the instance has
an encounter in progress, outside vehicles, and blocks `drop target` on a null target. Strategies that
leave healers targetless, so removing it strands them: Malygos P1, Lady Vashj P2-P3, the Lich King's
Remorseless Winters, Valithria after each portal, Sindragosa's P3 tomb hides, Yogg-Saron P3. Trash
and dungeons are not covered.

Every encounter picks each bot's target in code and attacks it ([ignis.md](../ulduar/ignis.md)).
Bots place no raid icon.

- **Settling and pets.** `AttackDirect` commands the pet on every call, since no generic strategy
  wires `pet attack`, then returns false once the bot is on the pick so lower nodes run. The
  trigger's pet clause sends back a resummoned, revived or drawn-off pet at no tick's cost.

- **An action that only writes state returns `false`.** Bookkeeping that returns `true` at
  `ACTION_RAID` costs the bot every cast, heal and formation move it owns
  (`MimironResetEncounterStateAction`, `MimironPhase1PositioningAction`).

**A bot with no target runs the non-combat engine, in combat too.** Only `AttackAction::Attack`
(which calls `ChangeEngine(BOT_STATE_COMBAT)`) or a pull enters the combat engine; `invalid target` is
true for a null target, and `drop target` (99) always switches to non-combat. There the bot buffs and
heals and never fights, without the combat-only mana cooldowns and potions. So **a veto that covers
targeting must be paired with a node that assigns one**: `DpsAssistAction` and `TankAssistAction` are
how a bot gets a target at all, and zeroing them with nothing behind them strands every bot — Vezax
did this for two pulls that ended at 99% boss health. The trace tell is a `covdef` with no `c`
engine. A rule wider than its assigning node strands the bot the same way in the gap, so key an
`OwnTargeting` predicate on `resolver != nullptr`. A fight that owns targeting and hands a healer none
strands it the same way (Yogg-Saron's phase 3 healers ran dry); in raid boss fights
`raid healer engine` covers that ([../raids/README.md](../raids/README.md#targeting-the-whole-fight)).

**A direct-attack action is the pet's only sender**: no generic strategy wires `pet attack`. Command
the pet before the "already on the pick" early return, and let the trigger also fire while the pet is
off the pick.

- `IsAssist{Tank,Heal,RangedDps}OfIndex(..., ignoreDeadPlayers)` **defaults to `false`**, which
  silently deletes a role when its holder dies. Passing `true` shifts indices past dead members and
  gives free auto-promotion.

- **`IsRanged()` includes healers.** With the default `bySpec = false` it is just
  `ContainsStrategy(STRATEGY_TYPE_RANGED)`, so a holy priest answers it. Any fixed ranged position
  gated on `IsRanged` therefore drags healers off heal range; use `IsRangedDps` when the intent is
  "the ones that only need to be in cast range of the boss".
