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

**Status.** 25N on f8552ef2d: 30 of 30 clean, done rule met. 25H on 360f5758b
(r40), 30 pulls: clean A 9, B 4, C 7 of 10, kills 9, 4, 9 at a median 6:17-6:22
(r38: 9, 4, 7; r39: 4, 4, 3). All 8 wipes in the last phase. 10-man not pulled.
Round 41 is built, not pulled.

**Open failures** of 25H, ranked by cost:

1. *Healers dying in the last phase:* 46 of its 86 first-six deaths (A 7, B 18,
   C 21), 18 of them falling on place 1 (r41).
2. *Chilled to the Bone:* 15% of its damage off the tanks, no bug found.
3. *Hides:* 8% of the hiders at a covered Buffet cast hit, 6% still walking;
   `buffet peak` 29, `407 ticks` 28, `buffet cover` 24.
4. *Backlash on others* 16.1 a pull (aim 7-8), `backlash` 27 (waived, 187).
5. *Tanks dying there:* before the 6th death in 5 of 30.
6. *Swaps:* `swap rhythm`, `swap stacks`, `357 swap` 14; 103 of 156 to a tank
   without a stack (aim 75%).
7. *Healing:* a cast heal under way at 36% of swings, 48% of breaths (aim 60).

**Fixes in place**

- r1-r39: hold.
- r40: holds, no back-out; missed: healers dead 46, place 1 6.4 per 1000 s, a
  third paladin under his Hand, silent 33%, clean B and C.

**Causes found, not fixed**

- *Backlash bursts:* a beaconed carrier or one on a Cold run crosses the raid as
  its Instability drops, 13-22 hit at once.
- *Healers dead as air prisoners,* 6 in 30 pulls: `asphyxiation` (188, 300).
- *No Divine Guardian from a carrier:* B, whose only such paladin heals, casts a
  third of the others'; one saves about 1.4 s of the raid's damage taken.

**Ideas rejected**

- Her facing south, raid east; holding her on the balcony; re-dragging her
  south in the last phase (breath and tail over the raid).
- Bomb hides on the nearest tomb within 5% of the healthiest (r3): all on one.
- A Frost Resistance Totem (r10): party-only. A healers' Cold run across her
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

**Open questions:** (1) when the breath she is casting could kill the last-phase
holder, may he use his own buttons, a second one over a running one, and get an
external, at any Buffet stacks? Today his buttons wait for 3 stacks (246) or
health under 50%, an external for 5 (246), 3 (393) or 35% health (399b). I
recommend no: `sg.breathhit` reached the health of all 7 tanks a breath killed,
but of 44 who lived too.
(2) May place 1 stand empty while every healer carrier is under 70% health? In 40
of 61 stays begun that low no other carrier was healthier, and 11 of the 16 that
ended in a death were among them. The low one would take the far shadow or 3, and
the holder would keep only the healers without Unchained Magic. I recommend yes;
today one always stays there (407d).

## Round 41 (360f5758b pulled: round 40 judged)

**Read:** window 229's 30 25H pulls through the reader's `--window` output and scripts over every last phase to its 6th
death. Each analyst claim a fix rests on was run again.

**Verdict on round 40** (A/B/C). No back-out fires. 22 kills, 20 clean, as round 38; round 39's 11 was a low draw.

| | Expected | Read |
|---|---|---|
| healers among the last phase's first 6 dead | under 30 | 46 (7/18/21), was 51: missed |
| dead on place 1, per 1000 s there | under 5 | 6.4 (0/14.0/5.6), was 10.4: missed |
| a tank dead before the 6th death | 6 or fewer | 5 (1/2/2), was 12: met |
| paladins dead under a Hand | 2 or fewer | 3 of 39, no tank dead within 5 s of the 12 dropped: missed by one |
| Guardian Spirits off the tanks from 45% | 0 | 0: met |
| Guardian Spirit ready as the phase starts | over 13 | 18 of 30: met |
| `244 purge` | 3 or fewer | 2: met |
| healer time silent | 30% | 33%: missed |
| clean | 8/8/8 | 9/4/7: B and C missed |

**Picked:** place 1. A healer died in a stay there or within 8 s of it in 1 of 59 stays in A, 10 of 45 in B, 11 of 58 in
C; on place 3 in 6 of 95. 18 of the 46 healers above began their fall from 70% health on it. The scoreboard's Frost Aura
is how they end: B 23 and C 25 of the first six dead over all pulls, A 4. Silent there a healer gets 1.0k healing a
second, on place 3 2.4k, in the far shadow 2.8k: a raid healer's lowest player stood there at 125 casts and got 1 of
them, elsewhere 36-62%.

**Causes and fixes** (`Jobs/SindragosaUnchained`, `Heals`, `Classes/SindragosaMultipliers`, `Definition`)

1. *Bug, carriers spend their 4 Instability on totems.* Place 1 lies over 30 yd from the raid's totems, where the class
   code drops the set anew, above its heals. 64 of the shamans' 290 stacks were totems, 10 of the paladins' 209 Divine
   Favor; one shaman came at 48% health, cast four totems, fell silent without a heal and died. The raid lost its totems
   too. Restoration shamans are 16 of the 46, one healer in five. Healers carrying Unchained Magic now cast neither, nor
   totems on a walk; Mana Tide stays.
2. *Bug, a carrier kept place 1 with nothing left to wait for.* Stopped for a grip, a beacon or its stacks and free of
   Instability it stayed, unhealed: 331 s, one stop up to 24 s. It goes back to the raid now, and nobody walks out to a
   place in the last 5 s before a grip's stop (30 stays on all places passed without a cast in one).
3. *Bug, round 40's self heal was passed by.* Beacon of Light, Renew, Sacred Shield and Fear Ward went on tanks at 60% or
   more while the healer was due its own heal; five of the dead cast Beacon of Light last, at 7-47%. The beacon waits,
   and class heals and buffs on others and the pre-heals on beaconed players are held then. Spike answers still go out.
4. *Tuned, the self heal from 60% instead of 45%.* The 5 s of silence cost two Frost Aura ticks and the Backlash, 45-55%
   at 3 stacks: 6 of 13 going silent under 55% died within 12 s, none of 39 at 85% or more. Replayed, 54 of 223 tank
   casts turn instead of 25, about 1 more a pull. A holder under 60% still comes first (399c).
5. *Tuned, who takes place 1.* Of 58 stays begun under 70% health 15 ended in a death, of 104 others 7. Carriers at 70%
   or more now pick first; before, fewest Buffet stacks did. In 14 of the low ones a healthier carrier picked in the
   same moment. A low one with no healthier beside it still takes place 1 (407d): open question 2.

No reason to walk is added: 2 ends stays that heal nobody, 5 only changes the place.

**Left alone:** Chilled to the Bone, 15% of the last phase's damage off the tanks: the stop at 4 holds (2.5% of melee
ticks above it). Six healers dead as air prisoners: heals see them only from inside the block (188). B's one raid cover
paladin is its holy one, refused while a carrier: B cast 5 Divine Guardians, A 15, C 14, but one saves about 65k, 1.4 s
of the raid's damage taken. `melee flank` costs 1.7 s. The healers' Unchained Magic walks take 3-4% of their last phase
in every design.

**Next window must show** (25H; `--window`, `healer loss`):

| | 360f5758b | Expected | Back out |
|---|---|---|---|
| stays on place 1 ending in a death | 22 of 162 (1/10/11) | 14 or fewer | over 1 in 7: 5 goes |
| of them begun under 70% health | 58 | 45 or fewer | - |
| held there without Instability | 331 s | under 60 | - |
| totems and Divine Favors cast by carriers | 77 | 5 or fewer | - |
| healers among the last phase's first 6 dead | 46 (7/18/21) | under 30 | over 51: 2 goes |
| a tank dead before the 6th death | 5 pulls | 6 or fewer | over 9: 4 back to 45% |
| healer time silent | 33% | 33% or less | over 38%: 2 goes |
| clean, A/B/C | 9/4/7 | 8/8/8 | - |

25N stays 30 of 30 clean; only fix 1 runs there.

**Reader:** `healer loss` prints rows 1-4. **No new place, no tank place or run touched. Shared code:** none.
