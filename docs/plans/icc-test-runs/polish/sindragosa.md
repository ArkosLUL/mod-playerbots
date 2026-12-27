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

**Status** on b2819878e (r44). 25N 30 of 30, 7:18 to 7:31. 25H 27 of 30 kills, 9 of 10 clean in each design, medians 6:13 to
6:17. Both pass 8 of 10. On 7bb049ffc (r43) 30 of 30 at 7:24 and 28 of 30 at 6:15. 10-man not pulled.

**Open failures** of 25H, ranked by cost:

1. *No target:* 22-23% of the raid's damage in each design, up to 87 s of the kill, mostly forced.
2. *Walks:* 27 s of casting a ranged bot a pull, 81% of its walking not needed; `stand` costs most, then the bomb hides
   (r44).
3. *Last-phase deaths:* Cleave took 5 of the first 6 dead in C's one failed pull.
4. On 90de859d4, of 60 pulls: `buffet peak` 56, `407 ticks` 55, `buffet cover` 54, `swap stacks` 29, `swap rhythm` 29,
   `backlash` 56 (waived, 187); Chilled to the Bone 15% of the last phase's damage off the tanks, no bug found.

**Fixes in place**

- r1-r42: hold, but healthy carriers first onto place 1 (r41) went out again.
- r43: a carrier's Hand of Sacrifice from 80% health, dropped under 50%; the retribution paladin's Hand and Light
  (448); the holder's taunt as she lands; damage dealers' instants on walks. Holds, every aim met.
- r44: one tomb pair a bot; ranged and healers in place until the last air tomb is gone; hunters' picks outside their
  minimum range (451). Works, but the tombs don't fall sooner, see round 44's result.

**Causes found, not fixed** (boss doc, Known gaps): Backlash bursts, healers dead as air prisoners (188, 300), no Divine
Guardian from a carrier.

**Ideas rejected**

- Her facing south, raid east; holding her on the balcony; re-dragging her
  south in the last phase (breath and tail over the raid).
- Bomb hides on the nearest tomb within 5% of the healthiest (r3): all on one.
  A Frost Resistance Totem (r10): party-only. A healers' Cold run across her
  breath line (r11). Floor height off her snapshot z (r14): 3.4 yd too high.
- Covering a stacked hider's tomb (r23, r24): 388's 40% floor instead. Ground
  area spells aimed at a tomb (r25): no sight.
- Place 1 moved into the healers' sight (r40): within Backlash of T.
- Carrier places 23 yd apart (r27): no five fit. Heal places on the tank's far
  side (r31): 7-9 s across her breath line. Low cover at 40% (r31): little gained.
- Ranged 4 yd beside the tomb's line (r32): some block rotations hide it.
- S2, M2, hides a yard farther out (r33); far shadow stop 20.5 yd (r37): no gain.
- Externals and tank buttons at every ground Cold (r10-r38): none left for the
  last phase.
- Carriers at 70% health first onto place 1 (r41): 23 of 154 stays ended in a
  death, 22 of 162 before.
- A stop at 3 Instability by health (r40 replay): 2-4 of 31 saved. A discipline
  priest's Pain Suppression on itself blocked (r40): 11 of 12 priests lived.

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
(423). Done call: 25N done; 25H at 8 of 10 on 7bb049ffc; baseline f6aff54e5.

**Open questions**

1. When the breath she is casting could kill the last-phase holder, may he use his own buttons, a second one over a
   running one, and get an external, at any Buffet stacks? Today his buttons wait for 3 stacks or 50% health, an
   external for 5 stacks, 3 (393) or 35% health. I recommend no: `sg.breathhit` reached the health of all
   7 tanks a breath killed, but of 44 who lived too.
2. May place 1, the tank healers', stand empty while every healer carrier is under 70% health? The holder
   would keep only the healers without Unchained Magic. Today one always stays (407d). I recommend no: since round 42 5
   of 53 stays begun that low ended in a death, before 14 of 50.

## Round 44 (7bb049ffc pulled: round 43 judged)

**Read:** window 241's 30 25H and 30 25N pulls, 60 and 87 air phases, by the plan's scripts, the reader's new figures and a
replay. Plan: [sindragosa-r44-build](plans/sindragosa-r44-build.md), the user's order (451).

**Verdict on round 43:** every aim met, all of it stays.

| | 90de859d4, 60 pulls | Aim in 30 | 7bb049ffc, 30 pulls |
|---|---|---|---|
| kills / clean, A/B/C | 53 / 17, 12, 18 of 20 | 8/8/8 | 28 / 9, 9, 9 of 10 |
| median kill | 6:23 | 6:23 or less | 6:15 |
| paladins dead within 13 s of a last-phase Hand | 10 of 83 | 2 or fewer | 1 of 37 |
| last-phase Hands from the holy paladin | 42 of 83 | under a third | 6 of 37 |
| holders dead within 5 s of a dropped Hand | 0 replayed | 0 | 0 |
| a tank dead before the 6th death | 15 | 6 or fewer | 2 |
| her first swing on a non-tank as she lands | 6 of 180 | 1 or fewer | 0 of 58 |

25N 30 of 30, 7:24 (7:33).

**Checked against the plan**

- Pair changes were undercounted: the script counts a hide only from the marker's note, up to 0.25 s after bots picked, and
  missed 22% of them. A damage dealer changes 1.14 times an air phase at 25H, not 0.94, and 640 of 825 at least once, not
  581.
- Hunters: the plan's one case is the rule. Of the 23 s to the 4th blast 12.8 s went to a tomb in melee reach, 9.8 s of it
  with another over 13.9 yd off standing. Auto Shots: none from within 8.8 yd, 20 from there to 13.8, 227 from beyond.
- 278 of 4,560 bots at a 25H blast stood within 2.2 yd of a tomb, inside its ice block (358 forbids it).

**Replay** of the deal on the recorded markers, tombs and damage rates. It walks and changes pairs less than the bots did
(3.8 s for 6.1), so compare its rows with each other:

| Tombs at 12.5% before the 4th blast | 25H, of 360 | 25N, of 425 | changes a dealer, 25H | walk, 25H |
|---|---|---|---|---|
| dealt at each bomb (7bb049ffc) | 292 | 201 | 0.58 | 3.8 s |
| one deal, even per pair | 307 | 225 | 0.00 | 2.8 s |
| one deal, even per tomb (built) | 307 | 244 | 0.00 | 2.8 s |
| the same, ranged to the nearest pair | 319 | 251 | 0.00 | 2.3 s |

A tank weighed as half a damage dealer changed nothing, so the deal counts bots. The last row goes past the plan: an idea
if the walk stays over 4.5 s.

**Changes**

1. *One pair for all four bombs* (`DealTombPairs`, `UpdateBombHide`, `Jobs/SindragosaWalks.cpp`). It waits 0.25 s from the
   first tomb, so a scan between two landings deals no half set. The one walk left at a marker: to the side of its own
   pair the bomb can't see. Tombs up to 6 yd apart make a pair (partners 3.0-4.9 yd, pairs 9.6 or more). Not in the plan:
   of a pair's hides in time, one outside the partner's ice block goes before a nearer one inside it. With none in time
   the nearest hide of any pair is taken, as before.
2. *Ranged and healers stay after the 4th blast* until no air tomb stands or she lands (`UpdateWalks`). `owned` feeds only
   the two movement blocks, so no cast waits by it. The release pick now wants a tomb in sight, since they can't walk into
   it. Nor can healers step into reach of anyone for those 2-3 s, as before the blast.
3. *Hunters' picks*, before and after the blast, skip a tomb inside Auto Shot's minimum range while an open one beyond it
   is in sight (`Jobs/SindragosaTargets.cpp`). With one pair, as on 10-man, they fight on as before.

**Result** (window 243, 30 pulls each on b2819878e, 60 and 89 air phases):

| | 25H (before) | 25N (before) | Aim |
|---|---|---|---|
| pair changes a damage dealer an air phase | 0.28 (1.14) | 0.16 (0.99) | missed at 25H by little; met |
| walk, tombs' landing to the 4th blast | 4.0 s (6.1) | 3.6 s (5.6) | met |
| tombs at 12.5% before the 4th blast | 287 of 360 (302) | 340 of 445 (285 of 435) | missed; met |
| tombs broken early / deaths to Frost Bomb | 0 / 0 | 0 / 0 | met |
| ranged and healers backing off after it | 0 of 666 (273 of 667) | 0 of 1,040 (434 of 1,022) | met |
| last tomb gone after it, median | 2.7 s (2.0) | 3.1 s (2.7) | missed; at 25H past 2's out of 2.4 s |

Kills and kill time are the same as before. The user ordered both changes (451), so 2 stays until they decide. Why the last tomb
falls 0.4 to 0.7 s later isn't known; that is the next read of these pulls, with `hopsum.py`'s hunter figure, not taken yet.

**Next window must show** (30 pulls each; `--window`, `air phases`). Nothing broke early and nobody died to a Frost Bomb in
147 air phases, so the plan's "half as many again" is a count here.

| | 25H now | 25N now | Expected | Back out |
|---|---|---|---|---|
| pair changes a damage dealer an air phase | 1.14 | 0.99 | 0.2 or fewer | - |
| walk, tombs' landing to the 4th blast | 6.1 s | 5.6 s | 4.5 s or less | - |
| tombs at 12.5% before the 4th blast | 302 of 360 | 285 of 435 | 320; 310 | under 260; 245: 1 goes |
| tombs broken early / deaths to Frost Bomb | 0 / 0 | 0 / 0 | 0 / 0 | over 4 or over 2: 1 goes |
| ranged and healers backing off after it | 273 of 667 | 434 of 1,022 | 0 | - |
| last tomb gone after it, median | 2.0 s | 2.7 s | 1.7 s; 2.4 s or less | over 2.4 s; 3.2 s: 2 goes |
| a hunter's damage to the 4th blast (`hopsum.py`) | 227k | - | 250k or more | under 200k: 3 goes |
| clean, A/B/C | 9/9/9 | 10/10/10 | 8 or more each | - |

**Reader:** `--air` prints and `--window` pools the first six rows. **No new place, no tank place or run touched. Shared
code:** none.
