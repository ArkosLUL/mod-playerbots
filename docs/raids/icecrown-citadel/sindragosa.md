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
| Frost Breath 73061/73062/73063/73064 | last phase, same timer; 10 s debuff, no slow | swap to a Mystic Buffet-free tank a few seconds before each breath, or every 3 with cooldowns; WH: 1 tank with cooldowns and externals; video: swap every 3-5 stacks, a cooldown per breath above 5-6; animated: swap at 0-1 Buffet stacks just before each breath, a cooldown from 3 | swap as each breath's cast ends, a missed taunt back to F; buttons from 3 Buffet stacks; a healer external on a holder no swap relieves from 5 |
| Permeating Chill 70107 | on every player, refreshed by 70109 every 5 s: 20% on a melee or ranged auto attack or melee-class hit on her for Chilled to the Bone 70106, no proc cooldown, 1000 Frost per 2 s per stack, 8 s refreshed | pause attacks at 5-8 stacks; video: fewer in the last phase, reset near 35%; animated: rogues clear them with Cloak of Shadows, melee hit tombs meanwhile | non-holders stop at 6 until it drops: at 1 on the ground from 38%, at 4 in the last phase, where melee wear the newest tomb meanwhile; a rogue at its stop casts Cloak of Shadows when ready and keeps attacking |
| Unchained Magic 69762 | 9-14 s, then 30-35 s (12-17 s after landing); 30 s on one healer and one caster DPS (10-man), three each (25-man); every spell cast stacks Instability 69766 (5 s, refreshed), whose expiry casts Backlash 69770/71044/71045/71046, 2000 Arcane per stack, on heroic to allies within 20 yd as well | WT 2-3 stacks, WH 3-5; heroic: leave the raid, DPS to the tail side, healers to the head side; video: carriers stop casting; animated: last phase 2-3 stacks, Divine Shield or Ice Block, free in the last seconds | spells held at 3 stacks, in the last phase at 2 (heroic at once), free under her 8%; a holy paladin's Divine Shield or mage's Ice Block once in the last phase; heroic: one of five places on the balcony (two healers share one), kept into the air until Instability drops, spells held while anyone else is within 21.5 yd and in the air |
| Icy Grip 70117, Blistering Cold 70123/71047/71048/71049 | grip at 33.5 s, 35-40 s after her landing descent starts (32-37 s after she touches down); last phase 35-40 s after it starts, then 65-70 s after each Cold. Pulls everyone within 100 yd and in sight onto her, except holders of Tank Marker 71038 (her melee hit in the last 30 s); 1 s later a 5 s cast, 30k/35k/45k/60k Frost within 25 yd | everyone runs past 25 yd; video: the tank just past it and straight back; sheet: AM or DS on the first two last-phase Colds; the user: warlocks by Demonic Circle | forced run past 29.5 yd, the holder to 27 yd along her front, a free tank to 27 yd toward her head, a warlock to its Demonic Circle by teleport, healers and the frost aura paladin to a grid node in heal range of it, melee along their own line to 27 yd, ranged to S, a hunter or mage leaping first, other tanks to the nearest flank escape clear of beacons and tombs; raid cover; on the ground HoTs on the holder before the grip, an external and its button as the Cold lands |
| Frost Beacon 70126 (air) | 50 s, then 110 s after each takeoff while above 35%: passive, up 20 yd, to (4476, 2484, 248); 69712 then 69675 beacon 2/5/2/6 random players not Frost-Imbued or immune | WH: beacons 2 by 2 at the stair foot, each pair over 10 yd from the next, raid up the stairs; WT: 3 rows of 2 (10-man a triangle); sheet: two columns of three 10 yd apart | three pairs north of L, one nearest her and two side by side behind it (10-man one pair), everyone else staged on the balcony |
| Ice Tomb 70157 | 7 s after the beacon: 15.6-16.4k Frost and a stun on the target and everyone within 10 yd, other beacons included, then tomb 36980 (38320/38321/38322, 113k/453k/113k/453k in the DB, 652,626 in 25N and 25H traces) with ice block GO 201722 blocking sight; inside, -99% Frost damage taken; Asphyxiation 71665, 8% max health per s, after 22.5 s, about as the 4th bomb lands | stay 10 yd off a beacon; a pair takes 2x16k; HoTs on beacons; damage tombs to 20%, break them after the last bomb; video and sheet: Aura Mastery or Divine Sacrifice per tomb set, alternating two paladins | 12 yd beacon dodge; HoTs and shields; raid cover; air tombs worn by a damage model (Duties) to 10% (10-man 15%) as the 4th bomb lands, none broken before it, DPS burst cooldowns and ground area spells on them, ranged casts timed to land just after it, then broken at once; an asphyxiating prisoner healed first where a healer sees it, though none enters its block |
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

She is held on her landing spot L, facing east (−y), her side to the balcony (x 4434-4474, 55 yd
wide at x 4444-4454, 10 yd at its tip): the holder at T east of her, the raid on the balcony at her
north flank. During her fly-in the holder walks to T, so she lands facing it and stays; once the air
phase's tombs are let go the holder takes T and the free tank F, both round L, so she lands at L and
chases a still tank.

Her chase (core `ChaseMovementGenerator`) stops 20.75 yd off a still victim (checked every 0.4 s),
but runs onto one that moves while she chase-moves, or that stands 20.75-21.6 yd off (her melee
range) when she re-paths, as after every cast. So the holder on T stands still while she
chase-moves at it or stands beyond her melee range (`sg.stand` `hold`), and T sits 18 yd out: her
chase stop less the 2 yd latch drift.

Ground stands are polar from her latched spot, re-latched once she stands still 2 yd off it (θ from
+x, north, toward +y, west; r in yd), round L through her fly-in and each air phase, and nowhere
while she idles at L after a wipe. A stand parks within 1 yd and walks back past 2.5. Floor checks
(`ValidateStaticFloorPoint`, 1.5 yd): M, F, S, A and B once per latch, turned 10° toward her tail
while off the floor, up to 60° and never within 23 yd of the Tail Smash point; Tout and the melee
step at 0, +15, −15, +30, −30°, the step also clear of beacons, tombs and 23 yd of that point;
escapes off the floor rank last; hides and the free tank's beacon wait where used. A floor point
over 1.5 yd off L's height (203.4) is off the floor: off the balcony the check returns the ground
far below (z about −115), and a lower step at (4437.1, 2445.2) lies at z 199.5. With no floor
spot, T (never turned), M, F, S, A, B, Tout, the step, `own` and the best escape probe the ground
from her along the stand's bearing every 0.5 yd and take the spot 2 yd short of where it first lies
over 10 yd off her height (her snapshot z reads up to 3.4 yd over the floor), her own spot when that
is within 2 yd of her. Not a navmesh raycast: a bot's raycast skips a spot with no navmesh within
3 yd ([pitfalls](../../engine/pitfalls.md)).

| Stand | θ, r | At L | Who |
|---|---|---|---|
| T | 270, 18 | (4419.19, 2466.57) | the holder; the swapper once a last-phase breath's cast ends |
| M | 13, 17 | (4435.75, 2488.39) | melee: 103° off her facing, 23.2 yd off the Tail Smash point |
| F | 320, 14 | (4429.91, 2475.57) | the free tank but the swapper: on the melee side toward her head, 14 yd off T, out of her breath and Cleave |
| S | 0, 30 | (4449.19, 2484.57) | ranged and healers |
| Tout | 270, 27 | (4419.19, 2457.57) | the holder's Blistering Cold run |
| free out | 300, 27, turned 15° then 30° toward her tail off the floor | (4432.69, 2461.19) | a free tank's Blistering Cold run from over 4.5 yd off her, toward her head |
| heal-range escape | the nearest grid node 29.5-36 yd off her, 25-32 yd off the holder's Tout and 45° or more off her breath line on S's side (clears the 10N cone too; the walk back to S from the other side crosses her front within Cleave's 10 yd of T) | | healers' and a paladin's under its own Frost Resistance Aura run; one 12 yd clear of beacons, 8 yd of tombs and, heroic, 21.5 yd of anyone holding Instability, else its role's run |
| step | her bearing to the bot (to M within 4.5 yd of her), 27 or the bot's own range if farther | (4445.50, 2490.64) on M's line | melee DPS's run |
| own | S; while S lies under 27 yd off her, 30 yd along her bearing to it | S | ranged DPS's run |
| escape | nearest of 0, 30; 20, 30; 40, 31 | S; (4447.38, 2494.83); (4442.94, 2504.50) | any other tank's run, one 12 yd clear of beacons and 8 yd of tombs first |
| last-phase tomb spots A, B | 320, 27; 35, 28 | (4439.87, 2467.21); (4442.13, 2500.63) | hides 4 yd behind them from her; B 23.3 yd off the Tail Smash point (90, 20: (4419.19, 2504.57)) |

A tomb hides its hide from her: with ice block GO 201722 placed at A or B (display 9244, scale 1.5,
four rotations), every spot 2-5 yd behind it within 1.5 yd of her line through it is out of her
sight, 2.5 yd off that line depends on the rotation, and 3 yd off sees her. The result is the same
whether her sight ray starts at her full combat reach or 70% of it.

**Grid.** Every 5 yd node round L (x −65 to +55, y −55 to +65) on the floor: 450 nodes, `navprobe
--nav 0x09` settled Z 203.373-203.389, static sight to her at L and 15 and 30 yd west; 7 nodes
failing that sight are out. Node n = row × 25 + col lies at (L.x + 5 (row − 13), L.y + 5 (col − 11)).

**Heroic carrier places**, absolute, z 203.38: six slots on five balcony places. Healers 1 and 3
share node 455 (4444.19, 2454.57), the only place within 38 yd of T (27.7); 2 (4472.94, 2484.57)
near the tip, 37 yd off M. Damage dealers 4 (4442.94, 2509.57), 5 node 557 (4464.19, 2464.57), 6
node 565 (4464.19, 2504.57), 34.5-49.2 yd off her. With her at L the places lie 21.8-22.4 yd apart,
21.5 yd or more off T, M, S and F and 24 off the Tail Smash point; 4 lies 19 yd off the melee step.
Each role takes its own slots first, in that order (a damage dealer's over 50 yd off her last), so a
third healer joins the first, then the other role's. A carrier keeps its slot; one picking while it
holds Instability takes the free slot nearest itself, those whose straight walk stays 21.5 yd off
the raid's spots and every non-carrier first, and picks again once Instability drops. In an air
phase a carrier keeps its place only while Instability lasts, and picks none.

Air phase, absolute, z 203.38: everyone not beaconed stages on the balcony at (4453.0, 2484.57);
beacons take the free spot nearest them, the nearest bot and spot paired first. Three pairs, the
partners 3 yd apart: P1 (4426.0, 2479.57) and (4426.0, 2482.57) nearest her, then P2 (4438.0,
2487.57), (4438.0, 2490.57) and P3 (4438.0, 2471.57), (4438.0, 2474.57) side by side behind it
(`sg.beacon` 1-2, 3-4, 5-6); 10-man P1 alone; 25N's five leave one spot empty, its partner alone.
A partner takes its partner's Ice Tomb hit too (2 x 16k) but one tomb, since 70157 skips a unit
already carrying it; cleaves and area damage reach both tombs. Pairs sit 13 yd apart at their
nearest, out of each other's 10 yd with both parked a yard short; every spot is 23 yd or more off
the Tail Smash point at L, 14.7 off T, 15.3 off the stage, and 53° or more off her breath line
(clear of the 10N 75° cone). Markers land south of x 4425, so bomb hides fall between P1 and the
stage. Stage detours (Duties), unprobed: x 4453.0, y 2454.57-2472.57 and 2496.57-2514.57.

Reach from the floor, after both combat reaches (18.75 + 1.5): at the beacon point (4476.0, 2484.4,
247.9) a 30 yd spell reaches her within 23.2 yd across (the stage 23.0), a 40 yd one within 40.6; at
the far station nothing on the floor does (the balcony tip (4474.2, 2484.6) is 46 yd off), and she
stays there through all four bombs. Damage on her in the air comes as she rises, beacons and lands.
Frost Aura reaches 81.5 yd from the far station (radius plus the target's size), the stage 83.7.

## Duties

One `RaidInstanceState`: a 200 ms scan within 150 yd of L for tombs 36980 and Frost Bomb markers
37186 with 70022, duties every 250 ms, then per bot the holds, the brake and one walk, highest first:
Blistering Cold, splash, bomb hide, beacon, buffet hide, unchained, stand. A walk whose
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
- **Swap**: in the last phase, once a breath's cast ends, the first free bot tank untombed,
  unbeaconed, at Mystic Buffet ≤ 2 and with its taunt ready walks to T and taunts once within 5 yd of
  it (`sg.swap`), so she doesn't turn; the roles flip on the next duty pass, the outgoing tank to F
  or its Buffet hide. Still not her victim 1 s after its taunt, the swapper missed: it goes back to F
  as a free tank and isn't retried before the next breath. `sg.breath` counts her casts of either
  breath.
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
  Tank Marker, and its own stand action can cut the grip's jump short) to `free out` (Layout; to
  the escapes it crossed her front and stood 20 yd out as the Cold landed), a heroic carrier to
  its place, a warlock with its teleport ready to its usable Demonic Circle (below) over 26 yd off
  her, within 40 yd of it, 12 yd clear of beacons and 8 of tombs (`circle`), healers and a paladin
  under its own Frost Resistance Aura to the heal-range escape; else melee DPS to the step, turned
  15° then 30° each way, 12 yd clear of beacons, 8 of tombs and 23 yd off the Tail Smash point
  (`step`), ranged DPS and healers to `own` (Layout), any other tank to the nearest escape 12 yd
  clear of every beaconed member and spot and 8 yd of every tomb, else the nearest.
  A hunter or mage bot on its Cold run within 29.5 yd of her, not falling (the grip's jump) nor
  carrying Unchained Magic (the cast stacks Instability), its Disengage or Blink ready and its spot
  farther than the leap (15.5 or 20 yd) leaps toward it, a hunter facing away, where the landing is
  on the floor, 12 yd clear of beacons, 8 of tombs and 23 yd off the Tail Smash point, then walks
  the rest (`sg.leap`, `ACTION_EMERGENCY` + 6.4).
  Bots already out hold still, but for heal-range runners other than carriers more than 32
  yd off the holder's Tout, which take a heal-range node whose straight walk keeps 26 yd off her, if
  one is free: a bot hiding behind a tomb is out of Icy Grip's sight. A heal-range runner without
  Instability whose Unchained Magic ends by 1 s after the Cold lands runs as a non-carrier; one on
  its carrier place's run whose Unchained Magic and Instability drop mid-run picks again as a
  non-carrier once outside 29.5 yd. A last-phase beaconed bot whose spot lies over 26 yd off her
  walks there instead, in or out (`beacon`).
- **Demonic Circle** (`sg.circle`): a warlock bot's circle is usable while it lies 28.5-36 yd off
  her latched spot (the Cold's 29.5 less a yard of parking). Without one, a warlock parked on S
  within that band, untombed, unbeaconed and without Unchained Magic or Instability summons it, her
  fly-in included, so it stands before the pull and is renewed once it expires (6 min) or she
  drifts off it. On a `circle` run, once she is in combat and the warlock within 29.5 yd of her, it
  cuts its cast and teleports; the walk to the circle stays as the fallback.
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
  to their place while they carry Unchained Magic or Instability, cutting a cast (one finished on
  the way stacks Instability); one holding Instability with nobody within 21.5 yd waits where it
  stands, its casts held and cut, while its straight walk passes within 21.5 yd of a non-carrier
  (`sg.unchained` ` wait`); once waiting, someone walking within 21.5 yd lets it go only on a walk
  that comes no nearer them.
  They hold while any living non-carrier is within 21.5 yd, through air phases, and on the ground
  from 6.5 s before her earliest Icy Grip (33.5 s after the pull, 32 s after she touches down) until
  the Cold's cast ends (`sg.gripstop`). A carrier's cast in progress as heroic's last phase, grip
  stop, air phase or a non-carrier within 21.5 yd holds it, or normal's last-phase 2 stacks, is cut
  (`RequestSpellInterrupt` from the duty pass: a bot mid-cast runs no tick), so a cast begun before
  Unchained Magic landed stacks no Instability for the walk out.
- **Chilled to the Bone** (`sg.chilled`): a non-holder at 6 stacks drops her, auto attack and auto
  shot until the aura is gone; at 1 on the ground from 38%, so none is left at 35%, and at 4 in the
  last phase. A rogue at its stop or one over it casts Cloak of Shadows when ready and keeps
  attacking.
- **Air phase**: at takeoff all but beacons and heroic carriers kept on their place walk to the
  stage; beacons (70126, `sg.beacon` 1-6) walk to their spot, forced, the cast interrupted. A
  non-beacon within 12 yd of a beaconed player or its spot moves to 13.5 yd (`sg.splash`): to its
  next destination when that and the straight walk there are clear, else a hazard sweep, its ground
  within 10 yd of the bot's height, retried after 1 s; on the ground, from 7 s before a Tail Smash
  is due to 6 s past, neither within 23 yd of its point unless the sweep finds nothing else. A stand
  whose straight walk passes within 12 yd of one (the pairs sit between her and the stage) waits, its walk stopped (`sg.stand` `wait`), except a stage walk that finds a detour: a
  point 12-30 yd east or west of the stage, every 3 yd, 12 yd clear of each beaconed player and
  spot, as are the bot's straight line there and its navmesh path (a normal path ending within 1.5
  yd of the point), shortest walk via it first. A floor raycast from the bot instead failed every
  detour for healers on S's far nodes, across the lower step. Heroic, a stage walk passing within
  21.5 yd of another member holding Instability (a carrier kept on its place) waits too.
  Healers put Renew, Power Word: Shield, Rejuvenation or Riptide on beaconed members. Once tombs
  exist, the live marker that goes off first sends every bot 3.5 yd behind a tomb on its far side (a
  hide spot), among tombs 3 yd or more off the marker. Of the hides it reaches at run speed 1 s
  before the blast it takes the most spare per tank or DPS bot (healers deal it nothing) already
  latched there plus one,
  the nearest on a tie, but keeps its last hide's tomb while that scores 75% of the best; none
  reached, the nearest. Latched per marker (`sg.hide` `bomb`); between bombs bots hold at their last
  hide. A ranged non-tank bot not yet walking there, over 1 yd off its hide, whose marker leaves more
  than its run plus 2 s holds where it stands, casting (`bomb <tomb> wait`).
  Tombs stay held (`sg.tombhold`) until `sg.bombs` counted four and none is live, or she left both
  stations with none live.
- **Tomb AoE** (`sg.aoe`, the spell id; `ACTION_RAID` + 2.5): with two or more air tombs alive, a
  raid DPS bot, ranged or a death knight, untombed, standing, not casting, neither unchained-held
  nor hiding from Mystic Buffet, casts its first ready Blizzard, Rain of Fire, Hurricane, Volley,
  Flamestrike or Death and Decay at the tombs' centroid, moved toward the bot in up to four 2 yd steps
  until the point lies 3 yd or more off every tomb (one inside an ice block fails the core's sight
  check), its radius plus 6 yd reaches two tombs, it splashes no last-phase held tomb at its wear
  line, the tomb model fits it (below), it spares her for a restrained bot, and it is in sight and
  castable.
- **Last phase**: the first beacon walks to A, each later one to the spot the one before did not
  take, unless a tomb sits within 6 yd of that spot and none of the other (`sg.beacon` 7, 8).
  At 3 Mystic Buffet stacks (the free tank and healers at 1) a non-holder hides 4 yd behind the
  newest tomb from her (a hide spot), auto attack off unless on a tomb, until the aura drops (a
  healer stays) or the tomb dies, one try per tomb (`sg.hide` `buffet`), the free tank's renewed only
  once it holds or swaps. While a member is beaconed, a free tank at 1 stack or more and not hiding
  waits 13 yd off the spot of the beacon with the most time left, straight behind it from her, else
  turned up to 120° in 20° steps, nearer side first, on the floor, 23 yd off the Tail Smash point
  and 12 yd off every beacon's spot (`sg.hide` `wait`); it keeps the wait 1.5 s past the last
  beacon, so it steps behind the tomb as it lands. Raid healers
  (`sg.healer` `2`) hide behind any tomb, other healers only where the holder stays within 38 yd of
  the spot (behind A, not B), the holder and swapper never, a heroic carrier only without
  Instability.
- **Hide spots** step 1 yd toward the tomb, twice at most, while off the floor and never under 2.5 yd
  from its centre, outside the ice block (358), checked by a navmesh raycast from the tomb: one from
  the bot fails along the floor's edge, so ranged and healers at S skipped hides behind A that melee
  took.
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
  within about 2 yd of its tomb's centre, inside the ice block, which no bot enters); with its
  throughput heals, above the generic medium heals and below the critical.
  A healer bot walking to its stand, neither unchained-held nor beaconed, stops while a tank in 38
  yd and sight is under 50% (`sg.stand` `heal`) and heals the lowest such tank, whatever its side;
  one already at its stand keeps its side, and every other walk still goes first.
- **Hand of Freedom**: the nearest paladin within 30 yd with it ready, one per tank, on each tank
  carrying Frost Breath in the first 6 s of an air phase and on the holder at 3 breath stacks.
- **Tank buttons** (`sg.defensive`, `sg.humancall`): the holder on each breath cast at 3 Buffet stacks
  in the last phase or under 50%, any tank under 40%, magic buttons such as Anti-Magic Shell counting
  since the breath is frost; on the ground the holder from 1.5 s before a Blistering Cold lands until
  4 s after, as her swings resume, physical buttons only; class buttons held to 25%; a human tank is
  called on the same windows.
- **Hooks**: lust only in the last phase; a DPS bot's burst cooldowns on her only in the last phase,
  before it only on an air tomb unheld or over 15% spare (below), never on a last-phase tomb (Ice
  Tomb 36980 registered through `AllowPersonalBurstOnAdds` in the shared ICC script loader); no Army of
  the Dead, Summon Gargoyle, Mirror Image, Force of Nature or Fire Elemental Totem while a bot
  targets a held tomb, whose floor can't stop what they summon; opener boss 36853; frost resistance
  all fight, its aura going to an Aura Mastery paladin.

`GetSgTarget` (`sg.target`), tanks and DPS: a player's skull on her or a tomb, except her for a
restrained bot (braked, chilled, or a free tank at F), to whom tombs stay open since
Permeating Chill procs and threat build only on her; nothing for a tombed or unchained-held bot, nor
for a DPS bot while the ICC opener holds it on her (`opener`), and a buffet-hiding one gets no skull
and only a tomb in its sight. In the air a melee or tank bot takes its last hide's tomb while the
tomb model leaves it open (`hide`), else the open one in its melee reach with the most spare
(`near`); a ranged DPS bot the open one in its sight (its hide's always) with the most spare per
tank or DPS member on it plus one, keeping its target while that scores 75% of the best (`hide` on
its hide's tomb, else `tomb`). Once the 4th marker is live a ranged DPS bot with none leads
(`lead`): it takes a held tomb in sight outside its melee range, where it would auto attack, to
land casts after the horizon (below). Once released, everyone
breaks the air tombs (`release`), spread: its last hide's tomb first, then danger first, the most
health per bot already on it, prisoner tank, healer, other. With no tomb to take, an unbraked, unchilled
ranged DPS bot takes her while she is within 30 yd after both combat reaches and in sight
(`flying`). On the ground, ranged break air leftovers spread the same way, then any tomb but the
last phase's newest (older tombs, a prisoner asphyxiating or under 40%), then wear
the newest to its floor (`tomb`); in the last phase a melee DPS bot chilled or hiding behind the
newest tomb wears that one to its floor, in sight while hiding, and drops its M stand while on it
(`wear`); melee DPS bots not hiding, braked or chilled ones too, break air tombs 40° or more off her
line to her victim (else her facing) and over 10 yd from that victim, their last hide's tomb first,
and drop their M stand while on one (`melee`); else her, but nothing for a restrained or hiding
bot. Tombs go danger first, then prisoner tank, healer, other, lowest first (`melee` nearest
first); one the bot can't attack yields the next.

Held tombs are every air tomb until the release and the last phase's newest. The last phase's stops
at a floor, 20% (40% on 10-man). A live multiplier zeroes all damage on it at the floor; from its
wear line (the floor plus 25 points) mostly periodic casts (more damage from ticks than the hit, at
base values); a damaging area spell (`SpellSplashes` with a damage or periodic effect, or
`SummonSplashes`) whose radius (8 yd where it has none) plus a tomb's 6 yd combat reach, from where
it lands (its target, else the bot), reaches it at the wear line; and any other
`MULTI_TARGET_ACTIONS` action (Cleave, Multi-Shot, Chain Lightning) on a tomb with it floored
within 5 yd. The hold node stops auto attack and calls the pet off it at the floor, and stops a
hiding bot's off a tomb. A bot mid-cast runs no triggers, so the duty pass interrupts a duty bot's
cast or channel on it at its floor, or a damaging ground-targeted one reaching it at the wear line
(`CutFlooredTombCasts`).

Air tombs follow the tomb model (`SindragosaTombModel`, `sg.tombmodel`), rebuilt each duty pass
(359). Its horizon is 0.4 s after the 4th blast: the live 4th marker's landing, else the newest
marker's plus 6 s per marker still due, and while under four are seen never before the first air
tomb plus 24 s. Per tomb it counts what lands before the horizon, at expected crit:

- due: every member's and pet's generic cast or channel on it, splashing it (radius plus 6 yd
  round its aim) or chaining to it (within 10 yd of the target), with that spell's DoT ticks;
  periodic damage already on it (DoTs, Consecration, Death and Decay); members' periodic trigger
  auras round their aim (Blizzard, Hurricane, Volley, Rain of Fire); the next melee, off-hand and
  wand swing on it, a Felguard's or one under Blade Flurry or Sweeping Strikes also on the nearest
  other tomb within 5 yd plus reach. A duty bot's spell still casting is booked apart: it can be
  cut.
- drain: health lost per second while nobody aims at it that no counted hit explains (splash,
  procs), smoothed over 1.5 s, at least 0.5% a second, also before a reading.

Spare is health less due, booked, the drain until the horizon, the floor (10%, 15% on 10-man) and a
margin (1%, 2% on 10-man); a tomb is open at 1% spare or more. An action fits while its top roll
(max crit, weapon max), on every tomb it would hit before the horizon, stays within that tomb's live
spare; a melee or wand swing counts 1.5 times its top roll, a pet's three times. Blade Flurry,
Sweeping Strikes, Bladestorm, Killing Spree and summons fit only beyond 10 yd (or their radius, if
larger) plus 6 from every air tomb. What lands after the horizon always fits, which lead casts use.
A live multiplier zeroes what doesn't fit; the hold node stops a swing, shot or pet swing that
doesn't, and drops a closed tomb as target but for a lead caster outside its melee range. A tomb
over its spare
(`danger`) gets duty bots' booked casts cut, longest first, until it isn't (`cut`). The release
(four markers counted, none live) lifts it all.

Rules: `OwnTargeting`; while the resolver holds a tank or DPS bot, a `Block` of the pickers, follow,
random moves and the pet picker; spells blocked while unchained-held; `OwnMovement` over every Mover
row, Attack kept; spell movers blocked; `AvoidAoe` (it flees a few yards at most, against the forced
runs) and tanks' taunts blocked while live, tanks' caster
form through her fly-in too; the tank defensive hold; the raid cover holds.

## Decisions

Source, then the choice:

- The user, over WT, WH and the sheet (the raid on her south flank toward the stairs, the holder 20 yd
  west) and over the far-side hold (dragged north to (4426.0, 2484.57), the holder on the balcony):
  she stays at L, facing east, her side to the balcony and the raid on it at her north flank, so the
  raid keeps damage on her while she flies; east over west, her tail over the balcony's narrower
  west corner. Every stand keeps its place relative to her facing and the raid's flank, mirrored θ
  to 270 − θ. The video (melee off her front, which parries and hastes her): M 103° off her facing,
  as far round as 23 yd off the Tail Smash point and her 21.6 yd reach allow.
- Video (the tank steps just past 25 yd and straight back, so she stays): Tout 27 yd out. The core
  chases the moment her cast ends, so the holder waits there for her instead.
- Each landing resets her to L: the holder waits at T before each one (the pull and every air
  release), so she lands facing it and stays. The Cold run is kept: she drifts about 6 yd east per
  Blistering Cold (Tout less her chase stop), and the stands follow, floor-checked.
- WT and WH (a Buffet-free tank before each breath), the user (after the breath, so it hits one
  tank, the swapper placed so her turn spares the raid): the swap as each breath's cast ends, from
  T, so she doesn't turn. Swapping 16 s after it, on 1d5de4ee3 breaths hit both tanks 3 of 412 times
  at 25N and 4 of 332 at 25H, three of those the outgoing tank walking back from A's Buffet hide
  across her front to the old F (θ225). The early taunt brings about 4 Buffet stacks into the next
  breath rather than 2. WH (the tank comes fresh from behind a tomb): the free tank hides from 1
  stack.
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
- The user: on the ground the free tank waits off her at F, on the melee side toward her head,
  rather than at M, where each turn of hers onto it swept her breath and Cleave through M and S (on
  2d065a8dd 104 25H ground Frost Breath and 52 Cleave hits on non-tanks), or at her front flank.
  With no damage of its own it can't pull her off the holder, so on a holder death she takes the top
  damage dealer until its taunt lands. The user: between last-phase swaps too, walking to T for
  each; on 1a2673e0e the last phase's free tank at M held a T or M stand 16-68 s a pull and cast on
  her in most. Held off her only until elected: held, the swapper's attack would stop as its taunt
  lands.
- The user: from 1 Buffet stack the last phase's free tank hides behind the newest tomb at A or B,
  walking ahead while its beacon is out, rather than behind B's tombs only: on 7a2e2c5b5 it reached
  them a median 9-10 s after they landed, its stacks seldom fell, and the swaps stalled (Known
  gaps). It waits just outside the beacon's 12 yd splash, on the 203.4 floor. Otherwise it waits at
  F.
- Video (a tomb is kept while someone hides behind it): only the newest last-phase tomb is held;
  older ones break even with a stacked hider behind them. On 7a2e2c5b5 the last phase's first
  tomb, always at A with the raid at 3 stacks behind it, reached its floor in about 7.5 s and died
  a median 12-13 s after landing, as DoTs and procs landed before the floor carried it through
  (later tombs 20-22 s); 82 of 465 25H hiders behind it were left stacked as it died. Holding a
  tomb a stacked hider took 20 points over its floor for 14 s (6bfeb8f2b) halved `buffet cover`
  fails (16 of 32 graded pulls), but 25N last-phase Asphyxiation reached 340 ticks (72 without it)
  and `tomb pace` failed 12 pulls (5); at 10 points for 8 s (1d5de4ee3) `buffet cover` failed 33
  of 57 graded pulls and 25N last-phase Asphyxiation stayed at 189 ticks, so the cover is off.
- Backlash's 20 yd plus both parks, WH (carriers leave the stack) and the user (on the balcony, one
  carrier sharing another's place so the rest spread wider): heroic carriers on five places
  (Layout), the nearest to her that keep 21.5 yd apart and off S, M, F and T, 24 off the Tail Smash
  point, found by a 1.25 yd lattice search; no five keep 23 yd, so the keep is 21.5 (a Backlash
  reaching 1.5 yd past its 20 at most). The rim nodes before lay 7-11 yd apart, each Backlash also
  hitting 1-3 carriers; grid nodes picked live, 25 yd apart and 24 yd off the raid's spots, put
  damage-dealer carriers on the platform south and west of her, 57-65 yd from S, on 1d5de4ee3: 44%
  of carrier ground samples on the balcony, 8 Backlash splashes a 25H pull, 114 of 239 from that
  platform. Damage dealers' places within 50 yd of her first (a 30 yd spell plus both combat
  reaches is 50.25). Normal skips the places: its Backlash hits only the carrier (0 of 5218 casts
  hit anyone else on 1d5de4ee3).
- The user (melee leave Blistering Cold along their own line, not to fixed escapes; ranged run to
  their own ground place): the step and `own` (Layout), the escapes kept for tanks. Then the user:
  once gripped a hunter Disengages and a mage Blinks out, only onto a clear landing, and walks the
  rest.
- Video (carriers stop casting), the user: Icy Grip pulls heroic carriers into the raid, so they stop
  6.5 s before it (Instability's 5 s plus slack) until the Cold ends; normal Backlash hits only the
  carrier. The user: a carrier with Instability at takeoff keeps its ground node until it drops,
  rather than splash the stage. Heroic carriers hold through air phases so it drops.
- A carrier holding Instability, also one whose Instability landed after its pick, takes the free
  node nearest itself, and once clear of everyone holds its casts and waits for it to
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
  carrier stops casting): the 3-stack hold before the last phase.
- Animated, the user: in the last phase normal carriers cast to 2 stacks, since their Backlash hits
  only themselves, and heroic ones stay silent; five healers stay at 25H. On window 156, three of five
  healers were silenced 60% of the 25N last phase. A holy paladin's Divine Shield or a mage's Ice
  Block clears it once there, Ice Block cancelled at once: a purge casts no Backlash. Under her 8%
  every carrier casts freely: what Instability is left explodes after the kill, harming nothing.
- Sheet (3 healers on the tanks, 2 on the raid): a pick in this strategy, not the shared heal engine;
  the holy paladin and discipline priest lead the tank side.
- WT, WH 5-8: Chilled to the Bone stop at 6. Video (fewer in the last phase, reset near 35%): 4 there,
  and 1 from 38% so the 8 s aura runs out before it.
- The user, over the sheet's two columns of three and WT's three rows of two: WH's pairs, a
  triangle between L and the balcony stage, one pair nearest her and two side by side behind it, so
  cleaves and area damage reach both tombs of a pair; pairs 13 yd apart (10 plus a yard of parking
  each and one spare). A bot still walking when a beacon lands stops 12 yd short and waits for the
  tombs rather than route round them.
- WH 20%, lowered by the user so the raid's damage brings every air tomb to its floor by the
  release: 10%, 15% on 10-man, whose 113k tomb takes a bigger share per hit. On 1a2673e0e, at 20%,
  none of 1,034 held air tombs broke before the 3rd blast (the lowest 13%), and they stood at a median
  38% as the hold ended. The last phase's newest keeps 20%, 40% on 10-man (45k) to leave room for
  damage in flight. DoTs on it stop at the wear line, 25 over its floor, not at any health: barred
  throughout, they held hunters, retribution, balance, shadow and warlocks to 35-60% of their damage
  on her, and the raid's 83-93k a second (5d8570dba) fell short of the 109k five 25-man tombs need to
  reach 20% by the release. The user: bomb hides spread over every held tomb, so melee wear each to
  its floor rather than one hide tomb.
- The user, as the animated guide: every air tomb holds at its floor until the 4th bomb blasts, then
  breaks at once, rather than spares broken from the 3rd blast and two or three kept 5 points
  higher. On 1d5de4ee3 the median tomb stood at 22.4% (25N) and 19.1% (25H) at the 4th blast, the
  raid's 111k/135k a second about 10% short, and breaking them all took a median 9.4/8.9 s, everyone
  on the same tomb and melee on her back half only. Hence ranged casts timed to land 0.4 s after the
  4th blast, the release spread by health per attacker, and area damage judged from where it lands
  with its radius plus the tomb's 6 yd combat reach (the core adds it); barred from 12 yd of the bot
  or its target at floor + 15, it stopped a median 17 s into the 24 s hold. Ground area spells never
  landed on a tomb (Blizzard, Flamestrike, Volley, Rain of Fire, Hurricane, Shadowfury, Blood Boil 0
  casts in 60 pulls, Death and Decay 4):
  `PlayerbotAI::CastSpell` aims at its centre, inside its ice block, where the core's sight check for
  a point fails (navprobe with the blocks placed: 24 of 24 caster-to-centre lines blocked from the
  stage and three raid spots, all clear without them), so the tomb AoE aims between tombs; an 8 yd
  spell at the triangle's centre (4434.0, 2481.07) reaches all six. At 10% on 2d1369fdf hiders wore
  tombs below the floor after the 4th marker, casts in flight and DoTs carrying past it, and 5 of 237
  25H tombs hidden behind broke up to 1.3 s before the blast, 53 bots dead behind them (none of 245
  at 20% on 1a2673e0e).
- The user (359): a model of each air tomb's incoming damage keeps every one alive until the 4th
  Frost Bomb lands, then all break as fast as possible; the floor is its target, lowered only while
  no tomb breaks early. Floor gates stopped only aimed damage: on d8e1b007f, ground area spells
  landing (1215 25H casts, 2069 25N), 62 of 387 25H and 31 of 449 25N air tombs broke before the 4th
  blast, 1-4 in 29 of 30 25H pulls, to splash nobody aimed (Blade Flurry, cleaves, Chain Lightning,
  Death and Decay, Explosive Trap, Consecration), DoTs and procs; 25H Frost Bomb deaths rose to 35
  (7). No tomb breaks early on Asphyxiation either: it starts about 1.4 s before the 4th blast, and a
  prisoner freed then finds no hide in reach (7 of 32 25H Frost Bomb deaths on ba5375e96, freed
  0.2-1.6 s before it).
- The user (358, reversing a raid healer inside each asphyxiating prisoner's block): no bot enters a
  tomb's ice block. A player can't, and the guides call prisoners unhealable: the core drops 69700
  (unattackable, -99% frost) as Asphyxiation starts, but the block blocks sight both ways. On
  1a2673e0e every healer cast on one came from within 2.3 yd of its tomb's centre but one at 3.3,
  and none of 308 prisoners whose nearest healer stood 2.5-4 yd off got one. Prisoners live by tombs
  broken in time, beacons by pre-shields and HoTs; the heal pick still takes a prisoner first where
  one is in sight (300).
- The user: once she lands, melee DPS keep breaking air tombs until every prisoner is out, any 40°
  or more off her line to her tank and over 10 yd from it (breath, Cleave), rather than her back
  half only, which left P1 and P3 to ranged on 1d5de4ee3. Nearest first, since melee walk there:
  from M P2's tombs are 2-3 yd off. Her line runs to her victim, which she turns to at once, rather
  than her facing as she touches down (south in 1 of 4 landings). A tomb under her body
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
  node behind her or across her from S, or back once Unchained Magic ended; every damage dealer node's walk from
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
  837 healer runs took the node across it, and at least 9 of those healers died to Cleave walking
  back to S across her front. A healer carrier whose Unchained Magic drops re-picks only outside
  29.5 yd: on fffd5c2d1 18 of 33 Cold hits fell on 25H healer carriers re-picking inside it, whose
  walk to the node crossed her.
- Her melee kept landing on a tombed holder after she landed, 29 swings in 15 of 60 pulls on
  72e8bfe59, the holder's taunt skipping any tank victim: the holder now taunts off a tombed one.
- The user: a healer heals a falling tank on its way rather than finish its stand walk, which covers
  every walk (S moves after each Cold), where the scenario's start on S covers only the test: her
  fly-in lasts about 4 s, and on ab30657c7 the 25H holder died at 0:03 to three 34-36k swings in 4 of
  30 pulls while all five healers walked 46 yd to S, casting only instants.
- Video and sheet (each air tomb set gets Aura Mastery or Divine Sacrifice, alternating two paladins;
  in the last phase the first tomb and first two Colds, Divine Sacrifice and Hymn on the first two
  tombs, only without Unchained Magic): Aura Mastery first, else Divine Sacrifice, so their 2 min
  cooldowns alternate over 110 s air phases. Last-phase tombs after the first get no paladin cover,
  which stays for every Cold. The sheet's extra Aura Mastery on call: once in the last phase, when
  the raid's health drops under 55%.
- Nitro Boosts (+150% for 5 s, 3 min cooldown, 1-3 a fight; no guide names them): only where a run
  decides a death and would arrive late, never a stand, Unchained, buffet or splash walk.
- Rosters: Aura Mastery only from the holy paladin (every design at 25, A and B at 10), Divine
  Sacrifice from it or the protection paladin tank (A, C; retribution has neither), Hymn from any
  priest. A missing class skips its cover: C at 10 has Divine Sacrifice alone and no spare Aura
  Mastery. Two healers at 10 split one and one.
- A Blistering Cold run that paths round a tomb or into a beacon's splash costs more than a longer one:
  escapes skip those while another is clear.
- The user (warlocks break Icy Grip by Demonic Circle, cast before the pull): a warlock's circle on
  S, renewed in the fight once it expires or she drifts off it, and a teleport once gripped rather
  than the Cold run. The circle lies past the Cold's 29.5 yd yet in reach of S: 28.5-36 yd off her
  latched spot; a teleport to one within 26 yd of her, or into a beacon's or tomb's splash, runs
  instead.
- Opening stands round L, only through her fly-in: round the far-side hold spot, the walks to S
  passed within her 21.6 yd reach of L as she landed, and her first swing killed a healer. After a
  wipe she idles at L, out of combat, and no stand runs.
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

- Air tomb wear: five 25-man tombs need 400% (2.6M at 652k) in the 24 s from landing to the release.
  On 4c6e27d26 the raid dealt 91-95% of it, most tombs high at the 4th blast still open to damage
  (Test runs; `359 hold`, `--model`, `--air`). Once she lands, tanks take her, and tomb damage
  halved (about 91k a second to 50k) while 25N prisoners were still tombed in 3.3 of 5 tombs: on
  347e9b710, 116 of 140 25N Asphyxiation deaths came after touchdown.
- Last-phase Mystic Buffet hides: a tomb near a floor edge can leave even the 3 yd hide off the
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
- A holder death while the free tank hides behind a tomb runs her 16-31 yd onto it there (Tail
  Smash below).
- Heroic: `free out` lies 13 yd from place 455, inside its carriers' 20 yd Backlash, the melee step
  19 yd from place 4, and last-phase tomb spots A and B 13 and 9 yd from places 455 and 4 (their
  hides 10 and 7), in reach once carriers cast freely under her 8%.
- Her Cleave and Frost Breath land on non-tank bots (`front hits`, `--hits`), on a4720a670 mostly
  with no tank alive and untombed or within 6 s of a holder death.
- A heroic healer carrier on place 2 lies 57 yd off T with her at L, so it heals only the raid
  near S and M. Static sight unchecked.
- Heroic healers on carrier places wait there into an air phase, on their own or another carrier's
  Instability. A stage walk the beacons block with no detour waits until the tombs land and leaves
  for a bomb hide only once the marker drops, 5.5 s before the blast: 19 of 20 25H Frost Bomb deaths
  on 2d065a8dd, those healers on nodes 40-60 yd off the nearest air tomb, whose detours all failed
  the floor raycast (Duties, Air phase; `--air` bomb deaths and the stand each held).
- A Frost Bomb also kills a prisoner still in its tomb near it (2 of 32 25H deaths on ba5375e96).
- Heroic: the carrier places stay put while she drifts and the stands follow her, so their 21.5 yd
  off the raid's spots holds only with her at L; `--unchained` splits Backlash by where the carrier
  stood.
- The heal-range Cold escape: on S's side two probed nodes lie 29.5-36 yd off her and 25-32 yd off
  Tout with her at L, (4444.19, 2459.57) and (4444.19, 2464.57), the second 5 yd off A, so a
  last-phase tomb there fouls it; none once she drifts 18 yd east, and those bots run to the far
  escapes, out of the holder's reach. Held on the far side, on fffd5c2d1 all 23 25N `cold healers`
  misses came in the last phase, the healers on the escapes 40-52 yd off the holder. `--cold`
  shows each run.
- The opening: her landing puts the whole raid on her threat list at once, so her first victim can be
  a non-tank before the holder's threat builds; on 852104884 one 25N pull had no tank on her for 34 s
  though the holder taunted at the pull.
- The stands at L (Layout), the air pairs, carrier places 2 and 4 (between grid nodes) and the
  turned Cold runs are unprobed, and the
  Unchained grid's sight to her was probed only at L and west of it. A long last phase drifts her
  east, A toward the lower step (z 199.5 near (4437.1, 2445.2)), where the floor checks bend A, the
  escapes and Tout toward her tail; with none on the floor the edge spot (Layout) stands, near the
  edge a few yards off her (`balcony floor`).
- One bot tank: the lone holder takes every last-phase breath on its Buffet stacks, and each healer's
  external covers one breath per 2-3 min cooldown; `--tanks` (`sg.cover`, the buttons) shows when they
  run out.
- Heroic: a carrier left without a place holds while anyone is within 21.5 yd; `--unchained` shows
  Backlash on non-carriers. A stage walker waits where it stands, so one already within a kept
  carrier's 20 yd (off S and M, which the places' 21.5 yd keep clear) still takes its Backlash.
- The tomb model's margins, drain and swing factors are estimates (no 10-man trace yet): an air tomb
  breaking before the 4th blast (`359 hold`, a negative `--model` error) shows them too low, tombs
  well over floor plus margin at it too high. It is rebuilt every 250 ms, so bots acting between two
  passes all see the same spare; the floor absorbs that overshoot.
- A prisoner is in a healer's sight only from within about 2 yd of its tomb's centre, which no bot
  enters (358), so asphyxiating prisoners go unhealed (`300 prisoner heals`).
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
  (`IccSindragosaBossWalkAction`, `IccSgAddsWalkAction`) and the helpers
  shared with Svalna and Valithria (`IsTankPlayer`, `IsDutyBot`, `MembersOnMap`, `SlotCreature`), and
  `CanPayFor` with the gauntlet's interrupt pick, copied from Deathwhisper's.

## Test runs

Scenario `icc-sindragosa` ([raid test runs](../../systems/raid-test-runs.md)): a DC step kills the
whelps, handlers and both drakes on the fresh instance; the raid is set on S (4449.19, 2484.57) on
the balcony, and only the tank inside lair trigger 5604 at (4424.50, 2461.00), 24.2 yd off L, so
the trigger rather than her sight flies her in; the tank walks to T as she flies, and her landing a
few seconds later pulls. HARD_RESET re-summons her at L 20 s after a wipe. Two tanks and five
healers at 25, two and two at 10. Builds up to 6bfeb8f2b held her on the far side (Decisions) and
set the raid 35 yd south of L.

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

On 6bfeb8f2b (30 pulls each, the last far-side build): no kill. 25N closest 13%, medians 20-22%; a
pull lost 10.8 to Frost Aura, 6.7 to her melee, 4.7 to Cleave, 0.9 to Asphyxiation. 25H closest
19%, medians 26-28%; Frost Aura 11.8 a pull, her melee 8.4, Cleave 3.9, Asphyxiation 1.7. `326 free
hide` passes every graded pull (fails 54 of 54), `328 tomb arrival` fails 23 of 47 (41 of 41),
`swap rhythm` 24 of 50 (36 of 53), `swap stacks` 27 of 52 (44), `buffet cover` 16 of 32 (39 of 54),
but `tomb pace` 12 (5) and 25N last-phase Asphyxiation 340 ticks (72; Decisions). `cold hits` fails
13 (19), five of them a last-phase free tank on its `free out`, held at the balcony edge 19-24 yd off
her as she stood 12-21 yd north of L. On the ground Cleave or Frost Breath killed about ten block
healers, most on the walk from the block back to S.

On 9aed8c1b4 (an upstream merge check, 30 25N and 27 25H pulls, run beside 90-120 raids at once): no
kill; a pull lost 8.9 to Frost Aura, 7.9 to her melee, 5.0 to Cleave at 25N, 11.6, 8.3 and 3.5 at
25H.

On 1d5de4ee3 (30 pulls each, the first held at L facing east): no kill. 25N closest 14%, medians
18-21%; a pull lost 13.5 to Frost Aura, 5.9 to her melee, 2.8 to Chilled, 2.8 to Cleave, 2.2 to
Frost Breath, 2.1 carriers to their own Backlash, 0.27 to Asphyxiation. 25H closest 15%, medians
23-24%; Frost Aura 14.6 a pull, her melee 6.9, Cleave 2.8, Frost Breath 2.7, Chilled 1.5,
Asphyxiation 0.87. `336 tomb pairs` passes 51 of 60, `338 circle` fails 11 (11 of 17 missed ports
read `sg.circle` `0`; in 6 of the 7 whose summon was traced the circle lay 12-24 yd off her, too
near rather than too far). `334 hold` failed 57 pulls only at the pull, her fly-in ending facing
east 4.7-5.7 yd off L, which the reader now allows. At the 4th blast the median air tomb stood at
22.4% (25N) and 19.1% (25H), and the release took a median 9.4/8.9 s to break them all
(Decisions). 25H Backlash splashed 8 players a pull, 114 of 239 hits from damage-dealer carriers on
the platform south and west of her.

On d8e1b007f (30 pulls each): no kill. 25N closest 7.5%, medians 16-19%; a pull lost 10.7 to Frost
Aura, 6.4 to her melee, 4.0 to Cleave, 3.1 to Frost Breath, 3.1 to Chilled, 1.5 to Backlash (2.1).
25H closest 14%, medians 19-22%; Frost Aura 13.4 a pull, her melee 7.3, Cleave 3.0, Frost Breath 2.4,
Chilled 1.4, Frost Bomb 1.2 (0.23), Blistering Cold 1.1 (0.47). Asphyxiation fell to 0.17 a pull at
25H (0.87) and 0.13 at 25N (0.27); ground area spells hit the tombs (1215 25H casts, 2069 25N) and
`356 break` passes 22 of 30 25H (median 1.5 s) and 6 of 30 25N, but air tombs broke before the 4th
blast in 29 of 30 25H pulls (Decisions). `355 rim` passes 30 of 30; one breath hit both tanks, yet
`357 swap` fails 55 of 60, about one hand-over a pull not right after a breath.

On 4c6e27d26 (30 pulls each, the tomb model): no kill. 25N closest 5.4%, medians 17-19%; a pull lost
12.5 to Frost Aura, 7.2 to her melee, 3.2 to Frost Breath, 2.9 to Cleave, 2.2 to Chilled, 1.4 to
Backlash. 25H closest 17%, medians 20-21%; Frost Aura 15.4 a pull, her melee 6.9, Cleave 2.8,
Chilled 1.8, Frost Breath 1.8, Frost Bomb 0.03 (1.2). No air tomb broke before the 4th blast at 25H,
one at 25N (19.7 s early at 65% spare, not the model's), but tombs stood at a median 14% (25H) and
16% (25N) at it, and the release broke them in a median 2.4/3.2 s a pull; Asphyxiation ticks in air
tombs rose to 36/57 a pull (21/40). Of tombs over 13% at the blast, 183 of 212 (25H) and 323 of 362
(25N) were open 2 s before it: the raid dealt 95%/91% of the tomb damage the hold needed, DPS bots
hiding 67-76% of it, melee with no target 6.8%/3.5% (their hide tomb shut), and tombs with more
healers hiding behind them stood highest.

**Open**, ranked by pulls missed on 4c6e27d26 (60 pulls):

1. The last phase (Known gaps): `buffet peak` 58, `357 swap` 55, `buffet cover` 51, `healer hide`
   43, `swap stacks` 26, `last covers` 24, `swap rhythm` 23, `328 tomb arrival` 18.
2. Air tombs (Known gaps): `asphyxiation` 56, `359 hold` 47, `356 break` 43.
3. Her Cleave and Frost Breath on non-tank bots (Known gaps): `front hits` 24; `131 tail smash` 26.
4. `245 tomb spots` 22, `backlash` 14 (13 at 25H), `cold hits` 12.

**Next pulls should show:** `366 cold runs` and `367 leap` passing, `368 places` on every heroic
carrier with 25H `backlash` on non-carriers no wider than 4c6e27d26's 13 pulls, fewer `cold hits`
(12); no air tomb broken before the 4th blast (`359 hold`), the tombs at it nearer 11-13% at 25
(14% 25H, 16% 25N on 4c6e27d26), the release under 2 s (`356 break`) and fewer Asphyxiation ticks
in air tombs (36/57 a pull).

## What a trace answers

| Key | Shape | Says |
|---|---|---|
| `sg.phase` | per bot | `ground`, `air`, `last` |
| `sg.tank` | traced map, tank bot | `1` holder, `2` free, `0` off |
| `sg.breath`, `sg.bombs` | traced value | her breaths; an air phase's markers, `0` at takeoff |
| `sg.tombhold` | traced value | `1` while air tombs are held |
| `sg.tombmodel` | note per held air tomb (`g`), on a change and every 0.5 s | `open`, `closed`, `cut` or `danger`, then `hp`, `due`, `book`, `drain` (a second), `spare` in ‰ of its max health and `left` ms to the horizon (Duties) |
| `sg.brake` | traced set | `1` braked, `0` free |
| `sg.beacon` | traced map, beaconed bot | air spot 1-6 (pairs 1-2, 3-4, 5-6), `7` A, `8` B, `0` once it ends |
| `sg.swap` | per tank bot | `walk`, `taunt`, `missed`, `none` |
| `sg.cover` | per healer bot | the external it owes the holder, `none` |
| `sg.stand` | per bot | `T`, `M`, `F` (the free tank between swaps), `S`, `stage`, `wait` (a beacon's splash, or heroic a Backlash on a stage or Instability walk), `hold` (the holder waits for her chase), `heal` (a healer stopped for a tank under 50%), `tail` (its walk would cross her next Tail Smash), `dodge` (it steps out of that Tail Smash), `none` |
| `sg.cold` | per bot | `tout`, `free out` (a free tank over 4.5 yd off her), `unchained N`, `circle` (a warlock's Demonic Circle), `heal range`, `step` (melee), `own` (ranged), `escape N` (tanks), `beacon` (a last-phase beacon's own spot), `none` |
| `sg.leap` | per bot | the spell id of a gripped hunter's Disengage or mage's Blink |
| `sg.unchained` | per bot | `carrier` or `spot N` (carrier slot 1-6, Layout), either with ` wait` (its Instability walk would splash) and ` hold`; `none` |
| `sg.chilled` | per bot | `stop`, `none` |
| `sg.splash` | per bot | `dodge`, `blocked`, `none` |
| `sg.hide` | per bot | `bomb <tomb>` (guid counter; with ` wait` while it casts on before the walk), `buffet <tomb>`, `wait` (the last phase's free tank off a beacon, for its tomb), `none` |
| `sg.tombcover` | traced set, tomb (builds up to 1d5de4ee3) | `1` while a last-phase tomb covers a stacked Buffet hider (10 points over its floor), `0` once lifted |
| `sg.target` | per bot | `skull`, `boss`, `break`, `tomb`, `hide`, `held`, `tombed`, `opener`, `air`, `flying`, `brake`, `chilled`, `flank` (the free tank between swaps), `none`; air picks `hide`, `near`, `tomb`, `lead`, `release`, and ground `break`, `tomb`, `melee` and `wear`, with the tomb |
| `sg.aoe` | per bot | the spell id of a tomb AoE cast, written only when it changes |
| `sg.defensive`, `sg.humancall` | per tank | the button, `covered` (one running covers the hit), `none` (none ready), `idle`; the call to a human tank |
| `sg.raidcover` | traced map, cover bot | `1` Aura Mastery, `2` Divine Sacrifice, `4` Divine Hymn dealt for the next hit, `0` as it lands |
| `sg.spare` | traced value | spare Aura Mastery deals, `0` until one |
| `sg.circle` | per warlock bot | `1` while its Demonic Circle lies 28.5-36 yd off her latched spot, else `0` |
| `sg.gripstop` | traced value | `1` on the ground from 6.5 s before her earliest Icy Grip until the Cold ends; heroic carriers hold |
| `sg.boost` | per bot | `cold`, `beacon`, `bomb` while that walk would arrive late, `none` |
| `sg.healer` | traced map, healer bot | `1` tanks, `2` raid |

Change-only per bot. Blistering Cold has no hazard circle: her 5 s `cast` row times it. Every
roster and pet hit on an Ice Tomb is a `dmg` row from the first air phase on.

`tools/botobs/bosses/sindragosa.py`: `--phases`, `--tanks` (with swaps and covers), `--stands` (with
each of her walks the move gate held behind another of hers: refusals, time held),
`--cold` (per cast, the runs and whom it hit), `--unchained` (per window, the rules, peak
Instability, Backlash on non-carriers, by where the carrier whose Instability dropped stood: in the
air (on a bot walking to the stage split out), walking to a place re-picked within 6 s, at its
place, without one),
`--chilled`, `--hits` (each Tail Smash, Cleave and Frost Breath hit on a non-tank bot: phase, bearing
off her facing, range to her and to the Tail Smash point, its walk notes then and 3 s before),
`--tail` (each Tail Smash: phase, her spot, her turn from 2 s before the cast to the hit, her
holder's nearest range then, a holder change within 4 s, hits on bots; split by a holder within 5 yd),
`--air` (per air phase, beacon spots, dodges, hides per bomb, tomb hold, each tomb's
snapshot health as the hold ends, how long after the release each tomb standing at it went (its
prisoner's release within 3 yd, else its last snapshot), each prisoner's stay, Asphyxiation ticks,
its tomb with its health at the 4th marker and its death, each Frost Bomb death with its `sg.stand`
as the marker dropped, `in tomb`, or how long before the blast its tomb freed it; at the landing,
prisoners left and when each got out, melee tombs, melee DPS on them), `--model` (per air phase with
a 4th blast, each air tomb's snapshot health at it or how long before it broke with its last state
and spare, the health `sg.tombmodel` projected for it 10, 5 and 2 s before, its time per state, and
the logged hits on it from 10 s before by spell, those while shut apart; per phase the median error
of the 2 s projection on tombs then shut), `--last` (beacon spots, tombs by spot and how long each
stood and was covered, holds with the holder's peak Buffet stacks, swaps with both tanks' stacks and
the outgoing one's reset, the free tank's hides from each landing: begun, at the tomb, reset;
hides, peaks), `--targets`,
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
| 293 free flank | a free tank bot (`sg.tank` `2`) on the ground casts nothing on her but Icy Grip's forced jump 70122, and ≤ 10% of its samples within 25 yd of her lie within 30° of her facing (her breath); not graded in a ground phase's first 10 s nor for 16 s from an Icy Grip |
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
| 368 places | heroic: every bot carrier's `sg.unchained` `spot N` is a slot 1-6 (Layout); the value counts those on the other role's |
| unchained grip | heroic: no bot holds Instability as an Icy Grip lands before the last phase |
| air covers | every air tomb set (Ice Tomb 70157 landing) has Aura Mastery or Divine Sacrifice cast from 3 s before to 0.5 s after |
| last covers | the same window: tomb 1 AM or DS and Hymn, tomb 2 Hymn, last-phase Colds 1 and 2 AM or DS |
| cover deals | every `sg.raidcover` deal cast by its bot before it closes |
| heroism | the first lust within 15 s of the last phase |
| 299 cooldowns | before the last phase a DPS bot casts an untriggered burst cooldown (`burstCooldownNames` but lust and Shadowfiend) only while its `sg.target` names an air tomb, and some do once an air phase came |
| 359 hold | in each air phase whose 4th marker `sg.bombs` counted, no air tomb first sampled before that bomb lands goes before it (its prisoner's release within 3 yd, else its last snapshot, 0.5 s slack), and each stands at floor + 10% or less (20% at 25, 25% at 10) as it lands; the value gives the median health then |
| 356 break | every air tomb standing as its phase's `sg.tombhold` ends goes within 4 s (`--air` release); the value gives the median and worst |
| 356 aoe | in each air phase with two air tombs or more, a mage, warlock, hunter or druid ranged bot or a death knight melee bot casts Blizzard, Rain of Fire, Hurricane, Volley, Flamestrike or Death and Decay, untriggered, by 4 s after the phase ends |
| tomb pace | each last-phase tomb ≤ floor + 10% when the next lands (floor + 20% while `sg.tombcover` holds it), read from its snapshots; one already gone is counted, not failed |
| 248 melee wear | no last-phase `sg.target` `chilled` span of 1 s or more on a melee DPS bot starts while the newest last-phase tomb, sampled in the last 1.5 s, stands over floor + 10%; the value counts `wear` picks too |
| asphyxiation | ≤ 3 Asphyxiation ticks per player per tomb; the first comes about as the 4th bomb lands |
| 300 prisoner heals | each asphyxiating prisoner a healer bot, untombed, stood within 2 yd of from its first tick to 1 s before its last gets a healer bot cast, not a proc, from 1 s before its first tick; n/a with none in reach |
| tomb victim | none of her melee lands on a tombed player while an untombed tank bot lives |
| 356 melee tombs | at each landing with an air tomb 40° or more off her line to her tank (`sg.tank` `1`, else her snapshot facing) and over 10 yd from it 2 s after touchdown, and a melee DPS bot alive, one notes `sg.target` `melee` within 5 s |
| 245 tomb spots | each tomb first sampled in the last phase lies 25-30 yd from her, at x above hers (the raid's side) |
| healer hide | each healer buffet hide starts at ≤ 2 stacks |
| 245 B healers | a raid healer bot (`sg.healer` `2`) notes `buffet` on a spot B tomb (bearing from her nearer 35° than 320°) where one landed |
| 326 free hide | each last-phase tomb landing on a free tank bot off its `sg.swap` walk or taunt, alive, without Ice Tomb or Frost Beacon, not hiding and at 1+ Buffet stacks meets its `buffet` on that tomb from 1 s before to 2 s after |
| 328 tomb arrival | each such hide begun within 2 s of the landing has a snapshot within 5 yd of the tomb by 5 s after it; the value gives the median and worst delay |
| buffet cover | no last-phase tomb dies while a bot's `buffet` on it runs and the bot still holds stacks; not graded where its prisoner (the Ice Tomb aura nearest the landing, within 3 s) asphyxiated or died first, or it stood to the pull's end |
| buffet peak, swap stacks | non-tank last-phase peak ≤ 4; no last-phase holder carries over 5 while another tank lives |
| swap rhythm | every last-phase hand-over between two living tanks (`sg.tank` `1` moving within 1 s) starts a hold of ≤ 31 s, cut at the pull's end or the outgoing tank's death; outgoing ≤ 5 stacks, incoming ≤ 2 |
| 357 swap | each such hand-over comes after a last-phase Frost Breath's cast ends, within 6 s, and no last-phase breath's `dmg` rows hit two tanks |
| 246 breath buttons | each last-phase breath whose `dmg` rows hit a tank at 3+ stacks (her cast row names no target) meets that tank's own button from 8 s before, or from 5 stacks an external, or `sg.defensive` notes one running (`covered`); not graded where the ladder noted `none`, offered no button and, from 5 stacks, no healer bot had an external ready |
| last beacons | every last-phase beacon on a bot gets `sg.beacon` 7 or 8, the first 7, each later one the other spot from the one before |
| 334 hold | every snapshot of her 5-15 s after the pull and after each landing lies within 3 yd of L (6 yd after the pull, where her fly-in ends 4.7-5.7 yd east of it), facing within 45° of east |
| balcony floor | no bot death below z 150; the value counts each fallen bot's last `move` walk |
| air damage | her snapshot health drops in every air phase (`dmg` rows carry only damage to players) |
| air tombs | air-phase Ice Tombs no more than Frost Beacons; a pair partner takes its partner's hit but no second tomb |
| 336 tomb pairs | each air phase's tombs, first sampled, group into pairs within 5 yd, at most one alone, every group 10 yd or more from the others |
| 338 circle | every warlock bot notes `sg.circle` `1` as the pull starts, and each free grip (an Icy Grip jump 70122 from 3 s before a Cold's cast to its landing, on a bot not on an `unchained` or `beacon` run nor holding Unchained Magic or Instability from the jump to the landing) of a warlock meets its Demonic Circle: Teleport 48020 before the Cold lands; n/a with no warlock bot |
| 366 cold runs | each free grip of a melee DPS bot notes `step` and stands 25-30 yd from her as the Cold lands, of a ranged one `own` and over 25 yd; `circle` runs not graded |
| 367 leap | each free grip of a hunter or mage bot meets its Disengage 781 or Blink 1953 before the Cold lands; not graded where it cast that spell in the 25 or 15 s before the grip |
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
