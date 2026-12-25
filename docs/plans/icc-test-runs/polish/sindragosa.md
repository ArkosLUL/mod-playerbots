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
heals ahead, the time on her and the tomb, the paladin's beacon, swap health,
hide hits by cause, the opening's threat and tank deaths), tests in `tools/botobs/tests/test_sindragosa.py`. Mechanics,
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
every 22-27 s, 20 yd round a point 20 yd behind her; one due in the Cold cast
fires as it lands. Cleave chains 10 yd off her victim through her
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

**Status.** 25N on 0cbe79887: 30 of 30 clean, done rule met. 25H on f31924e91
(r38), 30 pulls: clean A 9, B 4, C 7 of 10, kills 10, 5, 7 at a median 6:16-6:22.
10-man not pulled. Round 39 is built, not pulled.

**Open failures** of 25H, ranked by cost:

1. *Tanks dying in the last phase:* 7 of the 8 wipes, all B and C (r39: 2, 3).
2. *The opening:* one wipe (r39: 1).
3. *Hides:* 11% of the hiders at a covered Buffet cast hit, 6% still walking;
   `buffet peak` 29, `407 ticks` 28, `buffet cover` 26 of 29.
4. *Backlash on others* 15.8 a pull (aim 7-8), `backlash` 28 (waived, 187).
5. *Swaps:* `swap stacks`, `swap rhythm` 20, `357 swap` 15; 91 of 154 to a tank
   without a stack (aim 75%).
6. *Healing:* a cast heal under way at 40% of swings, 55% of breaths (aim 60).

The rest, no deaths seen: boss doc § Test runs.

**Fixes in place**

- r1-r24, r25 357, r26 358, 359, r27 366-368, r28 382-385, r29 388 a-c, r30
  393, r31 399 a-c, r32 404 and 407 a-d, r33 409d, r34 414 h-k and 415, r35 420,
  r36 423: hold, no back-out pending.
- r37: ice guard, hides off the far shadow, the tomb break hold: hold. The swap
  holds (8 of 156 onto a hurt tank, 2 dead in 15 s). Tricks: its hold only moved
  the threat to 0:18, corrected in r39.
- r38: holds; missed: hiders hit parked 4.2% (2), walking 6.4% (4).

**Causes found, not fixed**

- *Backlash bursts:* a beaconed carrier or one on a Cold run crosses the raid as
  its Instability drops, 13-22 hit at once: no good answer found.
- *A holy paladin dead to its own Hand of Sacrifice*, 3 of 46 casts at 60-95%
  health: no threshold tells them.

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
- Externals and tank buttons at every ground Cold (r10-r38): none left for the
  last phase.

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
saved for the Cold (209, its heal-range runs replaced by 383; later Colds only under 50%, r39); five healers at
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

**Open question:** when the breath she is casting could kill the last-phase
holder, may he use his own buttons, a second one over a running one, and get an
external, at any Buffet stacks? Today his buttons wait for 3 stacks (246) or
health under 50%, an external for 5 (246), 3 (393) or 35% health (399b). I
recommend no for now: `sg.breathhit` was at or over his health on all 7 tanks a
breath killed, a warrior at 68% with 2 stacks among them, but on 44 who lived
too (it lands at a median 81% of that size), so it would spend what fix 2 saves.

## Round 39 (f31924e91 pulled: round 38 judged)

**Read:** `w224-sindragosa.md`, 30 25H pulls, all on a healthy server: clean A 9,
B 4, C 7 of 10, kills 10, 5, 7. The analyst's report checked where a fix rests
on it.

**Deaths:** 7 of the 8 wipes follow the holder's death in the last phase; one B
pull lost 8 to a single Cleave at 0:21 and wiped at 71%. Cleave's victims are
all from her turning onto the raid: that pull, and after a holder's death.

**Verdict on round 38** (A/B/C). No back-out fires.

| | Expected | Back out | Read |
|---|---|---|---|
| parked hiders hit | under 2% | over 5% | 4.2% (1.6/3.7/7.5): three C pulls make it, medians 1.5/2.7/2.5; stays |
| hit still walking | under 4% | over 8% | 6.4% |
| out of sight, ranged, healers | 82, 66% | under 75, 55 | 80, 60 (82/78/79, 62/59/58) |
| `399 low cover`, `432 sacrifice` | half | - | 16 of 32, 10 of 26: met; no Hand cost the raid its paladin (2 of 22 dead in 13 s) |
| `432 grip stop`, casts there | 0 | over 7 of 30 wipes under 5% | 0 in 21 grips, 3 of 30: holds |
| healer time silent | 30 | over 35% | 32% |
| ranged time walking | 5 | over 8% | 7% |

**Causes and fixes** (`Jobs/SindragosaTanks`, `Support`, `Walks`, `State`,
`Definition`)

1. *Bug, the opening Cleave.* Tricks was held for 15 s (r37), so every rogue
   cast it as the hold ended, onto the strongest melee: 56 of 60 targets braked
   within 9 s (19 s of a stopped melee a cast), and in 8 of 30 pulls she turned
   to one at 0:18-0:21. At 0:30-1:00 4 of 50 braked, none was turned to. Now 45
   s. In the lost pull the free warrior tank then used Intervene on the rogue and
   drew the Cleave into the melee: blocked for tanks.
2. *Bug, no cooldown left for the last phase.* 209 asks for externals through the
   first Cold and the first landing; r10 built it for every ground Cold. The
   later ones, the last some 10 s before the phase, took 41 externals and 21 tank
   buttons. The 8 first tanks to die (B 5, C 3) had nothing running, 7 of them a
   cooldown spent there still away. B and C feel it, their tanks having 180 s
   buttons where A's death knight has 45 and 60 s ones. Later Colds now cover
   only a holder under 50% (`ColdCoverDue`); the 10 without any cover killed
   nobody.
3. *Bug, her run into the raid.* As the holder died, the next one stood still
   behind his tomb for her chase to end (`hold`). An ice block breaks her line of
   sight, so she did not stop at 21 yd but ran 20 yd north onto him, 3 of 3
   times (once 5 dead to the Cleave after); from the open wait she stopped after
   7-10. He now goes to T at once unless she sees him, and drops a heal he is
   casting more than 5 yd from T (one stood 2.5 s in a Holy Light).

*Left alone:* breaths foreseen to kill, see the open question. A holy paladin's
own Hand of Sacrifice killed him in 3 of 46 casts, at 60, 78 and 95% health: no
threshold tells them. Healers' Unchained Magic walks
(53 s of casting a pull): the reader read them as needless, not knowing they
keep Backlash off others; the places are the user's (368, 409d). For `positions`.

**Next window must show** (25H; `--window`, `--guide`):

| | f31924e91 | Expected | Back out |
|---|---|---|---|
| she turns to a non-tank in the first 60 s | 8 of 30 pulls | 1 or none | over 3 of 30: hold Tricks longer |
| Tricks targets braked in the first 60 s | 60 of 110 | under 1 in 5 | - |
| ready as the last phase starts: PS, GS, HoS | 7, 4, 20 of 29 | PS and GS two thirds each, HoS 9 in 10 | - |
| a tank dead within 6 s of a later ground Cold | 0 | 0 | over 2 of 30 pulls |
| a tank dead before the 6th death (A/B/C) | 0/4/3 pulls | half | - |
| her way in the 3 s after it, median; over 12 yd | 11 yd; 4 of 11 | under 10; none from a hide | over 12 yd more often than now, or the next holder dead within 5 s of over half |
| `246 breath buttons` | 1 of 28 fails | same | over 6 |
| clean, A/B/C | 9/4/7 | 9/8/8 | - |

**Reader:** `--window` prints rows 1-3, 5 and 6 (`tank loss`). `cold button` and
`cold cover` grade a later Cold only with the holder under 50%; `399 low cover`
and `432 sacrifice` leave out dips healed within 0.75 s (13 of the 16 missed);
`cold healers` measured 38 yd where heals reach 41.5 (54 of 72 misses);
`WALK_JOBS` for the carrier and beacon walks. Still read as needless though they
dodge: bomb and Buffet hides, splash. **No new place, no tank place or run
touched. Shared code:** none.
