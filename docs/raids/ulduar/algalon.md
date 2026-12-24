# Algalon

One AI for 10 and 25-man, no heroic. Difficulty-mapped: Big Bang `64443 → 64584`, Black Hole Explosion
`64122 → 65108`, Quantum Strike `64395 → 64592`, Cosmic Smash `62311 → 64596`, Arcane Barrage
`64599 → 64607`. Phase Punch (64412) and the phase auras are not, so the strategy is difficulty-agnostic
apart from the Big Bang id pair and the star team size.

Every timer is offset by an intro that runs **26 s on a first pull and 8.5 s afterwards**, with him
unselectable throughout; `IN_PROGRESS` lands 14 s / 1.5 s after the engage, so his gate (`AlgalonGate`)
is live while he is `IN_PROGRESS` or, short of `DONE`, in combat. Nothing counts from combat start: the
first Big Bang is predicted 90 s after `UNIT_FLAG_NOT_SELECTABLE` drops and re-latched on every cast.
The room is a **47 yd disc** around `(1632.668, -302.7656)` with a floor at `z >= 410`; leaving it
casts Ascend, so nothing may pull him or a tank past the edge. His despawn timer is **300 min** in this
fork (`ulduar.h`), started by the first engage.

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

**His hits are retail, not inflated.** Upstream PR #26675 (`2026_07_18_04.sql`) raised `DamageModifier`
35→190 / 70→285, so a 25-man main hand rolls 66.9-92.1 k before armor, off hand half, both every 1.0 s;
23 pulls measured 53-61 k per swing before armor against Wrath Classic's ~66 k. Spells are stock Spell.dbc,
and mod-dungeon-scale only adds ×1.2 health (41.8 M, retail by chance). Tank deaths are a healing problem.

## He resets the moment nobody unphased is left

`EnterEvadeMode` looks for an **alive player in his phase** within 120 yd, and `Creature::SelectVictim`
evades once every threat entry is phased. Either way he goes `FAIL`, despawns and is resummoned 2 s later
under a new guid. A corpse is no Big Bang target either. Every Big Bang therefore needs someone alive
and unphased until the others return, and the whole strategy is built around that.

**Nothing may depend on one bot's view of the room.** `"nearest npcs"` and `"find target"` are phase
filtered: a bot inside a hole sees neither Algalon nor the holes. So Algalon comes from
`instance->GetCreature(ULD_BOSS_ALGALON)`, which has no liveness filter (a dead one is rejected, or every
gate stays open through loot), and stars, holes, constellations, markers and Dark Matter from one room scan
per instance every 250 ms, 70 yd round home (constellations spawn up to 67 yd out), run with Algalon as the
searcher so it sees the room's phase whoever ticks. Markers are dropped 5.5 s after they
appear: the creatures live 10 s, the meteor lands at ~4.8. A star's death is found by guid: one dying in the
scan that refills the wave leaves the count unchanged. The fight-end reset (`OnFightEnd`) keys on the
instance too: it runs once that gate stops being live, a wipe or a kill.

## Big Bang: a shadow priest soaks

Every guide keeps one player out. The **soaker** is a bot whose Dispersion (47585, −90%, 6 s; 120 s
cooldown, 75 s glyphed against the 90.5 s cycle) is back by the time it casts it, ≤ 5 s before the hit; a
second one is the **backup** and stays out too. Inside it a priest took ~6 k of the hit, so **both swap tanks
hide** with the raid and keep their buttons for his swings. For the cast and 3 s after it he skips
`UpdateVictim`, can't move, and holds Quantum Strike and Phase Punch (`boss_algalon_the_observer`'s
`UpdateAI` under `PHASE_MASK_NO_UPDATE`; `EVENT_BIG_BANG` delays `GROUP_COMBAT` 11 s): a hiding holder
stays his victim and nobody is swung at. Outside the cast the tick latches the next hit's **disperser**; that
latch picks between this and the tank soak below. The soak is latched per cast too, and every role reads that
latch, never the live cast: in the tick's first 250 ms of a cast nobody is the soaker yet, and every bot would
run for a hole.

Dispersion is checked by spell id and cooldown: `CanCastSpell` refuses during a channel, and a shadow priest
is nearly always in Mind Flay. The button follows what the bot can cast, not its slot. The disperser skips the
far-hole approach; no external or prep goes on it. Mid cast a dead or phased priest soaker is replaced by the
backup (re-elected every tick, so a priest whose Dispersion comes back mid cast still joins), already out, so
no tank stops mid run; else by the bot swap tank with ≤ 3 stacks, whose run into a hole is stopped (its forced
booking would carry it into the field while its walk back waits, and he may turn to it by threat, so no taunt
action runs to stop it); else the bot still out (a tank first, no healer, then the most health), whom the hit may
kill but who is its target: with both swap tanks in, a soaker killed by a star 2.6 s into the cast left nobody, and
he cast Ascend on 21 alive at 24%. A swap tank or
handler that can't be in its hole 1.5 s before the hit (one field pulse and slack) stays put (`noshelter`) and
casts its physical button at ≤ 3 s.

Big Bang's second effect applies **64445, which strips every phase a second after the hit**, Phase
Punch's included; it ignores phase, so it reaches everyone. It is physical: Hand of Protection up at the hit keeps
it off, and one landing before its tick removes it, so the hider stays phased its full 10 s under the 62169 DoT
(~15 k; window 77: 46 hiders in 70 pulls, 7 dead). The class `hand of protection on party` is held while the
immunity hold below runs and until 3 s after the cast ("algalon phase strip hold"). The soaker is alone for about
a second, and the hit leaves it at ~20%. Back out of the field, a healer's first cast for 4 s after the hit goes on
the soaker while under 60%, instants first, Lay on Hands under 30% (Forbearance only blocks a self-cast).

**Without a disperser a tank soaks**: his victim at cast start (the pickup tank if that is no swap tank). It
casts `NextTankDefensive(..., physicalOnly)` at ≤ 3 s remaining, skipping Anti-Magic Shell: the hit plus his
next swings took a tank with none from full to 21-24%, and the swing 1.2-2.6 s later killed it while the
healers were still phased. Then:

- A human holder with no physical button for the hit (none back in time, none running past it) hands it to
  the bot partner if that has one and ≤ 2 stacks. The elected soaker taunts him off the other swap tank,
  Righteous Defense included. Mid cast the bot partner (≤ 3 stacks) replaces a lost soaker before the backup,
  since he stays on a tank once the raid is back. No other swap or pickup goes in the cast: it would leave
  the soaker hiding and the wrong tank out, or a hider out of its hole.
- Before hiding, a disc or holy priest puts Pain Suppression or Guardian Spirit on it (with ≥ 4 s of the cast
  left, so it still reaches a hole after the GCD), a paladin Hand of Sacrifice, and healers spend one global
  on it (shield, renew, rejuvenation, lifebloom, riptide, earth shield, sacred shield): only what is already
  on it ticks in the second it is alone.
- A bot holder with no physical button back by the time the soak needs it (`ReadyTankDefensive`: cooldown,
  Forbearance for Divine Protection and the runes for Vampiric Blood run out in time; runic power isn't
  judged ahead) hands him to a bot partner that has one and ≤ 2 stacks, 15 s out. A holder at 3 stacks with
  the cast ≤ 15 s away hands over to a partner at ≤ 1: the Phase Punch behind the cast lands on the soaker,
  and a 5th stack leaves nobody unphased.
- The soak buttons are reserved (see "Cooldowns").

Humans get two raid warnings: at cast start, who soaks and that everyone else should stand by a hole (a human
holder handed the soak is named, or it stays out and takes him back: "Dragon, hide too: Bulwark takes it");
with 3 s left, everyone but the soaker into the hole and stay in it. Inside for the whole cast they are fed to
the phase-16 Dark Matter, and stepping out early lets the 10 s phase lapse before the hit.

Everyone else keeps fighting until the walk to its hole plus 2.5 s is all that is left of the cast (`wait`).
Its hole is the nearest one not claimed by the kite, latched per cast by its run so a closer new hole can't
turn it round mid run; the run ends 4.5 yd from its centre. The wait, the run and the far-hole approach all read that hole:
timed off a nearer kite hole, 13 bots left 2.4-4.7 s before the hit for one 35-52 yd away and died on the way.
The phase only has to cover the hit, so hiding early buys nothing, bar a star dying under it (Stars). The time to the next hit is signed, so a cast running late reads as
imminent, not a cycle away; before the intro ends nothing is predicted and nothing is held for it.

The run breaks a cast pinning the feet, re-issues a walk stalled 500 ms ([a walk stopped short is never
re-issued](../../engine/pitfalls.md#movement-that-silently-no-ops)) and holds its tick while walking, or a heal
takes it and its cast pins the feet. An `Exclusive` rule keeps every other mover off the hider: from the run's
second tick `MoveTo` answers Duplicate, so the run can't defend itself. From the cast start until it is
phased, a `Block` stops Charge, Blink, Disengage and Killing Spree: on `wait` 8 yd from their hole, two bots
charged to him and died short of it. **Once phased, step 8 yd off the hole**: still inside when 64445 strips
the phase means phased again within a second for 10 s, and the hole is invisible from inside, so the exit
reads the cached position. Phased bots are left out of the `Exclusive` because phase-16 Dark Matter (33089, 8
static spawns on the star points) attacks them in the void. Until 8 yd out only the exit runs
(`AlgalonLeaveFieldMultiplier`; an `Exclusive` holds movement alone): a Chain Heal started on phasing, and a
mana gem while those still stopped a walk, left 11 bots phased again.

**Phased melee don't walk back to him in the void.** `dps assist` picks its Dark Matters, so melee stand a median
20-29 yd from him at the strip, 6-11% in his reach 1 s later. A walk to 3 yd inside that reach (`algalon.spot`
`void`, `d7cf9fb65`) made it 83-99%, but Dark Matters killed 5 in the casts of 30 pulls (2 without it) and it won
no raid: 21 kills against 23.

**Meteors in the cast.** 25-man drops three at once, and Big Bang 2's markers show ~1 s before the cast and land
~4 s before the hit (25.5 s clock, 90.5 s cast cycle). A meteor only hits the unphased within ~10 yd as it lands,
so a hide walk is judged by where the bot is at each impact (at run speed, phased a pulse after reaching its
hole, the impact up to 0.3 s late), not by its whole line. When one would land within 10 yd of it, the hider in turn:
- sets off in time to be phased 0.5 s before the impact, if it still can (not one going last);
- else waits where it dodged until the impact, then runs, while that leaves its walk plus 1.5 s before the hit
  (a meteor within 6 yd always killed), and before a star dying in the cast (Stars) unless the other way is no
  better (round gets in no sooner; with no way round, straight isn't phased before that star or has a meteor land
  on its walk): two under-stars went off 0.6 s after Big Bang 2's meteors on bots waiting them out or going
  round, and no cover or button outlasts two (12 dead). One going last ignores the star. Not once on its way
  round: the spot it would stop on was never checked;
- else goes round via a point 12 yd off the impact;
- else walks straight. Straight through Big Bang 2's three, 9 died.

The exit, the hide run (over a meteor dodge under way only when none lands within 10 yd of it) and a taunt drop a
movement booking another action made, since an equal priority waits it out. So does the dodge of a hider off `run`
(`wait`, `hold`, `noshelter`) whose run walk would take it within 10 yd of an impact: nothing else stops that walk
(window 70: 6 bots carried into Big Bang 2's meteors, 3 dead). One phasing it first goes on.

A bot only thinks again when its cast ends, so during the cast a cast or channel longer than its slack is held
(`AlgalonHideCastMultiplier`): a 1.9 s Shadow Bolt started just before the slack ran out made a warlock late.
One already running at the cast start can't be held, and the run's own break never fires before it ends, so
the tick breaks a bot hider's cast once its slack is gone (`algalon.hidebreak`): a quarter of phase 1 hiders
were mid-cast then (up to 2.25 s left), and those with 1 s or more left phased after hit − 4 three times as often.
The class nodes hold Ice Block, Cloak of Shadows and Anti-Magic Shell 20 s before the cast, through it and while
phased ("algalon phase immunity hold"; Divine Shield [all fight](#phase-2)): magic immunity strips 62168 (arcane) or
keeps it off, and two rogues who Cloaked inside were hit. The hide run cancels them, so the explosion node may press
them up to the cast; Ice Block also pins the mage.

**Nitro Boosts** (boots enchant 3606, use 55004, +150% for 5 s, 3 min; `EncounterHelpers`): at 17.5 yd/s
they reach a far hole within the cast, so bots whose boots are ready at the cast start are latched, time their
walk boosted (never under the 10 yd walk unboosted), use them on a run over 10 yd (a refused use retries next
tick; the latch drops once they can't fire) and skip the far-hole approach. The swap tanks have none. Without boots, or once they can't fire, a run already late (cast
left under the walk plus 1.5 s) takes a hunter's Aspect of the Cheetah or a rogue's Sprint: a hole closed in the
cast sent two hunters 50 yd to the last one, in 0.2 s before the hit, after the field's last pulse.

Food and drink are blocked while he is engaged: eating stops the bot thinking, and a shaman back from
Reincarnation at 22% ate through Big Bang.

**Threat survives the hide, and this is not a bug to re-audit.** `CombatManager::CanBeginCombat` gates only
*entering* combat on `InSamePhase`, and `ThreatManager` only marks phased entries offline: he re-picks
the top unphased entry when the phase drops.

## Stars: under Big Bang, else paced

**Stars die under Big Bang** ("killing stars under"): Black Hole Explosion only hits its caster's phase, so one
dying while the raid hides hits the soaker alone, ~2 k in Dispersion. Across three pulls explosions killed 42 of
77, each lost 8-13 to one dying after the first cast, and with 4 healers the raid never refilled between them.
The drain is exact: Collapse (62018) deals `CountPctFromMaxHealth(1)` a second on a clock from the spawn, so the
scan reads health, that tick and the time to the next (`GetPeriodicTimer`) and knows the second it dies
untouched. The window is hit − 4 s to hit + 0.6 s (64445 strips the phase a second after the hit), re-anchored
on the real cast and kept until 1.2 s after the hit; a star's band is the health (lo, hi] that dies on a tick in
it. It can't open sooner: the tanks hold him until the cast starts or he resets, the soaker's Dispersion (up
≤ 5.4 s before the hit) lasts 6 s, and each second in the void costs everyone 1.3-1.9 k of 62169.

| Wave (T0 = intro end) | Spawn | Untouched death | Plan |
|---|---|---|---|
| 1 | 16.5 s, 4 | 116.5 | one shelter kill, 3 under Big Bang 1 (hit 98), ~18.5% extra each |
| 2 | 76.5 s, 1 | 176.5, before Big Bang 2's hit (188.5) | under Big Bang 1 (~78% in ~20 s), else paced, from wave 3's rise as `leftover` |
| 3 | 136.5 s, 3 while wave 2's lives (tops up to 4) | 236.5 | under Big Bang 2, ~48% each |
| 4 | 196.5 s, up to 4 | 296.5 | under Big Bang 3, ~17.5% each |

**Wave 3 must go under.** Its untouched death lands 1.6 s after the meteor at 234.9, and after Big Bang 2 the
aftermath, the 209.4 meteor and its `smashrecovery` leave 219.4-230.9 clear: room for one explosion. One wave-3 star
left after Big Bang 2 cost 1.5 dead a pull, two cost 6.2 (25 pulls), whether the second was killed 11-14 s after the
first or drained onto the meteor. Two are left when the bulk lands only one: the plan takes as many as its measured
speed fits by cast − 5 s, two only from +2.9 %/s beyond the drain, and a planned second can still go `late` at
38-70%. So its speed decides it (three members: median +1.9 %/s; landing both took ~+3.1): on 25-man two more
ranged join the star team for it (below).

- **Plan**, per tick outside the cast, only with a disperser latched (a tank soaker would take each explosion
  whole), started afresh at each cast: a new star joins if its drain death isn't before the window and the
  team's work ends 5 s before the cast (at 6 %/s, or the measured speed when lower, less the drain, which moves
  the band: the bulk's own, from past each span's first casts, else a paced kill's; either's excess over the
  drain scaled by the team's size now over then), smallest first; the rest are paced. Within a cycle the bulk's
  speed is its latest span of 4 s or more; after the cast the next cycle starts on the mean of all its spans, each
  counted in the cycle it began in, or on the paced kills' after under 4 s of bulk (`algalon.bulkspeed`). The
  latest span alone, often the slowest with the finisher off it (+0.4 to +0.9 %/s beyond the drain), admitted
  none of wave 3 under Big Bang 2 in 3 of 30 pulls and one in a fourth (window 63), so no bulk ran to measure it
  again: uld3's three went off on the raid after the hit, 15 dead, a wipe. A span cut by the cast went to the new cycle and
  dropped the speed. **A planned star stays planned**:
  re-planned each tick, all were dropped 6 s before the cast, and three died together after the strip and killed
  18. It is released for good (`algalon.underdrop`) only `early`, dying before hit − 5 s (the stretch's reach);
  `late`, between cast −15 and −8 s once the bulk's work, the finish star's first, then smallest first, has
  overrun the cast for 1 s, so pacing kills it first: the stars with most left go, dying furthest past the hit.
  In the bulk's own order (latched, then most left) the overrun took stars at 19-29% with almost no work left
  before the big one causing it (window 62: 6 of 14 `late` releases); two drained into hit + 1.1 s on 16-21
  under the line, 20 dead, both wipes; or
  `nosoak`, no disperser for
  2 s (a shorter gap is a phase or a re-election).
- **Pair star** (`algalon.pairstar`), the swap tanks' own hole: with no hole outside the kite within 35 yd of
  the tank slot (`…_TANK_SHELTER_REACH`; a tank runs ~43 in the cast), the star nearest the slot within 35 yd,
  16 yd off the hold spot first, is latched while within 43 yd and kept out of the under plan. From 45 s before
  the cast it is due (`pair`), behind every star dying sooner: held only by the aftermath and `smashrecovery`,
  never the raid's health, and only clear of his ring, never as a fallback. Without it the nearest hole lay over
  43 yd from the slot in 16 of 90 casts (24 tank hits, 10 dead, window 57), each with a star within 35 yd of the
  slot in the 60 s before, mostly gone under, its hole too late. The core fills spawn slots from the alive count up
  (`CollapsingStarPos[i]`), so wave 2's lone star always rises at slot 3, 54 yd from the tank slot; only slots
  0 and 2 (24-25 yd) feed the pair, before Big Bang 2 wave 3's slot-2 star, 44 s before the cast. That one finds
  no slot: from full it takes 17-20 s (paced kills ran 4-6 %/s, five members as three) and lands on the meteor's
  blackout (cast − 25); after it, `smashrecovery` and wave 2's star, held in `drainwait` to drain at cast − 3
  (8 s each side), shut the rest. 25 of 39 missed the cast (67 pulls; 6.8 s each in
  `drainwait`, 0.8 s for the 14 killed), and 11 of 66 casts left no hole within 43 yd (17 tank hits, 3 dead;
  3.3 dead a pull after the hit against 1.2). So from wave 3's rise (a star first seen after Big Bang 1 ends) to
  Big Bang 2, any star seen before that end and not under (`leftover`: wave 2's, ~40%; `pair` if latched) is
  due like the pair star, or as `deadline` if also due serially, never in `drainwait`: dying well before the
  meteor at cast − 22, it leaves the pair kill cast − 11 .. − 3. With anyone under the explosion's line it waits
  (`raidhp`) while a start 2 s later still finishes clear: opened at the rise, 3.6 s after the cast − 47.6 meteor
  put 12-19 under, it went off at cast − 32.6 .. − 38.1 with 1-9 still under (falling ~1 a second), 12 dead
  within 5 s in 9 of 30 pulls (window 88). Opened, it is never dropped for a meteor: at that last slot its forecast
  (2 s start, 5.5 %/s) slid onto the blackout while the team turned, and dropped for its drain 0.5 s later it went
  off at cast − 3.7 .. − 12.8 in 3 of 59 pulls, all wipes (window 90; real kills took a median 5.6 s).
- **Shelter**: with no hole at all, the pair star, else the star nearest the hold spot, is paced dead before
  the cast; `urgent` takes it.
- Pacing and `urgent` ignore under-stars (`urgent` takes one only when nothing else is left).
- **Bulk** (`algalon.starwindow` `under`): with no paced kill, the team takes an under-star to half a tick under
  its band's top and stays on it until done (re-picked each tick, it moved every ~3 s and only matched the drain),
  the one with most left next; a bulk starts once the work left plus 35 s reaches the cast and then stays latched
  (gated each tick, a fast team flipped on and off it). What lands after the team leaves a star (median
  1.3-2.2%, p75 4-4.5%, up to 19%, 28 pulls) can overshoot its 4-5 tick band; one below it is released `early`
  (31 in 28 pulls, 55 dead). The whole team's last hits are the worst of it: the one crossing the line plus those
  already cast or flying (Shadow Bolt 2-6%, Arcane Blast 2-4.5%, hunter shots 1-3%) landed 4-7%, and 9 of 35
  under-stars reached the cast below their band (window 34, 22 dead). So with 2.5 ticks or less above its line per
  team member (5 for two, 7.5 for three, 12.5 for five), a star goes to one **finisher** (`algalon.finishstar`,
  `algalon.finisher`), the team bot with the smallest hits (hunter, priest, shaman, druid, warlock, mage, then the
  rest), and the others' casts on it are cut as they move to the next under-star. Cutting stops no shot already
  flying, and a volley can cross the hand-off inside one 250 ms tick: at 5 ticks for every team, 5 of window 46's
  6 `early` under-stars (6 pulls) came of it, the leavers' shots in flight landing 7.4-8.1% after a hand-off
  (Arcane Missiles, Lightning Bolt, Shadow Bolt) or three casts 13.4% with none; one drained into Big Bang 2's
  cast (4 dead), two became wave-4 deadline kills 16 s apart, the second on a drained raid (4 dead). The margin
  has no cap by what the finisher alone can do before the cast: one (the bulk's speed over the team's size, 3 s
  short of the cast) kept the five on Big Bang 2's last stars to the end, where their volleys took two under their
  band (a Kill Shot 7.7% 1.8 s before the cast; that star went off in it on 23) and one stalled above it (6 pulls,
  window 50), against one lone finish reaching the cast above its band in 6 (window 48, 6 dead). One finish
  at a time (a second star reaching its hand-off meanwhile stays the team's), only with two members able; a paced
  kill takes the finisher along, and the finish resumes after it. A hand-off inside Big Bang 2's last 15 s, or a
  finish resuming there, takes a second finisher (`algalon.finishhelp`, same guard) while a third member is able:
  five members hand over 12.5 ticks, ~18 s for a lone finisher at ~0.7 %/s beyond the drain, and 17 of 29 such
  finishes reached the cast above their band (57 dead after the hit; 2 of window 64's 4 had resumed), against 1 of
  121 started earlier (windows 62-64). In those 15 s, with no other star left to the bulk, any finish takes members,
  those 12-31 yd from the star first (the first finisher too), then the nearest, until the ones in reach cover what
  is left at 1 %/s each, 3 s of the time left aside; more than one spare drops off. Picked by their hits alone, one or
  none of the two stood in reach in 58 of 105 late finishes (windows 91-95), and 13 of those reached the cast above
  their band (68 dead; 12 with an idle member in reach), against 3 of the 47 with both. No
  wands: they took 0.2-0.3 %/s each, a damage dealer off him against the enrage, and a far star nobody could
  wand died after the strip and killed 5. At the
  line the tick interrupts any bot cast, channel or wand on the star, a paced kill's focus excepted, and on an
  under-star that isn't the focus at once (a paced kill took the team, or the cast began; a skull excepted): an
  Arcane Blast landing 1.1 s after a switch put 6.6% on one (`early`, 10 dead). An instant can't be cut, so the
  finisher casts none on its finish star (target guard; Auto Shot and cast-time spells go on, its finishes
  mostly end 15-50 s before the cast): its Kill Shot (8.2-8.5%) took two of Big Bang 2's under-stars under their band
  next to wave 2's `drainwait` death, 18 dead, both wipes, and Chimera Shot (2.9-3.8%) two more (window 59).
  The line and the work left net out `pendingHp`, which counts Explosive Shot's later ticks too (a periodic dummy
  casting 53352 each second, ~2.3% of a 25-man star, valued with the caster's bonuses; the second-largest share
  landing on under-stars after the team left). It counts a channel's ticks too: a team warlock's Drain Soul on a
  star under 25% zeroed its work left, the bulk dropped off it, the cut ended the channel, and the bulk came back,
  each cast, so the team stood idle 5 s before the cast.
- **No DoT on any star** (target guard): a non-channelled spell doing more by ticks than by its hit, at base values
  (Moonfire, Immolate, Flame Shock; Fireball, Pyroblast, Holy Fire are nukes). Allowed, they ticked 12-24 s after
  the team moved on, 16-24% beyond the drain and more than `pendingHp` counts (base ticks, no Haunt, Shadow
  Embrace, Earth and Moon or crits): 6 of 7 under-stars in a kill and all 5 in a wipe went `early` (3 of 7 died
  under with DoTs held), and a paced star's Insect Swarm and Moonfire killed it 3.6 s after its neighbour (6
  dead). The bulk ran +1.6 %/s beyond the drain with them, +1.9 without. `pendingHp` still counts humans' DoTs.
  A spell is judged on the target it casts at (`GetTarget()`): an "on attacker" debuff keeps the target name
  `current target` but picks an attacker, so judging the bot's current target let Corruption onto a star 6 times
  in 28 pulls (one ticked 5.2% off an under-star the team had left: `early`, 4 dead). Explosive Shot (2 s of
  ticks, a survival hunter's main shot) isn't held.
- **Hide**: with any star draining to death by the hit + 0.6 s (one released `nosoak` 7 s before
  Big Bang 2 went off in its cast on 12 bots, 6 dead), every margin (handler and tanks included) gains 3 s
  (`ULDUAR_ALGALON_UNDER_HIDE_EXTRA_MS`), stretched so all are in 1.5 s before the earliest such death, capped at
  4 s; the handler no longer waits on stragglers. The 3 s stay although the drain forecast holds (read 2.5 s into
  the cast, 6 of 197 such deaths came over 0.5 s early) and they keep the raid off him ~1.9 s longer each time:
  hiders are phased 0.6-1.3 s behind plan, and those stars killed 14 in 30 pulls with them, 17 with no lead
  (`d7cf9fb65`), 17 with 1.5 s (`f43c5bc90`). An under-star above its band goes off after the strip and adds
  nothing: counted, it put the raid under 62169 3 s longer, then caught it low (20 casts of 546, windows 90-92).
- Phased bots keep 8 yd off an under-star in its last 3 s (exit and leave trigger): its hole lands under them at
  the strip.

**Paced**, the rest:

A latched **star team** of 2 damage dealers (3 on 25-man), ranged first and melee only to fill a raid short on ranged,
kills them. On 25-man two more ranged join from wave 3's spawn (a star first seen after Big Bang 1 ends, while one
lives) to Big Bang 2's cast; the core three stay after. The target exclusions keep every other bot on Algalon, and
an `OwnTargeting` rule keeps `dps assist` from pulling the team back, since a star is no attacker until something
hits it. The team is cleared (`algalon.focusstar`) onto a star only when its death is **planned**. Splash near
him takes 1-2.4 %/s on top of the drain, so a star's forecast death is its health over its measured loss (the slope of a
4 s log, never under the drain; under 2 s of log reads as the drain alone), not its health. A kill lands at its health over 9-5.5 %/s (whole kills ran
6.2-7.8 %/s on 25-man) plus the team's walk (mean distance past 28 yd at 7 yd/s) and a 2 s start (every kill's first
2 s only matched the drain; none for a star already losing 3.5 %/s), or over its own slope once the team is on
it. Any other star is planned up to the speed the team last showed on its focus, scaled to the team's size like
the bulk's (capped at 12 %/s before scaling, `…_STAR_KILL_PEAK_PCT_PER_SEC`: a last 15% once went at 16 %/s, but
only for a second): one just dropped keeps dying that fast, and planned at 9 %/s it was opened again every other
tick.
A death is **clear** outside 1 s before Big Bang to
3 s after the hit and 4 s before to 5 s after a meteor impact (6-11 k on everyone, then the explosion: 3-4 died
each time one landed 0.9-1.3 s after), and 8 s from the last explosion and every other star's forecast death.
A kill opened (due or open) also must not finish 5-10 s after an impact still to land, or after a landed one
while anyone is under the explosion's line (`smashrecovery`, never the no-clear fallback); a kill under way and a
drain death keep the 5 s. Three meteors leave a median 15 of 25 under that line at +2 s, 9 at +6, 4 at +10 (45
impacts, 25 traces), and kills landing 5-8 s after one killed 31 in 27, against 15 in 29 at 8-12 s. An impact is
still to land for its marker's 5.5 s: the hit comes up to 0.41 s after the planned 4.8 s (203 waves), and a tick
in between reads the raid's health from before it.
Meteors are planned off the clock, not only their markers (4.8 s ahead): the first lands 30.9 s after the intro,
then every 25.5 s (`Repeat(25s + 500ms)`, ±0.15 s); a sighting resets the next one and the two after are
forecast too, and a forecast one that never shows moves on a cycle. The serial deadline sums blackouts merged,
or it counted one meteor six times (three impacts, two marker creatures each) and turned far stars due. In order, `urgent` overriding all:

- not during the Big Bang cast (the raid is running for holes);
- the kill under way continues while its finish stays 6 s clear, or while dropping it wouldn't help: dropped,
  a star keeps its own slope, capped at 5 %/s, for 4 s of casts in flight, channels and DoTs (22 % went in
  3.8 s), as one did into an impact and one 1.5 s into a cast, then drains; one barely hit only drains (one
  dropped at 9% lost 1.4 %/s and went off 0.4 s before three meteors, 4 dead). So a kill is dropped only if the
  star would die clear anywhere from that carry to the drain alone, or sooner than the kill lands; for a kill
  landing on another explosion or Big Bang, meteors in that span don't count, and a `leftover` landing only on a
  meteor isn't dropped (Pair star). Without the carry a kill under
  5 %/s never dropped: two landed 1.8 and 3.0 s from another star's drain death at Big Bang's cast, 10-11 dead
  each. Its log is kept: a flat 5 %/s made a star never hit look due, and the team was sent back to it 4 times
  in 2 s. A kill `urgent` took before a Big Bang hit drops if it would land in the **Aftermath** (below; one at
  6.6 s killed 6);
- not within 8 s of the last explosion. A "finish stars under 15 %" bypass put two explosions 3.2 s apart
  and killed 12;
- a **due** star is opened whatever the raid's health, bar Big Bang's aftermath, `smashrecovery`, `drainwait`
  and a `leftover`'s `raidhp`, soonest death first: its own death isn't clear and is
  ≤ 30 s off (a fresh wave forecasts four deaths together; the next rule paces those), or it dies no later
  than an i-th soonest within i × 16 s (a gap plus a kill each) plus the walk and any blackout before it. Never one within 9 yd
  of a swap tank or the handler (a hole under the holder sets him loose; it did twice), given a choice not
  within 16 yd of him, and only with a clear finish; a kill opened or taken again at a deadline keeps this
  looser position test from then on. When the soonest can't be touched, nothing lands near its death: killing another instead put two explosions 0.2 and 1.3 s apart and killed 30. With no due star
  clear, the one landing furthest from the rest is still taken if that beats their own deaths. **Aftermath**:
  no due kill, fallback included, lands within 16 s of a Big Bang hit while anyone is under the explosion's
  line (the void's DoT leaves most of the raid there that long; one at 9.2 s killed 12); a star draining into
  it isn't made due for that. **`drainwait`**: one whose own death is clear (blackouts, the last explosion,
  every other forecast death ± 8 s) waits while anyone is under the explosion's line, so it drains at the
  latest moment with up to 9 s more healing: wave 2's star, due serially, went as a kill at P1 + 167-175, 8-10 s
  after a meteor, with 5-11 under (23 dead in 10 pulls, window 56). A star due only as the pair star never
  waits on health, a `leftover` only while a start 2 s later still finishes clear (Pair star), and with no other
  star due the open kills below still run;
- not while any living raid member, phased ones too (back long before a kill lands; left out, the gate opened
  1.6 s after a hit with the raid drained, 7 dead), is below the explosion's top roll (16.9 k / 21.5 k), or
  below full health if their maximum is lower. A percentage gate can't work: 80 % of a 26 k clothie is
  below one 25-man explosion;
- the star soonest to die at least 7 yd from every raid member, since its hole lands where it dies and
  phases whoever is in the field, 9 yd from the swap tanks and the handler, and 16 yd from him (his melee
  ring), with a clear finish. The star the team is already on keeps it down to 5 yd from the raid, so a
  drift past the edge doesn't flip the team between stars.

A wave's four stars spawn and drain together; without the deadline the gates could hold until all four went
off in the same second. `urgent` takes the shelter star, else the lowest star anywhere.

**Splash breaks the pacing.** Stars died chewed, 75% gone in 11 s with nobody sent, two 1.4 s apart, from
Starfall, Blade Flurry, Death and Decay, Pestilence diseases, warrior cleaves, Divine Storm and Avenger's
Shield; the Aoe threat type covers almost none of them. `AlgalonSplashHoldMultiplier` holds Starfall, Blade
Flurry, Sweeping Strikes, Bladestorm, Explosive Trap (Trap Launcher's too) and Fire Elemental Totem all of
phase 1 (they hit whatever comes near, the trap for 30 s; one started before a wave spawns still runs when it lands; the trap and the
elemental's Fire Nova and Fire Shield took 8.6% off an under-star in the 20 s before Big Bang). While a star
lives, other splash (`MULTI_TARGET_ACTIONS`, HotR, Avenger's Shield, Revenge, Seed of
Corruption, Mind Sear, Corpse Explosion by name; `SpellSplashes` and the Aoe threat type on a spell that isn't
positive, which Fire Nova's own spell is) is held while a star is within 15 yd of the bot (glyphed
Pestilence; diseases landed on one 12.5 yd out) or within its target's combat reach plus 11, at least 15, of
its target (20 yd round him: Pestilence and HotR landed 19.5 yd from his centre), and ground AoE that sits
8-10 s while stars wander in (~1.7 yd/s) within 25 yd of where it lands: Consecration and Magma Totem round
the bot; Death and Decay, Blizzard, Flamestrike, Hurricane, Rain of Fire, Volley and Living Bomb (12 s fuse)
round its target. Revenge is single-target in the DBC, but Improved Revenge adds a melee chain jump (10 yd
from him plus the star's size): two of them took 3% off an under-star in the 6 s before Big Bang 1, and it
went off on the raid 1.5 s into the cast with a second star (11 dead). A bot's pet gets the same test round
itself and its victim, its area and chain autocasts (the Felguard's Cleave, Thunderstomp) switched off
meanwhile and back on once no star is near, outside phase 1, or at the fight-end reset (`algalon.petsplash`):
the Felguard's Cleave was the largest splash on idle under-stars. The star the bot is hitting doesn't count;
friendly spells are never held. Wandering Plague (a disease crit on him) can't be held. Humans' Consecration,
HotR and Death and Decay, and their pets, still chew them.

**The team works a far star from a spot of its own**: from its ring slot, `reach spell` walks half the gap and
the slot node walks it back, so a deadline star 35-68 yd out drained untouched. A ranged team member holds where
it stands while its focus star is 12-28 yd off (nearer blocks the kill's clearance), unphased, in the room and
13.5 yd clear of him (`starhold`); else, with the star over 28 yd from its slot, it stands 25 yd from the star
towards the slot (`star`), outside his reach. Stars wander up to 25 yd round their spawn at 2.5 yd/s: a spot that
followed the star kept the team walking 14-57% of its focus time, and a bot can't cast while it walks.

**A star at 5% or less, or forecast dead within 4 s, is a hazard** for the dodge: anyone unphased within 8 yd steps off it, since it dies
within seconds whoever is on it (`algalon.hazard`). As with a meteor, the generic movers are held within 12 yd
of it and a slot within 8 yd of it waits (`smash`).

The tracker marks the focus star with the **star** icon for humans; skull would pull every bot's
`attack rti target`. A skull a player puts on a star or add wins over the exclusions.

## Holes are a resource

Holes exist only where a star died (it wanders 25 yd from its spawn first, so anywhere in the room), and
every constellation eats one. From 60 s before a Big Bang through its cast the kite keeps off the two holes
nearest the hold spot (the raid's; a latched kite hole there is dropped): wave 3's constellations dive on
healers from 20 s before Big Bang 2 and close holes; with one kept from the kite they left the raid none
at the cast (19 dead). `urgent` (no hole, a cast ≤ 30 s away or running) puts every ranged DPS on the
star team. A slot buried under a hole is stepped aside from the slot itself, nearest ring first, up to
12 yd and 8 yd off a dying star: in Big Bang 2's cast a soaker stepped aside 3 yd from one at 0.03%, its
hole phased it 0.8 s before the hit, and with nobody left unphased he reset. A bot standing in one outside a
cast leaves it.

A bot phased outside a cast is alone in the void with the phase-16 Dark Matter, which kills a healer in
about 3 s. So no walk may clip a field: dodges and exits reject ground whose straight path passes within
7.5 yd of a hole, and a bot already beside one may not walk closer to it. Only a bot inside a field, or
phased, may cross the one it is in, no other. When every path is blocked the dodge and the exit first take
one kept 6.3 yd off every hole (`field`, just outside the 6 yd field), and only then one across a hole: the
void is still better than a meteor or staying phased. A slot walk with a hole in the way goes round it
via a point 9.5 yd off the hole that has a clear line on to the slot (`blocked`), skipping any that brings the
slot no closer, or the bot's own spot wins every later search and the walk stalls beside the hole; phased bots
too, all but the hole they leave: Big Bang's strip can land mid-walk, and a tank healer walking 5 yd past a hole was
phased again for 10 s while its tank died.

The generic movers know nothing of holes, and holes land beside him where melee stand: 34 stray phases in
four pulls came off `reach melee`, `set behind` and `reach spell`, and 4 in one pull off Charge and Intercept (3
dead). `AlgalonWalkGuardMultiplier` holds reach, reach-to-heal, set behind, rear flank and the charges (Charge,
Intercept, Feral Charge) when the stop point (melee range of the target, 28 yd for spells, both
set-behind spots, 108° either side of his facing at the bot's own distance from him) is within 7.5 yd of a hole or the walk passes within 6.3 yd of one; for a phased bot within
8 yd, the hole it left included, since reach walked melee back in before the strip. A held bot waits; holes
live until a constellation eats one or phase 2.

So a held melee bot on him, out of his reach (no tank, not phased), takes the **melee spot** (`algalon.spot`
`melee`), walked like a slot: of 16 points 3 yd inside his melee range, the nearest in the room and 8 yd clear
of holes, a straight walk first. Left waiting, melee lost up to 526 s a pull in phase 1 (three stood 30-38 yd
off him for 90 s past a hole 11 yd from him) and 351 s in phase 2 past a Worm Hole; phase 1 took 324-331 s in
pulls losing over 220 s, against 301-309 s in the kills, and Berserk ended them.

**A far hole is approached before the cast.** Within 15 s of it or during it, a bot whose hole is over
35 yd from its own spot (a melee bot's is him) waits 30 yd from that hole (`nearhole`; with a star under, over 22 yd and at 22, `…_UNDER_HOLE_REACH`, since from 28-34 yd the walk alone took up to 5 s), with the generic movers
held: three ranged 45-64 yd from the only hole couldn't make it in 8 s. Melee go only once their walk there
plus 3 s is all that is left before the cast: from 15 s out they walked 2-4 s, then idled off him ~11 s. With
that spot in his reach (healers ring him), the nearest point 30 yd round the hole that isn't. Swap tanks and
the handler are left out. A ranged star team member on an under-star (its focus or finish star) measures from
its team spot and waits at the point 22 yd round any shelter that keeps the star 12-28 yd off, nearest the
bot, else nearest that band: approaching its slot's hole, a finisher stood over 35 yd from its star 5-14 s
before the cast, and the star reached it above its band and went off 2-6 s after the hit (window 61: 3 of 9
such stars, 7 dead).

## Constellations: the handler collects them

They never melee and Arcane Barrage hits a random raid member, so a constellation costs damage only
while alive, and who it chases matters only at Big Bang: it follows its victim into a hole and closes it
on the raid. They are killable (260 k / 521 k) but 11 of them cost 16-34 % of Algalon's health against
the enrage, and guides agree nobody damages them. The **handler**, a third tank or else the swap tank
not holding Algalon, and always a bot, taunts every loose one onto itself. One counts only while its script
has it active: one spawned 53 yd out and 26 yd up never came below 16 yd, evaded home ~8.5 s after each wave
woke it, still selectable, and held the handler on `taunt` 80 s with the rest held and holes spare. More than
7.5 yd above the floor, where no hole takes one (2-23 s of descent after waking), it isn't kited, nor taunted
outside the gather: the field picks constellations in 2D, and `SpellHit`'s 5 yd height limit counts past both
combat reaches (1.5 default, the hole's 1.0), so ones diving 6.4-7.2 yd up have closed holes. At Big Bang it
**hides alone or last**,
since they follow it in and close the hole (65509, 6 yd) while those already inside stay phased: 62168 is
owned by each target, and a despawning caster strips only area and single-target auras. It takes its kite
hole, nobody else's, while that is reachable 1.5 s before the hit, else a hole of its own, else its shelter
(kite holes 58-60 yd off left two handlers out beside a hole 10-28 yd away, both dead, window 65), and waits
there (`hold`) until every
hider bound for that hole is in (bots by shelter, humans by the nearest hole, kite hole included), or until its
walk plus 2 s is left before the hit; with a star under, any but a tank above the explosion's top roll waits
only until its walk plus 2 s before the earliest under-star death (the hit, if later), and not at all when no
death is known or that would send it in before the hiders. Going straight in instead, chased healers and melee
closed 5 holes in window 65 on bots still bound for them (12 hit, 10 dead), and a handler closed the only hole
on the other tank. A tank
is caught out under its walk plus 1.5 s, and with the same threshold a 250 ms tick read that first. From 10 s
before the cast it only taunts (`gather`), keeping its kite hole unless that became one of the raid's: a constellation
keeps its victim 9.5 s from the cast start, and one chasing a healer closed a hole a ranged was walking to.
Any bot a constellation chases does the same, kite hole aside, and the count leaves chased bots out: one
chasing a healer took the nearest hole of 12 bots in the cast, and 8 died running to the last.

**A hole of its own** (`algalon.ownhole`): in the cast the tick gives each chased bot, nearest pair first, a
hole no other unphased hider is bound for (counted as `hold` counts, plus the handler with its reachable kite
hole and each chased bot still without one) that it reaches 1.5 s before the hit on a straight walk clearing
every other hole as a dodge must, and keeps it through the cast while the hole lasts. Everyone else's
nearest-shelter pick skips it like a kite hole, and so does their latched shelter, so its owner goes in at the
hiders' margin: two chased bots on one hole can't both go last, and the first in closes it on the other
(window 66: 19 such holes, 2 bots left out). Two chased bots bound for one hole both wait last there unless one
takes another, which leaves the first to the other: with chased bots' picks set aside, the nearest bot took the
swap tanks' only hole in reach and they went `noshelter` beside it (window 67: 9 times, 5 hit, 2 dead).

**A spare hole eats one, only if it comes across the hole at the handler.** It chases at 7 yd/s (run speed),
rests 3-3.5 yd off its victim, and is eaten within about 6.5 yd of the centre, never at 7.4-9.8 yd even after
20 s there. Parked 9 yd past the hole and circling it at 9.5 yd, the handler kept them trailing outside the
field; in a pursuit simulation circling with them behind never got one eaten. But Arcane Barrage is a 2 s cast
every 5 s, standing still, and a wave casts in sync: starting round at their cast, they cut across at 2.4-4.3 yd.
So, per handler (`algalon.kite`), with the walk going round any hole it would clip:

- `stage`: to 11 yd out on their side (from the centre of the held ones);
- `wait`: there until all of them cast, or any after 6 s;
- `cross`: round to 8 yd past the hole, just outside the 7.5 yd that phases a player (straight there when
  already past it from them);
- `parked`: waits; one resting beside it outside the field after 3 s means the pass missed, and it stages again.
  A walk still under way after 12 s starts over.

A spot clamped into the room (44 yd) must stay 7.8 yd from the hole, on its side, and 8 yd off every other
hole, else ±30°; a hole needs both spots. A stage or cross spot the floor check moves over 2 yd refuses its
hole to the kite for good: an off-floor cross spot came back on the handler, which stood still 4 × 12.6 s
on that hole, taunting nothing. A loose one is taunted from the far spot of the hole nearest it
(`behind`) when that is within 28 yd of it, the handler holding there while the taunt cools, so it comes straight
across; not while gathering or with no hole spare. Out of that reach no kite hole is held for it, or everyone
else's shelter pick would skip the hole. So the tick (250 ms) releases a non-handler's kite hole, and the
handler's while it has nothing to kite or walks `clear`, the gather aside. A held one goes to a spare hole
that fits before any loose one is taunted: taunting each time the class taunt came back walked the handler off its stage every 8 s, and with
healers and diseases peeling them it crossed 5 times in 305 s. Once held, the taunt's spot past the hole is
dropped: a stage walk kept on it found no way round and stood still until the next taunt (`stuck`, a walk refused
standing still). Never kited: the raid's two holes with Big Bang due, and the only
hole within 35 yd of the hold spot or of the tank slot, the swap tanks' reach. The walks run at combat priority, so the exit and
the meteor dodge always win over them: a straight forced walk crossed the field, and its booking refused both
the tank slot walk and the exit when the handler took him as Big Bang began. Its movement rule still passes
its taunts, the pickup and the swap: all are `AttackAction`s, and a swap it can't make phases the holder out.
A pickup or swap due on it lifts the rule, the kite and its constellation taunts, and the slot walk takes it
back to him: kiting 50-60 yd out, it never came back and the holder died at 4 stacks. Constellations are
excluded from everyone else's pickers.

**Nothing it pulls crosses the raid's holes.** A constellation flies straight at its new victim. Before Big
Bang 1 the raid's only hole closed in 5 of 12 pulls, mostly to one crossing it to the handler's taunt or Icy
Touch; `urgent`'s replacement died beside the handler's constellations and went too, and the third
explosion in 16 s killed 4 and 8 on a drained raid. So the raid's two holes with Big Bang due (the 60 s reserve), and `urgent`'s star
while it runs, are off the handler's lines: it taunts or damages a loose one only along a line clearing them
by 7.5 yd, else first walks to a spot 12-20 yd from it whose line clears them by 8-9.5 yd (`side`), 12 yd off
them, 8 yd off every hole, clear of meteors and out of his reach; with none (`blocked`) it leaves that one
alone. Holding any with no spare hole to kite into, or gathering, it walks 14 yd off them once within 12
(`clear`). Held ones fly straight at it too: one whose line to it passed 3-6 yd from a raid hole ate that
hole, 21 of 38 lost in window 67 and 7 of 28 in window 68 (Big Bang 1's only one in uld26, a wipe), with the
handler on `taunt`, `side`, `kept`, `gather` or a kite stage. So a low held one's line to it passing within
7.5 yd of them first sends it, ahead of any taunt or kite, to the nearest spot 14 yd off them clearing every
such line by 9.5 yd (`line`). A line leading one away from them never counts, so one already within 9.5 yd
(uld26's eater, at 9.1) is led straight off instead of leaving no spot. Every such line to a `side` spot
must clear them too, and so must a kite hole's stage and cross legs (for `behind`, the loose one's line to
the far spot).

**The swap tank not holding him is a second taunter** while the handler is a third tank: one diving on a
healer ate the raid's last near hole before a cast (20 dead). In the 30 s before each Big Bang, and while
[healers come first](#healers-tank-healers-on-the-swap-pair), it taunts
the nearest constellation on a healer within 28 yd (`algalon.offtaunt`), not the handler's target, and
only when its straight path in clears every hole by 7.5 yd. Its taunt must be back (8 s) before any
swap: the holder at 2 stacks or fewer and 70% or more, and with no disperser latched, nothing within 23 s
of the cast (the early swap's and handover's 15 s plus that cooldown). It never damages one; at the cast
it hides like any chased bot.

## Phase 2

The Worm Holes are the Big Bang shelter. Unleashed Dark Matter picks a random player; the handler
taunts the loose one hurting the most fragile victim first, everyone else is kept on Algalon, and AoE
is free with no stars left. With no bot handler, Dark Matter is left to whoever it chases.

**Berserk** (47008, P1 + 360 s): he kills a tank, Big Bang 4's cast at + 361.5 holds him until + 372.6, its hit
kills the soaker through Dispersion, then, after a swing at the victim he had at the cast, one raid member dies every
0.5-1.2 s (88-273 k on tanks, up to 1 M on the rest; no tank button outlasts a swing).

**Paladins in Divine Shield hold him from there**, or from Berserk with no cast running or due within 5 s
(`AlgalonBerserk.cpp`). `ShouldBeSuppressed` exempts whoever is taunting, so he swings at an immune paladin for as long
as its taunt lasts: 3, 1.95, 1.27, 0.82 s, then none, as diminishing returns reset 15 s after the last one ends. So the
swap tanks' taunts are held from 18 s before (`algalon.tankrole` `held`, and no human tank is called to taunt) while a
paladin, a human too, can hold.

- **Turn** (`algalon.berserkhold`): a bot paladin not taunting him, unphased, its shield up or castable, with Hand of
  Reckoning for him or Righteous Defense for his victim in reach; first one Phase Punch will miss, then one
  shielded, his victim, Hand of Reckoning, the nearest. It shields 2.25 s before he is free (the hit unphases it 1 s
  after, a global is 1.5 s), stands by for the last 1.5 s, the tick breaking its casts, and taunts 0.25 s before,
  [without `CanCastSpell`](../../engine/pitfalls.md#a-bot-mid-cast-cannot-be-moved-at-all). No shield goes up while he
  is immune to taunts.
- **Phase Punch pierces Divine Shield** (`NO_IMMUNITIES`, 52-96 k under Berserk) 15.5 s after the last one, 2.9-3.5 s
  after he moves: the first taunt ends before it. Out of his melee reach it is spent on nobody, so a paladin he would
  have reached waits from 0.75 s before to 0.3 s after it, one he is still running to doesn't.
- **Kept for it:** Divine Shield all fight (a `Block`, and no explosion button); Avenging Wrath from 30 s before (its
  marker bars the shield 30 s); from Berserk on what puts up Forbearance, Divine Protection and a self Lay on Hands, as
  a tank cutter or explosion button too. Of the paladins of 37 pulls (windows 91-92), 12 pressed Avenging Wrath and 8
  one of the other two in those times.
- **A human paladin** is never pressed; with no bot's turn to come he is called once (`algalon.call` `berserk`).

## Cosmic Smash

The meteor's damage caster hangs 35 yd up, so the impact is the floor below it. The dodge runs its own ring
search, since `FleePosition` clamps to `Playerbots.FleeDistance` (5 yd), inside the doubled band. It clears
**15 yd** from every marker (10 yd if nothing clears), 8 yd from every hole, stays 44 yd inside the room and
prefers ground near the bot's slot, or a hider's hole when the impact falls in a Big Bang cast, running or
starting first: a dodge 1 s before the cast took the melee 15 yd from theirs. Melee on him without either first
try the nearest clear spot 3 yd inside his melee reach (`reach`, two waves in three): unanchored, the sweep runs a
fixed compass way and kept melee out of his reach 14% of phase 1. It fires anywhere inside 15 yd, and an
`OwnMovement` rule holds every generic mover for bots within 19 yd of a live marker: melee started the
dodge within 0.3 s, then `reach melee` walked them back to 6-12 yd before the impact. Melee charges
(Charge, Intercept, Feral Charge) are blocked there too, and wherever the bot stands while its target is
within 15 yd plus that target's reach of a marker: he can stand on the impact, and a cat's Feral Charge
from its slot 27 yd out landed behind him, 1.9 yd from it.

## He is held at the edge

At the end of the intro the core makes him `AttackStart` a **random player** within 150 yd, and he does
the same to whoever is next on threat whenever he loses his tank. Anyone inside his reach is one swing
(25-67 k on cloth). Held mid-room he sat 20-24 yd from all four star spawns, so stars drifted past the melee
and got cleaved; he is walked out to the −Y edge, bearing −82° (the middle of the gap between the two spawns
there):

- **Pickup**: both swap tanks wait 8 yd from his landing spot, in his reach, and the pickup tank taunts on
  the first selectable tick. It keeps that spot until a swap tank holds him, so a missed taunt doesn't send
  it walking away from him while he is loose, and the pickup's holder (a pair tank holding him within 3 s of
  the intro) 3 s more: facing him it builds threat and blocks, while on the walk out every swing lands on its
  back.
- **Hold**: the holder walks to the tank slot, 38 yd out, and drags him there. A chase stops 1.5-12 yd short
  of its target (0.5 + his reach 9 + 1.5), so he stands 27-32 yd out, about the hold spot at 30. The other
  swap tank's slot is 4.1-7.2 yd from him anywhere in that range, so a swap taunt never moves him; with him
  held elsewhere (a human holder, the walk out) it stands 7 yd from him towards the tank slot.
- **A failed chase path makes him untouchable**: hits and taunts evade until he chases again or casts Big Bang, and
  5 s in he regenerates ([the cannot-reach flag](../../engine/raid-mechanics-lessons.md#range-and-reach)). Twice in
  window 95's 63 pulls (never in the 1051 before) he overran the holder's meteor dodge to 1.7 yd, and the flag stood
  with the holder back on its slot 3.7-5.9 yd off: 36.5% and 23.9% to 100%, two wipes with 2 and 6 dead; another dodge
  took it to 11.4 yd, he chased and hits landed again. So once the flag has stood 500 ms, whoever it names, the
  holder's slot is 15.5 yd from him (`stepout`, reached within 2 yd; his chase range is 11), straight away or turned
  in 22.5° steps until in the room, clear of holes, meteors and dying stars, no hole on the way. A human holder is
  called (`algalon.call` `unreach`).
- **Rings** around the hold spot at 19 yd (4 healer slots, ±85° and ±105°), 25 yd (6, ±70°, ±85°, ±100°)
  and 31 yd (8, ±40° to ±85° in 15° steps), angles off the hold spot's line to his landing spot, on the room
  side, each ordered to alternate sides so a short raid still spreads. Healers prefer the inner ring (heal
  range 30 yd to the tank), and a raid with more healers than its slots still places everyone. Slots are held,
  not re-derived, so one death doesn't renumber everyone behind it. `ReachHeal` still walks a healer to
  someone the rings can't reach.
- **Melee** wait 15 yd from the hold spot at ±80° to ±110° and 17 yd at ±120°, either side of his path, all
  bots in the same order so the arc fills in step (past ten melee, two share a spot), until a swap tank holds
  him and either stands on the tank slot or 8 s have passed since the intro; not onto a loose boss unless
  20 s pass. An `OwnMovement` rule and a Charge block keep reach and charges from taking them in early.

The formation runs on presence, not combat: the intro is the only free window to put the raid on its spots.
Its row, the `algalon control movement` and `algalon melee staging` rules and the tick also run between
pulls for a bot in his room (`AlgalonInRoom`).
A far hole before Big Bang beats a far star for a bot's spot. A slot walk reaches the slot (2 yd), then holds
until drift passes 4 yd: re-issuing on every yard restarts the spline, and a moving bot can't start a cast. A
waypoint round a hole is never a place to hold, so the next leg is handed out at once.

**Rebirth walk** (`algalon.spot` `rebirth`): a ring druid (not a tank healer, nor on a star) with Rebirth ready and a
corpse out of 27 yd stands 25 yd from it on its slot's side, outside his reach, and in reach holds until it has cast;
in phase 1, not from 18 s before a cast. From its slot the class node (28.5 yd) never reached: in 23 of 43 pulls the
B roster's only non-tank druid let its Rebirth lie with a raid member dead 95 s, 27 s of it in reach, and one or two
deaths cost that roster 113 dealer-seconds against the others' 23 and 3 (windows 90-92). Rebirth can't be cast in
moonkin form, which its prerequisite `caster form` leaves on at 65% mana or less (`MediumHealth`): 741 of 743 class
runs there failed, 7 of 41 above (windows 92 and 95). So a standing druid in class range and sight with Rebirth
castable drops the form itself (`algalon rebirth form`, at most every 6 s), and the class node casts.

Every ring slot and waiting spot is 13.5 yd from the whole line from his landing spot to the tank slot (his
landing, his drag and any stop point), at least 8 yd from the four worm hole spots and within 44 yd of the
centre; healers are within 22 yd of the tank slot. Ranged at 31 yd are still in range: spell range adds
both combat reaches. All 36 points, including probes 40-44 yd out on that bearing, are navprobe-verified
on mesh at 0.04, flat at Z 417.321.
The formation yields while a marker is within 15 yd of the **slot**, not the bot: a bot that already
dodged passes trivially and walks back under it.

## Tanks: the swap pair

The pair is **two bot tanks when the raid has them**, so a human tank is free to do what they like;
otherwise the group's main tank and first assist, one of whom may be human. It is re-derived until the
pull and latched at engage; during the pull a member who dies or leaves is replaced by the next living
tank, bots first, or the survivor eats the 5th Phase Punch with nobody to take him. Bots swap by the
tank not holding him taunting at the holder's 4th stack, so a human partner never would; the bot holder
raid-warns them instead ("`<name>`, taunt Algalon now") every 5 s while the swap is due, and a human
who is the only one able to pick him up while he is loose is told the same. With a human partner the
bot still taunts him back at the human's 4th stack.

**A tank druid never leaves bear form** while he is engaged (`caster form` blocked for tanks): as the spare it
healed in caster form until its mana ran out, too little to shift back, and once in the pair it took him 9-15 s
late in 3 of 14 pulls with a druid tank: once the holder ate a 5th Phase Punch, once he was loose 16.5 s.

Every swap tank or handler not holding him **yields** while a swap tank does: no damage on him (target guard and
exclusions; a node that drops auto-attack, which is no action, so the damage guard never stops it, and white
swings alone take him back; a block on `attack rti target` for a skull on him).
After a taunt both tanks build threat at the same rate, so the one carrying the stacks would take him
straight back; without this the bot took him off a human tank by threat within 1-15 s in every pull. A
tank outside the pair would take him from both. The yielding swap tank works the adds and otherwise
keeps its slot in his reach. Its threat then trails the melee, so when the holder drops him his next
swing can land on a damage dealer until the pickup taunt lands.

The pickup prefers a bot, then fewer stacks, but never a bot already at 4 stacks over a human with
fewer. The class taunt nodes are blocked for everyone while he is engaged: the "lose aggro" ones taunt
whenever someone else holds him, 4 stacks or not, and an Arms warrior's snare chain ends in Mocking Blow,
which `ClassifyAction` counts as a taunt, and one killed its caster. The swap, pickup,
handler and Dark Matter nodes taunt through `CastClassTaunt`; when the pickup's taunt missed or is cooling down
while he is off a swap tank, the class's second one follows (Righteous Defense on his victim, Challenging Shout
or Roar, which only reach 10 yd round the tank), since a missed Hand of Reckoning left him loose for 1.5 s. **A taunt moves him, not the taker's own
target**, so every take ends in `Attack(him)`, and a holder that got him by threat with another target fires the
pickup node, which then only retargets: a former handler kept its constellation, so `reach melee` and the slot
walk took turns, the target guard zeroed every attack and he hit its back (20 k/s against 12 k), killing a
holder in four of six pulls. With the taunt cooling down or out of reach the tank walks in and hits him instead.

The class "on main tank" redirects stay off for the whole fight (`UldThreatRedirectMultiplier`). For 20 s
after the intro, hunters cast Misdirection (100 yd) and rogues Tricks of the Trade (20 yd, else they wait)
on the swap tank he attacks, never before: he took the other tank, and a Misdirection cast in the intro on the
pickup tank pulled him off at 10-11 s, both pulls. The class Tricks node is blocked all
fight: out of the tank's 20 yd, or with the rogue low on threat, it tricks the strongest melee dps in reach, and
that DK pulled him in 7 of 8 pulls 13.7-21.2 s in.

## Healers: tank healers on the swap pair

Healers pick the lowest health %, and every explosion puts a clothie below a tank losing ~15 k/s: over 71
tank deaths in 23 traces the tank got a median 31 k healing and 15 k shields in its last 6 s against 90 k
taken, while the same healers put 67 k into others. Main hand, off hand and Quantum Strike can land inside
1.5 s, so only what is already on him or an instant saves him.

The tick latches **tank healers**, bots only, ranked holy paladin, discipline priest, resto druid, resto
shaman, holy priest (Beacon and Sacred Shield cover both tanks from one healer, then shields, then HoTs):
2 on 25-man, 1 on 10-man, never more than all but one of the living healers (humans counted; a holy priest
in Spirit of Redemption counts for its 15 s), since the star `raidhp` window waits on the rest topping up the
raid; in phase 2, with no stars, a lone one too (one tank healer left both tanks dead within 20 s of it). So
3 living keep 2 on 25-man: at half (1), 26 of 28 pulls (windows 68-72) with 20 s or more of phase 1 on one tank
healer wiped, the swap tanks dying 40-110 s after the drop. Re-derived until the pull; in it the dead or departed
are replaced and the list trimmed. A phased one stays: Big Bang phases them all.

A tank healer heals the holder (else the lower pair tank), itself under 50 %, then the partner:

- under 50 %, and the holder under 70 %, its fastest spell at `ACTION_RAID + 9`, ahead of the slot walk.
  A holder went from full to dead in 1.3 s (two main hands, Quantum Strike, an off hand: 50 k), after the
  paladin spent its global at 65 % on Judgement. The paladin's order is Holy Shock, Flash of Light only
  if Infusion of Light made it instant, Holy Light, Flash: hard cast, Flash heals a third of Holy Light;
- else under 95 % holder / 85 % partner (the partner first only when 15 % lower), shields and HoTs first
  (Sacred Shield follows the holder, one per paladin; Earth Shield is one per target whoever cast it), then efficient heals, at `ACTION_MEDIUM_HEAL + 0.75`, under the mana
  tools and, on purpose, Judgement of Light (its procs are a quarter of the paladin's healing).

Over the first 3 pulls tank deaths with under 5 dead fell from 26 in 23 pulls to 2, and those with every
healer up from 37/71 to 1/9.

Never a button the tank cutter sequence spends, nor a cast outlasting its hide
slack; the Big Bang nodes still win. A holy paladin keeps Beacon on the partner. `AlgalonTankHealerMultiplier`
zeroes its party heals and any heal or reach-to-heal on anyone but the pair and itself, and a `Block` stops
the class Beacon, Sacred Shield, Earth Shield and Divine Hymn nodes for it: the encounter places these on the
pair, and the class nodes would move them to the main tank.

**One healer times its heals to his swings, and every healer answers one that would kill** (the shared
[predictive tank healing](../README.md#predictive-tank-healing-raidpredictivehealingh), fed by
`Jobs/AlgalonPredict.cpp`; `algalon spike heal action` and `algalon heal ahead action` at `ACTION_RAID + 9.6`
and `+ 9.5`, over the critical row, under every survival node). It covers the swap pair and whoever else he
hits, phases 1 and 2, never from Big Bang's cast to 3 s after it.

- **Who heals ahead**: a tank healer, whose casts are the tanks' anyway: paladin, druid, shaman, priest
  (`AheadRank`); any healer when none is in the room, none with a single healer alive. In a replay of the
  60 pulls below 22 of 23 deaths were outlived with one, 17 on spikes alone. A second saved none more and took
  14 casts a minute off the raid instead of 6, where star explosions need them.
- **Both hands count**, each swinging every ~1.2 s, a maximum of 24-26k and half that after armor on 49-58k
  of health: without the off hand the replay outlived 20.
- **The floor is 25%**: Quantum Strike (~10k, instant, every 3-4.5 s) shows on no timer, and a fifth of a
  tank is what it takes. At 40% it outlived 20 and took 8.5 casts a minute off the raid.
- **Swings after the next count 0.6**, the share of his that land.
- **A healer leaving a Cosmic Smash, a dying star or a Black Hole counts for neither** (`RunsFromHazard`): those
  walks stand above both rows, so its heal would be planned and never cast.

Not `"focus heal targets"`: it is a combat strategy saved to the DB, so a bot leaving mid-fight keeps a stale
filter and heals nobody afterwards, and it overwrites a human's setting.

**Healers first before a star dies** (phase 1): while a star is forecast to die within 6 s and before the next
cast (`algalon.healerfirst`; an under-star by its drain, others by their slope, the focus star also by its
kill's fastest finish), each bot healer heals the lowest healer in reach under the explosion line (the top
roll, or its maximum when lower; never one in Spirit of Redemption, at 1 HP until it dies anyway) before
anyone but a swap tank under 50%, with the tank healer's critical spells. A tank healer takes it after the
holder and partner under 50%, its own under-50% pick folded in; any other from `ACTION_RAID + 9`, the lowest
swap tank under 50% first. The paced hold waits for the raid, but
`deadline` kills and drains can't: a star explosion was the first healer death in 49 of 72 pulls that had one
(windows 77 and 79).

The other bot healers count 6 k on a target for each heal another member is casting at it (77 of 228 single heals
cast off the pair in window 88's windows were cut when another filled their target) and, with no healer left under
the line, heal the lowest raid member under it: Circle of Healing, Wild Growth or (after Riptide) Chain Heal first
with two or more under within 12 yd, and no Power Word: Shield, which lifts nobody over it. Until then they took the
lowest percentage, pair included: 43% of their healing in the windows went under the line, and `deadline`, chewed,
`urgent`, `pair` and `open` kills found 2.9 bots under it on average (21 dead in 92).

## Cooldowns: the tanks first

Each swing is 8-23 k and Quantum Strike ~10 k on a ~44 k tank, so from 60% one burst kills it in 1.3 s, and
every tank death in the traces came 2-6 s after a star explosion or a meteor, with the healers on the raid.
The class nodes reach a tank late: Pain Suppression and Hand of Sacrifice at ≤ 10% ("protect party member"),
Divine Protection only as Divine Shield's fallback under 25%.

**One damage cutter at a time on the holder** (his victim, a swap tank, unphased; humans too), from
`ACTION_EMERGENCY + 2`, never from the cast's start until 3 s after it (he swings at nothing), unless the
holder soaked it. With none running (`RunningTankDefensive` or a Pain Suppression, Hand of Sacrifice or
Guardian Spirit aura) the next goes up:

- `window`: from 1 s before a raid-wide hit (a star forecast to die, a meteor's impact) to 5 s after it,
  back to back, while the holder is under 80% and no Phase Punch swap is due (by stacks, so a human partner
  counts): at any health, 10 of 35 went on tanks at 76-100% and none were left for the deaths after 2:20;
- `low`: under 60%.

The first provider able takes it, cheapest first: the partner's Hand of Sacrifice (idle, in plate), the
holder's own physical button (counted while back within a GCD, so the externals wait for it), other paladins'
Hand of Sacrifice (non-healers first), Pain Suppression, Guardian Spirit. Able: a bot, alive, unphased, in
spell range and sight, its `CanCastSpell` passing, and its mana (`CanCastSpell` skips both range and cost;
runes aren't checked), a Hand caster at ≥ 50% without its own Hand on him, and with no disperser latched a
button back by the next hit unless the holder is alone. Each bot asks whether it is first; a cast claims 1 s, so
nobody stacks a second while the aura lands. The caster interrupts its own cast. `loh`: under 25%, over a running
cutter: with none running, the holder's own Divine Protection first (it and a self Lay on Hands share
Forbearance, and a self Lay on Hands locked an unspent one), then Lay on Hands from another paladin, else the
holder's own.

**A human holder is called instead** ([calls to human tanks](../README.md#calls-to-human-tanks)): on the same
`window` / `low`, under the same reserve, when his own physical button is ready. The externals still go out for
him unchanged, so he and a healer can both cover one window. A human Big Bang soaker is called once per cast at
4 s left, a second before a bot presses, for reaction time.

**Cooldowns** (`AlgalonCooldownReserveMultiplier`): Dispersion is held whenever casting it now leaves it
cooling down at the next soak. With a disperser latched nothing else is held.
The holder's own buttons, self Lay on Hands included, and every external on
him are the node's: the class nodes would stack a second on the same dip. Pain Suppression, Guardian Spirit,
Hand of Sacrifice and Lay on Hands on party pass only onto the other swap tank. Without one the soak buttons
are held by their own cooldown, not a window: Divine Protection, Shield Wall, Pain Suppression and the rest cool down 2-3 min against a 90.5 s cast, and a
20 s hold saw every one spent on the way. Swap tanks then never cast Lay on Hands (Forbearance blocks Divine
Protection 2 min), on others neither; a **lone holder** (the other swap tank dead or phased; not its stacks, which
linger 45 s after every swap) gets its own and the externals back outside the cast: dying first, it soaks nothing.
The encounter's own actions cast directly and pass.

**Explosion cover** (`ACTION_EMERGENCY + 1`): with a star forecast to die within 3.5 s (the slope runs ~1 s late
on a paced kill, and a 2 s lead opened 1 s before one; both covers last 6 s), or at ≤ 5% (a chewed one went from
4.8% to dead between scans), none up, and 2 or more living unphased raid members under the top roll (or below
full when their maximum is lower), one per star for its 6 s: a star alive past it gets another (a meteor
blackout stalled a kill 10 s, and it caught 11 under, 2 dead). One alone has its own button or a healthstone:
covers spent on none or one left a star that caught 17 with nothing (6 dead). For the 4 s after the team leaves a star, its
forecast is its loss since then, never under the drain and at most 5 %/s until 0.5 s have passed: the slope
still has the burst, and an Aura Mastery went up on one left at 23% that lived 11 s more (2 dead to the next two
without cover). Both covers and the personal buttons act only on
a star still alive: the scan lags a death by up to 250 ms, the explosion drops a bot under its line, and 11 of 21
presses and an Aura Mastery went on stars already dead, two bots then dying at the next with theirs cooling.
In the cast both act only for those a star catches outside a field (no hole, or the walk, after a bot's
planned wait, plus 1.5 s ends past its death; not the soaker, in Dispersion), the cover
counting only them for its 2-under gate, the personal node never pressing an immunity (it keeps the phase off;
the run strips it): a hole lost in the cast left 14 with neither (7 dead). The hide run outranks both nodes, so
it presses them itself; an instant doesn't stop the walk. The paladin due to cover takes
no `window` Hand of Sacrifice (both fired in one tick, the Hand first, and the star died uncovered):

- Aura Mastery from the **shadow aura paladin**, a bot with Aura Mastery that runs Shadow Resistance Aura
  while stars live (a `Block` holds its other auras, released in phase 2). Prayer of Shadow Protection already
  gives 130 and both are aura 143, highest only, so the aura alone adds nothing; Aura Mastery takes it to 260
  for 6 s and recalculates the running aura. The paladin keeps the aura while its Aura Mastery runs or is ready,
  else it moves to the lowest-guid one whose is ready: on the lowest guid always, a holy paladin's Aura Mastery
  never went up in two pulls.
- Else Divine Sacrifice from a paladin bot with Divine Guardian (53527/53530, by `HasTalent`: a passive talent
  is never in the spell map `HasSpell` reads), ≥ 50%, the holder last (one global). The
  tick removes 64205 from bots at once: left up it splits 30% of the party's damage onto the paladin, and the
  procced 70940 (raid within 30 yd −10/20%, 6 s) stays.

From the cast's start to 1.2 s past the hit, a star draining past the strip (the hit + 1 s; earlier ones find only
the unphased) catches everyone the strip brings back, phased or not (not the soaker): the cover counts them and its
paladin acts in the void, timed by that drain, and the personal node (no immunity before the hit) presses there too.
Reading only the unphased, the 8 such stars inside 1.6 s of the hit in windows 91-92 all landed uncovered, 7 with a
cover ready (65 dead; a cover takes 14.6 k to 12 k).

The class Divine Sacrifice node is blocked while stars live and Aura Mastery all fight: the class nodes fire on
a hurt raid, after the star the cover node spends them on.

**Fire resistance.** Cosmic Smash is fire (1.3-1.4 M a pull), and auras and totems here reach all 25: the kill
had a human's Fire Resistance Aura up and resisted 24% of it against 15% without. The tick elects
`algalon.firetotem`, a bot shaman whose water totem another bot shaman also drops (an ele and a resto both run
Mana Spring), a dps first; it drops Fire Resistance Totem all fight and a `Block` holds its other water totems.
None without a duplicate: Mana Spring or Healing Stream is worth more. Frost Resistance Aura is blocked while he is
engaged: a paladin still carrying `rfrost` from an earlier boss traded the tank's Devotion for it.

**Judgement of Light.** Every paladin but a holy one judges Wisdom, where one is enough. With no bot holy paladin
alive (its class node judges Light) and nobody else's Light on him, the tick elects `algalon.lightjudge`, a bot
paladin, a dps first, while another judges Wisdom: it judges Light and a `Block` holds its Wisdom. Light healed
1.3-1.4 k a second on the raid and 0.4 k on the pair, 11% of the raid's healing, with a holy paladin and nothing on
the roster without one, whose raid reached Big Bang 2's cast 1-2 k a bot lower (windows 90-92).

**Personal buttons** (`ACTION_EMERGENCY`, after the cover, so a bot the cover saves keeps its button): 23 of 41
explosion deaths had one ready, and bots press them only once already low. With a star dying within 1.5 s (or at ≤ 3%, whatever its slope), an unphased bot outside the swap pair under the
top roll (× 0.8 with Divine Guardian on it or within 40 yd of the Aura Mastery paladin; the largest of 87 hits
under Aura Mastery was 79% of it), times the stars dying within 3 s of it up to 3 (three inside a second killed
18 who were each above one hit; in the cast only those still catching it outside a field, or 8 pressed at full
health for a second star that went off once most were phased), each covered only if it dies before the cover
ends, casts the cheapest that leaves it alive, once per
star and none while one runs: Shadow Ward, Anti-Magic Shell (by id 48707: [the name misses](../../engine/pitfalls.md#names-fail-silently-at-runtime)), Barkskin,
Shamanistic Rage, Cloak of Shadows (a 90% resist, not a cut), Icebound Fortitude, Dispersion (never the
disperser's, nor one not back for the next soak), Divine Protection, Ice Block. The immunities
held 20 s before the cast left four dying 0.4-0.9 s before it with one ready. With none that saves it, a healthstone,
else a healing potion unless it drank any potion this fight, the pull's Potion of Speed included (a
[lockout no cooldown shows](../../engine/pitfalls.md#things-the-bot-cannot-see): picked, it broke casts for
nothing), when 3.5 k lands whole and lifts it over the line: warriors, hunters, elemental and
restoration shamans and holy and discipline priests have no button (14 of 37 explosion deaths). Failing both,
the strongest button: the top roll is the worst case, and a druid at 11.4 k died with Barkskin ready (13.8 k
left of the top roll, 9.6 k of the 12.0 k that landed). Above 35%, the class nodes leave Barkskin, Shadow Ward,
Icebound Fortitude, Shamanistic Rage and Divine Protection to this node ("algalon explosion button hold"): while
phased, where no explosion reaches, and through phase 1 outside the swap pair. They spent Barkskin on a meteor and
at a cast, and two druids died to stars with it cooling. Shamanistic Rage is held too, costing an Enhancement
shaman its mana.

A bot mid-cast thinks again only when the cast ends, and `CanCastSpell` refuses every button during a channel:
16 of 42 explosion deaths with a button ready (windows 70 and 72, 90 pulls) were casting through the last 1.5 s
(Fireball, Drain Soul, Incinerate). So through a channel a button is castable by its cooldown, the global cooldown
and its excluded caster aura (Hypothermia, Forbearance), and the node breaks the channel to press it; a cast in
progress the tick breaks once the bot's pick is due (`algalon.personalbreak`), judged the same way except for the
global cooldown the cast started, which breaking it cancels.

An Ice Block the node pressed is broken once its star is dead and none explodes on the bot within 4.5 s,
unphased and outside the cast (`algalon.unblock`): no heal lands through it, and held its 10 s it took the
star team's mage off the wave-3 under-stars from the explosion 12 s before Big Bang 2's cast (5 of 8 node
Ice Blocks in 8 pulls were the team mage's). The class Deterrence node is held for unphased bots in phase 1,
except one he is hitting (its parry stops his melee): it fires on low health after the hit, never ahead of
one, and each press is 5 s without attacks (39 in 8 pulls, 20 on star team hunters).

## Node order

A survival ranking (a missed Big Bang is 76-112 k or a reset, a meteor lands ~4.8 s after its marker, a bot
inside a hole when its phase ends is phased again): the Berserk hold (`ACTION_EMERGENCY + 10`, outside every cast),
the Big Bang soak, external and hide lead (`+9` to `+7`), then the meteor dodge, the soaker prep and the exit.
The soaker rescue sits
below the exit, or a healer still inside the field when the phase drops is phased again; the tank cutters
(`+2`) are instants below all of those, so the cast follows on the next tick. The shadow aura, one global a
pull, sits at `ACTION_MEDIUM_HEAL + 2`, above the party heal bands, which would starve it until the first star.
Position is last and yields once parked.

## Test runs

Scenario `uld-algalon` ([raid test runs](../../systems/raid-test-runs.md)):
the antechamber console, used once with the key its lock asks for, brings
Brann and then him; engaging him in the intro breaks it, so the start waits
until he is attackable. The raid drops 21 yd north of his landing spot
(1632, −282, 417.3), inside the room door and his 120 yd wipe check; the
Chamber Overseer by the console is despawned. The pick needs a shadow priest
(the soaker) and, at 25, a third tank (the handler). Rosters keep four
healers: no fifth (user, 2026-11-22).

**Done** (the user, 2026-11-30: "good enough") on round 47 (window 98,
`b59b5c059`): kills 17/16/14 of 20 per roster design (round 46: 18/16/13), C
short of the user's rule of 8 of 10 kills per design on one build whatever
the deaths. Only 25-man ran. After the upstream merge (window 106,
`891b80df7`): kills 4/2/3 of 5. On `9aed8c1b4`: 9/6/8 of 10.

**Kill time**, reopened by the user (2026-12-23): on `9aed8c1b4` a kill takes
a median 5:52 from phase 1's start, and each phase 1 Big Bang costs 9.3, 8.7 and
9.6 s of the raid's damage (`--bangcost`): the last bot left him ~5 s before
the hit, and 6-10% of the melee were in his reach 1 s after the phase. With
the void walk and no floor under the hide (`d7cf9fb65`) they cost 6.5, 7.0 and
9.4 s, a kill came 4 s sooner, and 7/6/8 of 10 were won: the walk is out.
With the floor alone (`f43c5bc90`) they cost 7.7, 8.2 and 9.5 s and 8/7/8 of 10
were won, but 17 bots still died to stars in the casts (the limit is 14): the
later hide is out too, and everyone leaves 3 s early again: on `0a1cfda74` 11
died so, the casts cost 9.6, 9.1 and 10.0 s, and 10/7/9 of 10 were won.

**Tanks dead within 4 s** (`--ahead --window`, the 60 pulls of `f43c5bc90` and
`0a1cfda74`): in 14 of them he took a tank from 60% health or more to dead
before Berserk with 70% of the raid up. 22 deaths, a median 5 hits in 2.6 s for
80k. A cast heal for the tank was under way at 47% of his hits. Healers had 61%
mana at +120 s and 43% at +240 s; before the first tank death the raid lost 0.59
a minute, and 26 pulls still fought at Berserk. The heals timed to his swings
answer this and are judged against it.

**What still wipes it**, ranked over 15 wipes (window 95; rounds 46-47 went
in after it):

1. Berserk: 5 were otherwise whole, 0.2-5.5% short; the paladin hold
   (`algalon.berserkhold`) answers it. On `9aed8c1b4` it won 2 of 7 (4.2 and
   4.6% left as he moved again) and 5 of 7 wipes reached Berserk at 6-18%.
2. Big Bang 2's cast: an under-star going off just before its window, one
   sent `early`, the near hole eaten.
3. He regenerated to full twice (the step-out answers it: 0 of 30 on
   `9aed8c1b4` outside a wipe's last seconds).
4. Paced kills on a raid under the line, and `late` releases at Big Bang 2.
5. Barrage and swap tank deaths, mostly melee bursts: no bug found.
6. Under-stars going off `early`; Big Bang 2's pair hole or a raid hole eaten
   by a constellation with Big Bang due.

**Open leads:**

- Big Bang 2 is overbooked: the leftover, the pair star and two under-stars
  need ~60 s of the five members' 44.
- The no-clear fallback opens a `deadline` kill the keep test drops the next
  tick (few dead).
- A star within 7 yd of a hunter finisher stops its shots.
- Battle-rezzed bots come back without raid buffs.
- Kill time, from speed kills, small and not agreed: release the staged melee
  once a swap tank has held him ~4 s (~2 s a kill; a loose boss among them is
  the risk), and clear meteors by 11 yd instead of 15 unless a star is about
  to go off (up to ~4 s).
- Core: `ChaseMovementGenerator` keeps the cannot-reach flag with its target
  back in reach, which is why the step-out exists.

**Tried and dropped:**

- A second wave-3 leftover inside the gap: it lands 8-11 s after the first.
- A longer meteor blackout: it moves every due and serial deadline.
- Capping the finisher hand-off at what the finisher alone does by cast − 3 s:
  2 wipes, backed out.
- Opening the under window later than hit − 4: the stars die no later, the
  band only narrows.
- Dropping every hide walk on a role change: eight melee phased early.

## The trace

Pulls file under `algalon-the-observer`, aliased to `algalon` in `BOSS_ALIASES`.

- **Raid-wide, written by the instance tick:** `algalon.phase` (0 idle, 1 intro, 2 phase 1, 3 phase 2,
  4 won), `algalon.bigbang` (the cast's ordinal while latched, else 0), `algalon.soaker`,
  `algalon.backup`, `algalon.disperser`, `algalon.shadowaura`, `algalon.firetotem`, `algalon.lightjudge`,
  `algalon.berserkhold` (whose turn it is, 0 while nobody's), `algalon.unreach` (whom his cannot-reach flag names,
  0 while clear),
  `algalon.urgent`, `algalon.holes`, `algalon.focusstar`, `algalon.finishstar` and `algalon.finisher` (0 while none),
  `algalon.pairstar` and `algalon.healerfirst` (the star opening the healer-first window)
  (0 while none), `algalon.handler`,
  `algalon.tankhealslots`.
- **Per guid:** `algalon.slot`, `algalon.shelter`, `algalon.kitehole`, `algalon.ownhole`, `algalon.starteam` (urgent
  recruits aren't recorded), `algalon.finishhelp` (the finisher's helpers; older traces the latch
  `algalon.cofinisher`), `algalon.swappair`, `algalon.tankhealer`.
- **Derived per bot, each inside the helper that derives it:** `algalon.tankheal`
  (`holder`/`offtank`/`self`/`healer`/`range`/`full`, tank healers only), `algalon.healerheal`
  (`healer <guid>`/`raid <guid>`/`tank <guid>`/`none`, other bot healers in phase 1), `algalon.hide`
  (`none`/`wait`/`run`/`in`/`exit`/`soak`/`backup`/`hold`/`noshelter`; `hold` is a chased bot waiting
  to go last), `algalon.kite` (`taunt`/`behind`/`side`/`blocked`/`clear`/`line`/`stage`/`wait`/`cross`/`parked`/`kept`/
  `gather`/`nohole`/`stuck`/`none`; older traces `hole`), `algalon.spot`
  (`pickup`/`tank`/`stepout`/`offtank`/`stage`/`slot`/`star`/`starhold`/`nearhole`/`rebirth`/`melee`/`buried`/`blocked`/
  `smash`/`none`),
  `algalon.hazard` (`smash`/`star`/`none`), `algalon.dodge` (`idle`/`reach`/`clear`/`min`/`field`/`cross`/`none`,
  `cross` meaning only a path over a hole was clear; written on change only, so it resets to `idle` while
  nothing threatens, or two waves dodged the same way read as one), `algalon.defensive` (the pick, on change
  only).
- **Computed in the tick:** `algalon.tankrole` (`hold`/`yield`/`take`/`held`/`call`/`out`/`none`) per pair bot,
  and `algalon.starwindow`
  (`urgent`/`under`/`bigbang`/`smash`/`prebang`/`recovery`/`smashrecovery`/`drainwait`/`spacing`/`gap`/
  `deadline`/`pair`/`leftover`/`raidhp`/`near`/`open`/`none`; `smash`, `prebang`, `recovery`, `smashrecovery`
  and `spacing` name what a kill's finish would land on: an impact, the Big Bang window, its aftermath, a
  meteor's, another star's death),
  written on the tracker bot since the tick runs on whichever bot comes
  first, with `algalon.starplan` on each change: every star's guid counter, health and forecast death,
  soonest first, then the merged blackouts, in seconds from now
  (`2136 28% 3s, 2133 85% 83s u | smash 2..11 | prebang 59..71 | under 66..69`; `u` an under-star at
  its drain death, `s` the shelter star, `p` the pair star).

Events: `algalon.holelost` (`kite`/`stray`/`phase2`/`bigbang`, the last a non-kite hole lost during the cast:
the handler's constellations followed it into the raid's; `stray` any other loss), one per hole, skipped when every summon goes at once on a kill or Ascend; `algalon.stardeath`
(`under`/`early`/`late` for an under-star inside, before or after its window, else `killed` as the focus
star, `drained` within 3% of its drain-only health, else `chewed`, and the nearest raid member's distance;
older traces say `collapsed`); the roster's hits on stars (pets under their owner) as `dmg` rows, from
`RaidObs::LogHitsOn` at the intro end; `algalon.soakkit`
(`def=<button|dispersion|none> forbearance=<0|1>` on the soaker at the cast start); `algalon.tankdef`
(`<window|low|loh> <tank health %> <tank guid> <spell name>` on the caster); `algalon.cover`
(`aura mastery`/`divine sacrifice` on the caster); `algalon.trim` (older traces:
`start|stop <star counter> <hp%>` on the wand); `algalon.underdrop`
(`early|late|nosoak <star counter> <hp%> <ms to cast>` on the tracker); `algalon.bulkspeed` (`<Big Bang> <%/s ×100>
<team> <ms of bulk>` on the tracker as each cycle starts, 0 ms for the paced kills' speed); `algalon.petsplash` (`off|on <spell id>`
on the pet's owner, counted per owner by `--collateral`); `algalon.offtaunt` (the healer's guid, on the
swap tank taunting a constellation off it, per Big Bang in `--constellations`); `algalon.personal` (the button's
spell name, or `healthstone`/`healing potion`); `algalon.unblock` (`Ice Block`, on the bot whose node Ice
Block the tick broke); `algalon.nitro` (`hide` on a bot using its boots on the
run); `algalon.speed` (the class speed spell on a late run); `algalon.hidebreak` (the spell id, on a hider
whose cast the tick broke, once per cast); `algalon.personalbreak` (the spell id, on a bot whose cast the tick
broke for a personal button, once per star); `algalon.handover` (`nodef` on a holder
handing him over for want of a defensive); `algalon.pull` (`inreach=N victim=GUID`) at the tick the
intro ends; `algalon.call` (`swap`/`loose`/`bigbang`/`hide`/`berserk`/`unreach`) per raid warning, sent only when a
human is in the raid; `algalon.berserktaunt` (`<spell name> <ms granted>` on the holding paladin, 0 a miss);
`algalon.rebirthform` (`moonkin`, on a druid that dropped it to cast Rebirth); `algalon.ahead` and `algalon.spike`
(a heal cast ahead of his swing and how it ended, an instant or fast heal on a tank his next swings would kill).
Each meteor is a `haz` circle (62311 / 64596, the impact point, 6 yd): the sweep keeps
the 40 units nearest its anchor and on 25-man drops some markers.

Slots and the swap pair are latched before any trace opens, so the tick restates them into each new
trace. `algalon.hide` stays silent until he has been seen, or every earlier Ulduar trace carries a row of it
per bot. `AlgalonLeaveFieldMultiplier` is registered first and `AlgalonWalkGuardMultiplier` ahead of the
movement rules, so the veto row names the field for a phased bot's held cast or item use and for a walk a
field holds.

No probe duplicates the generic streams: his casts (watched once engaged; unsampled while neutral
before the pull), Phase Punch stacks and the 62168 / 65250 / 64417 / 62169 auras on players, holes,
markers, stars and constellations as swept `snap.u` rows, and the damage rows. The sweep anchors on an
unphased roster player; on older traces a phased anchor drops the room's units from the rows.

**`tools/botobs/bosses/algalon.py` reads all of it.** `--verdict` is the entry point, `--deaths` the
second (humans starred); `--help` lists the views. Its verdicts, beyond `--verdict`'s own (a bot
eating or drinking while he is engaged, per star going off in the cast the bots it hit by hide state
with a swap tank out on `noshelter` aside, per cast the hiders that used a gap closer):

- `--defensives` lists fire resistance holders, their reach and the Cosmic Smash share resisted, and each Ice
  Block and Deterrence a bot raised on itself unphased in phase 1, with the star team's share, and each cast the
  tick broke for a personal button with what followed, and each stretch of FAILED personal node runs with the
  potion the bot drank before. Verdicts: a press or
  cover after its star's death; a held button a class node spent (phased,
  or in phase 1; judged on health after the last hit, not the snapshot); a cover cast with fewer than
  2 under the line; a failed cover with another ready; `window` cutters on a holder at 80% or more; a star team
  member in Ice Block or Deterrence over 2 s; a break with nothing pressed after it; a personal press failed
  after a potion. An explosion death with a
  button ready names the cast it was in through the last 1.5 s (the snapshot's casting column).
- `--stars`: a release within 8 s of the cast; 1% or more of splash, off the focus, on an
  under-star released early within 20 s of its cast, in the 20 s before; an under-star above its band
  at the cast (h% dies h−1 to h s later); over one switch per star; 3 Shoot starts in 2 s. Each under-star
  lists its death against that Big Bang's hit and the raid dead to it; each Big Bang its plan's carried bulk
  speed, and a phase 1 one with none planned says so. Each bulk finish
  lists the finisher's and its helpers' damage on its star by spell, and the first's seconds over 35 yd from it and on
  `nearhole`. `--handoffs`, per Big Bang: the under-stars kept to its cast by the lead on it of their finish's
  last start, a hand-off or a resume (late: inside 15 s; earlier; none), how many sat above and below their band and
  the dead to those going off after the hit, a line for each late one or one above, with how many were on it at once
  (from three) and how many of the team in reach at its start, a resumed one with its hand-off.
- `--collateral`: each bot DoT on a star; the finisher on its finish star counts as on the focus there and in
  `--stars`. `--constellations`: a kite blocked 5 s or more, kite stats from the elected handler alone.
  `--holes`: each raid hole a constellation closed with Big Bang due: the eater's last victim and its yards
  off, the eater's height, the handler's yards and `algalon.kite`, and how many ate on the handler's own.
- `--pairhole`, per phase 1 cast: each pair star latched since the last cast, its death (window, lead, yards
  from the tank slot, bots under the line, dead) and, alive at the cast, its `algalon.starwindow` time since
  the latch; the nearest hole to the tank slot, each tank's nearest hole and hit; then casts and tank hits by
  that hole's band (35 yd, 43 yd, beyond), and pair stars dead before their cast with the rest's windows summed.
  At Big Bang 2 also wave 3's rise and each star from before Big Bang 1 still up then (health, death, other
  causes' deaths in the next 5 s, how often the team went on it, window time).
- `--caughtout`, per cast: each hole gone inside it with bots still bound for it (`algalon.shelter`, unphased
  then and at the hit): the closer (victim of a constellation gone with it within 12 yd) and when it phased,
  each bot's hide state, yards, hit and death; each swap tank or handler on `noshelter` before the last 2 s,
  from when, its nearest hole (and the bot given it as its own by then) and kite hole; each own hole given and
  whether its owner phased; each hole the last `algalon.shelter` of two or more `hold` bots and which phased;
  then holes, hits and dead by closer (a tank, another bot, none found), own holes and those in, shared holes
  and their bots left out, and those `noshelter` beside another bot's own hole, hit and dead.
- `--smash`, per meteor wave: each dodge refused behind a hide walk its bot no longer runs, with its role and
  yards at the impact; then their count and those inside 10 yd.
- `--bigbang`, per cast: hiders mid-cast at its start with each spell's time left, `run` start, break and phase
  time, and how many of them and of the rest, tanks aside, phased under 4 s before the impact or never.
- `--bangcost`, per cast: seconds of the raid's damage lost from its start to 17 s later (his health, against the
  pull's own rate round it; phase 1 only), when the last bot left him, melee dps in his reach 1, 2, 3 and 5 s after
  their phase drops, stars gone off in the cast and the bots outside at one, dead in it to stars, Cosmic Smash and
  void Dark Matters, and hiders in a hole again after the strip.
- `--phasing`: a stray phase within 1.5 s of a gap closer reads `charged in (<spell>)`, `jumped in` for
  Blink, Disengage, Shadowstep and Killing Spree; a hole spawning on the bot still reads `new hole`. Hiders
  64445 never reached or left before its tick, with the cover on them, their DoT after it and deaths (also verdicts).
- `--melee`: per melee bot, per phase outside each Big Bang's cast and 4 s after it, seconds on him in his
  reach, held off by a hole (the walk guard's test, re-run on the rows) or out otherwise, and on the melee spot;
  out otherwise by cause: `smash` from a Cosmic Smash wave's markers to 3 s past its impact, else the
  `algalon.spot` held; per Big Bang, how long before the cast melee first took `nearhole` (median, latest,
  earliest). Verdict: 10 s or more held off in a phase.
- `--tankheal`: per phase 1 `algalon.tankhealslots` stretch, the swap tanks his melee killed; the first phase 1
  healer death and the swap tank deaths after it; phase 1 time, deaths and swap tank deaths per count of healers
  alive.
- `--ahead`: the heals timed to his swings, to 5 s before Berserk: cast a minute, through, let go or broken, by
  healer, the health the hit would have left; the spike answers by spell; each tank dead to him within 4 s from
  60% health or more with 70% of the raid up; and to the first tank death the share of his hits of 8k or more
  with a cast heal under way, healer mana at +120 and +240 s and the raid's deaths. `--ahead --window <window
  reports or traces>` sets a set of pulls beside their values before these heals and their aims.
- `--healerblast`: phase 1 star explosions that hit a healer, each healer at or under the line, whether it
  died and how long the healer-first window had been open; the windows, their time and how many such
  explosions they led, and the healers' healing and shields on healers inside and outside them; the healers
  explosions killed, how many were under the line and what sent each star off (`Big Bang <n>
  cast`, `under-star <cause>`, a focus kill's window, else `drained` or `chewed`), the first phase 1 healer
  death's cause. A pull with no phase 1 healer death kills 84-96% of the time, one with any 22-34% (136 pulls,
  windows 77 and 79).
- `--topoff`: phase 1 star explosions outside a cast by what sent the star off, with the raid outside the pair under
  the line at the healer-first window's open and at the hit, and the deaths; the raid healers' healing a second
  under the line, over it and on the pair inside and outside the windows, and their picks inside.
- `--raidheal`: phase 1's effective healing a second by spell on the raid and on the pair, Judgement of Light's
  share, the elected judge and every paladin's judgements; the raid's mean health and the bots under the line 25 s
  and 15 s before each cast and at it.
- `--afterhit`: each star explosion 0.6-6 s past a hit: who it caught and killed, its cover, the personals pressed
  in the 3 s before, how long before the hit the hiders were in, whether another star died in the cast.
- `--rebirth`, per druid off the tanks: its Rebirth, and before it the time with a raid member dead, with a corpse
  in its reach and on the `rebirth` spot, the class runs that failed and the forms dropped for it.
- `--hold`: each stretch he could not reach his target (whom the flag named, the holder and how far off, when it
  stepped out), and each rise of his health with the raid alive before any Ascend (a verdict; older traces too).
- `--berserk`: his health and the damage dealers up at Berserk, at the cast after it and as he moves again; the
  lowest after, what was short of the yield and the seconds of the raid's earlier pace that takes; the paladins who can
  hold him as he moves again and what locks the others' shield; each Divine Shield hold (who, when, the taunt and the
  ms granted, how long he was on it and when in its reach, Quantum Strikes and Phase Punch on it, its death, others
  dead in it and up to the next hold); the taunts from 18 s before he moves. Verdicts: a bot taunting him in those 18 s
  before the first hold, and no hold, each with a paladin ready.

Traces from before these probes fall back to what the records alone say: intro end from his first
swing, the pair from the roster tanks, meteors from the 33105 markers. Its banner names declared keys
the pull never wrote.

What the reader infers, because no record says it outright:

- **Phases**: without `algalon.phase`, P1 opens on his first cast (no record shows the intro's
  unselectable flag), P2 at 20% or the first Worm Hole, and the 360 s enrage counts from P1. The intro
  ends at his first swing when that comes before `algalon.pull` and the latch, which can trail it by a
  tick (`INTRO_LEAD_MS`, 1.5 s). **His victim** is the target column plus his own swings: whoever he
  one-shots dies between two snapshots, so a melee or Quantum Strike `dmg` row names a victim the column
  never shows.
- **Phased is an aura, never a place.** A row while 62168 / 65250 is held is the field's 1 s refresh. One
  within `CHAIN_MS` (1.5 s) of a removal continues the stretch; a chained application, or a stretch past
  `LOOP_MS` (10.5 s), is a bot still in the field. Who a Big Bang could hit comes from these spans, who
  it did from its `dmg` rows; a `hold` handler's hit counts only on traces with `algalon.disperser`.
- **Deaths and presence.** A star died where a Black Hole Explosion names it or a hole spawns on its last
  spot (`star_deaths`); a constellation went through a hole when its rows and the hole's vanish
  together. 33105 is the meteor, 33104 stands ~2 yd off it, and two meteors of one wave can land a yard
  apart, so markers are never merged by place. A hole, constellation or Dark Matter counts from its first
  row to its last, gaps included.
- **Latches.** `algalon.shelter` and `algalon.ownhole` clear without a row when a Big Bang starts, `ownhole`
  also at its end and for a dead owner or a gone hole. The soaker a view names is
  the cast's last: `--bigbang` and `--soak` list every soaker and backup change with the previous holder's
  phase or death within `CAUSE_MS` (1.5 s) before it. A kill the tracker keeps going stays under the
  `algalon.starwindow` label it opened with, so a window opens only where the label turns `open`,
  `deadline` or `pair`, or `algalon.urgent` turns 1. `algalon.starplan` rounds to whole seconds (`STAR_PLAN_SLACK_MS`
  1 s either side). `--formation` measures each ring bot from its own slot, against the current source,
  so a trace with no `algalon.spot=pickup` predates the edge hold.
- **Casts and buttons.** A wand's Shoot (5019) writes an untriggered `cast` per start and a triggered one
  per shot. Last Stand's cast 12975 is a dummy whose aura is 12976. No talent reaches the trace: a paladin
  can cover once seen covering or while `algalon.shadowaura` names it; an explosion counts as covered by
  70940 or Aura Mastery, never 64205, which bots cancel as it lands; a button never pressed reads ready.
  `algalon.personal` and `algalon.cover` name no star, so a press counts for the first star dying within
  `PRESS_AHEAD_MS` (5 s; the forecast ran up to 4.2 s late), else one that exploded within
  `PRESS_STALE_MS` (1 s) before it (the scan listed a dead star up to 0.5 s on).

## What it costs

No trigger, multiplier or rule sweeps the map: `ScanRoom` runs once per instance per 250 ms and every
helper reads its cached lists. Only that tick and the action setters in `AlgalonState.cpp` (claims, the
shelter latch, the kite) write the state, and `FindState` returns none once the tick is over 1 s old. Half
the triggers are paced (250 ms to 2 s); the Big Bang and Cosmic Smash reactions have hard deadlines and run every tick. What is dear is sight
raycasts, `CanCastSpell` and the dodge's collision checks, so their order is deliberate:

- **Tank-cut election** (`GetAlgalonTankCut`): the holder and every paladin and priest each walk the
  whole provider list every tick the holder is hurt. Cooldown (`ExternalSpell`) and the Big Bang
  reserve (`usable`) are tested **before** range, sight and the cast check (`ExternalReaches`); a
  reserved or cooling spell is refused again every tick otherwise, after paying for all three. Class
  is tested before role lookups in its two group loops.
- **Tank-heal pick**: health before sight, and one sight test per tank per call (it was up to 7).
- **Dodge and hole exit**: the fallback searches of one `Execute` share one `HazardSweepCache`.
- The cheap test first in `AlgalonSoakerPrepTrigger`, `AlgalonYieldsBoss` (the damage guard asks it for every
  action every damage dealer pops, so it reads the latched pair and handler, never the bot's role, which walks
  its strategies) and `AlgalonHandlerKiting`;
  the ten button ids resolved once per `GetAlgalonExplosionPersonal`; `OrderedTanks` built once per
  tick.
- `IsAlgalonHandler` compares guids; `GetAlgalonHandler` walks the group, so keep it out of rule
  predicates.

The pick and election reorders were proven against the old bodies with the
[equivalence harness](../../engine/raid-mechanics-lessons.md#measuring-a-cost): 3,456,000 pick states and
21,000,000 random raid states for the election, 0 mismatches, never more raycasts or cast checks (58%
fewer of each for the election in that mix). Red checks: a memo merging the two tanks gave 6,840
mismatches, a `CanCastSpell` stub ignoring the cooldown 72,020. Nothing was timed; the 22-pull baseline
spread a refactor must keep: `algalon.dodge` `clear` 1,799 / `min` 14 / `cross` 2 / `none` 1,
`algalon.tankheal` `holder` 693 / `full` 637 / `self` 82 / `offtank` 39 / `range` 24.

**Would change behaviour, do not re-propose:**
- `state->engaged` / `state->phase` for the live `AlgalonEngaged`: 250 ms stale at the pull and a wipe.
- A per-ms memo of `AlgalonHideSlackMs` or the hide role across the multipliers: an action that
  returned false may already have used Nitro Boosts or latched a shelter.
- One slot anchor per dodge `Execute`: `RawSlot` reads the clock (Big Bang due in 15 s, Nitro cooldown).
- Sharing the tank-cut election between bots or moving it into the tick: claims change between askers.
- Id-based aura tests for the name-based `PlayerbotAI::HasAura`: the name covers every rank and
  same-named procs.

**Identical but not worth the code:** a trigger-pass memo (`EncounterTriggerPassId`) of the tank-heal
pick or of `GetAlgalonHandlerConstellation`; the allocation churn in `ScanRoom` / `LogStarHealth`
(4 Hz per instance); per-action name caches in `AlgalonLeaveFieldMultiplier` /
`AlgalonWalkGuardMultiplier`; one `FindState` (`AlgalonState.cpp`, a mutex
plus a hash lookup) per entry point instead of per helper. The rows that
repeat it per popped action (`algalon hide cast`, `algalon big bang hide`,
`algalon smash hold`, `algalon target guard`) cost 0.05 to 0.36 µs a call
and 1.4 s, the tank defensive, tank heal, tank heal critical and explosion
cover triggers 1.7 s, of the 20 s all Algalon rows took in one `pmon` run of
his fight. If done anyway, every call about another player keeps its own lookup:
`IsAlgalonSwapTank(other)` answers false for a pair member who left the map.

**Paid on every pull, outside Algalon's files** (see the Ulduar
[README](README.md#what-it-costs)): `UldThreatRedirectMultiplier` vetoes each
`misdirection on main tank` candidate after one `"possible targets no los"`
read and a walk that stops at Algalon (386 vetoes in 22 pulls), so
Misdirection stays ready and the hunter asks again each pass its trigger
fires. Tricks is zeroed earlier, by `algalon class tricks`.
`UlduarBurstWindowMultiplier` allows every action here: a non-burst one pays a
cache hit, and a burst one in combat refreshes the window once per bot per
ms: the same read walked whole, one grid sweep for the three Mimiron mechs
and a Razorscale name walk of the threat list. `"find target" razorscale` and
`GetThorim` stay unread.

## Not supported

**Single-tank raids.** The swap stays inert without a second tank rather than drafting one: a damage
dealer taking Quantum Strike dies in two swings, and a fake off-tank would hide the failure.

**Bloodlust stays on the pull.** Phase 1 is 80 % of the health bar; guides are silent, traces decide.
