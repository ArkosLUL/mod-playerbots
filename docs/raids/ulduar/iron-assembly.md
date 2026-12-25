# Assembly of Iron

Killing one member restores the other two to full and hands them Supercharge (61920), so damage
spread across three health bars is thrown away and **focus fire is the encounter**. Each Supercharge
`SpellHit` calls `UpdatePhase()`, so the last one alive reaches `_phase == 3` — and `SetLootMode(0)`
is only undone there, so **all loot comes from whoever dies last**.

**Pets follow the focus too** ([pet sender](../../engine/action-selection.md#multiplier-semantics)).
Uncommanded, two pets sat on Steelbreaker through the whole Molgeim phase, 124 of 958 pet casts on the
wrong member, and Supercharge hands that damage straight back. `CommandPetAttack` runs from the focus
action every tick and **above its early return**, since already being on the right member is the
common case. **Known-open:** `IronAssemblySetDpsPriorityTrigger::IsActive` bails
for tanks, so a *tank's* ghoul is never redirected. Closing it means six wiring sites and no trace
has shown it costing anything, so it is left open on purpose.

Kill order is the only thing `Playerbots.UlduarIronAssemblyHardMode` changes: normally
**Steelbreaker → Molgeim → Brundir**, which takes Fusion Punch off the tank earliest and never lets his
phase 3 kit come up, hard mode **Brundir → Molgeim → Steelbreaker**. Molgeim is
second either way, so Rune of Summoning is unreachable — deliberately, because
`npc_assembly_lightning` no-ops `AttackStart`, `MoveInLineOfSight` and `EnterEvadeMode`: the
Lightning Elementals have no threat table, so taunting and kiting both do nothing and only killing
them works. Guides calling them tauntable are wrong for this core.

Members resolve by entry, never `"find target"` ([threat
list](../../engine/pitfalls.md#things-the-bot-cannot-see)): Brundir wipes his threat table on every
Tendrils landing, so a name lookup goes quietly inert. Targeting is owned for every role, with no
role filter since `IsRanged()` is true for healers; that is safe because the focus is never null
while a member lives. A skull counts only on a living member, or a stale mark would strand the raid.

**Extra dots wait for the last member**: `iron assembly add dot hold` blocks `Family::DebuffOnAttacker`
for non-tanks while two or more live, since every death heals the rest (138 casts a pull, 12% of the
ranged's actions). Splash that comes with a rotation stays, by the user's call.

**Shield of Runes is dispelled** (spellsteal, purge or dispel magic, `ACTION_RAID + 4`): it absorbs
20,000 and pays Molgeim +50% damage for 15 s when drained rather than removed.

**Misdirection and Tricks go to the tank holding the focus**, not the group main tank, wrong for two
of the three members. Misdirection moves only the next three shots, which go on the focus; Tricks
covers 6 s and needs no dump shot.

`_phase` is private and Steelbreaker has no `GetData` override, so empowerment is inferred:
*Steelbreaker alive AND Molgeim dead AND Brundir dead*. It is **not** gated on the config flag — it
is a phase check, and gating it left a raid that reached the state without the option set with no
tank on the empowered boss.

His empowered kit is Fusion Punch (61903/63493, a dispellable Magic DoT on the tank; traced dispels
strip it inside 0.6s), Static Disruption (61911/63495, a random target beyond 10 yd, triggering
61912/63494: a 6 yd blast of 5,000 / 7,000 nature plus a 5 yd +75% nature vulnerability),
Overwhelming Power, and **Electrical Charge (61902), which is +25% damage *and* a heal** —
`Effect_2 = 136`, measured at 9.7% of his 12.05M bar on every phase-3
death without exception. A corpse is worth ~1.17M to him, so the phase is decided by how few the
raid feeds him: traced, the raid takes him to **3.08% with all 25 alive** — only the tank dies, and
only to the guaranteed instakill — then loses 22 people in 20s as the corpses heal him back to full.

**Fusion Punch is a 3 s cast on his victim every 15–20 s, all fight** (35,000 nature + a DoT in
25-man, +25% per Supercharge and per charge): at two charges it hit a full-health DK tank for 67k raw
and the wipe followed, and one charge is enough to kill: 54–56k raw, 44–50k landed, on 41–48k tanks.
Before phase 3 it kills a tank under half health: on 22 Nov two died so in Molgeim's phase, at 42–45%
with Divine Protection or Last Stand ready, each costing a Rebirth phase 3 then lacked. So in any phase
a tank it is aimed at casts `NextMagicDefensive` for the remaining cast time when the punch would leave
it under `RAID_DEFENSIVE_FLOOR_PCT` (25%), reckoned as the top of the roll × his damage-done auras ×
average nature resist × the tank's damage-taken mods, absorbs ignored (`ironassembly.punch`), judged
only in the cast's last 1.5 s (traced tanks always act in it, not always in the last 1 s): before
phase 3 the bar sits at 74–91% health on 43–50k tanks, so a dip healed back by the hit would otherwise
spend a later punch's button. The class nodes spend the same buttons on health alone (IBF, Survival
Instincts or Frenzied Regeneration at 33–57% before phase 3, a warrior's Shield Wall at ~60% 3 s after a
Rebirth), so the swap partner often had none left: **`iron assembly tank defensive hold`** blocks their
`HeldTankDefensiveNames()`, plus Divine Shield and a self Lay on Hands (their Forbearance locks Divine
Protection, a paladin tank's one button, for 2 min), while Steelbreaker lives, as on Hodir. The punch
node casts by id, so it alone spends them. Under 25% the class nodes are the last resort, but only while
a council member has the tank as victim: a risen tank (13–19%) or a swapped-out carrier has nothing on
it, and on 22 Nov rises spent Last Stand, Survival Instincts and a Divine Shield that left three punches
without Divine Protection. `lay on hands on party` stays free and can pick the paladin itself (once,
at a rise), by the user's call: that cast lifted a tank stranded at the Meltdown point to full, and
both punches its Forbearance left without Divine Protection landed safe.

**Healers top that tank up before a punch that would kill it** (`IronAssemblyPredict.cpp`, spike answers of the
[predictive healing](../README.md#predictive-tank-healing-raidpredictivehealingh) alone): the cast is the one hit
in the forecast, at the top of its roll and the least resist, through the tank's auras and absorbs;
skipped when Overwhelming Power takes that tank first. `iron assembly spike heal` sits at `ACTION_RAID + 1.5`,
above the walk to a slot, which would drop the instant, and under the dispel. Measured by replaying 90 pulls at
25 with the button rule judged anew on the smaller pool: item level 213 is a tank's pool x0.87, heals x0.95,
melee x1.03 (measured on the same bots in both gears); 196 is x0.75, x0.88, x1.06 (carried on from there):

| Item level | Tanks dead, without | With | Of those from full health |
|---|---|---|---|
| 226 | 9 | 8 | 8 |
| 213 | 39 | 33 | 31 |
| 196 | 112 | 98 | 89 |

Left out, by the same replay: a heal timed to land after the punch (2 tanks more at 213 and at 196, for 8 more
cast heals a pull), its ticks (1 more at 196; dispelled in a median 0.07 s, 16 landed off 1,257 punches, a raid
with nobody to dispel them not measured) and his swings (1 more at 213, for twice the heals). A tank killed from
full health needs a cut or an absorb, not a heal: 40% off the punch would save 27 of the 31 at 213. Power Word:
Shield covers 14 of them, in 6 with a priest who shields in reach and no Weakened Soul on the tank; the table
counts it as a heal, so those 6 come on top.

**Everything here is nature**, both modes: High Voltage, Fusion Punch, Static Disruption, Meltdown,
Brundir. One hunter holds Aspect of the Wild while the encounter is `IN_PROGRESS` (the boss state,
so a bot running back from the graveyard cannot take the hunter off it), through the shared
`RaidResistAura` (`ironassembly.aura`), with a hold on every one of its own aspect nodes, since the
buff chain runs dragonhawk, hawk, monkey and a veto keeps a node's fallbacks
([veto](../../engine/action-selection.md#the-selection-loop)); traced, High Voltage resists rose
from 13–16% to 24%. Nature Resistance Totem is the same exclusive aura (+130, 30 yd raid aura), so
it only covers what the hunter misses — in phase 3 the far side of the ring, five players for ~95%
of it. A **spare** shaman bot drops it (no air totem, or one another shaman bot also drops; latched
in `ironassembly.totem`), with a hold on its own air nodes and bar button (the multi-cast air button Call of the Elements
drops), ranked already-on-it, then a ring slot holder, then guid, bots only since a human shaman's
totems are its own business, re-dropped where it stops
once 10 yd off. Cast directly, since nothing removes an added `nature resistance` strategy, and by
id, since the class action skips a cast while the bot stands in an older totem's aura, the very
totem this one replaces. In the spread phase the hunter takes slot 0 and the shaman slot 8 (free
only while they are there), so every slot is within 31 yd of one of them. No spare, no totem.

**Every ability is difficulty-mapped through `Unit::CastSpell`**, so each id is a 10/25 pair and
callers test both (`IronAssemblyCommon.h`). Two corrections to the written guides: Lightning
Tendrils is **18 yd** (61886/63485, 3,000 / 5,000 a second), not the 10 of the 61884 dummy; and **Overwhelming Power
(64637/61888) is `DispelType 0`**, not dispellable.

**Overwhelming Power goes to `GetVictim()`**, never a random player, and only raises the carrier's
own damage done (+200%), not damage taken: 8s into phase 3 and every 36s
after, lasting **35s** (25-man 61888; 10-man 64637 recasts at 61s, lasts 60s). Its
`EffectTriggerSpell_2` is Meltdown 61889, **cast by the carrier**: 29,250 nature to its allies within
15 yd centre to centre, plus an **INSTAKILL** on the carrier. So the raid loses whoever is tanking
every cycle and pays ~1.17M for it either way; held in place, both 17 Oct Meltdowns also hit the
other tank, 8 melee for 7.9–11.4k and 16 pets and totems.

**So the pair swaps and the carrier dies alone.** Both ranked tanks share the empowered Steelbreaker
and stand on the same spot, so the swap moves no boss. With **≤ 10 s** of the buff left on a grouped
tank holding him, the other assigned bot tank taunts (`ironassembly.meltdown` `taunt`); once he is off
the carrier, the carrier walks to the **Meltdown point**, anchor + 30 yd @ 315° = (1608.39, 99.81):
46 yd from his spot, 24 off the spread ring, empty in phase 3, navprobe on the floor with a straight
path (`run` → `parked`); a fight on [Molgeim's last rune](#molgeims-last-rune) has its own. A swapped
carrier drops out of the tank ranking, so the next bot tank becomes
the partner. The run claims every tick at `MOVEMENT_FORCED`: after a taunt both threats match, and a
carrier that swings takes him back. That outranks reach only while walking, and the movement guard
keeps reach for a hazard mover like the carrier, so **`iron assembly meltdown carrier hold` zeroes
Reach, ReachHeal and the gap-closers for a `run` or `parked` carrier**. Without it a parked carrier's
`reach melee` tugged it toward him every other tick, a bear's Feral Charge landed one 22 yd back 3 s
before its blast (5 melee dead, him 24% → 83%), and a warrior's Charge cost a walking one 8 yd.
Fallbacks hold where the tank stands: a swap landing with less than walk time + 1 s left (`late`;
dying halfway puts the blast on the ranged ring instead of the melee, and a started walk is latched in
`ironassembly.meltdownrun` so a detour can't stop it), and no second bot tank (`nopartner`; a human
partner never taunts). Running **without** a swap is the trap: it towed Steelbreaker 180 yd, cut melee
uptime to a 16% median and left the raid doing **0.4% of a 12.05M bar in a 30s phase**.
**Known-open:** the `meltdownrun` latch is only read while a tank holds him, so a parked carrier whose
partner dies turns `nopartner` and walks back; traced once, 2.7 s left, blast 22 yd off the point.

**A dead bot tank gets walked to and Rebirthed** (`ironassembly.rez`), since a swap needs two. While
Steelbreaker is alone and fewer than two bot tanks are up and not swapped out (a pending res,
Soulstone or Reincarnation counts), the closest pair of bot tank body and non-tank druid bot in the
hall with Rebirth ready and affordable is latched (`rezdruid`, `reztank`): the druid casts inside 28
yd, else walks straight at the body to 26, and the tank stands up where the druid is. A walk stopped
short is re-issued at once, since `MoveTo` refuses the same goal for `MaxWaitForMove`; the cast
waits out a `MOVEMENT_FORCED` dodge leg and stops any other walk. "Ready" is cooldown and cost, not
`CanCastSpell`, which checks neither cost nor form ([casting](../../engine/action-selection.md#casting));
a released ghost is no body. Cat or
moonkin form drops only for the cast: a `caster form` prerequisite skips a druid under 65% mana
(`MediumHealth`) and trades shifts with the spec's own form on every walk tick. `ACTION_RAID + 7`,
above every heal. It holds while the walk would end within 17 yd of a carrier inside its swap lead,
or the cast would still run within 16 yd of a carrier's last 3 s. The class `rebirth` never walks,
casting only on a body already inside `SpellDistance`: on 22 Nov two tanks died at the Meltdown
point with the druids 43 and 68 yd off, so the third Overwhelming Power had no partner and its blast
killed 5 melee. The budget is the non-tank druids' Rebirths, one each a pull, and a class `rebirth`
on a tank killed before phase 3 spends one.

**A risen tank gets its raid buffs back in combat** (`ironassembly.rebuff`). It stands up with none
(Rebirth: 16–19% health), and the class buff nodes are non-combat only: traced 41.8k max health
against 48.5k. For 30 s after any tank rises (counted only once some buffer's tick has seen it
dead), bots already within 30 yd and sight put back Mark of
the Wild, Power Word: Fortitude and, on a paladin tank, Arcane Intellect, one bot each, and each
blessing its role gets from a different paladin (one blessing per paladin per target); a paladin
tank is told by class, not power type, since a druid tank rises in caster form on mana. Dps cast
first (a tank's GCDs are its threat, a healer's mana is the raid's), then healers, paladin tanks
last, never a bear, which would lose the boss shifting out; a cat shifts out for Mark of the Wild,
while moonkin and Tree of Life are stance forms to the core and cast it as they are. The blessings
follow the class planner's per-member wants (role priorities, no Sanctuary under Renewed Hope bar a
paladin tank's, one per bot paladin), not the planner itself: it picks one cast for the whole raid,
so a pet raised in the same window could block a tank's blessing. `ACTION_RAID + 2`, above heals,
one GCD a buff.

**Melee step out of a blast next to him.** A carrier that stays on him (`nopartner`, `late`, a swap
that never came) stands ~7.6 yd in front of his centre; the melee hug him at 2.6–5 yd, 10–11.5 yd off
it, and Meltdown is 15 yd **3D centre to centre**, no reach added (a carrier out on the Meltdown
point is 46 yd off and reaches nobody in his melee). So in a carrier's last **3 s**, while
it is within 17 yd + melee range of him, each non-tank melee bot within **16** of it steps straight
behind him from it, a yard inside his melee range (9.8 yd: 17.4 off a 7.6 yd carrier), or out to **17**
when that's too close (`ironassembly.meltstep` `behind` / `out`). There they're inside the 19.5 yd
round his centre that Static Disruption skips (`SelectTarget` at −10 adds both reaches). For the window
`iron assembly meltdown melee guard` leaves them only the step out and the Rune of Death escape, since
reach and `set behind` walk them back in, and `... melee charge guard` zeroes Charge. The spot stays
within 22 yd of his designed spot, the navprobed ring.

**Phase 3 walks over 10 yd go on Nitro Boosts** (shared `UseNitroBoosts`, 3 min, so once a phase; a
cast is stopped first, since the boots refuse a caster). Ranged and healers spend theirs on the walk
out to the spread ring. Tanks never use them on the walk to Steelbreaker's spot: the Meltdown run is
their one long walk, 46 yd in ~2.6 s boosted against 6.6 s, and the `late` test times it boosted
(2.5× for the first 5 s) when the boots are ready.

Outside the swap the tank node **taunts only when the current victim is not a group tank**: the tick
after a carrier dies, and the path that recovers him when a dps rips threat at the transition. The
class nodes (`hand of reckoning`, `righteous defense`) bypass that node, so **`iron assembly taunt
guard` zeroes any `IsTauntAction` while another grouped tank holds him**, the swap taunt excepted — no
current-target gate, since Righteous Defense targets the ally. Unguarded, a soulstoned bot tank taunted
him off a human carrier, died 9s later and left nobody to inherit.

`creature_immunities`: **Brundir (`0x24CB375F`) is vulnerable to STUN and INTERRUPT but immune to
SILENCE** — kicks and stuns land, `silencing shot` and `spell lock` never do (the encounter's own achievement is built on stunning him). Steelbreaker and
Molgeim (`0x26CB3F7F`) add STUN and INTERRUPT, so **Brundir is the only member worth an interrupt
node**. Lightning Whirl reaches 100 yd with no positional answer, so it takes the lowest-ranked
interrupter; Chain Lightning takes the second, and is deliberately allowed through when cooldowns
are thin. The interrupt node sits above every class interrupt (`ACTION_INTERRUPT`, 40).

**One encounter state per instance, in a `RaidInstanceState` — never `thread_local`**
([../README.md](../README.md#per-instance-state); the signature is in [coordinating a
raid](../../engine/raid-mechanics-lessons.md#coordinating-a-raid-with-no-shared-state)). Spread
slots, the shift heading and the alive mask must agree across the raid, and per-thread copies handed
one pull six independent states: two bots held slot 0 at once, 11 bots took 71 slot assignments in
4.5s, 10 of 16 slots were ever used, and each ranged bot chased 4–6 destinations for 285–334 yd in a
50s Steelbreaker phase. Only the encounter tick of a bot in the hall and the two resets write it, and
a state no tick stamped within 1 s reads as missing. Only pure memos (the floor samples, the carrier
about to blow) are per-thread. The fight-end reset (`OnFightEnd`) clears the engage stamp, meltdown
runners, rez picks and tank rises. The reset node drops a bot's own spread slot once all three are
back at full health, never on leaving combat (Brundir spends 16 s of every Tendrils with no victim by
design). It runs only for a bot holding a slot, since all three are at full health before every pull,
and between pulls too (`IronAssemblyHoldsSpreadSlot`), reading the store directly, since no tick
stamps it there; it never claims the tick (the pull still needs every node below it that tick).

Formation anchors on `(1587.18, 121.02, 427.27)`, the room centre, read off Brundir's out-of-combat
wander in `boss_assembly_of_iron.cpp`. navprobe: 8/8 headings clean at 20 and 30 yd, but
the 45° and 135° diagonals settle to Z −27.7 and −438 at 40, and three of eight leave the mesh at 50
— so **nothing anchor-centred sits outside 30 yd**, where every heading is clean; a ring on another
centre earns its own probe. `ULDUAR_IRON_ASSEMBLY_ARENA_RADIUS` 78 stops short of both hall doors,
(1671.31, 120.70) and (1501.49, 119.70), 84 and 86 yd out: sight is 100 yd with no LOS check, so
without it the council drives bots from the corridor. Positioning and targeting wait on
`IronAssemblyFormationActive`: the bot in the hall and a member in combat. Brundir parks at 28 yd, 38
from the ranged stack: more than his Overload needs, so the stack never reacts to it and someone is
always parked and free to kick. Once he is the last one up his isolation protects nothing, so the raid
closes in, its fallback stack 3 yd past the anchor toward him, 25 from his spot: outside Overload,
inside caster range. **Tanks stand rather than drag**, so a boss follows its tank to the spot instead
of being towed through the raid — and **`tank face` is vetoed for a tank holding an assignment**, being a
second mover at the same `MOVEMENT_COMBAT` priority as the spot: the two alternated every second
between the designed spot and a point 6.8 yd nearer the raid, 45–57 destination flips and 385–515 yd
of wandering destination in one phase, which also dragged the Meltdown centre in over the ranged.
`set facing` is a separate node, so facing is untouched.

**A tank walks to his spot only once he holds his boss** (`IronAssemblyTankHolds`): he is its victim and,
while his taunt lasts, 1.3× ahead of the next in threat. Until then he stays in reach and hits. Walking
off after the taunt built no threat, so Steelbreaker left after each 3 s of it: a bear had him for good
from 7.8 s (median, worst 25), a DK from 0.5. On the walk `iron assembly tank walk hold` blocks his
Reach, which pulled the tanks back 9 s a pull. With Steelbreaker alone both assigned tanks walk while either
holds him and stay in reach while a non-tank does. **Area threat waits for the other tanks**
(`IronAssemblyAreaThreatHoldMultiplier`): no area or chaining damage while a member within 20 yd of the
tank or his boss has a bot tank that doesn't hold it yet or, with all three up, still walks to its spot.

**Tanks rank among bots only**, by guid, and claim from the front of **Brundir → Steelbreaker →
Molgeim**. Group role flags count humans, and a human holding a slot left its boss untowed: bots
cannot know a human is tanking, and a slot they cannot fill is worse than none. A lone bot tank
still takes one, and it is **Brundir** — it cannot split three bosses but need not, since the unheld
two drift onto the only real threat on the floor anyway. So the assignment really decides **where
the council parks**: Brundir's spot is 38 yd off the stack, the melee spots 11. Two traced pulls
differed in nothing else — with the lone tank on Steelbreaker, 5 of 5 Overloads covered the stack
and ranged stood within 10 yd of a boss 77% of the time; on Brundir, 0 of 4 and 11%. Guid ranking
renumbers on a tank death, which is wanted: that is when someone must pick up Brundir. With two bot
tanks on three members, rank 0 takes Brundir and rank 1 the focus (unless that is Brundir), and the
third rides the threat table; when it lands on a non-tank, pets included (a dps held Molgeim 13–42 s
in one pull, killed a paladin and stood in Brundir's rune), Brundir's tank taunts it back
(`ironassembly.unheld`).

Tank and raid spots are reach-then-hold, re-walked only past twice the tolerance (tank 4, raid spot
3, a rune 2); a stand a caster or Molgeim's tank picks for itself is walked to within 1.5. A move per
yard of drift restarts the spline, and a moving bot never casts or kicks Lightning Whirl.

**A stopped walk to the tank spot is re-sent on its second still tick**: `MoveTo` refuses the same
point for `MaxWaitForMove` ([pitfalls](../../engine/pitfalls.md#movement-that-silently-no-ops)).
The first still tick goes to the lower nodes, or one that stops the bot, as a healthstone once did,
stops every re-sent walk. It matters most after a Soulstone,
which raises a carrier on the Meltdown point, often out of every healer's reach: on 22 Nov two stood
there 4.8 s, 42–63 yd from the healers, and a bear at 8–20% died to two High Voltage ticks, a charge
for a Steelbreaker at 4.4%.

**Hazards land on the stack point.** `DoCastRandomTarget` puts Rune of Death on a random member, so
on a stacked raid it covers the stack — four of four in one traced pull, one exactly on it — and it
repeats every 30–40s for ~30s from Molgeim's phase 2. Overload rides Brundir, so a loose one covers
the stack too: five of five in another pull, 22–24 of 25 members inside the circle at cast.
**Known-open:** on the exact stack point a rune lands 0 yd from every caster, and one killed four
casters in one pull and a healer in another at 2:47 — at 50–65% they started moving 0.2–2.2s late
(cause unverified) and died walking out.

**So casters open on the stack and never walk back to it** (`IronAssemblyOpensOnStack`,
`SettleIronAssemblyCaster`). The opening walk (at most 15 s) matters: the raid engages from 40 yd east, in
reach of Brundir and 12 yd from his spot, inside every Overload. After it, until Steelbreaker is alone, a
ranged bot or healer stands (`hold`) wherever it is ≥ 16 yd from every Rune of Death, ≥ 25 from a live
Overload (28 from Tendrils, when dealers need no reach to him), in reach and in sight: `SpellDistance` plus
both reaches of the focus, a healer 33 yd of every tank holding a member. No reach action moves a bot that is
in range but out of sight. Else it walks (`walk`) to the nearest place on the floor ≥ 21 from
the runes, 2 yd inside its reach and ≤ 40 from the anchor, if it can also ≥ 25 from Brundir and 10 off
the focus's hitbox, and keeps that goal while no rune comes within 18.5. On the walk `iron assembly
caster walk hold` blocks Reach and ReachHeal; `iron assembly healer stand` blocks a healer's Reach
throughout. A shifted stack one way and the tank taking Molgeim the other ran the ranged to and fro in 32
of 50 pulls, 16 s a pull and up to 75, at 11 casts per 5 s against 52.

A bot with no such place takes the stack. A covered one shifts to the nearest clear of the eight anchor
headings at 25 yd (navprobe 8/8 on mesh), each hazard at its own clearance — 21 for a rune, 25 for
Overload — from the stack and the hazards alone, never the caller, so all get one answer; it ignores the
tanks, by the user's call. Each bot does sweep runes from where it stands, so out to 60 yd: at 40, one in
a Rune of Power 33 yd off would miss a rune on the stack's far side. **The heading latches** until it
stops clearing: Overload walks with Brundir, and re-picking every tick would flip the winner mid-cast.
With no heading clear the raid holds formation and each bot escapes alone.

**The spread ring centres on Steelbreaker's tank spot, at 22 yd.** Meltdown lands on whoever is
tanking him, so a ring built on the stack point runs its near arc 6.6 yd from the carrier: 5 of 16
slots sat inside the 15 yd blast and it caught the same five healers and ranged on every cast.
Boss-centred, every slot is 22 and they sit 8.6 yd apart rather than 7.0, which Static Disruption
wants anyway. navprobe on the bot filter: 21, 22 and 23 settle on the floor at all 16 headings from
every bearing the tank spot can rotate to, while **24 drops the 135° slot into a hole at Z −438**
(read `settledZ` — the trailing `16/16 on mesh` prints for 24 too), and the ring reaches 38 yd from
the anchor. It alone does not ride the stack displacement, Brundir and Molgeim being dead, but
**Molgeim's last rune outlives him** on the stack point, 11.4 yd off the tank spot and so inside the
ring: 4 of 4 traced phase-3 pulls, alive 2.9–20.6s into it. Left to the per-bot escape, escape and
raid spot traded the ranged every 1.5s (89 flips against 13 in the kill) and Steelbreaker stood at
79–84% at +20s against the kill's 77%. So **the slots squeeze evenly into the arc the rune leaves
clear at 21** (`spread-rune`; the rune covers ~140°, found over 64 sampled bearings): rotating only
the covered ones to the nearest clear bearing lands a side's worth on one point, which is what
Static Disruption's 6 yd blast wants. A slot a second rune covers inside the arc holds its bot.
Melee still have only the escape. navprobe: 64/64 headings at 22 round the designed spot settle on
the floor. Ranged beyond the ring's slots keep the stack point, or share slot 0 round Molgeim's last rune,
whose tank spot can lie 36 yd from the stack.

**A shifted ring can leave the floor.** A Rune of Power near Steelbreaker's spot moves it 10–30 yd in
phase 3, and the ring with it, out to ~50 yd from the anchor, over holes in the floor geometry.
`UpdateAllowedPositionZ` gives a path's end point over a hole that hole's ground, hundreds of yards
down, and the bot walks the spline through the floor out of every heal's reach: two healers in one
pull (22 Nov), two healers and a ranged in another, both pulls' first deaths bar a Meltdown. So the
ring samples its 64 bearings with the same call (`GetMapWaterOrGroundLevel` within 2 yd of the
spot's Z, cached per ring centre). With any bearing off the floor, the slots spread evenly over the
bearings on the floor and clear of runes (`spread-floor`), over the floor alone when runes cover it
all, else take the stack point (`spread-nofloor`). Not the squeeze: it cuts only the widest gap, and
a rune and a hole cut two, so the other gap's slots stacked at its edge or stayed in the rune. A ring
wholly on the floor keeps the squeeze. **Known-open:** Steelbreaker's shifted tank spot has no floor
check of its own: it moves up to 36 yd off the stack, the 135° hole 34; no tank fell in 21 traces.

**Two radii, not one.** Rune of Death (62269/63490) ticks 2,750 shadow every half second for 30 s.
DBC says 13 yd, but the searcher applying the aura adds object size at both
ends and traces measured applications to **15.4 yd**: bots run inside **16**, walk to **21**. One
radius put the escape spot exactly on the boundary — the search returns the nearest point that
clears — and the aura came straight back, 31 times on one bot. The gap buys the invariant: every
raid spot walked to is ≥21 from every rune (≥18.5 from a second one round a Rune of Power's stand),
over 16, so **arriving at the raid spot never re-fires the escape**. Without it the two actions
cancelled every tick; nobody travelled, nobody parked, and a permanently-moving bot holds no interrupt
duty, so Lightning Whirl took 15 of 29 killing blows.

**The invariant covers paths too.** A straight walk to a clear spot can still cut a rune's trigger
radius, and the escape turns the bot back at its edge — 10–12 of 14 ranged paths did at the phase-3
transition. So both formation movers, raid spot and tank spot, step through
`TryGetIronAssemblyRouteStep`: a line or goal inside **18.5** of a rune goes round it via points on
its 21 yd circle at fixed 45° bearings, the short way, each chord staying 19.4 out. 18.5 sits
halfway because a line that only clears 16 grazes it and walks are not straight; goals share it, or
one between the radii never clears and the detour circles forever. A walk whose nearest point is the
bot itself only moves away and never counts as blocked — counting it spirals a bot inside 18.5
inward. A detour point is at least a quarter step ahead of the bot's bearing, or a bot that just
reached one picks the point it stands on. The static floor check pulls an off-floor detour point back along the bot's line, still
outside 16. A covered goal, or a detour point inside a second rune, holds. **The tank holds at his
escape spot** while a rune covers his: the ring stays on his spot, leaving its near arc ~12 yd from
him inside Meltdown, safe only because a rune lasts 30s and the first Meltdown lands 43s into the
phase. navprobe: 8/8 on the 21 yd circle round the stack point.

**Escapes carry a clearance per hazard and break ties toward the bot's station** — its raid spot,
its tank spot, or whatever the raid is killing. The sweep rings outward from the bot and takes the
first angle that clears, a fixed compass direction from wherever it stands, so the answer slides as
it walks: 21–26% of consecutive escape destinations jumped over 5 yd, one bot chasing 25. A station
holds still while the bot moves, which is what lets one answer keep winning. The per-hazard
clearance matters in the same call: an Overload escape folds in the runes, and one clearance for the
whole vector cleared them at 25 instead of 21 — four wasted yards each, walked inside a 5.5s cast.
Escapes walk at `MOVEMENT_FORCED`, never through `FleePosition`, which caps travel short of a 20 yd
blast and reads one hazard ([pitfalls](../../engine/pitfalls.md#movement-that-silently-no-ops)).
Overload (20 yd) clears at 25, Tendrils (18 yd) at 28, measured 2D: Brundir hovers while it ticks
and the damage lands on the floor under him. The Rune of Death trigger checks every 200 ms: a rune
lives 30 s, so a fraction of a second late costs one tick, and the sweep is a grid search.
`iron assembly movement guard` holds only while the bot is committed to a hazard: the position row
yields once parked, so a permanent guard would strand the raid wherever its last dodge ended.

**Gap-closers need their own guard.** Charge, Intercept and both Feral Charges are
`CastReachTargetSpellAction` — a `CastSpellAction`, *not* a `MovementAction` — so the movement guard
cannot see them and the server's spell effect translocates the bot with no `MovementPriority`
involved. One `dynamic_cast` to that base catches all four; the ICC and Ruby Sanctum enumerations of
concrete classes each miss one. It holds for the **whole** Overload or Tendrils channel, not just
while the bot is inside the circle: the escape parks it at 16–19 yd and both spells reach 25, so
releasing on "out of the blast" hands the ability back at exactly the range that undoes the dodge.
Traced: the three melee that cast one during an Overload were the only non-tanks that took Overload
damage, one more than the tank; the five without took none.

**Rune of Power is a creature, not a DynamicObject.** Molgeim casts 61973 (1.5 s, every 32-40 s; his
immunities include interrupts) on `DoSelectLowestHpFriendly` (a **member**, usually the focus), which
force-casts 63513, a summon of NPC **33705** at the target's feet. The NPC carries 61974
(`creature_template_addon`) and despawns after 37 s (SmartAI), pulsing 64320 (+50% damage, 0.8s) every
0.5s at **5 yd, 2D, centre to centre**: `TARGET_UNIT_DEST_AREA_ENTRY` from a non-player caster adds no
combat reach, and `conditions` admit every unit but the rune. Sweep it by entry and require 61974; a
`GetDynamicObjectPositions` sweep for 63513 finds nothing.
That sweep shipped once, so the tank shift never ran: on 17 Oct Brundir stood in his own rune for
112–115 of 120 pulses, and each soak aimed at the buffed boss's feet, then lost him 0.8s after he
stepped out and walked back to the raid spot (ranged 0–7 pulses on most runes).

Combat reach decides who fits: Molgeim 2, Steelbreaker 7.5, Brundir 1.5, players 1.5 (since core
update `2026_11_06_01`; Molgeim 5 and Steelbreaker 8 before), so melee stand outside 5 yd of
Steelbreaker's centre and a rune under him misses them. On Molgeim they now reach him from inside
5 yd, so a rune under him covers them (7 of 7–8 in it, 30 pulls) and buffs him too. Melee range is
both reaches + 4/3, at least 5 (5.0 / 10.33 / 5.0); a chasing boss stays put until his tank leaves that
range, then stops at both reaches + 0.5.

- **A boss's rune** is the live one nearest his designed tank spot within 15 yd (spots ≥ 22.6 apart);
  for Molgeim as the focus, the raid's rune first. Keyed on the spot, never his buff: the buff drops the
  moment he steps out, and gating on it walks him back in.
- **The raid's rune** (`TryGetIronAssemblySoakRune`) is the newest live one that passes every test:
  - within 25 yd of the **opening** stack point while Brundir lives (his own is 38 yd off, in Overload
    range), any distance once he is dead: the user's call, and no Rune of Death lands for 35 s then;
  - ≥ 17 from every Rune of Death (the user's call). Under 21 the **stand** moves off the centre,
    straight away from it to 21, so up to 4 yd, and the tolerance shrinks to keep it inside the 5;
  - the stand on the floor, outside a live Overload, and ≤ 36 yd from the healers' centre.

  A walker goes only if the rune outlives its walk three times over (37 s from the pulse aura's apply
  time). In 20 of 30 pulls Brundir's rune had 0–8 s left at his death, in 10 it had 32–37. The test holds
  along a straight walk, so nobody turns back. Casters also need the focus, unless it is Brundir,
  within 28 yd of the stand (their 32 less the 4 they drift), or Molgeim with a bot tank assigned and a
  pull that can start: held by a player or left without a tank he stays put, 29–39 yd from Brundir's rune.
- **The tank's answer is his spot, not a second node.** A separate drag-out at `MOVEMENT_COMBAT`
  traded the move slot with the tank spot: 339 flip-flops in one pull, a drag target receding a yard a
  tick because it was recomputed from the bot's live position. The spot moves to `rune + u · (5.5 +
  boss reach + 1.5 + 0.5)`: the boss ends **5.5 yd** off the rune facing the tank, rune behind him, or
  up to 2 further when the tank left in one long step (Brundir stopped 1.6 from him, 8.4 off the rune).
  `u` starts from the rune toward the designed spot (his bearing when they coincide), then turns ±45°
  steps, + first, to the first heading whose stops at 5.5 and 7.5 sit **27–36 yd** from the stack point
  for Brundir (Overload clearance; casters chased him at 39), **11–36** for the others. For Molgeim at the
  raid's rune, stops and tank spot ≥ 18.5 from every Rune of Death instead: ignoring them left him on the
  centre with the buff for 291 of 379 s. None fits, the
  least miss. Straight out, a rune on Brundir's own spot put him 45 yd off and the ranged spent 60 s
  walking toward him and back, at 0–1.6k dps. Fixed inputs, so it holds still. navprobe: all 209 tank
  spots and stops for runes out to 14.5 yd round each designed spot on 8 bearings are on the floor.
- **Molgeim is dragged through a rune he isn't at.** He comes from his designed side, where that spot
  lies, so his tank standing on it would stop him 13 yd short. While he is over 10 yd off, and until he
  is within 3, his tank walks 4 yd past the centre instead (`TryGetIronAssemblyRunePullSpot`). Only when
  that spot and the one he is fought from are both on the floor and ≥ 18.5 from every Rune of Death, or
  the pull would park him on the centre with the buff, or run to and fro with his designed spot.
- **A rune the raid refuses draws nobody** (`SettleIronAssemblyMolgeimTank`). With Molgeim the focus his
  tank stands still while he is ≥ 16 and Molgeim ≥ 18.5 from the Runes of Death, Molgeim ≥ 5.5 from every
  Rune of Power and ≤ 30 from the casters' centre; else he takes the nearest such place, ≤ 24 from them
  and, if he can, ≥ 15 from Steelbreaker and 25 from Brundir. None: his designed spot.
- **The floor** is asked at run time (the ring's call) for a stand off the centre, the pull spot and
  Molgeim's shifted spot, since the raid's rune can lie past the probed ones; off it, the rune, the pull
  or the shift is dropped.
- **Melee** (non-tank, not `IsRanged`) step into the rune toward the focus, `clamp(d − (melee range −
  1) + 0.5, 3, 4)` deep for a boss `d` off it: behind him so nothing parries, 1 yd inside the edge, in
  reach of a boss that overshot. Only while that spot is in melee range − 1, ≥ 18.5 from every Rune of
  Death, and Brundir isn't in Overload or Tendrils; held while within 4.5 of the rune and in melee range.
- **Ranged dps**: the raid's rune *is* the raid spot (`rune-power`), one mover rather than
  a soak node. Deadband 2 / 4, both inside the rune. Healers gain nothing (64320 is damage only) and stay
  off it. The rune is inside
  `enemy too close for spell` of Molgeim, so `iron assembly rune of power hold` blocks Flee, Run
  Away, Blink and Disengage there (safe: he faces his tank with the rune behind him). Unheld, 12 of
  14 traded flee and raid spot every 1.7 s and ranged dps halved (72k → 36k), while the one with no
  flee node gained 39%.
- **Hunters take the far edge** (`rune-edge`), 4 yd past the centre from the boss, since a shot needs 5 yd
  plus both reaches: 8.5 yd from Molgeim, 14 from Steelbreaker. They go once Molgeim stands beside the
  rune, and skip it when that edge is too close to him or under 18.5 yd from a Rune of Death.

### Molgeim's last rune

**Steelbreaker is fought on the Rune of Power Molgeim leaves** (`IronAssemblyLastRune.cpp`, the user's
call): it outlives him by 22 s (median), just as every cooldown is released, and the walk to the ring
cut the ranged to 85 casts in the first 10 s, against 139 in the next. From Molgeim at 10%
(`ironassembly.lastrune` `take`), fixed once he dies:

- His tank backpedals him toward the rune, `pull` = rune + 1.5 yd, so he stops with his centre **11 yd**
  from the rune's. Once he is within 12, or stands still in melee range of the tank there, the tank
  crosses through him to 20 yd (`tank`), still in his melee range, and he turns on the spot **with his
  back to the rune**. 11 yd fits everybody on its 5: melee on his side,
  hunters on the far edge at 15, other ranged between; a hunter under 14.5 steps off it straight back.
- The heading runs from the rune through him, turned in 22.5° steps to the first that passes: the rune
  ≥ 17 yd, pull, boss and tank spot ≥ 18.5 from each Rune of Death that will outlive Molgeim (0.7 s a
  percent of his health); the three on the floor, the tank spot ≤ 26 yd from the anchor, 48 of the
  ring's 64 bearings round it on the floor, and a Meltdown point. Else the fight runs as without a rune
  (`death` / `wall` / `floor` / `ring` / `meltdown`, `late` under 10 s left, `none`).
- **When the rune ends he stays**: ring, Meltdown point, step out and swap partner go by the held tank
  spot. The Meltdown point lies across the anchor from it, 30–42 yd out, ≥ 39 from the spot (17 outside
  the ring) and on the floor, which for the designed spot is the usual one.
- **Healers take their ring slots at Molgeim's death, one every 3 s** (`wait`), and so keep **Static
  Disruption** off the rune: it picks among players beyond 10 yd plus both reaches (19 from his centre)
  while there are any, 1 of 315 casts nearer. The first comes 0–36 s after Molgeim's death, 14 s on the
  median.
- Only a bot tank that holds Steelbreaker picks the place, so a player tanking him keeps the designed ring.

**Static Disruption starts at Steelbreaker's phase 2**, which in hard mode is Molgeim's phase, **and
the ranged stay stacked through it** (user's call): 10–17 hits a cast, 1 once spread, and its +75%
nature vulnerability adds 0.24–0.58M of High Voltage a pull, 5–9% of the healing.

Deliberate non-behaviours: **tanks hold through Overload** (20,000 nature is survivable in plate and
lethal in cloth, and under the normal order Brundir dies last, so his channel invincibility never
applies); **ranged spread only in hard mode**, since Static Disruption needs Steelbreaker's phase 2;
**bots never set the skull**, so a human's mark wins; and **the melee tank spots stay 11 yd off the
stack**, which keeps healers covering the tanks and the stack at once.

**The 11 yd is forced, and that is why `MELEE_BOSS_RADIUS = 16` and `SPREAD_RING_RADIUS = 18` must not
be widened.** For a melee spot `D` yd from the stack, the nearest spread slot is `|18 − D|` away and
the furthest `D + 18`. Keeping a slot clear of the boss needs `D ≤ 10` **or** `D ≥ 26`; keeping every
slot inside caster range needs `D ≤ 12`. Only the narrow band around 11 satisfies both, so nudging
either radius breaks one of the two silently. `SPREAD_RING_RADIUS = 18` is still live in its own
right: it is the **stack-centred** ring used when nobody is empowered, and the fallback whenever the
boss-centred spot cannot be derived.

The points the rest of this geometry is stated against, derived off the anchor: the stack is
`anchor + 10 yd @ 180°` = **(1577.18, 121.02)**, Steelbreaker's tank spot is `anchor + 16 yd @ 135°`
= **(1575.87, 132.33)**, and Brundir's is **(1615.18, 121.02)**. The navprobe rings and the 5-of-16
Meltdown overlap were both measured at those.

**Melee uptime measured by an 8 yd proximity proxy is a lie here — do not re-audit it on that.** It
read a 2% median while those melee were parked 9.3 yd out, which is inside melee range of a boss this
size. Cast rate on the boss is the honest measure, and it is flat across pulls: melee **2.8-3.0/s**,
ranged **0.93-1.07/s**.

Nothing positional answers what actually kills raids here. **High Voltage** (61890 → 63525/63526) is
`EffectRadiusIndex 28` = **50,000 yd**, a whole-instance pulse every 3s on every member — 58–65% of
all damage taken in four traced pulls, and **72–86% with 63 of 90 killing blows** once the phase
runs its full length. It scales with Supercharge and then with Electrical Charge, so a phase-3
Steelbreaker compounds: per-hit went 1.7k → 2.9k on Supercharge, then 3.8k → 6.1k → 8.8k → **28.7k**
as corpses fed charges. Neither is handled positionally — a stacking raid-wide buff is a healer and
kill-speed problem, not a movement one. The one lever bots have is time in that phase, so **in hard
mode every DPS cooldown, trinket, racial, potion, tinker and Bloodlust is held until Steelbreaker is
the last one standing**. Held burst costs nothing when three bars are one pool, and two traced pulls
lost 21 of 31 and 20 of 27 deaths inside it. Traced release: Heroism goes out 3.6–4.3s into the
phase. Hard mode only — the normal order kills him first, so it would never release.

**Healer mana decides the 25-man hard mode.** At 4 healers and ilvl 226 the raid does ~130–140k, so
each member takes ~100 s and Steelbreaker is alone at 3:20–4:00. In all three pulls of 21 Nov at
least two healers were under 10% mana within 25 s of it, priests first (2:49–3:37); the raid sagged under High
Voltage and the first non-tank death set off the cascade. Uld1 still took him to 7%.
A healer's Shadowfiend waits for ≤ 50% mana ([priest](../../classes/priest.md#cross-spec)): ungated,
it fired 8–23 s in at 80–95% mana here, the full bar capping the return at 5–19%, and the second came
back at 5:08, after the cascade. With the gate and 5 healers (22 Nov), as the 25-man test comp
carries, priests ran dry at 3:42–4:49 and his lowest was 0.4%, 23% and 24%. Only a cat druid gives
Innervate to a healer low on mana; balance and resto cast it on themselves, by the user's call: they
need their own mana.

**One round goes at the pull**, by the user's call, to speed the fight up: while all three are up
and within 20 s of the engage stamp (`engagedAtMs`, cleared by the fight-end reset, not the reset
node, which fires only for a bot holding a spread slot: a wipe before Steelbreaker's phase would
leave a stale stamp and shut the next window), trinkets,
tinkers and any burst spell whose talented cooldown (`SpellCooldownMs`) is **≤ 3 min**. Every
allowed cooldown is ≥ 60 s, so the window makes it once; a 3 min one spent at ~8 s is back ~18 s
after Steelbreaker is alone (~170 s in). Potions, Heroism/Bloodlust (Sated) and longer cooldowns
(Army of the Dead, Fire Elemental, 5 min ones) stay held.

**A guaranteed tank death re-vetoes the release, which is a known and accepted interaction.**
`TankHasHeldBoss` needs `boss->GetVictim()` to be a grouped tank *continuously* for 5 s — 3 s for lust
— and any gap resets the dwell (the generic rule is in
[../../systems/consumables-and-burst.md](../../systems/consumables-and-burst.md)). Here a tank dies
about every 36 s, so the dwell re-arms and burst is vetoed again mid-phase: 44 and 36 vetoes at the
transition, **none from 210 to 235 s**, then 51 / 35 / 60. Left alone until the tank stops travelling,
at which point it is worth re-measuring rather than tuning the dwell.

**A priest's `shadowfiend` is exempt from this hold** — it is a mana return, and shadow carries no
mana potions, so holding it for the phase starved the priest into drinking one and losing its
offensive potion for the Steelbreaker phase (traced: 19 vetoes, one cast). The generic rule is in
[../../systems/consumables-and-burst.md](../../systems/consumables-and-burst.md).

**The hold needs Custom's `IsDpsCooldownAction`.** Upstream's has no case for a potion or a tinker, and
checks the race for racials while `RacialsStrategy` arms on `HasSpell`: these bots carry Blood Fury
and Berserking as Humans, Dwarves, Night Elves and Draenei. One pull without those cases spent **17
potions, 69 tinkers and 14 Blood Furies** on the first two bosses.

**Reading a pull:** `bosses/iron_assembly.py <file>` (`--phases`: each member's death with healer
mana and mana returns; `--empowered`: Overwhelming Power carriers with whoever else each blast killed,
Fusion Punches and Rebirths; `--punches`: every phase's Fusion Punches with verdict and button;
`--ahead`: the heals before a lethal punch, the tanks one killed, from full health or only because they were
hurt, the health left, and `--ahead --window <reports or traces>` the same over a set of pulls against the old ones;
`--revived`: every tank that rose mid pull, when a healer first stood within 40 yd and its longest stand
before that, the raid buffs put back inside the window, and what it still lacked at its next death or
the end; `--defensives`: every tank defensive with the tank's health, the
member on it and the node that cast it; `--floor`: every member that sank under the floor, with the
spot it was walking to; `--runes`: Molgeim's phase after Brundir's death, each rune with who stood in it,
the verdict on it and the nearest Rune of Death, then every dealer's and Molgeim's time at one;
`--guide`: pick-up, tanks pulled back, casters running to and fro, hunters on runes, stray dots, the last
rune, the burst on it and three kinds of death, each against its aim, and `--window <report>...` the
same over a window's pulls per composition;
`--deaths`: by mechanic per phase). Its banner gives the **hard mode verdict**: a kill counts only when
the last `alive` value is `1`, Steelbreaker died last; the `hdr.cfg.hardmode` toggle alone proves nothing.
`postmortem.py <file> --notes ironassembly.` — `alive` (bit 0 Steelbreaker, 1
Molgeim, 2 Brundir; **one row per transition — more means the state is not shared**; the snapshot
stream shows a death only as a boss row that stops appearing), `focus` (what
the raid is killing, and whether a human's skull beat the order), `tank` (the boss a bot tank owns,
or the branch that left it none — bot tanks only, so no row for a human one), `interrupt` (the duty
a bot holds for Brundir's current cast), `spot` (the formation branch — `hold` / `walk` a caster's own
stand, a `-rune` or `-overload`
suffix names the hazard that shifted the stack, a bare `spread` is the boss-centred ring and
`spread-rune` that ring squeezed off a rune, `spread-floor` off a hole in the floor, `spread-nofloor`
no ring bearing on the floor, `rune-power` standing in a Rune of Power, `rune-edge` a hunter on its far
edge, `wait` a healer not yet sent to the ring), `lastrune` (`take` with rune, tank spot and Meltdown
point, or the refusal and the rune), `rune` (a caster's verdict on
the raid's rune and its centre: `take`, `late` the walk doesn't pay, else what refused the newest one:
`far` / `death` / `floor` / `overload` / `healers`, or `boss` with the focus out of reach and not coming;
`none` without a rune), `slot` (its
index on the spread ring, assigned **once** per bot), `meleerune` (`in` / `walk`, or `none:` what
stopped it), `meltdown` (a tank's swap role: `hold` / `nopartner` / `taunt` / `run` / `parked` /
`late`), `meltdownrun` (the latched walkers), `meltstep` (a melee bot's step out: `behind` / `out`,
`clear` outside the blast, `none`), `rez` (a druid's battle rez: `walk` / `cast` / `hold:meltdown` and
the tank, or `none:` why not), `rezdruid` / `reztank` (the latched pair), `nitro` (an event per boots
use: `spread` / `meltdown`), `aura` (a hunter's resistance duty), `totem` (the Nature Resistance shaman), `punch` (a punch's verdict:
`under` / `safe` and the expected landing in k, `idle` between), `punchdef` (the defensive cast on it),
`spike` (a heal before a lethal one: tank, spell, ms to it, short by), `unheld` (a taunt-back, naming the member), `rebuff` (a
buffer's duty for a risen tank: `cast` / `hold:cast` and the tank, or `none:` `window` / `covered` /
`other` / `nobody`).
Overload,
Lightning Tendrils and Meltdown have no world object, so they also write `haz` circles with the
spell radius and the clearance bots keep, 17 for Meltdown where melee step out to. Rune of Death
and Rune of Power do, and are swept instead — only a swept hazard is tested against a death. A row
carries the spell's own radius and the line the strategy draws as two numbers, since a bot dead at
22 yd from a 20 yd blast is a different bug from one at 18. Rows are paced to one a second per
instance, which doubles as their ttl (`NoteHazard` has no change latch, so 25 bots would write 25 a
tick): fine for a 6 s Overload, close enough through a 16 s Tendrils. A row names the damage id read
off whichever aura is up, because both Overload auras trigger 61878 and both Overwhelming Power auras
61889 but the two Tendrils auras do not.

`IronAssemblyScan` ([per-bot scan](../../engine/raid-mechanics-lessons.md#what-a-strategy-costs-per-raid))
caches the three members and the Rune of Death sweep per bot per tick: a ranged bot asks for a member
about a hundred times a tick, each `possible targets no los` read a 100 yd sweep plus a vector copy.

Core-version assumption: the strategy relies on recent upstream fixes — `#26470` (Rune of Death
restricted to players), `#26449` (Brundir surviving Tendrils), `#26200` (Static Disruption preferring
ranged) and `#25029` (Overload invincibility). An older AzerothCore behaves differently.

## Test runs

Scenario `uld-assembly` ([raid test runs](../../systems/raid-test-runs.md)):
the raid drops 40 yd east of Steelbreaker, and aggro on him pulls all three.

**Done** in hard mode only, read off the reader's banner (above). First under
the earlier rule (one hard-mode kill with at most 5 deaths per roster design):
2/3/3 deaths at 25 on `1fa3c332c`, 1/1/2 at 10. Then under the 8-of-10 rule
clean 10/9/9 at 25 on `82c682723`, hard mode in every pull, held after the
upstream core merge (`891b80df7`, 5 pulls per design, at most one short).

**Baseline** at 25 on `9aed8c1b4`, 30 pulls: 28 kills, clean 9/8/10, median
4:31. Molgeim's phase (`--runes`): median 94 s, 12 over 100 s; in a rune
ranged but hunters 24 s a pull, melee 43 s; the 10 fresh runes Brundir left
used by nobody; 3 deaths to a Rune of Death.

With the raid's rune at 17 yd and after Brundir's death, Molgeim dragged to it,
on `9c5770c57`: 50 of 50 clean, median 4:32. Molgeim's phase 89 s, 7 over 100 s;
~7 ranged in each fresh Brundir rune; 1 Rune of Death death, 10 to High Voltage
(57 in 30). Steelbreaker alone took 96 s (92), which eats the gain. The
`--window` figures there: Steelbreaker held for good from 7.8 s by a bear, 0.5
by a DK, Molgeim 6.1 by a warrior, 0.7 by the rest; tanks pulled back 9 s a
pull; ranged to and fro 16 s in 32 pulls, healers 6 s in 20; 138 stray dots;
85 / 139 / 141 ranged casts per 10 s after Molgeim; 4 deaths to Fusion Punch, 1
to Static Disruption.

With Steelbreaker fought on Molgeim's last rune, ranged off Brundir at the pull
and tanks holding their boss first, on `f43c5bc90`: 59 of 60, all clean, median
4:09-4:14. Bears hold him from 0.6 s, ranged to and fro and stray dots 0,
Molgeim's phase 78-83 s, hunters 59-74 s on his runes (4). The rune is taken in
17 pulls and cuts Steelbreaker alone from ~92 to ~68 s.

With that rune taken from 10 s left on (15 before), on `0a1cfda74`: 30 of 30
clean, median 4:14. Taken in 12, refused for too little time in 7 (20 of 60);
the three takes under 15 s left him 88 s alone, against ~92 refused.

**Open:** a Rune of Death on the last rune refuses it in a third of the pulls;
Fusion Punch from full health on a tank with no button left; the **Known-open**
items above.

## What it costs

**The scan's member refresh is the fight's sweep**: about two
`"possible targets no los"` reads a bot pass more than a fight that sweeps
little, paid by `iron assembly tick` and by the first check of each new ms
(`iron assembly overload trigger`, ~13 µs a call). `IronAssemblyScan` is a
per-ms memo, so sharing its read across ms moves a memo refresh, a behaviour
change.
