# Hodir

Code: stem `Hodir` (`src/Ai/Raid/Uld/Hodir/`, one file per job under `Jobs/`), constants `ULDUAR_HODIR_*` (written `…_X`
below), prefix `hodir.`. Core: `boss_hodir.cpp`. How a rule works is in its code; here is what it is for, what was tried
and what must not change. **User call** marks a choice only the user changes.

**The deadline is 3:00, not the 2:00 the guides give**: Shatter Chest's timer **65272** runs 180 s from the engage and
breaks the Rare Cache. The hard mode needs no different behaviour, so there is no config for it: the helpers *are* the
raid's damage, the fire is the Biting Cold answer, Storm Power the biggest buff, on every pull.

| Mechanic | Ids | Numbers that drive the code |
|---|---|---|
| Flash Freeze | 61968 | **9 s cast**, every 48-49 s, 200 yd. Spares only 62464 carriers and pets |
| Shelter chain | 33173 → `62460` → `65370` + `62463` | Drift at T+0 where its target will stand, lands T+3.9: Ice Shards 14,000 in **7 yd**, then summons **33174** for 12 s |
| Trapped player | 61969 / 62226 | **300 s**, and the *next* Flash Freeze **instakills**. Free by killing NPC **32926** (helpers: 32938, 110,675 hp) |
| Small icicles | 62227 → 63545 → 33169 → `62457` | **Every 2 s** on a random player, **14,000 Frost in 4 yd** + knockback. Off for 12 s (25-man) / 24 s (10-man) after each Flash Freeze |
| Biting Cold | 62038 / 62039 | ticks every 1005 ms for `200 · 2^stacks`, cap 8. Stacks after 4 stationary ticks, sheds on the **second consecutive** tick the server reads `isMoving()` |
| Frozen Blows | 62478 / 63512 | 20 s, **15 s after each Flash Freeze**; +31,061 / +39,999 per swing (`63511`) plus a 3,999 raid tick every 2 s (`64545`). All four rows share the name: the aura ids apply, the damage ids hit |
| Freeze | 62469 | random player in 50 yd every 17-20 s, 5,549 + root in 10 yd, **dispellable (Magic)** |
| Storm Cloud → Storm Power | 65123/65133 → 63711/65134 | carrier holds **4 (10-man) / 6 (25-man)** *charges*, the cloud lasts 30 s. A **3 yd** pulse at the carrier **every 1 s**: 30 s of **+135% crit damage** (the +20% is size only) |
| Toasty Fire | 62821 → 65280 | 11 yd, 60 s, at the mage's feet every 10 s. Sheds Biting Cold every tick as movement does; procs **Singed**. **Flash Freeze wipes every fire** (62148) and nothing else does; it grants **no exemption** from the freeze |
| Berserk | 26662 | 8 min, unhandled |

**He is held mid-room**, at `…_CENTRE` (1998.0, −235.5, 432.687), or on a Toasty Fire within 25 yd. The room is x
1965-2041, y −170 to −298, and he evades outside that y band. Helpers spawn round the middle, chase him at a fixed
stand-off (priest 17, druid 22, shaman 25, mage 30) and drop zones at their own feet: early on Starlight lands west,
fires east; later they drift. **Rejected: a south-west corner hold**, which dragged him 30-55 yd to every fire and back.

- **One hold point per instance, read by both tanks: the fire itself, not a spot beside it.** Melee wrap round him, so a
  fire at his feet covers 98% of them, 80% at 8 yd. The 25 yd is measured **from the centre, never from him**; 35 at
  10-man would buy only ~1.2k. The pick holds until the fire dies, as re-picking walks him between two. A 12 yd box was
  deleted: it threw fires away.
- **The campfire is a solid object**, so every point derived here goes through **`ValidateStaticFloorPoint`**
  ([pitfalls](../../engine/pitfalls.md#movement-that-silently-no-ops)): the ordinary check parked him 5-9 yd off it.
- **The main tank stands his chase stop past the point**, so he trails onto it. The stop is read live (9.5): a fixed
  4.5, set when his reach was 5, parked him short once it was 7.5. **The off-tank stands as far off, square to that
  bearing**, so a taunt leaves him on the fire, and a tank's Biting Cold hops run square to him for the same reason.
  Taken with the off-tank holding him, the bearing turns a quarter.
- **Parked over 9 yd off the point for 2 s, he is re-aimed**, as he only walks toward his holder. The hold settles a
  median 5-6 yd off, so **keep the gap above that**: at 5 it fired inside the noise, 8 re-aims a pull against 2.6.

**Starlight (62807) measures 3 yd, whatever its DBC row (8) says**: **+50% haste** to casting and swinging, worth ×1.30
for ranged and ×1.38 for melee. That holds *one* bot at the 4.5 yd spacing icicles force, so it is a **per-bot
opportunity, never something to build a formation on**. The stand is 1.5 yd plus 1.0 tolerance: 2 + 1, exactly the edge,
held it one tick in five. **Take the margin out of the stand radius, never the tolerance**, which also stands the
trigger down.

**A Toasty Fire is worth its shed and Singed, nothing else** (×1.08 for a ranged bot in one once Singed is up). Singed
65280 is **+2% magic damage taken a stack, 25 stacks, 25 s**, a 33% proc on ranged and magic hits: melee spells and pets
proc it, white swings never.

- **The *player* carrying the fire's aura casts it**, at whatever it hits and at any range, so a fire is worth nothing
  standing empty, and **one caster in any live fire hitting him keeps 25 up**. A lapse takes 13-20 s to climb back; one
  pull sat at 0 for 11 s beside a fire nobody stood in.
- **No `aura` row can show it** ([observability](../../systems/observability.md#what-a-trace-cannot-tell-you)): each
  proc is a `cast` of 65280 on Hodir. A player can Singe itself through Biting Cold's tick.

**The caster band is 15-35 yd.** Spell range counts his bounding radius, so the book 30 understates him: 7,693 dps from
30-35 yd against 7,844 from 20-25, 4,854 past 35. **15 keeps casters off the melee, not off his swings**: an icicle or
Freeze on one group would catch the other. **A Starlight stand may come to his melee range** (10.33 yd, read live), as
the druids cast next to him; everything else keeps 15.

**A ranged bot near the top of his threat steps out of his reach** (user, rather than every ranged in it), since in
there aggro turns at 110%, not 130%: at 90% of the top tank's threat, healers included. It breaks a channel and lets a
cast finish. **Never during the Flash Freeze cast**, where leaving the shelter freezes it, **nor for his victim**, which
would only drag him off the hold. Nothing walks such a bot back in: Starlight stands and Storm Cloud rallies there are
refused or pushed out.

**Ranged and healers have no home spot**, only a **buff stand or nothing** (`DeriveHodirAnchor`): Starlight first, else
a live fire. It is never gated on holding the aura, which would re-target the bot once the buff landed, and the walk
targets the exact point, as `MoveInside`'s follow angle parks it outside the zone. Two concentric rings were deleted:
they walked bots off zones they had reached.

- **The walk depends on what the bot holds**: 15 yd for one in Starlight or a fire, which gives that up, 30 for one with
  neither. **One flat number cannot serve both**
  ([pitfalls](../../engine/pitfalls.md#a-solved-table-outlives-the-traces-it-was-solved-from)).

**The eight blocks up at the pull are everyone's** (user): melee and ranged, area spells included, break mages, then
shamans, then druids, before they turn to him; the priests are left to Melt Ice and splash. **Later blocks** go mage,
shaman, druid, inside a budget of 8:

- **The budget is one ceiling over every block up, never a per-block cap**: one freeze ices all eight helpers, so a cap
  multiplied and put every dps on ice.
- **While a mage or shaman block is up every ranged bot breaks** (user): keeping 2 on him left a 10-man one breaker for
  four blocks. **Once both mages are free, a breaker that would leave fewer than 2 on him takes only a shaman seat**
  (user).
- **Once no mage or shaman block is left the budget drops to 2**, one per druid, and 2 stay on him: nothing still on ice
  holds up the next fire or cloud. **Late priest blocks are left to Melt Ice** (user), which takes 20-33 s on one nobody
  shoots: a breaker frees it ~9 s sooner for ~34 ranged bot-seconds a pull.
- Later breakers are ranged, melee only when the raid has none (a ~21 yd round trip). **Tanks get only the boss**: he
  follows his holder onto the ranged.
- **A mage's fire lands ~9 s after its block breaks, and only the block time is a lever** (five breakers): at one a
  block the next fire came later than Singed's 25 s.
- **A shaman's second cloud of a cycle needs its block dead within ~12 s**, so shamans go with the mages (three
  breakers): it comes 30 s after the first and only before the next trap. It always came when the first landed within
  15.5 s of the blocks spawning, never from 16.4 s.
- **No helper block gets breakers once Hodir is under 12%** (**user call**, over 17) **or 65272 has under 30 s left**
  (once it has expired, the 12% alone): that wave's fire comes too late to pay. Skipping it lifted boss dps from that
  landing to 3:00 from 226k to 261k. Trapped raiders still get theirs.
- **Breakers keep to their own block**: `X on attacker` DoTs and AoE took 42-54% of their cast time, so
  `Family::DebuffOnAttacker` is blocked and AoE held, heals aside, except on the opening's ice.
- **The position node stands down for a ranged breaker**, or it walks him out of his block's reach. Healers are left
  out: nothing hands them a block, yet their target can be one.

## The Flash Freeze window is the nine-second cast and the shelter exists for five

**The cast's end, +9.0 s, is the deadline** ("the landing" below): Safe Area (62464, from NPC 33174, 9 yd) is checked
there and the fires are wiped. The ice blocks spawn at **+10.0 s** with no second check, so nothing a bot does in that
last second changes the outcome. The drift lands at **+3.9 s**, so the target covers only the last **5.1 s**, but the
drift stands from +0.0 exactly where its target will spawn.

- **Stage on the drift; do not wait for the target.** Keyed on 33174, the run wasted the first 3.9 s of every cast with
  every mover held. It parks at 9 yd from an unlanded drift, outside the 7 yd blast and the dodge's own 7.5, so the two
  never fight over a bot.
- **It parks at 6 yd and releases at 8** (9 / 11 on a drift): one number at both ends stood the trigger down on arrival,
  and the position anchor walked bots 18-22 yd back out with the freeze 2 s away.
- **Every other mover stands down for the whole cast, every role**, `disengage` and `blink` included (a Disengage threw
  a hunter out of its shelter), bar the shelter run, the dodge and the shed inside a landed shelter. Before that, 68 of
  125 bot-freeze pairs were last moved by something else.
- **Do not instead return `true` from the shelter action.** The repeated `MoveTo` answers Duplicate and the engine
  descends; that is correct, and holding the tick would silence the bot's casting for six seconds.
- **The window is gated on the cast, not a timer**, read with `FindCurrentSpellBySpellId` in [every
  slot](../../engine/pitfalls.md#detection-that-never-fires). **So is the shelter run**: a 33174 outlives the freeze by
  ~7 s, and keyed on it alone the tank flipped 8 times between shelter and spot, dragging Hodir off the centre.
- **Each bot takes its own nearest shelter, latched**, through the one helper trigger and action share (two derivations
  oscillate). One shared pick for the raid cost a p50 walk of 17.7 yd against 9.8 and led casters into his melee. It
  strands nobody (worst bot to nearest healer 21.6 yd); counting healers per shelter is the wrong test and says
  otherwise.
- **The anchor is abandoned every 48 s and that is correct**, tanks included, who are encased otherwise.
- **Residual, still open:** the dodge moves at `MOVEMENT_FORCED`, the run at `MOVEMENT_COMBAT`, so a dodge late in the
  window can hold the lock until the freeze lands. Raising the run trades a 300 s lockout for one Ice Shards hit (~41%
  of a pool): worth doing, but with its own before/after trace.

## Frost Resistance Aura belongs on a tank

**Frozen Blows is 71% of everything the raid takes**: `63511` lands a median 23,691 after resists into a 34-45k tank
pool, so the aura decides whether a swing kills. Every tank killing blow in that trace landed with it off, the
retribution paladin 44-60 yd away.

So `GetHodirResistancePaladin` prefers a **paladin tank**, then any non-healer, then whoever is left. The aura reaches
40 yd and a tank never leaves the hold point: 100% cover for the two bots that need it against 82%. The raid loses about
ten points of coverage, the right trade.

**Not the shared `BossFrostResistanceTrigger`**: it takes the first paladin whatever its spec and raises the aura
through a strategy that outlives the fight ([why](../../engine/action-selection.md#strategy-assignment)). `hodir paladin
aura multiplier` blocks the chosen paladin's other auras, or its buff strategy trades the slot with it all fight.

## One tank button per Frozen Blows window

The off-tank (assist tank 0) taunts him for each 20 s window if at or over the health floor, and the main tank takes him
back. **The floor applies only while another player holds him**: with nobody on him the taunt is the rescue at any
health, and how he comes off a pet. `hodir guard multiplier` holds `Family::Taunt` to the same test, since the class
"lose aggro" node is blind to Frozen Blows.

`hodir tank defensive action` casts `NextTankDefensive` once per tank per window. Not physical-only: `63511` is frost,
so Anti-Magic Shell counts.

- **Only after he has been on that tank 1 s**: each swap taunt drew the other tank's 0.1-0.6 s later, and cast on such a
  flip a 5 s Anti-Magic Shell runs out before the stint that kills.
- **The class nodes are held for tanks** (`hodir tank defensive hold`), released under 25% health. They fire on health
  alone and left all three off-tank deaths with no button up. No class node casts Anti-Magic Shell on a tank.

## Two icicle pools, and a dodge that leaves on one radius and lands on another

Icicle **33169** hits in **4 yd**, the drift **33173** in **7 yd**, both for 13-14,000. **The dodge leaves on the radius
that kills (plus 0.5) and lands 2 yd clear of it** (6 / 9): clearing both to 6 killed four in one pull, and triggering
on the clear moved bots out of pools they were never in.

- It takes the nearest clear spot within 12 yd: maximising distance walked Auriaya's bots into the corridor. Never
  `FleePosition`, which reads one hazard ([pitfalls](../../engine/pitfalls.md#movement-that-silently-no-ops)). With
  nothing clear it sweeps again at the radii that kill.
- It is `MOVEMENT_FORCED` to outrank the anchor. A second icicle cannot preempt it; the 4.5 yd declump spacing covers
  that, so **never escalate it further**.
- **An icicle lives 7 s but detonates at 3.7**; the last 3.3 s are inert, so half of those on the floor have already
  blown.

**A bot mid-cast cannot dodge, and every layer above it reports success**
([pitfalls](../../engine/pitfalls.md#a-bot-mid-cast-cannot-be-moved-at-all)): a Blizzard pinned one caster 5.7 s into a
killing hit. The dodge and the shelter run therefore break the cast first; that request is deferred, so the leg issued
the same tick is still pinned. **The shed breaks only a channel**, as a normal cast ends and then walks: a warlock's
Drain Soul held one from 3 stacks to its death at 7.

**A walk stopped short is never issued again on its own**
([pitfalls](../../engine/pitfalls.md#movement-that-silently-no-ops)), so `ReleaseStalledWalk` clears it after 0.5 s for
the dodge, the shelter run and the shed.

**Biting Cold's shed arms at 4 stacks, 5 in Starlight** (+50% haste is worth one more tick), **one lower while he
carries Frozen Blows** (17 of 19 deaths in three pulls fell in such a window), and runs down to 1, as the last stack
isn't worth its two ticks.

- **Arming at 2** made the shed 32.4% of accepted moves while six raiders dipped under 15% health; **at 5** Biting Cold
  ran 1.70M against 0.84-1.41M. 3 everywhere is the next step if deaths stay high in Frozen Blows.
- A fire's aura short-circuits it. It is not the bulk of the problem: 57% of what the raid takes is the `64545` tick
  nothing avoids.
- **Ask `IsHodirBitingColdShedArmed`, never `HodirBitingColdTrigger`, before standing a node down for the shed.** The
  trigger fires on *any* stack, as the action owns the latch, and bots hold exactly one for a third of the fight:
  deferring to it kept ranged out of Starlight. The Hodir actions carry no `isUseful`, which would build a trigger copy
  without the state it holds.

**The shed hops on the spot, timed to the ticks. User call**: walking 6 yd legs shed as fast but ended a median 6-17 yd
off the bot's spot.

- **A jump counts as moving while it is up**, except one starting and ending on the same point. A 0.01 yd hop at run
  speed is up ~1.4 ms and never covers a tick, so each hop stays up across the next two (1.15-2.15 s) between two ends
  0.5 yd either side of the start.
- **Melee hop toward him and back**, since a spline faces the bot along its travel and a swing needs him within 60°. No
  facing fix for the outbound hop: the whole melee shed costs 0.3-1.6k dps. Everyone else hops square to their zone or
  to him, so zone, band, pulse and hold all stay.
- **A hop holds the controlled motion slot**, so every walk answers NotAllowed until it lands: the dodge and the shelter
  run cut it first (`CutShedHop`). A normal cast is left to finish, since a hop would cancel it.
- **Walking legs remain only where no hop works**: an end inside a live icicle's trigger, both pulled in by the floor
  check, or a melee spot out of reach. **A leg must travel at least half its length**: collapsed legs at the room's edge
  left two casters standing until their own tick killed them. With nothing clear it gives up the margins and the declump
  before standing still. Its sweep keeps ranged and healers 15 yd off Hodir too.
- **Inside a landed shelter the shed keeps running through the cast**: standing out the 9 s adds two stacks.

## Traps

- **Three icicle entries, and confusing them breaks the fight.** 33169 is dodged always. 33173, the drift, **only while
  falling** and inside 7.5 yd, because the run parks on it at 9. 33174 is the shelter, never dodged.
- **Positioning, targeting and every guard rule wait for the pull** (`IsHodirEngaged`, his own combat, so whoever pulls
  flips it for the whole raid): on sight, an anchor walked the raid to its spots, the targeting's own `Attack()` pulled
  him, and a guard roots bots with no target.
- **Damage on a helper block before the pull pulls Hodir** onto the attacker: a Starfall from the old drop spot did.
  Hence the southern drop, 46 yd from the nearest block, which the user kept: a real raid enters from the south door
  too.
- **A wipe drops the whole `HodirState`** at the evade; a kept hold or `blockRank` re-pulls on the last pull's spots.
  Never key it on `GetHodir` returning null, which a bot over 100 yd away gets mid-fight. No test pull wiped, so the
  reset is untested live.
- **He is resolved by entry (`GetHodir`), never `"find target"`** ([threat
  list](../../engine/pitfalls.md#things-the-bot-cannot-see)): a bot parked on an ice block would lose him, and its
  shelter with him.
- **Anchored bots (tanks, ranged, healers) are under `OwnMovement`**, or the anchor oscillates; it keeps attack, reach
  and `ReachHeal`.
- **Melee are out of the position node entirely, not just its anchor**: every rule below it wants the bot further from
  him ([pitfalls](../../engine/pitfalls.md#role-and-index-traps)). They get a fire only because the tank parks *him* on
  one, and nothing walks them to a zone.

**The Storm Cloud carrier holds still and the raid comes to it**: the pulse is bounded only by who stands inside 3 yd.
Paired within a bot, Storm Power is worth **×1.7-1.9** to ranged and melee alike, so how many get it matters, not which
role.

- **One rally per carry**, seeded where the carrier stood at landing, latched on `Aura::GetApplyTime()` (stack counts
  repeat across carries), **per instance**, or carrier and receiver walk past each other. Both walk to the point itself:
  `MoveInside`'s follow angles put them 4 yd apart. Seeding from the carrier keeps a melee carrier's receivers melee.
  **A moving lap was deleted**: it spent the charges one bot at a time, and read off the bot each tick it walked one
  carrier 142 yd out of the room to die.
- **The receivers are fixed at landing**: every damage dealer within 15 yd of the rally, on the nearest new cloud.
  Re-testing the leash while they waited lost 11 of 143, and gathering everyone on the lowest-guid carrier lost those
  round the other. **A leash holding fewer lacking the buff than the charges is filled out to 30 yd** (user, who kept 15
  rather than 20 for every other cloud): a 10-man leash held 2.2 against 4 charges.
- **Healers and tanks are no receivers. A tank's cloud latches nobody**: he holds the boss, not the rally, and 132 such
  latches drew 28 Storm Power. Gathering on his live spot would stand melee in front of him through Frozen Blows. He
  picks the carrier, so a cloud on a tank or healer is a dead window nothing here fixes.
- **A cloud has no cap: its last pulse buffs everyone inside.** It spends a charge per receiver, but the pulse that
  empties it has already picked its targets (10-13 from 6 charges). It never lands on the carrier or on a bot already
  holding it, and neither spends a charge.
- **So the leash shares one pulse, the fourth**: walking in at once, 4-9 bots took the first pulse or two and emptied
  it. Each walk is timed to arrive in the second before it. A cast that would end past the due time is held, but not
  while rooted, while he casts Flash Freeze, or 1.5 s past the pulse; the due walk clears a pending `MOVEMENT_COMBAT`
  walk but never a dodge. **Open:** walks cut by icicle dodges, and clouds spent on pulses 1-3 by bots inside at
  landing.
- **The position node stands down for a carrier and a receiver still lacking the buff**: its anchor or declump walked
  both off.
- **Both walks fire Nitro Boosts past 10 yd** (user), each bot once a pull; ~+1k.
- **A tighter formation buys dps and pays in icicles**: time inside a lethal radius rose from 11.2% to 15.3%. Widening
  the declump radius or the clears buys that back at the throughput the stacking earned.

**Killing Spree walks a rogue into pools no dodge can predict**: it blinks the bot, so nothing sweeps for it.

**Targeting.** Healers are excluded. **5** non-healers within 45 yd break a trapped raider's block, a disjoint set per
block; it outranks the boss, as the raider dies to the next freeze. No stickiness across priority entries, or the raid
parks on helper ice, but a breaker switches trapped raiders only for one 10 yd closer. `attack rti target` stays, as a
player's mark should win. A bot on Hodir sets `neglect threat`: the fight is a race.

**Node relevance is a survival ranking**: shelter run +6, dodge +5, Frozen Blows swap, tank defensive and threat
redirect +4, targeting +3, Storm Cloud +2, shed +1, aura and position +0. Targeting sits over the shed, which moves for
seconds and would starve it. Misdirection and Tricks go to the tank holding him, since a taunt only matches top threat;
they stand down while the shed is armed, as the dump shots pinned a hunter at 4-5 stacks and killed it.

## Every mover here thrashes unless it latches

Before any latch the raid spent roughly **43% of its fight time walking between two destinations**. Latching the shed,
the Starlight stand and the rally on top of the dodge took a pull from 6:20 at 115k to 5:48 at 124k. Each cause below is
separate and easy to reintroduce.

- **The anchor stand-down tests the whole walk back, not just the anchor**: the dodge trigger goes false once the bot is
  clear, but the icicle stays lethal until 3.7 s, about 11 round trips per icicle otherwise.
- **Do not "fix" this by widening the arrival tolerance.** A dodge always displaces further than it; widening stops the
  *return*, and the formation walks randomly out of the fire inside a minute. Instead, with no stand the node is purely
  reactive: it fires only inside 15 yd of him, past 35, or clumped under 4.5 (ranged and healers only, the clump counted
  the same way in trigger and action), and one sweep clears all three.
- **Rank the ice-block breakers on latched positions** (`blockRank`): live distances re-shuffle every tick, and a guid
  rotation hands blocks to bots across the room. The opening's blocks stay out of it, or one left priest block keeps the
  first wave's spots for the second.
- **Nothing walks a bot back into a pool the dodge just left** (`IsHodirWalkThroughLiveIcicle`), toward **any** current
  target: with the check on Hodir only, `reach spell` toward ice blocks still did it 50 times a pull. Not for tanks or
  healers.
- **Tanks do not run the icicle dodge**: they walked ~50 yd round the room and took Hodir along. They eat the 14,000.
- **The dodge holds its destination through arrival** and re-validates it; clearing it on arrival bought a fresh 2 yd
  hop, 4,197 forced moves in one pull. Arrival is 0.8 yd: at 1.5 a bot still stands in the radius that re-arms it.
- **Both stands are latched per bot, and a reject must not drop the latch at once**: stateless gave 739 anchor changes,
  dropping on each reject 1,201, as the zone flips whenever Hodir drifts a yard past the band. On a reject the bot is
  offered nothing that tick. **Never dropping fails too** (33% of caster time spent on a zone left too close to him), so
  either latch drops after **3 s** of continuous reject. The walk gate is deliberately *not* re-checked: it decides
  which zone is worth starting for.

**Two things are not defects**: `hodir.shuttle` flipping `crowd ↔ held` about once a second on walking legs, which is
the designed chain, and `hodir frozen blows swap action` logging ~95% `FAILED`, the trigger retrying while the taunt
cools. Count its `OK` records.

**Re-measure the movement economy after each change, never after several.** `tools/botobs/bosses/hodir.py --help` lists
the views; `--churn`'s roles per mover name a gate that stopped gating.

| `hodir.` key | Meaning |
|---|---|
| `tankhold`, `hold` | the held fire's guid or `centre`; the point. Written on change only |
| `stand`, `starlight`, `firestand` | the kind of stand; `stand <zone>`, `held noreach` (latched, but he stands too close), `threat`, `none`. Only the position node writes `stand`, so it goes stale in a shelter, a carry or a gather |
| `dpstarget` | a helper's kind, then the guid |
| `gather`, `receiver`, `nitro` | `none`, `wait`, `walk`, `in`, `threat`; the carrier it is latched on; `cloud` / `gather` |
| `shuttle`, `stepout`, `defensive` | `hop`, `cut` or the leg's rule; the threat share; the button or why none |

- **A cache miss is Hodir's `cast` of Shatter Chest `62501`** ~180 s after the engage; the banner prints the verdict,
  and the runner's "hard mode" column can't.
- Helpers are friendly, so snapshots skip them: their ice blocks are the only position fix. Fires and Starlight reach a
  trace only as `snap.hz` rows. Boss dps comes off his health, since `dealt` counts the ice blocks too.
- **Put the zone in a note, not just the rule**: notes are written on change, so a re-latch onto another zone under a
  bare `stand` would hide the flap.
- **A Biting Cold death is the victim's own blow**: it casts `62188` on itself. `--deaths` tags a bot idle since the
  pull, which is no failed shed.

## Pace

**The cache wants his health over 180 s**: 234.6k for the 42.22M of a 25-bot test raid (his health scales with the
roster). Boss dps runs ~250k with a Toasty Fire burning against 145-174k with none, and casting% correlates with it at
**r = +0.75**: cast uptime is the metric to move, and the fire is how.

- **The first fire window carries the pace.** Since the drop moved south, 0-3:00 fell from 216-234k to 169-193k: the
  raid walks in 26 yd further and the first fire lands at 19-22 s against 18.
- **Storm Power and the fire on the ranged split a good pull from a bad one** (252k against 181k on one build: ranged
  held Storm Power 47% / 22% of their time), and so does how many clouds come. He picks the carrier, so the shared pulse
  is what lifts the floor.
- **Kept and missed pulls run level to the second landing (1:46)**. After it the misses hold Storm Power 32% against 52%
  and leave ranged on ice.
- Melee stand out of his reach 28% of their time, 10 points of it his walking.
- **Sized levers, small ones**: Singed never lapsing 0-7k, Storm Power to ranged rather than melee ≤3k, ranged fire
  placement ≤1k, the south drop ~3.5k.
- **A starved server sinks the pace, not the strategy**: pulls with a 360-666 ms median snapshot gap paced 195k against
  238k. Judge pace only near 250 ms (`--pace`).
- **A 10-man is short on Storm Power, not on time**: it has one helper of each kind and no Replenishment. Every ranged
  on the early blocks and the fill took dealers' Storm Power time from 21% to 36-46% and the cache from 2 to 13 of 30
  kills; the misses fell a median 3.1k short of 58.6k.

**Lust waits for the first Toasty Fire** (`hodir lust hold`), or 30 s: cast at the pull it ran on an opener with no fire
and no Singed and out 12 s before the freeze. The pull clock is the age of 65272 on him; without it nothing is held.

## Still open

- **Ranged pull him inside his melee range**, which the step-out targets: 127-181 bot-seconds a pull in there at 25
  before it, over a third of it breaking a block, a fifth at a Starlight stand, 15% in the shelter. Turns that begin in
  the shelter are out of its reach. Since then `--aggro` was read on one manual pull only: no turn after 0:05.
- **Who eats Frozen Blows is not stable between pulls**: one bot tank took 27 of 35 hits and died three times, the pull
  before was 19 against 10 the other way. Healing was not the constraint, so read the swap's gating before anyone's
  positioning. With a human in the second tank slot the swap has no partner.
- **The main tank's generic taunt contests the swap**: class taunts flip him back 0.1-0.6 s after each. The flips also
  cost him swings, and every tank death so far was the off-tank's, so fixing it alone may kill more off-tanks. **User
  call**: the window's tank button first, deliberate alternating taunts only if off-tanks still die; with the button
  that is ~0.1 deaths a 25-man pull, so they stay unbuilt. **Taunts on him diminish** ([taunt
  DR](../../engine/raid-mechanics-lessons.md#crowd-control-and-threat-on-adds)), so a taunt after every swing would go
  immune by the fifth, and the rescue taunt can meet it.
- **The tank drags Hodir every 48 s** on his shelter run (1.72 yd/s against 1.27). The nearest shelter already cut his
  worst run from 31.6 yd to 2.6, so re-measure before adding a tank-specific pick.
- **The taunt floor (50%) may be too low**: a max `63511` is 63.9% of a 45,287 pool and two land 2.4 s apart. The
  investigation argued for 65%; nothing records why 50 shipped. Re-measure before raising it: the floor rejected few
  taunts, so the looser value may have been deliberate.

## Test runs

Scenario `uld-hodir` ([raid test runs](../../systems/raid-test-runs.md)): an aggro start, the raid dropped at (1998,
−288), clear of the helper blocks ([why](#traps)); the Winter Revenant and Winter Rumbler packs are despawned. The pick
needs a paladin at both sizes for Frost Resistance Aura.

**Done** with the Rare Cache (user): a 25-man kill is clean only if he never cast Shatter Chest. The 10-man check waives
it (user) and passes on clean kills, rather than changing its damage pick.

| Size | Result | Build |
|---|---|---|
| 10 | 10/10/10 clean, cache waived | `75bd5a0f4` |
| 25 | 10/10/10, cache in 29 of 30, Nitro Boosts in | `4d5cf030b` |
| 25 | 10/10/10, cache in 27 of 30, a median 2:46 | `9aed8c1b4` |
| 25 | 30 of 30 kills, cache in 24, a median 2:50, everyone on the opening's ice | `9c5770c57` |

The opening's ice for everyone wins no time: druids free by 0:15 against 0:31, the first Starlight at 0:25 against 0:33,
for ~130 melee bot-seconds off him. It stays as harmless. One manual pull on the user's own roster killed at 3:06, 9.6k
short of the cache.

**Open:** [Still open](#still-open).

## What it costs

**`GetHodir` is a `"possible targets no los"` sweep**, and the helpers ask for him again and again: over 30 sweeps a bot
pass unshared, nearly 15% of bot update time. So they share one read ([shared](README.md#what-it-costs)) per trigger
pass and in a `UldTargetReadScope`, which the actions `reset()` before they act. **A rule predicate's scope covers only
itself**: an action can run between two multiplier calls.
