# Bot movement and casting

## A moving bot cannot cast

`PlayerbotAI::CanCastSpell` / `CastSpell` refuse **any** spell with a non-zero cast time while
`bot->isMoving()`. The `StopMoving()` calls that would let a bot stop and cast are commented out, so
movement versus casting is resolved purely by action priority.

This is the root of a whole class of "healers stop healing" bugs: Sapphiron's air-phase shelter
action at `ACTION_RAID + 1` recomputed an exact point every tick against a moving boss and player,
accepted arrival only within `0.35f`, and returned `true` right after a `MOVEMENT_FORCED` move, so
healers slid in place all phase and never landed a cast.

The fix shape is **reach-then-hold with hysteresis**: accept a generous arrival deadband, latch
"arrived", `StopMoving()`, and issue no further move until the bot genuinely drifts out. Return
`true` while actually moving (the action owns the tick; heals could not fire anyway) and yield only
once stopped. Do **not** lower the action's priority or widen the multiplier whitelist — the mechanic
must still outrank heals while the bot is unsheltered.

## A bot mid-cast cannot be moved at all

The mirror of the rule above, and it silently defeats every dodge in the module.
`PointMovementGenerator<T>::DoInitialize` returns without launching a spline when
`unit->IsMovementPreventedByCasting()`, and `DoUpdate` calls `StopMoving()` and returns early on the
same test. `Unit::IsMovementPreventedByCasting` is true for any `UNIT_STATE_CASTING` except a channel
carrying `IsActionAllowedChannel` — so instants are fine and everything else is not.

It is worse than "the move does nothing". `MovementAction::MoveTo` never stops a cast, so it returns
`true` and stamps `LastMovement` for a leg that never started, after which `IsDuplicateMove` refuses
the bot's own retry to the same spot for `Playerbots.MaxWaitForMove` (5 s); and the calling action
reads that `true` as success and holds the tick. The
node's verdict, the accepted-move record and the registered POINT generator all say it worked. Judge
a positioning node by measured displacement instead — Freya's Sun Beam dodge logged 158 accepted
moves in one pull while bots channelling Volley or Mind Sear went nowhere on 57-67% of them.

A dodge that must not be missed interrupts **before** it moves, and the two calls are not
interchangeable. `bot->InterruptNonMeleeSpells(true)` ends the cast inside the call, so a `MovePoint`
on the same tick launches. `botAI->RequestSpellInterrupt()` only sets a flag for a later
`UpdateAIInternal`, so the move issued this tick is still pinned — it is for scripts reacting to a
boss event. Gate the interrupt on `IsMovementPreventedByCasting()`, and decide it per mechanic:
clipping a cast every time a *survivable* hazard lands costs more than the hazard does. Kara, Gruul,
Magtheridon and Naxxramas already do this.

A bot mid-cast also runs **no triggers**: `UpdateAIInternal` yields while its spell prepares. So a
mechanic that punishes an ongoing cast (Mistress' Kiss) can only be answered from another bot's
tick, by `RequestSpellInterrupt` on the caster. A channel runs triggers but fails `CanCastSpell`, so a
caster mid-cast or mid-channel never kicks either (Yogg-Saron's Drain Life nudge).

`CanCastSpell` asks the target's immunity with no caster, so a friend in Divine Shield reads immune to
any friendly spell the core would land; cast without it (`algalon berserk hold`'s Righteous Defense).

`EncounterHelpers::UseNitroBoosts` refuses a bot mid-cast (`IsNonMeleeSpellCast`): a kite stops the
cast before it uses the boots.

- **`FleePosition` caps travel at `Playerbots.FleeDistance`** — `min(radius + 1, FleeDistance)`,
  default **5.0**, in `BestPositionForMeleeToFlee` / `BestPositionForRangedToFlee` — so `radius` is a
  request, not a distance, and a bot centred on a 10 yd blast steps 5 yd and eats it while the action
  returns `true`. It reads one hazard; for a non-tank melee with a target the candidate angles are
  perpendicular to that target or straight at it, and away-from-the-hazard is a candidate only while
  `isTanking`. `CheckLastFlee` then blacklists any angle within 45° of a recent flee's reverse for 5 s,
  so the second hazard of a volley usually yields `Position()` → `false` and the bot resumes attacking
  inside the blast. It also refuses outright while the shared `"recently flee info"` list holds a flee
  younger than `minInterval` (default 1000 ms), whichever action made it. Anything wider than ~5 yd, or
  arriving in numbers, wants `EncounterHelpers::FindNearestPositionClearOfHazards`
  (`src/Util/EncounterHelpers`), which rings outward to the nearest spot clear of *every* hazard.
  Freya's Nature Bombs, Detonating Lashers and Unstable Sun Beams were silently undodgeable until they
  moved onto it.
