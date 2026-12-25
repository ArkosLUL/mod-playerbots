# Polish log: Sindragosa (25N, 25H, 10N, 10H)

Trace slug `sindragosa`, raids `iccn` (25N, 10N) and `icch` (25H, 10H), DC
scenario `icc-sindragosa`: the raid is set on S (4449.19, 2484.57, 203.38) on
the balcony and the tank inside lair trigger 5604 at (4424.50, 2461.00), 24.2 yd
off L, which flies her in; the tank walks to T and her landing about 4 s later
pulls. Comps: 25 2 tanks, 5 healers; 10 2 tanks, 2 healers. Reader
`tools/botobs/bosses/sindragosa.py` (`--guide` for the guide's and the plan's
tactics, `--aims`, `--air`, `--model`, `--cold`, `--last`, `--unchained`,
`--collapse`, `--lastheal`, `--ahead`, `--cleave`, `--light`, `--tanks`, `--stands`,
`--hits`, `--tail`; `--window <report>` pools the guide's fails, the aims, the
heals ahead, the time on her and the tomb, the paladin's beacon, swap health and
hide hits by cause), tests in `tools/botobs/tests/test_sindragosa.py`. Mechanics,
layout and decisions: `docs/raids/icecrown-citadel/sindragosa.md`. Older rounds:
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
150-200k, prisoners too, whose block (69700) cuts Frost by 99% until they give
an attack order; 25H runs under the 30% zone buff (205). Heroic's last
phase is lost to healing: Unchained Magic silences 2.7 of the 5 healers for 30
of every 32.6 s (80 on the real server, the user: no report now), and Frost Aura
on Buffet stacks takes the raid first.

**Layout** (334-340 r24, F r25, S, H, HT r28, tomb spot, MT r35; boss doc). Held
at L (4419.19, 2484.57) facing east, her side to the balcony; the holder waits
at T before every landing. The Cold run drifts her about 6 yd east a Cold. Polar
from her latched spot (+x north, +y west): T 270°/18, M 13°/17, F 320°/14, Tout
270°/27, free out 300°/27, last-phase tomb 338°/19, Tail Smash point 90°/20.
Ground stands: S (4449.19, 2484.57) ranged, H (4448.19, 2478.57) healers. Last
phase, off her latch: tomb (4436.81, 2477.45); S2 (4444.71, 2468.03), normal
(4445.35, 2468.60), ranged, raid healers, circles; M2 (4439.10, 2489.43) melee
as it lands, both 12.2-12.3 off it, dodges there start at 11 (r33), every walk
waits outside or crosses in time (r34); MT (4438.16, 2485.56) melee while it
stands, 8.2 off it, 19 off her; HT (4444.92, 2464.41) on heroic; far shadow
(4466.66, 2465.93), but 47 yd off her where she mostly stands by then
(4419.19, 2478.31), so heroic hides end 21 yd off it (r37).

**Heroic carriers** (368 r27, 383 r28, r29, 407 r32, 409d r33, 414 r34). Six
slots on five places: healers 1 and 3 (4444.19, 2454.57), 2 (4472.94, 2484.57); DPS 4
(4442.94, 2509.57), 5 (4464.69, 2464.07), 6 (4464.19, 2504.57); each role its
own first. Each gives way up to 5 yd to the raid's spots, else stays, fouled. A
carrier waits there 29-42 s after the last cast (`stay N`); as Instability
starts it picks once, a slot or `park`, for the fewest players in reach. Last
phase, one healer a place: 1 (4430.49, 2445.16) for the tanks, the far shadow, 3
(4473.52, 2486.30) in her sight; from 3 Buffet stacks off 1 and 3 to the far
shadow; shared only when none is free. 4 Instability alone, 2 with a carrier
within 20.5 yd. 5 stands with 6 (4463.74, 2505.45); damage dealers silent, with
the ranged unless Instability is on them or she is under 7%. No casts from 37%
to the phase's start. No floor in the far shadow (her 13 yd east): 1 and 2 only.
Normal skips the places.

**Clocks.** `sg.tick` counts her Buffet casts (407, r32), timed off her aura 70128
(r38; `Jobs/SindragosaBuffet`). The tomb model holds air tombs to 0.4 s after the 4th
blast, floor 10%, 10-man 15% (359; `--model`).

**Status.** 25N on 0cbe79887 (window 219): 30 of 30 kills, all clean, done rule
met. 25H on 9e5afc2f4 (window 222, round 37), 13 pulls counted: 5 kills, clean A
2 of 2, B 1 of 6, C 0 of 5; the other 47 ran on a lagging server. 10-man not
pulled. Round 38 is built, not pulled yet.

**Open failures**, `--guide` fails of the 13 25H pulls:

1. Last phase: `buffet peak` 13; `407 ticks`, `buffet cover` 12; `432 sacrifice`
   12 of 12; `407 stale hides`, `swap stacks`, `swap rhythm`, `357 swap` 10;
   `399 low cover` 8 of 10; `384 moving` 8; `384 tomb spot`, `388 old tomb`,
   `last covers` 6.
2. `backlash` 13 (waived, 187); `unchained grip` 5; `432 grip stop` 1 of 1.
3. Air: `asphyxiation` 12 (waived, 188); `359 hold` 6; `356 break` 4.
4. `338 circle`, `cold healers` 9; `melee flank`, `131 tail smash` 7; `383 holder
   cold`, `tank heal` 5; `fly-in hots`, `front hits`, `244 purge` 4; `367 leap`,
   `249 cloak`, `chilled last` 3.

Those of 0cbe79887, 25N too: boss doc § Test runs.

**Fixes in place**

- r1-r24 (history), r25 357, r26 358, 359, r27 366-368, r28 382-385, r29 388 a-c
  and places that give way, r30 393, r31 399 a-c, r32 404 and 407 a-d: hold, no
  back-out pending.
- r33, 409d: holds.
- r34, 414 h-k and 415: holds; aims missed: a heal under way at 37% of swings,
  53% of breaths (60), Backlash on others 19.2 a pull (7-8).
- r35, 420: holds, both sizes. r36, 423: holds, both sizes.
- r37: ice guard, Tricks, hides off the far shadow, the tomb break hold; the swap
  has too few pulls to judge (6 of 77 onto a hurt tank).
- r38: not pulled.

**Causes found, not fixed**

- *Backlash bursts:* a beaconed carrier or one on a Cold run crosses the raid as
  its Instability drops, 13-22 hit at once: no good answer found.
- *Tanks dying:* first tank at a median 98 s, a cast heal under way at 39% of her
  swings (aim 60); a hurt swap still kills (5 of 6 in 15 s).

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
- S2, M2 and hides a yard farther out (r33): longer hides for nothing.
- The far shadow's stop back at 20.5 yd (r37): 1 of its 173 hits.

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
Block once, every carrier free under her 5% (244, 388) but, on heroic, from just
before an Icy Grip until its Cold has hit (432 b); tank buttons from 3
Buffet stacks (lane may tune 3-5), externals at 5 (246), at 3 on a warrior or
druid holder with no button ready (393), on any holder under 40% health (lane
may tune 30-50; 35), carriers' too, one at a time (399b), then a retribution paladin's Hand of
Sacrifice under 35% (432 a); a lone able healer on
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
4 s before the next lands (lane may tune 3-5), the last phase's floor 40%
(388), moved toward melee, who slide to a place that reaches it and her once it
stands, chilled ones hitting it from there, ranged back on her (how many the
tomb keeps: lane may tune; 420);
the last-phase Cold dodged behind the tomb (385); no tank place or tank run
changes; a 25H recording with every test (408); last-phase carriers, the free
tank and melee keep out of the next tomb's splash by the stand walk's rule,
heroic dealers without Instability stay with the ranged, heroic carriers silent
from 37% to the phase's start (lane may tune), the far shadow's carrier stopped
only within 20.1 yd (414 h-k); heals timed before the hits on the tank that holds
her (415); the holy paladin's Beacon of Light on that tank, moved at each swap
(423). Done call: 25N done; 25H not; baseline f6aff54e5.

**Open questions:** none.

## Round 38 (432 a and b; window 222 on 9e5afc2f4: round 37 judged)

**Read:** `w222-sindragosa.md`, 60 25H pulls: 47 ran on a server with world
updates of 2-3.3 s and count for causes only, 13 count (A 2, B 6, C 5: 2, 1, 0
clean, 5 kills). Beside them the 34 25H last phases of 0cbe79887. The analyst's
report checked where a fix rests on it.

**Deaths** in the 13: Frost Aura 138, Cleave 44, melee 44, Frost Breath 29,
Backlash 8. All wipes are the last phase; closest 3.5, 3.7, 5%.

**Verdict on round 37**, no composition apart (2, 6 and 5 pulls): *ice guard*
0 of 233 prisoners lost it, holds. *Tricks held at the pull*: no opening wipe,
holds. *Hides off the far shadow*: 0.2 Backlash hits a pull from there, holds.
*Tomb break*: gone 4.3-5 s before the next at most pulls, 6 of 57 under 3 s,
holds. *Swap*: 6 of 77 onto a hurt tank, 5 of them dead in 15 s; 11 waits, a
holder dead in 1; too few to judge. Out of sight at covered casts ranged 67%,
healers 60 (back-outs 65, 55): not the 21 yd, see 1 and 2.

**Causes and fixes**

1. *Bug, stale hides.* A bot picked its hide once per Buffet cast and kept it
   while hidden. After a Cold or a tank's death she stands about 6 yd off, so the
   ice block no longer covered it: of the parked hiders hit after a Cold she had
   stood at her new place 1 s or more in 87 of 87 (0cbe79887), 81 of 97 (the 13).
   Now a hide she sees is picked again once she has moved
   (`UpdateBuffetHide`, `FindTickSpot`, `Jobs/SindragosaWalks`).
2. *Bug, the hides' clock.* The next cast was timed from the last one seen; the
   core keeps the aura's phase, so after a late cast the next comes early: 0.3 s
   or more early at 6.8% of casts on 0cbe79887, 13.4% in the 13, with a fixed
   phase 0.3 and 0.8%. Whole-raid late walks: 154 of the 13's 195 hits on bots
   still walking to a hide. Now read off her aura 70128 (`UpdateBuffetTick`).
3. *Bug, the low holder's external.* 399 b lets a silenced carrier press it, but
   the hold's own Block still vetoed the action: 9 of 32 turns in the 13, 17 of
   68 on 0cbe79887. Dropped from the Block (`SindragosaDefinition`); the pick
   itself still refuses held healers above 35%.
4. *432 a.* `AssignCover` takes a retribution paladin only under 35% and only
   when no healer can press one. Generic paladin casts already gave the holder
   3 of 3 of theirs, so no extra save rule.
5. *432 b.* Heroic: under 5% `LastGripNear` stops carriers from 5.5 s before the
   earliest grip until the Cold lands. Its window ended 13 s after that time,
   before 6 of 84 Colds landed (0cbe79887 and the 13; a beacon delays the grip):
   now 19 s, and to the end of a Cold still cast then, for the healer carriers
   above 5% too. Normal keeps casting: no Backlash reaches others.

*Not a cause:* casts and channels at the step: 11 of 55 late walks on
0cbe79887 (4 channels). Nothing cut.

**Next window must show** (25H; `--window`, `--guide`):

| | 0cbe79887 | the 13 | Expected | Back out |
|---|---|---|---|---|
| parked hiders hit at covered casts | 5.8% of 4563 | 8.0% of 2109 | under 2% | over 5% |
| hiders hit still walking | 5.1% | 15.5% | under 4% | over 8% on a healthy server |
| out of sight there, ranged, healers | 79, 60% | 67, 60 | 82, 66 | under 75, 55 |
| `399 low cover` | 18 of 46 | 8 of 30 | half | - |
| `432 sacrifice` | - | 2 of 35 | half | the paladin dead in 13 s after over half its Hands |
| `432 grip stop`, casts there | 15 of 15 fail | 5 in 1 grip | 0 | over 7 of 30 wipes under 5% (5 on 0cbe79887) |
| healer time silent (19 s window) | - | 28% | 30 | over 35% |
| ranged time walking (re-pick at 0.5 and 2 yd) | - | 4% | 5 | over 8% |

**Reader:** `432 sacrifice`, `432 grip stop`, `407 stale hides` and, in
`--window`, hide hits by cause new; `244 free cast` leaves the grip stop out,
`432 grip stop` a save on the holder; `334 hold` graded her fly-in at 6 yd where
it ends 4.9-9.5 off L (now 10, 13 of 13 pass); swap waits end with the waiting
tank's death; Hand of Sacrifice counts as ready only within 31.5 yd at 50%
health. **Code:** Sindragosa's `Buffet`,
`Walks`, `Unchained`, `Support`, `Common`, `Definition`, `State`. No new
absolute place, no tank place or run touched. **Shared code:** none.
