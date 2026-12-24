# Polish log: Sindragosa (25N, 25H, 10N, 10H)

Trace slug `sindragosa`, raids `iccn` (25N, 10N) and `icch` (25H, 10H), DC
scenario `icc-sindragosa`: the raid is set on S (4449.19, 2484.57, 203.38) on
the balcony and the tank inside lair trigger 5604 at (4424.50, 2461.00), 24.2 yd
off L, which flies her in; the tank walks to T and her landing about 4 s later
pulls. Comps: 25 2 tanks, 5 healers; 10 2 tanks, 2 healers. Reader
`tools/botobs/bosses/sindragosa.py` (`--guide` for the guide's and the plan's
tactics, `--aims`, `--air`, `--model`, `--cold`, `--last`, `--unchained`,
`--collapse`, `--lastheal`, `--tanks`, `--stands`, `--hits`, `--tail`; `--window
<report>` pools the guide's fails and the aims), tests in
`tools/botobs/tests/test_sindragosa.py`. Mechanics, layout and decisions:
`docs/raids/icecrown-citadel/sindragosa.md`. Older rounds:
[history](history/sindragosa.md).

## State

**Fight model.** Ground, an air phase 50 s in and every 110 s above 35%, then
the last phase (Mystic Buffet every 6.0 s on all in her sight then, 8 s; a
beacon every 18-22 s, its tomb about 7 s later, splash 10 yd centre to centre).
Air: she flies to the beacon point (4476.0, 2484.4, 247.9), casts 2/5/2/6
beacons, bombs four times from the far station (markers 6 s apart, each blast
5.5 s after its marker, tombs block sight) and lands at L 5.5 s after the 4th;
air damage only as she rises, beacons and lands. Ice Tombs (652,626 at 25, 301)
land about 0.25 s before the 1st marker, so the 4th blast comes about 23.9 s
after them and Asphyxiation (8% a s, 22.5 s after landing) 1.4 s before it.
Blistering Cold: Icy Grip 33.5 s after the pull (32-37 s after touchdown),
skipping holders of her Tank Marker 71038 (her melee in the last 30 s), then a 5
s cast, 25 yd. Tail Smash 20 s after the pull (16-20 s after touchdown), then
every 22-27 s, 1 s cast, 20 yd round a point 20 yd behind her; one due in the
Cold cast fires as it lands. Cleave chains 10 yd off her victim through her
front; Frost Breath is a 24° cone (10N 75°), 60 yd. 25H Frost Bomb hits
150-200k, prisoners too; 25H runs under the 30% zone buff (205). Heroic's last
phase is lost to healing: Unchained Magic silences 2.7 of the 5 healers for 30
of every 32.6 s (80 on the real server, the user: no report now), and Frost Aura
on Buffet stacks takes the raid first.

**Layout** (334-340 r24, F r25, S, H, HT, one tomb spot r28; boss doc). Held at
L (4419.19, 2484.57) facing east, her side to the balcony; the holder waits at T
before every landing. The Cold run drifts her about 6 yd east a Cold. Polar from
her latched spot (+x north, +y west): T 270°/18, M 13°/17, F 320°/14, Tout
270°/27, free out 300°/27, last-phase tomb 333°/20, Tail Smash point 90°/20.
Ground stands: S (4449.19, 2484.57) ranged, H (4448.19, 2478.57) healers. Last
phase, off her latch: S2 (4444.75, 2465.93) ranged, raid healers, circles; M2
(4439.49, 2487.44) melee; both 12.2-12.3 off the tomb, dodges there start at 11
(r33); HT (4445.15, 2464.43) on heroic; far shadow (4466.90, 2465.87).

**Heroic carriers** (368 r27, 383 r28, r29, 407 r32, 409d r33). Six slots on
five places: healers 1 and 3 (4444.19, 2454.57), 2 (4472.94, 2484.57); DPS 4
(4442.94, 2509.57), 5 (4464.69, 2464.07), 6 (4464.19, 2504.57); each role its
own first. Each gives way up to 5 yd to the raid's spots, else stays, fouled. A
carrier waits there 29-42 s after the last cast (`stay N`); as Instability
starts it picks once, a slot or `park`, for the fewest players in reach. Last
phase, one healer a place: 1 (4430.49, 2445.16) for the tanks, the far shadow, 3
(4473.51, 2486.33) in her sight; from 3 Buffet stacks off 1 and 3 to the far
shadow; shared only when none is free. 4 Instability alone, 2 with a carrier
within 20.5 yd. 5 stands with 6 (4463.73, 2505.48); damage dealers silent. No
floor in the far shadow (her 13 yd east): 1 and 2 only. Normal skips the places.

**Clocks.** `sg.tick` counts her Buffet casts (407, r32;
`Jobs/SindragosaBuffet`). The tomb model holds air tombs to 0.4 s after the 4th
blast, floor 10%, 10-man 15% (359; `--model`).

**Status on f43c5bc90** (window 214): 25N 30 of 30 kills, 29 clean, done rule
met; 25H 6 of 30 (A 5, B 0, C 1), 4 clean, closest wipe 2.8%, median 16%, sixth
last-phase death 100 s in with 26% of her health gone. Deaths there: Frost Aura
383, melee 202, Cleave 98, Frost Breath 94, Chilled 64, Backlash 42. 10-man not
pulled. Round 33 is built on it, not pulled yet.

**Open failures**, `--guide` fails of its pulls (25H of 36, 25N of 30):

1. Last phase: `357 swap` 34, 28; `407 ticks` 30, 23; `buffet peak` 31, 10;
   `399 low cover` 25 of 29, 14 of 15; `buffet cover` 24, 26; `swap stacks` 19,
   22; `swap rhythm` 20, 22; `384 tomb spot` 20, 0; `388 old tomb` 12, 5.
2. `backlash` 36, 3; `383 carrier wait` 30, 0.
3. Air: `asphyxiation` 24, 30; `359 hold` 24, 27; `356 break` 11, 25.
4. `melee flank` 34, 30; `338 circle` 31, 26; `cold healers` 31, 28; `383 healer
   ground` 22 of 33, 28; `front hits` 17, 3; `131 tail smash` 16, 7 (waived,
   276); `cold hits` 15, 10; `383 holder cold` 12, 0.

**Fixes in place**

- r1-r24 (history), r25 357, r26 358, 359, r27 366-368, r28 382-385, r29 388 a-c
  and places that give way, r30 393, r31 399 a-c: hold, no back-out pending.
- r32, 404 and 407 a-d: (b), (c), 404 hold; stacks 1.09 (1.54), hidden at a
  covered cast ranged 74, healers 68, melee 53, free tank 59%, silent healer
  time 36% (46). Missed: 29.6 needless dodges a pull (5), Backlash on others
  12.1 (6).
- r33, `c8654e120` dodge at 11 yd, `9541f4b76` 409d: not pulled.

**Causes found on f43c5bc90, not fixed**

- *Needless dodges:* about 20 of 25H's 30 a pull (12 of 25N's 32) are bots whose
  own walk crosses the tomb spot (question 1).
- *Backlash on others:* 7.6 of 12.1 a pull not from heal places: 3.1 in the last
  phase's first 5.5 s, healers bringing Instability from the ground (question
  3); 2.3 from beaconed carriers (6 bursts), 2.2 on Cold runs (6 bursts, 3
  pulls), up to 19 hit at once, no good answer found.
- *Far shadow silence:* 39 s a 25H pull from hidden bots 20.0-20.3 yd off it
  (question 4).

**Ideas rejected**

- Her facing south with the raid east; holding her on the balcony (S on its
  edge); re-dragging her south in the last phase (breath and tail over the
  raid).
- Bomb hides on the nearest tomb within 5% of the healthiest (r3): all on one;
  one hide tomb per bomb: against 142.
- A Frost Resistance Totem (r10): party-only. A healers' Cold run across her
  breath line (r11). Floor height off her snapshot z (r14): 3.4 yd too high.
- Covering a stacked hider's tomb (r23, r24): 388's 40% floor instead. Ground
  area spells aimed at a tomb (r25): no sight; the AoE aims between tombs.
- Carrier places 23 yd apart (r27): no five fit. Heal places on the tank's far
  side (r31): 7-9 s across her breath line. 3 Instability (r31 replay): 3.0
  casts a window for 2.6, 6 s at 4+ Buffet for 5. Low cover at 40% (r31): 13 of
  55 deaths under it for 17.
- Melee hiding from 3 stacks (r32): 407c's fallback. Ranged 4 yd beside the
  tomb's line (r32): some block rotations hide it.
- S2, M2 and hides a yard farther out (r33): longer hides, for a splash that
  never reached past 10 yd; the trigger came in instead.

**User answers in force** (`icc-test-runs.PLAN.md` Decisions): every difficulty
and size, a design without the class skips the job (30); Instability hold (83);
healer split (85); Nitro budget (114); spare Aura Mastery (118); every mechanic
in every pull (131); heroic grip stop (141); bomb hides over every held tomb
(142); a heroic carrier keeps its ground node into the air until Instability
drops (149); HoTs and shields on both tanks through her fly-in (172); the stuck
rule waived for `backlash` until it passes (187), for `asphyxiation` (188) and
`131 tail smash` (276) while each round's fix holds for its own cause; melee DPS
keep breaking air tombs after she lands (196); a healer in heal reach of a tank
under 50% stops its stand walk (197); the holder survives the first Cold: HoTs
before the grip, externals through the Cold and the first landing, its button
saved for the Cold (209, its heal-range runs replaced by 383); five healers at
25H (220, 244); healer carriers heal to 5 stacks once 209 is measured (211,
waiting); last phase: healer carriers cast to 4 Instability (lane may tune 3-5),
heroic's one a place while places last, to 1-2 beside another carrier (lane may
tune; 409d, amending 399a and 407d), normal damage dealers to 2 (lane may tune
2-3), heroic ones silent (244), a holy paladin's Divine Shield or a mage's Ice
Block once, every carrier free under her 5% (244, 388); tank buttons from 3
Buffet stacks (lane may tune 3-5), externals at 5 (246), at 3 on a warrior or
druid holder with no button ready (393), on any holder under 40% health (lane
may tune 30-50; 35), carriers' too, one at a time (399b); a lone able healer on
the holder, its healers on nobody else under 60% (399c); no taunt from a tomb
(246); last-phase melee chilled or hiding wear the newest tomb to its floor
(248); a rogue at its Chilled stop casts Cloak of Shadows when ready and keeps
attacking (249); 83, 211, 141, 197 and 209 numbers lane-tunable (250); 25H Tail
Smash hits fixed without asking (265); the free tank off her, auto attack off
(293); the last phase's free tank waits at F between swaps, walks to T for each
(298); DPS personal burst saved for air tombs (299); asphyxiating prisoners
healed where healers see them (300); Ice Tomb health as the server has it (301);
the last phase's free tank waits 12 yd off a beacon to hide (326), takes her
back at ≤ 2 stacks (327); a beacon is a hazard only where it will freeze (407a),
ranged stand beside the last-phase tomb (407b), ranged, healers and the free
tank hide for every Buffet cast a tomb covers, 0.5 s early (lane may tune
0.3-1), melee from 2 stacks (407c); last-phase Guardian Spirits only on the
holder (404); she is held at L facing east, the raid on the balcony at her north
flank (334); the test starts on the balcony (335); air tombs as a triangle of
pairs (336); the Cold run kept (337); warlocks leave Icy Grip by Demonic Circle
(338); every air tomb held until the 4th bomb, then broken at once, ground AoE
between the tombs, melee on tombs 40° or more off her line to her tank and over
10 yd from it, ranged casts landing 0.4 s after the 4th blast, 25N's lone tomb
stays in P1 (356, replacing 171 and 247); the free tank waits at F 320°/14 on
the melee side toward her head, its Cold run 300°/27, the swap right after the
breath from T, last phase only; the taunt may move to 8-10 s after the breath if
holder deaths rise (357; r31 uses it to shed first); no bot heals from inside an
ice block, air or last phase, beacons keep their pre-shields and HoTs (358,
reversing 313); a damage model keeps every air tomb alive until the 4th Frost
Bomb lands and breaks them all as fast as possible after it, the 10% hold its
target, lowered only while no tomb breaks early (lane may tune; 359, replacing
356's floor gates); melee leave the Cold along their own line to 27 yd (lane may
tune 26.5-29.5), ranged to S (366); gripped hunters Disengage, mages Blink, only
onto a clear landing (367); six heroic carriers on five balcony places 21.5+ yd
apart, two sharing one, `CAST_REACH` 50, normal unchanged (368, replacing 355);
a leap always toward the dodge spot (382); ranged DPS fixed on S, healers on H,
nobody walks after a Cold, heroic carriers wait at their place (383); one
last-phase tomb spot 20 yd off her (lane may tune 2 yd and 5°), hides by role
(384, replacing 245), kept though its back-out fired: the old tomb broken about
4 s before the next lands (lane may tune 3-5), the last phase's floor 40% (388);
the last-phase Cold dodged behind the tomb (385); no tank place or tank run
changes; a 25H recording with every test (408). Done call: not done; baseline
f6aff54e5, 28 clean of 60 on 51896ce62.

**Open questions** (each with the lane's advice; details in Round 33):

1. May walks that cross the tomb spot obey the stand walk's rule? Yes.
2. May heroic's silent damage dealer carriers stay with the ranged? Yes.
3. Should heroic carriers stop casting just before the last phase? Yes, at 37%.
4. May the far shadow's carrier cast with bots 20.1 yd away, not 20.5? Yes.

## Round 33 (409d, the needless dodges; window 214 on f43c5bc90)

**Read:** decisions 407 and 409d, the two window 214 reports, every counted 25H
pull's last phase (28 of 30) through scripts and `--window`, 700 traces for the
splash's reach. The verdict on r32 stands in State, both causes with it.

**The dodge: the trigger comes in, no place moves.** 70157's splash is 10 yd
centre to centre in the DBC and the core's check; over 700 pulls it hit one
standing bot beyond 10.1 yd (13.1) and missed thousands at 11-15; 378 of 380
beaconed bots froze on the spot. So `LAST_SPLASH_TRIGGER` 11 starts and ends a
last-phase dodge and gives up a hide (`c8654e120`). Every hide spot stays where
it was, 11.2 yd off or more, hidden as before.

*The same sum elsewhere:* a place's floor stays `SPLASH_TRIGGER` 12, now 11 plus
`PARK` 1, held by a `static_assert`. S2 12.3, M2 12.2, the free tank's beacon
wait 13, tail dodge exits, Cold spots, a dodging bot's shadow and leap landings
all hold; the air's 12 and 13.5 keep places 15 yd off (the stage), its detour
points at 12 are walked through, not parked on.

**What it does not reach** (question 1). Of 29.6 a pull only about 8 start at
S2, M2 or a hide's edge. About 13 are damage dealer carriers on the way to
places 4-6, 3 the free tank on the way to its wait, 4 melee wearing the old
tomb: their walk goes through the splash, the dodge pushes out for 0.2 s, up to
24 times a beacon. 25N: 12 of 32, but 54 of its 61 s of dodging were bots parked
at 11-12.5 yd. Expect 15-20 a pull at 25H and about 12 at 25N, not 5.

**The carriers** (`9541f4b76`, heroic's last phase):

- *A third heal place.* Three healers carry at once 47% of the time and had two
  places. Slot 3 opens on place 2's old spot while the far shadow has a floor;
  the order is 1, far, 3. Those sharing a place move to a free one once their
  Instability is gone (22 of 30 doubles on place 1 began with the phase: on the
  ground 1 and 3 are one place).
- *The cap.* 2 Instability with another living, untombed carrier within 20.5 yd,
  else 4. A carrier that already holds 2 or more when a neighbour arrives stops
  at once: its cast is cut, it keeps its place and casts nothing until
  Instability runs out (5 s at most) and bursts, then goes to 2, or to 4 once
  the neighbour is gone.
- *Damage dealer place 5* was not in the far place's 20 yd: it lay 21.5 off, and
  is now slot 3's. The dealers hit in its name were hiding in or walking through
  the tomb's shadow 12-19 yd off the far place, so a hide there no longer counts
  as reached within 20.5 yd of it and they walk on to the raid's side. 5 stands
  with 6, 38 yd off the far place, 1 yd off 6's old spot to clear slot 3.
- *Review:* the cap's cut read a latch a casting bot never updates, now its
  stacks; a damage dealer with a healer slot from the ground gives it up (2 of
  28 pulls, one in the far shadow for 48 s).

**Coordinates to navprobe**, z 203.4, her at L:

| Place | x | y | Off |
|---|---|---|---|
| healer 3 (was dealer 5's, probed in r32) | 4473.51 | 2486.33 | far 21.5, M2 34, S2 35 |
| dealers 5 and 6 | 4463.73 | 2505.48 | healer 3 21.5, her 49.2 |

With the far place at 50 to 47: (4473.64, 2486.42) to (4473.97, 2486.38) and
(4463.71, 2505.49) to (4463.79, 2505.31). With her 6 yd east both are the old
places 2 (4472.94, 2484.57) and 6 (4464.19, 2504.57); healer 3 then reaches
melee, S2 lies 37-41 yd off. The bots check each floor live, else keep the old
spot.

**Next window must show** (`--window`, 25H, to the sixth death):

| | f43c5bc90 | Aim | Expected |
|---|---|---|---|
| needless dodges a pull (25N) | 29.6 (32.1) | 5 | 15-20 (12) |
| their seconds (25N) | 18 (61) | - | 9 (10) |
| Backlash on others | 12.1 | 6 | 9-10 |
| of it from heal places 1, 2, far, 3 and 5 | 4.1 | 1.5 | 1.5 |
| Backlash on another carrier | 11.6 | - | 5 |
| heal places with a carrier within 20 yd | 68% | 25% | 25% |
| silent healer time | 36% | 36% | 33-36% |

**Back-outs**

- Dodge: `384 frozen` over 8 of 30 pulls (25H 3 of 34, 25N 0 of 30), or a
  standing bot hit by a tomb from over 10 yd: 12 again, S2 and M2 at 13.
- Third place: `spot 3` carriers heal under 3.1k a second (the shared far
  shadow's), or 25H's silent healer time over 40%: back to the shared far
  shadow, cap kept.
- Cap: silent healer time over 36% with places shared over 25%: 3 when shared.
- 25H under 4 of 30 kills (6) or the sixth death before 95 s (100): all of 409d.

**Questions**

1. *Bots whose own walk crosses the place where a beaconed player will freeze.*
   They step into the splash and jump out again, many times in a row. A bot
   walking to its raid spot already waits outside, or crosses when it is out 0.5
   s before the tomb lands. May the walks of carriers and of the free tank do
   the same, and melee on the old tomb wait at their own spot? Yes: about 5
   needless dodges a pull are left instead of 15-20.
2. *Heroic damage dealers with Unchained Magic in the last phase.* They cast
   nothing there, so they gain no Instability and cannot hurt anyone, but still
   walk about 40 yd to their own places. May those without Instability stay with
   the ranged and hide with them? Yes: it saves both walks, and removes 13 of
   the 20 in question 1.
3. *Instability brought into the last phase.* In its first 5.5 s healers run
   from their ground place past the tanks, and Backlash hits 3.1 players a pull.
   May heroic carriers stop casting from 37% of her health until the phase
   starts? Yes: it costs each about 7 s of casting once a pull.
4. *Bots hiding behind the tomb stand 20.0-20.3 yd from the healer in the far
   shadow.* Backlash reaches 20, but that healer stops while anyone is within
   20.5, 39 s a pull. May it be 20.1? Yes; back to 20.5 if hits from there rise.

**Reader:** `--aims` says what each Backlash burst's carrier did and how long
heal places are shared; `spot 3` is a heal place. **Code:** Sindragosa's
`Walks`, `Unchained`, `Common`, `State`. **Shared code:** none.
