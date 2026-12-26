# Algalon

One AI for 10 and 25-man, no heroic. Difficulty-mapped: Big Bang `64443 → 64584`, Black Hole Explosion `64122 → 65108`,
Quantum Strike `64395 → 64592`, Cosmic Smash `62311 → 64596`, Arcane Barrage `64599 → 64607`. Phase Punch (64412) and
the phase auras are not, so the strategy is difficulty-agnostic apart from the Big Bang id pair and the star team size.

Every timer is offset by an intro that runs **26 s on a first pull and 8.5 s afterwards**, with him unselectable
throughout; `IN_PROGRESS` lands 14 s / 1.5 s after the engage, so his gate (`AlgalonGate`) is live while he is
`IN_PROGRESS` or, short of `DONE`, in combat. Nothing counts from combat start: the first Big Bang is predicted 90 s
after `UNIT_FLAG_NOT_SELECTABLE` drops and re-latched on every cast. The room is a **47 yd disc** around `(1632.668,
-302.7656)` with a floor at `z >= 410`; leaving it casts Ascend, so nothing may pull him or a tank past the edge. His
despawn timer is **300 min** in this fork (`ulduar.h`), started by the first engage.

| Mechanic | Ids and cadence | Handling |
|---|---|---|
| His melee | combat reach 9 (model 28641), so **11.83 yd** on a player; runs 15 yd/s | Nobody but the swap tanks inside it |
| Quantum Strike | 64395, every 3-4.5 s, 15.7-17.3 k / 34-36 k physical | Two tanks or nothing |
| Phase Punch | 64412, every 15.5 s, 45 s aura, 5th stack phases the tank 10 s (64417) | Swap at **4**, ~17 s before either tank is stuck unable to take him back |
| Collapsing Star | 32955, 117 k / 234 k, every 60 s, tops up to 4 alive | Timed to die under Big Bang, else the star team kills one at a time; each death is Black Hole Explosion on everyone unphased, 16.1-16.9 k / 20.5-21.5 k shadow |
| Black Hole / Worm Hole | 32953 / 34099, 6 yd field (62168 / 65250) pulsing every second, no target cap | Phases for 10 s plus the 62169 DoT (~17.5 k) |
| Cosmic Smash | markers 33104/33105, impact ~4.8 s later, 1 / 3 meteors, 41.4-43.6 k / 53.6-56.4 k fire | `< 6` yd full, `6-10` `dmg/dist*2`, `>= 10` `dmg/dist` |
| Living Constellation | 33052, 11 total, 3 activate every 50 s | Handler collects them, spends spare holes on them |
| Big Bang | 64443 / 64584, every 90.5 s, 8 s cast | 76-89 k / 107-113 k **physical** at 50 000 yd; pierces immunity, Divine Shield included |
| Phase 2 | at 20 % HP | Stars, constellations and holes despawn; 4 Worm Holes spawn on the fixed square |
| Unleashed Dark Matter | 34097, one per Worm Hole per 30 s, random target, never despawns | Handler collects them; 10 yd/s, so tanked, never kited |
| Ascend | 64487 at 6 min | Also the zero-target Big Bang path |

**His hits are retail, not inflated.** Upstream PR #26675 (`2026_07_18_04.sql`) raised `DamageModifier` 35→190 / 70→285,
so a 25-man main hand rolls 66.9-92.1 k before armor, off hand half, both every 1.0 s; 23 pulls measured 53-61 k per
swing before armor against Wrath Classic's ~66 k. Spells are stock Spell.dbc, and mod-dungeon-scale only adds ×1.2
health (41.8 M, retail by chance). Tank deaths are a healing problem.

## He resets the moment nobody unphased is left

`EnterEvadeMode` looks for an **alive player in his phase** within 120 yd, and `Creature::SelectVictim` evades once
every threat entry is phased. Either way he goes `FAIL`, despawns and is resummoned 2 s later under a new guid. A corpse
is no Big Bang target either. Every Big Bang therefore needs someone alive and unphased until the others return, and the
whole strategy is built around that.

**Nothing may depend on one bot's view of the room.** `"nearest npcs"` and `"find target"` are phase filtered: a bot
inside a hole sees neither Algalon nor the holes. So Algalon comes from `instance->GetCreature(ULD_BOSS_ALGALON)`, which
has no liveness filter (a dead one is rejected, or every gate stays open through loot), and stars, holes,
constellations, markers and Dark Matter from one room scan per instance every 250 ms, 70 yd round home (constellations
spawn up to 67 yd out), run with Algalon as the searcher so it sees the room's phase whoever ticks. Markers are dropped
5.5 s after they appear: the creatures live 10 s, the meteor lands at ~4.8. A star's death is found by guid: one dying
in the scan that refills the wave leaves the count unchanged. The fight-end reset (`OnFightEnd`) keys on the instance
too: it runs once that gate stops being live, a wipe or a kill.

## Big Bang: a shadow priest soaks

Every guide keeps one player out. The **soaker** is a bot whose Dispersion (47585, −90%, 6 s; 120 s cooldown, 75 s
glyphed) is back by the time it casts it, ≤ 5 s before the hit; a second one is the **backup** and stays out too. So
**both swap tanks hide** and keep their buttons for his swings: for the cast and 3 s after it he skips `UpdateVictim`,
can't move and swings at nobody, and a hiding holder stays his victim. The next hit's **disperser** is latched outside
the cast, the soak per cast; every role reads the latch, never the live cast, or in a cast's first 250 ms every bot runs
for a hole.

- **Dispersion is checked by spell id and cooldown**: `CanCastSpell` refuses during a channel, and a shadow priest is
  nearly always in Mind Flay.
- **A lost soaker is replaced mid cast**: by the backup, else the bot swap tank with ≤ 3 stacks, else any bot still out
  (a tank first, no healer, then the most health), whom the hit may kill but who is its target. With nobody left he cast
  Ascend on 21 alive at 24%.
- A swap tank or handler that can't be in its hole 1.5 s before the hit stays put (`noshelter`) and casts its physical
  button at ≤ 3 s.
- **64445 strips every phase a second after the hit**, Phase Punch's too, whatever the phase. It is physical: **Hand of
  Protection keeps it off**, and the hider stays in the void its full 10 s (7 dead of 46), so the class node is held to
  3 s after the cast.
- The hit leaves the soaker at ~20%: a healer's first cast back out goes on it under 60%.

**Without a disperser a tank soaks**: his victim at the cast's start, on a physical button at ≤ 3 s (never Anti-Magic
Shell, which does nothing here). A holder without a button back in time hands him to a partner that has one and ≤ 2
stacks, 15 s out; one at 3 stacks to a partner at ≤ 1, since the Phase Punch behind the cast lands on the soaker and a
5th stack leaves nobody unphased. Healers put one external and one global of shields and HoTs on it before hiding. **No
other swap or pickup goes in the cast.**

Humans get two raid warnings: at the cast's start who soaks, with 3 s left into the hole and stay. Inside for the whole
cast they are fed to the phase-16 Dark Matter; stepping out early lets the 10 s phase lapse before the hit.

**The hide.** Everyone else fights until the walk to its hole plus 2.5 s is all that is left (`wait`): hiding early buys
nothing, bar a star dying under it. The hole is the nearest one the kite has not claimed, latched per cast. The time to
the next hit is signed, so a cast running late reads as imminent, not a cycle away.

- The run breaks a cast pinning the feet, re-issues a walk stalled 500 ms ([a walk stopped short is never
  re-issued](../../engine/pitfalls.md#movement-that-silently-no-ops)) and holds its tick while walking, or a heal takes
  it. An `Exclusive` rule keeps every other mover off: from the run's second tick `MoveTo` answers Duplicate, so the run
  can't defend itself. Charge, Blink, Disengage and Killing Spree are blocked from the cast's start.
- A cast or channel longer than the bot's slack is held, and the tick breaks one already running once the slack is gone
  (`algalon.hidebreak`), since a bot thinks again only when its cast ends.
- **Ice Block, Cloak of Shadows and Anti-Magic Shell are held from 20 s before the cast, through it and while phased**:
  magic immunity strips 62168 or keeps it off, and two rogues who Cloaked inside were hit. The run cancels them.
- **Once phased, step 8 yd off the hole**: still inside when 64445 strips the phase means phased again for 10 s. The
  hole is invisible from inside, so the exit reads the cached position. Until 8 yd out only the exit runs
  (`AlgalonLeaveFieldMultiplier`): a Chain Heal or a mana gem stopped the walk and left 11 bots phased again.
- **Nitro Boosts** ready at the cast's start are latched, timed boosted and used on a run over 10 yd; a late run takes
  Aspect of the Cheetah or Sprint. The swap tanks have none. Food and drink are blocked while he is engaged.
- The exit, the hide run and a taunt drop a booking another action made: an equal priority waits it out.
- **A walk back to him in the void was built and backed out** (`d7cf9fb65`): 83-99% of the melee were in his reach 1 s
  after the phase against 6-11%, but Dark Matters killed 5 against 2, and it won no raid.

**Meteors in the cast.** Big Bang 2's three land ~4 s before the hit. A meteor only hits the unphased within ~10 yd as
it lands, so a hide walk is judged by where the bot is at each impact, not by its line. In turn: set off in time to be
phased 0.5 s before it; wait it out where it dodged, if its walk plus 1.5 s still fits, **unless a star dies in the cast
first** (two went off 0.6 s after the meteors on bots waiting, 12 dead); go round 12 yd off the impact; walk straight (9
died so through Big Bang 2's three).

**Threat survives the hide, and this is not a bug to re-audit.** Phase gates only *entering* combat, and phased entries
just go offline: he re-picks the top unphased one when the phase drops.

## Stars: under Big Bang, else paced

**Stars die under Big Bang** ("killing stars under"): Black Hole Explosion only hits its caster's phase, so one dying
while the raid hides hits the soaker alone, ~2 k in Dispersion. Explosions killed 42 of 77 before. The drain is exact:
Collapse (62018) takes 1% of maximum health a second on a clock from the spawn, so the scan knows the second a star dies
untouched. The window is **hit − 4 s to hit + 0.6 s**; a star's band is the health that dies on a tick in it. It can't
open sooner (tried: the stars die no later): the tanks hold him until the cast starts, Dispersion lasts 6 s, and a
second in the void costs everyone 1.3-1.9 k.

| Wave (T0 = intro end) | Spawn | Untouched death | Plan |
|---|---|---|---|
| 1 | 16.5 s, 4 | 116.5 | one shelter kill, 3 under Big Bang 1 (hit 98), ~18.5% extra each |
| 2 | 76.5 s, 1 | 176.5, before Big Bang 2's hit (188.5) | under Big Bang 1 (~78% in ~20 s), else paced, from wave 3's rise as `leftover` |
| 3 | 136.5 s, 3 while wave 2's lives (tops up to 4) | 236.5 | under Big Bang 2, ~48% each |
| 4 | 196.5 s, up to 4 | 296.5 | under Big Bang 3, ~17.5% each |

**Wave 3 must go under**: after Big Bang 2 there is room for one explosion, and two stars left cost 6.2 dead a pull
against 1.5 for one. So on 25-man two more ranged join the star team for it.

- **Plan**, outside the cast and only with a disperser latched (a tank soaker would take each explosion whole). A star
  joins if the team's measured speed (`algalon.bulkspeed`, the mean of the cycle's spans, never just the latest)
  finishes the work 5 s before the cast, smallest first. **A planned star stays planned**: re-planned each tick, all
  were dropped 6 s before the cast and killed 18. It is released for good (`algalon.underdrop`) only `early` (dying
  before hit − 5 s), `late` (the bulk has overrun the cast; the stars with most left go first) or `nosoak` (no disperser
  for 2 s).
- **Pair star** (`algalon.pairstar`), the swap tanks' own hole: with no hole within 35 yd of the tank slot, the star
  nearest it is kept out of the plan and due from 45 s before the cast, whatever the raid's health. Without it 16 of 90
  casts had no hole a tank could reach.
  - From wave 3's rise to Big Bang 2 any older star not under (`leftover`) is due the same way, never in `drainwait`, or
    it shuts the pair kill's only slot. It waits on `raidhp` only while a start 2 s later still finishes clear, and once
    opened is never dropped for a meteor (3 of 59 pulls, all wipes).
- **Shelter**: with no hole at all the pair star, else the star nearest the hold spot, is paced dead before the cast;
  `urgent` takes it.
- **Bulk** (`under`): the team takes an under-star to half a tick under its band's top and stays on it until done;
  re-picked each tick it only matched the drain. It starts once the work left plus 35 s reaches the cast, then stays
  latched.
- **A star near its line goes to one finisher** (2.5 ticks per team member above it), the team bot with the smallest
  hits; the others' casts on it are cut. A cut stops no shot in flight, and whole-team volleys put 9 of 35 stars under
  their band (22 dead). A finish starting or resuming inside Big Bang 2's last 15 s takes helpers, those 12-31 yd from
  the star first: 17 of 29 late solo finishes reached the cast above their band (57 dead), 1 of 121 earlier ones.
  - **No cap at what the finisher can do alone**: tried twice, 2 wipes. **No wands**: 0.2-0.3 %/s each, for a damage
    dealer off him.
  - The finisher casts no instant on its finish star: it can't be cut, and Kill Shot took two under their band (18
    dead).
  - **It stays on its star through a paced kill in Big Bang 2's last 15 s**, alone, **while the others get the paced star
    down before the cast without it** (else that star goes off in the cast instead). Otherwise the kill takes it along
    and it resumes after: 3 of 15 stars left so late reached the cast above their band, 0 of 41 others.
  - The line nets out `pendingHp`: shots in flight, Explosive Shot's later ticks and a channel's.
- **No DoT on any star**: they tick 12-24 s after the team moved on; 6 of 7 under-stars went `early` in a kill. A spell
  is judged on the target it casts at (`GetTarget()`), since an "on attacker" debuff picks its own.
- **No Drain Soul or Drain Life on an under-star**: the line counts all ticks left, fourfold under 25%, so it dropped the
  finish and cut the whole team (24 of 150 pulls, 54% killed against 83%).
- **With a star draining to death by hit + 0.6 s every hide margin gains 3 s**, capped at 4. Both a later hide and none
  were tried: more died to those stars (17 against 14 in 30 pulls). An under-star above its band adds nothing.
- Phased bots keep 8 yd off an under-star in its last 3 s: its hole lands under them at the strip.

**Paced**, the rest: a latched **star team** of 2 damage dealers (3 on 25-man), ranged first, kills them; the exclusions
keep every other bot on Algalon. A star's forecast death is its health over its **measured** loss (splash included),
never its health alone.

A kill's finish must be **clear**: not from 1 s before Big Bang to 3 s after the hit, not 4 s before to 5 s after a
meteor (10 s while anyone is under the explosion's line, `smashrecovery`), and 8 s from every other star's death.
Meteors are planned off the clock: the first 30.9 s after the intro, then every 25.5 s. In order, `urgent` overriding
all:

- nothing during the Big Bang cast;
- the kill under way continues while its finish stays 6 s clear, or while dropping it wouldn't help: a dropped star
  keeps losing up to 5 %/s for 4 s;
- not within 8 s of the last explosion. **A "finish stars under 15%" bypass put two 3.2 s apart and killed 12**;
- a **due** star (its own death not clear and ≤ 30 s off, or the serial deadline) is opened whatever the raid's health,
  soonest death first, bar the 16 s after a Big Bang hit, `smashrecovery` and `drainwait`. **When the soonest can't be
  touched, nothing lands near its death**: killing another instead put two explosions 0.2 s apart and killed 30. Never
  within 9 yd of a swap tank or the handler: a hole under the holder sets him loose;
- **`drainwait`**: a star whose own death is clear waits for it while anyone is under the line, for up to 9 s more
  healing;
- not while any living member, phased ones too, is below the explosion's top roll (16.9 k / 21.5 k). **A percentage gate
  can't work**: 80% of a 26 k clothie is below one explosion;
- the star soonest to die at least 7 yd from every member, 9 from the swap tanks and the handler, 16 from him: its hole
  lands where it dies.

**Splash breaks the pacing**: stars died chewed, 75% gone in 11 s with nobody sent. **The Aoe threat type covers almost
none of the spells.** `AlgalonSplashHoldMultiplier` holds Starfall, Blade Flurry, Sweeping Strikes, Bladestorm,
Explosive Trap and Fire Elemental Totem all of phase 1, the rest while a star is within 15 yd of the bot or in splash
reach of its target, ground AoE within 25. Revenge counts (Improved Revenge jumps), and so do a pet's area autocasts,
the Felguard's Cleave above all. **A bear's Maul and Mangle under Berserk are held with a star within 12 yd of the
bear**, not of its target: they chain from the caster (measured to 10.6 yd). Wandering Plague and humans' splash can't
be held.

- **The team works a far star from a spot of its own** (`starhold`, `star`): from its ring slot `reach spell` and the
  slot node take turns. The spot does not follow the star, or the team walks 14-57% of its time.
- **A star at 5% or less, or forecast dead within 4 s, is a hazard**: anyone unphased within 8 yd steps off it.
- The focus star gets the **star** icon for humans; skull would pull every bot's `attack rti target`. A player's skull
  wins over the exclusions.

## Holes are a resource

Holes exist only where a star died, and every constellation eats one. From 60 s before a Big Bang the kite keeps off the
**two** nearest the hold spot: with one kept, wave 3's constellations left the raid none (19 dead). `urgent` (no hole, a
cast ≤ 30 s away or running) puts every ranged DPS on the star team. A slot buried under a hole is stepped aside from
the slot itself.

**A bot phased outside a cast is alone with the void's Dark Matter, which kills a healer in ~3 s.** So no walk clips a
field: dodges and exits reject ground whose path passes within 7.5 yd of a hole, then 6.3 yd (`field`), and only then
cross one, since the void still beats a meteor. A slot walk goes round (`blocked`), phased bots too: the strip can land
mid-walk.

- **The generic movers know nothing of holes** (34 stray phases in four pulls): `AlgalonWalkGuardMultiplier` holds
  reach, set behind, rear flank and the charges when the stop point or the walk comes too near one. A held bot waits.
- So a held melee bot takes the **melee spot** (`melee`): a point 3 yd inside his reach, 8 yd clear of holes. Without it
  melee lost up to 526 s a pull, and Berserk ended those.
- **A far hole is approached before the cast** (`nearhole`): within 15 s of it a bot over 35 yd from its hole waits 30
  yd from it, 22 with a star under. Melee go only once their walk plus 3 s is all that is left. Not the swap tanks and
  the handler.

## Constellations: the handler collects them

They never melee and their Barrage is random, so who one chases matters only at Big Bang: **it follows its victim into a
hole and closes it on the raid**. Killing them costs 16-34% of his health against the enrage; guides agree nobody
damages them. The **handler**, a third tank or else the swap tank not holding Algalon, always a bot, taunts every loose
one. One over 7.5 yd above the floor, or whose script is not active, is left alone.

- **At Big Bang the handler hides alone or last** (`hold`), and so does any bot a constellation chases: it waits until
  every hider bound for that hole is in, or its walk plus 2 s is left. Going straight in closed 5 holes in one window
  (10 dead). From 10 s before the cast it only taunts (`gather`).
- **A hole of its own** (`algalon.ownhole`): in the cast each chased bot gets a hole no other hider is bound for, and
  everyone else's pick skips it. Two chased bots on one hole can't both go last.
- **A spare hole eats one only if it comes across the hole at the handler**, within ~6.5 yd of the centre. Circling with
  them behind never got one eaten. They stand still for a 2 s cast every 5 s, all in sync, so the handler stages 11 yd
  out on their side (`stage`), waits for that cast (`wait`), crosses to 8 yd past the hole (`cross`) and parks. A held
  one goes to a spare hole before any loose one is taunted, or the taunt walks the handler off its stage every 8 s.
- Never kited: the raid's two holes with Big Bang due, and the only hole in the swap tanks' reach. A hole whose spots
  the floor check moves over 2 yd is refused for good.
- The walks run at combat priority, so the exit and the dodge win. A pickup or swap due on the handler lifts the kite.
- **Nothing it pulls crosses the raid's holes**: a constellation flies straight at its new victim. It taunts or damages
  one only along a line clearing them by 7.5 yd (`side`: walks to where the line does; `blocked`: leaves it), and moves
  when a held one's line to it does not (`line`, `clear`).
- **The swap tank not holding him is a second taunter** (`algalon.offtaunt`) while the handler is a third tank, in the
  30 s before a Big Bang and while healers come first, only if its taunt is back before any swap.

## Phase 2

The Worm Holes are the Big Bang shelter. The handler taunts the loose Dark Matter hurting the most fragile victim first,
everyone else stays on Algalon, and AoE is free.

**Berserk** (47008, phase 1 + 360 s): Big Bang 4's cast at + 361.5 holds him until + 372.6, its hit kills the soaker
through Dispersion, then one raid member dies every 0.5-1.2 s; no tank button outlasts a swing. **Paladins in Divine
Shield hold him from there** (`AlgalonBerserk.cpp`): `ShouldBeSuppressed` exempts whoever is taunting, so he swings at
an immune paladin for as long as its taunt lasts: 3, 1.95, 1.27, 0.82 s, then none until 15 s after the last. So the
swap tanks' taunts are held from 18 s before.

- The turn (`algalon.berserkhold`) shields 2.25 s before he is free and taunts 0.25 s before, [without
  `CanCastSpell`](../../engine/pitfalls.md#a-bot-mid-cast-cannot-be-moved-at-all). No shield goes up while he is immune
  to taunts.
- **Phase Punch pierces Divine Shield**: a paladin he would reach waits it out. Out of his melee reach it is spent on
  nobody.
- **Kept for it:** Divine Shield all fight; Avenging Wrath from 30 s before (its marker bars the shield); from Berserk
  on whatever puts up Forbearance.
- A human paladin is called, never pressed.

## Cosmic Smash

The impact is the floor below the damage caster, which hangs 35 yd up. The dodge runs its own ring search, since
`FleePosition` clamps to `Playerbots.FleeDistance` (5 yd): **15 yd** from every marker (10 if nothing clears), 8 from
every hole, 44 inside the room, near the bot's slot or a hider's hole. Melee on him first try the nearest clear spot in
his reach (`reach`). **The first spot stays the goal** while the bot is threatened, the spot is clear, at most 24 yd off
and the way open; else, on a stalled walk or in a Big Bang's cast it searches anew: searched every tick it turned back
and forth until the impact (704 of 14,600 melee dodges, 47 of the 58 dead). An `OwnMovement` rule holds every generic
mover within 19 yd of a live marker, or `reach melee` walks them back before the impact; charges are blocked by the
target's place too, since he can stand on the impact.

## He is held at the edge

At the intro's end the core makes him attack a **random player** within 150 yd, and he does the same to the next on
threat whenever he loses his tank. Mid-room the stars drifted past the melee and got cleaved, so he is walked out to the
−Y edge, bearing −82°, between two star spawns:

- **Pickup**: both swap tanks wait 8 yd from his landing spot and the pickup tank taunts on the first selectable tick.
  It keeps that spot until a swap tank holds him, and 3 s more: on the walk out every swing lands on its back.
- **Hold**: the holder walks to the tank slot, 38 yd out. The other swap tank's slot is within 7.2 yd of him wherever he
  stops, so a swap never moves him.
- **A failed chase path makes him untouchable** and 5 s in he regenerates ([the cannot-reach
  flag](../../engine/raid-mechanics-lessons.md#range-and-reach)): twice in 63 pulls, two wipes. Once the flag has stood
  500 ms the holder steps 15.5 yd off him (`stepout`), past his chase range, so he chases again. A human holder is
  called.
- **Rings** round the hold spot at 19 yd (4 healers), 25 (6) and 31 (8), on the room side, alternating sides. **Slots
  are held, not re-derived**, so one death doesn't renumber everyone behind it. Every slot is 13.5 yd from the whole
  line of his drag and 8 from the four worm hole spots; all 36 points are navprobe-verified.
- **Melee** wait 15-17 yd from the hold spot until a swap tank holds him and stands on the tank slot, or 8 s have
  passed; not onto a loose boss unless 20 s pass.

The formation runs on presence, not combat, as the intro is the only free window to place the raid. A slot walk reaches
the slot (2 yd), then holds until drift passes 4: re-issuing on every yard restarts the spline, and a moving bot can't
cast. It yields while a marker is within 15 yd of the **slot**, not the bot: a bot that already dodged would walk back
under it.

**Rebirth walk** (`rebirth`): a ring druid with Rebirth ready and a corpse out of reach goes to it; from its slot it
never came in range. Rebirth can't be cast in moonkin form, and the class node's `caster form` leaves it only at 65%
mana or less, so the druid drops the form itself (`algalon rebirth form`).

## Tanks: the swap pair

The pair is **two bot tanks when the raid has them**, so a human tank is free; otherwise the main tank and first assist,
latched at engage. A member who dies is replaced by the next living tank, bots first. The tank not holding him taunts at
the holder's **4th** Phase Punch stack. A human partner never would, so the bot holder raid-warns them every 5 s, and
still taunts back at the human's 4th.

- **A tank druid never leaves bear form** while he is engaged: as the spare it healed until its mana was too low to
  shift back, and took him 9-15 s late.
- **Every swap tank or handler not holding him yields**: no damage on him, no white swings, no `attack rti target`.
  After a taunt both build threat at the same rate, so the one carrying the stacks would take him straight back.
- The pickup prefers a bot, then fewer stacks, but never a bot at 4 stacks over a human with fewer.
- **The class taunt nodes are blocked for everyone**: "lose aggro" taunts whenever someone else holds him, and an Arms
  warrior's snare chain ends in Mocking Blow, a taunt. A missed or cooling pickup taunt is followed by the class's
  second one.
- **A taunt moves him, not the taker's own target**, so every take ends in `Attack(him)`: a former handler kept its
  constellation and he hit its back, killing a holder in four of six pulls.
- The class "on main tank" redirects stay off all fight. For 20 s **after** the intro hunters and rogues redirect onto
  the swap tank he attacks, never before: cast in the intro, it pulled him off. The class Tricks node is blocked: out of
  the tank's 20 yd it tricks a melee, and that DK pulled him in 7 of 8 pulls.

## Healers: tank healers on the swap pair

Healers pick the lowest health %, and every explosion puts a clothie below a tank losing ~15 k/s. Main hand, off hand
and Quantum Strike can land inside 1.5 s, so only what is already on the tank or an instant saves it. The tick latches
**tank healers**, bots only (holy paladin, discipline priest, resto druid, resto shaman, holy priest): 2 on 25-man, 1 on
10-man, never more than all but one of the living healers. **Three living keep two**: at one, 26 of 28 pulls wiped. A
phased one stays latched, as Big Bang phases them all.

- A tank healer heals the holder, itself under 50%, then the partner. Under 50%, or the holder under 70%, its fastest
  spell goes ahead of the slot walk; the paladin's order is Holy Shock, Flash of Light only if instant, Holy Light. Else
  shields and HoTs first, under Judgement of Light on purpose. It never spends a tank cutter.
- Its party heals and any heal on others are zeroed, and the class Beacon, Sacred Shield, Earth Shield and Divine Hymn
  nodes blocked, since they would move those to the main tank.
- **Not `"focus heal targets"`**: it is a combat strategy saved to the DB, so a bot leaving mid-fight heals nobody
  afterwards, and it overwrites a human's setting.

**One healer times its heals to his swings, and every healer answers one that would kill**
([shared](../README.md#predictive-tank-healing-raidpredictivehealingh), `Jobs/AlgalonPredict.cpp`), never from Big
Bang's cast to 3 s after it. One, a tank healer: a second saved none more in the replay and took 14 casts a minute off
the raid instead of 6. **Both hands count.** The floor is 25%, for Quantum Strike, which shows on no timer. A healer
leaving a hazard counts for neither.

**Healers first before a star dies** (phase 1, `algalon.healerfirst`): while a star is forecast to die within 6 s each
bot healer heals the lowest healer under the explosion's line before anyone but a swap tank under 50%. An explosion was
the first healer death in 49 of 72 pulls. The others then heal the lowest member **under the line**, counting heals
already on their way, and never with Power Word: Shield, which lifts nobody over it.

## Cooldowns: the tanks first

From 60% one burst kills a tank in 1.3 s, and every tank death came 2-6 s after a star explosion or a meteor, with the
healers on the raid. The class nodes reach a tank late.

**One damage cutter at a time on the holder**, never from the cast's start until 3 s after it unless the holder soaked
it:

- `window`: from 1 s before a raid-wide hit to 5 s after it, while the holder is **under 80%** and no swap is due: at
  any health 10 of 35 went on healthy tanks and none were left after 2:20;
- `low`: under 60%; `loh`: under 25%, over a running cutter.

Cheapest first: the partner's Hand of Sacrifice, the holder's own button, other paladins' Hands, Pain Suppression,
Guardian Spirit. A cast claims 1 s, so nobody stacks a second. A human holder is
[called](../README.md#calls-to-human-tanks) on the same windows.

**Reserve** (`AlgalonCooldownReserveMultiplier`): Dispersion is held whenever casting it now leaves it cooling at the
next soak; with a disperser latched nothing else is. Without one the soak buttons are held **by their own cooldown, not
a window**: a 20 s hold saw every one spent on the way. Swap tanks then never cast Lay on Hands (Forbearance blocks
Divine Protection). A **lone holder** gets everything back outside the cast: dying first, it soaks nothing.

**Explosion cover**: with a star forecast to die within 3.5 s and **2 or more** unphased members under the top roll, one
cover per star. Covers spent on one or none left a star that caught 17 with nothing, so with fewer caught a paced star
gets one **only if another cover is back before the next Big Bang hit**. It needs one: the killer is mostly the
explosion plus an Arcane Barrage within 2 s, on bots over the top roll.

- Aura Mastery from the **shadow aura paladin**, which runs Shadow Resistance Aura while stars live. The aura alone adds
  nothing over Prayer of Shadow Protection; Aura Mastery takes it to 260 for 6 s. The role moves to a paladin whose Aura
  Mastery is ready.
- Else Divine Sacrifice from a paladin with Divine Guardian (by `HasTalent`: a passive talent is never in the spell
  map). **The tick removes 64205 at once**: left up it splits 30% of the party's damage onto the paladin, while the
  procced 70940 stays.
- Covers and personal buttons act only on a star still alive: 11 of 21 presses went on stars already dead.
- In the cast they count only those a star catches outside a field; a star draining past the strip catches the phased
  too, so its cover is timed from the void (8 such stars landed uncovered, 65 dead). The hide run presses both itself.
- The class Divine Sacrifice node is blocked while stars live and Aura Mastery all fight.

**Fire resistance.** Cosmic Smash is fire. `algalon.firetotem` is a bot shaman whose water totem another bot shaman also
drops; none without a duplicate, as Mana Spring is worth more. Frost Resistance Aura is blocked.

**Judgement of Light**: with no bot holy paladin alive and nobody else's Light on him, `algalon.lightjudge` judges it
while another judges Wisdom: 11% of the raid's healing.

**Rebuff** (`algalon rebuff`): a battle-rezzed bot lacks Kings, Fortitude and Mark, a fifth of its health, and 30 of 76
died again. One bot per buff casts the single-target one, a damage dealer before a healer, a tank healer last; never a
tank, the finisher or by leaving a form.

**Personal buttons** (after the cover, so a covered bot keeps its own): with a star dying within 1.5 s, a bot outside
the swap pair under the top roll casts the cheapest button that leaves it alive, once per star, else a healthstone or
potion ([a lockout no cooldown shows](../../engine/pitfalls.md#things-the-bot-cannot-see)), else its strongest.

- Anti-Magic Shell goes by id 48707: [the name misses](../../engine/pitfalls.md#names-fail-silently-at-runtime). Cloak
  of Shadows is a 90% resist, not a cut.
- Above 35% health the class nodes leave these buttons to this node: they spent Barkskin on a meteor, and two druids
  died to stars with it cooling.
- **It breaks a cast or channel to press**: a bot mid-cast thinks again only when it ends, and `CanCastSpell` refuses
  every button during a channel (16 of 42 deaths with a button ready).
- An Ice Block it pressed is broken once its star is dead: no heal lands through it. The class Deterrence node is held
  in phase 1: it fires after the hit, each press 5 s without attacks.

## Node order

A survival ranking: the Berserk hold (`ACTION_EMERGENCY + 10`), the Big Bang soak, external and hide lead (`+9` to
`+7`), the meteor dodge, the soaker prep, the exit. The soaker rescue sits below the exit, or a healer still inside the
field is phased again; the tank cutters (`+2`) are instants below all of those. The shadow aura sits above the party
heal bands, which would starve it. Position is last and yields once parked.

## Test runs

Scenario `uld-algalon` ([raid test runs](../../systems/raid-test-runs.md)): the antechamber console brings Brann and
then him; engaging him in the intro breaks it, so the start waits until he is attackable. The raid drops 21 yd north of
his landing spot. The pick needs a shadow priest (the soaker) and, at 25, a third tank (the handler). Four healers, no
fifth (user). Only 25-man ran.

**Done** (the user, 2026-11-30: "good enough") on `b59b5c059`: 17/16/14 kills of 20 per roster design. After the
upstream merge 4/2/3 of 5; on `9aed8c1b4` 9/6/8 of 10; on `0a1cfda74` 10/7/9; on `0cbe79887` 9/7/10; on `f7be4cbe4` 6/6/7,
on a loaded server; on `94dc0dac7` 9/7/6.

**Two tanks and 19 damage dealers** (tried on `60f627b19`): 7/2/5 of 10, out. Phase 2 comes 25 s sooner, but 76 tank
deaths before Berserk against 15 to 39 lose the raid. The third tank stays.

**Kill time**, reopened by the user (2026-12-23): a kill takes a median 5:52, and each phase 1 Big Bang costs 9-10 s of
the raid's damage (`--bangcost`). The void walk and the later hide were tried for it and are out.

**What still wipes it**: damage dealers dead to paced stars, meteors and Barrage and not brought back, so phase 2 starts
past ~307 s and Berserk comes first; Big Bang 2's cast (an under-star going off just before its window, one sent
`early`, the near hole eaten); tank bursts with a healer dead.

**Open leads:**

- Big Bang 2 is overbooked: the leftover, the pair star and two under-stars need ~60 s of the five members' 44.
- The no-clear fallback opens a `deadline` kill the keep test drops the next tick (few dead).
- A star within 7 yd of a hunter finisher stops its shots.
- Kill time, small and not agreed: release the staged melee once a swap tank has held him ~4 s (~2 s a kill; a loose
  boss among them is the risk), and clear meteors by 11 yd instead of 15 unless a star is about to go off (up to ~4 s).
- Core: `ChaseMovementGenerator` keeps the cannot-reach flag with its target back in reach, which is why the step-out
  exists.

**Tried and dropped:** a second wave-3 leftover inside the gap (it lands 8-11 s after the first); a longer meteor
blackout (it moves every due and serial deadline); capping the finisher hand-off at what the finisher alone does;
opening the under window later than hit − 4; dropping every hide walk on a role change (eight melee phased early).

## The trace

Pulls file under `algalon-the-observer`, aliased to `algalon`. `tools/botobs/bosses/algalon.py` reads all of it:
`--verdict` is the entry point, `--deaths` the second, `--turns` counts dodges and finishes that start over, `--upkeep`
the uncovered explosions, the rezzed bots and the bear's cleaves (both with `--window`), `--help` lists the views.

- **Raid-wide:** `algalon.` `phase` (0 idle, 1 intro, 2 phase 1, 3 phase 2, 4 won), `bigbang` (the cast's ordinal while
  latched), `soaker`, `backup`, `disperser`, `shadowaura`, `firetotem`, `lightjudge`, `berserkhold`, `unreach`,
  `urgent`, `holes`, `focusstar`, `finishstar`, `finisher`, `pairstar`, `healerfirst`, `handler`, `tankhealslots`.
- **Per guid:** `slot`, `shelter`, `kitehole`, `ownhole`, `starteam` (urgent recruits aren't recorded), `finishhelp`,
  `swappair`, `tankhealer`.
- **Per bot:** `tankheal`, `healerheal`, `hide` (`none`/`wait`/`run`/`in`/`exit`/`soak`/`backup`/`hold`/`noshelter`),
  `kite`, `spot`, `hazard`, `dodge` (on change only; `cross` means only a path over a hole was clear), `defensive`,
  `tankrole`.
- **On the tracker bot:** `starwindow` (the gate that held a kill, or what opened it), and `starplan` on each change:
  every star's guid counter, health and forecast death, then the blackouts, in seconds from now (`2136 28% 3s, 2133 85%
  83s u | smash 2..11 | under 66..69`; `u` under, `s` shelter, `p` pair star).
- **Events:** `holelost`, `stardeath` (`under`/`early`/`late`, else `killed`, `drained`, `chewed`), `soakkit`,
  `tankdef`, `cover`, `underdrop`, `bulkspeed`, `petsplash`, `offtaunt`, `personal`, `personalbreak`, `unblock`,
  `nitro`, `speed`, `hidebreak`, `handover`, `pull`, `call`, `berserktaunt`, `rebirthform`, `ahead`, `spike`, `rebuff`
  (spell id, guid counter); each meteor is a `haz` circle (62311 / 64596, the impact point).

What the rows do not say outright:

- **Phased is an aura, never a place.** Who a Big Bang could hit comes from the 62168 / 65250 spans, who it did from its
  `dmg` rows.
- `shelter` and `ownhole` clear without a row when a Big Bang starts. A kill under way keeps the `starwindow` label it
  opened with.
- 33105 is the meteor, 33104 stands ~2 yd off it, and two of one wave can land a yard apart. The sweep keeps the 40
  units nearest its anchor and drops some markers on 25-man.
- Last Stand's cast 12975 is a dummy whose aura is 12976. An explosion counts as covered by 70940 or Aura Mastery, never 64205.
- `personal` and `cover` name no star. Whoever he one-shots dies between two snapshots, so his victim is the target
  column plus his own swings.

## What it costs

No trigger, multiplier or rule sweeps the map: `ScanRoom` runs once per instance per 250 ms and every helper reads its
cached lists. Only that tick and the setters in `AlgalonState.cpp` write the state, and `FindState` returns none
once the tick is over 1 s old. What is dear is sight raycasts, `CanCastSpell` and the dodge's collision checks, so their
order is deliberate:

- **Tank-cut election** (`GetAlgalonTankCut`): cooldown and the Big Bang reserve are tested **before** range, sight and
  the cast check, or a cooling spell is refused every tick after paying for all three.
- **Tank-heal pick**: health before sight. **Dodge and exit**: the fallback searches of one `Execute` share one
  `HazardSweepCache`.
- `AlgalonYieldsBoss` reads the latched pair and handler, never the bot's role, as the damage guard asks it for every
  action. `IsAlgalonHandler` compares guids; `GetAlgalonHandler` walks the group, so keep it out of rule predicates.

**Would change behaviour, do not re-propose:**

- `state->engaged` / `state->phase` for the live `AlgalonEngaged`: 250 ms stale at the pull and a wipe.
- A per-ms memo of `AlgalonHideSlackMs` or the hide role across the multipliers: an action that returned false may
  already have used Nitro Boosts or latched a shelter.
- One slot anchor per dodge `Execute`: `RawSlot` reads the clock.
- Sharing the tank-cut election between bots or moving it into the tick: claims change between askers.
- Id-based aura tests for the name-based `PlayerbotAI::HasAura`: the name covers every rank and same-named procs.

**Identical but not worth the code:** a trigger-pass memo of the tank-heal pick or the handler's constellation; the
allocation churn in `ScanRoom`; per-action name caches in the two multipliers; one `FindState` per entry point instead
of per helper (every call about another player keeps its own lookup).

## Not supported

**Single-tank raids.** The swap stays inert without a second tank rather than drafting one: a damage dealer taking
Quantum Strike dies in two swings, and a fake off-tank would hide the failure.

**Bloodlust stays on the pull.** Phase 1 is 80% of the health bar; guides are silent, traces decide.
