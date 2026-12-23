# Freya

**The clock and the doses.** `Attuned to Nature` starts at 150 stacks of +8% healing received, so
damage on Freya is wasted until the adds strip it, and comes off in fixed doses: a lasher
removes **2**, a trio member **10**, the Ancient Conservator **25**. `EVENT_FREYA_ADDS_SPAM` fires at
10s and repeats every **60s** regardless of progress, capped at 6 waves, so an uncleared wave gets a
second one stacked on it; clearing one early pulls the next in after **5s**, and after the sixth the
aura drops regardless.
`SpawnWave` rolls trio / Conservator / lashers per block of three, so a pull has exactly two of each.
Lifebinder's Gift repeats every 45s, so Eonar's Gift always overlaps a trio kill.

**Health grows 20% per living Elder** (Growth of Nature 62716, on Freya and every add), on top of this server's
scaling (1.3 for her, 1.39 for adds). In 25-man with three up: Freya 8.70M, Conservator 4.93M, ten lashers 5.22M,
the trio 5.08M, an ~85k raid DPS floor inside its 60s.

Freya spawns at **(2338.46, −52.33, 425.55)**, and the room floor is solid over x 2300-2400 /
y −30..−80 at z 423-426: there is no hole to path around. **It is not the water; do not re-litigate
the stream.** `navprobe` across the worst measured detour returns **14.92 yd, `PATHFIND_NORMAL`, 3
polys**, identical under `--nav 0x09`; all 133 detour segments were churn between the spore node and a
dodge (117 from the spore node, worst 14.8 yd straight against 62.9 walked).

**Targeting is direct: Freya writes no raid icons.** `FreyaSetDpsPriorityAction` sets each DPS bot's
target itself, in the SWP `MuruSetDpsPriorityAction` shape, and the `freya disable automatic targeting`
rules stand the generic pickers down. The trio target changes several times per wave as health
converges, which a group icon cannot carry without one bot spamming `SetTargetIcon` for the rest to
read back a tick later. A human's own marks are not honoured here.

Priority is Eonar's Gift > Ancient Conservator (none in [the burn](#the-burn-under-a-conservator-sixth)) > trio
slot > Detonating Lasher > Freya (for ranged, a low lasher on a player goes ahead of the Gift and a lasher tail
ahead of the trio, [below](#detonating-lasher-waves)); once any trio member is below `ULDUAR_FREYA_TRIO_SYNC_WINDOW_PCT`
(30%) the trio outranks the other adds, and once every member is in the release band nothing pulls a bot
away. A bot keeps its current target unless something strictly higher on that list is up, so add churn
cannot reset swing timers; the trio slot is exempt, since the split is already stable and stickiness
would freeze each bot's first pick. The pet goes at the pick every tick, not only on a switch: on the
right target the node returns false, the common case, and a pet left on a dead or floored add would
never catch up.

**Eonar's Gift is a ranged job** (12s to a 30-60% Freya heal), so melee never eat the travel both ways,
unless fewer than `ULDUAR_FREYA_GIFT_SHARE` (5) ranged DPS live, players counted: then the melee DPS bots
nearest it fill the share to 5 and stay on that Gift (`IsFreyaGiftFiller`; user's choice). 10-man
rosters carry two ranged DPS, too few for a 27k Gift (25-man: 91k): 16 of 27 lived in
three 10-man pulls with no melee on them, against 1 of 25 at 25-man. While a lasher pack is up only the
first `ULDUAR_FREYA_GIFT_SHARE` (5) ranged by GUID take it, the rest joining after `_GIFT_SHARE_MS` (5s): ten
bots take a Gift from full to dead in 4.2-6.3s, so five clear it inside the 12s while the pack keeps
the other half. Sending every ranged emptied the pack for 4.7-6.5s at 84% and 86% pack health in the
two waves that wiped, against 10% in the one that did not. **Known-open:** `TakesEonarsGift` starts the
head start the first tick it sees both the Gift and a live pack, so a Gift summoned just before a wave
gets it from the pack's spawn, whatever the Gift's own age. **Known-open:** a Gift that spawns far from
the back line lives: the nine that healed in three pulls spawned a median 38-79 yd from the ranged, and
at most 7 of them reached it; in five, during lasher and Conservator waves, at most one did, each `reach
spell` step undone by the spore node or the back-line bail from a low lasher chasing them
([below](#detonating-lasher-waves)). `freya ranged camp`'s gather also pulled them back, so it stands down
for a ranged DPS bot whose target is a Gift; the bail still runs. A gather walk already under way kept
going, though: one sent as a Gift spawned carried five ranged on it 5-48 yd farther (one from 10 yd to
58), and the Gift lived. So a DPS bot that takes a Gift stops, once per Gift, a walk below
`MOVEMENT_FORCED` that ends farther from it (note `freya.giftcut`). The camp
follows its anchor, the lowest-GUID ranged bot, so the anchor's own generic flee from a lasher drags every
later gather: one fled to the south wall, 54 yd from Freya. With the lasher pack between the back line
and the Gift, each `reach spell` step ends in a low lasher's blast and the bail walks it back: 19 bails
in one Gift's life, none of the nine on it ever in reach. So a ranged DPS bot out of `SpellDistance` of its
Gift, with a low or submerged lasher within that distance plus 18 yd, walks round them (`freya reach gift`,
`ACTION_RAID + 1`; user's choice) to the nearest spot within `SpellDistance` −
`ULDUAR_FREYA_GIFT_WALK_MARGIN` (1 yd) of the Gift, clear of bombs, beams, low lashers by `_DETONATE_RADIUS` + 1
and submerged ones by `_LASHER_CAMP_STANDOFF`, on a straight walk crossing none of those lasher circles and
going at most `CONTACT_DISTANCE` deeper into one already holding it, so it never crosses a pack it starts
beside; latched `_GIFT_WALK_LATCH_MS` (3 s) while its `MoveTo` is the bot's last, a failed sweep retried after
`_GIFT_WALK_RETRY_MS` (1 s), `MOVEMENT_COMBAT`. Inside a low lasher's blast the bail goes first; with no spot, `reach spell` walks as
before. **Its takers spread no DoTs:** the class `… on attacker` actions kept
dotting other adds, 1353 casts by the takers of 191 25-man Gifts (24-33% of their casts), 7+ for 8 of the 9
that lived with 25% or less left. `freya gift dot hold` zeroes `Family::DebuffOnAttacker`, which holds every
spread a DPS bot runs, while its target is a living Gift. Since: no spread off a Gift in six pulls, and 2 of 58
Gifts lived 12s+ (27 of 191 before). **A Gift that lives is why a lasher wave
outlives its 60s:** waves clear in 31-49s otherwise, and each that ran past the next spawn had a Gift heal
it mid-wave, about 60% per lasher (a tail of two at 8-12% back to 66-67%). It stretches a trio wave too:
each Gift that lives heals every member about 30%, and three took one past two minutes.

## The trio wave

Snaplasher (32916), Storm Lasher (32919) and Ancient Water Spirit (33202) each start their *own* 11s
revive timer on death and come back unless all three are down when it expires (`ReviveWithAllies`
aborts on `DATA_TRIO_DOWN >= 3`). A revived member removes no further stacks, so a raid that keeps
missing the window makes no progress at all. Their health differs (template values, `creature_template`
`difficulty_entry_1`), which is what makes the sync hard:

| Add | 10-man | 25-man |
|---|---|---|
| Snaplasher | 312 792 | 977 475 |
| Storm Lasher | 234 594 | 781 980 |
| Ancient Water Spirit | 188 748 | 524 300 |

**The split.** DPS bots are split three ways by `GetFreyaTrioAssignment`, a greedy load balance over
*remaining* health recomputed every tick. Every bot walks the same group order over the same numbers,
so it needs no shared state, and it self-corrects: a member the raid over-kills sheds attackers next
tick. `FreyaTrioSyncSuppress` (via `FreyaTrioSyncMultiplier`) is a backstop, not the mechanism: it
blocks damage on a member below `ULDUAR_FREYA_TRIO_HARD_FLOOR_PCT` (10%) while a sibling is above
`_TRIO_FLOOR_RELEASE_PCT` (15%), and releases once all three are in the band. A suppressed member drops
out of the assignment, so its bots move to a sibling instead of idling. The band is the last tenth of
the wave, about 6s of raid damage out of the 60s budget. Nothing is held once a member is down: its
11s timer is already running, and holding back only lets the dead ones revive. With two waves of one
add up at once the state keeps the more damaged, which finishes the older wave first and, since scan
order is not stable, stops the split flipping between identical adds.

**Hardened Bark (62663) does not make the Snaplasher tankier.** Passive 62664 adds a stack (cap 99) on
every **direct hit it takes**, melee, ranged or spell, never a DoT tick (`ProcTypeMask` 139944, no
`TAKEN_PERIODIC`); damage shields (Retribution Aura, Thorns) never proc it (`DealDamageShieldDamage`
skips procs). 25-man: **64191** passive, **64190** stack. All stacks drop 4s after the last. Each is
**+10% `MOD_DAMAGE_PERCENT_DONE` (aura 79)**, plus −5% movement speed in 10-man only
(`MOD_DECREASE_SPEED`, aura 33; 25-man's 64190 has a scale aura instead): the DBC row is
`EffectBasePoints` 9 and −6 with `DieSides` 1, so both need the `+1`. It is a threat to whoever tanks
it, never a reason to stop damaging it, loose or not ([tanks](#tanks)): a strategy that withheld raid
damage from the Snaplasher is why the trio could never die together. It
sits at the cap for most of every trio wave, split or not: **7/25/43/61/78/99** stacks at +2/+4/+6/+8/+10/+15s (combat log). It swings
every 2.45s for **57-120k** on a non-tank and 22-50k raw on a DK tank who avoided 76% of them, so
whoever takes it off the tank dies (six deaths in two resets). Capped, it lands **18-52k** raw on the add
tank, against ~40k health on a DK and ~55k on a bear in form: one swing kills the DK from full, two in one
gap kill the bear, with four healers in range. Each add tank that held a trio wave to its end had Survival
Instincts, Frenzied Regeneration, Vampiric Blood or Icebound Fortitude up; deaths came with them spent
earlier (Icebound Fortitude in a Conservator or lasher wave; a bear's Barkskin and Frenzied Regeneration in
a lasher wave, all three once on a lasher pile 4s before the trio; Survival Instincts before or in the first
trio) or unpressed (Vampiric Blood), and once with Survival Instincts up, to two swings 2.4s apart. Left
to the class code, Pain Suppression, Guardian Spirit, Lay on Hands and Hand of Sacrifice mostly went to
DPS, healers and pets (a Felguard's Guardian Spirit at 0:07), so none was ready for the trio; the add tank
got Lay on Hands outside the trio or right after a soulstone rise, and once each Pain Suppression and Hand
of Sacrifice after a soulstone rise, dying under both. Cast alongside his own buttons, externals overlapped
them (19.5 of 20s in one wave) and he died bare 5.5s after the last ran out, the Snaplasher at 8%. Two
trio waves can come back to back, 60s apart, and the second outlasts a bear's 3-minute buttons: it gets
Barkskin alone, an accepted loss (user): holding damage off the Snaplasher for a later burn would
break the trio sync. A lasher a Gift healed back beside the Snaplasher kills him with buttons up:
6.5-8.5k swings between its 20-31k ones killed a bear under Survival Instincts and Frenzied Regeneration.

**A damage dealer near the add tank's threat on the Snaplasher moves to a sibling**
(`ShedSnaplasherThreat`, not yet verified in a pull). The generic `threat` strategy is never added
(`AiFactory`), so nothing else stops a bot overtaking. At `ULDUAR_FREYA_SNAPLASHER_THREAT_SHED_PCT`
(80%) of the living add tank's threat the pick becomes the healthiest non-suppressed sibling, returning
under `_THREAT_RETURN_PCT` (60%); aggro flips at 110% in melee. The tank gets
`_SNAPLASHER_TANK_LEAD_MS` (5s) alone on a fresh one, since a ratio cannot cover the opener. Damage
moves, none is withheld: with no sibling to hit, or after the head start with no living add tank that has
threat on it (dead, or risen and not yet taunted it), the pick stands. The ratio ignores the main tank,
whose stray threat (a Consecration, a chain) would keep the raid off a loose one; it ignores who holds it
too, so a damage dealer who rips it off a living add tank leaves the others shedding and his death
doesn't hand it to the next one while the taunt cools down.

**Storm Lasher needs nothing.** Generic interrupts stop Stormbolt (62938, 1.5s cast: 12 of 13 in one
pull); Lightning Lash (62939), its bigger hitter, is instant and cannot be interrupted.

**The Ancient Water Spirit's Tidal Wave is the trio's one real cone.** `62936` is `EffectRadiusIndex 23`
= **40 yd**, base 9,250-10,750 with a knock-back, fired **3 s after** the spirit's charge `62935` while
it carries the 3,000 ms `62655` aura, so the charge is the telegraph. Its `spell_cone` entry is narrow
(about 20°), which makes stepping off the line cheap; re-read the DB value before building on the exact
angle. Median victims per cast went 1.0 → 5.0 once the raid tightened, 135,394 → 342,391 damage.

## The Conservator wave: Grip and spores

**Conservator's Grip (62532) pacifies the whole raid.** `APPLY_AREA_AURA_ENEMY` + `MOD_PACIFY_SILENCE`
at radius index 28 = 50000 yd, cast once 6s after engage with no repeat, so it cannot be outranged and
lasts the whole wave. Pacify blocks melee swings as well as casts: tanks lose their damage and their
taunt exactly like casters.

The only counter is Potent Pheromones (64321, the id that lands on players; 62541 is the spore's own
aura), a **6 yd** ally aura on a Healthy Spore. Measured raid uptime is **30.7%** for the pheromones
against **8.2%** for the Grip, which is why the spore node sits at `ACTION_RAID + 2` rather than over
the hazard dodges: the shelter is worth holding, not worth dying for.
The Conservator summons the spores itself (62566, whose 8s period the core corrects to **2s**,
`SpellInfoCorrections.cpp`, triggering directional summons 62582 / 62591 / 62592 / 62593 at radius index 9 =
**20 yd**), and they despawn after 24s, so they always sit 20 yd from the boss: **melee can never be sheltered
and in melee range at once unless the boss is brought to a spore.** They land front-left of its facing, so one
that stands still piles up to a dozen on one spot, and the spot it is parked on fades about 24s after it left
the place it dropped them from.

**Splitting the raid by compass quadrant was rejected on evidence, do not re-derive it.** The four
summons' `ImplicitTargetA` 82-85 are **caster-relative** (front-left, back-left and so on), not world
bearings, and the core only ever casts 62566 → 62582.

`FreyaTankAddsAction::ParkConservator` walks the Conservator onto a spore and holds it there, as
Ignis's construct tank does, with hysteresis at `ULDUAR_FREYA_SPORE_RADIUS - 1`. The spore is latched
by `ObjectGuid` for its life, because fresh ones keep appearing 20 yd from wherever the boss is and
re-deriving can flip the destination mid-walk. Melee target **that** spore: `GetFreyaConservatorSpore`
keys off the Conservator, never the calling bot, so tank and melee resolve the same spore without
communicating. Their own nearest spore would oscillate: they gain the aura, the DPS node drags them
back to the boss, and they lose it. Spores are searched within `ULDUAR_FREYA_SPORE_SEARCH_RADIUS`
(40 yd): their 20 yd plus room for the boss dragged part way to one.

Ranged and healers take the nearest spore **with room**, fewer than `ULDUAR_FREYA_SPORE_CROWD` (6)
inside its 6 yd: nearest outright is the same spore for all of them, the parked one, and put 18 of 25
bots on it while four others held one bot each, with this wave's two big hits 8 yd wide. A spore with
an Unstable Sun Beam inside those 6 yd is skipped too: the pool is 5 of the 6, and a bot sent there
parks in it for its ten seconds. Order is roomy and clean, then clean, then nearest; sheltered and
burning still beats pacified. A spore whose stand a live Nature Bomb covers, or whose walk crosses one, is
out for everybody, a Nature's Fury carrier too: six pacified seconds cost less than the bomb, and the spore
just emptied by one is the nearest free one. Bombs meet spores only once the stacks drop with a Conservator
alive, so in [the burn](#the-burn-under-a-conservator-sixth). No latch is needed, since the trigger stands
down once the bot holds the aura. Tanks are excluded: the add tank arrives by dragging the boss there, and the main tank holds
Freya on her anchor. The trigger finds the Conservator by entry, not through `find target` (this bot's own threat list):
a pacified bot that has not hit it yet is exactly the one that needs a spore. `GetFreyaTargetSpore` is
that whole rule, and **the trigger and the action must both use it**: deriving it twice let the LOS-filtered `"nearest npcs"` wake a bot for one spore while
the unfiltered grid search walked it at another.

**Never aim a bot at a creature's centre.** It is inside the model's collision, so the bot never
arrives, `IsDuplicateMove` rejects the repeat from the second tick on, and the tick falls through to
the DPS chase, which walks the bot back out of the aura: 840 of 1865 spore move requests in one pull.
Bots stop at `ULDUAR_FREYA_SPORE_STAND_RANGE` (4 yd), and the trigger also stands down inside
`SPORE_RADIUS - 1`, since the aura lands a moment after the bot is inside 6 yd.

## The burn under a Conservator sixth

**When the sixth wave is an Ancient Conservator, the raid burns Freya while it lives** (user's choice, on
[trial](#test-runs)); any other sixth wave is cleared first, like the first five. Three recorded guild kills do
it. She can die at any stack count, and 25 stacks cost less in healing than the Conservator's health costs in
time.

`UpdateFreyaBurn` keeps `FreyaBurnState`, on while a Conservator lives, no other add does, and the stacks are under
`ULDUAR_FREYA_STACKS_WITH_A_WAVE_TO_COME`: 45, its own 25 plus the 20 a wave still to come holds at least. Not 25,
since an add that despawns keeps its dose on her. It ends with the Conservator, not with the stacks. While on:

- **Everything goes on her:** burst and Bloodlust open, the Conservator leaves the DPS priority (the Gift stays first),
  Misdirection and Tricks go to Freya's holder, and the add tank's buttons and externals are released, no trio
  being left to save them for.
- **The raid shares one spore spot** (`freya.burnspore`), a place rather than a creature since spores pile up there.
  It moves once no spore within 2.5 yd still has Auto Grow (62559, lost 2.2s before the despawn), a bomb lands within
  `_NATURE_BOMB_CLEAR_RADIUS`, a beam covers it with a clean spore elsewhere, or she has stood over 12 yd off it 6s
  after the pick (a player tank's own place). The next is the newest spore, clear ones first: about 20 yd every 22s.
- **Each tank stands 5 yd past the spore, on the line from his boss through it** (`HoldOnBurnSpore`). A chasing boss
  stops 4-7 yd from a still tank, so both end within about 2 yd of the spore, in cleave of each other, with the
  tanks in cover. A tank won't walk into a bomb or a beam. The main tank's walk home stands down, and his bomb
  escape prefers the spore's side.
- **Melee stand behind her inside the cover** (`GetFreyaBurnMeleeSpot`): 3.5 yd from her, 117° off her facing, at most
  5 yd from the spore, waiting in cover while she walks. `freya burn stand`, `freya burn reach guard` and `freya burn
  tank stand` hold set behind, the step out of her hitbox, reach, charges and tank face: set behind's flank lies
  outside the cover, and it and the spore node undid each other (a median 100 and 138 melee orders a Conservator
  sixth). A melee bot on a Gift, under Nature's Fury or with a beam on the spot falls back to the ranged spore rule.
  No melee bot walks to a stand under a live bomb or past one.
- **While she stands off every spore, melee take the Conservator instead** (`freya.burnapart`: over 12 yd off the
  shared spot 6s after the pick, no spore nearer her; until she stands by one), as in any other Conservator wave,
  and a rogue's Tricks go to its tank. A player tank can hold her there all burn, and melee sent at her would be
  pacified each time they left the spore. Ranged stay on her.

## Spreading hazards: Nature's Fury, Sunbeam, Nature Bomb

**Standing in one ball doubles what scales with tightness.** A wipe at nearest-neighbour **0.6 yd**
(against 1.3 in a kill) took **1163k** a minute against 899k: Sunbeam 271k against 137k, Nature's Fury
157k against 56-105k, 12.5 victims a beam against 4.5-5.0, 8.0 raid members inside 8 yd against 5.0.
Ground Tremor, which nothing dodges, stayed flat at 222-243k, so the fight did not get harder. Seven
bots died inside 85 ms when a Ground Tremor landed on a raid ground down by a Sunbeam on 16 and five
Nature's Fury ticks. The kill after the fixes below: **729k** a minute, Nature's Fury **35k**,
nearest-neighbour **1.31 yd**.

Nature's Fury and Sunbeam are both `EffectRadiusIndex 14` (8 yd) and not hard-mode.

**Nature's Fury** (62589 / 63571) is a 10s mark the Conservator throws every 14s at a random player
within 100 yd. Its only effect is a 2s periodic trigger, so it fires **five** times, 8 yd around the
carrier (victims a median 2.3 yd out, none past 9.1). `freya nature fury bail` (`ACTION_RAID + 4`, over
the spore node that would walk the carrier straight back) runs it to the nearest spore with nobody else
inside the splash; shelter groups sit 15-45 yd apart, so arriving clears it and keeps the pheromones.
No free spore means open floor and the Grip: ten pacified seconds beats five volleys into the raid.
Tanks never bail: whatever they hold walks after them. The carrier aims
`ULDUAR_FREYA_NATURES_FURY_CLEAR` (11 yd) clear of the raid, past the splash, since landing on its edge
gets a 2 yd step that combat movement undoes. The spot is latched (`bailSpot`, 3 s ceiling, about the
walk to the next spore): allies drift, so re-derived each tick it lands a yard along, and the re-issued
`MoveTo` kills the spline carrying the mark out.

**Sunbeam** (62623 / 62872) is a **1.5s** cast on a random threat-list target every 15-20s, 8 yd at
that target's feet when the cast **ends** (`Spell::SelectSpellTargets` runs from `Spell::cast`), so the
target cannot dodge its own beam and only the bots around it can move. `freya step out of sunbeam`
(`ACTION_RAID + 4`; trigger at `ULDUAR_FREYA_SUNBEAM_AVOID_RADIUS` 11, aim at `_CLEAR_RADIUS` 13, latch
1500 ms = the cast) does that for ranged and healers only: melee and tanks cannot give up a second and
a half and lose little by staying, since 13 of one pull's 16 beams were aimed at a ranged bot or its
pet. Pets are targeted and cannot be repositioned: the worst beam landed because a hunter pet ran
15.3 yd into the raid mid-cast, and 15 of its 16 victims were clear of 8 yd when the cast began.

**Nature Bomb** starts 5s after Attuned to Nature drops and repeats every **18s** to the end, one bomb
at each of `urand(7,10)` players **within 70 yd** in 25-man, 3-4 in 10-man (`EVENT_FREYA_NATURE_BOMB`).
Damage 64587 is 5850-6150 in **10 yd** with **no difficulty entry**: 64650 is a separate, higher-damage
Nature Bomb at the same radius, and `spelldifficulty` carries no row for either. The marker is GO
**194902**, summoned in the bomb creature's `Reset()`; the creature itself is banished and never
reaches the npc lists. It goes off **6s** after it lands (`boss_freya_nature_bomb::UpdateAI` fires at
`_explodeTimer >= 11000`, but the branch under it snaps the timer from 5000 to 10000), matching the
trace: first sighting 6.0s before the blast (5.9-6.1, n=42).

**The bomb escape** rings outward to a spot clear of *every* bomb inside
`ULDUAR_FREYA_HAZARD_SEARCH_RADIUS` (30), because a volley drops one on each of the stacked melee and
`FleePosition` is no answer to it ([pitfalls](../../engine/pitfalls.md#movement-that-silently-no-ops)).
It keeps `ACTION_RAID + 4` (a bomb hit costs more than a few pacified seconds), and melee re-converge
afterwards on the parked spore. In the reference kill, 54 bombs in 7 volleys landed **17 hits**, with
a median escape latency of **0.65s**.

- **Latched** (`bombSpot`, ceiling `ULDUAR_FREYA_NATURE_BOMB_LATCH_MS`, 7000), since it triggers at
  AVOID (11 yd: the blast plus the bot's own reach) and aims at CLEAR (13)
  ([oscillation](../../engine/raid-mechanics-lessons.md#movement-that-oscillates)): re-derived each tick it
  answered a bot on the rim with a 1.9 yd hop that `reach melee` undid, 1231 escape/closer flips in a
  109s bomb phase, melee walking 400-530 yd of path to finish 25 yd away.
- **The latch outlasts the 6s fuse.** At 3000 ms, and releasing on arrival, it let the 11 yd trigger
  go quiet at 13 yd out: 51 victims walked back into a live blast a median 5.3s in, moved by the escape
  itself (40), `reach melee` (32) and `reach spell` (20). The trigger now reaches
  `_HAZARD_SEARCH_RADIUS` with `isUseful` narrowing it to the blast plus the latch window.
- **Melee aim for Freya's reach.** The first sweep for melee accepts only spots within
  `GetMeleeRange(freya) − 1` of her, a yard inside since she may still be walking after the tank. Arrived, while a bomb still covers `bombOrigin`, a melee bot in
  reach returns false and swings; out of reach, once Freya stops moving, it re-sweeps for an in-reach
  spot (every `ULDUAR_FREYA_MELEE_REACH_RETRY_MS`, 500); otherwise it holds, since `reach melee` would
  walk it back through the blast. A held bot casts nothing (`Engine::DoNextAction` stops at the first
  action returning true), so ranged and healers never hold, nor any blanket hold shell: with a bomb up,
  bots sit 10-14 yd from one **34%** of the time. The old unconditional hold kept 1 of 9 melee in
  reach for 7s with Freya 12 yd clear; phase 2 melee reach share was 37-60%. Not yet verified in a pull.
- **No walk crosses a live bomb.** The re-sweep takes only a spot whose straight walk stays `_AVOID_RADIUS`
  from every live bomb; none means hold. Unchecked, it picked the in-reach spot past the bombs: 10 of 20
  25-man bomb deaths in 36 pulls were melee it walked back through from 13-17 yd, the fuse running out
  mid-walk. The first escape prefers such a walk too (bombs already covering the bot excepted), in reach,
  then anywhere, before the crossing sweeps. Since: 1 of 12 melee escapes walked into a live bomb (14 of 28
  before), no bomb death walked in, the burn held (78-90s, melee 50.8-57.6k/s).
- **The bomb's plant blocks every sweep for 5s.** GO 194902 is display 391 `G_PulsatingPlant.mdx`, ±2.4 yd
  wide and 0.74 yd tall, solid until the bomb script sets it `GO_STATE_ACTIVE` 5s in (`GameObject::SetGoState`
  → `EnableCollision`). The collision check casts at the bot's half height, so from a short bot, or one on a
  slope, standing in it every ray hits the plant and every sweep, the straight step included, returns nothing
  ([pitfalls](../../engine/pitfalls.md#movement-that-silently-no-ops)): over 40 pulls 86 escapes were ordered
  5.0-6.0s after the landing against 6 at 4.0-4.5s, gnome casters the most, and they made 6 of one window's 7
  bomb deaths. With the collision chain empty the escape re-runs its in-reach walk-clear, walk-clear and
  `_AVOID_RADIUS` + 1 sweeps on the static floor (`FindFreyaStaticFloorSpot`, `ValidateStaticFloorPoint` per
  point) before the straight step. The main tank's escape has no such fallback: a
  bomb landed at his feet once in those pulls.
- **Fallbacks.** Where overlapping bombs leave nothing clearing the full margin it takes AVOID + 1
  (without it: false on 164 of 394 attempts, 77% with 4+ bombs in range). Below that it clears the
  blast itself (`_BLAST_RADIUS`, 10), then walks straight out of the circles covering the bot, on the
  bearing away from their centre: returning false left bots in a blast for the whole fuse, 15 times in
  one pull, one dead at 100% with a bomb at 0.0 yd.

**Every escape routes around all three hazards** (`GetFreyaEscapeHazards`: bombs at CLEAR, beams at
`_SUN_BEAM_CLEARANCE`, low lashers at `_DETONATE_RADIUS`). A bot whose escapes read only their own kind
is handed back and forth: **30%** of bomb destinations landed inside a beam and **61%** of beam
destinations inside a bomb; with a low lasher up, **67-81%** of melee beam dodges ended in its blast, and
with a beam up 15-34% of the melee lasher bails inside its 8 yd, 10-13 such flips a pull, killing 20 melee in one
window, 3-6 at once. Each falls back to its own hazard alone before giving up: somebody else's hazard beats your
own. The lasher bails (`StepOutOfBlasts`, melee and back line) route round live beams and bombs too.
The beam dodge's and the bails' latches hold only while their spot is the bot's
last `MoveTo`, so neither idles a bot the other has walked off.

**The lasher third counts only lashers under `_LASHER_BAIL_PCT`, and tanks never pay it**
(`GetFreyaEscapeLasherPositions`); a melee bot's spares the low lasher chasing it, as its bail does. A
beam exit has no other reason to know the pile is there: a Sunbeam during a lasher finish sent five of
the back line to one point 9-10 yd from lashers at 5-9%, and three died. When nothing clears both, the
step-out drops the bombs before the lasher: a bomb is a 6s fuse on a spot the bot can still walk off, a
lasher under 15% is not. Since: 0 of 47 back-line beam escapes with a low lasher aimed inside 15.5 yd of
one (nearest 18.4). Melee were left out as "the lattice again", but these are the blasts their bail walks
them out of anyway.

**The main tank answers a bomb by moving Freya** (`freya tank nature bomb`, `ACTION_RAID + 4`), since
bombs land at players' feet and the melee stack is on her: **23 of 48** landed within 10 yd of her, her
melee ring sat in a blast **34%** of the bomb phase, melee uptime within 5 yd ran **7-18%**, and raid
damage halved, 136k/s before the first volley against 68k after. A tank that ate them took **55,569 over
10 hits**, second-worst in the raid. Assist tank 0 is excluded, since stepping out would lift the
Conservator off its spore. The spot uses `FindNearestPositionClearOfHazards`'s `preferNear`, aimed at
the far side of Freya from `GetFreyaRangedCampAnchor`: it only reorders spots the same walk away, so the
tank never takes a longer trip or drags her toward the back line. Melee re-close on the generic `reach
melee`, except into a live bomb ([movement guards](#movement-guards)). The reposition latches for at most
`ULDUAR_FREYA_TANK_BOMB_LATCH_MS` (3 s): enough to walk the clearance at 7 yd/s, short enough that a tank
stopped on the way doesn't hold Freya still for a whole volley. It holds only while his last `MoveTo` is
that spot (not yet verified in a pull): once the hold's walk home replaced it, the escape sat idle 1.8s
with him inside `_AVOID_RADIUS` of six bombs.

**The drag clears Freya, not only the tank** (not yet verified in a pull). She stops in reach 6-7 yd
in front of him, so clearing him alone left her **5.9-8.2 yd from a bomb** in 3 of 4 volleys, her
melee ring in the blast, 1-2 of 9 melee in reach for 7-8s, and once (bombs 13.3 yd from him, 7.2 from
her) he never moved. The trigger also fires on a bomb within `_AVOID_RADIUS` of Freya while she is on
him, and the first sweep accepts a spot only if her predicted stand, `F' = S + (F − S)·min(1, gap/|F −
S|)`, clears every bomb by `_CLEAR_RADIUS`. Failing that he clears himself as before, or, with only her
ring covered, stays put rather than hop for nothing. Her end spot can sit past the tank's own search radius, so
bombs are searched out to `_HAZARD_SEARCH_RADIUS` plus her gap plus `_CLEAR_RADIUS`.

**That preference needs a leash.** A volley every 18s with Freya walking after her holder random-walks
her in one direction all pull: she once finished **100 yd** east, at Z 419.9 down the slope toward the
water, the melee ring and half the raid strung out behind her. Past `ULDUAR_FREYA_TANK_LEASH` (20 yd)
from `ULDUAR_FREYA_TANK_ANCHOR` the `preferNear` flips to the anchor, and `freya tank hold freya`
(`ACTION_RAID + 1`, under the escape, which must still be able to leave the leash) walks her home,
only for the bot she is hitting, and waits while a live bomb lies within `_CLEAR_RADIUS` of the anchor or
`_AVOID_RADIUS` of the walk (since: none of its walks into a live bomb, 2 of 2 before): the walk home once
took the main tank onto the anchor's bombs, the escape idle on that stale latch until 0.9s before they
blew, 100% to 11%, and Freya's next swing killed him. It walks onto the anchor itself, since she stops a
boss length short in his reach anyway, at `MOVEMENT_COMBAT` so a volley still outranks it, latched for at most
`_TANK_HOLD_LATCH_MS` (3 s) because a re-issued `MoveTo` clears the walk it repeats. The
anchor **(2360.0847, -43.1235, 425.333)** is navprobe-verified on `--nav 0x09`: 0.52 yd from the
nearest poly, `UpdateAllowedPositionZ` 425.333, and a 12 yd ring around it 8/8 on mesh.

**Known-open:** Nature Bomb, Unstable Energy and Sunbeam deaths (7, 5 and 3 over 30 pulls) are not
root-caused; the lead is the camp's walk back ending in a live beam.

## Tanks

The main tank gets Freya, plus the Storm Lasher (below); assist tank 0 works down
a ladder: Snaplasher (the Hardened Bark sink) > Ancient Conservator > highest-health non-suppressed trio
member > a lasher standing next to it > Freya.
Generic `TankAssistAction` is zeroed for **every** tank all encounter: gated on "the ladder has
something", it let generic assist through on a pure lasher wave, and the off-tank walked the wave into
the raid stack.

The trio rung picks the **highest-health** member on purpose: tank damage is invisible to
`GetFreyaTrioAssignment`, which counts only DPS, so aiming it at the member furthest from the floor
makes it help convergence. It is percent-based like every sync threshold, and sticky by
`ULDUAR_FREYA_TANK_TRIO_SWITCH_PCT` (5) so the tank's own damage does not swap it every few ticks.

The add tank taunts the **Snaplasher and Conservator only**; the rest of its ladder is borrowed for
damage. Taunting Freya would fight a human main tank whose raid roles are set differently. Lashers have
their own pickup ([below](#detonating-lasher-waves)).

**The add tank's cooldowns and the healers' externals wait for a stacked Snaplasher** (user's choice),
since every add-tank death came with them spent earlier or on someone else
([Hardened Bark](#the-trio-wave)). Verified, one layer at a time: he stood bare 1-12s a
trio wave (9-30s before), and one add tank died to the Snaplasher in six pulls (1-2 a pull before). `freya
add tank defensive hold` blocks the class nodes' tank cooldowns (`HeldTankDefensiveNames`) for assist tank 0 while
Freya is not on him, above `ULDUAR_FREYA_ADD_TANK_DEFENSIVE_LAST_RESORT_PCT` (25%), or
`_ADD_TANK_LASHER_LAST_RESORT_PCT` (50%) while a lasher attacks him (user's choice):
at 25% under a lasher pile it killed bears from 66-100% in 1.7-6s with Barkskin, Frenzied Regeneration and
Survival Instincts held, the last resort coming at most 0.3s before the killing Flame Lashes. `freya add tank
external hold` zeroes healers' class Pain Suppression (a disc priest's own critical-health one shares the
name), Guardian Spirit and Hand of Sacrifice aimed at anyone but the main tank (user's choice) while an add
tank lives who is not holding her; Lay on Hands stays free. Both run only in the add phase, Freya in combat with
Attuned to Nature up and no [burn](#the-burn-under-a-conservator-sixth) on: the entry fallback sees her before
the pull too, and no trio comes once it drops. Both find Freya by entry
when `find target` misses her ([per-tick scan](#per-tick-scan)): a risen bear spent Survival Instincts at
43% that way.

Once a Snaplasher with `_ADD_TANK_DEFENSIVE_STACKS` (25, about 4s in) is on any tank, his buttons and the
externals hand over to each other. `freya add tank defensive` casts his `NextTankDefensive` (physical), which
waits out a running one, and any running external: a button off cooldown, or back from the rune gap an external
was spent in, landed on one in 3 of 11 trio waves (4.2-7.7s doubled), and a DK died bare 0.8s after both ran
out. Since, 0.0s doubled in six trio waves, though no button came ready under an external.
`freya add tank external` has a healer cast the first of Pain Suppression, Guardian Spirit or Hand of
Sacrifice it can reach unless he is covered (`IsFreyaAddTankCovered`, at any health; user's choice). Since, every
external landed on a health button or in a handoff, none on a damage cut, two overlapped 0.3-1.7s a wave, and he
stood on a health button alone 0.2-9.9s a trio wave (0-27.1s before):

- an external with `_ADD_TANK_EXTERNAL_LEAD_MS` (1.5s) or more left, so two overlap up to 1.5s: a healer
  mid-cast cannot start the next (the engine waits out a cast), and a bear died bare 1.1s after Pain
  Suppression ran out, Hand of Sacrifice's paladin having begun a Holy Light 0.1s before.
- his own damage cut running: Barkskin, Icebound Fortitude, Shield Wall, Divine Protection. A health button
  (Survival Instincts, Frenzied Regeneration, Vampiric Blood, Last Stand) cuts no swing, so it takes an
  external on top: held as cover, a bear died under Survival Instincts twice in one pull, one swing from 61%
  and from 43%, Pain Suppression and Guardian Spirit in hand.
- nothing of his running and a button ready and affordable now (`ReadyTankDefensive`), so his goes first; a
  human add tank's unpressed buttons hold them too. **Known-open:** so does one he cannot press yet, at any
  health (`ReadyTankDefensive` checks no form): a risen bear's Frenzied Regeneration or Survival Instincts in
  caster form.

Reach is spell range plus LOS, checked first: `CanCastSpell` passes an out-of-range target, and a paladin
healing from 40 yd tried a 30 yd Hand of Sacrifice 20 times. Notes `freya.adddef`, `freya.addext`: the button
cast, else `covered` or `none`, so the trace's repeat filter keeps a later cast of the same button.

**At 10-man two healers run dry by 3:30-4:30** (six of six pulls; 25-man's four keep 25-60%), so the second
trio wave's add tank dies on his last button, Frenzied Regeneration, with an external still in hand, and a
raid down to 5-7 still has Freya at 55-56% at Berserk (9 alive burned her in 2:45).

**Generic taunts must not cross the split.** A trio wave stands on Freya,
so a bear's `high aoe` Challenging Roar (a warrior's Challenging Shout alike) takes her off the main
tank: three Roars put her on the add tank for 3-6s each. A paladin's Hand of Reckoning falls back to
Righteous Defense on its target's victim, which taunts that member's attackers: aimed at the add tank
holding the Storm Lasher, it put the Snaplasher on the main tank for 40% of a wave. Neither caused the
add-tank deaths after them: Freya's hits were healed back first, and the 43k swing that killed a bear
from 95% is a capped Snaplasher's normal range ([Hardened Bark](#the-trio-wave)). `freya area taunt
hold` blocks both shouts for every tank all fight, and `freya righteous defense hold` blocks Righteous
Defense while the bot's target is on another tank, a rescue of Freya included; the lasher pickup's
direct casts skip both. A DK add tank has no area taunt.

**A bot main tank holds the Storm Lasher** (not yet verified in a pull). Unheld, the Storm Lasher and
Water Spirit spent **0%** of both trio waves on a tank and the Storm Lasher's swings did 73-75k a wave to
melee DPS, while the main tank took **1.3-1.5k/s** (lowest 68-71%) against the add tank's 5.0-5.2k/s
from the Snaplasher. He taunts it whenever it isn't on him, even under the sync floor, and attacks it
only in melee range and above the floor, else Freya, who stays on standing threat; walking to it would
drag her. Its swings and Stormbolt go to its holder; Lightning Lash picks a random target either way.
Not the Water Spirit: Tidal Wave charges its holder and fires a 40 yd knock-back cone, through the
melee stack and moving Freya. No DPS threat shed yet: add one (`FreyaShedsSnaplasherThreat`'s shape)
only if `--threat 32919` shows DPS keep pulling it. Mocking Blow counts as a taunt
([crowd control](../../engine/raid-mechanics-lessons.md#crowd-control-and-threat-on-adds)): Arms'
`piercing howl` once fell back to it, so the `hamstring` snare trigger made a warrior taunt a
Snaplasher at 64 stacks and die 270 ms later; it falls back to `hamstring` now.

**A Snaplasher on a non-tank is kited while it is slower, else the raid kills it** (user's choice;
verified at 10-man only). Nothing holds damage off it: it stays in the split under the sync rules.
`freya kite snaplasher` (`ACTION_RAID + 3`) runs on the bot it chases (`GetFreyaSnaplasherToKite`: its
victim, never a tank) only while its live run speed is below the bot's own (`GetSpeed(MOVE_RUN)` on
both, never a per-size constant), once it is inside its melee range + `ULDUAR_FREYA_SNAPLASHER_KITE_MARGIN`
(5 yd). The bot ring-sweeps to the nearest spot `_KITE_CLEAR` (10 yd) past its melee range, preferring
straight away from it, clear of the escape hazards, on a walk that never passes inside its swing;
`MOVEMENT_FORCED`, cutting a cast, latched `_KITE_LATCH_MS` (1 s). A melee kiter's trio pick becomes the
healthiest sibling (none left: the rest of the ladder), and `freya snaplasher kite reach guard` /
`behind guard` block its `reach melee`, charges and set behind ending inside that margin. One rule at
both sizes; the speeds differ:

- It runs **8.0 yd/s** (`speed_run` 1.14286) against a player's 7.0. The core applies the strongest
  slow times its stacks, so 10-man's 62663 puts it under an unbuffed bot from 3 stacks and stops it from
  20 (the rate clamps at 0). The raid's hits keep the stacks up, so its victim steps out and the raid
  kills it standing.
- 25-man's 64190 has no slow. The core slows a creature under 30% health 1.66% per % under 30 (integer
  percent; the Snaplasher is not snare-immune), which takes it under 7.0 at about 22%, the sync floor's
  wait included: only then is it kited. Above that it kills its victim and the next. A raid snare slows it
  too (2.40 at 96%), and the kite then runs as well.

A 10-man one at 0.00 stood 50s in one spot while its victims kept 16-22 yd off (10 kite orders). The three
it killed walked into its ~10 yd reach on other orders: two `freya nature fury bail` (above the kite) and a
healer's spore walk, none of which avoids it. **Known-open.**

The main tank neither taunts nor attacks a loose one: holding it with Freya he lasted 6s, then 20s under
Shield Wall. A risen add tank's ladder taunts it at once, stacked or not (a DK that did died 4s later).

**It replaced a hold** that kept every hit off a Snaplasher loose with no add tank alive until its bark
ran out, then let a tank take it. Holds ran 3-26s against 4s planned: auto-repeat, pets, lingering area
(`IsRaidAreaDamage` misses Starfall, a self aura) and chains `MULTI_TARGET_ACTIONS` lacks (Hammer of the
Righteous, Avenger's Shield, Heart Strike) kept the bark up, then hits no bot stops (an unholy DK's
Wandering Plague off diseases on the Snaplasher or anything within 8 yd of it, Seed of Corruption and
Living Bomb bursts). Meanwhile it killed a non-tank every 2.45s (12 and 5 in two pulls, against 8 and 13
with no hold), and one begun at 13% let its siblings revive while it sat held at 1-5%: the trio never died
together again, 4.5 minutes and Berserk.

**Threat redirect.** `freya redirect threat` feeds Misdirection / Tricks to assist tank 0 while the
Snaplasher or Conservator is up, otherwise (and in the burn) to whoever holds Freya, falling back to the group
main tank.
The hunter's three redirected Steady Shots go into what that tank holds (Snaplasher, else Conservator,
else Freya) and skip a trio member under the sync floor: shot into Freya they put the add
tank on her table and nothing on the Snaplasher's. `NPC_FREYA` is in `UldThreatRedirectMultiplier`'s block list,
so the class-generic main-tank node stands down. Tricks of the Trade redirects everything the rogue does
for 6s, so it gets no dump shot. Nothing helps against lashers, whose table is wiped
every 10s.

## Detonating Lasher waves

**No tank holds them past 10s, and no threat redirect holds them at all**
([crowd control](../../engine/raid-mechanics-lessons.md#crowd-control-and-threat-on-adds)). Every 10s,
on one timer for the whole wave, each casts Flame Lash, then `DoResetThreatList()` and charges a
uniformly random player within 80 yd; they spawn the same way after a 5s submerge, and one that finds
nobody inside 80 yd despawns and still counts as cleared. They run at **8.0 yd/s** (`speed_run`
1.14286) against a player's 7.0.

**The off-tank takes back loose lashers** (`TryFreyaLasherPickup`): assist tank 0, once its ladder is
past the Snaplasher, Conservator and trio, picks up lashers hitting a non-tank player. First Righteous Defense (40 yd) on the member most of them hit, unless Freya is on
that member; then Challenging Shout or Roar with 2+ loose inside 10 yd, only while Freya is farther than
10 yd plus her reach, or it pulls her off the main tank; then the class taunt (30 yd) on the nearest.
Taunts are 8s, inside the 10s reset; the class rotation's AoE threat holds them between. No new
movement: lashers walk to the tank, and the ranged pack focus follows the pile. In its first pull it
cast Righteous Defense on a player 5 times, 3-4 lashers each, all back on ghouls within 4s; off-tank
lasher time stayed 11.7-18.3% (11-20% before).

**No tank takes a lasher off a ghoul.** Ghouls held 58-59% of lasher time. The class chain taunts the
tank's current target, so it fired Hand of Reckoning every 8s at ghoul-held lashers and Righteous
Defense on the ghoul itself five times, dragging them into the melee stack and leaving both on
cooldown when two lashers killed a ret paladin at 1:45. `freya lasher taunt reserve` blocks the class
taunts (incl. Death Grip, Mocking Blow) for any tank whose current target is a lasher, the shouts all
fight ([tanks](#tanks)). The pickup casts directly and only for lashers on a non-tank player, so the
block skips it.

A `GROUP_LASHERS` wave is **10** of them, for **2** stacks each: in 25-man with three Elders up 261k health a
stack, the **worst rate in the fight** (Water Spirit 116k · Storm Lasher 174k · Conservator 197k · Snaplasher
218k). The wave is a survival check, not a DPS race.

**The wave spawns on top of Freya and stands still for five seconds.** `SPELL_SUMMON_WAVE_10` (62687)
is cast ten times at `EffectRadiusIndex 18`, so the pack appears **within 15 yd of Freya**, each member
`REACT_PASSIVE` and stationary for **5 s** before it picks a first target. That window is why a frost
trap is worth placing ahead rather than reacting once the pack moves.

Detonate fires in 15 yd **on death**: **62598** in 10-man (base 4162), **62937** in 25-man (base 6824),
both `EffectRadiusIndex 18`. Over six 25-man pulls: mean **6366** a hit, max **10582** (crit), victims
out to **15.5 yd** (the searcher adds object size at both ends), and **no falloff**.

**A stacked raid eats every blast whole, and that is the accepted trade**
([gather nodes](../../engine/pitfalls.md#movement-that-silently-no-ops)): **6.7-10.4 victims a blast** at a
median 0.7 yd nearest-neighbour (179 hits in 19 blasts in the reference kill), yet Detonate was only
**4.6-16.3%** of damage taken. Lasher melee and **Flame Lash 62608** are the bulk: effect 31
`WEAPON_PERCENT_DAMAGE` at base points 149, i.e. **150% weapon damage**, 13-17k a hit, the single
largest source in four of six pulls (463k-920k).

**Spreading past the blast was tried (`45d9a3e36`) and cost far more than it saved.** A 16 yd lattice
plus a multiplier zeroing `ReachTargetAction` and `CombatFormationMoveAction` cut Detonate to **1.9%**
of damage, but put the median bot **17.5 yd** from the nearest lasher (p90 **46**) against 3.7-10.2,
melee DPS on the wave fell to **21.6k** from 40.0-77.7k, **2 of 10** first-wave lashers died, and the
raid wiped at **1:53.9** against 2:06-4:01 camped. `ReachTargetAction` is every bot's only way back
into range ([pitfalls](../../engine/pitfalls.md#movement-that-silently-no-ops)), and
`FreyaSetDpsPriorityAction` nulls any lasher past a bot's reach, leaving it no add target at all; Eonar's
Gift then healed the survivors from ~5% back to ~65%.

**Nothing intercepts a fresh pack, and that is still open.** In the three bad waves the melee were
19-27 yd away and took **6.0-6.4s**, by which time 6-8 of 10 lashers had reached the camp, the pack's
kill rate had halved from **39.1 to 22.3-24.1 %hp/s**, and the whole raid was inside one blast. Melee
cannot win that race: they covered 11.4 of a median 29 yd in six seconds (**1.9 yd/s**, stuttering
through `reach melee` and mid-cast 19% of frames) while the pack crosses at 8.0. **A camp's distance from
the pack is an effect, not a cause:** the one clean wave (median **18.2 yd** to the nearest lasher, 18.5%
of the wave inside Detonate, 0 deaths, against 5.5-15.5 yd, 45-85% and 5-9 deaths) was clean because the
pack spawned 3.7-5.2 yd from the melee and seven of eight were in contact in **2.5s**. A pack spreads
over a 16.8-21.4 yd radius, so a spot 20 yd from its centroid sits on whatever walked out in front.
Asking the camp to walk out to 18 yd against every living lasher is a retreat from something faster
than a player:
one wave that never died had the back line walk **256 yd to net 19** while losing ground (20.0 → 17.3 →
14.3 yd), the camp destination wander **195 yd for 27 net** and fight `reach spell` all the way (**521**
camp move orders against 270), and ranged damage halve, **109.5k/s → 51.2k/s**, a ranged bot casting on
**21%** of moving ticks against **78%** standing. Eonar's Gift then lived **14.5s** rather than 4-8 and
took the five surviving lashers from 7-17% back to **60-68%**.

**Walking the back line off a submerged pack was tried and dropped** (user's choice). The gather walks it
on: in 10 of 30 waves at least half of the camp's orders in the 5s submerge ended nearer a lasher, at a median
2.2-6.2 yd from one. Over the first 30s after the wake, six waves kept the back line a median 4-6 yd from a
lasher and it took 116-514k lasher damage; the other 23 with the raid intact, at 10-24 yd, took 0-203k, 21 of
them under 90k. Distance at the wake alone does not decide: clean waves stood 2-7 yd off then too, and the
worst lost its Army at 5 ghouls to a Ground Tremor cast 0.5s into the channel. The trial walked a ranged DPS or
healer within `_LASHER_CAMP_STANDOFF` (18 yd) of a submerged lasher (alive and `REACT_PASSIVE`, its first 5s:
`IsFreyaLasherSubmerged`) to 18 yd from every one and held the gather until the wake. Over three windows it
cleared the back line (0-7 of 14 within 18 yd at the wake, 10-14 before) but left it a median 28 yd from the
Army's DK (21 before), out of the ghouls' reach (below): ghouls took 12 of the 36 lashers that woke onto it
(72 of 118 before), and its lasher damage did not drop (median 28k, 4 of 17 waves at 100k+; 20k, 9 of 42
before).

**Melee bail per lasher.** `freya lasher about to blow` (`ACTION_RAID + 3`) steps melee out of the blast
of the lashers that are nearly dead, the only warning this wave gives. A lasher under
`ULDUAR_FREYA_LASHER_BAIL_PCT` (**15%**) sits there a median **2.6s** (p25 1.5, p75 4.3) before it
detonates, 18 yd of walking, enough to clear 15 yd. Melee spend **26%** of the wave outside at that gate,
which is the price; it clears only the *low* lashers, because clearing all ten is the lattice again.
Tanks never flee the blast; they eat it. The gate is per lasher on purpose: the older `freya lasher pack
step out` asked for 3+ under 20% inside one 8 yd pack and fired once in six pulls
([pitfalls](../../engine/pitfalls.md#movement-that-silently-no-ops)).

**Nothing walks a bailed melee bot back in.** The bail stops at the blast's
edge, and `reach melee` re-aimed the bot at its target inside it: 559 of 862 melee Detonate hits over 16
pulls came after a bail and a reach back, and 33-57% of melee reach and set-behind orders in a lasher wave
ended inside a low lasher's blast, three in four of them for Freya. `freya lasher blast reach guard` zeroes
`reach melee` (by name: `Family::Reach` also holds a battle res's walk to its corpse) and charges, `freya
lasher blast behind guard` set behind, for a non-tank melee bot whose walk would end within
`ULDUAR_FREYA_DETONATE_RADIUS` + 1 of a lasher under the bail line: reach melee's stop on the bot's side of
its target, or either of set behind's flank points (3/5 π off its facing). The bot waits outside until that
lasher blows. Since: 2-11% of melee approach orders a wave end in a low blast (37-57%), 1-13 melee Detonate
hits a wave (40-65), none fatal, and melee damage over a wave's first 40s held (72-101k/s, 50-99k before).

**A melee bot doesn't bail from a low lasher chasing it** (`IsFreyaLowLasherChasing`: its victim, not rooted or
stunned). A bail in front of it never clears the blast, since each spot is 16 yd from
where the lasher stood and it follows: the victim hops 2 yd at a time, melee beside it bail along, the guards keep
the rest off and the ranged lose reach, so nothing finishes it. One at 13-7% lived 47s and dragged two DKs 90 yd
off, where Iron Roots killed the one whose Army the next lasher wave needed, out of heal range. Over 30 pulls 405
melee bails ran from the bot's own chaser, 134 of them with a trio member or the Conservator up, where a chase
also drags the lasher into that add's melee stack. Now its victim kills it first, ahead of every other add
(`GetFreyaLowLasherChasing`; with a trio or Conservator up too, user's choice), and the blast guards leave it out
for him, so he eats one Detonate; bystanders bail as before.

**The back line has its own bail, per bot**, since 15 of 22 deaths in those waves were ranged or
healers. Inside `_DETONATE_RADIUS` of a low lasher, `freya ranged camp` (`ACTION_RAID`) walks a ranged
DPS or healer to its own nearest spot `ULDUAR_FREYA_LASHER_CAMP_STANDOFF` (18 yd) from every low one,
through the melee bail's walk (`StepOutOfBlasts`: a latch of at most 3 s, since lashers die one by one
and a re-derived exit shifts a yard and restarts the walk; `MOVEMENT_FORCED`, cast interrupt, 16 yd when
nothing clears 18), never off the healthy pack. It stays on the camp node, under nova and trap, so a mage
roots what is chasing it before walking. Not yet verified in a pull. One shared computed spot, with each
bot stopping 6 yd short on its own side, sent bots between pile and spot to 12 yd: 80-100% of camp orders
aimed inside 15.5 yd, costing 48 back-line Detonate hits and three dead, where a back line 25 yd off a
ghoul-held pile took 0 of 70. A low lasher hitting a back-line bot runs with it at 8.0 yd/s, so this bail
can't clear it: every bot it passes bails again and stops casting (249 orders in three pulls, against 39 in
six), and the back line drifted to a median 57 yd from Freya; hence the ranged finish it first
([ranged focus](#detonating-lasher-waves)).

**Otherwise the back line gathers**, except while any lasher within `_HAZARD_SEARCH_RADIUS` is low (the
walk to the ball crosses its blast): then a bot outside them stays put. The camp is
`GetFreyaRangedCampAnchor`, the lowest-GUID living ranged DPS, so every bot picks the same one with no
shared state and a live bot is always on the mesh; anchored on each bot itself, the camp sat
23.8-35.7 yd from Freya and moved 27.5 yd between waves. It re-picks from the living, so it jumps as
bots die. `ULDUAR_FREYA_RANGED_CAMP_TOLERANCE` (10 yd) has to fit inside one AoE;
`_HEALER_CAMP_TOLERANCE` (15 yd) lets healers also cover the melee and the tanks, but not a lasher pile
the add tank holds far from the camp (next paragraph).
Tanks and melee are excluded: they are stacked on what they hit, and a tank that left would take Freya or the
Conservator with it. Bots stop `ULDUAR_FREYA_RANGED_CAMP_SPACING` (6 yd) short of the spot on their
arrival bearing, so the back line lands as a ring (aimed at the point itself they stood a median
0.6 yd apart). That cannot beat an 8 yd splash: twelve bots would need a 15.5 yd ring, a 31 yd ball, past
`Playerbots.SpellDistance` and wide enough to spread the pack the camp gathers. It stops the pile; the
sunbeam step-out answers the beam. The gather has no arrival latch: the trigger's tolerance stops the
churn, and a latch would swallow the re-aim when the anchor moves.

**A tank under lashers with no healer in reach gets the nearest bot healer** (user's choice). The
done pulls ran with it, but no `--reach` reading has judged it. The add tank's pickup tanks lashers
where they stand: in one window a bear add tank
spent 25% of his lasher time with no healer within `Playerbots.HealDistance` (38.5 yd; 8-13% in the two
before), and 5 of his 8 lasher-wave deaths had none in range (`--reach`). `TickFreya` elects on every bot
healer (`UpdateFreyaTankHeal`, per-ms memo). A tank holds lashers while one targets him and
`ULDUAR_FREYA_TANK_HEAL_GRACE_MS` (5 s) after, since his taunts win the pile back a few seconds after each
Flame Lash reset (gaps p95 3.8 s). Per held tank in GUID order, the nearest bot healer free to walk and not
sent elsewhere is sent, unless another healer, a real player included, is within `HealDistance` of him.
That test leaves out the sent healer, so he keeps the job once there; it ends when another healer reaches
the tank, the grace runs out or the lashers die, and the camp takes him back. While farther than
`HealDistance`, he runs `freya reach lasher tank` (`ACTION_RAID + 1`) to `GetFreyaTankHealSpot`: rings round
the tank at `HealDistance` minus `_TANK_HEAL_REACH_MARGIN` (3 yd), then `_RING_STEP` (6 yd) closer down to
18, turned in sweep steps from his bearing; the first spot `_LASHER_CAMP_STANDOFF` (18 yd) from every lasher
not chasing him, clear of bombs and beams, reached by a straight walk entering none of those circles (from
inside one, only outward), floor-validated and in the tank's line of sight. The reach test allows
`CONTACT_DISTANCE` over the ring, which float rounding overshoots on 47% of its spots. Latched
`_TANK_HEAL_LATCH_MS` (3 s), a failed pick retried after 1 s, `MOVEMENT_COMBAT`, never cutting a cast. The
walk yields inside a low lasher's blast, as it outranks the gather's bail (`ACTION_RAID`); otherwise the
gather stands down for him.

**A pack the ghouls hold gets walked to** (user's choice; verified only where a pull tested it). With
the camp drifting 30-43 yd off a pack held on Freya, 55% of ranged DPS samples had no lasher inside
`SpellDistance` and 54% sat on Freya; the pack was at 350% summed when the ghouls went, Eonar's Gift
took it to 521%, and 31 died. A held pack chases nobody, so the reach cap's blast worry does not apply.
While the ranged aim (`GetFreyaRangedLasherAim`, which targeting reads too) is ghoul-held
(`IsFreyaLasherHeldByGhoul`: its target is an Army ghoul, or a ghoul's target is it, covering the second
after each 10s wipe), a ranged DPS bot the ladder left on Freya with no lasher inside `SpellDistance`
runs `freya reach held pack` (`ACTION_RAID + 1`): a ring sweep to the nearest spot inside `SpellDistance`
minus `ULDUAR_FREYA_HELD_PACK_REACH_MARGIN` (3 yd, so a lasher shuffling on its ghoul doesn't put it
back out of reach) of the focus, at least `_LASHER_CAMP_STANDOFF` (18 yd) from every living lasher and
clear of bombs and beams; latched (`_HELD_PACK_LATCH_MS`, 3 s, about 20 yd of walk), a failed sweep
retried after `_HELD_PACK_RETRY_MS` (1 s), `MOVEMENT_COMBAT`, never cutting a cast. No such spot leaves
it on Freya. The gather stands down for ranged DPS meanwhile, or it would pull them back out of reach;
healers keep gathering, and the bail still runs.

**Crowd control.** Node order is melee bail (`+ 3`) → nova · trap · army (`+ 2`) → camp (`ACTION_RAID`),
since a dead bot does no crowd control. The gather is the lowest-value thing a bot does here: it sits
under the spore node and the tank ladder, and moves at `MOVEMENT_COMBAT` so the bomb and beam escapes
stay above it.

- The mage novas on **self**, not through the class `frost nova` node, which gates on the *current
  target* within 10 yd and so never fires for a ranged mage: it wants `ULDUAR_FREYA_FROST_NOVA_MIN_LASHERS`
  (2, so a lone lasher the mage is already killing doesn't spend the cooldown) inside `_RADIUS` (10 yd),
  and holds the full **8s**: no DR on the add, no damage break
  ([crowd control](../../engine/raid-mechanics-lessons.md#crowd-control-and-threat-on-adds)). Listed
  ahead of the trap, so a hunter next to the mage drops its patch under an already-rooted pair.
- **Every** hunter traps with a lasher inside `ULDUAR_FREYA_FROST_TRAP_ARM_RANGE` (20 yd), at its own feet,
  where the lasher that picked it is heading anyway, so the patch arms first. Frost Trap 13809 lays 13810:
  10 yd, 30s, **-50%**, taking a lasher to 4.0 yd/s, the only thing that makes one slower than the raid.
  It lands because Detonating Lasher has **no `creature_immunities` row**. `FreyaLasherTrapReserveMultiplier`
  zeroes Explosive Trap for the wave: traps share a **30s category cooldown** and only one may be down.
- `freya summon army` opens Army of the Dead on the wave. Its ghouls AoE-taunt through **43263**, **15 yd**
  round each ghoul, whose script filters only `isWorldBoss()` targets, so **cast on time it is the wave**:
  the only thing that takes a lasher off a bot at all. They spawn on the DK, so they take a lasher
  that woke onto a back-line bot only while the back line stands near him: within 22 yd of him at the wake,
  61 of 71 such lashers and 1 of 23 waves with 100k+ lasher damage on the back line over the next 30s;
  farther, 11 of 47 and 8 of 18 (windows 14-21). Ghouls holding 7-10 of 10 lashers by +5.5s let through
  **0.3k and 15.7k** of lasher melee and Flame Lash; cast 6.1s late, 102k and a death; not cast (spent on
  Auriaya), **416k in 20s** and five dead. Deliberately neither named `army of the dead` nor a
  `CastArmyOfTheDeadAction`: the base gate matches the name, and the Ulduar burst window, which holds the
  whole add phase, the class. Without it a wave runs the raid: ghouls on **4%** of lasher time against
  50-61% with a working Army, **920k** and 7 deaths, and Eonar's Gift healed the unfinished pack from
  ~18% to ~66% each.
- **The Army is cast at the back line** (user's choice). While a lasher of the uncovered wave is still
  submerged (`HasUncoveredFreyaLasher(…, true)`), the non-tank bot DK whose turn it is, Army ready and free to
  walk, runs `freya army walk` (`ACTION_RAID + 2`) to `GetFreyaArmyWalkSpot`: `ULDUAR_FREYA_ARMY_CAMP_STOP`
  (5 yd) from the camp anchor on his side, turned in sweep steps off live beams and bombs. The cast waits
  until he is within `_ARMY_CAMP_REACH` (8 yd) of the anchor and stands still (`CanCastSpell` refuses a
  moving caster). `MOVEMENT_COMBAT`, so escapes win and `reach melee` waits; latched up to
  `_ARMY_WALK_LATCH_MS` (5 s, the submerge) while the spot stays within 8 yd of the anchor. At the wake, with
  no anchor, rooted, or as a tank he casts where he stands; a walk with no path casts at once. Before it the
  turn DK stood 9-40 yd off the anchor at the spawn (median 23) and cast within 8 yd of it in 7 of 162 waves;
  since, in 102 of 118, a median 3.1-3.6s after the spawn (1.6-1.7), with ghouls on 87-88% of the lashers
  that woke onto the back line (49-56%) and 4-8 back-line deaths a window to the wave's lashers in the 30s
  after the wake (19 in the window before).
- **One Army per lasher wave** (`IsFreyaArmyTurn`, `HasUncoveredFreyaLasher`). There are two lasher waves,
  one per random set of three, 1-5 min apart, and 42650's 10 min cooldown (6 with Night of the Dead)
  outlasts the gap, so one DK never covers both. The lowest-GUID in-combat bot DK with it ready casts.
  Every DK holds while any DK, a human included, channels Army or has a living ghoul: ghouls re-taunt
  every second (43264) for their 40s, so they also hold a wave arriving while they're up.
- **A wave stays covered after its ghouls expire.** Lashers and ghouls share the map's creature GUID
  counter, which only rises (wave-1 lashers 2047-2056, their ghouls 2057-2078, wave-2 lashers
  2338-2347), so a per-instance `RaidInstanceState` mark of the highest ghoul counter seen tells a covered
  lasher from a new wave. Without it the second DK spent Army at 0:59.9 on one lasher at 4%, leaving the
  second wave none. An Army cut before its first ghoul moves no mark, so the next DK still casts.
  `TickFreya` writes the mark from every DK's ghouls, its own included, on a bot DK that sees Freya alive
  with lashers up; `HasUncoveredFreyaLasher` reads it through `FreyaArmyStateOf`, as 0 outside a live
  pull or 1 s after its last refresh.
- **Nothing of ours cuts or starves the channel.** Army costs a rune of each kind and `CanCastSpell`
  ignores runes, so the rotation spent each one as it returned and Army landed 10-11s late:
  `FreyaArmyRuneReserveMultiplier` zeroes rune spenders for the DK whose turn it is (runic power still
  runs). **Known-open:** the reserve starts at the spawn, so a rune spent in the seconds before still
  delays it: second-wave Armies landed a median 4.5s after the spawn (first waves 1.6s), most after a
  `FAILED` first try. The trigger waits out a Ground Tremor cast (2s at most); `freya ground tremor hold
  cast` skips Army, since ghouls already out outlive the Tremor's cut; `FreyaBotCannotWalk` is true while
  channeling, so all six escapes stand down for the 4s, where the melee bail had cut one after a single ghoul.

**Ranged focus** is `GetFreyaLasherPackFocus`, the lasher with the most lashers within
`ULDUAR_FREYA_LASHER_PACK_RADIUS` (8 yd), lowest GUID on ties, or evenly spread lashers split the raid's
AoE across two piles and fire neither: `AoeTrigger` counts attackers within 8 yd of the ***current
target***, not the bot, so pointing at the middle of a pile is what makes class AoE fire at all, and
`_MIN_COUNT` (3) is `MediumAoeTrigger`'s threshold. A focus past `SpellDistance` gives way to the nearest
lasher in reach, since walking to it walks into its 15 yd blast; the two converge as lashers close.
Below `_FINISH_PCT` (20%) with 3 up, `FreyaLasherFinishAoeMultiplier` shuts non-healing AoE off inside
`_PACK_CLEAR` (16 yd, one past Detonate) and `GetFreyaRangedLasherFocus` (lowest health, GUID ties,
self-stabilising) picks them off one at a time so the blasts stagger. Both read
`GetFreyaFinishingPackNear`, measured from the **pack's** centre. That conjunction held **once in six
pulls**: lashers scatter and die one at a time.

**A low lasher hitting a player comes first** (`GetFreyaLowLasherOnPlayer`):
a ranged DPS bot's lasher pick is the lowest lasher under `_LASHER_BAIL_PCT` whose victim is a player and
that sits inside `SpellDistance`, ahead of the pack focus. The bails and the melee guards hold everyone
outside such a lasher on the premise that it blows in seconds, but off the pile nothing aimed at it: with
one in reach, 11-52% of the ranged in reach shot another lasher and 0-40% shot one, and 12 of them stayed
under the line 8s or more in three pulls (6 in six before). Eonar's Gift healed four of them back to
65-75%, and they ran loose through the trio wave, which outranks lashers, killing 10 healers and ranged.
Ghoul-held ones are left to the pile's AoE: they blow a median 3.2-4.2s in. Ahead of the Gift (user's
choice) it takes only one hitting the back line, a ranged DPS or healer (`backLineOnly`), one or two casts,
except while the trio is locked, since a Gift heals it back to ~65%: with one in reach and a Gift up, the
ranged in reach went from 54% on the Gift and 21% on that lasher to 36% and 44%.

**A lasher tail outranks the trio for ranged DPS** (user's choice). While a
trio member lives and the living lashers sum under one lasher's maximum health (`IsFreyaLasherTail`), a
ranged DPS bot's lasher pick above goes ahead of the trio slot until a trio member drops under
`ULDUAR_FREYA_TRIO_SYNC_WINDOW_PCT`; out of reach it falls through to the trio.
The 60s timer brings a trio onto an unfinished lasher wave, and the next Gift heals what is left: four
lashers at 76% summed went to 228%, three at 15% to 130%.

Melee and tanks take only what is inside `ULDUAR_FREYA_MELEE_LASHER_RANGE` (12 yd) and drop it the moment
it runs past, which is the leash: a lasher that retargets cannot tow a bot across the room. A melee DPS bot's
own low chaser comes first, ahead of every other add, and has no leash
([melee bail](#detonating-lasher-waves)). They switch only to a lasher 10 yd closer than the one held, so two
at similar range don't trade the bot every tick.
The add tank works its normal ladder through a lasher wave.

## Movement guards

**A pinned bot's move is a silent no-op**
([pitfalls](../../engine/pitfalls.md#a-bot-mid-cast-cannot-be-moved-at-all)). Both escapes call
`FreyaClearCastBlockingMove` before `MoveTo`, so a channel no longer pins a bot inside the blast it was
told to leave, and both latches break on `IsMovementPreventedByCasting()`. All six walk-only nodes return
false on `UNIT_STATE_NOT_MOVE` (root, stun, died, distracted) before touching the motion master, or the
latch claims the tick for a walk that never starts and throws away the cast the bot could still make:
Iron Roots landing 102 ms into a bomb escape held one bot on that latch for 3.7s until it died at full
health inside four bombs. `freya break iron roots` outranks the escapes but wins only one tick, because
`Attack` reports false once the bot already swings at the root, so falling through is what leaves the
pinned bot its rotation and its root.

`freya avoid aoe hold` zeroes the generic `avoid aoe`
([pitfalls](../../engine/pitfalls.md#things-the-bot-cannot-see)), which at `ACTION_EMERGENCY` outranks
every Freya node and swaps a 15 yd escape for a 5 yd hop of its own; it took the tick back from a beam
dodge 1.9s before that bot died. Freya's nodes read every hazard at once, so it has nothing to add.
`freya nature bomb melee guard` blocks `set behind` for non-tank melee with a bomb within
`_HAZARD_SEARCH_RADIUS`: Freya faces her tank, away from the bombs, so "behind" walks a bot from its
in-reach spot toward them. `freya nature bomb reach guard` blocks a non-tank melee bot's `reach melee` and
charges (`Family::Charge`) whose stop on its side of the target lies within `_AVOID_RADIUS` of a live bomb,
or whose straight walk passes within it of one not already covering the bot: once the escape's latch dropped
(a beam over its spot, a refused `MoveTo`), a Charge and an Intercept landed two warriors in three bombs
under a second before they blew. It holds only until the bomb blows or the tank drags Freya clear. Since: no
charge into a live bomb (3 of 3 before), 11-18 vetoes a pull.

## Hard mode

Hard mode = Elders left alive at pull (Brightleaf 32915 / Stonebark 32914 / Ironbranch 32913). Per living
Elder Freya gains Iron Roots (62862), Unstable Sun Beam (62450), or Ground Tremor (**62437** 10-man /
**62859** 25-man). **The empower events are scheduled once at pull and repeat unconditionally, even after
the Elder dies**, so hard-mode reactions key off the **hazard world object**, never off an Elder alive.
Killing Elders never removes the empower or costs the achievement: the count is locked at pull.

**Ground Tremor is a raid-wide interrupt, not a knockback.** Alongside its 7599 physical it carries
`Effect_2 = 68` `SPELL_EFFECT_INTERRUPT_CAST` (`EffectMechanic_2 = 26`) at radius index 28 = **50000 yd**,
so nothing dodges it, and `DurationIndex 1` makes `ProhibitSpellSchool` a **10s school lockout** on
whoever it cuts. Over 7 volleys, 31 of 37 casts in flight were `SPELL_PREVENTION_TYPE_SILENCE` and got
cut, and **71% of those never landed a same-school cast in the next 10s**; healers pay it hardest.
Hunters are exempt: Steady Shot is `PreventionType` PACIFY, which never reaches the lockout branch.

It is fully telegraphed: a **2000 ms** cast repeating `25s..35s`, a range no timer predicts. So the
handling is Ignis's Flame Jets trio: `FreyaGroundTremorCastGateMultiplier` caches the remaining window
per millisecond and blocks any candidate whose cast time, plus the duration for a channel, would not end
first (**328** vetoes in the reference kill; counting cast time alone let 7 and 14 channels a pull start
in the window only to be stopped next tick), and `freya ground tremor hold cast` (`ACTION_EMERGENCY + 2`)
stops a cast already in flight, reading `CURRENT_GENERIC_SPELL` **and** `CURRENT_CHANNELED_SPELL`: with
the gate stopping ordinary casts, a channel already running is all that is left, and reading one slot
meant it never fired in 164 pushes (since: 31 times). `m_timer` carries what is left in either slot, so
one compare serves both. A cast that still lands before the Tremor is finished, only the ones it
would cut are dropped. Army of the Dead is exempt ([crowd control](#detonating-lasher-waves)).
Unlike Ignis, **heals are gated too**: holding a Chain Heal under 2s beats losing Nature for 10, and
blocked bots fall through to their instants. Stopping first dodges the lockout outright:
`Spell::EffectInterruptCast` applies `ProhibitSpellSchool` **only if it finds a cast to cut**. Outside
hard mode the window is 0 and the gate inert.

**Iron Roots.** Root creatures 33088 / 33168 are selectable, so a trapped bot kills its own root, and the
beam stalkers 33170 / 33050 are not, so they come from `"nearest npcs"`
([pitfalls](../../engine/pitfalls.md#things-the-bot-cannot-see)). Breaking roots sits at `ACTION_RAID + 5`,
above the Sun Beam dodge at `+ 4`, because **a rooted bot cannot move**. **Its trigger needs both
difficulty ids of both roots, or it never fires**
([difficulty ids](../../engine/pitfalls.md#detection-that-never-fires)): `spelldifficulty_dbc` maps
62283 → 62930 and 62861 → **62438**, `HasAura` takes the exact spell, and a 25-man raid only applies
the 25-man half, so a check on 62283/62861 alone never ran once over 60 applications of 62438. Every
other Freya id here already carries its pair. The root lasts until its creature dies; most break inside
a second on incidental AoE, but 7 of one pull's held 2s or longer, two with the bot inside a hazard. In
the reference kill, **27** traps in 9 volleys of 3, most released under 1s, worst **25.3s**; in a later
kill nobody died under a latch while rooted. The break and the Sun Beam dodge also run between pulls
within 256 yd of `ULDUAR_FREYA_TANK_ANCHOR` (`InConservatory`), where the Elders cast both before her
pull, as do the resistance nodes and the nature aspect hold.

**Freeing beats breaking** (`freya free rooted ally`, `ACTION_RAID + 5` ahead of the break; not yet
verified in a pull). A mage rooted 0.3s into a beam dodge, 3.3-4.0 yd from two Unstable Sun Beams,
took ~10k/s for 5.2s: it finished a 2.3s Fireball on Freya first, then the break started another on the
root, which died 1 ms after it. Roots of 9.2s and 20.6s recur, at 4.6k per 2s on their own. Iron Roots
62438 / 62861 is `Mechanic` 7 without `SPELL_ATTR0_NO_IMMUNITIES`, and Blink 1953 and Hand of Freedom
1044 both carry `SPELL_ATTR1_IMMUNITY_PURGES_EFFECT` with root immunity, so
`ApplyAllSpellImmunitiesTo` → `RemoveAurasWithMechanic` strips the root and its DoT; the root creature
(`NullCreatureAI`) never reapplies it. Blink (`SPELL_EFFECT_LEAP`) is castable while rooted.
- **Paladins** Hand of Freedom the rooted member in 30 yd and sight (`GetFreyaRootedAllyToFree`): one in
  a hazard first (`GetFreyaHazardsUnder`: a bomb within `_AVOID_RADIUS`, a beam within
  `ULDUAR_FREYA_ROOTED_BEAM_RADIUS` 6), then the nearest.
- **A mage** rooted in a hazard drops its cast, faces away from the hazards' centre (Blink leaps 20 yd
  along the facing) and Blinks.
- **The break** interrupts a DPS bot's cast at anything but the root while it stands in a hazard. Not
  healers, who keep it alive in there, nor an Army channel.

**Unstable Sun Beam.** Three stationary stalkers (33170) a cast in 25-man, one in 10, at players' feet
for ~10s. Unstable Energy **62865** is `EffectRadiusIndex 8` = **5 yd** (effect 27, persistent area
aura; 10-man 62451 is 4 yd); with the searcher's object sizes it lands out to **7.3 yd** (1159
applications, p99 6.5). Brightleaf's own beam (33050, Unstable Energy 62217) is 4 yd. The dodge fires
inside `ULDUAR_FREYA_UNSTABLE_SUN_BEAM_RADIUS` (**8 yd**) and rings outward to a spot clear of every
beam in range by `ULDUAR_FREYA_SUN_BEAM_CLEARANCE` (**11 yd**), not the radius
([dodge clearance](../../engine/pitfalls.md#movement-that-silently-no-ops)): radius plus a yard gave a
median **1.9 yd** step over 694 orders, back inside the trigger. Where overlapping beams leave nothing
that clear it takes radius + 1. It is latched (`dodgeSpot`, ceiling `ULDUAR_FREYA_SUN_BEAM_LATCH_MS`,
3 s: the clearance at 7 yd/s, short enough that a bot rooted mid-dodge hands the tick back), returning
true without calling `MoveTo` while the walk is in flight
([oscillation](../../engine/raid-mechanics-lessons.md#movement-that-oscillates)).

**A beam escape must not cost the tanks their healers.** At 12 / 15 yd, 32-67% of each role's dodges
fired from past 8 yd, where no pool reaches, re-dodges from 11.5-12.7 yd undoing healers' `reach spell`
back to their tank: two of a bear add tank's three living healers sat 52-56 yd off for his last 10s, and
the loose Snaplasher led a 27-death collapse. **Both beam escapes take the side toward Freya**
(`GetFreyaBeamEscapeBias` as `preferNear`), since the sweep tries +x first: 177 of 338 escapes from on top
of a beam went that way, 74% ending farther from her. `preferNear` only breaks ties inside one ring, so no
walk gets longer. At 8 / 11 yd with the bias, dodges from past 8 yd fell to 6-12% by role, healers and
ranged ending farther from Freya to 33-39% (77-81%), and fewer than 2 healers had the Snaplasher's holder
in range for 0-7% of each trio wave (26%). The cost: a hit bot takes 1.8 Unstable Energy ticks, not 1.4.

## Per-tick scan

The per-tick lookups go through `FreyaScan`, a per-bot `ManualSetValue<FreyaScan*>` (`"freya scan"` in
`RaidUlduarValueContext`), as for Razorscale. Behind it: `Boss()` is `"find target" freya`, a threat-list
walk with a wide-string name per unit; `PossibleTargets()` a 100 yd grid sweep without LOS, since with
it adds behind Freya's tree trunks drop out and the trio split disagrees between bots on opposite
sides; `Stalkers()` that sweep plus a LOS ray, tested on the entry first so only Healthy Spores and the
two Sun Beam stalkers pay it; `LasherCamp()` the camp spot. It is tick-scoped on purpose: a queued action can be
`Playerbots.ExpireActionTime` old when popped. `GetFreyaBossByEntry` finds her without the target list,
because a bot risen from a soulstone is off her threat list until he threatens her: the add tank holds
fall back on it, while
`FreyaAlive`'s rules (area taunt hold, owned targeting) stay off for him meanwhile. `FreyaWaveState` is one
grid pass that the priority action, the tank action and both multipliers read, so they never disagree
about what is up.

## Test runs

Scenario `uld-freya` ([raid test runs](../../systems/raid-test-runs.md)): an
aggro start from (2362, -78, 425.8), south of her patrol; the Elders stand
140-180 yd out, alive at every pull. The Guardian Lasher patrol and Forest
Swarmers by the fight area are despawned, and so are the four Elder trash packs
a raid clears on the way in (user): a Sun Beam dodge pulled one in. Both sizes
bring two DPS death knights (one Army per lasher wave, so a DK tank never
channels it), a mage and a hunter; healers 4 at 25, 3 at 10 (user), where two
[run dry](#tanks). Add tank: blood DK on design A, bear on B and C.

**Done** with hard mode as all three Elders alive at her engage, read off the
reader's banner and confirmed by the kill chest
([trace](#what-a-trace-answers)): clean 10/9/10 at 25 on `6b408e72a`, and
4/5/5 of 5 after the upstream core merge (`891b80df7`). The 10-man check ran
once, before the 8-of-10 rule: a hard-mode kill with 0 deaths on each roster
design (`3ce456519`), not re-run since.

**Open:** what lost the unclean pulls before the healer send: the B or C bear
died under a lasher pile out of every healer's reach, rose from his soulstone
into the pile or the Snaplasher, and the next wave had no add tank; a lasher
wave outlived the next spawn; one wipe reached Berserk after two Gifts healed
Freya alone from 24% and 38%.

**[The burn](#the-burn-under-a-conservator-sixth) stays**, judged with
`--across` on pulls with a Conservator sixth only: from the sixth spawn to the
kill 124 s before it (`9aed8c1b4`, 12 pulls, 8 deaths), 98 s with it
(`d7cf9fb65`, called in 10 pulls, all killed, 5 deaths), she at 42% when the
stacks go. That build killed 29 of 31, median 6:09 (30 of 30, 6:17). Both
wipes, on design A, began with a lasher wave that outlived the next spawns,
the third and the fifth.

## What a trace answers

`tools/botobs/bosses/freya.py <trace>`; probes are the notes `freya.kite` (the chased bot's "<Snaplasher> vs
<own> run speed" in hundredths, on change: 25-man first drops under 7.0 at 6.96), `freya.adddef`,
`freya.addext`, `freya.giftcut` (a cut walk, "<bot> of <walk's end> yd" from the Gift), `freya.stacks` (Attuned to
Nature, all fight), `freya.burn` (`1` while the burn is on), `freya.burnspore` (its spore spot),
`freya.burnapart` (`1` while she stands off every spore) and the assignment
`freya.healreach` (a healer's sent tank, `0` on release). A pull files
under the first Elder alive at her engage, `elder-stonebark` with all three (aliased to `freya`): the
engage pulls each living Elder into combat before Freya's own hook runs, and the recorder never renames a
named trace.
`cfg.hardmode` has no Freya key, so the report's column reads `-`; the banner reads hard mode off the
Elders' essence channels into Freya at her engage (62483-62485), else their empowers (Ground Tremor casts,
Strengthened Iron Roots, Sun Beam stalkers), and a kill's chest, which the core picks by that count (25-man
62952 = three). The chest also overrules the end record: Freya never dies, the recorder reads her DONE one
map update late, and a test run's teardown in between drops the raid's combat, so she evades and
`BossAI::_Reset` (no DONE guard, unlike `_EnterEvadeMode`) sets her NOT_STARTED, filed `reset` (3 of 30
kills in one window); the banner then reads `kill` and names the end record's word; `--waves` each add wave
and Eonar's Gift, with raid deaths meanwhile, and per Gift the most
ranged and melee DPS on it in one snapshot, its cut walks, its `freya reach gift` walks and the `… on
attacker` casts its takers (target in the snapshot before) landed off it;
`--tanks` who held Freya and each Snaplasher, every tank's Challenging Roar, Challenging Shout or
Righteous Defense, each stretch a Snaplasher spent on a non-tank with its deaths, bark procs, kite orders
and speed reads, each cooldown a tank or healer spent under a stacked Snaplasher (a healer's note precedes a
cast that can still fail), and per Snaplasher the seconds its longest-holding tank held it under his own
buttons, externals, both (and of that on his damage cut), two externals, no damage cut (neither his nor an
external) and none, read off auras, up to his death or its last sample, and each lasher pile on a tank other than
Freya's in which he fell under 50%, a button was held or pressed, or he died, with his health at each `freya add
tank defensive hold` veto and own button; `--beams` Unstable Sun
Beam dodges per role
(fired from past the trigger, walk, ended farther from Freya) and healers within 38.5 yd of each
Snaplasher's holder;
`--ghouls` per lasher wave, while ghouls hold the pack focus, the ranged DPS samples with no lasher within
28.5 yd, on Freya, or inside 18 yd of one, and the `freya reach held pack` orders; `--blasts` per lasher
wave, Detonate hits and deaths on the melee, their reach and set-behind orders ending inside a low lasher's
blast, their samples inside one, their bails from a low lasher chasing them (those with no trio or
Conservator up apart), and the chases (one low lasher keeping one melee bot its target: those of 5s+, with a
trio or Conservator up, and the victim's longest walk); `--lows` per lasher wave, its lashers under the bail
line, those there 8s or more and hitting a player, what the ranged in reach of one hitting a player shot (with a
Gift up, the share on it), and the back line's bails from one hitting them; `--submerge` per lasher wave, the ranged and
healers within 18 yd of a lasher at its spawn and its wake 5s later, the camp's orders meanwhile and those
ending 18 yd clear, the lashers whose first target after the wake was one of them, the Army's cast against the
spawn, the `freya army walk` orders in the submerge, the caster's distance from the camp anchor (lowest-guid
living ranged bot) at the cast, his median distance from them at the wake and how many of those lashers ghouls
held once out,
and the lashers' melee and Flame Lash on them over the 30s after the wake; `--bombs` per
action and role, the orders from outside every live bomb's avoid radius whose straight walk passes inside one
and the charges landing inside one, those then hit by it, how soon each non-tank a bomb landed on (1.5 yd)
ordered its escape (from 4.5s on: the plant's collision outlasted), and how each bomb death got in (a bomb is
live 6s from its first snapshot); `--crossings` per escape and role (tanks out), the beam dodges given with a
low lasher up that ended in its blast and the lasher bails given with a beam up that ended inside its 8 yd,
and the melee dodge/bail flips inside 3s with the deaths within 6s of one; `--reach` per lasher wave, each
tank but Freya's under its lashers with no healer, and with one, within 38.5 yd (ground distance, no LOS),
the nearest healer's median gap, the healers sent to him and their `freya reach lasher tank` orders, and his
deaths with the healers in range then; `--burn` the sixth wave: its kind, spawn to kill, the stacks and her
health at its spawn, at the first Bloodlust and when the stacks were gone, the damage dealers' damage dealt with
her as target until then (cleave included), a Conservator's distance from her and its Grip per role (or that it
landed on nobody), the Gifts, the deaths; `--across <trace>...` those figures over many pulls, split by the
sixth wave's kind; `--deaths` by killer and spell. Ghoul Taunt (43263) casts are on the untargeted-proc skip
list, so no trace carries them: ghoul holds come off targets.

## What it costs

- **Ground Tremor**: the hold trigger, the cast gate's window and the Army
  cast check ask `GetFreyaGroundTremorCaster`. In Ulduar it reads the
  instance's tracked Freya (`ULD_BOSS_FREYA`) and runs the grid sweep
  (`GetFreyaBossByEntry`) only while she casts the tremor: the instance holds
  one creature of her entry (one spawn, never summoned or given her entry)
  and tracks it, and the sweep can only narrow that down. A second Freya,
  such as a GM spawn, breaks this. The hold trigger checks the bot's own cast
  first.
- **The burn**: one bot's tick per 250 ms reads the stacks off Freya, and the
  80 yd grid sweep behind the burn runs only under 45 of them.
- **DPS priority**: `"find target" freya`, the last entry, is read only when
  no entry before it is alive. Leaving her out changes no current-target
  swap: a unit missing from the list ranks after every entry, as she would.
