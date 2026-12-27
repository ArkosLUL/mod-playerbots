# Mimiron

Code: stem `Mimiron` (`src/Ai/Raid/Uld/Mimiron/`, one file per job under `Jobs/`), constants `ULDUAR_MIMIRON_*` (written
`…_X` below), prefix `mimiron.`. Core: `boss_mimiron.cpp`. How a rule works is in its code; here is what it is for, what
was tried and what must not change. **User call** marks a choice only the user changes.

Four phases: the MK II, VX-001, the Aerial Command Unit (ACU, "the unit"), then all three stacked. Firefighter is the
hard mode.

## Firefighter

A player presses the Big Red Button before the pull. **Bots do not detect it**: `IsMimironHardModeActive` reads only
`Playerbots.UlduarMimironHardMode`, a declaration that must match what the raid does and holds all over Ulduar ([a
config read is not a gate](../../engine/pitfalls.md#movement-that-silently-no-ops)). The live signal, if ever wanted, is
`SPELL_EMERGENCY_MODE` (64582) on the active mech. **A pull engaged before the button is normal mode**: no Flames, the
MK II awake at ~7.7 s, not ~13. One such raid also killed Mimiron himself, which set the boss `DONE` and read as a kill.

**The fire is the boss**, 20-45% of all damage taken.

| What | Detail |
|---|---|
| Seeds, 34363 | three every **30 s** all encounter, handovers included, 5 yd from three random raid members; the first at ~7.1-7.3 s |
| Chains, 34121 | each adds a node every **5.75 s**, **7 yd toward the player nearest its newest node**, and **stops growing while any player is inside 4 yd of it**. From 7 s into the 2→3 handover each new wave also stops every older chain for good |
| A burning node | carries aura 64561, ticks Flames 64566 for ~3.1k a second inside **3 yd**, never expires |

- **Every floor read is a grid search** (`RoomUnits`), never `"nearest npcs"`, which drops what fails line
  of sight: the closed west door's model covers the alcove of the phase 1 tank spot (blamed by elimination), and ten
  melee stood 33-46 s in fire they could not see. Nor does a target list hold either entry
  ([pitfalls](../../engine/pitfalls.md#things-the-bot-cannot-see)).
- **Only a node carrying 64561 is fire.** The seed never burns and outlives its fire; counted, every seed spot reads as
  two nodes and overrides the dodge's health gate.
- **Where the raid stands is where the fire goes, and that is the only lever over it.** Four things put fire out,
  nothing else does: the Frost Bomb; VX-001's Flame Suppressant (65192, 10 yd round itself every 10 s in phase 2, with a
  51% cast slow, so not a place to stand); one full-room clear (64570) 60 s into phase 1; the phase 3 fire bots.
- **The room clear happens once**, usable at 81-97 s, so the MK II has to die by ~100 s to spend it. Phase 1 now takes
  69-94 s from his wake: re-measure before working on that gap.

### Phase 1 is fought in the west

The MK II is held at `…_PHASE1_TANK_SPOT` (2691.576, 2568.532), 53 yd off centre, ranged and healers camped 21-33 yd off
it, so every seed lands there and not where VX-001 is summoned: phase 1 fire taken within 20 yd of the centre went from
70% to 0%. Firefighter only; normal mode keeps the room centre, the ring and 5.5 yd.

- **Mimiron evades past 80 yd from his own spawn** (2742.53, 2560.99), the encounter's only leash. The spot is 51.5 yd
  from it.
- The camp is **per-bot slots**, rows at 21, 27 and 33 yd, ±38° (a point is [a Napalm
  pile](#napalm-shell-wants-one-bot-per-shell)), at bearing 25° or 345°. Floor there: Z 364.314, clean from 288° to 74°;
  105-255° is off mesh, 90° and 270° sit on holes.
- **Every slot has to see the MK II**, or the bot drops its target and `follow` walks it off ([out of sight is an
  invalid target](../../engine/pitfalls.md#things-the-bot-cannot-see)): the alcove's side walls hide him. Anchors at
  30°/330° hid the worst slot up to 38% of the time, 25°/345° 1.5%, and 2 yd more westward drift brings 34% back. So
  `UpdateCampTurn` turns the whole camp toward the room, never past the room's own bearing, or the two anchors
  cross over. Sliding the camp east buys nothing, as the range shift drags it back. Check sight offline with `navprobe …
  ring … --los-from <boss>`.
- **The wedge never tracks the boss**: chains grow toward whoever is nearest their head, so a drifting camp smears the
  field behind it. It gives ground only as one rigid piece, when its farthest slot is out of casting range: such a slot
  deadlocks (`reach spell` at `ACTION_HIGH` against the formation at `ACTION_RAID`). Range counts both reaches, ~34 yd
  centre to centre; a raw `spellDistance - margin` is 24.5, Napalm's floor ([range and
  reach](../../engine/raid-mechanics-lessons.md#range-and-reach)).
- **The camp's own anchor burns first**, so `UpdateStackAnchor` walks the raid to the cleaner one, with
  hysteresis: a bare "stand on the cleanest" paces the raid all phase. **Decided once per instance, never per bot**:
  twelve bots each picking an anchor is twelve camps.

### The opening waits in the north pocket

**Under Firefighter the raid waits in the north wall pocket from before the pull to the first seed wave, then walks to
its phase 1 spots. User call.** That wave then lands clear of the camp: 250k Flames over phase 1 against 434k. The MK II
wakes at ~13.4 s on a random player within 75 yd.

- `mimiron opening follow hold` zeroes `follow` meanwhile, **not while the bot's master is in the map outside the
  room**: a player walking the raid in or out leads it.
- A live seed ends the wait; seeds despawn once the boss leaves `IN_PROGRESS`, so it is always this pull's. A pull
  without the button under a Firefighter declaration holds the pocket until the MK II wakes.

### An MK II that cannot reach its tank is immune and heals

When a raid creature's chase path to its victim fails, the core sets its cannot-reach flag: from that tick every hit on
it **evades**, and 5 s later it **heals a third of its health per 2 s**. In a raid it never goes into evade mode, the
timer just restarts. The flag clears only on a chase move that succeeds or when the MK II stops to cast, **so a tank
standing in its reach with sight keeps it**: twice in one pull he healed to full, and phase 1 ran 190 s.

- The tank's Shock Blast escape had run west into the door box. So **in phase 1 every flee fan refuses the MK II's
  victim a spot farther from the room centre** than the tank spot plus 7 yd or than he already stands
  (`HolderSafe`). It also keeps him out of the west corridor, where one escape reset the encounter with 24
  of 25 alive; why is open, as the 80 yd leash does not fit.
- A flag naming a bot anyway steps it out of the chase range toward the room centre, so the chase re-paths.

## The Frost Bomb is 30 yd, and it lands in your own fire

VX-001 casts 64623 from 1 s into phases 2 and 4, every 45 s, only at a burning node, **never at a player**.
`NPC_FROST_BOMB` (34149) appears 2.5-4 s later and detonates **exactly 10 s after that**: 65333, **30 yd, 47124 base**
at 25 against a 22-24k pool, a knockback, and every flame it catches despawns. So it is the raid's fire extinguisher
too, and gathering the fire in one part of the room aims it. Healing cannot answer it, walking can: the worst-placed bot
needed 3.3 s.

- **Run 30, stand 32, flee 34.** One radius for trigger and flee stopped bots inside the blast: 13-15 of 25 dead per
  bomb. The last 4 yd clear the knockback and a leg's overshoot. Not `MoveAwayFromCreatureAction`, which does not move
  unless a candidate clears the full 30 yd.
- **The escape fan stops at 90° off straight away**: past it the leg cuts back inside the blast, the last leg before 11
  of 20 blast hits.
- **`mimiron frost bomb guard` zeroes the generic movers and gap-closers within 38 yd**, which walk bots back onto the
  edge. A healer may be out of range of a far tank for the 10 s. Farther out `mimiron frost bomb charge guard` still holds
  a gap-closer whose target stands in the blast: a flames dodge takes melee past 38 yd, and they charged back in.
- **No leg may run deeper inside a live bomb's 32 yd than the bot stands** (`LegBombSafe`; walking out passes),
  slot approaches and the main tank's anchor walk alike. The phase 4 stack follows his escape, so slots land across the
  bomb, and formation and escape alternated for the whole fuse: 57 of 97 phase 4 deaths fell in the 20 s after a bomb.
  He holds where his escape left him, and the stack with him.
- **A phase 4 bomb escape leans toward the MK II's target** (`BombLean`), everyone's but his own: the
  chassis walks with him, and straight-away flees left melee out of every healer's reach (modelled 52 → 13; a melee-only
  or 45°-gated lean 32 and 28). Not while the MK II repairs or is rooted by the barrage. Its legs keep out of the [Shock
  Blast](#shock-blast).
- **A bomb near VX-001 packs the raid because of the melee, not the room**: straight away carries their clump through
  the boss onto the ranged line, where a Rapid Burst hits 13-17. So in hard-mode phase 2 this flee and the [flames
  dodge](#two-dodges-fought-over-the-fire) keep melee off the wedge's sector and the other clump's (the bomb flee: to
  [its own band](#each-clump-escapes-into-its-own-band)), and ranged off VX-001's back.
- **A fan that empties drops the clump screen first, then all of them**: the other clump's line costs one clump a burst,
  the wedge's every ranged bot, the blast kills.
- **A bomb escape gives up fire before a sector**, as its fuse outlives any fire tick: before each screen drops it
  sweeps again refusing only a burning spot, and ignoring the live Rapid Burst cone on a leg of 3 s or more, which the
  aura has left by arrival. The 16 s after the second phase 2 bomb (~51 s in, it catches every melee) held 38 of one
  window's 57 phase 2 deaths. **Known gap**: with a bomb between a clump and VX-001 no own-side spot exists at 34 yd, so
  a merge is forced.

### Each clump escapes into its own band

**A phase 2 bomb escape by a melee or tank refuses all but its clump's band, 30-90° off VX-001's back on its own side.
User call** (`ClumpBandSector`). Screened only on the other clump's slot, both clumps cleared it onto one
bearing after 21 of 28 bombs, and melee Rapid Burst deaths ran about twice as high after those. The bands sit a full
cone apart.

- With no spot in the band it takes the one farthest from the other clump's slot, the wedge screen kept (`frostbomb
  far`). Only the bomb flee holds the band; the flames dodge keeps the slot screen.
- **The band sweep starts toward the healers' centre** (`Phase2BombLean`): with no healer within 41.5 yd for
  half the fuse 13% died, in reach 4.5%. It is snapped to the fan's steps, so it finds a band spot exactly when the
  plain sweep does. What caps its gain is where the healers stand, hence [their
  spread](#rapid-burst-and-hand-pulse-are-60-cones).
- **Rejected**: that lean unsnapped, toward VX-001 or toward the nearest healer, and a reach-first far pass, which
  breaks the bands.

## The dodge ladder and the movement lock

Above `ACTION_RAID`: raid cover, Laser Barrage (+7), Frost Bomb and Plasma Blast defensive (+6), Shock Blast (+5.5),
Rocket Strike (+5), flames (+4), fire bot (+3), Bomb Bot (+2), formation (0), Proximity Mine (−1), approach target (−2).
`ACTION_RAID` already outranks the generic reach nodes, so none needs a multiplier for that.

- **Ties break by push order and the first action returning true ends the tick** ([the selection
  loop](../../engine/action-selection.md#the-selection-loop)): with rocket, flames and bomb all at +4 the flames step
  ended 143-221 ticks a pull against 6-13 reaching the bomb.
- **Relevance picks the action, not the move the lock accepts** ([movement
  lock](../../engine/pitfalls.md#movement-that-silently-no-ops)). Every lethal dodge issues at `MOVEMENT_FORCED`: at
  `COMBAT` the flames dodge had 1,249 moves refused without a trace against 387 issued. Only mines, Bomb Bots and the
  formation stay at `COMBAT`, so a `FORCED` dodge can take a bot off them mid-walk.
- **Equal `FORCED` blocks, so the frequent dodge stands down**: the flames trigger does while Shock Blast, a Rocket
  Strike, the Frost Bomb or a live spray line has the bot, and while its spot is inside the barrage's swept band.
  `…_FLAMES_MAX_HOP` (12 yd) caps its lock for the same reason.
- **The lower dodge is made aware of the higher rather than outranking it**: its leg would lock out the barrage's move
  while the bot stands in the beams, so the fan rejects a destination inside the swept band **at the moment the leg
  lands**. The barrage step in turn avoids rocket, bomb and spray spots unless no radius is clean. Fire stays the gap: a
  step can land a bot in a node with its flames flee `locked`.
- **Interrupt only for what kills.** A bot mid-cast cannot be moved and `MoveTo` still reports success
  ([pitfalls](../../engine/pitfalls.md#a-bot-mid-cast-cannot-be-moved-at-all)). Barrage, Rocket Strike, Shock Blast,
  flames and Frost Bomb interrupt; Proximity Mine does not, being healable, nor does the Bomb Bot step-out, which starts
  seconds before the bomb arrives.
- **A dodge cannot cut a cast it never runs for**: while a bot casts, `PlayerbotAI` yields before the engine and none of
  its triggers fires. So the encounter tick checks casting bots for fire and spray lanes and requests the interrupt
  (`mimiron.castcut`).

### The bearing fan

The hazard flees share one fan, `MimironMover::Flee`: bearings to ±112.5°, each screened against every
hazard.

- **Rockets are a screen too**, or a fire dodge walks a bot back to the marker and its `FORCED` leg locks the rocket
  dodge out.
- **Aim past your own circle** (rocket 0.5 yd, Shock Blast 2), or float noise fails the hop that lands on it.
- **Mine-clear walks first, then any walk**: endpoints alone ran Shock Blast escapes through ten mines. No escape ever
  waits on a mine.
- **Shock Blast, Rocket Strike and Frost Bomb escapes keep their landing while the screens pass it** (`keepsLeg`).
  Picked anew each update, the bearing swung across a mine's edge with every step, or the mover refused the same landing
  as a `Duplicate`: bots turned round 10 times a second and died 10 yd off the MK II. With only 90° to the side open
  they circled a Frost Bomb at 22 yd until the blast.
- **A destination must be strictly further from the hazard** than the bot: past ~120° off the escape bearing the
  geometry turns back inward.
- **Solve the hop per bearing** (`clearRadius`): a radial gap `SAFE - d` reaches the circle only straight away; 136 of
  211 bomb escapes landed short.
- **"Further than I started" is not an escape.** A bearing leaving the mesh comes back as the bot's own feet
  ([pitfalls](../../engine/pitfalls.md#movement-that-silently-no-ops)): three melee logged `shock ok`, moved 0.3 yd and
  died. A candidate must cover half the hop it asked for.
- **A destination must stand on the floor.** Past the room's edge the check finds no ground and returns true at Z
  803.11, and the exact leg flies the bot up for as long as 25 s. A checked point over 3 yd off the room's Z is refused;
  an unchecked one keeps the bot's Z and its path search. A bot whose every path search fails still flies up by the
  generic `MoveAway`.
- **Count the mover's refusals apart from the hazards'** (`locked`, `move`): read as hazard refusals they hid the dead
  flames dodge.
- **The unscreened fallback returns false (`unsafe`)** when it would land in a live Shock Blast (every flee but the
  escape), a Frost Bomb, a rocket, the barrage cone or a spray lane: better in fire at ~3.1k a second with the lock
  free.
- **Only the flames dodge's fallback picks the least burn**, as straight away ended 15 of 32 legs in a node. Every other
  flee keeps the straight one: for the Bomb Bot and siren only that bearing reaches the radius.

## Two dodges fought over the fire

Bots were not walking into fire, they were stuck in it: the damage is in the 5-14% of exposures that run 5 s or longer.

- **`avoid aoe` is vetoed** while hard mode is on and a construct is in combat: it hops 3 yd, reports failure and shares
  `FleePosition`'s 1 s cooldown with every other flee ([its traps](../../engine/pitfalls.md#things-the-bot-cannot-see)).
- **The hop is a ladder** (3, 5, 7, 10 yd), the first rung clean of the whole field taken. A fixed short hop lands on
  the chain's next node; a fixed long one found no clean bearing four times in five and cost melee two thirds of their
  time in range.
- **It dodges only when it pays**: two or more nodes **or** health under 60%. One node leaves a healthy bot seven ticks
  while the round trip costs 24 yd of uptime. If fire per living bot per second in phase 2 climbs back above ~356, the
  threshold is too low.
- **A standing bot leaves at 80%**, since healers held parked bots above 60 and one node never ended; **with nothing
  attackable at any health**, as it costs no uptime. A walking bot keeps 60: it is on its way out, and a `cross` at 75
  must not be thrown back by its tick.
- **Burning is 3.5 yd, standing is 5**: 95% of hits landed within 3.0 yd, and counted at 5 most dodges came from
  full-health bots between two nodes. Destinations keep 5.
- **The dodge leaves toward the bot's slot or target**, away from the cluster's centroid, not the nearest node. For a
  melee that bearing runs through VX-001 onto the wedge's half, so in hard-mode phase 2 it takes the bomb flee's [sector
  screen](#the-frost-bomb-is-30-yd-and-it-lands-in-your-own-fire).

**No walk may cross fire**, or a clean slot behind a burning band sends bots through it and the dodge throws them out
the far side. That alone empties the formation once fire fills the room, so `ApproachesOf` plans, for
trigger and action alike:

- `substitute`: **outside phase 1** a burning slot gives way to the nearest clear point within 12 yd that keeps 5.5 yd
  off every raid member. A bot already on clear ground within 6 yd stays put, since a stand-in moves whenever the fire
  grows.
- `cross`, ahead of any detour: at 75% health or more, straight through up to 4 yd of burn (one tick), **never two burns
  at once**, the node it starts in counted.
- `detour`: one waypoint. Only a candidate with no path hands over to the next, or the bot swaps waypoints mid-leg.
- Mines: a leg within 2.5 yd of one detours. The straight walk is the last candidate, past one mine at most and at 70%
  health or more, else nothing (`none mines`): one blast is 42-49% of a healer's pool.
- `stranded`: over 30 yd from its goal with none of these, at 75% or more, the leg that burns least, mines still
  refused. Held, bots sat out the walk-in and died in phase 2's opening seconds (16 of 26 phase 2 deaths).
- **Phase 1 keeps holding, `stranded` included**: its camp leaves fire by switching anchors, and a stand-in between 6 yd
  rows is a Napalm pair.

**The dodge works; the generic movers undo it**: 30-45% of their legs ended inside a node against 3-4% of ours. Two
answers:

- `mimiron fire hold guard` zeroes them for 2.5 s after the bot's last accepted flames dodge or spray step, and while it
  stands in a spray line. **A hold, not a veto**: fire covers a third of the floor in phase 3, so gating on fire being
  near would strand the raid. The price: in a handover bots lag a master who walks the raid. Its stamps live outside
  `MimironFightState`, which is reset while nothing is attackable, or the hold never reaches a handover. **That reset
  keys on the constructs, never on the calling bot's combat state**: one bot dropping combat is not a wipe.
- `mimiron approach target action` picks a clear spot in the bot's own range, because melee stood in fire as much as
  their target did: the exposure is the add, not the walk. Only destinations are screened: walking through a node costs
  a tick, standing in one the phase. **Bots the formation places are left out**, or it walks them back.

**It has to be a node, not a screen inside `reach melee`**: re-registering that name for Ulduar would replace it for
every bot in every fight ([registration](../../engine/action-selection.md#registration)).

## Shock Blast

63631 is a **4 s cast** every 30 s: 100000 base against 22-30k pools, reach **15.2 yd**. One cast killed 11 of 25.
Trigger and flee test 18 yd centre to centre ([range and
reach](../../engine/raid-mechanics-lessons.md#range-and-reach)), outside which the 22 yd ranged ring always is. The tank
flees too, to 20 yd.

- **Melee stop at 17 yd and hit until they have to go. User call** (`ShockWaits`): they leave once the cast has only
  their run plus 1.2 s left, on average ~2.7 s before the blast. **At once with anything in the way**: fire, a mine, a
  rocket, a spray lane, the barrage. Their reach is `MimironFloor::shockReach` (16), or the fan refuses a landing at 17.
  Fire dodge and charge guard read the whole cast (`ShockUp`), waiting or not. **While they wait the formation walk is
  off too**: their phase 4 slot is inside the circle, so it would walk them out to a stand-in at once, and a third of
  them stand over 5 yd from it. The encounter tick cuts the cast of a melee who has to leave.
- **The escape holds the tick until the blast**, also once clear, or a warrior that finished its flee charges back
  under the cast. Once clear **only melee keep holding**, unless a rocket dodge is due; ranged and healers go back to
  work rather than lose 4 s in every 30.
- **`mimiron charge guard` is the backstop**: inside the windows a hit actually kills through it zeroes every
  gap-closer, Killing Spree by name (it teleports, and killed the same rogue in every barrage it fired in), and `reach
  melee` by name ([why by name](../../engine/pitfalls.md#movement-that-silently-no-ops)), as melee have no mid-phase
  slot to hold them. The other reach nodes stay, or ranged and healers are stranded out of range. Mines and Bomb Bots
  are deliberately not windows.
- **Nothing may walk into the circle** (`ShockSafe`), the escape's own destination included. A phase 4 bomb
  escape is picked before the cast and locks the shock escape out, and all 7 hits on such legs killed. So in phase 4, MK
  II alive and not repairing, the bomb fan refuses any leg through the 18 yd for a bot starting outside, cast or not
  (`FleeScreens::chassis`); one already inside flees as before.
- **An escape can end out of sight behind the alcove's walls**, where the target drops ([out of sight is an invalid
  target](../../engine/pitfalls.md#things-the-bot-cannot-see)) and every approach needs one: melee idled 55-75 s. So
  `AttackKillTarget` walks a melee bot back into sight. **Guards block by action name and miss a walk inside
  that action**, so it yields itself where `mimiron approach target action` does.
- **With every bearing refused it sweeps again with fire allowed**, then aims at the bot's slot or the room centre,
  never at a slot inside the circle.
- **A mesh trap at (2688.45, 2580.02)**: holes at 112° and 135°, and with the MK II at −49° straight away is dead centre
  between them. The per-bearing fan passes it.

## Laser Barrage is a 104° cone, not a beam

The single most load-bearing number on this boss, and it contradicts every public guide.

| Spell | Detail |
|---|---|
| 63293 | the damage: **20000 every 250 ms**, a **104° cone** (±52°), 50000 yd, so **distance buys nothing, only bearing** |
| 63297, 64042 | **no damage**, they place the two beam visuals; read as a beam width they produced the old dodge |
| 63414 Spinning Up | a **4 s channel** on VX-001, 30 s into the phase, then every 60 |
| 63274 / 63300 | the barrage, a 10 s aura on VX-001 |

- **Check `acore_world.spell_cone` before trusting a target type here**: the core reads it first and falls back to the
  target type only without a row. The Rapid Burst and Hand Pulse rows are 60, as measured. The 63293 row says 10, which
  traces do **not** bear out and cannot settle, since the beam leads VX-001's visible facing by up to 42.6°.
  `…_BARRAGE_HALF_ANGLE` stays 52° until something measures the beam.
- VX-001 is repointed every tick at NPC 33576, which laps the room. **World DB update `2026_08_10_00.sql` spawns it;
  without it the cone never moves**, and the dodge falls back to a static wedge round VX-001's facing (`sweep = 0`):
  running a sweep that is not happening would walk the raid through the beams.
- **Test the channel, never `HasAura(SPELL_SPINNING_UP)`**, which is never true on VX-001: keyed on it one kill lost 12
  bots. Clamp `GetCastTimeRemaining` at zero; it goes negative on the last pass.
- **Aim where the cone will ignite, not where the boss points**: 33576 travels 42.6° during the windup
  (`ReadBarrage`, recomputed each tick from world state so every bot derives the same cone).
- **The orbit**: clockwise, 33.8 s a lap, **10.64°/s**, 106.4° per barrage, 110-116 yd out. That rate holds only for a
  VX-001 at the centre: from 30 yd off it swings 8.3-14.7°/s, so predict 33576's position rather than budget for the
  error.
- **Never fold the band to (−π, π].** Sweep plus clearances is ~240°, so barely a third of the room is safe, and a
  signed fold reported the far side safe under the beams. Measure clockwise in `[0, 2π)`.

### The dodge

It is **selective**: bots outside the swept union never move. Ranged rotate at constant radius. The direction is chosen
on **time spent inside the cone**, not distance:

- **More than 52° clockwise of the centreline: clockwise.** Turning back walks into the cone.
- **Inside it: whichever edge is sooner.** Counter-clockwise the sweep helps, clockwise it works against the bot.
- **Counter-clockwise of it: counter-clockwise**, as the sweep is already carrying it clear.
- **During Spinning Up the sweep helps neither way**, and clockwise commits a bot to outrunning the sweep round the
  whole band: in one barrage 10 of the 11 that died had gone clockwise. So an `inside` bot exits counter-clockwise
  whenever it fits before ignition less 0.5 s, else by the near edge; `ahead` bots keep clockwise.

What must not change:

- **The step size is not a safety dial**: simulated, 40° down to 10° all give zero hits, and smaller is worse under a
  moving apex. Every failure needs the apex dragged about under the raid, so it cannot be tuned away. Past 38 yd from
  VX-001 a bot cannot out-turn the sweep.
- **The melee ring holds the apex still, which makes it load-bearing for the whole raid.** VX-001 does not chase inside
  `Unit::GetMeleeRange` (9.83 yd), so every melee, the phase 4 main tank included, orbits at its reach (7) plus 1,
  inside `reach melee`'s 9.25, and keeps swinging. The old 14 yd floor left them idle. One left wide steps back in **on
  the bearing it holds**.
- **The margin is 15°**: the cone turns 2.7° per tick, so 12° was one reaction interval. The **24 yd cap** on the arc
  spread keeps the worst rotation inside the 4 s window.
- **Bounded steps of at most 40°, above a floor radius** (ranged: reach + 6): creatures are absent from the navmesh, so
  `MoveTo` draws a chord through VX-001, across every bearing the cone covers.
- **A cone hits anything within ~2 yd of the caster's centre at any bearing**
  ([pitfalls](../../engine/pitfalls.md#arc-and-geometry-defaults)): a bot 1.72 yd from it, 180° off, died in two ticks.
  So 3 yd is refused at any bearing, and a clear bot inside it steps straight out, unscreened: the beams are certain, a
  marker on the ring is not.
- **Other movers stand down for the window**, the approach node and the unstacker for everyone, `set behind` and `tank
  face` for melee: the unstacker once walked five holding melee into one band, all dead in 6 s.
- **Radius is the free parameter, so it dodges fire and mines**, but **no hazard ever refuses the step**: the cone kills
  in a tick. Melee give ground inward only, to 5 yd, or the orbit runs through VX-001's model.
- **In phase 4 a step with no mine-clear radius shortens its arc**, as the mines land on the ranged ring. It then shifts
  radius by at most its chord: a 10° step with an 8 yd shift turns slower than the sweep. Melee still cross mines: their
  ring's shifts cannot get round them.
- **The fire dodge keeps running for every bot the cone does not own**: one window killed 13 bots to Flames while told
  `clear` or `hold`. **The spray and siren dodge never defers to the barrage**, which takes the tick whenever it moves
  the bot, and the fan refuses the band at landing.
- **A burning band edge is not a place to stop**: a holding bot there finds every fire-dodge bearing refused, and 8-11
  died in 15 s. A walk ending on one carries on into the safe sector to the first clean bearing, and a clear bot in fire
  walks the ring to the nearest (`refuge`, above the fire dodge). **Open**: phase 2 melee pinned between beams and fire
  die with every bearing refused.

## Raid nodes resolve bosses by entry, not by threat

`"find target"` walks only the bot's own threat list ([pitfalls](../../engine/pitfalls.md#things-the-bot-cannot-see)),
and VX-001's phase 4 `SetData` calls neither `DoZoneInCombat()` nor `AttackStart()`: a bot that never damaged it got
`nullptr` and **the Laser Barrage dodge never ran for it**. Every Mimiron node resolves through `GetUldUnitByEntry`.

- **Targets are set directly, never through a raid icon**, which is group-global and failed whenever a bot's `rti`
  string differed; the skull is for a human leader only. `mimiron target guard` leaves `attack rti target`, so a
  player's mark still wins. In phase 3 a tank with no bot duty (25-man's main tank, a third tank) takes the nearest
  Assault Bot off a non-tank, or him once no Assault Bot is up (`LooseAcuFocus`).
- The current target stays unless something strictly more urgent is up, or churn keeps resetting swing timers. **Entries
  a role must not touch are left out of the list, not refused after the pick**, or a refused one nearest hides a valid
  one further away.

## The two adds need opposite answers

**Proximity Mine (34362)** cannot be attacked, targeted or seen by pathing. It arms after 2.5 s, blasts when a player
comes inside **1.9 yd** (66351, **3 yd**, 9-10.8k) and goes off at 35 s. Ten land 15 yd from the MK II 8 s after every
Shock Blast, short of it at a wall: at the west edge seven hit the melee stack, six dead.

- Every Mimiron move screens its destination for mines **except the barrage dodge**, where the cone kills and a mine
  does not.
- **Screen the walk the bot takes**: the navmesh path bends round holes, once through two mines the straight line
  cleared. Only for the winning candidate, never in a loop (`PathMineSafe`).
- **Avoid tightly, and rank it last**: ten mines leave no clear ground at a wide radius. The step takes the *nearest*
  clear spot, with no unfiltered fallback. **A mine must never cost a dodge, a taunt or a core delivery**; some hits are
  the intended price.
- **Trigger, step and screen read one ground distance** (`MimironFloor::mines`), or step and formation trade the bot:
  `FindNearestCreature` adds both reaches.
- **Melee step only off a mine underfoot** (2.5 yd), as mines land where they have to stand: at 3 yd it cost all of
  melee uptime to save ~120 dps. **Between phases they dodge at 3 yd too.** "Melee" includes the tanks.
- **A barrage stops the mine step only inside its swept band**, or phase 4's fresh mines stay under the bots.
- Open: mines did 251-418k of phase 1 damage, as `set behind` and `reach melee` put melee on them.

**Bomb Bot (33836)** runs **8.0 yd/s against a player's 7.0**, has ~66k hp at 25 and detonates 5.5 yd from its victim:
63801, 5 yd round itself, 19.7-25.5k, which kills a caster from full. Its target is plain threat. Ranged kill it first.

- **The chase target decides who shoots it**: a chased ranged DPS cannot leave, so keeps shooting; a chased healer,
  melee or tank kites it, except the bomb tank. Trigger and priority list must read the same chase, or each defers to
  the other. One out of `SpellDistance` is no target, as chasing it abandons the mech.
- **The blast goes off round the bomb, a few yards short of its victim**, so everyone else keeps 8 yd off the line
  between them. A disc round the target left the bomb's side open, and `MoveAwayFromCreatureAction` ran 30 yd along the
  chase.
- **The step cannot reach the two blasts that kill**: a chased ranged DPS's own (dead in 21 of 33 chases, a tank in 2 of
  13), and a bomb that spawns within 5.5 yd of its victim, which nothing answers.
- **So the off-tank takes every Bomb Bot. User call** (`IsBombTank`, phase 3): on `p3bomb`, 12 yd off the unit's
  ground point between two add arms, he taunts each and stands in the blast. **12, not 10**, so the blast stops short of
  the pile under the unit. The spot must stay clear of melee, hence `mimiron bomb tank hold`. The cost: he no longer
  picks up phase 3 adds.
- **A bear bomb tank stays in caster form unless made to shift** (`mimiron bomb tank form`): his party heals take him
  out of form, and Growl failed on every bomb. **Deafening Siren silences his taunt**, all 112 failed ones in 60 pulls,
  so the [siren screen](#emergency-fire-bots-are-kept-and-dodged) covers him too.
- **It is the one Mimiron add that takes a snare** (immunity set −263; the Assault Bot's −285 carries them all).
  `mimiron slow bomb bot action` snares only a bomb the bot is already shooting, over **15 yd from its own victim**;
  closer, damage is the better global. Roots are deliberately absent: they break on the first hit ([CC breaks two
  ways](../../engine/raid-mechanics-lessons.md#crowd-control-and-threat-on-adds)).

A main-tank `unit->Kill()` on both adds, gated on `BotCheatMask::raid`, was removed.

## Rapid Burst and Hand Pulse are 60° cones

**Rapid Burst**, phase 2 only: every **3.6 s** a Burst Target (34211) is parked where a random player stands and VX-001
casts **63382 on it**, six ticks (64531/64532) in 3 s along that line, fixed however the player moves. **No player
carries 63382**, so a read keyed on a member's aura sees no cone. 60° is measured: 74-83% hit to 30° off the line, 9% at
30-40°. **Hand Pulse** (64348/64352, 64536/64537 at 25) is the same cone, every 1.75 s in phase 4 at a random player.

- **There is no step.** One was built and removed: it saved ~700 damage a cast while its legs held the lock against the
  lethal dodges. What stays is a screen, no destination inside the live cone, without margin (it is 100 yd deep, so any
  dodge can walk into it); a bot in it waits the 3 s out.
- **Only the layout helps against Hand Pulse**: melee opposite the wedge cut 5.56 bots a cast to 4.45. Ranged over 240°
  would give 3.31 but put more of the raid in every barrage's band.
- **Healers take the wedge's front row (18 yd), spread across it, in phases 2 and 4. User call.** From the outer row 105
  of 541 melee Shock Blast escapes had no healer within 41.5 yd centre to centre (`Playerbots.HealDistance` 38.5 between
  edges), from the front row none, and a cone holds two healers at most. **A 20 yd row was rejected**: a quarter fewer
  flights from Shock Blast for a tenth of the reach.
- **Phase 4 runs out of healer mana**: once two of four healers are dead or dry, Hand Pulse kills. So under Firefighter
  healer priests hold Hymn of Hope until phase 4 (**User call**) and Shadowfiend from the 2→3 handover until phase 4;
  shadow priests keep theirs. Open at 10-man: a long phase 3 leaves the disc priest dry, holding Hymn.
- **Under Firefighter the melee stand opposite the wedge, in phase 2 in two clumps. User call** (fix how, not whether):
  a bot in the other group's line takes every burst aimed at that group, 21-39% of the damage. The clumps sit ±45° off
  VX-001's back as the **wedge centreline** sets it, never its facing, which turns to each Burst Target. Bursts reaching
  both halves fell from 76% to 25% against one arc. A clump is one fire target, though, so the dodges [keep to its
  sector](#the-frost-bomb-is-30-yd-and-it-lands-in-your-own-fire). Phase 4 keeps one arc, without the main tank.
  **Rejected**: six fixed phase 2 spots, which stacked the raid into three clumps.
- **The ring centres on the mech, not the room**, or a few yards of drift put the far half out of casting range, where
  `reach spell` deadlocks against the formation and ranged stop attacking. **Recovery is a rigid translation, never a
  per-slot clamp**, which deforms it into a clump. Every input is group-global, the config distance read directly and
  not through `PlayerbotAI::GetRange`, so each bot derives the same anchor, never over 40 yd off the room centre, where
  the floor is proven.
- **Phase 1 drift is fixed at the source**: the main tank's normal-mode slot is the room centre, where the script
  charges the MK II to, so he drags it home after every Shock Blast. His slot is exempt from the hazard screens in
  phases 1 and 4: the MK II parks on its own mines, and a tank refusing to stand in one never returns. Only a leg into a
  live Frost Bomb or rocket marker holds his walk.

## Phase 2 is a healing race, and Heat Wave is why

VX-001 casts Heat Wave (**64533) every 10 s**: raid-wide, unavoidable, 23-24% of phase 2's intake and up to half. **Do
not re-investigate it.** Four healers top out at 26-31k/s standing against 28-34k/s of intake; nothing one-shots, the
raid runs out of health. **Fire and Rapid Burst are the only avoidable slices**, and **a walking healer heals at a third
of its rate**.

- **The 15 s after each barrage is a schedule, not luck**: VX-001 banks its events while casting ([reading a boss
  script](../../engine/raid-mechanics-lessons.md#reading-a-boss-script)), so Heat Wave, Rocket Strike and Frost Bomb all
  land **within 0.5-4 s** of it, more than the raid can heal.
- **So the formation walks during the barrage**, whenever the bot's spot **and** its slot are outside the swept band.
  **That leg must stay at `MOVEMENT_COMBAT`**: a `FORCED` dodge taking the bot off it is what makes it safe.
- **Divine Hymn and Power Infusion wait for the storm** (`mimiron storm cooldown hold`, phase 2, both modes, until six
  are at 45% or less): they went out as phase 2 opened and sat it out on cooldown. Aura Mastery stays free. Tranquility
  never fires: it is out of the default resto set and heals only the druid's party.
- **In phase 2 Divine Sacrifice goes by the clock, at any raid health. User call** (`Jobs/MimironRaidCover.cpp`): −0.7
  and +11.7 s off the end of the first barrage, just ahead of the two Heat Waves. It halved the storm's deaths; at +6 s
  it covered the quiet gap. Healer paladins cast before tanks, never the ret, only at 50% health or more, and the job
  drops the 30% damage transfer at once. `mimiron sacrifice hold` keeps the class node off these paladins until phase 4,
  except from the second slot's close to the end of phase 2, when the low-health hold applies, as it does to every other
  paladin in phase 2.
- **Not in phase 4**, where the class node casts freely: clock slots killed as many a pull and left the earlier Hand
  Pulses uncovered (7 dead in one kill).
- **Heroism goes in phase 4, 15 s in**: Berserk at 10:00 allows one window, and haste does nothing for a raid running
  from the opening Frost Bomb.
- **Two gates had to move for any lust window.** `HoldBurstUntilTankEngagedMultiplier` waits for a tank to hold the
  boss, and VX-001 never takes a victim, so `NoTankCanHoldBoss` exempts it ([burst
  gate](../../systems/consumables-and-burst.md)). `UlduarBurstWindowMultiplier` keys on selectability, or lust leaks
  between phases: a plain `FindNearestCreature` finds the MK II, which the core never kills (parked unselectable at 0.1%
  through phases 2 and 3).
- **A clean arena buys the opening of phase 2, not the phase**: 53-85% of its Flames damage came from seeds landed in
  it. **Mana is a problem only once it runs long**: healers were dry ~100 s into both phase 2 wipes. **Open**: healers
  die before or early in phase 4, for scattered causes.
- **Open**: the raid meets phase 2 as one clump. Rapid Burst is scheduled at **0 ms**, so the first cones hit everybody,
  365-568k in 10 s, and the shape forms only once VX-001 is off the chassis. Under Firefighter it walks [12.75 s
  early](#the-phase-handovers-are-a-minute-of-wasted-time).

## Phase 3 wants a wedge, not a ring

The add pads (GO 194740-194748) sit on **three arms** at 180° and ±59.4°, 17-40 yd out, so a ring parks lone ranged in
an add's path. Ranged and healers fill the **east wedge**, the one direction nothing walks down, outward from 18 yd.

- **Melee get a slot only when they have nothing to hit**: `p3melee`, the room centre, on the walk-in; `p3pad`, on the
  [beam](#the-magnetic-core-needs-a-carrier-that-walks) of the next Assault Bot, with no Assault or Junk Bot alive;
  `p3land`, under the unit, from a core's use to the landing. Of the tanks only `p3tank` and the [bomb
  tank](#the-two-adds-need-opposite-answers) get one in the phase, both with their chase vetoed: on inner rows `reach
  melee` and the formation deadlocked and no swing landed. No phase 3 `disperse distance` either, as the slots do the
  spacing.
- **Spacing is what to give up, not range**: a Bomb Bot catching two bots is cheaper than half the raid unable to cast.
  Below ±60° a 25-man ranged group won't fit.
- **It is anchored on the room centre and never slides onto the unit**, which chases its threat target, a wedge bot, to
  30 yd: raid and boss once circled the room together. It shifts rigidly and only for range, sticky, or every slot
  slides with each yard of drift. The phase 1 camp keeps the plain shift, or its middle row slides inside Napalm's
  floor.
- **No standoff shields it from Bomb Bots**, which spawn on the unit's ground point: pushing `…_PHASE3_MIN_RADIUS` past
  18 buys nothing. **The unit does attack**: Plasma Ball on its victim every swing.

**Under Firefighter every live phase wants the wedge** (`hmwedge`, on the mech), because of fire: a 360° ring drags 25
chains outward until it is everywhere, while in one sector they converge, the 4 yd freeze bites and the Frost Bomb lands
there. It costs nothing in Rapid Burst.

- **It gives way to the Laser Barrage**, as a wedge overlapping the band cannot be walked out of once the beams ignite:
  re-aimed onto the safe sector's bisector at most once per barrage, and only while VX-001 is **still spinning up**.
  Once lit, the bisector moves every tick and would walk 25 bots round the room under the beams.
- **Once the beams stop, a phase 2 re-aim leaves fire. User call** (`SettleWedgeOffFire`): on burning slots
  ranged get no approach and pile up, and two Rapid Bursts on such a pile lost a phase 2. Once per re-aim and at least
  10 s after it, so a gap between channel and aura never reads as beams off. Phase 2 only.
- **That turn is capped at 90°**: the whole back line walks it in the post-barrage storm, and past ~75° swaps sides with
  the melee through VX-001. 126-140° turns cost up to 12 dead, 52-102° none. The turn is not what cascades phase 2:
  deaths ran the same either side of 70°.
- `p3wedge` keeps the fixed east bearing: phase 3 has no barrage, and adds on the other arms. If fire still fans out,
  `…_PHASE3_WEDGE_HALF_ANGLE` is the knob. **Normalise per-tick figures by the living count**: a raw rise from 1 victim
  to 3 was a raid the bomb had cut to 7-10.

### Disperse distance

**The invariant: `…_PHASE3_SPACING` (6) > `…_DISPERSE_DISTANCE` (5.5) > Napalm Shell's 5 yd.** At exactly 6.0 every bot
on its slot was judged too close: `CombatFormationMoveAction` shoved it off and the arc spread walked it back, unseen in
the verdict stream ([pitfalls](../../engine/pitfalls.md#things-the-bot-cannot-see)). Ranged lost 13-17% of output.

- `mimiron formation guard` zeroes `combat formation move` on a slot. It must not catch `TankFaceAction`, which derives
  from `CombatFormationMoveAction` and does real work. A bot with no slot keeps the unstacker, and phase 4 sets
  non-tanks to 4.0: Hand Pulse leaves nothing to sidestep, only not bunching up.
- `DisperseDue` exists because the movement layer resets the value. It compares the constant, never
  a literal: a stale `!= 6.0f` left the latch open and ranged cast nothing for a whole phase 1 ([latch
  trigger](../../engine/action-selection.md#the-selection-loop)).
- **Every node that sets or resets the value returns false**: true at `ACTION_RAID` would starve every cast, heal and
  lower node.
- **Mimiron is the only raid strategy that writes it, and owes every later encounter a reset**
  (`ResetDisperse`; [state does not cross
  objects](../../engine/pitfalls.md#state-does-not-cross-objects)), in his fight and between pulls: a wipe before any
  other boss's pull, a kill before `DONE` shuts the row. It also clears a `disperse` a player typed inside Ulduar. The
  same leak carried `mimiron.slot` notes into a Thorim trace, never followed up.

## Phase 3 is the DPS check

Berserk comes 10 min from the pull. The 13 s before phase 1 and the handovers take ~117 s of it, leaving 45.3M in ~483
s: **94k sustained**, before phase 3's adds (~5M). That is 1.3 times stock health
(`AC_DUNGEON_SCALE_STAT_MODIFIER_RAID_BOSS_HEALTH`) and Emergency Mode's 25%, which a trace's `mhp` misses. On the [done
build](#test-runs) the phases run 69-94, 68-103, 98-210 and 88-170 s, and every body lost costs the clock.

- **The time goes to the adds, not the handovers**: only 54% of one phase 3's output reached the unit, which loses
  ~0.11%/s in the air and 0.60%/s grounded.
- **Until its first landing ranged DPS shoot the unit, Bomb Bots first. User call** (`AcuOpening`): melee waiting on the
  pad kill the first Assault Bot alone. If that one still lives 40 s in, ranged go back to the adds; the second, up
  at 40 s itself, never calls them. Not at 10-man while the main tank holds Junk Bots.
- **From 4 Junk Bots alive melee clear the pile first, and finish the one they are on; the rest keep the core source.**
  Unkilled the pile did 627k in one phase, more than the fire. A grounded unit outranks both for melee and ranged DPS.
- **At 10-man the main tank holds the pile. User call** (`IsJunkBotHolder`): untanked, 8 of one window's 12 wipes
  followed. He stays on `p3tank`, where they walk to him; leaving the unit costs him threat on it. Melee take any Junk
  Bot on the main tank, a real player included, ahead of the Assault Bot; ranged keep the Assault Bots. 25-man keeps the
  4-alive rule.

Open: **the MK II's opening swing** goes to a random raid member with the tank 24-34 yd off, and once one-shot a healer.

## The Magnetic Core needs a carrier that walks

The Assault Bot drops one (46029) every 30 s with the unit up; the corpse lasts **25 s**, the item **60 s**. Used, it
puts 64436 on the unit 3.8-4.4 s later: **20 s at +50% damage taken**, ~19 of them on the floor. Every add timer slips
**23 s**.

- **The carrier** is the first alive non-tank melee bot in group order; by any role it was usually a ranged bot never in
  loot range. A living real player who holds a core, or has since the last handover, takes the job and every bot stands
  down, even one holding a banked core.
- **`TakeCore` hands the core over because bots cannot loot in combat.** It asks what a player would: kill the
  bot, stand on the corpse, have bag room. **One per corpse**: on every visit it once gave 32 cores off two corpses.
- **One core per landing**: a second 64436 replaces the first, the unit bounced for 26 s and no add came for the rest of
  the phase. Nothing is visible between use and aura, so `…_CORE_ARM_MS` stamps the use, per instance so a new carrier
  inherits it. The check for a live 34068 stays, for a core a player placed.
- **Bank two and chain them, for one 40 s window.** The carrier holds the first until the second is in the bags, the
  held one has under 10 s left, the unit is at 40% or below, or the next Assault Bot or its beam is up, as a landing
  only delays one still to spawn. **Those end the hold, never the fetch**: empty bags fetch at any unit health, or it
  sits at 16-23% until Berserk with four corpses unlooted. **The chain needs a latch**: one core left of a pair reads as
  a bank of one. The wait is under the unit, not where the last corpse fell.
- **The beam** is trigger 33856 on one of the three Assault Bot pads (`AssaultBeam`): there 1 s into the phase and every
  30 s after, its bot 8 s later on the same spot, on a timer of its own that a landing does not delay. The same trigger
  serves Junk and Fire Bot pads, so **the pad tells them apart**: the beam spells (63292, 63294, 63295) are auras the
  server never logs, and no trace can prove a read of them.
- **The fetch walks through fire**: while one is due the fire dodge waits for the 60% health gate alone, as it had
  thrown a carrier back until three cores rotted. Open: the spray escape and other dodges taking the lock can still keep
  it off a corpse.
- **Who hits it**: melee, pets and ranged DPS, a Bomb Bot in casting range first; never healers, and nothing sends the
  tank. **Outside the window melee wait** (`p3hold`), or `reach melee` walks them under the airborne unit into the fire.
  **From a core's use they leave every target and go under it** (`CoreLanding`): each second the average melee comes
  late costs ~1.4% of its health.
- **The core grounds the unit where it already is, and the main tank decides that**: it chases its threat target to
  within 30 yd, and one pushed-out tank left 7-12 of 25 out of range. `p3tank` pins him to the room centre, his `reach
  melee` vetoed while the unit is airborne, both modes. That pins the tank, not the unit: it sat on ranged 22-45% of
  phase 3.

## Emergency Fire Bots are kept and dodged

Three every 45 s, the first ~8 s into phase 3; a core landing postpones them. They never attack. Every 15 s each walks
to the nearest Flames (Spread) and fires **Water Spray 64619**: it douses flames and hits players in a line, 15 yd long
and ~2.3 yd each side, for **23-26k** at 25 (15-21k at 10) against a 22-24k pool. **It is instant: no cast to see.** The
25-man bot (34148, ~63k hp) also carries **Deafening Siren 64616**, a 10 yd silence.

**Nobody kills one in phase 3. User call**, as is the cull from the phase 4 handover on. Each puts out fire, and a stray
spray is cheaper than pulling anyone off the rendezvous. Culls were measured: an early one spent 7% of phase 3 output,
and keeping two left a permanent cull while fire grew. One with no flame within 150 yd never sprays. Nine to fifteen
alive would say a cull was right after all.

- **The phase 4 handover kills them**, after any leftover Assault, Junk or Bomb Bot, **and the cull runs on through
  phase 4**, since a leftover add can hold the whole handover. Kept there they cost the kill 15% of its damage, and
  nothing summons more in phase 4. Held melee and healers leave them alone, or a far one walks a healer off its row.
- **Keeping them out of Mimiron's picker is not enough**: the bot tank killed both on its own, so `RaidUlduarStrategy`
  excludes the kept set in `AppendTargetExclusions`.
- **`mimiron fire bot aoe guard` reads the spell, not the threat type**
  ([why](../../engine/raid-mechanics-lessons.md#crowd-control-and-threat-on-adds)), and holds splash within **12 yd** of
  a kept bot; 30 switched the raid's AoE off for all of phase 3. Heals are left alone.
- **Water Spray one-shots, so its escape comes before the fire**: the flames trigger stands down inside a live line, as
  the ladder cannot do it, and the escape drops the ground-fire and siren screens, since where lanes cross every
  near-side spot lies in another. Crowded lanes need its longer rungs (8, 12 yd).
- **A flames leg must not hold the spray escape**: with the bot in a lane it lowers a flames booking to `COMBAT`, **only
  while that is still the bot's last**, so a higher dodge's never yields.
- **The spray has to be predicted**: the facing shows the line only as it fires. The lane toward the nearest spread
  flame, read 2 s ahead, held 13 of 14 victims. A lane jumps when a spray puts out its flame, so a destination is judged
  wider than the bot's own spot.
- **A bot that sprayed in the last 3 s has no lane** (`SprayRests`): it stands 5 s after each spray, and every hit
  falls at the moment of the cast. One that has not sprayed yet, or a state not read, keeps its lanes. The siren never
  rests. `MimironScripts.cpp` hears the cast.
- **The siren needs a stand radius past its run radius** (17 against 13): a kept bot walks to the next flame, which is
  in the wedge. The screen is for casters, healers and the bomb tank, at 25. Its dodge never interrupts, since losing a
  cast to leave a silence defeats the point, and leaves alone a bot already walking clear.
- **Frost resistance works on Water Spray since core `c1c9ff79b`, so a second paladin runs Frost Resistance Aura in
  phase 3**: 20.4% off against Gift of the Wild's 9.6%, only the higher of which counts. **A lone paladin keeps fire**,
  22-31% off the Flames. The pick is never the fire carrier, a tank first. It is cast directly, not through
  `ChangeStrategy`: nothing removes an added `rfrost` and it would outlive phase 3.

## Pets need telling twice, in two different phases

`PetAttackAction`'s trigger node is commented out globally, so a pet keeps whatever it last latched onto.

- **Phase 3**: `mimiron pet control action` sends them to the nearest Assault Bot (the only core source), then Junk Bot,
  then Bomb Bot, else `StopPet`; a grounded unit outranks all. It always returns **false**, so the bot keeps its tick.
- **Phase 4**: pets go where the melee go, the ACU included, and hold when they hold: a hunter's pet is a fifth of its
  damage.
- **A dead pet stays dead under Firefighter** (`mimiron revive pet hold`): none of ~100 Revive Pet casts in five pulls
  finished. Keyed on the boss in progress: on a construct in combat it let them start at the opening and in every
  handover.
- **`MOVEMENTFLAG_HOVER` cannot mean "phase 3"**: nothing clears it, and in phase 4 a node keyed on it stopped every pet
  in the raid.

## Phase 4 is a rendezvous, and percent is the only correct ordering

`EVENT_FINISH` fires only when **all three parts are casting Self Repair at once** (64383, **15 s**). A part drops out
at `health < 15000`, and if the other two are not down before its cast completes, it comes back aggressive and the phase
resets.

- **So the three come down level**, ordered on `GetHealthPct()` in **2% bands**. `HealthModifier` is 300 / 300 /
  **200**, so `GetHealth()` ranked the ACU last whatever its percentage; raw percent has no hysteresis, and the band
  comes from health alone so tank, DPS and pets agree.
- **The ACU hovers 15 yd over the other two, out of melee reach**: melee aimed at it deal only their ranged spells.
  **Its pace is the ranged's**, and with two of them Berserk came first at 10. So the 10-man test group carries a third,
  a warlock. **User call.**
- **Ranged DPS own the ACU**, never a healer (`IsRangedDps`, not `IsRanged`); melee get it only while the pair waits on
  it.
- **The floor follows the leader**: the pair waits at `max(…_PHASE4_HOLD_PCT, leader − …_PHASE4_CONVERGE_PCT)`, `leader`
  being the part furthest from death. A flat 10% floor left the ACU at 20.2%, all three returned at 50% and phase 4 took
  235 s against 112. **It holds down to 2%**: released at 10%, the last part once came 17.3 s after the first and the MK
  II returned. Once all three are under 2% nothing holds. Both modes. A human belongs on the ACU in phase 4.
- **Melee at the floor take the ACU instead of holding** while the lower ground part is within 8 points of it, and hold
  past that, since cleave splashes the pair. **No tank holds, nor does a healer.** A hold claims the tick so the class
  strategies don't re-engage.
- **A Magnetic Core spent in phase 4 drops the ACU onto the chassis for the rest of the phase**, in melee reach. The
  grounded unit's priority must yield to the phase 4 focus, or every ranged DPS stays on it and it ends 7-9 points under
  the pair (one wipe). **No core is saved or spent on purpose to ground it. User call**: not what a real raid does.
- **The off-tank tanks the ACU. User call**, while the main tank keeps the MK II. Phase 4 resets its threat, and its
  Plasma Ball (65647, ~9.4-10.6k every ~4 s) rode the top-threat ranged, up to 9 deaths a window. A real player as that
  assist tank does the job himself. The bot never reaches it either, yet taunts and Faerie Fire alone hold it.
- **Every restriction lifts the moment a part starts self-repairing**, the most time-critical window of the phase:
  `MimironView::phase4` is keyed on VX-001 riding the chassis, not on all three being attackable.

## Plasma Blast is a cooldown check, not a tank swap

62997 (**64529** at 25) is a 3 s cast every 22 s, then **17000/s for 6 s** (25000/s at 25), no stacking. The debuff
expires 16 s before the next, so it is a heal check.

- **No swap.** It needs a second tank bot, and a taunt is never early enough: the cannon casts at the victim resolved
  **when the cast began**. The MK II itself is fully tauntable.
- **One bot spends one big defensive while the cannon is casting**; a health threshold notices around the third of six
  ticks. The tank's weakest ready cooldown goes first, a healer's external only when the tank has none, never `hand of
  protection`, which sheds threat. The tank's buttons are checked, not waited for, or a healer beats him half the time.
- `ClaimMimironPlasmaWindow` gives each window to one claimant for 12 s; an 8 s claim lapsed into a second button. In
  phase 1 the main tank's class nodes are held off those buttons, but **only once engaged**: the MK II stands
  unselectable in the room before the pull, and trash keeps the class nodes.
- A paladin tank opening with Avenging Wrath locks Divine Protection for 30 s, so window 1 goes to a healer. Windows 4-5
  stay bare.
- Every window with a defensive and 60-90k of healing left the tank at 38% or better; the ones that killed him had
  5-11k, once Napalm had taken the healers.
- **`PlasmaVictim` tries both ids** ([spell ids by
  difficulty](../../engine/pitfalls.md#detection-that-never-fires)). Every Ulduar constant was swept for that hole: only
  Ignis' Scorch and Flame Jets had it too.

## The tank leaves with three seconds of threat and the boss does not follow

The 53 yd walk west works only if the MK II is his. Walking ~3 s after the engage he lost it to a melee DPS.

- **`UpdateTankDrag` holds the anchor back until he owns it**: its victim **and** 1.3 times the highest
  **non-tank** threat, or 10 s. It **latches** raid-wide: a mid-phase dip must not restart the drag. **The timeout is
  not optional**: a human holding the boss, or a dead tank, would pin the fight at the pull spot. Firefighter only.
- `mimiron tank anchor guard` zeroes his `reach melee` only while the boss is his and the latch is set, so on
  losing aggro he can run back and taunt. It also zeroes `tank face`: the MK II has no frontal.
- **Tricks of the Trade landed on the melee who then pulled the boss** ([its target
  value](../../engine/pitfalls.md#detection-that-never-fires)): `mimiron generic redirect guard` suppresses it in phase
  1, and `mimiron redirect threat action` redirects to the main tank then, to nobody after, since phases 2-4 split two
  mechs across two tanks.
- **In phase 4 his focus is the MK II whenever it is attackable, and never a hold**: on VX-001 his `lose aggro` could
  not see the MK II, and it walked into ranged. `p4tank` goes out only while the MK II is his or nobody's, so without it
  he can take it back. `mimiron phase 4 tank target guard` keeps `tank assist` from flipping him to VX-001 (308 times a
  phase 4).
- **Under Firefighter the phase 4 tank spot moves off the fire** (`UpdatePhase4TankSpot`), but **never while a
  barrage spins up or fires**, since the chassis carries the apex. A drag also walks the ranged wedge, which is why
  limit (3 nodes) and hold (30 s) are high: at 1 node and 20 s it re-picked six times in one phase.
- **Open: his fire dodge drags the chassis to the edge**, as away from fire is outward: most of his phase 4 flames
  dodges ended over 30 yd off centre. Untried fix: leash them to ~28 yd of the centre, falling back to the unleashed
  fan.
- **Self Repair must not hand out the phase 1 spot**: a self-repairing part fails a three-attackable test, which once
  sent the tank 53 yd west mid-rendezvous and turned the phase 1 guards back on. Both key on `MimironView::phase4`.

## Napalm Shell wants one bot per shell

65026 is a **5 yd** blast centre to centre ([range and reach](../../engine/raid-mechanics-lessons.md#range-and-reach)),
about **57k** over 8 ticks against 22-30k pools, every 14 s on a 2 s cast. It picks uniformly among players **more than
~24.5 yd** from the MK II at cast start and lands where the target stands at cast end. **An empty pool falls through to
a random threat pick with no distance floor.** Beside a point camp a cast hit 3-8 (worst 14), for two reasons:

- **One point disables the unstacker**: `mimiron formation guard` stands it down inside a slot's tolerance, right for
  per-bot slots and fatal for a shared one.
- **A camp on the floor empties the pool**: a range clamp dragged it onto the MK II, and the fallback landed in it.

The wedge answers both, at 1.2-1.4 victims a cast and no cost in range. The MK II stands ~5 yd off the tank spot toward
the camp, so **the first row is 21, not 19**, which put a slot within 15 yd of him 40-49% of the time. Only the ~0:16
opener, mid-drag, still falls back.

## The phase handovers are a minute of wasted time

**47.75 s** from phase 1 to 2, **24 s** to phase 3, **31.8 s** to phase 4. A defeated mech goes `NOT_SELECTABLE` and
stays in the world, and the next one carries the flag until its phase starts, so `GetUldUnitByEntry` is blind for the
whole handover, every Mimiron node stands down, and the engine falls through to `follow`.

**That fallthrough is the answer, bar the Firefighter handovers.** Two formations were built and removed, rings on the
room centre and a 44 yd rim lap: a human leader already puts the raid where the fire wants taking, and chains cannot
catch a walking pack. **Parking on the centre is what to avoid**: it put 86% of the nodes inside 25 yd of it. Phase 2
starts clean only if the fire is one cluster, as the first Frost Bomb clears 30 yd round one node.

**The Firefighter 1→2 handover holds clean ground and walks in, player in the raid or not. User call**: a strategy runs
one code path, and a real player changes only who does a job he is doing himself. Left to `follow`, a raid with no
player stood in the phase 1 field and burned.

- **Hold** (`MimironHandoverStep`) from the MK II's defeat, ~40 yd out: slots 4 yd apart so one node burns four bots at
  most, on the bearing with the fewest burning nodes, ties nearest the phase 1 tank spot, so the seeds join that field
  in one cluster. **Late**, from VX-001's summon at 17 s: no new drinks. **Walk in**, from Mimiron boarding VX-001 at 35
  s, 12.75 s before phase 2.
- **A player is never moved**: his slot stays empty. `mimiron handover follow hold` zeroes only `follow`, and only until
  phase 2.

**The Firefighter 2→3 and 3→4 handovers hold a wall pocket, so their seeds land there and the room centre stays clear.
User call.** 2→3 seeds within 25 yd of the centre fell from 55 of 65 to 15 of 69.

- **Pocket**, from the spent mech's defeat once no Emergency Fire, Junk, Assault or Bomb Bot lives. Both spots sit 4 yd
  off the user's own, away from the wall, where the block's corner was off the mesh.
- **Walk in**, from Mimiron boarding the ACU (14 s into 2→3) or VX-001 boarding the chassis (18.8 s into 3→4). A seed
  wave due within 5 s keeps the pocket until it lands or is 1 s late; a walk in never goes back. In 2→3 melee walk to
  the room centre, or the first Assault Bot is up before they are. **No pocket is picked after that cue**, and the 3→4
  fire bot cull usually runs past it. **The cull stays first. User call.**
- Open: phase 3 still opens on a median 13.5 burning nodes within 20 yd of the centre, from a source not yet read.

**One exception to the fallthrough**: `…_PHASE4_TANK_SPOT` is handed out while staging. It holds VX-001's chassis still,
and every phase 4 bearing, radius and offset is computed against a stationary apex; it is 1.4 yd off the room centre
because all handovers converge there. `StagingFocus` sees the mech because `RoomUnits` has **no selectability filter**;
its 200 yd range and `NearRoom`'s are one bound, so that screen never cuts a bot out of the fight.

**Two things need no code**: the elevator knockback 11 s into the first handover, as VX-001 is not summoned until 17 s,
and a wipe, as evade despawns VX-001 and the ACU.

**Eating and drinking are worth it** (healers 35-65% → 71-100% mana across one handover), but they push the next AI
check back 12-18 s, so a sitting bot dodges nothing and is the nearest player to a chain head: two burned to death.
`mimiron drink guard` vetoes them within 15 yd of a flame node, `mimiron handover drink hold` off the bot's hold slot,
and everywhere once VX-001 is summoned or in a pocket, as a drink runs up to 20 s, longer than either.

## The ring slot is what kills the Rocket Strike dodge

Rocket Strike (63041) is **5,000,000 damage** in a flat **3.0 yd**: one occurrence is one death. Its marker (34047)
burns a **5 s fuse**. Target selection **removes every player within 15 yd first**, so it lands on the ranged ring by
design. Normal mode casts it too.

- **Fleeing is the easy half; the hard half is not walking back to the slot the marker still sits on.**
  `Standable` tests the **slot**, not the bot, and holds while a live marker is within 8 yd of it; ground fire
  (hard mode only) and the Frost Bomb are tested there for the same reason.
- **Run 5, stand 8**, centre to centre: at 10 yd plus reach one marker moved five to eleven bots. `mimiron rocket guard`
  holds the unit-chasing movers near one, in normal mode too.
- **A live marker always moves the bot and is never walked into.** The trigger reads the marker alone: keyed on VX-001
  being a possible target, a rocket in the 2→3 handover or during Self Repair went undodged. With every bearing refused
  it sweeps again with fire allowed. Flees, slot approaches and the main tank's anchor walk refuse a leg past a live
  marker they did not start inside (`LegRocketSafe`).
- Open: a bot at the floor's edge with every bearing off the floor takes `FanOnFloor`'s `COMBAT` leg and can stay
  in the fuse.
- **Trigger and action share `SlotOf`**, or they disagree where the bot belongs. Fight, hazards and slot are read once
  per bot and tick (`ViewOf`, `FloorOf`) for triggers, actions and multipliers alike.

## Test runs

Scenario `uld-mimiron` ([raid test runs](../../systems/raid-test-runs.md)): the tank starts each pull on the Big Red
Button (194739). The pick needs a ret, so two paladins cover Fire and Frost Resistance Aura, and a hunter to slow Bomb
Bots; the off-tank is a blood DK on design A, a bear on B and C. **When a 10-man pull never starts, check his spawn**:
the stock Mimiron is guid 137630, spawn mask 3; a hand-placed 25-man-only copy once replaced it in the live world DB,
leaving the button stuck.

**Done** against the user's rule: 8 of 10 hard-mode kills per roster design on one build, whatever the deaths, 10-man
alike. A kill counts only in real hard mode: Summon Flames (Initial) 64563 at ~7.1 s, Flames 64566 from the opening,
VX-001's Emergency Mode 64582 at phase 2.

| Build | What | Kills A/B/C | Clean |
|---|---|---|---|
| `121c4cc83` / `5291dd8a0` | the done call at 25 / at 10 | 27 / 26 of 30 | 8, 9, 8 / 8, 10, 8 |
| `9aed8c1b4` | baseline, 60 pulls, median kill 8:47 | 18 / 17 / 17 of 20 | 15 / 15 / 12 |
| `d7cf9fb65` | timed Divine Sacrifice in phases 2 and 4 | 9 / 8 / 9 of 10 | 6 / 8 / 8 |
| `f43c5bc90` | phase 4's out again, median 9:06 | 10 / 10 / 9 of 10 | 10 / 10 / 7 |
| `360f5758b` | the same fight in less code, median 8:54 | 29 of 30 | 21 of 30 |
| `38b8f5668` | escapes keep their landing, median 8:14: Shock Blast deaths 4 (12 before) | 30 of 30 | 26 of 30 |
| `bffe98533` | the Frost Bomb's too, no charge into it, median 8:21: its deaths 0 (15 before) | 29 of 30 | 28 of 30 |

**What still kills**, by the baseline's 417 deaths: phase 4 Hand Pulse 168, 100 of them once two healers were out (the
[mana race](#rapid-burst-and-hand-pulse-are-60-cones); 34 in 30 pulls on `f43c5bc90`); the phase 2 storm after the first
barrage and the second Frost Bomb 95, which only the timed [Divine
Sacrifice](#phase-2-is-a-healing-race-and-heat-wave-is-why) lowered; Plasma Ball 32, Flames 27, mines 24, Water Spray
15, Bomb Bots 9, Plasma Blast 6, Shock Blast 6.

**Open leads:**

- A healer stranded at the east edge by a detour leg needs navprobed bounds there (x 2785-2800, y 2535-2560).
- A Frost Bomb flee ran two melee up the west corridor into roaming Boomer XP-500 trash (34192); a DC `preDespawn` of
  them would end it.
- Tanks: the bomb tank on his spot only 29% of phase 3, the main tank late to `p3tank`; at 10 the main tank's Junk Bot
  pile sits on the Bomb Bot spawn, and one taunt serves the ACU and every Junk Bot.
- Legs: siren legs crossing spray lanes, casts still running in a lane, phase 2 far sweeps in the other clump's screen,
  the barrage dodge onto a live phase 4 bomb when no ring step is clean, `shock none` boxing an escape in; an off-mesh
  bot has no flee leg.
- Phase 4: `combat formation move` unscreened off-slot, and the tank-spot drag moving the raid 25-39 yd every ~30 s (55%
  of mine hits come after an 8+ yd move) while the bomb leg test holds the main tank's walk back.

## What a trace answers

`tools/botobs/bosses/mimiron.py --help` lists the views; whether a trace counts is
[observability](../../systems/observability.md#is-this-trace-evidence).

| Topic | `mimiron.` keys |
|---|---|
| Phase | `phase` (0 none, 1-4, 5 a handover), `handover` (1 hold, 2 late, 3 walk in, 4 pocket, 5 the opening's walk), `hold`, `pocket`, `seedwait` |
| Formation | `slot`, `approach` (every leg but the plain walk), `stack`, `campturn`, `tankspot`, `wedge` (`reaim`, then `fire` moved or `keep` stayed) |
| Dodges | `flee` (outcome, bearings each filter refused, the hazard), `barrage` (its rule), `castcut` (`spray`, `shock`, else fire) |
| Targets, core | `dpsrule`, `close`, `core`, `carrier`, `corestep` |
| Tanks, cover | `unreach` (whom the MK II's flag names), `plasma`, `sacrifice` (slot, ms from the beams' end) |

What the rows do not say outright:

- `slot` notes `none` on purpose: a bot the formation skips by design (melee) and one its shape refused, a bug, would
  read as the same silence.
- A refused bearing writes no `move` record, so a dodge that refuses every one shows only in `flee`. `locked` is the
  lock refusing before any bearing was tried; a `spray` `none` is one side failing, not the escape. `approach` `none
  bomb` counts fire refusals too.
- `--pace` gives phase 3's length, each landing's health and melee in reach, fire bot sidestep yards, Water Spray hits,
  and per Shock Blast how long melee were out of reach and whom it hit.
- `phase` 0 also covers the 1→2 handover until VX-001 is summoned, and it flickers in H3, P2b and P3b.
- `core` says a core is on the unit, not that the unit is down: read its Z. **Creature auras are invisible**, 64436 on
  the ACU among them.
- The barrage cone has no world object: it is a `haz` `sweep` row every 250 ms, originated on VX-001, so in phase 4 it
  shows a drifting apex.
- **Only the nearest 40 hazard creatures are sampled**, so a mine or Frost Bomb can drop out, and a fire count reads 40
  at most.
- `--bomb` figures only sampled bombs, `--burst` drops a cast with no Burst Target sample, `--wedge` counts every living
  Flames, the `wedge` note only burning ones.

## What it costs

**Read the fight through `MimironCommon.h`, never by a search in a job.** One `"possible targets no los"` sweep per
helper call came to about 47 a bot pass, nearly a fifth of bot update time here. So each bot looks once a world tick
(`MimironView`, dropped as its tick starts, costly fields filled on first ask), and fires, mines, bombs and adds come
from one list for the whole raid (`RoomUnits`). It holds only the living, so `CoreCorpse` keeps its own search.
