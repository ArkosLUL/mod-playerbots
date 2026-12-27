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
air damage only as she rises, beacons and lands. The freeze comes about 0.25 s
before the 1st marker, its Ice Tombs (652,626 at 25, 301) 0.5 s later, the 4th
blast 23.9 s after it and Asphyxiation (8% a s) 1.4 s before that.
Blistering Cold: Icy Grip 33.5 s after the pull (32-37 s after touchdown),
skipping holders of her Tank Marker 71038 (her melee in the last 30 s), then a 5
s cast, 25 yd. Tail Smash 20 s after the pull (16-20 s after touchdown), then
every 22-27 s, 20 yd round a point 20 yd behind her; one due in the Cold cast
fires as it lands. Cleave chains 10 yd off her victim through her
front; Frost Breath is a 24° cone (10N 75°), 60 yd. 25H Frost Bomb hits
150-200k, prisoners too, whose block (69700) cuts Frost by 99% until they give
an attack order; 25H runs under the 30% zone buff (205). Heroic's last
phase is lost to healing: Unchained Magic silences 2.7 of the 5 healers for 30
of every 32.6 s (80 on the real server, the user: no report now).

**Layout** (every stand and its bounds: boss doc, Layout; 334-340 r24, F r25, S,
H, HT r28, MT r35). Held at L (4419.19, 2484.57) facing east, her side to the
balcony; the holder waits at T before every landing. The Cold run drifts her
about 6 yd east a Cold, to (4419.19, 2478.31) by the last phase, 47 yd off the
far shadow, so heroic hides end 21 yd off it (r37). Splash
dodges at the last-phase tomb start at 11 yd (r33), every walk waits outside or
crosses in time (r34).

**Heroic carriers** (places: boss doc, Layout; 368 r27, 383 r28, r29, 407 r32,
409d r33, 414 r34). Six slots on five places, healers 1-3, DPS 4-6, each role
its own first. Each gives way up to 5 yd to the raid's spots, else stays,
fouled. A carrier waits there 29-42 s after the last cast (`stay N`); as
Instability starts it picks once, a slot or `park`, for the fewest players in
reach. Last phase, one healer a place: 1 for the tanks, the far shadow, 3 in her
sight; from 3 Buffet stacks off 1 and 3 to the far shadow; shared only when none
is free. 4 Instability alone, 2 with a carrier within 20.5 yd. 5 stands with 6;
damage dealers silent, with the ranged unless Instability is on them or she is
under 7%. No casts from 37% to the phase's start. No floor in the far shadow
(her 13 yd east): 1 and 2 only. Normal skips the places.

**Clocks.** `sg.tick` counts her Buffet casts (407, r32), timed off her aura 70128
(r38; `Jobs/SindragosaBuffet`). The tomb model holds air tombs to 0.4 s after the 4th
blast, floor 10%, 10-man 15% (359; `--model`).

**Status** on b2819878e and 547835028 (both r44's code). 25N 60 of 60, 7:18 to 7:31. 25H clean A 19, B 17, C 19 of 20,
medians 6:13 to 6:23. Both pass 8 of 10. 10-man not pulled.
Round 45, window 261 (`2aad9b056`): 30 of 30 clean at 25H and at 25N, every aim met.

**Open failures** of 25H, ranked by cost:

1. *The last air tomb* 2.7 s after the 4th bomb (25N 3.4): the west pair short of bots, mended in r45: 2.0 s, 25N 2.4.
2. *No target:* 22-23% of the raid's damage in each design, up to 86 s of the kill, mostly forced.
3. *Walks:* 24 s of casting a ranged or healer bot a pull, 79% of its walking not needed; `stand` costs most.
4. *Last-phase deaths:* her breath through the raid once the holder falls; one a swap taunt turned (r45).
5. Of 30 on 547835028: `buffet peak` 28, `407 ticks` 27, `buffet cover` 27, `swap stacks` 14, `swap rhythm` 14, `backlash`
   30 (waived, 187); Chilled to the Bone 15% of the last phase's raid damage, no bug found.

**Fixes in place**

- r1-r42: hold, but r41's healthy carriers first onto place 1.
- r43: a carrier's Hand of Sacrifice from 80% health, dropped under 50%; the retribution paladin's Hand and Light
  (448); the holder's taunt as she lands; damage dealers' instants on walks. Holds, every aim met.
- r44: one tomb pair a bot; ranged and healers in place until the last air tomb is gone; hunters' picks outside their
  minimum range (451). Walks and changes fell, 2 and 3 hold, the deal starved the west pair.
- r45: every pair dealt and kept; the swap taunt from 1.5 yd off T. Not pulled.

**Causes found, not fixed** (boss doc, Known gaps): Backlash bursts, healers dead as air prisoners (188, 300), no Divine
Guardian from a carrier.

**Ideas rejected**

- Her facing south, raid east; holding her on the balcony; re-dragging her
  south in the last phase.
- Bomb hides on the nearest tomb within 5% of the healthiest (r3): all on one.
  A Frost Resistance Totem (r10): party-only. A healers' Cold run across her
  breath line (r11). Floor height off her snapshot z (r14): 3.4 yd too high.
- Ranged dealt to the nearest tomb pair, the west pair a bot more (r45 replay): fewer tombs worn, no gain.
- Covering a stacked hider's tomb (r23, r24): 388's 40% floor instead. Ground
  area spells aimed at a tomb (r25): no sight.
- Place 1 moved into the healers' sight (r40): within Backlash of T.
- Carrier places 23 yd apart (r27): no five fit. Heal places on the tank's far
  side (r31): 7-9 s across her breath line. Low cover at 40% (r31): little gained.
- Ranged 4 yd beside the tomb's line (r32): some block rotations hide it.
- S2, M2, hides a yard farther out (r33); far shadow stop 20.5 yd (r37): no gain.
- Externals and tank buttons at every ground Cold (r10-r38): none left for the
  last phase.
- Carriers at 70% health first onto place 1 (r41): no fewer deaths.
- A stop at 3 Instability by health (r40 replay): 2-4 of 31 saved. Pain Suppression
  off oneself (r40): 11 of 12 priests lived.

**User answers in force** (`icc-test-runs.PLAN.md` Decisions): every difficulty
and size, a design without the class skips the job (30); Instability hold (83);
healer split (85); Nitro budget (114); spare Aura Mastery (118); every mechanic
in every pull (131); heroic grip stop (141); one tomb pair a bot for all four bombs, no
backing off a tomb after the 4th (451, amending 142); a heroic carrier keeps its ground node into the air until Instability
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
Sacrifice under 35% (432 a), ahead of the holy paladin's at every planned cover and
while that one carries Unchained Magic (448 a); a retribution paladin judges Light
while no holy one can (443 c, 448 b); a lone able healer on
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
(423). Done call: 25N done; 25H at 8 of 10 since 7bb049ffc.

**Open questions**

1. When the breath she is casting could kill the last-phase holder, may he use his own buttons, a second one over a
   running one, and get an external, at any Buffet stacks? Today his buttons wait for 3 stacks or 50% health, an
   external for 5 stacks, 3 (393) or 35% health. I recommend no: `sg.breathhit` reached the health of all
   7 tanks a breath killed, but of 44 who lived too.
2. May place 1, the tank healers', stand empty while every healer carrier is under 70% health? The holder
   would keep only the healers without Unchained Magic. Today one always stays (407d). I recommend no: since round 42 5
   of 53 stays begun that low ended in a death, before 14 of 50.

## Round 45 (547835028 pulled: round 44 judged)

**Read:** windows 243 and 253, 60 pulls a size on round 44's code, 120 air phases at 25H and 177 at 25N, beside 60 25H
pulls on `7bb049ffc`; a replay of the tomb deal on all of them; every last-phase breath of the 120 25H pulls.

**Verdict on round 44** (25H, windows 243 / 253; A/B/C are 253's):

| | before | aim | now | A/B/C |
|---|---|---|---|---|
| pair changes a damage dealer an air phase | 1.14 | 0.2 | 0.28 / 0.24 | 0.23, 0.29, 0.21 |
| walk, tombs' landing to the 4th blast | 6.2 s | 4.5 s | 4.0 / 4.0 s | 3.8, 4.3, 4.0 |
| tombs at 12.5% before it, of 360 | 302, 278 | 320 | 287 / 268 | 83, 92, 93 of 120 |
| last tomb gone after it, median | 2.0 s | 2.4 s or less | 2.7 / 2.7 s | 2.7, 2.5, 2.9 |
| a hunter's damage to the 4th blast (`hopsum.py`) | 227k, 223k | 250k | 223k / 223k | - |
| broken early, bomb deaths, backing off | 0, 2, 40% | 0 | 0 / 0 | 0 |
| clean | 9/9/9 | 8 each | 9/9/9, 10/8/10 | |

25N: 0.16, 3.6 s, 343 of 438, last tomb 3.1 / 3.4 s, 30 of 30 twice.

- *Change 2 (standing still) stays*, though 2.7 and 3.4 s are past its outs of 2.4 and 3.2 s: it isn't the cause. With
  every tomb at 12.5% or less at the blast the last goes in 1.7 s (1.9 before), the raid's damage on tombs in those 2 s
  is the same (174k a second, 176k).
- *Change 3 (hunters)* did nothing measurable, above its out of 200k: stays.
- *Change 1 (one pair a bot)* had the fault below: mended, not taken out.

**Picked: the last tomb falls late because the west pair is short of bots.**

- A tomb over 20% at the blast: 4 of 120 phases before, 68 now, median 50% there, gone 3.9 s after it. It is a west one
  (x 4426): over 25% in 62 of 120, the other two pairs in none.
- The west hides lie 24 yd off the stage, 3.4 s plus the 1 s margin, and 4.7 s were left. The deal skipped a pair whose
  hide wasn't in time by then. Dealt it, a bot whose own tick came some 100 ms later no longer had the time, took the
  nearest hide, and `UpdateBombHide` made that its pair for good. By the time left over: under 0 ms the west pair got 1
  of 15 bots; at 0.3 s 3, with 5 still south and the missing ones north; from 0.5 s 5, 5, 5.
- After the blast, in those 68 phases: melee half on the last tomb and a third on another, ranged the same, their first
  hit on it 2.4 s after the blast. 62% of the ranged shooting another had it behind a block, 38% saw it, mostly with their
  own tomb still up, which has to break too. Half of all casts are area spells and cooldowns. Nothing to mend there. The
  prisoner counts only by its place in the west pair.

**Replay** (120 phases at 25H, 177 at 25N; damage scaled once a size so that the built rule reads like the live pulls, which
had 555 of 720, 68, 62 and 683 of 883, 85):

| | 25H: tombs at 12.5% | phases with one over 20% | west over 25% | 25N: tombs | lone west tomb over 25% |
|---|---|---|---|---|---|
| built | 579 of 720 | 70 | 57 | 672 of 883 | 75 |
| the dealt pair kept | 598 | 49 | 32 | - | - |
| and every pair dealt | 620 | 37 | 18 | 697 | 6 |
| **and dealt as the set is complete** | 629 | 27 | 14 | 721 | 5 |
| only that last one | 592 | 52 | 35 | - | - |
| ranged to the nearest pair, built / with the fix | 498 / 518 | 100 / 91 | 80 / 65 | - | - |
| west dealt one bot more | 625 | 35 | 22 | - | - |

**The 319 of 360 for ranged at the nearest pair is refuted**: that replay dealt at the landing with no late bot, so it never
saw the west pair starve. With 10% more or less damage
the fix still leaves far fewer slow phases (37 to 1, 104 to 80), but with 10% less no more worn tombs.

**Design B's two lost pulls**

- 631_70: a rule of ours. The new holder taunted 4 yd short of T, on its walk from F, 0.05 s before the last phase's first
  breath. She turned to 280° and the cone took a healer walking to place 1; with four healers the holder fell at 5:17. Over
  120 pulls 6 of 120 first breaths were turned 4° or more, all by such a taunt, and killed 4 healers; the 114 straight ones hit
  no one but tanks. A later one killed a fifth. By design 3, 1, 1: chance, not B.
- 631_90: chance. The holder died to two swings 1.9 s apart and the next breath took 9 ranged with her at 0.3%.

**Changes**

1. *The west pair gets its share* (`DealTombPairs`, `UpdateBombHide`, `Jobs/SindragosaWalks.cpp`). Every pair is dealt, in
   time or not; a bot that can't make its own pair's hide takes the nearest and goes to its pair at the next marker,
   once 15 yd. Dealt as soon as nobody is beaconed and every frozen player has his tomb (the core spawns each 0.5 s after the
   freeze), else after the 0.25 s as before. Still one pair a bot (451); r44's plan left a pair without a hide in time
   undealt and let a bot leave its own for good. On 10-man, one pair, only the earlier deal shows.
2. *The swap taunt from 1.5 yd off T*, from 5 (`Jobs/SindragosaTanks.cpp`): 4° of turn at most, 0.5 s later. Place 1 lies 4°
   outside a straight cone. Who swaps and when stays.

**Next window must show** (30 pulls each; `--window`):

| | 25H now | 25N now | Expected | Back out |
|---|---|---|---|---|
| phases with a tomb over 20% at the 4th blast | 36 of 60 | 55 of 88 | 18; 25 | over 30; 48: 1 goes |
| last tomb gone after it, median | 2.7 s | 3.4 s | 2.1 s; 2.5 s | over 2.7 s; 3.4 s: 1 goes |
| tombs at 12.5% before it | 268 of 360 | 343 of 438 | 300; 360 | under 260; 330: 1 goes |
| broken early / deaths to Frost Bomb | 0 / 0 | 0 / 0 | 0 / 0 | over 4 or over 2: 1 goes |
| pair changes, walk a damage dealer | 0.24, 4.0 s | 0.16, 3.6 s | 0.3 or fewer, 4.5 s or less | - |
| breaths turned by a swap taunt / dead by them | 2 / 2 | - | 0 / 0 | - |
| `357 swap` | 13 of 30 | - | 13 or fewer | over 18: 2 goes |
| `359 hold`, `asphyxiation` | 26, 19 of 30 | - | 12, 10 | - |
| clean, A/B/C | 10/8/10 | 10/10/10 | 8 or more each | - |

**Reader:** `--air` and `--window` count phases with a tomb over 20% and dealers away from their pair (`sg.pair`, new);
`--tanks` and `--window` list breaths a swap taunt turned. **No new place, no tank place or run touched. Shared code:** none.
