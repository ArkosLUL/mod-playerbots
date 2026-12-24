# Yogg-Saron
## Phase 1: Sara is friendly, and only Guardians can hurt her

Sara is `FACTION_FRIENDLY` all of P1, and her `DamageTaken` zeroes anything whose attacker is not a
Guardian of Yogg-Saron (33136). The Shadow Nova Sara each casts as it dies (65719, 15 yd, a flat **25,000**)
is her only damage source, so P1 is a counter: her health over 25,000 kills **on top of her**, and a kill
outside 15 yd buys nothing.

**Take her health from the trace, never `creature_template`**: its 199,999 gives eight kills, and she
measures **240,000 at 25 raiders** and **237,500 at 24**, so **ten**
([boss health is scaled](../../engine/pitfalls.md#configuration)). `yogg_saron.py --phases` reads her
`unit` row. A pull wiped at 9 of 10 with four kills spent 18-22 yd out.

Guardians have no movement script (`SetInCombatWithZone`, then a vanilla threat table), so **where melee
stand is where a Guardian dies**, hence the melee leash.

**Sara, Yogg and the Brain are read off the instance script** (`YoggSaronFindNearestCreature`): no bot holds
threat on them, so `"find target"` returns null
([pitfalls](../../engine/pitfalls.md#things-the-bot-cannot-see)) and once left all 21 Yogg nodes dead
through two wipes. The core registers one of each (`BOSS_YOGGSARON`, `DATA_SARA` 760,
`DATA_BRAIN_OF_YOGG_SARON` 761); the read answers as `FindNearestCreature(entry, 200, true)` and runs that
sweep past `|dx| + |dy| < 200`
([why](../../engine/raid-mechanics-lessons.md#what-a-strategy-costs-per-raid)). So the phase read is cheap,
and a phase test belongs **ahead** of any hazard sweep. The other 200 yd reads — Sanity Wells, illusion
doors, the tentacle check, skulls in arc — are cached once per trigger pass (`EncounterTriggerPassId`;
`thread_local`, as a pass runs on one thread) and read live in actions and multipliers, where an earlier
action can have changed them.

**Neither her presence nor her combat is the pull.** `LoadAllGrids` makes her findable from instance
creation and `Reset()` leaves her visible with the clouds orbiting, so "Sara exists" holds between pulls,
and the Ulduar strategy runs in the non-combat engine too. Her combat flag comes 19-24 s late
([a call site is not proof](../../engine/pitfalls.md#detection-that-never-fires)): only her own P1 casting
landing on somebody sets it, `EVENT_SARA_P1_DOORS_CLOSE` at 15 s plus a 4 s cast.

**The pull is `GetBossState(BOSS_YOGGSARON) == IN_PROGRESS`**, set on `InitFight`'s first line 5 s after
any player comes within 90 yd, and read by `BossStateGateLive`. It is trace t=0 (`pull src=bossstate`,
[observability](../../systems/observability.md#lifecycle)); no Guardian has ever beaten it, the first
appearing at 10.1-10.2 s.

`YoggSaronPhase` is the single read every node routes through, behind that boss-state test — phase 1 is
Sara, phase 2 Yogg with Shadow Barrier, phase 3 Yogg without it plus the Brain — and it writes
`yogg.phase`. Sara lives into P2/P3 at 1 health, so "Sara is alive" is no phase test by itself.

**Phase 1 positioning starts at the door, at the pull.** The raid is 72-103 yd out at t=0. The station, the
leash and the walk guard take any bot inside `…_P1_DOOR_RADIUS` (120 yd, `YoggSaronInPhase1Approach`),
Guardian up or not, so everyone walks in at the pull (at Sara's 90 yd start radius, bots walking back to
103 yd as she started stood there all phase 1), and the walk guard keeps that walk off the clouds:
with every mover firing at once, ranged once ran in through orbits 4 and 3 as clouds passed (two Guardians
by 16 s). The spacing and control triggers, the nova covers and the focus re-pick still wait for
`YoggSaronInPhase1Room` (outer orbit + reach, 69.3 yd), a distance read ahead of the phase read. Combat is
no gate (every Guardian's `Reset` calls `SetInCombatWithZone`, so the instance is in combat from ~10 s),
and it stays out of `YoggSaronPhase`, whose read writes the shared `yogg.phase` latch. `--room` counts P1
moves begun outside the room with 2.5 yd of slack (`GetDistance2d` takes off the bot's 1.5 yd reach and the
move lands a tick after the read), marks the station's and leash's walk in, and prints when each role got
inside.

**The walk-in does not wait for a real player** (user, 2026-11-22: a strategy runs the same code with or
without one, so unattended pulls test what real raids run). Sara starts once anyone is within 90 yd, so the
raid has to go in anyway, and waiting for the room left a bot-only raid nobody to follow: four test pulls
stood at DC's start, 84 yd out, for ~2 min while 7-8 Guardians piled onto the tanks, and Dark Volley wiped
them.

`IsBotMainTank` is false for **every** bot while a human holds main tank, which silently disabled the
phase 3 control node; `IsDesignatedBotTank` falls back to the first living bot tank.

## The two spells that wipe P1

| Spell | Shape | Answer |
|---|---|---|
| Shadow Nova 62714 / 65209 | instant, uninterruptible, DBC 15 yd but **16.2 measured**, on a Guardian's **killing hit** (it dies 100 ms later), also hitting other Guardians (below) | ranged and healers stand off; melee mitigate it and hold their ground, only a Fervor holder leaves (below) |
| Dark Volley 63038 / 65330 | 1500 ms cast, 35 yd, `InterruptFlags` 0xF | interrupt it — distance is no answer |

They were ~97% of raid damage across two wipes; the nova leads with few Guardians up, Dark Volley once
14 are.

**Dark Volley:** 25-man **normal** casts 63038, so the ids do not split 10/25; test both
([difficulty ids](../../engine/pitfalls.md#detection-that-never-fires)). The class interrupts look only at
the bot's current target and caught under a third, hence `yogg-saron dark volley`, which offsets each
interrupter by its index so the raid does not spend every cooldown on one cast. Its trigger answers for
**this** bot — a caster in its own reach, not claimed by another — since a bot that claimed the tick at
`ACTION_EMERGENCY + 1` and then found nothing in reach wasted 63 of 92 attempts.

**The nova goes off on the killing hit, not as a cast**: `boss_yoggsaron_guardian_of_ys::DamageTaken` leaves
the Guardian at 1 health, casts it triggered, zeroes all further damage and kills it 100 ms later, its
`JustDied` casting Shadow Nova Sara. So nothing interrupts or outranges it once the Guardian takes that hit in
the stack, and **its kill zone is Sara**:
once every kill landed inside 15 yd, novas caught 12-23 raiders each and were 65% of damage taken.

### The nova's tail, and shadow resistance

**Plan against the tail; the median is survivable.** Pools run **23,387** (enhancement shaman) to
**30,549** (warrior). The ordinary hit holds a ~17,500 median, but the worst ran **25,025** with the
raid's shadow resistance up and **26,692** without, and the unresisted roll appeared only without it
(0 of 515 hits against 9 of 137).

**`…_NOVA_EXPECTED_DAMAGE` is 28,600**, the smallest figure consistent with every death: a ret paladin
died from a full 28,582 on a recorded 26,692, because 65209's two `SCHOOL_DAMAGE` effects outrun the one
row the trace records per raider. Only the two warriors and the tank of 24 raiders have that bar.

**Keep 130 shadow resistance up; losing it uncovers the unresisted roll.** Mean mitigation barely moves
(22.2% against 21.4%); the floor goes. With it up, 759 hits resisted a median 21-22% and never under 10%,
and only two novas in one tick killed from full; without it a single one did.

**Where the 130 comes from barely matters.** Shadow Resistance Aura 48943 and Prayer of Shadow
Protection 48170 both carry EffectBasePoints 129 on aura **143** `MOD_RESISTANCE_EXCLUSIVE` (48169 too),
which `Unit.cpp` reads with `GetMaxPositiveAuraModifierByMiscMask` — **the highest, never the sum**. The
priest buff covers the raid alone; the exclusive aura slot is worth spending only where something beats
130.

**Aura Mastery 31821 does, so the aura goes to the paladin that has it.** Aura **108**
`ADD_PCT_MODIFIER` on all three effects at 99 base points is **+100% for 6 s**: 260, the one state in the
fight above the Prayer's floor. Left to the class logic the two never met (the aura went to the
protection tank, which cast Devotion back; Aura Mastery went off a critical-heal node after the hit; a
ret picked Retribution Aura 54043).

- `IsYoggSaronShadowAuraPaladin` elects the lowest-GUID **bot** paladin that knows Aura Mastery and can
  cast a resistance aura (a bot cannot double a human's aura). `yogg-saron shadow aura action` puts it
  up, `yogg-saron shadow aura hold` blocks every other aura on that bot (the slot is exclusive, so its
  buff strategy trades it back next GCD), and `yogg-saron aura mastery hold` keeps the class node off the
  cooldown.
- The trigger tests `HasAura(…, bot, false, true)`, **its own copy**: a human's sits on every raider and
  otherwise reads as done.
- The room check is distance only, so the election and holds end on `roarExpected` (phase 3), where Aura
  Mastery goes with Concentration Aura.
- **The other paladins keep off the slot.** Copies from two casters coexist and only the strongest keeps
  its effects ([pitfalls](../../engine/pitfalls.md#detection-that-never-fires)), so three on 48943 is a
  ping-pong: 207 hand-offs in 110 s, and the elected press 15 ms before a nova doubled nothing because
  dominance had not flipped to it. `yogg-saron shadow aura other hold` keeps every non-elected paladin off
  48943, Aura Mastery and the two generic `shadow resistance action` nodes (their action adds a strategy
  that re-casts the aura), only while somebody is elected; nothing else of theirs is held, so their buff
  strategy puts Devotion or Concentration back. It stops a **cast**, not an aura already up from before
  the pull, so hand-offs only halved.

**An instant that empties a bar is mitigated or not survived**: healers out-healed the melee 1.7 to 1 and
two novas in one tick still killed eight from full. All 25 P1 deaths over four pulls were this spell, none
with a cooldown up.

### Sara's Fervor and Sara's Blessing

**Sara's Fervor (63138) makes the nova a one-shot.** The DBC gives +20% damage done and **+100% damage
taken** for 15 s; the core implements none of it, so the spellbook and every server grep are silent, and
`DispelType 0` means nothing lifts it. Measured 39,430 and 45,340 against a 23,537 pool.

So a holder leaves on the widest gate anyone gets, `…_FERVOR_NOVA_HEALTH_PCT` (**50%**):

- **Not tighter**: a 50% warning ran a median 9.2 s and came under the ~2.5 s a 15 yd walk takes once in
  98 novas, against 30 of 98 at 20%; focus fire leaves a Guardian at or under 20% for only 0.9-1.0 s.
- **Not wider**: Fervor's 15 s outlasts the 10.4 s between novas, so a holder meets one whatever the
  gate, and "every Guardian in reach" held on 100% of melee ticks, sending holders out early, dodging
  nothing and waking Guardians 20-30 yd out.
- **The hold travels with the gate, and that is the live hazard.** `yogg-saron phase 1 walk guard
  multiplier` pins a holder outside only while the gate holds, and 11 of 40 landings had a Guardian
  inside 22 yd with none under 50%: a warlock walked to 3.5 yd of the middle took 41,832. Watch where an
  unheld holder ends up.

**Sara's Blessing (63134) is a heal with a 20 s tail, and nothing reads it.** Effect 1 heals 27,000,
effect 2 ticks 6,000 shadow every 2 s for 20 s (~40,000 resisted, `DispelType 0`). Net about −13,000 on a
30,000 pool: it kills nobody alone but leaves the holder unable to take the next nova. Shadow school, so
48943 cuts it.

**The ranged "chasing me" rule needs a stack test.** The station clears a blast on the stack by about a
yard, so the back line ignores a low Guardian **the tank still holds there**
(`YoggSaronGuardianOnTheStack`) and dodges one that has left it, whoever either is hitting. A low
Guardian on the stack stays 16.2-17.0 yd off the back line; at the handover one came to 2.2 yd.

**So a back-line dodge never lands inside the band's inner edge** (`…_P1_BACK_LINE_INNER_EDGE`, 20.5 yd,
as `set.clear` and `set.fallbackClear` for ranged and healers): ignoring the stack is safe only from there.
Unbounded, the dodge's middle bias put half of all back-line phase 1 dodges over windows 19-27 inside it
(1003 of 2025, 887 of them cloud steps), and 40 of 83 back-line nova hits, 7 of 12 deaths, fell on a bot
still standing where one left it. One pull's back line stepped off an orbit-1 cloud to 12.8 yd, then
dodged a low Guardian through the middle, and two stack novas 3 s apart killed eight.

### The nova cooldown ladder

A flat cut of 20% saves 14 of the 25 deaths, 30% 19, 40% 23, 50% all. Cuts **multiply**
(`Unit::GetTotalAuraMultiplier` is `AddPct` per aura, read from `SpellDamageBonusTaken`) and none of these
spells shares a `spell_group`, so Pain Suppression over Shamanistic Rage is `0.6 × 0.7`, a 58% cut.

**The estimate is one figure, read and never copied.** `YoggSaronNovaDamageEach` is 28,600 unresisted,
or `…_NOVA_RESISTED_DAMAGE` (**25,740**) for a bot at `…_NOVA_RESISTED_AT` (130,
`GetResistance(SPELL_SCHOOL_SHADOW)`: Prayer, aura, Aura Mastery and gear at once), read by the estimate,
the raid count and the external gate. A resisted nova never landed past 23,702 (p99) over 892 hits, and
planned at 28,600 a full-health melee bot read as at risk and emptied the externals. A raid count spelt
as its own `MAX_CHAIN × EXPECTED_DAMAGE` copy went unreachable once the resisted figure lowered the
ceiling (51,480 against 57,200), and the raid held Divine Sacrifice all fight.

- `YoggSaronNovaDamageFrom`: that per low Guardian in reach, at most `…_NOVA_MAX_CHAIN` (2), doubled
  under Fervor. `YoggSaronNovaLeavesNothing` is `health <= expected`.
- **Plan an unresisted bot against the unresisted hit or the gate never opens**: at the resisted median
  the threshold was 21,750, under every pool, so only an already damaged bot qualified and buttons fired
  after the nova.

**Only a chained nova is worth a cooldown** (`YoggSaronNovaChained`, shared by the raid cover and the
external gate): two low Guardians in reach (one on a Fervor holder), a Sara's Blessing holder, or a
Guardian death in the last **6 s** (`…_P1_NOVA_GAP_MS`), and `YoggSaronNovaLeavesNothing` still has to hold.

- One nova reads lethal on anything under ~86% of these bars: 5 of a pull's 7 externals went before
  anybody died, and three paladins spent Divine Sacrifice in the first 73 s on novas nobody fell below
  8,020 to, so it was 8.2 s short of the double nova that killed five.
- The death clause is because **a pair goes off one after the other**: by the time the second Guardian
  is low the first is dead and the count is one. Not 10 s: Guardians die every 7-10 s in phase 1, so it
  would open on 8 of 9 novas.
- One button may not save a bot that low: under 23,316, Hand of Sacrifice or Pain Suppression alone
  leaves too little; Aura Mastery plus either, or Guardian Spirit, does.

**Two health gates, and the tighter one decides whether to spend.** A Guardian first under **20%**
detonated a median 3.5 s later, as late as 14; under **10%** a median 1.2 s, 90% within 3.8 and 5 of 135
past 5 s (windows 9-12). So `…_NOVA_NOW_HEALTH_PCT` (10) is where a bot spends its own button and a
healer its external; `…_NOVA_SOON_HEALTH_PCT` (20) and its 12 s window are Divine Sacrifice's alone, since
one cast covers 25 raiders for 10 s. Everything here is instant, so 0.3 s is castable. At the wider gate
the raid emptied eight cooldowns on one mild nova and had nothing for the next eight.

**The button's `needMs` counts down to the nova** (`YoggSaronNovaNeedFrom`), as the
[shared picker](../README.md#defensive-windows-and-threat-brakes) needs: `…_NOVA_NOW_DUE_MS` (4 s) from
the Guardian's first read under 10%, the soonest Guardian in reach deciding, then
`…_NOVA_OVERDUE_NEED_MS` (1 ms). So a running button covers while it outlasts the nova, and once the nova
is overdue, until it fades. A fixed 5 s read a 5 s Anti-Magic Shell as no cover the tick after its cast
and stacked Vampiric Blood or Icebound Fortitude on it.

- The first read (`novaGates`) is stamped room-wide by the encounter tick of every bot in the room; one
  taken only when a bot first reads itself at risk comes late and overstates `needMs`.
- Due at 4, not 5: a 5 s button cast on the stamping tick reads a few ms short after its first aura
  update, and the next goes on top. Above 5, Anti-Magic Shell and Cloak of Shadows go only once 5 s are
  left.
- Overdue at 1 ms, not 0: a 0 `needMs` means no nova in reach and stands the button down.

Three tiers, in relevance order, since one cast covering 25 raiders beats any single bot's own:

- **`yogg-saron nova raid cooldown`** (`ACTION_EMERGENCY + 7`), once a chained nova threatens
  `…_NOVA_RAID_COUNT` (3) of the stack (`YoggSaronNovaHurtCount`). **Aura Mastery first**
  (`YoggSaronNovaRaidCover`) whenever the elected paladin has its own aura up and the cooldown ready: it
  costs the caster nothing, where Divine Sacrifice redirects 30% of the raid's damage onto it. Both run
  120 s against a nova every 10; `yogg.novaraid` records which went. Aura Mastery is cast directly, as the
  roar press is, so the cover needs no class `aura mastery` action (upstream has none); Divine Sacrifice
  goes through its class node so `cancel divine sacrifice` stays its continuer. **Claimed per Guardian**
  (`ClaimYoggSaronNovaWindow`; `…_NOVA_WINDOW_MS`, 10 s, is that Guardian's window), the lowest in reach,
  which every paladin in the pile agrees on since all sweep the same 17 yd. A 10 s stretch of wall clock
  held by whoever took it left the second Guardian of a 3.2 s pair uncovered with two Divine Sacrifices
  ready; Guardians die 1.8-4.5 s apart.
- **`yogg-saron nova defensive`** (`+ 6`): the bot's own, from `NextMagicDefensive`, by **spell id**,
  shortest cooldown first and never two at once — Anti-Magic Shell (45 s), Barkskin and Shamanistic Rage
  (60 s), Cloak of Shadows (90 s), Icebound Fortitude (120 s), Divine Protection and Survival Instincts
  (180 s). No claim: a personal button covers one bot. By id because Anti-Magic Shell by name never cast
  ([pitfalls](../../engine/pitfalls.md#names-fail-silently-at-runtime)): `NextTankDefensive` /
  `NextMagicDefensive` return the id and `PickDefensive` tests it, safe because all eleven rows are
  single-rank, while `castName` stays the action name `IsHeldTankDefensive` and the class contexts match
  on.

  **A rogue Feints first** (`YoggSaronNovaFeintFor`, `yogg.novadef` `feint`). Feint 48659 (10 s cooldown,
  20 energy, at an enemy in melee range) is aura 229, −50% on every school for 6 s, which
  `Spell.cpp`'s `CalculateAOEDamageReduction` applies to the nova's area effect. It stays out of the
  shared table, whose callers also plan single-target hits. Without it no rogue ever Feinted, and 20
  rogue phase 1 deaths over 60 pulls were each one nova on a 19.5-24.7k bar that half the hit leaves
  standing. It goes while half the hit leaves the bot standing, else Cloak of Shadows, else Feint anyway;
  never over a running Cloak or a Feint that covers. The external gate counts it as the rogue's own 50%.
- **`yogg-saron nova external`** (`+ 5`): a healer's (Hand of Sacrifice any paladin's), in worth order
  `pain suppression`, `guardian spirit`, `hand of sacrifice`, chained novas only, **claimed per Guardian**
  (`ClaimYoggSaronNovaExternal`): claimed per victim, `YoggSaronNovaVictim`'s pick flipped between ticks
  and four Hands of Sacrifice went in 15 s. The victim is whoever the nova leaves furthest past dead
  **after their own button** (`BestMagicDefensiveCut`; a human counts as having none, since nothing makes
  him press on cue), so a rogue who dodges it outright comes behind a warrior with nothing, and a Fervor
  holder is always first. Guardian Spirit is the one external that answers a Fervor holder's one-shot.
  Hand of Protection is out: physical only, and it sheds threat. **Hand of Sacrifice goes only while the
  caster outlives its own coming nova plus the 30% it takes off the victim's**
  (`YoggSaronSacrificeAffordable`; `yogg.sachold` names the victim when held): a retribution paladin in
  the pile takes both, which was in 5 of its 9 phase 1 deaths over one window.

**The external and the raid count consider melee and tanks only** (`YoggSaronNovaCandidate`): the back
line stands outside the blast by design, so a cooldown spent there is lost to the pile.

Each claim is taken **after** the caster has something castable, or one that claimed on sight would beat
the rest to the victim and then cast nothing.

**A human holding a Guardian is called** ([calls to human tanks](../README.md#calls-to-human-tanks)) when
the nova would kill him: Anti-Magic Shell at the 10% gate (5 s, so it can't go earlier), any other button
at 20%, which a 12 s button still covers and which leaves him time to react.

**`YoggSaronNovaHold` keeps the class triggers off all of it** — `yogg-saron nova defensive hold` over the
melee row, `yogg-saron nova cooldown hold` over the externals and Divine Sacrifice — for all of phase 1,
where every death measured was a nova, and after it while a Guardian lives inside `…_P1_ROOM_RADIUS`, so
phase 2 spends normally on Crush and the Death Rays. A 17 yd test let go with two still alive, and the
class nodes spent Aura Mastery and a Divine Sacrifice on an already hurt raid. Otherwise every one fires on
"I am already low", after the nova. Tanks and the back line keep theirs, for the Guardians one holds and
the Dark Volley the other eats.

**Two gaps left, both deliberate.** A **dps warrior has no row**: Last Stand is a protection talent and
Shield Wall needs a shield (871: `EquippedItemClass` 4, subclass mask 64), so `CanCastSpell` rejects both.
No warrior button closes it — Enraged Regeneration (55694) heals 3% a second for 10 s against a nova that
lands in 50 ms. And nothing walks them out of phase 1 either (below).

### Melee mitigate in phase 1, and leave after it

**No pool gets a melee bot out of the blast in phase 1.** Surviving 28,600 needs 18% off for the
smallest pool, so any 20% button saves every melee, but supply does not: 13-16 cooldowns per phase 1
against 11 novas hitting 7-10 raiders each. Stepping the smallest pools out was measured and rejected:

- **It did not work**: 44 of 74 melee step-outs took the nova anyway, the lead a median 0.6-3.5 s against
  the 2.5 s walk.
- **It cost Guardians**: the destination, the station band, is 0.1 yd off orbit 2 (21.5 against 21.4),
  so melee feet woke 25 of 85 Guardians, and with Sara needing 10 every extra Guardian is another nova.
- **Standing in it is survivable**: melee under 26,000 lost a median 62% of the bar, those above 54%,
  0 of 301 reaching 90%. Every P1 melee death was a case no walk reaches — a Fervor hit, or two novas
  2.7 s apart — so the chain is the hazard left, a mitigation problem, since the second Guardian is not
  low when the first detonates.

Without the step-out the next pull had the fastest phase 1 of seven, 110.4 s.

**After phase 1 every melee leaves whatever its pool, and only a tank stays in.** Leftovers took 101
melee hits, 68 of them bare, so leaving is free, and what kills there is two novas 8-9 s apart from
60-67%, not one from full, so no pool or own-button test applies. The tank is the exception in every
phase: it holds the thing detonating, walking out only drags it along, and its pool can eat the blast.

**A battle rez waits for the handover.** A rezzed bot comes back unbuffed
([dead engine](../../engine/action-selection.md#strategy-assignment)) and nothing re-buffs in combat, so
rezzed bots came back on bars at most 83-87% of the buffed pool and died from full to a single nova.
`yogg-saron battle rez hold` holds `rebirth` until the handover, the first stretch with no nova.
Reincarnation runs from the dead engine, out of every encounter rule's reach: one shaman with a 23,757
pool, under one nova's 25,740, made 4 of 9 deaths over ten pulls. Left alone by the user's choice.
Read those deaths off the killing blow, not `trace.maxhp`
([observability](../../systems/observability.md#what-a-trace-cannot-tell-you)).

**A moonkin or cat at or under 65% mana never Rebirths through the shared node:** Rebirth fails in either
form, and its `caster form` prerequisite stays put at or under `Playerbots.MediumHealth` mana
(`CastCasterFormAction::isUseful`). A moonkin is there by the handover, so B, whose only non-tank druid is
the balance one, rezzed before phase 3 in 4 of window 68's 10 pulls, its `rebirth` `FAILED` 2-76 times in 8.
`yogg-saron rebirth form` (`ACTION_MOVE − 0.5`, over `rebirth`'s 29) leaves the form and casts Rebirth in
one action on the shared `party member to battle resurrect`, never under the battle rez hold, for a tank,
or for a staged or dragging bear (`yogg.rebirthform`: the form left). A plain `Action` escapes the
`Spell`-family exit cast hold, so it calls `YoggSaronExitHoldsCast` itself, and wants line of sight, which an
in-form `CanCastSpell` never reaches: a corpse out of sight would flip the form every GCD. `--rez`: deaths
and battle rezzes before phase 3, each non-tank druid's failed Rebirths against the floor, a bear tank's
Rebirth, the dead when phase 3 opened.

**A bear tank Rebirths once, in phase 2, by the user's choice** (`YoggSaronTankRebirthCorpse`, `ACTION_RAID +
0.5`): its spec has no Rebirth node and the tank form hold kept it in form, so B's and C's bear never cast it. No
Guardian or Crusher has it as victim, no Crusher stands within its reach (11 yd), it can pay for Rebirth and the
form after it, and no other druid tank is out of form. Of the bodies in 28.5 yd and sight it takes a tank, then a
healer, melee, ranged, the nearest first, skipping one with Sanity gone, a self-res pending or a rez on the way (the
shared value names one corpse within 57 yd, so it can miss the one in reach). A 2 s cast, and `ACTION_RAID + 4.5`
puts it back in Dire Bear Form; a cut cast is tried again after 15 s, three times a pull at most (`yogg.tankrez`).

**The station band is the Fervor holder's destination**, which is who `HazardSet::preferred` is for. It
is the only-orbit-2 band, so it costs no summon of its own (orbit 2 runs through the station and wakes
anyway; runners woke 1 Guardian in 85); without it a run ends ~19 yd out, where orbits 1 and 2 both reach.
The ranged blob (`…_P1_RANGED_STACK_RADIUS` of `…_P1_RANGED_SPOT`) stays out of the test: asking for both
left `FindNearestPositionClearOfHazards` 0-2 acceptable points of its ~200 (rings 2 yd apart, 16 bearings,
against a 2.3 × 10 yd lens 19 yd away), where the band alone offers 11-16. Widening the tolerance is no
fix: ±1.0 *is* the band, 1.13 yd either side of 21.5. **Not the tank**, which holds the pile, nor a melee
healer — `IsMelee` is `!IsRanged`.

### Facts the spells do not show

- **Divine Guardian's raid-wide 20% works, and the split is survivable.** 70940 appears nowhere in the
  core's `src` or `data/sql`; talent 53530 effect 1 is aura **231** (`PROC_TRIGGER_SPELL_WITH_VALUE`) at
  −20, triggering it as an `APPLY_AREA_AURA_RAID` aura 87, and it reached all 25 raiders every cast.
  Divine Sacrifice's split pool is `40% × caster max health × raid member count`
  (`spell_pal_divine_sacrifice::Load`) and breaks under 20% health, so no caster went below 62%. That
  damage skips `SpellDamageBonusTaken`, so the paladin's own cuts do not reduce what the split hands back.
- **Cloak of Shadows nearly removes a nova for a rogue.** AoE rolls to hit at `Spell::AddUnitTarget`, the
  magic path reads aura 186 in `WorldObject::MagicSpellHitResult`, and a miss runs no effect. 31224 is
  −90 on school mask 126 with no script, clamping hit chance to the 1% floor, and 65209 has
  `AttributesEx2` through `Ex7` all zero, so neither `ALWAYS_HIT` nor `NO_ATTACK_MISS` is set.

**The Guardians outlive phase 1 and keep the explosion**, so none of this gates on the phase. Nothing
despawns them: `DespawnEntry` is never called with `NPC_GUARDIAN_OF_YS`, `boss_yoggsaron_guardian_of_ys`
has no `DoAction` so `ACTION_DESPAWN_ADDS` misses it, and its summon type is
`TEMPSUMMON_CORPSE_DESPAWN`; only spawning stops (`EVENT_SARA_P1_SUMMON` is under `EVENT_PHASE_ONE`). They
keep `SetInCombatWithZone`, Dark Volley and the nova, and the kill order ranks them first, so the cooldown
nodes and the P2 spacing circles follow the Guardians. `AppendYoggSaronTargetExclusions` reaches only
`TargetValue` pickers, not the phase 2 resolver. Left phase-1-gated, one pull focused two down beside the
back line and lost eleven raiders in three seconds.

## Ominous Clouds

Six clouds, one per orbit, circle Sara at a constant **2.0 yd/s**, spawned from her
`creature_summon_groups` group 0 (core DB `2026_09_30_00`). Every test pull's trace (windows 6-27)
measures the radii at **15.3 / 20.9 / 27.4 / 41.4 / 48.4 / 54.1 yd** from `ULDUAR_YOGG_SARON_MIDDLE`,
never drifting, laps **48 / 66 / 86 / 130 / 152 / 170 s**. `InformCloud` skips clouds under 20 yd from
Sara by `GetDistance`, net of her 1.5 and the cloud's 1.0 reach, so orbit 2 (21.4 yd 3D) reads 18.9 and
**the two inner orbits fire only from player contact**: window 27's 15 summons on them each had a raider
within 8.7 yd, while orbit 3 also fired with nobody near.

**The code's orbit constants are stale.** `ULDUAR_YOGG_SARON_CLOUD_ORBITS` holds the older script's
11.6 / 21.4 / 31.2 / 41.0 / 50.9 / 60.8 at 3.0 yd/s (`8 + i*7` on the diagonal), and everything below
derived from it is too: the 2.8 yd cloud-free circle, the 3.1 yd pile leash, the 69.3 yd room, the
station's single-orbit band, the `yogg.cloudreach` labels. The reader's `CLOUD_ORBITS` holds the measured
radii, so `--clouds` labels by them. By those nothing reaches inside **6.8 yd**, only orbit 1 at 6.8-12.4
and only orbit 3 at 29.4-32.9, and the 21.5 yd station sits in reach of orbits 1, 2 and 3. Positions move
to the measured orbits one navprobed change at a time, the melee core first (the user's call).

**A cloud summons on any player within exactly 8.5 yd, not the script's 6.**
`boss_yoggsaron_cloud::UpdateAI` calls `SelectNearbyTarget`, which adds both `GetObjectSize()` values
([reach](../../engine/raid-mechanics-lessons.md#range-and-reach)): the cloud's **1.0** and every
player's flat **1.5** (`Player::SetObjectScale` hands out `DEFAULT_COMBAT_REACH`). Inner-orbit summons
measure 8.53-8.71. Pets cannot trigger it (`who->IsPlayer()`), and it does not wait for the pull.

**The summon is a 10 s aura and the cloud re-arms.** 63031 is `EffectAura` 23 with period and duration
10000, triggering 62979, so a Guardian appears exactly 10 s after its cloud is marked, and `JustSummoned`
clears `_isSummoning`: a bot that stays in reach summons **one Guardian every 10 s indefinitely**. The C++
reads as an instant one-shot; the delay and the repeat are DBC-only. Avoiding them starves nothing:
`EVENT_SARA_P1_SUMMON` feeds Guardians every 20 s, shrinking 2 s a summon to a 10 s floor, wherever the
raid stands.

**Attribution is a measurement**: every Guardian spawns on its cloud, so match the spawn to a cloud and
rewind 10 s for who was within 8.5 yd (`yogg_saron.py --clouds`). A phase 1 spawns 14-17, 6-9 of them
the raid's own feet. The station costs 4-5 of those, about one per pass of orbits 1-3 over the back line
(`the station's cost by orbit`: passes, Guardians woken, cloud steps there). **Not a defect; do not
re-audit.**

**Nobody dodges a cloud: no radius past the core is clear of every orbit.** Orbits sit 5.6-14 yd apart
against the 17 yd a cloud sweeps (`…_CLOUD_SUMMON_REACH` 8.5 either side), so every radius past the core
is inside some orbit's reach, and a spot clear now is under a cloud seconds later. **Dodging anyway cost a
phase**: with the trigger widened to 18 yd, nearly every phase 1 move cited a cloud, ranged walked for no
net change in distance and smeared over a 109° arc, melee orbiting Sara lost 43% of their damage and the
tank 91%, and raid dps fell from 97.5k to 74.0k.

**So the cloud circle is a filter, not a dodge.** `ULDUAR_YOGG_SARON_CLOUD_AVOID_RADIUS` (9.5, the reach
plus a yard) does three jobs: the trigger reads it as "I am standing in one", never to be dropped because
the aura re-arms; the hazard set keeps a bot moving for another reason from landing in one; and phase 1
alone overrides `RouteAcceptable` to reject a straight walk passing inside it — crossing a Death Ray to
leave one beats standing in it, crossing a cloud costs a Guardian. Each cloud enters the set twice, where
it is and `ULDUAR_YOGG_SARON_CLOUD_LEAD_MS` (6 s) ahead along its orbit; without the lead, destinations
were no further from clouds than standing still. The lead has to outlast a crossing, ~5.7 s of a cloud
over a standing bot, and is projected along the cloud's own orientation at its run speed, since
[a walking unit faces its path](../../engine/pitfalls.md#arc-and-geometry-defaults). All three, and the walk
guard's cloud hold below, stand down for [the handover](#the-handover), where no touch can summon.

**Nothing may jump in this room.** Blink, Disengage and the gap-closers land a bot somewhere nobody
picked, here a ring: 13 of 20 phase 1 casts in one pull left the bot with more orbits in reach than
before. `yogg-saron displacement guard multiplier` zeroes:

- **Blink and Disengage all encounter**: they fire on "something is too close", aimed at nothing. Both
  are plain `CastSpellAction`s and are named.
- **The whole `CastReachTargetSpellAction` family plus `killing spree` in phase 1**, since the Fury chain
  is charge → intercept → `reach melee` and a partial veto only moves the problem down the list; `reach
  melee` survives, which walks melee in on foot. The gap-closers return in P2 and P3, where there is no
  orbit to land on —
- — **except onto the Brain**, whenever it is the current target: it hangs 25 yd over its room's floor
  with nothing underneath, and its 27 yd combat reach hides the gap from `GetDistance`. A feral druid
  charged it and stood in the air 23 s until charmed; Killing Spree put a rogue on its model at z 265.
- — **or onto a live Crusher whose stun does not hold**: a gap-closer is not a `ReachTargetAction`, so
  [the movement guard](#movement-guards) misses it. A bot tank whose stock picker took a leftover Crusher
  in phase 3's first seconds, before the resolver owns its target, charged it and died to Crush in 6 s
  with Shield Wall, Last Stand and four externals ready.

**Only the cat's leap strands.** Feral Charge - Cat 49376 is `SPELL_EFFECT_JUMP_DEST` behind the target,
air under the Brain. Warrior Charge 11578 and Intercept 20252 are `SPELL_EFFECT_CHARGE`, and
`Spell::CheckCast` paths a target whose reach exceeds melee range to its ring facing the caster at the
caster's ground Z: 28.5 yd from the Brain (the 31.5 yd ring of reach 30 was floor on all 24 navprobe
headings, settled z 239.0-241.2). So
`yogg-saron brain charge` (`ACTION_RAID + 0.25`, over the brain spot walk, which outranks every class
charge node) casts Charge or Intercept itself on the way in: Brain targeted, rti `square`, not leaving or
held, the ring at least `…_BRAIN_CHARGE_MIN_GAIN` (8 yd) nearer the brain spot than the bot. It clears
`last movement` so the walk re-issues on landing; ~1.5-2 s per warrior per wave. The block stays, so no
charge fires on the way out and cats never leap; `yogg-saron brain dash` gives cats Dash (+70%, 15 s,
3 min) on the `tobrain` walk instead, never in the Chamber unless they lack Nitro boots (both aura 31,
only the higher counts).

## The spacing nodes

Each phase puts everything it dodges into **one** node, since two at one relevance trade ticks and walk the
bot down the line between their destinations: phase 1 takes clouds and Shadow Nova, phase 2 Death Rays and
Crush wedges, off a shared latch and sweep. The shared latch shapes (held destination, in-flight tick
claimed) are in [raid-mechanics-lessons](../../engine/raid-mechanics-lessons.md#movement-that-oscillates); a
held spot also lapses after `…_SPACING_HOLD_MS` (3 s), a backstop behind "is it still clear". Yogg's own:

- **Trigger and clear thresholds apart**: nova 17 → 20, ray 9 → 14, Crush arc ±8° → ±14°. The *clear*
  radius decides when a bot moves (the early-out is "outside every circle"); the trigger only whether
  the node is asked. The nova keeps its tight trigger: its 17-20 band is margin, 18 yd being past the
  blast. **Every circle the action clears must be read by the trigger too** (the body ring, the leftover
  Guardians' novas), or a bot standing in it is never asked.
- **Phase 1's retry keeps the Shadow Nova circles and gives up the clouds**: the nova is what kills.
- **`preferNear` is `ULDUAR_YOGG_SARON_MIDDLE`, not the bot.** Every candidate in a ring is the same walk
  away, so a bot bias is a no-op tie-break; a middle bias makes the dodge a sidestep, not a run for the
  rim. The `accept` cap holds it inside spell range.
- **A melee move keeps the bot in its own swing range**, or `reach melee` hauls it straight back and the
  two trade the tick (252 times in one pull). With nothing about to detonate, phase 1 puts "within
  `MeleeDistance` of my target" in `set.clear` and the cloud circles in `set.fallback`, so the retry drops
  the reach and keeps the clearance. **Only toward a target on the stack**: toward one further out the
  dodge *is* the chase, onto the innermost orbit.
- **Both phases ask by preference.** `set.preferred` is tried ahead of `accept` and dropped when nothing
  satisfies both, so a bot in a hazard still moves. Phase 1 asks melee for the station band once a nova
  is pending and the cloud-free circle when none is (below); phase 2 for a spot inside `MeleeDistance` /
  `SpellDistance` of the target, leaving `reach melee` and `reach spell` nothing to undo (without it
  reach and spacing handed the bot back and forth 1565 times in one phase 2).
- **A Death Ray dodge cuts into a walk in flight**, since a forced dodge is refused behind any forced walk
  ([the movement lock](../../engine/pitfalls.md#movement-that-silently-no-ops)) and a body detour once
  walked two ranged into a ray that way. Inside a ray's clear radius `OverridesWalkInFlight` clears `last
  movement` before moving. Rays only: a Crush wedge or the ring cutting in too would trade every tick with
  the detour.
- **A Death Ray dodge never walks closer to a ray.** A ray turns every 1.6 s at ~5.5 yd/s, so a spot clear
  of where it is can sit across its lane. `RouteAcceptable` (and the held-spot latch, each tick) rejects a
  walk whose closest approach to any ray is under min(current distance, 14 yd)
  (`YoggSaronRouteClearOfDeathRays`). `yogg-saron death ray avoid aoe hold` blocks the generic `avoid
  aoe` within 14 yd of a live ray on the platform
  ([its own defects](../../engine/pitfalls.md#things-the-bot-cannot-see)): at 90 over the dodge's 63 it
  took the tick, its combat-priority hop was refused behind any forced walk, and its spots sat beside the
  ray. Other walks (body detour, portal walk, Brain Link) still ignore rays; `--crush` names the last walk
  before each hit.

### Movement guards

Iron Assembly, Mimiron and Thorim zero `ReachTargetAction` while a positioning node owns the bot
([../README.md](../README.md)). `YoggSaronMovementGuardMultiplier` closes only the windows where the
generic reach or `set behind` is simply wrong, since reach is the only way a bot closes on anything
([pitfalls](../../engine/pitfalls.md#movement-that-silently-no-ops)), and `reach party member to heal` is
exempt from all but the first:

- **A walk to range that meets a Death Ray** ([below](#the-death-orb-is-not-the-hazard)).

- **The walk out of the knockback ring**, spanning the phase boundary: phase 1 and the 6 s hold that
  outlives it. Two nodes at `MOVEMENT_FORCED` and `MOVEMENT_COMBAT` traded the bot every ~300 ms.
- **Inside the ring in phases 2 and 3**, at exactly `ULDUAR_YOGG_SARON_BODY_KNOCKBACK_RADIUS`, the radius
  the spacing trigger fires at, so reach stands down only while that node owns the bot. A wider band
  leaves a ring where neither moves anybody.
- **`set behind` into the ring**, phases 2 and 3: both spots `SetBehindTargetAction::Execute` picks from
  (±108° off the target's facing, at the bot's distance) are computed, and the move is zeroed if either
  lands inside the clear radius or its line crosses the ring. Guardians tanked 18.5 yd out are yards
  across, so it aimed bots inside; Guardians have no frontal, so it costs parries only.
- **A melee bot's reach onto a live Crusher**, unless its stun holds: what the resolver does not hand out
  (a raid mark, a fallback, a tank's stock picker).
- Nothing under z 300, which is load-bearing: the brain room middle is **2.3 yd** from the platform middle
  in 2D, so the ring test would veto the reach of every bot on the Brain, 93 yd below.

**A reach veto needs a mover in its place**
([pitfalls](../../engine/pitfalls.md#movement-that-silently-no-ops)). Zeroing reach while a Laughing
Skull was in arc left five bots in the Chamber on a tentacle for fifty seconds, every melee ability
`USELESS` for range, while the facing node meant to walk them returned false. Make the moving node unable
to leave the bot where reach would undo it, and skip the veto, as the illusion facing node does.
`MoveAwayFromCreatureAction` was rejected: no throttle, no latch, and it *maximises* distance recomputed
every tick, so against six rotating rings the answer rotates with them.

**Two generic movers own feet in phase 1, so both are guarded**: the station node beats them only while
active ([a hold that lets go on arrival](../../engine/raid-mechanics-lessons.md#movement-that-oscillates)).

- **`reach melee` walks melee *out***, to targets outside the leash — many on the 21.5 yd station — via
  the innermost orbit. Zeroed in phase 1 while the target is outside `ULDUAR_YOGG_SARON_P1_LEASH` **and a
  bot tank is alive to fetch it**, or a dead tank strands every melee out of combat. **`reach spell` is in
  the same rule** for anyone who fights from the pile, since a taunt and a judgement are 30 yd casts that
  otherwise traded the tick with the control walk. The back line keeps its own: it is all that holds it
  in range from 21.5 yd.
- **`flee` walks ranged and healers off the station**: `RangedCombatStrategy`'s `"enemy too close for
  spell"` at `ACTION_MOVE + 4`, true whenever a Guardian stands on a caster, not a panic route. Its 3 yd
  escapes nothing (Dark Volley is 35 yd, the nova lands with the killing hit), and 96.4% of 957 moves in one phase
  1 ended further from the band. Zeroed for ranged and healers in phase 1; melee and the tank keep it. Below
  the platform it is zeroed for all but hunters ([the facing walk](#the-brain-room)).

**Who dodges what in phase 1.** Nobody dodges clouds; the only cloud move is stepping off one a bot
stands in. A nova is dodged only by a bot that would not survive it: ranged and healers when a Guardian
at or under `ULDUAR_YOGG_SARON_GUARDIAN_NOVA_HEALTH_PCT` is **chasing them** (at spell range nothing else
reaches them), and a Fervor holder on the wider gate. Running from every Guardian scattered the raid to
the rim, where seven bots were picked off in four seconds. `GetYoggSaronNovaThreats` is the single owner
of that rule, so trigger and action agree on who runs. `YoggSaronNovaNearby` is the opposite read: any
Guardian in nova reach, who is about to be hit regardless.

**A Fervor run has to end out of reach, not at the edge.** The dodge fires inside 17 yd and stops at 20,
and the station, the leash or `reach melee` walked the bot straight back inside 16.2 yd still holding
Fervor in 31 of 44 runs. `yogg-saron phase 1 walk guard multiplier` zeroes the station, the leash (not
its handover walk out), `reach melee`, `reach spell` and `set behind` for a holder while a Guardian at or
under 50% is within `ULDUAR_YOGG_SARON_FERVOR_HOLD_RADIUS` (22). Casting is untouched, and the spacing
node still steps it off a cloud. It narrowed the walk back rather than closing it (28 of 39). Past phase 1
the same radius holds **any** bot, and the list adds `yogg-saron body detour action` and `combat
formation move` (below). That sweep reads Guardians of Yogg-Saron only, so a low Immortal Guardian, which
cannot die, pins nobody.

**Walks back wait for a cloud to pass.** The same multiplier holds the station walk, and the leash and
`reach melee` from outside 6.5 yd, while `YoggSaronWalkCrossesCloud` refuses a line a cloud will come
within 9.5 yd of. It walks the leg in `…_WALK_CLOUD_STEPS` (8) steps and pairs each with where the clouds
will be by then: every cloud position against the whole leg would refuse nearly every route in, since an
orbiting cloud crosses a radial path sooner or later, and a lead capped at one 6 s window checked the 17 s
run in from the door against clouds that had moved on. Nothing inside the leash is held, since the inner
orbit reaches most of it, nor a bot already in a cloud. The station walk ignores clouds within 14.5 yd of
the spot: orbit 2 over the stack is its designed cost.

### Stations

**Ranged and healers hold one spot on the second orbit.** Guardians die on Sara, so her spot is a
standing nova hazard for anyone who need not be in it; a 20 yd standoff alone took ranged and healer
exposure to 0%. The station is `ULDUAR_YOGG_SARON_P1_RANGED_SPOT` **(1958.78, −25.587, 324.889)**, due
west where the raid stages, navprobe-clean on the WMO floor, as is the whole 21.5 yd ring (24/24
headings). 21.5 is the midpoint of the stale orbits' single-orbit band, hence orbit 2 itself: standing
*on* a ring buys the most room from its neighbours, 1.13 yd either way, all
`ULDUAR_YOGG_SARON_P1_RANGED_BAND_TOLERANCE` (1.0) can give. Orbit 3 would cost less (a Guardian per 65 s
against 45) but sits 31.2 yd out against a 28.5 yd `SpellDistance`, so a bot there walks itself back in.
All of this is by the stale radii ([Ominous Clouds](#ominous-clouds)): measured, orbits 1-3 reach the
station.

They **stack** on it, inverting the usual raid rule, which holds only because the nova cannot reach the
station. A cloud is in contact for `(8.5 + blob + 8.5) / 3` seconds and re-arms 10 s after each summon, so
any blob under 13 yd across costs exactly one Guardian per pass: `ULDUAR_YOGG_SARON_P1_RANGED_STACK_RADIUS`
(5) gives 9 s of contact and **one Guardian per 45 s orbit for the whole back line**. The parked latch
widens only the stack radius (×`…_P1_PARKED_STACK_SCALE`, 1.5), never the band: there is no margin there to
spend. The station node sits under the spacing node at `ACTION_RAID`, so a nova still wins the tick.

**Melee and tanks are leashed to Sara, not stationed on her.** Beyond `ULDUAR_YOGG_SARON_P1_LEASH`
(**6.5 yd**) the bot walks back to the middle and is released only at
`ULDUAR_YOGG_SARON_P1_LEASH_RELEASE`, the **2.8 yd cloud-free radius**: anything between lets go of it
where the innermost orbit sweeps. **Why 6.5, not 15**: 15 is both 65719 reaching Sara and 65209/62714
reaching the raid, and the back line stands at 21.5, so a Guardian dying more than **21.5 − 15 = 6.5 yd**
out catches everyone rather than the pile (novas at 2.2-4.0 yd hit 9-10 players, at 8.5-14.8 yd 22-24).
The cost is a narrower band against `reach melee`; `yogg.p1leash` counts the flips.

**A melee bot that is neither tanking nor healing gets a tighter leash, because the pile wakes the inner
orbit by standing still.** Orbit 1 was taken as 11.6 yd out (15.3 measured, [Ominous
Clouds](#ominous-clouds)) and wakes inside 8.5, so a foot past `…_P1_PILE_LEASH` (**3.1 yd**, the
difference) summons a Guardian: 10 of 10 melee-foot wakes in one pull had the melee past it.
`…_P1_PILE_RELEASE` (2.0) is its hysteresis. The wide 6.5/2.8 pair stays the tank's, since that one is
about where the *Guardian* dies, which follows threat.

**A Guardian's combat reach is 4** (display 28465, 0 before core `2026_11_06_01`), which moved it off both
the stack test and the tank:

- **Read a Guardian by its centre** (`GetExactDist2d`). `GetDistance2d` takes the 4 off, so the stack
  and taunt tests read Guardians up to 10.5 yd out as on the stack, the Sara count up to 19 as inside
  15, and the raid killed them there: over 12 pulls 7 of 10 deaths 8-10 yd out caught the back line, 2
  of 73 inside 5.5. On the station's side 6.5 leaves the spot 15.0 yd off, the nova's centre-to-centre
  reach there: every death inside 15 yd of it hit the back line (11), none at 15.1-15.9 (8). The phase
  1 AoE hold keeps the edge read, since a player's area spell adds the target's reach.
- **A standing Guardian waits 2-6.2 yd off its tank** (median 3.7-4.7) on the side it came from, so a
  tank inside its 6.5 yd leash held Guardians out to ~12 yd. A bot tank holding one off the stack walks
  `…_P1_TANK_PULL_OFFSET` (1.5 yd) past the middle, opposite the lowest such Guardian, to within
  `…_P1_TANK_PULL_ARRIVED` (1 yd), all inside the cloud-free radius; the Guardian follows to 5.7 yd at
  most (`yogg.p1pull`).

**The cloud dodge aims back at the cloud-free circle.** `set.preferred` asks `…_P1_CLOUD_FREE_RADIUS` of
the middle for melee that are not healers (`pileDodger`, tank included; `IsMelee` is `!IsRanged`, so a
melee healer would be pulled into the pile), preferred so it never holds a bot in a cloud. Without it
fewer than half of melee cloud dodges ended in the circle while one was clear nine times in ten.
`FindNearestPositionClearOfHazards` offers only points on rings around the bot, 16 bearings apart —
7.8 yd from each other at 20 yd out against a 5.6 yd circle — so `YoggSaronSpacingAction::Execute` first
tries the middle on the bot's own bearing, short of the edge where Sara stands; a finer grid would clear
the passability cache between the preferred and plain sweeps and quadruple the map queries per dodge.
The tank is in the set because its control walk gives its dodge no destination: left out, it dodged to
18-29 yd and woke Guardians.

## Targeting is direct, never a raid icon

`yogg-saron set dps priority` owns every non-tank's target for the **whole** encounter, paired with an
`OwnTargeting` rule zeroing `DpsAssistAction`; both read `YoggSaronEncounterActive`, the same call rather
than merely the same phases ([why](../../engine/action-selection.md#multiplier-semantics)).
`AttackRtiTargetAction` is left alone so a **human's** mark still wins, and `rti` survives only as a
per-bot room tag.

An icon is a sticky override ([pitfalls](../../engine/pitfalls.md#a-targeting-mark-never-clears-inside-a-pull)),
and reading one back also fails whenever the marking bot holds a different `rti` string from the reader —
exactly the illusion rooms' one tag per room: `attack rti target` never fired once in a pull.
`RtiTargetValue::Calculate` returns null on LOS failure and beyond `SightDistance` (100) in 2D; a direct
`Attack()` has **no distance cap, only LOS**, which is what makes the Brain reachable at all.

Kill order:

- **Phase 1**: one Guardian for the whole raid, no two deaths inside 6 s, never beside a lower one
  (threat section below). Two Guardians split and ridden down in lockstep crossed zero inside a second,
  and the double nova killed all eight melee in 16 ms.
- **Brain level**: Influence Tentacle → nearest other illusion add → the Brain.
- **Boss room**: **leftover Guardian of Yogg-Saron** → **Marked** Immortal Guardian (36064, only with
  Thorim; without him never a target) → Immortal Guardian (33988) → a Constrictor holding somebody →
  Crusher (**ranged only**, below; phase 3 ranged take a leftover one first) → Constrictor → Corruptor →
  Yogg. Phase 3 melee skip Constrictor and Corruptor and take a Guardian only within 20 yd of the phase 3
  melee spot (`ULDUAR_YOGG_SARON_PHASE_3_MELEE_GUARDIAN_RANGE`).

**The leftovers lead the boss room.** They survive the transition, keep a 35 yd Dark Volley, and
regenerate to full the moment the raid takes a portal; untiered, the nearest-first `dps target` fallback
spread two Guardians' worth of damage over five of them for zero kills.

**Phase 3 splits the raid: ranged kill Guardians, melee stay on Yogg.** Ranked above the Immortal
Guardians, far tentacles took one pull's first 50 s of phase 3 while five Guardians spawned untouched and
killed the raid. A 25-man Guardian has 527,555 health, so ten ranged reach Weakened in about 7.5 s. Melee
wait for guardian control to bring one to the tank, which holds within 5 yd of the spot; a full-health
Guardian swings from up to 14 yd.

- **Except a leftover Crusher, which phase 3 ranged kill first** (tier 0 beside the leftover Guardians):
  below the Guardians nobody ever hit one, and it kept Diminish Power on the average raider for half the
  phase, while the Corruptors' debuffs are minor, so those stay last. The tank parks every Guardian on the
  melee spot, so the 20 yd window keeps melee on Guardians all phase; left that way by choice.
- **Phase 3 ranged take only a Corruptor or Constrictor their station reaches**
  (`PhaseThreeStationReaches`), or a Constrictor holding somebody; otherwise Yogg, whom the ranged spot
  reaches. Unscoped, all nine once walked through the pile toward a Corruptor 83 yd out. The pets take
  those, a Corruptor only under 50% (below).
- **Ranged keep their own DoTs on Yogg, by the user's choice** (`yogg-saron phase 3 yogg dot`, `ACTION_HIGH +
  4.1`: over the rotation, under Shadowform (a DoT keeps the crit it was cast with), Dispersion, kicks and
  walks), cast past the resolver, so the target stays: warlock Corruption plus Unstable Affliction, or
  Immolate without it; shadow priest Vampiric Touch, Shadow Word: Pain, Devouring Plague; balance druid
  Insect Swarm, Moonfire; hunter Serpent Sting; fire mage Living Bomb; elemental shaman Flame Shock, though it
  shares the shock cooldown the main target's Lava Burst crit needs. Each when missing or ending within its
  cast time + 1 s (`…_PHASE_3_DOT_REFRESH_MS`); Living Bomb and Devouring Plague only when missing, since a
  refresh skips the bomb's explosion and restarts the plague's tick timer (a leech; damage DoTs keep theirs).
  In range and sight, never during a gaze, since the cast turns the bot to Yogg. The class "on attacker"
  nodes alone left most under half the phase. Curses stay with the class curse choice. Worth roughly 1% of
  Yogg a 25-man phase 3: the melee carry him (`yogg.p3dot`; `--phase3` `ranged DoTs on Yogg`, uptime off the
  casts at base durations, a floor, since creature auras have no row).

**Nobody hits a Guardian a tank does not lead on.** `SetInCombatWithZone` hands a fresh one a threatless
first victim and heal threat reaches every Guardian in combat, so they left the tank a median **+1.0 s**
after spawning and put 26-41k swings on non-tanks. `YoggSaronGuardianThreatAllows` lets a non-tank start
one only while its victim is a tank and the bot's threat is under
`ULDUAR_YOGG_SARON_GUARDIAN_THREAT_START_SHARE` (0.8) of that tank's, and keep it under `…_KEEP_SHARE`
(0.95); taking one over needs 110% in melee, 130% at range (`ThreatManager::ReselectVictim`). A bot held off
drops to the next tier, Yogg at worst, and the `dps target` fallback takes the same test. With no tank alive
in the group it opens.

**A share lets a zero-threat bot open on a Guardian just taunted.** A taunt only matches the top threat, near
nil on a fresh Guardian, so one landing (ranged on Guardians: p90 15k per snapshot step) can take it as the
taunt fades: in window 118 such takeovers killed 23 raiders after non-tank hits. **Tried for two windows and
backed out:** also holding a bot's threat plus 20k under the takeover, a melee bot at 110% anywhere, cut those
kills to 4 and 5 (windows 119-120) but left more Guardians at 90%+ health, and kills fell to 41, then 36,
beside the held returns ([below](#shadow-beacon)).

Every Guardian tier is picked lowest-health first and then held outright: an order that flips mid-fight
resets every swing and cast timer in the raid. Phase 1 replaces both with a shared focus, and a much lower
leftover takes over (below); phase 3 ranged without Thorim pick the heaviest pile first
([below](#the-tanks-in-phase-3)). An Immortal Guardian below 10% is Weakened and only Thorim's Titanic
Storm can finish it, so it stops being a target. Other tiers go nearest first; the resolver never leaves a target
for a lower tier, and inside one switches only to a target 10 yd nearer, or two tentacles ping-pong the
raid.

## Threat: the redirects are fine, the taunt budget does not stretch

**Do not re-investigate whether bots redirect threat in P1 — they do, correctly.** Misdirection goes to
the tank, Hand of Reckoning and Righteous Defense land, the latter often on a ranged or healer being hit,
and Tricks of the Trade going to a melee dps is also right: its value falls back to the highest
attack-power melee when the tank already out-threatens the rogue
([pitfalls](../../engine/pitfalls.md#detection-that-never-fires)). Leave all three alone.

None of it governs the Guardians the raid is *not* on (63% of Guardian time on a non-tank). One tank,
~12 single-target taunts in 190 s, 23 independent threat tables, Hand of Reckoning on an 8 s cooldown:
about **one taunt per Guardian death**. So spend it on the Guardian whose death location decides the
phase; the generic paladin taunt is reactive (whoever last hit a raid member), and its aim decays as they
pile up.

**`yogg-saron guardian control` runs in phase 1**, holding the tank inside the **2.8 yd** cloud-free
circle rather than phase 3's 5.0 (a taunted Guardian dies where the tank stands, and outside 2.89 yd the
inner orbit sweeps the pile) and taunting `YoggSaronPhase1TauntTarget`: the raid's focus first, skipping a
Guardian already inside the leash or walking at a tank, and **nothing it cannot reach**. Taunt 355, Hand
of Reckoning 62124, Dark Command 56222 and Growl 6795 share range index 4, so
`ULDUAR_YOGG_SARON_P1_TAUNT_RANGE` is **30 yd**, still the whole 21.5 yd back line.

**An unreachable aim sticks, so the range has to be in the pick**
([casting](../../engine/action-selection.md#casting)), and nothing takes it back:
`YoggSaronSetDpsPriorityTrigger` stands down for a tank outside phase 2 and the generic picker keeps any
live target. Lowest health anywhere meant whatever a hunter pet was grinding at
the wall: one pull aimed 12 of 15 taunts at 45-57 yd, dealt nothing for 93 s and never finished phase 1,
while a candidate inside 30 yd existed on 79% of ticks. The trigger, a pet holding a Guardian far out, is
intermittent: judge it over pulls.

**So the control node ends on an attack**, as phase 3's does: when the taunt fails, the tank hits the
lowest killable Guardian already inside `IsWithinMeleeRange`, else the healthiest there
(`YoggSaronPhase1StackTarget`), holding where none is — in reach only, so holding the pile is never a walk
off the middle (`yogg.tankhold` `attack`). **It also runs while the tank's target is a Guardian the gap or
chain holds**, moving him only to a killable or healthier pick (`YoggSaronPhase1TankHeldTarget`, only inside
the 2.8 yd circle or in the handover, so it adds no walk; `yogg.p1leave`: the left one's health), since
nothing else moves him off it: `tank assist` keeps an explicit main tank on its current target. Over 30 pulls
a held Guardian lost 3.9%/s as a bot tank's target against 2.7 as nobody's, the roster's first tank on it 95%
of those seconds, and the main tank alone was on the second Guardian of every pair that killed four or more
melee. **Area damage cast around the focus outlives its drop into the hold**: one such Guardian lost its last
9% in 1.5 s, after the tank had left it, to a Death and Decay and a Bladestorm cast while it was the focus at
39%.

**A taunt only pays if the raid waits for the walk**, which per-bot kill orders cannot: per-bot locks
preferring a Guardian inside the leash **split** the raid (melee busy in the spacing node kept a Guardian
ranged dropped, and the two died 17 ms apart) or **fell back** to lowest health anywhere (a Guardian burned
16 yd out one-shot a Fervor holder).

**So phase 1 has one focus per instance, `YoggSaronPhase1Focus`.** Every non-tank attacks it, and only the
encounter tick of a non-tank inside the room re-picks it. `YoggSaronPhase1GuardianPreferred` orders both
the focus and the taunt, so the two cannot disagree. `yogg.p1focus` records each change: `picked`,
`parked`, `spaced`, `chain`, `abandoned`, `lower`, `none`.

- **Park floor.** A Guardian outside the leash is worn down only to **35%**
  (`ULDUAR_YOGG_SARON_P1_PARK_HEALTH_PCT`) and parked: the focus moves on, a bot on it drops it (pets
  too), and there is no `dps target` fallback. The taunt takes the lowest-health Guardian outside the
  leash, the parked one, or its bot tank pulls it ([Stations](#stations)), and inside 6.5 yd it is
  killable again. The floor covers the ~12 s fetch (taunt cooldown, the walk, a taunted Guardian
  standing 2 s) against the ~1.7-3%/s an untargeted Guardian near the station loses to splash. Without
  a living bot tank nothing fetches, so the floor is off. The focus is given up past **15 yd** for a
  killable one inside **6.5**, a gap that stops a boundary Guardian flipping it.
- **The handover has no fetch, so no floor.** The tanks drag every Guardian off the stack to the anchor,
  where each would park at 35% with nothing to bring it back, and pulls killed 0-1 in the 18 s. So while
  `YoggSaronHandoverState(botAI).active` the floor is off and the focus is lowest first, the stack test
  meaning nothing once no kill counts for Sara. They stand 18-21 yd out at bearing 104-117°, 21-26 yd
  from the station, so a kill there reaches the tanks only.
- **A free low Guardian takes the focus back, all phase 1.** The raid still works the next Guardian while
  a low one waits out its gap, by the user's choice, but `YoggSaronLowGuardianTakesOver` — killable,
  under 30% and lower — gives it the focus back (`lower`); only under 30%, so two fresh ones trading
  places under splash never flip it. Kept to the handover, the held focus stayed on a healthier Guardian
  6-24 s a pull while a free one on the stack bled out to splash on no schedule, and 12 such stretches over
  18 pulls ended in a pair under the gap, of 13 pairs in all: one went off beside its 2.5% neighbour, two
  novas in one tick, five melee dead.

**One focus does not space the novas**: an untargeted Guardian on the stack still lost 5.6%/s to splash
and ground AoE against the focus's 13.0. So:

- **Nova gap.** For `ULDUAR_YOGG_SARON_P1_NOVA_GAP_MS` (6 s) after any Guardian dies, one below **30%**
  (`…_NOVA_GAP_HEALTH_PCT`) is not killable: dropped like a parked one (`spaced`). It buys ~3 s in
  practice: a low Guardian on the stack lost 3.0-3.9%/s inside the gap over 27 pulls, so one under ~20%
  at the first death still dies in it. About a quarter is aimed (casts finishing on it, the tank), the
  rest splash: area damage, ground AoE already placed, procs (Wandering Plague, Deep Wounds), pets and
  humans. The clock is `YoggSaronGuardianDeathListenerScript` on 65719, which only a Guardian's
  `JustDied` casts; it holds without a bot tank and through the handover, where the phase still reads 1.
  It cannot cover a simultaneous pair: two deaths 0.000 s apart killed four melee from full.
- **AoE hold.** `yogg-saron phase 1 aoe hold multiplier` zeroes a non-tank's area damage by the Crusher
  area hold's test (`HitsNeighbours`, below) while a Guardian other than the focus is below 30% within
  10 yd of the middle or of the focus (Death and Decay and Explosive Trap reach 10, Blizzard and
  Consecration 8). Keyed on the `Aoe` threat type it held Seed, Volley and Blizzard but ran Divine Storm,
  Whirlwind and Multi-Shot. **Tanks are exempt**: their Consecration, Death and Decay, Swipe, Maul and
  Thunder Clap hold every Guardian nobody aims at. Held too, for 30-68% of phase 1, they doubled the
  Guardians on the stack turning off a tank (2.7-3.4 a minute to 5.7, 44% onto warlock DoTs), which
  walked to the back line and parked; so tank area damage still leaks into the gap. Its lead is only
  2.6-5.3 s, so the resolver also cancels an area channel already running: Blizzard, Hurricane, Volley,
  Rain of Fire.
  Mind Sear fails `IsAffectingArea` (a single-target aura that triggers the area
  spell), and ground AoE already placed keeps ticking.
- **Nova chain.** 65209's second effect hits every other Guardian within 15 yd for 25,000-27,501 (a
  `conditions` row on 33136), ~2.7% of 967,182: a neighbour at ≤3.5% died in the same tick 3 of 3, one
  above 30% never in 92. So a Guardian below 30% is not killable while a lower one stands within
  `ULDUAR_YOGG_SARON_P1_NOVA_CHAIN_RADIUS` (18, over the 16.2 measured on players): the focus moves to the
  lower one if it is killable, else waits (`chain`). The lowest is never held.
- **Splash pairs.** That only holds the focus, and 7 of 12 Guardian deaths a pull are `splash` — DoTs,
  pets, cleaves and the humans: two sat at or under 20% within 12 yd for 8 s, died a millisecond apart and
  killed eight melee from full. So `AppendYoggSaronTargetExclusions` hands the higher-health half of such
  a pair to `RaidUlduarStrategy::AppendTargetExclusionsFor` (which sweeps only when a Guardian is among
  the candidates) for `TargetValueExclusionType::DpsTarget` and `::DebuffTarget` — every dps, dps-aoe and
  attacker picker at once, pets included. `::TankTarget` is left out so the tank keeps holding it rather
  than letting it walk at the back line, and the guid breaks an exact health tie so one of the pair is
  always free to die.

`--phases` tags each phase 1 Guardian death `focus`, `split` or `splash` by how many bot non-tanks were
on it a second before, and lists pairs under the gap and deaths with another Guardian under 30% inside
18 yd; `low Guardians in the gap` gives their loss rate inside it, the share of samples a tank was on one,
and the area actions that ran; `focus past a free low one on the stack` the seconds before the handover
with half the bot non-tanks on a healthier Guardian, and how many such runs a pair under the gap
followed. `--threat` counts Guardians within 10 yd of the middle turning off a tank, by the new target's
class (a pet under its owner's), and gives held low Guardians' loss rate as a bot tank's target and as
nobody's, with the `yogg.p1leave` count.

**A bot tank keeps its tank form all fight** (`yogg-saron tank form hold`: `caster form` blocked for tanks
while the encounter runs). The druid class nodes shifted a bear tank out 127 times in 20 pulls, 22-80 s a
pull, mostly in phase 2, to cast Rejuvenation, Regrowth, Mark of the Wild, Thorns or Remove Curse on the
party, with no bear armor, threat or Growl; a Guardian swing on one hit for 37k. `--forms`: each bot tank's
time out of its tank form by phase, its `caster form` shifts and the hold's vetoes.

## Crush is a ±5° cone that tracks its victim

`64146 Crush` is a self-buff applied in the Crusher Tentacle's constructor, `procFlags 4` (melee swing
done), 100% chance, firing **`64147`** (25-man `65201`): physical, base 15199, 23 yd, and `spell_cone`
row `(64147, 10)` with implicit target 104 makes it a **10° cone, ±5° off the tentacle's current facing**,
a runtime fact ([pitfalls](../../engine/pitfalls.md#arc-and-geometry-defaults)). `64147` appears nowhere
in the server `.cpp`; it is reachable only through `EffectTriggerSpell` off `64146`.

**Melee range exempts nobody**: the cone's proximity bypass in `WorldObjectSpellConeTargetCheck` is a
2.0 yd centre-to-centre test against `MIN_MELEE_REACH`, while melee range here is ~10.8 yd (`CombatReach`
8 on display 28814). The danger is being **collinear with the tentacle and whoever it is hitting**: a
four-yard sidestep at 20 yd clears it, and one volley caught ten raiders lined up behind the tank.

So the ranged dodge is by **angle**: reject any spot within 25 yd of a live Crusher and inside its arc.
The bot the tentacle is hitting is exempt from the wedge, since inside the reach it is hit wherever it
stands; leaving the reach is what stops it (below). The wedge model holds: 18 of 19 hits landed within 8°
of the facing, exactly `ULDUAR_YOGG_SARON_CRUSH_TRIGGER_ARC`.

**At melee range no angle works, so melee do not target the Crusher.** With ranged dodging, collateral
moved to a median 3.6 yd and Crush damage doubled, mostly on melee: there the ±8° wedge is ±0.5 yd wide,
hits landed **inside the 2.0 yd bypass where the cone test never runs**, and the cone re-aims onto
whoever is swung at, so a clear bot becomes collinear without moving. `IsAllowedTarget` rejects 33966 on
`IsMelee` rather than admitting on `IsRanged`, which are not strict complements; healers stay eligible.

- **Named risk:** Crushers died in 26-48 s with the whole raid on them against a 50-60 s respawn. Two
  concurrent Crushers is −37.6% raid damage and means the trade failed; the fallback is barring melee only
  while another tentacle is alive.
- P2 can leave melee with **nothing**: Yogg is rejected behind Shadow Barrier, so with only a Crusher up
  they have no target. Deliberate: the tank is then its only other candidate, so every melee bot on it is
  collateral on the tank's Crush line. A fallback Crusher takes the same test.
- **A tank is melee too.** `FindTankTargetSmartStrategy` ranks "not attacking me" then nearest by
  `GetDistance`, which takes off the Crusher's 4.5 yd reach, and `reach melee` walks the rest: one bot tank
  took 53 of a pull's 59 Crushes. The resolver owns a tank's target in phase 2 too
  (`YoggSaronTankTargetOwned`), dropping it to the Guardian, Constrictor and Corruptor tiers, and the
  movement guard covers what it does not hand out. That rule's window (phase 2, or phase 3 with a
  holdable Guardian within 70 yd) must match what the resolver and guardian control cover, or a tank has
  no target source. The Crusher loses the tank's Diminish Power breaks, all but the brain team's
  ([below](#diminish-power-is-why-the-crusher-dies-first)).

**The tentacle cannot be tanked or steered**: `DamageTaken` does `DoResetThreatList(); AddThreat(who,
100000); AttackStart(who)` on any white swing (`DIRECT_DAMAGE`), so it re-faces whoever hit it last.
Melee exposure is the root cause (in reach of a live Crusher in 36% of samples against 16% for ranged),
and the brain team takes melee out of the arena for every window.

**Area damage reaches a Crusher the resolver never hands out.** Spell damage never fires that grab, but
each Diminish Power cast zeroes the threat list, so area threat from a bot beside it can take the victim,
and a melee-class hit (Swipe, Maul, Whirlwind) breaks the channel, so it swings at once. A bear's Swipe on
a Corruptor 5 yd from a channelling Crusher did both, and Crush coned the three melee and the warrior tank
stacked on that Corruptor dead in 4 s; a fury warrior's Whirlwind did the same, and he died in place. So
`yogg-saron crusher area hold multiplier` zeroes a harmful (not heal, not buff) `IsRaidAreaDamage` action,
the test `HitsNeighbours` (a named multi-target buff, a summon such as Magma Totem, or one whose periodic
trigger hits enemies is harmful: read as buffs, Bladestorm,
Sweeping Strikes and Blade Flurry were never held for their casters, and one Bladestorm 7.7 yd from a
channelling Crusher took its threat and the cone killed two melee),
plus Maul (glyphed), Hammer of the Righteous, Heart Strike and Avenger's Shield, which also hit enemies
next to their target, in phases 2 and 3 while the bot stands within a Crusher's live melee range +
`…_CRUSHER_AREA_HOLD_SLACK` (2 yd) and its stun does not hold. Area damage from outside the reach stays:
a victim the Crusher can't reach is never swung at. `--crush` counts its vetoes by action.

**Shattered Illusion is the one exception.** `64173` stuns every platform tentacle (its `conditions`
rows) from the moment a brain room clears until Induce Madness lands, and `UNIT_STATE_CANNOT_AUTOATTACK`
includes stunned: no Diminish Power and no Crush land under it. The Crusher keeps its victim, though, and
swings the tick the stun ends, at Induce Madness end or the instant phase 3 starts. So
`YoggSaronCrusherStunHolds` lets melee and pets onto one only while the Brain's `64059` cast has more than
`ULDUAR_YOGG_SARON_STUN_EXIT_LEAD_MS` (4 s: walking 13 yd out of the reach takes under 2 s at
run speed, doubled for the tick and the path) left, exact since creatures take no pushback, and the Brain is
above `ULDUAR_YOGG_SARON_STUN_BRAIN_FLOOR_PCT` (35%; its fastest loss was 5.34% in 5 s). While that holds
the wedge is off. Once it stops, melee drop that Crusher and leave its reach.

**The dodge needs somewhere legal to go, and the retry keeps the wedge.**
`ULDUAR_YOGG_SARON_P2_SPACING_MAX_FROM_MIDDLE` is 55, inside the 60.8 yd outer orbit, with the tentacle ring
41-48 yd out: phase 1's 35 yd cap had melee and tanks already beyond it, rejecting every outward candidate,
so a three-yard sidestep became an inward walk along a 25 yd wedge. Phase 2 also sweeps 35 yd round the bot
against phase 1's 25, since a wedge can only be left sideways. When nothing clears both shapes the retry
gives up the Death Ray circles, not the wedge: Death Rays killed 1 over 11 hits, Crush 4 over 19.

**An unoccupied Crusher cannot Crush at all.** `UpdateAI` swings only at a victim inside melee range and
`DoMeleeAttackIfReady` tests it again, so with nothing in reach there is no swing, no proc and no cone —
it channels Diminish Power instead. With melee off it, every cone of one pull was aimed at a pet with no
player inside 12 yd, and the raid routed round floor that was never dangerous. So
`GetYoggSaronCrushWedges` raises a wedge **only for a Crusher with something inside its melee range**,
armed for the case the pet guard cannot close: an uncommandable guardian that got back in. It costs the
Diminish Power interrupts pet melee was buying, ~1.5 s apiece.

**`yogg-saron pet guard` keeps pets out of the reach**, walking `m_Controlled` for anything that is a
Crusher's victim or inside its melee range, measured from each pet (from the owner it missed pets on a
stunned Crusher with owners 38 yd away, which then took 8 Crushes in 4 s), skipping a Crusher whose stun
holds. Either half of the test is enough alone: `SetInCombatWithZone` puts the whole raid on the
tentacle's threat list, so a pet that never attacked can be its victim. It sits at `ACTION_RAID + 2`, over
the dps resolver so it is asked before the pet swings again, and never claims the tick: commanding a pet
costs the bot nothing it was going to do with its own body.

- **Pulling a pet off is too late, and it never sticks.** All 5 bot Crush deaths in one pull were cones
  aimed at a pet in the reach, and a pulled pet stays the victim while it walks out, the cone following
  it, and PetAI puts it back ([pets](../../engine/raid-mechanics-lessons.md#crowd-control-and-threat-on-adds)):
  `SelectNextTarget` takes the attacker, then `owner->GetVictim()`, both the Crusher.
- So the guard **hushes** a pet, remembering its stance, whenever it touches, targets, or its owner targets
  a Crusher whose stun does not hold, and drives it by `SetIsCommandAttack` + `AttackStart`: its own add if
  outside the reach, else the owner's target, else `YoggSaronPetFallbackTarget`'s nearest live phase 2 add
  that is not a Crusher within `…_PET_TARGET_RADIUS` (40 yd: an idle pet re-acquires the Crusher it was
  pulled from), else follow. The trigger also fires on any passive pet so the stance comes back
  once safe, only for pets this node hushed; one still hushed when the fight ends, wipe or kill, stays
  passive until re-summoned. A per-tick node, not a latch: an uncommandable guardian can walk back in
  at any point.
- `yogg-saron crusher pet spell hold` blocks `pet acid spit` (cast for the pet at the hunter's target) and
  `shadowfiend` (spawns 3 yd from its target) while the target is a swinging Crusher.

**In phase 3 the pets kill the leftovers**, which owners rank under every Guardian: unsent, a 745k
Corruptor lived to +68 s with its debuffs dispelled almost at once. `YoggSaronPhase3PetLeftover` picks one
within 70 yd of Yogg — a holding Constrictor, then without Thorim one a beacon heal reaches (below), then
lowest health, then GUID — skipping any within 25 yd of a swinging Crusher, or the guard would pull the
pet straight back. Only proper pets are commanded (`IsPet`: hunter, warlock, unholy ghoul), since a 30 s
Treant or Spirit Wolf would spend its life walking; the leftover is also the `elsewhere` target, ahead of
the owner's, when a pet is pulled off a Crusher.

**Without Thorim the pets skip a spent leftover** (`YoggSaronPetLeftoverSpent`): one outside the ranged
spot's station reach (43.5 yd), holding nobody, that is either

- **reset by a heal**: a staged lane's heal reaches it (10-man stages only north, so a south one stays a
  pet target) and it is over 40% (`…_PET_LEFTOVER_SPENT_PCT`). Pets alone strip ~0.9% of a 745k Corruptor
  a second, ~45% before the first heal at ~+55 s, and each heal puts it back to full: by the north and
  south lanes such Corruptors took 40-80% of the proper pets' phase 3 time in 7-9 of 30 pulls a window
  and never died.
- **a Corruptor over 50%** (`…_PET_FAR_CORRUPTOR_PCT`, the user's choice): one 69-81 yd out held the pets
  99-160 s, 53-99% of their time to Yogg's 12%, which came ~15 s later, in 11 of 60 pulls a window; its
  debuffs are dispelled. Under 50% the pets still kill it.

PetAI never leaves a live victim by itself, so a pet still on one is sent to Yogg (below), else its
owner's target, else stopped to follow (`yogg.petguard` `spent`); by a Crusher
`YoggSaronPetFallbackTarget` skips one too. `--phase3` `phase 2 leftovers`: each one's distance from the
ranged spot, whether the pets skip it, and `pet-s on it` before the first mark and from it.

**Without Thorim a proper pet with no leftover to kill hits Yogg** (`YoggSaronPhase3PetYogg`, the user's
choice): no Guardian can die, so pet damage there only trims its power, while Yogg's pace to 12% decides
the pull. Before it, pets kept whatever victim they latched onto: window 63's split to 12% was Corruptor
52%, Yogg 27%, Guardian 18%. A melee pet chases to Yogg's back (PetAI's chase angle, π ± 45°, at his
combat reach), ~4 yd from the melee spot; an imp or Water Elemental casts from where it stands. So the
send waits while a swinging Crusher stands within 25 yd of that back point or, for a pet already in his
melee range, of the pet (window 63: 2 of 26 leftover Crushers, dead by +19 s). By a Crusher, Yogg is the
`elsewhere` after a leftover, ahead of the owner's target (`yogg.petguard` `yogg`). This send and the
leftover's stop the pet first (`CommandPetAttack`): `PetAI::CanAttack` moves a pet off a live victim
only to its owner's selection, for a ranged owner a Guardian. With Thorim the pets keep their owner's
Guardian, which can die. `--phase3` `proper pets to 12%`: pet-seconds by target (Yogg, Guardian, a
leftover by name, none).

**For ranged and healers the reach itself is the hazard.** The tentacle's melee range on a player is
`CombatReach` 8 + 1.5 + 4/3 = **10.83 yd**, no leeway since it never moves. Inside it a ranged bot hits it
in melee — a caster's weapon swing (visible only as its imbue proc, Flametongue Attack), or a hunter's
Raptor Strike and Mongoose Bite, Auto Shot's dead zone being min range + melee range = 15.8 yd — which
makes it the victim through `DamageTaken`, and the next swing Crushes it from full: every Crush kill of one
pull, each walked in by a phase 2 dodge testing only the wedge's angle. So for `!IsMelee` phase 2 spacing
adds every live Crusher as a circle at `ULDUAR_YOGG_SARON_CRUSHER_REACH_CLEAR_RADIUS` 13 (trigger 11), in
the hazards and the retry both, with **no victim exemption and no swing gate**: walking out ends it.
Melee get it only for a stun about to lift: otherwise they are off 33966, and a Constrictor beside a
Crusher would have the circle and `reach melee` trade them every tick.

**The phase 3 ranged station dodges for itself**, being a forced walk onto a fixed point that spacing
cannot cut: a Crusher left 7.3 yd from `ULDUAR_YOGG_SARON_PHASE_3_RANGED_SPOT` killed seven ranged when
the stun lifted at phase 3 start. `YoggSaronPhaseThreeSpot` gives ranged the first of the ranged spot and
four standbys — it turned −15, +15, −30, +30° round Yogg at 39.06 yd, navprobe on mesh with straight
paths, 21.6-25.2 yd from the melee spot — clear of every live Crusher by
`ULDUAR_YOGG_SARON_PHASE_3_RANGED_CRUSHER_CLEARANCE` 18 (the 15.8 yd Auto Shot dead zone plus 2 slack;
its swing reaches 7.33), else the furthest. Same answer for every bot; back to the ranged spot once the
Crusher dies.

## Diminish Power is why the Crusher dies first

`64145 Diminish Power` is a **5-minute channel** (`DurationIndex 5`), **−20% damage done raid-wide** with
no distance pruning, **multiplicative** across tentacles (two up = −36%, three = −48.8%), `DispelType 0`,
and unkickable twice over: the tentacle is immune to `MECHANIC_INTERRUPT` and `MECHANIC_SILENCE`
(`CreatureImmunitiesId −361`), and the channel carries flag `0x10`, not the interruptible `0x08`. It
ignores LOS and immunities. **A cast skips anyone underground**: `ExcludeTargetAuraSpell` is Illusion
Room `63988`, which every portal teleport (63989 / 63997 / 63998) force-casts and only `63993` on the way
out removes. **So the brain team carries its stacks below** until each channel breaks, and its room clear
pays: one pull's last team went down under four (×0.41) and never cleared, and Induce Madness ended the
pull. `--brain`'s `Diminish Power carried below` gives, per wave, each bot's stacks at its first and last
sample below, how long it carried any, and the damage dealers' median multiplier until the door.

Three things stop it. A **melee hit or melee-class spell** buys ~1.5 s: `64148` on the tentacle has
`ProcTypeMask 0x28` (taken melee swing, taken melee-class spell), `spell_yogg_saron_diminish_power_aura`
breaks the channel once channelling but never during its 1.5 s cast, and `_diminishReady` is set once at
6 s and never reset, so it re-casts straight away. **Shattered Illusion** drops every channel, the team's
stacks below with it, when a room clears; they re-cast once the stun lifts. Or the tentacle dies —
**2,000,001 HP** in 25-man, 25-34 s for the whole raid even debuffed, against a respawn of 45-54 s
tightening to 25-30 s by the sixth wave. So the Crusher is the **top** target for everyone who can safely
stand there: every ranged and healer.

**Judgement no longer breaks it** (core `fe0e00d8e`): the aura script returns before the break for a
paladin Judgement damage spell (`SpellFamilyFlags[0] & 0x800000`). So `yogg-saron diminish power judgement`
(`ACTION_RAID − 0.5`: any paladin with a Crusher channelling, `SPELL_STATE_CASTING`, in its ~19.5 yd judges
it, wisdom, light or justice, no walk, no target change) breaks nothing by its own hit: 33 plain
Judgements mid-channel in one window dropped none. Only a seal hit landing with it still breaks: a prot
paladin's Judgement with Judgements of the Just and Seal of Vengeance casts 42463, melee-class and outside
that mask, and broke it both times. With melee, tanks and pets kept off live Crushers (above), nothing else
broke it outside the stun: the channel ran 52-78% of Crusher-alive time, and a brain team carried its
stacks below for its whole room clear, 20-40 s.

**So a bot tank breaks each channel the team carried down, once, and steps out**: the re-cast skips the
team, the platform stays debuffed. `yogg-saron diminish power break` (`ACTION_RAID + 1.75`: under the pet
guard, which never claims the tick and must still pull the tank's pet off that Crusher; over Brain Link)
fires in phase 2 for each channelling Crusher whose `64145` someone under Illusion Room carries, without
waiting for the rest of the team (the user's call): a straggler still on the platform catches the re-cast
and carries it down, and his arrival makes it fire again. The nearest unclaimed bot tank claims it (ties
by GUID): on the platform, alive, unseated, uncharmed, not stunned, feared or confused. It walks to
`GetMeleeRange` − 2.5 yd from the Crusher on whichever of 16 bearings has the fewest raiders in the Crush
cone (±14°, 25 yd), then the shortest walk, spot and exit 15-55 yd from the middle. There it swings and
casts one instant melee-class strike (Shield Slam / Revenge / Devastate, Shield of Righteousness, Plague /
Death / Blood Strike, Mangle / Lacerate). Once the stack is off the team it stops attacking, drops the
target and walks to 14.5 yd on its own bearing (turned up to 90° to stay in 15-55 yd), for at most 5 s. A
white hit makes it the victim (`DamageTaken`), a Crush or two; a strike alone leaves the victim to threat,
usually a ranged out of reach, so the tentacle re-casts at once. The claim ends early if the Crusher dies,
the stun lands or phase 2 ends. With no bot tank nobody breaks it. `--crush`'s `Diminish Power breaks`
gives each claim's tank, steps, how long its first carrier had been below, the drop off the team, the
Crushes that Crusher landed on the tank (to 3 s after) and anyone below its re-cast caught (to 10 s
after).

**Read the channel off the aura, never off cast starts.** After a break the tentacle re-casts only once
its victim is out of melee range, and otherwise swings, so a break followed by Crushes leaves no cast
row. Uptime *rises* once ranged stop hitting it in melee. `--crush` counts channel drops within 300 ms of a
Judgement; the recorder writes a drop ~1 ms *before* the cast row that caused it, so it reads the channel
50 ms before the cast.

## Phase 2: the body is a wall, and the portals run on a clock

**Yogg's body knocks players away once a second, permanently.** `ACTION_YOGG_SARON_APPEAR` casts
`SPELL_KNOCK_AWAY 64022` on him and never removes it: an infinite self aura,
`SPELL_AURA_PERIODIC_TRIGGER_SPELL` every **1000 ms**, firing **64020** — `SPELL_EFFECT_KNOCK_BACK`, radius
index 61 = **14 yd**, horizontal speed 15 — with no `conditions` row, no script filter and no
combat-reach bonus, the caster being a creature
([reach](../../engine/raid-mechanics-lessons.md#range-and-reach)). His model sits at z 329.397 over a
floor of 324.89-325.19, so it is a **13.26 yd horizontal ring that never goes away**, reaching a trace only
as a `haz` circle and `yogg.knockback`. Measured, launches started 7.8-12.9 yd out; read the last grounded
sample, since the first airborne one is a third of a second into the flight and 6 yd too far.

**It costs melee nothing; crossing it is what costs.** Yogg's `CombatReach` is **20** (display 28817,
`BoundingRadius` 0; 30 before core `2026_11_06_01`), so melee range on him is ≈ **22.8 yd**, and the P3 melee
spot is 18.4 yd out. But 42% of portal walks routed within 12 yd of the body. So P2 and P3 spacing carry the
ring as a standing hazard circle, the trigger reads it, and the spacing walk and walks to a fixed spot filter
the route; a bot already inside is exempt, since every short step out passes close to the middle. A blocked
crossing gets one waypoint at `ULDUAR_YOGG_SARON_BODY_DETOUR_RADIUS` (24 yd) on the bisector of the shorter
arc: each leg halves the next turn, so one is enough, and a half-turn passes 24 × cos 45° = 17.0 yd from the
middle.

**The walk at a target across Yogg ends on top of him.** A reach leg stops half way
([pitfalls](../../engine/pitfalls.md#movement-that-silently-no-ops)); half the way across the room is
the body, and the reach nodes are the one walk
the route filter does not cover: eight ranged sent at a Crusher 56 yd away landed at 7.6-9.4 yd and the
next pulse threw thirteen. Every other read asks where the bot stands, a tick too late against a 1 s pulse.
`yogg-saron body detour` (`ACTION_RAID − 1`) asks where the walk goes: while the bot is out of its own reach
of the target and `YoggSaronRouteClearOfBody` says the straight line passes inside the ring, it walks the
arc waypoint, then stands down. Under every raid node and over `charge` and both `reach melee` entries, so
the price is one shadowed gap-closer per arc leg. It skips a target inside the clear radius, Yogg included,
where no arc arrives, and tests reach with combat reach: centre distance never passes on Yogg or a
full-health Guardian. It stands down while the bot holds its portal spot ([Portals](#portals)).

**Phase 3 keeps the body.** Unhandled there, phase 3 had fifteen times phase 2's launches: the brain team
surfaces west of Yogg and P3 positioning walked it in one forced line, passing 2 yd from his middle, to
the melee spot east of him. The spacing trigger, the reach veto and the detour run in phases 2 and 3, and
every walk to a fixed spot (the P3 station and tank leash, guardian control's leash, a Sanity Well once
Yogg is up, a portal) aims at `YoggSaronBodyRoute`: the spot, or its detour waypoint (`yogg.detour`
`spot`). Its progress latch is keyed on the spot, never the waypoint: the bisector moves as the bot
walks, so a latch keyed on it is a new latch every tick.

### The handover

**The ring arrives 18 s after Sara dies, on top of the melee pile.** She hits 0 and Yogg is summoned
**invisible** that tick; `ACTION_YOGG_SARON_APPEAR` casts Shadow Barrier and 64022 together at the end of
the dialogue (4 + 5 + 4.5 + 4 s plus the 500 ms `EVENT_SARA_P2_START`, measured 18.0-18.3 s). The phase
reads 1 throughout and Guardians are usually alive, so the leash kept every melee and the tank in the ring
when it lit, while the ranged and healers on the station were clear. So the walk out belongs to melee and
the tanks: **the tanks drag the Guardians to one anchor, the melee go to the ranged spot**, 25 yd from it.

**Yogg without Shadow Barrier is the whole window**: `SetVisible(false)` does not hide him from a grid
search, so the encounter's tick latches it from the first tick and `YoggSaronHandoverState` reads that.
P3 strips the barrier again and the Brain separates the two: summoned the tick the barrier first lands,
it is up for everything after the window and absent for all of it. Nothing in the world counts the
dialogue down.

**Not a fan of bearings.** Each bot out along its own bearing spread the front line ~40 yd and left nearly
every melee past every healer's 38.5 yd `Playerbots.HealDistance`, and a westward bearing ends between
ring and station: a tank walked three taunted Guardians to 6.6 yd of the stack and two detonations killed
eleven.

**`ULDUAR_YOGG_SARON_HANDOVER_TANK_SPOT` (1973.315, −5.246, 324.889)**, every term from a constant here:

- on `…_P1_RANGED_STATION_RADIUS`, the one radius only orbit 2 reaches, which the back line already wakes
  (a 15 yd ring sat in orbit 1's 20.1 yd reach, which only feet wake, for the whole 18 s);
- **25 yd round from `…_P1_RANGED_SPOT`**, which is `…_SHADOW_NOVA_CLEAR_RADIUS` (20) plus
  `…_P1_RANGED_STACK_RADIUS` (5), so a Guardian dying anywhere round the tanks stays 20 yd off the
  nearest bot on the ranged spot;
- 6.5 yd clear of the knock back and of a nova left on the pile; 20-25 yd from the healers. Floor by navprobe,
  `settledZ` 324.889, the station's own Z.

**The melee leave the Guardians there, by the user's choice** (`YoggSaronHandoverSpot`). Nothing counts for Sara
any more, yet every Guardian's nova hit all nine melee at the anchor: 53 died that way before the ring in 125
pulls. They keep their target and reach nothing from the spot (`reach melee` stays blocked); the ranged, 65% of the
window's damage, finish the Guardians. The first nova comes at +3.6 s or later, after the 3 s walk.

- **A melee a Guardian is on within 20 yd walks to the anchor instead** (`YoggSaronHandoverChased`, `yogg.handover`
  `lead`), so a tank takes it (taunts reach 30 yd, the spot lies 25 off) and it never goes off in the back line;
  then he goes back. A fresh one 50 yd out is the tanks' to fetch. One was on a melee 0.6 s a pull, past +4 s 0.1 s.
- **On the band a melee dodges like the back line** (`YoggSaronHandoverBackLine`): a low Guardian within 17 yd, off
  the stack and not its own.
- **A tank or chased melee running under Sara's Fervor ends its run 25 yd or more from the spot**: its Guardians run
  along, and all 4 of 239 window novas within 17 yd of the spot went off behind a tank (23 hits on the back line; 11
  of 125 pulls have such a tank in the window).
- The 6 s past the ring (below) keep them on the spot; from there the targets are phase 2's, and the chord to the
  anchor clears the ring (17.5 yd).

**The walk is immediate, and `clearing` is a role test rather than a radius.** Any bot the positioning
trigger owns — `IsTank || IsMelee`, the test it opens with — walks the moment Sara dies, with 18 s of
slack; a melee drops the walk it had booked. A lead to hold the middle (`max(4 s, walk ÷ speed × 2)`) cost more than
it bought: bots were still in the ring when it lit, and a bot already outside 15 yd got no `clearing` at all, so
`reach melee` dragged it back. Leftovers stop counting for Sara the moment she dies (`DamageTaken` returns early on
`_secondPhase`) but their novas still land for 25k. No radius: both spots are outside the ring, so a radius test
would release a bot on arrival. **The walk outlives the ring**: "no barrier" ends the tick it lands, and melee
released there walked straight back under the knock back, so `ULDUAR_YOGG_SARON_HANDOVER_HOLD_MS` (6 s) keeps
`clearing` true past it and the movement guard keeps `reach melee` off for the same window.

**No cloud is a hazard once Sara is down.** A touch summons 10 s later (63031), and her transformation
strips every cloud's auras at +4 s and despawns the clouds at +9 s (`_p2TalkTimer`; last cloud sample
8.8-9.1 s in), so nothing touched in the handover can arrive. While `YoggSaronCloudsCanWake` is false
(`YoggSaronHandoverState(botAI).active`) the spacing trigger cites no cloud, its action collects none as a
hazard or route block, and the walk guard's cloud-crossing hold is off. Before, the anchor's orbit 2 cloud
stepped the front line back to the middle with its Guardians, past the healers, whose nova and cloud dodges
then cut the heals the melee needed after Sara's nova: pulls with such a step held 18 of the 20 melee deaths
at the next nova.

**Guardian control's walk stands down for the window and keeps taunting.** It walks the tank back to the
middle from outside 2.8 yd, and with both walks `MOVEMENT_FORCED` each cleared the other's hold and the
tank crossed between middle and anchor one to four times a window. `…_P1_TAUNT_RANGE` (30) covers the
room from 21.5 yd out, which also keeps the Guardians the 25 yd off the back line. Since, the median tank
stands 0.0-0.2 yd from the anchor when the ring lights, counting live bots only (a corpse stays where it fell).
The tanks there are 25.0 yd from the healers, and after the ring most leave every healer's 38.5 yd at some point.
The walk itself wakes nothing: a cloud marks its Guardian 10 s ahead and phase 1 ends first.

**The leftovers keep phase 1's nova rules past the barrier.** Once it lands `YoggSaronPhase` reads 2, and
as plain tier 0, lowest first, with melee cleaves working the pile, they died 1-2 s apart and the second
nova killed several melee. `YoggSaronLeftoverGuardianKillable` (gap and chain, no park floor — no stack
left) gates them in `IsAllowedTarget` and in `Execute`'s drop, since a null resolve keeps the old target
(`yogg.leftover` `spaced` / `chain`), and `YoggSaronLeftoverAoeHold` — a non-target leftover under 30%
within 10 yd of the bot or its target — holds AoE and cuts area channels. `lastGuardianDeathMs` still
stamps, as 65719 goes out on every leftover death. Between two Guardians of Yogg-Saron `ResolveTarget`
gives way to `YoggSaronLowGuardianTakesOver` (`lower`): held outright, ten ranged sat on a 44% one while
the lowest was free at 2.6%. Immortal Guardians still hold outright.

**Nothing decides where the leftovers die.** All three phase 1 rules that keep a death off the raid stop
at the ring: the leash (`YoggSaronGuardianPositioningTrigger` reads `YoggSaronInPhase1`), the tank's
control node (phases 1 and 3 only) and the walk guard's phase 1 rules. After it raid and Guardians hold
the same 90-210° arc, the Guardians ~4 yd inside, so a nova lands on somebody: one pull's five leftovers
were 9 of its 10 deaths, one killing all four healers in the back-line stack.

- **A step-out has to outlive the Guardian, not the bot's own clearance**: four healers clear of 20 yd
  were walked back to 4.8 yd by the body detour, since `YoggSaronPhase2SpacingTrigger` stands down the
  moment the bot is clear. Hence the walk guard's radius past phase 1 (above).
- **Where the late ones come from stays, by the user's choice.** Some are woken by the back line in the
  last 18 s of phase 1 and arrive too late to kill: the station's own costed trade.

**With none alive the raid drops combat and eats**
([eating blinds the bot](../../engine/pitfalls.md#before-the-pull-and-out-of-combat)), and two melee were
still eating when the ring threw them. `yogg-saron stack food guard multiplier` zeroes `eat` and `drink`
inside 15 yd of the middle (`…_BODY_KNOCKBACK_CLEAR_RADIUS`) all encounter; the station keeps eating.

### Portals

**The portals are creatures, one-use, and on a clock the raid has to beat.** `NPC_DESCEND_INTO_MADNESS`
(34072), `TEMPSUMMON_TIMED_DESPAWN` 25 s, `OnSpellClick` clearing the npcflags so each takes exactly one
passenger. `EVENT_SARA_P2_OPEN_PORTALS` fires **60 s** after P2 starts and repeats every **80 s**; clearing
a room delays Sara's other events but explicitly reschedules this one. `AddPortals` spawns
`RAID_MODE(4, 10)`, so **only the first four table entries exist in 10-man**. Not hostile, so no snapshot
samples one: `yogg.wave` is the only record
([observability](../../systems/observability.md#what-a-trace-cannot-tell-you)).

The core's table is `yoggPortalLoc` (all ten of the module's old coordinates were wrong):

```
(1964.60,-42.71,325.08) (1986.94,-46.21,324.98) (1989.50,-6.70,325.08) (1965.52,-8.09,324.95)
(2000.84,-25.40,325.19) (1960.22,-26.14,325.01) (1976.30,-47.83,325.11) (1997.69,-37.46,325.04)
(1998.07,-13.36,325.17) (1976.99,-3.96,325.17)
```

All navprobe-clean, settled z 324.87-325.04, **20.1-23.2 yd from the body** and so outside the ring. Keep
them in code rather than reading live creatures: the team has to be *standing* on its spot before any
portal exists.

**Spread before the wave, nearest pair first**: the closest free bot and spot, repeatedly, then two bots
trade spots while that shortens the longer of their walks by over 1 yd (`YoggSaronPortalRun::Relieve`). By
group index the walk ran ~3× the distance to the nearest spot.
The plan is latched once per wave so it does not churn, off a per-instance wave clock: predict the first
wave at +60 s, re-anchor on every wave a bot sees, and roll the prediction forward a period when one passes
unseen, or it reads "any moment now" forever. Only a sighting moves the clock: a bot underground sees no
portal, and reading that as a wave ending would restart the count whenever the brain team went down.
**Compare wave times signed** ([`getMSTimeDiff`
wraps](../../engine/pitfalls.md#state-does-not-cross-objects)): read as a wrap, the roll-forward pushed the
prediction 80 s on every call and nobody ever spread. A bot walks once the next wave is inside `max(8 s,
distance / runSpeed × 2)`, measured rather than flat since time waiting on a spot is time off the tentacles,
and keeps walking for that wave (`spreadWave`): asked fresh, the lead shrank with the distance and stopped
it. It takes over any walk booked elsewhere, since a Sanity walk begun just before carried bots 35-50 yd off
for up to 5 s, and holds until the portal appears under it. Reach would take the bot off its walk or its
spot, so `yogg-saron portal spot hold` blocks reach, heal reach, set behind, rear flank, formation moves,
charges, follow and random moves from the first step to the click (`YoggSaronOwnsPortalWalk`); the Yogg
dodges still move it. The body detour is reach by another name, so the same hold stands it
down: left in, it walked holders toward a target across the body, half the holders found off their spot
at the open, and a walk it broke entered a median 2.8 s late against 0.7. A walk that gave up lifts both,
since reach would cross the body without the detour. The
out-of-phase-2 reset clears the clock and the plan's wave but not `waveOrdinal`, so read `yogg.wave` as a
session counter.

**Rebuild the plan when the portals spawn, and click only your own.** A plan keyed on the wave ordinal
alone never rebuilt, since the ordinal is the same before and after the portals appear, and was built off
stale positions. So the plan rebuilds once more on the tick the portals are first seen: a bot
within `ULDUAR_YOGG_SARON_PORTAL_CLICK_RADIUS` of its spot keeps it, the rest start from theirs and trade as
above. Re-picked greedily in team order, holders lost their spot to an earlier bot whose nearest free spot it
was and walked 11-40 yd to another, and so did a bot a dodge had left 3-7 yd off; re-picked nearest pair
first, the last bot took what was left, 8% of entries a spot over 3 yd farther, a median 9 s late.

**A used portal stands for another second.** `OnSpellClick` clears its npcflags and despawns it 1 s later,
and a click on it casts only the visual 51347. Clicking whatever stood inside the radius let a bot passing
another's spot take that portal while its owner clicked the spent one: a third of all clicks, a bot left
on the platform every fourth wave, two waves without their healer. So a portal counts only while it carries
`UNIT_NPC_FLAG_SPELLCLICK` (`YoggSaronPortalOpen`), a bot clicks only the one on its planned spot
(`YoggSaronPlannedPortal`), and one whose own is gone walks to the nearest open portal whose spot no living
teammate still on the platform holds. Arriving and clicking share one radius, so `holding` at an open
portal is clickable.

**The click outranks the dodges** (`ACTION_RAID + 3.5`): it takes the bot off the platform, and a dodge off a
spot whose portal had just opened cost up to 10 s. It fires under `rti` `skull` too, which a bot that came to
its spot without spreading still carries.

**The brain team is melee first, then exactly one healer, then ranged; tanks never.** Melee stop one slot
short of a full team, so the healer always goes. The room is a 60 s race on foot, and it doubles as the
Crush answer. GUID order within each band so every bot derives the same
team, except healers: Val'anyr's wielder (46017, its heals shield) first, since item level can't pick it,
then priest, druid, shaman, paladin, since a cast-time spell cannot go off on the move
([pitfalls](../../engine/pitfalls.md#a-moving-bot-cannot-cast)) and a holy paladin spends a third to
two-thirds of the room walking with most heals on a cast time. `GetYoggSaronBrainTeam` is the single owner,
read by the plan the encounter tick rebuilds for bots on the platform, which benches low Sanity (below). A
non-tank human master in the raid is counted as taking a portal of his own, so the bot team is one smaller;
a healer master is its one healer.

**Phase 2 always hands phase 3 some tentacles.** `AddPortals` cuts `_summonSpeed` by 0.1 a wave, so by the
sixth a Crusher spawns every 20-24 s, a Corruptor every 12-16 and a Constrictor every 6-8. The stun is the
only time the platform gains: `DelayEvents` holds every spawn timer, and nothing channels or swings. With
every melee on the brain team the stun is left to ranged, pets and the tank. At `_summonSpeed` 1 the spawns
bring ~78k health a second (Crusher 2.69M, Corruptor 0.81M, Constrictor 0.1M in the scaled 25-man), rising
to ~190k by the sixth wave, against 17-45k/s of platform damage, so fewer waves is the only way to start
phase 3 with few tentacles. On three waves it opened with 0.6M of them, on four 1.6M, on five 8.0M; the
ranged spent 13%, 47% and 86% of its first 40 s on them, and Yogg reached 12% a median 15 s sooner on three
than on four. Every raid on three killed him, under half on four, none on five. Even on three, a Crusher
left over costs the race: 38 of 63 such pulls killed against 48 of 56 without, and while one lived 30 s or
more Yogg fell 0.118%/s at +10-40 s against 0.160 (Diminish Power). Most left at 20% or more were 28-54 s
old at phase 3, not fresh spawns.

**A wave takes ~20% of the Brain; three waves need 23.3% each.** Nine damage dealers on it take ~0.95% a
second of its scaled 8.91M (melee ~9k dps each, ranged ~7k). Of Induce Madness' 60 s the door opens at
+24 (Icecrown 22, Stormwind 25, Chamber 26), they stand on the Brain 11 s later and leave 5 s before the end,
so a second saved anywhere is ~1%. The last bot in through a portal sets the door: the last tentacle waits for
it. With all in by +3 s it opened at 18.9 / 22.8 / 23.3. Burst cooldowns already fall on the Brain. `--cycles`
gives each wave's figures.

**Brain Link's partner is read from the cast.** Sara's 63802 pairs **two** random players above z 300 who
hold no link, for 30 s, cast 18 s into phase 2 and every 30 s after, so about one pair is up at a time.
Each holds the aura, and `spell_yogg_saron_brain_link_aura` keeps the other's GUID to itself and drops the
link if either dies or they end up more than 10 yd apart vertically. Every second each end casts 63803
(apart past **20 yd**: DBC damage plus −2 Sanity) or 63804 (together) at its partner, neither leaving an
aura, so an `AllSpellScript` on `ALLSPELLHOOK_ON_PREPARE` in `UldBotScripts.cpp` latches the pair per
instance and expires it after three missed ticks. Unlike a search for the other 63802 holder
(`TooFarFromPlayerWithAura`), the latch stays right if a new pair lands before the old one ends. Both
ends walk, unless one is under z 300.

**A pair that goes below together keeps its link**, since only the 10 yd vertical gap breaks it. Left to
the room share, which gives each end its own tentacle or group 20+ yd apart, that cost 454 ticks (908
Sanity) in 60 pulls, 434 in illusion rooms, and drained four raiders Insane. So there a bot takes its
partner's tentacle (share `linked`, below).

They walk to their **midpoint**: one bot chasing another moving away at the same speed never arrives, and
links left open cost a pull ~480k damage and ~680 Sanity. A midpoint inside the ring, which two bots on
opposite sides of Yogg produce, is pushed out to `ULDUAR_YOGG_SARON_BODY_KNOCKBACK_CLEAR_RADIUS`.
`yogg-saron brain link` (`ACTION_RAID + 1.5`) sits over the dps resolver and the Sanity Well walk and under
the hazard dodges and the fear counter — a link costs 2 Sanity and a shared hit a second, a Death Ray costs
the bot — and closes to `ULDUAR_YOGG_SARON_BRAIN_LINK_CLOSE` (15, a margin under the 20). It stands down for
a brain team bot whose portal intent is spreading, holding or late (`YoggSaronPortalWalkPending`), since the
link breaks by itself once the bot is 10 yd below, and closing it cost one wave its healer. In phase 3 the
walk stops at Crush range (25 yd) of a live unstunned Crusher, whose cone otherwise killed the walker.

**Malady of the Mind is the fight's only fear.** It is cast in phase 2 but re-cast from the feared player
on removal, so it can outlive the phase; Deafening Roar in phase 3 is a silence. `yogg-saron malady of the
mind action` (`ACTION_RAID`) keeps a bot `…_MALADY_SPREAD_RADIUS` (15 yd) from a holder, and the shared
anti-fear node (`ACTION_RAID + 2`, `YoggSaronFearWindowActive`) covers the fear itself.

### Sanity

**Top up Sanity whenever the platform has nothing to kill.** Each well's 64169 is a 6 yd area aura giving
+20 Sanity every 2 s and **−50% damage done**. `yogg-saron sanity` walks a bot to the nearest well below 40
and keeps it inside 1 yd there until 100 unless its portal walk is pending; in phase 2 it also walks it at
any Sanity under 100 while no Guardian, Crusher, Constrictor or Corruptor lives, unless it is a brain team
bot with a portal walk pending. Those windows come mostly after the team returns, stunned tentacles
outlasting it. It stands down on the walk latch (an unreachable well once parked three bots for minutes,
suppressing every node below it) and below the floor, since all five wells stand on the platform and
nothing restores Sanity underground.

**A brain team bot under 60 Sanity sits the next wave out, under 50 on the trip that can end phase 2** (the
Brain at `…_LAST_TRIP_BRAIN_PCT`, 60%, or less). A trip costs a median 10-12 Sanity, 36-40 at p99 (50+ in 8
of 2810 melee trips), and topping up between waves doesn't fit: returns land 35 yd from the nearest well
~22 s before the next portals, and that well is 65 yd from a portal spot. The earlier trips keep the higher
line, or the bot sent sits out the last one. `GetYoggSaronBrainTeam` skips a bot under the line and fills
from the next in order, leaving portals empty rather than sending a low bot. The bench is decided when the
team is back (portals down, the Brain not casting 64059), which adds one plan rebuild per wave so the
replacement has ~20 s to walk; the rebuild at portal arrival reuses it, so a Psychosis tick cannot swap
somebody out at the last second. A bot under 60 with no portal walk pending walks to a well as `refill`, and
`topping` holds it to 100.

**No res for a corpse without Sanity.** Sanity is death-persistent (AttributesEx3 0x100000), an Insane
death has lost it, and the Voice's Insane Periodic 64554 re-applies Insane to any player without it: every
such Rebirth came back charmed 2-8 s later. `FindDeadPlayer` skips a corpse with none while the reviver has
it, so the next one still gets the res (a multiplier would block every corpse ranked behind), and
`SelfResurrectTrigger` stands down the same way.

## The brain room

**Induce Madness `64059` is a 60,000 ms cast.** On completion everyone at **z ≤ 300** loses all 100 Sanity
and is teleported out; anyone above takes nothing. No Sanity means `63120 Insane`, and
`spell_yogg_saron_insane_aura::OnRemove` calls `Unit::Kill(owner, owner)` — **a mind control is always a
death.** It is cast in the tick `AddPortals` spawns the portals, so `yogg.wave` + 60 s is its end. A bot
ending a window ~120 yd from the nearest exit portal needs ~17 s to walk it, and the exit node is the
difference: visits where it ran produced 0 mind controls in 14, visits where it never ran 10 in 17.

**An uncleared illusion room has no exit at all.** All three Flee to the Surface goobers (194625) stand in
the brain chamber — (2000.65, 5.79), (1943.06, −23.51), (1998.42, −59.85) — **93 to 109 yd** from an
illusion room's middle and behind `GO_*_ILLUSION_DOORS`, which the Brain sets `GO_STATE_READY` when the
illusion starts and `GO_STATE_ACTIVE` only in the statement that despawns every skull, on the room's last
tentacle kill. A room not cleared inside the 60 s kills everyone in it, so every walk below is on that
clock. Killing all eight tentacles in T ms opens the door **and stuns everything upstairs for 60000 − T
ms**; nothing interrupts the cast, `_induceTimer` being only a stopwatch for the stun length.

**Damaging the Brain while an Influence Tentacle (33943) lives deals nothing and kills the attacker** —
`boss_yoggsaron_brain::DamageTaken` zeroes the damage and calls `Unit::Kill(who, who)`. So approaching it
is gated on server facts, never on a human (a gate waiting for the master to stand in the brain room left
the Brain untouched in every window without one):

- **from an illusion room**, no live tentacle **and** that room's door (`194635` Chamber / `194636`
  Icecrown / `194637` Stormwind) reading `GO_STATE_ACTIVE`;
- **from inside the brain chamber**, **any** door standing open, since `DoAction` shuts all three when it
  prepares an illusion and opens exactly one on the last kill: an exact test where a radius cannot be one
  (the Chamber's far tentacles are 167 yd out).

A wrong read leaves the bot standing still rather than walking in to die.

**The illusion is random per attempt, in start and direction.** `Reset()` does
`_currentIllusion = urand(1, 3); _isIllusionReversed = urand(0, 1);` and steps ±1 with wraparound per
wave, so nothing may assume a fixed cycle. Every portal in one wave leads to the same room.

**Where the bot is: a z band, then 60 yd room circles.** The Brain sits at z 265 over a floor of z 236-244,
and the portal arrivals are 60-72 yd from it, so a radius to the Brain is a bad "am I in the brain room"
proxy: use the z band. `YoggSaronRoomOf` is the single resolver, brain room tested first, on 60 yd
circles: they cover each room's landing spot (49-56 yd from its middle) and every Laughing Skull spawn
(52.8 at the furthest), against 190 yd to the nearest rival middle, where 150 yd circles overlapped and
read the brain room as Stormwind. The brain room middle is 108-124 yd from all three illusion middles, so
any radius wide enough to overlap them lets whichever room is tested first swallow the others. `yogg.room`
records what the bot *read*.

**Scope the tentacle read to the room, centred on the room.** The Stormwind and Chamber middles are 200.8 yd
apart, so a 200 yd sweep was one yard from reading the next room, and a wrong read is `Unit::Kill(who,
who)`; the Brain's own test is `_tentacleCount < _tentacleTotal`, a per-wave counter. The Chamber is 96 yd
deep, so from its doorway a 60 yd read round the bot covers half of it: a healer once called the room clear
and stood at the door while melee died 90 yd further in. `YoggSaronInfluenceTentaclesCleared` measures from
`YoggSaronRoomMiddle` inside an illusion room and from the bot only in the brain chamber, where the
question is which room it came out of; it is the one read behind the healer station, `yogg.roomstate` and
the approach gate.

**Read the disguises too, or a full room reports empty.** Every spawn in all three summon groups wears a
disguise (below), so **no tentacle is entry 33943 when the raid arrives**, and
`boss_yoggsaron_influence_tentacle::DamageTaken` reverts it only once hit: a 33943-only sweep answered
*cleared* on arrival, and in Stormwind, whose tentacles sit out of sight behind the Keep doorway, seven
bots stood on the landing until Induce Madness took them. `YoggSaronLiveIllusionMob` sweeps all eight
entries in one grid visit and owns every "is a tentacle alive" read, `yogg.tentacle` included.

**Only eight entries are tentacles.** From `creature_template`: Alexstrasza, Malygos, Neltharion, Ysera, the
Immolated Champion, Garona and King Llane are faction **35**, friendly RP actors; The Lich King (33441) is
faction 14 and hostile but carries **11.1 M** health, never attacks and cannot be killed. The list is 33943
plus its six disguises (33433 Suit of Armor, 33567 Deathsworn Zealot, 33716-33720 Consorts); listing any
other mob blocks the Brain. Which disguise comes from where it spawned — `x ∈ (2000, 2150)` a Consort, else
`y ∈ (−150, −90)` a Zealot, else a Suit of Armor; the wiki has Zealots and Suits the other way round and the
script wins. The disguise is `Creature::UpdateEntry`, not an aura, and `UpdateEntry` **preserves current
health**, so a Suit of Armor showing 6% is a full-health tentacle carrying 8,000 (10) / 40,000 (25), 49,135
in the scaled 25-man traces.

**Something must walk the bot into the room, or it deadlocks.** The resolver needs `IsWithinLOSInMap`, two
of the three rooms hide their tentacles behind a doorway, and the walk to the Brain needs them dead: out of
sight → nobody walks in → it lives → the door stays shut, with `DpsAssistAction` zeroed so there is no
fallback. `WalkIntoRoom` walks at the **nearest live tentacle**, not the room's middle (the centroid of its
Influence Tentacle summon group, `creature_summon_groups` summonerId 33890: group 1 Chamber, 2 Icecrown,
3 Stormwind; navprobe-clean `PATHFIND_NORMAL` from every landing): that is the one spot in the room with
nothing on it — the ring is 27-29 yd out in Stormwind, 12-29 in Icecrown, 36-44 in the Chamber — and a walk
there took melee through the centre and back out, while `reach melee` waited under the forced walk.
`YoggSaronRoomStateOf` owns when to stop and writes `yogg.roomstate`.

**Spread the team over the tentacles, because nearest stacks it.** Tentacles never move and the team walks
in as one pack from one landing spot, so nearest-first gave every bot the same one, and the first hit
reverting a disguise to 33943, a tier above, pulled the rest onto it. Spawns: Stormwind 8 on a ~30 yd ring,
Icecrown 9 in three clusters of three 16-35 yd out, Chamber 8 on a 39-43 yd ring. `SpreadTarget` treats
revealed and disguised alike and picks what the fewest other room members hold by `GetTarget` (humans
counted, healers not), then nearest. A bot keeps its tentacle while nothing is less held, and always keeps
one no lower GUID is also on, so two that race onto a free one settle next tick. Grim Reprisal reflects
per hit, so the split changes nobody's incoming damage.

**In Stormwind and the Chamber a bot's first tentacle is the one farthest from the landing that nobody in the
room has** (`YoggSaronFirstTentacleOf`, elected in the tick; a human's target counts as had), its whole share
until that dies. Nearest first left the farthest to whoever came in last: (1903, 87) was first hit at +16 s
and last to die in two of three Stormwind clears. Replayed on recorded entries, farthest first opens the door
4 s sooner there and 3 s sooner in the Chamber, and the latecomers work beside the door; in Icecrown it moved
the door 1 s and the walk to the Brain back by as much.

**In Icecrown and Stormwind a bot clears its share first**: swarming the last tentacle left the whole
team 106-130 yd from the melee spot when the door opened. `YoggSaronTickIllusionShare`
latches per bot per tick what it may take, and `YoggSaronIllusionTentacleAllowed` gates the resolver, its
`dps target` fallback, the drop of a current target and `WalkIntoRoom`:

- **Icecrown:** each bot joins the group (centroids of summon group 2, 33-58 yd apart; a tentacle belongs to
  the nearest) with the fewest bots planned so far, ties east, west, south, so 9 → 3/3/3 and a 10-man's 3 →
  1/1/1, reset per `waveOrdinal`. It takes only its own group, and another only once its own is clear and
  nobody planned for that one is alive in the room.
- **Stormwind:** a bot whose first tentacle (held when it died) is inside `…_STORMWIND_HELPER_RADIUS` (40
  yd) of the stage spot — the two at 31 yd, the next being 53 out — keeps clearing. The rest keep the one
  they are on or take one no other room member targets, so a 10-man or a death never leaves one uncovered.
- **Every room:** a player's mark (`rti target`) is always allowed; everything lifts under `…_SHARE_LIFT_MS`
  (25 s) of Induce Madness, since the slowest clear left ~29 s and an uncleared room charms everyone.
  Healers and bots off the brain level have no limit, nor has the Chamber past a bot's first tentacle.
- **Brain Link:** a bot whose partner is alive in its room takes only the partner's target, or with a
  healer partner the tentacle nearest it (`linked`); of two bots the lower GUID leads, a player always
  does. A leader with nothing left takes its partner's target too: `staged`, it sent the partner back to
  its own group. Its own tentacle or group stays latched for after the link.

**A bot with nothing left allowed joins a live tentacle within `…_STAGE_JOIN_RADIUS` (40 yd) of its
room's stage spot, else waits on that spot, by the user's choice** (share `joined` / `staged`): waiting
always left the last near tentacles to one bot each, but joining any tentacle ended the clear at the far
ones, 53-85 yd from the door, and Stormwind and Icecrown cycles fell from 17.3% of the Brain to 11.2%. It
takes the one with the fewest attackers, ties to the one nearest the spot, and keeps its current one while
no other has fewer attackers or, as in the spread (which a one-tentacle share overrides), no lower GUID is
also on it. The spots, `…_ICECROWN_STAGE_SPOT` / `…_STORMWIND_STAGE_SPOT`, sit on the navmesh path from
landing to Brain, 6 / 3 yd past the landing, because both doors are inside the brain room's 50 yd circle
and a bot at one reads as already in the brain room; arrival is 1.5 yd, each spot ~3 yd inside either
circle. Waiting, the state reads `staged`, the illusion room node walks the bot to the spot, and
`yogg-saron illusion stage hold` blocks the reprisal hold's target pickers except `AttackRti`. Every
Icecrown tentacle stands 56+ yd from its spot, so there a finished bot always waits; the Chamber keeps
plain spread, where nobody waits.

**Grim Reprisal is what kills the brain team, and only a hit triggers it.**
`spell_yogg_saron_grim_reprisal_aura` casts 64039 for 60% of the hit at the attacker, totems skipped;
63305's `ProcTypeMask` 0x222A8 has no `TAKEN_PERIODIC` bit and no `spell_proc` or linked override, so DoTs
never reflect and a bot that stops hitting stops taking it. Melee died below still swinging at 21-39%, the
worst burst 35% of max health in 0.2 s. So a damage dealer in an illusion room holds under **40%** and
fights again at **70%**, latched in the tick as `yogg.reprisal`: only while a healer lives in its room or is
on its way down (`YoggSaronHealerOnTheWayDown`: a healer with a portal slot, or the master, still on the
platform beside an open portal; `yogg.reprisalwait` `coming`), since melee reach a room up to 24 s before
their healer and fought on there; never with Induce Madness under 15 s, since an uncleared room charms
everyone. The resolver drops the
target, cutting only a cast aimed at the tentacle so a self-heal still lands, `yogg-saron reprisal hold`
blocks the other pickers, melee and charges, the room state reads `reprisal` so the walk-in leaves it alone,
and `yogg-saron reprisal regroup` walks it to 15 yd of the healer past 25, since most of those deaths had
the healer 37-50 yd away, and to 4 yd at any distance the healer cannot see it (`yogg.regroup` `range` /
`sight`): every heal pick, the reprisal heal's and `PartyMemberToHeal`'s, skips a mate out of sight. From the
Chamber's healer station on its last tentacles, (2133.3, −26.3, 242) on the raised floor's ramp, both picks
passed over held bots 15 yd toward the room's middle for 3-12 s while healing higher mates, with every test but
sight passing: inferred from the trace, not navprobed.

**The room's healer heals a held bot first, by the user's choice**: a held bot deals nothing until 70%,
yet the healer's casts went mostly to mates at 28-90%, 0-3 of them to the held bot, and one room lost two
of eight damage dealers for 26-28 s of a 46 s clear. `yogg-saron reprisal heal` (`ACTION_RAID − 1`: under
the station walk, over every class heal band and Nature's Swiftness) casts a direct heal
(`YoggSaronReprisalHealSpell`) on the lowest held room mate under 70% in heal range and sight, while the
healer itself is at 40% or more. It stops a walk to do so, and the station walk waits for it: the station
moves with every tentacle's death, and walking to it took 44% of the time a held mate stood in reach.

**Each tentacle a hit lands on reflects separately**, so a cleave on three returns 180% and killed a
warrior from full in 2 s, faster than any hold. `yogg-saron illusion multi target hold multiplier` zeroes,
in the rooms, every AoE-threat action and a name list, since most cleaves (Bladestorm, Cleave, Whirlwind,
Divine Storm, Howling Blast, Multi-Shot) carry no AoE threat type
([RML](../../engine/raid-mechanics-lessons.md#crowd-control-and-threat-on-adds)). Heals are never held.

**The healer stations on its room's live tentacles, not the middle.** A target is what `reach spell` walks
it to, which left mates out of range, so the resolver gives a healer in an illusion room none, dropping it
without interrupting its heal. `WalkIntoRoom` skips it, since a targetless healer reads `walkingin` all
wave and a forced walk every tick starves every heal under `ACTION_RAID`. `yogg-saron illusion healer
station` (`ACTION_RAID`) walks it back past 10 yd while tentacles live, **above** heal reach, which every
healer spec wires at 38-40: the station puts the whole room in range, so it comes before a step toward one
mate. It is the centroid of the live tentacles, where the melee are, at the middle's own z (the Chamber
floor ramps 239.7-244, and an averaged z stations it in the air); the middle is the fallback with nothing
alive. The middle itself fails the Chamber: it is 36-44 yd from its own tentacles against `HealDistance`
38.5.

**A forced walk below the platform can stall in ~2 yd hops.** `IsDuplicateMove` refuses the same point for
`MaxWaitForMove` ([a walk stopped short](../../engine/pitfalls.md#movement-that-silently-no-ops)), and
`ULDUAR_YOGG_SARON_WALK_GIVE_UP_MS` then ended the walk for good — its `fresh` escape wants a gap in the
asking, and these nodes ask every tick — leaving ranged motionless until Induce Madness charmed them. The
stops came from outside the walk: the `offensive potion` (armed on a boss target, the Brain counts)
through `UseItemAction::UseItem`, fixed at the source
([../../systems/consumables-and-burst.md](../../systems/consumables-and-burst.md)), and the skull turn on
a targetless bot (below). `YoggSaronReleaseStalledWalk` stays for the next one, the `ReleaseStalledWalk`
shape (drop the booking once the bot has stood still past 500 ms); the give-up expires after
`…_WALK_RETRY_MS`, and `yogg.walkstep` records the yards still to go on every release.

**The Laughing Skull cannot be killed, only faced away from.** 33990, faction 14, `unit_flags`
`UNIT_FLAG_NOT_SELECTABLE` with `flags_extra 128`: neither targetable nor killable.
`creature_template_addon.auras = 64167` triggers **64168 every 1000 ms — 1750 shadow damage, −2 Sanity,
30 yd** — filtered exactly to `target->HasInArc(M_PI, caster)`, so only players with the skull in their
front 180° are hit. Four per room, despawned when the last Influence Tentacle dies. `yogg-saron laughing
skull` turns a bot off the skulls, at `ACTION_EMERGENCY` beside the Yogg gaze node — the two cannot share
a bot and never need to, Yogg's gaze being a P3 platform aura and the skulls only existing below.

- **A walk goes sideways or backwards past them** (`YoggSaronSkullWalk`, native test): 142 of 183 skull hits a
  pull landed on a walking bot. Of 24 headings it takes the one with the fewest skulls in front over the next 14 yd
  of path, on a tie one with the target in its front, and for a strict gain relaunches the rest of the walk with it
  ([how](../../engine/pitfalls.md#arc-and-geometry-defaults)), at full speed, ending faced as the turn below would.
  Not in a cast or a charge. A replay kept off 78% of those hits. `yogg.skullwalk`: skulls in front, summed over
  the path's samples, before and after.
- **The heading is judged on every skull in range**: the one of 16 with fewest ahead, nearest the current
  on a tie, turning only for a strict gain. Off the centroid of those in arc, the in-arc set changed with
  the heading and bots spun every snapshot.
- **It never costs a tick.** The engine ends a tick at the first action returning true, so a node claiming
  every tick with a skull in arc starved the resolver, the walk-in and the exit, while `set facing` (37),
  `AttackAction` and `PlayerbotAI::CastSpell` turned the bot back each tick, and bots stood flipping until
  charmed. With a live target it turns only within 40° of it (`YoggSaronAngledSkullHeading`, 5° steps,
  strict gain, `yogg.skullturn` `angled`), inside set facing's 45° (`AttackAction` and `CastSpell` allow
  60°), so nothing turns it back: a skull off to the side clears that way, one behind the target is the
  facing walk's. Yielding outright left a ranged bot under a skull for 15 s. It corrects a heading only past
  `ULDUAR_YOGG_SARON_FACING_TOLERANCE` (0.1 rad).
- **The 30 yd read is measured plainly**: `GetCreatureListWithEntryInGrid` adds both sizes
  ([2D](../../engine/raid-mechanics-lessons.md#measuring-a-cost)), and most probe flips once had no
  skull inside 30 yd.

**Where the bot stands holds a facing the turn can't.** `yogg-saron illusion facing` (`ACTION_RAID + 3`,
over the dps resolver, so where the bot stands is settled before reach closes from there) is a spacing
node, asked only while the bot has something to kill and sweeping 15 yd, whose `clear` predicate asks
whether the heading a candidate spot *would force* leaves every skull within
30 yd outside the front 180° (`YoggSaronFacingClearOfSkulls`, the turn's own 40° question) **and** whether
the spot is still inside melee or spell range of the target. The geometry is generous: the bot usually
stands far nearer its tentacle than the skull, so a few yards' sidestep swings the skull behind. In range
is a requirement, not a preference the sweep may drop: a spot out of range hands the bot back to `reach
melee`, which undoes the sidestep, and with every pick in range reach is not useful from there
(`ReachTargetAction::isUseful`), so no movement guard is needed. No fallback either: a rejected spot is one
the bot would be gazed on anyway, so it stands and fights through it. **A ranged bot's spot beside its
tentacle traded with `flee`**, the tentacle unhit for 9-18 s: nothing below swings, so casters don't flee
there and their spot stays 3 yd off the tentacle, while a hunter, who cannot shoot point-blank, keeps `flee`
and takes spots 8 yd off. `Anchor()` is virtual and returns the
room middle, since the base sweep was centred on the boss platform, 93 yd above. Untreated, the skull was
14% of everything a pull lost.

**A human's Flee portal click that does nothing never reached the server.** Nothing server-side gates
194625, and with `autoCloseTime` 0 `GameObject::Use` never sets `GO_FLAG_IN_USE`, so another player's use
cannot lock it. Playerbots hands each master packet to the bots after the core handler, and
`CMSG_GAMEOBJ_USE` makes every bot log `add loot`: one burst of those `act` records is one use the server
processed, and failed stands at a portal had none. The case investigated was the client addon RightClick,
which calls `MouselookStop()` on right-button release whenever a unit was hovered in the last 5 s and it
or the current target is a live enemy, so with the Brain targeted it swallowed portal clicks. The Brain's
~76 × 78 × 60 yd model box encloses all three portals but does not take the hover: the gear cursor still
shows.

### Standing at the Brain

**Walk onto a spot behind the Brain, because `set behind` cannot get there.** The Brain faces east (o = 0)
all fight with `CombatReach` **27** (display 28951; 30 before core `2026_11_06_01`), so a swing reaches
**29.83 yd** in 3D and `reach melee` stops at 29.25, from a floor ~29 yd below; `set behind` uses that 3D
distance as a floor radius, walking melee out of range and back. A one-shot walk to the brain room middle
also died on the healer's first heal, leaving `reach spell` to stop it at the Stormwind doorway 55 yd out.
`yogg-saron brain spot` (`ACTION_RAID`, walk latch) owns the walk while `rti` is `square`, which
`GoToBrainRoom` only sets: melee go to `ULDUAR_YOGG_SARON_BRAIN_MELEE_SPOT` (1977.0, −25.43, 236.30),
4.3 yd west and 29.0 yd 3D.

**The floor under the Brain is a bowl 29.0-29.2 yd from it out to 7.5 yd**, so the spot's whole 3 yd
arrival circle is inside `reach melee`'s 29.25 and no floor is nearer. Its z is read off bots that crossed
it in three traces; navprobe has not checked it. The old spot, 12.3 yd west at 30.15, sat 0.3 yd outside a
swing once the reach dropped: `reach melee` stepped melee 4 yd in, the spot walk took them back about
once a second, and they spent 44-46% of their time at the Brain out of reach (`--brain`, `melee at the Brain`).

**Ranged and healers stand by their room's exit portal**, not the middle: west (1948.05, −23.76, 241.785)
for Stormwind, south (1992.4, −52.8, 240.585) for Icecrown, north (1994.6, −0.1, 240.292) for the Chamber.
Door → spot → portal is 53, 62 and 71 yd against 93-106 through the middle, and the exit lead drops to its
floor. Settled z, `PATHFIND_NORMAL` from the door and to the portal, all within 31.7 yd of the melee spot
for heals. The room is latched per bot (`lastIllusionRoom`), and a spot is used only once a
ray from it reaches the Brain's hit sphere, cached per spot (the built navprobe predates `los`); otherwise
the middle.

**The brain team holds short of 30% while the platform has a tentacle**, the guides' line ("get him to ~32%
and wait"): phase 3 lifts Shattered Illusion and leaves every tentacle alive, and pushing through cut the
last stun 15-17 s short and carried ~3M of tentacles into phase 3. `YoggSaronTickBrainHold` latches per
brain-room non-healer while Induce Madness is cast and a Crusher, Corruptor or Constrictor lives within 70
yd of Yogg: new DoTs stop at 36% (DoTs keep ticking), all damage at 32%, and the finish starts the moment the
platform is clear or the time left is down to the exit (5.5 s), a 1 s restart and what the team's pace this
cast needs to reach 30% (`YoggSaronBrainPace`), 8 s at the least, latched for that cast. A team that close to
the end holds nothing: held DoTs from 36% with 8-10 s left ended waves at 30.5-31.6%. Enforced by the
resolver, its `dps target` fallback, `DropTarget` on a held Brain, the `brain hold` / `brain dot hold` blocks
and `yogg-saron held target cast multiplier`. `YoggSaronCrusherStunHolds` drops its 35% floor while a hold is
in force (a brain-room bot reported it in the last 2 s, `…_BRAIN_HOLD_SEEN_MS`, so a team that died below lets
go) and the Brain is over 31% (a human or a pet can still push it), with the lead 8 + 4 s, so platform melee
keep the stunned Crushers. If the Brain survives, the team leaves and finishes it next wave.

### The way out

**The exit lead is measured, not flat**, since every millisecond of lead is damage the Brain does not
take: `max(3 s, distance / 7 yd/s × 1.0)` at **base** run speed (`…_EXIT_LEAD_SAFETY`), 4.4 s for melee
31 yd from their portal; the 3 s floor holds out to 21 yd. The user cut it three times over seconds to
spare: from 2× with a 5 s floor to 1.5× and 3 s, to 1.2×, to 1.0×. Over 2227 exits at 1.2× melee surfaced a
median 3.0 s after deciding (p90 3.2, max 4.0), so 1.0× leaves 1.4 s (p10 1.1, worst 0.6). Illusion Room
63988 adds 30% (`SPELL_AURA_MOD_SPEED_ALWAYS`), but bots made only 4-6 yd/s on the way out, so the boosted
figure read `safe` with no time left and charmed bots.

- **`leaving` latches until the cast ends** (`YoggSaronLeavingBrainLevel`): asked fresh, the lead shrank as
  the bot walked, flipped back to `safe`, and the brain spot walk took it back.
- **It is decided only in the brain room**, since an illusion room's way out runs through it: from the
  back of the Chamber the lead read 40-43 s, bots latched at the door with 36 s left, and the Brain lived
  another wave. Brain under 30% still sends a bot out from anywhere.
- `yogg-saron exit hold cast multiplier` zeroes cast-time spells and channels while latched (a mage
  channelled Evocation 5 s, 51 yd from a portal), and in the brain room before that any whose cast or
  duration would outlast Induce Madness less the bot's lead (`YoggSaronExitLeadMs`, kept by the exit
  read): no node runs mid-cast, so a hunter's 9 s Revive Pet begun 6-8 s before the end was charmed in
  three pulls. A rogue's weapon poisons are 3 s item casts outside the `Spell` family, so
  `yogg-saron exit poison hold` names them: one begun 6.7 s before the end left 0.3 s to spare.
- **Bladestorm and Killing Spree are cancelled at the portal** (`YoggSaronCancelAbilityLock`,
  `yogg.exitcancel`; at the Descend Into Madness click `yogg.portalcancel`), not on the way, since
  Bladestorm walks and keeps hitting, and held by the multiplier while latched: the ability lock makes the
  portal use a silent no-op
  ([pitfalls](../../engine/pitfalls.md#an-ability-lock-makes-a-portal-or-spell-click-a-silent-no-op)), and a
  warrior who left under Bladestorm was charmed.
- **The exit node wants a door gate, not priority**: alone, `YoggSaronShouldLeaveBrainLevel` hauled bots at
  a shut door half a minute early, re-issuing the same unreachable point. The brain chamber is exempt from
  the gate, because the portals are in there and the next wave's tentacles must not strand a bot that
  already made it through.

**The way out outranks the brain spot walk, and had to be told so.** Both are `MOVEMENT_FORCED`, and an exit
returning false until within 2 yd of a portal let the brain spot node take the bot back in the same tick,
the two alternating every ~100 ms until Induce Madness landed. So the brain spot trigger stands down while
`YoggSaronShouldLeaveBrainLevel` holds — cached per trigger pass, since it costs a game object search and
two nodes ask it — `move to exit portal` (`ACTION_RAID + 4`) claims its tick while still walking and uses
the portal from `INTERACTION_DISTANCE` rather than 2 yd, clears a forced hold aimed elsewhere, and releases
a stalled spline that would read `dup`. Losing the rotation for the 3-6 s walk is the trade, against a charm
that is always a death. The brain spot walk takes over another forced walk the same way
(`YoggSaronTakeOverForcedWalk`), or a bot still booked on the room walk to a far tentacle reaches the Brain
16 s late. When the exit walk gives up (below) it cycles to the next of the three permanently spawned
portals, and stands down only once all three have failed.

**Nitro Boosts on the walk out of the Chamber.** Boots enchant 3606 casts 55004 (3 min, no backfire in a
raid) for 54861, +150% run speed for 5 s: about 7.5 s saved. `yogg-saron nitro boosts` fires on `tobrain` in
the Chamber with the brain spot over 40 yd away, never once leaving, and never claims the tick. Chamber
only: rooms cycle every three 80 s waves, so boots spent on whichever room came first were rarely ready for
the Chamber, 155-175 yd from the Brain at door-open, while a Chamber every 240 s finds the 3 min cooldown
ready. No bot had ever used them: `UseTinkerAction` takes stat auras only. Also on the phase 3 station walk
over `…_NITRO_MIN_WALK` (40 yd; a shorter walk ends before 5 s of +150% pays) when ready: the brain team
surfaces at (1924.7, −25.4, 328.5), 74 / 94 yd from the melee / ranged spot; a released ranged walk
boosts once its leftover dies.

**A teleport leaves the old level's walk booked.** The exit walk's forced booking ran on after the portal
took the bot up, and the station walk waited ~0.5 s for it. In phases 2 and 3 the tick drops a running
booking whose destination is on the other side of z 300 from the bot (`yogg.levelwalk`), either way.

## The encounter plays its own mechanics

No node in this fight cheats: `HasCheat(BotCheatMask::raid)` appears nowhere under `src/Ai/Raid/Uld/`.
Config is untouched — `raid` stays in `Playerbots.BotCheats` — so a trace header proves nothing either way
([observability](../../systems/observability.md#what-a-trace-cannot-tell-you)).

**One teleport survives, `yogg-saron fall from floor`, and it is deliberately ungated.** Its trigger fires
only when a bot is below z 300 in the boss room or below z 200 on the brain level: it has fallen out of the
world and cannot walk back. That is an unstuck for a pathing failure of ours, not a shortcut past a
mechanic, so a cheat-free raid keeps the rescue. It `NearTeleportTo`s, so the bot stays in combat
([pitfalls](../../engine/pitfalls.md#before-the-pull-and-out-of-combat)).

**Every walk carries a progress latch**, since `MoveTo` returning `ok` never says a route exists
([pitfalls](../../engine/pitfalls.md#movement-that-silently-no-ops)): `YoggSaronWalkMakingProgress`, per
bot and per (node, destination), gives up after **6 s** without closing distance (`yogg.walk`). Keyed per
destination so testing several in one tick does not wipe the others, and a gap in the asking starts a fresh
attempt, or a give-up outlives the walk that earned it. Give-up means stand down everywhere except `move to
exit portal`, where standing down is fatal (above).

Following a master is wrong in every part of this fight — the illusion rooms are exactly where bots idled
behind a human on `clean quest log`, `apply oil` and `loot roll` — so `yogg-saron stop following` removes
`FollowMasterStrategy` and nothing adds it back.

**`rti` is a room tag, so never write one as a targeting hint.** `"cross"` is Stormwind's tag: a boss-room
bot given it is teleported into Stormwind by `yogg-saron fall from floor` the moment it dips below z 300,
and is disqualified from `move to enter portal`, which requires `"skull"`. **The tick clears it on the
platform**: only `YoggSaronMoveToExitPortalAction` sets `"skull"`, after `portal->Use`, and `RtiValue` is
per-bot AI state no encounter reset touches ([it outlives the
session](../../engine/pitfalls.md#state-does-not-cross-objects)), so a bot Induce Madness teleported out, or
killed below, kept its room tag and never walked for a portal again (nine of ten on one brain team). The
tick clears anything but `"skull"` or `"diamond"` whenever the bot reads `ARENA`; on the platform it cannot
be in a room, whatever the tag says. The same leak kills `WalkIntoRoom`, which stands down on `"square"`.
`"diamond"` is the portal walk's own tag, keeping the enter-portal node live before the wave exists;
underground it stays until the illusion room node renames it, so that trigger and `YoggSaronPlannedPortal`
also test for `ARENA`: a plan read below, out of the portals' 100 yd, rebuilds the next wave's slots while
this wave's holders still wait.

## The Death Orb is not the hazard

`NPC_DEATH_ORB` (33882) is a marker parked at z 353 while the raid stands at z ≈ 326 — **27 yards overhead,
permanently** — so a proximity test on it can never fire. The hazard is `NPC_DEATH_RAY` (33881), which
falls to the floor, warns 5 s with `63882`, then runs `63883 → 63884`: **3 yd radius**, base 19999, walking
**eight 9-yard legs every 1625 ms** on a re-rolled cardinal axis. Four rays per orb, one orb every 22 s.

**A bot mid-cast cannot dodge one**
([pitfalls](../../engine/pitfalls.md#a-bot-mid-cast-cannot-be-moved-at-all)): a ray crosses the 9 yd dodge
trigger in ~1.3 s, and a hunter casting Revive Pet (8.9 s) and a warlock casting Incinerate died where they
stood. The encounter tick, on a 250 ms scan, requests the interrupt for any bot on the platform that can
move, casts or channels with over 0.5 s left and has a live ray within 9 yd (`yogg.castcut`, spell), so the
phase 2 dodge runs on its next update. Channels count too: a shadow priest kept Mind Sear up while the dodge
issued a walk every 0.25 s and died where it stood.

**No walk starts toward a ray.** The dodge acts only inside 9 yd, so a walk issued past a ray was dodged
late or not at all: of 38 hits in one window, 28 came on a walk that took the bot in, the portal walk 18
(it re-walked straight back in after each dodge), the body detour 5, reach 5. `YoggSaronWalkMeetsDeathRay`
refuses a straight walk that passes a live ray closer than 9 yd or than the bot stands now, whichever is
less, so walking away from one stays free:

- the body detour, and the portal walk with no way round (below), claim the tick standing
  (`YoggSaronHoldWalkForDeathRay`, which stops an in-flight walk that meets one, leaving a dodge's walk
  alone), since a free tick hands the bot to reach or a detour that walks it off toward a target;
- `yogg-saron movement guard multiplier` zeroes reach melee, reach spell and heal reach whose walk to range
  of the target meets one.

A bot in a Constrictor's grip is beyond both: neither the cut nor any walk moves it.

**A portal walk goes round a ray, and its last run past it.** Rays leave the middle 6.2 s after they spawn and
walk the portal ring round every open; 89% of the entries over 2 s late had been held for one.

- A blocked walk takes a 10 yd leg 30-90° off its line that meets no ray, body ring, Crush wedge or Crusher
  reach (`YoggSaronPortalSideLeg`, kept 1.5 s; `yogg.rayportal` `side`), and stands only without one.
- With the portal open, a run no ray can reach whichever way it turns (`YoggSaronPortalRun::Outruns`: a ray
  comes at it at 6 yd/s and must stay 4.5 yd off; hits land inside 3) goes ahead of both the dodge and the
  9 yd test (`dash`).
- A bot with a portal to catch dodges to within 14 yd of its spot, or no farther from it than it stands. In
  reach of its target, as everyone else dodges, was up to 27 yd off.

## `64163 Lunatic Gaze` is an aura, not a channel

Yogg puts it on himself for 4 s, ticking `64164` once a second for 5699 damage and 4 Sanity at 130 yd on
every unit with him in its own front 180°. `AttributesEx` 200 carries no `SPELL_ATTR1_IS_CHANNELED` bit, so
`GetCurrentSpell(CURRENT_CHANNELED_SPELL)` never sees it — detect it with `HasAura`.

**Facing away is the whole defence, and there is no safe side.**
`spell_yogg_saron_lunatic_gaze::FilterTargets` tests only the victim's facing (`HasInArc(M_PI, caster)`),
so standing behind Yogg buys nothing. P3 swaps the designated tank off `TankFaceStrategy`, which would
turn it back into the gaze. It is the #2 damage source of a pull.

**Only a bot with no safe heading stops for a gaze**: a node claiming every tick for all 4 s cost a
quarter of one phase 3, cast starts falling from ~34 per 4 s to under 2. `yogg.gaze` records the branch:

- **`healer`**: keeps its back to Yogg all of phase 3 and never claims the tick: a healer facing away
  heals anyone in range and sight ([facing](../../engine/pitfalls.md#arc-and-geometry-defaults)), and
  claiming it cost over a third of the raid's healing for every 4 s gaze.
- **`pile`**: a still bot tank, not dragging, takes the heading with Yogg at least 100° off that puts the
  most of [its pile](#the-tanks-in-phase-3) in front with its target inside ±40°, and keeps attacking.
  It turns again whenever its target sits past ±40°: the 0.1 rad tolerance alone lets it drift past
  `set facing`'s ±45°, whose turn to the target (60° or more from Yogg) brings Yogg inside ±90°.
  With no such heading, `tankfree` and `away` turn it to the best one for the pile alone instead of
  straight away.
- **`angled`**: any other still bot whose target is at least 65° from Yogg as seen from the bot
  (`ULDUAR_YOGG_SARON_GAZE_SAFE_SEPARATION`) turns `(135° − separation) / 2` off its target, away from
  Yogg, and keeps attacking. Inside `set facing`'s ±45° nothing turns it back, and the gaze needs Yogg
  inside ±90°, so both margins are `(separation − 45°) / 2`. Facing the target outright needs
  100°, which few ranged samples have.
- **`away`**: everyone else, including any moving bot since a walk faces its path, faces away and claims
  the tick.
- **A dealer with no such target takes one for the gaze** (`YoggSaronGazeSideTarget`): a Guardian it may hit 65° or
  more off Yogg, over 30% first, then the lowest, in melee reach for melee. The node does it itself, since `away`
  claims the tick above the resolver: over 50 pulls the gaze exceptions [below](#reduced-keepers) never moved a
  target.
- **A dealer whose target is already 65° off keeps the angled heading between gazes**, so the first tick misses it.
- **`tankfree`**: a tank with a Guardian loose (`YoggSaronGuardianLoose`: holdable, victim not a tank)
  faces away but leaves the tick to guardian control, taunting with its back to Yogg (Taunt, Growl, Dark
  Command, Hand of Reckoning and Righteous Defense all have `FacingCasterFlags` 0). Claiming the tick
  let a fresh Guardian peeled by heal threat one-shot healers and ranged with Hand of Reckoning ready.
- **`drag`**: a beacon dragger, whose tick is left free (below).
- **`stage`**: a [stager](#shadow-beacon) short of its spot, left free too, since `away`'s turn ends a walk:
  over 60 pulls a gaze in the staging lead delayed the walk a median 1.6-2.1 s (0.1 s without) and left 41% of
  stagers over 5 yd off at the mark (15% without), taunting from the pile, and a beacon with one off reset 5+
  other Guardians twice as often (12% against 6%). A north or south walk faces Yogg, up to three 64164 ticks.
  `--phase3` splits stagers off their spot at the mark by a gaze in their staging.

**Under 17 Sanity with no Sanity Well up, a dealer turns before the gaze, by the user's choice**
(`YoggSaronGazeTurn`, native test): from the soonest one can come, 13 s after the last began (the script repeats it
at 13-22 s) or 6 s into phase 3, until it ends. The turn counts as a gaze in every target rule. Replayed over 50
pulls on three portal waves without wells: 0.07 insane a pull against 4.4, for 3.5% of the dealers' time.
`yogg.earlyturn` (`angled` / `away` / `off`).

## Phase 3: a positive phase test, and a station that is not a leash

**A phase test made only of absences is true between the phases it separates.** "Yogg alive, no Shadow
Barrier, no phase 1 Guardian" was true for the 9.5 s between the last Guardian dying and the barrier
landing, and the raid ran phase 3 positioning through the gap. The Brain (33890) is the positive fact: it
spawns with that wave and lives to the end (bad window 0.5 s, same cost). The script also forces Yogg's
health to exactly 30% when the Brain reaches 30% (`ACTION_YOGG_SARON_START_P3`).

**A fixed position with a radius is a leash, and a leash is a fence whenever the bot's target sits further
than radius + range from it.** The P3 ranged spot is 39.1 yd from Yogg against 28.5 yd of spell range and
a 15 yd radius — reachable by 4.4 yd, and **nothing else in the room is**: a last Corruptor 60.3 yd out was
fenced off every bot handed it, and the raid's damage that minute fell to a fifth. So the spot is a
**station**: `PhaseThreeStationReaches` claims a bot only while standing there costs it nothing and
releases it otherwise. Naming no entries is deliberate — a rule written as a list goes stale the first time
a new add appears. A melee bot's reach is `reach melee`'s, `MeleeDistance` plus both combat reaches: on
`MeleeDistance` alone Yogg (reach 20) read out of reach of the melee spot 18.4 yd from him, so melee hit him
from wherever they arrived, 45-97% of the time over 30 yd from the spot on his west side, out of the tanks'
taunts and beside the Guardian spawn ring. Tanks keep a 30 yd leash from their pile spot instead, because
`yogg-saron guardian control` outranks this node and brings them back whenever a Guardian is loose; the leash
is only the way home once nothing is.

**Ranged dealers except hunters stand beside Yogg, by the user's choice** (`YoggSaronStandsBeside`): three spots
15.5 yd round him at 0, 15 and 30° north of east (`…_PHASE_3_BESIDE_SPOTS`, 3 yd radius), shared out in group order,
past his 14 yd knockback, on his side of the healers and the piles. From there a Guardian is 65° or more off him for
82-88% of their targets, against none from the ranged spot, so a gaze costs them no target and few hits; farther
out it falls (77% at 17 yd, 56% at 19, 38% at 21), as it does past 30°. Everything they shoot stays in reach
(Guardians 99%, Yogg always). A Crusher within 13 yd of a spot sends them to the next, then to the ranged spot. `flee`
is blocked there, and frost nova, psychic scream and war stomp, which Guardians are immune to. Hunters
keep the ranged spot: Yogg's reach leaves their shots a 23 yd dead zone.

**Healers take the melee spot and no target.** A target is what the station releases a bot for, and
healers chased tentacles to 40+ yd from the tank. The resolver gives a phase 3 healer none, dropped without
interrupting its heal, and `YoggSaronPhaseThreeSpot` stations it at `ULDUAR_YOGG_SARON_PHASE_3_MELEE_SPOT`:
18.5 yd straight behind Yogg, who faces west (o 3.14) all phase, outside his 14 yd knockback, 20.6 yd from
the ranged spot, between the two tank piles. **Kept by the user's
choice, at a known cost**: Guardians hit healers at ~41k, every Guardian leaves the tanks ~1 s after the
first pickup on heal threat, and most Guardian samples sit at 90%+ health. Unsolved.

**A healer with no target stays on the combat engine**
([why it drops](../../engine/action-selection.md#multiplier-semantics)); off it the healers had no Mana
Tide, Hymn of Hope, Divine Plea, Innervate or mana potion, and `drink` is refused in combat.
`yogg-saron healer combat engine` (`ACTION_EMERGENCY + 9`) switches a healer in combat back, and
`yogg-saron healer target hold` blocks `drop target` for one in combat with no target; out of combat it
still drops, so drinking works. **Open: both now duplicate the shared `raid healer engine`**
(`RaidHealerEngine.cpp`, on every raid map, [raids/README](../README.md#targeting-the-whole-fight)), which
does the same while any encounter is in progress, so Yogg's pair is redundant.

**The walk back from a far leftover Crusher stays, by the user's choice.** After one died 70 yd off, the
casters walked on to the station though already in reach of their Guardian, ~550k lost inside Heroism;
stopping in reach would spread the ranged round Yogg.

## Reduced Keepers

The raid frees fewer than 4 Keepers, losing that Keeper's support: each passive is +10% damage done, plus
Freya +20% healing, Mimiron +20% speed, Thorim +20% health and Titanic Storm; Freya-only rooms ran 4-9 s
slower than a three-Keeper kill. Handled cases: **Thorim only** and **Freya only**, a **raid choice** with
no config option. The bitmask lives in `PERSISTENT_DATA_WATCHERS_MASK`, bits 0-3, the bits Sara's
`GetData(DATA_GET_KEEPERS_COUNT)` counts; it is preferred over that count because it names **which**
Keeper.

What Thorim-only removes: no Freya means **no Sanity Wells, so Sanity (63050, 100 stacks) is a one-way
drain**; no Hodir means no Protective Gaze absorb; no Mimiron means no haste clouds and therefore a slower
kill and more total drain.

| Source | Spell | Loss | Avoidable |
|---|---|---|---|
| Psychosis | 63795 / 65301 | −9 / −12 | **No** — random target every 3.5s in P2 |
| Malady of the Mind | 63830 / 63881 | −3 | Yes |
| Brain Link | 63803 | −2 | Yes, if the pair stays within 20 yd |
| Lunatic Gaze (P2 skull) | 64168 | −2 | Yes — only players *facing* the caster |
| Lunatic Gaze (P3 Yogg) | 64164 | −4 | Yes |
| Induce Madness | 64059 | −100 | Yes — leave the brain room |

**An Immortal Guardian cannot be killed by damage at all.** `boss_yoggsaron_immortal_guardian::DamageTaken`
clamps every hit to leave it at 1 HP. The only kill path is Thorim's Titanic Storm, filtered to a target
carrying `SPELL_WEAKENED` (64162), applied under 10% health where the Empowered stack count also falls to 0,
and armed at the start of P3; its 2 s period against a 10 s spawn outpaces spawns 5:1 once the raid burns
each Guardian that low. So the raid's whole job is Weakened: one kill's 45 Guardians each cast Weakened
and 43 left the snapshots at 10% or less.

**Without Thorim nothing kills them, and it is still winnable** — real raids kill with no Keeper at all.
Guardians spawn one per 10 s with no cap and a live one never times out
(`TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5000` is a *corpse* lifetime); `SPELL_EMPOWERED` gives +180% damage per
stack at `healthPct / 10` capped at 9, so an untouched Guardian swings at ×17.2; and anything under 85%
starts Drain Life (64160, 5 s channel) — 16,665 damage and **166,650 self-heal, 31.6% of its own max
health** (three Empowered stacks back), every ~14.5 s on a *random* player within 40 yd with no LOS and no threat component. So the
phase is: **keep them piled and low, interrupt Drain Life, drag beacons clear, Heroism** — the guides'
plan. Area spells on the pile reach Yogg, since an area check adds the target's reach (his 30) for a
player-controlled caster only ([reach](../../engine/raid-mechanics-lessons.md#range-and-reach)).
**Freya-only is 0-light here**: the guides make it a race on Yogg (Stars: tanks pick up adds, melee on Yogg;
TrueWoW: Guardians kept low, tanked by him). Yogg 25 has 44.0M, so phase 3 is 13.2M; a Guardian 425k; full
swings ~17× a Weakened one, 30% ~6×.

**It is a race against the Guardians' healing.** Empowering Shadows and Drain Life together out-heal
everything the spawns add (~10M each per Freya-only pull), and kills stop bringing new Guardians down ~3 min
in: each low one drains every 10.5-14.5 s and kicks cap near one a second. Drain Life starts only under
85%, once per 9.5 s, and heals 8-10× the damage dealt (64160 EffectMultipleValue 10).

**Melee stay on Yogg, by the user's choice**: a Guardian only during a gaze (outside its arc, above
Weakened) or beacon-healed (64486 / 64468, any caster) over the floor on a tank, within 20 yd of the melee
spot and past the threat gate. **Under 12% of Yogg a healed one counts only in a gaze, by the user's choice**
(`yogg.meleeburn`): in a heal's 20 s it took 88% of their time and Yogg fell 0.17%/s, outside 0.25 (52
crossings). Area damage still reaches the pile; taking every tanked one put four times
more into Guardians than Yogg, since the pile always has one.

**Ranged take Guardians only down to 30%, the rest on Yogg, by the user's choice**
(`ULDUAR_YOGG_SARON_PHASE_3_GUARDIAN_FLOOR_PCT`): bringing each to Weakened spent most of the raid's damage
on Guardians and Yogg barely moved. Under the floor a Guardian is allowed only while Lunatic Gaze (64163)
is up and it sits 65° or more off Yogg, the arc the gaze node angles for; with Thorim the 10% rule stays.
**Under 12% of Yogg the ranged drop the Guardians for him, by the user's choice**
(`ULDUAR_YOGG_SARON_PHASE_3_BURN_PCT`, `YoggSaronPhase3Burn`, `yogg.burn`): with 79-86% of their damage on
Guardians over 30% he fell ~0.12%/s, and four wipes ended at 3.6-9.7% with the tanks dead 11-93 s after he
crossed 12%. Any Keepers; the gaze exception and the tentacle tiers above him stay. **The kill is decided by
then**: Freya-only, every kill in 60 pulls crossed 12% by +150 s into phase 3 (+168 s since Heroism waits
for 12%, [below](#phase-3-cooldowns-and-casts)), and none of the 36 crossing later or never killed; the 10
wipes that crossed in time lost their first tank at +132-195 s. Crossing in time is needed, not enough: on a
later build 10 of 17 such crossings wiped, the tanks dying in the 20 s after the third or fourth Shadow Beacon
(~+137 / ~+183 s), and 8 of the 15 wipes that crossed at all ended with Yogg at 1.8-3.4%; five of seven kills
had him dead before the fourth beacon's heal. The burn barely moves that wall: over 24 later crossing wipes
the first tank died +154-212 s into phase 3 whether he crossed at +137 or +188 s. **With three portal waves**
(47 pulls) 24 of 29 crossing by +150 s killed, 4 of 18 later or never; with no mark failed before the first tank
death ([below](#shadow-beacon)) 21 of 23 and 4 of 11. One Heroism covers the
raid (Exhaustion, 10 min): a second shaman's cast near the end reached 3-4 bots.
**A beacon-healed one (64486 / 64468) is fair game until 12%, by the user's choice**, though most of the damage heals
back (2.5M on a beacon's three over the 20 s took 0.9M off them, 108 beacons): skipped, three full ones sat on
the tanks for the 20 s heal and killed a tank. Pets on the Guardian
left are stopped so they follow the owner.

### Shadow Beacon

**Shadow Beacon heals the marked Guardians, and Yogg when they stand near him.** It marks 3 Guardians in
25-man; 10 s later each casts Empowering Shadows (64486): **37,500 a second for 20 s on every ally within
20 yd, 750,000 — 176% of a Guardian's own max health**. Allies include tentacles, and it has no dispel type.
`spell_yogg_saron_shadow_beacon_aura::OnApply` swaps the marked Guardian's entry to 36064, a free signal:
`TierOf` puts Marked above unmarked so the raid reaches Weakened before the heal lands (with Thorim). The
area check is centre distance against 20 with no combat reach added for a creature caster, and Empowered's
+50% scale per stack lets a full-health Guardian swing from a median 9.6 yd (max 14.0). With the tank at the
P3 melee spot, 19.0 yd from Yogg in 3D, marked Guardians standing 11-16 yd from him healed him **+3.84%**
over the 20 s. Only a tank spot ~34 yd out keeps them clear, and melee cannot reach Yogg from there, so the
spot stays: with Thorim marked Guardians die first, without him they are dragged.

**Timing**: `ACTION_YOGG_SARON_START_P3` schedules `EVENT_YS_SHADOW_BEACON` 45 s into phase 3; it re-tries
every 5 s until it lands, and a Guardian it hits reschedules the next 45 s out
(`ACTION_YOGG_SARON_SHADOW_BEACON`, `boss_yoggsaron.cpp`).

- **Marked Guardians are not dps targets** (`IsAllowedTarget`): the heal resets them whatever the raid
  does. With Thorim they stay tier 1.
- **`yogg-saron beacon drag`** (`ACTION_RAID + 4`, over guardian control). The heal is one application:
  the 10 s mark ends, the entry reverts to 33988 and Yogg's 64467 missile (30 yd/s) sets it off 0.3-1.1 s
  later on every ally within 20 yd of the Guardian, and whatever stands in reach then keeps it 20 s. The
  pile tank can't separate a marked one (the pile follows whoever holds it), so a second bot taunts it off
  and walks it to a lane of its own: north (1983.68, 13.27, 327.472) or south (1993.62, −62.23, 327.625),
  navprobe `PATHFIND_NORMAL` 39.3 / 39.8 yd from the melee spot, 39.0 from Yogg, 47.6 / 50.1 from the
  ranged spot, 28-30 from the nearest well, in heal range of the melee spot; or north-east (2017.05, 5.26,
  328.781), `PATHFIND_NORMAL` 33.7 yd from the melee spot, 48 from Yogg, 24 from the ranged spot, 34 from
  north. **Each claim takes the free lane whose nearest unmarked Guardian is farthest**, north and south
  before north-east on a tie (its path leaves the pile 55° off north's), then the nearer (`beaconDrags`'
  lane, `yogg.beaconspot`): 64486 stacks per caster (`SPELL_ATTR3_DOT_STACKING_RULE`), so marks dragged to
  one latched side healed each other, up to 112.5k/s each. West and south-west were rejected (53 yd walks
  round Yogg), east (2028.3, −25.6) sat 11.5 yd from the ranged spot, south-east (2010.2, −50.7) 20.2 from
  south; closer 27 yd spots let three stacked heals reach the tank's own Guardians.
  - **Claims** (`beaconDrags`): bot tanks while another living tank isn't dragging, then covered non-heal
    paladins and Death Knights (below), hunters with Deterrence ready, bare paladins and DKs, cooling
    hunters, feral druids, then whoever is over 30 yd from the melee spot and not staged
    (`…_BEACON_AWAY_YD`: on a Sanity Well trip, one was staged and claimed 48 yd from its mark), by GUID,
    taunt off cooldown, **never a bot an unmarked Guardian is
    hitting, or whose pet or summon one is** — those would follow it out. Army of the Dead's ghouls (a human's;
    [bots hold it](#phase-3-cooldowns-and-casts)) took up to 9-14 Guardians
    off the tanks; at the next mark they reached their dragging Death Knight's lane, took the mark back within
    4-7 s, and its heal spread to a median 6 (0-12) Guardians over 11 such drags. A tank holding only marked
    Guardians is free, so counting living tanks alone let both drag: the pile and each fresh Guardian
    went untaunted ~11 s, one Guardian killed 6 raiders, and all 8 such drags had a tank dead within 25 s
    of the release, against 38 of 120 drags by one tank or none with no death in the 20 s before. It
    attacks only once standing, since `Attack`'s facing turn ends a walk; it releases on the heal aura or
    3 s after the mark ends. A claimed Guardian isn't holdable, so guardian control leaves it, and the
    gaze node leaves a dragger's tick free. **A bot tank not dragging drops a claimed one it still
    targets** for its nearest own Guardian, else Yogg in reach, else no target
    (`YoggSaronTankLeavesDraggedMark`, `yogg.tankhold` `leave mark`): the mark stays the target of the
    tank whose pile it was marked on, and three bears kept Maul, Mangle and Faerie Fire on dragged
    marks and pulled each back before the heal (window 78).
  - **The fullest mark goes to the best-covered dragger** (`YoggSaronDragPairs`, native test): marks, highest
    health first, each take the claiming dragger ranked tank, covered hunter whose staged lane lies within
    36 yd of the mark (`…_BEACON_SHOT_FIT_YD`), covered paladin, other covered, covered hunter farther, bare, bare
    hunter farther; ties keep the order. Covered is a physical button ready or running (`ReadyTankDefensive`,
    which counts Avenging Wrath's lock on Divine Protection) or a hunter's Deterrence ready or up. A full
    mark swings for 30-75k; draggers dead before the heal at 70%+ marks, before the first tank death (1812 claims):
    covered DKs 23 of 76, paladins 1 of 19, hunters 0 of 17, bare 19 of 34; at 40-70% 7 of 122, 2 of 40, 0 of 37;
    under 40% 6 of 1350. Ranked alike, a covered DK had the 70%+ mark while a covered paladin or
    hunter took a lower one in 57 of 73 cases. `yogg.dragcover` (`<cover> <mark health>`) at each claim.
  - **A paladin that may drag keeps Avenging Wrath** in phase 3 without Thorim while Divine Protection is
    ready within 30 s (`yogg-saron dragger wrath hold`): on a 40%+ mark a paladin with it free died 5 of
    66 times, cooling or locked 17 of 44 (windows 63-65), the 30 s marker locking 13 of those, some
    pressed at the taunt.
- **A taunt that didn't take hands the mark on** (`tauntMs`, `missed`): its 3 s aura from the dragger is not
  on the mark 0.3 s after it (`…_BEACON_TAUNT_BOUNCE_MS`; the class taunts roll spell hit, so a dps at the
  melee cap misses about one in ten), or the victim is not the dragger 1.5 s after
  (`…_BEACON_TAUNT_CHECK_MS`; Distracting Shot flies 40 yd/s, all land by 1 s, so only this reads it), and the
  claim goes to the next bot with a taunt ready, rather than sitting out an 8 s cooldown after a `MISS`.
  Not under a Drain Life already running when the taunt landed, nor 1 s past its end (`hiddenMs`,
  `…_BEACON_TAUNT_LAND_MS`): the Guardian's `UpdateAI` returns while casting, before `UpdateVictim`, and
  switches 0.1-0.2 s after the channel ends, so a verdict on the tick a kick cut it handed a held mark to a
  second dragger. A channel started later doesn't hide the switch. **The taunt sent, the dragger walks its lane
  at once**: waiting for the switch let positioning walk it to the melee spot (a booked 3 s) in 200 of 1512 taunts,
  135 of them into a Drain Life, so the 3 s taunt ran out in the pile. Out of taunt reach it walks to its lane's
  stage spot, then the melee spot (`reach`). Death Grip is impossible (immunity set
  −286: GRIP, PULL_TOWARDS, ROOT, SNARE).
- **Draggers are pre-staged, by the user's choice** (`YoggSaronTickBeacon`, `yogg-saron beacon stage`,
  `ACTION_RAID + 3.5`). 5 s before the next beacon is due (off the last first mark) the claim's rules and
  order pick `RAID_MODE(1, 3)` stagers, lanes north / south / north-east in order, the first hunter of three taking
  north-east (24 yd from the ranged spot, the others 48-50); the claim gives a stager its lane while free. Stagers
  walk round the body, through a gaze ([`stage`](#64163-lunatic-gaze-is-an-aura-not-a-channel)), over any booked
  walk, and hold, no swing (`reach melee` would walk them
  back to Yogg), until the first mark, or drop 8 s past due. Spots 20 yd along each lane's `PATHFIND_NORMAL`
  straight line from the melee spot, floor by navprobe with Z unchanged: north (1990.94, −4.40, 325.104),
  south (1996.06, −42.75, 324.889), north-east (2009.52, −6.19, 326.989); hunters wait at the drag spot.
  A 30 yd taunt still reaches the pile, and the walk after it drops from ~39 to ~19 yd.
- **Healed Guardians get a cooldown first.** A healed Guardian climbs ~9% a second and hits a non-tank for
  25-36k a few seconds after the heal. One still marked or carrying 64486 / 64468 at 40% or more
  (`…_BEACON_DANGER_HEALTH_PCT`, ~17k a hit) on a dragger or a non-tank: the victim presses
  `NextPhysicalDefensive` (`ACTION_EMERGENCY + 6`, `yogg.dragdef`), a dragging tank nothing
  [held for the end](#the-tanks-saves-are-kept-for-the-end). A healer or paladin gives Pain Suppression,
  Guardian Spirit or Hand of Sacrifice to one without a button of its own, draggers first, humans included, one
  per victim per 8 s (`ACTION_EMERGENCY + 5`, `yogg.dragext`); without Thorim only to a
  [dragger before its heal](#the-tanks-saves-are-kept-for-the-end). A paladin
  dragging, returning or under a healed Guardian itself gives none (`yogg-saron dragger sacrifice hold`): two
  dragging paladins gave each other Hand of Sacrifice and died together, both marks back to the pile, and 2 of 3
  dragging or returning class casters died (window 66). Divine Shield and Ice
  Block are blocked on such a victim (`yogg-saron beacon immunity hold`): an immune victim sheds aggro onto
  somebody else at full power
  ([RML](../../engine/raid-mechanics-lessons.md#crowd-control-and-threat-on-adds)). After the release the
  dragger walks back to its `YoggSaronPhaseThreeSpot` until a tank has it or 8 s pass (`return`), since the
  tank is ~39 yd away and a taunt reaches 30, and guardian control takes it back first (below). For a tank
  that is its pile spot, else its 5 yd leash pulls it back every tick.
  - **A tank holding the pile is covered too**: its own button the moment 2+ Guardians on it carry a 64486
    / 64468 application another Guardian cast (`YoggSaronPileHealedOn`, `…_BEACON_PILE_RESET_GUARDIANS`, at
    any health, by the user's choice, since a failed drag takes the pile from the floor to 50-77% in 6 s),
    an external under 50%. A human tank is called on the same pile, and also at 3+ Guardians under 50% (the
    swap line) unless [held](#the-tanks-saves-are-kept-for-the-end), since he has no class trigger. A returned
    mark carries only its own copy, so only a heal reaching the pile counts. A 60% line spent Divine Protection
    (2 min, beacons 45 s apart) on a mild first beacon and left none for a failed drag.
  - `ReadyTankDefensive` counts the Avenging Wrath marker (61987, 30 s) as a lock on Divine Protection like
    Forbearance, since the immunity script refuses both (`spell_pal_immunities`). Tanks give no external here,
    and `hand of sacrifice on party` is blocked
    for tanks in phase 3 (`yogg-saron tank sacrifice hold`): it moved 30% of a dps's damage onto a tank
    under the pile.
- **Hunters drag**, the Stars method, from their claim's drag spot, 32 yd from the nearer pile (north, south) or 28
  (north-east), inside Distracting Shot's 35 yd (6 s taunt, 8 s cooldown, no Guardian immunity), or 2 yd short of
  its range toward the Guardian, walking on once the shot flew; the mark stops ~3.5 yd short of the
  hunter. From spots 26 yd off the piles 27 of 56 arrived north and south marks healed the pile's edge, against 14 of
  790 paladins and DKs dragged to the drag spots. Shot with ≤5.5 s of the mark left, so it covers the heal (0.1-0.6 s
  past the mark; the taunt lands 0.5-0.8 s in), and from outside it (below). It must be late: 20736 is effect
  63, a fixed threat for 6 s, where Taunt, Hand of Reckoning and Dark Command are effect 114, which
  `Spell::EffectTaunt` matches to the top threat for good. No damage on it before then (the multiplier; Feign
  Death, which drops the pull, and Deterrence, whose pacify blocks the shot, blocked by `yogg-saron beacon
  hunter hold`). **Once its shot
  holds the mark within the mark's melee reach + 10 yd (`…_BEACON_DETERRENCE_LEAD`, ~0.8 s of its run),
  the hunter faces it and presses Deterrence** (`yogg-saron beacon defensive`, `yogg.dragdef`
  `deterrence`), then stands: 5 s of 100% parry, which needs the attacker in front, and deflected Drain
  Life, past the heal. During a gaze it keeps the mark within 80° and Yogg 100°+ off where a heading allows
  (north and south: pile ~32° from Yogg; north-east ~17°, none), else faces the mark: a gaze tick is 5.7k, a
  swing 15-40k. The pacify only sets `UNIT_FLAG_PACIFIED`, so the taunt holds. The mark runs ~12 yd/s and
  swings from ~10 yd, its melee reach on a hunter: a flat 10 yd gate raced that first swing, and one
  full-power swing (24k) killed a hunter from 85% when a Drain Life hid the switch until 14 yd. Without
  Deterrence the mark killed 9 of 22 hunters before the heal, 0.3-3.5 s after their shot, each death sending
  it back to the pile for the heal, so **a hunter whose Deterrence is cooling at the mark drags after those
  with it** (`YoggSaronBeaconDraggerOrder`, bears still last): 9 of 27 shots went out cooling, 3 of them
  died. **One with it ready drags before a bare paladin or DK, by the user's choice**: on 40%+ marks bare
  paladin and DK draggers died before the heal in 16 of 45 drags, hunters 0 of 16 at 40-70% and 0 of 7 at
  70%+ with Deterrence ready (windows 64-65); window 66 had a free ready hunter at 68 of 78 bare paladin
  and DK claims. Feign Death if it is still on the hunter 1 s into the heal with the taunt gone (`shot` /
  `feign`). A human tank taunting a mark off a hunter before the heal leaves it in the pile.
- **A hunter shoots only where the mark's heal misses the pile** (`YoggSaronBeaconHunterStand`,
  `yogg.beaconshot`): on its lane spot (`spot`), or 26 yd (`…_BEACON_SHOT_CLEAR_RADIUS`: the 20 yd heal, and the
  mark stops 3-6 yd short of it) from every unmarked Guardian under 90%, which a heal can raise (`clear`), or
  standing at its shot's range with the lane beyond (`lane`: waiting there for `late`, 25 of 58 failed), else
  once the mark's run out to it (1 s + 12 yd/s) takes all the time left (`late`). Too late for its lane, as on a
  claim handed on by a miss or a dead dragger (48-50 yd from the ranged station to the north or south spot), it
  steps to the nearest clear point in the shot's range, ties toward its lane, and stands wherever it is clear
  once the shot holds. Shooting at 5 s wherever it stood, at its station or walking past the piles, left the mark
  in them: under 18 yd from an unmarked one 25 of 61 shots' heals reached 3+ others, farther off 7 of 101 (windows
  88 and 90).
- **The tank takes a healed Guardian off a paladin, DK or druid dragger first**
  (`YoggSaronLooseGuardianTier`): tier 0 one still on its dragger within 8 s of the release, 1 the rest, 2
  one under its hunter's Distracting Shot, which goes back by itself; then highest health, then nearest
  (`yogg.tankhold` `return taunt` / `return defense`): a full or healed one hits a non-tank for 30-75k, a
  Weakened one for ~2k. Only a tank's taunt frees an effect 114 dragger, and sorted by health alone
  fresh spawns near the pile won: paladin and DK draggers waited ~8 s for a tank against ~2 s for hunters, and
  draggers died to their healed Guardian. Rebirth has no encounter hook in phase 3.
- **Tried for three windows and backed out: a return waiting for a spare taunt** (the user's Q22 (b)). With
  returns always first, spawns waking −1 to +6 s from a return taunt killed within 12 s in 17% of cases, the
  rest in 3.3%, and the other tank's class taunt was cooling at 75-83% of those returns (windows 109-110).
  Returning a mark only while another tank had its class taunt ready (or by a paladin's Righteous Defense
  keeping Hand of Reckoning), else after up to 8 s, cut that 17% to 6% (windows 118-120), but 5% of the
  waiting draggers died, draggers killed within 12 s of their release passed 3% in C, then A, and kills fell
  45, 41, 36 (109-110: 41, 49).
- **A feral druid drags last, in a bear form, by the user's choice** (the shift costs a GCD and mana, and
  its dps is gone while it drags): after the hunters, a bot druid neither heal nor ranged, in a bear form or
  with the mana for one (`YoggSaronBearReady`: the bot's spell check skips cost). Staged, dragging or
  returning (`YoggSaronBeaconBearHeld`), it drops its form and casts Dire Bear Form, else Bear Form
  (`yogg-saron beacon bear form`, `ACTION_RAID + 4.5`): neither casts while shapeshifted. `cat form` /
  `caster form` are blocked meanwhile (`yogg-saron beacon bear hold`); the cat strategy shifts it back
  after. Growl (6795) needs the form and has no GCD; until the shift is in it fails and holds the drag.
  `IsTank` reads the strategy, so its Guardian stays loose, tier 0.

**A leftover tentacle a mark's heal reaches dies first**, or Empowering Shadows heals it back (2M into one
Corruptor over three beacons). `YoggSaronBeaconHealReaches`: within 20 yd + 5 yd slack + its size of a drag
spot. Without Thorim, phase 3 ranged rank such a Corruptor or Constrictor tier 0 (`beaconHealFirst`;
~7 s for a 745k Corruptor, inside the first 45 s) where their station reaches it, and the pets take it
first unless it is [spent](#crush-is-a-5-cone-that-tracks-its-victim).

### Phase 3 cooldowns and casts

- **Deafening Roar is covered by an Aura Mastery chain** (25-man, fewer than 4 Keepers: 30 s in, then every
  60 s, 2.3 s cast, 4 s silence within 50 yd; uncovered it silences ~20 and halves healing). 64364 reaches
  only raiders carrying the presser's own Concentration Aura
  (`spell_pal_aura_mastery_immune::CheckAreaTarget`), and each paladin's aura applies separately
  (`Aura::CanStackWith`). `YoggSaronTickRoar` latches `roarExpected` and the cast start;
  `YoggSaronRoarPaladin` picks the bot paladin with Aura Mastery ready by the roar, not dragging (a dragger
  only if nobody else can: from a drag spot its 40 yd reach covers almost nobody), its own Concentration up,
  then GUID, so the paladins alternate. It switches to Concentration 10 s ahead (`ACTION_RAID + 1`, other
  auras blocked by `yogg-saron roar aura hold`) and presses during the cast (`ACTION_EMERGENCY + 8`, one per
  roar, others after 500 ms, cast directly past `yogg-saron roar aura mastery hold`, which keeps the class
  nodes off Aura Mastery meanwhile). **The presser keeps Concentration while its Aura Mastery runs, and nobody
  else switches once the roar is claimed**: the press's own cooldown passed the hold to the next paladin, and a ret
  put its usual aura back 0.5-1.2 s into the cast, ending 64364 for everybody (49 of 280 roars silenced 12+, windows
  88 and 90). Both read the paladin's own Concentration by its application
  (`HasAura(19746, guid)`), since read by name an effectless copy is invisible
  ([pitfalls](../../engine/pitfalls.md#detection-that-never-fires)), and the immunity checks the application
  too, so an effectless copy still covers the raid. The roar's start is re-dated only forward: each paladin
  back-dates it off Yogg's cast bar a few ms apart, and an earlier start wrapped `getMSTimeDiff`, re-keyed
  the claim, and spent a second paladin on roar 1.
- **No non-tank spell on a Guardian the threat gate refuses** (`YoggSaronHeldTargetCastMultiplier`, kicks
  exempt): the "on attacker" DoTs skip the resolver, and a held fresh Guardian DoTed by warlocks one-shot
  both with the tanks 56+ yd away.
- **The bot tank skips a Guardian already carrying another tank's taunt, or its own** not yet turned, as
  under Drain Life (`SPELL_AURA_MOD_TAUNT`), or both tanks taunt the same fresh one together; a chain
  ([below](#the-tanks-in-phase-3)) is the exception.
- **Area spells need three units worth hitting, by the user's choice** (`YoggSaronPhase3AreaMultiplier`).
  `AoeTrigger` counts any attacker within 8 yd of the target, distance minus the unit's size, so Yogg counts
  from 38 yd, and a lone Guardian got Seed of Corruption and Volley that hit each target for less than a
  single-target spell. Held: blizzard, flamestrike, blast wave, dragon's breath, cone of cold, hurricane,
  typhoon, volley, mind sear, rain of fire, both seed of corruption actions, fan of knives, swipe (cat),
  death and decay, blood boil, cleave, fire nova, magma totem; each needs `…_PHASE_3_AREA_MIN_WORTH` (Yogg,
  leftover tentacles, Guardians over the floor a tank holds; with Thorim over 10%, marked ones too) within
  8 yd of its target, Mind Sear not counting its own, and no Guardian there failing the threat gate
  (`yogg.p3area` `few` / `fresh` / `allowed`). Divine Storm, Whirlwind, Chain Lightning, Blade Flurry,
  Sweeping Strikes, Multi-Shot and Howling Blast hit the main target in full and skip the count. Starfall has
  no main target: each second it hits 2 random enemies within 30 yd of the caster (`spell_dru_starfall_dummy`).
- **No non-tank area reaches a Guardian the threat gate refuses** (same multiplier, before the count; every
  `HitsNeighbours` action, the list above, and a periodic trigger hitting an area of enemies, Starfall's, not
  Arcane Missiles'). A hit wakes a fresh one from its 4 s spawn stasis onto the hitter ([below](#the-tanks-in-phase-3)), and its swing
  one-shots a non-tank: windows 107-108 had 34 and 29 such, killing 22 and 14 (Starfall 11, a Felguard's
  Cleave 8, Thunderstorm 7, Seed of Corruption 3, other pets and melee procs the rest). Pets are not held.
  Reach: the largest effect radius, the periodic trigger's included, else 8 yd, plus the Guardian's 4; round
  the caster for `TARGET_SRC_CASTER`, `TARGET_DEST_CASTER` and cones, else the target. A lasting area
  (persistent area aura or periodic trigger) also holds while that reach touches the spawn ring (38-48 yd
  from Yogg, `…_GUARDIAN_SPAWN_MIN_RANGE`), since one spawns every 10 s: Starfall from the ranged spot (39 yd
  out) never casts in phase 3, Bladestorm from the melee spot (18.5 yd) still does. Starfall loses little:
  83% of its phase 3 stars hit Guardians, ~5 a pull Yogg (`yogg.p3reach`; `--phase3` `stasis releases`).
- **Drain Life is kicked on purpose.** The interrupt node's casters include Immortal Guardians channelling
  64159/64160 in phase 3; immunity set −286 has SILENCE but not INTERRUPT, so Strangulate, Silencing Shot
  and Arcane Torrent are dropped for them, and Avenger's Shield is off the list because it picks its own
  target. `interruptClaims` holds a cast for one kicker for 1.5 s, which took cuts inside 1.5 s from half to
  all. Spell Lock is on the list (the felhunter's spell, cast by the bot, so cooldown and range are the
  bot's), and trigger and action ask `YoggSaronInterruptReady` (cooldown, power, stance, range), which
  `CanCastSpell` doesn't ([casting](../../engine/action-selection.md#casting)).
  - **A bot mid-cast runs no kick node**
    ([pitfalls](../../engine/pitfalls.md#a-bot-mid-cast-cannot-be-moved-at-all)), so **as the last resort
    only, by the user's choice**, `YoggSaronNudgeDrainLifeKicker` (the tick, one scan per 200 ms per
    instance) stops one bot's cast: a channel 1.5 s in with no claim, no free bot with a kick ready in range,
    none finishing its cast within 1 s; never a healer; shortest kick cooldown first, then the longest cast
    left; one per channel (`yogg.kicknudge`).
  - **Marks' channels go first**: a channelling Guardian doesn't move, so it keeps a hunter's mark in the
    pile. Casters marked or dragged lead the list and skip the nudge's 1.5 s wait. **Kicks are saved for
    them, by the user's choice**: from the first mark until no mark or drag is left, `markKickers` holds
    `…_MARK_KICKERS` (2) bots not dragging or staging with a kick ready within 2 s, longest reach first
    (Counterspell / Spell Lock 30 yd reach the pile and the north-east lane from the ranged station, Wind
    Shear 25), then shorter cooldown, non-healer, GUID; they kick only marks then and the nudge skips them
    for others (`yogg.markkick` `reserve` / `kick`).
  - **Kicks run on cooldown, not reaction**: a ready bot kicks a median 140 ms in, so each saves only the
    ticks its channel has left (1/s, the first at 1 s), and the casters list Drain Life **most time left
    first, none under 1 s left** (`…_KICK_MIN_LEFT_MS`; the slot offset stays for Dark Volley). **Only once
    the channel is CASTING** (`YoggSaronDrainLifeKickable`): a kick in its first update does nothing
    ([why](../../engine/raid-mechanics-lessons.md#reading-a-boss-script)), and a sixth of all kicks were.
  - **Kicks are at capacity**: a kicker ready, alive and in range all through a full channel with no kick
    inside it is rare (1-9 a pull).
- **Mortal Strike halves both heals** (aura 118, −50%; only the strongest cut counts in
  `SpellHealingBonusTaken`). **So `yogg-saron mortal strike`** (`ACTION_RAID − 0.5`, by the user's choice,
  Wound Poison declined): a warrior with it ready and the rage
  ([`CanCastSpell` ignores rage](../../engine/action-selection.md#casting)) strikes a
  Guardian in melee reach with no cut, threat allowed, outside a gaze — one carrying the heal first, then one
  channelling, lowest health first, then any under 85% (`low`: it drains every 10.5-14.5 s, mostly inside the
  10 s cut). Never Yogg, which otherwise takes every strike. `yogg.mortalstrike` (`hot` / `drain` / `low`)
  and `yogg.healcut` (`hot a/b drain c/d`: Guardians under a cut out of those healing, sampled once a second
  raid-wide).
- **A warlock gets its demon back in phase 3** (`yogg-saron warlock pet`, `ACTION_RAID − 0.5`): pets are
  summoned only out of combat, so a warlock back from a phase 2 death had no felhunter and no Spell Lock.
  With no live pet it casts Fel Domination if it has it (5.5 s off a 10 s summon), then the summon its `nc` pet strategy names
  (`YoggSaronWarlockSummon`).
- **A pet summoned in combat comes without autocast**, and warlocks and hunters turn it on only out of
  combat (frost mages and unholy DKs in combat too): window 67's 24 imps and felhunters summoned in phase 3
  cast no Firebolt or Shadow Bite, revived hunter pets 0-4 attacks a minute against 12-37 for pre-pull ones.
  `yogg-saron pet autocast` (`ACTION_RAID + 2`) runs the shared `toggle pet spell` while the bot's pet has a
  damaging autocastable spell off, never a taunt, retrying a pet every 10 s (`yogg.petautocast`: the spell
  off, `on`, or `none` with no live pet). `--pets`: each pet's own casts on enemies, and on Yogg, to 12% by
  summon time.
- **`yogg-saron phase 3 lust`** (`ACTION_RAID + 2`) **casts once Yogg is under 12%, by the user's
  choice** (`YoggSaronPhase3UnderBurnLine`, the ranged burn's line), so its 40 s land with every ranged on
  Yogg and the healers hasted past the crossing wipes' median first tank death (+31 s); a pull that never
  crosses gets none. Cast at +4-31 s, once 80% of the raid stood at its station, it ran out ~80 s before
  the crossing, with the ranged on tentacles and Guardians. Against that early cast (60 pulls each, windows
  75 and 78) it lands −0.2 to +1.6 s from the crossing on every living bot and Yogg falls 0.20%/s after 12%
  in kills (0.17), so 9 of 26 pulls crossing after +150 s killed (0 of 11) and kills rose 19 → 25, though
  the median crossing slipped from +138 to +151 s. Not while Sated or Exhausted, nor with Heroism or
  Bloodlust already up (`yogg.lust`, `yogg.lustready` `burn`). The stock path (`ShamanBoostTrigger`, the
  burst hold) wants a boss target: Yogg alone at phase 3's start, then 40-54 s in or never once shamans
  turn to the adds, so `UlduarBurstWindowMultiplier`'s Yogg branch holds lust the whole fight and the node
  owns it, casting by `CastSpell` under its own name.
  The same branch lets phase 2 burst go only while the bot's `current target` is the Brain: one spent on a
  tentacle or illusion add is down for the next portal. `--brain`'s `phase 2 burst` counts casts below and
  on the platform.
- **Phase 3 burst goes on the adds.** The branch opens every burst cooldown in phase 3, but the shared
  gate holds them off a non-boss target (`BurstOnBossOnly`), and ranged spend the phase on Guardians and
  leftover tentacles: no ranged bot cast one in three phase 3s, not even under Heroism. `burstAdds`
  (`BurstWindowStrategy.cpp`) releases that gate for DPS bots on Immortal Guardians and the platform tentacles;
  phase 2 stays held by the branch. `--phase3`: `burst cooldowns` (casts and the gate's veto rows by role).
- **Army of the Dead is held in phase 3** (`yogg-saron phase 3 army hold`). The first goes out in phase 2, so
  a Death Knight's second landed +108-121 s into phase 3 in 9 of 11 pulls; its ghouls held up to 7-12
  Guardians for 40 s and dropped them together within 14 s of beacon 3's heal. The tanks went from 0-6
  Guardians to 10-16 within 10 s, and 5 of the 11 lost their first tank within 25 s of a drop. In one pull
  both tanks, holding nothing meanwhile, walked off (a drag stage, a Sanity Well) and a fresh Guardian
  killed a healer untaunted.

### The tanks' saves are kept for the end

**By the user's choice, without Thorim the bot tanks' long buttons and the raid's saves wait until Yogg is under
13%** (`YoggSaronTankSaves`; `YoggSaronSaveTurn`, native test). Buttons: Survival Instincts, Frenzied
Regeneration, Shield Wall, Last Stand, Divine Protection, Icebound Fortitude; saves: Pain Suppression, Guardian
Spirit, Hand of Sacrifice. Pressed whenever a class rule saw somebody low, 158 buttons and 152 saves (83 of them on
draggers and other non-tanks) went before 13% in 59 pulls, and from there a tank with 2+ Guardians at 70%+ on it had
one running 28% of that time. Tanks die from 50-100% inside 2.5 s, so no low-health rule is in time.

- **Held** (`yogg-saron tank button hold`, `yogg-saron raid save hold`) except on a pile a failed drag healed (the
  tank's own at once, a save under 50%, [above](#shadow-beacon)) and on a tank under 25% with a Guardian in reach,
  where class rules are free and it gets an own button and a save, each unless one of that kind runs
  (`ACTION_EMERGENCY + 5.5` / `+ 5.25`). A human tank is never called for a button a bot's would hold.
- **Tried for one window: 13%'s chain also for a tank in danger before 13%** (2+ Guardians at 70%+ within 8 yd, pile
  weight 45+). Seconds in danger under a save rose from 29 to 76%, but no tank was kept by it: with nobody dead at
  phase 3's start 4 of 54 pulls lost their first tank before 13% (7 of 84 without it), while 18 of 31 first tank
  deaths from 12% fell with nothing running and a save spent that way, the median at +31 s (+36 and +47 s in the
  two windows before).
- **A dragger before its heal gets a save at any health of Yogg's, by the user's choice**, one at a time
  (`YoggSaronDraggerSaveOpen`): a bot from its claim to its release, a human with a mark on him (a tank only with no
  unmarked Guardian too, or he is holding the pile). The raid save hold lets a class save through whose target is
  one, and the drag node covers the bare on a 40%+ mark. Of 34 saves draggers got before their heal in 48 pulls
  without the hold, class rules gave 20, all to covered DKs and paladins, and 5 went on top of a running one.
- **From 13% a tank with 2+ Guardians at 70%+ within 8 yd has one running at a time**: its own, pressed as the last
  one ends, then the raid's, cast 1.5 s ahead, or once an own ready button stays unpressed 2 s. A human tank is
  called for his own. Class rules may press a tank's there while none runs; the saves stay the chain's.
- **The tick elects one caster per tank**, a tank under 25% first, then the heavier pile: a bot, no tank, free before
  mid-cast, then in the saves' order, able to pay, in `IsWithinCombatRange` and sight; a paladin at 60%+, not
  staged, dragging, returning or under a healed Guardian, as Hand of Sacrifice moves up to its full health (it runs
  a median 8.9 s of 12; 9 of 74 casters died inside 14 s). Elected 2 s without casting, it is passed over for 3 s.
- **Under 10% mana a priest or paladin casts nothing that leaves less than its save's cost** (`yogg-saron save mana
  hold`): 19 of 67 priests were under 10% 180 s into the phase.

`yogg.saveturn` (on the tank: need `line` / `healed` / `low` / `none`, then `own` / `covered` / `nobody` or
the save and its caster), `yogg.tanksave`, `yogg.raidsave`. `--saves`.

### A protected raider takes the piles

**Hand of Protection, then Challenging Shout or Challenging Roar, by the user's choice**
(`YoggSaronAreaTaunt`; `YoggSaronShoutTurn`, native test). A taunted creature keeps an immune victim
(`ThreatManager`), so for the 6 s of the shout (1161, 5209) every swing of the pile lands on a protection of 10 s
(10278). Neither cast is stopped by the protection's pacify; Deafening Roar's silence stops both. After it the
Guardians skip the immune raider and go back to the top of their threat, the tank.

- **When**: a tank under 25% with 500 pile weight (10 a Guardian, 18 more for each stack), or under 13% of Yogg 600
  with 4 s or less of a long button or save left. Guardians loose near the spot count as a pile. From 450 the pair
  is picked and the taunter walks to `…_AREA_TAUNT_SPOT`: 82% of the piles' weight stands within the shout's 14 yd
  there, 65% from where the warriors were. Neither is cast while a beacon's mark is up or dragged: the shout would
  take the mark off its dragger and heal the pile.
- **Who**: a bot warrior or druid, no tank or healer, with the shout ready and free of Forbearance, the druid with
  Enrage ready too; a bot paladin with the protection ready, in 30 yd and sight, a tank or healer last. It leaves
  [Squeeze](#squeeze-breaks-on-immunity) alone meanwhile. One 4 s late is passed over. Without a pair nothing
  changes; ready paladins at the first such moment were three in 9 of 50 pulls, two in 31, one in 9, none in 1.
- **Order**: protection once the taunter is within 15 yd of the spot, never during Deafening Roar's cast, then the
  shout. A druid is a bear with 15 rage first: under the protection `CanCastSpell` refuses him bear form and Enrage.
  A second pair's protection goes out 1.5 s before the first shout ends. A bot's protection is dropped with its shout.
- **Meanwhile** bot tanks don't taunt or hit those Guardians and hold their area skills (`yogg-saron area taunt
  hold`), dealers' threat is measured against the tank they go back to, and the tank counts as covered for the saves
  above. The heals below read victims, so they expect no hit.
- **Replay** (50 pulls): a first in 46, a second in 41, each keeping 19 hits and 133k off a tank; the first a median
  21 s before the first tank death. Waiting out the marks costs none of them. Tanks walking 30-40 yd off meanwhile
  would add 3-5 s of walk-in; not built.

`yogg.areaduty` (on the taunter: `stage` / `cover` and the paladin, `shout`, `run`, `none`), `yogg.areacover`,
`yogg.areataunt` (`start` and the Guardians it took, `end`). `--survival`.

### Heals ahead of the Guardians' hits

The shared [predictive tank healing](../README.md#predictive-tank-healing-raidpredictivehealingh), fed by
`Jobs/YoggSaronPredict.cpp`, on the platform through phase 3 for every tank there; `yogg-saron spike heal
action` and `yogg-saron heal ahead action` at `ACTION_CRITICAL_HEAL + 14` and `+ 13`, over the class heals,
under every walk and save.

- **Only Guardians at 50% health or more count**, by the user's wish: their hits follow it (98.5% of them stay
  under 29k at 90%+, 18.6k at 50-59%, 9.7k at 20-29%, 3.1k under 10%), and each of 65 tank deaths had one at
  50%+ on the tank. In a replay of the 60 pulls below, counting all of them outlived 33 of 38 such deaths for
  20 casts a minute off the raid, from 50% 35 for 16, from 75% 32 for 12.
- **Two healers ahead**, since both tanks hold a pile: paladin, shaman, druid, priest (`AheadRank`); one with
  two or three healers on the platform, none with one. In the replay two outlived 35, one 31, spikes alone 18.
- **The floor is 40%**: 20 and 30% outlived 31, 50% 33 for 21 casts a minute.
- **Swings after the next count nothing**: each comes every ~2.45 s, longer than any heal's cast.
- An Insane raider neither heals nor is healed here: charmed, it would hold a healer's place or be a target no
  heal can land on.
- Under 10% mana neither row casts what leaves less than the healer's save costs. A paladin due its Beacon
  casts it first; with its Beacon on the tank it heals the lowest hurt raider instead. Whoever isn't a tank and
  is critical gets one healer's heal while no tank is about to die.

### The tanks in phase 3

**A bot tank holds the pile**: with both tanks bots, Guardians stayed on a tank until the beacon with no
hits on ranged or healers. The ceiling there: Yogg lost 2.5% a minute, ~13 minutes for his last 30%.

**The bot tank has to hit the Guardians, not only taunt them.** `FindTankTargetSmartStrategy` ranks by not
attacking the tank, then nearest by `GetDistance`, which takes off Yogg's 20 yd combat reach: he always
reads nearest and never attacks anyone, so a bot tank held Yogg all phase and each taunt wore off with
nothing behind it. So in phase 3 `yogg-saron guardian control` (`ACTION_RAID + 3`), in order:

0. Takes or sheds the pile in a tank swap (below).
1. Taunts the nearest loose Guardian (not Weakened, victim not a tank) a lighter pile does not take (below).
   Failing Hand of Reckoning, a paladin casts Righteous Defense on that Guardian's victim: 40 yd to the ally,
   and its dummy effect (`SpellEffects.cpp`) casts 31790, range 50,000 yd, triggered on up to 3 of the ally's
   attackers, so it reaches one still walking in.
2. Walks the 5 yd leash to its pile spot, round the body.
3. `Attack`s, of the Guardians on itself or on no tank, the one its lead (`YoggSaronTankThreatLead`, over the
   highest non-tank, pets included) is thinnest on, in melee reach before merely near its spot, leaving its
   current one only past `ULDUAR_YOGG_SARON_TANK_THREAT_SWITCH_LEAD` (1.5). While every one in reach and its
   current one lead past 1.5, it takes the one letting it face most of its pile (below, `pile attack`). With
   none and its target on the other tank, it attacks Yogg, in reach from both spots, rather than walk into the
   other pile (`yogg`).

**A bot tank faces its pile**: a player hit from outside its front 180° gets no dodge, parry or block
(`Unit::RollMeleeOutcomeAgainst`). Facing only its target, a bot tank had its live (not Weakened) Guardians
behind it 38% of their time on it (45% in gazes), where each landed 0.32-0.35 hits a second against
0.17-0.19 from the front, 3.9-4.5k damage a second against 2.0-2.1k (six pulls, to the first tank death). So
`yogg-saron tank pile facing` (`ACTION_RAID + 2.75`) turns a still tank, outside a gaze, to the heading
that puts more of the live Guardians swinging at it inside ±80°, its target kept inside ±40° (`set
facing` turns at ±45°): `YoggSaronPile`, native test; `yogg.pileface` (covered before, after). Replayed
on those pulls, that target limit covers 73% out of gazes, any target 87%, any heading 89%.

`yogg-saron dps target guard multiplier` zeroes `TankAssist` for tanks in phase 3 while a Guardian that can
still be held lives within 70 yd, or the picker hands Yogg straight back; 70 yd covers the Guardian spawn
ring, 38-48 yd from Yogg, from the melee spot. `yogg.tankhold`: `taunt` /
`defense` / `leash` / `attack` / `pile attack` / `yogg`.

`yogg-saron guardian control` is **not** gated on Thorim, or on hard mode. Hard mode means *fewer* Keepers,
so demanding both asked for exactly the case where Thorim is least likely to be there — and Guardians parked
on a tank beat Guardians loose among the casters even where none of them can die.

**Two piles, by the user's choice.** One shared pile sat on whoever led threat (Consecration kept it there):
in the 30 s before the first tank death the holder carried a median 5.3 Guardians to the other tank's 2.5 and
fell from 75-95% to dead in 2-3 s, and a swap moves only the taker's taunts' worth (Righteous Defense up to 3
and a taunt, every other class one). Each tank holds its own pile at `ULDUAR_YOGG_SARON_PHASE_3_PILE_SPOTS`,
7.5 yd north and south of the melee spot toward portal spots 9 and 8, 15 yd apart: outside each other's
Consecration and Swipe, both in the healers' reach (`YoggSaronPileSpot`: its place among the group's tanks in
group order, the dead counted so a death moves nobody; `yogg.pilespot`).

**A loose Guardian goes to the lighter pile** (`YoggSaronLighterPile`, a tie to the lower guid): the
other leaves it while that tank is at 50%+, on the platform, not staged for a drag, dragging, returning or
shedding, not stunned, charmed or silenced, with its taunt or Righteous Defense off cooldown, until the
Guardian is within 15 yd of its non-tank victim (`…_PILE_SHARE_LAST_YD`); past that, it takes one the lighter
tank never taunted (a human with the lighter pile has that job). A staged tank always reads lighter (the dragger
order skips a tank any Guardian is on) and never taunts (its stage node outranks guardian control). Chain, swap
and shed taunts never wait, nor does a drag return, already on its dragger.

**A pile is weighed by damage, not head count** (`YoggSaronPileWeight`, `YoggSaronPile::Weight`, native test):
each Guardian not Weakened counts 1 plus 1.8 per Empowered stack (65294, health / 10, cap 9), so a full one
weighs 17.2 and one at 30% 6.4. A tank's deaths per 2.5 s by the weight on it (178 pulls): under 40 0.1%, 40-50
0.5%, 50-80 2.5%, 80-100 7%, over 100 21%. Shared by head count (30 pulls), the first tank to die had held more
Guardians
in its last 10 s in 13 of 27 pulls but more weight in 21; every first tank death came 0.5-17 s after a beacon
heal, and 62 of the 84 Guardians at 70%+ on it then were fresh ones or returned marks it had taken. `--phase3`
`pile split`: each tank's median distance to its spot, the first tank death, mean Guardians and weight on each
to it, the weight in its last 10 s, first takes by the lighter pile by weight, then by count (lighter, tied,
heavier).

**Taunts alone cannot balance the piles.** The tank with a second taunt (a paladin's Righteous Defense, a
warrior's Taunt reset by Vigilance) takes whatever comes loose while the other tank's single 8 s taunt
cools, so it held the heavier mean weight in 30 of 30 pulls (median 1.5×). Before the first tank death it
took 292 loose Guardians onto the heavier pile, 247 of them with every taunt of the lighter tank cooling;
the blood DK or bear did so 58 times (24). That tank taunted once per ~11 s, a third of them on the other
tank's Guardians (swaps, chains). Demand is not only spawns: of 326 Guardians leaving a tank for a raider,
~120 followed a beacon dragger's taunt, the rest raider threat (ranged ~115, healers 33, melee ~50).
Waiting out the lighter tank's cooldown cannot help: a loose Guardian runs ~12 yd/s and reaches the 15 yd
ring within 1-3 s, which would have moved 9 of the 214 cooling takes off a raider. `--phase3` `every take`: every
switch onto a tank of a Guardian on no tank (a raider, a pet or none) by the lighter pile, tied and heavier,
then per tank its heavier takes and how many came with the lighter tank's taunt cooling (`PILE_SHARE_KITS`,
the taunts `YoggSaronTankTauntReady` reads).

**The ranged hit the heavier pile first, by the user's choice** (`YoggSaronPile::HitsFirst`, native test):
without Thorim a phase 3 ranged bot picks its next Guardian from the heaviest pile by `YoggSaronPileWeight`,
lowest health within it, still held outright and only to the 30% floor, so Yogg loses nothing. With Thorim
lowest-first stays: Titanic Storm kills each one reaching Weakened. It raised the heavier pile's share of
ranged Guardian damage from 66% (lowest-first) to 72.5% (30 pulls each) and **evened nothing**: weight ratio
1.5× both times, the paladin or warrior heavier in 29 of 30. The gap is head count, 3.4 Guardians against 1.8
to the first tank death, and without Thorim none dies: even at the floor (6.4 each) 3.4 weigh 21.8 against
the lighter pile's mean 18.2. Nor does evenness decide the pull: kills had less even piles than wipes.
`yogg.p3pile`: each new pick, `heavier` where the order moved it off the lowest one, else `lowest`.
`--phase3` `ranged by pile`: ranged damage into Guardians to the first tank death by the side of the pile each
step's target sat on (heavier, tied, lighter, alone, off a pile), and the picks.

**The swap stays for a tank under 50%.** When the holder drops under 50% (`…_TANK_SWAP_PCT`) with 3+
Guardians and a heavier pile than the other tank's, a tank at 70%+ not dragging takes the pile
(`YoggSaronTankSwapHolder`): Righteous Defense on the holder, then a taunt on its highest Guardian, before the
loose loop. **A Guardian on a raider goes first, by the user's choice**: while the holder is over 35%
(`…_TANK_SWAP_DEFER_PCT`) the taker taunts one hitting a non-tank player, never a drag return or a Distracting
Shot hold, before it takes (`yogg.swapdefer`: holder and health), since a full-power Guardian one-shots a
healer and a holder at 35-50% usually outlives the taunt's cooldown. The swap starts on its first take that
lands (`ClaimYoggSaronTankSwap`), so the holder never sheds while the taker's taunt cools. For 8 s
(`…_TANK_SWAP_MS`, one cooldown) the holder sheds: consecration, hammer of the righteous, avenger's shield,
hand of reckoning and righteous defense blocked (`yogg-saron tank swap hold`), loose loop skipped; Holy
Shield and Shield of Righteousness stay. It ends early on the holder's death or the
taker under 50%. **A shedding holder back at 70%+ still taunts a Guardian on a raider** (the deferral's set,
`yogg.tankhold` `shed taunt` / `shed defense`): the take spends the taker's taunt, so a spawn arriving mid-shed
met none; in 46 of 67 sheds before a tank death (30 pulls) the healed holder had one in reach with a taunt
ready, and those Guardians then killed 26 raiders inside 12 s of the swap, 13 of them healers.
A tank under 50% also leaves loose Guardians to a tank at 70%+ (`YoggSaronTankLowHold`), or
a soulstoned tank taunts straight back in and dies again. It buys what it moves a fresh bar and the holder its
cooldown. `yogg.tankswap` (`take`), `yogg.tankshed`, `yogg.tankhold`
`swap defense` / `swap taunt`.

**The control owns every phase 3 taunt** (`yogg-saron phase 3 taunt hold`: `Family::Taunt` on bot tanks; the
control's casts, swap and drag included, go through `PlayerbotAI::CastSpell`, which no rule sees). Left to `lose
aggro`, the class nodes spent 26 taunts in four phase 3s on rooted tentacles (9), on Guardians the other tank held (14,
Righteous Defense on that tank taking up to three outside the swap rule) or on the caster's own (3), none on a loose
one, each costing the 8 s cooldown the next spawn needed. `--phase3`: `tank taunts by aim` (`tentacle` / `own` /
`another tank` / `loose`), `class taunts held`.

**A warrior tank keeps Vigilance on the other tank in phase 3** (`yogg-saron vigilance`, `ACTION_RAID + 2.5`,
`yogg.vigilance`): every hit on its target resets Taunt (50725), and the generic picker puts it on the highest-gear
dps, whom Guardians rarely swing at. Taunt and Growl are 30 yd single-target taunts with nothing longer behind them,
so design B's prot warrior and bear had every taunt cooling at 25-50% of Guardian swings on non-tanks before the
first tank death (A 21-36% on Dark Command, Hand of Reckoning and Righteous Defense), and fresh Guardians sat on a
raider a median 1.1-2.7 s (A 0.3-1.8). It takes the tank within 30 yd with the most attackers, never one carrying
another warrior's, and so draws 10% of that tank's threat (59665, 15% glyphed). `--phase3`: each bot tank's `every
taunt it has cooling`, `no bot tank with a taunt ready` (Vigilance resets counted; a death knight's kit includes
Death Grip, which the control never casts).

**A fresh Guardian leaves stasis on zero threat**: at 4 s or its first hit, `DoZoneInCombat` adds every player at 0
and the first in the map's player list becomes its victim (`--phase3` `first victim`: one fixed melee at +4.0 s), so
the first heal anywhere takes it.

**Hunters do not Misdirect fresh Guardians onto a tank**: tried for one window, two hunters' 30 s cooldowns and
34 yd reach shot 43 of 105 spawns, only 10 inside the 4 s stasis (median +8 s); misdirected Guardians sat on a raider
as often as the rest (21 of 41 against 26 of 51) and killed 4 raiders.

**A taunt from the pile runs out before the Guardian arrives.** They spawn 41-63 yd from the melee spot
and walk ~11 yd/s, so a stasis-end taunt's 3 s leaves them 15-27 yd short. The taunt only matched the top
threat, ~0 on a fresh one, so at the fade any raider in its melee range above 110% of the taunter's threat
takes it (`ThreatManager::ReselectVictim`) and the ready first swing one-shots him: three melee at
+7.0-7.1 s in one window. So the other bot tank **chains**: it taunts a Guardian whose holder's own taunt
has 1 s or less left (`…_TAUNT_CHAIN_LEAD_MS`) while it is still outside the holder's melee range and the
bot no farther from it than the holder + 5 yd (`YoggSaronTauntFadesShort`, in the trigger and the loose
loop, `yogg.tankhold` `chain taunt`); the latest taunt wins (`ThreatManager::TauntUpdate`). Taunt only:
Righteous Defense on the holder takes its pile. Never a beacon dragger: its drag needs that taunt.
`--phase3`: `taunts run out short of the tank`.

**Lay on Hands is kept for the tanks, by the user's choice**: pulls spent all four on dps in phase 1 and had
none for phase 3, where tank deaths ended them. Blocked (`yogg-saron lay on hands hold`): `lay on hands on
party` all fight, `lay on hands` for non-tanks all fight and for tanks before phase 3. In phase 3
`yogg-saron tank lay on hands` (`ACTION_EMERGENCY + 4`, under the beacon pair) casts it directly on the
lowest tank under 20% within 40 yd, humans and itself included, one paladin per tank per 3 s
(`yogg.tankloh`). Watch phase 1 Shadow Nova deaths for the cost. **A tank keeps Avenging Wrath in phase 3**
while Divine Protection is ready within 30 s (`yogg-saron tank wrath hold`), since its marker locks it.

**Open risk.** Whether one bot tank keeps pace with a Guardian every 10 s alone is untested, since that kill
had a human second tank.

## Squeeze breaks on immunity

Removing the Squeeze aura (64125 / 64126) kills the Constrictor Tentacle and drops the passenger, so
`yogg-saron squeeze escape` at `ACTION_RAID + 1` has a grabbed mage cast Ice Block and a paladin cast Divine
Shield. Hunter Feign Death and rogue Vanish are deliberately not used — neither removes a periodic damage
aura.

**A Constrictor holding somebody outranks the Crusher** (`YoggSaronConstrictorHolding`: its vehicle seat is
in use). 99k health dies in about 2 s under the ranged, where ranking it under the Crusher left raiders
squeezed for 11-23 s. So melee take one only within 7 yd edge to edge
(`ULDUAR_YOGG_SARON_CONSTRICTOR_MELEE_WALK`, the `dps target` fallback too): a farther one arrived as it died,
leaving its Corruptor. `--phase2` splits each grab's busy melee into hit / walked / stayed.

**A paladin can do it for somebody else with Hand of Protection**, which covers the other eight classes.
10278 grants `SPELL_AURA_SCHOOL_IMMUNITY` over school mask 1 and carries
`SPELL_ATTR1_IMMUNITY_PURGES_EFFECT`, so `HandleAuraModSchoolImmunity` strips every non-positive physical
aura the immunity would cover; Squeeze is physical, not passive and lacks `SPELL_ATTR0_NO_IMMUNITIES`, so
`CanDispelAura` passes and the tentacle dies on removal. `yogg-saron squeeze rescue` at `ACTION_RAID + 6`
takes the lowest-health victim inside the spell's own **30 yd**, never itself (a held
paladin bubbles instead, and Hand of Protection can't be cast from inside the grip), skips one carrying
Forbearance (25771, matched by id), and claims that victim for `ULDUAR_YOGG_SARON_SQUEEZE_CLAIM_MS` so three
paladins do not spend three cooldowns on one tentacle. Squeeze costs no Sanity —
`spell_yogg_saron_sanity_reduce` has no case for it — so this is damage and healer load only (~0.5M a pull).

**The main tank is rescued like anyone else.** He rides a vehicle and holds nothing while he is held, so the
threat wipe costs less than the grip; Forbearance locking out his own Divine Shield and Lay on Hands for two
minutes is the accepted price.

The class `hand of protection on party` could not serve this, since `PartyMemberToProtect` only returns a
non-tank under 30% health and a squeezed bot is near full, and it would spend the cooldown the rescue
needs: `yogg-saron hand of protection reserve` blocks it while the encounter is active
([classes/paladin.md](../../classes/paladin.md#traps)).

## Test runs

Scenario `uld-yogg` ([raid test runs](../../systems/raid-test-runs.md)): Sara
starts by herself once a player is within 90 yd (3D), so the raid drops 12 yd
west of the chamber doors, 114 yd out (1866, −24, 334.2), and the start moves
it inside them to (1896, −25, 332.3) on the navprobed floor, 84 yd from her.
The Faceless Horror trash is despawned. Keepers: Freya only (user,
2026-11-21), written as instance data before the first pull, so every kill
counts as the hard mode chosen. Freeing Thorim too was declined, since more
than one Keeper is not that hard mode, so no Immortal Guardian ever dies.

**Done** (the user, 2026-12-06: "good enough") on round 70 (window 121,
`2cc158057`): clean 12/12/12 of 20 per roster design, kills 15/14/16, median 3
deaths; A and B short of the user's rule of 8 of 10 kills per design on one
build, whatever the deaths. Only 25-man ran. B's damage on Yogg is its
roster's: pets, DoTs and splash 12-13k/s against A's 20-22k (no beast mastery
hunter, no cat).

**Tanks dead within 4 s** (`--ahead --window`, the 60 pulls of `2cc158057`,
`a6f55f9cc` and `9aed8c1b4`): in 28 of them, 18 of those killed, a tank fell from
60% health or more to dead in phase 3 with 70% of the raid up. 38 deaths, a
median 5 hits in 2.8 s for 83k, a pull's first at a median +180 s. A cast heal
for the tank was under way at 37% of the Guardians' hits. Healers had 63% mana at
+60 s and 53% at +120 s, the raid lost 0.44 a minute before the first tank death.
46 of the 60 were won. The heals timed to the Guardians' swings answer this and
are judged against it.

**The goal is a win with no Keeper** (the user, 2026-12-24): Sanity then never comes back and nothing stands in for a
Keeper's passive, so no rule here may need one. `--survival --window` over the same 60 pulls, before the sideways
walks, early turns, places beside Yogg and area taunts that serve it: 142 skull hits walking and 41 standing a pull;
phase 3 open at +418 s with a median Sanity of 88, the lowest raider's 40; gaze hits a raider and gaze 0.87 melee,
1.18 ranged, 0.99 hunters, 0.75 tanks, 0.12 healers; 0.03 insane with Freya's wells; the first tank death at +181 s, in 33;
Yogg at 12% at +148 s, dead 44 s later.

**What still wipes it** (window 120, ranked by deaths):

1. The end, from the first tank death: a race lost after 12% or a late
   crossing. No bug found; early tank collapses at +67-84 s into phase 3.
2. Before phase 3: Shadow Nova on the melee stack, and the odd phase 1 wipe to
   Dark Volley.
3. Phase 3 before the first tank death, raiders a fresh Guardian kills among
   them.
4. Drain Life, Death Ray, Lunatic Gaze, Curse of Doom, Sara's Blessing,
   Deafening Roar: a few each.

**Held in some roster designs only:** a rogue's nova Feint (not in A), a bot
tank leaving a held phase 1 Guardian, drag lanes and hunter drags.

**Open leads**, unasked: marks whose heal fails (both of A's wipes in window
119 had a beacon-3 mark on a tank at the heal); a tank dragging beacon 1; a
tank under Sara's Fervor running with its Guardians; paladin and death knight
drag taunts as late as a hunter's shot; handed-on marks taunted from the pile;
a Crusher's cone on the melee stack at wave 1; a nova gap gated on health;
reprisal holds resuming under 70%; pet splash on stasis Guardians; a fresh
spawn finding both taunts spent on returns; the 11/13 yd Crusher avoid circle,
sized for its 8 yd reach before core `2026_11_06_01` (4.5 since, swing 7.33),
keeps melee ~3.7 yd farther out than needed.

**Tried and dropped:** a tank or the pets holding a leftover Crusher (Crush
~20k every 0.6-1.8 s); a fourth brain-room wave (worse); a longer portal
spread lead and the farthest cluster first in Icecrown (simulated); a 10 s
nova gap in the handover (a quarter of its kills are DoTs inside it). The user
declined phase 3 ranged on the lowest Crusher only and a ranged-first brain
team.

## What it costs

Per-raid cost shapes, measurement method and the settled cross-raid negatives are in
[raid-mechanics-lessons](../../engine/raid-mechanics-lessons.md#what-a-strategy-costs-per-raid), which also
holds the open walk-latch growth in `YoggSaronBodyDetourAction`. The encounter gate opens only while Yogg
is `IN_PROGRESS`, so no Yogg trigger runs between pulls.

**Baseline** (`uldtoc-before`, `19_yogg-saron_rc3_121147`, 7 full pulls, 3 cut short): Yogg's rows took
87 s, 5.5% of `UpdateAI`: triggers 43.7 s, actions 27.6 s, multipliers 16.1 s. Largest: the set dps
priority action 9.9 s (18.6 µs a call), `yogg-saron tick` 9.7 s (15.2 µs), the phase 1 spacing action 7.0 s
(250 µs, nearly all the shared `FindNearestPositionClearOfHazards` sweep), the Sanity trigger 3.5 s (its
200 yd Sanity Well sweep is the pass's first read of that slot).

**In:** the instance-script lookup for Sara, Yogg and the Brain, the target-exclusion gate, the phase-first
reorders, and the entry-first Immortal Guardian list. Their DB premises hold in the core's base SQL: Sara
is the only one of the three with a spawn, and data type 12 (`BOSS_YOGGSARON`) is not reused, `UlduarData`
starting at 14. **Unverified live**: they passed the syntax check, pblint and codestyle only; the shadow
comparison (old sweep against new lookup for the three creatures and the Guardian list, old exclusion set
against new) and `pmon` before and after were never run. Not done: skipping the whole exclusion gather on
an empty candidate list, since other strategies' exclusion hooks were not checked for side effects.

- **Resolver**: `ResolveTarget` and `SpreadTarget` ask `IsAllowedTargetOnce`, which keeps each candidate's
  answer in `BrainApproach` (one `ResolveTarget` call), keyed on the ms too: the nova gap, brain hold and
  staleness windows read the clock. The current target no longer pays a second line-of-sight ray. The
  `"dps target"` fallback keeps the plain call: that read runs the exclusion hooks.
- **Phase**: `YoggSaronPhase` is answered once per trigger pass, kept in `YoggSaronPassReads` beside the
  slot reads it is built from, so it can't outlive them.
- **Portal plan**: up to six phase 2 triggers a pass ask `YoggSaronPortalPlan`, each a 100 yd portal
  search; it is answered once per pass and ms, `{intent, spot}`, handing the spot back only on the team.
  Only the encounter tick writes the wave and slots, and a repeat at the same ms writes the same spread
  fields. The portal spot hold multiplier, outside a pass, still asks live per movement action.
- **Kick targets**: in phase 3 `YoggSaronInterruptCastersAround` takes all three caster entries from one
  40 yd sweep, read entry by entry, which keeps the old order; the phase check runs first, still once.

These four were proven against the old bodies with the
[equivalence harness](../../engine/raid-mechanics-lessons.md#measuring-a-cost), 0 mismatches; the reds (the
ms left out of either key, the phase cached outside passes, the merged Immortal hits taken in visit order)
were caught. Nothing was timed.

**Open**, each behaviour-neutral and independent, ranked by counted work since nothing was timed:

- **Answer once per trigger pass what triggers ask twice.** `YoggSaronPhase3PositioningTrigger` builds a
  `YoggSaronSanityTrigger` and calls it, so the Sanity body and its walk latch run twice a pass in phase 3:
  memo the node's answer. `YoggSaronRoomStateOf` sweeps the room for tentacles and
  `YoggSaronBrainRoomApproachable` sweeps it again: split the door test out.
- **Cache the three illusion door guids per instance.** `YoggSaronNearestDoor` is cached only inside a
  trigger pass; outside one (resolver, room state) it is up to three 200 yd game-object sweeps per
  `YoggSaronBrainRoomApproachable` call. Store each guid in `YoggSaronEncounterState` on the first sweep that
  finds it, then resolve by guid with the sweep's own test, the same `|dx| + |dy| < 200` rule and the same
  sweep fallback as `YoggSaronFindNearestCreature`; never cache a miss. Premise: one spawn each of
  194635-194637 on map 603 — true in the core's base SQL, not checked against the live world DB.
- **Small ones.** Objects built every tick to read a constant or call a helper: `FollowMasterStrategy`,
  `TankFaceStrategy` / `TankAssistStrategy` and `TooCloseToPlayerWithDebuffTrigger` in the triggers (every
  bot in phase 2), the strategies again in the actions, and a `YoggSaronTrigger` per Constrictor or Corruptor
  candidate in the resolver; use the name, a member or a free function. `YoggSaronCanInterrupt` builds a
  vector to test emptiness, for every bot every tick. Loop-invariant work: `YoggSaronHandoverState` +
  `YoggSaronBotTankAlive` (a group walk) per parked Guardian in `ElectYoggSaronPhase1Focus`,
  `YoggSaronGuardianDiedWithin` per member, `YoggSaronCrusherStunHolds` per leftover × crusher. `"rti"` read
  several times in `YoggSaronIllusionRoomTrigger::IsActive`; `std::string` temporaries in `YoggSaronKickRank`
  and `YoggSaronInterruptSpellsFor`.

**Looked at and left alone:**

- A timed or per-tick phase cache outside triggers: an action can move the phase mid-tick, and the
  instance-script lookup makes it pointless anyway.
- Gating the exclusion sweep on boss state: Guardians spawn from clouds before the pull
  (`boss_yoggsaron_cloud::UpdateAI`). The Dark Volley trigger and the nova reads sit in the definition, so
  the gate already holds them until `IN_PROGRESS`, and a Guardian spawned before it gets no answer from
  them.
- A cheap test (Freya's keeper, the bot's need) in front of the Sanity trigger's Sanity Well read: it moves
  the pass's first read of that slot.
- One `StampYoggSaronNovaGates` sweep per instance tick instead of one per bot: each bot's 69 yd sweep is
  anchored on itself, so the stamped set changes.
- `"find target" yogg-saron` in the sanity retreat, and the `"nearest npcs"` semantics beyond the Guardian
  list: the value's own filters are part of the answer.
- Holding the `YoggSaronStateOf` pointer across a pass (a mutex per call): entries can be erased, and the
  gain is a few microseconds.
- Trigger `checkInterval` throttling: it changes reaction time.

## Reading a trace

`tools/botobs/bosses/yogg_saron.py` (views per `--help`) also names any key missing from the whole trace: a
key declared in source and absent from every trace of its own boss means the recorder is dropping it, not
that the thing never happened. Two hazards go to the timeline only because nothing can sweep for either:
the body's knockback circle, and each Crusher's wedge carrying facing, arc and range so it can be tested by
hand.

**`yogg.` probe keys** by topic:

| Topic | Keys (values) |
|---|---|
| Phase and pull | `phase`, `engaged` (`engaged` / `idle`), `handover` (`clearing` a tank / `away` / `lead` / `holding` / `clear`), `leftover` (`spaced` / `chain` / `lower`), `rebirthform` (form left), `tankrez` (`cast` / `failed` and the body, then the form back) |
| Phase 1 | `p1dodge`, `p1station` (`door` / `band` / `stack`), `p1leash` (`door` / `returning` / `held`), `p1pull` (`pull` / `held`), `p1focus` (above), `p1taunt` (`counts` / `beyond`: whether the fetched Guardian's death would still count for Sara), `p1leave` (the left Guardian's health), `cloudreach`, `novaraid`, `novadef`, `novaext`, `sachold` (victim), `humancall` |
| Platform hazards | `knockback` (`inside` / `clear`), `crush` (incl. `reach`), `deathray`, `castcut` (spell), `rayportal` (`clear` / `side` / `dash` / `held`), `raydetour` / `raymelee` / `rayspell` / `rayheal` (`held` / `clear`), `levelwalk`, `detour` (`around` / `spot`), `stunned` (`engage` / `clear`), `petguard` (`pulled` / `held` / `clear` / `leftover` / `yogg` / `spent`), `judgement`, `powerbreak` (`none` / `walk` / `hit` / `out`, then the Crusher), `walk` (node and branch), `walkstep` |
| Portals and Sanity | `wave`, `portal` (`notteam` / `waiting` / `spreading` / `holding` / `late` / `clicking`), `portalslot`, `brainteam`, `benched`, `portalcancel`, `brainlink` (`none` / `closing` / `clear`), `sanity` (`low` / `topping` / `refill` / `idle`: the walk's reason, not a level), `squeeze` |
| Brain level | `room`, `roomstate` (`walkingin` / `fighting` / `doorshut` / `tobrain` / `atbrain` / `reprisal` / `staged`), `tentacle`, `spread` (`free` / `shared` / `kept`), `share` (group name / `orphan` / `first` / `spare` (Stormwind, none left for it) / `free` (Chamber) / `helper` / `done` / `joined` / `staged` / `lifted` / `linked`), `reprisal`, `reprisalwait` (`coming` / `none`), `reprisalheal` (spell), `regroup` (`range` / `sight`), `skull`, `skullturn` (`angled` / `free`), `skullwalk` (above), `brainspot`, `brainhold` (`open` / `dots` / `hold` / `finish` / `clear`), `charge`, `dash` (`used` / `cooldown`), `nitro` (`used` / `cooldown` / `station`), `exit`, `exitcancel` |
| Phase 3 | `station` (`walking` / `shifted` / `parked` / `released` / `unreachable`), `gaze` and `earlyturn` (above), `areaduty`, `areacover` and `areataunt` (above), `tankhold` (`taunt` / `chain taunt` / `defense` / `leash` / `attack` / `pile attack` / `yogg` / `leave mark` / `leave shout` / `return taunt` / `return defense` / `swap taunt` / `swap defense` / `shed taunt` / `shed defense`), `pilespot` (`north` / `south`), `pileface` (covered before, after), `tankswap`, `swapdefer` (holder and health), `tankshed`, `saveturn` (above), `tanksave` (need, spell), `raidsave` (need, save, tank), `tankloh`, `vigilance` (tank), `beacondrag` (`claim` / `reach` / `taunt` / `missed` / `hold` / `shot` / `feign` / `release` / `return`), `beaconspot`, `beaconshot` (`spot` / `clear` / `lane` / `late`), `beaconstage` (`pick` / `walk` / `ready` / `stuck` / `timeout`), `beaconbear`, `dragcover` (`tank` / `covered` / `bare`, mark health), `dragdef`, `dragext`, `roar` (`preswitch` / `noconc` / `claimed` / `press`), `p3area` (`few` / `fresh` / `allowed`), `p3reach` (action, `fresh` + Guardian / `spawn`), `p3dot` (spell), `p3pile` (`heavier` / `lowest`, Guardian), `ahead` and `spike` (heals [ahead of the Guardians' hits](#heals-ahead-of-the-guardians-hits): what they were cast on and how they ended), `burn` (`guardians` / `burn`), `meleeburn` (`yogg`: a healed Guardian left / `free`), `kicknudge`, `markkick`, `mortalstrike`, `healcut`, `warlockpet`, `petautocast` (spell / `on` / `none`), `lust`, `lustready` (`burn`), `healerengine` |

**Do not add a Sanity level probe.** 63050 is already in the aura stream, with 63752 low-sanity and 63120
Insane beside it, as are Grim Reprisal 64039 and Lunatic Gaze 64168 in `dmg`. A removal row carries no stack
count, so skip `r:1` rows when taking a minimum or every bot reads as Insane.

**What the reader infers, because no row records it:**

- A portal taken shows only as the bot's own Illusion Room cast (63988): the portal is never sampled. A
  click on a spent portal leaves only its 51347 cast; `--portals` counts those per wave, with the entries
  over 2 s after the open. One plan rebuild's `yogg.portalslot` rows can straddle a millisecond, so it
  reads rows within 50 ms as one plan; split, they named bots on their own spot as off the plan.
- `--cycles` gives an entry over 2 s late the first cause that fits: its `yogg.portalslot` changed at the open,
  Malady in the 8 s before it, a `held` `yogg.rayportal`, else walking. Its damage seconds are snapshots with
  the Brain targeted, melee inside a swing, ranged inside 45 yd of the room's middle.
- `--cycles`' `melee left up` reads each melee's Sanity 20 s before the portals, about when the bench is
  decided; `--brain`'s `healer on foot` is the share of the time a held mate stood within heal distance, and
  `flee below` the flee moves within 1.5 s of a facing walk. `--room` counts blessings cast in the first 60 s:
  a paladin still blessing then leaves the classes after it without one.
- `--phase2`'s `Brain Link below` counts 63803 rows on a raider under z 300 by its last snapshot, rows
  within 200 ms as one tick.
- Leaving a portal spot leaves no row either: `--portals` reads it off `yogg.portal` turning from `holding`
  before the open and names the walks accepted in between, counts body detour walks under `holding`,
  and lists bots the open's rebuild sent from within 8 yd of their spot to a farther one, by a snapshot up to
  0.3 s old (a Constrictor's Lunge at the open reads as a near bot moved).
- `--phases`' handover block: `front line stepped back to the middle` counts tanks and melee with an
  accepted `yogg-saron phase 1 spacing action` move ending within 6.5 yd of the middle, beside the healers'
  `yogg.p1dodge` reasons, from Yogg's first sample to the Brain's; `the nova after Sara's` pairs the 65719
  cast within 1.5 s before Yogg's first sample with the next, and gives the melee's bars off the next's
  65209 rows (`hp` is before the hit), the melee dead within 0.3 s of it (the cast lands ~70 ms after the
  damage) and healers' effective healing on melee between; `novas on the melee` splits hits and deaths into Sara's
  own nova (to +1 s), the window and after the ring.
- `--rez`'s bear tank line counts the seconds from the ring with a body within 28.5 yd, no Guardian or Crusher on the
  bear and no Crusher within 11 yd, up to its Rebirth; sight, movement and mana are not in it, so it is a ceiling.
- Induce Madness leaves no damage or aura row, so the Insane aura is its only record and `SANITY_COSTS`
  leaves it out.
- A heal row carries no room: `--brain`'s `heals in a hold` places the healer and the held bot by their
  `yogg.room` spans and counts only heals on a room mate. Nor does sight show: its `passed over` counts heal
  casts in a hold that went past a lower held mate within heal distance, mostly one out of sight.
  `yogg.regroup` is derived, written only when its value changes, so `regroup walks` counts bots per reason.
  `before the healer` groups `yogg.room` entries into one room within 45 s as a visit and counts visits
  whose first healer came in over 5 s after its first bot, and damage dealers under 40% there before it.
- `--crush`'s Death Ray hits name the cast-time spell running in the 1.5 s before (`cut` once
  `yogg.castcut` cut it, since a cut cast still logs its full cast time), or `grabbed`: a bot in a
  Constrictor's grab rides its seat, `CanMove` is false, and neither the cut nor the dodge acts on it. A
  channel logs no cast time, so it is read off a still bot's snapshot cast column by name
  (`DEATH_RAY_CHANNELS`), since that column also holds Auto Shot, a wand, a queued Heroic Strike and an
  instant in flight. A late dodge is the last walk out, so `walked in by` is the last walk no dodge issued in
  the 4 s before, with its end's distance from the ray then; `by cause` tallies the hits and deaths, `walks
  held for a ray` the `yogg.ray*` holds.
- The trace has no DmgClass, so a ranged bot's melee hits on a Crusher are matched by name
  (`MELEE_CLASS_NAMES`), and `--brain`'s `melee at the Brain` reads a swing's reach off the 3D distance
  against the Brain's reach of 27.
- The exit walk uses its portal at `INTERACTION_DISTANCE`, the 5 yd that also counts as arrived, so a clean
  exit often leaves no `yogg.walk` row; `--brain` reads it off the snapshots instead. `caught by it` gives
  each charmed bot's seconds under Bladestorm / Killing Spree since the decision and its distance then from
  the nearest clean exit, or the cast a bot that never decided was still in. `melee exits from the Brain`
  gives per wave, tightest first, the seconds of Induce Madness (wave note + 60 s) left at each melee
  decision in the brain room, which is that bot's lead, and at its first sample above z 300; waves phase 3
  cut short are left out.
- A Guardian's spawn is a Simple Teleport (64195) within 3 s of its first sample, else that sample; every
  Guardian casts it again at the wipe.
- A Weakened Guardian's 1 HP reads 0%, so presence is a fresh row, not health; Thorim's casts never reach
  the recorder, so a Guardian leaving at 10% or less counts as the Storm's kill. `--facing` counts as
  live, as the tank code does, only those sampled at 10% or more (not Weakened), on a tank within 12 yd,
  and sides each landed hit by the snapshot before it.
- A removal row counts as evidence of a buff's holder, since a buff put up before the pull shows only when
  it comes off.
- A failed taunt never reaches a cast row, so taunts are read as attempts off the action rows — the failures
  are the ones that cost phase 1.
- A taunt's fade has no row: `--phase3`'s `taunts run out short of the tank` puts it 3 s after the cast row,
  counts those with the Guardian over 10 yd from its taunter 0.3 s before, and the non-tank it swung at within
  2 s.
- A Guardian's victims are its snapshots' target column. Up to the first tank death, `--phase3`'s `fresh on
  a raider` sums each one's time on a non-tank player before a tank first held it, and `raiders killed by a
  fresh Guardian` counts deaths to one no tank had held yet. `stasis releases` (all of phase 3) takes a
  Guardian seen from its spawn whose first victim, a non-tank or pet, came inside 3.6 s, names the victim's
  cast within 1.5 s before (one aimed at it first), and counts the raiders it killed before a tank held it;
  `swaps deferred` ties a tank death to a `yogg.swapdefer` naming it within 10 s. `spawns at returns` (up to
  the first tank death) counts raiders killed within 12 s of spawning by Guardians whose stasis ended (spawn +
  4 s) −1 to +6 s from a tank's return taunt (on a Guardian still on a dragger inside its return: 8 s from the
  `yogg.beacondrag` `release`, a held one to 16 s past its `yogg.returnhold` `wait`), against those by the other
  spawns, and draggers a Guardian killed within 12 s of their release. `held returns` times each `wait` to the
  first tank taunt on a Guardian on that dragger, and counts those at the 8 s cap, never taken, and the draggers
  dead first; only the held returns' builds (windows 118-120) wrote `yogg.returnhold`. `taunt takeovers` counts
  Guardians that left a tank for a raider within 6 s of a tank's taunt cast on them, those a non-tank cast at
  since that taunt, and the raiders each set killed −1 to +4 s from the flip. `swap sheds` reads each
  `yogg.tankswap`'s holder for 8 s: a Guardian on a raider, outside a beacon drag (claim to release) and its
  return, within its taunt's 30 yd (or Righteous Defense's 40 to the victim) while it stood at 70%+ with that
  taunt off cooldown, the raiders such Guardians killed from then to 12 s after the swap, and the `shed` notes.
  `melee on Yogg` bands melee samples on Yogg from 15 s in by distance from the melee spot: within the 15 yd
  station, to the tanks' 30 yd taunts, beyond.
- `--phase3`'s `dragged by` takes `yogg.beacondrag` claims within 6 s as one mark's and counts raiders,
  tanks aside, dead from the first claim until each claim's release or `missed`, at most 15 s; `every
  tank dragging` totals the marks every living tank claimed. `on their pets at the mark` counts unmarked
  Guardians whose snapshot target is a dragger's pet or summon (the trace's owner field), and `a dragger's pets
  held Guardians` the heals those marks spread. `missed taunts` reads each `missed` against the dragger's last
  drag taunt: that mark swinging at the dragger within 1 s means the taunt had taken, and `at a Drain Life's
  end` counts verdicts within 0.2 s of the mark's channel ending. `draggers killed before the heal` reads
  each `taunt` / `shot` note against the first heal within 11 s: its dragger dead by 0.3 s past it, the
  hunters' shots, those whose hunter cast Deterrence before it, those made with it cooling (cast in the
  90 s before the shot), and those whose hunter a Guardian's melee struck between the shot and the press.
  `yogg.dragcover` bins each claim by cover and mark band (under 40, 40-70, 70+) against the first heal
  within 12 s: draggers dead by 0.3 s past it, of claims; `hunter claims` the same for hunters alone.
  `hunters passed` counts bare paladin and DK claims with a bot hunter free and Deterrence uncast for 90 s:
  alive, no claim of its own within 6 s, no Distracting Shot in the 8 s before, no Guardian's fresh row
  (1.5 s) on it or its pet. `failed marks`: each mark whose own heal reached 3+ other Guardians under 90% before
  the first tank death, with its holder, how far behind it stood and the holder's distance from the last
  `yogg.beaconspot` lane spot. `first walk after a drag taunt`: the first walk booked in the 6 s after each `taunt`
  note, the lane's or another node's. `hunter shots by the nearest Guardian under 90%` bands each mark's last Distracting
  Shot by the hunter's distance then to the nearest such unmarked one, with the heals that reached 3+ others.
- `--phase3`'s `pile split` takes each tank's spot from `yogg.pilespot` (else the nearer), and a first take
  is a Guardian's first row on a tank before the first tank death, against the Guardians on each living tank
  just before it.
- `--phase3`'s `Army of the Dead` samples once a second from the cast the Guardians whose snapshot target is
  a ghoul (24207), and the tanks' Guardians at the last such sample and their most over the 10 s after; `held`
  counts the hold's veto rows.
- A step-out that wakes the next Guardian leaves no other trace: the note says only why it moved.
- `yogg.p1dodge` is derived, so `--novas` reads back-line dodges off the moves instead: `dodges landing
  inside the band` counts accepted phase 1 spacing moves by ranged and healers ending inside 20.5 yd, and the
  nova hits on one standing inside it whose last accepted move was such a dodge.
- `--novas`' `rogues in phase 1`: each rogue's phase 1 nova hits and deaths within 1.5 s, those landing
  inside its Feint aura, and its `yogg.novadef` picks.
- `--portals` telling a bot that walked for a portal and lost the race from one whose node never ran is
  the only way the room-tag leak shows.
- The damage split is by each bot's target, so a melee bot on Yogg cleaving the pile reads as all Yogg (38%
  there against 22% in the combat log). `yogg.p3area` is by centre distance, a lower bound: the module takes
  off each unit's size, several yards on an Empowered Guardian.
- Yogg crossing 12% is his first phase 3 snapshot under it. `--burn` (in `--summary`) reads his fall in the
  60 s before and after it up to the first tank death, each tank's first death after it (else its last
  before), the ranged bots' targets and the Guardians' share at 90%+ after. `--burnmelee` splits the melee from it to
  the first tank death after it by a `gaze`, else a beacon's 20 s `heal`, else `rest`: targets, damage by target
  (cleave included), Yogg's fall, the tanks' summed pile weight and damage taken.
- A swing on an immune victim leaves no row, so `--survival` prices an area taunt: the Guardian-seconds on the taunter
  times the pull's hits per Guardian-second on the tanks before the first tank death.
- `--saves` lists every long tank button and save of phase 3 with its target's health, the Guardians at 70%+ on it
  and why (`dragger before its heal`: from its claim to its release or `missed`, at most 15 s; `dragger after its
  heal`: its return; `after a heal`: within 20 s of a beacon heal, failed drag or not), `drags to the
  heal` (claims a heal followed within 12 s: draggers dead by 0.3 s past it, those given a save by then, those
  saves by node or class rule and how many on a running one), each tank's time in danger before 13% and its cover,
  what was cooling at 13%, its cover from 13% over the steps with 2+ Guardians at 70%+ on it (both at any distance),
  and what was ready at each tank death, by untalented cooldowns.

**Three views exist because this fight keeps failing in ways no per-mechanic view sees**: **vetoes** by
multiplier and action, since a zeroed walk with nothing walking in its place is a bot standing still and
nothing else names it; **frozen bots**, the longest a bot held a target and cast nothing; and **launches**,
read off the switch to effect movement near the body and matched to the last walk whose line crossed the
ring rather than the last walk issued, which is usually the dodge out. A Crush kill is attributed to the
facing sample, of those either side of the hit, nearest the dead bot, since the tentacle turns the moment
anybody hits it.
