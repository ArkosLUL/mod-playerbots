# Tenebron, Shadron and Vesperon alone (Obsidian Sanctum)

A raid that wants fewer drakes in Sartharion's fight kills them first, one pull each. Each solo pull is
its own encounter with its own boss state and trace ([README.md](README.md)); the drakes' shared
abilities, Shadow Breath and Shadow Fissure, are in [README.md](README.md#drake-mechanics). A drake
that is still alive at Sartharion's pull joins his fight instead ([sartharion.md](sartharion.md#drakes)).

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
From the walkway north of the perch, traced bots reach his portal.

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
It also runs his `ClearInstance`, whose `events.Reset()` cancels Shadow Breath and Shadow Fissure for
the rest of the pull: only the portal comes back. A raid that never enters cannot kill Shadron, so
burst waits for the Gift to drop, read off his own slot with no phase test because the bots that
burst are the squad, shifted into phase 16.

## Vesperon

| Ability | Timer | Answer |
|---|---|---|
| Twilight Portal | 30 s; again 30 s after the disciple dies | the realm squad enters |
| Twilight Torment 57935 | 2 s after the portal, cast by him on every enemy on the map (radius 50000) | +75% **shadow** taken, and every damaging hit the player deals triggers 57988, 1712 shadow to that player |
| Disciple of Vesperon, npc 30858 | spawns with the Torment, phase 16 | the realm squad kills it |

The disciple's death strips the Torment, the portal and the shift, and, as on Shadron, cancels his
Shadow Breath and Shadow Fissure for the rest of the pull. Sartharion's version, 58835, adds fire to
the damage taken (school mask 36); this one is shadow only.

## Decisions

- The main tank holds the drake where he picks it up, taunting it back (class taunt, under taunt
  diminishing level 3) and keeping his tank assist and taunts on it alone; the off-tank never taunts
  it, hits it through his ordinary tank assist and picks up the whelps that way. No stand is fixed: the breath is 15 yd
  deep, so ranged and healers at their usual 28-38 yd are outside it on any bearing, and a melee
  damage dealer in front of it within 17 yd goes to its flank through the shared `rear flank`.
- Targets come from one resolver per drake, damage-dealer bots only: a player's skull first; in the
  realm the disciple; on the walkway Tenebron's whelps within 40 yd, then the drake.
- The realm squad is the one Sartharion's fight uses ([sartharion.md](sartharion.md#twilight-realm)),
  but holds no paladin out for a beacon:
  every damage dealer, up to two healers with at least one bot healer left outside, and the second
  off-tank, from bots only, elected by the first tick. It enters for Shadron and Vesperon, never for Tenebron (guide: nothing in his realm is
  worth the trip), on the portal at the perch while the drake carries 57835 or the bot carries
  57935, and leaves through the phase-16 Normal Portal there once no disciple is left, if the drake
  has not stripped the shift first. Both walks end on the portal itself: its use box spans 5.5 yd
  east and west but 10 yd north and south, so a walk to its use range parked a squad 6.6 yd east of
  it for good ([pitfall](../../engine/pitfalls.md#movement-that-silently-no-ops)).
- Shadron's burst window is shut while 57835 is up; the others use the raid's default.
- The main tank holds his class defensives; a tank bot the drake is on spends `NextTankDefensive`
  under 40%. A human the drake is on gets the button called instead, whatever his spec: the call keys
  on who is being hit.
- A fissure is dodged to the nearest point clear of every fissure by 8 yd
  (`FindNearestPositionClearOfHazards`): the walkway has no platform bands to respect.

## Code

`src/Ai/Raid/OS/Drakes/`, namespace `OsDrakes`: one definition per drake in its own subfolder
(`Tenebron/`, `Shadron/`, `Vesperon/`), each on `BossStateGate` with its boss id and slug, sharing
the `Drakes` classes, jobs and state. Its classes are built under each drake's own node names from
explicit rows. The state is one `RaidInstanceState` per instance (fight clock, both squads), written
by the drake's tick while its boss state is `IN_PROGRESS` and erased at fight end.

| Trigger | Action | Priority |
|---|---|---|
| `<drake> fissure` | `<drake> avoid fissure` | `ACTION_EMERGENCY + 1`, mover |
| `<drake> tank cooldown` | same | `ACTION_RAID + 7` |
| `<drake> main tank` | same | `ACTION_RAID + 4` |
| `shadron`/`vesperon portal enter`, `… realm exit` | `… enter twilight portal`, `… exit twilight portal` | `ACTION_RAID + 1`, mover |
| `<drake> target` | `<drake> attack target` | `ACTION_RAID` |
| `<drake> melee breath` | `rear flank` | `ACTION_MOVE + 4` |

Rules per drake: `<drake> targeting` holds `dps assist` while the resolver picks, `<drake> tank lock`
keeps the main tank's picks on the drake and the off-tank's taunts off it, and the fight holds the
main tank's class defensives and mounting. A fissure dodge interrupts the bot's cast before it moves.

## Known gaps

- Tenebron's whelps come to the off-tank only through his generic tank assist, and on Shadron and
  Vesperon he has no job of his own.
- Each drake's state erases at its fight's end, so two drakes pulled together share one state and
  the first kill drops the other's clock and squad.
- On Vesperon the tanks keep hitting him under Twilight Torment and take 57988 on each hit until
  the squad kills the disciple.

## Targets for the next pull

25 first, then 10, each drake alone: a kill with no death to Shadow Breath or Void Blast; Shadron's
and Vesperon's disciples dead before the drake's next breath after they spawn; no damage dealt to
Shadron while 57835 is up.

## What a trace answers

A solo pull writes `615_<inst>_<drake>_<epoch>.ndjson`. Readers: `tools/botobs/bosses/tenebron.py`,
`shadron.py`, `vesperon.py <trace>`, each refusing the others' traces, with `--targets`, `--opener`,
`--defensives`, `--deaths`, `--realm` (Shadron, Vesperon), `--portal` and `--burst` (Shadron), and
`--summary`.

| key | answers |
|---|---|
| `<drake>.target` | where a bot was sent, by branch: `skull`, `disciple`, `whelp` or `drake`, then the guid |
| `shadron.realm`, `vesperon.realm` | a squad member's portal call: `enter` / `notworth` / `noportal` |
| `shadron.squad`, `vesperon.squad` | the squad, elected once at the pull |
| `shadron.burst` | `held` while Gift of Twilight is up, `open` otherwise, per bot asking |
| `<drake>.defensive` | a tank button pressed, or called to a human tank |
| `os.opener` | each damage dealer's opener hold or release |
