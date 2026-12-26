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

**Status** on 90de859d4 (r42). 25N 30 of 30 clean, done rule met. 25H, 60 pulls: 53 kills at a median 6:23, clean A 17,
B 12, C 18 of 20: A and C pass, B does not. It is lost in the last phase. 10-man not
pulled. Round 43 is built, not pulled.

**Open failures** of 25H, ranked by cost (60 pulls):

1. *Tanks dying in the last phase:* before the 6th death in 15 (A 3, B 10, C 2), 10 at 3 or more Buffet stacks, mostly
   to a breath.
2. *The holy paladin dying there:* among the first 5 dead in 14 (A 3, B 9, C 2); healers are 50 of the first-six deaths
   (A 14, B 27, C 9).
3. *Hides:* `buffet peak` 56, `407 ticks` 55, `buffet cover` 54.
4. *Swaps:* `swap stacks` 29, `swap rhythm` 29; 100 of 178 to a tank without a stack (aim 75%).
5. *Chilled to the Bone:* 15% of the last phase's damage off the tanks, no bug found.
6. *Backlash on others:* `backlash` 56 (waived, 187).

**Fixes in place**

- r1-r42: hold, but healthy carriers first onto place 1 (r41) went out again.
- r43: a carrier's Hand of Sacrifice from 80% health, dropped under 50%; the retribution paladin's Hand and Light
  (448); the holder's taunt as she lands; damage dealers' instants on walks. Not pulled.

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
(423). Done call: 25N done; 25H not; baseline f6aff54e5.

**Open questions**

1. When the breath she is casting could kill the last-phase holder, may he use his own buttons, a second one over a
   running one, and get an external, at any Buffet stacks? Today his buttons wait for 3 stacks or 50% health, an
   external for 5 stacks, 3 (393) or 35% health. I recommend no: `sg.breathhit` reached the health of all
   7 tanks a breath killed, but of 44 who lived too.
2. May place 1, the tank healers', stand empty while every healer carrier is under 70% health? The holder
   would keep only the healers without Unchained Magic. Today one always stays (407d). I recommend no: since round 42 5
   of 53 stays begun that low ended in a death, before 14 of 50.

## Round 43 (90de859d4 pulled: round 42 judged)

**Read:** the 60 25H pulls of windows 235 and 237 through the pooled reader output and scripts over every last phase to
its 6th death, all 180 landings, and window 237's 30 25N pulls. Each analyst claim a fix rests on was run again.

**Verdict on round 42:** it holds, nothing goes out.

| | Expected | Window 235 | Window 237 |
|---|---|---|---|
| Judgement of Light on her, last phase | 70% or more | 93% | 93% |
| free healers' casts a second walking | 0.45 or more | 0.53 | 0.55 |
| dips under 35% answered in 1.5 s, a healer ready / only a Hand | 9 in 10 | 30 of 32 / 5 of 5 | 24 of 28 / 12 of 13 |
| `cold hits` / `366 cold runs` | 2 / 1 pulls | 3 / 2 | 2 / 2 |
| healers among the first 6 dead (A/B/C) | under 30 | 15 (4/8/3) | 35 (10/19/6): missed |
| a tank dead before the 6th death | 6 or fewer | 4 (1/3/0) | 11 (2/7/2): missed, back-out was over 12 |
| healer mana at the end | 50% or more | 67% | 62% |
| clean | 8/8/8 | 9/7/9 | 8/5/9: B missed |

Per design: A and C reach 8 of 10 in both, B in neither. Kills 26 and 27, median 6:23. 25N 30 of 30, 7:33.

**Why B loses more.** A tank falls before the 6th death in 10 of its 20 pulls (A 3, C 2), the holy paladin is among the
first 5 dead in 9 (A 3, C 2), and 11 of those 14 pulls are not clean. The two belong together: with the paladin dead or
tombed 19 of 46 dips under 35% end in the holder's death within 4 s, else 2 of 242. B holds her with a druid and a
warrior, who dip more. Raid damage and healing are alike in all three.

**Causes and fixes** (`Jobs/SindragosaSupport`, `Tanks`, `Walks`, `Classes/SindragosaActions`)

1. *Tuned, Hand of Sacrifice from a carrier.* 7 of 15 the holy paladin cast under Unchained Magic cost it its life
   within 13 s, 1 of 27 without. A carrier now needs 80% health, not 50%: that refuses 10 of the 15, 5 of the 7 deaths
   among them. The cover then falls to a retribution paladin (432 a), ready at 7 of those 10. Two had nobody.
2. *Tuned, the Hand is dropped sooner:* paladin under 50% (was 30%) and 20 points below the holder, who still needs 50%.
   Replayed over 83 Hands it cuts 52, 5 of the 10 deaths 1.5-8.6 s early. No holder fell under 35% in the time cut, 3
   did with those hits put back in the last 2 s, none died.
3. *Bug, her first swing after an air phase kills a damage dealer:* 6 of 180 landings (A 2, B 1, C 3), 75-205k each. In
   5 the holder had been tombed in that air phase (5 of 23 such landings, 1 of 157 others). The core suppresses the
   threat of a tank it saw stunned until he makes threat again or taunts, and the taunt duty waited for a victim, which
   she lacks in the air. The holder now taunts in the last 15 yd of the descent.
4. *Bug, damage dealers cast nothing as they walk:* a walk under way took each tick. Ranged cast 24% of their walking
   time, melee 19%, standing 74% and 66%. A stand, Buffet hide or Unchained walk under way now leaves the tick to their
   rotation, whose cast times stay refused while moving. Walks out of a hazard keep every tick, carriers stay silent.

No reason to walk is added, none removed.

**Decision 448, built into this round:**

5. *Who gives the Hand.* A retribution paladin was ready at 32 of the holy paladin's 42 last-phase Hands; 2 of 41
   retribution Hands cost their paladin its life within 13 s, 8 of 42 holy ones. It now goes ahead of the holy paladin's
   at the breath, Cold and landing covers and, under 35%, while that one carries Unchained Magic, a global cooldown
   counted as ready. Priests stay first, a carrying retribution paladin last.
6. *A stand-in for Judgement of Light* (443 c): in the last phase, one retribution paladin, its Wisdom held meanwhile.
   One was up with the Light off her and the holy paladin dead or tombed for 168 s of 7,317 (A 46, B 100, C 22): 2.3%
   of the phase, about 0.25% of its healing.

**Left alone:** B's druid and warrior take 10 of the 15 first tank deaths at 3 or more Buffet stacks, mostly to a
breath: open question 1. Paladins that died without a Hand were mostly silent carriers without a place, under Frost
Aura.

**Next window must show** (25H; `--window`, `--guide`):

| | 90de859d4, 60 pulls | Expected in 30 | Back out |
|---|---|---|---|
| paladins dead within 13 s of a last-phase Hand | 10 of 83 | 2 or fewer | retribution ones over 4: 5 goes |
| last-phase Hands from the holy paladin | 42 of 83 | under a third | - |
| holders dead within 5 s of a dropped Hand | 0 replayed | 0 | over 3: 2 goes |
| the holy paladin among the first 5 dead | 14 (3/9/2) | 4 or fewer | - |
| a tank dead before the 6th death | 15 (3/10/2) | 6 or fewer | over 12: 1 goes |
| her first swing on a non-tank as she lands | 6 of 180 | 1 or fewer of 90 | a tank dead within 10 s of a landing in over 2 pulls: 3 goes |
| casting while walking, ranged / melee | 24% / 19% | 35% / 25% or more | - |
| `cold hits` / `366 cold runs` | 5 / 4 pulls | 2 / 2 | over 4 of either: 4 goes |
| ranged out of her sight at a covered Buffet cast | 83% | 83% | under 75%: 4 goes |
| clean, A/B/C | 17/12/18 of 20 | 8/8/8 | - |
| median kill | 6:23 | 6:23 or less | - |

25N stays 30 of 30 clean; 2-4 run there too.

**Reader:** `--window` counts her first swings on non-tanks as she lands. `399 low cover` and `432 sacrifice` hold a
carrier's Hand to the 80% floor. `338 circle` graded grips whose warlock ran behind the last phase's tomb, as 385 asks:
178 of the 183 others ported, so it no longer does.

**No new place, no tank place or run touched. Shared code:** none.
