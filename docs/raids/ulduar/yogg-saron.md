# Yogg-Saron

Code: stem `YoggSaron` (`src/Ai/Raid/Uld/YoggSaron/`), constants `ULDUAR_YOGG_SARON_*` (written `…_X` below), prefix
`yogg.`. Core: `boss_yoggsaron.cpp`. How a rule works is in its code; here is what it is for, what was tried and what
must not change. **User call** marks a choice only the user changes.

## Phase 1: Sara is friendly, and only Guardians can hurt her

Sara is friendly all of phase 1 and takes damage only from a Guardian of Yogg-Saron (33136): the Shadow Nova Sara each
casts as it dies (65719, 15 yd, a flat 25,000). So phase 1 is a counter, **ten kills on top of her** (240,000 health at
25 raiders; `creature_template`'s 199,999 gives a wrong eight, [scaled](../../engine/pitfalls.md#configuration)), and a
kill outside 15 yd buys nothing. Guardians have no movement script, so **where melee stand is where a Guardian dies**.

- **Sara, Yogg and the Brain are read off the instance script** (`YoggSaronFindNearestCreature`): no bot holds threat on
  them, so `"find target"` returns null ([pitfalls](../../engine/pitfalls.md#things-the-bot-cannot-see)) and once left
  all 21 nodes dead. That read is cheap, so a phase test belongs **ahead** of any hazard sweep. The other 200 yd reads
  are cached once per trigger pass and read live in actions and multipliers, where an earlier action can have changed
  them.
- **The pull is `GetBossState(BOSS_YOGGSARON) == IN_PROGRESS`** (`BossStateGateLive`), 5 s after any player comes within
  90 yd. Neither her presence (findable from instance creation) nor her combat flag (19-24 s late) is.
- **`YoggSaronPhase` is the single phase read**: 1 Sara, 2 Yogg with Shadow Barrier, 3 Yogg without it plus the Brain.
  Sara lives into phase 3 at 1 health, so "Sara is alive" is no phase test.
- **Phase 1 positioning starts at the door, at the pull**, Guardian up or not, for any bot inside `…_P1_DOOR_RADIUS`
  (120 yd): from 90 yd, bots that had walked back stood out there all phase 1. Spacing, control, nova covers and the
  focus re-pick wait for `YoggSaronInPhase1Room` (69.3 yd). Combat is no gate: the instance is in combat from ~10 s.
- **The walk-in does not wait for a real player** (user: a strategy runs the same code with or without one). Waiting
  left four bot-only pulls outside while 7-8 Guardians piled up.
- `IsBotMainTank` is false for **every** bot while a human holds main tank: use `IsDesignatedBotTank`.

## The two spells that wipe P1

| Spell | Shape | Answer |
|---|---|---|
| Shadow Nova 62714 / 65209 | instant, on a Guardian's **killing hit** (it dies 100 ms later); DBC 15 yd but **16.2 measured** | ranged and healers stand off; melee mitigate and hold their ground, only a Fervor holder leaves |
| Dark Volley 63038 / 65330 | 1.5 s cast, 35 yd. 25-man **normal** casts 63038: test both ids | interrupt it, distance is no answer |

Nothing interrupts or outranges the nova once the Guardian takes that hit in the stack, and its kill zone is Sara. The
nova leads with few Guardians up, Dark Volley once 14 are. `yogg-saron dark volley` offsets each interrupter by its
index; its trigger answers for **this** bot only (a caster in its own reach, unclaimed), since a bot that claimed the
tick and found nothing in reach wasted 63 of 92 attempts.

### The nova's tail, and shadow resistance

**Plan against the tail.** Pools run 23,387 to 30,549; the median hit is ~17,500, the worst 25,025 with the raid's
shadow resistance and 26,692 without. **`…_NOVA_EXPECTED_DAMAGE` is 28,600**, the smallest figure consistent with every
death: a paladin died from a full 28,582 on a recorded 26,692, as 65209's two damage effects outrun the one row the
trace records.

**Keep 130 shadow resistance up; losing it uncovers the unresisted roll** (the mean barely moves, the floor goes). The
aura 48943 and Prayer of Shadow Protection 48170 are both 129 on aura 143, which takes **the highest, never the sum**,
so the aura slot is worth spending only where something beats 130. **Aura Mastery does** (+100% for 6 s: 260), so the
aura goes to the paladin that has it.

- `IsYoggSaronShadowAuraPaladin` elects the lowest-GUID **bot** with Aura Mastery (a bot can't double a human's aura);
  it holds the aura, and its other auras and class Aura Mastery node are blocked. The trigger tests its **own** copy.
- **The other paladins keep off the slot** (`yogg-saron shadow aura other hold`): copies from two casters coexist and
  only the strongest keeps its effects ([pitfalls](../../engine/pitfalls.md#detection-that-never-fires)), so three on
  48943 ping-ponged 207 times and the elected press doubled nothing.
- Both end on `roarExpected` (phase 3), where Aura Mastery goes with Concentration Aura.

**An instant that empties a bar is mitigated or not survived**: healers out-healed the melee 1.7 to 1 and two novas in
one tick still killed eight from full.

### Sara's Fervor and Sara's Blessing

**Sara's Fervor (63138) makes the nova a one-shot**: +100% damage taken for 15 s, DBC only (the core is silent), not
dispellable. A holder leaves on the widest gate anyone gets, a Guardian under **50%** (`…_FERVOR_NOVA_HEALTH_PCT`):

- not tighter: at 20% the warning came under the ~2.5 s walk in 30 of 98 novas, at 50% in one;
- not wider: "every Guardian in reach" held on 100% of melee ticks, dodged nothing and woke Guardians 20-30 yd out;
- **the hold travels with the gate** (`yogg-saron phase 1 walk guard multiplier`): 11 of 40 runs ended with a Guardian
  inside 22 yd and none under 50%. Watch where an unheld holder ends up.

**Sara's Blessing (63134) heals 27,000, then ticks ~40,000 shadow over 20 s**, undispellable: it kills nobody alone but
leaves the holder unable to take the next nova.

**The back line ignores a low Guardian the tank still holds on the stack** (`YoggSaronGuardianOnTheStack`) and dodges
one that has left it, whoever either is hitting. **So a back-line dodge never lands inside the band's inner edge**
(`…_P1_BACK_LINE_INNER_EDGE`, 20.5 yd): unbounded, half of them did, and 40 of 83 back-line nova hits fell on a bot
standing where one left it.

### The nova cooldown ladder

Cuts **multiply** and none of these shares a `spell_group`: Pain Suppression over Shamanistic Rage is 58%.

- **The estimate is one figure, read and never copied** (`YoggSaronNovaDamageEach`: 28,600, or 25,740 at 130+
  resistance). A raid count spelt as its own product went unreachable once the resisted figure changed, and Divine
  Sacrifice was held all fight. **Plan an unresisted bot against the unresisted hit** or the gate never opens.
- **Only a chained nova is worth a raid cooldown or external** (`YoggSaronNovaChained`): two low Guardians in reach (one
  on a Fervor holder), a Blessing holder, or a Guardian death in the last **6 s**, since a pair goes off one after the
  other. Not 10 s: Guardians die every 7-10 s. One nova reads lethal on almost anybody, and 5 of 7 externals went before
  anyone died.
- **Two health gates, and the tighter decides whether to spend**: under **10%** a Guardian goes off a median 1.2 s
  later, so own buttons and externals go there; **20%** and its 12 s window are Divine Sacrifice's alone. At the wider
  gate the raid emptied eight cooldowns on one mild nova.
- **`needMs` counts down to the nova** (`YoggSaronNovaNeedFrom`;
  [picker](../README.md#defensive-windows-and-threat-brakes)): 4 s from the first read under 10%, then 1 ms once
  overdue. Not 5: a 5 s button cast on the stamping tick reads short and the next goes on top. Not 0, which stands the
  button down. The first read is stamped room-wide by every bot's tick.

In relevance order, since one cast covering 25 beats any single bot's own:

- **`yogg-saron nova raid cooldown`**, once three of the stack are threatened: **Aura Mastery first**, which costs the
  caster nothing, then Divine Sacrifice through its class node, so `cancel divine sacrifice` stays its continuer.
  **Claimed per Guardian**, not for 10 s of wall clock: that left the second of a 3.2 s pair uncovered.
- **`yogg-saron nova defensive`**: the bot's own (`NextMagicDefensive`), by **spell id**, shortest cooldown first, never
  two at once: Anti-Magic Shell by name never cast
  ([pitfalls](../../engine/pitfalls.md#names-fail-silently-at-runtime)). **A rogue Feints first**: 48659 is −50% on area
  damage (aura 229), 10 s cooldown, and stays out of the shared table, whose callers also plan single-target hits.
- **`yogg-saron nova external`**, claimed per Guardian (per victim, four Hands of Sacrifice went in 15 s): to whoever
  the nova leaves furthest past dead **after their own button**, a Fervor holder first. Hand of Protection is out:
  physical only, and it sheds threat. **Hand of Sacrifice only while the caster outlives its own nova plus the 30%**.
- Both count **melee and tanks only**: the back line stands outside the blast by design. Each claim is taken **after**
  the caster has something castable.
- **A human holding a Guardian is called** ([calls](../README.md#calls-to-human-tanks)): Anti-Magic Shell at 10%, any
  other button at 20%.
- **`YoggSaronNovaHold` keeps the class triggers off all of it** for phase 1 and after it while a Guardian lives inside
  `…_P1_ROOM_RADIUS`; they fire on "I am already low", after the nova. Tanks and the back line keep theirs.
- **Deliberate gap**: a dps warrior has no row (Shield Wall needs a shield, Last Stand is a protection talent, Enraged
  Regeneration heals over 10 s).

### Melee mitigate in phase 1, and leave after it

**Stepping the smallest pools out of phase 1's novas was measured and rejected**: 44 of 74 step-outs took the nova
anyway (lead 0.6-3.5 s against a 2.5 s walk), their destination woke 25 of 85 Guardians, and each extra one is another
nova. Melee under 26,000 lost a median 62% of the bar. Every melee death was a Fervor hit or two novas 2.7 s apart,
which is mitigation's job. Without it the next pull had the fastest phase 1 of seven.

**After phase 1 every melee leaves whatever its pool, and only a tank stays in**: walking out would only drag the pile
along.

**A battle rez waits for the handover** (`yogg-saron battle rez hold`): nothing re-buffs in combat, so rezzed bots came
back on 83-87% bars and died to one nova. Reincarnation is out of every rule's reach. **User call**: left alone.

- **A bear tank Rebirths once, in phase 2. User call** (`YoggSaronTankRebirthCorpse`): no Guardian or Crusher on it,
  none within 11 yd, no other druid tank out of form; a tank first, then healer, melee, ranged.

**The station band is the Fervor holder's destination** (`HazardSet::preferred`): it costs no summon of its own. Don't
add the ranged blob to that test (0-2 acceptable points of ~200) and don't widen the tolerance: ±1.0 *is* the band. Not
the tank, nor a melee healer (`IsMelee` is `!IsRanged`).

### Facts the spells do not show

- Divine Guardian's raid-wide 20% works (70940, through talent 53530; it appears nowhere in the core's source or SQL),
  and Divine Sacrifice's split is survivable: no caster went below 62%. That damage skips the paladin's own cuts.
- Cloak of Shadows nearly removes a nova: area spells roll to hit, and 65209 has no always-hit flag.
- **The Guardians outlive phase 1 and keep the explosion**: nothing despawns them, only spawning stops. So the cooldown
  nodes and phase 2 spacing follow the Guardians, never the phase; gated on it, one pull lost eleven raiders in 3 s.
  `AppendYoggSaronTargetExclusions` reaches only `TargetValue` pickers, not the phase 2 resolver.

## Ominous Clouds

Six clouds circle Sara at 2.0 yd/s, measured at **15.3 / 20.9 / 27.4 / 41.4 / 48.4 / 54.1 yd**. **The code's orbits
(`…_CLOUD_ORBITS`, 11.6 / 21.4 / 31.2 / 41.0 / 50.9 / 60.8 at 3.0 yd/s) are stale**, and so is everything derived from
them: the 2.8 yd cloud-free circle, the 3.1 yd pile leash, the 69.3 yd room, the station's band, the `yogg.cloudreach`
labels. By the measured ones nothing reaches inside 6.8 yd and the 21.5 yd station sits in reach of orbits 1-3. **User
call**: positions move to them one navprobed change at a time, the melee core first.

- **A cloud summons on any player within 8.5 yd, not the script's 6** (both object sizes added,
  [reach](../../engine/raid-mechanics-lessons.md#range-and-reach)); pets can't trigger it. The Guardian appears exactly
  10 s later (63031's period) and **the cloud re-arms**: a bot that stays summons one every 10 s. The two inner orbits
  fire only on player contact. Avoiding clouds starves nothing: Guardians also come every 20 s, down to 10.
- **The station costs 4-5 of a phase's 14-17 Guardians. Not a defect; do not re-audit.**
- **Nobody dodges a cloud**: every radius past the core is inside some orbit's reach, so a clear spot is under a cloud
  seconds later. With the trigger widened to 18 yd melee lost 43% of their damage and raid dps fell from 97.5k to 74.0k.
- **The cloud circle (9.5 yd) is a filter**: step off one the bot stands in; land in none, now or 6 s ahead along its
  orbit (`…_CLOUD_LEAD_MS`, which has to outlast a ~5.7 s crossing); in phase 1 only, reject a walk passing inside one.
  All of it stands down for [the handover](#the-handover).

**Nothing may jump in this room** (`yogg-saron displacement guard multiplier`):

- Blink and Disengage all encounter; every `CastReachTargetSpellAction` plus `killing spree` in phase 1, the whole
  family, since a partial veto only moves the problem down the Fury chain. They return in phases 2 and 3,
- except **onto the Brain**, which hangs 25 yd over its floor (a druid stood in the air 23 s until charmed), and **onto
  a live Crusher whose stun does not hold**: a gap-closer is no `ReachTargetAction`, so the movement guard misses it,
  and a bot tank died that way in 6 s with every button ready.
- **Only the cat's leap strands**: Warrior Charge and Intercept path to the target's ring on the floor. So `yogg-saron
  brain charge` casts them itself on the way in (Brain targeted, `rti` `square`, 8+ yd gained) and clears `last
  movement`; cats get `yogg-saron brain dash`, in the Chamber only without Nitro boots.

## The spacing nodes

Each phase puts everything it dodges into **one** node, since two at one relevance trade ticks
([shapes](../../engine/raid-mechanics-lessons.md#movement-that-oscillates)). Yogg's own rules:

- **Trigger and clear thresholds apart**: nova 17 → 20, ray 9 → 11 and its leg 6 → 8, Malady 14 → 15, Crush arc ±8° →
  ±14°. **Every circle the action clears must be read by the trigger too**, or a bot standing in it is never asked.
- Phase 1's retry keeps the nova circles and gives up the clouds; phase 2's keeps the Crush wedge and Malady and gives
  up the rays (Crush killed 4 over 19 hits, rays 1 over 11).
- **`preferNear` is `…_MIDDLE`, not the bot**: a bot bias is a no-op tie-break on a ring; a middle bias makes a
  sidestep.
- **A melee move keeps the bot in its own swing range**, or `reach melee` hauls it back (252 times in one pull). Only
  toward a target on the stack: farther out the dodge *is* the chase, onto the innermost orbit.
- `set.preferred` is dropped when nothing satisfies it, so a bot in a hazard still moves. Phase 2 prefers a spot in
  reach of the target: without it reach and spacing traded the bot 1565 times.
- **A Death Ray or Malady dodge cuts into a walk in flight** (`OverridesWalkInFlight`), these only: a wedge or the ring
  cutting in too would trade every tick with the detour. **It never walks closer to a ray**
  (`YoggSaronRouteClearOfDeathRays`): rays turn every 1.6 s. The generic `avoid aoe` is blocked within 14 yd of one
  ([its defects](../../engine/pitfalls.md#things-the-bot-cannot-see)).
- Phase 2's cap from the middle is 55 yd: phase 1's 35 rejected every outward candidate at the tentacle ring (41-48 yd)
  and turned a sidestep into a walk along the wedge. It sweeps 35 yd, since a wedge is left sideways.

### Movement guards

`YoggSaronMovementGuardMultiplier` closes only the windows where the generic reach or `set behind` is wrong, since reach
is the only way a bot closes on anything:

- a walk to range that meets a Death Ray ([below](#the-death-orb-is-not-the-hazard)); `reach party member to heal` is
  exempt from all the others;
- the walk out of the knockback ring, for phase 1 and the 6 s after it;
- inside the ring in phases 2 and 3, at exactly the radius the spacing trigger fires at: a wider band leaves a ring
  where neither moves anybody;
- `set behind` whose spot or line touches the ring; a melee bot's reach onto a live, unstunned Crusher;
- in phase 1 a melee dealer's `set behind` whose nearer spot, the one it takes, is past `…_P1_PILE_LEASH`: the leash
  walked it back, 234 times a pull;
- **nothing under z 300**, which is load-bearing: the brain room's middle is 2.3 yd from the platform's in 2D.

**A reach veto needs a mover in its place** ([pitfalls](../../engine/pitfalls.md#movement-that-silently-no-ops)):
zeroing reach while a skull was in arc left five bots standing for 50 s. Make the moving node unable to leave the bot
where reach would undo it, and skip the veto. `MoveAwayFromCreatureAction` was rejected: no throttle, no latch, and it
maximises distance every tick.

**Two generic movers own feet in phase 1, so both are guarded:**

- **`reach melee`** (and `reach spell` for whoever fights from the pile) is zeroed for a target outside the leash
  **while a bot tank is alive to fetch it**, or a dead tank strands every melee.
- **`reach spell`** is zeroed for ranged and healers: the station fetched them back 0.3 s later, 129 times a pull, from a
  target that walks to Sara by itself.
- **`flee`** is zeroed for ranged and healers: its 3 yd escapes nothing and 96.4% of 957 moves ended further from the
  band. Below the platform it is zeroed for all but hunters.

**Who dodges what in phase 1**: a nova only by a bot that would not survive it, i.e. ranged and healers when a low
Guardian is **chasing them**, and a Fervor holder. Running from every Guardian scattered the raid to the rim.
`GetYoggSaronNovaThreats` owns that rule; `YoggSaronNovaNearby` is the opposite read, who is about to be hit regardless.

**A Fervor run has to end out of reach, not at the edge**: `yogg-saron phase 1 walk guard multiplier` zeroes the
station, the leash (not its handover walk), reach and `set behind` for a holder while a Guardian at 50% or less is
within 22 yd. Past phase 1 the same radius holds **any** bot, the body detour and `combat formation move` included: four
healers clear of a leftover were walked back to 4.8 yd by the detour. **Walks back wait for a cloud to pass**
(`YoggSaronWalkCrossesCloud`): each step of the leg is paired with where the clouds will be by then; every cloud against
the whole leg would refuse nearly every route.

### Stations

**Ranged and healers stack on one spot, (1958.78, −25.587, 324.889)**, 21.5 yd due west of Sara, outside the nova, 1.0
yd either way. A blob under 13 yd across costs one Guardian per cloud pass, so stacked with a 5 yd radius is right here.
The parked latch widens only the stack radius, never the band. Orbit 3 would cost less but is past spell range.

**Melee and tanks are leashed to Sara, not stationed on her**: past `…_P1_LEASH` (**6.5 yd**) a bot walks back and is
released at 2.8. **Why 6.5, not 15**: the back line stands at 21.5 and the nova reaches 15, so a Guardian dying more
than 6.5 yd out catches everyone (22-24 players against 9-10). **A melee that is neither tanking nor healing gets 3.1
yd** (`…_P1_PILE_LEASH`), as a foot past it wakes the inner orbit: 10 of 10 melee-foot wakes in one pull.

**A Guardian's combat reach is 4** (0 before core `2026_11_06_01`):

- **Read a Guardian by its centre** (`GetExactDist2d`): `GetDistance2d` read them 10.5 yd out as on the stack, and 7 of
  10 deaths 8-10 yd out caught the back line, 2 of 73 inside 5.5. The phase 1 AoE hold keeps the edge read, as a
  player's area spell adds the target's reach.
- **A standing Guardian waits 2-6.2 yd off its tank**, so a tank inside its leash held them out to ~12 yd. A bot tank
  holding one off the stack walks 1.5 yd past the middle, opposite the lowest (`yogg.p1pull`).

**The cloud dodge aims back at the cloud-free circle** for melee and the tank (not melee healers), trying the middle on
the bot's own bearing first: candidates on rings round the bot are 7.8 yd apart at 20 yd against a 5.6 yd circle. A
finer grid would quadruple the map queries. Left out, the tank dodged to 18-29 yd and woke Guardians.

## Targeting is direct, never a raid icon

`yogg-saron set dps priority` owns every non-tank's target for the whole encounter, with an `OwnTargeting` rule on the
same read (`YoggSaronEncounterActive`, [why](../../engine/action-selection.md#multiplier-semantics)). A **human's** mark
still wins; `rti` is only a per-bot room tag. A direct `Attack()` has no distance cap, only line of sight, which is what
makes the Brain reachable.

- **Never a target above z 340** (`YoggSaronAbovePlatform`; nothing bots fight here stands over 334): Thorim's Captured
  Mercenary Soldiers can chase a healer and hang at z 380-420 over the platform. Through the `dps target` fallback 14
  raiders climbed to them and pulled Auriaya, whose own floor rule then teleports everyone below z 410 up to her. One that
  gets down is fought when nothing else is there.
- **Phase 1**: one Guardian for the whole raid, no two deaths inside 6 s, never beside a lower one
  ([below](#threat-the-redirects-are-fine-the-taunt-budget-does-not-stretch)). A double nova killed all eight melee in
  16 ms.
- **Brain level**: Influence Tentacle, other illusion add, the Brain.
- **Boss room**: leftover Guardian of Yogg-Saron, marked Immortal Guardian (36064, only with Thorim), Immortal Guardian
  (33988), a Constrictor holding somebody, Crusher (**ranged only**), Constrictor, Corruptor, Yogg. The leftovers lead:
  they keep Dark Volley and regenerate to full the moment the raid takes a portal.
- **Phase 3: ranged kill Guardians, melee stay on Yogg.** Ranged take a leftover Crusher first (below the Guardians
  nobody hit one and it kept Diminish Power up for half the phase), and only a Corruptor or Constrictor their station
  reaches: all nine once walked through the pile toward one 83 yd out. Pets take the rest.
- **Ranged keep their own DoTs on Yogg. User call** (`yogg-saron phase 3 yogg dot`), cast past the resolver, never
  during a gaze (the cast turns the bot to him). Living Bomb and Devouring Plague only when missing: a refresh skips the
  bomb's explosion and restarts the plague's timer. Worth ~1% of Yogg a phase.

**Nobody hits a Guardian a tank does not lead on** (`YoggSaronGuardianThreatAllows`; `YoggSaronThreatGate`, native
test): a fresh one has a threatless first victim, and a taunt hands the tank only the top threat there is, next to none.
A non-tank starts under 0.8 of the tank's threat, keeps on under 0.95, and always leaves one landing (15k; nine in ten
ranged ones are smaller) under 110%, the takeover in melee reach: the ranged stand in it too. With no tank alive it
opens. A bot held off drops a tier.

**That margin alone (20k) was tried for two windows and backed out**: raiders killed by such a Guardian fell 23 → 4, but
Guardians stayed fuller and boss kills fell. The taunting tank had cast nothing at it in 169 of 288 turns, so the raid
waited on threat nobody built. Now the tank [builds up first](#the-tanks-in-phase-3).

**A tier is picked lowest-health first and then held outright**: an order that flips resets every swing and cast in the
raid. Exceptions: phase 1's shared focus, a much lower leftover, phase 3 ranged without Thorim (heaviest pile). Other
tiers go nearest first and switch inside a tier only to a target 10 yd nearer.

## Threat: the redirects are fine, the taunt budget does not stretch

**Do not re-investigate whether bots redirect threat in phase 1: they do, correctly** (Misdirection, Righteous Defense,
and Tricks on a melee dps when the tank already out-threatens the rogue). None of it governs the Guardians the raid is
not on: about **one taunt per Guardian death**, so spend it on the one whose death location decides the phase.

**`yogg-saron guardian control` runs in phase 1**: it holds the tank inside the 2.8 yd circle and taunts the raid's
focus first, skipping a Guardian already inside the leash or walking at a tank, and **nothing past 30 yd**. An
unreachable aim sticks ([casting](../../engine/action-selection.md#casting)): lowest health anywhere aimed 12 of 15
taunts at 45-57 yd and never finished phase 1. **It ends on an attack**, in melee reach only, so holding the pile is
never a walk off the middle, **and runs while the tank's target is a Guardian the gap or chain holds**, since `tank
assist` keeps an explicit main tank on its target. **Area damage cast round the focus outlives its drop into the hold.**

**So phase 1 has one focus per instance, `YoggSaronPhase1Focus`**, attacked by every non-tank. Per-bot kill orders split
the raid (two died 17 ms apart) or burned a Guardian 16 yd out. `YoggSaronPhase1GuardianPreferred` orders both focus and
taunt, so they can't disagree.

- **Park floor**: a Guardian outside the leash is worn down only to **35%** and dropped, pets too, no `dps target`
  fallback. It covers the ~12 s fetch against splash. Off without a living bot tank, and off in the handover, where
  nothing fetches.
- **A free Guardian under 30% and lower takes the focus back, all phase 1** (`YoggSaronLowGuardianTakesOver`); working
  the next one meanwhile is a **user call**. Kept to the handover, 12 of 13 pairs under the gap came from a free one
  bleeding out.
- **Nova gap**: for 6 s after any Guardian dies, one below **30%** is not killable. It buys ~3 s: splash takes 3-3.9%/s.
  It can't cover a simultaneous pair.
- **Nova chain**: 65209 also hits Guardians within 15 yd for ~2.7% of their health, so one at 3.5% or less dies in the
  same tick. One below 30% is not killable while a lower one stands within 18 yd. The lowest is never held.
- **AoE hold** (`yogg-saron phase 1 aoe hold multiplier`): a non-tank's area damage while a Guardian other than the
  focus is below 30% within 10 yd of the middle or the focus, keyed on `HitsNeighbours`: the `Aoe` threat type let
  Divine Storm, Whirlwind and Multi-Shot run. The resolver also cancels a running area channel. **Tanks are exempt**:
  held too, the Guardians turning off a tank doubled.
- **Splash pairs**: 7 of 12 Guardian deaths a pull are splash, so the higher half of a low pair is taken out of every
  dps, dps-aoe and attacker picker (`AppendYoggSaronTargetExclusions`), never out of `TankTarget`. The guid breaks a
  health tie so one is always free to die.

**A bot tank keeps its tank form all fight** (`yogg-saron tank form hold`): the druid class nodes shifted a bear out 127
times in 20 pulls to buff and dispel.

## Crush is a ±5° cone that tracks its victim

`64146` is a self-buff in the Crusher Tentacle's constructor firing **`64147`** (25-man `65201`) on every melee swing:
physical, 23 yd, and a `spell_cone` row makes it **±5° off the tentacle's current facing**
([pitfalls](../../engine/pitfalls.md#arc-and-geometry-defaults)). It appears nowhere in the server's `.cpp`. The danger
is being **collinear with the tentacle and whoever it is hitting**; melee range exempts nobody, and inside 2.0 yd the
cone test never runs.

- **Ranged dodge by angle**: any spot within 25 yd of a live Crusher and inside its arc is rejected. The bot being hit
  is exempt from the wedge; leaving the reach is what stops it.
- **At melee range no angle works, so melee do not target the Crusher** (`IsAllowedTarget` rejects 33966 on `IsMelee`,
  not "admits on `IsRanged`": healers stay eligible). With ranged dodging, Crush damage had doubled on melee. **Named
  risk**: two concurrent Crushers is −37.6% raid damage and means the trade failed; the fallback is barring melee only
  while another tentacle is alive. Melee left with **nothing** in phase 2 is deliberate.
- **A tank is melee too**: one took 53 of a pull's 59 Crushes. The resolver owns a tank's target in phase 2
  (`YoggSaronTankTargetOwned`), and that window must match what the resolver and guardian control cover, or a tank has
  no target source.
- **The tentacle cannot be tanked or steered**: any white swing resets its threat list and makes the hitter its victim.
- **Area damage reaches a Crusher the resolver never hands out**: each Diminish Power cast zeroes its threat, so a
  bear's Swipe beside it took it and Crush coned four in 4 s. `yogg-saron crusher area hold multiplier` zeroes harmful
  area actions (`IsRaidAreaDamage`, named buffs such as Bladestorm and Sweeping Strikes included, plus Maul, Hammer of
  the Righteous, Heart Strike, Avenger's Shield) within its melee range + 2 yd. From outside the reach they stay.
- **Shattered Illusion (`64173`) is the one exception**: stunned, it neither channels nor swings, but keeps its victim
  and swings the tick the stun ends. So melee and pets may hit it only while Induce Madness has over 4 s left and the
  Brain is over 35% (`YoggSaronCrusherStunHolds`); then they drop it and leave its reach.
- **An unoccupied Crusher cannot Crush at all**, so a wedge is raised **only for one with something inside its melee
  range**.

**`yogg-saron pet guard` keeps pets out of the reach**, measured from each pet, and never claims the tick. Pulling a pet
off is too late (it stays the victim while it walks out) and never sticks: PetAI re-picks the Crusher
([pets](../../engine/raid-mechanics-lessons.md#crowd-control-and-threat-on-adds)). So it **hushes** a pet whenever it or
its owner targets such a Crusher and drives it to another add; the stance comes back once safe, only for pets this node
hushed. It is a per-tick node, not a latch: an uncommandable guardian can walk back in. `yogg-saron crusher pet spell
hold` blocks `pet acid spit` and `shadowfiend`.

- **In phase 3 the pets kill the leftovers** (`YoggSaronPhase3PetLeftover`), proper pets only, none within 25 yd of a
  swinging Crusher.
- **Without Thorim they skip a spent one** (`YoggSaronPetLeftoverSpent`), outside the ranged station's reach and holding
  nobody: over 40% where a staged lane's heal reaches it (each heal undoes ~45% of pet damage), or a Corruptor over 50%.
  **User call**: far ones held the pets 53-99% of their time to Yogg's 12%.
- **Without Thorim a pet with no leftover hits Yogg. User call** (`YoggSaronPhase3PetYogg`): no Guardian can die. It
  waits while a swinging Crusher stands within 25 yd of his back. Both sends stop the pet first: `PetAI::CanAttack`
  leaves a live victim only for its owner's selection.

**For ranged and healers the reach itself is the hazard** (melee range 10.83 yd at the old reach): inside it a ranged
bot hits the tentacle in melee, becomes its victim and is Crushed from full. So phase 2 spacing adds every live Crusher
as a circle of 13 yd (trigger 11), with no victim exemption and no swing gate. Melee get it only for a stun about to
lift.

**The phase 3 ranged station dodges for itself**, being a forced walk spacing cannot cut: a Crusher 7.3 yd from it
killed seven when the stun lifted. `YoggSaronPhaseThreeSpot` gives the first of the ranged spot and four standbys turned
±15 and ±30° round Yogg that is 18 yd clear of every live Crusher.

## Diminish Power is why the Crusher dies first

`64145` is a 5-minute channel, **−20% damage done raid-wide, multiplicative across tentacles**, unkickable, ignoring
line of sight. So the Crusher is the **top** target for every ranged and healer (2.0M in 25-man, 25-34 s against a
respawn of 45-54 s falling to 25-30). **A cast skips anyone underground, but the brain team carries its stacks below**
until each channel breaks.

- What stops it: a melee hit or melee-class spell (~1.5 s, never during its cast), Shattered Illusion, or its death.
- **Judgement no longer breaks it** (core `fe0e00d8e`), only a seal hit landing with it, so `yogg-saron diminish power
  judgement` breaks nothing by its own hit.
- **So a bot tank breaks each channel the team carried down, once, and steps out** (`yogg-saron diminish power break`,
  `ACTION_RAID + 1.75`): the re-cast skips the team. **User call**: without waiting for the rest of the team. It takes
  the bearing with the fewest raiders in the cone, one white hit and one instant strike (a strike alone leaves the
  victim to threat, usually a ranged, and it re-casts at once), then leaves to 14.5 yd. With no bot tank nobody breaks
  it.
- **Read the channel off the aura, never off cast starts**: a break followed by Crushes leaves no cast row.

## Phase 2: the body is a wall, and the portals run on a clock

**Yogg's body knocks players away once a second, permanently**: 64022 fires 64020 at 14 yd from z 329.4, a **13.26 yd
horizontal ring** with no reach bonus. It costs melee nothing (melee range on him is ≈ 22.8 yd, `CombatReach` 20, 30
before core `2026_11_06_01`); **crossing it is what costs**, and 42% of portal walks came within 12 yd.

- The ring is a standing hazard circle in phase 2 and 3 spacing. Every walk to a fixed spot goes through
  `YoggSaronBodyRoute`: the spot, or one waypoint at 24 yd on the bisector of the shorter arc. A bot already inside is
  exempt. **Its progress latch is keyed on the spot, never the waypoint**, which moves as the bot walks.
- **`yogg-saron body detour`** (`ACTION_RAID − 1`) covers the walk at a target: a reach leg stops half way
  ([pitfalls](../../engine/pitfalls.md#movement-that-silently-no-ops)), and half way across the room is the body, so
  eight ranged landed at 7.6-9.4 yd. It asks where the walk **goes**: where the bot stands is a tick too late. It skips
  a target inside the clear radius, tests reach with combat reach, and stands down for a bot holding its [portal
  spot](#portals).
- **Phase 3 keeps the body**: unhandled there it had fifteen times phase 2's launches, as the brain team surfaces west
  of Yogg and the melee spot is east.

### The handover

**The ring arrives 18 s after Sara dies, on top of the melee pile**, and the phase reads 1 throughout. **Yogg without
Shadow Barrier is the whole window** (he is findable while invisible), latched as `YoggSaronHandoverState`; the Brain
tells it from phase 3.

- **The tanks drag the Guardians to `…_HANDOVER_TANK_SPOT` (1973.315, −5.246, 324.889)**: at the station's radius, 25 yd
  round from the ranged spot (nova clear radius 20 + stack 5), 6.5 yd clear of the knock back, 20-25 from the healers.
  Not a fan of bearings: that left melee past every healer, and a tank walked three Guardians to 6.6 yd of the stack.
- **The melee leave them there and go to the ranged spot. User call** (`YoggSaronHandoverSpot`): nothing counts for Sara
  any more, and 53 melee died at the anchor in 125 pulls. They keep their target and reach nothing. One a Guardian is on
  within 20 yd walks to the anchor first (`YoggSaronHandoverChased`), so a tank takes it. On the band a melee dodges
  like the back line, and a tank or chased melee under Fervor ends its run 25 yd or more from the spot.
- **The walk is immediate, and `clearing` is a role test, not a radius**: both spots are outside the ring, so a radius
  would release a bot on arrival. A lead to hold the middle cost more than it bought. **The walk outlives the ring by 6
  s**, or melee walk straight back under the knock back.
- **No cloud is a hazard once Sara is down** (`YoggSaronCloudsCanWake`): a touch summons 10 s later and the clouds are
  gone at +9 s. Dodging them stepped the front line back to the middle in the pulls with 18 of 20 melee deaths at the
  next nova.
- **Guardian control's walk stands down and keeps taunting**: with both walks forced the tank crossed between middle and
  anchor up to four times.
- **The leftovers keep phase 1's nova rules past the barrier** (`YoggSaronLeftoverGuardianKillable`: gap and chain, no
  park floor), in `IsAllowedTarget` and in the target drop, since a null resolve keeps the old target.
  `YoggSaronLeftoverAoeHold` holds area damage. A much lower leftover takes over: held outright, ten ranged sat on a 44%
  one while the lowest was free.
- **Nothing decides where the leftovers die**: leash, control and walk guard all end at the ring. **User call**: the
  late ones the back line wakes stay.
- `yogg-saron stack food guard multiplier` zeroes `eat` and `drink` inside 15 yd of the middle: with no Guardian alive
  the raid drops combat, and two melee were eating when the ring threw them.

### Portals

`AddPortals` fires 60 s into phase 2 and every 80 s after; a portal lives 25 s and takes one player. The spots are
constants in code, navprobe-clean at z 324.87-325.04, 20.1-23.2 yd from the body and so outside its ring: the team has
to stand on its spot before any portal exists, so never read them off live creatures.

- **Nearest pair first**: the closest free bot and spot, repeatedly, then two bots trade while that shortens the longer
  walk by over 1 yd (`YoggSaronPortalRun::Relieve`). By group index the walk ran ~3× the distance.
- **The wave clock is per instance and moved only by a sighting**: first wave at +60 s, re-anchored on every wave a bot
  sees, rolled forward a period when one passes unseen. A bot underground sees no portal; reading that as a wave's end
  would restart the count whenever the team went down. Compare wave times signed ([`getMSTimeDiff`
  wraps](../../engine/pitfalls.md#state-does-not-cross-objects)): the wrap once pushed the prediction 80 s on every call
  and nobody spread.
- **A bot walks once the wave is inside `max(8 s, distance / runSpeed × 2)` and keeps walking for that wave**
  (`spreadWave`): asked fresh, the lead shrank with the distance and stopped it. It takes over any walk booked
  elsewhere. `yogg-saron portal spot hold` blocks reach, set behind, rear flank, formation, charges, follow, random
  moves **and the body detour** from the first step to the click: the detour is reach by another name and had half the
  holders off their spot. Yogg's dodges still move the bot. A walk that gave up lifts both, so the latch starts over
  for a bot pushed off a place it had reached: measured against the yard it once stood at, every way back read as stuck.
- The out-of-phase-2 reset clears the clock and the plan's wave but not `waveOrdinal`: read `yogg.wave` as a session
  counter. A rule that asks which trip of the pull it is reads `pullWaves`, which starts over with each phase 2.
- **The plan is rebuilt once more on the tick the portals are first seen**, since the ordinal is the same before and
  after. A bot within the click radius of its spot keeps it, the rest trade as above. Re-picked greedily in team order,
  holders lost their spot and walked 11-40 yd.
- **A used portal stands for another second** with its npcflags cleared, and a click on it casts only the visual 51347.
  So a portal counts only while it carries `UNIT_NPC_FLAG_SPELLCLICK`, a bot clicks only the one on its planned spot,
  and one whose own is gone walks to the nearest open portal no living teammate on the platform holds. Clicking whatever
  stood in the radius left a bot on the platform every fourth wave.
- **The click outranks the dodges** (`ACTION_RAID + 3.5`): it takes the bot off the platform. It fires under `rti`
  `skull` too, which a bot that never spread still carries.

**The brain team is melee first, then exactly one healer, then ranged; tanks never.** Melee stop one slot short so the
healer always goes. `GetYoggSaronBrainTeam` is the single owner, in GUID order within each band so every bot derives the
same team, except healers: Val'anyr's wielder (46017, item level can't pick it), then priest, druid, shaman, paladin,
since a holy paladin spends a third to two thirds of the room walking with most heals on a cast time. A human non-tank
master counts as one of the team; a healer master is its one healer. The user declined a ranged-first team.

**Fewer waves is the only way to start phase 3 with few tentacles.** `_summonSpeed` falls 0.1 a wave: spawns bring ~78k
health a second at first and ~190k by the sixth, against 17-45k/s of platform damage. Phase 3 opened with 0.6M of
tentacles on three waves, 1.6M on four, 8.0M on five; every raid on three killed, under half on four, none on five. A
Crusher left over costs the race even on three (38 of 63 killed, 48 of 56 without). The stun is the platform's only gain
(`DelayEvents` holds every spawn timer).

**A wave takes ~20% of the Brain and three waves need 23.3% each.** Nine dealers do ~0.95% a second, the door opens at
+22-26 s and they stand on it 11 s later, so a second saved anywhere is ~1%. The last bot in through a portal sets the
door. A fourth brain-room wave was tried and was worse. With no Keeper 17 of 30 pulls needed one, 12 of them for the
last 0.6-4.3% of the Brain, and won 4, against 9 of 13 on three.

**Brain Link** (Sara's 63802, two random players above z 300, 30 s, from 18 s into phase 2 every 30 s): over **20 yd**
apart costs damage and 2 Sanity a second (63803), else 63804.

- The aura keeps the partner's GUID to itself and neither tick leaves an aura, so an `AllSpellScript` on
  `ALLSPELLHOOK_ON_PREPARE` (`UldBotScripts.cpp`) latches the pair and expires it after three missed ticks. Searching
  for the other 63802 holder is wrong when a new pair lands before the old one ends.
- Both walk to their **midpoint**, to 15 yd: one chasing another moving away at the same speed never arrives. A midpoint
  inside the body's ring is pushed out of it. `ACTION_RAID + 1.5`: over the resolver and the well walk, under the hazard
  dodges and the fear counter.
- **It never walks closer to a Death Ray** (`yogg.raylink` `held`), like every other walk here: it ranks under the dodge,
  so it took bots back the moment the dodge ended. 9 of the 10 it led to a hit would have stood still, for 16% of its
  walks held. A held link also stops a walk under way into the ray, as rays move, and leaves the tick to casts.
- It stands down for a brain team bot with a portal walk pending (closing cost one wave its healer), and in phase 3
  stops at Crush range of a live unstunned Crusher.
- **A pair that goes below together keeps its link**: only 10 yd of height breaks it. So below, a bot takes its
  partner's tentacle (share `linked`); left to the room share it drained four raiders Insane in 60 pulls.

**Malady of the Mind is the fight's only fear** (63830, 4 s). As it goes, its holder casts 63881, the same fear, onto
somebody within 10 yd of where he stands **then**, so it can jump on and outlive phase 2; with nobody there it ends.
Each costs 3 Sanity.

- **Bots stand and cast until its last 3 s**, then leave from within 14 yd of the holder to the nearest spot 15 yd off
  (`YoggSaronEndingMaladies`, phase 2). He runs ~15 yd meanwhile: 7 bots stand within 15 yd as it begins, and standing
  still 2 would be in reach at the end.
- **Read both spells**: 48% of the jumped fears jumped on while only 63830 was dodged.
- **It belongs in the spacing node**: as one of its own, the ray dodge and the body detour walked bots back into reach.
- The shared anti-fear node covers the fear (`YoggSaronFearWindowActive`). Deafening Roar is a silence.

### Sanity

**Top up whenever the platform has nothing to kill.** A well's 64169 is a 6 yd aura: +20 Sanity every 2 s and **−50%
damage done**. `yogg-saron sanity` walks a bot under 40 to the nearest well and holds it inside 1 yd until 100, and in
phase 2 anyone under 100 while no Guardian, Crusher, Constrictor or Corruptor lives; a pending portal walk comes first.
It stands down on the walk latch (an unreachable well parked three bots for minutes) and below the floor: all five wells
stand on the platform.

**A brain team bot under 60 sits the next wave out, under 50 on the trip that can end phase 2** (Brain at 60% or less).
A trip costs a median 10-12 Sanity, 36-40 at p99, and a top-up between waves doesn't fit (35 yd to a well, 65 back). The
next in order fills in; portals are left empty rather than sending a low bot. The bench is decided when the team is
back, not at portal arrival, so the replacement has ~20 s to walk and a Psychosis tick can't swap somebody out at the
last second.

**No res for a corpse without Sanity**: Sanity persists through death and the Voice's 64554 re-applies Insane to any
player without it, so every such Rebirth came back charmed 2-8 s later. `FindDeadPlayer` skips it (a multiplier would
block every corpse ranked behind), and `SelfResurrectTrigger` stands down.

## The brain room

**Induce Madness `64059` is a 60 s cast**, begun in the tick the portals spawn. On completion everyone at z ≤ 300 loses
all Sanity and is teleported out; Insane (63120) kills its owner on removal, so **a mind control is always a death.**

**An uncleared illusion room has no exit at all.** The three Flee to the Surface goobers (194625) stand in the brain
chamber, 93-109 yd from an illusion room's middle, behind doors the Brain opens only on the room's last tentacle kill.
Killing all eight in T ms opens the door **and stuns everything upstairs for 60000 − T ms**. Nothing interrupts the
cast.

**Damaging the Brain while an Influence Tentacle (33943) lives deals nothing and kills the attacker.** So approaching it
is gated on server facts, never on a human (a gate waiting for the master left the Brain untouched without one):

- from an illusion room: no live tentacle **and** that room's door (`194635` Chamber / `194636` Icecrown / `194637`
  Stormwind) reading `GO_STATE_ACTIVE`;
- from inside the brain chamber: **any** door open, since `DoAction` shuts all three when it prepares an illusion and
  opens one on the last kill. A radius cannot answer this (the Chamber's far tentacles are 167 yd out).

**The illusion is random per attempt, in start and direction**; nothing may assume a cycle. All portals of a wave lead
to the same room.

**Where the bot is: a z band, then 60 yd room circles** (`YoggSaronRoomOf`, brain room first). The Brain sits at z 265
over a floor of 236-244, so distance to it is a bad proxy. 60 yd covers every landing (49-56 yd from the middle) and
skull spawn (52.8) against 190 to the nearest rival middle; the brain room's middle is 108-124 from all three, and 150
yd circles read it as Stormwind.

**Scope the tentacle read to the room, centred on the room** (`YoggSaronInfluenceTentaclesCleared`): the Stormwind and
Chamber middles are 200.8 yd apart, so a 200 yd sweep is a yard from reading the next room. The Chamber is 96 yd deep: a
60 yd read round the bot covers half, and a healer once called it clear while melee died 90 yd further in. From the bot
only in the brain chamber.

**Read the disguises too, or a full room reports empty.** No tentacle is entry 33943 when the raid arrives:
`DamageTaken` reverts a disguise only once hit. `YoggSaronLiveIllusionMob` sweeps all eight entries and owns every "is a
tentacle alive" read: 33943, 33433 Suit of Armor, 33567 Deathsworn Zealot, 33716-33720 Consorts. **Only those eight.**
Alexstrasza, Malygos, Neltharion, Ysera, the Immolated Champion, Garona and Llane are friendly actors, and The Lich King
(33441) is hostile with 11.1M health and cannot be killed: listing any blocks the Brain. `UpdateEntry` preserves health,
so a Suit of Armor at 6% is a full-health tentacle.

**Something must walk the bot into the room, or it deadlocks**: two rooms hide their tentacles behind a doorway, the
resolver needs line of sight and `DpsAssistAction` is zeroed. `WalkIntoRoom` walks at the **nearest live tentacle**,
never the room's middle, the one spot with nothing on it. `YoggSaronRoomStateOf` owns when to stop.

**Spread the team over the tentacles.** Nearest-first gave every bot the same one. `SpreadTarget` treats revealed and
disguised alike and picks what the fewest room members hold (humans counted, healers not), then nearest; a bot keeps its
own while nothing is less held or no lower GUID is on it.

- **Stormwind and the Chamber: a bot's first tentacle is the one farthest from the landing that nobody has**
  (`YoggSaronFirstTentacleOf`). It opens the door 3-4 s sooner, since nearest first left the farthest to the latecomer.
  In Icecrown it moved the door 1 s and the walk to the Brain back by as much, so not there.
- **Icecrown and Stormwind: a bot clears its share first** (`YoggSaronTickIllusionShare`, read by the resolver, its `dps
  target` fallback, the target drop and `WalkIntoRoom`): swarming the last one left the team 106-130 yd from the melee
  spot when the door opened. Icecrown: one of three groups per bot, another only once its own is clear and nobody
  planned for that one is alive. Stormwind: a bot whose first was within 40 yd of the stage spot keeps clearing, the
  rest take only what nobody targets.
- A player's mark (`rti target`) is always allowed, and everything lifts under 25 s of Induce Madness: the slowest clear
  left ~29 s and an uncleared room charms everyone. Healers have no limit, nor has the Chamber past the first tentacle.
- `linked`: of two linked bots the lower GUID leads, a player always does; the other takes the leader's target. A leader
  with nothing left takes its partner's too, or `staged` sends the partner back to its own group.
- **Done early, a bot joins a live tentacle within 40 yd of its room's stage spot, else waits there. User call**: always
  waiting left the last near ones to one bot each, joining any cut those cycles from 17.3% of the Brain to 11.2%. The
  stage spots sit just past the landing because both doors are inside the brain room's circle, where a bot reads as in
  the brain room already. `yogg-saron illusion stage hold` blocks every target picker but `AttackRti`.

**Grim Reprisal is what kills the brain team, and only a hit triggers it**: 64039 returns 60% of the hit; DoTs never
reflect. So a dealer in an illusion room holds under **40%** and fights again at **70%** (`yogg.reprisal`):

- only while a healer lives in its room or is on its way down (`YoggSaronHealerOnTheWayDown`), and never with Induce
  Madness under 15 s;
- the resolver drops the target, cutting only a cast aimed at the tentacle so a self-heal still lands; `yogg-saron
  reprisal hold` blocks the other pickers, melee and charges; `reprisal regroup` walks it to 15 yd of the healer past
  25, and to 4 yd at any distance the healer can't see it, since every heal pick skips a mate out of sight.
- **The room's healer heals a held bot first. User call**: a held bot deals nothing, yet 0-3 casts went to it and one
  room lost two of eight dealers for 26-28 s. `yogg-saron reprisal heal` (`ACTION_RAID − 1`) while the healer is at
  40%+; it stops a walk, and the station walk waits for it, since the station moves with every tentacle's death.
- **Each tentacle a hit lands on reflects separately**: a cleave on three returns 180% and killed a warrior from full in
  2 s. `yogg-saron illusion multi target hold multiplier` zeroes every AoE-threat action and a name list, since most
  cleaves carry no AoE threat type ([RML](../../engine/raid-mechanics-lessons.md#crowd-control-and-threat-on-adds)).

**The healer has no target and stations on its room's live tentacles** (`yogg-saron illusion healer station`,
`ACTION_RAID`, above heal reach): a target is what `reach spell` walks it to. The centroid of the live ones at the
middle's own z (the Chamber's floor ramps 239.7-244, and an averaged z puts it in the air); the middle only with nothing
alive, as the Chamber's is 36-44 yd from its tentacles against `HealDistance` 38.5. `WalkIntoRoom` skips the healer: a
forced walk every tick starves every heal under `ACTION_RAID`.

**A forced walk below can stall in ~2 yd hops**: `IsDuplicateMove` refuses the same point for `MaxWaitForMove` ([a walk
stopped short](../../engine/pitfalls.md#movement-that-silently-no-ops)), and the give-up then ended the walk for good,
since these nodes ask every tick. `YoggSaronReleaseStalledWalk` drops the booking once the bot stood still past 500 ms;
the give-up expires after `…_WALK_RETRY_MS`. `yogg.walkstep`: yards left at every release.

**The Laughing Skull (33990) can be neither targeted nor killed, only faced away from.** 64168 every second: 1750 shadow
and −2 Sanity within 30 yd on players with the skull in their front 180°. Four a room, gone with the last tentacle.

- **A walk goes sideways or backwards past them** (`YoggSaronSkullWalk`, native test): 142 of 183 hits a pull landed on
  a walking bot. Of 24 headings the one with the fewest skulls in front over the next 14 yd, at full speed
  ([how](../../engine/pitfalls.md#arc-and-geometry-defaults)); not in a cast or a charge.
- **The turn judges the heading on every skull in range, never on the centroid of those in arc**: that set changed with
  the heading and bots spun. Only for a strict gain.
- **It never costs a tick**: a node claiming every tick with a skull in arc starved the resolver, the walk-in and the
  exit, while `set facing` turned the bot back, until it was charmed. With a live target it turns only within 40° of it,
  inside `set facing`'s 45°.
- **`yogg-saron illusion facing` moves the bot where the heading its target forces leaves every skull behind it**, and
  only to a spot still in range of the target: out of range hands it to `reach melee`, which undoes the sidestep. No
  fallback: a rejected spot is one it would be gazed on anyway. Casters don't `flee` there and stand 3 yd off the
  tentacle (the spot traded with `flee`, the tentacle unhit 9-18 s); a hunter keeps `flee` and 8 yd. `Anchor()` returns
  the room's middle: the base sweep is centred on the platform, 93 yd above.
- `GetCreatureListWithEntryInGrid` adds both sizes ([2D](../../engine/raid-mechanics-lessons.md#measuring-a-cost)):
  measure the 30 yd plainly.

**A human's Flee portal click that does nothing never reached the server.** Nothing gates 194625, and one player's use
can't lock it. The case investigated was the client addon RightClick, which swallows a right click after a live enemy
was hovered or targeted. A use the server processed shows as a burst of `add loot` `act` records from the bots.

### Standing at the Brain

**`yogg-saron brain spot` owns the walk, because `set behind` cannot get there.** The Brain's reach is **27** (30 before
core `2026_11_06_01`), so a swing reaches 29.83 yd in 3D from a floor ~29 yd below, and `set behind` uses that 3D
distance as a floor radius. Melee go to (1977.0, −25.43, 236.30), 4.3 yd west and 29.0 in 3D. **The floor is a bowl
29.0-29.2 yd from the Brain out to 7.5 yd**, so the whole arrival circle is inside `reach melee`'s 29.25; the old spot
12.3 yd west had melee out of reach 44-46% of their time. Its z comes off traces, not navprobe.

**Ranged and healers stand by their room's exit portal**: west (1948.05, −23.76, 241.785) for Stormwind, south (1992.4,
−52.8, 240.585) for Icecrown, north (1994.6, −0.1, 240.292) for the Chamber, all within 31.7 yd of the melee spot. A
spot is used only once a ray from it reaches the Brain's hit sphere, else the middle.

**The brain team holds short of 30% while the platform has a tentacle** (`YoggSaronTickBrainHold`; the guides' "~32% and
wait"): phase 3 ends the stun and leaves every tentacle alive, and pushing through carried ~3M of them into it. New DoTs
stop at 36%, all damage at 32%. The finish starts when the platform is clear or the time left is down to the exit, a 1 s
restart and what this cast's pace needs to reach 30%, 8 s at least; **the pace counts only from 2% lost**, as the first
arrivals' 0.3% read as 0.05% a second and let a fourth trip go some 20 s early, its Crusher at 66%. A team that close to
the end holds nothing: held DoTs with 8-10 s left ended waves at 30.5-31.6%. While a hold is in force and the Brain is
over 31%, `YoggSaronCrusherStunHolds` drops its 35% floor so platform melee keep the stunned Crushers. It is enforced in
the resolver, its `dps target` fallback, `DropTarget`, the `brain hold` / `brain dot hold` blocks and `yogg-saron held
target cast multiplier`.

### The way out

**The exit lead is `max(3 s, distance / 7 yd/s)` at base run speed. User call**, cut from 2× to 1.5×, 1.2× and 1.0×,
since every second of lead is damage the Brain does not take. It leaves melee 1.4 s (worst 0.6). Don't use the boosted
speed (Illusion Room's +30%): bots made 4-6 yd/s on the way out and were charmed with `safe` on the note.

- **`leaving` latches until the cast ends**: asked fresh, the lead shrank as the bot walked, flipped to `safe`, and the
  brain spot walk took it back.
- **It is decided only in the brain room**: from the back of the Chamber the lead read 40-43 s and bots latched at the
  door with 36 s left. The Brain under 30% sends a bot out from anywhere.
- **No cast that outlasts the time left** (`yogg-saron exit hold cast multiplier`): no node runs mid-cast, so a hunter's
  9 s Revive Pet was charmed in three pulls. A rogue's poisons are item casts outside the `Spell` family, so `yogg-saron
  exit poison hold` names them.
- **Bladestorm and Killing Spree are cancelled at the portal**, not on the way, and held while latched: their ability
  lock makes the portal use a silent no-op
  ([pitfalls](../../engine/pitfalls.md#an-ability-lock-makes-a-portal-or-spell-click-a-silent-no-op)). Also at the
  Descend Into Madness click.
- **The exit node wants a door gate, not priority**: without it bots left for a shut door half a minute early. The brain
  chamber is exempt, because the portals are in there.
- **The way out outranks the brain spot walk, and had to be told so.** Both are `MOVEMENT_FORCED` and alternated every
  ~100 ms until Induce Madness landed. So the brain spot trigger stands down while leaving, and `move to exit portal`
  (`ACTION_RAID + 4`) claims its tick while walking, uses the portal from `INTERACTION_DISTANCE`, clears a forced hold
  aimed elsewhere and releases a stalled spline. The lost rotation is the trade.
- When its walk gives up it cycles to the next of the three portals and stands down only once all three failed.
- **Nitro Boosts (3606 → 54861) only out of the Chamber**, 155-175 yd from the Brain at door-open: rooms cycle every
  three waves, so boots spent on the first room were rarely ready for it. Also on a phase 3 station walk over 40 yd.
- **A teleport leaves the old level's walk booked**: the tick drops a booking whose destination is on the other side of
  z 300 (`yogg.levelwalk`).

## The encounter plays its own mechanics

No node here cheats (`HasCheat(BotCheatMask::raid)` appears nowhere under `src/Ai/Raid/Uld/`). **One teleport survives,
`yogg-saron fall from floor`, deliberately ungated**: it fires only for a bot that fell out of the world (under z 300 in
the boss room, under 200 on the brain level) and is an unstuck for our own pathing failures.

**Every walk carries a progress latch** (`YoggSaronWalkMakingProgress`, per bot, node and destination), since `MoveTo`
returning `ok` never says a route exists: 6 s without closing distance and the node stands down, everywhere except `move
to exit portal`, where standing down is fatal. A gap in the asking starts a fresh attempt.

Following a master is wrong in every part of this fight, so `yogg-saron stop following` removes `FollowMasterStrategy`
and nothing adds it back.

**`rti` is a room tag here, so never write one as a targeting hint.** `cross` is Stormwind, `square` the brain room
(only `GoToBrainRoom` sets it), `skull` out of the exit portal, `diamond` the portal walk's own tag. A boss-room bot
given `cross` is teleported into Stormwind the moment it dips below z 300 and can't enter a portal. `RtiValue` outlives
resets and sessions ([why](../../engine/pitfalls.md#state-does-not-cross-objects)), so **the tick clears anything but
`skull` or `diamond` whenever the bot reads `ARENA`**: nine of ten on one brain team had kept a room tag and never
walked for a portal again. The enter-portal trigger and `YoggSaronPlannedPortal` also test for `ARENA`, or a plan read
below rebuilds the next wave's slots while this wave's holders wait.

## The Death Orb is not the hazard

`NPC_DEATH_ORB` (33882) is a marker 27 yd overhead, permanently, so a proximity test on it never fires. The hazard is
`NPC_DEATH_RAY` (33881): warns 5 s (63882), then 63883 → 63884 at **3 yd radius**, base 19999, walking eight 9 yd legs
of 1625 ms on a re-rolled cardinal axis. Four an orb, one orb every 22 s.

- **Dodged when near or coming** (`YoggSaronDeathRayComing`): within 9 yd centre to centre, or within 6 of the present
  leg, read from its spline. The spot is 11 yd from the ray and 8 from the leg; 10 and 7.5 doubled the hits in a replay
  with bots reacting in 0.5 s. `FindNearestCreature` adds both sizes: 9 fired at 11-12 yd, also for a ray moving away.
- **A bot mid-cast cannot dodge one** ([pitfalls](../../engine/pitfalls.md#a-bot-mid-cast-cannot-be-moved-at-all)): a
  ray crosses the 9 yd trigger in ~1.3 s. The tick requests the interrupt for a bot with over 0.5 s of cast or channel
  left that would dodge (`yogg.castcut`).
- **No walk starts toward a ray**: 28 of 38 hits in one window came on a walk that took the bot in.
  `YoggSaronWalkMeetsDeathRay` refuses a straight walk passing a live ray closer than 9 yd or than the bot stands now,
  whichever is less, so walking away stays free. The body detour and a blocked portal walk claim the tick standing: a
  free tick hands the bot to reach. `yogg-saron movement guard multiplier` zeroes reach melee, reach spell and heal
  reach.
- **A portal walk goes round a ray, and its last run past it** (89% of entries over 2 s late had been held for one): a
  10 yd leg 30-90° off its line that meets no ray, body ring, Crush wedge or Crusher reach (`side`); with the portal
  open, a run no ray can reach whichever way it turns goes ahead of both the ray dodge and the 9 yd test (`dash`,
  `YoggSaronPortalRun::Outruns`), but not of a Malady dodge. A bot with a portal to catch dodges to within 14 yd of its spot.
- A bot in a Constrictor's grip is beyond all of it.

## `64163 Lunatic Gaze` is an aura, not a channel

Yogg puts it on himself for 4 s: 64164 once a second, 5699 damage and 4 Sanity at 130 yd on every unit with him in its
own front 180°. `GetCurrentSpell(CURRENT_CHANNELED_SPELL)` never sees it: detect it with `HasAura`. **Facing away is the
whole defence, and no side is safe**, behind him included. Phase 3 swaps the designated tank off `TankFaceStrategy`.

**Only a bot with no safe heading stops for a gaze**: claiming every tick for 4 s cost a quarter of one phase 3.
`yogg.gaze` names the branch:

- `healer`: keeps its back to Yogg all phase 3 and never claims the tick, since a healer facing away still heals.
- `pile`: a still bot tank takes the heading with Yogg at least 100° off that puts most of its pile in front, its target
  inside ±40°, and keeps attacking.
- `angled`: any other still bot whose target is at least 65° from Yogg turns `(135° − separation) / 2` off its target
  and keeps attacking: `set facing` acts past ±45° and the gaze needs Yogg inside ±90°, so both margins are `(separation
  − 45°) / 2`. It keeps that heading between gazes.
- `away`: everyone else, any moving bot included, claims the tick. **A dealer with no such target takes a Guardian 65°
  or more off Yogg for the gaze** (`YoggSaronGazeSideTarget`); the node does it itself, since `away` sits above the
  resolver.
- `tankfree`: a tank with a Guardian loose faces away but leaves the tick to guardian control: taunts have
  `FacingCasterFlags` 0. Claiming it let a fresh Guardian one-shot healers with Hand of Reckoning ready.
- `drag`, `stage`: a beacon dragger, or a stager short of its spot, left free. A gaze in the staging lead otherwise left
  41% of stagers over 5 yd off at the mark (15% without) and reset the pile twice as often.

**Under 17 Sanity with no Sanity Well up, a dealer turns before the gaze. User call** (`YoggSaronGazeTurn`, native
test): from 13 s after the last began (the script repeats it at 13-22 s) or 6 s into phase 3. Replayed over 50 pulls
without wells: 0.07 insane a pull against 4.4, for 3.5% of the dealers' time.

## Phase 3: a positive phase test, and a station that is not a leash

**A phase test made only of absences is true between the phases it separates.** "Yogg alive, no Shadow Barrier, no phase
1 Guardian" held for the 9.5 s between the last Guardian and the barrier. The Brain (33890) is the positive fact: it
spawns with that wave and lives to the end. Yogg's health is forced to exactly 30% when the Brain reaches 30%.

**A fixed position with a radius is a fence whenever the target sits further than radius + range from it.** The ranged
spot reaches Yogg by 4.4 yd and nothing else: a last Corruptor 60 yd out was fenced off every bot. So it is a
**station**: `PhaseThreeStationReaches` claims a bot only while standing there costs it nothing. It names no entries on
purpose. A melee bot's reach is `reach melee`'s (`MeleeDistance` plus both combat reaches): on `MeleeDistance` alone
melee hit Yogg from wherever they arrived, 45-97% of the time out of the tanks' taunts. Tanks keep a 30 yd leash from
their pile spot.

- **Ranged dealers except hunters stand beside Yogg. User call**: three spots 15.5 yd round him at 0, 15 and 30° north
  of east, past his 14 yd knockback. A Guardian is then 65° or more off him for 82-88% of targets, so a gaze costs no
  target; 56% at 19 yd, and it falls past 30° too. A Crusher within 13 yd of a spot sends them to the next. `flee`,
  frost nova, psychic scream and war stomp are blocked there. Hunters keep the ranged spot: Yogg's reach gives them a 23
  yd dead zone.
- **Healers take the melee spot and no target**, 18.5 yd straight behind Yogg between the piles: with one they chased
  tentacles to 40+ yd from the tank. **User call, at a known cost**: fresh Guardians hit healers at ~41k on heal threat.
- **A healer with no target drops off the combat engine** ([why](../../engine/action-selection.md#multiplier-semantics))
  and loses Mana Tide, Divine Plea, Innervate and potions: `yogg-saron healer combat engine` switches it back and
  `healer target hold` blocks `drop target` in combat. **Both now duplicate the shared `KeepsHealerInCombat`**
  ([raids/README](../README.md#targeting-the-whole-fight)) and are redundant.
- **The walk back from a far leftover Crusher stays. User call**: stopping in reach would spread the ranged round Yogg.

## Reduced Keepers

The bitmask lives in `PERSISTENT_DATA_WATCHERS_MASK`, preferred over Sara's keeper count because it names **which**
Keeper. Each is +10% damage done; Freya adds +20% healing and the Sanity Wells, Mimiron +20% speed, Thorim +20% health
and Titanic Storm, Hodir the Protective Gaze. Handled: **Thorim only**, **Freya only** and **none**, a raid choice with
no option.
Without Freya **Sanity (63050, 100 stacks) is a one-way drain**:

| Source | Loss | Avoidable |
|---|---|---|
| Psychosis 63795 / 65301 | 9 / 12 | No, a random target every 3.5 s in phase 2 |
| Malady of the Mind 63830 / 63881 | 3 | Yes |
| Brain Link 63803 | 2 | Yes, within 20 yd |
| Laughing Skull 64168 | 2 | Yes, facing |
| Lunatic Gaze 64164 | 4 | Yes, facing |
| Induce Madness 64059 | 100 | Yes, leave the brain room |

**An Immortal Guardian cannot be killed by damage**: every hit leaves it at 1 HP. Only Thorim's Titanic Storm kills one
carrying Weakened (64162, under 10%), one every 2 s against a spawn every 10 s, so with Thorim the job is Weakened.

**Without Thorim nothing kills them, and it is still winnable** (real raids kill with no Keeper). Guardians never time
out. Empowered gives +180% damage a stack at health / 10, cap 9: an untouched one swings at ×17.2, one at 30% ×6.4.
Under 85% it channels Drain Life (64160, 5 s, every ~14.5 s, a random player within 40 yd, no line of sight, no threat):
16,665 damage and 166,650 self-heal. So: **pile them and keep them low, kick Drain Life, drag beacons clear, Heroism**,
and race Yogg (13.2M at 25). Area spells on the pile reach him, as an area check adds the target's reach for a player's
spell ([reach](../../engine/raid-mechanics-lessons.md#range-and-reach)).

- **Melee stay on Yogg. User call**: a Guardian only in a gaze (outside its arc, above Weakened), or beacon-healed over
  the floor on a tank, within 20 yd of the melee spot and past the threat gate. Taking every tanked one put four times
  more into Guardians than Yogg. **Under 12% of Yogg a healed one counts only in a gaze. User call**: it took 88% of
  their time in a heal's 20 s.
- **Ranged take Guardians only down to 30%, the rest on Yogg. User call**; under the floor only in a gaze and 65° off
  Yogg. With Thorim the 10% rule stays.
- **Under 12% the ranged drop the Guardians for him. User call** (`YoggSaronPhase3Burn`): he fell ~0.12%/s with 79-86%
  of their damage on Guardians. **The kill is decided by then**: on three portal waves 24 of 29 crossing 12% by +150 s
  killed, 4 of 18 later or never; tanks die in the 20 s after the third or fourth beacon (~+137 / ~+183 s) whether he
  crossed at +137 or +188.
- **A beacon-healed one is fair game until 12%. User call**, though most of the damage heals back: skipped, three full
  ones sat on the tanks and killed one.
- Pets on a Guardian left are stopped so they follow the owner.

### Shadow Beacon

**It marks 3 Guardians in 25-man; 10 s later each casts Empowering Shadows (64486): 37,500 a second for 20 s on every
ally within 20 yd**, 176% of a Guardian's own health, no dispel. Allies include tentacles and Yogg (+3.84% over the 20 s
from marks 11-16 yd off him). `OnApply` swaps the marked entry to 36064, a free signal. The first comes 45 s into phase
3, the next 45 s after each lands. The heal is one application 0.3-1.1 s after the mark ends, on whoever stands in reach
then, and 64486 stacks per caster.

- **Marked Guardians are not dps targets** without Thorim: the heal resets them whatever the raid does. With him they
  are tier 1, to reach Weakened before it.
- **A second bot taunts a mark off the pile and walks it to a lane of its own** (`yogg-saron beacon drag`, `ACTION_RAID +
  4`): the pile follows whoever holds it, so the pile tank can't separate one. Lanes: north (1983.68, 13.27, 327.472),
  south (1993.62, −62.23, 327.625), north-east (2017.05, 5.26, 328.781). Each claim takes the free lane whose nearest
  unmarked Guardian is farthest: marks on one latched side healed each other. **Rejected**: west and south-west (53 yd
  round Yogg), east (2028.3, −25.6; 11.5 yd from the ranged spot), south-east (20.2 yd from south), and 27 yd spots,
  whose three stacked heals reached the tank's own Guardians.
- **Never claimed: a bot an unmarked Guardian is hitting, or whose pet or summon one is** (it follows out), nor the only
  living tank not dragging. Order: tanks, covered paladins and DKs, hunters with Deterrence ready, bare paladins and
  DKs, cooling hunters, feral druids, then whoever is over 30 yd off.
- **A bot tank not dragging drops a claimed mark it still targets** (`leave mark`): three bears pulled theirs back
  before the heal.
- **The fullest mark goes to the best-covered dragger** (`YoggSaronDragPairs`, native test; `yogg.dragcover`): on a 70%+
  mark a bare dragger died 19 of 34 times, a covered DK 23 of 76, a covered paladin 1 of 19, a hunter 0 of 17; under 40%
  nearly none. **A paladin that may drag keeps Avenging Wrath** in phase 3 without Thorim while Divine Protection is
  ready within 30 s: its marker locks that button.
- **A taunt that didn't take hands the mark on** (`missed`): no taunt aura 0.3 s after it, or the victim still another
  after 1.5 s (only this reads Distracting Shot). Not during a Drain Life already running, nor 1 s past its end: the
  Guardian switches only after the channel, and a verdict then handed a held mark to a second dragger. **The taunt sent,
  the dragger walks its lane at once**: waiting for the switch let positioning walk it back into the pile. Death Grip is
  impossible (immunity set −286).
- **Draggers are pre-staged. User call** (`yogg-saron beacon stage`, `ACTION_RAID + 3.5`): 5 s before the next beacon,
  by the claim's order, 20 yd along each lane; hunters wait at the drag spot, the first of three north-east. They hold
  with no swing (`reach melee` would walk them back) until the mark, or 8 s past due.
- **Hunters drag with a late Distracting Shot. User call: one with Deterrence ready before a bare paladin or DK** (bare
  ones died before the heal in 16 of 45 drags on 40%+ marks, hunters 0 of 23). With ≤5.5 s of the mark left, so it
  covers the heal: 20736 is a fixed threat for 6 s, where a class taunt matches the top threat for good. No damage on it
  before, no Feign Death or Deterrence. **Once the shot holds the mark within its melee reach + 10 yd the hunter faces
  it and presses Deterrence** (parry needs it in front), then stands. A flat 10 yd gate raced the first swing.
- **A hunter shoots only where the heal misses the pile** (`yogg.beaconshot`): on its lane spot, or 26 yd from every
  unmarked Guardian under 90%, or at its shot's range with the lane beyond, else once the mark's run takes all the time
  left. Shooting wherever it stood, 25 of 61 shots under 18 yd healed 3+ others, against 7 of 101 farther off.
- **After the release the dragger walks back to its phase 3 spot until a tank has the Guardian or 8 s pass** (`return`;
  for a tank its pile spot, or its leash pulls it back every tick). **The tank takes a healed Guardian off a paladin, DK
  or druid dragger first** (`YoggSaronLooseGuardianTier`): only a tank's taunt frees them, a hunter's goes back by
  itself.
- **Tried for three windows and backed out: a return waiting for a spare taunt.** Fresh spawns' kills around a return
  fell from 17 to 6%, but 5% of the waiting draggers died and kills fell (41, 49 → 45, 41, 36).
- **A feral druid drags last, in a bear form. User call.** It drops its form first (neither casts while shapeshifted),
  and `cat form` / `caster form` are blocked meanwhile. `IsTank` reads the strategy, so its Guardian stays loose.
- **Healed Guardians get a cooldown first** (~9% a second, 25-36k a hit on a non-tank): the victim's own button
  (`yogg.dragdef`), else Pain Suppression, Guardian Spirit or Hand of Sacrifice, one per victim per 8 s
  (`yogg.dragext`). A paladin dragging, returning or under a healed Guardian gives none: two gave each other Sacrifice
  and died together. **Divine Shield and Ice Block are blocked on such a victim**: an immune one sheds aggro at full
  power.
- **A tank holding the pile presses its own button the moment 2+ Guardians on it carry another Guardian's heal, at any
  health. User call** (`YoggSaronPileHealedOn`): a failed drag takes the pile from the floor to 50-77% in 6 s. A
  returned mark carries only its own copy, so it doesn't count; a 60% health line spent Divine Protection on a mild
  first beacon. Tanks give no Hand of Sacrifice in phase 3.
- `ReadyTankDefensive` counts the Avenging Wrath marker (61987, 30 s) as a lock on Divine Protection, like Forbearance.
- **A leftover tentacle a mark's heal reaches dies first** (`YoggSaronBeaconHealReaches`): 2M went back into one
  Corruptor over three beacons.

### Phase 3 cooldowns and casts

- **Deafening Roar is covered by an Aura Mastery chain** (25-man, fewer than 4 Keepers: 30 s in, then every 60 s, 2.3 s
  cast, 4 s silence within 50 yd). 64364 reaches only raiders carrying the **presser's own** Concentration Aura, so the
  elected paladin (`YoggSaronRoarPaladin`, not a dragger if another can) switches 10 s ahead and presses during the
  cast. **It keeps Concentration while its Aura Mastery runs, and nobody else switches once the roar is claimed**: a ret
  put its usual aura back mid-cast and ended it for everybody. Read the paladin's Concentration by its application
  (`HasAura(19746, guid)`): by name an effectless copy is invisible. The roar's start is re-dated only forward, or an
  earlier start wraps `getMSTimeDiff` and spends a second paladin.
- **No non-tank spell on a Guardian the threat gate refuses** (`YoggSaronHeldTargetCastMultiplier`, kicks exempt): "on
  attacker" DoTs skip the resolver.
- **Area spells need three units worth hitting. User call** (`YoggSaronPhase3AreaMultiplier`; `yogg.p3area`):
  `AoeTrigger` takes off the unit's size, so Yogg counts from 38 yd. Worth hitting: Yogg, leftover tentacles, Guardians
  over the floor a tank holds, within 8 yd of the target. Spells that hit the main target in full skip the count (Divine
  Storm, Whirlwind, Chain Lightning, Multi-Shot, Howling Blast).
- **No non-tank area reaches a Guardian the threat gate refuses**, before the count: a hit wakes a fresh one from its 4
  s stasis onto the hitter and its swing one-shots (34 and 29 such in two windows, killing 22 and 14: Starfall, a
  Felguard's Cleave, Thunderstorm, Seed). Reach is the largest effect radius plus the Guardian's 4. A lasting area also
  holds while that reach touches the spawn ring (38-48 yd from Yogg), so Starfall never casts from the ranged spot. Pets
  are not held.
- **Drain Life is kicked.** Immunity set −286 has SILENCE but not INTERRUPT, so Strangulate, Silencing Shot and Arcane
  Torrent are out, and Avenger's Shield picks its own target. One kicker a cast for 1.5 s (`interruptClaims`). Ask
  `YoggSaronInterruptReady`, not `CanCastSpell` ([casting](../../engine/action-selection.md#casting)). Most time left
  first, none under 1 s left, and **only once the channel is CASTING**: a kick in its first update does nothing
  ([why](../../engine/raid-mechanics-lessons.md#reading-a-boss-script)), and a sixth of all kicks were. Kicks are at
  capacity.
  - **As the last resort only, one bot's cast is stopped for a kick. User call** (`YoggSaronNudgeDrainLifeKicker`): a
    channel 1.5 s in with no free kicker; never a healer, one per channel.
  - **Marks' channels go first, and two kickers are saved for them. User call** (`markKickers`): a channelling Guardian
    doesn't move, so it keeps a hunter's mark in the pile.
- **`yogg-saron mortal strike` puts the healing cut on Guardians, never Yogg. User call**, Wound Poison declined: a
  warrior with the rage (`CanCastSpell` ignores it) strikes one in reach with no cut: healed first, then channelling,
  then under 85%. Only the strongest cut counts.
- **A warlock gets its demon back in phase 3** (`yogg-saron warlock pet`): pets are summoned only out of combat. **A pet
  summoned in combat comes without autocast**, so `yogg-saron pet autocast` turns on a damaging spell, never a taunt.
- **With no Keeper, Heroism goes on the Brain when it is still over 53% as the third trip's portals open. User call**
  (`yogg-saron brain lust`, `YoggSaronBrainPace`, native test): from the shaman on the brain team, once the Brain is
  its target and the team has 15 s left on it. Such a pull mostly needs a fourth trip, and those kill 10 of 25 against
  30 of 32 with three. Whoever stood over 100 yd off keeps the next one.
- **Otherwise `yogg-saron phase 3 lust` casts once Yogg is under 12%. User call**: cast at +4-31 s it ran out
  ~80 s before the crossing with the ranged on tentacles. Kills rose 19 → 25 of 60. The stock path wants a boss target,
  so `UlduarBurstWindowMultiplier`'s Yogg branch holds lust all fight and the node owns it.
- **Phase 2 burst goes only while the bot's target is the Brain** (same branch); **phase 3 burst goes on the adds**
  (`burstAdds`): the shared gate holds it off a non-boss target and no ranged bot cast one in three phase 3s.
- **Army of the Dead is kept for the last seconds. User call** (`YoggSaronElectArmy`; `YoggSaronArmyTurn`, native
  test): one bot death knight, no tank, raises it under 10% of Yogg once a pile is as deadly as
  [the area taunts](#a-protected-raider-takes-the-piles) ask, with no area taunt running, no beacon's mark out and no
  other army up. The elected one saves its runes, and Empower Rune Weapon waits for it all phase 3. Tanks neither
  taunt nor hit a Guardian on a ghoul, and dealers measure their threat on it against the tank it goes back to.
  - Earlier in phase 3 its ghouls held 7-12 Guardians for 40 s and dropped them together, and 5 of 11 pulls lost their
    first tank within 25 s. In the first brain trip, where every army went before, it bought no damage: frost knights
    fell behind the other melee there, unholy gained as much.

### The tanks' saves are kept for the end

**User call: without Thorim the bot tanks' long buttons and the raid's saves wait until Yogg is under 13%**
(`YoggSaronTankSaves`; `YoggSaronSaveTurn`, native test). Pressed by class rules, 158 buttons and 152 saves went before
13% in 59 pulls, and from there a tank in danger was covered 28% of the time. Tanks die from 50-100% inside 2.5 s, so no
low-health rule is in time.

- **Held** except on a pile a failed drag healed, and on a tank under 25% with a Guardian in reach, which gets one own
  button and one save. A human tank is never called for a button a bot's would hold.
- **Rejected: 13%'s chain also for a tank in danger before 13%.** Seconds under a save rose from 29 to 76% and no tank
  was kept by it; 18 of 31 first tank deaths then fell with nothing left.
- **A dragger before its heal gets a save at any health of Yogg's. User call** (`YoggSaronDraggerSaveOpen`), one at a
  time.
- **From 13% a tank with 2+ Guardians at 70%+ within 8 yd has one running at a time**: its own as the last one ends,
  then the raid's 1.5 s ahead, or once an own ready button stays unpressed 2 s. **The raid's save goes on at once beside
  Last Stand, Survival Instincts or Frenzied Regeneration. User call**: they only add health. The tank's own next button
  still waits for them.
- **The tick elects one caster per tank**, the tank under 25% first, then the heavier pile. A paladin only at 60%+, not
  staged, dragging or returning: Sacrifice moves up to its full health. Elected 2 s without casting, it is passed over.
- **A shaman calls the elements only with the mana for the whole totem bar.** The call is free and the core skips each
  totem that can't be paid, so a dry shaman got the two cheapest, still missed two and called again every GCD: 0 mana,
  and Heroism failed on the Brain. The single totem actions still set them one by one.
- **Under 10% mana a priest or paladin casts nothing that leaves less than its save's cost.**

### A protected raider takes the piles

**User call: Hand of Protection, then Challenging Shout or Challenging Roar** (`YoggSaronAreaTaunt`;
`YoggSaronShoutTurn`, native test). A taunted creature keeps an immune victim, so for the shout's 6 s every swing lands
on a 10 s protection. The protection's pacify stops neither cast; Deafening Roar's silence stops both.

- **When**: a tank under 25% with 500 pile weight, or under 13% of Yogg 600 with 4 s or less left of a button or
  save that cuts damage; from 450 the pair is picked and the taunter walks to `…_AREA_TAUNT_SPOT`. **Last Stand,
  Survival Instincts and Frenzied Regeneration only add health, so they don't hold it back**: under 13% with 600 on
  him a tank died within 8 s in 4 of 12 such moments with one of them running, 11 of 93 with nothing, none of 26 under
  Shield Wall, Icebound Fortitude, Divine Protection or Pain Suppression. **Never while a
  beacon's mark is up or dragged**: the shout would take it off its dragger and heal the pile.
- **The shout is cast without `CanCastSpell`**, which
  [always refuses it](../../engine/pitfalls.md#a-bot-mid-cast-cannot-be-moved-at-all).
- **Who**: a bot warrior or druid, no tank or healer, free of Forbearance; a bot paladin in 30 yd, a tank or healer
  last.
- **Order**: protection, then the shout, the rage for it **first**; a druid is a bear by then too, since under the
  protection `CanCastSpell` refuses him bear form and Enrage. A bot's protection is dropped with its shout.
- Meanwhile bot tanks don't taunt or hit those Guardians, dealers' threat is measured against the tank they go back to,
  and the tank counts as covered for the saves. The heals below read victims, so they expect no hit.
- **Rejected: 700 on a bare tank before 13% too**: of 22 such moments one ended in his death within 8 s, and the
  shouts are then missing at the end.
- In a replay of 50 pulls each keeps 19 hits and 133k off a tank. Tanks walking off 30-40 yd meanwhile: not built.

### Heals ahead of the Guardians' hits

The shared [predictive tank healing](../README.md#predictive-tank-healing-raidpredictivehealingh), fed by
`Jobs/YoggSaronPredict.cpp`, at `ACTION_CRITICAL_HEAL + 13` and `+ 14`, under every walk and save. Numbers from a replay
of 60 pulls (38 tank deaths):

- **Only Guardians at 50% health or more count. User call**: all of them outlived 33 for 20 casts a minute off the raid,
  from 50% 35 for 16, from 75% 32 for 12.
- **Two healers ahead**, as both tanks hold a pile (35 outlived, one 31, spikes alone 18), ranked paladin, shaman,
  druid, priest; one with two or three healers, none with one. **The floor is 40%** (31 at 20-30%, 33 at 50%).
- Swings after the next count nothing: one every ~2.45 s, longer than any cast. An Insane raider neither heals nor is
  healed. Under 10% mana nothing that leaves less than the healer's save costs.

### The tanks in phase 3

**The bot tank has to hit the Guardians, not only taunt them.** `FindTankTargetSmartStrategy` ranks by not attacking the
tank, then by `GetDistance`, which takes off Yogg's reach: he always reads nearest. So `yogg-saron guardian control`
(`ACTION_RAID + 3`) owns it, in order: a swap; taunt the nearest loose Guardian (not Weakened, victim not a tank), a
paladin failing that by Righteous Defense on its victim; the 5 yd leash to its pile spot; **build up**: `Attack` the one
nearest to a takeover while its margin is under 20k, and stay on it until it isn't (never while shedding); `Attack` the
one its lead over the highest non-tank is thinnest on, leaving its current one only past 1.5; Yogg rather than walk into
the other pile.
`TankAssist` is zeroed while a holdable Guardian lives within 70 yd, which covers the spawn ring. **Not gated on Thorim
or hard mode**: hard mode means fewer Keepers.

- **It faces its pile** (`yogg-saron tank pile facing`, `ACTION_RAID + 2.75`; `YoggSaronPile`, native test): a hit from
  outside the front 180° gets no dodge, parry or block, and those landed twice the damage. Its target stays inside ±40°.
- **Two piles. User call**, 7.5 yd north and south of the melee spot, outside each other's Consecration and Swipe: one
  shared pile sat on whoever led threat and killed him in 2-3 s. The place among the group's tanks counts the dead, so a
  death moves nobody.
- **A pile is weighed by damage, not head count** (`YoggSaronPileWeight`): 1 plus 1.8 per Empowered stack. A tank dies
  per 2.5 s in 0.1% of samples under 40, 2.5% at 50-80, 21% over 100.
- **A loose Guardian goes to the lighter pile** (`YoggSaronLighterPile`) while that tank can take it, until it is within
  15 yd of its victim. Chain, swap and shed taunts never wait, nor a drag return.
- **Taunts alone cannot balance the piles**: the tank with a second taunt held the heavier one in 30 of 30 pulls.
  Waiting out the lighter tank's cooldown can't help either: a loose Guardian reaches the ring in 1-3 s.
- **The ranged hit the heavier pile first. User call** (without Thorim). It evened nothing, and evenness does not decide
  the pull: kills had less even piles than wipes.
- **The swap stays for a tank under 50%** with 3+ Guardians and the heavier pile: a tank at 70%+ takes it, and for 8 s
  the holder sheds (its threat skills blocked). **A Guardian on a raider goes first while the holder is over 35%. User
  call**: it one-shots a healer, and the holder usually outlives the cooldown. The swap starts on the first take that
  **lands**. A shedding holder back at 70%+ still taunts a Guardian on a raider. A tank under 50% leaves loose ones to
  one at 70%+.
- **The control owns every phase 3 taunt** (`yogg-saron phase 3 taunt hold`): the class nodes spent 26 taunts in four
  phase 3s on rooted tentacles, the other tank's Guardians or their own, none on a loose one. **It skips a Guardian
  already carrying a taunt**, except to chain.
- **A warrior tank keeps Vigilance on the other tank**: every hit on it resets Taunt; the generic picker wants the best
  geared dps, whom Guardians rarely swing at.
- **A fresh Guardian leaves its 4 s stasis on zero threat**, so the first heal anywhere takes it. **Rejected: hunters'
  Misdirection onto a tank** (10 of 105 spawns inside the stasis, no fewer on raiders).
- **A taunt from the pile runs out before the Guardian arrives** (41-63 yd at ~11 yd/s against 3 s), and at the fade any
  raider above 110% takes it. So the other bot tank **chains** a taunt with 1 s or less left while it is still outside
  the holder's range (`YoggSaronTauntFadesShort`). Never Righteous Defense, which takes his pile, and never a dragger.
- **Righteous Defense waits until the Guardian is within 35 yd of the paladin or 15 of its victim**
  (`YoggSaronDefenseInTime`): it reaches any distance, and from over 45 yd the taunt ended on the way, 41 of 90 onto a
  raider within 4 s against 49 of 217 from nearer. Until then he isn't the lighter pile the other tank waits for.
- **Lay on Hands is kept for the tanks. User call**: pulls spent all four on dps in phase 1. In phase 3 it goes on the
  lowest tank under 20%. A tank keeps Avenging Wrath while Divine Protection is ready within 30 s.

## Squeeze breaks on immunity

Removing the Squeeze aura (64125 / 64126) kills the Constrictor and drops the passenger, so a grabbed mage casts Ice
Block and a paladin Divine Shield (`yogg-saron squeeze escape`). Feign Death and Vanish do not remove a periodic damage
aura.

- **A Constrictor holding somebody outranks the Crusher**: 99k health dies in ~2 s under the ranged. Melee take one only
  within 7 yd edge to edge; a farther one arrived as it died.
- **A paladin rescues the other eight classes with Hand of Protection** (`yogg-saron squeeze rescue`, `ACTION_RAID + 6`;
  10278 purges physical auras): lowest health within 30 yd, not under Forbearance, one claim a victim, never itself. The
  main tank too: held, he holds nothing. Squeeze costs no Sanity.
- `yogg-saron hand of protection reserve` blocks the class `hand of protection on party` in the encounter: it only picks
  a non-tank under 30%, and a squeezed bot is near full ([classes/paladin.md](../../classes/paladin.md#traps)).

## Known gaps

- Fresh Guardians on healers at the start of each spawn: unsolved.
- What still wipes it, by deaths: the race after the first tank death or a late crossing of 12%; Shadow Nova on the
  melee stack; raiders a fresh Guardian kills; then a few each to Drain Life, Death Ray, Gaze, Curse of Doom.
- Open leads, unasked: marks whose heal fails on a tank; a tank dragging beacon 1; a tank under Sara's Fervor running
  with its Guardians; paladin and DK drag taunts as late as a hunter's shot; handed-on marks taunted from the pile; a
  Crusher's cone on the melee stack at wave 1; a nova gap gated on health; pet splash on stasis Guardians; a fresh spawn
  finding both taunts spent on returns; the 11/13 yd Crusher avoid circle, sized for its 8 yd reach before core
  `2026_11_06_01` (4.5 since), keeps melee ~3.7 yd farther out than needed.
- Why Thorim's mercenaries join: always on the first trip's priest, 8 of 60 pulls.
- Some designs lack a duty's class: a rogue's nova Feint (not in A), drag lanes and hunter drags.

## Test runs

Scenario `uld-yogg` ([raid test runs](../../systems/raid-test-runs.md)): Sara starts by herself once a player is within
90 yd, so the raid drops outside the chamber doors at 114 yd and the start moves it to 84. Keepers: **Freya only** or
**none** (user; freeing Thorim too was declined, as more than one Keeper is not that hard mode). Only 25-man ran.

**Done** (the user, 2026-12-06: "good enough") on `2cc158057`: clean 12/12/12 of 20 per design, kills 15/14/16. B's
damage on Yogg is its roster's (no beast mastery hunter, no cat).

**The goal is a win with no Keeper** (the user, 2026-12-24), 8 kills of 10 per design, deaths aside: Sanity then never
comes back and nothing stands in for a Keeper's passive, so no rule here may need one. Baselines (`--survival` and
`--ahead`, both `--window`):

| A pull | Freya, 60 pulls to `9aed8c1b4` | Freya, 30 on `7a4835dc6` | Freya, 30 on `476b865af` | Freya, 30 on `b41aa01fd` | None, 30 on `9e5afc2f4` | None, 57 on `476b865af` | None, 30 on `b41aa01fd` | None, 30 on `3fdde6d96` | Freya, 30 on `177bcd0c2` | None, 30 on `2ec4d1f28` | Freya, 30 on `2ec4d1f28` |
|---|---|---|---|---|---|---|---|---|---|---|---|
| Kills | 46 | 24 | 29 | 29 | 13 | 40 | 22 | 28 | 28 | 25 | 28 |
| Skull hits walking / standing | 142 / 41 | 63 / 40 | 51 / 35 | 51 / 33 | 67 / 39 | 64 / 35 | 65 / 38 | 60 / 28 | 60 / 34 | 61 / 32 | 56 / 34 |
| Median Sanity at phase 3, the lowest raider's | 88, 40 | 88, 48 | 100, 52 | 96, 50 | 73, 34 | 74, 38 | 73, 37 | 76, 38 | 92, 48 | 76, 37 | 97, 48 |
| Gaze hits a raider and gaze, ranged / melee | 1.18 / 0.87 | 0.59 / 0.97 | 0.67 / 0.97 | 0.64 / 0.92 | 0.43 / 0.84 | 0.51 / 0.88 | 0.53 / 0.86 | 0.63 / 0.90 | 0.61 / 0.93 | 0.58 / 0.89 | 0.69 / 0.91 |
| Guardians off a tank onto the ranged, those dead in 4 s | 3.6, 0.26 (50 pulls) | 7.3, 1.10 | 1.9, 0.07 | 1.4, 0.07 | 7.0, 1.23 | 2.2, 0.18 | 2.2, 0.20 | 1.8, 0.10 | 1.5, 0.03 | 1.7, 0.17 | 1.1, 0.07 |
| Area taunts | 0 | 0 | 0.97 | 1.20 | 0 | 1.70 | 2.23 | 1.83 | 1.20 | 1.77 | 1.14 |
| First tank death | +181 s | +193 s, in 10 | none | +234 s, in 1 | +201 s, in 22 | +177 s, in 24 | +204 s, in 14 | +194 s, in 6 | +196 s, in 2 | +184 s, in 8 | +184 s, in 2 |
| Yogg at 12%, dead after | +148, 44 s | +143, 47 s | +130, 41 s | +129, 41 s | +158, 48 s | +147, 46 s | +164, 53 s | +140, 46 s | +131, 42 s | +137, 48 s | +132, 41 s |
| Pulls with a tank dead in 4 s from 60%+ | 28 | 5 | - | - | 12 | - | - | - | - | - | - |
| Guardian hits of 8k+ with a cast heal under way | 37% | 48% | - | - | 50% | - | - | - | - | - | - |

The first column is before the sideways walks, early turns, places beside Yogg, area taunts and heals ahead; the area
taunts first fired on `476b865af`. Of its 57 pulls with no Keeper a server freeze voided 27 for the kill count.

**Tried and dropped**: a tank or the pets holding a leftover Crusher (Crush ~20k every 0.6-1.8 s); a longer portal
spread lead and the farthest cluster first in Icecrown (simulated); a 10 s nova gap in the handover (a quarter of its
kills are DoTs inside it). The user declined phase 3 ranged on the lowest Crusher only.

## What it costs

5.5% of `UpdateAI` in the baseline (`uldtoc-before`), the dps resolver, the tick and the phase 1 spacing sweep first.
Method and settled negatives:
[raid-mechanics-lessons](../../engine/raid-mechanics-lessons.md#what-a-strategy-costs-per-raid), which also holds the
open walk-latch growth in `YoggSaronBodyDetourAction`. Per-pass answers must stay per pass:

- `IsAllowedTargetOnce` and the portal plan are keyed on the ms too, since the nova gap, brain hold and staleness
  windows read the clock. `YoggSaronPhase` lives in `YoggSaronPassReads` beside the reads it is built from. Outside a
  trigger pass everything asks live: an action can move the phase mid-tick.
- **Unverified live**: the instance-script lookup for Sara, Yogg and the Brain, the target-exclusion gate, the
  phase-first reorders and the entry-first Guardian list had no shadow comparison or `pmon` run.
- **Open, behaviour-neutral**: `YoggSaronPhase3PositioningTrigger` runs the whole Sanity trigger a second time;
  `YoggSaronRoomStateOf` and `YoggSaronBrainRoomApproachable` sweep the room twice; the three illusion doors' guids
  could be cached per instance (never a miss); objects built every tick to read a constant (`FollowMasterStrategy`,
  `TankFaceStrategy`, a `YoggSaronTrigger` per candidate).
- **Left alone on purpose**: gating the exclusion sweep on boss state (Guardians spawn from clouds before the pull); a
  cheap test before the Sanity trigger's well read (it is the pass's first read of that slot); one
  `StampYoggSaronNovaGates` sweep per tick (each bot's is anchored on itself); holding the `YoggSaronStateOf` pointer
  (entries can be erased); `checkInterval` throttling (reaction time).

## Reading a trace

`tools/botobs/bosses/yogg_saron.py --help` lists the views. It names any `yogg.` key missing from the whole trace: the
recorder dropped it, not proof the thing never happened.

| Topic | `yogg.` keys (values) |
|---|---|
| Phase and pull | `phase`, `engaged`, `handover` (`clearing` a tank / `away` / `lead` / `holding` / `clear`), `leftover`, `tankrez` |
| Phase 1 | `p1dodge`, `p1station` (`door` / `band` / `stack`), `p1leash`, `p1pull`, `p1focus`, `p1taunt` (`counts` / `beyond`: whether the death would still count for Sara), `p1leave`, `cloudreach`, `novaraid`, `novadef`, `novaext`, `sachold`, `humancall` |
| Platform | `knockback`, `crush`, `deathray`, `castcut`, `rayportal` (`clear` / `side` / `dash` / `held`), `raydetour` / `raymelee` / `rayspell` / `rayheal`, `levelwalk`, `detour`, `stunned`, `petguard`, `judgement`, `powerbreak`, `walk`, `walkstep` |
| Portals, Sanity | `raylink` (Brain Link's walk: `clear` / `held`), `wave`, `brainlust` (`brain` / `burn`: where Heroism goes, one a wave), `portal` (`notteam` / `waiting` / `spreading` / `holding` / `late` / `clicking`), `portalslot`, `brainteam`, `benched`, `portalcancel`, `brainlink`, `sanity` (`low` / `topping` / `refill` / `idle`: the walk's reason, not a level), `squeeze` |
| Brain level | `room` (what the bot read), `roomstate` (`walkingin` / `fighting` / `doorshut` / `tobrain` / `atbrain` / `reprisal` / `staged`), `tentacle`, `spread`, `share`, `reprisal`, `reprisalwait`, `reprisalheal`, `regroup`, `skull`, `skullturn`, `skullwalk`, `brainspot`, `brainhold` (`open` / `dots` / `hold` / `finish` / `clear`), `charge`, `dash`, `nitro`, `exit`, `exitcancel` |
| Phase 3 | `station`, `gaze`, `earlyturn`, `burn`, `meleeburn`, `areaduty`, `areacover`, `arearefused` (the spell the core turned down), `areataunt`, `army`, `armyturn`, `p3area`, `p3reach`, `p3dot`, `p3pile`, `ahead`, `spike`, `lust`, `lustready` (`burn` / `brain`), `mortalstrike`, `healcut`, `kicknudge`, `markkick`, `roar`, `warlockpet`, `petautocast`, `healerengine` |
| Phase 3 tanks | `tankhold` (what guardian control did), `flip` (on the raider a Guardian turned to: its guid, the tank's threat, the raider's, ms held), `pilespot`, `pileface` (covered before, after), `tankswap`, `swapdefer`, `tankshed`, `saveturn`, `tanksave`, `raidsave`, `tankloh`, `vigilance` |
| Beacon | `beacondrag` (`claim` / `reach` / `taunt` / `missed` / `hold` / `shot` / `feign` / `release` / `return`), `beaconspot`, `beaconshot`, `beaconstage`, `beaconbear`, `dragcover` (cover, mark health), `dragdef`, `dragext` |

**What the rows do not say:**

- Sanity is 63050 in the aura stream: don't add a probe. A removal row carries no stack count, so skip `r:1` rows or
  every bot reads as Insane. Induce Madness leaves only the Insane aura.
- A portal taken shows only as the bot's own Illusion Room cast (63988), a click on a spent one only as 51347. A clean
  exit often leaves no `yogg.walk` row.
- A Weakened Guardian's 1 HP reads 0%: presence is a fresh row, not health. Thorim's casts never reach the recorder.
- A failed taunt never reaches a cast row: read attempts off the action rows. A taunt's fade and a swing on an immune
  victim leave no row either.
- A heal row carries no room and nothing shows sight. A cut cast still logs its full cast time; a channel logs none.
- The damage split is by each bot's target, so a melee bot on Yogg cleaving the pile reads as all Yogg (38% there
  against 22% in the combat log). `yogg.p3area` is by centre distance, a lower bound.
- `yogg.regroup`, `yogg.p1dodge` and other derived notes are written only when their value changes.
- **vetoes** by multiplier and action, **frozen bots** and **launches** exist because this fight fails in ways no
  per-mechanic view sees: a zeroed walk with nothing in its place is a bot standing still.
