# Sindragosa

Boss id 11, trace slug `sindragosa`, prefix `sg.` ([README](README.md)). Code `src/Ai/Raid/ICC/Sindragosa/`: stems
`Sindragosa`, `SindragosaDrakes` and `SindragosaGauntlet` (a definition each) and `SindragosaAdds` (what the drakes and
the gauntlet share). Core: `boss_sindragosa.cpp`. Her gauntlet and her two drakes close the page.

## Mechanics

She is summoned once Rimefang and Spinestalker die, flies in, lands at (4419.19, 2484.57) and pulls the zone;
`IN_PROGRESS` from her `JustEngagedWith`, Berserk at 10 min. Combat reach 18.75, so her melee reaches 21.6 yd from her
centre; no taunt diminishing returns. Ids are 10N/25N/10H/25H, one id for all four when no spelldifficulty row exists
(none in the world DB either). "Landing" timers restart at each touchdown. Radii are exact: a creature's or a player's
area spell on players adds no target size. Guides: the 25H video guide and its guild's assignment sheet (video, sheet),
an animated 25H video (animated), Warcraft Tavern (WT), Wowhead (WH), the gauntlet blog.

| Ability | Script | Guide | Bot |
|---|---|---|---|
| Frost Aura 70084/71050/71051/71052 | 3000/4500/4500/6000 Frost per 3 s within 80 yd, all fight | Frost Resistance Aura | frost resistance all fight, its aura from an Aura Mastery paladin where one can |
| Cleave 19983 | 10 s, then 10-15 s (13-15 s after landing); her victim and up to 9 neighbours; she parries hits from her front 180° | stand at her side; video: never in front, parries haste her | only her holder in front; melee 103° off her facing |
| Tail Smash 71077 | 20 s, then 22-27 s (19-23 s after her landing descent starts, 16-20 s after she touches down), 1 s cast; 11.25-18.75k and knockback within 20 yd of a point 20 yd behind her | stand at her side | no stand within 23 yd of that point; walks across it wait |
| Frost Breath 69649/71056/71057/71058 | 8-12 s, then 20-25 s (7-10 s after landing), 1.5 s cast; 27.75-32.25k/37-43k/37-43k/55.5-64.5k Frost in a 60 yd cone, 75° on 10N (`spell_cone` rows on 69649 and 73061) and 24° otherwise, plus anyone within 2 yd of her centre at any bearing (`IsWithinBoundaryRadius`); -50% attack speed and -15% run speed for 90 s, stacking | tank cooldowns, Frost Resistance; Hand of Freedom on the tank as the air phase starts | the holder alone in front; Hand of Freedom; tank buttons |
| Frost Breath 73061/73062/73063/73064 | last phase, same timer; 10 s debuff, no slow | swap to a Mystic Buffet-free tank a few seconds before each breath, or every 3 with cooldowns; WH: 1 tank with cooldowns and externals; video: swap every 3-5 stacks, a cooldown per breath above 5-6; animated: swap at 0-1 stacks just before each breath, a cooldown from 3 | swap as each breath's cast ends; buttons and externals by Buffet stacks |
| Permeating Chill 70107 | on every player, refreshed by 70109 every 5 s: 20% on a melee or ranged auto attack or melee-class hit on her for Chilled to the Bone 70106, no proc cooldown, 1000 Frost per 2 s per stack, 8 s refreshed | pause attacks at 5-8 stacks; video: fewer in the last phase, reset near 35%; animated: rogues clear them with Cloak of Shadows, melee hit tombs meanwhile | non-holders stop at 6, at 1 on the ground from 38%, at 4 in the last phase |
| Unchained Magic 69762 | 9-14 s, then 30-35 s (12-17 s after landing); 30 s on one healer and one caster DPS (10-man), three each (25-man); every spell cast stacks Instability 69766 (5 s, refreshed), whose expiry casts Backlash 69770/71044/71045/71046, 2000 Arcane per stack, on heroic to allies within 20 yd as well | WT 2-3 stacks, WH 3-5; heroic: leave the raid, DPS to the tail side, healers to the head side; video: carriers stop casting; animated: last phase 2-3 stacks, Divine Shield or Ice Block, free in the last seconds | spells held by stacks; heroic carriers on places of their own |
| Icy Grip 70117, Blistering Cold 70123/71047/71048/71049 | grip at 33.5 s, 35-40 s after her landing descent starts (32-37 s after she touches down); last phase 35-40 s after it starts, then 65-70 s after each Cold. Pulls everyone within 100 yd and in sight onto her, except holders of Tank Marker 71038 (her melee hit in the last 30 s); 1 s later a 5 s cast, 30k/35k/45k/60k Frost within 25 yd | everyone runs past 25 yd; video: the tank just past it and straight back; sheet: Aura Mastery or Divine Sacrifice on the first two last-phase Colds; the user: warlocks by Demonic Circle | a forced run past 25 yd by role |
| Frost Beacon 70126 (air) | 50 s, then 110 s after each takeoff while above 35%: passive, up 20 yd, to (4476, 2484, 248); 69712 then 69675 beacon 2/5/2/6 random players not Frost-Imbued or immune | WH: beacons 2 by 2 at the stair foot, each pair over 10 yd from the next, raid up the stairs; WT: 3 rows of 2 (10-man a triangle); sheet: two columns of three 10 yd apart | three pairs north of L (10-man one), everyone else staged on the balcony |
| Ice Tomb 70157 | 7 s after the beacon: 15.6-16.4k Frost and a stun on the target and everyone within 10 yd, other beacons included, then tomb 36980 (38320/38321/38322, 113k/453k/113k/453k in the DB, 652,626 in 25N and 25H traces) with ice block GO 201722 blocking sight; inside, 69700 cuts Frost damage by 99% until the prisoner gives an attack order; Asphyxiation 71665, 8% max health per s, after 22.5 s, about as the 4th bomb lands | stay 10 yd off a beacon; a pair takes 2x16k; HoTs on beacons; damage tombs to 20%, break them after the last bomb; video and sheet: Aura Mastery or Divine Sacrifice per tomb set, alternating two paladins | air tombs worn but none broken before the 4th blast, then all at once |
| Frost Bomb 69846, 69845/71053/71054/71055 | from the far station (4525.6, 2485.15, 245.1), 49.6 yd from the near one where she beacons, 7 s after the beacons then every 6 s, four per air phase: a 1 s cast drops marker 37186 (aura 70022) at a random point x 4350-4425, y 2450-2525, 3 yd off ice blocks; 5.5 s later 23.6-26.4k/23.6-26.4k/188.5-211.5k/188.5-211.5k Frost to everyone in its sight. She flies back 5.5 s after the 4th cast, 1 s before it lands | hide behind a tomb | 3.5 yd behind a tomb on the marker's far side |
| Mystic Buffet 70128, 70127/72528/72529/72530 | last phase, from 35% (latched; reached in the air, from touchdown), no more air phases; every 6 s +10/15/20/20% magic damage taken per stack, 8 s, to everyone in sight by GO models only; a player melee-attacking her within melee range is always hit | hide behind a tomb at 3 stacks, auto attack off; video: healers at once, the tank in sight; animated: healers take turns so one reaches the tank | behind the tomb for each cast, not from a stack count |
| Frost Beacon 70126 (last phase) | 7-10 s in, then 18-22 s: one random player within 80 yd who is not her victim and has no Tank Marker | WH: the tomb on the outer circle 25 yd off her, alternating sides, away from the melee; break the previous tomb once the next exists, within 20 s; video: damage the current tomb, finish it as the next lands; Divine Sacrifice and Hymn on the first two tombs; animated: just outside Blistering Cold, alternating | one spot 19 yd off her, between melee and ranged; the old tomb broken about 4 s before the next lands |

Cloak of Shadows, Divine Shield and Ice Block purge Chilled to the Bone, Unchained Magic and Instability; a purged
Instability casts no Backlash, which only its expiry does.

The core casts Unchained Magic every 30-35 s and beacons every 18-22 s in the last phase; the real server 80 s and about
16 (two 25H kill videos, Deadly Boss Mods, BigWigs), so ours silence three to four times the healing. Unreported; no
local change to suit the bots.

## Phase

`IccSindragosaPhase(bot, boss)` reads her script's state and publishes `sg.phase`: `air` while in combat and passive
(takeoff to touchdown), `last` at 35% or under on the ground, else `ground`. She comes from guid slot 11, and every
predicate is false unless she is alive and the bot within 120 yd of L. For a bot within those 120 yd her stand row,
movement rule, spell mover and caster-form blocks and tick also run between pulls, the drakes' fight included. A wipe or
a kill resets the state; after a wipe she idles at L, out of combat, and no stand runs.

## Layout

She is held on her landing spot L, facing east (−y), her side to the balcony (x 4434-4474, 55 yd wide at x 4444-4454, 10
yd at its tip): the holder at T east of her, the raid on the balcony at her north flank (why: Decisions). During her
fly-in the holder walks to T, so she lands facing it and stays. Once the air tombs are let go it takes T again and the
free tank F, both round L, so she lands at L and chases a still tank.

**User call: the tank places and tank runs never change** (T, F, Tout, `free out`).

- **Her chase** (core `ChaseMovementGenerator`) stops 20.75 yd off a still victim, but she runs onto one that moves
  while she chase-moves, or that stands 20.75-21.6 yd off when she re-paths, as after every cast. So the holder stands
  still at T while she chase-moves at it or stands beyond her melee range, and T sits 18 yd out: her chase stop less the
  2 yd the stands may lag her. She stops only with him in her sight: behind an ice block she runs onto him, so a holder
  hidden by one goes to T instead of standing still.
- **Stands are polar from her latched spot** (θ from +x, north, toward +y, west; r in yd), latched again once she stands
  still 2 yd off it; round L through her fly-in and each air phase. S and H are ground: they stay where they are with
  her at L and move, once, only when she leaves S under 28 or over 36 yd off.
- **Off the floor**: a point over 1.5 yd off L's height (203.4). Off the balcony the floor check returns ground far
  below (z about −115), and a lower step at (4437.1, 2445.2) lies at z 199.5. Before the checks read height 329 bots
  died below the balcony in 117 pulls. Her snapshot z reads up to 3.4 yd over the floor, so it is no floor height. Not a
  navmesh raycast either: a bot's raycast skips a spot with no navmesh within 3 yd
  ([pitfalls](../../engine/pitfalls.md)).
- With no floor at a stand it takes the spot 2 yd short of the edge on the way out from her.

| Stand | θ, r | At L | Who, and what bounds it |
|---|---|---|---|
| T | 270, 18 | (4419.19, 2466.57) | the holder; the swapper once a last-phase breath's cast ends |
| F | 320, 14 | (4429.91, 2475.57) | the free tank but the swapper: on the melee side toward her head, 14 yd off T, out of her breath and Cleave |
| Tout | 270, 27 | (4419.19, 2457.57) | the holder's Blistering Cold run |
| free out | 300, 27, turned toward her tail off the floor | (4432.69, 2461.19) | the free tank's Cold run from over 4.5 yd off her |
| M | 13, 17 | (4435.75, 2488.39) | melee: 103° off her facing, 23.2 yd off the Tail Smash point |
| S | 0, 30 | (4449.19, 2484.57) | ranged DPS until the last phase, their Cold run, the warlocks' circles |
| H | 348.3, 29.6 | (4448.19, 2478.57) | healers until the last phase and their Cold run: 38 yd or less off Tout, out of her 25 yd |
| step | her bearing to the bot, 27 or its own range if farther | (4445.50, 2490.64) from M | melee DPS's Cold run |
| escape | nearest of 0, 30; 20, 30; 40, 31 | S; (4447.38, 2494.83); (4442.94, 2504.50) | any other tank's Cold run |
| last-phase tomb spot | 338, 19 | (4436.81, 2477.45) | every last-phase beacon: 12.2 yd off M2, 12.3 off S2, 15.4 or more off HT, 20.7 off T, but 7 off F and 8.2 off MT |
| S2 | 12.3 off the tomb spot on T's side, 24° off her line through it, on heroic turned up to 54° until 21.8 off the far shadow | (4445.35, 2468.60), heroic (4444.71, 2468.03) | the last phase's ranged DPS and raid healers, their Cold run and circles: in her sight, 6 yd from the shadow |
| M2 | 20.5 off her, 12.2 off the tomb spot, on M's side | (4439.10, 2489.43) | the last phase's melee as a tomb lands |
| MT | 3, 19 | (4438.16, 2485.56) | those melee, chilled ones too, in reach of her and the newest tomb until 3 s before the next lands: 93° off her facing |
| HT | 324.5, 34.4, on heroic pushed 21.8 off the far shadow | (4447.19, 2464.57), heroic (4444.92, 2464.41) | the last phase's holder healers and their Cold run: S and H never see T past its tomb |
| melee hide | the tomb's bearing from her +3°, 4 yd past it | (4440.94, 2477.08) | melee behind the newest last-phase tomb |
| ranged hide | from S2 the first yard out of her sight and one more, at most 9 yd behind the tomb; heroic drawn in until 21 off the far shadow | (4445.15, 2474.08) at the farthest | ranged DPS, raid healers |
| holder healer hide | −3°, 9 past it, heroic drawn in the same way | (4444.57, 2472.74) | the holder's healers, T and Tout in sight |
| Cold's shadow | +3°, 9 past it | (4445.66, 2475.45) | the last-phase Cold's `tomb` run, 28 yd off her |
| far shadow | 51 to 47 along her line through the tomb, 0.5 beside it on M's side | (4466.66, 2465.93) | heroic: a last-phase healer carrier |

**What a tomb hides.** With ice block GO 201722 placed 27-28 yd off her (display 9244, scale 1.5, four rotations), every
spot 2-5 yd behind it within 1.5 yd of her line through it is out of her sight, 2.5 yd off that line depends on the
rotation, and 3 yd off sees her. The hides above are out of it for six rotations and eyes 0-12 yd up. The shadow widens
behind the block: with the tomb at 20 yd about 4 yd across at 28-33 yd from her, 10 at 45-51, so the far shadow is
hidden in all four rotations.

**Heroic carrier places**, z 203.38, with her at L: healers 1 and 3 share (4444.19, 2454.57), the only place within 38
yd of T (27.7); 2 (4472.94, 2484.57); damage dealers 4 (4442.94, 2509.57), 5 (4464.69, 2464.07), 6 (4464.19, 2504.57),
34.5-50 yd off her. They lie 21.8-22.6 yd apart, 21.5 or more off T, M, S, H and F and 24 off the Tail Smash point. A
place under 21.25 yd off a spot the raid uses gives way, up to 5 yd and on the floor, else it stays, fouled.

In the last phase 1 is healers' alone at (4430.49, 2445.16), 24.2 yd off T and 16° off her breath line; the far shadow
stands in for 2; 3 is healers' at 2's old place, (4473.52, 2486.30), in her sight; 5 joins 6 at (4463.74, 2505.45); 4
gives way to M2, (4443.13, 2510.55). From the far shadow (48 yd off T) and 3 (58) healers reach only the raid. With no
floor in the far shadow (her about 13 yd east of L) 2 stands again for one healer, 3 is shut and 5 keeps its own place.

**Air phase**, z 203.38: everyone not beaconed stages at (4453.0, 2484.57). Three beacon pairs, partners 3 yd apart: P1
(4426.0, 2479.57), (4426.0, 2482.57) nearest her, then P2 (4438.0, 2487.57), (4438.0, 2490.57) and P3 (4438.0, 2471.57),
(4438.0, 2474.57) side by side behind it; 10-man P1 alone; 25N's five leave one alone. Pairs sit 13 yd apart (10, a yard
of parking each and one spare), 23 or more off the Tail Smash point, 14.7 off T, 15.3 off the stage and 53° or more off
her breath line, clear of the 10N 75° cone. A partner takes its partner's hit too (2 x 16k) but one tomb, since 70157
skips a unit already carrying it. Bomb markers land south of x 4425, so hides fall between P1 and the stage.

Reach from the floor, after both combat reaches (18.75 + 1.5): at the beacon point (4476.0, 2484.4, 247.9) a 30 yd spell
reaches her within 23.2 yd across (the stage 23.0), a 40 yd one within 40.6; at the far station nothing on the floor
does, and she stays there through all four bombs. So damage on her in the air comes as she rises, beacons and lands.
Frost Aura reaches 81.5 yd from the far station (radius plus the target's size), the stage is 83.7 off.

## Duties

What each duty is for, what was tried and what must not change. How a duty works is in its file under `Jobs/`, the
stands and walks in `Jobs/SindragosaWalks.cpp`, the order of the state's work in `State/SindragosaTick.cpp`, the vetoes
in `SindragosaDefinition.cpp` and `Classes/SindragosaMultipliers.cpp`. **User call** marks a choice only the user
changes; a number is the plan decision a `--guide` line is named by.

A 200 ms scan finds tombs and bomb markers, duties run every 250 ms, then per bot one walk wins, highest first:
Blistering Cold, splash, bomb hide, beacon, buffet hide, unchained, stand. A walk whose spot moves, or that takes over
from another of hers, must go out at once: the move gate otherwise held it for seconds, up to 4.3 s on the wrong walk.

Nitro Boosts (+150% for 5 s, 3 min cooldown, 1-3 a fight; no guide names them) go only on a Cold run, beacon walk or
bomb hide that would arrive less than 0.5 s before its hit: where a run decides a death, never on a stand, unchained,
buffet or splash walk.

### Tanks

- **The holder** is her victim when a group tank, else the last holder while alive and untombed, else the main tank,
  else the first untombed bot tank. It taunts her back off a non-tank and off a tombed tank: a taunt that skipped any
  tank victim left her swinging at a tombed holder in 15 of 60 pulls. Generic taunts stay blocked.
- **The holder taunts her in the last 15 yd of each descent onto L**: the core suppresses the threat of a tank it saw
  stunned in a tomb, and only that tank's own threat or a taunt lifts it. After 5 of 23 air phases that tombed the
  holder her first swing went to a ranged damage dealer and killed it, against 1 of 157 others. She has no victim as
  she descends, so a rule that waits for one never fires.
- **Stance**: from her fly-in warriors take Defensive Stance and druids bear form, which Taunt and Growl need. Without
  it the design with both failed the opening in 18 of 20 pulls.
- **HoTs and shields on both tanks through her fly-in**, every difficulty (**user call**): a 59k warrior took two 33-39k
  swings in 1.6 s before any heal landed. Sacred Shield goes on the first tank only, since a recast moves it.
- **The free tank waits at F, off her** (no target, auto attack off; **user calls** 293, 298, 357), on the ground and
  between last-phase swaps. At M each turn of hers onto it swept breath and Cleave through M and S (104 breath and 52
  Cleave hits on non-tanks in one 25H window); her front flank was tried too. With no damage of its own it can't pull
  her off the holder, but on a holder death she takes the top damage dealer until its taunt lands. It is held only until
  elected: held, the swapper's attack would stop as its taunt lands.
- **The brake** (90% of the holder's threat until 80%) runs in air phases too, since her threat carries into the
  landing. A rogue's Tricks of the Trade goes to a tank alone in the first 45 s: the holder stands 27 yd from the melee,
  past its 20, so every rogue gives it to the strongest melee. Held for 15 s only, all came at once as the hold ended:
  56 of 60 targets had to brake within 9 s, and in 8 of 30 pulls she turned to one at 0:18-0:21; from 0:30 on 4 of 50
  braked and she turned to none.
- **No Intervene**: the free warrior tank charged 25 yd to a melee she had turned to and brought her Cleave with it, 8
  dead.
- **No damage dealer stands in for the swap** with one bot tank: her swings are about 29-40k raw on 10N and 56-77k on
  25N every 1.5 s with parry haste (creature damage scales with attack time), 15-21k and 30-41k through a damage
  dealer's armor for a whole breath cycle. The lone holder gets externals by stacks instead (WH).

### The last-phase swap

- **As each breath's cast ends** (**user call**, 357, over WT and WH, a Buffet-free tank before each breath), so the
  breath hits one tank: 16 s after it 7 of 744 breaths still hit both tanks. The early taunt brings about 4 Buffet
  stacks into the next breath rather than 2. The user lets the taunt move to 8-10 s after the breath if holder deaths
  rise.
- **Taunted only from within 1.5 yd of T**, so she doesn't turn: swappers that taunted from M or mid-walk turned her
  breath onto the raid (about 77 hits in 6 pulls). From 5 yd she still turned 10°, and place 1 lies 4° outside a straight
  cone: 6 of 120 first last-phase breaths were cast right after such a taunt and killed 4 healers there, the other 114
  hit only tanks.
- **At 2 Buffet stacks or less** (**user call**, over 1), after the video: holds of at most 31 s, handed over at up to 5
  stacks, taken at 0-2. A free tank at 2 sheds first (399), taken once clean, only while the holder has 4 or less and a
  tomb stands with nobody beaconed or the next lands within 2 s: early holds begun at 0-1 stacks lost their tank 5 of 62
  times, at 2-3 9 of 13. Shedding takes 4-10 s.
- **A hurt taker waits**, under 75% health while the holder has more, up to 8 s after the breath: of 25 such swaps 13
  takers died within 15 s, of the other 135 15.
- **A missed swap goes back to F** and isn't tried again before the next breath: a taunt's 8 s cooldown outlasts the 4-9
  s left, and the holder's cover takes over.
- **The free tank hides behind the newest tomb** (**user call**) for each cast it covers, clean or not: a clean one left
  in sight took 72 of 81 casts, and only 68 of 133 swaps went to a tank without a stack. While a beacon is out it waits
  13 yd off that beacon's spot, just outside the splash: walking only once the tomb stood it arrived 9-10 s late and the
  swaps stalled.
- **No taunt from behind a tomb**, as the animated guide does: ours needs sight of her, which the tomb blocks, and would
  pull her toward the raid's side.

### Holder externals and tank buttons

- **An external** (Pain Suppression, Guardian Spirit, Hand of Sacrifice, all 8 s or more, one at a time) goes on the
  holder: from 1.5 s before a ground Blistering Cold lands until 4 s after; 8 s from her first landing; in the last
  phase from 18 s after a breath or through one while no swap relieves it, at 5 Buffet stacks, at 3 on a warrior or
  druid with no button ready (**user call**); and under 35% health (**user call**, 399), then from a silenced carrier
  too. An external lay ready at 43 of 53 25H holder deaths, mostly on a silenced healer. Replayed, one pressed at 35%
  still ran at 17 of 55 deaths, at 40% 13, at 50% 6.
- **After her first landing a ground Cold gets an external or tank button only once the holder is under 50%**: the last
  such Cold lands some 10 s before the last phase. Spent on every one, 41 externals and 21 tank buttons in 30 25H pulls,
  they left Pain Suppression ready in 7 of 29 last phases and Guardian Spirit in 4, and 7 of the 8 first tanks to die
  there missed at least one. The 10 later Colds without any cover killed nobody; the holder fell to 11% in one and
  stayed at 47% or more in the rest.
- **Who presses** (**user call**, 432, 448): a priest; under 35% a holy paladin without Unchained Magic; a retribution
  paladin without it; the other holy paladins; a retribution paladin carrying it. A Hand takes 30% of the holder's
  damage for 12 s and needs its paladin at 50% health. Within 13 s it cost 8 of 42 holy paladins their life in the last
  phase, 2 of 41 retribution ones, and one of these was ready at 32 of those 42.
- **A paladin under Unchained Magic needs 80% health for its Hand**: 7 of 15 cast there cost the holy paladin its life
  within 13 s, 1 of 27 without. The floor refuses 10 of the 15, 5 of the 7 deaths among them, and a retribution paladin
  was ready at 7 of those 10. At 85% hardly any is left, against 399.
- **The holder drops a Hand of Sacrifice once its paladin is under 50% health and 20 points below him**, he himself at
  50% or more. Replayed over 83 last-phase Hands it cuts 52, 5 of the 10 that cost the paladin 1.5-8.6 s early, and no
  holder fell under 35% in the time cut. At 30% it cut 16 and 1 of the 10.
- **One held back only by the global cooldown is owed too**, after any ready at once, and pressed as it ends: Hand of
  Sacrifice and Pain Suppression are on it, Guardian Spirit is not. A retribution paladin's keeps its turn above, as it
  strikes every 1.5 s and was seldom ready as the owner was picked: 6 of 11 dips under 35% with only its Hand left got
  it within 1.5 s, 2 never.
- **Pressing one outranks every walk**: a walk takes each tick, and Hands owed on one came 1.4-2.4 s late.
- **Last-phase Guardian Spirits are the holder's alone** (**user call**), and from her 45% on: class actions put 11 of
  23 25H ones on damage dealers and healers, and 7 in 60 pulls at 35-40%, away for the whole phase. A discipline
  priest's Pain Suppression on itself stays: 11 of 12 priests lived on by 30 s or more.
- **Tank buttons from 3 Buffet stacks** (animated, over the video's 5-6): breaths at 3-4 stacks killed their tank 7 of
  24 times, at 0-2 8 of 47. Magic buttons such as Anti-Magic Shell count on a breath, physical ones only as a ground
  Cold lands and her swings resume. The holder's button is saved for the Cold, not her first swings: no tank died in the
  first 25 s of 60 pulls.
- **A new last-phase holder over 5 yd from T drops the heal it is casting**: a paladin stood 2.5 s in a Holy Light with
  her on the way to him.
- **Hand of Freedom** on tanks carrying Frost Breath in the first 6 s of an air phase, and on the holder at 3 breath
  stacks (WH).

### Blistering Cold

- **The holder steps 27 yd out along her front and waits there for her** (the video steps back at once so she stays):
  the core chases the moment her cast ends. She drifts about 6 yd east per Cold, Tout less her chase stop, and the tank
  and melee stands follow.
- **The free tank has a run of its own** toward her head: Icy Grip skips it under her Tank Marker and its own stand
  action can cut the grip's jump short, and on the way to the escapes it crossed her front and stood 20 yd out as the
  Cold landed.
- **Melee run along their own line to 27 yd** (**user call**, 366), not to fixed escapes. **Ranged and healers go to S
  and H and stay there** (**user call**, 383): round her latched spot the stand moved with every Cold, and 75-85% of
  ranged DPS walked after it though she was still about 30 yd off S. Healers have their own place because Tout is 40.4
  yd from S; from H the holder was within 38 in 89-96% of ground Colds.
- **No healer place across her breath line**: runs to one ended with at least 9 healers dead to Cleave as they walked
  back across her front.
- **Warlocks leave by Demonic Circle** (**user call**, 338), on S or S2, cast before the pull, again once it expires (6
  min) or the stand moves. Never to a circle within 26 yd of her or in a beacon's or tomb's splash, nor with Unchained
  Magic; then the warlock runs.
- **Gripped hunters Disengage and mages Blink** (**user call**, 367), only onto a clear landing and never with Unchained
  Magic, whose Instability the cast stacks. **Always toward the dodge spot** (**user call**, 382): the walk must end
  before the bot turns, since 49 of 472 Disengages took its facing, flew back through her, and 41 landed in the Cold.
- **In the last phase, with a tomb up, everyone but tanks and beacons runs behind the newest one** (**user call**, 385).
  The block does not stop the Cold (70123 ignores line of sight), but one walk dodges it and sheds Mystic Buffet, and
  Icy Grip skips whoever is out of her sight. A heroic carrier holding Instability doesn't go there, and the holder's
  healers only when hiding there or stacked, else to HT.
- **The frost aura paladin steps out like other melee**: Tout stays within its aura's 40 yd.
- **`AvoidAoe` is blocked**: it flees a few yards at most, against the forced runs.
- **Escapes skip a tomb's block and a beacon's splash while another is clear**: a run that paths round either costs more
  than a longer one.
- **The holder must survive the first Cold** (**user call**): tank healers load it with HoTs before the grip, then the
  external and its own button. No Frost Resistance Totem: it is party-only, and no shaman bot dropped one.

### Tail Smash

The zone is 23 yd round the point 20 yd behind her live facing, the smash timed from her last cast. **A walk that would
cross it waits** until the smash has gone or is 6 s overdue, and a bot inside steps out; only a splash, bomb hide or
beacon walk goes first, and the holder, swapper, a bot holding Instability, beaconed or tombed ones and bots in the air
phase never step. Waiting beats skipping carrier places: every damage dealer place's walk from S crossed the zone, and
about 210 of 230 25H hits fell on walking carriers. A smash due during a Cold cast comes as it lands, which hit carriers
standing inside. Splash dodges keep out of the zone while a smash is near, and the far exit counts only if reached
before it: 22 of 51 hits followed such a dodge. **User call**: 25H hits are a botched mechanic, fixed without asking.

### Unchained Magic

- **Instability a carrier may stack before it holds every spell until it drops**: 3 on the ground; in the last phase
  healers 4, normal damage dealers 2, heroic ones none; free under her 5%, on heroic but for Icy Grips. The sheet's 3
  stacks and five healers won over the video's silence and seven healers; **user calls**: 2 on normal, silence for
  heroic dealers, five healers stay at 25H.
- **Normal needs no places**: its Backlash hits only the carrier (0 of 5218 casts hit anyone else).
- **Heroic carriers stand on places 21.5 yd apart** (**user call**, 368), off every raid spot; no five fit at 23. Tried:
  rim nodes 7-11 yd apart, where each Backlash hit 1-3 carriers; grid nodes picked live, which put damage dealers on the
  platform south and west of her, 8 splashes a pull. Damage dealers' lie within 50 yd of her, since a 30 yd spell plus
  both combat reaches is 50.25.
- **The place is picked once, by where Instability will drop**, and kept: about 70 of 81 25H hits on others came from
  re-picks whose walk led through the raid. Replayed, the one pick had 103 players in reach instead of 459. A carrier
  holding Instability with nobody within 21.5 yd waits where it stands while its walk would pass a non-carrier.
- **Everything stops 6.5 s before her earliest Icy Grip until the Cold ends** (**user call**): the grip pulls carriers
  into the raid, and Instability lasts 5 s. Also through air phases, and from 37% to the last phase's start (**user
  call**, 414), whose first 5.5 s otherwise saw 1.8-3.1 hits on others a pull.
- **In the last phase healer carriers, and every heroic carrier under her 5%** (**user call**, 432, over 244's free
  casting), **stop from 5.5 s before the earliest grip until its Cold lands**, waiting for its cast 19 s after that
  time at most: a beacon pushes a grip due within 8 s to 8 s on, and 6 of 84 Colds landed over 13 s past the earliest
  grip, all but one within 18. Casting freely, 16 25H pulls with such a grip lost 14 players to Backlash before its
  Cold landed. A save on a holder under 35% still goes out.
- **A carrier keeps its place at takeoff** until Instability drops (**user call**) rather than splash the stage, and
  **waits there for the next cast** once its Unchained Magic runs out (**user call**, 383): 240 of 520 were picked again
  within 6 s, after 34 yd of walking to S and back.
- **In heroic's last phase healer carriers heal from places** (**user call**, 399). Silent, they spent 48% of it healing
  1.2k a second each (13.7k free), and per 1000 s the holder died 45 times with one healer able to heal it, 13 with two,
  3 with three. Place 1 heals the holder and goes first, then the far shadow, then 3.
- **One carrier a place while places last** (**user call**, 409, over 407's shared far shadow): alone it casts to 4,
  with another within 20.5 yd to 2. In a shared far shadow they were silent 82% of the time at 3.1k healing a second,
  alone on 2 45% at 6.4k. Sharing still beats silence once none is free: Backlash is about 1.7k a stack and player hit,
  a heal 13k.
- **No other healer has line of sight to place 1**: of 826 heals cast past a carrier there under 65% health none went to
  it, elsewhere 1 in 6 did. Silent there, healers died 15-17 times per 1000 s, silent elsewhere 4. A stop at 3
  Instability by health saved only 2-4 of 31 in replay, and moved into sight the place would be within Backlash of T. So:
  - A carrier on it heals itself, before Beacon of Light and any heal or buff on others, when the next Backlash would
    leave it under 60%: the 5 s until Instability drops cost 45-55% at 3 Buffet stacks. A holder under 60%, or a tank
    the next hits would kill, still comes first.
  - The carrier with the fewest Buffet stacks picks first, and it is never left empty for health. Carriers at 70% health
    or more first saved nobody: 23 of 154 stays ended in a death, 22 of 162 without.
  - Stopped for a grip, a beacon or its stacks, it goes back to the raid once Instability is gone. Nobody walks out to
    any place in the last 5 s before a grip's stop.
- **Healers carrying it cast no totem but Mana Tide, and no Divine Favor**: each is a stack that heals nobody. Place 1
  lies over 30 yd from the raid's totems, where the class code drops the set anew, so shamans went silent on four totems
  and the raid lost its own. Totems wait for the end of a healer's walk too.
- **Healers pick by the health left after Backlash**, not by health: they healed players at 50-65% beside a carrier at
  40% about to lose 30%. At 85% health or more Backlash is left out, here and for place 1's self heal: at 4 or more
  Instability a full carrier would otherwise come before hurt players.
- **From 3 Buffet stacks a carrier in her sight gives its place up** and sheds, once a tomb is up and nobody beaconed:
  30 s out is 5 stacks. The far shadow is hidden, so nobody leaves it for stacks.
- Places on the holder's far side (195°/30, 234°/39, 252°/44) are clear too, but 7-9 s across her breath line from the
  hide: rejected.
- **Heroic damage dealers without Instability stay with the ranged** in the last phase (**user call**, 414): they cast
  nothing there and hurt nobody, yet walked 40 yd out and back across the tomb spot. They go out from 7%, since under 5%
  they cast freely and would burst among the ranged, and the 44 yd take 6 s, longer than Instability lasts.
- **The far shadow's carrier stops only for someone within 20.1 yd**, not 21.5: hiders at the edge of the tomb's shadow
  stand 20.0-20.3 off and silenced it 39 s a pull. The hides keep 21 off it, because Backlash still hits at 20.0 and
  with her 6 yd east they lay 19.4-20.0 off (84 of `0cbe79887`'s 173 hits from there above her 5%).
- **Divine Shield or Ice Block once in the last phase** (**user call**, 244), as a purge casts no Backlash; Ice Block is
  cancelled at once. Not while beaconed, tombed or under her Cold cast. A holy paladin holds Avenging Wrath from her 45%
  until then, at the latest to her 5%: it locks Divine Shield for 30 s, and cast 5-20 s before the phase it delayed 14 of 29 purges
  by 11-52 s.
- **Free casting starts under 5%, not earlier**: from 8% to the kill took a median 42 s, and 49 carriers died to their
  own Backlash there in 30 pulls.
- **Stopped casts are cut from the duty pass, every 50 ms in the last phase**: a bot mid-cast runs no tick, and a cast
  ending up to 0.5 s after Unchained Magic landed began 22 of 276 windows with Instability.

### Chilled to the Bone

Non-holders stop at 6 stacks (WT, WH 5-8), at 4 in the last phase, and at 1 on the ground from 38%, so the 8 s aura is
gone by 35%. A rogue at its stop casts Cloak of Shadows and keeps attacking (249, the user's assumption). In the last
phase chilled melee wear the newest tomb meanwhile (248): Chilled procs only from her.

### Beacons, splash and bombs

- **Pairs in a triangle between L and the stage** (**user call**, 336, over the sheet's two columns and WT's three
  rows), so cleaves and area damage reach both tombs of a pair.
- **A non-beacon keeps 12 yd off a beacon or its spot** and walks to 13.5; a stand walk that would pass within 12 waits
  rather than route round. Only a walk to the stage may detour, checked by its navmesh path: a floor raycast failed
  every detour across the lower step, and 19 of 20 25H Frost Bomb deaths in a window were healers left waiting there.
- **In the last phase the dodge starts at 11 yd**, 10 plus one, rather than the places moving out: over 700 pulls the
  splash hit one standing bot beyond 10.1 yd, and places a yard farther out lengthen every hide. So every last-phase
  stand but MT keeps 12, the dodge's 11 plus the yard a bot may park short.
- **A beacon is a hazard only where it will freeze**, its spot or as far as it gets, never where it is now: half the
  last phase's splash dodges were from one walking past, who froze 10.5 yd or more away.
- **One tomb pair a bot for all four bombs** (**user call**, 451, amending 142's new spread at each bomb), dealt once every
  frozen player has his tomb, which spawns 0.5 s after the freeze. Tanks and melee go evenly over the pairs, counted per
  tomb, so a tomb without a partner gets half as many; the ranged even out the rest. Healers take the nearest pair: any
  two hides of one bomb lie within 23 yd. Dealing anew at each bomb made a damage dealer change pairs 1.14 times an air
  phase, a 2 s walk each.
- **The deal ignores the time to the first blast.** P1's hides lie 24 yd off the stage, 3.4 s and the 1 s margin with
  about 4.7 s left: dealt only when in time, P1 got 1 to 3 of 15 bots, kept half its health and fell last, 3.9 s after the
  4th blast. Sending the ranged to the nearest pair starves it further.
- **A bot without a hide at its pair in time takes the nearest and returns with the next marker**; made its pair for good,
  that hide emptied P1 too. Only a melee damage dealer changes pairs, once, when its own is worn and another is not.
- A tomb within 3 yd of the marker doesn't count, and a hide must be reached 1 s before the blast. Of a pair's two hides
  the one clear of the partner's ice block goes first: 6% of the bots at a 25H blast stood in a block.
- **Hide spots are checked by a navmesh raycast from the tomb**, not from the bot, which fails along the floor's edge;
  never under 2.5 yd from its centre, which is inside the ice block.

### Air tombs

- **Every air tomb stands until the 4th Frost Bomb blasts, then all break at once** (**user call**, 356 and 359). 53 of
  58 25H deaths to that bomb in one window stood behind kept tombs that broke before it. Tried: breaking spares from the
  3rd blast and keeping two or three; a 20% floor, which left the median tomb at 38% as the hold ended.
- **A model of each tomb's incoming damage holds them** (`SindragosaTombModel`): what every cast, DoT, swing and pet
  will still land before 0.4 s after the 4th blast, against its health. Floor gates on aimed damage alone broke 62 of
  387 25H tombs early to splash nobody aimed (Blade Flurry, Chain Lightning, Consecration, traps), DoTs and procs.
- **Its floor, 10% (15% on 10-man, whose 113k tomb takes a bigger share per hit), is lowered only while no tomb breaks
  early** (**user call**).
- **Not on Asphyxiation either**: it starts about 1.4 s before the 4th blast, and a prisoner freed then finds no hide in
  reach.
- **Ground area spells are aimed between tombs**: `PlayerbotAI::CastSpell` aims at a tomb's centre, inside its ice
  block, where the core's sight check for a point fails (24 of 24 lines in navprobe), so none had ever landed. An 8 yd
  spell at (4434.0, 2481.07) reaches all six. The core adds the tomb's 6 yd combat reach to any radius.
- **Personal burst goes on air tombs before the last phase** (**user call**, 299), only on one let go or with over 15%
  to spare, never on a last-phase tomb: 36980 is in the base gate's `personalBurstAdds`, so this strategy must hold it.
  No summons on a held tomb (Army of the Dead, Gargoyle, Mirror Image and the like): its floor can't stop them.
- **After the blast bots spread by health per attacker**; all on one tomb took a median 9 s.
- **Ranged and healers keep their place until the last air tomb is gone** (**user call**, 451). Let go with the tombs, 4
  in 10 ran 8.6 yd from the one they hid behind (class rows `flee` and Disengage), those ranged at 60% of the damage of
  the ones who stayed. In place they can't walk into sight, so their pick needs a tomb in sight.
- **A hunter shoots a tomb outside Auto Shot's minimum range**, about 13.8 yd off a tomb's centre, while an open one is in
  sight. Its own pair never is: 12.8 s of the 23 s to the 4th blast went to melee swings.
- **Once she lands melee keep breaking air tombs until every prisoner is out** (**user call**), any 40° or more off her
  line to her tank and over 10 yd from it, nearest first. Her back half only left P1 and P3 to the ranged. The line runs
  to her victim, not along her facing: she touches down facing south in 1 of 4 landings. A tomb under her body stays
  theirs: left to the ranged, its prisoner died after touchdown 35 times in 60 pulls (16 with melee on it), against
  about 10 breath hits at her centre.
- **A tombed bot gives no attack order**: `Unit::Attack` strips the attacker's auras that forbid attacking it, and 69700
  is one, so the shared `dps assist` took the shield off about a sixth of the prisoners, all healers. In a last-phase
  Cold 36 of 44 prisoners took nothing; the 8 hit all died.
- **No bot enters a tomb's ice block** (**user call**, 358, reversing a healer inside each): a player can't. The core
  drops 69700 as Asphyxiation starts, but the block hides the prisoner both ways: healer casts came only from within 2.3
  yd of the tomb's centre, but one at 3.3. A prisoner in sight is still healed first (300). Prisoners live by tombs
  broken in time, beacons by shields and HoTs before the tomb.

### The last-phase tomb

- **One spot for every tomb** (**user calls**, 384, 388, 420, over WH's and the animated guide's alternating spots 25 yd
  or more off her), 19 yd off her between melee and ranged, so a hide is a few steps: with two spots 27-28 yd off, hides
  started 14-22 yd away and every role moved 33-36% of the phase. The guides alternate so a tomb freezes nobody still
  hiding; ours come every 18-22 s. The user's fallback is two spots again if that freezes others in 3 of 30 pulls; the
  next two builds had 3-6 of 30, and 420 kept the one spot.
- **The old tomb breaks about 4 s before the next lands** (388), its break timed by the raid's free damage and a 21 s
  gap between tombs: 20 made it early. The prisoner needs the time to get 12 yd off the spot.
- **Only the newest tomb is held, at 40%** (**user call**), older ones break even with a hider behind them. At a 20%
  floor what had already landed broke it about 12 s after landing, a median 3 hiders still stacked. Tried: 20 points
  more for a tomb hiding a stacked bot, which stranded half as many hiders but raised last-phase 25N Asphyxiation from
  72 ticks to 340; 10 points stranded them in 33 of 57 pulls and still gave 189.
- **DoTs and lasting area spells on it stop at 65%, not at any health**: barred throughout, they held hunters,
  retribution, balance, shadow and warlocks to 35-60% of their damage on her. Area spells that hit at once stop at 50%:
  the tomb's 6 yd reach counts, so the earlier line held them on her too, from 5 s after a landing.
- **Melee slide to MT once the tomb stands** (**user call**, 420, asking why they step back rather than aside): in reach
  of her and of the tomb until 3 s before the next lands. Before, melee had neither for 35% of the phase. Little of the
  gain is cleave, since an 8 yd spell reached the tomb from M2 too. Whoever hides or is chilled wears the tomb; other
  ranged stay on her but for the tomb hands the break still needs.
- **The far shadow stays 0.5 yd beside the tomb's line**: 5 beside it costs carrier place 3.
- **No Killing Spree while a last-phase beacon is out**: it jumps the rogue onto a tomb within its 10 yd for 2 s, which
  MT always is, and left 2 of 7 bots frozen without a beacon; a walk begun during it is never issued again
  ([pitfalls](../../engine/pitfalls.md)).
- **Every last-phase walk keeps out of the next splash** (**user call**, 414), carriers', the free tank's and melee's
  too: they stepped in, dodged out and walked back in, up to 24 times a beacon.
- The hold stops a hiding bot's auto attack but **clears no healer's target**: the shared `dps assist` sets it back at
  once, and the two would take every tick a hiding healer could heal in.

### Mystic Buffet hides

**Bots hide for each cast, not from a stack count** (**user call**, 407): she hits whoever she sees at the instant of a
cast, every 6.0 s, and stacks run out 8 s after the last hit wherever the player stands. Hiding from 3 stacks took 8-12
s a trip and still left 68% of ranged seen at a covered cast.

- Ranged, healers, the free tank and chilled bots step behind the tomb 0.5 s before every cast it covers. **Melee from 2
  stacks**, as one missed cast clears them all and their trip is the longest; from 3 is the way back if she dies too
  slowly.
- **The clock is her own aura's timer** (70128), never the last cast seen: a slow world update makes one cast late, not
  the next, so off the last cast 7-13% of casts came 0.3 s or more before the bots' time, at some with the whole raid
  still walking; off the timer under 1%.
- **A hide she sees is picked again once she has moved** 0.5 yd, 2 while still moving. A Cold or a holder's death moves
  her about 6 yd, and bots kept the place picked for where she had stood. The bots' sight check is Buffet's own (her
  script's filter: 0.7 of her reach, the ice blocks alone), so a parked bot hit means a stale place.
- No spell is started that would run past the step, and from 3 stacks a running one is cut for it, heal channels aside.
- Ranged stand beside the tomb, S2, 5-6 yd off its line and always in her sight, since 4 yd off depends on the block's
  rotation; the walk back to S was 18 yd, 29 times a pull.
- The holder's healers hide only where they still see him (WH), on his side, and stay there between casts; raid healers
  on the raid's (animated, the user). The holder and swapper never hide.

### Healers

- **Two in five heal the raid, the rest the tanks** (the sheet's 2 and 3), holy paladin and discipline priest first on
  the tanks; a carrier on a heal place stays out of the split, so its turns move nobody. A pick in this strategy, not
  the shared heal engine. Two healers split one and one.
- **Under 60% the last-phase holder's healers heal nobody else** (399): 39% of their casts went elsewhere, generic party
  heals ranking above the pick.
- **A healer walking to its stand stops for a tank under 50%** in its 38 yd (**user call**): the holder died at 0:03 to
  three 34-36k swings in 4 of 30 pulls while all five healers walked. It covers every such walk, where the scenario's
  start on S covers only the test.
- **Beacon of Light follows the holder** (**user call**, 423, over the class's pick, which keeps one tank): it had sat
  on him 65% of the ground and 48% of the last phase at 25H. While he is the one hurt, his paladin heals the lowest
  other hurt member whose heal the Beacon copies.
- **Heals are timed ahead of her hits** (**user call**, 415; [predictive tank
  healing](../README.md#predictive-tank-healing-raidpredictivehealingh)): 16 tanks in 12 of 30 25H pulls went from 60%
  or more to dead within 4 s. Replayed on 34 such deaths, answers to a killing hit alone save 25, one healer ahead 30,
  two no more. So one healer, and only in the last phase, to save mana. The breath's size held on 834 real ones: never
  over its top roll, 0.07 s after the cast.
- **A beaconed non-tank is healed first**, so it lives through its Ice Tomb hit.
- **The holy paladin keeps Judgement of Light on her**, recast in its last 6 s, above its raid heals and under a tank in
  danger, as a carrier too: it adds no Instability (none of 84). Up, it heals 5-7k a second of the 45k the last phase
  deals; the class's node at 27 lies under this boss's heal row, so it stood 43% of that phase.
- **In the last phase one retribution paladin judges Light, not Wisdom**, on every cooldown, while each holy paladin is
  dead, in a tomb or out of her sight (**user call**, 443 c): its own next judgement would replace the Light.
- **Healers cast instants as they walk**, the judgement first, carriers nothing else: a walk takes each tick, so free
  healers cast 0.31 times a second on one, 0.76 standing. Damage dealers without Unchained Magic get the ticks of a
  stand, Buffet hide or Unchained walk under way for their own rotation; Cold, splash, bomb, beacon and tail walks keep
  theirs.

### Raid covers

- **One paladin's Aura Mastery, else Divine Sacrifice**, on every air tomb set, the last phase's first tomb and every
  last-phase Cold (video, sheet): Aura Mastery first, so the 2 min cooldowns alternate over 110 s air phases. A priest's
  Divine Hymn on the last phase's first two tombs. Later tombs get no paladin cover, which stays for the Colds. Never
  dealt to one with Unchained Magic.
- **A spare Aura Mastery once in the last phase**, when the raid's average falls under 55% (the sheet's extra one on
  call).
- At 25 a retribution paladin has Aura Mastery and wears the Frost Resistance Aura in every design; Divine Sacrifice
  comes from the holy paladin or the protection tank (A, C), Hymn from any priest. A missing class skips its cover: C at
  10 has Divine Sacrifice alone.
- A Hymn caster stands still once clear of a splash: a forced walk cuts the channel.

### Targets

- A braked, chilled or waiting bot may still hit tombs: Permeating Chill procs and threat build only on her.
- **No DPS target through the opener**: the shared opener lets a melee's first pick through, and one already in her
  reach at M swung ahead of the holder's taunt. Her first swing (60-75k) then killed that warrior in 5 of 30 25H pulls.
- With no tomb to take, ranged DPS hit her in the air while in their 30 yd.
- Lust only in the last phase (WH), and on her DPS cooldowns too (video).

## Decisions

Choices about the whole fight; those about one duty stand with it above.

- **Held at L facing east, the raid on the balcony at her north flank** (**user call**, 334), so it keeps damage on her
  while she flies. Over WT, WH and the sheet (the raid on her south flank toward the stairs, the holder 20 yd west) and
  over the far-side hold (dragged north to (4426.0, 2484.57), the holder on the balcony). East over west puts her tail
  over the balcony's narrower west corner.
- **No drag**: each landing resets her to L, so the holder waits at T before each one, the pull included. The drift from
  the Cold runs is accepted.
- **Melee stand as far round as she allows** (video: off her front, which parries and hastes her): M is bounded by the
  23 yd off the Tail Smash point and her 21.6 yd reach.
- **Stands before she lands lie round L and lead no walk within her 21.6 yd reach of it**: from the far-side hold the
  walks to S did, and her first swing killed a healer.
- **Humans hold no duty**, and no smoke flares: those came only from the cheat.

## Cheats

None. Removed: `sg.nitro` (now the bot's own Nitro Boosts), `sg.frostbeacon` (a last-phase beacon strip off the main
tank, dead code: her selector skips her victim and Tank Marker holders), `sg.mysticbuffet` (tanks' Buffet strip; now the
swap), `sg.magicbarrier` (immunity on tanks; now the Cold run and tank buttons), `sg.nothreat` (now the brake),
`sg.flares`, `sg.tombstrip` (held tombs' aura strips; now the DoT and splash holds). No icon writes; a saved `rti` of
cross or star resets to skull once per instance.

Record-only, `EnableICCBuffs`: `sg.heroicbuff` and `sg.spitefulfury` on every member on heroic (README).

## Known gaps

Tanks:

- A last-phase swap comes 6-20 s late when a Cold run, the beacon wait or low health holds the swapper, or not at all
  while the free tank carries 3 stacks with no tomb to shed at.
- The first last-phase tank death follows the holder's class, not the swap: a druid took 8.0k a second, a warrior 7.0k,
  a paladin or death knight 6.0-6.4k, and breaths at 3 stacks or more killed 7 of 48, 4 of 21 and 1 of 69.
- A breath foreseen to kill (`sg.breathhit` at or over the holder's health) opens no button or external below their stack
  and health limits, nor a second button over a running one: a warrior at 68% with 2 stacks died to one, a druid under
  Barkskin with Survival Instincts ready. The read names all 7 tanks a last-phase breath killed in 30 25H pulls, and 44
  who lived.
- A Hand of Sacrifice still kills its paladin when one blow takes half his health, or while the holder is under 50% or
  no healthier than he is; a human tank keeps it.
- With the holy paladin dead or in a tomb the last-phase holder's dips under 35% end in his death within 4 s in 19 of 46,
  else in 2 of 242.
- Externals spent on a low holder are missing at the breath: replayed, hard last-phase breaths with none left rise from
  29 to 50 of 130 at 25H and from 111 to 156 of 341 at 25N. Class actions still spend Pain Suppressions off the holder,
  mostly a dying discipline priest's own.
- One bot tank: the lone holder takes every last-phase breath on its stacks, and each healer's external covers one per
  2-3 min.
- With her holder within a few yards her facing is
  noise (at 0 yd it flips 180° on a 0.2 yd step), so the Tail Smash zone swings onto bots clear a second before: 18 of
  251 last-phase casts with the holder within 5 yd hit bots 97 times, the other 233 50.
- Cleave and Frost Breath hit non-tanks mostly with no tank alive and untombed or within 6 s of a holder death.
- The opening: her landing puts the whole raid on her threat list at once, so her first victim can be a non-tank before
  the holder's threat builds; one 25N pull had no tank on her for 34 s though the holder taunted.
- A human who holds her must taunt her himself as she lands. Tombed in the air he hands her to a bot tank that is not,
  and that bot taunts her even if he is out of the ice by then.
- H stays while she drifts east, so the holder can leave its 38 yd: he was in them in 80 of 90 25H ground Colds.

Tombs and hides:

- Five 25-man tombs need 400% (2.6M at 652k) in the 24 s from landing to release, and the raid dealt 91-95% of it. Once
  she lands, tomb damage halves (about 91k a second to 50k).
- Tombs still die under Buffet hiders (`buffet cover`) from DoTs and procs landed before the floor. Periodic ticks on
  them are untraced, so a trace shows the fall, not the source.
- A tomb near a floor edge can leave no hide on the floor; a beacon dead before its tomb lands, mostly to the Ice Tomb
  hit, leaves no tomb; a tank just relieved reaches the tomb about 3 s later and may be hit once more; the first lands
  17 s in, so everyone takes 2-3 stacks before it.
- S2 and M2 lie 1.2-1.3 yd outside a dodge from the tomb spot, so a beacon freezing short on their side has either step
  out.
- The tomb model's margins, drain and swing factors are estimates, with no 10-man trace yet: an air tomb breaking before
  the 4th blast shows them too low, tombs well over the floor at it too high. Between two passes bots all see the same
  spare, and the floor absorbs that overshoot.
- A Frost Bomb also kills a prisoner still in its tomb near it.
- Asphyxiating prisoners go unhealed, being in sight only from inside the block.
- A stage walk the beacons block with no detour waits until the tombs land and leaves for a hide only once the marker
  drops, 5.5 s before the blast.
- Whether a hiding melee bot reaches the newest tomb through its ice block is untested (`--targets`, `wear`).

Unchained Magic, heroic:

- A carrier silent on place 1 until its Instability drops gets no heal there but its own HoTs and shields.
- The raid's Aura Mastery, Divine Sacrifice and Divine Hymn skip a carrier, so a design whose only such paladin heals has
  a third of the others' Divine Guardians.
- A carrier beaconed with Instability on it, or on a Cold run, drops it among the raid, up to 19 hit at once in few
  pulls: 2.7 of 11.4 hits on others a 25H pull. The beacon's 7 s leave no wait.
- A damage dealer whose cast ended just as Unchained Magic landed has 5 s to leave the ranged; with a beacon up it may
  wait at the splash and burst among them.
- `free out` lies 13 yd from place 1 and the melee step 19 yd from place 4, inside Backlash; no place gives way to
  either. Outside Colds the free tank stood within 20 yd of the last phase's place 1 for 8% of it.
- With her about 13 yd east of L (10% of one build's 25H last phase) the balcony ends short of the far shadow, which
  shuts it and 3.
- A carrier without a place holds while anyone is within 21.5 yd. A stage walker waits where it stands, so one already
  within a kept carrier's 20 yd takes its Backlash.
- An external pressed by a silent carrier stacks one Instability among the raid.
- Divine Shield or Ice Block on Unchained Magic leaves none for the caster's own emergencies for up to 5 minutes.
- A paladin tombed or unchained-held as the holder changes leaves its Beacon of Light on the old one.

Elsewhere:

- The Tail Smash wait times her repeat from its earliest, 22 s plus the 1 s cast: one up to 5 s later keeps crossing
  walks waiting, past 6 s none. A hide behind a tomb that landed short in her back half lies in the zone.
- Unprobed: T, F and M at L, the air pairs, the stage detours (x 4453.0, y 2454.57-2472.57 and 2496.57-2514.57), places
  as they give way or drift, the turned Cold runs; the hides' sight only with her at L. A long last phase drifts her
  east, the tomb spot toward the lower step, where the floor checks bend it.
- Humans hold no duty; bots still dodge a beaconed human.
- Cleanup: unused `IccInstanceState` `sg*` members (`ICCScripts.h`) and `NPC_TOMB1-4`, `SPELL_FROST_BEACON`,
  `SPELL_ICE_TOMB`, `SPELL_FROST_BOMB_VISUAL`, `SPELL_BLISTERING_COLD1-4` in `ICCData.h`; one walk base for
  `IccSindragosaBossWalkAction` and `IccSgAddsWalkAction`.

## Test runs

Scenario `icc-sindragosa` ([raid test runs](../../systems/raid-test-runs.md)): a DC step kills the whelps, handlers and
both drakes on the fresh instance; the raid is set on S on the balcony and only the tank inside lair trigger 5604 at
(4424.50, 2461.00), 24.2 yd off L, so the trigger rather than her sight flies her in. The tank walks to T as she flies,
and her landing pulls. HARD_RESET re-summons her at L 20 s after a wipe. Two tanks and five healers at 25, two and two
at 10; 25H runs under the 30% zone buff.

**Done** by the rule: 8 of 10 clean per roster design at 25N and at 25H, then the 10N and 10H checks. 25N meets it on
`0a1cfda74` and `0cbe79887`.

Kills of 30 pulls a size, but `24171ceaa` and `9e5afc2f4` (its other 47 ran on a lagging server); none on the builds
before these:

| Build | What it brought | 25N | 25H |
|---|---|---|---|
| `b126547b0` | leaps, fixed ground places, one tomb spot, the Cold behind the tomb | 15 | 0 |
| `e6b08333b` | the old tomb broken for the next, the 40% floor | 22 | 1 |
| `51896ce62` | the soft tanks' external at 3 stacks | 27 | 2 |
| `9c5770c57` | the last phase's healing rules (399) | 29 | 4 |
| `f43c5bc90` | hides for each cast, the far shadow (407) | 30 | 6 |
| `0a1cfda74` | the later dodge, one healer a place (409) | 30 | 10 |
| `24171ceaa` | heals timed ahead of her hits, the wider splash rule (415, 414) | 23 of 24 | 5 of 10 |
| `0cbe79887` | the cleaved tomb, Beacon of Light on the holder (420, 423) | 30 | 15 |
| `9e5afc2f4` | the prisoners' ice shield kept, no Tricks onto melee at the pull | - | 5 of 13 |
| `f31924e91` | the hides' clock and re-pick, paladins' Hand of Sacrifice, carriers silent for the last grip (432) | - | 22 |
| `f8552ef2d` | Tricks held to 0:45, no Intervene, the later Colds' cooldowns saved, a new holder off the tomb | 30 | 19 |
| `360f5758b` | place 1's self heal, the heal pick counts Backlash, a Hand that kills its paladin dropped, Guardian Spirit and Avenging Wrath held from 45% | - | 22 |
| `e548a2feb` | carriers cast no totems, place 1 left when nothing heals from it, healthy carriers first onto it, the self heal from 60% | - | 18 |
| `90de859d4` | Judgement of Light kept up, healers' instants on walks, externals owed through the global cooldown and over walks | 30 | 53 of 60 |
| `7bb049ffc` | the 80% floor and 50% drop of Hand of Sacrifice, retribution paladins' turn at it and at Judgement of Light, the holder's taunt as she lands, damage dealers' instants on walks | 30 | 28 |
| `b2819878e`, `547835028` | one tomb pair a bot, ranged and healers in place until the last air tomb is gone, hunters' tomb picks | 60 of 60 | 55 of 60 |

**Now**, on those two: 25N all clean, 7:18 to 7:31. 25H clean A 19, B 17, C 19 of 20, medians 6:13 to 6:23.

**Built since, not pulled**: every tomb pair dealt and kept, the swap taunt from 1.5 yd off T.

**Open**, ranked by 25H pulls missed on `547835028` (of 30, or of those graded):

1. The last phase: `buffet peak` 28, `407 ticks` 27, `buffet cover` 27, `swap stacks` 14, `swap rhythm` 14.
2. The air tombs: `359 hold` 26, `asphyxiation` 19, `356 break` 14, P1 short of bots.
3. `backlash` 30, `244 free cast` 14 of 27.
4. `melee flank` 29 (2.6 s a kill, mostly the line's own rule), `383 healer ground` 19, `cold healers` 14.

25N on `0cbe79887` misses the same lines, and `ice guard` before the prisoners kept their shield.

`338 circle` grades no grip whose warlock runs behind the last phase's tomb (385); the other misses read `sg.circle`
`0`. `--aims`, `--cleave`, `--light` and `--ahead` print each measure's aim and
its back-out beside it.

## What a trace answers

| Key | Says |
|---|---|
| `sg.phase` | `ground`, `air`, `last` |
| `sg.tank` | `1` holder, `2` free, `0` off |
| `sg.breath`, `sg.bombs`, `sg.tick`, `sg.spare` | counts: her breaths; an air phase's markers; last-phase Buffet casts; spare Aura Mastery deals |
| `sg.tombhold`, `sg.gripstop` | `1` while air tombs are held; while heroic carriers hold for the Icy Grip |
| `sg.tombmodel` | per held air tomb: `open`, `closed`, `cut` or `danger`, then `hp`, `due`, `book`, `drain` a second and `spare` in ‰ of its max health, `left` ms to the horizon |
| `sg.brake` | `1` braked |
| `sg.beacon` | air spot 1-6 (pairs 1-2, 3-4, 5-6), `7` the last phase's tomb spot, `0` ended |
| `sg.swap` | `walk`, `taunt`, `missed`, `hurt` (waits for healing) |
| `sg.cover` | the external a healer or retribution paladin owes the holder |
| `sg.stand` | the Layout stand, `stage`; `wait` (a splash or Backlash on its way), `hold` (the holder lets her chase end), `heal` (stopped for a tank under 50%), `tail` (waits out a Tail Smash), `dodge` (steps out of one) |
| `sg.cold` | `tout`, `free out`, `unchained N`, `circle`, `tomb`, `heal` (H or S2), `holder side` (HT), `step`, `own` (S or S2), `escape N`, `beacon` |
| `sg.leap`, `sg.aoe` | the spell id of a gripped leap; of a ground spell among the air tombs |
| `sg.unchained` | `carrier` or `spot N` (`far` the far shadow, `park` where Instability started), with ` wait` or ` hold`; `stay N` waiting there for the next cast |
| `sg.chilled`, `sg.splash` | `stop`; `dodge`, `blocked` |
| `sg.hide` | `bomb <tomb>` (` wait` still casting), `buffet <tomb>`, `wait` (the free tank off a beacon) |
| `sg.pair` | while a bot hides from a bomb: the tomb pair it was dealt, ` away` at another; else `none` |
| `sg.tombbreak`, `sg.tombhands` | `1` on the newest last-phase tomb let go; on a ranged bot asked to help break it |
| `sg.target` | the resolver's rule: `skull`, `boss`, `flying`, `air`, `opener`, `brake`, `chilled`, `flank`, `tombed`, `held`; air tombs `hide`, `near`, `tomb`, `lead`, `release`; ground `break`, `tomb`, `melee`, `wear` |
| `sg.defensive`, `sg.humancall` | the tank's button, `covered`, `none` ready, `idle`; the call to a human tank |
| `sg.raidcover` | `1` Aura Mastery, `2` Divine Sacrifice, `4` Divine Hymn, `0` as the hit lands |
| `sg.circle` | `1` while a warlock's circle lies within 3 yd of its stand |
| `sg.boost` | `cold`, `beacon`, `bomb` while that walk would arrive late |
| `sg.healer` | `1` tanks, `2` raid |
| `sg.ahead`, `sg.spike` | a heal timed ahead, then `through`, `broken` or `let go`; one against a killing hit |
| `sg.breathhit` | the most the breath she casts can take off that tank |

Change-only per bot; per-bot keys read `none` when their duty ends. The docstring of `tools/botobs/bosses/sindragosa.py`
explains each key at length, and what older builds wrote. Its `--help` lists the views, and `--guide` prints each
tactic's threshold beside its result, `n/a` where the pull never met the condition; a number in a line's name is the
plan decision it grades. `--window <report>...` pools `--aims`, `--cleave`, `--light`, `--ahead`, the opening's threat,
the last phase's tank and healer deaths, the air phases' walks, pair changes and tomb wear (`--air` prints them per
phase), the breaths a swap taunt turned (`--tanks`) and the `--guide` fails over a window report's pulls.

What the rows don't say:

- A `sindragosa` trace is a drakes pull (`sg.drake.*`) or a boss pull (`sg.phase`).
- Blistering Cold has no hazard circle: her 5 s `cast` row times it. Her cast rows name no target.
- `dmg` rows carry no damage to her, only her snapshot health shows it; every roster and pet hit on an Ice Tomb is one
  from the first air phase on.
- `--hits` reads her facing 0.3 s before the hit, so it misstates a Tail Smash victim's range when her holder stands on
  her.
- `sg.group`, `sg.tomb`, `sg.freedfallback` and `sg.flaredblue` are never written.

## Sindragosa gauntlet

Boss id 13, trace slug `sindragosa-gauntlet`, prefix `sg.`, shared with Sindragosa. `IN_PROGRESS` from the controller's
`DoAction(ACTION_START_GAUNTLET)`, `DONE` when it dies after the third wave, `NOT_STARTED` on its reset; it evades once
no living player is within 100 yd. Three waves, each once only Nerub'ar Broodlings 37232 are left: Nerub'ar Champions
37501 and Webweavers 37502 drop from the webs, Frostwarden Warriors 37228 and Sorceresses 37229 walk in, then fresh
spiders drop. Broodlings come with every wave.

| Add | Script | Guide | Bot |
|---|---|---|---|
| Nerub'ar Champion 37501 | Rush 71801 on a target 8-25 yd off, every 10 s | AoE the spiders | kill order: Sorceress, Webweaver, Champion, Warrior, Broodlings; taunted off a non-tank |
| Nerub'ar Webweaver 37502 | Crypt Scarabs 71326 (2 s cast), Web 71327 (5 s root, no dispel) on a random threat-list target within 30 yd every 11-25 s | AoE the spiders | as above; Hand of Freedom on a web inside a Frostblade's whirl |
| Nerub'ar Broodling 37232 | 30 per wave, 0.35 s apart from 10 s in, landing 18-39 yd off the controller | AoE | area damage free |
| Frostwarden Warrior 37228 | Glacial Strike 71316/71317; Frostblade 71325 summons 38199 at a target, which casts 71323 (2 s) for 70305 every 1 s for 6 s within 12 yd, again every 9 s for its 14 s | avoid the sword's whirlwind | 14.5 yd blade dodge; taunted off a non-tank |
| Frostwarden Sorceress 37229 | Frostbolt 71318 (2 s); Frost Nova 71320 (10 yd root, magic) every 15-22 s; Ice Tomb 71330/71331 (1.5 s cast, 5 s stun, interruptible) on her victim every 22-35 s; immune to fear and horror only | kill the Ymirjar | first in the kill order; Ice Tomb kicked; Frost Nova freed or dispelled inside a whirl |

Every predicate needs the bot within 100 yd of controller 37503 (guid slot 47); the state resets once the boss state
leaves `IN_PROGRESS`.

- **Targets**: only adds in combat with a victim in the group count, which skips spiders still on their webs.
  `OwnTargeting` takes `DpsAssist | TankAssist` alone, so area damage stays free.
- **Rescue taunts** go to the nearest tank with its taunt ready, one per add. Generic taunts stay free, as these adds
  have no taunt diminishing returns.
- **Melee** get no reach or charge onto a target within 14.5 yd of a blade.
- **Kicks**: the blog says nothing of the Sorceress. Ice Tomb is kicked, since it stuns her victim, mostly a tank, for 5
  s; Frostbolt goes unkicked to leave the kicks for it.
- **Roots** are broken only inside a whirl (3.5k a second for 6 s), the one place they cost anything.

Known gaps: no trace; humans hold no duty.

`tools/botobs/bosses/sindragosa_gauntlet.py --help` lists its views; keys `sg.gauntlet.target`, `.taunt`, `.dodge`
(`melee` keeps its target in reach, `clear`, `blocked`), `.kick`, `.free`.

## Rimefang and Spinestalker

No boss state. Each flies in once its Frostwarden Handler and whelp pack dies and lands defensive: Rimefang 37533
(25-man 38220) at (4413.309, 2456.421), Spinestalker 37534 (38219) at (4418.895, 2514.233). Combat reach 9. Sindragosa
is summoned when the second dies.

| Ability | Script | Guide | Bot |
|---|---|---|---|
| Frost Breath 71386 (Rimefang) | 12-15 s, then 20-25 s, 1 s cast; 17-23k Frost and -75% attack speed for 4 s in a 60° front cone | tank him facing away | tank alone in front; a button under 60% |
| Frost Aura 71387 (Rimefang) | 1200 Frost per 2 s within 100 yd | | frost resistance while a drake is live |
| Icy Blast 71376 (Rimefang) | 30-35 s, then 60-70 s: up 25 yd and passive, 4/6/5/7 casts 3 s apart (1.5 s) at a random player's spot: 71377 4.8-6.2k within 7 yd and puddle 38223 for 40 s with 71380/71381, -75% run speed and 5.5-6.5k/7.4-8.6k Frost per 2 s within 7 yd; lands on the top threat | avoid the marked spot and the puddles; don't top threat while he is up | dodge spot and puddles at 9.5 yd; non-tanks braked at 90% while he is up; melee on Spinestalker meanwhile if he fights; a ranged stand moves off a puddle |
| Bellowing Roar 36922 (Spinestalker) | 20-25 s, then 25-30 s, 2.5 s cast; 4 s fear within 35 yd | Tremor Totem, Fear Ward | anti-fear; ranged and healers 37 yd off him, half the healers on a double pull |
| Cleave 40505 (Spinestalker) | 10-15 s, front | stand at his side | tank alone in front |
| Tail Sweep 71369/71370 (Spinestalker) | 8-12 s, then 22-25 s; 3.75-6.25k/5.25-8.75k and knockback within 30 yd. Visual 3879 makes both back cones: `spell_cone` -82 on 71369 leaves 10-man only his front 82° safe; 71370 has no row, a 24° wedge behind him | avoid the tail | melee on his flank; on 10-man the sweep still reaches it |

`UnitGate<37533, 37534>` with `ICC_BOSS_NONE`, trace `sindragosa` (`IccMarkPull` while live), guid slots 25 (Rimefang)
and 24 (Spinestalker). A drake fights while alive, in combat, and its victim is in the group or the bot fights it, which
covers Rimefang's flights with no victim.

- **Kill order** (blog): Rimefang first, though melee take Spinestalker while Rimefang flies. A player's skull overrides
  it.
- **Tanks** keep their drake for the fight; one a human tank holds stays his. **Free tanks are braked all fight**,
  everyone else but healers only while Rimefang is up: one on the melee stand that took a drake would turn its breath,
  cleave or tail onto the melee.
- **Stands** hold only while the drake fights, has landed and the spot is 9.5 yd off every puddle, as both land
  defensive. Each drake turns its front away from the other. The ranged spots keep Spinestalker's 37 yd off for the
  roar. The tanks of a double pull stand about 78 yd apart, out of one heal spot's reach, so healers split. A fouled
  ranged spot moves up to 10 yd, in sight and reach; a fouled melee or tank spot drops.

| Stand (z 203.38, probed) | Rimefang | Spinestalker |
|---|---|---|
| tank | (4413.31, 2446.42) | (4418.90, 2524.23) |
| melee | (4405.31, 2456.42) | (4410.90, 2514.23), his south flank |
| ranged, healers | (4391.31, 2456.42) | (4384.13, 2526.89) |

- **Icy Blast stays a hazard after its cast**, up to 4 s or until a puddle shows: `Spell::_cast` takes the destination
  at cast end, and 71376 flies 15 yd/s and summons on hit. Its own target ignores the live cast, since the missile
  follows it until the cast ends.
- **On 10-man melee keep the flank** though Tail Sweep reaches it: only his front 82° is safe, where Cleave jumps from
  the tank, and the sweep's 3.75-6.25k every 22-25 s costs less.
- **Bellowing Roar** reaches everyone within Tremor Totem's or Fear Ward's 30 yd of his tank but straight ahead of him,
  so the tank's and melee's fear stays with the class anti-fear nodes, from 8 s before the next roar can come.
- **Tank buttons** under 40% take physical ones only, Rimefang's tank on a breath under 60% magic too; class buttons are
  held to 25%.

Known gaps: no trace. A puddle drops a melee or tank spot for up to 40 s, and Spinestalker's ranged spot too once it
also fouls his two alternates in reach (a healer's one). Melee have nothing to hit while Rimefang flies with
Spinestalker dead. Humans hold no duty.

`sindragosa.py --drakes` reads the `sg.drake.*` keys: `tank` (`1` Rimefang, `2` Spinestalker), `air`, `brake`, `dodge`
(`blast`, `puddle`, `blocked`), `stand` (` alt` off a puddle), `target`, `defensive`, `humancall`.
