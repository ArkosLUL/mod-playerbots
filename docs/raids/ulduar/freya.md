# Freya

Code: stem `Freya` (`src/Ai/Raid/Uld/Freya/`, one file per job under `Jobs/`), constants `ULDUAR_FREYA_*` (written `…_X`
below), prefix `freya.`. Core: `boss_freya.cpp`. How a rule works is in its code; here is what it is for, what was tried
and what must not change. **User call** marks a choice only the user changes.

**The clock and the doses.** `Attuned to Nature` (62519) starts at 150 stacks of +8% healing received, so damage on
Freya is wasted until the adds strip it: a lasher **2**, a trio member **10**, the Ancient Conservator **25**. A wave
comes at 10 s and every **60 s** regardless of progress, at most 6, so an uncleared wave gets the next stacked on it;
clearing one early brings the next after 5 s, and after the sixth the aura drops regardless. Each block of three rolls
trio / Conservator / lashers: exactly two of each a pull. Eonar's Gift comes every 45 s, so one always overlaps a trio
kill.

**Health grows 20% per living Elder** (Growth of Nature 62716, adds too). 25-man with three up: Freya 8.70M, Conservator
4.93M, ten lashers 5.22M, the trio 5.08M, so ~85k raid DPS to clear it inside its 60 s.

**It is not the water; do not re-litigate the stream**: the floor is solid, and every measured detour was churn between
the spore node and a dodge.

**Targeting is direct, no raid icons**: the trio target changes several times a wave, which one group icon cannot carry.
A human's marks are not honoured here. Order: Eonar's Gift > Conservator (not in [the
burn](#the-burn-under-a-conservator-sixth)) > trio slot > lasher > Freya, the trio first once a member is under 30%. A
bot keeps its target unless something strictly higher is up, or add churn resets swing timers; **the trio slot is
exempt**, since stickiness freezes each bot's first pick. The pet is sent at the pick every tick, or one left on a dead
add never catches up.

**Eonar's Gift is a ranged job** (12 s to a 30-60% Freya heal), so melee never eat the travel both ways:

- **Melee fill it to five. User call**, only while fewer than 5 ranged DPS live (players counted): 10-man brings two,
  and 16 of 27 Gifts lived without melee.
- While a lasher pack is up only 5 ranged take it for its first 5 s: they clear it in time, and sending everyone emptied
  the pack in the two waves that wiped. **Known-open:** that head start counts from the first tick with both up,
  whatever the Gift's age.
- **Its takers spread no DoTs** (`freya gift dot hold`): Gifts living 12 s or more went from 27 of 191 to 2 of 58.
- **A Gift that lives is why a lasher wave outlives its 60 s**: it heals each lasher about 60%, each trio member about
  30%.
- **Known-open: a Gift far from the back line lives**, as the spore node or the back-line bail undoes each `reach spell`
  step. Against it: the camp's gather stands down for a bot on a Gift; taking one cuts a walk that ends farther from it;
  `freya reach gift` (**User call**) walks round low and submerged lashers, never through a pack. The camp still follows
  its anchor, so one bot's generic flee drags every later gather.

## The trio wave

Snaplasher (32916), Storm Lasher (32919) and Ancient Water Spirit (33202) each start their *own* 11 s revive timer on
death and come back unless all three are down when it expires. A revived member removes no further stacks, so a raid
that keeps missing the window makes no progress. Template health:

| Add | 10-man | 25-man |
|---|---|---|
| Snaplasher | 312 792 | 977 475 |
| Storm Lasher | 234 594 | 781 980 |
| Ancient Water Spirit | 188 748 | 524 300 |

**The split** (`GetFreyaTrioAssignment`) balances over *remaining* health every tick, each bot walking the same group
order, so it needs no shared state and corrects itself.

- `FreyaTrioSyncSuppress` is a backstop, not the mechanism: no damage under 10% while a sibling is above 15%, and that
  member's bots move to a sibling instead of idling.
- **Nothing is held once a member is down**: its timer is running, and holding back only lets the dead ones revive.
- With two of one add up the more damaged counts: the older wave ends first, and the split doesn't flip with the
  unstable scan order.

**Hardened Bark (62663; 25-man 64191, stack 64190) does not make the Snaplasher tankier.** Every **direct hit it takes**
adds a stack (cap 99), never a DoT tick or damage shield: **+10% damage done**, and −5% movement speed **in 10-man
only**. All drop 4 s after the last. **It is never a reason to stop damaging it**, loose or not: a strategy that
withheld raid damage from it is why the trio could never die together.

It is near the cap for most of every trio wave (99 at +15 s). Every 2.45 s it swings **57-120k** on a non-tank and
**18-52k** raw on the add tank, against ~40k health on a DK and ~55k on a bear: one swing kills the DK from full, two
the bear.

- Each add tank that held a trio wave to its end had Survival Instincts, Frenzied Regeneration, Vampiric Blood or
  Icebound Fortitude up; the dead had spent them earlier or not pressed them. Hence [the holds](#tanks).
- The second of two trio waves 60 s apart outlasts a bear's 3-minute buttons. **Accepted loss. User call**: holding
  damage off the Snaplasher for a later burn would break the sync.
- A lasher a Gift healed back beside the Snaplasher kills him with buttons up.

**A damage dealer at 80% of the add tank's threat on the Snaplasher moves to a sibling until under 60%**
(`ShedSnaplasherThreat`, not yet verified in a pull): the generic `threat` strategy is never added, so nothing else
stops an overtake. The tank gets 5 s alone on a fresh one. **Damage moves, none is withheld**: with no sibling to hit,
or no living add tank with threat on it, the pick stands. The main tank's stray threat is ignored, or it would keep the
raid off a loose one.

**Storm Lasher needs nothing.** Generic interrupts stop Stormbolt (62938); Lightning Lash (62939), its bigger hitter, is
instant.

**The Ancient Water Spirit's Tidal Wave is the trio's one real cone**: 62936, **40 yd**, base 9,250-10,750 with a
knock-back, **3 s after** its charge 62935, which is the telegraph. It is narrow (about 20°), so stepping off the line
is cheap; re-read `spell_cone` before building on the angle.

## The Conservator wave: Grip and spores

**Conservator's Grip (62532) pacifies the whole raid** 6 s after the engage, at 50000 yd: it cannot be outranged and
lasts the wave. Pacify blocks melee swings and a tank's taunt as well as casts.

The only counter is Potent Pheromones (**64321** lands on players; 62541 is the spore's own aura), **6 yd** round a
Healthy Spore. The spore node sits under the hazard dodges: the shelter is worth holding, not worth dying for. The
Conservator drops spores every **2 s** (62566, corrected in the core), **20 yd** out, gone after 24 s. So **melee can
never be sheltered and in melee range at once unless the boss is brought to a spore**. They land front-left of its
facing: one that stands still piles up to a dozen on one spot.

- **Splitting the raid by compass quadrant was rejected on evidence, do not re-derive it**: the summons' targets are
  **caster-relative**, not world bearings.
- **The add tank parks the Conservator on a spore**, latched by GUID for its life, since re-deriving among fresh ones
  flips the destination mid-walk. **Melee target that same spore**, never their own nearest: there they gain the aura,
  get dragged back to the boss, and lose it again.
- **Ranged and healers take the nearest spore with room** (under 6 in it): nearest outright put 18 of 25 bots on the
  parked one. One under an Unstable Sun Beam comes after a clean one, but sheltered and burning beats pacified. One
  under or past a live Nature Bomb is out for everybody: six pacified seconds cost less.
- The Conservator is found by entry, not `find target`: a pacified bot that has not hit it yet is the one that needs a
  spore.
- **Trigger and action must both use `GetFreyaTargetSpore`**: derived twice, they picked different spores.
- **Never aim a bot at a creature's centre**: inside the model's collision it never arrives, the repeat move is refused,
  and the DPS chase walks it out of the aura (840 of 1865 spore moves in one pull).

## The burn under a Conservator sixth

**When the sixth wave is an Ancient Conservator, the raid burns Freya while it lives. User call**, tried and
[kept](#test-runs); any other sixth wave is cleared first. She can die at any stack count, and 25 stacks cost less in
healing than the Conservator's health costs in time.

It is on while a Conservator lives, no other add does, and the stacks are **under 45**: its own 25 plus the 20 a wave
still to come holds at least. **Not 25**, since an add that despawns keeps its dose on her. It ends with the
Conservator, not with the stacks. While on:

- **Everything goes on her** except the Gift, which stays first: burst and Bloodlust open, threat redirects go to her
  holder, and the add tank's buttons and externals are released, as no trio is left to save them for.
- **The raid shares one spore spot** (`freya.burnspore`), a place rather than a creature, since spores pile up there. It
  moves about 20 yd every 22 s, sooner when a bomb, a beam or her distance spoils it.
- **Each tank stands 5 yd past the spore, on the line from his boss through it**: a chasing boss stops 4-7 yd from a
  still tank, so both end at the spore, in cleave of each other, the tanks in cover.
- **Melee stand behind her inside the cover**, and three `freya burn …` guards hold the other positioners: `set
  behind`'s flank lies outside the cover, and it and the spore node undid each other.
- **While she stands over 12 yd off every spore, melee take the Conservator instead** (`freya.burnapart`): a player tank
  can hold her there all burn, and melee would be pacified each time they left the spore. Ranged stay on her.

## Spreading hazards: Nature's Fury, Sunbeam, Nature Bomb

**Standing in one ball doubles what scales with tightness.** A wipe at nearest-neighbour 0.6 yd took 1163k a minute
against 899k in a kill at 1.3, with 12.5 victims a beam against 4.5-5.0.

| Hazard | Detail |
|---|---|
| Nature's Fury 62589 / 63571 | 10 s mark the Conservator throws every 14 s at a random player in 100 yd: **five** pulses, 8 yd round the carrier. Not hard mode |
| Sunbeam 62623 / 62872 | **1.5 s** cast on a random threat-list target every 15-20 s, 8 yd at its feet when the cast **ends**. Not hard mode |
| Nature Bomb 64587 | 5 s after Attuned to Nature drops, then every **18 s**, at each of 7-10 players **within 70 yd** (3-4 in 10-man): 5850-6150 in **10 yd**, no difficulty entry (64650 is a separate spell). Marker GO **194902**; the bomb creature never reaches the npc lists. Blows **6 s** after it lands |

- **Nature's Fury: the carrier runs** to the nearest empty spore, else to open floor and the Grip: ten pacified seconds
  beat five volleys into the raid. Tanks never bail, as what they hold walks after them. It aims 11 yd clear, or combat
  movement undoes the step.
- **Sunbeam: the target cannot dodge its own beam**, only the bots round it. Ranged and healers step out; melee and
  tanks don't, as 13 of 16 beams were aimed at a ranged bot or its pet. A targeted pet cannot be moved.

**The bomb escape** goes to a spot clear of *every* bomb within 30 yd, since a volley drops one on each stacked melee
and `FleePosition` is no answer to it ([pitfalls](../../engine/pitfalls.md#movement-that-silently-no-ops)). A bomb hit
costs more than a few pacified seconds, so it outranks the spores.

- **It triggers at 11 yd, aims at 13, and is latched**
  ([oscillation](../../engine/raid-mechanics-lessons.md#movement-that-oscillates)): re-derived each tick it was a 1.9 yd
  hop that `reach melee` undid. **The 7 s latch must outlast the 6 s fuse**: at 3 s 51 victims walked back into a live
  blast.
- **Melee aim for a spot in Freya's reach**; arrived out of reach they hold, since `reach melee` would walk them back
  through the blast (not yet verified in a pull). **Ranged and healers never hold**: a held bot casts nothing, and some
  bomb is 10-14 yd away 34% of the time.
- **No walk crosses a live bomb** unless nothing else is left: 10 of 20 bomb deaths were melee the re-sweep walked back
  through.
- **The bomb's plant blocks every sweep for 5 s**: GO 194902 is solid until then, and the collision check casts at half
  the bot's height, so a short bot or one on a slope inside it gets no point. The escape then re-runs on the static
  floor. **Known-open:** the main tank's has no such fallback.
- **Its fallbacks are needed**: returning false left bots in a blast for the whole fuse.

**Every escape routes around all three hazards** (`GetFreyaEscapeHazards`: bombs, beams, low lashers): reading only its
own kind, 61% of beam destinations landed inside a bomb and 67-81% of melee beam dodges in a low lasher's blast. Each
falls back to its own hazard alone before giving up: somebody else's hazard beats your own. **Only lashers under 15%
count, tanks never pay it**, and a melee bot's spares the one chasing it. When nothing clears both, the bombs are
dropped before the lasher: a bomb is a fuse on a spot the bot can still walk off.

**The main tank answers a bomb by moving Freya**: the melee stack is on her, so her ring sat in a blast 34% of the bomb
phase and raid damage halved. Assist tank 0 is excluded, or he lifts the Conservator off its spore.

- **The drag clears Freya, not only the tank** (not yet verified in a pull): she stops 6-7 yd in front of him, so
  clearing him alone left her ring in the blast in 3 of 4 volleys. Failing that he clears himself, or, with only her
  ring covered, stays put.
- Among equal walks he takes the side away from the ranged camp. **That preference needs a leash**: she once finished
  100 yd east, down the slope. Past 20 yd from `…_TANK_ANCHOR` it flips to the anchor and `freya tank hold freya` walks
  her home, **under** the escape, which must still be able to leave the leash, and never while a live bomb lies near the
  anchor or the walk: that took him from 100% to 11%, and her next swing killed him.

**Known-open:** Nature Bomb, Unstable Energy and Sunbeam deaths (7, 5 and 3 over 30 pulls) are not root-caused; the lead
is the camp's walk back ending in a live beam.

## Tanks

The main tank gets Freya and the Storm Lasher; assist tank 0 works down a ladder: Snaplasher > Ancient Conservator >
highest-health non-suppressed trio member > a lasher next to it > Freya. Generic `TankAssistAction` is zeroed for
**every** tank all encounter: gated on "the ladder has something", it let the off-tank walk a pure lasher wave into the
raid stack.

- **The trio rung picks the highest health on purpose**: the split counts only DPS, so tank damage there helps
  convergence.
- **The add tank taunts the Snaplasher and Conservator only** (and [loose lashers](#detonating-lasher-waves)); taunting
  Freya would fight a human main tank whose raid roles are set differently.

**The add tank's cooldowns and the healers' externals wait for a stacked Snaplasher. User call**, since every add-tank
death came with them spent earlier or on someone else.

- `freya add tank defensive hold` blocks his class cooldowns while Freya is not on him, above 25% health, **or 50% while
  a lasher attacks him (User call)**: at 25% under a lasher pile bears died from 66-100% in 1.7-6 s with everything
  held.
- `freya add tank external hold` keeps Pain Suppression, Guardian Spirit and Hand of Sacrifice for the main tank (**User
  call**) while an add tank lives who is not holding her. Lay on Hands stays free.
- Both run only while Attuned to Nature is up and no [burn](#the-burn-under-a-conservator-sixth) is on.

From 25 stacks (about 4 s in) **his buttons and the externals hand over to each other** (`freya add tank defensive`,
`freya add tank external`): his button waits out a running external, and a healer casts one at any health (**User
call**) unless he is covered (`IsFreyaAddTankCovered`):

- by an external with 1.5 s or more left. The overlap is on purpose: a healer mid-cast cannot start the next, and a bear
  died bare 1.1 s after Pain Suppression ran out;
- by his own **damage cut** (Barkskin, Icebound Fortitude, Shield Wall, Divine Protection). **A health button (Survival
  Instincts, Frenzied Regeneration, Vampiric Blood, Last Stand) cuts no swing, so it takes an external on top**: held as
  cover, a bear died under Survival Instincts twice in one pull;
- by a ready button of his with nothing running, so his goes first; a human's unpressed ones count too. **Known-open:**
  so does one he cannot press yet, such as a risen bear's in caster form.

**At 10-man two healers run dry by 3:30-4:30** (six of six pulls; 25-man's four keep 25-60%), so the second trio wave's
add tank dies with an external still in hand, and a raid down to 5-7 reaches Berserk with Freya at 55%.

**Generic taunts must not cross the split.** A trio wave stands on Freya, so Challenging Roar or Shout takes her off the
main tank, and Hand of Reckoning's fallback Righteous Defense put the Snaplasher on him for 40% of a wave. `freya area
taunt hold` blocks both shouts all fight, `freya righteous defense hold` the other while the bot's target is on another
tank. Mocking Blow is a taunt too.

**A bot main tank holds the Storm Lasher** (not yet verified in a pull): unheld, its swings did 73-75k a wave to melee
DPS. He taunts it whenever it is off him but attacks it only in melee range, as walking to it would drag Freya. **Not
the Water Spirit**: Tidal Wave charges its holder and fires through the melee stack. No DPS threat shed yet: add one
(`FreyaShedsSnaplasherThreat`'s shape) only if `--threat 32919` shows DPS keep pulling it.

**A Snaplasher on a non-tank is kited while it is slower, else the raid kills it. User call** (verified at 10-man only).
`freya kite snaplasher` runs on the bot it chases, only while its live run speed is below the bot's own, **never a
per-size constant**.

- It runs **8.0 yd/s** against a player's 7.0. In 10-man its bark puts it under a bot from 3 stacks and stops it at 20
  of them. In 25-man only the core's slow under 30% health does, from about 22%, or a raid snare; above that it kills
  its victim and the next.
- **Known-open:** Nature's Fury bails and spore walks don't avoid it, and walked three victims into its ~10 yd reach.
- The main tank neither taunts nor attacks a loose one: holding it with Freya he lasted 6 s, then 20 s under Shield
  Wall.
- **It replaced a hold** that kept every hit off a loose one until its bark ran out: pets, chains and diseases kept the
  bark up for 3-26 s instead of 4, it killed a non-tank every 2.45 s meanwhile, and one begun at 13% let its siblings
  revive.

**Threat redirect** goes to assist tank 0 while the Snaplasher or Conservator is up, otherwise to Freya's holder. **The
hunter's three redirected shots go into what that tank holds**: shot into Freya they put the add tank on her table.
Nothing helps against lashers, whose table is wiped every 10 s.

## Detonating Lasher waves

A wave is **10**, for 2 stacks each: 261k health a stack with three Elders up, the **worst rate in the fight**. It is a
survival check, not a DPS race.

| Fact | Detail |
|---|---|
| Spawn | **within 15 yd of Freya**, passive and still for **5 s** |
| Every 10 s, one timer for the wave | each casts Flame Lash, wipes its threat and charges a uniformly random player within 80 yd; one that finds nobody despawns and counts as cleared |
| Speed | **8.0 yd/s** against a player's 7.0 |
| Flame Lash 62608 | 150% weapon damage, 13-17k; with lasher melee the bulk of the damage |
| Detonate 62598 / 62937 | on death, 15 yd (hits to 15.5), base 4162 / 6824, no falloff |

**No tank holds them past 10 s, and no threat redirect holds them at all** ([crowd
control](../../engine/raid-mechanics-lessons.md#crowd-control-and-threat-on-adds)).

- **The off-tank takes back loose lashers** (`TryFreyaLasherPickup`), once its ladder is past the big adds, never with a
  Righteous Defense or shout that would also take Freya.
- **No tank takes a lasher off a ghoul** (`freya lasher taunt reserve`): the class chain dragged ghoul-held ones into
  the melee stack and left both taunts on cooldown when two lashers killed a paladin.

**A stacked raid eats every blast whole, and that is the accepted trade**: 6.7-10.4 victims a blast, yet only 4.6-16.3%
of damage taken.

- **Spreading past the blast was tried and cost far more than it saved.** A 16 yd lattice cut Detonate to 1.9%, but
  melee DPS on the wave fell to 21.6k from 40-78k and the raid wiped. It zeroed `ReachTargetAction`, every bot's only
  way back into range.
- **Nothing intercepts a fresh pack, and that is still open**: melee cover 1.9 yd/s against its 8.0. **A camp's distance
  from the pack is an effect, not a cause**: the one clean wave spawned 4-5 yd from the melee. Walking the camp out to
  18 yd from every living lasher is a retreat from something faster than a player: one back line walked 256 yd to net
  19, at half its damage.
- **Walking the back line off a submerged pack was tried and dropped. User call.** It left the back line a median 28 yd
  from the Army's death knight, out of the ghouls' reach, and its lasher damage did not drop.

**Melee bail per lasher**: one under 15% sits there a median 2.6 s before it blows, enough to clear 15 yd. It clears
only the *low* ones, as clearing all ten is the lattice again, and **the gate is per lasher on purpose**: a pack gate
fired once in six pulls. Tanks never flee the blast.

- **Nothing walks a bailed melee bot back in**: `freya lasher blast reach guard` and `blast behind guard` hold a walk or
  charge that ends in a low lasher's blast (559 of 862 melee Detonate hits before). `reach melee` is held by name, as
  `Family::Reach` also holds a battle res's walk to its corpse.
- **A melee bot doesn't bail from a low lasher chasing it**: it follows, so nothing finishes it (one dragged two DKs 90
  yd off). Its victim kills it first, ahead of every other add, trio and Conservator included (**User call**), and eats
  one Detonate; bystanders bail as before.
- **The back line bails per bot**, each to its own nearest spot 18 yd from every low lasher, never off the healthy pack
  (not yet verified in a pull): one shared spot put 80-100% of the orders inside a blast. It sits under nova and trap,
  so a mage roots its chaser first. It can't clear a low lasher hitting a back-line bot, which runs with it; the ranged
  finish that one.

**Otherwise the back line gathers** on the lowest-GUID living ranged DPS bot, the same for every bot without shared
state and always on the mesh; not while a lasher is low nearby, as the walk crosses its blast. Tanks and melee are
excluded: a tank that left would take his boss along.

- Bots stop 6 yd short on their own bearing, or they stand 0.6 yd apart. **The ring cannot also clear an 8 yd splash**:
  twelve bots would need a 31 yd ball, which spreads the pack.
- No arrival latch: the tolerance stops the churn, and a latch would swallow the re-aim when the anchor moves.

**A tank under lashers with no healer in reach gets the nearest bot healer. User call** (`freya reach lasher tank`); the
done pulls ran with it, but no `--reach` reading has judged it. Before, 5 of a bear's 8 lasher-wave deaths had no healer
in range. He is held 5 s past the last lasher on the tank, whose taunts win the pile back after each reset.

**A pack the ghouls hold gets walked to. User call** (`freya reach held pack`; verified only where a pull tested it):
the camp drifted 30-43 yd off it, and Eonar's Gift healed it. A held pack chases nobody, so the blast worry behind the
reach cap does not apply; the walk still keeps 18 yd from every lasher. Healers keep gathering.

**Crowd control.** Order: melee bail → nova, trap, Army → camp, since a dead bot does no crowd control and the gather is
the lowest-value thing here.

- **The mage novas on self**, from 2 lashers: the class node gates on the current target within 10 yd and never fires
  for a ranged mage. No DR, no damage break: the full 8 s.
- **Every hunter traps at its own feet**, where the lasher that picked it is heading: Frost Trap is the only thing that
  makes one slower than the raid (4.0 yd/s). Explosive Trap is zeroed, as traps share a 30 s cooldown.
- **Army of the Dead, cast on time, is the wave**: the ghouls' taunt (15 yd round each) is the only thing that takes a
  lasher off a bot at all. With 7-10 of 10 held by +5.5 s, 0.3k and 15.7k of damage got through; not cast, 416k in 20 s
  and five dead. `freya summon army` is **deliberately neither named `army of the dead` nor a
  `CastArmyOfTheDeadAction`**: the base burst gate matches the name, the Ulduar burst window the class.
- **It is cast at the back line. User call** (`freya army walk`): ghouls spawn on the death knight, and within 22 yd of
  him they took 61 of 71 lashers that woke onto a back-line bot, farther 11 of 47. At the wake he casts where he stands.
- **One Army per lasher wave**: its cooldown outlasts the 1-5 min between them, so every DK holds while any, a human
  included, channels it or has a living ghoul. **A wave stays covered after its ghouls expire**: lashers and ghouls
  share the map's rising GUID counter, so the highest ghoul seen tells a covered lasher from a new wave.
- **Nothing of ours cuts or starves the channel**: `CanCastSpell` ignores runes, so rune spenders are zeroed for the DK
  whose turn it is, or Army lands 10 s late; the escapes stand down while he channels. **Known-open:** the reserve
  starts at the spawn, so a rune spent just before still delays it.

**Ranged focus** is the lasher with the most others within 8 yd: `AoeTrigger` counts attackers round the ***current
target***, not the bot, so aiming at the middle of a pile is what makes class AoE fire. One past `SpellDistance` gives
way to the nearest in reach, since walking to it walks into its blast. Under 20% with 3 up, AoE stops near the pack so
the blasts stagger; that held once in six pulls.

- **A low lasher hitting a player comes first** for ranged DPS: everyone is held outside it on the premise that it blows
  in seconds, but nothing aimed at it, and four a Gift healed back killed 10 healers and ranged. Ghoul-held ones are
  left to AoE. **Ahead of the Gift (User call)** goes only one hitting a ranged DPS or healer, and not while the trio is
  locked.
- **A lasher tail outranks the trio for ranged DPS. User call**: while the living ones sum under one lasher's maximum
  health, until a trio member drops under 30%. The next Gift heals what is left (three at 15% summed went to 130%).
- **Melee and tanks take only what is inside 12 yd and drop it past that**, or a lasher that retargets tows a bot across
  the room. A melee bot's own low chaser has no leash.

## Movement guards

**A pinned bot's move is a silent no-op** ([pitfalls](../../engine/pitfalls.md#a-bot-mid-cast-cannot-be-moved-at-all)).
Escapes clear a blocking cast before `MoveTo`, and every walk-only node returns false on `UNIT_STATE_NOT_MOVE`, or its
latch claims the tick for a walk that never starts: a bot rooted 102 ms into a bomb escape died on that latch at full
health. `freya break iron roots` wins only one tick, as `Attack` reports false once the bot swings at the root; falling
through is what leaves it its rotation.

- `freya avoid aoe hold` zeroes the generic `avoid aoe`, which outranks every Freya node and swaps a 15 yd escape for a
  5 yd hop.
- `freya nature bomb melee guard` blocks `set behind` near a bomb: Freya faces her tank, away from the bombs, so
  "behind" is toward them. `freya nature bomb reach guard` blocks a reach or charge into or past a live one.

## Hard mode

Hard mode = Elders left alive at the pull (Brightleaf 32915 / Stonebark 32914 / Ironbranch 32913). Per living Elder
Freya gains Iron Roots (62862), Unstable Sun Beam (62450), or Ground Tremor (**62437** 10-man / **62859** 25-man). **The
empowers are scheduled once at the pull and repeat even after the Elder dies**, so hard-mode reactions key off the
**hazard world object**, never off an Elder alive. Killing Elders later never costs the achievement.

**Ground Tremor is a raid-wide interrupt, not a knockback**: 7599 physical over 50000 yd plus a **10 s school lockout**
on whoever it cuts. A **2 s** cast every 25-35 s, which no timer predicts. Hunters are exempt, as Steady Shot is
prevented by pacify, not silence.

- The cast gate blocks a cast, **plus its duration for a channel**, that would not end first: by cast time alone 7 and
  14 channels a pull started in the window. `freya ground tremor hold cast` stops one in flight and must read
  `CURRENT_GENERIC_SPELL` **and** `CURRENT_CHANNELED_SPELL`: with one slot it never fired in 164 pushes.
- **Stopping first dodges the lockout outright**: the core applies it only if it finds a cast to cut.
- **Unlike Ignis, heals are gated too**: holding a Chain Heal under 2 s beats losing Nature for 10. Army is exempt, as
  ghouls already out outlive the cut.

**Iron Roots.** Root creatures 33088 / 33168 are selectable, so a trapped bot kills its own root. Breaking sits above
the Sun Beam dodge, because **a rooted bot cannot move**. **The trigger needs both difficulty ids of both roots, or it
never fires** ([difficulty ids](../../engine/pitfalls.md#detection-that-never-fires)): 62283 → 62930, 62861 → **62438**,
and a 25-man raid applies only the 25-man half. The break and the Sun Beam dodge also run between pulls near her, as the
Elders cast both before her pull.

**Freeing beats breaking** (`freya free rooted ally`; not yet verified in a pull): Blink and Hand of Freedom strip the
root and its DoT, and the root creature never reapplies it. Blink is castable while rooted and leaps along the facing,
so a mage rooted in a hazard first turns away from it. The break interrupts a DPS bot's cast at anything but the root
while it stands in a hazard (one finished a Fireball on Freya first); not healers, who keep it alive in there, nor an
Army channel.

**Unstable Sun Beam.** Three stationary stalkers (33170) a cast in 25-man, one in 10, at players' feet for ~10 s;
Brightleaf's own is 33050. They are not selectable, so they come from `"nearest npcs"`
([pitfalls](../../engine/pitfalls.md#things-the-bot-cannot-see)). Unstable Energy **62865** is **5 yd** (62451 and
62217: 4) and lands out to 7.3.

- The dodge fires inside **8 yd** and aims **11** clear, latched ([dodge
  clearance](../../engine/pitfalls.md#movement-that-silently-no-ops)): radius plus a yard gave a median 1.9 yd step,
  back inside the trigger.
- **A beam escape must not cost the tanks their healers.** At 12 / 15 yd many dodges fired where no pool reaches, two of
  three healers sat 52-56 yd off a bear add tank for his last 10 s, and 27 died. **Both beam escapes take the side
  toward Freya** (`GetFreyaBeamEscapeBias`), which only breaks ties inside one ring. The cost: a hit bot takes 1.8
  ticks, not 1.4.

## Per-tick scan

The lookups go through `FreyaScan`, a per-bot value, tick-scoped on purpose: a queued action can be
`Playerbots.ExpireActionTime` old when popped.

- `PossibleTargets()` sweeps **without LOS**: with it, adds behind Freya's tree trunks drop out and the trio split
  disagrees between bots on opposite sides.
- `Boss()` is the bot's threat list. **A bot risen from a soulstone is off hers until he threatens her**, so the add
  tank holds fall back on `GetFreyaBossByEntry` (a risen bear spent Survival Instincts at 43% without it), while
  `FreyaAlive`'s rules stay off for him meanwhile.
- `FreyaWaveState` is one grid pass the priority action, the tank action and the multipliers share, so they never
  disagree about what is up.

## Test runs

Scenario `uld-freya` ([raid test runs](../../systems/raid-test-runs.md)): an aggro start from (2362, -78, 425.8), south
of her patrol, the Elders alive 140-180 yd out. The Guardian Lasher patrol, the Forest Swarmers and the four Elder trash
packs are despawned, as a raid clears them on the way in (user). Both sizes bring two DPS death knights (one Army per
lasher wave), a mage and a hunter; healers 4 at 25, 3 at 10 (user). Add tank: blood DK on design A, bear on B and C.

**Done** with all three Elders alive at her engage: clean 10/9/10 at 25 on `6b408e72a`, and 4/5/5 of 5 after the
upstream core merge (`891b80df7`). The 10-man check ran once: a hard-mode kill with 0 deaths on each design
(`3ce456519`), not re-run since.

**[The burn](#the-burn-under-a-conservator-sixth) stays**, judged on pulls with a Conservator sixth only: from the sixth
spawn to the kill 124 s without it (8 deaths in 12 pulls), 98 s with it (`d7cf9fb65`: 5 in 10). That build killed 29 of
31; both wipes began with a lasher wave that outlived the next spawns.

**Open:** what lost the unclean pulls before the healer send: the bear add tank died under a lasher pile out of every
healer's reach, rose from his soulstone into the pile or the Snaplasher, and the next wave had no add tank; a lasher
wave outlived the next spawn; one wipe reached Berserk after two Gifts healed Freya alone.

## What a trace answers

`tools/botobs/bosses/freya.py --help` lists the views; beside them `--across <trace>...` gives the `--burn` figures over
many pulls by the sixth wave's kind.

| `freya.` key | Meaning |
|---|---|
| `kite` | the chased bot's "Snaplasher vs own" run speed in hundredths |
| `adddef`, `addext` | the button or external cast, else `covered` or `none`; a healer's note precedes a cast that can still fail |
| `giftcut` | a walk cut on taking a Gift |
| `stacks`, `burn`, `burnspore`, `burnapart` | Attuned to Nature; the burn on; its spore spot; she stands off every spore |
| `healreach` | the tank a healer was sent to, `0` on release |

- **A pull files under the first Elder alive at her engage**, `elder-stonebark` with all three (aliased to `freya`).
- `cfg.hardmode` has no Freya key, so the report's column reads `-`. The banner reads hard mode off the Elders' essence
  channels (62483-62485), else their empowers, and a kill's chest (25-man 62952 = three).
- **The chest also overrules the end record**: Freya never dies, her DONE is read one map update late, and a teardown in
  between files a kill as `reset` (3 of 30).
- Ghoul Taunt (43263) is on the untargeted-proc skip list, so no trace carries it: ghoul holds come off targets.

## What it costs

- **Ground Tremor** reads the instance's tracked Freya and sweeps the grid only while she casts. A second Freya, such as
  a GM spawn, breaks this.
- **DPS priority** reads `"find target" freya` last, only when no entry before it is alive; missing, she ranks where she
  would anyway, so no target swap changes.
