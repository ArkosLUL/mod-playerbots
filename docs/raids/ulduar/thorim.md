# Thorim

Code: stem `Thorim` (`src/Ai/Raid/Uld/Thorim/`, one file per job under `Jobs/`), constants `ULDUAR_THORIM_*` (written
`…_X` below), prefix `thorim.`. Core: `boss_thorim.cpp`. How a rule works is in its code; here is what it is for, what
was tried and what must not change. **User call** marks a choice only the user changes.

Two halves that share nothing: a corridor gauntlet past the Runic Colossus and the Ancient Rune Giant, then a stationary
fight on the arena floor once Thorim drops off his balcony. `GetPositionZ() < 429.6` separates the two everywhere but on
the Rune Giant's ramp.

**The whole fight is on a ~170 s clock**: 20 s after the sixth start-pack death Sif starts a 150 s Touch of Dominion.
Reach Thorim before it ends and she joins the fight: that is hard mode. Every gauntlet decision is sized against it.

## Phase 1 split

**The arena half must never empty out.** Every 5 s the script looks for one **living** player inside x 2085..2185, y
-305..-214, z < 425; the first scan that finds nobody kills the raid, with no grace period. A 5 min timer does the same.

- **The split is latched once per pull**, until Thorim drops: recomputed per tick, a flipping role walked the arena
  squad into the corridor. 25-man sends **twelve bots** (1 tank, 2 healers, 9 DPS), sized to 3.87M of gated health at
  23.4k dps; the last two buy 30-34 s. The main tank never leaves the arena, and it stops once the arena would drop
  below 3. Assignment waits while `GetMainTankGuid` reads empty, or it sends the only tank zoned in.
- **Every gauntlet pick is bot-only, and no bot ever moves a human.** The bot gauntlet is **not** sized down when a
  human walks along: squads latch while they are still in the arena. **`MEMBER_FLAG_MAINTANK` must be set** in the raid
  frame, or a human tank ahead in roster order silently takes the role. The healers are split 2 / 2 unevenly on purpose.
- **Arena leash: 30 yd from the centre, melee 24**, the furthest an add lands. `thorim arena leash` alone among the
  Ulduar guards does **not** exempt `AttackAction` or `ReachTargetAction`: corridor mobs sit inside the sight cap and
  the chase is what walks a bot out. `ThorimArenaTargetGuardMultiplier` drops a target outside the box, or leash and
  chase take turns. It stands down outside `ThorimSplitActive`: do not "fix" it for phase 2.
- The leash walks a bot to **its own anchor spot**, never the nearest box edge, where a rounding error is a wipe. It
  strips the bot's non-combat `follow master`, and the reset row hands it back between pulls. **Known-open**: once
  Thorim is `DONE` that row is shut, so a bot still stripped at the kill keeps none.
- **A fence is not a formation**: with only the leash the squad drifted east, where a bot stops being attackable. Threat
  is random by design (`SelectT()` gives a random player 500), so being in one place is the only counter. The tank holds
  the centre, ranged and healers take ring slots at 13 or 18 yd, melee run free on their leash.
- **Slots come from the latched squad, the dead included**: ranking by who still stands renumbers everyone behind a
  corpse.
- **`ThorimSettleArenaPoint` returning false means "use the centre", and that fallback is load-bearing**: the collision
  helper drags a point back toward the bot, so a bot outside the pit was handed its own spot and froze there.
- **Nothing is anchored before Thorim is in combat**: the Behemoth's Acid Breath crosses the centre, and a bot it hits
  damages it back (a Lightning Shield proc, an imp), which starts the encounter.
- **`GetThorim` must not be sight-limited, and must not read `find target`**: the sight cap is ~110 yd and the upper
  hallway 100-145 from his platform, so all 20 entry points went blind on the ramp. A range-free handle answers
  anywhere, so callers hold to `NearThorimEncounter`, which tells the wing from Hodir's room by height and boxes, not
  distance.
- **The fight-end reset clears every bot's entries at once**
  ([pitfalls](../../engine/pitfalls.md#state-does-not-cross-objects)): carried-over latches started ten of thirteen
  corridor bots on a hallway step from two attempts earlier.

## The corridor traps nothing can see

**Paralytic Field 62241 / 63540 stuns 15 s in 12-13.6 yd, with no telegraph**, from two unselectable bunnies on the
upper hallway's centreline: (2134.9, −390.8) and (2134.9, −339.7). No target value or dodge can see them, hence a
hard-coded waypoint chain, centre → east wall → centre, 15.8 yd clear at worst, but only while
`ThorimBalconyAdvanceAction` issues the walk:

- **It walks at combat priority**: at normal, every step lost to `reach melee`, straight up the middle over both.
- Waypoint and hold Z is the navmesh's settled height; passing a waypoint's y counts as reaching it, arrival at the last
  is a latch. `BALCONY_2` and `BALCONY_4` turn within 2 yd, the rest within 6: a cut corner stunned 2 bots in 61 pulls.
- Nitro Boosts, a rogue's Sprint and a cat's Dash are saved for this run (`thorim gauntlet sprint hold`), none on its
  last leg.
- **The drop to the arena still walks the chain once Thorim is down**: taken straight, ten bots were stunned up to 15 s.
- **The jump fires on distance to `…_JUMP_START_POINT`, never on the step latch alone**: a step from an earlier pull
  fired a 180 yd arc from the top of the ramp.
- **Corridor ranged take their balcony hold only past `BALCONY_5`**: from any earlier waypoint the line runs 7-9 yd from
  a bunny.
- **The walk opens at the Giant's death, on his ramp too** (`ThorimBalconyOpen`, by the second doors, GO 194558, which
  only his death opens): on height alone 8 of 11 bots walked back down the corridor. The Giant scan's cached miss reads
  "Giant dead", so below the line the doors back it up.
- `thorim balcony guard` holds the generic movers there: `follow` would walk the only way down to the master. `AvoidAoe`
  stays. In phase 2 it also zeroes `ReachTargetAction` on that side.

**Phase 2 only starts when a player above z 430 damages Thorim** once the Giant is dead; a pet's damage does not count.
**The corridor squad starts it** (`ThorimBalconyHitAllowed`: above the floor line, at or past `BALCONY_5`); every other
bot stays off him and Sif while he is up there.

**Whoever arrives first waits there for the gauntlet tank** (user: no phase 2 with that tank nowhere near).
`thorim.balconyrelease` says why it ended: 1 a living corridor tank within 10 yd of the jump, 2 Sif about to leave (6 s
or less of Dominion; a release nobody used in time is taken back), 3 no corridor tank lives, 4 no clock to wait by.
Until then no hit of any kind reaches him: `thorim balcony wait`, `ThorimBalconyWaitCastHoldMultiplier` and the pet
recall. The same block holds every reach from `BALCONY_1`: `reach spell` turned a healer or ranged back down the hallway
in 21 of 54 pulls.

## Offensive cooldowns in the gauntlet

Burst is held twice: `HoldBurstUntilTankEngagedMultiplier` off non-boss targets, and `UlduarBurstWindowMultiplier` until
Thorim is on the floor (lust [longer](#the-opening)). The window resolves him through `GetThorim` behind
`NearThorimEncounter`: through the sight-capped list the corridor matched no boss and got a window that allows
everything. **`BurstWindowStrategy` and `BurstOnBossOnly` are Custom-only**, so on the upstream branch that window is
the only gate.

**Six cooldowns go on the Colossus and the Giant by a row of their own. User call**: Bladestorm, Starfall, Cold Blood,
Kill Command, Feral Spirit, Empower Rune Weapon (`thorim giant cooldown action`, through `DoSpecificAction` past every
multiplier, so `GetThorimGiantCooldown` keeps this fight's holds itself). The price: some are missing from phase 2's
opening. Shadowfiend and non-dps trinkets fire in the corridor by design. Everything else held in phase 1 is meant to
be.

## Runic Colossus (32872), spawned at (2227.5, -396.179, 412.176)

| Spell | Detail |
|---|---|
| Runic Smash 62057 / 62058 | left / right hand, 5 s cast every 8 s on the approach, **cancelled once he is engaged**. 62465 lands on the whole row at once, 10 yd per bunny: left lane x 2235-2257, right 2198-2222 |
| Runic Barrier 62338 | −51% damage taken **and a 2000 arcane shield per melee swing**, 20 s, first 10-24 s after the engage |
| Smash 62339 | 3 s cast: 37k physical in a 10 yd frontal cone, and on anyone within ~2 yd whatever the facing |

- **A bot is clear of a row past its innermost bunny by 10 yd + its reach + 1** (`ThorimClearOfRunicSmash`; user: a
  couple of steps from the middle). The dodge is due only short of that line, never on a lane radius. **Switching the
  moment the next cast shows is safe, do not delay it**: the last hit landed 3 s earlier and the cast is all the time
  there is. The latch outlasts the gap, so bots stay off the centre line. The formation follows the safe lane, not the
  master's.
- **The Colossus lookup keeps him once found, and only a bot within 150 yd of his spawn scans**: arena bots' misses
  cleared the shared latch 13-22 times a pull, and 81 of 93 hits landed in those gaps. Only the corridor squad answers
  it.
- **The dodge must beat everything that keeps a bot in the lane.** It breaks its own channel, clears a stalled booking
  or one for another point; while armed, charges, Blink and Disengage are blocked; while due, cast-time spells are
  zeroed and any bot's tick interrupts a running cast (`ThorimTickRunicSmashCastBreaks`). Still open: a bot and its
  leader both outside every lane radius get no dodge.
- **In a corridor pack fight no combat walk may cross back over the line** (109 re-dodges a pull before): `set behind`
  is blocked and a melee bot's reach that would stop short of it. A tank with a mob on it dodges only under 2 yd past
  the line, to 4, so its mobs follow it over. **Melee reach the Dark Rune Acolyte anyway**: it doesn't follow, and held
  off it healed itself unkicked.
- **Runic Barrier goes up once per pull** and usually outlasts him, so non-tank melee back out only below 55% health and
  return above 80%, keeping their target.
- **The gauntlet's bot tank backs him up to the doors he opens** (user, 2026-12-23), to `…_COLOSSUS_DOOR_SPOT`, 5 yd
  short. **It backpedals only with the giant behind the walk** (`ThorimGiantBehindWalk`) and runs forward past him
  before that; `BackGiantTo` clears the booking when the direction flips. **Both giants' holds are keyed on that tank
  (`ThorimIsLeverBot`), never on the leader**: under a real player's lead only the lane steps and the pulls are theirs.
- **Gauntlet healers trail to 15 yd short of the leader, never onto it**: they stood in the Smash cone, 12 healers dead
  in 53 pulls, and a gauntlet healer lost costs the race.

## Phase 2

| Spell | Detail |
|---|---|
| Chain Lightning 62131 / 64390 | 8 players at **×1.5 per hop**, the eighth ~17× the first (up to 90k). Each hop goes to the unhit player nearest the last, within **8 yd** centre to centre (5 plus both reaches; 8.9 under Heroism). First 13 s in, then every 15 s |
| Lightning Charge 62466 | `spell_cone` **75°**, 150 yd, 17343 base nature, **instant with no cast bar** |
| Lightning Orb Charged 62186 | lands on a Thunder Orb (33378) **5 s before** the cone: the entire warning |
| 62279 | permanent, one stack per cone: +15% damage and melee haste, +10% nature damage |

- **Thorim's recorded orientation is not usable** (he turns back to his victim): **the lit orb is the only readable
  bearing**. Hits decode to 43.8° at most off the boss → orb line. Score a parking spot by **how many of the seven cones
  cover it**: "no cone reaches it" scores everything zero. The orb is lit 4.6-5.3 s and dark 9.7-10.6.
- **Pets never chain**: the spells take players only. So the trace's chains are complete.
- **The main tank drags him to `…_PHASE2_TANK_SPOT` (2110.7, −252.7, 419.44).** Ranged and healers take one of **7**
  spots, latched per bot ([The camp](#the-camp)). Melee take three slots on a **ring of 8.8 yd round Thorim's live position** at the anchor bearing +105 / +180 / +255°, sticky per
  guid and kept while dead.
- **`RingAnchorBearing` reads only the two tank spots**: the live tank is deliberately not an input, so the ring does
  not follow each shuffle. **It latches where he lands and re-latches only when that ring reaches a tank**
  (`RelatchRingAnchor`): a slot point within 8 yd of a tank spot chained into both tanks and wiped a pull. No bearing
  threshold separates the cases (4-6 yd from him 20° of drift already does it), and the tank spot alone as anchor leaves
  the waiting tank 6.4-7 yd from a slot.
- **Arrival uses a 3 yd / 5 yd deadband**: a tight one against a ring recomputed from a moving boss leaves the bot
  sliding, casting nothing. It breaks:
  - **for a hazard** (`RingSpotBeatsTheDeadband`): nine cone hits had a safe spot under 5 yd away. The escape is tested
    outside the tolerance and never writes the latch, since 40-60% of move orders come back refused;
  - **for a Chain Lightning bridge** (`RingBodyBridgesChain`), when the bot's own point clears every other body.
    **Another slot's bot counts at its slot's point too**, since it walks back: counted where it stands, two drifting
    slots block each other.
- **A walk across the lit cone waits for it** (26 of 60 were hit): stay while the orb is lit and the straight walk
  enters the cone. A bot within 45° always walks.
- **A ring move under the lit orb waits for the chain. User call** (`ThorimRingChainWait`), only when the walk adds a
  group (each slot, the tanks, everyone else), only while the cone stays escapable, never in Blizzard. Held regardless,
  7 replayed chains grew; exempt from any jump, a slot built slot-slot-tank chains.
- **Killing Spree waits for the dark orb** (`thorim killing spree hold`, open 5.5-9.0 s after the last lit): 53 of 120
  fell within 2 s of the chain. With no lit yet in phase 2 it holds.
- **A stalled walk re-issues after 0.5 s** (`ThorimReleaseStalledWalk`), as `IsDuplicateMove` refuses a repeat for 5 s:
  31 cone hits on stalled bots.
- `thorim movement guard` holds the generic movers for a settled, stepped-out or chain-waiting ring bot, or `set behind`
  walks all three stacks into one arc. It exempts `AttackAction` and `ReachTargetAction`: a permanent freeze is the Void
  Reaver failure. **Blocking `reach melee` for the ring was tried**: it cut the walks and left ring drift and chain
  deaths unchanged, with more melee in his front half.
- `ThorimMeleeRingSettled` refuses a bot above the floor line: a stale latch froze two on the hallway.

### Only the covered slot moves

**A whole-ring rotation was built, measured and deleted**: every charge cycle was two whole-ring turns, median 90°, and
the cone hits on melee landed while they were running. **The dodge was causing the damage.** Instead a covered slot
steps to the nearer cone edge, **solved from its latched bearing**, never from where the last cone left it (offsets
drift until two slots share a point): 1.49 slot-moves per cone against 3.00, median 4.3 yd.

- **`SolveRingBearings` answers all three slots at once for the instance.** Solved per bot, one slot spanned 166° and
  merged with its neighbour. No candidate within 60° (8.8 yd) of another held slot or the anchor; wider can't be, a lit
  cone forbids 105°. A slot tries last time's side first. When that breaks separation, `ComposeRingSeparated` solves the
  held slots together.
- **The cone never gives way.** The anchor term is still angle-only: 60° off a tank at 5.5 yd is 7.1 yd of ground and a
  chain bridges it. Unfixed.
- **The side slots sit 15° behind his flank. User call**: at 90° parry and block applied. 120° would cut the
  side-to-back gap to 8.8.
- **Parries matter little**: only a parried **white swing** hastens him, 4.7-7.2% of his gaps. His stacks make the rest:
  1.8 / (1 + 0.15 n) s a swing. An old "under 1.2 s means a parry" read was the haste.
- **The ring is 8.8, not 8**: at 8 a 60° gap is exactly the jump. The ceiling is real melee range, 9.083 yd.
  `RingPoint`'s range check is no melee guard (it nets out his reach). With no ring point a melee takes a static spot
  only near him: parked 25 yd off is worse.

### A covered slot steps out

**The solver never trades a bearing for Blizzard**: a covered slot swung onto another slot or the tanks as the trail
moved, and with a median 4 zones up no rotation clears it. **Covered melee step out past the ring and walk back when it
fades** (`ThorimRingBlizzardCovered`, `ThorimRingBlizzardStep`). What the step must respect, each from deaths:

- **the other slots' bots and points, then the camp**: blind to them, 125 of 452 steps landed in another slot's jump and
  11 of 44 chain deaths crossed that way. The camp counts only in the first pass of each round: clear of both, half the
  steps found no point;
- **it re-steps while another slot's bot or point lies in its jump**: clear at the step is not clear for the stay;
- **its walk never crosses the lit cone**; a bot past 45° with no other way stands in the zone (a tick is 4.3-4.9k, the
  cone 10-36k);
- **the bunny's whole walk ahead** (`ThorimBlizzardPathAhead`), not a lookahead: steps ahead of it were caught at run
  pace, twice killing a whole slot. Points a zone covered within 8 s fell from 305 to 32 of 641;
- **the bunny's next 8 yd count as Blizzard**, so a walk across its path leaves before it gets there (16 of 20 ring
  Blizzard deaths came within 10 s of a crossing). 10 yd bought little for much uptime, 6 yd left twice the zone time.
  Preferring its own side was tried: most points then lay in the camp's jump;
- **in the lit cone with no clear point it leaves the cone anyway**, to the nearest point past 45° within 20 yd.

`thorim ring blizzard step` blocks `Reach` and `Charge` while stepped; `thorim ring aoe hold` blocks `AvoidAoe` for ring
melee all phase 2: its hops were the damage. The cost is up to 7 points of uptime.

### The opening

Thorim lands mid-camp and the melee pile chasing him passes within 8 yd of every camp spot over the first 13.5 s, while
the first Chain Lightning lands at 12 s and the first cone at 16. So **ranged wait it out**, the arena squad on four
north-east rim spots, the corridor's on six platform spots 12 yd apart. It ends, one way, at 12.5 s once he is within
10 yd of the tank spot (at 8 a tank parked him at 8.1 and the wait ran to its cap) or the lit cone covers the spot, and
always by 25 s, **which is Sif's clock**: her first Blizzard reaches the rim at ~33 s, and the wait spots lie on its
path, so they serve the opening only.

- **A platform bot Thorim turns on drops at once**: he can't reach it, and holding a priest there walked him 115 yd off
  and wiped the pull (user).
- Wait spots go least-loaded, ties to the nearest: an index pick walks some through the landing point.
- **Heroism waits for the corridor's ranged damage dealers** (`thorim lust hold`, 25 s at most): cast at +6 s it widened
  the first chain's hop and ran out of targets. So a late tow is a late Heroism: +25-32 s against +18, and he
  keeps 4-5 points more health to +150 s.

### The camp

**Seven spots of one or two bots, and only a covered spot moves. User call** (plan decision 459, for the walking it
saves). `SolveCampSpots` answers all of them at once for the instance, like the ring's solver. It replaced a table of
shelters per orb and the walk home after each.

- **A spot is covered** by the lit cone, Sif's landing until her Frost Nova, a Blizzard (its bunny's next 8 yd count), a
  ring or tank body in its jump 0.3-3.5 s before a chain, or a tanked, standing Thorim under 14 or over 33.5 yd off.
- **It goes to the nearest point clear of all of them, 11 yd from the other spots** (then 10, 9.2, 8.6, any), 18-32 yd
  from him, preferably off the Blizzard's path and with no walk past another spot. **It stays there**: walking home
  again costs 6 s a bot a pull.
- **Every point passes the core's straight-line floor check** from the slot's nearest bot, and a point that check pulls
  back over 0.5 yd, or puts over 3 yd off the arena's floor, is refused.
- **Healers take slots 1, 3, 5 and 6 (from 0), one each**: a damage dealer who comes first leaves room for them. The
  price of the layout is reach: a bot has fewer than two healers within 40 yd 13% of the time in the replay (1%
  before).
- **The seventh spot (2097, −249) lies behind him**, in 60 of 732 cones. (2095, −247) lies in 3 of them but on the floor's
  edge.
- **A real player in the camp moves no spot**, as he holds none. A real tank or melee counts as a body, as a bot does.
- Lightning Charge is a burst one-shot: 8 of 16 bots dead before the first tank died from full in one hit.
- **`ThorimThunderOrbIndex` refuses an orb over 4 yd from a known spawn**, and then no chain wait runs. The cone itself is
  always read off the live orb and Thorim.
- **A walker short of time takes a cone step** (`ThorimWalkBeatsCone`, `ThorimCampConeStep`): Sif's slows are 50-65%,
  and 51 of 146 shelter walks ended short. The step goes 45° off the cone, 12-32 yd from Thorim, 11 yd clear of every
  zone. **A failed search runs again each scan**; **with nothing in reach the bot takes the nearest exit, not its spot**
  (walked anyway: hit 30% of the time, steps 3%).
- **The camp dodge trades one hazard for a smaller one on purpose**: a bot in the lit cone leaves the Blizzard rule to
  make its walk. The camp's Blizzard escape is short (15 yd): 30 yd runs carried healers along the trail into the cone.
- **A walk that passes another slot's body waits for the chain. User call: under orbs 0-2** (`ThorimCampChainWait`),
  only when the late start is affordable, with no cast started meanwhile. It is judged on the walk the bot will take
  (spot or step). With no cast bar it goes after 1 s or 0.5 s past the predicted cast, at most 3 s: 191 of 586 lit orbs
  had no Chain Lightning.
- **A cast in progress or the bot's own walk holds the walk out of the cone, so both are released** (`ThorimTickCampCastBreaks`:
  once per lit stamp, a cast over 0.5 s from its end; `ThorimReleaseRetargetedCampWalk`): the cone hit 27% of late
  callers against 12%. A player's cast is left alone.
- **Under a lit orb a standing camp bot isn't sent home across the cone**: from outside it holds where it is
  (`thorim.conestay`), and `avoid aoe`, `flee` and, from inside it, the reach walks are blocked; a reach walk from
  outside isn't (5 of 138 ended in it). Sif's Frost Nova step crosses only when it beats the cone, and one under way as
  her 6 s window ends is walked on if it's the nearer way out: three turned back halfway died in it. Before, of 27 camp
  hits 13 followed a class walk and 11 the end of that step.
- `…_LIGHTNING_CHARGE_RANGED_MARGIN` (2.5°) stays: any wider leaves no set of spots that fits the room. **Rejected**:
  pushing camp spots out from the live boss, which brings pairs inside the jump.
- **`thorim personal defensive` answers the tell for non-tanks** (`ACTION_RAID + 4`), since survival cooldowns are spent
  on health, not the tell. It predicts 27,000 nature on the camp's margin, one scan interval early on purpose, as the
  lit stamp can be a scan late.

## Somebody has to hold the boss, and a taunt will not do it

**Nothing else puts a tank on Thorim in phase 2**, so `ThorimTankPickupAction` does: the main tank whenever free, the
first assist tank only when it is dead or absent, so **only one bot ever taunts**. His threat table is empty at the
phase change, so a taunt hands him straight back 3 s later
([taunts](../../engine/raid-mechanics-lessons.md#crowd-control-and-threat-on-adds)): keep the tank parked and swinging
rather than re-taunting.

- **A tank's role must not follow `boss->GetVictim()`**, or every trade moves the bot between spots. `thorim.anchortank`
  latches one **bot** tank for the phase, held through trades, cleared whenever phase 2 is not active. Never the ring
  for a tank: it orbits him instead of walking him.
- **Whichever tank holds him now takes the anchor spot, every other the off-tank spot**, both absolute: an anchor
  measured off the thing you drag walked the pair 256 yd. The off-tank's is **3.5 yd west**, inside the ring's
  reposition tolerance; the old spot east stood 7.1 yd from slot 2 and chained into it. Its cost is Sif's Blizzard,
  which **the waiting tank holds: no step out stays clear of Chain Lightning**.
- **A tank's `tank face` is blocked all phase 2, and its reach and charge while he hits it off the spot**: the generic
  walks took back each step of the tow, up to 48 orders in 23 s with him 45 yd out. Worst with a tank that taunts from
  melee range.
- **Rogues and hunters redirect threat to the holder** (`thorim threat redirect action`) from his landing to +40 s, else
  to the anchor tank, or the main tank when no bot tank can be one: melee took him back as the 3 s taunt ran out. The
  class redirects are off here, Tricks by `thorim tricks hold` (from the balcony release to +40 s), Misdirection by the
  raid's `UldThreatRedirectMultiplier`.
- **Only while its class taunt is ready does the anchor go to its spot on a loose Thorim**: the anchor spends it on
  adds, and in 37 of 43 landings it was cooling. With it cooling it closes on him and builds threat.
- **The tank he hits has arrived only within 1 yd exact**: the net test passed at 2.5-2.95 yd and left it standing on
  the waiting tank.
- **A swap taunt fires only within 8 yd of the tank spot**: the corridor tank answered the first Unbalancing Strike from
  the balcony and dragged him 16-36 yd. **A swap needs a taker at 50% or more, or above the holder**
  (`thorim.swaphold`): 13 of 17 takers under it, mostly fresh from a battle rez, died inside 3 s. The pickup off a
  non-tank has no floor.
- A tank bound for the off-tank spot holds its charges: a bear landed between two slots and 5 opening chains ran through
  it.
- **A bot tank holds its white swings while he hits another tank. User call** (parry haste). **Holding its weapon
  strikes too was tried**: it bought nothing and cost damage.
- **`thorim taunt guard` silences the class taunts** (34-45 victim changes a phase): all while another tank has him, and
  any from past 8 yd of the spot. **The anchor tank is exempt**, as its fallback is its only answer when the pickup's
  taunt cools. `righteous defense` must be in any name-match list.
- **His taunts diminish** (`flags_extra` 0x80000), a guardian's included: the fifth in a row is immune, until 15 s after
  the last aura fades.
- **A victim change re-seats him at the chase near point and he never moves again.** **A failed chase path makes him
  untouchable** (every hit and taunt evades, he regenerates; [MK
  II](mimiron.md#an-mk-ii-that-cannot-reach-its-tank-is-immune-and-heals)): the bot he is on, 1 s into the flag, whoever
  it names, steps out to both reaches plus 4 yd (`thorim unreachable step action`), so the chase re-paths. Not beyond 30
  yd of the arena centre.
- **The anchor is also the Chain Lightning answer**: with him 18-28 yd off it a chain ran out of the ring into the camp
  and killed four; on it, 0.
- `thorim tank anchor guard` holds the generic movers within 3 yd of the spot, `AvoidAoe` **included**: a tank's flee
  tows him into the camp.

**Healing him through:**

- **Healers put the holder first in the 3 s before each Unbalancing Strike from +85 s. User call** (`thorim strike heal
  action`): every 20 s on a fixed timer, read off the 15 s debuff. Before +85 s it killed nobody.
- **Two healers time their heals to his swings, every healer answers one that would kill**
  ([shared](../README.md#predictive-tank-healing-raidpredictivehealingh), `Jobs/ThorimPredict.cpp`): the paladin, then
  the shaman; replayed they outlive 77 of 121 tank deaths, and a third healer costs more than it saves. A swing counts
  at its maximum, a queued strike double, Lightning Charge for each tank in its cone, later swings 0.4 for a heal ahead
  and nothing for a spike.
- **Bot healers hold their magic dispels through phase 2** (`thorim healer dispel hold`): Sif's slows took 943 dispels,
  44% of the paladins' casts. **But a slowed walker in the lit cone gets one. User call** (`thorim slow dispel action`).
- **A balance druid's Innervate goes to a healer**, the driest under 40% mana.

### Late holds

**From the ~+106 s strike's swap (6+ stacks) each new holder opens on its longest survival cooldown, or takes one healer
external when it has none ready. User call.** On class triggers a long cooldown was up at 2 of 73 first tank deaths.

- **The taker** casts the first ready of Survival Instincts, Shield Wall, Last Stand, Divine Protection, Icebound
  Fortitude, Vampiric Blood in the hold's first 5 s. **A paladin waits for 10 stacks**, as it outlives the earlier ones,
  and keeps Avenging Wrath until Divine Protection is spent (its marker locks it). A bear without Survival Instincts
  opens on Barkskin **and** Frenzied Regeneration, which count as no cover.
- **One external a hold**: Pain Suppression, Guardian Spirit, Hand of Sacrifice, Lay on Hands (only under 20%), 2 s in,
  to a holder with none of the six running or ready; under 40% at once. Range is `IsWithinCombatRange`: the far camp
  spots are past Hand of Sacrifice's 30 yd centre to centre.
- **A Hand of Sacrifice on top. User call** (`thorim hand of sacrifice action`): for a bear, DK or warrior with none of
  its own, from a damage dealer paladin that casts Divine Shield first, else the waiting tank at 60%+; **a second once
  the first is gone**, since every cover ran out before the hold's tail killed. One at a time: a second caster's
  replaces the first. Two damage dealers are kept off Avenging Wrath for it.
- **An avoided strike leaves no debuff and so no swap**: 1 s after a strike due misses, the hold starts anew
  (`ThorimStrikeMissedSince`).
- **The hold-back**: with two tanks up the class nodes are kept off all of these. With one left no swap is ahead and
  they spend them again.
- **No Divine Shield on a tank holding him**: he leaves an immune victim for the struck tank. 3 kills in 9 such pulls.
- **The mana floor**: a healer casts nothing that leaves too little for its unspent external.
- **A human tank holding him is called** ([calls](../README.md#calls-to-human-tanks)) for the cooldown a bot taker would
  open on, and under 50% for the weakest ready one, never while carrying Unbalancing Strike.

## The Charge Orb field is a 32.3 yd circle, not a 35 yd sphere

Charge Orb 62016 lights one of seven Thunder Orbs every 16 s from 14 s into phase 1; Lightning Shock 62017 then ticks
~3k nature a second for 15 s, no cast bar, no dispel. Unread it was half of all damage. **The radius test is 3D and the
orbs float 13.5 yd up**, so 35 yd cuts the floor at 32.3.

- **The anchor itself is pushed out of the field, not just the bot**, straight out from the orb, or it walks the bot
  back in; the centre is the fallback. No arrival latch, and the anchor stands down while the orb trigger fires.
- **Two orb markers need two cache slots**: phase 1's Charge Orb and phase 2's Lightning Orb evicted each other 78 times
  in 15 s. Assign only on change, as the ring re-solves on it. Sweeps run once per instance per 500 ms, and only bots
  that read a marker sweep for it.

## One Stormhammer debuffs the whole arena

Stormhammer 62042 (every 16 s, a random enemy, 2 s stun) makes the **hit player** cast Deafening Thunder 62470: ~5k
nature at 8 yd and −75% casting haste at **15 yd** for 8 s, not dispellable. It can't be dodged; **the only lever is how
many bots one 15 yd blast covers**, which the ring's spread is for.

## Hard mode

Sif joins with Frostbolt Volley, Blizzard, Frost Nova and Frostbolt. **Read `thorim.sifjoined`, not the postmortem
banner.** Her detector is Sif (33196) alive **and** below z 429.6. **Anything that resolves her through a targets value
cannot see her** (`NOT_SELECTABLE`): use `FindNearestCreature`. An earlier back-off never returned true in 25,823 asks.
For the same reason nobody can kick her Frostbolt.

- **Both difficulty rows get cast**: her ids map by the map's difficulty, and index 1 hits 1.6-2x.
- **Frostbolt Volley is the fight's floor**: 200 yd, instant, uninterruptible, 21-30% of all damage. Only resistance and
  healing touch it.
- **Missing the clock changes the boss**: 62565 takes 40% of Thorim's damage and 30% of his health (17.57M against
  25.1M), so no figure carries across.
- **Blizzard is a trail, not a circle**: every 36-41 s a bunny (32879) walks the core's eight waypoints at run pace and
  drops a 10 s, 8 yd zone every 2 s. **Test the zones (`GetDynamicObjectPositions`), not the bunny alone**.
  `…_SIF_BLIZZARD_RADIUS` 15 is the generic dodge's **trigger**; the damage side is `…_RING_BLIZZARD_CLEARANCE` 11 (9.8
  measured).
- **The generic 30 yd flee was producing the damage it dodged**: it takes the furthest of 8 rays, lands on another arc
  and blocks every other move. Melee take the nearest clear point; tanks are exempt **by role**.
- **The camp steps out of her landing's 16 yd before Frost Nova. User call** (62597 damages at 12 yd and **roots at
  15**; ring melee and tanks stay): 961 of 1,177 camp bots within it were rooted, 25 then hit by the cone. The root
  lands ~5 s after she does.
  - The step goes to the slot's own spot when that is clear, no Blizzard lies on the way and the bot is out of the 16 yd
    before the root. Else it searches.
  - The searched step clears zones, a lit cone and every other body's chain jump, one point per landing, searched again while
    none is found. Blind to the bodies, steps stacked spots and 7 chain hops ran through them.
  - A bot inside 16 yd walks to within 0.5 yd of it: the net arrival test never walked a short step. The camp's Blizzard
    escape respects the 16 yd too.
  - **A bot clear of her waits for the root if its walk would be within 15.5 yd as it lands** (`ThorimFrostNovaWalkHeld`,
    read off her cast): an orb lit 0.7-1.8 s before it sent bots to their shelter through her, and 63 of 97 rooted had
    stood clear. In the lit cone no cast starts meanwhile, a timed heal neither. The Blizzard escape doesn't wait.
  - Casts that would hold it are broken once per landing. **The walk back waits for Chain Lightning** (at most 3 s): 9
    died walking home at ~+42 s.

## The arena adds, and what to kill first

`GetThorimDpsTarget` hands each bot a pick, deliberately not a raid icon
([pitfalls](../../engine/pitfalls.md#a-targeting-mark-never-clears-inside-a-pull)). `ThorimClearStaleMarks` empties each
bot's `prioritized targets` on every call, and clears skull, cross and moon once per pull, so a human may re-mark. The
sweep reads `possible targets no los`: a bot that can't see the Evoker still has to count it.

- Acolytes first (they heal the wave), then melee Champion > Warbringer > Evoker, ranged Evoker > Champion > Warbringer,
  then Commoners and walk-in trash. Champions deal 41% of the arena's damage. Melee pick nearest themselves, ranged
  nearest the centre, and a target is left only for one 8 yd closer.
- **The corridor squad takes one pack at a time** (`DropIdleGauntletMobsWhileFighting`): tiers alone opened the second
  pack on the first's guards in eight of nine pulls.
- **`thorim disable automatic targeting` holds the generic pickers for every non-tank in phase 1**, or they alternate
  with the encounter's own. Healers keep them. **`ThorimIsTargetSelectionAction` exempts that own picker**
  ([why](../../engine/action-selection.md#multiplier-semantics)): the guard once vetoed the one node that clears a
  forbidden target.
- **`ThorimDpsPriorityTrigger` waits for Thorim's combat**: the start pack fights itself until a player or pet damages
  one, so an in-combat filter on the pick would not do.
- **A start-pack mob nobody can see holds the pull** (the lever unlocks on the sixth death): a druid's `flee` led one
  onto the arena's rim and the raid stood for 44 minutes. So `thorim rim flee hold` keeps bots off it, `thorim rim drop
  action` brings them down (the rim counts as the encounter), and after 6 s without a pack mob losing health the
  gauntlet's non-healers seek the farthest one (`thorim pack seek action`). Only a wipe frees a pull whose mob no path
  reaches.
- **Phase 1's elites outlive phase 1**: the camp clears **Evokers only**, melee and tanks stay on the boss. All of them
  would cost ~15 s of boss time.
- **No crowd control in phase 2** (user: let the raid kill them).

## Pets

- **Gauntlet pets are leashed to 50 yd of their owner**, arena pets to the box. A recall repeats at most every 2 s per
  pet: `MoveFollow` restarts the walk, so a command every tick leaves it running on the spot, and a one-shot latch
  misses a second stray. The runaways came from bots holding Thorim on his balcony while no add was up, so the opening
  trash is the **last** DPS tier.
- `ThorimRecallPet`'s inverted `SetIsFollowing` / `SetIsReturning` pairing is **deliberately left as written**.
  `ThorimPetLeashAction` is no `MovementAction`.
- **A pet that a mob's [cannot-reach flag](../../engine/raid-mechanics-lessons.md#range-and-reach) holds makes the mob
  untouchable**: an Iron Ring Guard stood immune for 28 s and the pull lost hard mode. The owner recalls it after 1 s
  (`ThorimUnreachablePets`). On a bot two flags are answered with Thorim's step: the Rune Giant's on the gauntlet's bot
  tank, and any gauntlet mob's naming a bot it attacks below the floor line. A player is never moved.
- **Pets are fine here, do not re-audit.** They dodge nothing, on purpose. `ThorimPetsOffRingSlot` still steers them
  onto a slot's bearing: a guard against hops they cannot take, at no cost.
- **Guardians autocast their taunts since core `c3e629753`**: Twin Howl took him off the tanks 93 times in 28 pulls and
  spent his taunt DR. The [shared rule](../../engine/raid-mechanics-lessons.md#crowd-control-and-threat-on-adds) turns
  it off as each wolf spawns.
- **No gauntlet hunter revives a pet before phase 2** (`thorim revive pet hold`): a 9 s cast the whole squad waits for.

## Aspect of the Wild has exactly one holder

A second hunter's 49071 adds nothing and costs it Aspect of the Viper. `GetNatureResistanceHunter` picks one and
`BossNatureAspectHoldMultiplier` pins it; Kologarn, Freya, Emalon and Archavon share the mechanism.

- **A drained holder still covers the raid**: with another hunter eligible the helper returns `nullptr`, nobody drafted
  or pinned, or two hold it at once. With **nobody eligible** it stays pinned: freed, the role bounced Wild ↔ Viper
  every 1-2 s. So a raid with one hunter pins it all fight. Intended.
- **The veto list has to name the whole aspect chain**, `aspect of the dragonhawk` **and** `aspect of the hawk`.

## The frost aura needs a bot and a hold

Frost is about half of all damage, and Frost Resistance Aura takes 20.4% off it. The shared trigger elects the first
paladin in group order, a human included, so `ThorimTickFrostAuraPaladin` latches a **bot** paladin once Sif has joined,
and `thorim frost aura hold` keeps its other auras off the slot.

## Who leads the gauntlet, and how it walks

**A real player in it leads, else a bot, the same code in every raid** (user, 2026-11-22: unattended pulls must test
what real raids run). `ThorimGauntletLeader`: the first living real player at the gate or past the portcullis, else the
squad's tank, else its first living non-healer. Nobody leads in phase 2.

- **The lever is always a bot's job** (`ThorimIsLeverBot`), even under a player's lead. It walks there at the pull and
  waits, then **casts its lock's spell, Opening (68398, 10 s)**, as a player's click does: the instant
  `CMSG_GAMEOBJ_USE` is a cheat (user). The squad gathers at the gate meanwhile. **Walk to touching distance**: the
  interaction test is 5 yd round the model box, and stopping a yard short of it left leaders pulling 25-200 s late.
  `leverPulled` latches on a lever seen already used, and on a lever bot past the portcullis.
- **The leader walks the lane waypoints his tick advances** (monotonic, combat priority), skipping any north of him. He
  holds while a non-healer is over 30 yd behind, at most 15 s a step, and while he or any corridor mob within 50 yd
  fights, so two packs are never up. **A tank carries each pack to its own spot**, waypoint 2, then 6.
- **The pull line is y −360.5**, 29-29.5 yd from the Colossus by `GetDistance`: farther than the 30 yd test, he walks on
  to 29, a yard inside it. North of it while the smash runs, he walks the safe lane first. No follower opens him idle.
  **Past it the lane index fails for everyone**, so trailing healers walk to 15 yd of the leader; at 129-148 yd back one
  had no move at all.
- **Ranged damage dealers open each corridor pack** (`ThorimMayOpenPack`), none nearer to it than the leader; melee wait
  for its first hit.
- **Followers take the leader's waypoint also from an earlier one**, and close up past 5 yd in the corridor, 25 on the
  ramp (healers 20), except a non-healer in a fight.
- **To the Rune Giant only once the first doors (GO 194557) stand open**: `UNIT_FLAG_IMMUNE_TO_PC` is on the 10-man
  template only, and gated on it three leaders walked past an untouched Colossus.
- **His walk all the way in is not held for the ramp's adds**: tried for one window, an 11 s hold ran to its cap in all
  30 pulls and he engaged 11 s later. The walk drags them into Runic Fortification (62942, +50% damage, +100% health),
  accepted. A summon every 10 s through his fight is likely a core bug, left open.
- **Once he is in combat the leader walks him down to `…_RUNE_GIANT_HOLD_SPOT`** (user), so squad and healers fight adds
  and Giant in one place; it first lowers its own booking. `thorim giant hold` keeps every mover but the lead walk and
  the unreachable step off him.
- **From the last ramp add's death he backs the Giant up to the doors** (user; `thorim.giantclimb`, held until he dies).
  At 10 yd from them melee kept losing him, so it is 15. Ranged climb behind him, as over the ramp's crest they lose
  sight of him.
- **Beside the held Giant lies a blind pocket** at bearings ~90-180°: `set behind` walked bots in and they idled.
  `thorim giant sight hold` and `sight step action` answer it.
- **Corridor bots never flee** (`thorim corridor flee hold`): the lanes sit 1-2 yd inside the floor's edges, and dips
  teleported 47 bots to the raid leader. The barrier bail can still sink one.

## Known gaps

**The wipe is a damage race, and nothing positional answers it.** Thorim's melee goes from 6.8k to 15.6k a swing by +140
s, the healers' mana is the wall, and past ~190-200 s the tanks fall. A kill by the median first tank death needs ~0.74
%/s against 0.41-0.55. **The tanks die to a spike, not a drain**: a median 4 hits in 2.8 s for 74k. **A healer dead
before +106 s loses the pull**: 3 kills in 26 against 56 in 95.

- **The fall rescue stops at 110 yd** of the arena centre, short of the corridor's end, and teleports onto the master.
- **The tanks eat the Lightning Charge cone, and are left out of the button on purpose**: both spots are fixed, and
  their buttons are for his melee.
- **The shelter run is uncapped.** **Arena adds are never tanked** (threat is random), deliberately out of scope.
- **The squad split counts human tanks** (`AssignThorimSquads`), so a human protection paladin sends the only bot tank
  down the corridor. **Excluded at the user's request, twice: do not re-audit.**
- **The ~28 s opening wait of a human-led squad is deliberate.**
- Documented, not implemented: a dodge of Smash 62339, Rune Detonation 62526, Stomp 62411.
- **Agreed, never built** (user): holding him after the last tank with a hunter's Distracting Shot and Deterrence, then
  a paladin's Divine Shield (~8-12 s); the holder leaving the Lightning Charge cone after that orb's Chain Lightning.
- **Open**: whether one healer a hit and Lightning Charge in the forecast bring the spike deaths down, and what the
  heals ahead are worth, by `Playerbots.RaidPredictiveHealing` on against off on one build.
- **Open**: 14 of 85 chain deaths (60 pulls) fell at +115-120 s, as the camp leaves Sif's landing: 239 of 2,152 steps
  ended in another group's jump, most with no clear point in reach.

### Measured and backed out

- **A rigid whole-formation rotation for ranged**: ~500 yd of walking per bot to save 647k, against 4.5M of output.
  Worth revisiting only for hard mode, with its own measurement.
- **Moving the tank anchor east, to (2135.0, −263.0)**: it clears the Blizzard by 29.7 yd instead of 5.1 but breaks 11
  of the 18 camp points. A full re-solve, not a nudge
  ([pitfalls](../../engine/pitfalls.md#a-solved-table-outlives-the-traces-it-was-solved-from)).
- Holding Divine Plea off the late holds; a shield at the strike before the swap (0.2 s apart); delaying the only Hand
  to a hold's tail or the external to the strike; a swap off a holder under 40% (39 of 66 surviving holds dip there); a
  smash dodge to the nearest waypoint from between the lanes (it pulls melee off their pack); dispelling Runic Barrier
  or Fortification (`DispelType` 0).

## Test runs

Scenario `uld-thorim` ([raid test runs](../../systems/raid-test-runs.md)): the raid drops inside the arena's north-east
edge at (2152, −232, 420.15), 31 yd from the pack (at 18 it aggroed before the pre-pull refresh). The pick needs a
paladin and a hunter; four healers (the user, twice: no fifth). A paladin and DK tank, B warrior and bear, C paladin and
bear. Only 25-man ran.

**Done** against 8 of 10 hard-mode kills per design, first at window 99, reopened by the user's notes, done again on
2026-12-05.

| Build | What it changed | Hard mode kept | Hard kills A/B/C |
|---|---|---|---|
| `9aed8c1b4` | baseline | 48 of 63 | 18 of 22 / 8 of 20 / 7 of 21 |
| `d7cf9fb65` | the balcony wait and the faster corridor | 61 of 62 | 19 of 22 / 9 of 20 / 15 of 20 |
| `f43c5bc90` | both giants backed up to their doors: the jump only 3 s sooner, the climb costs ranged ~32 dealer-seconds | 30 of 30 | 7 / 6 / 7 of 10 |
| `0a1cfda74` | the six cooldowns back on both giants. Both drags stay (user, 2026-12-24) | 29 of 30 | 9 / 6 / 7 of 10 |
| `24171ceaa` | heals timed to his swings: tanks dead within 4 s in 16 of 30, 33 of 60 before | 30 of 30 | 10 / 4 / 7 of 10 |
| `eda8d51cc` | one healer a hit, Lightning Charge in the forecast: tanks dead within 4 s in 12 of 30 | 29 of 30 | 8 / 3 / 10 of 10 |
| `60f627b19`, `aeb1f818d` | the tow without `tank face`, redirects to the holder, the camp out of the lit cone: he is home on time in 60 of 60 | 59 of 60 | 20 / 13 (9, then 4) / 17 of 20 |
| `b2819878e`, `177bcd0c2` | the camp waits for Frost Nova's root, Rebirth out of a form | 59 of 60 | 17 / 13 / 18 of 20 |

None of the rosters' gauntlet tanks has Nitro Boosts, and none gets them (user). **What still wipes it**: a late
gauntlet; the bare tail of a late hold (B's first tank death past 12 s into it in 20 of 22 pulls); the end after the
last tank, often with him under 3%; B's healers dry; holds from +186 s.

**B has no Restoration druid, so its Balance druid is its battle rez**, out of [Moonkin Form at any
mana](../../classes/druid.md#forms): with the 65% line it cast 3 in 20 pulls against A's 26 and C's 30. `thorim balcony
rebirth hold` keeps it walking to the balcony.

## Reading a trace

`tools/botobs/bosses/thorim.py --help` lists the views; `--ahead`, `--doors`, `--opening` (his way to the tank spot,
who he hits, Heroism, redirects), `--campcone` (camp hits by Lightning Charge and the walk before each), `--camp` (its
walking, chain and cone deaths, healers in reach), `--novaroots`
(camp bots rooted after they stood clear) and `--rebirths` with `--window <report.md>...` compare builds.

| Topic | `thorim.` keys |
|---|---|
| Gauntlet | `leverpulled`, `packseek`, `smashside` (the hot lane; the blast has no world object), `smashbreak`, `petrecall`, `petunreach`, `gauntletunreach`, `giantclimb`, `burst`, `balconyrelease` |
| Arena | `dpstarget` (what a bot was told to burn), `orbescape`, `chargedorb` |
| Ring | `ringspot` (`slot N bearing B solved S`: the gap between two slots' `solved` is what Chain Lightning reads), `ringstep`, `ringconehold`, `ringchainwait` |
| Camp | `rangedslot`, `campspot` (slot and its spot now), `shelter` (`home`: no walk for this orb; else the orb, `step`, `exit`, `wait`), `campchainwait`, `castbreak`, `conestay`, `novastep`, `novahold`, `novabreak`, `lightningorb` (count where it turns from 0) |
| Phase | `p2start`, `sifjoined`, `openingreleased`, `followstripped` |
| Tanks and heals | `anchortank`, `tankhold`, `swaphold` (`low` / `due`), `unreach`, `holdcd`, `holdextended`, `external`, `hand`, `handreserve`, `handreserve2`, `strikeheal`, `slowdispel`, `ahead`, `spike` |

- **Spell names come from `trace.spells`; `trace.of("spell")` is always empty.** Count burst cooldowns off the `act` and
  `veto` streams, never off aura names: Berserk and Killing Machine are procs sharing a name.
- `thorim pet leash` reads `LOST … ran 0x` in coverage by design: its action returns false so the bot keeps its tick.
- Damage rows of a chain come in hop order; a gap past the jump is snapshot lag. A starved window (snapshot gaps past
  350 ms, flagged in the banner) still compares on the race.

## What it costs

Rule predicates and helpers call the check a trigger wraps, never construct the trigger. The costliest is `thorim dps
priority trigger` (~28 µs): its `"possible targets no los"` sweep, which is also most of the [shared burst
window's](README.md#what-it-costs) cost here.
