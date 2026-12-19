# Sindragosa

Boss id 11, trace slug `sindragosa`, prefix `sg.` ([README](README.md)). Code:
`src/Ai/Raid/ICC/Sindragosa/`, stems `Sindragosa`, `SindragosaDrakes` and `SindragosaGauntlet` (a
definition each) and `SindragosaAdds` (the drakes' and gauntlet's actions, triggers, multipliers and
shared helpers). Mechanics: `boss_sindragosa.cpp`. Her gauntlet and her two drakes close the page.

## Mechanics

She is summoned once Rimefang and Spinestalker die, flies in, lands at (4419.19, 2484.57) and pulls
the zone; `IN_PROGRESS` from her `JustEngagedWith`, Berserk at 10 min. Combat reach 18.75, so her
melee reaches 21.6 yd from her centre; no taunt diminishing returns. Ids are 10N/25N/10H/25H, one id
for all four when no spelldifficulty row exists (none in the world DB either). "Landing" timers
restart at each touchdown. Radii are exact: a creature's or a player's area spell on players adds no
target size. Guides: the 25H video guide and its guild's assignment sheet (video, sheet), an
animated 25H video (animated), Warcraft Tavern (WT), Wowhead (WH), the gauntlet blog.

| Ability | Script | Guide | Bot |
|---|---|---|---|
| Frost Aura 70084/71050/71051/71052 | 3000/4500/4500/6000 Frost per 3 s within 80 yd, all fight | Frost Resistance Aura | resist hook, frost, from an Aura Mastery paladin where one can |
| Cleave 19983 | 10 s, then 10-15 s (13-15 s after landing); her victim and up to 9 neighbours; she parries hits from her front 180° | stand at her side; video: never in front, parries haste her | only her holder in front; melee 103° off her facing |
| Tail Smash 71077 | 20 s, then 22-27 s (19-23 s after her landing descent starts, 16-20 s after she touches down), 1 s cast; 11.25-18.75k and knockback within 20 yd of a point 20 yd behind her | stand at her side | no stand within 23 yd of that point; a stand or carrier walk crossing it waits the smash out |
| Frost Breath 69649/71056/71057/71058 | 8-12 s, then 20-25 s (7-10 s after landing), 1.5 s cast; 27.75-32.25k/37-43k/37-43k/55.5-64.5k Frost in a 60 yd cone, 75° on 10N (`spell_cone` rows on 69649 and 73061) and 24° otherwise, plus anyone within 2 yd of her centre at any bearing (`IsWithinBoundaryRadius`); -50% attack speed and -15% run speed for 90 s, stacking | tank cooldowns, Frost Resistance; Hand of Freedom on the tank as the air phase starts | holder alone in front; Hand of Freedom; tank buttons |
| Frost Breath 73061/73062/73063/73064 | last phase, same timer; 10 s debuff, no slow | swap to a Mystic Buffet-free tank a few seconds before each breath, or every 3 with cooldowns; WH: 1 tank with cooldowns and externals; video: swap every 3-5 stacks, a cooldown per breath above 5-6; animated: swap at 0-1 Buffet stacks just before each breath, a cooldown from 3 | swap 16 s after each breath, a missed taunt back to F; buttons from 3 Buffet stacks; a healer external on a holder no swap relieves from 5 |
| Permeating Chill 70107 | on every player, refreshed by 70109 every 5 s: 20% on a melee or ranged auto attack or melee-class hit on her for Chilled to the Bone 70106, no proc cooldown, 1000 Frost per 2 s per stack, 8 s refreshed | pause attacks at 5-8 stacks; video: fewer in the last phase, reset near 35%; animated: rogues clear them with Cloak of Shadows, melee hit tombs meanwhile | non-holders stop at 6 until it drops: at 1 on the ground from 38%, at 4 in the last phase, where melee wear the newest tomb meanwhile; a rogue at its stop casts Cloak of Shadows when ready and keeps attacking |
| Unchained Magic 69762 | 9-14 s, then 30-35 s (12-17 s after landing); 30 s on one healer and one caster DPS (10-man), three each (25-man); every spell cast stacks Instability 69766 (5 s, refreshed), whose expiry casts Backlash 69770/71044/71045/71046, 2000 Arcane per stack, on heroic to allies within 20 yd as well | WT 2-3 stacks, WH 3-5; heroic: leave the raid, DPS to the tail side, healers to the head side; video: carriers stop casting; animated: last phase 2-3 stacks, Divine Shield or Ice Block, free in the last seconds | spells held at 3 stacks, in the last phase at 2 (heroic at once), free under her 8%; a holy paladin's Divine Shield or mage's Ice Block once in the last phase; heroic: a grid node 24 yd off the raid and 25 yd off other carriers, kept into the air until Instability drops, spells held while anyone else is within 23 yd and in the air |
| Icy Grip 70117, Blistering Cold 70123/71047/71048/71049 | grip at 33.5 s, 35-40 s after her landing descent starts (32-37 s after she touches down); last phase 35-40 s after it starts, then 65-70 s after each Cold. Pulls everyone within 100 yd and in sight onto her, except holders of Tank Marker 71038 (her melee hit in the last 30 s); 1 s later a 5 s cast, 30k/35k/45k/60k Frost within 25 yd | everyone runs past 25 yd; video: the tank just past it and straight back; sheet: AM or DS on the first two last-phase Colds | forced run past 29.5 yd, the holder to 27 yd along her front, a free tank left off her to 27 yd on its flank, healers and the frost aura paladin to a grid node in heal range of it, the rest to the nearest flank escape clear of beacons and tombs; raid cover; on the ground HoTs on the holder before the grip, an external and its button as the Cold lands |
| Frost Beacon 70126 (air) | 50 s, then 110 s after each takeoff while above 35%: passive, up 20 yd, to (4476, 2484, 248); 69712 then 69675 beacon 2/5/2/6 random players not Frost-Imbued or immune | WH: beacons 2 by 2 at the stair foot, each pair over 10 yd from the next, raid up the stairs; WT: 3 rows of 2 (10-man a triangle); sheet: two columns of three 10 yd apart | two columns of three north of L, everyone else staged on the balcony |
| Ice Tomb 70157 | 7 s after the beacon: 15.6-16.4k Frost and a stun on the target and everyone within 10 yd, other beacons included, then tomb 36980 (38320/38321/38322, 113k/453k/113k/453k in the DB, 652,626 in 25N and 25H traces) with ice block GO 201722 blocking sight; inside, -99% Frost damage taken; Asphyxiation 71665, 8% max health per s, after 22.5 s, about as the 4th bomb lands | stay 10 yd off a beacon; a pair takes 2x16k; HoTs on beacons; damage tombs to 20%, break them after the last bomb; video and sheet: Aura Mastery or Divine Sacrifice per tomb set, alternating two paladins | 12 yd beacon dodge; HoTs and shields; raid cover; tombs held at 10% (10-man 15%), those kept for the 4th bomb's hides 5 points higher, DoTs and area damage off them from 15 points above, DPS burst cooldowns on them, broken after the 4th bomb, or as a spare from the 3rd or on Asphyxiation once nobody hides behind it from a live bomb; an asphyxiating prisoner healed first where a healer sees it, by a raid healer inside its block |
| Frost Bomb 69846, 69845/71053/71054/71055 | from (4525.6, 2485.15, 245.1), the far station (the near one, where she casts the beacons, is 49.6 yd off), 7 s after the beacons then every 6 s, four per air phase: a 1 s cast drops marker 37186 (aura 70022) at a random point x 4350-4425, y 2450-2525, 3 yd off ice blocks; 5.5 s later 23.6-26.4k/23.6-26.4k/188.5-211.5k/188.5-211.5k Frost to everyone in its sight. She flies back 5.5 s after the 4th cast, 1 s before it lands | hide behind a tomb | 3.5 yd behind the nearest tomb on the marker's far side |
| Mystic Buffet 70128, 70127/72528/72529/72530 | last phase, from 35% (latched; reached in the air, from touchdown), no more air phases; every 6 s +10/15/20/20% magic damage taken per stack, 8 s, to everyone in sight by GO models only; a player melee-attacking her within melee range is always hit | hide behind a tomb at 3 stacks, auto attack off; video: healers at once, the tank in sight; animated: healers take turns so one reaches the tank | hide at 3 stacks, the free tank and healers at 1, until it drops, healers until the tomb dies; tank healers only in reach of the holder |
| Frost Beacon 70126 (last phase) | 7-10 s in, then 18-22 s: one random player within 80 yd who is not her victim and has no Tank Marker | WH: the tomb on the outer circle 25 yd off her, alternating sides, away from the melee; break the previous tomb once the next exists, within 20 s; video: damage the current tomb, finish it as the next lands; Divine Sacrifice and Hymn on the first two tombs; animated: just outside Blistering Cold, alternating | two spots 27-28 yd off her; ranged and chilled or hiding melee wear the newest to its floor, ranged break older ones; raid cover |

Cloak of Shadows, Divine Shield and Ice Block purge Chilled to the Bone, Unchained Magic and
Instability; a purged Instability casts no Backlash, which only its expiry does.

## Phase

`IccSindragosaPhase(bot, boss)` reads her script's state and publishes `sg.phase`: `air` while in
combat and passive (takeoff to touchdown), `last` at 35% or under on the ground, else `ground`. She
comes from guid slot 11, and every predicate is false unless she is alive and the bot within 120 yd
of L; for a bot within those 120 yd her stand row, movement rule, spell movers and caster-form blocks,
and tick also run between pulls, the drakes' fight included. A wipe or a kill resets the state.

## Layout

The fight is held on the far side, her facing north onto the balcony (x 4434-4474, 55 yd wide at x
4444-4454, 10 yd at its tip; bots stood on it to x 4476 on her line): hold spot H (4426.0, 2484.57).
While her latched spot lies over 2 yd south of H (after each landing and at the pull, `sg.drag` `1`),
the holder's stand is the drag spot (4446.75, 2484.57), H plus her 20.75 yd chase stop. As she lands
the holder is still south of her (x 4407-4413), so at the pull she chases it walking past her. Every
tank takes the drag spot in the air once the tombs are let go, so she lands and chases a still tank
to H.

Her chase (core `ChaseMovementGenerator`) stops 20.75 yd off a still victim (checked every 0.4 s),
but runs onto one that moves while she chase-moves, or that stands 20.75-21.6 yd off (her melee
range) when she re-paths, as after every cast. So the holder, on T or the drag spot, stands still
while she chase-moves at it or stands beyond her melee range (`sg.stand` `hold`), and T sits 18 yd
out: her chase stop less the 2 yd latch drift.

Ground stands are polar from her latched spot, re-latched once she stands still 2 yd off it (θ from
+x, north, toward +y, west; r in yd), round L through her fly-in and nowhere while she idles at L
after a wipe. A stand parks within 1 yd and walks back past 2.5. Floor checks
(`ValidateStaticFloorPoint`, 1.5 yd): M, F, S, A and B once per latch, turned 10° toward her tail
while off the floor, up to 60° and never within 23 yd of the Tail Smash point; Tout at 0, +15, −15,
+30, −30°; escapes off the floor rank last; hides where used. A floor point over 10 yd off the
height asked (her latched spot, the tomb) is off the floor: off the balcony the check returns the
ground far below (z about −115), and her snapshot z reads up to 3.4 yd over the floor. With no floor
spot, T (never turned), M, F, S, A, B, Tout and the best escape probe the ground from her along the
stand's bearing every 0.5 yd and take the spot 2 yd short of where it first lies over 10 yd off her
height, her own spot when that is within 2 yd of her. Not a navmesh raycast: a bot's raycast skips a
spot with no navmesh within 3 yd ([pitfalls](../../engine/pitfalls.md)).

| Stand | θ, r | Who |
|---|---|---|
| T | 0, 18 | the holder; the swapper from 12 s after a last-phase breath |
| M | 257, 17 | melee: 103° off her facing, 23.2 yd off the Tail Smash point |
| F | 45, 18 | the free tank, but a swapper on its walk: her front flank, away from M and S, 13.8 yd off T; (4438.73, 2497.30) at H, on the navmesh |
| S | 270, 30 | ranged and healers |
| Tout | 0, 27 | the holder's Blistering Cold run |
| free out | 45, 27; 60, 75 off the floor | a free tank's Blistering Cold run from over 4.5 yd off her |
| heal-range escape | the nearest grid node 29.5-36 yd off her, 25-32 yd off the holder's Tout and 45° or more off her breath line on S's side (clears the 10N cone too; the walk back to S from the other side crosses her front within Cleave's 10 yd of T) | healers' and a paladin's under its own Frost Resistance Aura run; one 12 yd clear of beacons, 8 yd of tombs and, heroic, 23 yd of anyone holding Instability, else the escapes |
| escape | nearest of 270/250, 30 and 230, 31 | everyone else's run, one 12 yd clear of beacons and 8 yd of tombs first |
| last-phase tomb spots A, B | 310, 27; 235, 28 | hides 4 yd behind them from her; B 23.3 yd off the Tail Smash point |

A and B at H: (4443.36, 2463.89) and (4409.94, 2461.63), z 203.38. Navprobed there: A, B and their
hides (3x3 grids at 1 yd) settle at 203.380-203.386, and the walks to them from T, M and S are
normal paths. With her drifted north, the Unchained grid (below) puts A's hide off the balcony's
east edge from 6 yd (at A's old 31 yd), S and the first escape from 12, and Tout past the tip from
about 20.

A tomb hides its hide from her: with ice block GO 201722 placed at A or B (display 9244, scale 1.5,
four rotations), every spot 2-5 yd behind it within 1.5 yd of her line through it is out of her
sight, 2.5 yd off that line depends on the rotation, and 3 yd off sees her. The result is the same
whether her sight ray starts at her full combat reach or 70% of it.

**Heroic Unchained Magic grid.** Every 5 yd node round L (x −65 to +55, y −55 to +65) on the floor:
450 nodes, `navprobe --nav 0x09` settled Z 203.373-203.389, static sight to her at L and 15 and 30 yd
west; 7 nodes failing that sight are out. A node serves a carrier while it is 28 yd or more off her,
22° or more off her breath line toward T within 62 yd, 23 yd off the Tail Smash point (θ180, 20), 24
yd off T, Tout, M, S, the escapes, on the ground F, in the last phase A, B and their hides, and 25 yd
off every other carrier's node. Healers pick first, only nodes 45° or more off her breath line on
S's side: T within 38 yd and in static sight (eight sight tries), else S within 38, else the node
nearest S; the rest within 46 yd of her (a 30 yd spell plus both combat reaches), nearest S. A
carrier keeps its node until her drift fouls it, a healer also once its node leaves S's side. One
carrying Instability then (or with no node) takes the clear node nearest itself at any distance
from her, those whose straight walk stays 23 yd off the raid's spots and every non-carrier first,
and gives it up once Instability drops: a walk to the node nearest S, or one within 46 yd of her,
crossed the raid and splashed Backlash on it. In an air phase a carrier keeps its node only while
Instability lasts, and picks none. Not re-modelled for the far side.

Air phase, absolute, z 203.38: everyone not beaconed stages on the balcony at (4453.0, 2484.57);
beacons take the free spot nearest them, the nearest bot and spot paired first: 25-man two columns
at x 4426 and 4439, each at y 2471.57, 2484.57 and 2497.57, 10-man (4432.5, 2478.07) and (4432.5,
2491.07). Spots sit 13 yd apart, out of each other's 10 yd with both parked a yard short; the stage
is 14 yd off the nearest. Markers land south of x 4425, so bomb hides fall between the columns and
the stage. Stage detours (Duties), unprobed: x 4453.0, y 2454.57-2472.57 and 2496.57-2514.57.

Reach from the floor, after both combat reaches (18.75 + 1.5): at the beacon point (4476.0, 2484.4,
247.9) a 30 yd spell reaches her within 23.2 yd across (the stage 23.0), a 40 yd one within 40.6; at
the far station nothing on the floor does (the balcony tip (4474.2, 2484.6) is 46 yd off), and she
stays there through all four bombs. Damage on her in the air comes as she rises, beacons and lands.
Frost Aura reaches 81.5 yd from the far station (radius plus the target's size), the stage 83.7.

## Duties

One `RaidInstanceState`: a 200 ms scan within 150 yd of L for tombs 36980 and Frost Bomb markers
37186 with 70022, duties every 250 ms, then per bot the holds, the brake and one walk, highest first:
Blistering Cold, splash, block heal, bomb hide, beacon, buffet hide, unchained, stand. A walk whose
spot moves, or that takes over from another of hers, goes out at once rather than wait out the last
move, which the move gate otherwise held for seconds. Nitro Boosts (`sg.boost`)
go only on a Cold run, beacon walk or bomb hide that at the bot's run speed would arrive less than
0.5 s before its hit: the Cold's cast left to 26 yd off her, the beacon's aura left, the marker's
5.5 s.

- **Tanks** (`sg.tank`): the holder is her victim when a group tank, else the last holder while alive
  and untombed, else the group's main tank, else the first untombed bot tank; other bot tanks are free.
  A free tank waits at F, held off her like the brake (no target, auto attack off, `sg.target`
  `flank`), until a holder death makes it the holder or, in the last phase, it is elected swapper.
  The holder taunts her back off a non-tank or a tombed tank (no taunt DR); generic taunts are
  blocked. From her fly-in, warrior tank bots take Defensive Stance and druid ones bear form, which
  Taunt and Growl need.
- **Fly-in** (she is unattackable and out of combat): healer bots put Power Word: Shield, Renew,
  Rejuvenation, Lifebloom or Riptide on each tank in 38 yd and sight, the holder first; a paladin's
  Sacred Shield goes on the first only, since a recast moves it. On the ground, while `sg.gripstop`
  holds, tank-side healer bots not unchained-held load the same on the holder alone.
- **Swap**: in the last phase, from 12 s after a breath, the first free bot tank untombed, unbeaconed,
  at Mystic Buffet ≤ 2 and with its taunt ready walks to T, taunts from 16 s once within 5 yd of T
  (`sg.swap`), and the roles flip on the next duty pass. Still not her victim 1 s after its taunt, the
  swapper missed: it goes back to F as a free tank and isn't retried before the next breath.
  `sg.breath` counts her casts of either breath.
- **Holder cover** (`sg.cover`): a holder without one gets the nearest healer bot's Pain Suppression,
  Guardian Spirit or Hand of Sacrifice in that spell's range (Hand of Sacrifice's 30 yd misses T from
  S) and sight, unchained-held healers skipped; every such external lasts 8 s or more. Due on the
  ground from 1.5 s before a Blistering Cold lands until 4 s after, and 8 s from her first landing;
  in the last phase from 18 s after a breath or through one, while no swap relieves it (none
  elected, or it missed) and it carries 5 Buffet stacks or more.
- **Brake** (`sg.brake`): air phases too (her threat carries into the landing), non-holders but healers
  and a swapper past its taunt, at 90% of the holder's threat until 80%. Nothing of theirs lands on her,
  nor area damage within 30 yd of her.
- **Blistering Cold** (`sg.cold`): while she casts it, bots within 29.5 yd run, forced, the cast
  interrupted: the holder to Tout, a free tank over 4.5 yd off her (Icy Grip skips it under her
  Tank Marker, and its own stand action can cut the grip's jump short) to 27 yd on F's 45°,
  turning up to 30° off her breath line for the floor (`free out`; to the escapes it crossed her
  front and stood 20 yd out as the Cold landed), a heroic carrier to its node, healers and a
  paladin under its own Frost Resistance Aura to the heal-range escape, the rest to the nearest
  escape 12 yd clear of every beaconed member and spot and 8 yd of every tomb, else the nearest.
  Bots already out hold still, but for heal-range runners other than carriers more than 32
  yd off the holder's Tout, which take a heal-range node whose straight walk keeps 26 yd off her, if
  one is free: a bot hiding behind a tomb is out of Icy Grip's sight. A heal-range runner without
  Instability whose Unchained Magic ends by 1 s after the Cold lands runs as a non-carrier; one on
  its carrier node's run whose Unchained Magic and Instability drop mid-run picks again as a
  non-carrier once outside 29.5 yd. A last-phase beaconed bot whose spot lies over 26 yd off her
  walks there instead, in or out (`beacon`).
- **Tail Smash**: due 21 s after the pull and 17 s after a touchdown, then 23 s after each cast
  starts (her live cast times it); a smash due during her Blistering Cold cast comes as it lands.
  Within 23 yd of the point behind her (her live facing) is the zone. A stand, Unchained or buffet
  walk, or a Cold walk once outside the Cold's 29.5 yd, from outside the zone whose straight line
  enters it waits (`sg.stand` `tail`) while the smash is due before the walk leaves it, plus 1 s,
  until 6 s past due. A bot inside the zone steps out (`dodge`, cutting its cast) the same while, to
  24 yd off the point: straight away from it unless that lies ahead of her center, else sideways at
  her center or behind, its own side first, the far side only if reached before the smash; on the
  floor, 12 yd clear of beacons and, while she casts the Cold, from and to outside its 29.5 yd. A
  splash, bomb hide or beacon walk goes first.
  Never the holder or swapper, a bot holding Instability, beaconed or tombed, or in the air.
- **Unchained Magic** (`sg.unchained`): a carrier at 3 Instability holds every spell, heals included,
  until Instability drops; in the last phase at 2, heroic carriers from the start, none under her 8%.
  Once in the last phase, a holy paladin carrier casts Divine Shield and a mage carrier Ice Block,
  cancelled as soon as it lands, not while beaconed, tombed or under her Blistering Cold cast, nor
  under Forbearance or Hypothermia. Heroic: carriers walk
  to their grid node while they carry Unchained Magic or Instability, cutting a cast (one finished on
  the way stacks Instability); one holding Instability with nobody within 23 yd waits where it
  stands, its casts held and cut, while its straight walk passes within 23 yd of a non-carrier
  (`sg.unchained` ` wait`); once waiting, someone walking within 23 yd lets it go only on a walk
  that comes no nearer them.
  They hold while any living non-carrier is within 23 yd, through air phases, and on the ground from
  6.5 s before her earliest Icy Grip (33.5 s after the pull, 32 s after she touches down) until the
  Cold's cast ends (`sg.gripstop`). A carrier's cast in progress as heroic's last phase, grip stop,
  air phase or a non-carrier within 23 yd holds it, or normal's last-phase 2 stacks, is cut
  (`RequestSpellInterrupt` from the duty pass: a bot mid-cast runs no tick), so a cast begun before
  Unchained Magic landed stacks no Instability for the walk out.
- **Chilled to the Bone** (`sg.chilled`): a non-holder at 6 stacks drops her, auto attack and auto
  shot until the aura is gone; at 1 on the ground from 38%, so none is left at 35%, and at 4 in the
  last phase. A rogue at its stop or one over it casts Cloak of Shadows when ready and keeps
  attacking.
- **Air phase**: at takeoff all but beacons and heroic carriers kept on their node walk to the
  stage; beacons (70126, `sg.beacon` 1-6) walk to their spot, forced, the cast interrupted. A
  non-beacon within 12 yd of a beaconed player or its spot moves to 13.5 yd (`sg.splash`): to its
  next destination when that and the straight walk there are clear, else a hazard sweep, its ground
  within 10 yd of the bot's height, retried after 1 s; on the ground, from 7 s before a Tail Smash
  is due to 6 s past, neither within 23 yd of its point unless the sweep finds nothing else. A stand
  whose straight walk passes within 12 yd of one (the columns sit between the ground stands and the
  stage) waits, its walk stopped (`sg.stand` `wait`), except a stage walk that finds a detour: a
  point 12-30 yd east or west of the stage, every 3 yd, 12 yd clear of each beaconed player and
  spot, as are the bot's straight line there and its navmesh path (a normal path ending within 1.5
  yd of the point), shortest walk via it first. A floor raycast from the bot instead failed every
  detour for healers on S's far nodes, across the lower step. Heroic, a stage walk passing within 23
  yd of another member holding Instability (a carrier kept on its node) waits too.
  Healers put Renew, Power Word: Shield, Rejuvenation or Riptide on beaconed members. Once tombs
  exist, the live marker that goes off first sends every bot 3.5 yd behind a tomb on its far side (a
  hide spot), among tombs 3 yd or more off the marker. Of the hides it reaches at run speed 1 s
  before the blast it takes the most health above the floor per bot already latched there plus one,
  the nearest on a tie, but keeps its last hide's tomb while that scores 75% of the best; none
  reached, the nearest. Latched per marker (`sg.hide` `bomb`); between bombs bots hold at their last
  hide.
  Tombs stay held (`sg.tombhold`) until `sg.bombs` counted four and none is live, or she left both
  stations with none live. Once three markers have blasted and one is live, half the air tombs, at
  least two, are kept for its hides (`sg.tombkeep`): those with a hide spot from it, unskulled, 3 yd
  or more off it, prisoners out of danger first, then tombs over the kept floor (below), then other,
  healer, tank, then the healthiest. Bots hiding elsewhere re-pick among them; the rest are spare:
  no longer held.
- **Last phase**: the first beacon walks to A, each later one to the spot the one before did not
  take, unless a tomb sits within 6 yd of that spot and none of the other (`sg.beacon` 7, 8).
  At 3 Mystic Buffet stacks (the free tank and healers at 1) a non-holder hides 4 yd behind the
  newest tomb from her (a hide spot), auto attack off unless on a tomb, until the aura drops (a
  healer stays) or the tomb dies, one try per tomb (`sg.hide` `buffet`), the free tank's renewed only
  once it holds or swaps. While a member is beaconed, a free tank at 1 stack or more and not hiding
  waits 13 yd off the spot of the beacon with the most time left, straight behind it from her, else
  turned up to 120° in 20° steps, nearer side first, on the floor, 23 yd off the Tail Smash point
  and 12 yd off every beacon's spot (`sg.hide` `wait`); it keeps the wait 1.5 s past the last
  beacon, so it steps behind the tomb as it lands. A tomb whose hider, alive and stacked, took it
  in the last 14 s (a player: reached within 3.5 yd of its hide spot) is covered (`sg.tombcover`):
  held 20 points over its floor, broken only for a prisoner in danger. Raid healers
  (`sg.healer` `2`) hide behind any tomb, other healers only where the holder stays within 38 yd of
  the spot (behind A, not B), the holder and swapper never, a heroic carrier only without
  Instability.
- **Hide spots** step 1 yd toward the tomb, twice at most, while off the floor, checked by a navmesh
  raycast from the tomb: one from the bot fails along the floor's edge, so ranged and healers at S
  skipped hides behind A that melee took.
- **Raid cover** (`sg.raidcover`): a hit dealt from 3 s before it lands: a tomb set (the earliest Frost
  Beacon running out) in the air or the last phase, else a last-phase Blistering Cold cast. Each air
  set, the last phase's first tomb and every last-phase Cold gets one paladin's Aura Mastery (the
  caster under its own Frost Resistance Aura), else Divine Sacrifice (Divine Guardian talented, 50%
  health or more); the last phase's first two tombs also a priest's Divine Hymn, a healer first.
  Lowest guid; a bot dealt it untombed, without Unchained Magic, the spell ready and paid for, a Hymn
  caster unbeaconed. Retried each duty pass until dealt, erased (`0`) as the hit lands. The bot casts
  it over any cast, a Hymn standing still once out of a splash dodge, whose forced walk would cut the
  channel; the class nodes for Aura Mastery and Divine Sacrifice are blocked while live, Hymn's until
  the second last-phase tomb has landed. Once a pull, in the last phase with no deal open and the
  living untombed members' average health under 55%, a spare Aura Mastery is dealt the same way, kept
  3 s (`sg.spare`).
- **Heal split** (`sg.healer`): in combat, healer bots alive, untombed and not unchained-held rank holy
  paladin, discipline priest, druid, shaman, holy priest; the last two in five, rounded, at least one
  from two healers, heal the raid (`2`), the rest the tanks (`1`), re-split each duty pass. Each heals
  the lowest of its side in reach and sight, tanks under `AlmostFullHealth`, the rest under
  `MediumHealth`, but first and under `AlmostFullHealth` a beaconed non-tank, so it lives through its
  Ice Tomb hit, and a prisoner of its side once Asphyxiation has removed 69700 (in sight only from
  within about 2 yd of its tomb's centre, inside the ice block); with its throughput heals, above the
  generic medium heals and below the critical.
  A healer bot walking to its stand, neither unchained-held nor beaconed, stops while a tank in 38
  yd and sight is under 50% (`sg.stand` `heal`) and heals the lowest such tank, whatever its side;
  one already at its stand keeps its side, and every other walk still goes first.
- **Block heal** (`sg.hide` `block`): a raid healer bot in combat, untombed, unbeaconed, without
  Unchained Magic and not unchained-held stands inside the ice block of a tomb whose prisoner, not
  itself, asphyxiates: 1.5 yd behind its centre from the oldest live marker in the air, else from
  her. There it heals that prisoner before anyone, under `AlmostFullHealth`, in reach and sight. One
  healer per tomb; it keeps its tomb while open, else takes the one DPS break last (prisoner other,
  healer, then tank; the healthiest; the nearest). On the ground a tomb is open only over 62 yd from
  her, or 40° or more off her line to her victim (else her facing) and over 4.5 yd from her centre:
  out of Frost Breath and Cleave. A bomb hide behind another tomb and a Tail Smash dodge go first,
  and it waits out a due Tail Smash it would walk into (`sg.stand` `tail`); the walk cuts no cast.
- **Hand of Freedom**: the nearest paladin within 30 yd with it ready, one per tank, on each tank
  carrying Frost Breath in the first 6 s of an air phase and on the holder at 3 breath stacks.
- **Tank buttons** (`sg.defensive`, `sg.humancall`): the holder on each breath cast at 3 Buffet stacks
  in the last phase or under 50%, any tank under 40%, magic buttons such as Anti-Magic Shell counting
  since the breath is frost; on the ground the holder from 1.5 s before a Blistering Cold lands until
  4 s after, as her swings resume, physical buttons only; class buttons held to 25%; a human tank is
  called on the same windows.
- **Hooks**: lust only in the last phase; a DPS bot's burst cooldowns on her only in the last phase,
  before it only on an air tomb unheld or over its wear line, never on a last-phase tomb (Ice Tomb
  36980 registered through `AllowPersonalBurstOnAdds` in the shared ICC script loader); no Army of
  the Dead, Summon Gargoyle, Mirror Image, Force of Nature or Fire Elemental Totem while a bot
  targets a held tomb, whose floor can't stop what they summon; opener boss 36853; frost resistance
  all fight, its aura going to an Aura Mastery paladin.

`GetSgTarget` (`sg.target`), tanks and DPS: a player's skull on her or a tomb, except her for a
restrained bot (braked, chilled, or a free tank at F), to whom tombs stay open since
Permeating Chill procs and threat build only on her; nothing for a tombed or unchained-held bot, nor
for a DPS bot while the ICC opener holds it on her (`opener`), and a buffet-hiding one gets no skull
and only a tomb in its sight. In the air, ranged
break an asphyxiating or spare tomb in sight nobody hides behind from a live bomb (a player hides
within 3.5 yd of the spot 3.5 yd behind it), on heroic none within 4 s of a blast (the oldest live
marker's 5.5 s), then each bot takes its last hide's tomb above the floor and ranged also the
highest held one above it; once released, everyone breaks them. With no
tomb to take, an unbraked, unchilled ranged DPS bot takes her while she is within 30 yd after both
combat reaches and in sight (`flying`). On the ground, ranged break any tomb but the last phase's
newest and covered ones (air leftovers, older tombs, a prisoner asphyxiating or under 40%), then
wear the newest to its floor (`tomb`); in the last phase a melee DPS bot chilled or hiding behind
the newest tomb wears that one to its floor, in sight while hiding, and drops its M stand while on
it (`wear`);
melee DPS bots not hiding, braked or chilled ones too, break air tombs in her back half, 90° or more
off her line to her victim (else her facing), and drop their M stand while on one (`rear`); else
her, but nothing for a restrained or hiding bot.
Tombs go danger first, then prisoner tank, healer, other, lowest first (`rear` nearest first); one
the bot can't attack yields the next.

Held tombs (air tombs but those breakable before release, the last phase's newest and covered ones)
stop at a floor, air tombs 10% (15% on 10-man), kept ones 5 points higher (`KEPT_TOMB_MARGIN_PCT`),
the last phase's 20% (40%), covered ones 20 points higher (`TOMB_COVER_MARGIN_PCT`): a live
multiplier zeroes all damage on one at the floor, and from its wear line (the floor plus 15 points
in the air, 25 in the last phase) mostly periodic casts (more damage from
ticks than the hit, at base values) and `SpellSplashes`/`SummonSplashes` area damage within 12 yd;
the hold node stops auto attack and calls the pet off one at the floor, and stops a hiding bot's off
a tomb. A bot mid-cast runs no triggers, so the duty pass interrupts a duty bot's cast or channel on
a held tomb at its floor (`CutFlooredTombCasts`).

Rules: `OwnTargeting`; while the resolver holds a tank or DPS bot, a `Block` of the pickers, follow,
random moves and the pet picker; spells blocked while unchained-held; `OwnMovement` over every Mover
row, Attack kept; spell movers blocked; `AvoidAoe` (it flees a few yards at most, against the forced
runs) and tanks' taunts blocked while live, tanks' caster
form through her fly-in too; the tank defensive hold; the raid cover holds.

## Decisions

Source, then the choice:

- The user, over WT, WH and the sheet (the raid on her south flank toward the stairs, the holder 20 yd
  west): the fight on the far side, so the raid keeps damage on her while she flies (less room there,
  the video says). The holder north on the balcony; the raid on her east flank, where the balcony is
  wider (its edge 30 yd east of her line, 25 west). The video (melee off her front, which parries and
  hastes her): M 103° off her facing, as far round as 23 yd off the Tail Smash point and her 21.6 yd
  reach allow.
- Video (the tank steps just past 25 yd and straight back, so she stays): Tout 27 yd out. The core
  chases the moment her cast ends, so the holder waits there for her instead.
- Each landing resets her to L: the holder drags her 6.8 yd north to H. She drifts about 6 yd toward
  the holder per Blistering Cold (Tout less her chase stop), onto the narrowing balcony, and the stands
  follow, floor-checked.
- WT and WH (a Buffet-free tank before each breath): the swap 16 s after each breath, her next coming
  20-25 s after it. WH (the tank comes fresh from behind a tomb): the free tank hides from 1 stack.
  The user, after the video (holds after the first swap at most 31 s, handed over at up to 5
  stacks, taken at 0-2): it takes her back at 2 or less, rather than 1.
- One bot tank: no damage dealer stands in for the swap. Her swing is about 29-40k raw on 10N and 56-77k
  on 25N every 1.5 s with parry haste (creature damage scales with attack time), so a damage dealer's
  armor takes roughly 15-21k and 30-41k a swing for a whole breath cycle. WH (1 tank with cooldowns
  and high DPS; externals on the breaths): the lone holder gets a healer external from 5 stacks, lust
  in the last phase.
- Animated (a cooldown from 3 stacks) over the video (above 5-6): tank buttons from 3; healer
  externals stay at 5. On window 156's 25N damage rows, breaths at 3-4 stacks killed their tank 7 of
  24 times, at 0-2 8 of 47. No taunt from behind a tomb, as the animated guide does: our taunt needs
  sight of her, which the tomb hiding the tank blocks, and would pull her toward the raid's side.
- A taunt's 8 s cooldown outlasts the 4-9 s left before the breath: a missed swap goes back to F rather
  than share the breath, and the holder's cover takes over.
- The swapper taunts only from T: on fffd5c2d1 swappers elected at the last phase's start or late
  taunted from M or mid-walk, turning her breath onto the raid (about 77 hits in 6 25N pulls).
- The user: on the ground the free tank waits at her front flank, F, off her, rather than at M,
  where each turn of hers onto it swept her breath and Cleave through M and S (on 2d065a8dd 104 25H
  ground Frost Breath and 52 Cleave hits on non-tanks). With no damage of its own it can't pull her
  off the holder, so on a holder death she takes the top damage dealer until its taunt lands. The
  user: between last-phase swaps too, walking to T for each; on 1a2673e0e the last phase's free
  tank at M held a T or M stand 16-68 s a pull and cast on her in most. Held off her only until
  elected: held, the swapper's attack would stop as its taunt lands.
- The user: from 1 Buffet stack the last phase's free tank hides behind the newest tomb at A or B,
  walking ahead while its beacon is out, rather than behind B's tombs only: on 7a2e2c5b5 it reached
  them a median 9-10 s after they landed, its stacks seldom fell, and the swaps stalled (Known
  gaps). It waits just outside the beacon's 12 yd splash. Otherwise it waits at F; should a window
  show it reaching its tomb over 5 s after the tomb lands (`328 tomb arrival`), that wait moves to
  about 325°/18, between T and A.
- Video (a tomb is kept while someone hides behind it): a tomb covering a stacked hider holds 20
  points over its floor, for 14 s per hide at most, against Asphyxiation. On 7a2e2c5b5 the last
  phase's first tomb, always at A with the raid at 3 stacks behind it, reached its floor in about
  7.5 s and died a median 12-13 s after landing, as DoTs and procs landed before the floor carried
  it through (later tombs 20-22 s); 82 of 465 25H hiders behind it were left stacked as it died.
- Backlash's 20 yd plus both parks, and WH (carriers leave the stack): heroic carriers on the probed
  grid, 25 yd apart and 24 yd off the raid's spots, picked live since she drifts. Healers toward the
  holder, else the raid, rather than WH's fixed head and tail sides, which run out of floor once she
  drifts; damage dealers within spell reach of her. The user: healers pick first, since with damage
  dealers first healer nodes lay a median 62 yd off the holder on eb505e4c1, and on 72e8bfe59 the
  25H holder died at 1:41-1:50 in 5 pulls after two or three healer carriers walked 51-74 yd off.
  The user: healer carriers on S's side only, as the heal-range escape; on fffd5c2d1 Cleave killed
  healers walking back to S from tank-side nodes at 0:41-0:48 in 4 of 30 25H pulls.
- Video (carriers stop casting), the user: Icy Grip pulls heroic carriers into the raid, so they stop
  6.5 s before it (Instability's 5 s plus slack) until the Cold ends; normal Backlash hits only the
  carrier. The user: a carrier with Instability at takeoff keeps its ground node until it drops,
  rather than splash the stage. Heroic carriers hold through air phases so it drops.
- A carrier holding Instability, also one whose Instability landed after its pick, takes the node
  nearest itself at any distance, and once clear of everyone holds its casts and waits for it to
  drop, rather than walk through the raid: on ab30657c7 such walks splashed 9-18 players at once in
  5 of 30 25H pulls, the Instability from a cast landing just after Unchained Magic or from heals
  cast once clear, and walks kept to a re-picked node's old spot for up to 4.5 s (the move gate),
  now turned at once. On eb505e4c1 a cast landing 0.05-0.3 s after the pick left carriers walking
  past the holder to a role node 25-32 yd off T (5 of 30 25H pulls), and a waiting carrier cast its
  Instability up to 3 stacks. On 72e8bfe59 about 70 of 81 25H Backlash hits on non-carriers came
  from such re-picks, after a cast at the node or her drift fouled it: the nearest node lay across S
  (or 76 yd off), and the wait ended as the returning raid came within 23 yd, so the carrier walked
  through it. Hence nodes with a clear walk first, and the wait kept.
- Sheet (five healers, carriers cast up to 3 stacks and spread) over the video (seven healers, every
  carrier stops casting): the 3-stack hold before the last phase. Damage-dealer carriers take the free
  node nearest the raid.
- Animated, the user: in the last phase normal carriers cast to 2 stacks, since their Backlash hits
  only themselves, and heroic ones stay silent; five healers stay at 25H. On window 156, three of five
  healers were silenced 60% of the 25N last phase. A holy paladin's Divine Shield or a mage's Ice
  Block clears it once there, Ice Block cancelled at once: a purge casts no Backlash. Under her 8%
  every carrier casts freely: what Instability is left explodes after the kill, harming nothing.
- Sheet (3 healers on the tanks, 2 on the raid): a pick in this strategy, not the shared heal engine;
  the holy paladin and discipline priest lead the tank side.
- WT, WH 5-8: Chilled to the Bone stop at 6. Video (fewer in the last phase, reset near 35%): 4 there,
  and 1 from 38% so the 8 s aura runs out before it.
- The sheet's six tombs in two columns of three 10 yd apart, over WH's pairs at the stair foot and WT's
  three rows of two: on the far side between L and the balcony stage, 13 yd apart (10 plus a yard of
  parking each and one spare). A bot still walking when a beacon lands stops 12 yd short and waits for
  the tombs rather than route round them.
- WH 20%, lowered by the user so the raid's damage brings every air tomb to its floor by the
  release: 10%, 15% on 10-man, whose 113k tomb takes a bigger share per hit. On 1a2673e0e, at 20%,
  none of 1,034 held air tombs broke before the 3rd blast (the lowest 13%), and they stood at a median
  38% as the hold ended. Broken after the 4th bomb, tanks then healers then lowest. The last phase's
  newest keeps 20%, 40% on 10-man (45k) to leave room for damage in flight. DoTs and area damage stop
  at the wear line, 15 points over an air floor (the user: closer than 25) and 25 over the last
  phase's, not at any health: barred throughout, they held hunters, retribution, balance, shadow and
  warlocks to 35-60% of their damage on her, and the raid's 83-93k a second (5d8570dba) fell short of
  the 109k five 25-man tombs need to reach 20% by the release; what they deal past the line leaves
  the tomb well above zero. Asphyxiation breaks one sooner, once nobody hides behind it from a live
  bomb: the tomb soaks 99% of its prisoner's frost damage, and its 16k hit alone leaves casters under
  40%. The user: bomb hides spread over every held tomb, so melee wear each to its floor rather than
  one hide tomb; once the 3rd bomb blasts, tombs no hide from the 4th needs are broken, two or three
  kept, since breaking them after the release, at 83-93k a second, takes about 1.5 s per tomb even at
  its floor, so the last prisoners passed 3 Asphyxiation ticks. Kept tombs stop 5 points higher: at
  10% on 2d1369fdf their hiders wore them to the floor after the 4th marker, casts in flight and
  DoTs carried past it, and 5 of 237 25H kept tombs broke up to 1.3 s before the blast, 53 bots dead
  behind them (none of 245 at 20% on 1a2673e0e). 10 points (6fb397d49) broke none, the lowest 6%,
  but held their prisoners longer: 8.8 Asphyxiation ticks at 25H (6.8), 0.29 killing blows per
  air-phase prisoner (0.20). The animated guide's hold of every tomb to the 4th bomb is declined for
  the same Asphyxiation. Heroic holds them through each blast's last 4 s: a 25H prisoner freed later
  finds no hide in reach (7 of 32 Frost Bomb deaths on ba5375e96, freed 0.2-1.6 s before the 4th
  blast), while none of 12 freed that late died at 25N.
- The user: an asphyxiating prisoner is healed where a healer can reach it, since the core drops
  69700 (unattackable, -99% frost) as Asphyxiation starts. The ice block blocks sight both ways: on
  1a2673e0e every healer cast on one came from within 2.3 yd of its tomb's centre but one at 3.3,
  and none of 308 prisoners whose nearest healer stood 2.5-4 yd off (the bomb hide's 3.5 yd) got
  one. So the heal pick takes a prisoner first only in sight. Healers that did reach one rarely
  healed it (6fb397d49: `300 prisoner heals` failed 40 of 42 graded pulls): a tank healer skips a
  raid prisoner, and a raid healer's stand walk outranks its heal. So the user: once a prisoner
  asphyxiates, one raid healer bot hides inside its block, about 1.5 yd from the centre, to heal it,
  watching healer Frost Bomb deaths. On the ground only tombs 40° or more off her breath line,
  outside even 10N's 75° Frost Breath cone, and off her body: on abed8d895 a block healer walked
  through her centre. Far-side blocks stay open: on abed8d895 three ground block healers died to
  Cleave or Frost Breath walking from one back to S across her front, but closing them
  (7a2e2c5b5) left far-side prisoners unhealed, the north row's (y 2497.57) dying 84 times in 60
  pulls (33).
- The user: once she lands, melee DPS keep breaking air tombs until every prisoner is out, skipping
  her front half (breath, Cleave), the tanks on her. Nearest first, since melee walk there: from M
  the near flank's tomb is 4 yd off. Front means her victim's side, which she turns to at once,
  rather than her facing as she touches down (south in 1 of 4 landings). The H tomb under her body
  stays theirs: on abed8d895 melee on it took about 10 Frost Breath hits at her centre in 2 of 60
  pulls, but left to ranged (7a2e2c5b5) its prisoner died after touchdown 35 times in 60 pulls (16).
- Animated (just outside Blistering Cold's 25 yd, alternating sides) over WH's outer circle: the two
  last-phase tomb spots 27 yd off her, B at 28 to keep 23 yd off the Tail Smash point, outside her
  21.6 yd melee; a shorter walk to each hide. A beaconed bot there stands inside the 29.5 yd Cold
  run, so that run takes it to its spot. Beacons alternate: taking B only while a tomb fouled A sent
  119 of 158 last-phase beacons to A on a4720a670, so 245's raid healers seldom had a B tomb.
- WH: Mystic Buffet hide at 3 stacks, healers only where the holder stays in sight; older last-phase
  tombs broken once a newer one exists. Video (healers reset at once and line up to keep the tank in
  sight): healers hide at 1 and stay. Animated (healers take turns so one reaches the tank), the
  user: raid healers hide behind B's tombs too, since their targets stand near the tombs; tank
  healers only in reach. Video (damage the current tomb, finish it as the next lands): the newest
  worn to its floor, so breaking it once a newer one exists takes little.
- Animated (tombs give no stacks): in the last phase, melee waiting out Chilled to the Bone or hiding
  behind the newest tomb wear it to its floor, then go back to her, every difficulty; on window 156
  `tomb pace` failed 14 of 20 graded 25N pulls. The user's assumption: a rogue clears Chilled with
  Cloak of Shadows at its stop and keeps attacking.
- Tail Smash: on 50b75b0cb about 210 of 230 25H hits fell on heroic carriers walking from S to a
  node behind or west of her, or back once Unchained Magic ended; every damage dealer node's walk from
  S crossed the zone, so walks wait the smash out rather than skip nodes. On bb27ea40b half the 25H
  hits (92) fell on carriers inside the zone as the Cold landed and the delayed smash with it: a bot
  in the zone steps out. On fffd5c2d1 (0.57 25H hits a pull, 1.13 25N) about 22 of 51 hits followed
  a beacon's splash dodge into the zone, or a dodge to the far side across her back: splash spots
  keep out of the zone while a smash is near, and the far exit must arrive first. The user: 25H hits
  are a botched mechanic, fixed without asking.
- WH: Hand of Freedom at air-phase start and on the holder at 3 breath stacks; tank buttons per breath;
  lust in the last phase. Video: DPS cooldowns saved for the last phase too; the user: before it, for
  the air tombs, whose floors the raid's damage fell short of.
- The user: HoTs and shields on both tanks through her fly-in, every difficulty; on 25H a 59k warrior
  took two 33-39k swings in 1.6 s before any heal landed.
- The user (the holder survives the first Cold): healers' and the frost aura paladin's Cold run in
  heal range of the holder, out of her breath; tank healers load it before the grip; Pain
  Suppression, Guardian Spirit or Hand of Sacrifice through each ground Cold and the first landing;
  its own button saved for the Cold rather than her first swings, where no tank died in the first 25
  s of 60 pulls on 72e8bfe59. There healers stood within 38 yd of the holder at 38 of 562 Cold
  landings, it kept the Frost Resistance Aura at 62 of 246 (the aura paladin ran 43-46 yd off), and
  got an external at 4 of 281 Cold and landing windows. No Frost Resistance Totem: it is party-only,
  and no shaman bot dropped one. The run keeps to S's side of her breath line: on bb27ea40b 180 of
  837 healer runs took the node west of her, and at least 9 of those healers died to Cleave walking
  back to S across her front. A healer carrier whose Unchained Magic drops re-picks only outside
  29.5 yd: on fffd5c2d1 18 of 33 Cold hits fell on 25H healer carriers re-picking inside it, whose
  walk to the node crossed her.
- Her melee kept landing on a tombed holder after she landed, 29 swings in 15 of 60 pulls on
  72e8bfe59, the holder's taunt skipping any tank victim: the holder now taunts off a tombed one.
- The user: a healer heals a falling tank on its way rather than finish its stand walk, which covers
  every walk (S moves after each Cold) where moving the scenario's start covers only the test: the
  raid starts 46 yd from S, her fly-in lasts about 4 s, and on ab30657c7 the 25H holder died at 0:03
  to three 34-36k swings in 4 of 30 pulls while all five healers walked, casting only instants.
- Video and sheet (each air tomb set gets Aura Mastery or Divine Sacrifice, alternating two paladins;
  in the last phase the first tomb and first two Colds, Divine Sacrifice and Hymn on the first two
  tombs, only without Unchained Magic): Aura Mastery first, else Divine Sacrifice, so their 2 min
  cooldowns alternate over 110 s air phases. Last-phase tombs after the first get no paladin cover,
  which stays for every Cold. The sheet's extra Aura Mastery on call: once in the last phase, when
  the raid's health drops under 55%.
- Nitro Boosts (+150% for 5 s, 3 min cooldown, 1-3 a fight; no guide names them): only where a run
  decides a death and would arrive late, never a stand, drag, Unchained, buffet or splash walk.
- Rosters: Aura Mastery only from the holy paladin (every design at 25, A and B at 10), Divine
  Sacrifice from it or the protection paladin tank (A, C; retribution has neither), Hymn from any
  priest. A missing class skips its cover: C at 10 has Divine Sacrifice alone and no spare Aura
  Mastery. Two healers at 10 split one and one.
- A Blistering Cold run that paths round a tomb or into a beacon's splash costs more than a longer one:
  escapes skip those while another is clear.
- Opening stands round L, only through her fly-in: round H the walks to S passed within her 21.6 yd
  reach of L as she landed, and her first swing killed a healer. After a wipe she idles at L, out of
  combat.
- No target for DPS bots through the opener: the shared opener lets a melee's first pick through so
  it runs in, and one already in her reach at M swung as she landed, ahead of the holder's taunt;
  her first swing (60-75k) then killed that warrior in 5 of 30 25H pulls on 347e9b710.
- Humans hold no duty, and the smoke flares came only from the cheat: dropped.

## Cheats

None. Removed: `sg.nitro` (now the bot's own Nitro Boosts, `sg.boost`), `sg.frostbeacon` (a
last-phase beacon strip off the main tank, dead code: her selector skips her victim and Tank Marker
holders),
`sg.mysticbuffet` (tanks' Buffet strip; now the swap), `sg.magicbarrier` (immunity on tanks; now the
Blistering Cold run and tank buttons), `sg.nothreat` (1% threat on assist tanks; now the brake),
`sg.flares` (smoke flares from `StoreNewItemInBestSlots`; dropped) and `sg.tombstrip` (held tombs'
aura strips; now the DoT and splash multiplier). No icon writes; a saved `rti` of cross or star
resets to skull once per instance.

Record-only, `EnableICCBuffs`: `sg.heroicbuff` and `sg.spitefulfury` on every member on heroic
(README).

## Known gaps

- Air tomb wear: five 25-man tombs need 400% (2.6M at 652k) in the 24 s from landing to the release,
  and the raid deals 83-93k a second, all on tombs. On 852104884 25N tombs stood at a median 60% at
  the 3rd blast and 37% at the release, prisoners a median 10 Asphyxiation ticks; on 1a2673e0e
  `299 air wear` reads 0-10 tombs a pull at 20% or under as the hold ended, 4-27 over. Spare tombs
  get the 6 s from the 3rd blast to the release (`--air` kept and spare tombs, tomb health,
  prisoners). Once
  she lands, tanks take her, and tomb damage halved (about 91k a second to 50k) while 25N prisoners
  were still tombed in 3.3 of 5 tombs: on 347e9b710, 116 of 140 25N Asphyxiation deaths came after
  touchdown. Melee DPS now break the tombs in her back half, about 1.4 of the 3.4 still standing at
  touchdown on ab30657c7 (the x 4426 column once she reaches H); the rest stay to ranged.
- Last-phase Mystic Buffet hides: an A tomb near the balcony edge can leave even the 2 yd hide off the
  floor, and a bot tries each tomb once; a beacon dead before its tomb lands, mostly to the Ice Tomb
  hit, leaves none (37 of 91 25N last-phase beacons on 852104884, healed first);
  `--last` shows hides and peaks per bot.
- The last phase's swaps stall after the first: the free tank waits at F in her sight, and its
  Buffet stacks fell only behind a B tomb, which it reached a median 9-10 s after the tomb landed,
  about as the tomb died. On abed8d895 25N holders held a median of about 50 s, peaking at 7-12
  stacks, and died 45-80 s into the phase; 25H holders died at 3-4 stacks 22-30 s in. On 7a2e2c5b5,
  beacons alternating, only 28 of 59 25N and 6 of 36 25H outgoing tanks reset, a median 35-39 s
  after their swap; `swap rhythm` failed 26 of 30 25N and 10 of 23 graded 25H pulls (`swap
  stacks`, `--last` holds and swaps).
- Last-phase tombs die under their Buffet hiders: on 7a2e2c5b5 `buffet cover` failed 19 of 30 25N
  and 20 of 24 graded 25H pulls, mostly the first tomb (Decisions). Tomb damage below its floor is
  DoTs and procs landed before it; periodic ticks are untraced, so a trace shows the fall, not the
  source.
- The free tank's walk to A crosses her front and T, through her breath and Cleave; to B it passes
  near her body. A holder death while it hides behind an A tomb near the east edge runs her 16-31 yd
  onto it there (Tail Smash below).
- Heroic: a damage-dealer carrier's first walk to its node, without Instability, still crosses her
  front when the node lies across her (the third damage-dealer node).
- Her Cleave and Frost Breath land on non-tank bots (`front hits`, `--hits`), on a4720a670 mostly
  with no tank alive and untombed or within 6 s of a holder death. Her first Frost Breath
  after each touchdown hits the prisoner on the x 4439 column's middle spot (4439.0, 2484.57), on
  her breath line, in full once Asphyxiation has removed the tomb's 99% frost cut (69700): about
  10 25H and 12 25N hits on a4720a670. So does the H prisoner under her body: 8 of the 9 ground hits
  within 2.5 yd of her centre on 7a2e2c5b5, each after 12-14 Asphyxiation ticks.
- Heroic healer carriers: with her at H only two nodes lie within 38 yd of T (25.5 and 31.7 yd), so
  a third healer carrier takes one about 58 yd off; with her at L all three fit.
- Heroic healers on S's side nodes (x 4374-4429, y 2430-2458, 40-60 yd off the nearest air tomb)
  wait there into an air phase, on their own or another carrier's Instability. A stage walk the
  beacon columns block with no detour waits until the tombs land and leaves for a bomb hide only once
  the marker drops, 5.5 s before the blast: 19 of 20 25H Frost Bomb deaths on 2d065a8dd, those
  healers at x 4399-4429, y 2429-2440, whose detours all failed the floor raycast (Duties, Air
  phase; `--air` bomb deaths and the stand each held).
- A Frost Bomb also kills a prisoner still in its tomb near it (2 of 32 25H deaths on ba5375e96).
- Heroic: a carrier whose node her drift fouls, or one that cast at it, can find its nearest clear
  node across the raid or 76 yd off; `--unchained` splits Backlash by where the carrier stood.
- The heal-range Cold escape: once her latched spot drifts 18 yd north of H no probed node on S's
  side lies 29.5-36 yd off her and 25-32 yd off Tout, and those bots run to the far escapes, out of
  the holder's reach; at x 4429 and 4439-4443 the one node lies 4-5 yd off A, so a last-phase tomb
  there does the same: on fffd5c2d1 all 23 25N `cold healers` misses came in the last phase, the
  healers on the escapes 40-52 yd off the holder. `--cold` shows each run.
- The opening: her landing puts the whole raid on her threat list at once, so her first victim can be
  a non-tank before the holder's threat builds; on 852104884 one 25N pull had no tank on her for 34 s
  though the holder taunted at the pull.
- The far-side spots are unprobed. A long last phase drifts her onto the narrowing balcony, where the
  floor checks bend S, A, the escapes and Tout toward her tail; with none on the floor the edge spot
  (Layout) stands, near the edge a few yards off her (`balcony floor`).
- One bot tank: the lone holder takes every last-phase breath on its Buffet stacks, and each healer's
  external covers one breath per 2-3 min cooldown; `--tanks` (`sg.cover`, the buttons) shows when they
  run out.
- Heroic: a carrier left without a node holds while anyone is within 23 yd; `--unchained` shows
  Backlash on non-carriers. A stage walker waits where it stands, so one already within a kept
  carrier's 20 yd (off S and M, which the nodes' 24 yd keep clear) still takes its Backlash.
- The air floors and wear line are a model (no 10-man trace yet): a held air tomb breaking before
  the 3rd blast (`299 air wear`), or a kept one before the 4th (`kept tombs`), shows them too low.
- A prisoner is in a healer's sight only from within about 2 yd of its tomb's centre, inside the
  block, while bomb and buffet hides stand 3.5-4 yd behind it. Block heals send one raid healer per
  tomb, so at 25 they cover two of up to five asphyxiating prisoners (`300 prisoner heals`, `313
  block heals`, `--air`).
- A tank healer takes A's hide on distance alone, but the tomb can hide the holder at T from it: on
  her line 4 yd behind A, one tomb rotation in four blocks that sight, and 0.5 yd off the line away
  from T three in four do (navprobe, tomb placed).
- The Tail Smash wait and dodge time her repeat from its earliest, 22 s after a cast plus the 1 s
  cast; one that comes up to 5 s later keeps crossing walks waiting and dodgers out, past 6 s none.
  A bot whose own chase or cast carries it back into the zone dodges again from its edge.
- Last-phase Tail Smash: the wait and dodge read her live facing, which is noise while her holder
  stands within a few yards of her: at 0 yd it flips 0° to 180° on a 0.2 yd step, and she turns as
  she runs onto a new or moving holder just before the cast, swinging the zone onto bots clear a
  second before. On 7f46b4b07 and 251390026 (same code) the 18 of 251 last-phase casts with her
  holder within 5 yd of her from 2 s before the cast to the hit, most at the balcony's north-east
  corner (x 4451-4473, y 2457-2475), hit bots 97 times; the other 233 hit 50, mostly at a holder
  change within 4 s. Most follow a holder death: the free tank, hiding from Mystic Buffet behind A's
  tomb near the east edge (B's only from a4720a670 to 7a2e2c5b5), takes her, she runs 16-31 yd
  onto it (`--tail`), and its T there lay off the floor until the floor checks read height, so it
  parked under her at the edge. A hide behind a tomb that landed short in her back half lies in the
  zone too. `--hits` reads her facing 0.3 s before the hit, so it misstates such a victim's tail
  range.
- A last-phase Divine Shield or Ice Block on Unchained Magic leaves that paladin or mage none for its
  own emergencies for up to 5 minutes.
- Whether a hiding melee bot reaches the newest tomb through its ice block is untested; `--targets`
  shows its `wear` picks.
- Humans hold no duty; bots still dodge a beaconed human.
- r14: unused `IccInstanceState` `sg*` members (`ICCScripts.h`) and `NPC_TOMB1-4`, `SPELL_FROST_BEACON`,
  `SPELL_ICE_TOMB`, `SPELL_FROST_BOMB_VISUAL`, `SPELL_BLISTERING_COLD1-4` in `ICCData.h` (check
  `SPELL_MAGIC_BARRIER` and `SPELL_NO_THREAT` for other users); hoist one walk base
  (`IccSindragosaBossWalkAction`, `IccSgAddsWalkAction`), `StaticSight` (both stems) and the helpers
  shared with Svalna and Valithria (`IsTankPlayer`, `IsDutyBot`, `MembersOnMap`, `SlotCreature`), and
  `CanPayFor` with the gauntlet's interrupt pick, copied from Deathwhisper's.

## Test runs

Scenario `icc-sindragosa` ([raid test runs](../../systems/raid-test-runs.md)): a DC step kills the
whelps, handlers and both drakes on the fresh instance; the raid waits on the balcony outside lair
trigger 5604, then is set 35 yd south of L inside it, which flies her in, and her landing a few
seconds later pulls. HARD_RESET re-summons her at L 20 s after a wipe. Two tanks and five healers at
25, two and two at 10.

**Done** by the rule: 8 of 10 clean per roster design at 25N and at 25H, then the 10N and 10H checks.
Baseline f6aff54e5 (30 pulls each at 25N and 25H): no kill. 25N A and C reach the last phase (closest
20%, medians 30-32%); B wipes at 97-99% in 8 of 10, her opening on healers and melee while its warrior
and bear tanks had no stance (`opening` fails 18 of 20 B pulls, 0 of 40 A and C). 25H wipes at
68-99%, a tank dead before the first air phase in 8 of 20 A and C pulls. Mostly Frost Aura after
tanks or healers fell, Asphyxiation, her melee and Cleave.

On f12edcb70 (30 pulls each): still no kill. 25N closest 21%, medians 25-32%, every composition
in the last phase in most pulls; 22-28 of each pull's deaths come in the last phase, mostly Frost
Aura on Mystic Buffet stacks, and 2-5 to Asphyxiation after each landing. 25H 73-97% (B median
89%): a tank dies to her melee within 7 s of the pull in 6 pulls (5 of them B; two 41k hits in
1.5 s), else mostly 0:40-0:50, after the first Cold. `opening` and `unchained grip` pass on every
pull.

On 5d8570dba (30 pulls each): no kill. 25N closest 24%, medians 31-38%, 20 of 30 in the last phase;
Asphyxiation 8.5 deaths a pull. 25H 70-90%, medians 81-88%; her melee and Frost Aura on the raid once
a tank falls.

On 852104884 (30 pulls each): no kill. 25N closest 23%, medians 26-33%, 27 of 30 in the last phase;
a pull lost 11.8 to Frost Aura, 6.0 to her melee, 5.6 to Asphyxiation. 25H closest 71%, medians
81-87%; in 6 pulls a tank died to her first two swings before any heal, else mostly 0:40-0:47.

On 347e9b710 (30 pulls each): no kill. 25N closest 14%, medians 27-29%; a pull lost 13.0 to Frost
Aura, 4.7 to Asphyxiation, 4.4 to her melee. 25H closest 72%, medians 82-85%; in 5 pulls her first
swing killed a melee warrior at 0:00.1, and 3 tanks died in the first 15 s (6 on 852104884).
`fly-in hots` passes 60 of 60.

On ab30657c7 (30 pulls each): no kill. 25N closest 23%, medians 27-31%; a pull lost 11.5 to Frost
Aura, 6.2 to Asphyxiation, 5.1 to her melee. 25H closest 75%, medians 83-88%; `first swing` passes
30 of 30, and Backlash on stage walkers fell 70 to 6. In 4 pulls the holder died at 0:03 to three
34-36k swings while all five healers still walked to S, casting only instants.

On eb505e4c1 (30 pulls each): no kill. 25N closest 19%, medians 26-29%; a pull lost 12.5 to Frost
Aura, 5.5 to Asphyxiation (6.2), 5.3 to her melee. 25H closest 73%, medians 81-86%; Frost Aura 10.2
a pull, her melee 7.5, Cleave 4.6. `rear tombs` passes 49 of 51 landings, and 25N prisoners past 12
Asphyxiation ticks fell from 31% to 24%; 25H Backlash on non-carriers fell from 102 hits to 26, 6 of
them at once from a carrier the move gate kept 4.3 s on its stand walk instead of its node walk.

On 72e8bfe59 (30 pulls each; 25H the first under the 30% zone buff, so not like-for-like): no kill.
25N closest 21%, medians 27-32%; a pull lost 11.4 to Frost Aura, 6.0 to Asphyxiation, 5.4 to her
melee. 25H closest 24%, medians 40-59%; Frost Aura 10.0 a pull, her melee 6.3, Asphyxiation 5.9,
Frost Breath 3.1, Cleave 2.3, Frost Bomb 1.3 (32 of 39 on healer carriers kept on a far node into
the air). No tank died in the first 25 s of a pull. `tank heal`, reading tombed tanks and healers
already standing as the reader now does, passes 279 of 300 25H and 171 of 187 25N healers; 25H
`melee flank` fails 8 of 30 (27 on eb505e4c1).

On bb27ea40b (30 pulls each): no kill. 25N closest 17%, medians 23-29%; a pull lost 11.7 to Frost
Aura, 4.8 to her melee, 4.6 to Asphyxiation, 3.2 to Cleave. 25H closest 23%, medians 37-51%; Frost
Aura 11.7 a pull, her melee 6.7, Asphyxiation 5.3, Cleave 3.0. No 25H tank died before 2:00 (8
pulls on 72e8bfe59). Healers stood within 38 yd of the holder at 359 of 361 25N and 248 of 284 25H
Cold landings (38 of 562), the holder kept the Frost Resistance Aura at 253 of 256 (62 of 246), and
`grip hots` fails 9 of 60 (28). Every `cold button` miss came with no button ready and most `cold
cover` misses with every external on cooldown, which the lines now excuse. 25H Backlash on
non-carriers fell from 81 hits to about 33, Tail Smash from 8.2 hits a pull (50b75b0cb) to 3.1;
25N 1.4 (1.0). `249 cloak` passes 53 of 60, `244 purge` every graded pull, `245 tomb spots` 24 of
36.

On fffd5c2d1 (30 pulls each): no kill. 25N closest 13%, medians 23-26%; a pull lost 11.1 to Frost
Aura, 5.4 to her melee, 4.4 to Frost Breath, 4.2 to Asphyxiation, 2.7 to Cleave. 25H closest 25%,
medians 33-44%; Frost Aura 11.1 a pull, Asphyxiation 5.6, her melee 5.0, Frost Breath 3.4, Cleave
2.4. Tail Smash fell to 0.57 hits a pull at 25H (3.1) and 1.13 at 25N (1.4). Healers stood within
38 yd of the holder at 214 of 227 25H Cold landings (87%) but 354 of 377 25N (359 of 361), and Cold
hits rose from 8 pulls to 23 (Decisions). `cold button` passes every pull, `cold cover` fails 3, and
`246 breath buttons` every graded pull once excused like `cold button` (20 of 28 failing before).

On 7f46b4b07 (30 pulls each): no kill. 25N closest 16%, medians 23%; a pull lost 12.1 to Frost Aura,
5.3 to her melee, 3.9 to Asphyxiation, 3.8 to Cleave, 3.1 to Frost Breath. 25H closest 21%, medians
31-44%; Frost Aura 11.0 a pull, her melee 6.9, Asphyxiation 4.9, Frost Breath 3.2, Cleave 2.5,
Frost Bomb 1.2 (0.6). 25H Cold hits fell from 33 to 7 and no healer died at 2:05-2:14, but healers
stood within 38 yd of the holder at 194 of 262 25H Cold landings (74%; Known gaps). Last-phase
Frost Breath hits on non-tanks fell to 31 at 25N and 22 at 25H. Tail Smash stayed at 1.17 hits a
pull at 25N and rose to 1.23 at 25H, 61 of 72 in the last phase (Known gaps); its third pick met the
stuck rule, so the build did not change.

On 251390026 (27 25N pulls, 30 25H; Sindragosa as on 7f46b4b07): no kill. 25N closest 7.6%, medians
22-23%; a pull lost 12.4 to Frost Aura, 5.3 to her melee, 4.7 to Asphyxiation, and 4.4 bots below the
balcony floor, booked under those. 25H closest 27%, medians 46-53%, 8 of 30 in the last phase (13 on
7f46b4b07); Frost Aura 9.3 a pull, her melee 7.2, Asphyxiation 5.5, Frost Breath 3.7, Cleave 3.2.

On ba5375e96 (30 pulls each): no kill. No bot died below z 150 (329 deaths over 117 pulls before
the height checks); four 25N deaths at z 199.5 lay on a lower step at (4437.1, 2445.2). 25N closest
6.9%, medians 19-28%; a pull lost 9.5 to Frost Aura (12.4), 5.3 to her melee, 4.3 to Asphyxiation,
4.0 to Cleave (2.0), 2.9 to Frost Breath. 25H closest 20%, medians 30-46%; Frost Aura 9.5 a pull,
her melee 8.0, Asphyxiation 5.1, Cleave 3.2, Frost Breath 3.1, Frost Bomb 1.1 (none at 25N).
`131 tail smash` fails 20 of 60 (45 of 117).

On 2d065a8dd (30 pulls each): no kill. 25N closest 11%, medians 21-26%; a pull lost 8.9 to Frost
Aura, 6.3 to her melee, 4.5 to Asphyxiation, 4.1 to Cleave, 2.3 to Frost Breath. 25H closest 25%,
medians 39-54%; Frost Aura 9.9 a pull, her melee 7.9, Asphyxiation 5.2, Frost Breath 3.3, Cleave
3.0, Frost Bomb 0.67 (1.1), 19 of its 20 deaths on a stage walker's `wait` (Known gaps), none on a
prisoner freed under 4 s before its blast (7 on ba5375e96). `293 free flank` fails 60 of 60 and
`292 free hide` 31 of 33 graded, both decided after this build.

On a4720a670 (30 pulls each): no kill. 25N closest 15%, medians 23-25%; a pull lost 9.3 to Frost
Aura, 6.7 to her melee, 5.1 to Asphyxiation, 3.4 to Cleave, 2.8 to Frost Breath, 1.3 to Backlash
(0.7), most of it as the last phase collapsed. 25H closest 17%, medians 38-46%; Frost Aura 10.5 a
pull, her melee 7.4, Asphyxiation 6.3, Frost Breath 3.1, Cleave 2.6, Frost Bomb 0.23 (0.67). Pulls
ran longer (25H median 6:38, 6:07) with more air phases, so Asphyxiation rose per pull while each
prisoner fared as before: 0.35 25H deaths per air-phase prisoner (0.31), 8.4 ticks each. 25H ground
Cleave on non-tanks with a tank on her fell from 17 hits to 2, and the ground free tank took one
Backlash. `293 free flank` passes every pull and `292 free hide` 16 of 16 graded, on the reader
that no longer counts Icy Grip's forced jump as a cast. Healers stood within 38 yd of the holder at
192 of 270 25H Cold landings (71%; 82%), 70 of the 78 misses healer carriers whose Unchained Magic
dropped in the 6 s before the landing, far off on their nodes (fixed since, Duties).

On 1a2673e0e (30 pulls each): no kill. 25N closest 12%, medians 22-24%; a pull lost 9.2 to Frost
Aura, 7.0 to her melee, 4.6 to Asphyxiation, 4.2 to Frost Breath, 3.8 to Cleave. 25H closest 16%,
medians 37-55%, four B pulls lost at 2:24-3:24; Frost Aura 10.1 a pull, her melee 8.2, Asphyxiation
5.9, Cleave 3.1, Frost Breath 2.7. Healers stood within 38 yd of the holder at 241 of 246 25H Cold
landings (98%; 71%), `cold healers` failing 4 pulls (25). 0.33 25H deaths per air-phase prisoner
(0.35), 0.27 at 25N. `293 free flank` passes 60 of 60; the last-phase free tank still held T or M
16-68 s a pull, and no burst cooldown landed on an air tomb.

On 2d1369fdf (30 pulls each): no kill. 25N closest 11%, medians 18-22%; a pull lost 10.3 to Frost
Aura, 7.7 to her melee, 4.2 to Cleave, 2.7 to Frost Breath, 2.3 to Asphyxiation. 25H closest 18%,
medians 24-37%; Frost Aura 12.3 a pull, her melee 7.1, Asphyxiation 3.4, Frost Breath 2.9, Frost
Bomb 2.2 (0.1), Cleave 1.8. Asphyxiation killing blows per air-phase prisoner fell to 0.21 at 25H
(0.33) and 0.15 at 25N (0.27), but 53 of the 58 25H deaths to the 4th Frost Bomb stood behind kept
tombs that broke before it (Decisions). `298 last flank` passes 51 of 53 (0 of 36), `front hits`
fails 28 pulls (42) and `299 cooldowns` 1, an Army of the Dead on the ground.

On 6fb397d49 (30 pulls each): no kill. 25N closest 13%, medians 21-22%; a pull lost 11.2 to Frost
Aura, 6.4 to her melee, 4.2 to Cleave, 3.7 to Asphyxiation, 2.2 to Frost Breath. 25H closest 19%,
medians 29-41%; Frost Aura 11.8 a pull, her melee 6.9, Asphyxiation 5.1, Frost Breath 2.7, Cleave
2.6, Frost Bomb 0.33 (2.2). `kept tombs` passes 60 of 60, the lowest 6%, but Asphyxiation killing
blows per air-phase prisoner rose to 0.29 at 25H and 0.20 at 25N (0.20 and 0.14 on 2d1369fdf,
counted alike; Decisions). `299 cooldowns` passes 60 of 60.

On abed8d895 (30 pulls each): no kill. 25N closest 12%, medians 18-22%; a pull lost 10.8 to Frost
Aura, 6.9 to her melee, 4.7 to Frost Breath, 4.0 to Cleave, 2.2 to Chilled, 0.5 to Asphyxiation
(3.7). 25H closest 15%, medians 21-25%, 5 pulls short of the last phase; Frost Aura 12.9 a pull, her
melee 8.7, Cleave 3.4, Frost Breath 2.2, Asphyxiation 1.6 (5.1), Frost Bomb 0.57 (0.33). `313 block
heals` passes 55 of 59 graded, 279 of 283 windows met; Asphyxiation killing blows per air-phase
prisoner fell to about 0.10 at 25H (0.29) and 0.03 at 25N (0.20), and `kept tombs` passes 60 of 60.
Most wipes now come as the last phase's swaps stall (Known gaps): `swap stacks`, graded on every
hold, fails 44 of 55, its worst a median 9 stacks at 25N and 6 at 25H.

On 7a2e2c5b5 (30 pulls each): no kill. 25N closest 8.8%, medians 19-22%; a pull lost 10.1 to Frost
Aura, 6.5 to her melee, 4.3 to Cleave, 3.6 to Frost Breath, 2.7 to Chilled, 1.0 to Asphyxiation
(0.5). 25H closest 16%, medians 24-27%, 5 pulls short of the last phase; Frost Aura 13.2 a pull, her
melee 7.7, Cleave 3.4, Frost Breath 2.2, Asphyxiation 2.0 (1.6). `last beacons` passes 55 of 55
(37), yet `swap stacks` still fails 44, its worst a median 8-10 stacks at 25N and 4.5-8 at 25H.
Asphyxiation killing blows per air-phase prisoner rose to 0.12 at 25H and 0.07 at 25N (Decisions).
Ground `front hits` within 2.5 yd of her centre fell to 9 in 8 pulls, and no ground block healer was
hit. In 11 pulls the last phase's free tank took the first Blistering Cold from 14-18 yd off her
(Duties, `free out`): 6 under her Tank Marker, 5 whose grip jump stopped 1-4 yd in.

**Open**, ranked by pulls missed on 7a2e2c5b5 (60 pulls):

1. Air tomb wear and the Asphyxiation it costs (Known gaps): `asphyxiation` 60, `299 air wear` 60,
   `spare tombs` 47.
2. The last phase, its swaps stalled (Known gaps): `buffet peak` 51 of 55 graded, `swap stacks` 44,
   and on the newer reader `326 free hide` 54 of 54, `328 tomb arrival` 41 of 41, `buffet cover` 39
   of 54, `swap rhythm` 36 of 53,
   `healer hide` 34, `last covers` 32, `245 tomb spots` 28, `245 B healers` 8 of 51, `244 unchained
   last` 8, `chilled last` 6, `246 breath buttons` 6 of 49, `tomb pace` 5, `244 purge` 5, `248 melee
   wear` 5.
3. Her Cleave and Frost Breath on non-tank bots (Known gaps): `front hits` 42 (45).
4. `300 prisoner heals` 41 (25), most missing one or two prisoners in reach; `313 block heals` 3.
5. `131 tail smash` 21, `melee flank` 11 (23).
6. Colds: `cold hits` 19 (12), `cold aura` 7, `cold drift` 6, `cold healers` 4, `cold cover` 3.
7. `tank heal` 13; 25H `249 cloak` 15 (9), `backlash` 10, `grip hots` 6, `tomb victim` 5.

**Next pulls should show:** no last-phase free tank hit by Blistering Cold (11 pulls; `--cold` `free
out`); Asphyxiation back to about 0.03 killing blows per air-phase prisoner at 25N and 0.10 at 25H,
fewer deaths among the north row's prisoners (84 in 60 pulls) and the H prisoner after touchdown
(35); no ground block healer hit by Cleave or Frost Breath; `last beacons`, `rear tombs` and `313
block heals` still passing (`--air`). In the last phase: the free tank behind each tomb within 5 s
of its landing (`328 tomb arrival`; median 9-10 s on 7a2e2c5b5) and `326 free hide` passing; most
swaps resetting the outgoing tank (`--last` swaps), `swap rhythm` failing under 15 of 53 (36) and
`swap stacks` under 44; `buffet cover` failing under 20 (39); last-phase Asphyxiation no worse (72
25N and 19 25H ticks, 4 deaths in 55 pulls).

## What a trace answers

| Key | Shape | Says |
|---|---|---|
| `sg.phase` | per bot | `ground`, `air`, `last` |
| `sg.tank` | traced map, tank bot | `1` holder, `2` free, `0` off |
| `sg.breath`, `sg.bombs` | traced value | her breaths; an air phase's markers, `0` at takeoff |
| `sg.tombhold` | traced value | `1` while air tombs are held |
| `sg.tombkeep` | traced value | air tombs kept as hides from the 3rd blast, `0` before and once released |
| `sg.brake` | traced set | `1` braked, `0` free |
| `sg.beacon` | traced map, beaconed bot | air spot 1-6, `7` A, `8` B, `0` once it ends |
| `sg.swap` | per tank bot | `walk`, `taunt`, `missed`, `none` |
| `sg.cover` | per healer bot | the external it owes the holder, `none` |
| `sg.stand` | per bot | `T`, `M`, `F` (the free tank between swaps), `S`, `stage`, `drag`, `wait` (a beacon's splash, or heroic a Backlash on a stage or Instability walk), `hold` (the holder waits for her chase), `heal` (a healer stopped for a tank under 50%), `tail` (its walk would cross her next Tail Smash), `dodge` (it steps out of that Tail Smash), `none` |
| `sg.cold` | per bot | `tout`, `free out` (a free tank over 4.5 yd off her), `unchained N`, `heal range`, `escape N`, `beacon` (a last-phase beacon's own spot), `none` |
| `sg.unchained` | per bot | `carrier` or `spot N` (grid node), either with ` wait` (its Instability walk would splash) and ` hold`; `none` |
| `sg.chilled` | per bot | `stop`, `none` |
| `sg.splash` | per bot | `dodge`, `blocked`, `none` |
| `sg.hide` | per bot | `bomb <tomb>`, `buffet <tomb>`, `block <tomb>` (guid counter), `wait` (the last phase's free tank off a beacon, for its tomb), `none` |
| `sg.tombcover` | traced set, tomb | `1` while a last-phase tomb covers a stacked Buffet hider (20 points over its floor), `0` once lifted |
| `sg.target` | per bot | `skull`, `boss`, `break`, `tomb`, `hide`, `held`, `tombed`, `opener`, `air`, `flying`, `brake`, `chilled`, `flank` (the free tank between swaps), `none`; air picks `hide`, `tomb`, `release`, `break`, and ground `rear` and `wear`, with the tomb |
| `sg.defensive`, `sg.humancall` | per tank | the button, `covered` (one running covers the hit), `none` (none ready), `idle`; the call to a human tank |
| `sg.raidcover` | traced map, cover bot | `1` Aura Mastery, `2` Divine Sacrifice, `4` Divine Hymn dealt for the next hit, `0` as it lands |
| `sg.spare` | traced value | spare Aura Mastery deals, `0` until one |
| `sg.drag` | traced value | `1` while her latched spot lies over 2 yd south of H |
| `sg.gripstop` | traced value | `1` on the ground from 6.5 s before her earliest Icy Grip until the Cold ends; heroic carriers hold |
| `sg.boost` | per bot | `cold`, `beacon`, `bomb` while that walk would arrive late, `none` |
| `sg.healer` | traced map, healer bot | `1` tanks, `2` raid |

Change-only per bot. Blistering Cold has no hazard circle: her 5 s `cast` row times it.

`tools/botobs/bosses/sindragosa.py`: `--phases`, `--tanks` (with swaps and covers), `--stands` (with
each of her walks the move gate held behind another of hers: refusals, time held),
`--cold` (per cast, the runs and whom it hit), `--unchained` (per window, the rules, peak
Instability, Backlash on non-carriers, by where the carrier whose Instability dropped stood: in the
air (on a bot walking to the stage split out), walking to a node re-picked within 6 s, at its node,
without one),
`--chilled`, `--hits` (each Tail Smash, Cleave and Frost Breath hit on a non-tank bot: phase, bearing
off her facing, range to her and to the Tail Smash point, its walk notes then and 3 s before),
`--tail` (each Tail Smash: phase, her spot, her turn from 2 s before the cast to the hit, her
holder's nearest range then, a holder change within 4 s, hits on bots; split by a holder within 5 yd),
`--air` (per air phase, beacon spots, dodges, hides per bomb, tomb hold, each tomb's
snapshot health as the hold ends, the kept tombs with the hides behind them and each spare's health,
break picks and death by the release, each prisoner's stay, Asphyxiation ticks, its tomb kept or
spare with its health at the 4th marker, the block healers inside it and its death, each Frost Bomb
death with its `sg.stand` as the marker dropped, `in tomb`, or how long before the blast its tomb
freed it; at the landing, prisoners left and when each got out, tombs in her back half, melee DPS on
them), `--last` (beacon spots, tombs by spot and how long each stood and was covered, holds with
the holder's peak Buffet stacks, swaps with both tanks' stacks and the outgoing one's reset, the
free tank's hides from each landing: begun, at the tomb, reset; hides, peaks), `--targets`,
`--drakes`, `--cheats`, `--guide`. A `sindragosa` trace is a drakes pull (`sg.drake.*`) or a boss
pull (`sg.phase`); the banner names only the silent keys of its kind, never `sg.gauntlet.*` or the
unused `IccInstanceState` keys `sg.group`, `sg.tomb`, `sg.freedfallback`, `sg.flaredblue`.

`--guide` grades a boss pull against the video guide, one line per tactic with its threshold, `n/a`
when the pull never met the condition; bots only unless a line says player. A line led by a number
grades that `icc-test-runs.PLAN.md` decision:

| Line | PASS when |
|---|---|
| opening | a tank, bot or player, is her victim within 3 s of the pull |
| first swing | her first melee swing on a player after the pull lands on a tank, bot or player |
| fly-in hots | every tank shows a tick or absorb of Renew, Rejuvenation, Lifebloom, Riptide, Power Word: Shield or Sacred Shield in the pull's first 3.5 s, none of that spell cast on it since the pull |
| melee flank | ≤ 10% of melee samples within 25 yd of her on the ground sit in her front 180° |
| 293 free flank | a free tank bot (`sg.tank` `2`) on the ground casts nothing on her but Icy Grip's forced jump 70122, and ≤ 10% of its samples within 25 yd of her lie at y below hers (the raid's side); not graded in a ground phase's first 10 s nor for 16 s from an Icy Grip |
| 298 last flank | in the last phase a free tank bot (`sg.tank` `2`) off its `sg.swap` walk or taunt, its buffet hide and its `wait` holds no `sg.stand` `T` or `M` and casts nothing on her but Icy Grip's forced jump; its first 1 s as the free tank not graded |
| 131 tail smash | no Tail Smash 71077 `dmg` row on a bot |
| front hits | no `dmg` row of her Cleave 19983 or Frost Breath on a non-tank bot while a tank, bot or player, lives untombed; rows with none are counted apart |
| cold step, cold drift | the holder 25-30 yd from her as each Cold lands; she moves ≤ 8 yd from its cast to 3 s after (her chase to Tout is 6.25) |
| cold hits | no Cold hit |
| cold button | the bot holder casts a tank button from 1.5 s before each ground Cold lands to 4 s after, or `sg.defensive` notes one still running there (`covered`); not graded where the ladder noted `none` and offered no button |
| cold healers | every living healer bot without Unchained Magic or a tomb within 38 yd of the holder as each Cold lands |
| cold aura | the holder under a Frost Resistance Aura as each Cold lands, once any bot raised one |
| cold cover | Pain Suppression, Guardian Spirit or Hand of Sacrifice cast on or held by (`aura` rows) any tank holding `sg.tank` `1` in the window, from 1.5 s before each ground Cold lands to 4 s after, and within 8 s of the first landing; not graded where every healing priest and paladin bot, alive, untombed and without Unchained Magic, had cast its own within its cooldown (Pain Suppression and Guardian Spirit 3 min, a priest's either counting as its one; Hand of Sacrifice 2 min) |
| grip hots | the holder carries Renew, Rejuvenation, Lifebloom, Riptide, Power Word: Shield or Sacred Shield (`aura` rows) as each Icy Grip before the last phase lands |
| chilled ground, reset, last | non-tank peak ≤ 8 before the last phase, ≤ 2 held into it, ≤ 5 in it |
| 249 cloak | each time a rogue bot's Chilled reaches its stop (6, 1 from her 38%, 4 in the last phase) with no Cloak of Shadows of its own in the 90 s before, it casts one within 2 s |
| unchained hold | no bot carrier past 3 Instability before the last phase |
| 244 unchained last | in the last phase above her 8% (snapshot health), a bot carrier peaks at ≤ 2 Instability on normal and none on heroic, healers included, from 0.5 s after the phase or its Unchained Magic began (a cast in flight then can't be stopped); on normal some carrier stacks once one held it 3 s or more there without its own Divine Shield or Ice Block |
| 244 purge | a holy paladin or mage bot's first last-phase Unchained Magic above her 8% meets its own Divine Shield or Ice Block within 8 s; not graded after either in the 5 min before, or beaconed or tombed as it began |
| 244 free cast | under her 8% in the last phase, each bot carrying Unchained Magic 3 s or more there gains Instability |
| backlash | no Backlash on a player carrying nothing |
| unchained grip | heroic: no bot holds Instability as an Icy Grip lands before the last phase |
| air covers | every air tomb set (Ice Tomb 70157 landing) has Aura Mastery or Divine Sacrifice cast from 3 s before to 0.5 s after |
| last covers | the same window: tomb 1 AM or DS and Hymn, tomb 2 Hymn, last-phase Colds 1 and 2 AM or DS |
| cover deals | every `sg.raidcover` deal cast by its bot before it closes |
| heroism | the first lust within 15 s of the last phase |
| 299 cooldowns | before the last phase a DPS bot casts an untriggered burst cooldown (`burstCooldownNames` but lust and Shadowfiend) only while its `sg.target` names an air tomb, and some do once an air phase came |
| 299 air wear | each air tomb standing as its phase's `sg.tombhold` ends is at floor + 10% or less (20% at 25, 25% at 10), a tomb kept for the 4th bomb 5 points more, and none breaks before the 3rd Frost Bomb blasts or its prisoner's Asphyxiation starts |
| tomb pace | each last-phase tomb ≤ floor + 10% when the next lands (floor + 30% while `sg.tombcover` holds it), read from its snapshots; one already gone is counted, not failed |
| 248 melee wear | no last-phase `sg.target` `chilled` span of 1 s or more on a melee DPS bot starts while the newest last-phase tomb, sampled in the last 1.5 s, stands over floor + 10%; the value counts `wear` picks too |
| asphyxiation | ≤ 3 Asphyxiation ticks per player per tomb; the first comes about as the 4th bomb lands |
| 300 prisoner heals | each asphyxiating prisoner a healer bot, untombed, stood within 2 yd of from its first tick to 1 s before its last gets a healer bot cast, not a proc, from 1 s before its first tick; n/a with none in reach |
| 313 block heals | in each stretch of 6 s or more with a prisoner asphyxiating, every raid healer bot (`sg.healer` `2`) alive and free of beacon, Unchained Magic, Instability and tomb as it starts, up to one per asphyxiating prisoner, stands within 2 yd of an asphyxiating prisoner, not itself, before it ends; on the ground only prisoners whose block is open (Duties) count; the value counts healer Frost Bomb deaths |
| tomb victim | none of her melee lands on a tombed player while an untombed tank bot lives |
| spare tombs | every air phase reaching its 4th bomb keeps tombs (`sg.tombkeep`), and a bot takes each spare as a `break` before the release; the line counts spares dead by then |
| kept tombs | each tomb bots hide behind from the 4th Frost Bomb (`--air` kept tombs) stands until that bomb blasts, 5.5 s after its marker, gone at its prisoner's release (within 3 yd) or else its last snapshot; the value gives the lowest health |
| rear tombs | at each landing with an air tomb in her back half 2 s after touchdown (her snapshot facing) and a melee DPS bot alive, one notes `sg.target` `rear` within 5 s |
| 245 tomb spots | each tomb first sampled in the last phase lies 25-30 yd from her |
| healer hide | each healer buffet hide starts at ≤ 2 stacks |
| 245 B healers | a raid healer bot (`sg.healer` `2`) notes `buffet` on a spot B tomb (bearing from her nearer 235° than 310°) where one landed |
| 326 free hide | each last-phase tomb landing on a free tank bot off its `sg.swap` walk or taunt, alive, without Ice Tomb or Frost Beacon, not hiding and at 1+ Buffet stacks meets its `buffet` on that tomb from 1 s before to 2 s after |
| 328 tomb arrival | each such hide begun within 2 s of the landing has a snapshot within 5 yd of the tomb by 5 s after it; the value gives the median and worst delay |
| buffet cover | no last-phase tomb dies while a bot's `buffet` on it runs and the bot still holds stacks; not graded where its prisoner (the Ice Tomb aura nearest the landing, within 3 s) asphyxiated or died first, or it stood to the pull's end |
| buffet peak, swap stacks | non-tank last-phase peak ≤ 4; no last-phase holder carries over 5 while another tank lives |
| swap rhythm | every last-phase hand-over between two living tanks (`sg.tank` `1` moving within 1 s) starts a hold of ≤ 31 s, cut at the pull's end or the outgoing tank's death; outgoing ≤ 5 stacks, incoming ≤ 2 |
| 246 breath buttons | each last-phase breath whose `dmg` rows hit a tank at 3+ stacks (her cast row names no target) meets that tank's own button from 8 s before, or from 5 stacks an external, or `sg.defensive` notes one running (`covered`); not graded where the ladder noted `none`, offered no button and, from 5 stacks, no healer bot had an external ready |
| last beacons | every last-phase beacon on a bot gets `sg.beacon` 7 or 8, the first 7, each later one the other spot from the one before |
| far side | she stands at x ≥ 4423 within 15 s of the pull and of each landing |
| balcony floor | no bot death below z 150; the value counts each fallen bot's last `move` walk |
| air damage | her snapshot health drops in every air phase (`dmg` rows carry only damage to players) |
| air tombs | air-phase Ice Tombs no more than Frost Beacons |
| heal split | the fullest `sg.healer` split is the two-in-five raid share of the healers in it, n/a under two healer bots |
| tank heal | each healer bot on a stand walk (`sg.stand` `S`, `M`, `stage`, moved 1 yd in the last 0.5 s) within 38 yd of an untombed tank as its snapshot health drops under 50% notes `heal` or moves under 1 yd within 1 s, or the tank is back over 50% first; unchained-held and beaconed healers not graded |
| nitro | every Nitro Boosts 54861 a bot casts falls in its `sg.boost` window, up to 0.5 s after |
| spare mastery | each `sg.spare` deal meets an Aura Mastery cast within 3 s |

Air and last covers grade a cover only where a bot could have cast it: a healing (AM, DS) or tanking (DS)
paladin bot, or a healing priest bot (Hymn), alive, untombed, without Unchained Magic, and off
cooldown by its own casts this pull (AM and DS 2 min, Hymn 8 min); nothing graded reads `n/a`.

## Sindragosa gauntlet

Boss id 13, trace slug `sindragosa-gauntlet`, prefix `sg.`, shared with Sindragosa.
`IN_PROGRESS` from the controller's `DoAction(ACTION_START_GAUNTLET)`, `DONE` when it dies after the
third wave, `NOT_STARTED` on its reset; it evades once no living player is within 100 yd. Three waves,
each once only Nerub'ar Broodlings 37232 are left: Nerub'ar Champions 37501 and Webweavers 37502 drop
from the webs, Frostwarden Warriors 37228 and Sorceresses 37229 walk in, then fresh spiders drop.
Broodlings come with every wave.

| Add | Script | Guide | Bot |
|---|---|---|---|
| Nerub'ar Champion 37501 | Rush 71801 on a target 8-25 yd off, every 10 s | AoE the spiders | kill order: Sorceress, Webweaver, Champion, Warrior, Broodlings; taunted off a non-tank |
| Nerub'ar Webweaver 37502 | Crypt Scarabs 71326 (2 s cast), Web 71327 (5 s root, no dispel) on a random threat-list target within 30 yd every 11-25 s | AoE the spiders | as above; Hand of Freedom on a web inside a Frostblade's whirl |
| Nerub'ar Broodling 37232 | 30 per wave, 0.35 s apart from 10 s in, landing 18-39 yd off the controller | AoE | area damage free |
| Frostwarden Warrior 37228 | Glacial Strike 71316/71317; Frostblade 71325 summons 38199 at a target, which casts 71323 (2 s) for 70305 every 1 s for 6 s within 12 yd, again every 9 s for its 14 s | avoid the sword's whirlwind | 14.5 yd blade dodge; taunted off a non-tank |
| Frostwarden Sorceress 37229 | Frostbolt 71318 (2 s); Frost Nova 71320 (10 yd root, magic) every 15-22 s; Ice Tomb 71330/71331 (1.5 s cast, 5 s stun, interruptible) on her victim every 22-35 s; immune to fear and horror only | kill the Ymirjar | first in the kill order; Ice Tomb kicked; Frost Nova freed or dispelled inside a whirl |

`BossStateGate` on boss 13, and every predicate needs the bot within 100 yd of controller 37503 (guid
slot 47). A 200 ms scan from the controller lists live adds and Frostblades; the state
resets once the boss state leaves `IN_PROGRESS`.

- `GetSgGauntletTarget` (`sg.gauntlet.target`): a player's skull; a duty tank's `rescue` of a Champion
  or Warrior hitting a non-tank, elected to the nearest; then the nearest engaged add of the first
  tier that has one. Engaged: in combat, its victim in the group, attackable, which skips spiders on
  their webs. `OwnTargeting` takes `DpsAssist | TankAssist` only, so area damage stays free.
- The rescue taunt (`sg.gauntlet.taunt` `champion`, `warrior`) goes to the nearest tank with its taunt
  ready, skipping an add a taunt just landed on, within 30 yd and in sight; the tank then attacks it.
  Generic taunts stay free: these adds have no taunt DR.
- The blade dodge (`sg.gauntlet.dodge` `melee`, `clear`, `blocked`): forced, cutting a cast, inside
  12.5 yd of a live Frostblade 38199 to 14.5 yd, a melee bot keeping its target in reach where it
  can. A melee bot or tank whose target stands within 14.5 yd of a blade gets no reach or charge, else
  reach walks it back in; avoid aoe is blocked inside a blade.
- The kick (`sg.gauntlet.kick` `sorceress`): while a Sorceress casts Ice Tomb, the lowest-guid duty bot
  whose Kick, Pummel, Shield Bash, Mind Freeze, Counterspell or Wind Shear reaches her interrupts it.
- Freedom (`sg.gauntlet.free`, the spell): a member rooted by Frost Nova or Web within 12.5 yd of a
  Frostblade gets the nearest paladin's Hand of Freedom, or a priest's Dispel Magic on Frost Nova,
  within 30 yd and in sight; its whirl hits 3.5k a second for 6 s.

Decisions: the blog says nothing of the Sorceress or the roots, so the Ice Tomb cast is kicked (it
stuns her victim, mostly a tank, for 5 s) and the roots are broken only inside a whirl, the one place
they cost anything; Frostbolt goes unkicked, leaving the kicks for Ice Tomb.

Known gaps: no trace; humans hold no duty.

`tools/botobs/bosses/sindragosa_gauntlet.py`: `--waves` counts each kind of add with its first and
last sample, spiders split at the first Frostwarden; `--targets`, `--taunts`, `--dodges` (with
Frostblade 70305 hits), `--kicks` (per Ice Tomb cast, who owed the kick, landed or stopped),
`--freedom` (the frees owed, roots taken), `--cheats` (none is the gauntlet's). Its banner names only
silent `sg.gauntlet.*` keys.

## Rimefang and Spinestalker

No boss state. Each flies in once its Frostwarden Handler and whelp pack dies and lands defensive:
Rimefang 37533 (25-man 38220) at (4413.309, 2456.421), Spinestalker 37534 (38219) at (4418.895,
2514.233). Combat reach 9. Sindragosa is summoned when the second dies.

| Ability | Script | Guide | Bot |
|---|---|---|---|
| Frost Breath 71386 (Rimefang) | 12-15 s, then 20-25 s, 1 s cast; 17-23k Frost and -75% attack speed for 4 s in a 60° front cone | tank him facing away | tank alone in front; a button under 60% |
| Frost Aura 71387 (Rimefang) | 1200 Frost per 2 s within 100 yd | | resist hook, frost, while a drake is live |
| Icy Blast 71376 (Rimefang) | 30-35 s, then 60-70 s: up 25 yd and passive, 4/6/5/7 casts 3 s apart (1.5 s) at a random player's spot: 71377 4.8-6.2k within 7 yd and puddle 38223 for 40 s with 71380/71381, -75% run speed and 5.5-6.5k/7.4-8.6k Frost per 2 s within 7 yd; lands on the top threat | avoid the marked spot and the puddles; don't top threat while he is up | dodge spot and puddles at 9.5 yd; non-tanks braked at 90% while he is up; melee on Spinestalker meanwhile if he fights; a ranged stand moves off a puddle |
| Bellowing Roar 36922 (Spinestalker) | 20-25 s, then 25-30 s, 2.5 s cast; 4 s fear within 35 yd | Tremor Totem, Fear Ward | anti-fear; ranged and healers 37 yd off him, half the healers on a double pull |
| Cleave 40505 (Spinestalker) | 10-15 s, front | stand at his side | tank alone in front |
| Tail Sweep 71369/71370 (Spinestalker) | 8-12 s, then 22-25 s; 3.75-6.25k/5.25-8.75k and knockback within 30 yd. Visual 3879 makes both back cones: `spell_cone` -82 on 71369 leaves 10-man only his front 82° safe; 71370 has no row, a 24° wedge behind him | avoid the tail | melee on his flank; on 10-man the sweep still reaches it |

`UnitGate<37533, 37534>` with `ICC_BOSS_NONE`, trace `sindragosa` (`IccMarkPull` while live), the
drakes from guid slots 25 (Rimefang) and 24 (Spinestalker). A drake fights while alive, in combat,
and its victim is in the group (a pet or totem counts as its owner) or the bot fights it, which covers
Rimefang's flights with no victim.

- **Tanks** (`sg.drake.tank`, `1` Rimefang, `2` Spinestalker): kept for the fight. An unowned drake goes
  to the best free bot tank (main tank, assist order, guid); one a human tank holds stays his.
- **Targets** (`sg.drake.target`): a player's skull (a braked bot ignores one on its focus drake), a
  tank's own drake, nothing if braked, then the focus drake: a skulled fighting one, else the first in
  kill order, Rimefang first, though melee take Spinestalker while Rimefang flies.
- **Stands** (`sg.drake.stand`), latched (park 1 yd, walk back past 2.5), absolute, z 203.38, navprobed
  `--nav 0x09`: the owner on the tank spot, 10 yd off the landing spot, so each drake turns its front
  away from the others, free tanks and melee on the melee spot, ranged and healers on the ranged spot;
  with both drakes fighting, healers split between the two ranged spots by guid, Rimefang's first. Each
  holds only while its drake is landed and the spot 9.5 yd or more off every puddle and impact; melee
  and ranged also need the drake within 8 yd of its landing spot. Sight clear from each ranged spot to
  its landing and tank spots, Rimefang 25 yd up, and Spinestalker's melee spot. A fouled ranged spot
  gives way to the first spot 5 then 10 yd round it (8 headings) clear of every hazard, on the floor
  (`ValidateStaticFloorPoint`, 1.5 yd), in static sight of the tank spot, within 40 yd of the landing
  spot (a 30 yd spell's reach; the hold blocks reach), a healer's within 38 yd of the tank spot and, for
  Spinestalker, 37 yd off his landing spot (`sg.drake.stand` `... alt`), kept until it fouls, a failed
  search retried after 1 s; a fouled melee or tank spot drops.

  | Stand | Rimefang | Spinestalker |
  |---|---|---|
  | tank | (4413.31, 2446.42) | (4418.90, 2524.23) |
  | melee | (4405.31, 2456.42) | (4410.90, 2514.23), his south flank |
  | ranged, healers | (4391.31, 2456.42) | (4384.13, 2526.89) |

- **Brake** (`sg.drake.brake`, 90%/80%): free bot tanks all fight, everyone else but healers while
  Rimefang is up (passive with gravity off, `sg.drake.air` `1`), against the owner, else a tank victim,
  else the top tank; a braked bot's attacks on the drake and its area damage within 19 yd of it are
  held. Free tanks' generic taunts are blocked; the owner keeps its own.
- **Icy Blast** (`sg.drake.dodge` `blast`, `puddle`, `blocked`): a forced dodge, cutting a cast, from
  7.5 yd to 9.5 yd off puddles 38223 within 100 yd, the spot Rimefang is casting 71376 at (its
  target's when the cast has no destination), and after the cast that spot for up to 4 s or until a
  puddle shows within 3 yd.
  The cast's own target ignores the live cast, since the missile follows it until the cast ends. Melee
  keep their target within 3 yd of its edge where they can.
- **Bellowing Roar**: `RaidAntiFear` from 8 s before the next roar can come (20 s after the first tick
  he fights, then 25 s after each cast seen) until he casts.
- **Tank buttons** (`sg.drake.defensive`, `sg.drake.humancall`): a tank holding a drake under 40%,
  physical only; Rimefang's tank on each Frost Breath at it under 60%, magic too; class buttons held to
  25%; a human tank called on the same every 500 ms.

Decisions, source then choice: the blog, Rimefang first. The blog (out of his head and tail) and the
25-man back cone: Spinestalker's melee on his flank. Bellowing Roar's 35 yd: his ranged 37 yd off. Both
land defensive: stands only once a drake fights and has landed. A free tank on the melee stand that took
a drake would turn its breath, cleave or tail onto melee: free tanks braked all fight, not only while
Rimefang flies. The core's `Spell::_cast` takes the destination at cast end, and 71376 flies 15 yd/s and
summons on hit: the impact stays a hazard after the cast. The tanks of a double pull stand about 78 yd
apart, out of one heal spot's reach: healers split. On 10-man his Tail Sweep reaches the melee flank,
and only his front 82° is safe, where Cleave jumps from the tank: the flank stays, the sweep's
3.75-6.25k and knockback every 22-25 s costing less. Bellowing Roar reaches everyone within Tremor
Totem's or Fear Ward's 30 yd of his tank but straight ahead of him, so the tank's and melee's fear stays
with the class anti-fear nodes, and the ranged keep out of it.

Known gaps: no trace. A puddle drops a melee or tank spot for up to 40 s, and Spinestalker's ranged
spot too once it also fouls his two alternates in reach (a healer's one). Melee have nothing to hit
while Rimefang flies with Spinestalker dead. Humans hold no duty.

`sindragosa.py --drakes`: tank roles, Rimefang's flights, the brake, dodges with Icy Blast 71377/71378
and puddle 71380/71381 hits, stands (` alt` off a puddle), targets, buttons and human calls.
