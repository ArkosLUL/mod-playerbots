# Vezax

Code: stem `Vezax` (`src/Ai/Raid/Uld/Vezax/`, one file per job under `Jobs/`), constants `ULDUAR_VEZAX_*` (written `…_X`
below), prefix `vezax.`. Core: `boss_general_vezax.cpp`. How a rule works is in its code; here is what it is for, what
was tried and what must not change. **User call** marks a choice only the user changes.

Facts below come from the script, the DBC CSVs and `acore_world`. **They override the public guides where they disagree,
and they do disagree.**

| Spell | Id | Effect |
|---|---|---|
| Aura of Despair | 62692 → 64848 | On aggro. No mana regen, −20% melee attack speed, **and immunity to every mana return there is**: Life Tap, mana gems, Evocation, Innervate, Judgement of Wisdom, Replenishment, Divine Plea, Shadowfiend |
| Shadow Crash (cast) | 62660 | Every 10 s from 13 s. **Instant, missile speed 10**; the destination freezes at cast time, so it is dodgeable. Random player **beyond 17.1 yd** (3 plus both reaches, 3D), else *any* target |
| Shadow Crash (impact) | 62659 | 11,310 **plus a knock-back**, **10 yd**. The 2.7-3.6 s of flight is the whole reaction window |
| Shadow Crash (field) | 63277 + 65269 | **8 yd, 20 s**, a `DynamicObject`. +100% magic and +75% shadow damage done, +100% cast speed, −70% mana cost, **−75% healing done**. A bot inside carries **both**; 63277's own row is only the damage and healing halves, so read alone it says the field does nothing for mana |
| Searing Flames | 62661 | **100 yd** = the whole raid. 13,875-16,125 fire, −75% armour 10 s, every **8 s (25-man) / 15 s (10-man)**. **2 s cast, interruptible** |
| Surge of Darkness | 62662 | every 63 s for 10 s: +100% physical damage; the −55% move speed is **on Vezax**, not the raid; **+35% scale** grows his combat reach to 17.0 |
| Mark of the Faceless | 63276 → 63278 | 20 s from the pull, repeats 40 s. **10 ticks at 1/s**, each leeching 5,000 from everyone else in range and healing him ~10× that. It is the fight |
| Saronite Vapors (NPC 33488) | summon 63081 | Every 30 s at a random point 45 yd out or the first navmesh edge before it: **one can land in the melee**. **The living cloud is harmless, never chases, and cannot be pulled**; its mana puddle (63322) drops **only when it is killed** |
| Saronite Animus | NPC 33524 | Hard mode: 8 s after vapor #6 (3:00) with none killed. **Taunt-immune**, as is Vezax |
| Saronite Barrier | 63364 | −99% damage taken on Vezax until the Animus dies |
| Profound Darkness | 63420 | Animus self-cast every 2 s: 749 damage plus **+10% shadow damage taken per stack, 180 s**. **Room-wide and unavoidable** |
| Berserk | 26662 | 10 min, and instantly if the boss leaves `x ∈ [1720,1940]`, `y ∈ [20,210]` |

Two guide instructions are wrong on this core: **you do not** keep interrupting Searing Flames during the Animus, as the
cast is skipped while the Barrier is up; and **any single vapor kill disables hard mode permanently** for that pull,
however good the mana.

**The field's −70% cost is the entire mana economy**, as Aura of Despair blocks every other source. Healers still run
dry, a known cost of the one-camp stand. The mana cheat was removed and is not coming back.

**The raid enters from the north**; the only door opens when he **dies**. `…_ARC_ORIENTATION` is **+1.5708** (north);
−1.5291 faces the exit and puts every ranged and healer slot behind him.

## The camp sits in a 13.5 yd band, and both edges are invisible from the code

Every healer and ranged bot takes a slot in group L or R, two files by five rows each, at **boss-relative radii 30.5 /
32.75 / 35 / 37.25 / 39.5**. The groups stand 5 yd apart: one set of heals covers the camp, yet they are not one clump.

**Both limits come from Vezax's combat reach, 12.6 since core update `2026_11_06_01` (8.0 before)**, which `GetDistance`
and `IsWithinCombatRange` both fold in ([reach](../../engine/raid-mechanics-lessons.md#range-and-reach)):

- **Floor 29.1 yd** (`15 + 12.6 + 1.5`, 3D). The Mark picks at random from everyone beyond it, or from everyone inside
  when fewer than 9 qualify (4 in 10-man), which deaths or crossed Animus slots can cause. **Every row is past it, so
  the Mark only reaches ranged and healers. User call.** With rows from 27, 7 of 37 full-raid marks went to melee or the
  main tank. A front-row bot parked short can still be near.
- **Surge of Darkness moves the floor to 33.5** for its 10 s, past rows 0-1, so a mark in it (hard mode's 4:32 and 6:32)
  can go to anyone, melee and tanks too.
- **Ceiling 42.6 yd**: past it "reach spell" fires against this formation and the two deadlock.
- **The Animus has its own ceiling, 37 yd from it**, so a ranged dps targeting it has its slot and strafe pulled toward
  it, **crossing the Mark floor if the line passes it. User call**: stopping at row 0 left them past the ceiling for
  73-91% of the phase in north settles. Healers keep their slots and their reach spell walks onto it: holding those cut
  a bear main tank's healing from 3.6k/s to 2.4k/s.

**Healers fill row 0, because moving the rows out costs them the main tank.** Vezax settles 7.7-14 yd north of the
anchor, or 9.9 south. Past 41.5 yd `PartyMemberToHeal` scores the tank 30 points healthier; past 43 no heal lands. Row 0
keeps a healer within 41.5 of him 74-100% of the time while he settles up to ~10 yd north, 0% at 11.5; rows from 33.75
out, 72% at best.

**Beacon of Light and Sacred Shield go on the main tank**, or on the tank he hits once that one is dead. The class pick
only sees tanks in `HealDistance` and sticks until another is 75 points lower, so the idle off-tank nearer the camp kept
Beacon while a warrior main tank died 0.9k/s short. The user kept the fix Vezax-only: the shared
`PaladinTankToBeaconValue` is unchanged.

**A tank on the anchor (1852.78, 81.3856, 342.461), his spawn point, is what keeps Vezax there** for every other radius
here.

- **Slot tolerance is 1.2, 3.0 for the tank.** The arrival deadband is twice that, so 1.5 or more spans the 3 yd between
  neighbours and lets a bot settle on someone else's slot.
- **Slots persist per instance** until the holder leaves or changes role: a GUID rank per tick reshuffles the formation
  on a death. Healers fill first, alternating groups, so they spread across both.

**Everything past 17.1 yd is in Shadow Crash range**: melee inside his 15.4 yd melee range are safe, a stray one is not.
Everyone but the main tank dodges, as moving him drags the boss. **Melee are not spread**: a 4 yd nudge apart fought
`set behind`, and they moved in 26-40% of samples.

**Every boss-relative destination is checked against the floor before the walk**, because he roams: once four camp bots
strafed off the hall's north edge and fell under the map, and he regenerated to full.

- An answer over 5 yd above or below the bot is refused: for a player the call [settles an off-mesh point on the ground
  below](../../engine/pitfalls.md#movement-that-silently-no-ops) (−27.7 here) and still passes. A refused slot or mark
  spot holds the bot where it stands; a refused strafe falls to the hazard sweep.
- **The check is a straight line, so a navmesh hole strands the bot at its edge** (`vezax.floor = edge`). One sits at
  about (1860-1862, 113.5-115), in or before the camp. **So mark spots are checked from him, not from the bot**: cut
  short at it, a marked bot stood in its own group's leech (41-75 ticks against a median 11).

## Mark of the Faceless is the fight

**The marked bot is the one person its own leech skips**: nobody has to outrun their own mark, they have to leave
everyone else. The radius reads 15 in the DBC but adds the victim's reach: **16.5 yd in practice**. The heal's
multiplier reads 20, but **the landed figure is ~10×**, unexplained; use the measurement. Over nine windows he
**gained** +0.225 %/s against −0.267 outside them, and one untreated tank mark put **8.10% back in 10 s**.

**RaidObs cannot see that healing**, as a heal landing on a creature is never logged. Read it off his health in
`snap.u`, never off `heal` rows.

- **Who gets marked is not a free choice.** Melee can never be in the far pool. Forcing the mark onto them means ~7 camp
  members inside the floor, for a random draw over the near pool and in a marked melee's leech: ~60 ticks a window
  against ~30.
- **A marked camp member arcs 40 yd around the boss on its own group's side**, at 35 yd from him; crossing to the south
  dragged the leech through the melee ball. **An arc, not a sideways step, because of the strafe**: every crash lands
  inside a mark window, and a 24 yd side-step left the bot 3.5 yd from its neighbours once their group dodged the same
  way.
- **Both mark spots are measured from the boss, not the anchor**: identical every tick, anchor spots were refused as a
  repeat, and one aborted move stranded a bot for the whole debuff. The move is `MOVEMENT_FORCED`: at `MOVEMENT_COMBAT`
  a dodge in flight swallowed it.
- **Melee break out from a marked ally within 18 yd; the camp does not**, as nothing marked in the ball reaches it and
  scattering costs more cast time than it saves. Nine melee out for 10 s is ~400k forgone against 2.24M healed back. The
  main tank holds the boss whatever happens.
- **Whoever he is hitting keeps its mark where it stands**: he follows it, and a marked DK main tank walked him past the
  berserk line at y 20.
- **The mark, break and dodge actions re-send a walk stalled for 500 ms**, which `MoveTo` otherwise [refuses as a
  repeat](../../engine/pitfalls.md#movement-that-silently-no-ops): one marked melee stopped 1.6 yd into its walk killed
  two.

## Shadow Crash

**Dodged as a group, one fixed vector each way**: L strafes 15 yd one way, R the other, so each keeps its shape and the
field lands on the vacated footprint. The inner-file bot has to cross the impact: 15 minus the group's 3 yd width leaves
**12 against a 10 yd blast**, so **widening the files widens the strafe**. The spot is checked against the impact and
the walk against the flight left, as a bot off its slot strafed straight across it (12 too late, 10 hit, 6 dead);
`FindNearestPositionClearOfHazards` is the fallback.

- **A ranged dps on the Animus strafes into its reach** (`pulled`), kept only 11 yd off the impact: 416 of 597 dodges in
  that phase had left its ceiling. **A marked bot keeps the plain strafe**: pulled, it takes its leech onto more bots.
- **A crash cast inside an Animus-phase mark turns the marked bot's block round. User call.** The block's strafe runs
  the way its own arc does, so it walked along with its marked bot, a median 29 leech ticks a mark. Now that bot dodges
  straight to its arc spot and its blockmates strafe the other way, each only if 11 yd off the impact and in time.
  Recorded at the cast, so nobody turns mid-flight.
- **While the missile flies, no other walk goes toward it** (`CrashOnWalkTo`, 11 yd): such walks were every
  death of three kills. A marked bot whose mark walk meets it stands, moved only by the dodge (`vezax mark walk wait`),
  or the next mover takes it back toward its group.
- **Key the dodge off the cast, never the field**: keyed on 63277 it moved only once the damage had landed. The boss is
  **never** in `UNIT_STATE_CASTING` for this one, so a trigger must not gate on that.
- **Store the impact at the cast; his current spell loses it**: his next generic cast replaces it in the slot while the
  missile still lands. 7 of 17 crashes had one in flight and hit 30 bots, the other 10 none. It is held for distance
  over speed plus 500 ms, as landings trail by 92-203 ms; not `Spell::GetDelayMoment`, which is filled in during the
  same cast the hook runs inside.

**The dodge is what costs the field, not the camp's shape**: 246 of 246 dodge moves left every field. It stays blind to
fields anyway, as a per-bot search for one scattered the camp before. **So the fix is the walk back** (the soak):

- **Travel is 20 yd at most**: past 25 it outgrows the local sweep and lets one group cross to the other's field. It
  stops a yard inside the edge, as walking further costs cast time.
- It is `MOVEMENT_FORCED`: at `MOVEMENT_COMBAT` the dodge's latched destination swallowed a quarter of soak moves.
  **Forced does not outrank forced**, so the dodge and the mark first drop any walk not heading to their own spot, the
  mark only while no crash is landing on it.
- **Everyone with a mana bar soaks, healers included**: the −75% healing is real, but nothing else restores a point, and
  without it every healer is below 5% mana before three minutes. Hunters too, as the cost cut covers physical.
- **Ranged dps do not cast at all outside a field**: a cast at full price buys mana that cannot be made back. Buffs,
  defensives, heals and movement are not held, or the bot would stop dodging. Healers are exempt: a held heal lands
  inside the leech spikes that kill people. Gated on 63277, not the linked 65269, whose uptime falls short. The Searing
  Flames kick goes through `botAI->CastSpell`, so no multiplier here sees it.
- **Except on the Animus. User call**: Profound Darkness makes time the limit there, and held ranged died with 42-47%
  mana. It keys on the bot's target, so a bot still on Vezax behind the Barrier stays held.
- **Nobody treats a field as a hazard**: one covers most of the camp, so avoiding them would walk every healer out every
  10 s.

## Node ladder and guards

**No ties**, because a tie falls to vector insertion order. EMERGENCY band: the dodge leads as the only hazard with a
deadline, then the interrupt, then mark **break before carry**, as the bot holding the mark is never the one taking
damage, then the surge buttons. RAID band: hold-target sits under the animus switch on purpose (both fire on a bot off
the animus, and the animus is right), and bring-back above the soak, or the Animus's victim leads it into the camp.

- **Surge of Darkness**: only the bot he is hitting answers, with every tank cooldown it has ready, never Divine Shield
  and the like, which would shed him.
- **Returning `false` once parked is load-bearing**: class interrupts sit below `ACTION_RAID`, so a positioning action
  that returns `true` starves them, and Searing Flames is worth every kick.
- **One kick per cast**, GUID-ranked among bots both *capable and ready*, with cost, stance and range tested directly,
  as [`CanCastSpell` skips them](../../engine/action-selection.md#casting): a shaman at 0 mana held the duty and a
  landed cast killed 10. Stuns are left out: he is immune.
- **Life Tap is suppressed outright**, not above a mana threshold, as it returns nothing here: left alone both locks
  tapped every 1.25 s and were dead by 3:10.
- **The raid is kept off Saronite Vapors by two pieces**, since a suppressor alone leaves whatever a bot already holds:
  an off-tank held a vapor for 60-78% of every traced pull. The target guard zeroes the generic pickers and
  `DebuffOnAttacker`; hold-target puts everyone else on the boss. **That node is also the raid's only target source**
  ([action-selection](../../engine/action-selection.md#multiplier-semantics)): while it waited for a vapor already held,
  two pulls ended at 99% boss health.
- **Dps hold at 90% of the tank's threat, on Vezax as on the Animus** (`vezax threat multiplier`): no bot runs the
  `threat` strategy, and a field outruns any tank. It stands down on Vezax while the main tank isn't on his list, so a
  tank that never engages can't park the raid. Read off the threat list, never the `"threat"` value ([a `uint8`
  percentage that overflows](../../engine/pitfalls.md#detection-that-never-fires)).
- **Tricks of the Trade goes only to a tank**: the generic pick sent both rogues' opener to a fury warrior, who held
  Vezax ~30 s a pull.
- **`VezaxView::engaged` requires him in combat**, not just alive: the instance lookup answers from anywhere on the
  map, and the guard vetoed a whole Razorscale pull.

**Positioning is gated on the room, not just on presence**, since he is visible from outside his hall and bots
prepositioned through walls: within **45 yd of him** and 10 yd in height. **That must contain reach spell's 42.6 yd stop
and the widest strafed slot (44.5)**; wider puts a bot on a path through a wall. Measured from the anchor it broke the
camp when he settled 12.5 yd north.

- **Once inside, a bot keeps the gate for the fight** (`vezax.joined`; the height band still applies): once 13 bots
  ended shut out 45.6 yd from him, with no slot and no dodge, and the next three crashes killed 12.

`VezaxView::vezax` is the living boss from the instance object map, never `"find target"`, which loses him for a bot
switched to the Animus or a vapor. It has no range, so presence alone gates nothing.

## The trace

`tools/botobs/bosses/general_vezax.py --help` lists the views; its banner names declared probes the pull never wrote.

| `vezax.` key | Values |
|---|---|
| `slot`, `block` | 0-9 group L, 10-19 group R; `unslotted` found none |
| `formation` | `outside`; `noboss`: the instance lookup came back empty, every gate shut; `kept`: past 45 yd on the `joined` latch |
| `dodge` | the rule behind the destination: `strafe`, `pulled`, `mark`, `away`, `pulled away`, `search`, `late` (a strafe too slow), `none` |
| `target` | `vapor`: hard mode about to end |
| `floor`, `reach` | `edge` pulled back over 1 yd, `off` refused; `cross`: inside row 0's radius |
| `burst`, `join` | a cooldown's call, only for a ready one; how the raid's wait on the Animus ended (`lead` or `cap`) |

- **The in-flight missile is a `haz` circle**, since it has no world object until it lands. Take the destination from
  `spell->m_targets`, never `GetUniqueTargetInfo()`: 62660 has **no unit target at all**.
- A kicked Searing Flames leaves no damage row, so `--boss` counts casts that landed. The vapors themselves are never
  sampled.
- The camp is boss-relative, so the generic `--from`, `--band`, `--moves` and `--where` mislead: use the reader's
  `--band`. The generic `--idle` counts the cast hold as idle.
- **The reset fires on a wipe, not only a kill** (`OnFightEnd`): waiting for him to be gone carried slots across wipes,
  as he is alive at full after one.

## Hard mode — the reference implementation

Everything here is armed only by `Playerbots.UlduarVezaxHardMode`. With it off the Animus switch never fires, and a raid
that keeps the vapors alive anyway is held on an invulnerable Vezax. Nobody moves out of Profound Darkness: the only
answer is killing the Animus faster.

**Shadow Word: Death holds while the bot carries Profound Darkness**: at ~40 stacks its backlash hit 22k-health priests
for 12.8-21.9k.

**The late Surge of Darkness gets Vampiric Blood and the priests' externals; the 2-minute button stays on the first.
User call.** The Animus phase's second surge (+79 s) comes with healers at 0-35% mana. Saving Icebound Fortitude or
Shield Wall for it would leave the first bare, where a replay put a third under 25%. From the Animus summon to that
surge's end the class Pain Suppression and Guardian Spirit hold (they had gone to him 4 times, elsewhere 38), and each
priest casts its own on him once it is up. No main tank died in the 30 since (8 of 24 before).

**Only threat holds the Animus**, and it spawns on the main tank's anchor. From outside its melee range a new victim
needs 130% of the current one's threat, 110% inside. The whole raid switching at once left it 14% of its life on a tank.
What holds it:

- **Tanks, hunters and rogues switch at once; the rest wait** on Vezax until a tank has been its victim **6 s**, capped
  at 10 s after the summon so a dead tank never parks the raid. The redirecting classes can't wait on Vezax, where their
  hits would spend the redirect. A 2 s lead lost 2 of a warrior main tank's 10 pulls.
- **Redirects are saved, then aimed**: blocked from the fifth summon, then cast on the main tank in the Animus's first 6
  s, once the caster is on it, because the window opens on the next hit; a rogue only within Tricks' 20 yd, as
  [`CanCastSpell` passes an out of range cast](../../engine/action-selection.md#casting).
- **Dps hold at 90% of *its* tank's threat, not the main tank's**: both tanks switch at once, so an off-tank can land
  the first hit. Capped on the main tank's, a warlock passed the bear holding it. DoTs already on it tick past the cap
  (a shadow priest took it from a warrior at +15 s).
- **Its victim brings it back** (`vezax animus bring back`): the main tank stays on the anchor, since chasing drags
  Vezax off it, so whoever the Animus hits walks to within 3 yd of him. `vezax main tank anchor hold` keeps his reach,
  charges and Intervene off a loose one: a warrior ran 21-37 yd after it.
- **Melee stay inside his 17.1 yd crash limit** (`vezax animus melee spot`): `set behind` walked them to the Animus's
  far side, and one pull lost 7 to two crashes (57-60k at ~40 stacks). Lanes double up past five, which costs nothing
  inside the limit.

**Lust and Starfall wait for the Animus** (`vezax hard mode hold`), until its summon or the first vapor death.

- **Lust** then waits until a tank has held the Animus 5 s, a second before the raid joins: the burst gate wants a tank
  on the caster's own target, which a shaman still on Vezax has.
- **Starfall** picks random enemies within 30 yd, which no target guard sees. Held for the whole window, not only with a
  vapor in range: a star hit one 0.13 s after it spawned.

**Other dps burst cooldowns wait for the Animus unless back before it** (`vezax burst for the animus multiplier`; **user
call**; lust aside): left free, nearly all were down at the spawn; under the rule 18%.

- Before the summon a bot fires one only if it is back by the expected spawn plus 5 s, as no burst reached the Animus
  sooner. A potion, or 5 minutes or longer, always waits.
- **The spawn is the script's clock** (right to 0.6 s in 36 pulls), **the duration what the core would set now**,
  talents included: Arcane Power came back in 86 s against the DBC's 120.
- **From the summon it holds until the bot targets the Animus**, then the [tank
  wait](../../systems/consumables-and-burst.md#the-tank-wait) applies: lifting it at the summon would send every saved
  one into the Barrier.

**Damage stops at the stop line** (`vezax damage hold`), since a strong raid kills him before the sixth summon: while
hard mode is pending non-tanks stop at **10% (the user's number)**, tanks at 2% (threat doesn't decay, so they keep
him).

- It zeroes the damaging summons by name, as a multiplier sees them as buffs. **Pets are set passive *and* told to
  stop**: one sent in by command keeps attacking on passive alone. Their stances sit apart from the encounter state, so
  they come back after the Animus, a wipe or a resummon.
- Personal cooldowns and running DoTs go on: he fell at most 1.9 points past the line.

**Area damage has its own hold** (`vezax area hold`): while the Animus lives, for a non-tank not on it; while hard mode
is pending, for a bot with a live vapor within 15 yd of it or its target (one that landed in the melee died in 16 s).
Pets stay uncontrolled, so **a felguard's Cleave or an off-passive pet can still kill one**, and that silently ends hard
mode (`--vapors`).

## Known gaps

**At ilvl 226 the Animus is a DPS race won by seconds.** It spawns at 3:08 with 12,236,737 health (25-man) and Vezax at
14-27%, and by 76-80 s 37-40 stacks outrun four healers. At 153-165k/s it dies in 74-80 s, at 118-138k/s it is left at
7-27%. Vezax regains 5-10% from the Mark meanwhile.

**When he settles 10+ yd north of the anchor (a north settle), the Animus sits behind him from the camp**, and row 0 is
44-48 yd from the main tank, in reach 2-5% of the time. All five north settles lost the race before ranged slots crossed
the floor; healers still keep theirs.

**The burst hold costs damage on Vezax before the spawn**, so he enters the phase higher.

**Nothing moves the camp past the Surge of Darkness floor**, so a mark in a surge can land on a melee; only the break
and the escape walk answer it. **User call**: stepping the rows 4.4 yd out would take row 0 out of heal reach of the
main tank while he hits twice as hard.

**The late surge's externals can miss him.** Nothing walks a priest to the main tank (a median 31-45 yd off, against a
43 yd reach), and nothing keeps the mana for the cast.

**Outside the Animus phase a crash inside a mark still walks the marked bot's block along its arc.** It mostly costs
little; the 0:20 mark's is the bad one.

**65269 uptime trails 63277 on every bot**, 9-22% in the kill pull, though they are linked and should be identical.
65269 carries the −70% mana cost. Cause not yet found.

**A fire mage has no mana plan here**: 2.8× the arcane one's cost per cast, 0% at 1:06, and it still casts Mana Shield.
Class-side, not Vezax-side.

**A mana-using main tank runs dry**: a protection paladin hit 0% at 1:12 and lost threat, and as off-tank it adds
nothing to the Animus. The strategy doesn't treat it; test runs name a manaless main tank: a DK, else a warrior, else a
bear.

**A main tank death loses the pull.** Only threat moves Vezax, and the threat cap stands down with the main tank: he
walks down the list through ranged and melee. A soulstoned main tank comes back with no threat.

**Backstab and Shred go unused on the Animus**, since the melee spot blocks `set behind`.

**A human main tank steps out alone**: a crash aimed at a human melee past the limit still lands on whoever stands with
him, and the main tank does not dodge.

## Test runs

Scenario `uld-vezax` ([raid test runs](../../systems/raid-test-runs.md)): an aggro start with the Faceless Horrors and
Twilight packs despawned; the row names a manaless main tank ([why](#known-gaps)).

**Done** in hard mode only: `--vapors` shows `vezax.hardmode` reaching `animus`, never `lost`. Clean 10/9/10 at 25 on
`82c682723`, held after the upstream core merge (`891b80df7`). At 10 only under the earlier rule (one hard-mode kill
with at most 5 deaths per design): six kills, one with a death (`9f0c9a4c7`).

**Latest** at 25, with the tank's 6 s alone and the 10% line (`d7cf9fb65`): 52 of 55, all clean, median 5:08, the Animus
phase 74 s, no kill without the Animus. The build before killed 26 of 30: two losses were the short lead, two a DK main
tank dead at +48 and +62 s.

**Open:** [Known gaps](#known-gaps).

## What it costs

A bot reads the boss, its own role and whether the fight is on once a world tick, into `VezaxView` (dropped as its tick
starts).

- **Camp slots**: each `TakesSlot` walks the group for the main tank. Hoisting that walk needs proof that every
  member on the map answers `GetGroup()` with the bot's group: a battleground raider stays listed in his original group.
- **Saronite Animus**: its trigger pays the shared target list read on every hard-mode pass. The core does not track the
  Animus, so no instance lookup can stand in, and reading only once `animusSummoned` is set would ignore one the summon
  hook missed.
