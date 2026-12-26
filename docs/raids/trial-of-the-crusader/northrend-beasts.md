# Northrend Beasts

One continuous fight in three stages; raid-wide facts and code layout in [README.md](README.md).
Mechanics from `boss_northrend_beasts.cpp`, `instance_trial_of_the_crusader.cpp`, the DBC and
`SpellInfoCorrections.cpp`.

## Stages

- **Normal is kill-driven.** Gormok's death starts the worms' scene at once, and they attack 14.8 s
  into it; the second worm's death starts Icehowl's, and he attacks 11.3 s into it. No beast is in
  combat during a walk-in, so `ToCEncounterIsLive` drops between beasts; the raid stays in combat, a
  stalker (36549) holding it there from the gate's opening to the last kill.
- **Heroic runs on timers**, counted from Gormok's attack, 24.15 s after the intro's end (stage 1):
  the worms at 164.8 s (scene at 150), Icehowl at 351.3 s (scene at 340), and Berserk 26662 lands on
  every live beast at 520 s. A kill before its timer starts that scene at once; a timer that fires
  first stops the kill from summoning. So a slow stage overlaps the next beast, and the tank model
  has to hold Gormok with the worms, or the worms with Icehowl.
- Stage 2 is set only once all three are dead.
- All four beasts carry `CREATURE_FLAG_EXTRA_OBEYS_TAUNT_DIMINISHING_RETURNS` (0x80000): repeated
  taunts on one beast diminish.

## Stage model and tank duties

The encounter tick reads the world once per instance per ms into one `BeastsFight`, so every bot gets
one answer; a part no tick refreshed for 2 s reads as missing (`FreshPart`). Jobs write only their
bot's memory (`MineOf`, `WormMineOf`), and share what they read of it in one bot update through
`ViewOf`.

- **Worm form** by native display id (`IsWormMobile`): Submerge's transform shows an invisible
  model. Under ground a worm reads **the form it comes up in**, or each holder walks to the wrong
  worm for 8.5 s, and while the other is still up, the opposite of that one's, so the duties swap
  once both are under. A lone survivor counts as the mobile one whatever its form, so one holder
  keeps it.
- **Duties** (`DealDuties`), in the priority order of `BeastsTankDuty`: `HOLD_GORMOK`,
  `HOLD_ICEHOWL`, `HOLD_MOBILE_WORM`, `SWAP_GORMOK`, `HOLD_STATIONARY_WORM`, each only while its
  beast is engaged. **Pass 1** leaves a duty on its beast's current victim when that is a tank
  holding none yet, so a swap or a form change moves only the tanks that must move; a human gets a
  duty only this way. **Pass 2** gives each unfilled duty the first free roster tank, else the bot
  on the lowest-priority filled duty below it. One deal covers every tank count and the heroic
  overlap, where `IsMainTank` and the assist index gave the main tank Gormok and the mobile worm at
  once.
- **`northrend beasts taunt guard`** zeroes a class taunt on a beast whose duty holder is someone
  else: it fights the deal and burns diminishing returns ([thorim.md](../ulduar/thorim.md)). The
  holder's own too on a worm spewing at another tank.

## Targeting

Direct, no raid icons ([README.md](README.md#targeting-is-direct-no-raid-icons)).
`DpsPick`, first match: a player's skull on a beast or snobold; the bot's snobold pick; Gormok;
Acidmaw (every ranged DPS in either form, a melee only while Acidmaw is mobile or the melee switch
is on); the mobile worm **by form, never by its holder**, since a human holder doesn't move the DPS;
Icehowl.

- Every branch needs a unit in combat, the pre-pull guard: a direct `Attack()` reaches 100 yd.
- `icehowl dps target` sits ahead of the breath stand at the same relevance, as a stand walk in
  flight holds the tick until it lands.
- `northrend beasts dps target guard` and `tank target guard` zero the assist pickers while the
  encounter has its own pick.

## Arena bounds

The floor reaches 46 yd toward the main gate (north, +y) and 48-60 yd elsewhere
([README.md](README.md#arena-floor)). Icehowl lands 50 yd from the centre (46 toward the gate), the
gate front sits 38.8 yd north, and the worms surface 10-35 yd out in any direction.

## Gormok the Impaler

Combat reach 10.5, so melee stand within 13.3 yd of his centre.

- **Impale** (66331 / 67477 / 67478 / 67479) on his victim at 11 s, then every 11 s. Stacks to 10;
  30 / 40 / 30 / 45 s, refreshed by every application, so stacks drop all at once a full duration
  after the last hit. Bleed per stack per 2 s: 1.4-1.8k / 2.2-2.8k / 2.6-3.4k / 3.9-5.1k. **A
  taunter still carrying Impale resumes from its stacks**, so a swap resets nothing until the
  taunter's has expired.
- **Staggering Stomp**, first at 16 s then every 21 s: 0.5 s cast, 15 yd damage and a 20 yd 8 s
  school lockout, both centre to centre. Melee eat it; casters stand past 20 yd.
- **Snobold Vassals** (34800): four on his seats. At 21 s, then every 21 s, one lands on a random
  player, stacking Rising Anger on him (+15% damage each). The rider takes Batter (5 s lockout) and
  Head Crack (2 s stun). A rider's death sends the snobold back to a free seat at full health. When
  Gormok dies the riding ones live on and the seated ones are ejected, passive for 5 s. One is
  6.2-7.1% of his health.
- **Fire Bomb**: only a snobold on him throws, every 20-30 s, at a random player outside his melee
  range. NPC 34854 appears at the player and the impact (66317, 8 yd, 4.8-6.2k) comes `1 s +
  distance / 14` after it: 1.7-2.8 s. Then 66318 pulses every second at **2 yd**
  (`SpellInfoCorrections` cuts the DBC's 5). `avoid aoe` sees it only from the landing, so it flees
  the pulse, never the impact.

**What the bots do.**

- **Hold**: class taunt only while his victim isn't a tank, or it would undo every swap; he is
  dragged toward `ARENA_CENTER`, except while an Icehowl charge is latched, as every charge line
  crosses the centre.
- **Swap**: the `SWAP_GORMOK` tank taunts at ≥ 3 stacks on the holder and **0 on itself**. Between
  swaps it attacks him without a taunt or a drag. Defensive at ≥ 5 stacks, or ≥ 3 without a swap
  tank.
- **Impale reset** (`gormok hand of protection`): Hand of Protection's physical immunity strips
  every stack. **It also suppresses the target's threat, so it never lands on a beast's victim**:
  only on a tank, bot or human (user's call), with ≥ 2 stacks that no beast is hitting. A bot tank
  then cancels it, since it pacifies. The class node is blocked while he is engaged, keeping the
  hand for this. The user declined one-tanking with it and a fixate taunt.
- **Snobolds** (`SnoboldPick`): by rider, healer > ranged > melee > tank. Healer and ranged
  riders' are for every DPS, melee and tank riders' for melee only. A ranged DPS takes only one in
  spell range: off it, ranged walked at the snobold and the stomp walk sent them back.
- **The last two wait for his death. User call** (`LeavesLastSnobolds`), since the worms' walk-in is
  dead time: with him at 45% or less DPS stay on him unless a healer carries one, and melee turn to
  one in reach at 9%. Later costs the worms' pull, as staging frees a tank only once nothing alive
  fights it.
- **Carrier**: a ranged DPS or healer carrying one walks to 7 yd of his centre for melee to free it,
  its other movers held. A ranged rider of one that waits counts as no carrier.
- **Stomp**: a ranged DPS or healer with no snobold inside 22 yd steps out to 24, clear of young
  bombs, near his victim so healers stay in reach.
- **Fire Bomb dodge** (`ACTION_EMERGENCY + 2`): a bot within 9 yd of a young bomb, **unless a beast
  is hitting it** (moving his victim drags the beast), walks to a spot clear by 11, and by the
  stomp's 24 for a ranged bot, else the stomp walk pulls it back. `MOVEMENT_FORCED`, to beat a
  combat walk in flight inside the 1.7-3 s.
- All three walks wait out a pinning cast rather than interrupt it (none is lethal), and re-issue
  one stopped short ([pitfalls.md](../../engine/pitfalls.md)).

## Acidmaw & Dreadscale

**Combat reach follows the form's display**: mobile 12 (melee range 14.8, a hunter's dead zone
19.8), stationary 5 (7.8 and 12.8). A mobile worm settles 7-10 yd from a tank that walked
([pitfalls.md](../../engine/pitfalls.md)), so `WORM_TANK_OFFSET` is 10; `--worms` prints it. They
run 9.45 yd/s. Neither carries a `NO_PARRY` bit, so melee in a worm's front half are parried and
haste it. Dreadscale (34799) walks in mobile, Acidmaw (35144) comes up stationary by the gate.
Timers restart at every emerge.

- **Mobile**: chases its victim.
  - Bite on the victim at 6 s, then every 16 s.
  - Spew 11 s after the engage or a mobile emerge, then every 22 s: 1 s cast (66818 / 66821), then a
    2.5 s aura ticking every 250 ms in a cone along his facing, which follows his victim: **60° on
    10N** (`spell_cone`), 24° on the other three. It reaches 56.5 yd, the range plus a player's
    reach. **His victim walking or a taunt sweeps the cone**: on 25H a drag and a taunt killed 7.
  - Slime Pool at 15-16 s, then every 13 s at his feet, for 30 s on normal, 45 on 10H, 60 on 25H. It
    **grows** `2 + 0.3 × tick` yd: to 11 yd on normal, 15.5 on 10H, 20 on 25H. `avoid aoe` reads the
    DBC's 30, past `MaxAoeAvoidRadius`, so it skips the pool.
  - Players never saw the pool until a local fix, not upstream:
    `data/sql/custom/db_world/2026_10_25_00_slime_pool_visual.sql`.
- **Stationary**: rooted, Spit on its victim every 1.5 s.
  - Spray (Paralytic 66901, row 604; Burning 66902, row 608), first at 8-10 s (Acidmaw) or 19-21 s
    (Dreadscale), then every 17-18 or 22-23 s: 1.1 s cast at a random player within 100 yd, any
    role, hitting everyone within 10 yd of the spot fixed **as the cast ends**, so the cast bar is
    the whole reaction window.
  - Sweep, first at 16-18 s then every 17-18 s: 1.5 s cast, a **15 yd circle round the worm** with a
    knockback, not the guide's "behind the stationary worm".

| Spell | 10N | 25N | 10H | 25H |
|---|---|---|---|---|
| Paralytic / Burning Bite | 66824 / 66879, 7.9-9.1k | 67612 / 67624, 11.1-12.9k / 13-15k | 67613 / 67625, 13-15k / 11.1-12.9k | 67614 / 67626, 18.5-21.5k |
| Acidic / Molten Spew tick | 66819 / 66820, 2.8-3.2k | 67609 / 67635, 3.7-4.3k | 67610 / 67636, 3.7-4.3k | 67611 / 67637, 4.6-5.4k |
| Slime Pool, per second | 66881, 5.1-5.9k | 67638, 5.1-5.9k | 67639, 6.5-7.5k | 67640, 8.3-9.7k |
| Acid / Fire Spit | 66880 / 66796, 5.1-5.9k | 67606 / 67632, 6.5-7.5k | 67607 / 67633, 6.9-8.1k | 67608 / 67634, 10.2-11.8k |
| Paralytic / Burning Spray | 66901 / 66902, 6.9-8.1k | 67615 / 67627, 6.9-8.1k | 67616 / 67628, 8.3-9.7k | 67617 / 67629, 13-15k |
| Sweep | 66794, 6.9-8.1k | 67644, 6.9-8.1k | 67645, 8.3-9.7k | 67646, 10.2-11.8k |
| Burning Bile pulse, per 2 s | 66870, 3.2-3.8k | 67621, 3.2-3.8k | 67622, 5.6-6.5k | 67623, 8.3-9.7k |
| Paralytic Toxin tick | 66823, 3k / 2 s | 67618, 3k / 2 s | 67619, 3k / 1.5 s | 67620, 5k / 1.5 s |

**Submerge.** 45-50 s after each emerge one worm submerges and the other follows 1.5 s later. 2.5 s
in it moves under ground to 10-35 yd from the centre, on the far side from where it went down, and
its whole threat list is zeroed. 6 s later it comes up in the other form, attackable at once,
casting Emerge for 3 s. A stunned creature takes no heal assist threat, so it comes up on whoever
threatens it first: DoTs, which keep ticking under ground, or the first heals.

**Toxin and Bile.** Bite and Spray carry no aura; each triggers or links its debuff. Acidmaw's give
Paralytic Toxin, Dreadscale's Burning Bile.

- **Paralytic Toxin**, 60 s, no dispel type: a snare that deepens 10% a tick to a full stop after 18
  s, 13.5 on heroic, then Paralysis 66830, which only Toxin's removal ends. Only a Bile pulse
  removes it; Divine Shield and Ice Block purge it by school immunity.
- **Burning Bile** 66869 (24 s) pulses every 2 s on every ally within 10 yd exact, the carrier
  included, and cures Toxin on each. Carriers within 10 yd take each other's pulses: six 25H casters
  given Bile by one Spray lost three at the first tick.

**First death.** The survivor gets Enrage 68335 (+50% damage, permanent). Toxin from a lone Acidmaw
has no Bile left to cure it: its Spray 4 s after Dreadscale died killed both victims.

**What the bots do.**

- **Kill target: Acidmaw first. User call**, for its uncurable lone Toxin. Ranged hit it in either
  form; melee stay on the mobile worm, out of the stationary one's Sweep. One per-instance switch
  moves all melee to Acidmaw once Dreadscale's health % is 5 points under it and back once 5 over: a
  bare `≤` flipped every melee bot 20-34 times in 41 s.
- **Holds** take the worm from `BeastOf`.
  - Under ground, the holder closes to 20 yd of a worm coming up mobile and into melee of one coming
    up stationary: the worm walks to its taunter ([xt002.md](../ulduar/xt002.md)).
  - Up, a holder the worm isn't hitting taunts, but not the mobile holder while it spews at another
    tank. The taunt waits for cooldown and range: `CastSpell` turns the bot to its target even when
    the cast fails. A lone living tank holds only the mobile worm.
  - **Drag**: the mobile holder walks the worm on once melee at it would stand in a pool 5 s on or
    in Sweep, always onward, so its front keeps pointing the same way. **No drag while he spews**,
    and one in flight stops. It waits up to 6 s for a Toxin carrier walking to that holder's Bile.
    On heroic the drag looks along the wall first (36-42 yd out), as the pools outlive the 13 s
    between them; off the stationary worm beats the edge.
- **Redirect** (`northrend worms redirect threat`): from the submerge on, rogues serve the mobile
  worm's holder, hunters alternate between both. The generic main-tank redirects are zeroed while a
  worm is engaged ([README.md](../README.md#threat-redirect--the-rubric)).
- **Threat brake** (`northrend worms threat brake`): a DPS bot stops damaging a worm at 90% of its
  holder's threat, resuming under 80%. Every worm swing at a non-tank killed it. Tried first,
  dropped: no drag on a thin threat lead.
- **Reposition** (`northrend worms reposition`, `ACTION_EMERGENCY + 6`): **one mover per bot for
  every worm hazard and the cure walk**, since two movers clear each other's MotionMaster. Holders
  sit it out unless they're runners; everyone does while an Icehowl charge is latched. In order:
  - **Run** and **cure**: a Toxin carrier walks to within 6 yd of the nearest Bile carrier; one
    stuck (a holder, or snared 70% or more) takes the nearest free Bile carrier as its runner, never
    a human. Bites refresh Toxin, so a mobile Acidmaw's tank is never cured otherwise. Long walks
    spend Nitro Boosts; blocked ones turn (`direct`, `detour`, `partial`). Their spots clear only
    the real cone, and also refuse the worm's front half within `WORM_TANK_OFFSET`, as the core's
    cone takes anyone within 2 yd from any bearing.
  - **Bile scatter**: carriers with fresh Bile near each other are dealt spots in guid order, each
    12 clear of the others and in heal reach. Searching one by one cost 3 pulses each.
  - Otherwise the first rule the spot fails, centre to centre. A circle on another member sits on
    its held spot while it has one:

    | Rule | Who keeps clear | Trigger / clearance | |---|---|---| | Pool | everyone | radius now +
    1 / radius 5 s on + 2 (its end size would keep melee off the worm for its whole life) | | Spray |
    all but a cure walk, of the target; the target, of every member within 24 yd | 12 / 13, urgent;
    only both walking opens 10 yd inside the cast | | Bile | a bot without Toxin, of every carrier;
    a carrier, of everyone but Toxin carriers, melee too | 10.5 / 12 | | Sweep | all but the holder;
    a melee on a stationary worm only during the cast | 16 / 18 | | Clump | ranged and healers
    without a debuff, of the mobile worm | 9.3 / 11.3: pools drop at its feet | | Spew | everyone,
    of the armed cone: spewing, or within 4 s of the next | cone + 5° / + 12°, to 57.5 yd; a cone
    kept up all the time turns with the Emerge swings | | Spread | ranged and healers without a
    debuff, of each other and of the mobile worm's melee | 10 / 13, only with a stationary worm up | |
    Melee | melee without a debuff on the mobile worm, held to its stand | 2.5 off it | | Reach | a
    bot whose `reach melee` or `reach spell` would cross a pool or end in one | the reposition goes
    round |

  - **Melee stands**: 8.3 yd from the mobile worm, 54° either side of its back in two groups. Stand
    and rear arc apply only once the worm has stood 500 ms: off a walking worm both are stale by the
    next tick.
  - **Spread test**: of casters within 10 yd of each other only the highest-guid one fails, so one
    moves and the rest keep their spots.
  - **Every spot** stays within 44 yd of the centre, on the floor, outside the armed cone, with a
    straight walk that crosses no pool, Sweep or Spew: checked only at its end, a walk went through
    a pool's centre and killed the bot. **No coordinates.**
  - **Search**, the first tier with a spot: `stand`, `full`, `pair` (one neighbour allowed, guide),
    `nospread` (not on heroic with Dreadscale stationary, where a shared Bile kills at the first
    pulse); urgent only `escape`, `loose`, `cross`. So **spread relaxes before reach**, and a
    non-urgent move never drops reach: with no spot it backs off 1 s.
  - **Held spot** (`nb.wormhold`): parked within 1 yd, walked back past 2.5. It releases when a rule
    its tier honoured breaks there, the worm phase or the target changes, or the anchor moves;
    escape walks release on arrival, never parked, as they ignore reach.
  - **Urgent** moves (in a pool, a Spray, a pulse, a Sweep or a Spew under way) are
    `MOVEMENT_FORCED` and break a pinning cast, another bot's tick for a bot mid hard cast.
- **Guards**: `move guard` holds every other mover while the walk is in flight; `spot hold` holds
  the generic movers by name, not the Reach family, so reach to heal still runs; `pool reach guard`
  and `spew reach guard` stop generic reach into a hazard; `bile reach guard` keeps a melee carrier
  off the stack for the Bile's 24 s; `follow guard` zeroes follow while a worm is engaged, since a
  submerge drops every target.
- **Pools outlive the worms** (25H: 60 s, into Icehowl), so the pool list stays read while the
  Beasts gate is open: one from Dreadscale's last seconds killed 6 once the breath stands walked 17
  bots into it. `northrend worms leave pool` walks a bot out; breath bearings, the charge dodge and
  staging clear them; a self-res waits while the corpse lies in one.
- **Toxin no Bile can cure**: each carrier gets one healer bot, by throughput order, HoTs last. A
  non-tank paladin or mage snared 70% or more casts Divine Shield or Ice Block **before** Paralysis:
  `CanCastSpell` refuses everything under lost control. Cloak of Shadows has no school immunity.

## Icehowl

Combat reach 14, so melee range is 16.8 yd and a hunter's dead zone 21.8. He runs 16 yd/s.

- **Whirl** (67345 / 67663 / 67664 / 67665), every 16 s: 15 yd centre to centre, knockback ~31 yd.
  Melee at 15.5-16.2 hit him from outside it. He follows a thrown tank, 24-44 yd within 4 s.
- **Ferocious Butt** (66770 / 67654 / 67655 / 67656) on his victim at 8.5-9 s, then every 14-17 s:
  2.5-3 s stun and 42k / 69k / 55k / 83k.
- **Arctic Breath** (66689 / 67650 / 67651 / 67652, started by 66688), first at 17-20 s then every
  20-30 s, at a random player, tank included. An instant 5 s channel that picks its victims once, so
  nothing telegraphs it and **only standing apart beforehand helps**. 100 yd, **60° wide on 10N
  only** (`spell_cone`), 24° on the rest, centred on the target's bearing. 5 s stun and 15k / 20k /
  20k / 30k in all.

**The charge**, 35 s after the pull, then 30-50 s after a rage or 44-47 s after a daze. He is
`REACT_PASSIVE` while in combat only during this cycle, which makes that an exact read.

1. He jumps to `ARENA_CENTER` and drops his victim.
2. 0.9 s after landing, Massive Crash (66683 / 67660 / 67661 / 67662), 1 s cast: 150 yd, damage and
   a 6.5 s stun where they stand.
3. 3.9 s after the crash he gazes at a random player: `UNIT_FIELD_TARGET` holds it. The charge ends
   50 yd out along his line to that player (46 toward the gate).
4. 1.8 s later Roar, 1.5 s cast; the crash stun comes off about then. Only normal grants Surge of
   Adrenaline (+50% speed).
5. 2.8 s after Roar starts he jumps ~36 yd back off the line, and 2 s later charges at 65 yd/s,
   target cleared.

**Contact is tested twice, not along the path**: any living player within 12 yd about 100 ms into
the charge, and again on arrival. A hit casts Trample 66734 (50k) and Frothing Rage (+50 / 50 / 75 /
100% damage and haste, 15 s). A clean charge ends in Staggered Daze 66758 (15 s stun, +100% damage
taken): the burn window. The post-daze breath lands 0-1 s after the stun. Tranquilizing Shot removes
Frothing Rage on every difficulty (core `69ac8258c`).

**What the bots do.**

- **Charge line**: at the gaze it runs centre → target, once he is further out his position →
  centre, frozen to the cycle's end. **Not his facing**: after the jump back he faces away from it.
- **Dodge** (`icehowl clear charge path`, `ACTION_EMERGENCY + 8`): a bot within 14 yd of the lane
  walks 16 clear of it, `MOVEMENT_FORCED`, breaking a cast. The whole lane, not the two contact
  points: a server stall moves the first test along it.
- **`icehowl charge guard`** zeroes every mover but attacks, the dodge and the pool walks, gap
  closers included: melee chasing his start point meet the first contact test.
- **Arctic Breath spread** (`icehowl move to breath stand`), by bearing round him, since the cone
  ignores distance:
  - **On** while he is the only beast engaged, standing, no charge latched, and his victim in his
    melee range. A layout holds through his walks and for 1 s of grace, or it flips every ~100 ms.
  - **Daze**: off until 5 s are left; then healers and melee take their bearings before the
    post-daze breath. **Ranged DPS walk only once the stun ends. User call**: the doubled damage
    comes first.
  - **Bearings** step by half the cone plus 6°, outward from straight behind him, never near his
    front. Each is probed for room, as the walls cut them; up to 11 (5 on 10N). They re-latch when
    he moves 8 yd or his victim's bearing turns 30°.
  - **Deal**: healers, melee, then ranged, by guid, sticky until a bearing holds 2 more than the
    emptiest (at 1 it would only swap which holds the extra one). Melee only within 57° of his back:
    past 90° he parries them.
  - **Stand**: the bot's own distance clamped into its band: melee 15.5-16.2, healers 16.5-18.5,
    ranged 23-26.5, all `static_assert`ed. `MOVEMENT_COMBAT` and no interrupt: the breath is
    healable.
  - A healer holds off while its heal target is out of reach of its stand. `icehowl breath spread
    guard` zeroes `set behind`, as he faces each breath target for 5 s.
- **Hold**: taunt only while his victim isn't a tank and he isn't passive; no drag, since every
  charge starts at the centre and ends at the wall. Defensive under Frothing Rage. `icehowl daze
  nitro`: melee short of him boost into the daze.
- **Burst**: lust is held through Gormok and the worms, then goes at the daze or Icehowl ≤ 50%;
  other burst cooldowns only in the daze or ≤ 30%. **Two nodes cast from the daze's start inside
  their own action** (`icehowl daze lust`, `icehowl daze burst`), since the base tank-held gate
  re-arms 3-5 s in and no multiplier lifts another's zero. They live here, not in the shared gate,
  by the user's call. Not in the rotation: Army of the Dead (its channel would eat the stun),
  Readiness, Fire Elemental Totem, potions, the tanks' own.

## Known gaps

- No Hand of Freedom or defensive for a Toxin-snared tank, no taunt swap off a paralysed mobile
  holder, and no raid cooldown when a Spray lands on several players or on Arctic Breath.
- A Spray can still splash: a pinned, stacked melee group (the dodge needs ~0.9 s of the cast); a
  target walking into someone past 24 yd, or the same way as its neighbours; a healer `reach party
  member to heal` walked into the melee.
- On heroic with Dreadscale stationary, a caster with no `full` or `pair` spot stays where it
  stands. Ranged reach binds to Acidmaw, so with it at the arena edge the floor in reach stays
  small.
- DoTs aren't refreshed on both worms before a submerge (guide), and nothing chases the achievement
  (both worms within 10 s).
- A healer needs heal reach of both holders: with the worms far apart it may stay put or escape out
  of reach.
- The path test covers pools, Sweep and Spew, not Bile carriers on the way; `reach party member to
  heal` walks through pools.
- A Toxin'd holder of the stationary worm gets no runner until its worm submerges; nor does a
  carrier whose only Bile sits on the mobile holder.
- Burning Bile keeps pulsing after the worms, with no Bile rule left (25H: 337k on clean bots in 40
  s).
- Nitro Boosts spent on a cure walk are usually still cooling at Icehowl's first daze.
- A hunter that can't Steady Shot can spend held Misdirection charges on the mobile worm.
- No Hand of Protection on a snobolled healer or caster, no external on Ferocious Butt (guide).
- **No external on a Frothing Rage victim: declined by the user.**
- Gormok: no spread against Fire Bomb, the dodge is the only answer; a caster pinned by its own cast
  can eat the impact; the dodge ignores worm hazards in a heroic overlap.
- Icehowl: humans and tanks hold no bearing, and about two bots share one, so a breath still freezes
  two; no spread in a heroic worms overlap; **no tank turns his back to a wall** (guide), so Whirl
  moves him every 16 s and a breath can catch the raid compressed behind him (17 frozen on 25H).
- A walk can't re-aim while its own booking is in flight.
- Staging ([README.md](README.md#pre-pull-staging)): Gormok's closest caster stands are 7.1 yd
  apart, under Fire Bomb's 8. Every non-tank stand waits past its beast's release clearance, so
  melee walk 7-14 yd in.

## Test runs

Scenario `totc-beasts` ([raid test runs](../../systems/raid-test-runs.md)): Barrett's gossip
([README.md](README.md#test-runs)). Three tanks and four healers at 25, two and two at 10; the pick
needs a paladin for the Impale reset.

**Done** at 25H, 30 kills of 30 on both `9aed8c1b4` and round 6 (`9840f4b4f`), the 10H check passed
before round 5 and none after it. Round 6 left the last two snobolds for the walk-in and moved lust
and cooldowns to the daze's start: median kill 6:44 → 6:31, first daze 23.6% → 26.9% of his health.

**Open**, none picked:

1. Worm holders die: Acidmaw's under Toxin, Bite and Spew, the enraged lone worm's, Dreadscale's
   mobile holder with Bile. Needs a healing and defensive read.
2. A ranged under Spray's Toxin waited 34.8 s with no runner.
3. Impale on a Gormok tank (4 stacks at 1:54).
4. Melee DPS walk across the room to a ranged or healer rider's snobold: the melee pick has no range
   test. Untested whether it costs.

## What a trace answers

`tools/botobs/bosses/northrend_beasts.py --help` lists the views. The rows, under `postmortem.py
<file> --notes nb.`:

| Key | Says |
|---|---|
| `stage`, `worm` | engaged beasts as a mask, 1 Gormok, 2 a worm, 4 Icehowl; the worm phase: 1 Dreadscale mobile, 2 Acidmaw mobile, 3 under ground, 4 lone Dreadscale, 5 lone Acidmaw |
| `tank`, `swap`, `hop`, `defensive` | a tank's duty and beast; the swap tank's read; the Impale reset deal; the defensive picked |
| `dps`, `snobold`, `brake` | a DPS's target by branch; its snobold pick (`left` waits for Gormok's death, `far` out of range); worms its brake holds it off (1 Acidmaw, 2 Dreadscale) |
| `bomb`, `dodge`, `poolmove`, `wormmove` | the walk's branch: `move <yd>`, `tight`, `hold` its own walk in flight, `clear`, `none` no spot, `locked` another walk holds movement, `pinned`, `stunned`; `wormmove` adds the reason and the search tier |
| `wormhold` | a held spot: `set`, `park`, `unpark`, `release <cause>` |
| `cure`, `toxinheal` | `seek <Bile carrier>`, `run <Toxin carrier>`, `wait`; a healer's carrier of Toxin no Bile can cure |
| `charge`, `gaze` | 0 none, 1 crash, 2 gaze, 3 charge, 4 daze, 5 rage; the gaze target |
| `spread`, `arc`, `breath` | a bot's bearing from straight behind him; bearings kept; 0 off, 1 up, 2 grace, 3 moving, 4 daze |
| `nitro`, `burst` | events per use. No Death Wish or Recklessness: their actions return `false` on a cast too |

- `haz` rows: the charge lane (66734), Spew (a wedge per cast), Fire Bomb (66317, `ttl` modelled).
  None reaches `snap.hz`, so no death block says STOOD IN. A Slime Pool is a creature (35176) whose
  radius only the reader rebuilds.
- Creature auras are invisible: `charge` 4 and 5 are the only record of how a charge ended, `worm` 4
  and 5 of the Enrage. On 25N an Arctic Breath is only its `aura` applies. A Bile pulse's `dmg` row
  always names Dreadscale, never the carrier.
