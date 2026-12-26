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
hide hits by cause, the opening's threat, tank and healer deaths), tests in `tools/botobs/tests/test_sindragosa.py`. Mechanics,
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

**Status.** 25N on f8552ef2d: 30 of 30 clean, done rule met. 25H on f8552ef2d
(r39), 30 pulls: clean A 4, B 4, C 3 of 10, kills 5, 8, 6 at a median 6:19-6:25
(r38: 9, 4, 7 and 10, 5, 7). 10-man not pulled. Round 40 is built, not pulled.

**Open failures** of 25H, ranked by cost:

1. *Healers dying in the last phase:* 51 of its 122 first-six deaths, 40 of
   them carriers' (r40: 1-3).
2. *Tanks dying there:* before the 6th death in 12 of 30.
3. *Hides:* 11% of the hiders at a covered Buffet cast hit, 7% still walking;
   `buffet peak`, `407 ticks` 28, `buffet cover` 27.
4. *Backlash on others* 12.7 a pull (aim 7-8), `backlash` 28 (waived, 187).
5. *Swaps:* `swap rhythm` 22, `swap stacks` 21, `357 swap` 11; 88 of 151 to a
   tank without a stack (aim 75%).
6. *Healing:* a cast heal under way at 34% of swings, 50% of breaths (aim 60).

The rest, no deaths seen: boss doc § Test runs.

**Fixes in place**

- r1-r36 (357-423): hold, no back-out pending.
- r37: ice guard, hides off the far shadow, tomb break hold, swap: hold. Tricks:
  corrected in r39.
- r38: holds; missed: hiders hit 10.6% (6).
- r39: holds, no back-out; missed: Pain Suppression and Guardian Spirit ready.

**Causes found, not fixed**

- *Backlash bursts:* a beaconed carrier or one on a Cold run crosses the raid as
  its Instability drops, 13-22 hit at once: no good answer found.
- *Silent on place 1 without Instability* (a grip, a beacon, stacks): 7 of 24
  deaths there; nobody can heal it, and a self heal would burst in the raid.

**Ideas rejected**

- Her facing south, raid east; holding her on the balcony; re-dragging her
  south in the last phase (breath and tail over the raid).
- Bomb hides on the nearest tomb within 5% of the healthiest (r3): all on one.
- A Frost Resistance Totem (r10): party-only. A healers' Cold run across her
  breath line (r11). Floor height off her snapshot z (r14): 3.4 yd too high.
- Covering a stacked hider's tomb (r23, r24): 388's 40% floor instead. Ground
  area spells aimed at a tomb (r25): no sight; the AoE aims between tombs.
- Carrier places 23 yd apart (r27): no five fit. Heal places on the tank's far
  side (r31): 7-9 s across her breath line. 3 Instability, low cover at 40%
  (r31 replays): little gained.
- Ranged 4 yd beside the tomb's line (r32): some block rotations hide it.
- S2, M2 and hides a yard farther out (r33); the far shadow's stop back at
  20.5 yd (r37): nothing gained.
- Externals and tank buttons at every ground Cold (r10-r38): none left for the
  last phase.
- A stop at 3 Instability by health (r40 replay): 2-4 of 31 saved. A discipline
  priest's Pain Suppression on itself blocked (r40): 11 of 12 priests lived.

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
holder (404; from her 45% on, r40); she is held at L facing east, the raid on
the balcony at her north flank (334); the test starts on the balcony (335); air tombs as a triangle of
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
breath killed, but on 44 who lived too.

## Round 40 (f8552ef2d pulled: round 39 judged)

**Read:** `w227-sindragosa-25h-job1.md`, 30 25H pulls, and round 38's 30 beside
them, as the causes below are older than round 39. The analyst's report checked
where a fix rests on it.

**Verdict on round 39** (A/B/C). No back-out fires.

| | Expected | Read |
|---|---|---|
| she turns to a non-tank in the first 60 s | 1 or none | 1 of 30: met |
| Tricks targets braked | under 1 in 5 | 0 of 58: met |
| ready as the last phase starts: PS, GS, HoS | 20, 20, 27 | 12, 13, 28 of 30 (6/3/8, 5/5/10, 1/5/10): PS and GS missed, most spent on the first landing, which 209 asks for |
| a tank dead within 6 s of a later ground Cold | 0 | 0: met |
| a tank dead before the 6th death | half | 12 pulls (4/5/3), was 7: missed |
| her way after it, median; over 12 yd | under 10; none from a hide | 3 yd; 3 of 15, all from a hide |
| `246 breath buttons` | 1 | 0 fails |
| clean | 9/8/8 | 4/4/3: missed, p 0.04 against round 38, whose 20 looks high |

**Picked:** healers' deaths. They are 42 (r38) and 51 (r39) of the last phase's
first-six deaths, C 25 in its 10 pulls, and leave the holder with one healer.

**Causes and fixes** (`Jobs/SindragosaHeals`, `Unchained`, `Support`, `Common`,
`State/SindragosaTick`, `Definition`)

1. *Bug, nobody sees place 1.* Up to the 6th death 826 heals were cast past a
   healer under 65% there, within 38 yd, and none went to it (elsewhere 17%); it
   sent none to the raid either. Silent on it they died 15.2 and 17.5 times per
   1000 s (r38, r39), silent elsewhere 4.4 and 4.2: 25 of 79 deaths. Its duty is
   the tanks, so it kept healing a tank at 60-100% while it fell: 16 of the 23
   with casts before had one this turns. Now it heals itself when the
   next Backlash would leave it under 45% (`HealsSelfFirst`), about 1 in 7 of
   its casts on tanks; a holder under 60% stays first (399c).
2. *Bug, the heal pick ignores Backlash.* In pull 16 two healers 22 yd off cast on
   players at 57-67% beside a carrier at 37%, 10.7k (29%) from its own Backlash.
   Carriers now count with the health it leaves (`HealthPctAfterBacklash`), those
   at 85% or more with their own, here and in 1: no heal fits in.
3. *Bug, paladins dead under their own Hand of Sacrifice:* 13 of 119 in both
   windows, 8 of 31 in r39's last phases, 3 healers and a dealer among the first
   two deaths of their pulls. Nothing at the cast tells them, the health under it
   does. The holder now drops the Hand with the paladin under 30% and himself at
   50% or more: 35 of the 119, 9 of the 13 dead among them, no tank dead within
   13 s. When a Hand is cast stays as it was.
4. *Bug, the last phase's cooldowns gone just before it.* (a) 404 keeps Guardian
   Spirit for the holder from the phase's start; 5 of 30 went to others at
   35-38%, and a tank died while 4 of them cooled. Now from 45%. (b) The holy
   paladin cast Avenging Wrath 5-20 s before the phase in 14 of 29 pulls; it locks
   Divine Shield for 30 s, so 244's purge came 11-52 s late and he stayed silent.
   Held from 45% until the purge, or her 5%, while Divine Shield is ready.

*Left alone:* `melee flank` 28 costs 2.3 s a kill. `338 circle`, `383 healer
ground`, `cold healers`: no death tied to them. A retribution paladin's Hand on
the holder at 50% instead of 35% would have had time in 2 more of 12 deaths.
Pull 27 opened with two healers dead to her first swings, the known gap.

**Next window must show** (25H; `--window`, `--guide`):

| | f31924e91, f8552ef2d | Expected | Back out |
|---|---|---|---|
| healers among the last phase's first 6 dead | 42, 51 | under 30 | over 51: fix 2 goes |
| dead on place 1, per 1000 s there | 8.7, 10.4 | under 5 | over 9: the self heal goes |
| a tank dead before the 6th death | 7, 12 pulls | 6 or fewer | over 12: fixes 1 and 3 first |
| paladins dead under a Hand | 3 of 38, 8 of 31 | 2 or fewer | a tank dead within 5 s of a dropped Hand in over 3 pulls |
| Guardian Spirits off the tanks from 45% | 2, 5 | 0 | - |
| Guardian Spirit ready as the last phase starts | 4 of 29, 13 of 30 | over 13 | under 13: fix 4a goes |
| `244 purge` | 14 of 30 fail | 3 or fewer | over 10: fix 4b goes |
| healer time silent | 32, 33% | 30% | - |
| clean, A/B/C | 9/4/7, 4/4/3 | 8/8/8 | - |

25N stays 30 of 30 clean.

**Reader:** `--window` prints `healer loss`. **No new place, no tank place or run
touched. Shared code:** none.
