# Holding actions with a multiplier

## Multiplier semantics

Multipliers multiply, so independent gates AND together for free — the shared burst gate and a
per-boss lust gate compose with no coordination. Returning `0.0f` is the standard veto idiom, and it
is **final**: no later multiplier can hand the action back, so a rule phrased as "allow X here" only
works if nothing else already vetoed X. Encounter rules combine the same way, so two `OwnMovement`
rules with different `keep` families on disjoint predicates keep `Reach` for one duty and hold it for
another ([the Lich King](../raids/icecrown-citadel/the-lich-king.md)). Traces credit the veto to the first rule or multiplier that
zeroed it, in declaration order, so wiring order decides attribution.

`dynamic_cast` is the identification mechanism, and **must be narrow**: cast to the concrete action
(`CastMisdirectionOnMainTankAction`), never a shared base like `BuffOnMainTankAction` — that base
also carries Beacon of Light, Sacred Shield, Earth Shield, Thorns, Lifebloom, Renew, Power Word:
Shield, Fear Ward and Tricks of the Trade, a bug the Naxx work had to undo. A guard that zeroes
targeting while the target is wrong must exempt the encounter's own picker, or it vetoes the one
node that would fix the target
([Thorim](../raids/ulduar/thorim.md#the-arena-adds-and-what-to-kill-first)).
Unlike creator-name strings, a `dynamic_cast` mistake fails at **compile** time.

At scale, match on `getName()` instead: `CastSpellAction`'s constructor passes the spell name to
`Action(botAI, spell)`, so the name is a reliable identifier and does not require including 25 class
headers. Racials and trinkets follow the same convention (`"berserking"`, `"blood fury"`,
`"use trinket"`). A rule matches `getName()` too, so it lists the name a class reports, which pblint
resolves against the literal its constructor passes the base plus any suffix the base's `getName()` adds
(`tree form` reports `tree of life`, the paladin's `beacon of light on main tank` `beacon of light`,
`CastSnareSpellAction` appends ` on snare target`). A creators[] key also passes pblint, even when its class
reports another name: a rule listing `concussive shot` matches nothing. A name several classes report
(`cleanse disease`, `cleanse poison` and `cleanse magic` all report `cleanse`) vetoes them all: for
one, a narrow `dynamic_cast` multiplier on the concrete class (Rotface's `icc rotface self cure`).

**A multiplier sees the action's declared target, not its pick.** `Action::GetTarget()` reads the
value `GetTargetName()` names, by default `"self target"` (`CastSpellAction` overrides it to
`"current target"`). An action that picks its target in `Execute` therefore shows the bot itself and
passes any guard keyed on the target, which is how Anub'arak's guards let their own picks through.

**Test the action before resolving anything.** `Multiplier::GetValue` runs on every popped action that
passed `isUseful()`, so a multiplier that looks up a boss first pays that lookup for every rotation
spell that falls through — one Ulduar chain pass reached roughly 150 line-of-sight raycasts before
anything returned a verdict, and every verdict was 1.0. `MovementAction` and `CastSpellAction` are
**disjoint** families, so where everything a multiplier suppresses is one or the other, one
`dynamic_cast` each way up front replaces the whole chain for the common case. Encounter rules
enforce this order (see [../raids/README.md](../raids/README.md#encounter-rules)); a hand-written
multiplier still has to.

**Multipliers only apply on the queue path.** `PlayerbotAI::DoSpecificAction` goes through
`Engine::ExecuteAction`, which runs `isUseful()` and `isPossible()` and then executes — no multiplier
chain. So a guard can only ever silence nodes that arrive through the queue, typically the class
ones; anything an encounter fires directly is immune to it by construction. Build the encounter's own
suppression into the action, not into a multiplier that will never see it.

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

**A multiplier that leaves a bot one boss action needs that action's trigger in exactly the same
state**, or the bot runs nothing and stands still: the Blood Prince Council's plain Ball of Flame
victim did, its trigger also wanting Taldaram empowered. Derive both from one helper.

**A direct-attack action is the pet's only sender**: no generic strategy wires `pet attack`. Command
the pet before the "already on the pick" early return, and let the trigger also fire while the pet is
off the pick.

- **`AttackStop()` drops the victim and the swing, nothing else.** Auto Shot or a wand keeps firing
  from `CURRENT_AUTOREPEAT_SPELL`: interrupt that slot too. The `"current target"` AI value survives
  it — and that value is what the class rotation casts at and what `ReachTargetAction` walks to.
  Clear it explicitly: `context->GetValue<Unit*>("current target")->Set(nullptr)` (precedent
  `FelmystMeleeClearTargetAction`). Blocking re-acquisition in a multiplier cannot undo a target the
  bot has already picked up.

- **Pulling a pet off a target never sticks.** PetAI re-targets it through `OwnerAttacked` (every
  harmful spell the owner casts), `KilledUnit` → `SelectNextTarget` and `AttackedBy`. All three skip a
  passive pet, which still attacks while `IsCommandAttack` is set (`PetAI::CanAttack`)
  ([Yogg-Saron's Crushers](../raids/ulduar/yogg-saron.md#crush-is-a-5-cone-that-tracks-its-victim)).
