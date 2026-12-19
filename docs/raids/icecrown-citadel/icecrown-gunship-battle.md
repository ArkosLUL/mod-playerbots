# Icecrown Gunship Battle

Boss id 2, slug `icecrown-gunship-battle`, prefix `gsb.`. Code: stem `Gunship`
(`src/Ai/Raid/ICC/Gunship/`). Raid conventions: [README.md](README.md). Guides: Warcraft
Tavern 25 and 10, Wowhead, instant-carry.

## The battle (core)

The raid fights from its own ship, a transport, the instance's guid slot 2 (`_gunshipGUID`): the
Skybreaker (Alliance, cannons 36838) against Orgrim's Hammer, or Orgrim's Hammer (Horde, cannons 36839)
against the Skybreaker; the enemy ship is slot 40. The faction is `GetData(27)`. `IN_PROGRESS` comes as
the enemy ship arrives; the battle ends when one ship's creature dies, the enemy's by cannon siege damage
(credit spell 72959). The ships hold still meanwhile, so the core keys its decks on world y: the Alliance
raid's deck lies past y 2042 and the enemy's short of 2025; the Horde raid's short of 2431 and the
enemy's past 2445. Anyone at z 478 or more is airborne. A ship also dies when every living player sits in
a vehicle (`WipeGunshipBlizzlike`). Bots put a unit on the ship on its side of the gap's middle (2033.5,
2438), so a bot on a deck's very edge never reads as in flight; a dodge spot must lie inside the bound.
Before the battle the ship still flies, so a bot's deck comes from its transport instead. The portal moves
a boarder onto the raid's deck but leaves it its own ship's passenger, so the encounter tick scans both
ships' passengers every 200 ms and places it by position; state no tick refreshed for 1 s reads as
missing.

| Ability (ids) | Script, 10N / 25N / 10H / 25H | Guide | Bots |
|---|---|---|---|
| Cannons: Cannon Blast 69399/70172, Incinerating Blast 69401/70174 | 2 cannons on 10, 4 on 25 (spawn masks). Blast adds 6-10 heat, 500 ms; Incinerating spends it, 1000 + (heat - 10)² × 8, 1500 ms; 100 heat is Overheat 69487 (2.5 s); both reach 150 yd | spam Blast, Incinerate near full, aim the mortars | ranged DPS first, then melee, one per live cannon; Incinerate from 90 heat; mortars, then gunners, then anything on the enemy deck. A shot counts once the heat moves (`CastVehicleSpell` reports a refused cast as sent), and its cooldown is stamped on the cannon, which as a creature gets none of its own |
| Below Zero 69705 | the freeze mage's 900 s channel stuns every cannon and ejects its gunner; first when the enemy ship falls under 90% and 45 s after his ship spawned, then 30-33.5 s after the last one dies | board, kill the mage, come back | see Boarding. The freeze mage is the one channelling Below Zero, else the one of his entry not channelling Shadow Channeling 43897, as the two portal mages do |
| Captain (36939 / 36948), Battle Fury 69638 | attacks only players on his deck, never dies (his health is held at 1); each hit adds a stack, +10% on normal (72306 on 25), +12% on heroic (72307, 72308), 16 s, refreshed per stack; Cleave 15284 also hits the 2 players nearest his target within 10 yd of it in his front half (melee chain, no `spell_jump_distance` row); Rending Throw 70309 off melee, Taste of Blood 69634 under 65%; taunts diminish on him (`flags_extra` 0x80000) | a tank picks him up first and drags him to the edge; leave with the party; a defensive if the stacks climb | the board tank holds him on the near rail off the landing point ([Boarding](#boarding)) and spends a button at +50% and at +100% of his hit ([Defensives](#defensives)); retreat at +200% |
| Riflemen 36969 / Axethrowers 36968 | 4 on 10, 8 on 25, 30 s respawn; Shoot / Hurl Axe (2 s, rows 2195-2196) at players on the other ship | ranged clear them from the edge | home ranged, after boarders, in range only |
| Mortars 36978 / Rocketeers 36982 | 2 on 10, 4 on 25, every 9 s: 69679, a 5 s cast at a player's spot on the raid's ship, the 71371 marker for 5 s from launch, then Explosion 4 yd centre to centre (69680, 69687; heroic 69688/69689 knock back) | move out; the cannons kill them, out of ranged reach (IC also sends the boarders) | dodge; cannons aim at them first |
| Boarders: marines 36950 / reavers 36957, sergeants 36961 / 36960 | 12 s in, then every 60 s: 2 + 1 on 10, 4 + 2 on 25, through the portal to the raid's ship; Wounding Strike 69651; Bladestorm 69652, whose 69653 has no radius, so it hits nobody here; Desperate Resolve under 25%; Burning Pitch (a 5 yd patch for 3 s) on the hull when no player is valid | the home tank collects them, the raid kills the oldest first | home tank at the portal exit, taunts, one button per wave on it ([Defensives](#defensives)); home melee and ranged by rank |
| Battle Experience | adds rank up 100 s after reaching their slot, then 70, 60 and on heroic 90 more (71188, 71193, 71195, 72525) | "every 30 s" | rank orders the kills |
| Check for Players 70332 | every 5 s, anyone 10 yd under the raid's ship creature is teleported back on deck | don't fall | nothing to do: the ground is 620 yd down, so a faller is back within ~6.5 s |
| Rocket Pack 68645 (item 49278, shirt slot) | 40 yd jump, 1 s; needs Rocket Pack Useable 70348 (200 yd round Zafod 37184); flight aura 68721 until landing | jump across | the only cross-deck mover |

## Roster

Bots only; humans hold no duty and a player's skull wins. Rebuilt once a second from the living group:

- **board tank**: the first bot tank, main tank first; **home tank**: the next.
- **cannon**: ranged DPS by guid, then melee DPS, one per live cannon.
- **home heal**: 2 healers on 25, 1 on 10; the other healers **board heal**.
- **boarder**: melee DPS; **home ranged**: ranged DPS. Ranged board only when no melee DPS bot exists.

Below Zero ejects the cannoneers: melee ones board, ranged ones take an edge slot.

Every bot takes its rocket pack from Zafod before the battle, a cannoneer before its seat; a mounted
bot can board a cannon, and the seating action cancels its mount once seated. A bot
still without one holds no stand, since the stand would pull it back from Zafod.

## Boarding

`gsb.board` per bot: `home`, `wait`, `go`, `back`, `retreat`.

- A freeze sends the board tank across at once; the rest of the party walks to the launch point and
  waits until the landing point is clear, the captain and his target both 12 yd or more off it, and a
  tank holds him or the freeze is 15 s old. From 30 s they go regardless.
- Jumps run launch point ↔ landing point (24 yd Alliance, 30 yd Horde), walking there first, but not
  while a hazard covers it. The bot stops before it jumps: a jump launched mid-stride misfires.
- On the enemy deck the board tank holds him on the near rail (the one facing the raid's ship), 16 yd
  along it from the landing point toward his post ([Coordinates](#coordinates)), taunting him off any
  non-tank. The spot is within taunt range of his post, so he comes to it from there, facing the rail;
  the landing point lies 16 yd and the melee's path to the mage 14 yd from the tank, out of his Cleave's
  chain. The board healers stand on the landing point and the melee kill the mage.
- When the mage dies everyone goes home, the tank once nobody else is on the enemy deck or 10 s on: the
  captain turns on whoever is left once his tank goes.
- **Retreat**: once his stacks reach +200% (20 on normal, 17 on heroic) the party goes home, tank last,
  and boards again once his stacks are gone. Nobody hits him meanwhile, so they fall off 16 s after.

## Home deck

- Home tank: holds the portal exit (the core's `SkybreakerTeleportExit` / `OrgrimsHammerTeleportExit`,
  transport-local) while no boarder is on deck, and taunts any boarder not on a tank, one per cooldown.
- Healers and ranged: edge slots 5 yd apart, 4 and 8.5 yd inboard of the cannon line (transport-local),
  healers nearest the landing.
- Melee home DPS and ranged: boarders on the home deck, highest rank first, then the closest to dying;
  ranged then riflemen in `reach spell` range, then mortars in range.

## Movement

- One mover crosses decks, `icc gunship rocket jump`; while a bot is in flight or in the gap, nothing
  else moves it.
- A hand-written multiplier zeroes reach, heal reach and charge at a target on the other deck. Follow,
  formation, flee, run away, random moves, collision steps, blink, disengage and avoid aoe are blocked
  while live: each can walk a bot off the edge.
- Stands latch (park within 1 yd, walk back past 2.5) and hold every generic mover but attacks.
- **Dodge**: anyone on deck and out of a cannon who stands within 5.5 yd of a mortar cast's spot or a
  71371 marker, or inside a Burning Pitch patch's reach + 1.5, walks to the spot 6.5 yd clear (reach +
  2.5) nearest its stand, so the walk home is short, or just past the reach when overlapping blasts leave
  nothing that clear; `MOVEMENT_FORCED`, interrupting a cast only on heroic, whose explosion knocks back,
  off the deck at its edge. Generic movers are held inside that clearance, or they'd walk the bot back
  in. The sweep stays inside a box per hull from the core's crew slots (Skybreaker x -31..10, y -21..15;
  Orgrim's Hammer x -13..30, y -21..27, transport-local) and on the bot's deck:
  `FindNearestPositionClearOfHazards`' navmesh check refuses every point on a transport deck.

## Defensives

Every bot tank (board and home) spends `NextTankDefensive`, physical only, one button per window
(`gsb.defensive`):

- **On the enemy deck, holding the captain**: window 1 once his stacks add 50% to his hit, window 2 at 100%
  (5 and 10 stacks on normal, 5 and 9 on heroic); the retreat stays at 200%. `gsb.furywindow` is the window.
- **On the raid's deck**: window 1 when 3 boarders sit on the tank with a party member across, or one is a
  Veteran; window 2 at Elite.
- The latch per tank, deck and window ends with its window (stacks gone, wave dead, deck left).
- Under 40% health a tank also spends the next ready button outside the windows, one at a time. The class
  nodes (`HeldTankDefensiveNames()`) stay held above 25%, so only this node casts them.
- A human holding the captain gets `CallHumanTankDefensive` at the windows and under 40% (`gsb.humancall`).

He swings about every 1.9 s, not the DB's 1.5 s (a stack every 1.9 s p50 on `8a026e2a0`), so the windows
open about 9.5 s and 19 s into a hold and the retreat at 38 s (heroic 9.5, 17 and 32 s); a button's 12 to 20 s
covers each leg. A Veteran needs 170 s alive, so the wave of 3 is the usual trigger.

**Burst.** Lust waits for the base gate, which resolves the boss from the main tank's victim: it goes
once any tank has held the captain 3 s, which is the boarding. Personal cooldowns are spent, not saved
(plan decision 295): the base gate saves them for boss-flagged targets and only the captain is one (the
freeze mage's type flags are 72), so `AddSC_IccGunshipBotScripts` puts both sides' freeze mage, gunners,
mortars and boarders on the gate's personal-only list
([burst gate](../../systems/consumables-and-burst.md#the-burst-gate)). A damage dealer fires them as soon
as its current target is one of those. Lust and Hysteria stay off it: the main tank (the board tank) holds
the boarders on the raid's deck, so they would go at the first wave, about 0:12.

The boarding party saves its burst for the first freeze mage (decision 297), whose death ends the freeze.
Until the first freeze ends (`GsbState::thawed`), `IccGunshipBurstWindow` (the `icc burst window` hook)
holds every burst action but lust of a damage dealer that boards at a freeze (boarder, melee cannoneer,
ranged ones when no melee damage dealer exists) unless it stands on his deck with the freeze mage as its
target. From the first thaw it spends like everyone else.

## Coordinates

The world points (launch, landing) are kept from the old code and match the core's y bounds; the edge
slots, the portal exit and the board tank's spot are transport-local, the first two from the core's
spawns. Orgrim's Hammer's deck rises along x, as its axethrower slots do, and its edge slots' and tank
spot's height follow it. Every deck is a gameobject floor on a transport: navprobe without the deck
placed reads each point off mesh with terrain 620 yd below, so neither the decks nor sight from a stand
to a target are checked; a new spot stands on deck the core's crew slots or the traces show.

**Where the ships stop**, from the core's data: the battle stops are the path nodes of the `TaxiPathNode`
DBC (paths 1814 and 1816 for the Alliance raid, 1818 and 1819 for the Horde), and a stop frame's heading
is the Catmull-Rom tangent plus π (`MotionTransport::Update`).

| Raid | Raid ship at (x, y) heading | Enemy ship at (x, y) heading | Origins apart |
|---|---|---|---|
| Alliance | Skybreaker (-377.2, 2073.5), 15.5° | Orgrim's Hammer (-384.9, 1989.8), 17.6° | 84 yd |
| Horde | Orgrim's Hammer (-438.1, 2395.7), 9.2° | Skybreaker (-435.9, 2475.3), 5.1° | 80 yd |

- **The cannon side faces the enemy ship** on all four ships: the cannons sit at transport-local y about
  -25 on the Skybreaker and +31 on Orgrim's Hammer, and the gun side's direction has a cosine of 0.92 to
  0.99 with the line to the other ship. The edge slots stand on the right side.
- Launch and landing re-derive to transport-local spots on those rails (Alliance: (-19, -23) on the
  Skybreaker, (12, 31) on the Hammer; Horde: (-3, 25), (-16, -25)), 24 and 30 yd apart as the jump needs.
- **The board tank's spot**, on the enemy ship's near rail, on the captain's side of the landing point:
  - Orgrim's Hammer (26, 24, 36.1): 15.8 yd from the landing point, 26 yd from Saurfang's post (36.4,
    0.2), 1.3 yd inboard of the axethrower slots at x 20.8 and 24.7, on deck the axethrowers walked in
    `8a026e2a0`'s traces; world (-367.4, 2020.5), inside the core's y 2025.
  - The Skybreaker (0, -20.5, 20.6): 16.1 yd from the landing point, 20 and 24 yd from Muradin's two
    spawns (1.3, -0.1) and (13.5, -0.2), on the edge-slot row the Alliance raid stands on its own
    Skybreaker, 1.6 yd outboard of the rifleman slot (-0.3, -18.9); world (-434.1, 2454.9), past the
    core's y 2445.
- Every hull y lies inside the core's bounds, bar the Alliance Skybreaker's rearmost cannon (y 2041, 1 yd
  short of 2042).
- The healers' four nearest edge slots stand 33 to 41 yd from the board tank's spot, every slot 31 to 45
  yd.
- Edge slots to the nearest enemy mortar: 84 to 93 yd (Alliance), 72 to 81 yd (Horde), out of every
  ranged player's reach: the cannons are the answer.

## Cheats

None. `gsb.battlefury` (Battle Fury stripped off the captain) is replaced by the return home and the
retreat. The fall snap (`NearTeleportTo` 5 yd under the deck) is gone: the core's rescue covers every
fall.

## Known gaps

- No coordinate or line of sight is checked: the decks are gameobject floors (see Coordinates).
- Lust seldom goes at the boarding: Heroism went out in 8 of 120 pulls on `81843dbe3`, at 0:53 to 2:40,
  and 11 of 120 on `670b6c835`.
  The shamans' lust node first arms long after the first hold (1:10 in 25N iccn1); not root-caused.
- A damage dealer with no pick (`gsb.target` `none`) falls back on the generic target, which the burst gate
  reads: the captain (25N 34 of 2063 personal casts on `670b6c835`) or an axethrower on the enemy ship,
  out of a melee dealer's reach. The boarding party's hold covers this until the first thaw; after it,
  boarders cast on gunners again (25N 246 casts on `670b6c835`, decks not split).
- The defensive thresholds are guesses until a pull shows the stacks against the tank's health.
- A home tank's window latch ends once fewer than 3 boarders sit on it (and none is a Veteran), so a wave
  that flaps around 3 can cost a second button every 12 s or so. Kept so each fresh wave gets one.
- A human holds no duty: a human tank on the captain gets the call, nothing else.

## Test runs

Scenario `icc-gunship` ([raid test runs](../../systems/raid-test-runs.md), DC `446c72a`): Marrowgar and
Deathwhisper set done, every member boarded on the docked raid ship, Muradin's gossip starts the battle.
Every pool is Alliance, so the Skybreaker has never been the enemy ship. 25N and 25H, with the 10-man
check at 10N and 10H.

**Done** by the rule, 8 of 10 clean per roster design on one build, with every `--guide` line passing in
every pull. Met at all four difficulties on `81843dbe3` (the near-rail spot): clean 25N A 9, B 9, C 9;
25H 10, 9, 10; 10N and 10H 30 of 30; the captain guide line passed in 116 of 120 pulls. Met again on
`670b6c835` (personal burst released): 25N and 25H 30 of 30 clean, 10N 30, 10H 29; the captain line
passed in 118 of 120, the saved-burst line, written after that build, in 1.

**Baseline** `670b6c835`, 30 kills each, median deaths 0 everywhere. 25N: 1:40, Cleave 3 and his melee 5
deaths in 5 pulls. 25H: 2:30, 7 in 2. 10N 1:29, 3 in 1; 10H 2:13, 11 in 3. The first freeze lasted a
median 34.3 s (25N), 35.8 (25H), 27.3 (10N), 29.9 (10H). The party went at the 15 s no-hold clause, before
any tank held the captain, in about 40% of freezes, where most deaths fall. Before the release
(`81843dbe3`) 25N lost 39 and kills took 1:52; before the near-rail spot (`8a026e2a0`, tank 6 yd from the
landing point) 25N lost 138 to Cleave and 25H 42.

**Open:** the defensive thresholds against the tank's health (`--defensives`), dodges against Explosion
hits, deaths by falls (the rescue's teleport 67335), the boarding party's saved burst (`--guide`, no pull
yet), lust at the boarding (Known gaps).

## What a trace answers

| Key | Shape | Says |
|---|---|---|
| `gsb.phase` | per bot | `fight`, `frozen` |
| `gsb.duty` | per bot | the roster above |
| `gsb.deck` | per bot | `friendly`, `enemy`, `between` (airborne), `cannon`, `falling` (6 yd under the lowest deck point) |
| `gsb.board` | per bot | Boarding |
| `gsb.stand` | per bot | `tank`, `landing`, `launch`, `exit`, `edge`, `none` |
| `gsb.target` | per bot | the pick's rule: `skull`, `captain`, `mage`, `boarder`, `gunner`, `mortar`, `none` |
| `gsb.cannon` | per cannoneer | the aim: `mortar`, `gunner`, `other`, `none`, `overheat` |
| `gsb.dodge` | per bot | `rocket`, `pitch`, `none` |
| `gsb.retreat` | per instance | the stack count a retreat latched at, 0 when it clears |
| `gsb.fury` | per instance | the captain's stacks at each thaw |
| `gsb.furywindow` | per instance | the board tank's defensive window the stacks open: 1, 2, 0 once gone |
| `gsb.defensive` | per tank bot | the button offered (cast name), `covered` once one runs, `none` with nothing ready, `idle` outside a window above 40% health |
| `gsb.humancall` | per call | the button a human tank was told to press |

Each mortar cast is a hazard circle (69679, 4 yd). No cheat key. `tools/botobs/bosses/icecrown_gunship_battle.py`:
`--phases`, `--duties`, `--decks`, `--boarding` (per freeze: the tank's go, a tank holding the captain, the
party's go, the return), `--targets`, `--cannons`, `--dodges`, `--defensives`, `--cleave` (each Cleave's
chain victims with their stand and distance from his target, and that target's distance from the landing
point's bots; `--summary`), `--burst` (damage dealers' burst casts by their `gsb.target` pick, the base
gate's veto rows on personal cooldowns, the boarding party's casts and `icc burst window` holds until the
first mage died, lust casts), `--cheats`, `--guide` (his Cleave target never within 10 yd of a board
healer on the landing point; no boarding-party burst before the first mage died but on its `mage` pick).
