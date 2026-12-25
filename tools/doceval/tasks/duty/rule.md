# Sharing out a job between bots

## Coordinating a raid with no shared state

Every bot has its own `AiObjectContext` and cannot see another bot's decision. Five mechanisms make
twenty-five of them agree anyway:

- **Derive, don't communicate.** A roster sorted by guid is identical on every bot. So is "rank by
  energy descending, guid ascending" — and that one **self-rotates**, because acting costs energy and
  drops the actor to the back of its own queue.
- **Latch per instance, not per bot**: a `RaidInstanceState<T>`
  ([../raids/README.md](../raids/README.md#per-instance-state)). Use it for phase, creature lookups,
  layout choices and any held heading. **Never `thread_local`** — `MapUpdater::schedule_update`
  pushes maps onto a shared queue with no thread affinity, so above `MapUpdate.Threads` 1 the pool
  hands the same instance to a different worker and each worker gets its own empty latch. The
  signature is one note per bot **per thread that ever ticked the pull** — identical rows that read as
  a bot re-deciding several times a second. A time-bounded **cache** of live world state is exempt: a
  rebuild on another thread recomputes the same answer. Only a **latch** is corrupted by being
  duplicated.
- **Read the world, not your bookkeeping.** "Has someone already done this?" is answered by the aura
  their action left behind, with its remaining duration as the timestamp. That survives a cast that
  silently failed and it counts real players in the group; a flag set on our own success does
  neither.
- **One helper, two readers.** When a trigger and an action both need "is this bot the one", they
  call the same function. Two derivations of the same predicate will disagree.
- **Anchor the derivation, not the bot.** "Nearest to me" gives every bot a different answer,
  "nearest to the boss" gives one — Hodir's shelter and Freya's parked spore are the same helper.
  Where fresh candidates keep spawning around the anchor, whoever acts on it **latches the guid**,
  since re-deriving each tick can flip the destination mid-walk; the rest still agree, because the
  latched one stays nearest while it closes.

Pitfalls in derived assignment:

- **A fallback that elects a lower-ranked bot needs hysteresis** against the higher-ranked one going
  free for a tick: a main tank is free whenever the boss drops his victim for a moment, and took
  Rotface's kite from a damage dealer for one refresh.
- **A greedy spread's stay-put cost counts the bots not yet placed** at their current positions, or
  the worst spot (the stack) looks cheap to the first bot asked.
- **A bot sharing a held slot must not mark it used** against its holder, or the holder is evicted on
  the next deal.

- `PlayerbotAI::CanCastSpell` builds its probe with `TRIGGERED_IGNORE_POWER_AND_REAGENT_COST` and
  whitelists `SPELL_FAILED_OUT_OF_RANGE` and `SPELL_FAILED_NOT_SHAPESHIFT`, so `isPossible()` never
  checks mana, rage, runes or form, and `CastSpell` never shifts form.
  **Resource and pacing gating must live in a trigger, not in the action**, and a readiness election
  or duty pick (who interrupts this cast, who Cyclones) tests the cost itself, and the form with
  `SpellInfo::CheckShapeshift(bot->GetShapeshiftForm())`, or a bear-only Growl, a stance-locked
  Taunt or Hamstring, or a cat or Tree of Life druid's Cyclone wins the pick and fails every tick. A
  known pet spell (Spell Lock) answers true before any cooldown or range check, and `CastSpell` casts it as the bot, so test the bot's own
  cooldown and range. `CanCastSpell` does refuse during the GCD (`Spell::CheckCast`, strict), so a
  pick made on it flips every GCD: test `GetSpellHistory()->HasCooldown` instead.

- `PartyMemberToDispel::Calculate` returns **one** target per tick, the first member holding any
  aura of the type, DoTs included, so N decursers all chase the same member and nothing prefers CC
  unless duty is split by index. `HasAuraToDispel` also skips auras with less than
  `DispelAuraDuration` (default 700 ms) remaining. A cure action asks `"<type> <spell>"`, which also
  skips members outside that spell's range; a cure trigger or raid multiplier asking `"<type>"` alone
  ignores range, so it can name another member than the action casts on: a multiplier vetting a cure
  reads `action->GetTarget()`.

- **A school lockout is a cooldown.** `SpellHistory::LockSpellSchool` (Counterspell, Spell Lock, Earth
  Shock) puts one on every known silence-type spell of that school, so a kicked mage's Counterspell
  reads as on cooldown, and a dispel or purge election must test the chosen rank's cooldown, or a
  kicked bot holds the duty through the lockout.
