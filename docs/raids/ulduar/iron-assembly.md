# Assembly of Iron

Code: stem `IronAssembly` (`src/Ai/Raid/Uld/IronAssembly/`, one file per job under `Jobs/`), prefix `ironassembly.`.
Core: `boss_assembly_of_iron.cpp`; the strategy relies on its fixes `#26470` (Rune of Death on players only), `#26449`
(Brundir survives Tendrils), `#26200` (Static Disruption prefers ranged) and `#25029` (Overload invincibility).

Killing one member restores the other two to full and gives them Supercharge (61920), so damage spread over three bars
is thrown away and **focus fire is the encounter**. `SetLootMode(0)` is only undone at `_phase == 3`, so **all loot
comes from whoever dies last**. `Playerbots.UlduarIronAssemblyHardMode` changes only the kill order: normally
**Steelbreaker, Molgeim, Brundir**, which takes Fusion Punch off the tank earliest and never lets Steelbreaker's phase 3
kit come up; hard mode **Brundir, Molgeim, Steelbreaker**.

## Mechanics

Ids are 10/25 pairs, mapped by `Unit::CastSpell`: test both (`IronAssemblyCommon.h`). Combat reach: Molgeim 2,
Steelbreaker 7.5, Brundir 1.5, players 1.5. Melee range is both reaches + 4/3, at least 5 (5.0 / 10.33 / 5.0); a chasing
boss stays put until his tank leaves that range, then stops at both reaches + 0.5.

| Ability | What it does |
|---|---|
| High Voltage 61890 (63525/63526) | Steelbreaker, 50,000 yd, every 3 s on everybody: 58-65% of all damage taken, 72-86% in a long phase 3. A hit grows with Supercharge and each Electrical Charge (1.7k, 2.9k, 3.8k, 6.1k, 8.8k, 28.7k). No positional answer |
| Fusion Punch 61903/63493 | Steelbreaker, 3 s cast on his victim every 15-20 s, all fight: 35,000 nature and a dispellable DoT at 25, +25% per Supercharge and charge. One charge can kill: 44-50k landed on 41-48k tanks |
| Static Disruption 61911/63495 (61912/63494) | Steelbreaker from his phase 2, so Molgeim's phase in hard mode. A random target beyond 10 yd plus both reaches (19 from his centre) while there is one: 6 yd of 5,000/7,000 nature and 5 yd of +75% nature taken |
| Overwhelming Power 64637/61888 | Steelbreaker alone, on `GetVictim()`, 8 s in, then every 36 s for 35 s (25) or 61 s for 60 s (10). +200% damage done, not taken. `DispelType 0`. Ends in Meltdown 61889, cast by the carrier: 29,250 nature within 15 yd 3D centre to centre, and an instant kill on the carrier |
| Electrical Charge 61902 | A death in his phase 3 gives him +25% damage **and** a heal of 9.7% of his bar (~1.17M) |
| Rune of Power 61973 | Molgeim, 1.5 s, every 32-40 s, on the lowest member: summons **NPC 33705** with aura 61974 for 37 s, pulsing 64320 (+50% damage) at 5 yd 2D centre to centre on bosses and players. A creature: a dynamic object sweep for 63513 finds nothing |
| Rune of Death 62269/63490 | Molgeim's phase 2 on, every 30-40 s for 30 s on a random member: 2,750 shadow every 0.5 s. DBC says 13 yd, applied out to **15.4** |
| Shield of Runes | Molgeim: absorbs 20,000; drained, it pays him +50% damage for 15 s |
| Rune of Summoning | Molgeim last only. Lightning Elementals have no threat table (`AttackStart`, `MoveInLineOfSight` no-op): no taunt, no kite, against the guides |
| Overload | Brundir, 20 yd channel of 6 s: 20,000 nature |
| Lightning Tendrils 61886/63485 | Brundir, **18 yd** (not the dummy's 10), 3,000/5,000 a second, 16 s in the air; the damage lands under him, so measure 2D. He wipes his threat table on every landing |
| Lightning Whirl, Chain Lightning | Brundir. Whirl reaches 100 yd |

`creature_immunities`: Brundir takes stuns and interrupts but not silences (`silencing shot`, `spell lock`).
Steelbreaker and Molgeim are immune to stuns and interrupts too.

Steelbreaker has no `GetData`, so his empowered state is *he lives, Molgeim and Brundir are dead*. It isn't gated on the
hard mode option: that left a raid that got there without it with no tank on him.

## Layout

The anchor is the room's centre, `(1587.18, 121.02, 427.27)`. Stack: 10 yd at 180° of it, (1577.18, 121.02). Tank spots:
Steelbreaker 16 yd at 135°, (1575.87, 132.33); Brundir (1615.18, 121.02), 38 yd off the stack. Meltdown point: 30 yd at
315°, (1608.39, 99.81).

- **Nothing anchor-centred sits outside 30 yd**: every heading is on the floor at 20 and 30, but the 45° and 135° ones
  fall to Z -27.7 and -438 at 40. A ring on another centre needs its own probe.
- **The melee tank spots stay 11 yd off the stack, and `MELEE_BOSS_RADIUS` 16 must not grow**: an 18 yd ring round the
  stack has every slot in caster range of a spot D yd off it at D ≤ 12, and clear of the boss at D ≤ 10 or ≥ 26. No such
  ring is walked: the raid spreads only in phase 3.
- **The phase 3 ring is 22 yd round Steelbreaker's tank spot**: round the stack its near arc is 6.6 yd from the carrier,
  and 5 of 16 slots stood in the blast. 21, 22 and 23 are on the floor at all headings, **24 puts the 135° slot in the
  hole** (read `settledZ`; `16/16 on mesh` prints for 24 too).
- **The arena radius of 78** stops short of both hall doors (84, 86): sight is 100 yd without line of sight, so without
  it the council drives bots from the corridor.
- **A ring moved by a rune can hang over a hole**: `UpdateAllowedPositionZ` then gives a goal hundreds of yards down and
  the bot walks through the floor (two pulls' first deaths). So it samples 64 bearings with that same call; slots spread
  over the dry ones (`spread-floor`), not squeezed into the widest gap, as a rune and a hole cut two.

## Duties

What each duty is for, what was tried and what must not change. How it works is in its file under `Jobs/`. **User call**
marks a choice only the user changes.

### Focus and damage

- **Members resolve by entry, never `"find target"`**: Brundir's threat wipe makes a name lookup go quietly inert.
- **Everybody's target is owned, with no role filter**: `IsRanged()` is true for healers. Bots never set the skull, and
  one counts only on a living member.
- **Pets are commanded every tick, above the focus action's early return**: two sat on Steelbreaker through Molgeim's
  phase, 124 of 958 pet casts, and Supercharge gave it back.
- **No extra dots on others until the last member** (138 casts a pull, 12% of the ranged's actions). Splash that comes
  with a rotation stays (user call).
- **Shield of Runes is dispelled**, never burned through.
- **Misdirection and Tricks go to the tank holding the focus**, not the group's main tank, wrong for two of three.
- **In hard mode every damage cooldown, trinket, racial, potion, tinker and Bloodlust waits for Steelbreaker alone**:
  three bars are one pool, so held burst costs nothing, and time in that phase is the one lever on High Voltage. Normal
  order kills him first, so there is no hold.
- **One round goes at the pull** (user call): for 20 s from the engage stamp, trinkets, tinkers and burst with a
  talented cooldown of 3 min or less, back ~18 s after he is alone. The stamp clears at the fight's end, not in the
  reset node, which fires only for a holder of a spread slot.
- **A priest's Shadowfiend is exempt**: it is mana, and holding it made shadow drink its offensive potion's slot away.
- **The hold needs Custom's `IsDpsCooldownAction`**: upstream's misses potions, tinkers and racials these bots carry off
  race, and one pull spent 17 potions, 69 tinkers and 14 Blood Furies on the first two.
- **A tank's death re-vetoes the release, known and accepted**: `TankHasHeldBoss` wants 5 s on one tank (3 for lust) and
  a tank dies every 36 s. Measure again before tuning the dwell.
- **Healer mana decides the 25-man hard mode**: priests ran dry at 2:49-3:37 with four healers, 3:42-4:49 with five and
  Shadowfiend held to 50% mana. Balance and resto keep Innervate for themselves (user call).

### Tanks

- **Tanks rank among bots only**, by guid: a slot given to a human left its boss untowed. Claims run Brundir,
  Steelbreaker, Molgeim, and **a lone tank takes Brundir**: with it on Steelbreaker 5 of 5 Overloads covered the stack,
  on Brundir 0 of 4. With two tanks the second takes the focus, and Brundir's taunts the third member off a non-tank.
- **A tank stands on its spot, never drags**, and `tank face` is vetoed for it: a second mover at the same priority made
  45-57 flips a phase and brought Meltdown over the ranged.
- **It walks there only once it holds its boss** (`TankHolds`: victim and, inside its taunt, 1.3x the next in threat).
  Walking off after the taunt built none: a bear had him for good from 7.8 s. Reach is blocked on that walk.
- **Area threat waits while a member near has a bot tank that doesn't hold it yet.**
- **The tank taunts only when his victim is no group tank, and `iron assembly taunt guard` zeroes every other taunt
  while one holds him**, the swap's excepted, with no current-target gate, since Righteous Defense targets the ally.
  Unguarded, a soulstoned tank took him off a human carrier and died.
- **A stopped walk is re-sent on its second still tick**, not the first, which goes to the lower nodes: else a node that
  stops the bot (a healthstone did) stops every re-sent walk.
- **Tanks hold through Overload**: survivable in plate, and Brundir dies last in the normal order.
- **One nature aura from a hunter, a Nature Resistance Totem from a spare shaman** (`ironassembly.aura`, `.totem`): all
  damage here is nature, and High Voltage resists rose from 13-16% to 24%. The hunter's other aspect nodes are each
  held, since a veto keeps a node's fallbacks. The totem is cast by id: the class action skips it inside the aura of the
  older totem it replaces. A human shaman's totems are its own.

### Fusion Punch

- **The tank casts a magic defensive only for a punch that would leave it under 25%, judged in the cast's last 1.5 s**
  (`ironassembly.punch`): earlier, a dip healed by the hit spends a later punch's button; at 1 s tanks don't always act.
- **The class nodes' defensives are held while Steelbreaker lives**, with Divine Shield and a self Lay on Hands
  (Forbearance locks Divine Protection): they spent every button on health alone. Under 25% they are the last resort,
  only with a member on the tank. `lay on hands on party` stays free (user call).
- **Healers top the tank up before a punch that would kill it** (`IronAssemblyPunch.cpp`), above the walk to a slot,
  below the dispel, not when Overwhelming Power takes that tank first. Replay of 90 pulls, tanks dead without and with
  it: 9 and 8 at item level 226, 39 and 33 at 213, 112 and 98 at 196. Rejected by the same replay: a heal timed after
  the punch (2 tanks more, 8 more casts a pull), its ticks (1 more), his swings (1 more for twice the heals). A tank
  killed from full health needs a cut or an absorb: 40% off would save 27 of 31.

### Overwhelming Power and Meltdown

- **Two tanks swap and the carrier dies alone** (`ironassembly.meltdown`), on one spot, so the swap moves no boss. At 10
  s left the partner taunts; once he is off the carrier, it walks to the Meltdown point at `MOVEMENT_FORCED`, claiming
  every tick: threats match after a taunt, and a carrier that swings takes him back.
- **Never run without a swap**: it towed him 180 yd, melee uptime fell to 16% and the raid did 0.4% in 30 s. So with no
  partner (`nopartner`; a human never taunts) or a swap later than walk time + 1 s (`late`) it holds where it is. A
  started walk is latched (`meltdownrun`): dying halfway puts the blast on the ranged.
- **A walking or parked carrier's Reach, ReachHeal and gap-closers are zeroed**: a bear's Feral Charge took one back 3 s
  before its blast (5 melee dead, him 24% to 83%).
- **Melee step out of a carrier that stays, in its last 3 s** (`ironassembly.meltstep`): behind him from it, inside his
  melee range and the 19 yd Static Disruption skips, or out to 17 yd. The window leaves them only that and the Rune of
  Death escape.
- **Nitro Boosts are spent once in phase 3, on the walk to the ring; tanks keep theirs for the Meltdown run** (6.6 s
  down to 2.6), and the `late` test counts them.
- **A dead bot tank is walked to and Rebirthed** (`ironassembly.rez`), as a swap needs two: by the closest non-tank
  druid, cast inside 28 yd. The class node never walks, and two tanks lay 43 and 68 yd off. "Ready" is cooldown and
  cost, not `CanCastSpell`, which checks neither cost nor form. Form drops only for the cast: a `caster form`
  prerequisite trades shifts with the spec's own every tick. It holds while the walk or cast would end in a blast.
- **A risen tank gets its raid buffs back in combat** (`ironassembly.rebuff`) for 30 s, 41.8k health against 48.5k:
  damage dealers first, a tank's GCDs being threat and a healer's mana the raid's; never a bear, which loses the boss
  shifting. A paladin tank is told by class, not power type (a druid rises on mana). Not through the class planner,
  which picks one cast for the raid.

### Hazards

- **Rune of Death has two radii: run inside 16, walk to 21.** One radius put the escape on the boundary, and the aura
  came back 31 times on one bot. Every raid spot walked to is ≥ 21 from every rune, so **arriving never re-fires the
  escape**; without it the two cancelled each other, and Lightning Whirl took 15 of 29 killing blows, as a moving bot
  kicks nothing.
- **Paths obey it too** (`RouteStep`): a line or goal inside **18.5** goes round on the 21 yd circle. Not 16: walks
  aren't straight; goals share the 18.5, or one between the radii circles forever. A walk whose nearest point is the bot
  itself never counts as blocked, or a bot inside spirals inward.
- **The tank holds at his escape spot while a rune covers his**, the ring staying on the spot: safe only because a rune
  lasts 30 s and the first Meltdown comes 43 s in.
- **Clearances are per hazard: rune 21, Overload 25, Tendrils 28.** One for the whole set wasted four yards of a 5.5 s
  cast.
- **Escapes break ties toward the bot's station**, which holds still: a fixed compass order moved 21-26% of consecutive
  goals over 5 yd. They walk at `MOVEMENT_FORCED`, never through `FleePosition`, which caps travel short of a 20 yd
  blast.
- **`iron assembly movement guard` holds only while a bot is committed to a hazard**: a permanent one strands the raid
  where its last dodge ended.
- **Gap-closers have their own guard, for the whole channel**: they are `CastReachTargetSpellAction`, no
  `MovementAction`, and an escape parks a bot at 16-19 yd, inside their 25. The three melee that cast one in an Overload
  were the only non-tanks it hit.
- **The interrupt node sits above every class interrupt.** Lightning Whirl takes the lowest-ranked kicker, Chain
  Lightning the second, let through on purpose when cooldowns are thin.

### Stands

- **Casters open on the stack and never walk back to it** (`SettleCaster`): the opening walk leaves Brundir's
  Overloads. A stack shifted by runes and the tank taking Molgeim the other way ran the ranged to and fro in
  32 of 50 pulls, 11 casts per 5 s against 52. After it a bot stands wherever it is clear, in reach and in sight, and
  its Reach is blocked on a walk.
- **A covered stack shifts to a compass heading judged from the stack and the hazards alone, never the caller**, so all
  get one answer; it ignores the tanks (user call). **The heading latches** until it stops clearing, as Overload walks
  with Brundir.
- **Once Brundir is the last one up the raid closes in**, 25 yd from his spot.
- **The ranged stay stacked through Molgeim's phase** (user call) though Static Disruption hits 10-17 there: +75% nature
  adds 5-9% of the healing. They spread only in hard mode's phase 3.
- **Slots squeeze into the arc a rune leaves clear** (`spread-rune`): moving only the covered ones lands a side on one
  point, what Static Disruption wants. Left to the escape, escape and raid spot traded the ranged every 1.5 s.

### Runes of Power

- **A boss's rune is keyed on his designed spot** (live, within 15 yd), never on his buff, which drops as he steps out
  and walks him back in.
- **The tank's answer is his spot, not a second node**: a drag-out node flipped 339 times in one pull. The spot is
  computed from fixed inputs, so the boss ends 5.5 yd off the rune, inside 27-36 yd of the stack for Brundir (casters
  chased him at 39), 11-36 for the others. Straight out, a rune on his spot put him 45 yd off and the ranged walked for
  60 s.
- **The raid's rune** (`SoakRuneOf`): within 25 yd of the stack while Brundir lives, any distance after (user call);
  ≥ 17 from every Rune of Death (user call), the stand then moved off centre to 21. A walker goes only if the rune
  outlives its walk three times.
- **Ranged take it as their raid spot, one mover, not a soak node**; healers stay off it (damage only). Flee, Run Away,
  Blink and Disengage are held there: 12 of 14 traded flee and spot every 1.7 s, 72k down to 36k.
- **Hunters take its far edge**, 4 yd past the centre, since a shot needs 5 yd plus both reaches. **Melee step in only
  behind the boss and inside their range.**
- **Molgeim is dragged through a rune he isn't at**: the tank walks 4 yd past its centre, or he stops 13 yd short. A
  rune the raid refuses draws nobody.
- **Runes, pulls and shifted spots are checked for floor at run time**, as the raid's rune can lie past the probed ones.
- **Steelbreaker is fought on the rune Molgeim leaves** (`IronAssemblyLastRune.cpp`, user call), 22 s at the median, as
  cooldowns are released: the walk to the ring cut the ranged to 85 casts in 10 s against 139. Picked from Molgeim at
  10%, fixed at his death; he stops with his back to it at 11 yd, which fits melee, hunters at 15 and the rest. When it
  ends he stays, and ring, Meltdown point, step out and swap partner go by the held spot. Only a bot tank picks it.
- **Healers leave for the ring one every 3 s from Molgeim's death**, as Static Disruption picks players beyond 19 yd
  while there are any (1 of 315 nearer).

### State and cost

- **One encounter state per instance in a `RaidInstanceState`, never `thread_local`**: per-thread copies gave one pull
  six states, two bots on slot 0 and 71 slot assignments in 4.5 s. Only the encounter tick of a bot in the hall and the
  two resets write it.
- **The reset node drops a slot once all three are at full health, never on leaving combat**: Brundir has no victim for
  16 s of every Tendrils. It reads the store directly, since no tick stamps it between pulls, and never claims the tick.
- **A move per yard of drift restarts the spline**, and a moving bot never casts or kicks: spots are re-walked only past
  twice their tolerance.
- **`CouncilView` is one bot's view of the fight for one world tick**, dropped at the start of its own: a ranged bot
  asks for a member about a hundred times a tick. Members and rune sweeps are the fight's largest cost.
  `IronAssemblyScan` holds only what a bot remembers between ticks.

## Known gaps

- `AttacksFocus` is false for tanks, so a tank's ghoul isn't redirected; no trace shows a cost.
- `meltdownrun` is read only while a tank holds him: a parked carrier whose partner dies turns `nopartner` and walks
  back (once, blast 22 yd off the point).
- On the exact stack point a Rune of Death lands 0 yd from every caster: four died in one pull, moving 0.2-2.2 s late,
  cause unverified.
- Steelbreaker's shifted tank spot has no floor check: up to 36 yd off the stack, the 135° hole at 34. No tank fell in
  21 traces.
- A Rune of Death on the last rune refuses it in a third of the pulls.
- Fusion Punch from full health on a tank with no button left.
- Melee answer a Rune of Death on the ring with the escape alone.
- A ranged that turns down a last rune it could stand on keeps the rune's tolerance for its ring slot, 2 yd or less
  (hunters 0.5) instead of 3 (`ringTolerance`). The user wants this boss left as it is: ask before fixing it.

## Trace

`bosses/iron_assembly.py <file> --help`; `--guide --window <report>...` gives the figures of Test runs. Its banner has
the **hard mode verdict**: Steelbreaker died last; `hdr.cfg.hardmode` alone proves nothing. Don't judge melee uptime by
an 8 yd proximity (it read 2% for melee in range at 9.3 yd): cast rate on the boss is 2.8-3.0/s for melee, 0.93-1.07/s
for ranged.

| Key | Values |
|---|---|
| `alive` | bit 0 Steelbreaker, 1 Molgeim, 2 Brundir; more than one row a transition means the state isn't shared |
| `focus`, `tank`, `interrupt` | target and whether a skull beat the order; a bot tank's boss or why none; the duty for Brundir's cast |
| `spot` | `hold` / `walk` a caster's own stand; `-rune` / `-overload` what shifted the stack; `spread`, `spread-rune`, `spread-floor`, `spread-nofloor`; `rune-power`, `rune-edge`; `wait` a healer not yet sent out |
| `lastrune` | `take` with rune, tank spot and Meltdown point, or `death` / `wall` / `floor` / `ring` / `meltdown` / `late` / `none` |
| `rune`, `meleerune` | the raid's rune: `take`, `late`, `far`, `death`, `floor`, `overload`, `healers`, `boss`, `none`; melee `in` / `walk` / `none:` why |
| `slot` | its index on the ring, once per bot |
| `meltdown`, `meltdownrun`, `meltstep` | `hold` / `nopartner` / `taunt` / `run` / `parked` / `late`; the latched walkers; `behind` / `out` / `clear` / `none` |
| `rez`, `rezdruid`, `reztank`, `rebuff` | `walk` / `cast` / `hold:meltdown` / `none:` why; the latched pair; `cast` / `hold:cast` / `none:` why |
| `punch`, `punchdef`, `spike`, `unheld` | `under` / `safe` and the landing in k; the button; the heal and what it is short by; a taunt-back |
| `aura`, `totem`, `nitro` | the hunter's and shaman's duties; `spread` / `meltdown` |

Overload, Tendrils and Meltdown have no world object and write `haz` circles once a second per instance, with the
spell's radius and the bots' line as two numbers: a death at 22 yd from a 20 yd blast is another bug than one at 18.

## Test runs

Scenario `uld-assembly` ([raid test runs](../../systems/raid-test-runs.md)): the raid drops 40 yd east of Steelbreaker,
and aggro on him pulls all three. **Done** in hard mode only, 8 of 10 clean per design (a kill with at most 5 deaths).
25-man:

| Build | What it changed | Clean | Median |
|---|---|---|---|
| `82c682723`, `891b80df7` | first pass of the rule, then the core merge | 10/9/9; 5 per design, at most one short | |
| `9aed8c1b4` | baseline, 28 kills of 30. Molgeim's phase 94 s, Steelbreaker alone 92 | 9/8/10 | 4:31 |
| `9c5770c57` | the raid's rune at 17 yd and after Brundir. 89 s, then 96, which ate the gain | 50 of 50 | 4:32 |
| `f43c5bc90` | the last rune, casters' stands, tanks hold first. 78-83 s; the rune taken in 17 pulls cuts his 92 s to 68 | 59 of 60 | 4:09-4:14 |
| `0a1cfda74` | that rune from 10 s left (15 before): three takes under 15 s gave 88 s, against 92 refused | 30 of 30 | 4:14 |
