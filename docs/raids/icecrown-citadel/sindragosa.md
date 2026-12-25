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
| Frost Breath 73061/73062/73063/73064 | last phase, same timer; 10 s debuff, no slow | swap to a Mystic Buffet-free tank a few seconds before each breath, or every 3 with cooldowns; WH: 1 tank with cooldowns and externals; video: swap every 3-5 stacks, a cooldown per breath above 5-6; animated: swap at 0-1 Buffet stacks just before each breath, a cooldown from 3 | swap as each breath's cast ends, a missed taunt back to F; buttons from 3 Buffet stacks; a healer external on a holder no swap relieves from 5, a warrior or druid with no button ready from 3, any under 35% health |
| Permeating Chill 70107 | on every player, refreshed by 70109 every 5 s: 20% on a melee or ranged auto attack or melee-class hit on her for Chilled to the Bone 70106, no proc cooldown, 1000 Frost per 2 s per stack, 8 s refreshed | pause attacks at 5-8 stacks; video: fewer in the last phase, reset near 35%; animated: rogues clear them with Cloak of Shadows, melee hit tombs meanwhile | non-holders stop at 6 until it drops: at 1 on the ground from 38%, at 4 in the last phase, where melee wear the newest tomb meanwhile, from the place that reaches her too; a rogue at its stop casts Cloak of Shadows when ready and keeps attacking |
| Unchained Magic 69762 | 9-14 s, then 30-35 s (12-17 s after landing); 30 s on one healer and one caster DPS (10-man), three each (25-man); every spell cast stacks Instability 69766 (5 s, refreshed), whose expiry casts Backlash 69770/71044/71045/71046, 2000 Arcane per stack, on heroic to allies within 20 yd as well | WT 2-3 stacks, WH 3-5; heroic: leave the raid, DPS to the tail side, healers to the head side; video: carriers stop casting; animated: last phase 2-3 stacks, Divine Shield or Ice Block, free in the last seconds | spells held at 3 stacks, in the last phase at 2 (heroic damage dealers at once), free under her 5%; a holy paladin's Divine Shield or mage's Ice Block once in the last phase; heroic: one of five places on the balcony (two healers share one), kept into the air until Instability drops, spells held while anyone else is within 21.5 yd and in the air |
| Icy Grip 70117, Blistering Cold 70123/71047/71048/71049 | grip at 33.5 s, 35-40 s after her landing descent starts (32-37 s after she touches down); last phase 35-40 s after it starts, then 65-70 s after each Cold. Pulls everyone within 100 yd and in sight onto her, except holders of Tank Marker 71038 (her melee hit in the last 30 s); 1 s later a 5 s cast, 30k/35k/45k/60k Frost within 25 yd | everyone runs past 25 yd; video: the tank just past it and straight back; sheet: AM or DS on the first two last-phase Colds; the user: warlocks by Demonic Circle | forced run past 29.5 yd, the holder to 27 yd along her front, a free tank to 27 yd toward her head, a warlock to its Demonic Circle by teleport, melee along their own line to 27 yd, ranged to S, healers to H, in the last phase all of these 28 yd out behind the newest tomb, a hunter or mage leaping first, other tanks to the nearest flank escape clear of beacons and tombs; raid cover; on the ground HoTs on the holder before the grip, an external and its button as the Cold lands |
| Frost Beacon 70126 (air) | 50 s, then 110 s after each takeoff while above 35%: passive, up 20 yd, to (4476, 2484, 248); 69712 then 69675 beacon 2/5/2/6 random players not Frost-Imbued or immune | WH: beacons 2 by 2 at the stair foot, each pair over 10 yd from the next, raid up the stairs; WT: 3 rows of 2 (10-man a triangle); sheet: two columns of three 10 yd apart | three pairs north of L, one nearest her and two side by side behind it (10-man one pair), everyone else staged on the balcony |
| Ice Tomb 70157 | 7 s after the beacon: 15.6-16.4k Frost and a stun on the target and everyone within 10 yd, other beacons included, then tomb 36980 (38320/38321/38322, 113k/453k/113k/453k in the DB, 652,626 in 25N and 25H traces) with ice block GO 201722 blocking sight; inside, 69700 cuts Frost damage by 99% until the prisoner gives an attack order; Asphyxiation 71665, 8% max health per s, after 22.5 s, about as the 4th bomb lands | stay 10 yd off a beacon; a pair takes 2x16k; HoTs on beacons; damage tombs to 20%, break them after the last bomb; video and sheet: Aura Mastery or Divine Sacrifice per tomb set, alternating two paladins | 12 yd beacon dodge, 11 in the last phase; HoTs and shields; raid cover; air tombs worn by a damage model (Duties) to 10% (10-man 15%) as the 4th bomb lands, none broken before it, DPS burst cooldowns and ground area spells on them, ranged casts timed to land just after it, then broken at once; an asphyxiating prisoner healed first where a healer sees it, though none enters its block |
| Frost Bomb 69846, 69845/71053/71054/71055 | from (4525.6, 2485.15, 245.1), the far station (the near one, where she casts the beacons, is 49.6 yd off), 7 s after the beacons then every 6 s, four per air phase: a 1 s cast drops marker 37186 (aura 70022) at a random point x 4350-4425, y 2450-2525, 3 yd off ice blocks; 5.5 s later 23.6-26.4k/23.6-26.4k/188.5-211.5k/188.5-211.5k Frost to everyone in its sight. She flies back 5.5 s after the 4th cast, 1 s before it lands | hide behind a tomb | 3.5 yd behind the nearest tomb on the marker's far side |
| Mystic Buffet 70128, 70127/72528/72529/72530 | last phase, from 35% (latched; reached in the air, from touchdown), no more air phases; every 6 s +10/15/20/20% magic damage taken per stack, 8 s, to everyone in sight by GO models only; a player melee-attacking her within melee range is always hit | hide behind a tomb at 3 stacks, auto attack off; video: healers at once, the tank in sight; animated: healers take turns so one reaches the tank | out of her sight as each cast a tomb covers lands: ranged, healers and the free tank every one, melee at 2 stacks; the holder's healers only with him in reach and sight |
| Frost Beacon 70126 (last phase) | 7-10 s in, then 18-22 s: one random player within 80 yd who is not her victim and has no Tank Marker | WH: the tomb on the outer circle 25 yd off her, alternating sides, away from the melee; break the previous tomb once the next exists, within 20 s; video: damage the current tomb, finish it as the next lands; Divine Sacrifice and Hymn on the first two tombs; animated: just outside Blistering Cold, alternating | one spot 19 yd off her, between melee and ranged, melee sliding to where they reach both once it lands; whoever hides or is chilled, and only as many other ranged as it needs, wear the newest to its floor and break it about 4 s before the next lands; raid cover |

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
while she idles at L after a wipe. S and H are ground instead: they keep the places they have with
her at L, and only once her latched spot leaves S under 28 or over 36 yd off do they move, once, to
those round it. The last phase's S2, M2, MT, HT and far shadow follow her latch again: from the ground
places a hide is 18 yd off. A stand parks within 1 yd and walks back past 2.5. Floor
checks (`ValidateStaticFloorPoint`, 1.5 yd): the stands and the tomb spot once per latch, turned
10° toward her tail while off the floor, up to 60° and never within 23 yd of the Tail Smash point;
Tout and the melee step at 0, +15, −15, +30, −30°, the step also clear of beacons, tombs and 23 yd of
that point; escapes off the floor rank last; hides and the free tank's beacon wait where used. A
floor point over 1.5 yd off L's height (203.4) is off the floor: off the balcony the check returns
the ground far below (z about −115), and a lower step at (4437.1, 2445.2) lies at z 199.5. With no
floor spot, T (never turned), M, F, S, H, HT, the tomb spot, Tout, the step and the best escape probe
the ground from her along the stand's bearing every 0.5 yd and take the spot 2 yd short of where it
first lies over 10 yd off her height (her snapshot z reads up to 3.4 yd over the floor), her own spot
when that is within 2 yd of her. Not a navmesh raycast: a bot's raycast skips a spot with no navmesh
within 3 yd ([pitfalls](../../engine/pitfalls.md)).

| Stand | θ, r | At L | Who |
|---|---|---|---|
| T | 270, 18 | (4419.19, 2466.57) | the holder; the swapper once a last-phase breath's cast ends |
| M | 13, 17 | (4435.75, 2488.39) | melee: 103° off her facing, 23.2 yd off the Tail Smash point |
| F | 320, 14 | (4429.91, 2475.57) | the free tank but the swapper: on the melee side toward her head, 14 yd off T, out of her breath and Cleave |
| S | 0, 30 | (4449.19, 2484.57) | ranged DPS until the last phase, their Blistering Cold run and the warlocks' circles |
| H | 348.3, 29.6 | (4448.19, 2478.57) | healers until the last phase and their Cold run, 38 yd or less off Tout and out of her 25 yd |
| S2 | 12.3 off the tomb spot, 24° off her line through it on T's side, on heroic turned on by 2° up to 54° until 21.8 off the far shadow | (4445.35, 2468.60), heroic (4444.71, 2468.03) | the last phase's ranged DPS and raid healers, their Cold run and the circles: 30.5 yd off her, in her sight, 6 yd from the shadow |
| M2 | 20.5 off her, 12.2 off the tomb spot, on M's side | (4439.10, 2489.43) | the last phase's melee as a tomb lands; placed anew once she stands over 21 yd off it |
| MT | 3, 19 | (4438.16, 2485.56) | those melee, chilled ones too, while the newest tomb stands 4-8.6 yd off it (8.2 at L), she 21 or less (21.5 once there) and no beacon has 3 s or less left: 93° off her facing, 4 yd from M2; nowhere while off the floor |
| HT | 324.5, 34.4, on heroic pushed 21.8 off the far shadow | (4447.19, 2464.57), heroic (4444.92, 2464.41) | the last phase's holder healers and their Cold run: S and H never see T past its tomb |
| far shadow | 51 along her line through the tomb, 0.5 beside it on M's side, else 50 to 47 | (4466.66, 2465.93) | heroic: a last-phase healer carrier (below) |
| Tout | 270, 27 | (4419.19, 2457.57) | the holder's Blistering Cold run |
| free out | 300, 27, turned 15° then 30° toward her tail off the floor | (4432.69, 2461.19) | a free tank's Blistering Cold run from over 4.5 yd off her, toward her head |
| step | her bearing to the bot (to M within 4.5 yd of her), 27 or the bot's own range if farther | (4445.50, 2490.64) on M's line | melee DPS's run |
| S, H or HT under 26 yd off her | her bearing to it, 30, turned 15° at a time up to 60° each way to one on the floor, 12 yd clear of beacons and 8 of tombs, else 27 at 75-120°, the nearest, one 23 yd off the Tail Smash point first | | the run of those on it, and of a carrier whose place lies as near her |
| escape | nearest of 0, 30; 20, 30; 40, 31 | S; (4447.38, 2494.83); (4442.94, 2504.50) | any other tank's run, one 12 yd clear of beacons and 8 yd of tombs first |
| last-phase tomb spot | 338, 19 | (4436.81, 2477.45) | every last-phase beacon: 12.2 yd off M2, 12.3 off S2, 15.4 or more off HT, 20.7 off T, but 7 off F and 8.2 off MT |
| melee hide | the tomb's bearing from her +3°, 4 yd past it | (4440.94, 2477.08) | melee behind the newest last-phase tomb |
| ranged hide | the first yard hidden from her on the way from S2 to 9 yd straight behind the tomb, and one more; heroic: that end a yard nearer at a time, 5 at least, until 21 off the far shadow | (4445.15, 2474.08) at the farthest; with her at (4419.19, 2478.31) (4443.30, 2468.57) | ranged DPS, raid healers |
| Cold's shadow | +3°, 9 past it | (4445.66, 2475.45) | the last-phase Cold's `tomb` run |
| holder healer hide | −3°, 9 past it, heroic drawn in like the ranged hide | (4444.57, 2472.74); with her at (4419.19, 2478.31) (4442.75, 2467.32) | the holder's healers, T and Tout in sight |

A tomb hides its hide from her: with ice block GO 201722 placed 27-28 yd off her (display 9244,
scale 1.5, four rotations), every spot 2-5 yd behind it within 1.5 yd of her line through it is out
of her sight, 2.5 yd off that line depends on the rotation, and 3 yd off sees her. The result is the
same whether her sight ray starts at her full combat reach or 70% of it. The hides above, off a
tomb at 336°, are out of it for six rotations and eyes 0-12 yd up. The shadow widens behind it: with
the tomb at 20 yd about 4 yd across at 28-33 yd from her, 10 at 45-51, so the far shadow is hidden
in all four rotations, while 4 yd beside the line at S2's range one or two hide a point.

**Heroic carrier places**, z 203.38: six slots on five balcony places, with her at L: healers 1 and
3 share (4444.19, 2454.57), the only place within 38 yd of T (27.7); 2 (4472.94, 2484.57) near the
tip, 37 yd off M; damage dealers 4 (4442.94, 2509.57), 5 (4464.69, 2464.07), 6 (4464.19, 2504.57),
34.5-50 yd off her; 21.8-22.6 yd apart, 21.5 yd or more off T, M, S, H and F, 24 off the Tail Smash
point, 4 19 yd off the melee step. A place under 21.25 yd off a spot the raid uses gives way, up to
5 yd and on the floor, else keeps its spot, fouled: on the ground off T, M, F, S and H as they
drift, in the last phase off its own stands, HT, the tomb spot, the hides and the far shadow, in the
air off the stage alone (2 at (4474.50, 2484.57)). In the last phase, where the old 1 and 3 lie
inside the holder healers' hide, 1 is healers' alone at 286°/41 from her latched spot, else 286°/39,
then 284°/40, the first on the floor (probed from T) and 21.5 yd off all those spots: at L (4430.49,
2445.16), 24.2 yd off T, 31 off that hide, 27 off S2, 16° off her breath line, 16-17 off Tout and
`free out` (Cold runs only); the far shadow stands in for 2, 3 is healers' alone at 2's old place,
in her sight, at L (4473.52, 2486.30), and 5 joins 6, there (4463.74, 2505.45), both turned off 3
too; 4 gives way to M2, at L (4443.13, 2510.55). From 2's stand-in (48 yd off T) and 3 (58) healers
reach only the raid (M2 35 yd off 3, S2 34, 36 with her 6 yd east). Where no floor lies in the far
shadow (with her about 13 yd east of L), 2 stands again, in her sight, for one healer, 3 is shut and
5 keeps its own place. Each role takes its own slots first, in that order (a damage dealer's over 50
yd off her last, on the ground fouled ones after all others), so a third healer joins the first,
then the other role's; in the last phase a damage dealer without Instability takes none and stays with
the ranged until she is under 7%, then takes one to cast freely there under 5%. As a carrier's
Instability starts it picks once, whatever slot it held: a slot or where it stands (`park`),
whichever leaves the fewest members (a placed one counted at its place) within 21.25 yd of where it
will be as Instability drops, a raid spot there counting as one more; its role's slots before the
other's on the ground, then the nearest, staying put unless one lies within 2 yd. Once steady it keeps
that slot while free and, on the ground, its role's and not fouled, else takes one anew. In an air
phase it holds a place only while Instability lasts.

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
  unbeaconed, at Mystic Buffet ≤ 2 and with its taunt ready walks to T and taunts once within 5 yd
  of it (`sg.swap`), so she doesn't turn; the roles flip on the next duty pass, the outgoing tank to
  F or its Buffet hide. A free tank at 2 stacks sheds them first, elected once clean, while the
  holder has ≤ 4 and, with nobody beaconed, a tomb stands, or the next lands within 2 s. One under
  75% health while the holder has more waits for its healers, up to 8 s after the breath (`hurt`).
  Still not her victim 1 s after its taunt, the swapper missed: it goes back to F as a free tank and
  isn't retried before the next breath. `sg.breath` counts her casts of either breath.
- **Holder cover** (`sg.cover`): a holder without one gets the nearest healer bot's Pain
  Suppression, Guardian Spirit or Hand of Sacrifice (from 50% of the paladin's own health) in that
  spell's range (Hand of Sacrifice's 30 yd misses T from H) and sight, unchained-held healers
  skipped; every such external lasts 8 s or more, and in the last phase a live multiplier zeroes the
  class actions that would put a second one on it, or Guardian Spirit on anyone else. Due in the
  last phase on a holder under 35% health, held carriers allowed: a healer not held first, then one
  not mid-cast, a priest, the nearest; on the ground from 1.5 s before a Blistering Cold lands until
  4 s after, and 8 s from her first landing; in the last phase from 18 s after a breath or through
  one, while no swap relieves it (none elected, or it missed) and it carries 5 Buffet stacks or
  more, 3 for a warrior or druid with no button of its own ready or running.
- **Brake** (`sg.brake`): air phases too (her threat carries into the landing), non-holders but healers
  and a swapper past its taunt, at 90% of the holder's threat until 80%. Nothing of theirs lands on her,
  nor area damage within 30 yd of her. A rogue's Tricks of the Trade goes to a tank alone in the
  pull's first 15 s.
- **Blistering Cold** (`sg.cold`): while she casts it, bots within 29.5 yd run, forced, the cast
  interrupted, to the first that fits; those farther out, as behind a tomb out of Icy Grip's sight,
  hold still:
  - `beacon`: a last-phase beaconed bot's own spot, if over 26 yd off her;
  - `tout`: the holder;
  - `free out`: a free tank over 4.5 yd off her (Icy Grip skips it under her Tank Marker, and its own
    stand action can cut the grip's jump short; to the escapes it crossed her front and stood 20 yd
    out as the Cold landed);
  - `unchained N`: a heroic carrier's place (`park` where it stands), turned off it like `own` where
    that lies under 26 yd off her, unless `tomb` fits and it holds no Instability;
  - `circle`: a warlock without Unchained Magic, its teleport ready, to its usable Demonic Circle
    (below) over 26 yd off her, within 40 yd of it, 12 yd clear of beacons and 8 of tombs, unless
    it hides behind the tomb already;
  - `tomb`: in the last phase with a tomb up, a non-tank's hide 8 yd behind the newest (Layout), over
    26 yd off her and 12 off beacons; not with heroic Instability, and the holder's healers only
    when hiding there or stacked with Mystic Buffet;
  - `heal`, `holder side`: healers to H (S2), the last phase's holder healers to HT; `own`: ranged
    DPS to S (S2);
  - `step`: melee DPS, turned 15° then 30° each way, 12 yd clear of beacons, 8 of tombs and 23 yd off
    the Tail Smash point;
  - `escape N`: any other tank, the nearest 12 yd clear of every beaconed member and spot and 8 yd of
    every tomb, else the nearest.

  A non-tank's spot she drifts to within 25.5 yd of is picked again.

  A hunter or mage bot on its Cold run within 29.5 yd of her, not falling (the grip's jump) nor
  carrying Unchained Magic (the cast stacks Instability), its Disengage or Blink off its own and the
  global cooldown and its spot farther than the leap (15.5 or 20 yd) ends its walk, faces it (a
  hunter away from it) and leaps where the landing is on the floor, 12 yd clear of beacons, 8 of
  tombs and 23 yd off the Tail Smash point, on a `tomb` run turned up to 30° each way to pass and
  land 5 yd clear of the block; it walks the rest, and all of it once the cast failed (`sg.leap`,
  `ACTION_EMERGENCY` + 6.4).
- **Demonic Circle** (`sg.circle`): a warlock bot's circle is usable within 3 yd of its stand, S or
  S2. Without one, a warlock parked there, 28-36 yd off her latched spot, untombed, unbeaconed and
  without Unchained Magic or Instability summons it, her fly-in included, so it stands before the
  pull and is renewed once it expires (6 min) or the stand moves. On a `circle` run, once she is in
  combat and the warlock within 29.5 yd of her, it cuts its cast and teleports; the walk to the
  circle stays as the fallback.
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
- **Unchained Magic** (`sg.unchained`): a carrier at 3 Instability holds every spell, heals
  included, until Instability drops; in the last phase healers at 4 and others at 2, heroic damage
  dealers from the start, none under her 5%. Heroic's last phase sends its healer carriers out with
  8 s of Unchained Magic left, no Instability and no beacon, the least stacked with Mystic Buffet
  first, each to a free place: under 3 stacks place 1 for the holder, then the far shadow (`spot
  far`), then 3; at 3 the far shadow alone. Only when none is free do they share the far shadow,
  where no stack sends them off (while no tomb stands they take her casts there). Those sharing a place
  move to free ones on the same terms until each is alone. With another carrier within 20.5 yd a
  healer carrier holds at 2 Instability, not 4; one that already has them as the other comes near
  stops at once, its cast cut, until Instability drops, and holds at 4 again once the other is gone.
  At 3 stacks, a tomb up and nobody beaconed, one on place 1 or 3, or any in a far shadow that tomb
  leaves in her sight, stops, lets Instability run out and gives its place up. It also holds there
  within 5 s of the next landing at 3 stacks, on any when beaconed and from 5.5 s before her
  earliest last-phase Icy Grip (36 s in, 60 s after a last-phase Cold, never after a ground one that
  ends in it) for 18.5 s, when no carrier goes out either; it doesn't wait there for the next cast
  (`stay`). Once in the last phase, a holy paladin carrier casts Divine Shield and a mage carrier
  Ice Block, cancelled as soon as it lands, not while beaconed, tombed or under her Blistering Cold
  cast, nor under Forbearance or Hypothermia. Heroic: carriers walk to their place while they carry
  Unchained Magic or Instability, cutting a cast (one finished on the way stacks Instability); one
  holding Instability with nobody within 21.5 yd waits where it stands, its casts held and cut,
  while its straight walk passes within 21.5 yd of a non-carrier (`sg.unchained` ` wait`); once
  waiting, someone walking within 21.5 yd lets it go only on a walk that comes no nearer them.
  Outside air phases a carrier whose Unchained Magic ran out keeps its place while the next cast is
  due, 29-42 s after the last (`stay N`), so one picked again never walks. One may let Instability
  run out beside the way to HT, so the holder's healers wait (`sg.stand` `wait`) while their walk
  there would pass within 21.5 yd of it. Carriers hold while any living non-carrier is within 21.5
  yd (20.5 at a last-phase heal place, 20.1 in the far shadow), through air phases, on the ground
  from 6.5 s before her earliest Icy Grip (33.5 s after the pull, 32 s after she touches down) until
  the Cold's cast ends (`sg.gripstop`), and there from 37% of her health, so Instability is gone as
  the last phase starts. A carrier's cast in progress as one of these or heroic's last phase holds
  it, or normal's last-phase cap, is cut (`RequestSpellInterrupt` from the duty pass, in the last
  phase every 50 ms: a bot mid-cast runs no tick), a healer's on a last-phase heal place as it holds,
  so a cast begun before Unchained Magic landed stacks no Instability.
- **Chilled to the Bone** (`sg.chilled`): a non-holder at 6 stacks drops her, auto attack and auto
  shot until the aura is gone; at 1 on the ground from 38%, so none is left at 35%, and at 4 in the
  last phase. A rogue at its stop or one over it casts Cloak of Shadows when ready and keeps
  attacking.
- **Air phase**: at takeoff all but beacons and heroic carriers kept on their place walk to the
  stage; beacons (70126, `sg.beacon` 1-6) walk to their spot, forced, the cast interrupted. A
  non-beacon within 12 yd of a beaconed player or its spot moves to 13.5 yd (`sg.splash`): to its
  next destination when that and the straight walk there are clear, else a hazard sweep, its ground
  within 10 yd of the bot's height, else (beside an ice block the sweep finds nothing) 14.5 yd out
  from the nearest beacon, turned up to 120° each way, retried after 1 s; on the ground, from 7 s
  before a Tail Smash is due to 6 s past, neither within 23 yd of its point unless the sweep finds
  nothing else. A stand whose straight walk passes within 12 yd of one (the pairs sit between her
  and the stage) waits, its walk stopped (`sg.stand` `wait`), except a stage walk that finds a
  detour: a point 12-30 yd east or west of the stage, every 3 yd, 12 yd clear of each beaconed
  player and spot, as are the bot's straight line there and its navmesh path (a normal path ending
  within 1.5 yd of the point), shortest walk via it first. A floor raycast from the bot instead
  failed every detour for healers on S's far nodes, across the lower step. Heroic, a stage walk
  passing within 21.5 yd of another member holding Instability (a carrier kept on its place) waits
  too. Healers put Renew, Power Word: Shield, Rejuvenation or Riptide on beaconed members. Once
  tombs exist, the live marker that goes off first sends every bot 3.5 yd behind a tomb on its far
  side (a hide spot), among tombs 3 yd or more off the marker. Of the hides it reaches at run speed
  1 s before the blast it takes the most spare per tank or DPS bot (healers deal it nothing) already
  latched there plus one, the nearest on a tie, but keeps its last hide's tomb while that scores 75%
  of the best; none reached, the nearest. Latched per marker (`sg.hide` `bomb`); between bombs bots
  hold at their last hide. A ranged non-tank bot not yet walking there, over 1 yd off its hide,
  whose marker leaves more than its run plus 2 s holds where it stands, casting (`bomb <tomb>
  wait`). Tombs stay held (`sg.tombhold`) until `sg.bombs` counted four and none is live, or she
  left both stations with none live.
- **Tomb AoE** (`sg.aoe`, the spell id; `ACTION_RAID` + 2.5): with two or more air tombs alive, a
  raid DPS bot, ranged or a death knight, untombed, standing, not casting, neither unchained-held
  nor hiding from Mystic Buffet, casts its first ready Blizzard, Rain of Fire, Hurricane, Volley,
  Flamestrike or Death and Decay at the tombs' centroid, moved toward the bot in up to four 2 yd steps
  until the point lies 3 yd or more off every tomb (one inside an ice block fails the core's sight
  check), its radius plus 6 yd reaches two tombs, it splashes no last-phase held tomb at its wear
  line, the tomb model fits it (below), it spares her for a restrained bot, and it is in sight and
  castable.
- **Last phase**: every beacon walks to the one tomb spot (`sg.beacon` 7); the others keep off
  where it will freeze, the spot or as far along its walk as its time, speed and Nitro Boosts take
  it, never off where it is now. A dodge there starts and clears at 11 yd, the splash's 10 plus one,
  so every last-phase stand and wait keeps 12 yd or more: the dodge's 11 plus the yard a bot may park
  short; MT alone lies inside, left 3 s before the landing. No Killing Spree while anyone is
  beaconed: it jumps the rogue onto a tomb within its 10 yd for 2 s. A walk to a stand, a
  carrier's place or the free tank's beacon wait that would end in the splash, or cross it and not
  be out 0.5 s before the landing, waits where it is (`sg.stand` `wait`), as does a Buffet hide's
  for the crossing alone; a dodge may cross on the same terms. The holder's healers, those dealt
  `sg.healer` `1` once this phase and an only healer, keep HT and their own hide to its end. Two
  tombs may share the spot: each gets the prisoner nearest it, the older tomb the longer tombed.
- **Mystic Buffet hides** (`sg.hide` `buffet`): each cast of hers is timed 6.0 s after the last,
  read off the time left on the stacks of anyone it hit, else counted on (`sg.tick`). It is covered
  while the newest tomb will still stand: until 3.5 s before the next landing (the beacon's time
  left, else 21 s after the last tomb), or, in danger or under a player's skull, while its health
  lasts. Ranged DPS, healers, the free tank and chilled bots are behind the tomb 0.5 s before every
  covered cast, stacked or not; other melee only at 2 stacks, or at 1 when the cast after has no
  tomb or behind the tomb they dodged a Cold at. Auto attack off unless on a tomb, they step out as
  it has hit, but stay for the next one when hit anyway, chilled, a holder's healer, or with under
  1.5 s left outside after both walks. No spell is started that would run past the step (`icc
  sindragosa tick`), the one to a tomb about to land included, and from 3 stacks a running one is
  cut for it, heal channels aside. The hide is the role's (Layout) where on the floor
  and out of her sight, for the holder's healers also in 38 yd and sight of him, else straight
  behind the tomb at that range, else, and for tanks, 4 yd behind it (a hide spot). Ranged and
  healer bots already out of her sight, 26 yd or more off her, within 16.5 of the tomb and over 20.5
  off the far shadow, stay where they are. From 3 s before the next tomb lands a hide in its splash
  is given up. While a member is beaconed, a stacked free tank not hiding waits 13 yd off the spot
  of the beacon with the most time left, straight behind it from her, else turned up to 120° in 20°
  steps, nearer side first, on the floor, 23 yd off the Tail Smash point, 21.5 off the far shadow
  and 12 off every beacon's spot (`sg.hide` `wait`), until 1.5 s past the last beacon. The holder
  and swapper never hide, a heroic carrier only without Instability and off its heal place.
- **Hide spots** step 1 yd toward the tomb, twice at most, while off the floor and never under 2.5 yd
  from its centre, outside the ice block (358), checked by a navmesh raycast from the tomb: one from
  the bot fails along the floor's edge, so ranged and healers at S skipped hides that melee took.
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
- **Heal split** (`sg.healer`): in combat, healer bots alive, untombed and not unchained-held rank
  holy paladin, discipline priest, druid, shaman, holy priest; the last two in five, rounded, at
  least one from two healers, heal the raid (`2`), the rest the tanks (`1`), a lone one too,
  re-split each duty pass. A heroic last-phase carrier on a heal place stays out of that split, so
  its turns to cast move nobody: on place 1 it heals the tanks, elsewhere the raid. While the
  last-phase holder is under 60%, in reach and sight, its healers heal only it: a live multiplier
  zeroes party heals, cures, party buffs and protective spells on anyone else, and beacons wait.
  Else each heals the lowest of its side in reach and sight, tanks under `AlmostFullHealth`, the
  rest under `MediumHealth`, but first and under `AlmostFullHealth` a beaconed non-tank, so it lives
  through its Ice Tomb hit, and a prisoner of its side once Asphyxiation has removed 69700 (in sight
  only from within about 2 yd of its tomb's centre, inside the ice block, which no bot enters); with
  its throughput heals, above the generic medium heals and below the critical. A healer bot walking
  to its stand, neither unchained-held nor beaconed, stops while a tank in 38 yd and sight is under
  50% (`sg.stand` `heal`) and heals the lowest such tank, whatever its side; one already at its
  stand keeps its side, and every other walk still goes first.
- **Beacon of Light** (`ACTION_RAID` + 4.75, the class beacon nodes held while live): each holy
  paladin bot keeps its own on the holder, two on the same tank, within 60 yd and sight; it moves as
  the holder changes by swap or death and is cast again only when missing or under 5 s left. In the
  air, where she hits nobody, it stays on the living tank that has it and moves at touchdown. Tombed
  or unchained-held a paladin casts none; one on the tank side first heals a holder under 60% in reach.
  While it sits on the hurt holder, a paladin on the tank side heals the lowest other hurt member
  whose heal it copies instead of him.
- **Healing ahead of her hits** (`Jobs/SindragosaPredict.cpp`, over the shared
  [predictive tank healing](../README.md#predictive-tank-healing-raidpredictivehealingh)), on the
  ground and in the last phase, for untombed tanks: her swings, those after the next at 60%, and the
  Frost Breath she is casting on each tank in its cone, 75° on 10N (`sg.breathhit`).
  - Ahead (`sg.ahead`, `ACTION_RAID` + 4.5): one healer, in the last phase only: the first paladin,
    shaman, druid, then priest dealt the tanks, untombed, standing, unbeaconed, free of Unchained
    Magic and its hold, the holder in reach and sight. With none, nobody. He stops as one of these
    ends, while his Beacon of Light is due, and before a cast that would run past his Buffet step.
    With it on the holder he heals the same other member instead; a non-tank under critical health
    gets one such heal while the holder is at 60% or more.
  - Spikes (`sg.spike`, + 6.5): every healer bot neither tombed nor unchained-held, instants only on
    its stand walk, none on another walk, whose row takes every tick.
  - Every walk but the stand walk, the holder cover, tank buttons and the taunt go before both, beacon
    heals before the heal ahead.
- **Hand of Freedom**: the nearest paladin within 30 yd with it ready, one per tank, on each tank
  carrying Frost Breath in the first 6 s of an air phase and on the holder at 3 breath stacks.
- **Tank buttons** (`sg.defensive`, `sg.humancall`): the holder on each breath cast at 3 Buffet stacks
  in the last phase or under 50%, any tank under 40%, magic buttons such as Anti-Magic Shell counting
  since the breath is frost; on the ground the holder from 1.5 s before a Blistering Cold lands until
  4 s after, as her swings resume, physical buttons only; class buttons held to 25%; a human tank is
  called on the same windows.
- **Hooks**: lust only in the last phase; a DPS bot's burst cooldowns on her only in the last phase,
  before it only on an air tomb unheld or over 15% spare (below), never on a last-phase tomb (Ice
  Tomb 36980 is in the base gate's `personalBurstAdds`); no Army of the Dead, Summon Gargoyle,
  Mirror Image, Force of Nature or Fire Elemental Totem while a bot targets a held tomb, whose floor
  can't stop what they summon; opener boss 36853; frost resistance all fight, its aura going to an
  Aura Mastery paladin.

`GetSgTarget` (`sg.target`), tanks and DPS: a player's skull on her or a tomb, except her for a
restrained bot (braked, chilled, or a free tank at F), to whom tombs stay open since Permeating
Chill procs and threat build only on her; nothing for a tombed or unchained-held bot, nor for a DPS
bot while the ICC opener holds it on her (`opener`), and a buffet-hiding one gets no skull and only
a tomb in its sight. In the air a melee or tank bot takes its last hide's tomb while the tomb model
leaves it open (`hide`), else the open one in its melee reach with the most spare (`near`); a ranged
DPS bot the open one in its sight (its hide's always) with the most spare per tank or DPS member on
it plus one, keeping its target while that scores 75% of the best (`hide` on its hide's tomb, else
`tomb`). Once the 4th marker is live a ranged DPS bot with none leads (`lead`): it takes a held tomb
in sight outside its melee range, where it would auto attack, to land casts after the horizon
(below). Once released, everyone breaks the air tombs (`release`), spread: its last hide's tomb
first, then danger first, the most health per bot already on it, prisoner tank, healer, other. With
no tomb to take, an unbraked, unchilled ranged DPS bot takes her while she is within 30 yd after
both combat reaches and in sight (`flying`). On the ground, ranged break air leftovers spread the
same way, then any tomb but the last phase's newest unless in danger (`break`), then, only while
hiding, chilled, out of her sight or a tomb hand (below), that one too, to its floor while held
(`tomb`), else her; in the last phase a melee DPS bot hiding behind the newest tomb, or chilled while
MT is open or nobody is beaconed, wears and breaks that one, in sight while hiding, from MT while open,
else dropping its M stand (`wear`); melee DPS bots not hiding, braked or chilled ones too, break air
tombs 40° or more off her line to her victim (else her facing) and over 10 yd from that victim, their
last hide's tomb first, and drop their M stand while on one (`melee`); else her, but nothing for a
restrained or hiding bot. A tombed bot of any role gives no attack order (Decisions). Tombs go danger
first, then prisoner tank, healer, other, lowest first (`melee` nearest first); one the bot can't
attack yields the next.

Held tombs are every air tomb until the release and the last phase's newest until it is let go: its
prisoner asphyxiating or under 40% health, or `sg.tombbreak`, latched once the next landing (the
earliest beacon's time left, else 21 s after its own, 7 s at least) is no farther off than 4.5 s
plus its health over the raid's free damage on it, 9 s at most: a second, 3000 per living, untombed
melee DPS bot and 1500 per ranged one, 5000 per ranged one on a tomb in danger or under a skull.
So it breaks about 4 s before that landing, and its prisoner, walking 0.3 s later, is 12 yd off the
spot 2-3 s after.

Tomb hands (`sg.tombhands`): the ranged DPS bots that leave her for that tomb. Each duty pass counts
those its health still needs to be gone 4 s before the next landing (1 s ahead at least) beyond that
free damage, one per 5000 a second, rounded up, lowest guid first; one dealt stays until half a hand
too many. None at its floor while held, and none beaconed, hiding, chilled, on a Cold run or
unchained-held.

Held, a tomb stops at a floor, 40%. A live multiplier zeroes all damage on it at the floor; from its
wear line (the floor plus 25 points) mostly periodic casts (more damage from ticks than the hit, at
base values); a damaging area spell (`SpellSplashes` with a damage or periodic effect, or
`SummonSplashes`) whose radius (8 yd where it has none) plus a tomb's 6 yd combat reach, from where
it lands (its target, else the bot), reaches it, one with a duration from the wear line, one that
hits at once from the floor plus 10; and any other `MULTI_TARGET_ACTIONS` action (Cleave,
Multi-Shot, Chain Lightning) on a tomb with it floored within 5 yd. The hold node stops auto attack
and calls the pet off it at the floor, and stops a hiding bot's off a tomb, but clears no healer's
target: the shared `dps assist` sets it back at once, and the two would take every tick a hiding
healer could heal in. A bot mid-cast runs no triggers, so the duty pass interrupts a duty bot's cast or channel on it at its floor, or a damaging ground-targeted
one reaching it at those lines (`CutFlooredTombCasts`).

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
row, Attack kept; spell movers blocked, Killing Spree while a last-phase beacon is out; `AvoidAoe`
(it flees a few yards at most, against the forced runs) and tanks' taunts blocked while live, tanks'
caster form through her fly-in too; the tank defensive hold; the raid cover holds.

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
  Blistering Cold (Tout less her chase stop), and the tank and melee stands follow, floor-checked.
- The user (383): one place each for ranged DPS (the ground of the warlocks' circles) and healers,
  where they stand, dodge the Cold and stay after it. Round her latched spot the stand moved with
  every Cold: on 533cbd94e a third of ranged DPS stood over 3 yd off S before a ground grip and 85%
  (25H) and 75% (25N) walked after the Cold, a median 6.3 yd, though she was still a median 30.6 yd
  off S. Healers have their own because the holder may not come nearer: from S Tout lies 40.4 yd off,
  from H he was within 38 in 89-96% of ground Colds. That ends the heal-range run to a node about 20
  yd off S and back (747 healer and 179 frost aura paladin runs in 60 pulls); the paladin steps like
  the other melee, Tout within its aura's 40 yd.
- The user (382): a leap always goes toward the dodge spot. On 533cbd94e 49 of 472 Disengages flew
  straight back through her, 41 into the Cold, all with the walk to the spot already under way,
  whose facing they took; none of 323 Blinks. Hence the walk ends before the bot faces.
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
  and high DPS; externals on the breaths): the lone holder gets healer externals by stacks (Duties), lust
  in the last phase.
- Animated (a cooldown from 3 stacks) over the video (above 5-6): tank buttons from 3; healer
  externals from 5, from 3 on a warrior or druid with no button ready (the user). On window 156's
  25N damage rows, breaths at 3-4 stacks killed their tank 7 of 24 times, at 0-2 8 of 47. The user
  (399): also on a holder under 35%, from a carrier too, one at a time: an external lay ready at 43
  of 53 25H holder deaths on e6b08333b and 51896ce62, on a silenced healer mostly. Replayed on
  those, one pressed at 35% still ran at 17 of 55 deaths, at 40% 13, at 50% 6. No taunt from behind
  a tomb, as the animated guide does: our taunt needs sight of her, which the tomb hiding the tank
  blocks, and would pull her toward the raid's side.
- A stacked free tank sheds before it swaps (399): on e6b08333b and 51896ce62 the last phase's first
  breath ended as the first tomb landed, and the free tank, taken at once at 2 stacks, gained a
  third on its walk and had 6-7 by its next breath. 25H holds begun in the first 32 s lost their
  tank 5 of 62 times from 0-1 stacks, 9 of 13 from 2-3; shedding takes it 4-10 s, the holder
  meanwhile staying at 4 or less.
- The user (357) lets the taunt move to 8-10 s after the breath if holder deaths rise: of 160
  last-phase swaps on 0cbe79887's 25H, 25 picked a tank under 75% with the holder healthier, 15 of
  them resurrected earlier, and 13 died within 15 s (15 of the other 135).
- Tricks of the Trade held off non-tanks at the pull: the holder stands 27 yd from the melee, past
  its 20, so every rogue gave it to the strongest melee at 0:02.6, and in 2 of the 14 25H pulls of
  0cbe79887 where both picked the same one she turned to him at 0:09 and breathed on the raid (0 of
  16 where they split).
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
- The user: the last phase's free tank hides behind the newest tomb, walking ahead while its beacon
  is out: on 7a2e2c5b5 it reached them a median 9-10 s after they landed, its stacks seldom fell,
  and the swaps stalled (Known gaps). It waits just outside the beacon's 12 yd splash, on the 203.4
  floor. Otherwise it waits at F, but steps behind the tomb for each covered cast, clean or not: on
  9c5770c57 a clean one in sight took 72 of 81, and only 68 of 133 swaps went to a tank without a
  stack.
- Video (a tomb is kept while someone hides behind it): only the newest last-phase tomb is held;
  older ones break even with a stacked hider behind them. On 7a2e2c5b5 the last phase's first
  tomb, always at A with the raid at 3 stacks behind it, reached its floor in about 7.5 s and died
  a median 12-13 s after landing, as DoTs and procs landed before the floor carried it through
  (later tombs 20-22 s); 82 of 465 25H hiders behind it were left stacked as it died. Holding a
  tomb a stacked hider took 20 points over its floor for 14 s (6bfeb8f2b) halved `buffet cover`
  fails (16 of 32 graded pulls), but 25N last-phase Asphyxiation reached 340 ticks (72 without it)
  and 12 pulls had a tomb over 30% as the next landed (5); at 10 points for 8 s (1d5de4ee3) `buffet
  cover` failed 33 of 57 graded pulls and 25N last-phase Asphyxiation stayed at 189 ticks, so the user
  raised the floor of every last-phase tomb instead (below).
- On 0cbe79887 the old tomb broke a median 6.3 s before the next landed, for an aim of 4: tombs land
  18.1-22 s apart, a break called before the beacon (65 of 88) reckoned with 20 and took 5 s where
  its health over the raid's free damage gave 8. At 21 s those breaks replay to 5.4 s, 5 of 88 under
  3 s (2).
- Backlash's 20 yd plus both parks, WH (carriers leave the stack) and the user (on the balcony, one
  carrier sharing another's place so the rest spread wider): heroic carriers on five places
  (Layout), the nearest to her that keep 21.5 yd apart and off S, H, M, F and T, 24 off the Tail Smash
  point, found by a 1.25 yd lattice search (5 then moved half a yard each way off H); no five keep 23
  yd, so the keep is 21.5 (a Backlash reaching 1.5 yd past its 20 at most). The rim nodes before lay
  7-11 yd apart, each Backlash also hitting 1-3 carriers; grid nodes picked live, 25 yd apart and 24
  yd off the raid's spots, put damage-dealer carriers on the platform south and west of her, 57-65 yd
  from S, on 1d5de4ee3: 44% of carrier ground samples on the balcony, 8 Backlash splashes a 25H pull,
  114 of 239 from that platform. Damage dealers' places within 50 yd of her first (a 30 yd spell plus
  both combat reaches is 50.25). Normal skips the places: its Backlash hits only the carrier (0 of
  5218 casts hit anyone else on 1d5de4ee3). The user (383): a carrier whose Unchained Magic ran out
  waits at its place for the next cast: on 533cbd94e 240 of 520 25H ones were picked again within 6
  s, after 34 yd of walking to S and back.
- The user (melee leave Blistering Cold along their own line, not to fixed escapes; ranged run to
  their own ground place): the step and S (Layout), the escapes kept for tanks. Then the user: once
  gripped a hunter Disengages and a mage Blinks out, only onto a clear landing, and walks the
  rest.
- Video (carriers stop casting), the user: Icy Grip pulls heroic carriers into the raid, so they stop
  6.5 s before it (Instability's 5 s plus slack) until the Cold ends; normal Backlash hits only the
  carrier. The user: a carrier with Instability at takeoff keeps its ground node until it drops,
  rather than splash the stage. Heroic carriers hold through air phases so it drops.
- A carrier holding Instability, also one whose Instability landed after its pick, takes the free
  node nearest itself, and once clear of everyone holds its casts and waits for it to drop, rather
  than walk through the raid: on ab30657c7 such walks splashed 9-18 players at once in 5 of 30 25H
  pulls, the Instability from a cast landing just after Unchained Magic or from heals cast once
  clear, and walks kept to a re-picked node's old spot for up to 4.5 s (the move gate), now turned
  at once. On eb505e4c1 a cast landing 0.05-0.3 s after the pick left carriers walking past the
  holder to a role node 25-32 yd off T (5 of 30 25H pulls), and a waiting carrier cast its
  Instability up to 3 stacks. On 72e8bfe59 about 70 of 81 25H Backlash hits on non-carriers came
  from such re-picks, after a cast at the node or her drift fouled it: the nearest node lay across S
  (or 76 yd off), and the wait ended as the returning raid came within 23 yd, so the carrier walked
  through it. On b126547b0 Backlash still hit 271 others in 24 of 30 25H pulls (94 on the ground, 69
  in the air, 108 in the last phase): F had drifted to 16 yd off places 1 and 3, 5 lay 17.5 yd off
  HT, and carriers stacked by a cast in flight lost their slot and dropped it 17-54 yd into a walk
  past the raid. Hence places that give way and one pick by where Instability will drop; replayed on
  those windows, its drops had 103 players in reach instead of 459.
- Sheet (five healers, carriers cast up to 3 stacks and spread) over the video (seven healers, every
  carrier stops casting): the 3-stack hold before the last phase.
- Animated, the user: in the last phase normal carriers cast to 2 stacks, since their Backlash hits
  only themselves, and heroic damage dealers stay silent; five healers stay at 25H. On window 156,
  three of five healers were silenced 60% of the 25N last phase. The user (399): heroic healer
  carriers heal there from places, as on the ground. Silent, they spent 48% of 25H's last phase on
  e6b08333b and 51896ce62 healing 1.2k a second each (13.7k free, 4.4k carrying on the ground); per
  1000 s the holder died 45 times with one healer able to heal it, 13 with two, 3 with three. Mystic
  Buffet sets the turn: 30 s out is 5 stacks, so two places are shared and a carrier sheds from 3
  (replayed on the 337 25H windows, 2.6 casts each, 12 s out, 5 s of it at 4 or more; a third place
  3.1). Places on the tank's far side (195°/30, 234°/39, 252°/44) are clear too, but 7-9 s across
  her breath line from the hide. A holy paladin's Divine Shield or a mage's Ice Block clears it once
  there, Ice Block cancelled at once: a purge casts no Backlash. Under her 5% every carrier casts
  freely, as little Instability explodes before the kill: from 8% it took a median 42 s on
  b126547b0, and 49 carriers died to their own Backlash there in 30 25N pulls.
- The user (407), over those two places: every healer carrier but one shares the tomb's far shadow,
  to 4 Instability. On 9c5770c57 25H carriers stood silent for 46% of all healer time and cast for
  5%, healing 1.5k a second against 13.8k free: 43% of the silence had no place, 23% waited for
  Instability, 15% walked between tomb and place, 7% had only another carrier in 20 yd. Backlash is
  about 1.7k a stack and player hit, a heal 13k, so carriers side by side cost less than silence.
- The user (409), amending that: one healer carrier a place while places last, one with another inside
  its 20 yd stopping at 1-2 Instability, a lone one at 4. On f43c5bc90's 25H pulls another carrier
  stood within 20 yd for 68% of the time healer carriers held a place, and their bursts beside each
  other silenced them: in a shared far shadow 82% of the time at 3.1k healing a second, alone on
  place 2 45% at 6.4k. Hence a third place, 2's old one, which was damage dealers' 5. The dealers
  its healers hit were on no place of theirs: they hid or walked through the tomb's shadow 12-19 yd
  off the far one, so a bot hidden that near it now walks on to the shadow's raid side.
- The user (414, heroic carriers): damage dealers without Instability stay with the ranged in the last
  phase, since they cast nothing there and hurt nobody, yet walked 40 yd out and back across the tomb
  spot. They go out again from 7%, as under 5% they cast freely and would burst among the ranged: the
  44 yd take 6 s, longer than Instability lasts, and from 7 to 5% she took 8-20 s in the 16 of 30 25H
  pulls of 0a1cfda74 that got there, for a median 26 s under 5%. The stop at 37%: healers brought
  Instability from the ground's place past T and F into the phase's first 5.5 s, 3.1 Backlash hits on
  others a 25H pull on f43c5bc90, 1.8 on 0a1cfda74. The far shadow's 20.1 yd: bots hiding at the
  raid's edge of the tomb's shadow stand 20.0-20.3 off it at 47 yd, outside Backlash's 20, and
  silenced its carrier 39 s a pull.
- Hides kept 21 yd off the far shadow: with her at (4419.19, 2478.31), as in 22 of 28 25H last phases
  of 0cbe79887, the far shadow lies 47 yd off her, the hides 19.4-20.0 off it, and Backlash hits at
  20.0. The raid stands 21.8 off as its carrier casts and hides before the Instability drops: 84 of the
  173 hits from there above 5% of her health, 1 on a bot that stood 20.1-20.5 off at the last cast.
- Last-phase casts are cut every 50 ms: on 0a1cfda74 22 of 276 damage dealer windows there began with
  Instability from a cast that ended up to 0.5 s after Unchained Magic landed, half of them later than
  0.15 s, and damage dealers' bursts, nearly all from these, were 4.8 of the 11.4 Backlash hits on others
  a 25H pull.
- A last-phase dodge starts at 11 yd rather than the places moving out. 70157's splash is 10 yd from
  centre to centre, target size aside: over 700 pulls it hit one standing bot beyond 10.1 yd (13.1),
  missed thousands at 11-15, and 378 of 380 beaconed bots froze on the spot itself. From 12 yd bots
  parked on S2, M2 or a hide's edge (12.3, 12.2, 11.2-11.8 off it) dodged where they stood; those
  places a yard farther out make each hide's walk longer.
- The user (414): every last-phase walk keeps out of that splash as a stand walk does. Carriers' walks,
  the free tank's beacon wait and melee on the old tomb there stepped in, dodged 0.2 s out and walked
  back in, up to 24 times a beacon: about 20 of 25H's 30 needless dodges a pull on f43c5bc90, 12 of
  25N's 32.
- Sheet (3 healers on the tanks, 2 on the raid): a pick in this strategy, not the shared heal
  engine; the holy paladin and discipline priest lead the tank side. The holder first (399): with it
  under 60%, its healers put 39% of their 25H casts on others, generic party heals ranking above the
  pick, and a lone able healer, dealt no duty, lost it 12 times in 268 s.
- The user (423), over the class's pick, which keeps one tank: Beacon of Light follows the holder, as
  the Lich King's does. On 24171ceaa it sat on him for 65% of the ground and 48% of the last phase at
  25H (25N 58, 56%), and 19% of the paladin's direct heals were copied to the tank she was not hitting
  (24%). Replayed, following him takes 6.7 casts a pull for 7.0 (25N 11.0 for 9.1).
- The user (415), over heals cast once a tank is low: on 0a1cfda74 16 tanks in 12 of 30 25H pulls went
  from 60% or more to dead within 4 s with the raid up, 14 in the last phase, 9 with a breath among the
  hits, 2 with a cast heal under way at the first. Replayed on those and f43c5bc90's 18, spikes alone save
  25 of 34, with one healer ahead 30, with two no more; so one, and none on the ground, where 4 of the 34
  fell, to save the mana for the last phase. The breath's size holds on 834 real ones: never over its top
  roll through the stacks and the tank's own cut, never under 10% resisted, on one player each time,
  0.07 s after the cast.
- WT, WH 5-8: Chilled to the Bone stop at 6. Video (fewer in the last phase, reset near 35%): 4 there,
  and 1 from 38% so the 8 s aura runs out before it.
- The user, over the sheet's two columns of three and WT's three rows of two: WH's pairs, a
  triangle between L and the balcony stage, one pair nearest her and two side by side behind it, so
  cleaves and area damage reach both tombs of a pair; pairs 13 yd apart (10 plus a yard of parking
  each and one spare). A bot still walking when a beacon lands stops 12 yd short and waits for the
  tombs rather than route round them.
- WH 20%, lowered by the user so the raid's damage brings every air tomb to its floor by the
  release: 10%, 15% on 10-man, whose 113k tomb takes a bigger share per hit. On 1a2673e0e, at 20%,
  none of 1,034 held air tombs broke before the 3rd blast (the lowest 13%), and they stood at a
  median 38% as the hold ended. The last phase's newest keeps 40% (the user; 20% at 25 before): on
  b126547b0 it reached 20% 8.0/6.8 s after landing (25N/25H) and what had landed already, 3.7/4.25%
  a second, broke it at 13.6/11.6 s, a median 3 hiders still stacked. DoTs on it stop at the wear
  line, 25 over its floor, not at any health: barred throughout, they held hunters, retribution,
  balance, shadow and warlocks to 35-60% of their damage on her, and the raid's 83-93k a second
  (5d8570dba) fell short of the 109k five 25-man tombs need to reach 20% by the release. The user:
  bomb hides spread over every held tomb, so melee wear each to its floor rather than one hide tomb.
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
- No attack order from a tombed bot: `Unit::Attack` strips the attacker's auras that forbid attacking
  it, and 69700 is one, so a healer's shared `dps assist` took the ice block's shield off 92 of 505
  25H and 101 of 630 25N prisoners on 0cbe79887, every one a healer, 0.4-7 s after the tomb formed.
  In a last-phase Blistering Cold 36 of 44 prisoners took nothing; the 8 hit all died, 6 of them
  healers without it.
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
- The user (407, from a recorded pull): Mystic Buffet hits whoever she sees at the instant of its
  cast, every 6.0 s, and the stacks run out 8 s after the last hit wherever the player stands, so
  bots hide for the cast rather than from 3 stacks until clean. On 9c5770c57 a hide took ranged and
  melee 8 s and healers 12, yet only 32% of ranged and 30% of melee were hidden at a cast a tomb
  covered (68% of them); replayed, stepping behind it for each gives 0.5 stacks for 1.5. Melee skip
  some, since one missed cast clears every stack and their trip is the longest: from 2 stacks 1.1 on
  average, 3 or more for 6% of the time (28%); from 3, 1.3 trips a pull fewer at today's stacks, the
  way back if she dies too slowly. Ranged walked 18 yd back to S 29 times a pull, hence stands
  beside the tomb, just outside its splash: S2 lies 5-6 yd off the line, always in her sight, as 4 yd
  off depends on the block's rotation. 28 of 54 splash dodges a pull were from a beaconed player
  walking past, who froze 10.5 yd or more away, hence a splash only where it will freeze.
- The user (384), over WH and the animated guide (alternating spots 25 yd or more off her): every
  last-phase tomb on one spot 20 yd off her, between melee and ranged, so a hide is a few steps. On
  533cbd94e, two spots 27-28 yd off her, hides started 14-22 yd off the tomb for melee and 17-20 for
  ranged, and every role moved 33-36% of the phase. Nearer than 20 saves melee 1-2 yd, since all
  stand 12 off a landing, and costs ranged as much; turned 3° toward T from the agreed 336°, it
  lands 13.0 yd off M and 11.6 off H (12.1, 10.9). S never sees T past the tomb, so the holder's
  healers stand and hide on the tank's side all phase. The guides alternate so the next tomb, 15 s
  later, freezes nobody still hiding and the last one stays as cover; ours come every 18-22 s, a
  hide ends a median 11-13 s after its landing, and 9% (25H) and 21% (25N) still ran 2 s before the
  next, hence the step out. On b126547b0 hides started 5-18 yd off the tomb, but beacons froze 9
  others in 6 of 30 25N pulls, 6 of them the old tomb's prisoner, freed 0.2-1.4 s before the next
  landing or not at all. The user (388): one spot stays, the old tomb broken about 4 s before the
  next lands. Two spots again if that still freezes others in 3 of 30 pulls.
- The user (420), asking why melee step back from a landing rather than aside and keep hitting her:
  that one spot 1 yd nearer her and 5° nearer melee, who once the tomb stands slide 4 yd along her
  flank to MT, in reach of both and behind her front half, and back 3 s before the next, in reach of
  her all the way; a chilled one hits the tomb from there; ranged go back to her but for the hands the
  tomb still needs. On 0a1cfda74 at 25H melee had her in reach and a target for 55% of the last phase,
  a tomb for 9%, neither for 35% (11 hidden, 7 chilled before the first tomb, 5 beside one, 4 between
  two), and ranged were on her for 33%. Little of the gain is cleave: an 8 yd area spell reached the
  tomb from M2 as well (its 6 yd reach counts), and melee's splash took about 2k a second off it.
  What held those spells, on her too, was the wear line, 5 s after a landing: hence the later line for
  one that hits at once. The far shadow stays where it was, 0.5 yd beside the line instead of 5: 5
  beside the turned line costs carrier place 3.
- Killing Spree waits for the landing: on 0a1cfda74 it left 2 of the 7 frozen without a beacon on
  the old tomb, and MT puts the tomb in its reach every time. All 28 walks that stood still for a
  second or more (up to 4.7) followed one, a walk begun during it never issued again
  ([pitfalls](../../engine/pitfalls.md)).
- The user (385): the last-phase Cold dodged behind the tomb, 28 yd off her. The block doesn't stop
  the Cold (70123 ignores line of sight), but one walk dodges it and sheds Mystic Buffet, and Icy Grip
  skips whoever is out of her sight there. A tomb stood at 69 of 75 last-phase grips and lasted until
  65 of those Colds on 533cbd94e.
- WH: healers hide only where the holder stays in sight; older last-phase tombs broken once a newer
  one exists. Video (healers reset at once and line up to keep the tank in sight): the holder's stay
  behind the tomb between casts. Animated (healers take turns so one reaches the tank), the user:
  raid healers hide on the raid's side, the holder's on his, in reach and sight of him. Video
  (damage the current tomb, finish it as the next lands): the newest worn to its floor, so breaking
  it once a newer one exists takes little.
- Animated (tombs give no stacks): in the last phase, melee waiting out Chilled to the Bone or
  hiding behind the newest tomb wear it to its floor, then go back to her, every difficulty; on
  window 156 in 14 of 20 25N pulls a tomb stood over 30% as the next landed. The user's assumption:
  a rogue clears Chilled with Cloak of Shadows at its stop and keeps attacking.
- Tail Smash: on 50b75b0cb about 210 of 230 25H hits fell on heroic carriers walking from S to a
  node behind her or across her from S, or back once Unchained Magic ended; every damage dealer
  node's walk from S crossed the zone, so walks wait the smash out rather than skip nodes. On
  bb27ea40b half the 25H hits (92) fell on carriers inside the zone as the Cold landed and the
  delayed smash with it: a bot in the zone steps out. On fffd5c2d1 (0.57 25H hits a pull, 1.13 25N)
  about 22 of 51 hits followed a beacon's splash dodge into the zone, or a dodge to the far side
  across her back: splash spots keep out of the zone while a smash is near, and the far exit must
  arrive first. The user: 25H hits are a botched mechanic, fixed without asking.
- WH: Hand of Freedom at air-phase start and on the holder at 3 breath stacks; tank buttons per breath;
  lust in the last phase. Video: DPS cooldowns saved for the last phase too; the user: before it, for
  the air tombs, whose floors the raid's damage fell short of.
- The user: HoTs and shields on both tanks through her fly-in, every difficulty; on 25H a 59k warrior
  took two 33-39k swings in 1.6 s before any heal landed.
- The user (the holder survives the first Cold): healers dodge within heal range of the holder (H,
above); tank healers load it before the grip; Pain
  Suppression, Guardian Spirit or Hand of Sacrifice through each ground Cold and the first landing;
  its own button saved for the Cold rather than her first swings, where no tank died in the first 25
  s of 60 pulls on 72e8bfe59. There healers stood within 38 yd of the holder at 38 of 562 Cold
  landings, it kept the Frost Resistance Aura at 62 of 246 (the aura paladin ran 43-46 yd off), and
  got an external at 4 of 281 Cold and landing windows. No Frost Resistance Totem: it is party-only,
  and no shaman bot dropped one. No healer place across her breath line from S: on bb27ea40b 180 of
  837 healer runs went there, and at least 9 of those healers died to Cleave walking back across her
  front.
- Her melee kept landing on a tombed holder after she landed, 29 swings in 15 of 60 pulls on
  72e8bfe59, the holder's taunt skipping any tank victim: the holder now taunts off a tombed one.
- The user: a healer heals a falling tank on its way rather than finish its stand walk, which covers
  every walk, where the scenario's start on S covers only the test: her fly-in lasts about 4 s, and
  on ab30657c7 the 25H holder died at 0:03 to three 34-36k swings in 4 of 30 pulls while all five
  healers walked 46 yd to S, casting only instants.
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
- The user (Guardian Spirit is the holder's in the last phase): class actions put 11 of 23 25H ones
  on damage dealers and other healers there on 9c5770c57.
- The user (warlocks break Icy Grip by Demonic Circle, cast before the pull): a warlock's circle on
  its stand, renewed in the fight once it expires or the stand moves, and a teleport once gripped
  rather than the Cold run; a teleport to one within 26 yd of her, or into a beacon's or tomb's
  splash, runs instead.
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
  floor; a beacon dead before its tomb lands, mostly to the Ice Tomb hit, leaves none (37 of 91 25N
  last-phase beacons on 852104884, healed first); the first tomb lands 17 s in, so everyone takes
  2-3 stacks before it; a tank just relieved reaches the tomb about 3 s later and may be hit once
  more.
- A last-phase swap comes 6-20 s late when a Cold run, the beacon wait or low health holds the swapper,
  or not at all while the free tank carries 3 stacks or more with no tomb to shed at (`357 swap`, `swap
  stacks`, `--last` holds and swaps).
- The holder's cover asks healers alone: at 11 of the 16 first last-phase tank deaths on 0cbe79887's
  25H a retribution paladin in reach had Hand of Sacrifice ready.
- The core casts Unchained Magic every 30-35 s and beacons every 18-22 s in the last phase; the real
  server 80 s and about 16 (two 25H kill videos, Deadly Boss Mods, BigWigs), so ours silence three to
  four times the healing. Unreported; no local change to suit the bots.
- An external pressed by a silent carrier stacks one Instability among the raid, and a heroic
  healer carrier beaconed with Instability in the last phase drops it on its walk to the tomb spot:
  the beacon's 7 s leave no wait.
- On b126547b0, e6b08333b and 51896ce62 the free tank, waiting out a beacon or coming off a Cold run,
  stood within 20 yd of the last phase's place 1 for 8% of the 25H last phase outside Colds: its
  carrier holds then, or drops up to 4 stacks on it.
- Externals spent on a low holder are missing at the breath: replayed on those builds, the last-phase
  breaths on a holder at 5 stacks (3 for a warrior or druid) with none left rise from 29 to 50 of 130
  at 25H and from 111 to 156 of 341 at 25N, carriers pressing first or last alike.
- Class actions spend last-phase Pain Suppressions off the holder, mostly a dying discipline
  priest's own.
- Last-phase tombs die under their Buffet hiders: on b126547b0 `buffet cover` failed all 30 25N and 28
  of 29 graded 25H pulls. Tomb damage below its floor is DoTs and procs landed before it; periodic ticks
  are untraced, so a trace shows the fall, not the source.
- The last phase's first tank death follows the holder's class, not the swap: on b126547b0 at 25N it
  came in 2 of 10 pulls with a paladin and a death knight, 10 with a warrior and a druid, 9 with a
  druid and a paladin, where swap timing, stacks (0-1 in, 3-4.5 out) and healing were alike. A druid
  holder took 8.0k a second, a warrior 7.0k, the first pair 6.0-6.4k; breaths at 3 stacks or more
  killed 7 of 48 on druids and 4 of 21 on warriors, 3 of those 4 with no button, against 1 of 69 on
  paladins and death knights. Of the 31 tank deaths within a second of such a breath (25N and 25H), 21
  began it under 45% health and 16 had cast a button of their own; an external lay ready for 9.
- A holder death while the free tank hides behind a tomb runs her 16-31 yd onto it there (Tail
  Smash below).
- Heroic: `free out` lies 13 yd from place 1, inside its carriers' 20 yd Backlash, and the melee step
  19 yd from place 4; no place gives way to either.
- S2 and M2 lie 1.2-1.3 yd outside a dodge from the tomb spot, so a beacon freezing farther short of
  the spot on their side has either step out.
- Heroic: a carrier beaconed with Instability on it, or on a Cold run, drops it among the raid, up to 19
  hit at once in few pulls: 2.7 of the 11.4 Backlash hits on others a 25H pull on 0a1cfda74.
- Heroic: a damage dealer whose cast ended just as Unchained Magic landed has 5 s to leave the ranged;
  with a beacon up its walk may wait at the tomb spot's splash and burst among them.
- A paladin tombed or unchained-held as the holder changes leaves its Beacon of Light on the old one:
  replayed on ten 25H pulls of 24171ceaa it sits on the holder for 79% of the last phase (25N 93%).
- Her Cleave and Frost Breath land on non-tank bots (`front hits`, `--hits`), on a4720a670 mostly
  with no tank alive and untombed or within 6 s of a holder death.
- Heroic healer carriers in the far shadow or on place 3 reach only the raid (Layout); with her
  about 13 yd east of L, 10% of the 25H last phase on 9c5770c57, the balcony ends short of the far
  shadow, which shuts both.
- Heroic healers on carrier places wait there into an air phase, on their own or another carrier's
  Instability. A stage walk the beacons block with no detour waits until the tombs land and leaves
  for a bomb hide only once the marker drops, 5.5 s before the blast: 19 of 20 25H Frost Bomb deaths
  on 2d065a8dd, those healers on nodes 40-60 yd off the nearest air tomb, whose detours all failed
  the floor raycast (Duties, Air phase; `--air` bomb deaths and the stand each held).
- A Frost Bomb also kills a prisoner still in its tomb near it (2 of 32 25H deaths on ba5375e96).
- Heroic: a place gives way to the drifting stands by 5 yd at most and is fouled past that;
  `--unchained` splits Backlash by phase and place.
- H stays while she drifts east, so the holder leaves its 38 yd as she does: on 533cbd94e he was in
  them from the grip to 6 s after the landing in 80 of 90 25H and 86 of 90 25N ground Colds (`383
  healer ground`).
- The opening: her landing puts the whole raid on her threat list at once, so her first victim can be
  a non-tank before the holder's threat builds; on 852104884 one 25N pull had no tank on her for 34 s
  though the holder taunted at the pull.
- The tank and melee stands at L (Layout), the air pairs, the carrier places as they give way, the
  last phase's places as she drifts and the turned Cold runs are unprobed, the hides' sight only
  with her at L. A long last phase drifts her east, the tomb spot toward the lower step (z 199.5
  near (4437.1, 2445.2)), where the floor checks bend it, the escapes and Tout toward her tail; with
  none on the floor the edge spot (Layout) stands, near the edge a few yards off her (`balcony
  floor`).
- One bot tank: the lone holder takes every last-phase breath on its Buffet stacks, and each healer's
  external covers one breath per 2-3 min cooldown; `--tanks` (`sg.cover`, the buttons) shows when they
  run out.
- Heroic: a carrier left without a place holds while anyone is within 21.5 yd; `--unchained` shows
  Backlash on non-carriers. A stage walker waits where it stands, so one already within a kept
  carrier's 20 yd still takes its Backlash.
- The tomb model's margins, drain and swing factors are estimates (no 10-man trace yet): an air tomb
  breaking before the 4th blast (`359 hold`, a negative `--model` error) shows them too low, tombs
  well over floor plus margin at it too high. It is rebuilt every 250 ms, so bots acting between two
  passes all see the same spare; the floor absorbs that overshoot.
- A prisoner is in a healer's sight only from within about 2 yd of its tomb's centre, which no bot
  enters (358), so asphyxiating prisoners go unhealed (`300 prisoner heals`).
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
25N meets it on 0a1cfda74 and 0cbe79887.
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
pull lost 10.8 to Frost Aura, 6.7 to her melee, 4.7 to Cleave, 0.9 to Asphyxiation. 25H closest 19%,
medians 26-28%; Frost Aura 11.8 a pull, her melee 8.4, Cleave 3.9, Asphyxiation 1.7. `326 free hide`
passes every graded pull (fails 54 of 54), `328 tomb arrival` fails 23 of 47 (41 of 41), `swap
rhythm` 24 of 50 (36 of 53), `swap stacks` 27 of 52 (44), `buffet cover` 16 of 32 (39 of 54), but a
tomb stood over 30% at the next landing in 12 pulls (5), and 25N last-phase Asphyxiation 340 ticks
(72; Decisions). `cold hits` fails 13 (19), five of them a last-phase free tank on its `free out`,
held at the balcony edge 19-24 yd off her as she stood 12-21 yd north of L. On the ground Cleave or
Frost Breath killed about ten block healers, most on the walk from the block back to S.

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

On 533cbd94e (30 pulls each, the leap, melee step and carrier places new): no kill. 25N closest
9.8%, medians 16-20%; a pull lost 9.7 to Frost Aura, 7.2 to her melee, 4.3 to Cleave, 3.4 to Frost
Breath, 2.3 to Chilled, 1.8 to Blistering Cold (0.50), 1.4 to Backlash. 25H closest 11%, medians
19-23%; Frost Aura 14.7 a pull, her melee 7.3, Cleave 3.1, Frost Breath 1.9, Chilled 1.3, Blistering
Cold 1.2 (0.53). The melee step stood 26-28 yd off her at 1669 of 1701 Colds and `367 leap` fails 9,
but the Cold hit 41 hunters thrown back through her (Decisions), and in the last phase 72 bots in 75
casts, 16 of the 21 healers among them sent to a floor edge 10-24 yd off her by their own run, since
replaced. `368 places` passes 30 of 30, 25H Backlash hits on non-carriers fell to 95 (140) over 15
pulls. Air tombs stood at a median 13%/15% (25H/25N) at the 4th blast, none broken early, broke
2.3/3.0 s after the release, and gave 35/56 Asphyxiation ticks a pull.

On b126547b0 (30 pulls each, the leap, ground stands, one tomb spot and shadow Cold new): 25N 15
kills, 7 clean (A 8 and 4, B 2 and 0, C 5 and 3); a pull lost 6.8 to Frost Aura, 3.4 to her melee,
2.7 to Frost Breath, 1.8 to Cleave, 1.7 to Chilled, 1.7 to Backlash (its own carriers), 0.37 to
Blistering Cold. 25H no kill, medians 12-15%; Frost Aura 13.7 a pull, her melee 6.6, Cleave 3.7,
Frost Breath 2.9, Chilled 2.1, Blistering Cold 0.60, Asphyxiation 0.20. No leap flew the wrong way,
one pull had a ranged bot off S, hides walked 5-13 yd (25N) and 13-18 (25H), every role moved under
30% but at 25H in 7 pulls. The last phase lost its sixth player 119/66 s in (25N/25H), at 0.22/0.27%
of her health a second, so 25H needs about 130 s from 35%.

On e6b08333b and 51896ce62 (30 pulls each per build, the old tomb let go for the next landing, 40%
floor, places that give way; then the soft tanks' external): 25N 22 and 27 kills, 17 and 26 clean (A
7, B 10, C 9 on 51896ce62, all three wipes A); a pull lost 1.4 to Frost Aura, 0.67 to Asphyxiation,
0.60 to Frost Breath, 0.53 to her melee, 0.47 to Backlash. 25H 1 and 2 kills, medians 12-16%; Frost
Aura 10.6, her melee 8.4, Cleave 4.3, Frost Breath 2.0, Chilled 2.0, Blistering Cold 0.53. The old
tomb broke a median 3.7-4.0 s before the next, but 107 of 560 under 3 s; tombs stood 16.3 s, over
40% 6.6-7.5; hiding healers cast as much as outside; 25H Backlash on others 121 and 76 hits (271);
25N lost a tank in the last phase in 11 and 5 pulls (21). Beacons froze another in 6 and 4 of 30 25N
pulls, 3 and 3 25H. 25H lost the holder first in 53 of 59 last phases, a median 66 s in, its sixth
player at 77 s.

**Open**, ranked by pulls missed on 0cbe79887 (30 pulls each, 25N/25H; of those graded where fewer):

1. The last phase (Known gaps): `buffet cover` 30/26, `407 ticks` 26/25, `buffet peak` 13/28, `swap
   rhythm` 20/24, `swap stacks` 18/23, `357 swap` 12/14, `399 low cover` 6 of 10/17 of 22, `384 tomb
   spot` 3/10, `384 moving` 0/9.
2. `ice guard` 29/27 (no attack order from a tombed bot since), `backlash` 1/29.
3. Air tombs (Known gaps): `asphyxiation` 29/23, `359 hold` 28/14, `356 break` 26/12.
4. `melee flank` 29/25, `338 circle` 29/24, `cold healers` 21/26, `383 healer ground` 21/15, `front
   hits` 0/10, `334 hold` 4/13, `244 purge` 3/9, `367 leap` 1/8, `249 cloak` 8/7, `cold hits` 5/7.

**The last phase's healing rules (399)**, 30 pulls a difficulty on 9c5770c57 against e6b08333b and
51896ce62 (59 25H last phases, `--lastheal`):

| 25H | Before | On 9c5770c57 | Aim |
|---|---|---|---|
| holder first to fall | 53 of 59, median 66 s in | 19 of 30, 79 s | under 70%, over 80 s |
| two healers or fewer able | 68% of the time | 64% | under 55% |
| a carrier's healing a second | 0.03 casts, 1.2k | 0.13 casts, 2.2k | 0.08, 2.0k |
| its time at 4+ Buffet stacks | 1% | 7% | under 20% |
| deaths charged to carriers | 4 | 11 | no more over than holders saved |
| healers' Backlash on others | 143 hits | 164 in 30 pulls | under 100 |
| holder deaths with an external ready | 43 of 53 | 7 of 19 | under a third |
| 399 low cover | 12 of 261 dips | 6 of 24 pulls pass | 70% |
| its healers' casts on the low holder | 61% | 91% | 90% |
| holder deaths at 6+ stacks | 15 of 53 | 2 of 19 | under 10% |

25H 4 of 30 kills (2), none clean; 25N 29 (27), 23 clean (26), Asphyxiation deaths 1 (20), Backlash 25
(14), Chilled to the Bone 18 (9).

At 25H the raid now falls before its tanks: of the first six deaths of a last phase 104 of 180 come with
both tanks up (38 of 171), 87 of them melee and healers, 63 by Frost Aura and 24 by Chilled, 89 at 2-5
Mystic Buffet stacks (before, 18 of the 38 had 0-1).

Kept from before: no air tomb broken before the 4th blast, `356 break` under 2 s, `368 places` on
every heroic carrier, `382 leap way`, `383 ranged ground`, `384 moving`.

**The hides and tomb-side stands (407)** on f43c5bc90, 30 pulls a difficulty: 25N 30 kills, 29 clean;
25H 6 (A 5, B 0, C 1), 4 clean. 25H to the sixth last-phase death, 9c5770c57 in brackets: 100 s in
(86), her health lost by then 26% (20), stacks 1.1 (1.5), hidden at a covered cast ranged 74, healers
68, melee 53, free tank 59% (32, 61, 30, 44), healers silent 36% of the time (46). Two aims missed: 30
needless splash dodges a pull (28; 25N 32) and Backlash on others 12 (3). The later dodge and one
healer a place (409, Decisions) answer about a third of each.

**The later dodge and one healer a place (409)** on 0a1cfda74, 30 pulls a difficulty: 25N 30 kills, 29
clean; 25H 10 (A 5, B 2, C 3), 6 clean, four wipes under 1%. 25H to the sixth last-phase death, f43c5bc90
in brackets: 98 s in (100), her health lost 27% (26), stacks 1.2 (1.1), needless splash dodges 19.8 a pull
(29.6), 8.9 s of them (18.3); 25N 18.1 (32.1), 11.5 s (60.6); heal places with another carrier within 20
yd 44% of their time (68), healers silent 34% (36), Backlash on another carrier 7.8 (11.6), on others 11.4
(12.1; aim 6), a tank first dead 80 s in (93). Deaths over the 30 pulls: Frost Aura 268, her melee 140,
Cleave 91, Frost Breath 71, Backlash 45, Chilled 39.

**The heals ahead and the wider splash rule (415, 414)** on 24171ceaa, 10 25H and 24 25N pulls outside
its window's server freezes: 25H 5 kills, 25N 23 and a wipe at 62%. 25H, 0a1cfda74 in brackets: a tank
dead within 4 s from 60% or more in 2 pulls (12 of 30), a cast heal under way at 38% of last-phase
swings (30) and 58% of breaths (23; aim 60 of both), needless splash dodges 3.2 a pull (19.8), Backlash
on others 9.3 (11.4; aim 7-8).

**The cleaved tomb and the paladin's beacon (420, 423)** on 0cbe79887, 30 pulls a difficulty: 25N 30
kills, all clean, 10 deaths in all; 25H 15 (A 8, B 3, C 4), 10 clean, closest wipes 0, 3.5, 3.7%. The
last phase, 0a1cfda74 in brackets, for the beacon 24171ceaa:

| | 25H | 25N |
|---|---|---|
| first tank dead, sixth player dead | 88 s, 101 s in (80, 98) | none |
| melee on neither her nor the tomb | 27% (35) | 22% (33) |
| ranged on her | 46% (33) | 51% (41) |
| damage a second on her | 166k (145k) | 125k (109k) |
| Beacon of Light on her tank, ground and last phase | 100, 86% (65, 48) | 100, 95% (58, 56) |
| his direct heals reaching her tank | 98% (77) | 96% (72) |
| pulls with a tank dead within 4 s from 60% or more | 8 (12) | 0 (0) |
| a cast heal under way at her swings, breaths | 37, 53% (30, 23; aim 60) | 40, 60% (34, 35) |
| needless splash dodges a pull | 4.2 (19.8) | 9.9 (18.1) |
| Backlash on others a pull | 19.2 (11.4), 10.0 above 5% of her health | 0 |

25H deaths over the 30 pulls: Frost Aura 346, her melee 90, Cleave 71, Frost Breath 69, Chilled 52,
Backlash 46, Frost Bomb 39, Asphyxiation 30, Ice Tomb 24, Blistering Cold 14.

## What a trace answers

| Key | Shape | Says |
|---|---|---|
| `sg.phase` | per bot | `ground`, `air`, `last` |
| `sg.tank` | traced map, tank bot | `1` holder, `2` free, `0` off |
| `sg.breath`, `sg.bombs` | traced value | her breaths; an air phase's markers, `0` at takeoff |
| `sg.tombhold` | traced value | `1` while air tombs are held |
| `sg.tombmodel` | note per held air tomb (`g`), on a change and every 0.5 s | `open`, `closed`, `cut` or `danger`, then `hp`, `due`, `book`, `drain` (a second), `spare` in ‰ of its max health and `left` ms to the horizon (Duties) |
| `sg.brake` | traced set | `1` braked, `0` free |
| `sg.beacon` | traced map, beaconed bot | air spot 1-6 (pairs 1-2, 3-4, 5-6), `7` the last phase's tomb spot (up to 533cbd94e `7` and `8`, two in turn), `0` once it ends |
| `sg.swap` | per tank bot | `walk`, `taunt`, `missed`, `hurt` (the swap waits for it to be healed), `none` |
| `sg.cover` | per healer bot | the external it owes the holder, `none`; on one under 35% from a held carrier too |
| `sg.stand` | per bot | `T`, `M`, `F` (the free tank between swaps), `S` (ranged DPS), `H` (healers), in the last phase `M2`, `S2` (ranged DPS, raid healers), `MT` (melee, in place of `M2` while open) and `HT` (the holder's healers), `stage`, `wait` (a beacon's splash on any of her walks, or heroic a Backlash on a stage, HT or Instability walk), `hold` (the holder waits for her chase), `heal` (a healer stopped for a tank under 50%), `tail` (its walk would cross her next Tail Smash), `dodge` (it steps out of that Tail Smash), `none` |
| `sg.cold` | per bot | `tout`, `free out` (a free tank over 4.5 yd off her), `unchained N`, `circle` (a warlock's Demonic Circle), `tomb` (behind the newest last-phase tomb), `heal` (H or S2), `holder side` (HT), `step` (melee), `own` (ranged, S or S2), `escape N` (tanks), `beacon` (a last-phase beacon's own spot), `none` |
| `sg.leap` | per bot | the spell id of a gripped hunter's Disengage or mage's Blink |
| `sg.unchained` | per bot | `carrier` or `spot N` (carrier slot 1-6, Layout; `spot far` heroic's last-phase far shadow; `spot park` where it stood as Instability started), either with ` wait` (its Instability walk would splash) and ` hold`; `stay N` (Unchained Magic gone, waiting there for the next cast); `none` |
| `sg.chilled` | per bot | `stop`, `none` |
| `sg.splash` | per bot | `dodge`, `blocked`, `none` |
| `sg.hide` | per bot | `bomb <tomb>` (guid counter; with ` wait` while it casts on before the walk), `buffet <tomb>`, `wait` (the last phase's free tank off a beacon, for its tomb), `none` |
| `sg.tick` | traced value | her last-phase Mystic Buffet casts, the hides' clock |
| `sg.tombcover` | traced set, tomb (builds up to 1d5de4ee3) | `1` while a last-phase tomb covers a stacked Buffet hider (10 points over its floor), `0` once lifted |
| `sg.tombbreak` | traced set, tomb | `1` as the last phase's newest tomb is let go for the next landing, `0` once gone |
| `sg.tombhands` | traced set, ranged DPS bot | `1` while a tomb hand on the last phase's newest tomb |
| `sg.target` | per bot | `skull`, `boss`, `break`, `tomb`, `hide`, `held`, `tombed`, `opener`, `air`, `flying`, `brake`, `chilled`, `flank` (the free tank between swaps), `none`; air picks `hide`, `near`, `tomb`, `lead`, `release`, and ground `break`, `tomb`, `melee` and `wear`, with the tomb |
| `sg.aoe` | per bot | the spell id of a tomb AoE cast, written only when it changes |
| `sg.defensive`, `sg.humancall` | per tank | the button, `covered` (one running covers the hit), `none` (none ready), `idle`; the call to a human tank |
| `sg.raidcover` | traced map, cover bot | `1` Aura Mastery, `2` Divine Sacrifice, `4` Divine Hymn dealt for the next hit, `0` as it lands |
| `sg.spare` | traced value | spare Aura Mastery deals, `0` until one |
| `sg.circle` | per warlock bot | `1` while its Demonic Circle lies within 3 yd of its stand (S, S2), else `0` |
| `sg.gripstop` | traced value | `1` on the ground from 6.5 s before her earliest Icy Grip until the Cold ends; heroic carriers hold |
| `sg.boost` | per bot | `cold`, `beacon`, `bomb` while that walk would arrive late, `none` |
| `sg.healer` | traced map, healer bot | `1` tanks, `2` raid |
| `sg.ahead` | per healer bot | `cast <tank> by <her> size N left P` as a heal ahead starts (the hit it follows and the health in % that would leave), then `through`, `broken` or `let go` |
| `sg.spike` | per healer bot | `<tank> with <spell> in <ms> short <health>`: a heal against a hit that would kill him |
| `sg.breathhit` | per tank | the most the Frost Breath she casts can take off him, `none` between casts or off its cone |

Change-only per bot. Blistering Cold has no hazard circle: her 5 s `cast` row times it. Every
roster and pet hit on an Ice Tomb is a `dmg` row from the first air phase on.

`tools/botobs/bosses/sindragosa.py`: `--phases`, `--tanks` (with swaps and covers), `--stands` (with
each of her walks the move gate held behind another of hers: refusals, time held), `--cold` (per
cast, the runs and whom it hit), `--unchained` (per window, the rules, peak Instability, Backlash on
non-carriers, by where the carrier whose Instability dropped stood: in the air (on a bot walking to
the stage split out), walking to a place re-picked within 6 s, at its place, where Instability found
it, without one; then per phase, place and carrier role the victims' roles and stands and their
yards off it), `--chilled`, `--hits` (each Tail Smash, Cleave and Frost Breath hit on a non-tank
bot: phase, bearing off her facing, range to her and to the Tail Smash point, its walk notes then
and 3 s before), `--tail` (each Tail Smash: phase, her spot, her turn from 2 s before the cast to
the hit, her holder's nearest range then, a holder change within 4 s, hits on bots; split by a
holder within 5 yd), `--air` (per air phase, beacon spots, dodges, hides per bomb, tomb hold, each
tomb's snapshot health as the hold ends, how long after the release each tomb standing at it went
(its prisoner's release within 3 yd, else its last snapshot), each prisoner's stay, Asphyxiation
ticks, its tomb with its health at the 4th marker and its death, each Frost Bomb death with its
`sg.stand` as the marker dropped, `in tomb`, or how long before the blast its tomb freed it; at the
landing, prisoners left and when each got out, melee tombs, melee DPS on them), `--model` (per air
phase with a 4th blast, each air tomb's snapshot health at it or how long before it broke with its
last state and spare, the health `sg.tombmodel` projected for it 10, 5 and 2 s before, its time per
state, and the logged hits on it from 10 s before by spell, those while shut apart; per phase the
median error of the 2 s projection on tombs then shut), `--last` (beacons, tombs by bearing and
range from her, how long each stood and stood over its floor, how long before the next landing it
broke and the hiders it left stacked, holds with the holder's peak Buffet stacks, swaps with both
tanks' stacks and the outgoing one's reset, the free tank's hides from each landing: begun, at the
tomb, reset; hides, peaks), `--collapse` (the last phase's first tank death: when, class, role,
Buffet stacks, the hit; its sixth death; her health lost a second until it, under 8% and under 5%;
carriers dead to their own Backlash with her health and their Instability), `--lastheal` (the last
phase until its first tank or sixth death: time by healers able to heal the holder, alive, untombed,
not unchained-held and within 41.5 yd; the holder's death with those able and the externals ready 4
s before; healers' casts and effective healing a second free and carrying, a carrier's time at a
heal place and at 4+ Buffet stacks; its healers' casts on it under 60%; externals on it with its
health; healers' Backlash hits; deaths charged to carriers until the sixth: a healer carrier's to
Backlash or at 4+ stacks, another's to a healer's Backlash; `last_healing` returns counters to sum
over pulls), `--aims` (the last phase until its sixth death, each measure with its aim: length and
her health lost, first tank death, Mystic Buffet casts a tomb covered and who was out of her sight
at them by role, stacks, hide lengths, splash dodges from a beacon that froze over 10.5 yd off,
ranged walks over 10 yd to the stand, ranged and melee time by what they do with their casts on her,
healer time the same way with casts and healing a second, Backlash hits by victim, those on anyone
else by what the burst's carrier did, the time carriers hold a heal place and the share of it with
another within 20 yd, deaths to Frost Aura or Chilled, to Backlash and of carriers, swaps to a clean
tank, Guardian Spirits off the holder), `--cleave` (the last phase until its sixth death: melee DPS
bots' time in reach of her with her as target, in her front half apart, of a tomb with it as target
(0.5 yd of slack on both reaches), and on neither by why; ranged time by what they do; damage a second
on her and on tombs by role, pets with their owners; tombs' lives, time over their floor and lead on
the next; tomb hands on average; players frozen without a beacon; each beside its value on 0a1cfda74,
its aim and its back-out), `--light` (the holy paladin's Beacon of Light until the same death: its
time on the holder by phase and what kept it off, the wait after a new holder, casts, where its direct
heals and their copies land, its mana, each beside its value on 24171ceaa, its aim and its back-out),
`--ahead` (tanks dead within 4 s from 60% or more, her swings
and breaths with a cast heal under way by phase, breaths against `sg.breathhit`, healer mana, deaths
before the first tank's, the heals ahead and spikes, each with its value before them, aim and
back-out), `--targets`, `--drakes`, `--cheats`, `--guide`; `--window <report>...` pools `--aims`,
`--cleave`, `--light`, `--ahead` and the `--guide` fails over every pull of a window report, by
composition, `--jobs <n>` traces at once, with `--last`'s swap health: swaps onto a tank under 75%
as picked, the outgoing one healthier, those dead within 15 s, the waits for a hurt one. A
`sindragosa` trace is a drakes pull (`sg.drake.*`) or a boss pull (`sg.phase`); the banner names
only the silent keys of its kind, never `sg.gauntlet.*` or the unused `IccInstanceState` keys
`sg.group`, `sg.tomb`, `sg.freedfallback`, `sg.flaredblue`.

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
| 244 unchained last | in the last phase above her 5% (snapshot health), a healer bot carrier peaks at ≤ 4 Instability, another at ≤ 2, on heroic none, from 0.5 s after the phase or its Unchained Magic began (a cast in flight then can't be stopped); on normal some carrier stacks once one held it 3 s or more there without its own Divine Shield or Ice Block |
| 244 purge | a holy paladin or mage bot's first last-phase Unchained Magic above her 5% meets its own Divine Shield or Ice Block within 8 s; not graded after either in the 5 min before, or beaconed or tombed as it began |
| 244 free cast | under her 5% in the last phase, each bot carrying Unchained Magic 3 s or more there gains Instability |
| backlash | no Backlash on a player carrying nothing; the value splits hits by phase |
| 368 places | heroic: every bot carrier's `sg.unchained` `spot N` is a slot 1-6 or `far` (Layout); the value counts those on the other role's and `spot park` ones |
| 383 carrier wait | heroic: a bot whose Unchained Magic ran out on the ground and that carries it again within 6 s went 5 yd or less farther from its place in between: where the first ended, or before the grip where a Cold landed up to 6 s earlier; not graded with a Cold in between |
| unchained grip | heroic: no bot holds Instability as an Icy Grip lands before the last phase |
| air covers | every air tomb set (Ice Tomb 70157 landing) has Aura Mastery or Divine Sacrifice cast from 3 s before to 0.5 s after |
| last covers | the same window: tomb 1 AM or DS and Hymn, tomb 2 Hymn, last-phase Colds 1 and 2 AM or DS |
| cover deals | every `sg.raidcover` deal cast by its bot before it closes |
| heroism | the first lust within 15 s of the last phase |
| 299 cooldowns | before the last phase a DPS bot casts an untriggered burst cooldown (`burstCooldownNames` but lust and Shadowfiend) only while its `sg.target` names an air tomb, and some do once an air phase came |
| 359 hold | in each air phase whose 4th marker `sg.bombs` counted, no air tomb first sampled before that bomb lands goes before it (its prisoner's release within 3 yd, else its last snapshot, 0.5 s slack), and each stands at floor + 10% or less (20% at 25, 25% at 10) as it lands; the value gives the median health then |
| 356 break | every air tomb standing as its phase's `sg.tombhold` ends goes within 4 s (`--air` release); the value gives the median and worst |
| 356 aoe | in each air phase with two air tombs or more, a mage, warlock, hunter or druid ranged bot or a death knight melee bot casts Blizzard, Rain of Fire, Hurricane, Volley, Flamestrike or Death and Decay, untriggered, by 4 s after the phase ends |
| 388 old tomb | each last-phase tomb with a next one goes (its prisoner's Ice Tomb ending) 3 s or more before that one lands; not graded where its prisoner asphyxiated or died first; the value gives the median and worst, how long tombs stood and stood over 40% |
| 248 melee wear | no last-phase `sg.target` `chilled` span of 1 s or more on a melee DPS bot starts while the newest last-phase tomb, sampled in the last 1.5 s, stands over floor + 10%; the value counts `wear` picks too |
| asphyxiation | ≤ 3 Asphyxiation ticks per player per tomb; the first comes about as the 4th bomb lands |
| ice guard | every bot prisoner keeps the block's shield against Frost (69700) until its tomb breaks or Asphyxiation begins; the value names the roles that lost it |
| 300 prisoner heals | each asphyxiating prisoner a healer bot, untombed, stood within 2 yd of from its first tick to 1 s before its last gets a healer bot cast, not a proc, from 1 s before its first tick; n/a with none in reach |
| tomb victim | none of her melee lands on a tombed player while an untombed tank bot lives |
| 356 melee tombs | at each landing with an air tomb 40° or more off her line to her tank (`sg.tank` `1`, else her snapshot facing) and over 10 yd from it 2 s after touchdown, and a melee DPS bot alive, one notes `sg.target` `melee` within 5 s |
| 384 tomb spot | each tomb first sampled in the last phase lies within 3 yd of the spot 19 yd from her at 338° |
| 384 hide walk | each role's median walk from a last-phase buffet hide's start into its tomb's shadow (past the tomb, within 2.5 yd of her line through it, widening with range) is 15 yd or less |
| 384 moving | each role's living bots move over 0.5 yd between snapshots for 30% of the last phase or less |
| 384 frozen | no last-phase Ice Tomb lands on a player without its own Frost Beacon |
| 384 holder sight | `sg.healer` `1` bots spend 10% of the last phase or less over 38 yd from her holder or with a tomb within 2 yd of the line to him; geometry only |
| 385 last cold | no last-phase Cold hits a bot outside an Ice Tomb; the value counts those hit in one and the living non-tanks in a tomb's shadow as it lands |
| 407 ticks | until the sixth last-phase death, at the Mystic Buffet casts a tomb up 1 s or more covers, 70% of living, untombed ranged bots, 60% of healers and 70% of free tanks get no stack within 0.4 s; melee only named |
| 388 hide heals | healer bots standing still in a last-phase buffet hide have a cast or its first second running in at least 85% of the share of half seconds they do standing outside one, unchained-held and tombed ones left out |
| buffet cover | no last-phase tomb dies while a bot's `buffet` on it runs and the bot still holds stacks; not graded where its prisoner (the Ice Tomb aura nearest the landing, within 3 s) asphyxiated or died first, or it stood to the pull's end |
| buffet peak, swap stacks | non-tank last-phase peak ≤ 4, the value naming each role's worst; no last-phase holder carries over 5 while another tank lives |
| swap rhythm | every last-phase hand-over between two living tanks (`sg.tank` `1` moving within 1 s) starts a hold of ≤ 31 s, cut at the pull's end or the outgoing tank's death; outgoing ≤ 5 stacks, incoming ≤ 2 |
| 357 swap | each such hand-over comes after a Frost Breath's cast ends, within 10 s of it or of the phase's start if later, and no last-phase breath's `dmg` rows hit two tanks |
| 246 breath buttons | each last-phase breath whose `dmg` rows hit a tank at 3+ stacks (her cast row names no target) meets that tank's own button from 8 s before, one running (`sg.defensive` `covered`), or an external, due from 5 stacks or on a warrior or druid with no button ready; not graded where the ladder noted only `none` and no external was due and ready. `--tanks` lists these breaths |
| 399 low cover | each last-phase fall of the holder under 35% (again once over 50% or it changes) with no external on it and one ready on a living, untombed healer within 41.5 yd gets one within 2 s |
| last beacons | every last-phase beacon on a bot gets `sg.beacon` 7 |
| 334 hold | every snapshot of her 5-15 s after the pull and after each landing lies within 3 yd of L (6 yd after the pull, where her fly-in ends 4.7-5.7 yd east of it), facing within 45° of east |
| balcony floor | no bot death below z 150; the value counts each fallen bot's last `move` walk |
| air damage | her snapshot health drops in every air phase (`dmg` rows carry only damage to players) |
| air tombs | air-phase Ice Tombs no more than Frost Beacons; a pair partner takes its partner's hit but no second tomb |
| 336 tomb pairs | each air phase's tombs, first sampled, group into pairs within 5 yd, at most one alone, every group 10 yd or more from the others |
| 338 circle | every warlock bot notes `sg.circle` `1` as the pull starts, and each free grip (an Icy Grip jump 70122 from 3 s before a Cold's cast to its landing, on a bot not on an `unchained` or `beacon` run nor holding Unchained Magic or Instability from the jump to the landing) of a warlock meets its Demonic Circle: Teleport 48020 before the Cold lands; n/a with no warlock bot |
| 366 cold runs | each free grip of a melee DPS bot notes `step` or `tomb` and stands 25-30 yd from her as the Cold lands, of a ranged one `own` or `tomb` and over 25 yd; `circle` runs not graded |
| 382 leap way | each Disengage and Blink from the grip to the Cold's landing flies, 1.3 s on, within 60° of the way to the spot of the bot's nearest Cold `move`; the value counts wrong ones and those the Cold hit |
| 383 ranged ground, healer ground | at each Cold before the last phase, S 28-36 yd off her, each ranged DPS (healer) bot but a heroic carrier or one on its place stands within 3 yd of S (H) 1.3 s before the cast and walks 3 yd or less in the 9 s after it lands; healers: and the holder is within 38 yd of H from the grip to 6 s after |
| 383 holder cold | no holder dies from a Cold's cast to 6 s after it lands |
| 367 leap | each free grip of a hunter or mage bot meets its Disengage 781 or Blink 1953 before the Cold lands; not graded where it cast that spell in the 25 or 15 s before the grip |
| heal split | the fullest `sg.healer` split is the two-in-five raid share of the healers in it, n/a under two healer bots |
| tank heal | each healer bot on a stand walk (`sg.stand` `S`, `H`, `HT`, `M`, `S2`, `M2`, `MT`, `stage`, moved 1 yd in the last 0.5 s) within 38 yd of an untombed tank as its snapshot health drops under 50% notes `heal` or moves under 1 yd within 1 s, or the tank is back over 50% first; unchained-held and beaconed healers not graded |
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
