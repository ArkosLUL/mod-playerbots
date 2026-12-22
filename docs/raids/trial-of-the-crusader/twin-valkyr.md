# Twin Val'kyr

Raid-wide facts, the code layout and the essence, Vortex, Touch and Twin's Pact ids by difficulty:
[README.md](README.md). Mechanics: `boss_twin_valkyr.cpp`, the DBC CSVs and `SpellInfoCorrections.cpp`.
Figures run 10N / 25N / 10H / 25H.

Other ids, Light / Dark where paired:

| Spell | 10N | 25N | 10H | 25H |
|---|---|---|---|---|
| Surge damage | 65767 / 65769 | 67274 / 67265 | 67275 / 67266 | 67276 / 67267 |
| Vortex damage | 66048 / 66059 | 67203 / 67155 | 67204 / 67156 | 67205 / 67157 |
| Shield of Lights / Darkness | 65858 / 65874 | 67259 / 67256 | 67260 / 67257 | 67261 / 67258 |
| Unleashed Light / Dark | 65795 / 65808 | 67238 / 67172 | 67239 / 67173 | 67240 / 67174 |
| Empowered Light / Darkness | 65748 / 65724 | 67216 / 67213 | 67217 / 67214 | 67218 / 67215 |
| Powering Up | 67590 | 67602 | 67603 | 67604 |

Fjola Lightbane (34497, Light) runs the fight: the specials, the orbs, the berserk. Eydis Darkbane
(34496, Dark). Each carries her sister's Twin Empathy (66132/66133, 100% of damage shared) from the
summon, so one health pool; the first to die kills the other with Instakill Val'kyr (68400/68401).
Both fly, CombatReach 9, immunity set -286: silence, stun, fear, root, snare, knockback and more,
but not interrupt or taunt. They turn aggressive at (585.5, 170) and (545.5, 170), 3.25 s after
`IsEncounterInProgress`. Their events advance only with a victim, so every timer below counts from
the pull.

## Colours

Light spells are fire (school 4), Dark ones shadow (32).

- **Essence**: absorbs 1,000,000 of its school, +20% run speed, and through its linked Effect 2
  (65811 Light / 65827 Dark) **+50% damage against the other-colour twin and −50% against her
  sister** (`MOD_DAMAGE_DONE_VERSUS_AURASTATE`; aura state 19 is Eydis, 22 Fjola, each cast on
  herself at her engage: 68402, 68403). A Light bot on Fjola deals half. Death-persistent. Taking
  one strips the other and the Touch of its colour, in the aura's apply hook; a click on the colour
  already held only refreshes the aura, which runs no apply hook, so its Touch stays.
- **Surge**, each twin from the pull: every 2 s, map-wide, 1,500 / 2,500 / 2,500 / 4,500 to every
  player without her colour's essence (`ExcludeTargetAuraSpell`, set per difficulty in
  `SpellInfoCorrections`). Everyone takes exactly one; no essence takes both.
- **Vortex**: 8 s cast (6 s heroic), then a 5 s channel ticking every second map-wide (radius index
  28) on anyone without the caster's essence: 5,850-6,150 / 8,288-8,712 / 9,263-9,737 /
  15,600-16,400. Wrong colour is 30-80k in 5 s, lethal on 25H, tanks included. Not interruptible
  (`PreventionType` 0). Self-channelled, so `FindCurrentSpellBySpellId` sees it from cast start to
  channel end.
- **Powering Up** (67590 row): each 1,000 an essence absorbs is a stack; 100 become Empowered
  Light/Darkness for 20 s (+100% damage against the other-colour twin, 20% mana). Matching Vortex
  ticks give 5-16 stacks each, matching orbs and Touch ticks the rest. The stacks do nothing else.

## Essence portals

Light 34568 at (541.0, 117.3) and (586.2, 162.1), Dark 34567 at (586.1, 117.5) and (541.6, 161.9):
31.8 yd from `ARENA_CENTER`, opposite colours 45 yd apart along an edge. Friendly spellclick NPCs
with no gossip or script, CombatReach 7, summoned and despawned with the twins. A click casts the
essence on the clicker (`npc_spellclick_spells` 65686 Light, 65684 Dark), instant with no GCD and
remapped by the `Spell` constructor, so a bot's `Unit::HandleSpellClick` works on every difficulty.
Nothing on the server checks the click's distance; the bots' own gate is `INTERACTION_DISTANCE` 5.5
**plus both combat reaches** (`GetDistance`, 3D): about 14 yd from a portal, 18 yd from the centre.

## Specials

Every 45 s from 45 s, on the ticks of the Uber Spell Controller (66829) Fjola casts at her engage,
one of four, none repeating until all four have run: Light Vortex (Fjola), Dark Vortex (Eydis),
Light Pact (Fjola), Dark Pact (Eydis).

**Twin's Pact.** The caster takes Shield of Lights/Darkness (16 s), then casts Twin's Pact (15 s,
interruptible). The shield absorbs 175k / 700k / 300k / 1.2M and carries `MECHANIC_IMMUNITY` to
interrupt (26), so every kick lands for nothing until the absorb is spent and the aura drops. Pact
heals the caster 20% (normal) or 50% (heroic) and, through its second effect, her sister the same.
The sister gets Power of the Twins (65916 Fjola's, 65879 Eydis's) and dual wield for 15 s, hitting
her tank harder. Interrupts that work: kick, pummel, shield bash, counterspell, wind shear, mind
freeze, spell lock; silences and stuns do nothing.

**Touch**, heroic only. Each twin, first at 16 s, then 45 s after one lands or 10 s after finding no
target. A Vortex locks the other twin's Touch for 15 s (Creature Special 2 Dummy Cooldown 66061
shares its category): Eydis's through a Light Vortex, Fjola's through a Dark one; a Pact locks
nothing. It targets a random player holding the other colour's essence who is neither twin's victim.
`spell_valkyr_touch_aura` deals 2,925-3,075 (10H) or 5,850-6,150 (25H) every 2 s for 20 s to the
touched player only, after absorbs: an essence of the Touch's colour absorbs it all (school absorb,
fire for Light, shadow for Dark). Only a fresh essence of its colour ends it, so a holder of that
colour can't clear it (**Colours**): it's an instant 20 yd/s missile, so one picked on a Light
holder can land after the swap back. Before core `512343e24` (upstream 2026-11-02) every tick hit
the whole raid.

## Orbs

Concentrated Light 34630 and Darkness 34628: hostile, not selectable, reach 0. Each spawns on a
Bullet Stalker of its colour, 88 fixed on the floor 47-60 yd round `ARENA_CENTER` (43 Light 34720,
45 Dark 34704), and walks at 7 yd/s from stalker to a random stalker of either colour, resting
2.9-3.6 s after its spawn and 0-1.3 s at each stalker, until it explodes; only a wipe or the kill
despawns it otherwise. Two sources:

- **Steady**, from the pull: the Bullet Controller (34743) summons one orb of each colour every 5 s
  (10-man) or 3 s (25-man) while fewer than 16 of that colour live.
- **Bursts** at 24 s, then every 45-100 s: on 25-man Light only, 15 the first time and 11-13 after;
  on 10-man 10 Light, plus 10 Dark the first time. They count toward the 16.

Every 500 ms an orb finds the **players** within 3 yd 3D, never a pet, and casts Unleashed
Light/Dark on itself: 6 yd 3D, players only, 7,800-8,200 / 7,800-8,200 / 8,775-9,225 /
14,625-15,375, absorbed by the matching essence. Its second effect kills the orb, whose corpse
despawns 1-2.6 s later; the bots' sweep skips it. An orb its own colour sets off still hits the
other colour within 6 yd. Fjola schedules the bursts and runs no event while casting, so one due in
her Light Vortex spawns as the channel ends.

The stalkers (world update `2026_11_21_00`, merged with core `36aa5ea3b`) include 9 in the entrance
tunnel, so orbs walk chords across the whole floor. Over that list, legs to uniform destinations at
7 yd/s with 0.65 s mean rest, 16 roaming orbs of a colour pass within 3 / 4.5 / 8 / 12 yd of a point
about 3.2 / 4.8 / 8.6 / 13.6 times a minute anywhere inside 45 yd of `ARENA_CENTER`, against 11.9
within 6 yd at the tunnel.

## Tanks, health, berserk

- Twin Spike every 21 s from 11-16 s: 100% weapon damage (125% heroic) on her victim only, physical,
  +20% damage taken for 15 s. Otherwise tank damage is light; Power of the Twins is the peak.
- **Chase.** She hovers 6 yd up on reach 9, so melee reach (11.8 yd in 3D) is 10.2 yd on the ground,
  and she stays put while her tank is within 6.7 yd of her on the ground, on any side (9.1 while she is
  down on the floor, 7% of the time). Past that she flies at 10.4 yd/s to a point 2 yd beyond a moving
  tank, and stops wherever she is up to 0.4 s after it stands still.
- Taunts diminish (`flags_extra` 0x80000 on all eight entries): 100 / 65 / 42 / 27% duration, then
  immune, threat effect included, until 15 s pass untaunted. Class taunts recharge in 8 s, so
  taunting on cooldown reaches the immune 5th.
- Berserk 64238 (+900% damage, +150% haste) at 8 min normal, 6 min heroic: Eydis casts it on
  herself and its copy 68378 on Fjola.
- HealthModifier 435 / 2000 / 600 / 2800, rescaled by `mod-dungeon-scale`: read `mhp` off a trace.

## Wipe and kill

An evade sets `TYPE_FAILED`, and `InstanceCleanup` (`DoAction(-1)`) despawns both twins with their
portals and orbs, stops the Bullet Controller, and casts Clear Val'kyr Essence 67547 (both essences
and Powering Up, dead players too) and Clear Val'kyr Touch 68084 (both Touches); Empowered runs out.
Barrett's gossip summons fresh twins, so each attempt restarts every timer. The kill does the same.

## Floor

The floor reaches 46 yd or more on every bearing ([README.md](README.md#arena-floor)). Every spot
below is derived from the script's own points, a portal and `ARENA_CENTER`, and each was stood on
(within 1.5 yd) by players in ToC arena traces (Jaraxxus, the champions, Gormok, the Twins): the
camp spots in 34 to 60 of 74, floor z 394.4-394.8, the soak staging spots in 43 to 48 of 90, z
394.3-394.6, the ring soak slots in 121 to 130 of 165, the wall soak slots in 98 (Light camp) and
18 (Dark camp) of 660, z 395.2, the step lanes from the portal inward in 41 to 76 of 77, z 394.4-394.6.

## Strategy

The guides' non-door plan: Wowhead's "The Parse Strategy (advanced)" and Warcraft Tavern's 25-man
"The Pull", "Positioning" and "The Fight" (their text stays out of git). The raid stacks on one point beside a portal of the colour it does not hold, so it swaps in
place; soakers of the other colour ring it, tanks and twins included (Wowhead's goalies), and catch
the orbs that would hit it.

**Camps** (`Jobs/TwinValkyrCamp`), each on its portal P, with u the unit vector from P to
`ARENA_CENTER` and w across it toward higher y:

- **Light camp**, Light 2 (586.2, 162.1) on Fjola's side (she idles at `Locs[9]`, 7.9 yd off): the
  raid holds Dark.
- **Dark camp**, Dark 1 (586.1, 117.5), the Dark portal nearest the gate: the raid holds Light.

| Spot | From P | Light camp | Dark camp |
|---|---|---|---|
| stack, every stack bot | 4u | (583.4, 159.3) | (583.2, 120.3) |
| Fjola's tank / Eydis's | −9u ± 2.5w | (590.8, 170.3) / (594.3, 166.8) | (594.2, 113.0) / (590.7, 109.4) |
| a lone tank | −9u | (592.6, 168.5) | (592.5, 111.2) |
| lead point | tank spot + 5u | (587.3, 166.7) / (590.8, 163.2) | (590.7, 116.5) / (587.2, 112.9) |
| far end of the step lane from the tank spot | 4u ± 2.5w | (581.6, 161.1) / (585.1, 157.5) | (585.0, 122.1) / (581.5, 118.5) |
| ring soak slots | 12 yd round the stack at −80°, 0° and 80° from u (10-man: 0°) | (590.3, 149.5), (574.9, 150.8), (573.5, 166.2) | (573.4, 113.4), (574.7, 128.7), (590.0, 130.2) |
| wall soak slot, the last soaker's | −14u, 10 yd toward the tank not holding the soak colour (Light camp +w, Dark −w) | (589.0, 179.1) | (589.0, 100.6) |

The twins hover over their lead points, 8.4 yd 2D (10.3 3D) from the stack, inside melee reach
(11.8), so melee, casters and healers all stand on the stack point: every orb that meets the stack
blasts all of it. Hunters can't shoot from there, so they soak first.

**Soak staging**, the soakers' spots before the pull, by Light 1 (541.0, 117.3) on its side toward
the Light camp, with u and w taken there: 7u + (−3 ± 1.5, −3 ± 4.5)w, so (551.3, 116.9),
(549.2, 119.0), (547.0, 121.1), (544.9, 123.3) on 25-man and the middle two on 10-man. They sit
7.2-10.3 yd from the portal, inside click reach, and 46.7+ yd from idle Eydis (61.9+ from Fjola),
past the 42 yd that bars a portal before the pull (**Walks**). A soaker takes Light there without a
step and walks to the Light camp with the raid at the pull.

**Jobs**, dealt by the tick each second and on a camp change, over the group's bots by guid: the tank
list's tanks; soakers, the living ranged DPS bots ranked hunters, shadow priests, the rest, up to 4
on 25-man and 2 on 10-man, so a dead soaker's place goes to the next, the last on the wall slot once
there are two; everyone else stacks. Humans get no job.

**Raid colour and camp** (`State/TwinValkyrTick`, per pull). Dark at the pull. A Vortex of the other
colour flips it, the stack swapping at the camp portal. A Pact shield on the twin of the raid's colour
(it deals her −50%) flips it when the Vortex of the raid's colour already ran this cycle of four
specials, since the next Vortex can only be the other one (Wowhead), and on heroic also without lust
at hand (`TwinValkyrLustAtHand`): Bloodlust or Heroism with 10+ s left on most living members, or a
living un-Sated shaman with it off cooldown and most members un-Sated. Otherwise the raid breaks the
shield where it stands (`brute`: heroic opens the lust window, normal leaves the Pact alone). The
cycle mirrors the core's `SpecialMask`: a kind already seen, or all four, starts a new one. The camp
follows the colour once no special runs (the Vortex channel or the Pact over), so no tank walks off a
casting twin. Before the pull the camp is `staging`: the Dark camp's spots, 38+ yd from both idle
twins (proximity 23), soakers on the soak staging spots; the engage moves everyone to the Light camp
(Warcraft Tavern's pull).

**Colours** (`GetWantedEssence`). In a Vortex a tank keeps its colour (`hold`), everyone else takes
the Vortex's; otherwise Fjola's tank Dark, Eydis's Light, a stack bot the raid's colour, a soaker its
camp portal's (staging: the other colour than the raid's). Tanks hold through every Vortex on the
Vortex defensive.

| Special | Raid Dark (Light camp) | Raid Light (Dark camp) |
|---|---|---|
| Light Vortex | stack swaps Light in place, the camp moves after; soakers immune | soakers walk to Light and back to Dark |
| Dark Vortex | soakers walk to Dark and back to Light | stack swaps Dark in place, the camp moves after; soakers immune |
| Fjola's Pact | on her at +50%, kick | swap to Dark if the Light Vortex ran this cycle or (heroic) no lust is at hand, else brute |
| Eydis's Pact | swap to Light if the Dark Vortex ran this cycle or (heroic) no lust is at hand, else brute | on her at +50%, kick |

After a swap the soakers keep their colour, the stack's now, until the move, and take the new soak
colour at the new camp's portal.

**Choices past the guides**, from the core and the traces:

- **Spots.** The stack 4 yd in from its portal, well inside click reach (14 yd 3D), so it swaps
  without a step. The tanks 9 yd out past the portal, so the twins face them with their backs to the
  stack. The soak ring at 12 yd: an orb the stack meets goes off within 4 yd of the stack point and
  its blast reaches 10 yd, and a catch on the ring or at 10 yd keeps the blast 9.5+ yd off the point.
- **Soaker count.** Orbs walk chords between rim stalkers (§ Orbs), so once 16 of a colour roam,
  about 4.8 a minute pass within 4.5 yd of the stack and 8.6 within 8 yd, wherever it stands inside
  45 yd of the centre; a burst adds ~5% of its orbs. The nearest stalkers sit 25+ yd from either
  stack, 2+ s of orb walk to the ring, and 3 ring soakers 80° apart reach a catch there in about 1 s.
  10-man keeps the cap of 16 with a smaller raid: 2.
- **The wall slot.** Orbs from the rim behind the portal pass within 7 yd of the tank not holding
  the soak colour, so no 10-12 yd catch clears them: 47 of 65 soak-colour blasts on the stack in a
  30-pull 25H window came from behind the stack, the worst lane from the Light camp's stalker at
  (592, 184) 3.5 yd past Fjola's tank. The slot stands 9 yd off that tank, across that lane: replaying
  that window's orb legs, 56 of 64 stack blasts had a reachable catch with it, 43 with the old
  four-slot ring.
- **Soaker classes.** Ranged DPS, never a healer: a soaker spends its time walking, which costs a
  healer casts under 33k/s of Surges (25H) and a DPS bot little, at +50% on its own twin. Hunters
  first: they can't shoot from the stack.
- **Soakers walk for every Vortex of the raid's colour**, normal too (Warcraft Tavern): 25H lands
  ~54k after resists on 25-33k health, and the stack swaps in place, so the normal raid hold under
  Aura Mastery and its raid cover went with the door.
- **The stack never steps out for, nor dodges, an orb of its own colour.** One passing within ~4.5 yd
  blasts all of it (14-15 Powering Up each on 25H, Empowered at 100); a catch farther out reaches only
  part of it, and the catcher leaves the soakers' cover.
- **No swap for a heroic Touch** (Wowhead). It picks a holder of the other colour who is neither
  twin's victim and hurts only that player (25H 60k over 20 s), while a swap at the Light camp leaves
  a stack bot Light 40 yd from the nearest Dark portal, at −50% on Fjola, under every Dark orb the
  stack takes.
- **The Light raid's Pact rule** mirrors Wowhead's Dark one.
- **No heroic brute without lust.** Over two 30-pull 25H windows 22 of 24 lust-backed brutes broke
  the shield, in 8-14 s; of 12 lust-less ones 3 held, each followed by a wipe, and 3 ran into the
  kill. Normal keeps its `brute`, which spends nothing on the shield.

**Soak** (`Jobs/TwinValkyrSoak`, pure planner `TwinValkyrSoakPlanner.h`, native test
`twin_valkyr_soak_test`). Each tick plans, for every soak-colour orb walking a path that passes
within 8 yd of the stack point, a catch on the path where it enters the 12 yd ring, else the 10 yd
one, else, behind the stack (away from `ARENA_CENTER`), the 14 to 24 yd rings in 2 yd steps, the
first a soaker reaches 0.3 s before the orb whose blast reach (from 3 yd before the spot to 0.5 past,
where the orb's pulse can find the soaker) stays 7 yd clear of every player not holding the soak
colour (the splash radius). Held jobs first while they still make it or their soaker stands
within 1.5 yd of the spot, then each orb by how soon it reaches its catch, to the free soaker (alive,
holding the soak colour, no Vortex of the other colour running) who gets there first.
`twin valkyr soak orb` walks there forced and stands; a resting orb has no path yet.

**Orb cover** (`Jobs/TwinValkyrCover`, Warcraft Tavern's "The Fight"). The tick holds a window
(`tv.cover`, the colour harmful to the stack, the one the raid doesn't hold) while a Vortex runs or
no living soaker holds that colour: the soakers' walk for a Vortex of the raid's colour, and after a
raid swap until they take the new soak colour at the new camp. In a window, a harmful orb whose path
over the next 2 s passes within 4 yd of 3 stack bots (all of a smaller stack) makes the cover due:
the paladin bot holding the orbs' resistance aura (Fire for Light orbs, Shadow for Dark) casts Aura
Mastery, and unless one is up, the lowest-GUID bot paladin with Divine Sacrifice ready, Divine
Guardian talented and 50%+ health casts Divine Sacrifice, cancelled once Divine Guardian lands
(`FinishRaidCover`). Aura Mastery and Divine Guardian last 6 s against windows of 10-25 s, so they
answer the orb, not the window's start. `twin valkyr orb cover hold` keeps both class nodes off all
pull: the holy group-heal node and the protection tank node spend them otherwise.

**Orbs.** A bot dodges an orb of another colour, and one of its own while an other-colour member
stands within 7 yd (`splash`), except an orb a holder of its colour stands in the path of (within
2.5 yd, met before the orb comes within 4 yd of the bot) whose blast reach stays 6.5 yd off the bot:
the soaker on it, or for a soaker the stack. Points a yard apart along each orb's next 7 yd: trigger
at 4 yd, search clear by 5 yd within 12 yd, clipping a pinning cast only with a point within 3.5 yd;
a found spot is kept while it stays 4 yd clear and the dodge ran within 1 s. A wider band or longer
horizon dodges permanently ([pitfalls.md](../../engine/pitfalls.md)). The dodge yields only to a
Vortex swap with no time left to wait.

**Walks.** Essence walks go to the portal with the shortest walk there and on to the bot's stand,
a Vortex walk to the nearest; before the pull a portal within 42 yd of an idle twin (click reach 14
yd plus proximity 23 and slack) is off limits, so soakers take Light at Light 1. All are forced and
click in reach. A Vortex walk clips any cast that pins the feet, the others only a channel with over
1.5 s left. A walk stopped 500 ms short of range clears `last movement`, which otherwise refuses the
repeat as a duplicate for 5 s; Vortex walks and the dodge also clear a booking headed elsewhere.
Once the click lands the bot stops. In a Vortex, a non-tank holding its colour whose colour after it
differs walks to wait 10 yd from that portal toward its stand (`twin valkyr walk to next portal`), so
the swap lands as the channel ends. `twin valkyr camp stand` walks a non-tank back past 2.5 yd off its
stand and parks it within 1 yd, yielding to essence walks, the next-portal walk and a soak job.
`TwinValkyrBoostEssenceWalk` spends Nitro Boosts on a Vortex walk over 15 yd that wouldn't otherwise
end 1.5 s before the cast. No essence-swap multiplier: a blanket `MovementAction` veto also vetoes
`AttackAction` ([pitfalls.md](../../engine/pitfalls.md)).

**Walk waits** (`TwinValkyrWalkWait`, `tv.wait`). Each essence walk, the next-portal walk and the
stand walk predict the closest pass of every orb the dodge counts (straight to its destination at its
spline speed) over 1.5 s; the bot stops when walking on passes inside 6.5 yd and closer than standing
(`orb`), and in click reach skips a swap whose new colour would bring a harmful orb closer (`swap`). A
Vortex walk waits only while it still ends 1.5 s before the cast; every stretch caps at 3 s. A waiting
healer, or a bot inside the dodge's trigger, hands the tick on to its heals or the dodge. A healer on
any walk but a Vortex one also stops (`heal`) for a group member under 35% within 40 yd while standing
is orb-safe, swapping first in click reach.

**Camp hold.** `twin valkyr camp hold` blocks reach (heal reach too), set behind, rear flank,
formation, follow, flee, run away, move random, charge, blink and disengage for every bot with a stand
once a twin is in combat, tanks included except one fetching its twin, and a twin tank from the
summon. Before the pull the ToC staging walk holds the stands ([README.md](README.md#pre-pull-staging)).

**Targets**, `GetTwinDpsTarget`: a player's skull on either twin, then the Pact twin (heroic either;
normal only the one not of the raid's colour: a 20% heal isn't worth −50%), then the twin of the other
colour than the bot's essence (Light → Eydis, Dark or none → Fjola). A melee bot skips a twin more
than 10 yd 2D off its stand, falling back to her sister (`reach`). Under a lone tank all DPS stay on
Fjola outside a Pact: Light DPS would pull Eydis, and diminishing taunts can't bring her back. Each
DPS bot attacks its own pick directly ([README.md](README.md#targeting-is-direct-no-raid-icons));
`twin valkyr dps target guard` zeroes `dps assist` on the node's own test.

**Tanks.** Alive tanks ranked main, then assists with assistants first, each passing `IsTank` or
`IsTank(bySpec)`: Fjola to the first, Eydis to the second, both to a lone one (a human on the list
keeps his twin). The twins turn aggressive ~9.5 s after the summon. No bot pulls: the player pulls,
or tells a bot tank to `attack` (or `tank attack`) either twin, which every bot tank reads as the call
to fetch its own; without a player (DC) the raid waits on its stands and DC engages Fjola on the main
tank. The engaged twin takes her puller, her sister her nearest player. A warrior or druid tank in
combat first takes Defensive Stance or bear form (`TwinTankFormSpell`), which Taunt and Growl need:
its hold outranks the class stance node, which would wait out the 7-10 s walk to the Light camp.
Each tank taunts its twin in range and taunts back an assigned twin on someone else, never one
already on it: that taunt adds no threat (`Spell::EffectTaunt`) and burns the cooldown the taunt-back
needs. Mid-pull a twin on someone else, more than 30 yd off her tank spot and no yard closer for 2 s,
sends her tank to 25 yd of her. A tank more than 7.5 yd off its spot with its twin on it walks first
to its lead point, waits up to 3 s for her to settle, then backs to its spot: she stays over the lead
point, between it and the stack.

Its later walks (orb dodges, the walk home) drag her off again, usually to 2 yd from the tank, 13 yd
off the stack. So each tank **steps in** (`StepsIn`, `tv.step` `out` then `back`) for a twin that
hovers still over 10 yd off the stack for 0.5 s: along its own lane (its spot's side, so the two
tanks never cross) to 7.5 yd past her, plus 0.8 for each yard she stands beyond 10, never farther
than level with the stack; it waits there 0.6 s and until she stops (5 s in all at most), then walks
home. Once he is home and she has stopped, a twin still out makes the next step 2 yd deeper. Each
step starts from home, 3 s or more after the last one turned back, 15 after three misses in a row.
No step while she casts a Vortex, in any Pact or shield, while the raid's colour and camp differ (a
swap or the camp move), for a lone tank in any Vortex, or while an orb would pass within 6.5 yd of
the walk over 2.5 s (4 for one of its own colour, which the stack would take). A lone tank steps for
Fjola. Every walk home stops up to 2.4 yd short of the spot, inside its 2.5 yd tolerance, where the
last yards would pull her out again (over 6.3 yd from her).

`twin valkyr tank target guard` zeroes `tank assist` while its twin is attackable;
`TwinValkyrTauntGuardMultiplier` zeroes a taunt on a twin another living tank owns,
`TwinValkyrControlTankMovementMultiplier` formation moves for a tank holding its twin. Hunters and
rogues redirect to their target twin's tank, casting outside the queue, so
`TwinValkyrRedirectGuardMultiplier` zeroes the class Misdirection and Tricks actions and the opener's
redirect; a hunter waits for its twin in Auto Shot range. Twin Spike gets no defensive node.

**Vortex defensives.** `GetTwinVortexHit`, for any bot not holding the Vortex's colour: the shared
`RaidPredictedHit` from the channel's first tick, the remapped tick's DBC average times the ticks left,
the Vortex's school; `twin valkyr vortex defensive` casts `GetRaidPersonalDefensive`'s pick. Fjola's
tank on 25H faces ~64k after Fire Resistance Aura.

**Twin's Pact.** `TwinValkyrInterruptHoldMultiplier` zeroes the seven working interrupts while any
twin is shielded, and silencing shot, strangulate, silence, hammer of justice and bash on a twin
always. Arcane torrent stays: only the racial nodes cast it, for its resource. Once the shield breaks,
the duty falls to the lowest GUID among bots on the map with a ready, in-range working interrupt that
are not swapping for a Vortex, as on Vezax. Ready also means off cooldown and affordable: `CanCastSpell`
skips power, and a pet spell's cooldown; the warlock casts Spell Lock itself.

**Lust and burst cooldowns** (`TwinValkyrLustWindowOpen`, latched per pull). Heroic: a `brute`
shield, or the 3rd special with none. Normal: both twins on a listed tank within 12 yd of their tank
spots outside staging, or 20 s into the pull. A DPS bot holds every gated burst cooldown until lust
lands on it (Bloodlust or Heroism up, or Sated or Exhaustion gained this pull); one Sated from before
the pull, or with no living shaman with lust ready, waits only for the window; otherwise the window
plus 10 s at most. Healers hold only Power Infusion (`twin valkyr power infusion hold`), tanks nothing.

**Lookups.** The tick's scan, once per instance per ms (`RaidInstanceState`), resolves the twins
through `GetGuidData`, reads the Vortex, the Pact, the shield, the tank list and the pull's state
(colour, camp, special cycle, lust window, each twin's approach to her tank spot), takes every orb and
portal in one 100 yd sweep from a twin, deals the jobs and plans the soaks; a scan over 1 s old reads
as none. Once per group per ms ([`ToCGroupMemo`](README.md#code-layout)): the living members'
positions and essences for the splash and cover tests, the Pact interrupter and whether a shaman has
lust ready.

| Trigger | Action | Relevance |
|---|---|---|
| `twin valkyr pact interrupt duty` | `twin valkyr interrupt pact` | `ACTION_EMERGENCY + 8` |
| `twin valkyr vortex requires essence` | `twin valkyr swap essence for vortex` | `ACTION_EMERGENCY + 7` |
| `twin valkyr orb cover due` | `twin valkyr cast orb cover` | `ACTION_EMERGENCY + 5` |
| `twin valkyr vortex defensive` | `twin valkyr cast vortex defensive` | `ACTION_EMERGENCY + 4` |
| `twin valkyr orb incoming` | `twin valkyr dodge orb` | `ACTION_EMERGENCY + 3` |
| `twin valkyr soak orb due` | `twin valkyr soak orb` | `ACTION_EMERGENCY + 2` |
| `twin valkyr next portal due` | `twin valkyr walk to next portal` | `ACTION_EMERGENCY + 1` |
| `twin valkyr needs camp essence` | `twin valkyr take camp essence` | `ACTION_RAID + 5` |
| `twin valkyr engaged by main tank` | `twin valkyr main tank hold light twin` | `ACTION_RAID + 4` |
| `twin valkyr darkbane needs assist tank` | `twin valkyr assist tank hold dark twin` | `ACTION_RAID + 3` |
| `twin valkyr redirect threat` | `twin valkyr redirect threat` | `ACTION_RAID + 2` |
| `twin valkyr camp stand` | `twin valkyr move to camp stand` | `ACTION_RAID + 1` |
| `twin valkyr dps target` | `twin valkyr focus twin` | `ACTION_RAID` |

### Known gaps

- A twin dragged off the stack in her own Vortex, a Pact or a raid swap stays out of the melee's reach
  until it ends: no step runs then.
- The tanks deal nothing on the walk to the Light camp, so the first Surge's heal and Lightning
  Shield threat (2 s) turns Fjola onto a bot, and the taunt-back races her first swing ~0.1 s later.
- Nobody catches in an orb cover window; Aura Mastery and Divine Guardian only soften a blast, and
  Aura Mastery on Dark orbs needs the Shadow Resistance Aura holder to know it, while the resist
  election (`RaidResistAura`) gives fire the Aura Mastery paladin first.
- A soak-colour orb whose path runs within 7 yd of the tank not holding the soak colour from its
  stalker on has no clear catch and reaches the stack unless it meets a holder of that colour.
- The wall soaker's Vortex walk, 50 yd to the nearest other-colour portal (36 to click reach,
  4.3 s), leaves about 1 s of a heroic cast; Nitro Boosts fire on it where equipped.
- Humans hold no job and no interrupt duty: there is no `PlayerbotAI` to ask. A human tank keeps his
  twin where he likes, out of the camps.
- A lone tank can't truly hold both: Light DPS deal half on Fjola, and a Pact still pulls the other
  twin off.
- Deferred cleanup: each essence and orb trigger re-derives `GetWantedEssence` every tick. A
  per-bot, per-ms `thread_local` memo must match its `tv.essence` probe and the peer loop in
  `IsTwinPactInterrupter`, which reads other bots' wants.

## Test runs

Scenario `totc-twins` ([raid test runs](../../systems/raid-test-runs.md)): Barrett's gossip
([README.md](README.md#test-runs)), then DC engages Fjola on the main tank once she turns
attackable, since the bots wait for a player's pull (**Tanks**). Two tanks and four healers at 25,
two and two at 10; the pick needs a DPS shaman for lust.

**Done** 2026-11-29 on window 67 (`e2c25d67a`): clean 10/9/10 at 25H and 9/10/10 at 10H per roster
design under the 8-of-10 rule. Baseline (window 106, `891b80df7`, five 25H pools per design): clean
5/4/5, 15 kills of 15, median 0 deaths, median kill 3:51.

**Reach** (`val_kyr_twins.py --reach`; `--window <report>` pools a window's pulls with its kill times),
25H before (`9aed8c1b4`) and with (`51896ce62`) the tanks' step in, share of the held time:

| | Before | With |
|---|---|---|
| Neither twin in the stack melee's reach (older flat 12 yd measure) | 48% (25%) | 12% (7%) |
| Fjola / Eydis over 10 yd off the stack | 65 / 76% | 26 / 26% |
| Melee behind their twin | 92% | 93% |
| The pair's loss a second, half of the melee in reach / fewer | 0.52 / 0.33% | 0.56 / 0.38% |
| Kills, median from the engage | 27 of 28, 4:07 | 29 of 30, 3:23 |

25N with it: 30 of 30, 2:21.

**Open**, ranked:

1. Harmful orbs on the stack: Unleashed Light and Dark took 12 of window 106's 18 deaths, 7 of them
   in its one unclean pull (toc17, a kill with 11 deaths).
2. Slow kills after Pact swaps: window 67's two wipes followed swaps with no lust at hand. 25H toc11
   collapsed from 4:04 after the 3:45 swap's camp move, its stack a median 10.7 s to the new stand;
   10H toc13 met berserk at 6:00 after swaps at 3:45 and 4:30.
3. Healed Pacts: the 2 lust-backed 25H brutes that held were both Eydis's at 1:30 after Fjola's easy
   0:45 Pact, cause unread. On 10H toc8 (window 66b) Fjola's easy Pacts at 0:45 and 4:30 both held,
   into berserk.

**Tried and dropped:**

- The door plan: core `36aa5ea3b` put 9 orb stalkers among its stands (orbs within 3 yd of a stand
  13-15 a minute, 0 before), and 3 pulls lost 46 to Unleashed Light.
- The 2026-10 centre stack with no soakers: 56 Unleashed hits in one 25H kill.

## What a trace answers

Position, verdicts and movement come from the raid-agnostic streams. The Twins rows, under
`--notes tv.`, each per bot on change unless marked:

| Key | Says |
|---|---|
| `essence` | `<reason>:<colour>` wanted: `vortex`, `hold` (a tank keeping its colour through a Vortex), `tank`, `stack`, `soak`, or `none` with neither twin alive |
| `target` | `<fjola\|eydis>:<rule>`, the twin the DPS rule names and why: `skull` (a player's), `pact`, `lone` (a lone tank), `reach` (a melee bot's sister fallback), or the essence held (`light`, `dark`, `none`); `none` with no twin in reach |
| `stand` | `<job>:<x>,<y>`, the bot's job and spot: `tank`, `stack`, `soak`; `none` without one |
| `raid` | The raid's colour, `1` Light, `2` Dark. Per instance |
| `camp` | `0` staging, `1` the Light camp, `2` the Dark camp. Per instance |
| `cover` | The orb cover window's harmful colour, `1` Light, `2` Dark, `0` none. Per instance |
| `soak` | Per soaker, the orb its job catches, `0` none |
| `nitro` | `vortex`, a Nitro Boosts use; per use |
| `tank` | `fjola`, `eydis`, `both` or `none`, tanks only |
| `step` | A tank's step for a twin off the stack: `out` to its step point and the wait there, `back` home, `none` |
| `shield` | The shielded twin, `0` none, `1` Fjola, `2` Eydis. Per instance |
| `interrupt` | `duty`, `standby` or `none` (no ready interrupt), written by every living bot while a twin casts an unshielded Pact; a dead bot's goes stale, so the reader cuts it at the death |
| `orb` | The rule of the hazard point nearest the bot when it found a dodge spot, `wrong` or `splash`, or `none` when no spot was found |
| `wait` | Why a walk stands still: `orb`, `swap`, `heal`, or `none` |

`tools/botobs/bosses/val_kyr_twins.py` reads the rest, its `--summary` being `--deaths` and
`--specials`: every death with the bot's job, its distance off its stand and the special or camp move
running, then counts by mechanic and job (`--deaths`); every Vortex and Pact with the raid's colour
and camp before and after, the Pact's answer (`easy`, `swap`, `brute`), the colour changes by job, the
soakers' walk out from the cast and back from its end, and the camp move with the stack's median time
to its new stand (`--specials`); each bot's settled time within 2.5 and 1 yd of its stand (camp moves
and soak jobs left out), by job, and each `tv.soak` job `caught`, `missed` or `away`, the wall
slot's soaker's apart, and Nitro uses (`--stack`); per bot, time without an essence and swaps under
the `tv.essence` reason, each essence click's reach and whether it landed, and per Vortex who held its
colour, who ate ticks, and the swap back and the walk to the stand (`--essence`); each Touch
(`--touch`); each Pact's shield, break, kicks, outcome, the raid's colour before and after, duty and
lust (`--pact`); Unleashed per bot, each blast by its source orb with the jobs it hit and the jobs
that absorbed it, read `soaked`, `on stack` or `elsewhere` for a soak-colour orb and `stack caught`
for a raid-colour one, the soak-colour orbs that came within 8 yd of the stack point by outcome, all
and by the side they came from (`wall`, behind the stack, or `inward`, where each last stood 14+ yd
off it), and Empowered uptime by job (`--orbs`); each `tv.cover` window with the special or move it
opened in, its Aura Mastery and Divine Sacrifice casts with the caster's `toc.aura`, and each harmful
blast on the stack inside it, under Aura Mastery on the orbs' aura or not and its bots under Divine
Guardian (`--cover`); each twin's time on her
`tv.tank` tank, taunts and first victim, and each tank's first Defensive Stance or bear form
(`--tanks`); the stack melee's time in reach of each twin and of either, and behind the one it hits,
each twin's distance off the stack, the health the pair loses with and without the melee in reach, and
each tank step's length and whether she came in (`--reach`); each DPS bot's time on the twin the rule
names (`--targets`). In a trace the summon
opened, time shares count from the engage.

Still invisible, and what stands in:

- **An essence taken before the trace opens** has no apply row. A bot's first removal names the
  colour it held; a bot that never swapped is placed by the Surges, since each skips holders of its
  colour's essence; one neither Surge touched reads `?`.
- **The shields and the Pact heal**: creature auras and heals are never recorded, so `tv.shield` is
  the shield and a jump in shared health the heal. A Pact the casting column drops more than 1 s
  early with no jump reads `kicked`.
- **Touch rows** carry the full amount; their `ab` is shield spent, not damage prevented.
- **Orbs** come from the snapshot's hostile sweep, the 40 units nearest its anchor, so a crowded
  arena can drop the farthest; a blast that reached nobody leaves no row, so an orb the stack let
  pass reads `none`.
- **Vortexes and Pacts** come from cast rows, so a twin RaidObs never watched drops out of both; the
  banner names her.
- **A lone human tank** writes no `tv.tank`, so `--targets` scores its DPS by colour.
