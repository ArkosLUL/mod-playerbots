# Auriaya

No hard mode. Entries are shared; Sonic Screech is the only difficulty pair the strategy reads.

| Mechanic | Ids | Handling |
|---|---|---|
| Sonic Screech | 64422 / 64688 | **Soaked, never dodged** — see below |
| Terrifying Screech | 64386 | Fear every 35s from the pull, so the whole fight is one anti-fear window; the shaman's own earth totem nodes are held for it (the slot holds one totem, or Tremor is replaced on the next GCD) |
| Sentinel Blast | 64389 | Raid-wide, **not** a cone: no `spell_cone` row, and its SpellScript strips non-players. Its ticks grow (5.8K, 11.6K, 17.5K at 25): healed through up to the second, and a third killed nine. Only the class nodes interrupt it |
| Sanctum Sentry | 34014 | Assist tank 0 taunts each loose one, the DPS kill its target (see below); Strength of the Pack (64369) buffs the boss and each other while they live |
| Feral Defender | 34035 | Random aggro (61906) makes it untankable — focus-killed, never tanked |
| Seeping Feral Essence | 34098 | Non-selectable stalker, one per Defender life. Aura 64458 (25N 64676) ticks 64459 (25N 64675) every 1s: ~4,500 damage at exactly **5 yd** from its centre, both sizes. Dodged at 7 |
| Guardian Swarm | 64396 | Tank DoT, left to the generic dispel |
| Enrage | 47008 | 10 min, unhandled — no enrage awareness exists anywhere in the module |

**Sonic Screech is a damage split, not a dodge.** `spell_custom_attr` carries
`SPELL_ATTR0_CU_SHARE_DAMAGE` on both ids (64422 also `IGNORE_ARMOR`; 64688 does not — upstream
asymmetry), so the 120° cone (`spell_cone`; radius index 31, **80 yd**) divides **60,125–69,875** (10N) or **190,000–210,000** (25N) among
everyone it hits. She faces her victim, so the old design — non-tanks sidestepping out while the main
tank arc-stepped her away from the raid centroid — left the tank eating it unsplit, a guaranteed death
at 25N. It also never converged: each tank step swept the cone across the raid, and the bots it clipped
moved, shifting the centroid the tank steered by. Bots soak it now, and there is no
cone node left.

**Anchoring is hybrid**, because she walks to her victim and cannot be pinned to world coordinates
the way XT-002 is:

- **Main tank** → a fixed spot from `ULDUAR_AURIAYA_MAINTANK_SPOTS`. A stationary tank is the entire
  facing control; there is nothing left to steer.
- **Ranged and healers** → a **soak band** off her live boss→victim bearing, not a point: the cone
  reaches 80 yd, so no exact range matters. A bot inside the stay band (±45°, 8-28 yd, 7 yd clear of
  pools) holds; one outside walks to the nearest clear spot (8 yd) on the narrower target band (±30°,
  12-24 yd), so a small turn of hers moves nobody. All bots also hold **while she walks**, or every
  tank station walk re-aims the whole ranged half. Reading her live victim keeps the split working
  when a human tanks.
- **Melee and assist tank 0** → unanchored. Melee sit behind her and do not soak; at either raid size
  the remaining soakers already make each share small.

Its `OwnMovement` rule zeroes generic movers for the anchored roles only, or the anchor oscillates.
It keeps `Attack`, `Reach` and `ReachHeal`: a blanket veto would kill targeting and strand healers
out of heal range. 28 yd stays inside `SpellDistance` (28.5).

**The floor is a round room ~45-50 yd across with a drop past its edge** (navprobe, map 603), not a
box. A fixed spot 20 yd past the tank put the ranged stack 2-3 yd from that drop by the third station.
Soak candidates (9 bearings × 4 ranges) are tried clear-first, then fewest pools, then shortest walk,
each raycast from the bot with `CheckCollisionAndGetValidCoords`; one clipped over 1 yd is past the
edge and dropped.

**The pools are permanent**: summon 64457 has `DurationIndex 21` (−1), no SmartAI touches 34098, and
the Defender's 30s respawn never despawns them, so up to 9 accumulate per pull. Hence stations: three
tank spots 5/15/25 yd from her spawn (1956.2, 49.32, 411.36) along her home facing (−0.955, 0.296),
away from the corridor at +x. The tank takes the **lowest station whose spot is 10 yd clear of every
pool** (pool radius plus its 3 yd tolerance). A fouled spot never turns clean, so the index only moves
west, by construction. All fouled: the spot furthest from its nearest pool. Only the tank computes
it; the rest follow her, so no two bots can disagree.

**Retirement must not read anything derived from her live position**, however much cheaper it looks.
She follows the main tank and the main tank follows the verdict, so it oscillates: retire station 0,
the MT walks to 1, she follows, station 0 reads clean, the MT walks back. A pool *count* with ties to
the lowest index reversed too: one pool on spot 1 fouled all three equally and sent the tank back east.

**Pool distances are centre distances.** `IsWithinDist` adds both units' sizes (the stalker's
combat reach is 1 or 3, a player's 1.5), so a 7 yd grid search reaches 9.5-11.5 yd; `IsInAuriayaPool`
re-tests with `GetExactDist2d`. In a pool is under 7 yd, a clear spot 8, so a bot parked on one can't
drift back into a dodge.

**The escape** goes to the bot's own spot when that is 8 yd clear: the tank's station, a ranged bot's
soak spot. Otherwise, and for melee leashed to her, it takes the nearest ground on the floor within
12 yd: fewest pools, then shortest walk. Furthest-from-pools (`MoveAwayFromCreatureAction`) dragged the
tank up to 12 yd and swung her cone over the raid, and walks bots out of the room once the pools pile up.
It interrupts a cast first and moves at `MOVEMENT_FORCED`, the encounter's only forced mover: a cast pins the feet ([pitfalls](../../engine/pitfalls.md#a-bot-mid-cast-cannot-be-moved-at-all)),
and a 25N warlock once stood 37 s in a pool chain-casting. `AuriayaRaidPositionTrigger` stands down while
the bot is in a pool, and while its own spot is fouled (every station, or the whole band), or the
escape and the hold take turns walking it back in.

Probes: `auriaya.station` (MT's index) and `auriaya.soak` per ranged bot (`hold`, `move`, `boxed`,
`none`). Baseline before the band (Chronicle, 25N, 16 possible soakers): Screech split 15-17 per cast
on most kills, 3-4 on the ~168 s cast in two of six; at most 12 pool ticks on one player, except the
39 above on the one bot-tanked kill (2026-10-17).

Kill order is **Sentries → Feral Defender → boss**: sentries stay dead and drop the boss's buff, where
each Defender kill costs a pool and buys 35s. Targets are picked in code — bots set no icons, but a
mark a player sets still wins. Melee take the Defender only within 15 yd of the boss, or they chase it
across the room as it re-rolls aggro. It feigns at 1 HP wearing `UNIT_FLAG_NOT_SELECTABLE`, so every
candidate is checked with `IsDownOrFeigning` after `GetUldUnitByEntry`. Savage Pounce (64666)
fires only at 8–25 yd from the sentry's own victim, so a tank holding it in melee is the whole
counter.

**Sentries (2 at 10, 4 at 25)** each cast Strength of the Pack (64381: +30% damage to allies within
10 yd), so a stacked pack one-shots a non-tank (38–44k, 25N). Assist tank 0 takes the nearest loose
one: on a non-tank first, then one out of combat, then one on another tank (`GetAuriayaLooseSentry`,
probe `auriaya.sentry`: `dps`, `free`, `tank`, `none`). Out of taunt reach (25 yd, in sight) it walks
to 20 yd: class taunts reach 30, so a Sentry still closing in can't leave it a yard short; in reach it
fires only with the class taunt ready, and then targets the Sentry, since a taunt doesn't move the tank's
own target — except off another tank, where it is safe and a retarget
drags every DPS along. Picking in grid order, it re-taunted one off the main tank while another
killed a warrior.

**That walk follows the navmesh** (`GetAuriayaSentryTauntSpot`), never
`MoveTo(WorldObject*, distance)`: that one takes a point on the straight line
and looks for its floor from 2 yd over the height between tank and Sentry. The
line crosses a spot in the room's middle no bot can stand on ((1951-1956,
60-64)) and a slope up to z 417.7, where the lookup starts under the floor and
returns the raw terrain, z −27.7. A path that long makes `DispatchMovement`
teleport a low-activity bot, as one still out of combat is, and the tank stood
down there all fight. A Sentry that is itself under the floor gives a player a
straight line marked as a normal path (`PATHFIND_NOT_USING_PATH`); no walk then,
nor to any end under z 410 (nobody stands below 411 in the room).
Inside taunt reach but out of sight, as from that slope, it walks on to the
Sentry instead of stopping at 20 yd.

**Generic reach walks have the same trap at the target's own spot.** A Sentry
running up that slope keeps a server height over 2 yd under it for a tick
(415.6 at (1968.9, 47.4)), the lookup there returns z −27.7, and two dealers
still out of combat were teleported down for the whole fight. `auriaya floor
reach hold` drops `Family::Reach | ReachHeal` while the lookup at the action's
target lands under z 410 (`AuriayaFloorMissedAt`); a running Sentry is past it a
tick later, and nobody walks after one that sank.

**The DPS kill the off-tank's target** (its `GetVictim()`, so a human counts), where its threat is
highest, or between Sentries a bot off-tank's next pick, which it takes a few ticks later; the nearest
Sentry only while it is dead or has none (probe `auriaya.focus`: `offtank`, `nearest`, `none`). On
nearest they spread over the pack and pulled Sentries off it. Targeting never drops to a lower priority,
and within one entry switches only for a candidate 10 yd closer, or two Sentries ping-pong the raid; the
off-tank's Sentry skips that rule, since its threat is there. Generic tank assist tabs to the lowest-threat mob about once a second, so the off-tank's `TankAssist` is zeroed
while a Sentry is in sight and it keeps one until it dies; next, the nearest on itself, else the
nearest in combat.

**The off-tank meets the pack ready**, 13-14.5 s after a pull on her alone. A
druid tank shifts to bear between pulls within 100 yd of her first main-tank
spot, on a row under the druid buff rows, which need caster form; failing that,
first thing in the fight. Then `caster form` is held off him, and Nature's Grasp
until he is in form: cast first, its global cooldown put the shift behind the
first hits, 19-26K each against 12-17K in form, and two off-tanks died. With a
Sentry within 35 yd (at most 2.6 s out), none on him in melee and no defensive
with 3 s left, he casts the strongest he can pay for, runes included
(`PickAuriayaOffTankBrace`, probe `auriaya.brace`: the button or `none`). A Death Knight has no runic power yet for Icebound Fortitude,
so there it is mostly Vampiric Blood.

**No off-tank alive** (no third tank, by choice): the main tank keeps her and taunts at most two
Sentries, only ones on a non-tank within 30 yd, never walking or retargeting (probe
`auriaya.sentry`: `dps`, `full`, `none`). Its `TankAssist` is zeroed then: with one tank left it
takes the nearest Sentry it lacks aggro on, and reach drags her cone along (22 s off her after a
25N off-tank death).

**Every Auriaya trigger resolves her through `GetAuriaya`, by entry**: through
[`"find target"`](../../engine/pitfalls.md#things-the-bot-cannot-see) any bot fighting a sentry or the
Defender silently lost its dodges and its anti-fear. `GetAuriaya` and `GetAuriayaRoomPools`
share one scan per bot per tick (`RefreshedAuriayaRoomScan`, `thread_local`, keyed on `botAI` and
`getMSTime()`), since each node otherwise ran both grid sweeps twice on the tick it fired, trigger then
action; the soak spot, which both ask for and which costs raycasts, is cached there too. It is a cache, not
a latch, so `thread_local` is safe: a bot never ticks twice in one ms and runs a whole tick on one thread.
It holds guids, pools included, so a despawn between reads drops out instead of dangling.

Pools and Sentries are searched off her, not the bot: a bot off its anchor can be out of reach of the pool
fouling it, and the pack walks in behind her out of the bot's sight. The targeting action collects its three
entries with the check behind `"nearest npcs"`, the boss and Sentry lookups theirs with the one behind
`"possible targets no los"`, entry tested first: the same units in the same order, without a sight raycast
for every pet and totem or a rebuilt copy of the whole list per call.

**Nothing pulls before a player does.** Every node that pulls waits for `IsAuriayaEngaged` (her
`IsInCombat()`): targeting, the sentry taunt, the anchor and both rules. Ungated, the targeting
action's own `Attack()` pulled the room for the first bot to see her, and the anchor walked the raid
to its spots early. A Sentry's `JustEngagedWith` puts her in combat, but not the reverse: her formation
row (groupAI 2) never makes the Sentries assist her, while theirs (519) pulls the whole pack onto
whoever engages one. So when she alone is pulled (a ranged pull, the test harness's aggro start) the
pack trails her in out of combat, and while an off-tank lives, targeting also waits while one within
30 yd of her is (her formation keeps them 7-12 yd behind her; `AuriayaSentriesUnengaged`), leaving the
off-tank's taunt to open on it. Ungated, a cat's Faerie Fire or a shaman's wolves put all four on one DPS.
The pool dodge, anti-fear and fall from floor run on presence in her fight; fall from floor also runs
between pulls within 263 yd of her first main-tank spot (`NearAuriaya`). Relevance ranks urgency: bear
form `ACTION_RAID + 5`, fall from floor and the off-tank's defensive +4, sentry
taunt +3 (a loose Sentry buffs her and pounces anything 8-25 yd off), pool dodge
and anti-fear +2, targeting +1, then position, the Sentry cooldowns under every mover. The
fall-from-floor teleport goes to the tank's station or a soak spot raycast from her (the bot is under the
floor), and to the raid leader only without one, since the leader may be out in the corridor.

**A bot under z 410 finds her without the height** (`FindAuriayaAbove`), since she is ~440 yd above it and
every other search is 3D. Only while she is in combat: Vezax's room lies right below hers (z 342), inside
`NearAuriaya`'s reach, and its raid would be teleported up.

**Six offensive cooldowns are used on the Sentries by a row of their own** (the user's call): Bladestorm,
Starfall, Cold Blood, Kill Command, Feral Spirit and Empower Rune Weapon. Sentries rank as bosses, so the
shared `raid tank hold` keeps these off them until a tank has held one, which cost two thirds of the casts,
and vetoes multiply, so no rule here can lift it. `auriaya sentry cooldown action` casts them through
`DoSpecificAction`, past every multiplier (probe `auriaya.burst`): on a Sentry that is the bot's target,
in reach and in combat, under the raid's own go (`IsAuriayaSetDpsPriorityDue`), with no wait for a tank and
with the class rotation's own condition (moonkin form, Envenom, no rune left). Every other cooldown keeps waiting.

**No burst cooldown fired here, for a reason nothing in this room explains.** Sara (33134), the idle
Yogg-Saron phase-1 NPC, is a static spawn 114 yd away, and `Map::OnCreateMap` loads every grid of an
instance map, so she is alive and findable from the moment it is created. `UlduarBurstWindowMultiplier`'s
Yogg branch matched her on **presence** within 200 yd and returned "not phase 3", zeroing lust, potions
and trinkets for the whole fight. It keys on Yogg-Saron's boss state (`BossStateGateLive`) instead. When
burst goes missing on a boss with no burst logic of its own, suspect a neighbouring encounter first.

Even open, the framework dwell keys on the **bot's own** target, and Sentry and Defender both carry
`type_flags 108` (boss mob), so they pass `IsBossCreature` and never redirect to the main tank. Expect
lust in the Defender-down windows rather than at the pull.

**Crazy Cat Lady requires no sentry killed, so it is incompatible with the kill order.** Bots
optimise for the kill and, per the follower model, never chase achievements.

## Test runs

Scenario `uld-auriaya` ([raid test runs](../../systems/raid-test-runs.md)): an
aggro start on her alone, wherever her patrol has her (~185 yd off), so her
Sentries trail in unengaged; kept by choice, since a ranged pull or a
Misdirection does the same. The raid drops up the corridor off the ring's
north-west corner (1922, 80, 412.4), 41 yd from her path and 45 yd short of the
Twilight pack. The Storm Tempered Keepers are despawned: a pair stands on her
tank spots. The pick needs a priest (Fear Ward).

**Done** at 8 of 10 clean per roster design, met since `61011f323`, with 0-death
kills at both raid sizes. Baseline on `9aed8c1b4` (25-man, item level 226, 30
pulls): 29 kills, one wipe (design C), median 3:08. No off-tank had a defensive
up when the Sentries reached him, none of the 20 bears was in form at the pull,
and two died at 0:14. With both, on `9c5770c57`: 30 kills, 7 deaths (45), the
slowest 3:30 (5:11), no off-tank dead in the opening. With the off-tank on the
navmesh, on `f43c5bc90`: 58 of 58, all clean, no off-tank under the floor.

**Open:**

- Sentry melee killed 34 in 58 pulls on `f43c5bc90` (6 in 30 on `9c5770c57`),
  every pull a clean kill. Sentries stood on non-tanks as long as before (5.3 s a
  pull) but lived 0.6-1.4 s longer, 21.2 s from first hit to last death, with
  two thirds of the casts of the six cooldowns above held. Those are back since;
  whether they were the whole cause is unproven.
- Before that Sentry melee killed 16 in 9 of 30 pulls. Half the turns onto
  them came from AoE and splash (Shadowfury, Death and Decay, Cleave, Whirlwind,
  Blade Flurry), which nothing holds; holding DPS AoE while the off-tank holds
  more than one Sentry is untried.
- The floor hold and the search without the height are unproven: walks aimed
  under the floor were 2 taunt and 2 reach rows of ~40,000 in those 58 pulls,
  and dropped two dealers in one.
- A bot fetched from under the floor without a station or soak spot of its own
  (melee, the off-tank) goes to the raid leader: nowhere when it is the leader,
  nor when the leader fell too. Pets that fall are not fetched (2 of 58 pulls).
- A Sentry that loses its target after the off-tank's death sinks through the
  floor, out of every bot's reach, and holds every damage dealer while an
  off-tank lives until it climbs back: 154 s in one kill, 241 s in the wipe. A
  time limit on that wait is not agreed.

## What a trace answers

`tools/botobs/bosses/auriaya.py <trace>`: `--opening` when the Sentries reach
the off-tank, his form at the pull and then, the defensive up, his first hits,
Nature's Grasp, a fall under the floor and his death; `--sentries` when each
died, the longest a living one stood on nobody (0 s in a healthy pull) and the
cooldowns cast on them by their row; `--floor` bots and Sentries under the floor,
for how long, every walk aimed there by action (a teleport drops the walk row
that caused it) and the reach walks held; `--deaths` deaths by mechanic.
`--summary` is all four. Probes: `auriaya.station`, `auriaya.soak`,
`auriaya.sentry`, `auriaya.focus`, `auriaya.brace`, `auriaya.burst`.
