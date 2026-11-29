# Tenebron, Shadron and Vesperon alone (Obsidian Sanctum)

A raid that wants fewer drakes in Sartharion's fight kills them first, one pull each. Each solo pull is
its own encounter with its own boss state and trace ([README.md](README.md)); the drakes' shared
abilities, Shadow Breath and Shadow Fissure, are in [README.md](README.md#drake-mechanics). A drake
that is still alive at Sartharion's pull joins his fight instead ([sartharion.md](sartharion.md#drakes)).

Not yet seen in a trace.

## Where the fight happens

Each drake hovers on its perch until Sartharion's engage sends it on patrol; until then it is
selectable and aggroes like any mob. `creature_template_movement` gives all three `Ground 1,
Flight 0`, so a solo drake walks after its victim and never comes down to the platform.

| Drake | Npc | Perch | Portal |
|---|---|---|---|
| Tenebron | 30452 | `(3239.07, 657.24, 86.88)`, north | `(3248.62, 646.74, 85.29)` |
| Vesperon | 30449 | `(3145.68, 520.71, 89.70)`, west | `(3151.20, 517.86, 90.34)` |
| Shadron | 30451 | `(3363.06, 525.28, 98.36)`, east | `(3351.78, 517.14, 99.16)` |

The perches sit on the outer walkway, Z 84-99, 28-40 yd above the platform. Navprobe (player
filter): no perch paths from the platform; the walkway links all three perches; from the entrance
`(3228.58, 385.86, 65.55)` Vesperon's paths in 169 yd and Shadron's in 220 yd, while Tenebron's reads
`PATHFIND_SHORTCUT|PATHFIND_NOPATH` at 272 yd straight-line but paths normally from either other
perch. On the bot filter (`--nav 0x09`) the path to Shadron's perch stops at
`(3370.67, 462.40, 90.71)`, so a bot may not reach it on its own: settle it live with `.mmap path`
with the bot selected ([pitfalls.md](../../engine/pitfalls.md#movement-that-silently-no-ops)).

A solo drake's portal is its own gameobject, summoned at its perch and deleted by the drake itself,
not the refcounted shared portal of Sartharion's fight. Its helpers spawn in phase 16 at the drake's
feet.

## Tenebron

| Ability | Timer | Answer |
|---|---|---|
| Twilight Portal | 15 s, then 60 s | ignored (guide) |
| Twilight Eggs, npc 30882 | 6 eggs 2 s after the portal, stunned, phase 16, around `(3248, 655, 86)` | not attacked |
| Twilight Whelps, npc 30890 | each egg still alive hatches 25 s later into a phase-1 whelp; Fade Armor 60708 stacks an armor cut on its target | the off-tank picks them up on the drake and the raid cleaves them down |

When the eggs hatch the drake deletes its portal and strips everyone's Twilight Shift.

## Shadron

| Ability | Timer | Answer |
|---|---|---|
| Twilight Portal | 15 s; again 30 s after the disciple dies | the realm squad enters |
| Gift of Twilight 57835 | 2 s after the portal, on himself | damage immunity, all schools (aura 40, mask 127), +50% shadow done: every hit on him is lost until the disciple dies |
| Disciple of Shadron, npc 30688 | spawns with the Gift, phase 16 | the realm squad kills it |

The disciple's death strips 57835, deletes the portal and everyone's shift, and re-arms the portal.
A raid that never enters cannot kill Shadron, so burst waits for the Gift to drop.

## Vesperon

| Ability | Timer | Answer |
|---|---|---|
| Twilight Portal | 30 s; again 30 s after the disciple dies | the realm squad enters |
| Twilight Torment 57935 | 2 s after the portal, cast by him on every enemy on the map (radius 50000) | +75% **shadow** taken, and every damaging hit the player deals triggers 57988, 1712 shadow to that player |
| Disciple of Vesperon, npc 30858 | spawns with the Torment, phase 16 | the realm squad kills it |

The disciple's death strips the Torment, the portal and the shift. Sartharion's version, 58835, adds
fire to the damage taken (school mask 36); this one is shadow only.

## Decisions

- The main tank holds the drake facing away from the raid; the off-tank takes the whelps and anything
  else that spawns. Healers and ranged stand beside or behind the drake (guide).
- The realm squad is the one Sartharion's fight uses ([sartharion.md](sartharion.md#twilight-realm)):
  every damage dealer, the first two healers and the second off-tank, from bots only. It enters for
  Shadron and Vesperon, never for Tenebron (guide: nothing in his realm is worth the trip).

## Targets for the next pull

25 first, then 10, each drake alone: a kill with no death to Shadow Breath or Void Blast; Shadron's
and Vesperon's disciples dead before the drake's next breath after they spawn; no damage dealt to
Shadron while 57835 is up.
