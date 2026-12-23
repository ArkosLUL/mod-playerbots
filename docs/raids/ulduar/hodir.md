# Hodir

Held **mid-room** at `ULDUAR_HODIR_CENTRE` `(1998.0, -235.5, 432.687)`, or on a Toasty Fire within 25 yd.
The room is x 1965-2041, y -170 to -298, and he evades outside that y band. Every helper chases him
at a fixed `AttackStartCaster` stand-off and drops its zone at its own feet — priest 17, druid 22
(Starlight on `EVENT_DRUID_STARLIGHT`), shaman 25, mage 30 (fire on `EVENT_MAGE_TOASTY_FIRE`) — and
all eight spawn round the middle (`boss_hodir.cpp` `hhd`), inside their stand-off from the centre:
priests 16.3/15.5, druids 21.6/5.4, shamans 14.5/9.3, mages 23.2/6.5. So early on none walks, and zones
land where they spawned: Starlight a median 9.8 yd from a druid's spawn and **west** of him (29 of 36),
fires 8.2 yd from a mage's and **east** (36 of 53). **They still drift**: one mage's block sat 6.2 yd
from the centre at three freezes, then 14.0 and 24.2. `ChaseRange(range)` has MinRange 0, so none backs
away, and why they moved is out of reach: helpers are friendly, snapshots skip them, and their ice
blocks are the only position fix. A south-west corner hold dragged him 30-55 yd out to every fire and
back (913 of the 1,106 yd he walked over three pulls). navprobe settles the centre and 6/12 yd rings
round it at 432.687.

**Starlight measures 3 yd, whatever its DBC row says.** `62807` is aura **193
`SPELL_AURA_MELEE_SLOW`**, whose handler `HandleModCombatSpeedPct` applies `ApplyCastTimePercentMod`
as well as all three attack timers, amount 50 — **+50% haste to casting and swinging**. The row says
8. Binned by distance the hold rate is 94/90/78% across the first three yards and 21% in the fourth,
so the edge is 3 — bots cover 1.75 yd between snapshots, which blurs medians toward 4. 3 yd holds *one*
bot at the 4.5 yd spacing icicles force, so Starlight is a **per-bot opportunity, never something to
build a formation on**: `ULDUAR_HODIR_STARLIGHT_STAND_RADIUS` 1.5 plus 1.0 tolerance, `static_assert`ed
to stay inside it (2 + 1, exactly the edge, held Starlight one tick in five for a bot reporting
arrived), and a 30 yd search radius because the step runs per bot per tick. Nothing caps how many bots
try one zone: each takes its own bearing off the centre (`FindHodirStarlightStand`), and an icicle
catching two costs two heals (one Ice Shards hit is 41% of a pool, p90 54%) against +50% haste for
both. **Take the margin out of the stand radius, never the tolerance** — tolerance also stands the
position trigger down, so trimming it just moves churn from the dodge to the anchor.

**A Toasty Fire sheds Biting Cold and feeds Singed.** `spell_hodir_biting_cold_player_aura` sheds a
stack on `isMoving() || HasAura(62821)`, so a bot standing in one sheds on every tick without walking a
step, and magic damage cast from inside one procs Singed on its target. `62821` measures true to its
11 yd (with-aura p90 11.9). Its own aura is +4 Spirit and nothing else (aura 29, misc 4), so
everything a fire is worth comes from the shed and Singed. With Singed up that leaves little for a
bot standing in one: ×1.08 for ranged, nothing for melee (paired within a bot, standing on him,
Singed 20+, no Storm Power), where Starlight gives ×1.30 / ×1.38.

**The caster band is 15-35** (`_RANGED_MIN_BOSS_GAP` / `_CASTER_MAX_BOSS_GAP`). Spell range is
measured to the target's bounding radius and Hodir is a giant, so the book 30 understates him: ranged
dealt **7,693 dps each from 30-35 yd against 7,844 from 20-25**, casts aimed at him started out to
40.1 (p99 36.2), and 35-40 is where it falls off (4,854).

**15 keeps casters off the melee, not off his swings**, which land only on his victim; nothing else
in his kit cares how close a raider stands. Melee stand a median 6-8 yd from him, so an icicle (4 yd)
or Freeze (10 yd) on one catches the other, and inside his melee range, **10.33 yd** (combat reach 7.5
since core DB update `2026_11_06_01`, was 5, + 1.5 + 4/3), a raider pulls aggro at 110% of the
victim's threat rather than 130%. So **a Starlight stand may come to his melee range**, read live
(`GetMeleeRange`): the druids cast next to him, 46% of zone samples sat inside 15 yd of him, and a
stand within 15 yd walk rose from 32.6% of caster samples at 15 to 48.3% at 10. Fire stands, the
position rules and the crowd shed keep 15.

**A ranged bot near the top of his threat steps out of his reach** (`IsHodirThreatStepOutDue`; user,
rather than every ranged in his reach):
inside his melee range + `_THREAT_STEP_OUT_MARGIN` 2 with `_THREAT_STEP_OUT_SHARE` **90%** of the top
tank's threat on him, healers included, it walks to the nearest spot `_THREAT_STEP_OUT_CLEAR` 3 past
his melee range, clear of icicles, that still reaches its target (spell range plus both reaches), so
breakers and Starlight stands step out too. It breaks a channel and lets a cast finish. Never during
the Flash Freeze cast, where a bot leaving the shelter is frozen, nor for his victim: stepping out
would not shed him, only drag him off the hold. Nothing walks such a bot back inside the 2 yd
ring: a Starlight stand there is rejected (`hodir.starlight` `threat`), a Storm Cloud receiver whose
rally lies there skips that cloud and its cast hold lifts (`hodir.gather` `threat`), and the tick
pushes a carrier's own rally straight out from him to melee range + 3, its receivers following.

**Ranged and healers have no home spot.** Nothing in his kit asks them to stand anywhere in
particular, so `DeriveHodirAnchor` offers a **buff stand or nothing**: Starlight first, since +50%
haste beats what a fire gives, else the nearest point of a live fire, capped at `_FIRE_STAND_RADIUS`
8 of its centre — park 8 / release 10 inside the aura's 11, and a bot already inside keeps the spot
it is on. Either only when the stand sits in its band (Starlight's starts at his melee range) and
inside the walk the bot will make, never gated on holding the aura, which would re-target the bot
once the buff landed. The walk targets the exact point: `MoveInside`'s follow-angle offset parks a
bot a couple of yards outside the zone. The fire *he* is held on needs no special case: with him on
it, nothing within 8 yd of it is 15 from him. `hodir.stand` reads `starlight` / `fire` / `none`, or
`block` while the bot breaks ice (below). Two concentric rings round a fixed anchor were deleted: a
usable stand sat within 15 yd on 55-73% of samples while ranged held a buff 23-24% of the time, and
the ring anchor, 12-14% of every accepted move, walked bots off zones they had reached.

**The walk depends on what the bot already holds** (`HodirBuffWalk`): `_BUFF_WALK` **15** for a bot in
Starlight or a fire, which gives up one it has to chase another, and `_BUFF_WALK_UNBUFFED` **30** for
one with neither, which gives up only the travel. 30 is the zone sweep's own radius, `static_assert`ed,
so nothing it finds is thrown away unread. **One flat number cannot serve both**, and the right one
moved with the hold ([pitfalls](../../engine/pitfalls.md#a-solved-table-outlives-the-traces-it-was-solved-from)).
30 is ~4 s of walking against a zone that lives 51 s: with him on a fire, 15 yd reaches 6.7% of the
legal stands up and 30 reaches 30.5%.

**One hold point per instance, read by both tanks** (`HodirState::hold`, set by their ticks): the
centre, or the live Toasty Fire nearest the centre that is within `_HOLD_FIRE_LEASH` **25** of it —
and the point is **the fire itself**, not a spot beside it. Measured from the centre, never from him,
so he never ends up more than 25 yd out and every tank spot stays 27+ yd inside the y band he evades
outside; 35 at 10-man would buy only ~24 s more held fire a pull, ~+1.2k. Melee wrap round him
rather than lining up behind — p50 **1.2 yd behind his centre**, p10 6.3
behind, p90 4.1 in front, |lateral| p50 3.0, pets p50 3.3 behind — so a fire at his feet covers **98%**
of melee and pet samples against 92 / 91% for one 5 yd behind him and 80 / 73% at 8. The fire procs
nothing by itself; the bots standing in it do, which is the whole reason he goes on one. Nothing puts
a fire out but Flash Freeze (`npc_ulduar_toasty_fire::DoAction(1)`, called only from
`boss_hodir::SpellHitTarget` on `SPELL_FLASH_FREEZE_VISUAL`), so the pick holds until the fire dies —
re-picking while one burns walks him between two. `hodir.tankhold` reads the fire guid or `centre`,
`hodir.hold` the point.

A 12 yd box with a 2 yd backstep and a 7 yd reach existed only to keep the ranged ring out of the
**chamfered** SW corner (the floor bevels from ~(1966, -274) to ~(1990, -298)). With the ring gone it
just threw fires away — a fire burned inside 25 yd for 47-79% of 0-3:00 against 27-51% held — so it
was deleted.

**The campfire is a solid object**, so every point derived here goes through
**`ValidateStaticFloorPoint`** ([pitfalls](../../engine/pitfalls.md#movement-that-silently-no-ops)):
the ordinary floor check pulled tank anchors to the fire's near edge, and he parked 5-9 yd off it with
his back to the melee. The only solid gameobjects in the room are the two doors at y -166 / -298 and
the caches at (1967, -204) / (2036, -202), all 35+ yd outside anything derived here.

- **The main tank stands his chase stop past the point**, on the far side from where he stood when it
  was adopted, so he trails onto it, arriving within `_TANK_HOLD_TOLERANCE` 3, also the re-anchor
  threshold: a chasing creature stops at both combat reaches plus `CONTACT_DISTANCE`, read live (9.5).
  A fixed 4.5, set when his reach was 5, parked him a median 2.5-5.0 yd short once it was 7.5 (his
  holder a median 5-9 yd off), and left 26-37% of the melee in his reach outside the held fire's
  11 yd. Within `_HOLD_BEARING_MIN_GAP` 3 of the point there is no far side, so it takes a fixed
  bearing into the open floor north-east of the centre. The hold is taken on his first engaged tick
  and re-taken only when the held fire changes or a [wipe](#traps) drops it.
- **The off-tank stands as far off the point, square to the hold bearing**, so a Frozen Blows taunt
  finds him already inside its chase stop and leaves him on the fire. A tank's Biting Cold hops (or
  fallback ±3 yd legs) run square to him for the same reason: neither end may drag him off the fire.
- **The bearing aims the tank he is on.** Taken (new hold or re-aim) with the off-tank holding him, it
  turns a quarter so the off-tank's spot lies past the point. A quarter of new holds find the
  off-tank on him; aimed at the main tank's spot, he trailed toward the off-tank's square one,
  settling a median 7.9 yd off the point against 5.4 (window 55d).
- **Parked off the point, he is re-aimed.** He only walks toward whoever holds him, so once shoved past
  the spot (the tank flipping to a shelter after a freeze, a knockback) he parks with it already in
  reach. Still and over `_HOLD_REAIM_GAP` **9** off for `_HOLD_REAIM_MS` 2 s, the bearing is re-taken
  from where he stands. **The hold settles a median 5-6 yd off its point** (p90 ~8 after a re-aim:
  the tank's 3 yd arrival tolerance plus chase slop), so keep the gap above that: at 5 it fired inside
  the noise, 8 re-aims a pull, each walking him 6-12 yd and leaving him 5-6 yd off again; at 9, 2.6 a
  pull and 32 yd of his walking (window 57).

**Singed lands on Hodir, and no `aura` row can show it**
([observability](../../systems/observability.md#what-a-trace-cannot-tell-you)). Each proc is a
triggered `cast` of `65280` with `tgt` = Hodir, 115-173 a pull. `62821` effect 2 is aura 42
`PROC_TRIGGER_SPELL` → `65280`, ProcChance **33**, ProcTypeMask **65856** = `DONE_RANGED_AUTO_ATTACK |
DONE_SPELL_RANGED_DMG_CLASS | DONE_SPELL_MAGIC_DMG_CLASS_NEG`: white swings never proc it, melee spells
and pets in a fire do, and the target is whoever was hit, at any range. It stacks to **25** for 25s
with aura **87 `MOD_DAMAGE_PERCENT_TAKEN` +2 per stack**, school mask 126 (magic only) — **+50% magic
damage taken** at cap, plus 3,000 fire. **`spell_hodir_toasty_fire_aura::HandleProc` casts `65280` from
the *player* carrying `62821`**, at whatever it just hit, so the fire is worth nothing standing empty and
everything with the pack in it. Modelled +1 a proc, he holds a mean **16-21 stacks** over 0-3:00
(+32-42% magic damage taken), capped from ~0:45 in two of three pulls. A lapsing fire is what loses it: one pull sat at 0 for
11 s **with a fire still burning that nobody stood in**, and the climb back to 25 takes 13-20 s after
the next one lands. Ranged in a fire he is *not* held on can carry Singed alone (60 of one pull's 140
procs): a proc refreshes the stack, so one caster in any live fire hitting him keeps 25 up. Each
missing stack costs ~1.5k dps (2% of ~75k base magic damage on him); lapses cost 2-7k over 0-3:00 in
four of six pulls, one of them with a fire 17.5 yd from him burning 12 s empty. A player can Singe
itself too: Biting Cold's tick (`CastCustomSpell(target, SPELL_BITING_COLD_DAMAGE)` in
`spell_hodir_biting_cold_player_aura`) is a magic-negative cast by the player on the player.

**The eight blocks up at the pull are everyone's** (user): melee and ranged, area spells included, break
the mages, then the shamans, then the druids, and only then turn to him; the two priest blocks are left
to Melt Ice and splash. `AssignHodirOpeningBlock` latches the eight on the first engaged tick and gives
each dealer bot the nearest block with room (5 a mage, 3 a shaman, `_OPENING_DRUID_BREAKERS` 3 a druid),
kept till it breaks; with every seat taken the rest join the emptiest of the first kind up. The rules
below are for later waves. The ranged alone (`9aed8c1b4`) freed the mages at 9.9 / 11.5 s, the shamans at
16.1 / 20.8, the druids at 20.8 / 30.6 and got the first Starlight at 32.7 s, medians of 34 pulls.

**Later helper blocks are broken mage, shaman, druid, priest** (`GetHodirAssignedHelperBlock`):
`ULDUAR_HODIR_MAGE_BLOCK_BREAKERS` **5** a mage block, `_SHAMAN_BLOCK_BREAKERS` **3** a shaman
block, one each for druid and priest, inside the 8-breaker budget. **While a mage or shaman block
is up every ranged bot breaks** (up to the 8; user): keeping `_HELPER_BLOCK_MIN_FREE` 2 on him left a
10-man's three ranged one breaker for four blocks, and its shaman came free a median 17-25 s into a
cycle, too late for a second cloud (§ Pace). **Once both mages are free, a breaker that would leave
fewer than 2 on him takes only a shaman seat** (user): a 9-ranged roster's eighth took the second
druid block, +17 ranged bot-seconds of ice a cycle with no shaman freed sooner (window 63), ~3-4k off
0-3:00; 10+ ranged rosters and the 10-man never reach it. **Once no mage or shaman
block is left the budget drops to `_LATE_BLOCK_BREAKERS` 2, one per druid block, and keeps those 2
on him** (melee breakers, in a raid with no ranged, keep the floor throughout), since nothing still on ice holds up the next fire
or cloud: with the drop keyed on mages alone, **170-176 bot-seconds a pull**, near a tenth of the
ranged group's whole fight, went on ice after the last mage was already free. **Late priest blocks
are left to Melt Ice** (user): their breaker spent ~34 ranged bot-seconds a pull (window 59),
~+2.6k on Hodir over 0-3:00, to free the priest ~9 s before Melt Ice does; druid blocks keep theirs
for Starlight. Once the first mage is free, the second keeps its five beside the first shaman's
three (`static_assert`ed within the 8): a second shaman block ahead of its last two would delay the
second fire. **The budget is one ceiling over every block up, never a
per-block cap**: one freeze ices all eight helpers, so a cap per block multiplied,
8 × 5 slots over 18 eligible bots, and put every dps on ice, up to eleven on one block a median 21
yd from the boss. Later breakers are ranged (melee only when the raid has none): a melee bot leaving
him makes a ~21 yd round trip. Tanks get only the boss: he follows his holder, so a tank walking 20 yd
to a block drags him onto the ranged. Blocks are swept from the boss, not the bot, so every bot
sees the same set. A block (32938, 110,675 hp) is summoned by the helper inside it, so
`ToTempSummon()->GetSummonerUnit()` names it, and `hodir.dpstarget` writes that kind before the
guid. The helper entries come in `_10` and `_25` rows per faction: the `_10` row spawns in both
sizes, the `_25` row only in 25-man.

**A mage's fire lands ~9 s after its block breaks, and only the block time is a lever.**
`npc_ulduar_hodir_mage` polls its release every 1 s (`EVENT_TRY_FREE_HELPER`), then
`ScheduleAbilities` puts Toasty Fire 6 s out behind its Fireball and Melt Ice casts. At one breaker
a block the next fire came 17.9-40.8 s (28.5 mean) after each freeze landed — longer than Singed's
25 s, so it reset every cycle; mage first, 14-32 s. The first mage block still takes 7.5-19.8 s, its
breakers held off it by the post-freeze shelter run, the shed and dodges; three breakers free it in
**4.4-11.0 s**, and the block carries no mechanic, so that time scales with how many shoot it. **No
helper block gets breakers once Hodir is under 12%** (`_LAST_WAVE_HEALTH_PCT`, ~21.6 s at the cache
pace, ~18 s at the 279-291k a raid with nobody on ice runs after the last landing; trapped raiders
still do): a freed mage's fire comes ~15 s after the landing at best and the last fire's Singed runs
25 s past it. Where the last wave lands moves with pace: in the two pulls that set the skip it went up
at 7.6-9.9% (the one before at 31.7-36.7%) and soaked 0.44-0.78 M, its fire burning 2.8 s before the
kill or never; in window 14 (212-243k) at 11.4-17.4%, skipped only in the fastest (below). The
user kept 12 over 17 and took the timer rule instead. **Nor
while Shatter Chest's timer `65272` on him has under 30 s left** (`_LAST_WAVE_CACHE_MS`; once it
has expired, the 12% rule alone), so the third wave (landing ~2:34.5) never gets breakers before
3:00: in window 55d every miss was over 12% there, and ranged spent 32-162 bot-seconds on it before
3:00 for a fire at ~2:49 at best. Skipping it lifted boss dps from that landing to 3:00 from 226k to
261k (window 57).

**Freed mages melt the other blocks, slowly.** `EVENT_MAGE_MELT_ICE` casts `64528` (aura 89: 10% of
the block a second for 10 s) on each helper block lacking it, one every 2 s as the mage's own casts
allow. Yet a druid or priest block no bot shoots loses only 3-5% a second once the first mage is free
(window 57), 20-33 s from full; the never-shot blocks that die within seconds stand near the raid and
take its spill before any mage is free.

**A shaman's second Storm Cloud of a freeze cycle needs its block dead within ~12 s, so shamans go
with the mages.** A freed `npc_ulduar_hodir_shaman` casts Storm Cloud 1 s after `ScheduleAbilities`,
on a random player within 35 yd, and every 30 s after until the next freeze traps it; the first
cloud lands 3.1-4.3 s after the block breaks, the repeat 30.0-31.4 s after the first, and only if
that is over ~1 s before the trap. Over 27 freeze cycles (windows 10-14) a shaman's cloud repeated
every time its first landed within 15.5 s of the blocks spawning (11) and never from 16.4 s (41). At
one breaker each, queued behind the druids, shaman blocks broke 10-24 s in and cycles carried 2.2-2.5
clouds. A replay of those 12 pulls with three each after the mages frees
them a median 12.1 s in (16.2), for ~3.2 clouds a cycle and ~2 more before 3:00 a pull, against
~60 more breaker bot-seconds a pull and druid blocks ~3 s later: net +3-6k over 0-3:00, −2.5k
where a pull already had four a cycle. The second shaman still waits on the second mage (median
9.6 s in), so ~40% of first clouds stay past 16 s.

**Breakers keep to their own block.** The blocks are attackers, so the `X on attacker` DoTs (relevance
19-19.5, over the single-target ones at 5-18) spread over all eight blocks and Hodir, and AoE fires on
the count: breakers spent 42-54% of their cast time off their block, and one wave's fire came 19.7 s
after the freeze against 14.3-15.6. So Hodir's `OwnTargeting` blocks `Family::DebuffOnAttacker` too, as
Kologarn and Vezax do (single-target DoTs stay), and `HodirBreakerAoeHoldMultiplier` zeroes
`ActionThreatType::Aoe` spells, heals aside, while the target is an ice block other than the opening's.

**Breakers stay in reach of their block.** Ranged spend 27-32% of their time shooting helper ice, at
4.6-6.7k a second against 9.5-14.5k on Hodir, and moved 39-48% of it: the position node walked them
19-28% of those samples, to a Starlight or fire stand or by the band and declump rules, and they stood
over 35 yd from the block 16-27% of it, so `reach spell` walked them back. `HodirRaidPositionTrigger`
therefore stands down for a ranged non-healer whose current target is a helper or trapped-raider
block. Healers are left out: nothing hands them a block, yet their target can still be one.

**Toasty Fire grants no Flash-Freeze exemption.** It is 11 yd and only blocks Biting Cold. The one
exemption is `SPELL_SAFE_AREA_TRIGGERED (62464)`, off `65705` on **NPC 33174**, radius index 40 → 9 yd.

| Mechanic | Ids | Numbers that drive the code |
|---|---|---|
| Flash Freeze | 61968 | **9s cast**, every 48-49s, 200 yd. Spares only 62464 carriers and pets |
| Shelter chain | 33173 → `62460` → `65370` + `62463` | Drift spawns at T+0 where its target will stand, lands T+3.9 → Ice Shards 14,000 in **7 yd** → summons **33174**, 12s. Cast ends **T+9.0** (targets drawn, fires wiped), blocks spawn **T+10.0** |
| Trapped player | 61969 / 62226 | **300s**, and the *next* Flash Freeze **instakills**. Free by killing NPC **32926** (helpers: 32938) |
| Small icicles | 62227 → 63545 → 33169 → `62457` | **Every 2s** on 1 random player, falls after 2s, **14,000 Frost in 4 yd** + knockback. Off for 12s (25m) / 24s (10m) after each Flash Freeze |
| Biting Cold | 62038 / 62039 | **1005 ms ticks** measured (DBC period 1000), `200 · 2^stacks`. Stacks after 4 stationary ticks, sheds on the **second consecutive** tick the server reads `isMoving()` |
| Frozen Blows | 62478 / 63512 | 20s, **15s after each Flash Freeze**; +31,061 / +39,999 per swing (the damage itself is `63511`) plus a 3,999 raid tick every 2s (`64545`). All four rows are named "Frozen Blows"; the aura ids apply, the damage ids hit |
| Freeze | 62469 | Random player in 50 yd every 17-20s, 5,549 + root in 10 yd, **dispellable (Magic)** |
| Storm Cloud → Storm Power | 65123/65133 → 63711/65134 | Carrier holds **4 (10m) / 6 (25m)** *charges*, not seconds — the cloud itself lasts 30s — and the pulse spending the last buffs everyone in it but the carrier and bots already holding it. Storm Power is a **3 yd** pulse at the carrier's own feet **every 1 s** from landing, 30s, **+135% crit damage (aura 163)**; its +20% (aura 61) is `MOD_SCALE`, size only |
| Toasty Fire | 62821 → 65280 | 11 yd, 60s, at the mage's feet every 10s, the first 6s after the mage is freed. Sheds Biting Cold every tick exactly as movement does. Procs **Singed** at 33% on ranged/magic damage *done*. **Flash Freeze wipes every fire** (62148) |
| Berserk | 26662 | 8 min, unhandled — no enrage awareness exists anywhere in the module |

**Hard mode is gone as a config.** The "Rare Cache of Winter" kill needs no different
behaviour: the helpers *are* the raid's damage, the fire is the Biting Cold answer, and Storm Power
is the biggest buff in the fight, so all three run on every pull. `Playerbots.UlduarHodirHardMode`
and `IsHodirHardModeActive` were deleted rather than left gating nothing.

**The deadline is 3:00, not the 2:00 the guides give.** `SPELL_SHATTER_CHEST_TIMER` is **65272**, an
`EffectAuraPeriod_1` of 180000 ms on a 180000 ms duration, cast in `boss_hodir::JustEngagedWith`;
its single tick fires `EVENT_HARD_MODE_MISSED` and shatters the Rare Cache. So the target is halving
this fight, not thirding it. **A trace shows a miss as Hodir's `cast` of Shatter Chest `62501`** ~180 s
after the engage; a kill with none before it is the hard-mode kill. The reader's banner prints the
verdict; the runner's "hard mode" column can't, since no toggle exists.

## The Flash Freeze window is the nine-second cast and the shelter exists for five

**The cast's end, +9.0s, is the deadline, and "the landing" everywhere below.** `Spell::_cast` draws
the target list there, `spell_hodir_flash_freeze` drops Safe Area carriers and pets from it, the
2 s aura stuns everyone left, and the linked `62148` wipes the fires. The ice blocks spawn on that
aura's first tick at **+10.0s** — the one trapping in seven casts applied `61969` at +10.03s — with
no second Safe Area check, so nothing a bot does in that last second changes the outcome. The drift
lands at **+3.9s**, so the target covers only the last **5.1s**. The drift itself is on the floor from
+0.0s and stands exactly where its target will spawn, 0.0 yd apart across all seven, which is why the
run stages on it and uses the whole cast.

- **The run parks at 6 yd and releases at 8** (`ULDUAR_HODIR_SAFE_AREA_TOLERANCE` / `_RELEASE`, both
  `static_assert`ed inside the 9 yd Safe Area), and at **9 / 11 on a drift that has not landed**
  (`ULDUAR_HODIR_BIG_SHARDS_CLEAR` plus the same 2 yd, via `GetHodirShelterPark` / `_Release`).
  `MoveInside` → `MoveNear` lands the bot at *exactly* the tolerance, so testing one number at both
  ends stood the trigger down the tick it arrived and handed the next tick to the position anchor —
  measured walking bots 18-22 yd back out with the freeze 2s away.
- **Every other mover stands down for the whole cast, every role.** The hodir guard rules zero
  gap-closers (`CastReachTargetSpellAction` — Charge, Intercept, both Feral Charges), `disengage` and
  `blink` (spell actions that throw the bot: a Disengage 6 yd from Hodir threw a hunter 12 yd out of its
  shelter 2.5 s before the landing), and every `MovementAction` bar the shelter run, the icicle dodge
  and the shed inside a landed shelter. `ReachTargetAction` is in scope;
  `AttackAction` is exempt because it only sets a target. Before the gate, 68 of 125 bot-freeze pairs
  had their last accepted move come from something else, 36 of them the position anchor and 25
  `reach melee` / `reach spell`.
- **Do not instead return `true` from the shelter action.** `MoveTo` answers Duplicate for a
  destination it already issued, so from the second tick of a run `Execute` returns false and the
  engine descends past `ACTION_RAID + 6` — that descent is correct, and holding the tick would
  silence the bot's casting for six seconds, seven times a pull. The movers below are what has to be
  off.
- **The window is gated on the cast, not a timer.** `IsHodirFlashFreezeIncoming` tests
  `UNIT_STATE_CASTING` plus `FindCurrentSpellBySpellId`
  ([every slot](../../engine/pitfalls.md#detection-that-never-fires)).
  `MimironShockBlastTrigger::IsActive` is the same shape.
- **The shelter run is gated on the cast too.** A 33174 outlives the freeze by ~7 s, and keyed on
  targets alone the run fired after the landing for 96-134 of 278-358 shelter moves, buying nothing and
  flipping the tank 8 times in 7 s between a shelter and his spot, which dragged Hodir 8 yd off the
  centre.
- **Stage on the drift; do not wait for the target.** Keying the run on 33174 existing wasted the
  first 3.9s of every cast, because the hodir guard rules zero every mover from cast start: the
  raid moved **20.9%** of that half against a **51.7%** whole-fight baseline, then had 6.2s to cover
  up to 35 yd. Staged, it moves **26.0%**, which reads as arriving rather than falling short — the p50
  walk is 9.4 yd against a 9 yd park radius. Parking at `_BIG_SHARDS_CLEAR` stands it where the target
  appears without entering the 14,000 / 7 yd detonation. A bot already inside the blast needs no push:
  `MoveInside` answers false there and it descends to the dodge at `ACTION_RAID + 5`, which collects
  drifts at the same 9 yd clear. 9 also clears the dodge trigger's own 7.5
  (`_BIG_SHARDS_RADIUS + _DODGE_TRIGGER_MARGIN`), so the two never fight over a parked bot.
- **Each bot takes its own nearest, latched** (`GetHodirShelter`). Trigger and action still share one
  helper, because two derivations oscillate, but that never needed one answer for the whole raid —
  and ranking off one shared centre gave exactly that: one guid for every bot, all seven casts. The
  three land **5-31 yd apart** and `62464` holds off whichever is nearest (88% at 6-7 yd, 70% at 7-8,
  53% at 8-9, 26% at 9-10), so the detour bought nothing. The latch is only for the sideways dodge
  that carries a bot past the midpoint between two; otherwise nearest-to-self holds itself, since
  walking at a shelter keeps it the nearest. Against the shared pick it cut the walk in from p50
  **17.7 to 9.8** yd and bot-windows over 20 yd out from **68 to 11** of 175, and ranged and healers
  inside 15 yd of him from **29% to 12%**: the shared centre rode a fire, walking casters into his
  melee. It strands nobody: worst bot-to-nearest-healer **21.6 yd**, against heals landing at p50 12.3,
  p90 26.7, max 51.5. Counting healers per shelter is the wrong test and says otherwise.
- **The anchor is abandoned every 48s and that is correct** — tanks included. He is encased otherwise.
- **Residual, still open:** the dodge issues `MOVEMENT_FORCED` and the shelter run `MOVEMENT_COMBAT`,
  so a dodge firing late in the window can hold the movement lock until the freeze lands
  ([pitfalls](../../engine/pitfalls.md#movement-that-silently-no-ops)). Raising the run trades a ≤300s
  lockout for one Ice Shards hit at ~41% of a health pool — worth doing, but it needs its own
  before/after trace.

## Frost Resistance Aura belongs on a tank

**Frozen Blows is 71% of everything the raid takes** — 3.93M of ~5.5M in one 25-man trace, against
929k for Biting Cold, Freeze and Ice Shards combined. `63511` is 39,999 base and lands a median
23,691 after resists into a 34-45k tank pool, so the aura is the margin between a survivable swing
and a killing blow. Every tank killing blow in that trace landed with it **off**, the retribution
paladin carrying it 44-60 yd away, two of the tanks resisting nothing at all.

`GetHodirResistancePaladin` therefore prefers a **paladin tank**, then any non-healer, then whoever
is left. The aura reaches 40 yd (`48945`, radius index 23) and a tank never leaves the hold point, so it
covers the two bots that need it 100% of the time against 82% for a DPS paladin running the dodge and
the shelter. The raid loses about ten points of coverage, which is the right trade: a resist point is
~6,000 off a swing that kills a tank and ~700 off a tick the healers already cover.

Not the shared `BossFrostResistanceTrigger`, which takes the first paladin whatever its spec (a tank
loses Devotion, a healer Concentration) and raises the aura through a `ChangeStrategy` ("rfrost")
that outlives the fight ([why](../../engine/action-selection.md#strategy-assignment)):
`HodirFrostResistanceAction` casts it directly, and `hodir paladin aura multiplier` blocks the
chosen paladin's other auras, or its buff strategy recasts Retribution or Devotion next GCD and the
two trade the slot all fight.

## One tank button per Frozen Blows window

The off-tank (assist tank 0) taunts him for each 20 s window if at or over the taunt floor, and the
main tank takes him back once it drops (`HodirFrozenBlowsSwapTrigger`). The floor
(`HodirTauntWouldBeSuicide`) applies only while another player holds him: with nobody on him the
taunt is the rescue at any health, and how he comes off a pet. `hodir guard multiplier` blocks
`Family::Taunt` on the same test, since the class "lose aggro" node taunts on its 8 s cooldown
whenever someone else holds him, blind to Frozen Blows. `HodirFrozenBlowsActive` keeps the difficulty
lookup, since only the server's `spelldifficulty_dbc` maps 62478 to 63512 for 25-man.

`hodir tank defensive action` casts `NextTankDefensive` by spell id once per tank per window
(latched on the Frozen Blows aura's apply time), after he has been on that tank **1 s**
(`ULDUAR_HODIR_TANK_DEFENSIVE_HOLD_MS`) inside it. Not physical-only: `63511` is frost, so
Anti-Magic Shell counts.

- **The hold keeps the button off the flip.** Each swap taunt drew the other tank's taunt 0.1-0.6 s
  later: across 11 windows of three 25-man pulls flips held him 0.2-0.7 s, stints that took swings
  1.6-18.5 s. Cast on the flip, a 5 s Anti-Magic Shell runs out before the stint that kills.
- **The class nodes are held for tanks while he is engaged** (`hodir tank defensive hold`,
  `HeldTankDefensiveNames`), released under `_LAST_RESORT_PCT` 25. They fire on health alone
  (barkskin under 85%) and left all three off-tank deaths with no button up: a bear spent Survival
  Instincts, Frenzied Regeneration and Barkskin within 1.1 s of one swing, then Barkskin between
  windows, and died in the next two with nothing ready. No class node casts Anti-Magic Shell on a tank
  (only as anti magic zone's fallback), so the DK died with it never used.

## Two icicle pools, and a dodge that leaves on one radius and lands on another

Icicle **33169** leaves Ice Shards `62457` in **4 yd**; the drift **33173** leaves `65370` in **7
yd**. Both hit for 13-14,000. The dodge leaves on the radius that actually kills and lands on a
clear carrying 2 yd of margin over it (`_ICE_SHARDS_CLEAR` 6, `_BIG_SHARDS_CLEAR` 9) — clearing
everything to 6 stepped bots onto the edge of the big pool and killed four in one pull.
`_DODGE_TRIGGER_MARGIN` is 0.5 for the same reason in reverse: testing the *clear* at both ends had
bots stepping out of pools they were never in, since the small one would trigger over 2.25× the area
it kills in. Candidates are ranked smallest displacement first and leashed to `_DODGE_LEASH` 12 —
maximising distance from the hazard is what walked Auriaya's bots into the corridor. Ties lean
toward the boss for melee and toward the buff stand the bot was pulled off for ranged and healers
(`GetHodirDodgePreference`). Never `FleePosition`, which caps travel and reads one hazard
([pitfalls](../../engine/pitfalls.md#movement-that-silently-no-ops)): a second icicle would leave
the bot in the blast. With nothing clear at the clears it sweeps again at the radii that kill, since
the least bad spot beats standing still. The dodge walks at `MOVEMENT_FORCED` to outrank the anchor;
a second icicle cannot preempt it (`IsWaitingForLastMove` wants strictly higher), which is what the
4.5 yd declump spacing covers, so never escalate it further.

An icicle summon lives 7,000 ms (`62234`/`62462`, DurationIndex 165) but **detonates at 3,700 ms**:
its AI casts the fall effect at 2,000 ms and that aura's single 1,700 ms tick triggers the blast.
The last `ULDUAR_HODIR_ICICLE_SPENT_MS` = 3,300 ms are inert, so at one icicle every 2s roughly half
of those on the floor have already blown. The age comes off `TempSummon::GetTimer`, which counts
down only for `TEMPSUMMON_TIMED_DESPAWN`, both icicles' type; any other reads every icicle live, the
safe way to be wrong.

**A bot mid-cast cannot dodge, and every layer above it reports success**
([pitfalls](../../engine/pitfalls.md#a-bot-mid-cast-cannot-be-moved-at-all)). Blizzard pinned one
caster **5.7 s** and Evocation the same one for the **3.5 s** it had left, each ending in `62457` for
13,987 with the dodge's accepted destination 4-6 yd away; it costs **101 bot-seconds a pull, 2.9% of
ranged alive time** (Hurricane 29 s, Mind Flay 12 s, Evocation 11 s). The dodge and the shelter run
therefore call `BreakCastPinningTheFeet` first thing, which asks `PlayerbotAI::RequestSpellInterrupt`
— both triggers already gate on a bot that is in danger and has to relocate, and a 3.3 s fuse leaves
room for a 6 yd leg. That request is a deferred flag, so the leg issued that same tick is still
pinned. **The shed breaks only a channel**: a normal cast ends and then walks, but a warlock's 15 s
Drain Soul held one from 3 stacks to 5, the freeze cast added two, and the 7-stack tick killed it.

**A walk stopped short is never issued again on its own**
([pitfalls](../../engine/pitfalls.md#movement-that-silently-no-ops)): a mage's Mana Sapphire stopped
it 6.5 yd short of its dodge between two landed drifts, and a Disengaged hunter was refused its way
back into the shelter. `ReleaseStalledWalk` clears `last movement` once the bot has stood still
`ULDUAR_HODIR_STALL_MS` 500 short of the dodge's destination, the shelter or a shed leg.

**Biting Cold sheds on two moving ticks in a row** (table); any stationary tick between resets that
progress. The shed runs down to `_SHED_FLOOR` **1**: the last stack ticks 400, takes two moving
ticks to drop, and four still ones put it back. It arms at **4 stacks, 5 in Starlight**
(`ULDUAR_HODIR_BITING_COLD_SHED_STACKS`; +50% to every cast and swing is worth one more tick), the
same number in the action and `IsHodirBitingColdShedArmed`; the tick is `200·2^stacks` and `62039`
caps at 8. Arming at 2 made the shuttle 32.4% of accepted moves (18.7% of won engine passes) while
six raiders dipped under 15% health. Arming at 5 stood bots through 3-5 stacks once ranged stopped
standing in fires: Biting Cold ran **1.70M over 0-3:00** against 0.84-1.41M, 44% of it at 4+ stacks,
a hunter bled out at 4 stacks under Frozen Blows, and healers spent 42-77% of that window moving,
mostly shedding. **While he carries Frozen Blows it arms one lower, 3 / 4**
(`_SHED_STACKS_FROZEN_BLOWS_DROP`): in three 25-man pulls 17 of 19 deaths fell inside a Frozen Blows
window; on the two clean ones both casters who died there carried 4-5 stacks, the `64545` tick on
top. 3 everywhere is the next step if deaths stay high there. `IsHodirBitingColdShedArmed`
short-circuits on the fire aura, so this governs only bots that have none. Out of a fire, sitting at
1-3 stacks is the real cost — once at 4 stacks bots are back under it in a **2.0 s** median — and
Biting Cold plus the Frozen Blows raid tick killed every ranged and healer who died in one wipe,
39-44 yd from him. Still, it is not the bulk of the problem: **57.1%** of the 17,554/s the raid
takes is the raid-wide `64545` tick that nothing avoids. Passing 2 stacks also clears
`bAchievGettingCold` (`boss_hodir::SetData(2, 1)`, called from
`spell_hodir_biting_cold_player_aura`), which the Rare Cache does not care about.

**The shed hops on the spot, timed to the ticks** (user's call, 2026-11-22). Walking 6 yd legs shed
as fast (0.38-0.60 stacks/s in three window-8 pulls) but ended a shed a median 6-17 yd off the bot's
spot, with melee in reach of him 61-76% of it and Starlight held 67-82%.

- **A jump counts as moving while it is up.** `isMoving()` reads `MOVEMENTFLAG_MASK_MOVING`, which
  `MoveSplineInit::Launch` sets for any spline except one starting and ending on the same point
  (orientation only), and `DisableSpline` clears as it finalizes. `MoveJump` lasts its length over
  `speedXY` and drops a jump at `speedXY` ≤ 0.1, so `IntenseColdJumpAction`'s (Nexus) 0.01 yd hop at
  run speed is up ~1.4 ms and never covers a tick. `JumpTo` takes `speedXY` / `speedZ` for this.
- **Each hop stays up across the next two ticks**, so it drops a stack whatever tick came before:
  flight is the aura's `GetPeriodicTimer()` plus one period plus `_SHED_HOP_TICK_MARGIN_MS` 150,
  1.15-2.15 s, peaking ~0.4 yd (`_SHED_HOP_SPEED_Z` 4). That margin only absorbs rounding: the aura
  ticks in `_UpdateSpells` before `UpdateSplineMovement` in the same `Unit::Update` and diff, and bot AI
  runs after both (`OnPlayerAfterUpdate`).
- **Ends sit `_SHED_HOP_HALF` 0.5 either side of where the shed started**, each hop to the far end, so
  a bot never strays past half a yard; going to the far end first alternates them, so
  `IsDuplicateMove` never sees the last hop's end again. Spot and axis are latched per bot and re-taken once it is pushed
  `_SHED_HOP_HOME_SLIP` 1.5 off. **Melee hop toward him and back**: a spline faces the bot along its
  travel, `MoveJump` can't fix that (no `OrientationFixed`), and a player's swing needs him within 60°
  of its facing unless it stands within 2 yd of his centre (`IsWithinBoundaryRadius`), so the inbound
  hop keeps swinging. The outbound one faces away; no facing fix, as the whole melee shed costs
  0.3-1.6k dps a pull and one would win back at most half. Everyone else hops square to the
  Starlight zone they stand in, else to him, so the
  zone, the caster band, a Storm Cloud pulse and a tank's hold all stay.
- **A hop holds the controlled motion slot**, so `CanMove` is false and every walk answers NotAllowed
  until it lands: the icicle dodge and the shelter run cut it first (`CutShedHop`, `Clear(false)`,
  since a reset stops the bot mid-air if nothing moves it next, plus the hop's `last movement`
  booking). `IsHodirShedHopInFlight` matches the spline's destination, since a knockback takes the same
  slot. Up, the shed returns false so instants go out. A normal cast is left to finish, since a hop
  launches mid-cast and cancels it where a walk waits; a channel is broken.
- **Walking legs remain only where no hop works**: an end inside a live icicle's dodge trigger (4.5 /
  7.5, tanks exempt), both pulled within `_SHED_HOP_MIN_TRAVEL` 0.3 by the floor check, or a melee spot
  out of `GetMeleeRange` of its victim: every Frozen Blows taunt moves him, and the legs close on him
  where a hop stays put. `hodir.shuttle` reads `hop` once one launches, `cut`, or the fallback leg's rule.

**A crowd or solo leg must travel at least `_SHUTTLE_HALF_LEG`** (`goesSomewhere` in
`DeriveHodirShuttleLeg`), the travel floor of
[pitfalls](../../engine/pitfalls.md#movement-that-silently-no-ops): at the room's edge two casters
stood ~12 s while Biting Cold went 4 → 7 and died to their own tick. Legs come out full or
collapsed, nothing between (108 of 284 crowd/solo legs to a standing bot over five pulls sat under
0.5 yd), so half a leg is a clean floor. With nothing clear at margin, the leg gives up the clears'
2 yd and the declump before standing still: a bot that cannot move sheds nothing. The tank, shelter
and Starlight branches take the farther of two fixed ends and cannot collapse; in Starlight the ends
sit `_STARLIGHT_SHED_RADIUS` 2 from the zone centre, a yard inside its edge, and the short legs
chain.

**Inside a landed shelter the shed keeps running through the freeze cast**, hopping on the spot (or
walking `_SHELTER_SHED_RADIUS` 3 legs across it) inside the 6 yd park so the run never fires on it; the
hodir guard rules let it through only there (`IsHodirInLandedShelter`). Standing out the 9 s cast adds
two stacks, and four of five freezes in one pull had a bot gain two.

**The fallback holds each leg**, latched like the dodge — re-derived on arrival, on the leg stopping being
clear of icicles, or on slipping past `_DODGE_SLIP`, and on arrival it derives the *next* leg rather
than stopping, because the chain is what covers consecutive ticks. Stateless it issued **6,686 moves
against 4,122 refusals**, the largest single source of churn in the fight. Its sweep takes allies at
`_DECLUMP_RADIUS`, live icicles at their clears, and —
for ranged and healers only — **Hodir at `_RANGED_MIN_BOSS_GAP`**. Allies alone put three raiders on
an icicle inside fourteen seconds and left a warlock dead at 7.7 yd from the boss.

**Ask `IsHodirBitingColdShedArmed`, never `HodirBitingColdTrigger`, before standing a node down for
the shed.** The trigger fires on *any* stack because the action owns the shed-to-floor latch (state held in a trigger is lost to the stack copy
`isUseful` would build, so the Hodir actions carry no `isUseful`: each has one trigger node, already
the gate) — but 87%
of the time a bot holds Biting Cold it holds exactly one, **32.8% of the fight each**, and there the
shuttle does nothing at all. `HodirRaidPositionTrigger` deferring to the trigger is what kept the
ranged out of Starlight: a usable zone was in range on **85%** of their ticks while they stood in one
for **22%**.

## Traps

- **Three icicle entries, and confusing them breaks the fight.** 33169 is the small one, dodged
  always. 33173 is the drift: dodged **only while falling** and only inside 7.5 yd, because the
  shelter run parks on it at 9. The dodge stands down once a 33174 exists within 9 yd of it. 33174 is
  the shelter, and is never dodged.
- **Positioning, targeting and every guard rule wait for the pull** (`IsHodirEngaged`, Hodir
  `IsInCombat`): `MoveInLineOfSight` is a no-op, so an anchor firing on sight walked the raid to its
  spots before anyone pulled, the targeting action's own `Attack()` pulled him, and a guard live on
  sight roots bots with no target. He never calls `SetInCombatWithZone`, so whoever pulls flips all
  of it for the whole raid at once.
- **A wipe drops the whole `HodirState`**: the fight-end reset (`OnFightEnd`) clears it once his
  `IN_PROGRESS` ends, at the evade on a wipe, so a re-pull starts like the instance's first. All of it
  is per pull: the hold, `blockRank`, the Storm Cloud latches, each bot's own. The jobs can't do it:
  `UpdateHodirHold` and `RankHodirBreakers` run only while he is engaged, so a kept hold re-pulls on
  the last pull's bearing and a kept `blockRank` on the last wave's spots. Never key it on `GetHodir`
  returning null, which a bot over 100 yd away gets mid-fight
  ([pitfalls](../../engine/pitfalls.md#things-the-bot-cannot-see)). He despawns 20 s on the wipe
  (`CREATURE_FLAG_EXTRA_HARD_RESET`) and respawns with his helpers frozen again. No test pull wiped,
  so the reset is untested live.
- **He is resolved by entry (`GetHodir`), never `"find target"`**
  ([threat list](../../engine/pitfalls.md#things-the-bot-cannot-see)): a bot parked on an ice block
  would lose him, and its Flash Freeze shelter with him.
- **Anchored bots (tanks, ranged, healers) are under `OwnMovement`**, or the anchor oscillates. It
  keeps attack, reach and `ReachHeal`, which walks a healer into range of someone out of it.
- **Melee are out of the position node entirely, not just its anchor.** `IsActive` gates on the
  anchor's own `!IsRanged`, so the two cannot drift apart, because every fall-through rule below it
  wants the bot further from him and a melee bot doing its job breaks the 15 yd one on every tick
  ([pitfalls](../../engine/pitfalls.md#role-and-index-traps)). They ride the boss and get a fire
  only because the tank parks *him* on one; nothing walks a melee bot to a fire or a zone. From the
  centre, 6 of 12 zones landed 5-15 yd from him, inside the ranged gap, and melee held Starlight
  9.6% of the time (1.8% from the corner).
- **The Storm Cloud carrier holds still and the raid comes to it.** `spell_hodir_storm_cloud_aura`
  casts Storm Power `CastSpell((Unit*)nullptr, ...)` — an area pulse at the carrier, so how many it
  hits is bounded only by who stands inside 3 yd, and `_DECLUMP_RADIUS` 4.5 is wider than that.
  Lapping the ring therefore spent the charges one bot at a time: raiders sat inside the pulse on
  **4.4%** of samples during a live carry, p50 **0-1** of them, and the carrier's 3rd-nearest damage
  dealer was 7.0 yd away. Coverage ran **31%**, where buckets over 50% averaged **198,857 dps against
  123,105** under (r = +0.54); paired within a bot (standing on him, Singed 20+) it is worth
  **×1.7-1.9** to ranged and melee alike, ~+4.9k a bot-second on a damage dealer's all-states rate, so
  how many get it matters, not which role. **26.2%** of delivery went to healers and the tank, who
  produced 2.1% of the damage. The carrier end wastes more and nothing here fixes it: the boss picks
  whoever he likes, and **14 of 53** carries in one pull went to a tank and 6 more to healers — every
  one a dead window, since tanks refuse to carry at all.
- So the lap is gone. One **rally** per carry, seeded from where the carrier stood when the cloud
  landed, latched on `Aura::GetApplyTime()` — stack counts repeat across carries, so a rise cannot
  tell them apart — and held **per instance**, not per bot, because a carrier and a receiver that
  disagree walk past each other.
- **The receivers are fixed at landing.** The first bot tick to see a new cloud latches every
  damage dealer within `_STORM_CLOUD_COLLECT_LEASH` 15 of its rally on it, each on the nearest cloud
  new in that pass (`LatchHodirStormReceivers`); one still lacking Storm Power keeps its latch, and
  one holding it is latched too and walks in if it lapses during that cloud. **A leash holding fewer
  dealers lacking it than the cloud's charges** (its stack amount at landing) **is filled** with the
  nearest unlatched ones lacking it within `_STORM_CLOUD_COLLECT_FILL_LEASH` 30 (user, who kept 15
  for every other cloud rather than 20): a 10-man
  cloud's leash held a mean 2.2 against 4 charges, and 58 of 111 ran out of time with charges left
  (window 61b). Live (window 63) it latched 4-6 dealers a pull at 10 and 12-13 at 25, 66-87% of them
  buffed by that cloud; clouds timing out with charges left fell to 56 of 163 at 10 and from 60 of
  314 to 31 of 301 at 25, and 25-man pace rose 6-10k in the two rosters it alone changed. ~80% of its
  latches at 10 and ~2/3 at 25 cross groups (a ranged bot to a melee carrier, a melee one to a
  ranged or healer carrier), and ~1 a pull at 25 takes a dealer from the leash of a second cloud
  landing within 3 s: the first latch holds. A leash tested
  live lost 11 of window 14's 143 receivers, walked past 15 yd while they waited (position node,
  shed, melee chasing him), and gathering everyone on the lowest-guid carrier lost 7 standing round the other
  one (two clouds landed within a second in 7 of 13 pairs). Receivers lacking the buff walk in
  (timed, below) to park 2.0 (a yard inside the pulse, about what a bot covers between snapshots) /
  release 2.5, `static_assert`ed inside the pulse: at 4.0 a bot 3-4 yd out counted as arrived and
  waited outside it. Healers and tanks are excluded, and tanks still never carry. **A tank's cloud
  latches nobody**: the tank holds him, not the rally, so its receivers walked between an empty rally
  and their job for the cloud's 30 s. In window 59 (~1 tank cloud a pull) 132 such latches drew 28
  Storm Power from those clouds, for 55-78 bot-seconds a pull at 4-6k a second under the receivers'
  own rate; 1.1-1.55 M in the worst pulls, nine melee through uld25's first fire window. Its pulse
  still buffs whoever stands within 3 yd of the tank. Gathering them on the tank's live spot instead
  would stand melee in front of him through Frozen Blows windows, parry haste on him unchecked.
  **Carrier and
  receivers walk to the rally point itself.** `MoveInside` parks each bot at its own follow angle on
  a 2 yd ring, so once `GetFollowAngle` spread the raid (`61011f323`) a carrier and a receiver
  could stand 4 yd apart, outside the pulse: parked receivers lacking the buff stood in it 20-45% of
  the time against 43-70%, Storm Power a cloud fell by a tenth, and 7 clouds in six pulls ran out of
  time with charges left against none in three. **The position node stands down** for a carrier,
  and for a latched receiver still lacking the buff, waiting, walking or parked for the pulse. Its
  anchor or declump walked both off: carriers stood within 2 yd of their rally 18-27% of carry
  samples (windows 7-8), it was a parked ranged receiver's commonest next mover, and its
  `MOVEMENT_COMBAT` lock refused the walk back until it landed. Seeding from the carrier is what
  keeps a melee carrier's leash melee and a ranged one's the casters, instead of walking
  half the raid across the room for six seconds of buff.
- The old lap is still the cautionary tale: read centre, radius and bearing off the bot each tick and
  the target sits 45° ahead of a moving bot forever while `std::max` locks in every yard of outward
  drift — one carry walked **213 yd**, ended **142 yd** from the boss outside the room, and died there
  alone. Greedy re-targeting is the Auriaya corridor dance.
- **A cloud has no cap: its last pulse buffs everyone inside.** `spell_hodir_storm_power_aura::OnApply`
  spends a charge per receiver and the cloud goes at zero, but the pulse that empties it has already
  picked its targets, and all of them keep Storm Power: single clouds gave 10-13 from 6 charges, single
  pulses 9-11. It never lands on the carrier (`SPELL_ATTR1_EXCLUDE_CASTER`) or on a bot already
  holding it (a `conditions` row negating aura 63711 / 65134), so neither spends a charge: none of 495
  applications in windows 5-11 did, though holders stood within 3 yd of a later carrier on 52-604
  samples a pull. What holds a cloud to ~6 is receivers arriving one pulse at a time: every damage
  dealer but the carrier lacking it within the 15 yd leash sharing one pulse would add 90-460 Storm
  Power bot-seconds a pull (windows 10-11).
- **So the leash shares one pulse, the fourth** (`_STORM_GATHER_TICK`, read off the cloud's own
  `EFFECT_0` tick count and timer). Walking in the moment it landed, 4-9 bots took the first pulse or
  two and emptied it, so a cloud buffed 59-60% of the damage dealers in its leash at landing. Each
  receiver's walk is due at that pulse less its walk to park at run speed (boosted when Nitro Boosts will fire,
  below) less `_GATHER_LEAD_MS` 600,
  so all arrive in the second before it; one already inside release stays and takes the next pulse,
  and past pulse 4 a receiver walks at once. Three guards keep the timing:
  - A bot mid-cast runs no action until the cast ends, so `HodirStormGatherCastHoldMultiplier` holds
    a cast that would end past the walk's due time (+250 ms); a channel may start, and the due walk
    breaks it. No hold while rooted (Freeze), while he casts Flash Freeze (the run blocks the walk;
    5 of 25 clouds landed in one), or 1.5 s (`_GATHER_HOLD_MS`) past the pulse. Casts in flight at
    landing would have made 1 of 170 receivers late.
  - The due walk clears a pending `MOVEMENT_COMBAT` walk elsewhere (position node, shed), whose lock
    refused it; a `MOVEMENT_FORCED` dodge keeps its lock, and the freeze run's `OwnMovement` blocks
    the walk outright.
  - From due to 1.5 s past the pulse, a receiver inside release is held from `Reach` and `SetBehind`
    (`hodir storm gather hold`), which pulled melee parked out of his reach back to him first.

  In window 14 pulse 4 handed out 44 of 192 Storm Power (9 of 163 before) and took every receiver
  still in the leash, but 28 of 143 in a leash at landing got none from any cloud: the 18 the landing
  latch above answers, and, **open**, 6 whose walk icicle dodges cut and 4 who lost it to bots inside
  at landing spending the cloud on pulses 1-3.
- **Both Storm Cloud walks fire Nitro Boosts past `_NITRO_MIN_WALK` 10 yd** (user;
  `UseHodirStormNitroBoosts`): the carrier's back to its rally and a receiver's in, unless rooted or
  already boosted. ×2.5 run speed for 5 s on a 180 s cooldown with no GCD, so against a ~3:00 fight each
  bot boosts once a pull, its first such walk. The receiver's due time counts the boost, so it casts ~1.2 s
  longer and still lands before pulse 4, and a melee receiver walks back to him on what is left. Unboosted,
  25-man pulls made 39 gather walks over 10 yd a pull (median 15.2 yd, 2.0 s to arrive) and 1.2 carry
  walks, 10-man 11.7 (17.6 yd, 2.5 s) and 1.4 (windows 64, 68): ~20 bot-seconds a 25-man pull back, ~+1k on
  him over 0-3:00. Live, 11-20 boosts a 25-man pull, boosted walks over 10 yd arriving in a median
  ~0.9 s against ~2.1 s. `hodir.nitro` notes `cloud` / `gather`.
- **A tighter formation buys dps and pays in icicles.** The three latches took 12-or-more bots inside
  one 10 yd circle from **39.7% of the pull to 56.1%**, and time inside a lethal icicle radius rose
  **11.2% to 15.3%** of alive time, `62457` damage 177k to 222k. Icicles target players, so a tighter
  raid shares pools and leaves itself less clear floor to dodge into. Widening `_DECLUMP_RADIUS` or
  the clears buys that back at the throughput the stacking earned — re-measure after the cast pin
  above, since two of the three icicle deaths were the pin, not the spacing.
- **Killing Spree walks a rogue into pools no dodge can predict.** `51690` blinks the bot to a random
  target's back with `moving` and `moveGen` both zero, so nothing sweeps for it and the dodge only
  ever evaluates from where the bot currently stands. One 4.5 yd relocation landed **1.7 yd** from a
  live `62457` and killed the rogue 0.4 s later, mid-shed-leg.
- Healers are excluded from the targeting node entirely, and **5** non-healers break a trapped
  raider's block, picked by a GUID window offset per block so several blocks draw disjoint sets
  instead of the same five; helper blocks go by the block order and budget above. Freeing outranks the
  boss (the trapped raider dies to the next freeze) but the block has little health, so only bots
  within 45 yd leave what they were doing. Targeting keeps no stickiness across priority entries: a
  block outranks Hodir while it lives, assigned or not, so holding the current one parked the raid
  on helper ice for the rest of the fight. The only hysteresis: a breaker switches trapped raiders
  only for one 10 yd closer (`_TRAPPED_ALLY_SWITCH_MARGIN`), or two bots either side of a pair
  ping-pong. Without `OwnTargeting`, `DpsTargetValue` is never null and the generic node retakes the
  target every other tick, drifting bots off their block; `attack rti target` stays, since bots mark
  nothing here and a player's mark should win. A bot on Hodir sets `neglect threat`: no threat wipe,
  and the fight is a race.
- **Node relevance is a survival ranking**, since the engine stops at the first action that
  succeeds: shelter run `ACTION_RAID + 6`, icicle dodge +5, Frozen Blows swap, tank defensive and
  threat redirect +4, targeting +3, Storm Cloud carry and collect +2, Biting Cold shed +1, Frost
  Resistance and raid position +0. Sheltering is the only failure that is death outright; targeting
  sits over the shed, which moves for seconds and would starve it, and costs nothing since it
  returns false once the target is right; position is last. The +4 nodes never contend: the swap
  fires for a tank he isn't hitting, the defensive for the one he is, the redirect for hunters and
  rogues. Misdirection and Tricks go to the tank holding him (the off-tank through a Frozen Blows
  window), else the main tank when a non-tank holds him: a taunt only matches top threat, so the
  incoming tank starts level with the best dps and the redirect buys back the lead. The redirect
  outranks targeting so the charges go out before a bot switches to a block. It stands down while
  the shed is armed: its dump Steady Shots (1.6 s casts) pinned a hunter 3.5 s at 4-5 stacks, which
  killed it.
- **Damage on a helper block before the pull pulls Hodir** onto the attacker
  (`npc_ulduar_flash_freeze::DamageTaken` while `NOT_STARTED`). The blocks sat 20-35 yd from the old
  `uld-hodir` drop (1998, -262), inside Starfall's 30, and a balance druid's Starfall there engaged him
  before the harness started the pull; DC `e8c3b0c` moved it to (1998, -288), 46 yd from the nearest,
  and the user kept it south: a real raid enters from the south door too.

## Every mover here thrashes unless it latches

The four Hodir movers own **82.8%** of movement time. Before any latch the raid spent roughly **43% of
its fight time walking between two destinations** (934 anchor/dodge reversals in two wipes, median gap
321 ms), with healers at 0-10% cast uptime. Latching the shed, the Starlight stand and the Storm Cloud
rally on top of the dodge took a pull from **6:20 at 115k to 5:48 at 124k**, and none of its six deaths
was a mover overshooting. Each cause below is separate, and all of them are still easy to reintroduce.

- **The anchor stand-down tests the whole walk back, not just the anchor.** The dodge trigger goes
  false the moment the bot is clear, but the icicle stays lethal until it detonates at 3.7s. Checking
  only the destination lets the anchor walk the bot back under the blast, where the dodge re-arms —
  about 11 round trips per icicle, one icicle every 2 s. `HodirRaidPositionTrigger` projects each
  lethal icicle onto the bot→anchor segment for exactly this reason.
- **Do not "fix" this by widening the arrival tolerance.** A dodge always displaces further than the
  tolerance — by design, not the bug. Widening it stops the *return*, and at one icicle every 2 s
  the formation becomes an unbounded random walk out of the fire inside a minute. What works
  instead: with a stand in hand `HodirRaidPositionTrigger` asks one question — walk there or stay —
  and with none it is purely reactive, firing only on a broken constraint (inside
  `ULDUAR_HODIR_RANGED_MIN_BOSS_GAP` 15 of him, past `_CASTER_MAX_BOSS_GAP` 35, clumped under
  `_DECLUMP_RADIUS` 4.5). Those three are **ranged and healers only** (Traps: melee), and the clump
  rule counts only ranged and healer neighbours — the action's sweep filters allies the same way, or
  it walks a bot out over a clump nothing complained about. The action then sweeps for the nearest
  spot clear of all three at once rather than inventing a home, taking the band's far end as an
  accept rule rather than a circle to stand outside, which could answer further out than the spot
  that fired; with a stand it walks to the stand and holds no arrival latch, which would swallow a
  re-anchor. Tanks keep the spring through their anchor: Hodir follows whoever holds him.
- **Rank the ice-block breakers on latched positions, not live ones.** Live distances re-shuffle the
  assignment every tick and bots flick between a block and the boss; a guid rotation holds still but
  hands blocks to bots across the room, and they were spending 61.6% of their time on ice walking to
  one. `HodirState::blockRank` stores where each candidate stood when a breaker's tick first saw the
  wave, and clears once no block is left, so every bot reads the same numbers for as long as the wave
  lasts. The opening's blocks stay out of it: one priest block left standing would keep the first
  wave's spots for the second.
- **Nothing walks a bot back into a pool the dodge just left** (`IsHodirWalkThroughLiveIcicle`). The
  position anchor tests the walk against each live icicle's clear; `reach melee`, `reach spell` and
  `set behind` (hodir guard rule, toward any current target, not tanks or healers) and the Storm
  Power collect test it against the dodge's own trigger radius, 4.5 / 7.5, and wait out the ≤3.3s.
  Before, the move right after a dodge ended inside a live pool 45-120 times a pull for `reach melee`,
  34-38 `set behind`, 9-57 the collect and 14-26 `reach spell`, against 0-3 for the anchor. With the
  check on Hodir only, `reach spell` toward helper ice blocks still did it 50 times a pull.
- **Tanks do not run the icicle dodge.** They ate a ~50 yd walk around the room and took Hodir with
  them; one ended up 70 yd from the boss while alive. Tanks eat the 14,000 instead — Ice Shards is
  7-13 hits over 0-3:00, almost all on the tank — and the Biting Cold hops already give them the
  movement they need without leaving the spot.
- **The dodge holds its destination through arrival.** `FindNearestPositionClearOfHazards` rings
  outward in 2 yd steps from wherever the bot is standing, so clearing `_dest` on arrival dropped
  through to a fresh sweep in the same tick and bought another 2 yd hop — **4,197** forced moves in
  one pull, a new destination every **410 ms**, 71% of them under half a second apart, 1,000-1,700 yd
  walked for 15-55 yd of displacement. Hold the spot and re-validate it against the live hazard list
  instead; sweep only once it stops being clear. `_DODGE_ARRIVE` is 0.8 for the same reason: at 1.5 a
  bot counted as arrived a fifth of the way into a 2 yd leg, still inside the radius that re-arms the
  trigger.
- **Both stands are latched per bot, and a reject must not drop the latch at once.** Zones and fires are
  ranked by walk from where the bot stands and the stand bearing is taken from there, so the answer
  moves whenever the bot or the boss does: stateless that was **739 anchor changes** across 23 bots at
  a median 3,896 ms, an 11 yd jump each, and Starlight windows lasting 1.6 s against zones that live a
  minute. Latching but erasing whenever the stored point failed re-validation made it *worse* —
  **1,201 anchor moves at a median 320 ms** over as few as 14 distinct points — because the re-sweep
  hands the bot a different zone whenever Hodir drifts a yard past the caster band, which rejects next
  tick and back. Two sweeps within `_STARLIGHT_ZONE_MATCH` 1 are one zone: the zones are static
  dynamic objects, so it only absorbs float noise, not movement. Hold the zone or fire until it is gone, re-validate the stored point against the band
  every tick, and on a reject offer nothing that tick rather than dropping the latch. The walk gate is
  deliberately *not* re-checked: it decides which zone is worth starting for, and a bot already on its
  way is past that question. **Never dropping fails too**: casters sat `held noreach` on a zone left
  too close to him for **33%** of their time, in runs of 20-43 s, with another usable zone within 30 yd
  on half of it. Either latch drops after **3 s** of continuous reject
  (`_STAND_REJECT_DROP_MS`): 84-96% of Starlight held time over three pulls came in runs of 10 s+ and
  0-1% under 3 s, so a band-edge wobble still holds. The fire latch once held until the fire died, and
  a bot latched onto the fire the tank then dragged him onto had no stand till Flash Freeze: from the
  south drop that was 32-56% of ranged and healer time over 0:00-0:57 in four of six pulls, and ranged
  stood in a legal fire 15-22% of the first fire window against 71-72%. `hodir.firestand` reads
  `stand <fire>`, `held noreach` or `none`.
- **Put the zone in the note, not just the rule.** `NoteDerived` emits on change, so a re-latch onto a
  *different* zone under a bare `stand` wrote nothing and the flap above hid behind notes that looked
  exactly like a latch holding. `hodir.starlight` reads `stand <zone>`, and a held stand standing down
  reads `held noreach`, so a bot waiting for the boss to drift back is distinguishable from one with no
  zone at all.

**Two high-churn probes are not defects, and re-tuning them is wasted work.** `hodir.shuttle` on walking
legs (now the fallback) reversed `crowd ↔ held` 3,357 times at a 959 ms median, which is exactly the
designed chain — `_SHUTTLE_HALF_LEG` 3.0 gives 6 yd legs, ~0.86 s at run speed. `hodir.stormcloud` did
the same 192 times at 780 ms, which
was the 45° lap step and is gone with the lap. Both are advance-on-arrival, and the volume is a
symptom of how much walking the fight demands rather than of a latch that flaps.

One thing that looks broken in a Hodir trace and is not: `hodir frozen blows swap action` logging
~95% `FAILED` is the stateless trigger retrying every ~110 ms while the taunt is on cooldown — count
the `OK` records instead, one per cooldown per Frozen Blows window is correct.

**Re-measure the movement economy after each change, never after several**: a pull carrying three
latches at once cannot say which latch did what. `tools/botobs/bosses/hodir.py` scores every figure
here; its `--churn` line of **the roles each mover walked** is what names a gate that stopped gating.
Traces older than `hodir.hold` fall back to `hodir.centre` less `LEGACY_RING_ANCHOR`'s offset (the
probe once carried the ranged ring's centre), and before `87be6d955` "off the hold point" means
nothing. Fires and Starlight zones reach a trace only as `snap.hz` rows, clustered into zones by spot;
boss dps comes off his health column, since `dealt` counts the ice blocks too; and a helper's kind
comes only from `hodir.dpstarget`, so it reads `?` before the centre-hold build. Shed legs sent onto
the bot's own spot are refused, so the stall count cannot see them; the reader counts them apart.
**A Biting Cold death is the victim's own blow**: it casts `62188` on itself. `--deaths` names each
death's killing spell, stacks and Frozen Blows window, and tags a victim that never had a target
nor moved 1 yd since the pull: an idle bot, not a shed that failed. `--walk` gives his walking over 0-3:00 by cause
(the pull, a landing, a new hold, a re-aim, a non-tank on him), where each new hold or re-aim left him
by the tank he was on, his time off the point in and out of Frozen Blows, and the melee bots' time
out of his reach by cause. It and `--hold` take as main tank the one on him most outside Frozen
Blows: each tank writes `hodir.tankhold` on change only, so writer counts tie. `--tanks` gives per
window his time on each tank
(his snapshot target), the swings each took, every tank button as `node` or `class` (the OK `act` row
sharing the cast's ms), the `hodir.defensive` values (`idle`, `wait`, `spent`, the button, `covered`,
`none`), and the button up at each tank death. `--storm` gives clouds, Storm Power a cloud by role, clouds
spent out or timed out, the carrier's share within 2 yd of its rally, how often a receiver parked
at its carrier's rally stood inside that carrier's pulse (the carrier `hodir.receiver` names; the
lowest-guid one on older traces), per cloud the damage dealers lacking it within the leash at
landing, how many of them it buffed, the fill's latches 15-30 yd out and how many it buffed, and its
pulses (pulse 4 is the shared one), what the leash's and the fill's dealers
got (pulse 1-3, 4, 5+, another cloud, none), the clouds per freeze cycle by shaman, in seconds
after the blocks spawned, and the receivers latched by carrier role: latches, bot-seconds, and their
damage a second then against their own over the pull (a tank's should read 0); `hodir.gather`
reads `none`, `wait`, `walk`, `in` (inside release) or `threat` (kept off its rally) per
bot, `hodir.receiver` the carrier it is latched on or `none`;
`--nitro` gives the carry and gather walks (one mover's moves aimed within 2 yd of each other) by length, those
over 10 yd by role, how many fired Nitro Boosts within 1 s of their first move, their time to arrive within 2.5 yd
boosted and not, and every Nitro Boosts cast by role with the `hodir.nitro` values;
`--rates` gives the damage dealers' rate on Hodir per role by the buffs they held (Storm Power, fire,
Starlight, alone or together) and their Storm Power bot-seconds over 0-3:00;
`--aggro` lists each run of his snapshot target on a raider other than a tank from 0:05 (role,
class, gap to him, length, its stand, a step-out or death within 12 s), the melee or swing deaths no
run covers (he turned and hit between two snapshots), the step-outs (runs of `hodir threat step out`
acts) by the stand they left with their median threat share (`hodir.stepout`: the share, else
`none`), the receivers and Starlight stands kept off (`threat`), and ranged bot-seconds inside his
melee range over 0-3:00 by stand. A stand reads `shelter` through a Flash Freeze cast, `cloud` while
carrying one, `gather` while `hodir.gather` reads `walk` or `in`, else `hodir.stand`, which only the
position node writes, so it goes stale under all three;
`--buffs` adds ranged in a legal fire over the first fire window and 0-3:00, and the fire latch's runs
held out of the band. `--shed` gives per role stacks shed a second, the share of Biting Cold ticks used
(two a stack is all of them), samples moving, how far a shed took bots off their spot, hops, walked
legs and cut hops, and how much of each shed a bot that started in Starlight, in melee reach or inside
a Storm Cloud pulse stayed there. `--opening` gives when each kind of the first eight helpers came free
(a block no bot was given, a priest's among them, reads `?`), the first fire, Storm Cloud and Starlight,
his health at 1:00, and melee and ranged bot-seconds on the opening's and on later ice. `--blocks` gives
per wave the bots on ice (and how much of it came after the last mage, and the last mage and shaman,
were free, the latter by block kind, and in the cache's last 30 s) and the next fire, and over the pull
the ranged shooting ice: bot-seconds, dps there against on Hodir, moving, walked by the position node,
and over 35 yd from the block.

## Pace

**The cache wants his health over 180 s**: 234.6k for the 42.22 M pool of a 25-bot test raid, 216.5k
for 38.97 M in earlier pulls (his health scales with the roster). Kills at **2:57 and 2:54 with no
deaths** made it on the smaller pool (219.0k, 223.3k), one test kill at 2:58 (236.1k). Boss
dps runs ~250k with a Toasty Fire burning against 145-174k with none, and over 21 buckets casting%
correlates with boss dps at **r = +0.75**, moving% at −0.63 and fire coverage at +0.78: cast uptime is
the metric to move, and the fire is how.

**The first fire window carries the pace.** Since the drop moved south to (1998, -288), 0-3:00 fell
from 216-234k to 169-193k, and 0:20-0:57 alone from 337-345k to 213-263k, ranged the bulk of it. The
raid walks in 26 yd further, so he is dragged 13-16 yd south of the centre by 5 s, the first mage
blocks break 2-4 s later, the first fire lands at 19-22 s against 18, and fires land south among the
ranged, one of which he is then held on (the fire latch above). Melee lost less, mostly 0:57-2:34, not
traced beyond the Storm Cloud rally above.

**At ilvl 226 the levers first sized fell short of the cache**; the breaker rules, the fill, the
last-wave skip and the step-out built since closed it ([baseline](#test-runs)). Windows
10-11 paced 198-215k,
a 20-37k gap. A ranged bot's per-state rates (~20k a second in a fire with Storm Power, ~10k in one,
4-6k with neither) measure Storm Power and lust, not the fire, which is worth little once Singed is
capped (above). Sized over 0-3:00 on window 11: one shared Storm Power pulse buffing every damage
dealer within the 15 yd leash but the carrier +8-13k (+11-18k at the paired ~7k a bot-second), within
20 yd +13-17k; Singed never lapsing 0-7k; skipping the fourth helper wave −4 to +5k; Storm Power to
ranged rather than melee in the first fire window ≤3k; ranged fire placement ≤1k; two clouds timing
out on a carrier far from the raid ~4k (one pull); the south drop ~3.5k (harness). Together ~18-21k
against 20-27k: the cache needs every lever at its ceiling at once, and on one pool in three the
20 yd leash too.

**Storm Power and the fire on the ranged split a good pull from a bad one.** Three pulls on one
build paced 252k (cache kept, kill 2:46.9), 232k and 181k. The best and worst differ on the ranged:
113k against 67k dealt on him (melee 105k / 95k), holding Storm Power 47% / 22% of their time, in a
fire 37% / 19%, both at once 49% / 4% of the first fire window, and 310 / 500 bot-seconds on ice.
The worst one's first cloud sat 30 s on a tank (3 Storm Power) and its second on a melee among melee,
and 2 of its 8 clouds went to a tank; the best one's second landed on a healer among ranged in the
first fire and buffed six of them within 2 s. He picks the carrier, so the shared pulse above is what
lifts the floor.

**So does how many clouds come.** Window 14 paced 243k (cache kept, kill 2:52.7), 223k and 212k,
all level at the second landing (1:46). From there to 2:52 the two slower ones dealt 4.4 /
6.4 M less on him: Storm Power ~2.2 M (damage dealers held it 556 / 576 bot-seconds against 809,
from two clouds against four: their shamans broke too late to repeat, above), ranged on ice 0.6 /
1.3 M (their last wave landed at 14.7 / 17.4%, over the 12% skip, where the fast pull's at 11.4%
went unbroken), and melee uptime the rest.

**Where 0-3:00 loses it** (window 55d, 30 pulls at 226, 16 kept): kept and missed pulls run level to
the second landing (1:46) and split after it, 269k against 214k to the third landing and 243k against
198k after it, the misses with damage dealers on Storm Power 32% against 52% and ranged on ice 31% /
37% against 22% / 2%. Over a pull:
- Ranged spend ~490 bot-seconds on helper ice, worth ~14k a second each on him. ~75 went to druid
  and priest blocks after both mages and shamans were free (74 in window 57, 33-106), freeing them a
  median ~9-10 s before Melt Ice would; the priest half now goes to him (above). The last wave
  (third landing, always ~2:34.5) took 32-162 before 3:00 in every miss until the cache-timer skip
  (above).
- Melee bots stand out of his reach 28% of their time, 11 points of it because he walked off them:
  285 yd a pull, after landings 72, re-aims ~80, new holds 49, the pull 46. With the re-aim gap at 9
  (window 57): 258 yd, re-aims 32, out of reach still 28%, 10 points of it his walking.
- 14 damage dealers a pull in a cloud's leash at landing get nothing from it; 39% of due receivers
  are parked by pulse 4, the rest still walking or cut by a dodge.

**A starved server sinks the pace, not the strategy.** A RaidObs snapshot goes out on the first map
update past 250 ms, so once the server falls behind, the snapshot gap is the map's update time. In
window 57, 12 of 30 pulls ran at a 360-666 ms median gap (~250-290 otherwise; the Freya, Flame
Leviathan and Auriaya traces of those minutes too) and paced 195k, 1 cache kept, against 238k and 11
of 18. Judge pace only on pulls near 250: `--pace` prints the gap, the banner flags one over 350.

**A 10-man is short on Storm Power, not on time.** Its cache wants 58.6k over 0-3:00 (10.55 M);
window 61b's kills paced 44.6-60.2k, median 50.8k. Its bots spend their time as at 25 (ranged casting ~55%,
moving ~35%), and the same characters deal 55-70% of their 25-man rate (raid buffs; the arcane mage
runs dry before 3:00 in 17 of 30 pulls, with no Replenishment in the 10-man pick). The strategy's
part is one helper of each kind: damage dealers held Storm Power **21%** of their time against
**45%** at 25, worth ×1.8 there too (melee 7.1k a second unbuffed, 13.1k with it alone; ranged 5.2k
/ 9.4k). One breaker at a time freed the shaman a median 17-25 s into a cycle, too late for its cloud
to repeat, so a pull got 3.6 clouds before 3:00 of 6 possible; and the 15 yd leash rarely held the
four dealers a 10-man cloud's charges need, so 58 of 111 clouds ran out of time with charges left
(60 of 300 at 25) and dealers took 2.1 Storm Power a cloud. Hence every ranged on the early blocks
and the fill (above). With both (window 63) the mage came free a median 9 / 6 / 6.5 s and the shaman
14 / 10 / 11 s into cycles 1-3, a pull got 5.4 clouds, dealers held Storm Power 36-46% of their
time and took 2.75 a cloud, and 13 of 30 kills kept the cache (2 of 30 in window 61b), a median
3:02; the 17 misses fell 1.1-7.7k short, median 3.1k.

**Lust waits for the first Toasty Fire** (`hodir lust hold`, `IsHodirLustHeld`), or 30 s into the pull
(`_LUST_FALLBACK_MS`; first fires come 17-26 s in, ~9 s after the first mage block breaks). Cast at
the pull it spent 12.5 s on a 94k opener with no fire and no Singed and ran out 12 s before the freeze
landed; from the first fire it covers that fire's window to the landing. The pull clock is the age of
65272 (`SPELL_SHATTER_CHEST_TIMER`) on him, and without it nothing is held.

## Still open

- **Ranged pull him inside his melee range**, which the step-out (above) targets. Before it they stood
  within its 10.33 yd 127-181 bot-seconds a pull at 25 and 36-72 at 10 (windows 61-63, `--aggro`). At
  25, 36-38% of it is breaking a block
  (the position node stands down for breakers), 21-23% at a Starlight stand he walked onto, mostly
  3-9 yd from him, not at the stand's edge, and 15% in the Flash Freeze shelter; at 10 the shelter
  holds 24-33%, blocks 15-31%, Starlight 16-25%. 24 of the 27 times he turned on a ranged after the
  opening with both tanks up began inside 10.5 yd, 21 of them on warlocks; three of those died at
  1:04-1:15, and a fourth ranged, walking its Storm Cloud rally, he turned on and killed between two
  snapshots at 0:59. 8 of all 30 ranged turns began in the shelter during the cast, out of the
  step-out's reach. `neglect threat` keeps
  dealers casting at any threat, and each Frozen Blows taunt only matches top threat
  ([targeting](#traps)), so a dealer in his reach needs just 10% over the tank, and the rescue taunt
  can meet his taunt DR (below). Since the step-out, `--aggro` was read on one manual pull only: no
  turn after 0:05.
- **Who eats Frozen Blows is not stable between pulls.** In one kill the bot tank took **27 of the
  35 `63511` hits** for 506k against the human paladin's 8 and died three times; the pull before was 19
  against 10 the other way with no tank death, and `hodir frozen blows swap action` produced **7 `OK`
  records against 17**. Healing was not the constraint — he received 1.43M against 0.76M, nearest
  healer p50 18.1 yd — so read the swap's gating before anyone's positioning. With the human in the
  second tank slot, `HodirFrozenBlowsSwapTrigger` has no partner to hand him to: a tank died to four
  swings with Divine Shield and Ardent Defender already spent.
- **The main tank's generic taunt contests the swap.** Its class `hand of reckoning` / `righteous
  defense` (relevance 27) fire 0.1-0.6 s after each off-tank swap taunt, since only
  `HodirTauntSuicide` blocks them, and flip him back for part of the window. The flips also cost him
  swings (3-5 a window across both tanks, against ~8 on a steady holder), and every tank death so
  far was the off-tank in a window, so fixing it alone may kill more off-tanks. User's call
  (2026-11-22): the window's tank button first (above); deliberate alternating taunts only if
  off-tanks still die. With the button, an off-tank swing death in a window comes ~0.1 a 25-man pull
  and kills stay clean, so they stay unbuilt. **Taunts on him diminish** (`flags_extra` 0x80000,
  [taunt DR](../../engine/raid-mechanics-lessons.md#crowd-control-and-threat-on-adds)), so the flips
  spend it too, and a taunt after every swing would go immune by the fifth: in one 10-man pull three
  taunts at 1:01-1:03, eight seconds after three at 0:53-0:54, never took him off a warlock he killed.
- **The tank drags Hodir every 48s.** He moves **1.72 yd/s** during shelter runs against **1.27** the
  rest of the fight, because the tank walked 39-56 yd per window and Hodir follows whoever holds him;
  the hold and Starlight latches re-derive against that drift every tick. Taking the nearest shelter
  already cuts the tank's worst run from 31.6 yd to 2.6, so re-measure before adding a tank-specific
  pick.
- **The taunt floor may be set too low.** `ULDUAR_HODIR_TAUNT_HEALTH_FLOOR` ships at **50.0f**, but
  `63511` lands 12,645-28,929, a max roll is **63.9%** of a 45,287 tank pool, and two land about 2.4s
  apart. A taunt accepted just above the floor can therefore still be a death inside an open Frozen
  Blows window. The investigation argued for 65%; 50 shipped, and nothing records why. Re-measure
  before raising it: the same trace showed the floor rejecting few enough taunts that the looser value
  may have been deliberate.

## Test runs

Scenario `uld-hodir` ([raid test runs](../../systems/raid-test-runs.md)): an
aggro start, the raid dropped at (1998, -288), south of him and clear of the
helper blocks ([why](#traps)); the Winter Revenant and Winter Rumbler packs are
despawned. The pick needs a paladin at both sizes for Frost Resistance Aura.

**Done** with the Rare Cache (user): a 25-man kill is clean only if he never
cast Shatter Chest (the reader's banner, `kept`). The rule first left the cache
out as beyond the levers at ilvl 226 ([pace](#pace)), then the user put it in;
the 10-man check waives it (user) and passes on clean kills, rather than
changing the 10-man damage pick for it.

| Size | Clean A/B/C of 10 | Build |
|---|---|---|
| 25 | 9/9/9, the cache kept | `75bd5a0f4` |
| 10 | 10/10/10, cache waived | `75bd5a0f4` |
| 25 | 10/10/10, cache in 29 of 30, Nitro Boosts in (the user's manual-raid note) | `4d5cf030b` |
| 25 | 10/10/10 clean kills, cache in 27 of 30 (8/9/10), a median 2:46 with him at 67.5% at 1:00 | `9aed8c1b4` |
| 25 | 30 of 30 kills, cache in 24, a median 2:50 with him at 66.9% at 1:00, everyone on the opening's ice | `9c5770c57` |

One manual pull on the user's own roster (ten ranged, the player on a melee DK)
killed at 3:06 and missed the cache by 9.6k of 234.6k; the boosts are worth
~1k of that.

The opening's ice for everyone (above) wins no time: it frees both druids by 0:15 (0:31) and brings the
first Starlight to 0:25 (0:33), but costs melee ~130 bot-seconds off him. It stays as harmless.

**Open:** [Still open](#still-open).

## What it costs

**`GetHodir` is a `"possible targets no los"` sweep** (through
`GetUldUnitByEntry`; the value recomputes on every read), and the helpers ask
for him again and again: over 30 sweeps a bot pass unshared, nearly 15% of bot
update time in the fight. So they share one read
([shared](README.md#what-it-costs)): per trigger pass, and in a
`UldTargetReadScope` opened by the tick, the rule predicates that ask more than
once, the storm-gather cast-slack refresh, `GetHodirShelter` and
`GetHodirAnchor`. The Biting Cold shed, raid position, DPS priority and threat
step-out actions hold one in a `std::optional`, `reset()` before they act.

A rule predicate's scope covers only itself: an action can run between two
multiplier calls.
