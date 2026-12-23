# Vezax

Facts below come from the script, the DBC CSVs and `acore_world`. **They override the public guides
where they disagree, and they do disagree.**

| Spell | Id | Effect |
|---|---|---|
| Aura of Despair | 62692 → 64848 | On aggro. No mana regen, −20% melee attack speed, **and immunity to every mana return there is**: 62692 carries `EFFECT_IMMUNITY` to `SPELL_EFFECT_ENERGIZE`, 64848 adds it to `ENERGIZE_PCT` (Shadowfiend's Mana Leech 34650) and `STATE_IMMUNITY` to aura types `OBS_MOD_POWER` and `PERIODIC_ENERGIZE`. Life Tap, mana gems, Evocation, Innervate, Judgement of Wisdom, Replenishment, Divine Plea and Shadowfiend all return **nothing** |
| Shadow Crash (cast) | 62660 | Every 10s from 13s. **Instant, missile `Speed` 10, `TARGET_DEST_TARGET_ENEMY`** — the destination freezes at cast time, so it is dodgeable. Random player **beyond 17.1 yd** (`3` plus both combat reaches, measured 3D), falling back to *any* target |
| Shadow Crash (impact) | 62659 | 11,310 **plus `KNOCK_BACK_DEST`**, **10 yd**. The 2.7-3.6s of missile flight (4.8s at ~48 yd, the longest traced) is the whole reaction window |
| Shadow Crash (field) | 63277 + 65269 | **8 yd, 20s.** +100% magic and +75% shadow damage done, +100% cast speed, −70% mana cost, **−75% healing done**. `SPELL_EFFECT_PERSISTENT_AREA_AURA`, so it exists as a `DynamicObject`. 63277 pulls 65269 in via `spell_linked_spell` type 2, so a bot inside carries **both** — **63277's own DBC row is only the damage and healing halves**, and reading it alone says the field does nothing for mana |
| Searing Flames | 62661 | On the tank, **radius 100 yd** = the whole raid. 13,875-16,125 fire, −75% armour 10s, every **8s (25m) / 15s (10m)**. **2000 ms cast, `PreventionType = 1`** — genuinely interruptible |
| Surge of Darkness | 62662 | 63s from pull, repeats 63s. Self-cast: +100% physical damage, −55% move speed, **+35% scale**, 10s — the slow is **on Vezax**, not the raid, and the scale grows his combat reach to 17.0 (Mark floor below). Delays the Searing Flames group 10s |
| Mark of the Faceless | 63276 → 63278 | 20s from pull, repeats 40s. **10 ticks at 1/s**; each casts 63278 at the marked bot, leeching 5,000 from everyone else in range and healing him ~10× that. See below — it is the fight |
| Saronite Vapors (NPC 33488) | summon 63081 | Every 30s at a **random point 45 yd out** (`TARGET_DEST_CASTER_RADIUS`, radius index 11), but `MovePositionToFirstCollision` lands it on the first navmesh edge in the way, or on him when that raycast fails: **one can land in the melee**. `NullCreatureAI` + `MoveRandom(4.0f)`, no addon auras: **the living cloud is harmless, never chases, and cannot be pulled**. Its puddle (63323 → 63322, 8 yd, `100 · 2^stacks` every 2s for half back as mana) drops **only from `JustDied`**, never from the script's own despawn |
| Saronite Animus | NPC 33524 | Hard mode. At vapor #6 (3:00) with none killed, every vapor charges the anchor and merges; it spawns 8s later. **Taunt-immune**: immunity set -287 blocks `ATTACK_ME` and `MOD_TAUNT` |
| Saronite Barrier | 63364 | −99% damage taken on Vezax until the Animus dies |
| Profound Darkness | 63420 | Animus self-cast every 2s. 749 damage plus **+10% shadow damage taken per stack, 180s**. **Radius index 28 = 50,000 yd — room-wide and unavoidable** |
| Berserk | 26662 | 10 min, and instantly if the boss leaves `x ∈ [1720,1940]`, `y ∈ [20,210]` |

Two guide instructions that are wrong on this core: keep interrupting Searing Flames during the
Animus — **you do not**, `EVENT_SPELL_SEARING_FLAMES` skips the cast entirely while the Barrier is up;
and kill a vapor if mana is fine — **any single vapor kill calls `DoAction(1)` and disables hard mode
permanently** for that pull.

**Nothing deliberately touches the vapors**, and killing one is the only way a puddle ever exists. But a
vapor is an ordinary hostile that pulses damage on anyone near it, so the **generic** pickers took one
anyway: an off-tank held a vapor as its target for **60-78% of every traced pull**, and the Animus never
spawned after eight summons, which only happens once `DoAction(1)` has fired. Hence the target guard
below.

**The field's −70% cost is the entire mana economy**, because Aura of Despair blocks every other source:
**289 Life Taps across three warlocks returned 0 mana and 0 Glyph of Life Tap buffs**, against +15 to +22
points and one buff per tap for the same bots on Hodir, and Replenishment was cast 99 times a pull for
**zero** aura applications. Healers still run dry; that is a known cost of the one-camp stand. The mana
cheat was removed (as on Mimiron) and is not coming back.

Sara, the idle Yogg-Saron NPC 167 yd away, closed the burst gate here as on Auriaya
([auriaya.md](auriaya.md)).

**The raid enters from the north** — trash at y 109-137, and the only door (194750, y 31.5) is
`DOOR_TYPE_PASSAGE`, opening when he **dies**, on the way to Yogg. `ULDUAR_VEZAX_ARC_ORIENTATION` is
**+1.5708**, roughly his own spawn facing (o 1.658, north); −1.5291 faces that exit and puts every
ranged and healer slot behind him.

## The camp sits in a 13.5 yd band, and both edges are invisible from the code

Every healer and ranged bot takes a slot; a group is two files of five, files 3 yd apart across the
camp bearing and rows 2.25 yd apart along it, at **boss-relative radii 30.5 / 32.75 / 35 / 37.25 /
39.5**. The two groups' inner files sit **5 yd** apart, near enough that one set of heals covers the camp
and far enough that they are not one clump. Boss-relative because every distance the camp is built on is
his, and a ranged pull can settle him yards off his spawn.

**Both limits come from Vezax's combat reach, 12.6 since core update `2026_11_06_01` (8.0 before)**,
which `WorldObject::GetDistance` and `Unit::IsWithinCombatRange` both fold in
([reach](../../engine/raid-mechanics-lessons.md#range-and-reach)):

- **Floor 29.1 yd.** Mark of the Faceless picks at random from everyone the boss measures beyond
  15 yd, falling back to everyone inside when fewer than 9 qualify (4 in 10-man); his "15 yd" is
  `15 + 12.6 + 1.5` of real distance, 3D. **Every row is past it, so the Mark only reaches ranged and
  healers** (user's call): the whole camp is far, 13-14 at 25-man and 5 at 10-man, until deaths or
  crossed Animus slots (below) take it under 9 or 4. With rows from 27, 7 of 37 full-raid marks in
  windows 7-10 went to melee or the main tank, and 24 of 29 10-man marks in window 12 found under 4 far
  (15 went to melee or a tank); replayed on the window 11-12 traces the far pool reads 10-14 (25-man)
  and 3-5 (10-man) as the camp stood, 13-14 and 4-5 on its slots. Row 0 clears the floor by 1.4 yd,
  under the 2.4 yd arrival deadband, so a front-row bot parked short can still be near. **Surge of
  Darkness moves the floor to 33.5** (`15 + 12.6 × 1.35 + 1.5`) for its 10 s, past rows 0-1, so
  ~6-8 stand far and the mark goes to anyone inside, melee and tanks too. Hard mode's sixth vapor
  delays both timers 12 s, so its 4:32 and 6:32 marks land in a surge (normal mode: 4:20, 6:20);
  24 of 30 such marks in windows 11-25 went inside 33.5, 11 to melee.
- **Ceiling 42.6 yd.** `ReachTargetAction` tests `IsWithinCombatRange(target, spellDistance)`, adding the
  same two reaches to `Playerbots.SpellDistance` (28.5). Past it "reach spell" fires at `ACTION_HIGH`
  against this formation at `ACTION_RAID` and the two deadlock. Only row 4's strafed slots pass it (to
  44.5); a 13-14 bot camp fills rows 0-3, whose widest strafe reads 42.5.
- **The Animus has its own ceiling, 37 yd from it** (reach 7), and stands ~8.5 yd off his side, so rows
  1-3 sat past it: ranged dps spent 10-93% of its phase there with up to 28 reach spell walks each, and
  did 59-64k/s on it against 82-85k/s on the old rows, losing the race. So a ranged dps targeting it has
  its slot, and its strafe with it, pulled along the line to the Animus to two slot tolerances inside
  that ceiling (its `GetRange("spell")` plus both live reaches), **crossing the Mark floor if the line
  passes it** (user's call). Stopping at row 0's radius instead left the slot past the ceiling whenever
  the Animus stood behind him from the camp: in north settles ranged dps spent 73-91% of the phase past
  it, flipping between reach spell and their slots, inside the floor anyway. Replayed on windows 15-21,
  crossing takes every slot inside the ceiling and puts crossed ones a median 25-30 yd from him (under
  20 only with the Animus loose after the main tank died); a north settle then leaves only the healers
  far, so in-phase marks draw from the whole raid. Healers keep their slots and their reach spell walks
  onto it, up to 28 a phase each with the position node walking them back: in a north settle (below)
  holding them cut a bear main tank's healing from 3.6k/s to 2.4k/s and he died 8 s before the
  collapse, though a warrior with them still got only 2.3k/s and died at +72 s.

**Healers fill row 0, because moving the rows out costs them the main tank.** The tank holds the anchor,
and Vezax settles 7.7-14 yd north of it, between tank and camp, having met the tank on its way in from the
north, or 9.9 yd south with the tank between him and the camp, nearer the healers.
`PartyMemberToHeal` scores anyone past `HealDistance` 38.5 plus both reaches (41.5 yd 2D) as 30
points healthier, so a healer there picks the tank only when he is ~30 points lower than everyone else,
and past 43 yd 3D (heal range 40 plus both reaches) no heal lands from the slot. Replayed on where both
stood, row 0 at 30.5 keeps a healer within 41.5 of the tank 74-100% of the time while Vezax settles up to
~10 yd north, 0% where he settled 11.5 yd north; rows from 33.75 out reach him 72% of the time at best.

**Beacon of Light and Sacred Shield go on the main tank** (`vezax tank beacon`, `vezax tank sacred
shield`, the class ones held by `vezax tank buffs on the holder`), or on the tank he hits once the main
tank is dead; each only inside its own range (Beacon 60 yd, Sacred Shield 40). The class pick
(`tank to beacon`) takes the lowest tank inside `HealDistance` and keeps it until another is 75 points
lower, and from row 0 the main tank stands past that 26-54% of a pull, so the idle off-tank nearer the
camp kept it. A warrior main tank then had it 0-10% of the Animus phase in three pulls: in one, 96k of
copies in 53 s went to a full-health bear while he died 0.9k/s short. On a DK main tank it copied 87k
in that phase, 1.2k/s, a third of his healing. The user kept the fix Vezax-only; the shared
`PaladinTankToBeaconValue` is unchanged.

Slot tolerance is 1.2, and 3.0 for the tank, whose slot is the anchor `(1852.78, 81.3856, 342.461)`
itself: a tank on the spawn point is what keeps Vezax there for every other radius here. The arrival
deadband is twice the tolerance, so 1.5 or more would span the 3 yd gap between neighbours and let a bot
settle on someone else's slot. 20 slots against a 25-man's 18 healers and ranged, so it does not overflow;
a bot that finds none holds no position, which `vezax.block = unslotted` catches. Slots persist per
instance until the holder leaves it or changes role, and fill healers first, then everyone else, each in
an alternating order (`L row 0`, `R row 0`, …) so neither group fills first and healers spread across
both: a 25-man's 4 healers fill row 0. Ulduar's other bosses re-derive from a GUID rank every tick, which
reshuffles the whole formation on a death.

**Everything past 17.1 yd is in Shadow Crash range.** `SelectTarget` skips only what is inside
`3 + 12.6 + 1.5`, so melee inside his 15.4 yd melee range are safe and a stray one is not: at his old
12.5 one pull crashed a rogue at 16.1 yd and caught three more melee with it. Everyone but the main
tank dodges (`VezaxDodgesShadowCrash`); moving him drags the boss.

**Melee are not spread.** `set behind` sends a melee bot in his front half to one of two points ±108°
off his facing, so a 4 yd nudge apart fought it: melee bots moved in 26-40% of samples against 0-1% for
a human melee, two thirds of their `set behind` moves following a nudge. What remains is his 750 ms
turn to each crash target.

Navprobe-verified on the bot filter (`--nav 0x09`): the tank spot and the southern spots at `distance to
poly` ≤ 0.39, and at his north- and west-most settles, row 4, the outermost strafed slots and both arc
spots at settled Z 341.6-342.4. The WMO floor is flat at Z 342.378 out to ~24 yd north, then settles up to a yard
lower on rubble, which `UpdateAllowedPositionZ` absorbs. Raw terrain reads −27.707 in this room, so
terrain height is meaningless here.

**Every boss-relative destination is checked against the floor before the walk**, because he roams:
after one collapse he chased loose ranged ~100 yd north, four camp bots strafed off the hall's north
edge and fell under the map, and he regenerated to full where he could not reach them. The slot and the
strafe go through `Map::CheckCollisionAndGetValidCoords` from the bot, like the hazard sweep's
candidates, and the mark spots from him; the walk goes to its answer, which pulls a point past the
navmesh edge back onto it. A failed call, or an answer more than 5 yd above or below
the bot, is refused: for a player the call
[settles an off-mesh point on the ground below](../../engine/pitfalls.md#movement-that-silently-no-ops)
and still passes. A refused slot or mark spot holds the bot where it stands; a refused strafe, or one
pulled back into the blast, falls to the hazard sweep, which here and in the melee mark break accepts
only ground within 5 yd of the bot's height. The slot is checked only when the bot has to walk, since the
position node runs every 2 s for every camp bot. The check is a straight line, so a navmesh hole between
bot and slot strands the bot at its edge where a pathed walk goes round: `vezax.floor = edge` while he
stands near his spawn means that. One sits at about (1860-1862, 113.5-115), in front of or inside the
camp as he settles; every edge read in windows 14-22 clipped there. From the bot it cut the walk to an
arc spot across the camp: the marked bot stopped at the clip, read itself arrived, and stood in its own
group's leech (41-75 ticks in four windows against a median 11; one let him heal 5% and drained two
healers 20 points). Lines from him to the arc and south spots clear it while he stands within ~25 yd
of the anchor, past any settle seen.

## Mark of the Faceless is the fight

Every tick the boss casts 63278 at the marked bot. `spell_mark_of_the_faceless_drainhealth` removes
`GetExplTargetUnit()` from the target list, so **the marked bot is the one person its own leech
skips**: nobody has to outrun their own mark, they have to leave everyone else. The radius reads 15 in
the DBC, but the area test is `IsWithinDist3d`, which adds the victim's own combat reach: **16.5 yd in
practice**. Effect 2 is `SPELL_EFFECT_HEALTH_LEECH` with `EffectMultipleValue` 20, which
`Spell::DoAllEffectOnTarget` feeds into `HealBySpell` on the caster. **The landed figure is ~10×, not
20** (9.4, 9.7 and 10.3 across three pulls, from `snap.dealt` against the boss HP trajectory). The gap
is unexplained; use the measurement.

Across one pull's nine windows the boss **gained** health at **+0.225 %/s** against −0.267 %/s outside
them, netting **+20.25 % of 27,611,102 HP**; one untreated tank mark put **+8.10 % back in 10 s**, about
25 s of the whole raid's output, and he stalled at 47 %. The spread is 17 leech ticks in a window where
the marked bot got clear against **76** where it did not. Before the camp moved out a wipe took
**1,462,825 leech over 345 ticks, 64% of it on the nine melee**, the boss healing **+12.9M**; the first
kill took **694,885 over 173 ticks, 0% on melee**, +6.4M (23% of his bar), with all four deaths inside
one 10s window.

**RaidObs cannot see that healing**: `ObsSession::Tracks` requires `IsPlayer()`, so a heal landing on a
creature is never logged. Read it off the boss HP trajectory in `snap.u`, never off `heal` rows.

**Who gets marked is not a free choice.** Melee read ~0 on `GetDistance` and can never be in the far
pool, so the rule structurally prefers the camp, the only thing that is far. Forcing it the other way
means pulling ~7 camp members inside the floor, making the pick a random draw over the near pool (~61%
melee, not 100%) **and** putting those 7 inside a marked melee's leech: ~60 ticks a window against ~30.
The camp stands far enough that a melee mark cannot reach it; the ball breaks out of its own.

**A marked camp member arcs 40 yd around the boss on its own group's side**: arc length at the camp
radius, so 65.5° off the camp bearing at a constant 35 yd from him. Crossing to the southern spots
dragged the leech through the boss and the melee ball: one marked healer's path passed within 14 yd of
Vezax and drained eight melee on the way. A marked melee has no camp side and takes the nearest of three
spots south at 26 yd, ≥50 yd from every camp slot; one off the floor passes to the next.

**An arc, not a sideways step, because of the strafe.** A 24 yd side-step looks like enough (the nearest
same-side slot sits at tangential 5.5) until the dodge moves that whole group 15 yd the same way, and
every 10s crash lands inside every 10s mark window: the marked bot sat at tangential ±24 with its own
neighbours at ±20.5, **3.5 yd apart** inside a 16.5 yd leech, and at 39.6 yd from the boss it was over
the reach ceiling too. An arc costs nothing in distance from him, so the band holds at both ends and
40 yd of arc clears the widest strafed slot by 20.

**Both mark spots are measured from the boss, not the anchor.** The camp is boss-relative, and
`IsDuplicateMove` suppresses a re-issue within 0.01 yd of the last for `maxWaitForMove` (5s): anchor
spots are bit-identical every tick, so one aborted move stranded a marked bot for the whole debuff (six
issued moves against **33 `dup` and 11 `wait`**). A residual `dup` count is benign, the boss barely
moving inside one window. The move runs at `MOVEMENT_FORCED`
([movement lock](../../engine/pitfalls.md#movement-that-silently-no-ops)): at `MOVEMENT_COMBAT` a dodge
move still in flight swallowed it.

**Melee break out; the camp does not.** `VezaxMarkOfTheFacelessBreakTrigger` fires for anything not
ranged and not the main tank, not itself marked, with a marked ally inside
`ULDUAR_VEZAX_MARK_BREAK_DISTANCE` (18); the tank holds the boss whatever happens. Camp members are
excluded because nothing marked in the ball reaches 30.5+ yd, and scattering them every 40s costs more
cast time than it saves. Nine melee out for ~10s is ~400k forgone against the 2.24M one window healed
back.

**Whoever he is hitting keeps its mark where it stands** (`VezaxMarkOfTheFacelessTrigger`), and the
melee break off it as off anyone. Its spot is measured from him and he follows it, so it runs ahead: a
marked DK main tank walked him from y 89 to y 17 in 10 s, past the berserk line at y 20, and the raid
was dead a minute later.

**A walk out of the leech or a blast holds the healthstone** (`vezax escape healthstone hold`: moving
while marked, breaking off a marked ally or within a crash's 11 yd), and the mark, break and dodge
actions re-send a walk stalled 500 ms past its last move.
[`UseItem` stops a moving bot for a healthstone](../../engine/pitfalls.md#movement-that-silently-no-ops)
and its AI then idles a global cooldown: a marked melee at 24% stopped 1.6 yd into its walk, in the
ball, for the rest of the debuff, its walk refused as a repeat, and its second tick killed two melee.

## Shadow Crash

**Dodged as a group, one fixed vector each way.** L strafes 15 yd one way and R the other, both holding
their radius, so each group keeps its shape and the field lands on the vacated footprint for them to
walk back into. The distance is set by the inner-file bot of the group that was hit, which has to cross
the impact: 15 yd of strafe minus the group's own 3 yd width leaves **12 against a 10 yd blast**, so
widening the files widens the strafe. Flight time is not tight from the slot: the front rank's 30.5 yd
is 3.1s against a 1.9s walk. The strafe ignores where the crash went, so its spot is checked against
the impact, and its walk against the flight left: walked along the path at run speed, the bot must be
out of the blast for good by the landing (`vezax.dodge = late` when not). A bot off its slot at the
blast's edge otherwise took the group vector straight across the impact, 18-20 yd before it was clear:
12 strafes in windows 11-23 could not leave in time, 10 hit and 6 dead, all but one in the Animus
phase, where slots move. `FindNearestPositionClearOfHazards` at 12 yd is the fallback for a bot with no
slot, a strafe off the floor, still in the blast or too late; a late bot with no clear spot keeps the
strafe. A slot pulled toward the Animus can sit past its group's inner file, so its
strafe may end only 10.2 yd clear. The dodge itself yields once the bot is clear, so the soak can walk it
back into the field the missile leaves and class interrupts get the ticks between.

**A ranged dps on the Animus strafes into its reach** (`vezax.dodge = pulled`): when the strafe ends
farther from it than the slot pull's reach, the strafe gets the same pull, kept only if it stays 11 yd
off the impact; else the plain strafe. 15 yd across from a pulled slot left the Animus's 37 yd ceiling
in 416 of 597 ranged dodges in its phase (windows 15-22), mostly the group on his far side from it
(both in a north settle): that group spent 19-44% of the phase past the ceiling, walking back by reach
spell and position, against 5-13% for the near one; in a pull that lost the race 7% short it did
14k/s less on it than in a kill of the same roster. Replayed, 90% of those dodges get a pulled spot
11+ yd clear, 24.5-37 yd from him (median 28), half of them inside the Mark floor as crossed slots
are. A marked bot keeps the plain strafe: pulled toward the Animus, one replayed marked dodge took
its leech onto 6 bots instead of 2.

**A crash cast inside an Animus-phase mark turns the marked bot's block round** (user's call). Each
block's strafe runs the way its own arc does, and such a mark gets its crash a median 1.5 s in, so
the block walked with its marked bot for the 3-4 s it needed to get clear: in windows 11-24 the 28
such marks leeched a median 29 ticks, 22 on its block (pre-spawn ones 14), putting Vezax back
+0.77 %/s over the window, killing 1-4 bots in three pulls and in a fourth draining the healers off
a main tank who died 9 s later. So the cast records the slotted camp member carrying the mark, his
victim aside, while the Barrier is up (`VezaxNoteShadowCrash`), and for that flight:

- the marked bot dodges straight to its arc spot (`vezax.dodge = mark`) when the spot is 11 yd off
  the impact and the walk leaves the blast in time, else as before. That is its mark walk's point, so
  the move reads `dup` while it walks there; any dodger standing still 500 ms past its last move gets
  the walk re-sent, since `MoveTo` refuses an exact repeat for 5 s even to a bot something stopped;
- its blockmates strafe the other way (`away`, `pulled away`), kept only 11 yd off the impact and in
  time, else the search, which follows the arc for only a few yards. A crash on the other block
  sends most of them to the search, since the reversed strafe would cross its impact.

Recorded at the cast, so no blockmate turns mid-flight. Replayed on windows 11-24's 28 such crashes:
the marked bot's walk to its spot cleared in 15 of 15 dodges, the reversed strafe in 81 of 131.

**While the missile flies, no other walk goes toward it** (`VezaxWalkMeetsShadowCrash`): one ending
within 11 yd of the impact, or passing within 11 nearer than it starts, waits for the landing. Position
and soak decline it; reach spell is held for it (`vezax shadow crash walk hold`), measured to where
reach spell would stop. Without it a dodged bot walks straight back with the missile inbound and never
casts (as on Algalon), or dies: the blast takes a player within exactly 10 yd 3D of its centre (no reach
added for a creature caster), and reach spell toward the Animus, a mark walk across the impact and a
position walk through it killed 7 from the Animus spawn on in windows 11-19, every death of three kills.
A marked bot whose mark walk meets it stands, moved only by the dodge (`vezax mark walk wait`): a
declined walk hands it to the next mover, which in 5 of 9 such waits in those windows would have walked
it 15-27 yd back toward its group.

**Key the dodge off the cast, never the field.** The boss is **never** in `UNIT_STATE_CASTING` for this
one, so a trigger must not gate on that; crashes come every 10s, so one stored impact is enough. The
impact's `KNOCK_BACK_DEST` means standing still does not hold a formation together either. A node keyed
off the *field* (63277) moved only once the damage had landed.

**Store the impact at the cast; his current spell loses it.** The missile sits in `CURRENT_GENERIC_SPELL`
only until his next generic cast replaces it, and `InterruptSpell` spares a delayed spell, so it still
lands. Searing Flames, Mark and Summon Vapors all do it: **7 of 17 crashes in one pull had one in flight
and hit 30 bots, the other 10 none**: Searing Flames 0.1s after a crash left most of the camp never
dodging, and a later cast blinded the slot and soak guards too, which walked dodgers back under it.
`VezaxHazardListenerScript` stores the impact for distance over `Speed` plus 500 ms, since landings trail
that figure by 92-203 ms; not `Spell::GetDelayMoment`, which the core fills in during the same cast the hook
runs inside.

**At the launch the listener also breaks the cast of every bot that dodges and stands within the 10 yd
impact**: a bot part way through a cast can't move and would finish it standing in the blast. Nobody else is
interrupted, since a wasted interrupt is a wasted global.

**The dodge is what costs the field, not the camp's shape.** A field is alive for 93% of a pull and the
median out-of-field cast is made 4-7 yd from one's edge, so availability is never the problem; but of
moves issued while a bot stood in a field, **246 of 246 dodge moves left every field**, against 86 of
101 position moves that stayed in one. The slot is where the crash landed, so position brings bots back
and the dodge throws them out. The dodge stays blind to fields anyway: the per-bot search that would fix
it is the one that scattered the camp before, and the group vector keeps the formation intact.

**So the fix is the walk back.** Soak travel is **20 yd**: a clear field sits within 15 for 33% of
out-of-field time, within 20 for 49% and within 25 for 57% (`--field`). Past 25 it outgrows the local
hazard sweep, and a wider cap lets one group cross to the other's field. The walk stops a yard inside the
8 yd edge, not at the centre: anywhere inside counts, and walking further costs cast time. The soak trigger
runs every 2s, the one Vezax trigger that sweeps the grid: a field lands every 10s and lasts 20s, so a late
reaction costs almost nothing. The move runs at `MOVEMENT_FORCED`: at `MOVEMENT_COMBAT` a quarter of soak moves were swallowed by the dodge's own
destination, still latched in `IsWaitingForLastMove` long after the dodge stopped wanting it.

**Forced does not outrank forced**, so a soak walk in flight held **15 dodge moves** in one pull (two of
those bots hit) and a mark move for 1.7s in the next. The dodge and the mark therefore drop any walk not
heading within 3 yd of their own spot before moving, keeping their own so `IsDuplicateMove` still stops
the re-issue. The mark does so only while no crash is landing on it, or it would take over the dodge's
walk on the ticks the dodge declines as a duplicate. The soak still refuses any field under a pending
missile.

**Everyone with a mana bar soaks, healers included**, on the same test that hands out camp slots. The
−75% healing done is real (a field is 0.25x per cast and 0.83x per point of mana), but nothing else on
this boss restores a point, and every healer is below 5% mana before three minutes without it. Hunters
are in too: the −70% is `MOD_POWER_COST_SCHOOL_PCT` with mask 127, so it covers physical; only the damage
half is magic-only.

**Ranged dps do not cast at all outside a field**, by multiplier: a cast at full price buys mana that
cannot be made back. Damage, DoTs and the wand are held; buffs, defensives, heals and every movement
action are not, or a held bot would stop dodging. Healers are exempt: a held heal lands inside the leech
spikes that kill people. Gated on 63277, not the linked 65269, so the link's own shortfall cannot silence
a bot for something it cannot fix. The Searing Flames kick goes through `botAI->CastSpell`, not a
`CastSpellAction`, so no multiplier here ever sees it.

**Except on the Animus** (user's call): Profound Darkness makes time the limit there, not mana, and held
ranged died with a median 42-47% mana. The lift keys on the bot's target, not the Barrier, so a bot
still on Vezax behind it (1% damage) stays held.

**Nobody treats a field as a hazard**: the camp is where crashes land and one 8 yd circle covers most of
it, so avoiding them would walk every healer out of the camp on a 10s cadence. With the vapor nodes gone
the avoid list is empty and the hazard sweep returns fields only.

## Node ladder and guards

**No ties**, because a tie falls to vector insertion order. The dodge leads at `EMERGENCY + 9`, the only
hazard here with a deadline. The interrupt is `+8`: a missed kick lands Searing Flames on the whole raid.
Then the two halves of Mark of the Faceless, **break at `+7`, carry at `+6`**, in that order,
because the bot holding the mark is never the one taking damage. Surge of Darkness is `+5`: only the bot
he is hitting answers it, with every tank cooldown it has ready, one a tick (Shield Wall, Icebound
Fortitude, Vampiric Blood, Survival Instincts, Divine Protection, Last Stand, Barkskin, Shield Block),
never Divine Shield and the like, which would shed him; the raid needs him held still more than the tank
untouchable. The late surge's external on him closes the EMERGENCY band at `+4`. The RAID band is the
reward half and numbers separately: damage hold `+8` (it never claims the tick, it only has to run before
hold-target), animus redirect `+7` (the bot is already on the Animus, so it never competes with the
switch), animus `+6`, hold-target `+5`, animus bring-back `+4`, animus melee spot `+3`, field soak `+2`, resistance `+1`,
position last. Hold-target sits under the animus on purpose: in hard mode both fire on a bot off the
animus, and the animus is the correct answer. Bring-back sits above the soak, or the Animus's victim
leads it into the camp, and above the melee spot, since it already ends inside his crash limit.

**Returning `false` once parked is load-bearing.** Class interrupts sit at `ACTION_INTERRUPT` (40), below
`ACTION_RAID` (60), so a positioning action that returns `true` while moving starves every interrupt
that tick, and Searing Flames is the one cast in Ulduar that genuinely rewards interrupting. Duty is
GUID-ranked among bots that are both *capable and ready*, recomputed per cast so cooldowns rotate it: one
kick per cast, or three bots spend theirs on one and miss the next. Ready means the kick's cost, stance,
cooldown and range pass, tested directly since
[`CanCastSpell` skips cost, stance and range](../../engine/action-selection.md#casting): the test
rosters' healers rank first by GUID, and a resto shaman reincarnated at 0 mana held the duty, failed its
Wind Shear and let a cast land with five melee kickers in reach, killing 10. The trigger keys on Searing
Flames' own id, since Shadow Crash and Surge of Darkness aren't worth a kick, and stuns are left out: he
is immune.

**Life Tap is suppressed outright**, by a Vezax-local multiplier rather than the warlock rotation, and not
above a mana threshold: its mana half is 31818, a bare `SPELL_EFFECT_ENERGIZE`, so no amount of missing
mana makes a tap worth it. The glyph refresh goes with it: 63320 procs on
`PROC_FLAG_DONE_SPELL_NONE_DMG_CLASS_POS`, that same energize. Left alone both locks tapped **every
1.25s, flat on the GCD, for the whole fight**, 110 taps and ~220,000 health each, both dead by 3:10 having
dealt a tenth of a comparable caster; gated at 60% mana they still spent 61-65% of their casts on it.

**The raid is kept off Saronite Vapors by two pieces**, because a suppressor alone leaves whatever a bot
already holds. The target guard rule zeroes the `DpsAssist`, `TankAssist` and `DebuffOnAttacker`
families (the last is what lands DoTs on whatever a caster drifted onto), and the hold-target node
attacks the boss for anyone not already on him or on the Animus. **That node is also the raid's only
target source** ([action-selection](../../engine/action-selection.md#multiplier-semantics)): while it
waited for a vapor already held it never fired, and two pulls ended at 99% boss health.

**Dps hold under the tank's threat, on Vezax as on the Animus** (`vezax threat multiplier`): damage
from non-tank, non-healer bots holds once their threat on that boss's list reaches 90% of its victim's
when that is a tank, else of the main tank's. No bot runs the `threat` strategy, and a field outruns any
tank: an affliction warlock in one passed 130% of a DK and of a warrior main tank, and Vezax walked into
the camp and killed four. On that fallback it stands down on Vezax while the main tank isn't on his list,
so a tank that never engages can't park the raid; the Animus spawns with an empty list, and there the
switch already waits for the tanks. Threat comes off the threat list, never the `"threat"` value ([a
`uint8` percentage that overflows](../../engine/pitfalls.md#detection-that-never-fires)). Auto-attack
already swinging goes on.

**Tricks of the Trade goes only to a tank** (`vezax tricks on tank multiplier`). At the pull the generic
pick decides the tank needs no redirect ([pitfalls](../../engine/pitfalls.md)) and takes the
hardest-hitting melee: both rogues' opener went to a fury warrior, who then held Vezax ~30 s in every
pull.

Each multiplier and rule writes a `veto` row naming the action it zeroed, so a trace says outright
whether it fired. That caught the guard running raid-wide: `VezaxEncounterActive` asked only whether he
was alive, `InstanceScript::GetCreature` answers from anywhere on the map, and all 116 `dps assist`
ticks of a Razorscale pull were vetoed. The encounter gate opens them only while he is `IN_PROGRESS`, and
`VezaxEncounterActive` requires him in combat besides, as everything else here does.

**Positioning is gated on the room, not just on presence.** Vezax is visible from outside his hall, and a
presence gate had bots prepositioning through walls while their generic movers were already zeroed.
`VezaxFormationActive` wants the bot within 45 yd of **him**, plus a 10 yd height band. Outside it the
movement rule is inert, generic movement carries a bot in, and the gate opens on arrival, which holds only
while the gate contains reach spell's 42.6 yd stop and the widest strafed slot (44.5), both measured from
him. Widening it puts a bot back on a path through a wall; navprobe reads hall floor at 45 yd all round
both spots he has settled on. Measured from the anchor instead, the gate broke the camp when he settled
12.5 yd north of it: 6 of 14 casters and healers never got inside, and 13 bots ended on one point, where a
crash hit up to 14. Resistance runs on presence, between pulls too within 110 yd of `ULDUAR_VEZAX_ANCHOR`
(`NearVezax`), the state resets at fight end, and everything else is combat-gated.

**Once inside, a bot keeps the gate for the fight** (`vezax.joined`, cleared by the reset; the height
band still applies). Nothing contains the camp once he moves: at the Animus spawn he swings round the
tank, once 12.3 yd away from the camp in 5 s; soak walks took the whole camp to the last crash's field
at its old spot, 47-49 yd from him, and reach spell on the Animus, which stops 37 yd from it, stacked
them on one point 45.6 from him, so nothing walked them back. Shut out, they got no slot and no dodge:
the next three crashes landed on that point and killed 12 of the 13, two twice after a rez; the one bot
still inside dodged the first, then a soak walk took it out too, and the wipe followed. Crash knockbacks
shut bots out for seconds too. The latch only holds bots already on the hall floor, whose slot, strafe
and mark spots are floor-checked from where they stand.

`GetVezax` reads the instance object map (`ULD_DATA_VEZAX`) rather than sweeping for the entry:
`PossibleTargetsValue` recalculates a 100 yd `ignoreLos` search on **every** call, and the movement rule
asks once per candidate that reaches its predicate. It has neither a liveness filter nor a range of its
own, so a dead boss is rejected explicitly and presence alone gates nothing. Not `"find target"` either:
that walks the bot's own threat list, so a bot switched to the Animus or a vapor lost the boss.

## The trace

`vezax.slot` is the stored assignment, a bare number: 0-9 group L, 10-19 group R, row-major inside each so
the low bit is the file; `vezax.joined` is the gate's latch, `1` from a bot's first tick inside it.
`vezax.block` (`L`/`R`/`tank`/`unslotted`), `vezax.dodge`
(`strafe`/`pulled`/`mark`/`away`/`pulled away`/`search`/`late`/`none`: which rule produced the
destination, which the move record can't tell apart; `late` is the search taking over a strafe too
slow to clear),
`vezax.mark` (`side`/`south`/`break`/`none`), `vezax.target` (`vapor`/`none`/`other`: a vapor is hard mode
about to end, `none` the target guard with no source behind it), `vezax.meleespot` (`spot`/`none`),
`vezax.floor` (`on`/`edge`/`off`: the last floor check took the point as asked, pulled it back over 1 yd,
or refused it), `vezax.reach` (`off`/`in`/`pulled`/`cross`: the Animus slot pull, `cross` where it ends
inside row 0's radius; older traces wrote `floor` where that radius stopped it), `vezax.hold`
(`off`/`on`/`tank`) and `vezax.interrupter` are derived, each probed inside the helper that derives it
so two call sites cannot disagree. Being change-only, `vezax.block` is written
at each return: a probe mid-helper plus one at the return would read as a flap every tick. `vezax.formation`
(`outside`/`noboss`/`idle`/`on`/`kept`, `kept` past 45 yd on the fight's latch) and `vezax.hardmode`
(`off`/`pending`/`lost`/`animus`) are the exception: the encounter's tick writes them, since the
formation gate is a rule predicate that runs only when the cheaper checks pass, and the hard-mode flags
come from spell hooks nothing else traces. `outside` on a bot still walking in is expected; `noboss` means
the instance lookup came back empty and every formation gate is shut, which nothing else in the trace
says. `vezax.burst` is an event, `<action> <call> <cooldown s, or fight>`, written by the burst
multiplier when its call on that dps bot's cooldown changes: `use`/`hold` before the summon,
`wait`/`animus` after. It rules only on a ready cooldown, so `hold` and `wait` mean one kept ready.
`vezax.join` is written once, as the raid's wait on the Animus ends (`lead` or `cap`), with its victim
and the highest non-tank on its list, each with the threat.
`vezax.mark` is a per-bot change-only latch, so `--mark` takes its windows from the 63276 aura;
its `far` counts the living past the floor at each mark, against the 9 or 4 the core wants, past 33.5
for a mark inside Surge of Darkness (`surge`). A kicked Searing Flames leaves no damage row, so
`--boss` counts casts that landed, never hits per cast.

**The in-flight missile is a `haz` circle** from `VezaxHazardListenerScript`, since it has no world object
until it lands. Take the destination from `spell->m_targets`, never `GetUniqueTargetInfo()`: 62660's
effects are both `TRIGGER_MISSILE` at `TARGET_DEST_TARGET_ENEMY`, so the spell carries a destination and
**no unit target at all**. Reading the unit list logged zero missile hazards across 21 crashes in one
pull, and took the mid-cast interrupt down with it unnoticed.

**The reset fires on a wipe, not only a kill**: the fight-end reset (`OnFightEnd`) drops the whole
instance entry. Waiting for him to be gone carried slots across wipes (he is alive at full after one) and
left `vezax.slot` silent on every following pull.

**`tools/botobs/bosses/general_vezax.py` reads all of it** and reproduces this doc's per-pull figures, the
heal-back aside (it shows only as boss health rate); `--help` lists its views. Its banner names declared
probes the pull never wrote. No probe was added for it: fields are `snap.hz`, crashes `haz`, the mark an
aura, the leech `dmg`, vapor targeting `snap.u[7]`, what hit a vapor the `cast` rows aimed at its guid;
the vapors themselves are never sampled. The camp is read from `vezax.slot` as well as `vezax.block`,
which is only written inside the gate. `--band`'s `on` column is the share of the pull the gate was
open, `kept` the share the latch alone held it, `out s` a bot's living time shut out after joining.
`--animus` measures the Animus fight from its spawn to its kill, the collapse (under four fifths of
the sampled roster alive) or the pull's end: its pace and, per ranged and healer, casts, field share,
damage, mana, living time past its 37 yd ceiling (`past`), accepted reach spell walks (`walks`) and
accepted dodges ending past that ceiling, of all (`dodges`), then which `vezax.reach` and
`vezax.dodge` values were written after the spawn. Mana comes from the bot's last living sample,
since the collapse tick reads the dead as 0. `--crash`'s `in` counts bots that took an accepted walk,
the dodge aside, toward a landing impact by the strategy's own test; its summary names the movers and how
many hit bots took one. Its `late` counts bots whose accepted dodge could not leave the blast by the
landing at 7 yd/s, the strategy's test with base run speed. `--markcrash` takes each crash cast
inside a camp member's mark, with its phase: the leech ticks on the marked bot's block (from the
cast on too), whether the marked bot's first dodge in the flight (a `dup` row too) ended at its
arc spot, and how many blockmates' first dodges went toward its arc side or the other way; a search
can go either way, so read `vezax.dodge` beside it. `--tank` takes the tank he hit longest as the
main tank: to his first death, Beacon of Light's share on him and on another tank before the
Animus and after it and the copies landing on him; Sacred Shield casts by target. `--surge` takes
each Surge of Darkness from its cast's end, `late` the second after the spawn: that main tank's health
at its start and lowest in it, his own cooldowns and the externals on him up during it, each with when
it went up, and the healers' median mana; then every Pain Suppression and Guardian Spirit with caster,
target and phase, the hold's vetoes and the late external node's verdicts. `--burst` reads the
Animus's first 30 s (health drop, that at its maximum health per second, the dps burst casts from the
shared spell table, trinkets aside, by what the caster hit, and the threat cap's vetoes), then per dps
bot alive at the spawn and cooldown with a `vezax.burst` row: its cooldown, uses before the spawn,
whether it was back by then, the hold's first row on it, and its first use from the spawn and on what.
`--lead` reads the opening on the Animus: when a tank had it, when the first dps that waits joined and
lust went, the `vezax.join` threat, its time on non-tanks and the phase's length.

**Of the generic views, `--vetoes` covers every multiplier and rule here and `--idle` counts the cast
hold as idle by design.** `--from`, `--band`, `--moves` and `--where` measure from a fixed point, but the camp is
boss-relative: radius from the anchor is off by a median 7.8-15.6 yd, wider than the band, so use the
reader's `--band`. `--during` pools every bot's rows and cannot scope a `vezax.` key.

## Hard mode — the reference implementation

Everything here is armed only by `Playerbots.UlduarVezaxHardMode`. With it off the Animus switch never
fires, and a raid that keeps the vapors alive anyway is held on an invulnerable Vezax.

Hard mode = leave Saronite Vapors alive until the **Saronite Animus (33524)** spawns; Vezax gains an
invulnerable Saronite Barrier until it dies. Everyone switches target and kills it (no RTI mark — each
bot `Attack()`s directly). Nobody moves out of its Profound Darkness (63420): it is room-wide, so the only
answer is killing the Animus faster.

**Shadow Word: Death holds while the bot carries Profound Darkness** (`vezax shadow word: death hold`):
the backlash is shadow, so at ~40 stacks, right after the Animus died, it hit 22k-health shadow priests
for 12.8-21.9k and killed one.

**The late Surge of Darkness gets Vampiric Blood and the priests' externals; the 2-minute button stays
on the first** (the user's choice). The surge timer (63 s, shifted 12 s by the sixth vapor) ends its
casts at +16 and +79 s of the Animus; the second, the late surge, comes with healers at 0-35% mana and
~38 Profound Darkness stacks. Icebound Fortitude and Shield Wall come back after 2 min, so the first gets
them, and 8 of 24 DK and warrior main tanks that reached the late one died in it without them (windows
11-26); saving them for it would leave the first bare, where a replay put about a third under 25%. With
the rules below no main tank died in the 30 late surges on `9aed8c1b4`:

- the surge node also casts Vampiric Blood (60 s), back for each surge 63 s later unless the class node
  spends it at critical health between: in windows 11-27 it did, 2-8 s before 7 late surges, which the
  surge node's use now narrows to the last 3 s;
- from the Animus summon to the late surge's end, while the main tank (else the tank he hits) lives,
  healers' class Pain Suppression and Guardian Spirit nodes hold (`vezax late surge externals hold`),
  and `vezax late surge external` casts each priest's own on him once that surge's aura is up, in line
  of sight and reach, its cost paid, the same one not on him already, so a disc and a holy priest put
  on both. In windows 11-27's Animus phases they went to healers and ranged 38 times, to him 4.
  Before the summon nothing holds: the 3 uses there came by 0:26, back by the late surge; one after
  ~1:27 would not be. `VezaxHazardListenerScript` counts the surges cast after the summon.

**Only threat holds the Animus**, and it spawns on the main tank's anchor. From outside its melee range a
new victim needs 130% of the current one's threat, 110% inside (`ThreatManager::ReselectVictim`). The
whole raid switching at once left it 14% of its life on a tank, the first at +58.6s; tanks first put a
tank on it at +1.0s for a 27.9% share, until a moonkin 33 yd out took it at +14.5s and kept it 51s (her
Starfall at Vezax hit the Animus for 10s before her switch, with Eclipse and Heroism from +0). What holds
it:

- **Tanks, hunters and rogues switch at once; the rest wait** on Vezax until a tank has been its victim
  6s (`TankHasHeldBoss`, one clock for the raid, run by the tick), capped at 10s after the summon so a
  dead tank never parks the raid on the Barrier; with no summon seen by the hook, nobody waits. The
  redirecting classes can't wait on Vezax: their hits there would spend the redirect. A 2s lead left a
  warrior main tank short: in 2 of his 10 pulls on `9aed8c1b4` a shadow priest took it at +18s, and both
  were lost.
- **Redirects are saved, then aimed.** `vezax save redirects for the animus` blocks Misdirection and
  Tricks from the fifth summon, 38s+ before the spawn against a 30s cooldown, and `vezax animus redirect`
  casts both on the main tank in its first 6s, once the caster is on the Animus (a rogue only within
  Tricks' 20 yd: [`CanCastSpell` passes an out of range cast](../../engine/action-selection.md#casting)),
  because the window opens on the next hit: a Tricks cast on Vezax lost 2.7 of its 6s there. The generic
  ones follow the caster's current target: Tricks went to a dps 0.6s before the spawn, and that dps had it 1s in.
- **Dps hold at 90% of its tank's threat** (`vezax threat multiplier`, as on Vezax). It leaves room for a
  cast in flight and lets a tank retake it at 110%. Not the main tank's: both tanks switch at once, so an
  off-tank can land the first hit while the redirects feed the main tank. Capped on his threat, ranged hit
  the cap from +9 s, a demonology warlock passed the bear holding it at +11 s, and it walked through
  the camp for 25 s. DoTs already on it keep ticking past the cap: a shadow priest held at +9 s passed
  130% of a warrior main tank at +15 s on 16.5k/s of DoT damage in a field, and held it 22 s.
- **Its victim brings it back** (`vezax animus bring back`): the main tank stays on the anchor, since
  chasing drags Vezax off it, so whoever the Animus is hitting walks to within 3 yd of him, which leaves
  the Animus following it in his melee range, and the position node stands down for that bot; it had
  walked him back 5 times from the chase. This walk and the melee spot are forced, like the soak.
  Reach melee, charges and Intervene hold for the main tank while the Animus stands farther from the
  anchor than his melee range plus his 3 yd slot tolerance (`vezax main tank anchor hold`): a warrior
  main tank ran and charged 21-37 yd after a loose one, and walking back past Vezax left him 15.7 yd
  north for the rest of the phase; Intervene on its victim took one 36 yd out.
- **Melee stay inside his crash limit** (`vezax animus melee spot`), the 17.1 yd skip, measured 3D
  (`EVENT_SPELL_VEZAX_SHADOW_CRASH`'s `SelectTarget`): no crash in 34 before the spawn went to melee or a
  tank, 6 of 16 after. The Animus (reach 8 then, 7 now) takes his spot by the tank, he steps 8-9 yd
  round it, and `set behind` walked melee to the Animus's far side, 13-20 yd from him. At 24 Profound
  Darkness stacks a crash did 26-40k, at ~40 57-60k: one pull lost 7 melee to two crashes; in another
  a crash on the off-tank, 7.6 yd from the main tank, threw her 36 yd, both bosses followed, and she
  died. Melee bots take a lane on the Animus-Vezax line within that limit minus 2, by guid rank: five
  lanes 2 yd apart (0, +1, −1, +2, −2 off the midpoint), a wide one coming in towards the middle until
  it fits both reaches. More bots than lanes double up, which costs nothing inside the limit. The
  movement rule blocks `set behind` for melee while the Barrier is up.

**Lust and Starfall wait for the Animus** (`vezax hard mode hold`), until its summon or the first vapor
death. Both are vapor self-casts, 63145 and 63323 (only from `JustDied`), caught by
`VezaxVaporListenerScript` because the script keeps its own flag private.

- **Lust.** Heroism at 0:03 went on getting into position, 0.48 %/s during it against 0.49 after, and he
  was at 11.1% at the sixth summon with the Animus 8s off. From the summon `vezax animus lust hold` keeps
  it until a tank has held the Animus 5s (or the cap), a second before the raid joins: the burst gate
  wants a tank on the caster's own target for 3s, which a shaman still on Vezax has, while one already on
  an untanked Animus waited 62s.
- **Starfall.** Its stars pick two random enemies in line of sight within 30 yd, which no target guard
  sees, and killed a vapor. Held for the whole window, not only with one in range: a star hit a vapor
  0.13s after it spawned.

**Other dps burst cooldowns wait for the Animus unless back before it** (`vezax burst for the animus
multiplier`, the user's rule; the shared burst names and Feral Spirit, lust and a priest's Shadowfiend
aside). Left free, 39-42 of a pull's 41-43 were down at the spawn in windows 25-27 and the Animus lost
1.08-1.35 %/s in its first 30 s; under the rule 18% were down on `9aed8c1b4` and it lost a median 1.37.

- **Before the summon** a dps bot fires one only if it comes back by the expected spawn plus 5 s, the
  shared gate's tank dwell: no burst reached the Animus sooner than +6.1 s on the old 2s lead. So a
  3-minute one used in the first ~13 s stays allowed, a 2-minute one loses its second use, and 5
  minutes or longer, or a potion, waits.
- **The spawn is the script's clock**: a vapor every 30 s from the engage, the Animus 8 s after the
  sixth. `VezaxHazardListenerScript` stamps each vapor and the encounter tick the engage; the
  estimate ran 0.1-0.6 s early in all 36 Animus pulls of windows 11-27.
- **The duration is what the core would set now**: item or DBC recovery with the bot's
  `SPELLMOD_COOLDOWN` mods and `SPELL_AURA_MOD_COOLDOWN`, since talents cut many (Arcane Power came
  back in 86 s against the DBC's 120, Icy Veins in 144 against 180); a potion, or an item whose
  cooldown starts on an event, comes back only out of combat. `use trinket` takes the longest of its
  ready on-use trinkets, `use tinker` the tinker's own. A cooldown already running is left alone.
- **From the summon, while the Barrier stands, it holds until the bot targets the Animus**, then the
  shared gate's dwell applies there, except to Feral Spirit, which that gate doesn't know. Left free,
  Mirror Image, Icy Veins and Berserk went on Vezax behind the Barrier at +0 to +2.3 s in 6 of 9 pulls,
  where lifting the hold at the summon would send every saved one.

**Damage stops at the stop line** (`vezax damage hold`), since a strong raid kills him before the sixth
summon. While hard mode is pending, non-tanks stop at 10% (the user's number) and tanks at 2% (threat
doesn't decay, so they keep him), until the summon, the Barrier or a vapor death:

- the Block rule zeroes melee, pet attack, the pickers, and the damaging summons by name (the multiplier
  sees them as buffs);
- `VezaxDamageHoldMultiplier` zeroes spells on him and every area spell;
- the node stops what already runs: `AttackStop` (the current target stays, so the hold-target node
  doesn't swing again), harmful casts on him interrupted, pets set passive and told to stop, since a pet
  sent in by command keeps attacking on passive alone. Their stances sit in a per-instance store apart
  from the encounter state, so any engine gives them back after the Animus, a wipe or a resummon; the
  node stays open between pulls while the bot has a hushed pet out (`VezaxHushedPetOut`).

It leaves personal cooldowns alone, and running DoTs go on: with the line at 15%, 14 of 30 pulls on
`9aed8c1b4` reached it up to 22 s before the spawn, and he fell at most 1.9 points past it.

`--vapors` prints `vezax.hold` with his health at each change and at the Animus spawn. `--line` reads how
low he got before it, the hit that took him to the line and who went on, and calls out a hard-mode kill
without an Animus; roster hits on him are `dmg` rows from 2 points above the line
(`RaidObs::LogHitsOn`).

**Area damage has its own hold** (`vezax area hold`, the area spells by name). While the Animus lives it
stops a non-tank not on it: Death and Decay and Starfall hit it for bots still on Vezax. While hard mode
is pending it stops a bot with a live vapor within 15 yd of it or its target (most area damage reaches
10 yd round one of them, Seed of Corruption's burst 15): Whirlwind, Divine Storm, Death and Decay and
Pestilence killed one that landed in the melee in 16 s. Pets stay
uncontrolled, so **a felguard's Cleave or an off-passive pet can still kill one**, and that silently ends
hard mode; `--vapors` reads `vezax.target = vapor`, every cast that landed on a vapor, and when
`vezax.hardmode` went `lost`.

## Known gaps

**At ilvl 226 the Animus is a DPS race won by seconds.** It spawns at 3:08 with 12,236,737 health
(25-man) and Vezax at 14-27%, and by 76-80 s Profound Darkness at 37-40 stacks outruns four healers and
the raid collapses. At 153-165k/s it dies in 74-80 s; at 118-138k/s it is left at 7-27%. The Barrier only
cuts damage taken, so Vezax regains 5-10% from Mark heal-back meanwhile, and the rest of him has to die
under 40+ stacks.

**When he settles 10+ yd north of the anchor (a north settle), the Animus sits behind him from the
camp.** It stands between him and the main tank, so at a 14.1 yd settle it was 9.6 yd behind him.
Ranged dps slots cross the Mark floor to reach it (camp section), but row 0 is then 44-48 yd from the
main tank, in a healer's reach 2-5% of the time, and healers keep their slots. The settle decided the
race before the crossing: all five north settles in windows 15-19 (12.6-15.7 yd, four from the opener
walk) lost it, all three normal ones with the main tank holding the Animus killed it in 76-80 s.

**The burst hold costs damage on Vezax before the spawn.** Left free, dps bots made 54-59 burst uses a
pull before it in windows 25-27, 19 of them potions; under the hold 16-19 and no potion. Only 1 of
those 9 pulls reached the stop line (15% then), so he enters the Animus phase higher and more is left
under 40+ stacks after it.

**Nothing moves the camp past the Surge of Darkness floor**, so a mark in a surge can land on a melee
in the ball; only the melee break and the escape walk answer it. The user kept the camp: stepping
the rows 4.4 yd out would take row 0 out of heal reach of the main tank while he hits twice as hard.

**The late surge's externals can miss him.** Nothing walks a priest to the main tank: from row 0 they
stood a median 31-45 yd off him through that surge (windows 11-27), a few up to 71, against the 43 yd
3D reach (40 plus both combat reaches), and nothing keeps the mana for the cast (Pain Suppression 8%,
Guardian Spirit 6% of base mana) from priests at 0-52%.

**Outside the Animus phase a crash inside a mark still walks the marked bot's block along its arc**
(the turn above is the Animus phase's only). Before the spawn the crash comes 2.3-8.9 s into the
mark, mostly once its bot is clear: in windows 11-24 the 9 such marks whose bot dodged it leeched a
median 24 ticks against 13 for the other 98, and one aimed at the marked bot itself took 53, 38 on
its own block. From the cast on, though, the block took little: in windows 11-25 a mean 1.6 ticks in
130 such marks, and 9 in the other 15, where the 0:20 mark's crash (+2.3-2.6 s) hit the marked bot
or its block, against a median 24 in the Animus phase's 16 unturned ones.

**65269 uptime trails 63277 on every bot**, 9-22% in the kill pull. They are linked (`63277 → 65269`,
`-63277 → -65269`) and should be identical, and 65269 is the half carrying the −70% mana cost, so the
shortfall falls on the one mana source that works. Cause not yet found.

**A fire mage has no mana plan here.** Same field uptime as the arcane one and 2.8× the cost per cast,
so it hits 0% mana at 1:06 and wands for the rest, and it still casts Mana Shield, which spends the one
resource that cannot be replaced. Class-side, not Vezax-side.

**A mana-using main tank runs dry.** Aura of Despair blocks Divine Plea too: a protection paladin hit 0%
at 1:12, lost threat, and a warlock pulled Vezax into the camp at 1:26, where a bear held him 83.5% of the
next pull. As off-tank it adds nothing to the Animus either: 0.6% mana from 2:30 and a first hit at
+19s. The strategy doesn't treat it; test runs name a manaless main tank: a DK, else a warrior, else
a bear (roster B has no DK tank).

**A main tank death loses the pull.** Vezax is taunt-immune too (immunity set −427 keeps −287's
`ATTACK_ME` and `MOD_TAUNT`), so only threat moves him, and the threat cap stands down with the main
tank: he walks down the threat list through ranged and melee, up to 54 yd off the anchor. A dry
protection paladin off-tank has dealt him about a tenth of any dps's damage, and its Righteous Defense
does nothing; a soulstoned main tank comes back with no threat.

**Backstab and Shred go unused on the Animus**, since the melee spot blocks `set behind`.

**A human main tank steps out alone.** A crash aimed at a human melee past the limit still lands on
whoever stands with him; bots dodge it, the main tank does not.

## Test runs

Scenario `uld-vezax` ([raid test runs](../../systems/raid-test-runs.md)): an
aggro start with the Faceless Horrors and Twilight packs despawned; the row
names a manaless main tank ([why](#known-gaps)).

**Done** in hard mode only: `--vapors` shows `vezax.hardmode` reaching
`animus`, never `lost`. First under the earlier rule (one hard-mode kill with
at most 5 deaths per roster design): at 25 five kills, one with a death, and
one wipe over six pools on `897faf0d8`; at 10 six kills, one with a death, on
`9f0c9a4c7`. Then under the 8-of-10 rule clean 10/9/10 at 25 on `82c682723`,
held after the upstream core merge (`891b80df7`, 5 pulls per design, at most
one short).

**Baseline** at 25, `9aed8c1b4`: 26 of 30 kills, clean 9/8/9, median 5:09, the
Animus phase 70 s (62-80) in the kills. Two losses were the short lead above,
two a DK main tank dead at +48 and +62 s. With the tank's 6 s alone and the 10%
line (`d7cf9fb65`): 52 of 55, all clean, 5:08, the phase 74 s, over 80 s in 5,
no kill without the Animus.

**Open:** [Known gaps](#known-gaps).

## What it costs

- **Camp slots**: `EnsureVezaxSlotAssignments`, run from the tick for each
  ranged bot in the formation, takes each member's role facts
  (`VezaxTakesSlot`, `IsHeal`) once per call; its passes only touch
  `slotAssignments`, so the facts can't change in between. Each
  `VezaxTakesSlot` still walks the group for the main tank. Hoisting that
  walk needs proof that every member on the map answers `GetGroup()` with
  the bot's group: a battleground raider stays listed in his original group.
- **Saronite Animus**: `vezax saronite animus` pays the shared target list
  read on every hard-mode pass, the only Ulduar lookup in a Vezax pass. The
  core does not track the Animus (`summonData` only routes `JustSummoned`),
  so no instance lookup can stand in. Reading only once `animusSummoned` is
  set would ignore an Animus the summon hook missed.
