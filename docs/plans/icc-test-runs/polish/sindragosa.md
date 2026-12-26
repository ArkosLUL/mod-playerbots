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

**Status.** 25N on f8552ef2d: 30 of 30 clean, done rule met. 25H on e548a2feb
(r41), 30 pulls: clean and kills A 9, B 4, C 5 of 10 at a median 6:19-6:24 (r38:
9, 4, 7; r39: 4, 4, 3; r40: 9, 4, 7). All 12 wipes in the last phase. 10-man not
pulled. Round 42 is built, not pulled.

**Open failures** of 25H, ranked by cost:

1. *Healing in the last phase:* 27-30k a second against 45k taken; healers are
   35 of its 91 first-six deaths (A 10, B 14, C 11).
2. *Tanks dying there:* before the 6th death in 9 of 30 (B 5).
3. *Chilled to the Bone:* 15% of its damage off the tanks, no bug found.
4. *Hides:* 10% of the hiders at a covered Buffet cast hit, 7% still walking;
   `buffet peak` 30, `407 ticks` 28, `buffet cover` 28.
5. *Backlash on others* 14.4 a pull (aim 7-8), `backlash` 30 (waived, 187).
6. *Swaps:* `swap rhythm` 21, `swap stacks` 20, `357 swap` 14; 84 of 160 to a
   tank without a stack (aim 75%).
7. *Heals ahead:* a cast heal under way at 39% of swings, 51% of breaths (aim 60).

**Fixes in place**

- r1-r40: hold.
- r41: holds, but healthy carriers first onto place 1 went out again.

**Causes found, not fixed**

- *Backlash bursts:* a beaconed carrier or one on a Cold run crosses the raid as
  its Instability drops, 13-22 hit at once.
- *Healers dead as air prisoners,* 6 in 30 pulls: `asphyxiation` (188, 300).
- *Damage dealers cast no instant on her walks* (r42).
- *No Divine Guardian from a carrier:* B, whose only such paladin heals, casts a
  third of the others'; one saves about 1.4 s of the raid's damage taken.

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
the holder would keep only the healers without Unchained Magic. Today one always
stays there (407d). Round 42 took most of it away: 5 of 53 stays begun that low
ended in a death (window 235), not 14 of 50, so I now recommend no.

**Answered, not built (443 c):** a retribution paladin may judge Light instead of Wisdom while the holy paladin is dead, tombed
or out of her sight. Round 42 put Judgement of Light on her for 93% of the phase (window 235), so little is left for it to cover.

## Round 42 (e548a2feb pulled: round 41 judged)

**Read:** window 232's 30 25H pulls through the pooled reader output and scripts over every last phase to its 6th death,
window 229's 30 beside them. Each analyst claim a fix rests on was run again.

**Verdict on round 41** (A/B/C). 18 clean, was 20; 18 kills, was 22.

| | Expected | Read |
|---|---|---|
| stays on place 1 ending in a death | 14 or fewer | 23 of 154 (6/9/8), was 22 of 162: over 1 in 7 by one, change 5 is out |
| of them begun under 70% health | 45 or fewer | 50, 14 with a death: missed |
| held there without Instability | under 60 s | 96 s, was 331, 69 of it waiting off a crowd: missed, holds |
| totems and Divine Favors cast by carriers | 5 or fewer | 0, was 77: met |
| healers among the last phase's first 6 dead | under 30 | 35 (10/14/11), was 46: missed, no back-out |
| a tank dead before the 6th death | 6 or fewer | 9 (1/5/3): missed, back-out was over 9 |
| healer time silent | 33% or less | 34%: missed by one point |
| clean | 8/8/8 | 9/4/5: B and C missed |

*Change 5* did what it says (a low stay with a healthier carrier free fell from 11 of 58 to 5 of 50) and saved nobody: low
starts ended in a death in 26%, now 28%; 14 of the 23 died after leaving.

*Healthstones* cannot be told from noise. Pulls with 3 or fewer used: 17 kills of 27, over 3: 1 of 3; the 30 before, 19
of 27 and 3 of 3. Without the pulls that used over 3, place 1 still reads 20 of 138, just over 1 in 7. Of 74 deaths among
the first six without a stone, 55 had overkill under the 5,200 it heals: an upper bound, since the next tick follows in
3 s. 22 to 18 lies within 1.5 standard deviations either way.

**Why B loses more.** Over the last 120 pulls clean A 31, B 16, C 22 of 40. Raid damage taken is alike (45.4, 45.3, 46.7k
a second); healing done is 30.0k in A, 27.4k in B, 27.9k in C, and B's tanks take 14.6k against 12.5k. A tank is among
the first six dead in 17 of B's pulls, 1 of them clean. So: more healing on the raid, and externals that land. All three
fixes run in every setup.

**Causes and fixes** (`Jobs/SindragosaHeals`, `Support`, `Unchained`, `Classes/`, `Definition`)

1. *Bug, Judgement of Light lapses for 57% of the last phase.* It healed 8.6M over the 30 pulls, 5-7k a second while up.
   The class node keeps it at 27; this boss's heal row, spike answers and the Unchained hold all come before it. While it
   was down the holy paladin was free 15% of the time, hiding 14%, silent in her sight 11%, in the far shadow 7%,
   carrying 6%, dead 3%. A row of its own recasts it in its last 6 s, below a tank in danger, silent carriers too: of
   84 casts under Unchained Magic none added Instability (12 near a stack each had a Holy Light landing 1-50 ms before).
2. *Bug, an external behind the global cooldown is not owed.* The owner is picked every 250 ms among bots who can cast
   now, so a paladin striking on every global was never picked. One warrior died with a Hand ready: Crusader Strike 0.74
   s before the dip, Consecration 0.85 s after; in another pull both retribution paladins did so. If nobody is ready at
   once, one ready but for the global cooldown now owes it, and presses it before the next strike.
3. *Bug, an owed external waits out a walk.* Its row lay under the forced walks, which take every tick: a splash walk
   cost 1.35 s, a Cold run 2.4 s. It lies above them now; all three are instants. It passes the holy paladin's last-phase
   Divine Shield too, which waits out one global cooldown when both are due.
4. *Bug, healers cast nothing as they walk,* for the same reason: 1,657 s in 30 last phases at 0.31 casts a second,
   standing 0.76. Those without Unchained Magic now cast instants on their duty's target, the paladin his judgement.
5. *Round 41's change 5 out:* fewest Buffet stacks pick place 1 first again.

No reason to walk is added, none removed.

**Left alone:** damage dealers cast no instant on her walks either (19-24% of the time against 65-75% standing): next
round. B's Divine Sacrifices, 5 against 13 and 14: Divine Sacrifice would stack Instability. 32 deaths in 4 pulls to her
breath and Cleave after a holder's death. `melee flank` counts hiders and tomb wearers, 1.7 s a kill.

**Next window must show** (25H; `--window`, `healer loss`, `--guide`):

| | e548a2feb | Expected | Back out |
|---|---|---|---|
| Judgement of Light on her, last phase | 43% | 70% or more | under 55%: 1 goes |
| free healers' casts a second walking | 0.31 | 0.45 or more | under 0.35: 4 goes |
| dips under 35% answered in 1.5 s, a healer ready / only a Hand | 21 of 26 / 6 of 11 | 9 in 10 of both | under 21 of 26: 2 goes |
| `cold hits` / `366 cold runs` | 2 / 1 pulls | the same | over 4 of either: 3 and 4 go |
| healers among the last phase's first 6 dead | 35 (10/14/11) | under 30 | - |
| a tank dead before the 6th death | 9 (1/5/3) | 6 or fewer | over 12: 1 goes |
| healer mana at the end | 61% | 50% or more | under 40%: 4 goes |
| clean, A/B/C | 9/4/5 | 8/8/8 | - |

25N stays 30 of 30 clean; 1-4 run there too.

**Reader:** `healer loss` prints rows 1 and 2. **No new place, no tank place or run touched. Shared code:** none.
