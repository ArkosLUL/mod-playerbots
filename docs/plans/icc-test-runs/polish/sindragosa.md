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
heals ahead, the time on her and the tomb, the paladin's beacon and swap health), tests in `tools/botobs/tests/test_sindragosa.py`. Mechanics, layout and decisions:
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

**Clocks.** `sg.tick` counts her Buffet casts (407, r32;
`Jobs/SindragosaBuffet`). The tomb model holds air tombs to 0.4 s after the 4th
blast, floor 10%, 10-man 15% (359; `--model`).

**Status on 0cbe79887** (window 219, rounds 34-36): 25N 30 of 30 kills, all
clean, done rule met. 25H 15 of 30 (A 8, B 3, C 4), 10 clean (5, 3, 2), closest
wipes 0, 3.5, 3.7, 3.9, 4%, two opening wipes. Deaths at 25H: Frost Aura 346,
melee 90, Cleave 71, Frost Breath 69, Chilled 52, Backlash 46, Frost Bomb 39,
Asphyxiation 30, Ice Tomb 24, Blistering Cold 14. 10-man not pulled. 25H kills by
build: 1, 2, 4, 6, 10, 15 of 30. Round 37 is built, not pulled yet.

**Open failures**, `--guide` fails of 30 pulls each (25H, 25N):

1. Last phase: `buffet peak` 28, 13; `buffet cover` 26, 30; `407 ticks` 25, 26;
   `swap rhythm` 24, 20; `swap stacks` 23, 18; `399 low cover` 17 of 22, 6 of 10;
   `357 swap` 14, 12; `384 tomb spot` 10, 3; `384 moving` 9, 0.
2. `backlash` 29, 1 (waived, 187); `ice guard` 27, 29 (fixed in r37).
3. Air: `asphyxiation` 23, 29 (waived, 188); `359 hold` 14, 28; `356 break` 12,
   26.
4. `melee flank` 25, 29; `cold healers` 26, 21; `338 circle` 24, 29; `383 healer
   ground` 15, 21; `334 hold` 13, 4; `front hits` 10, 0; `244 purge` 9, 3; `367
   leap` 8, 1; `249 cloak` 7, 8; `cold hits` 7, 5; `131 tail smash` 4, 1.

**Fixes in place**

- r1-r24 (history), r25 357, r26 358, 359, r27 366-368, r28 382-385, r29 388 a-c
  and places that give way, r30 393, r31 399 a-c, r32 404 and 407 a-d: hold, no
  back-out pending.
- r33, 409d: holds.
- r34, 414 h-k and 415: holds. Needless dodges 4.2 a 25H pull (19.8), a tank
  dead in one burst in 8 of 30 (12; aim 5), a heal under way at 37% of swings,
  53% of breaths (aim 60, missed), Backlash on others 19.2 (11.4; aim 7-8,
  missed). (i) and (k) fired by the letter, both kept (Round 37).
- r35, 420: holds, both sizes. r36, 423: holds, both sizes.
- r37: not pulled.

**Causes found, not fixed**

- *Backlash bursts:* a beaconed carrier or one on a Cold run crosses the raid as
  its Instability drops, 13-22 hit at once: no good answer found.
- *Under her 5%* carriers cast freely (244): 24 dead to Backlash within 7.5 s of
  an Icy Grip, the raid in one heap (question 2).
- *Tanks dying* with a retribution paladin's Hand of Sacrifice ready (question 1).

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

**Open questions:** Round 37's two.

## Round 37 (window 219 on 0cbe79887: rounds 34-36 judged)

**Verdicts**, 25H, 25N in brackets where measured:

- *r36, 423 (Beacon of Light):* on her tank 100% of the ground and 86% of the
  last phase (100, 95; aim 90, 75), a new holder gets it after 0.6 s, 7.5 casts,
  98% of his direct heals reach her tank (96). Holds.
- *r35, 420 (cleaved tomb):* melee on neither 27% (22; aim 28, 26), on her 57%
  (59), ranged on her 46% (51; aim 39, 47), damage on her 166k (125k; aim 155k,
  116k), 3 of 105 tombs gone under 3 s before the next (13 of 151), 1 frozen
  without a beacon (3). Holds.
- *r34, 414-415:* first tank dead at a median 88 s (back-out 70), sixth player
  101 s (93), 15 kills (6), healer mana 61%, the lowest 30% at the end (50, 10),
  a tank dead in one burst in 8 pulls (none; back-out over 8). Holds. Two
  back-outs fired by the letter:
  - (i) Backlash on others from her 7% down 18 a pull that gets there (6): free casting under
    her 5%, the user's 244. Kept, question 2.
  - (k) from the far shadow 3.6 a pull (2): not its 20.1 yd stop. Of 173 hits
    above 5%, 1 was on a bot 20.1-20.5 yd off at the last cast; 84 on bots that
    stepped into hides 19.4-20.0 yd off it, 39 with the carrier on a beacon or
    Cold run. The hides moved instead.

**Causes and fixes**

- *Bug, the ice block's shield.* 69700 (-99% Frost) went off 92 of 505 25H and
  101 of 630 25N prisoners, all healers, 0.4-7 s after the tomb formed: a stunned
  healer's shared `dps assist` runs `Unit::Attack`, which strips the attacker's
  auras that forbid attacking it. 6 of the 8 prisoners dead to a last-phase Cold
  were healers without it. No tombed bot gives an attack order now.
- *Bug, Tricks at the pull.* The holder stands 27 yd from the melee, so both
  rogues gave Tricks of the Trade to a melee; in the 14 pulls where it was the
  same one, she turned on the raid at 0:09 in 2 (the two opening wipes). Held off
  non-tanks for 15 s.
- *Retune, the swap (357's 8-10 s).* Of 160 swaps 25 picked a tank under 75%
  with the holder healthier, 15 of them resurrected earlier; 13 died in 15 s (15 of the
  other 135). It waits up
  to 8 s after the breath while the free tank is under 75% and the holder is
  healthier (`sg.swap` `hurt`).
- *Retune, the tomb break (lane may tune 3-5 s).* Broken a median 6.1-6.3 s
  before the next: the clock before a beacon is out assumed 20 s between tombs,
  they come 18-22 s apart. Now 21 s: the breaks replay to 5.4 s, 5 of 88 under 3.
- *Retune, heroic hides* 21 yd off the far shadow, drawn in along their line, 5 yd
  behind the tomb at least; not the Cold's. New places, map 631, z 203.38, with her
  at (4419.19, 2478.31): ranged (4443.30, 2468.57) at the farthest, the holder's
  healers (4442.75, 2467.32). No tank place or run moved.

**Next window must show** (`--window`, `--guide`; 25H, 25N in brackets):

| | 0cbe79887 | Expected | Back out |
|---|---|---|---|
| prisoners that lose 69700 (`ice guard`) | 92 of 505 (101 of 630) | 0 | - |
| wipes in the first 30 s | 2 | 0 | - |
| swaps onto a tank picked under 75%, the holder healthier, dead in 15 s | 25 of 160, 13 (0 of 192) | under 12, 6 | holders dead in a wait over 4, or first tank death before 80 s |
| tomb gone before the next | 5.9 s, 3 of 105 under 3 s (5.7, 13 of 151) | 5.4 s (5) | over a third (a fifth) under 3 s |
| Backlash on others from the far shadow | 3.6 a pull | 1.8 | no fall, or out of sight at covered casts ranged under 65%, healers 55% (79, 60) |

**Two questions for the user**

1. *May the retribution paladins put Hand of Sacrifice on the tank she is hitting
   when he drops under 35% health?* Yes, I'd do it. Today only healers are
   asked for such a spell. In 25H a tank died in 16 of 28 last phases. In 11 of
   those 16, a retribution paladin stood in range with Hand of Sacrifice ready.
   The healers' spells would still go first. The cost: the paladin takes 30% of
   the tank's damage for 12 s.
2. *Under 5% of her health, may bots with Unchained Magic stop casting shortly
   before an Icy Grip can come, until the Blistering Cold has landed?* Yes, I'd do
   it. Today they cast freely under 5% (your decision 244). Icy Grip then pulls
   the whole raid onto her, and the Backlash of those casts hits everyone there.
   In 25H this killed 24 players in 5 of 28 last phases, and one of those raids
   wiped with 3.7% of her health left. The cost: six players cast nothing for
   10 to 16 s.

**Reader:** `ice guard` new; `383 carrier wait` graded walk-backs a Cold caused
(29 fails, now 2), `357 swap` missed the breath before the phase (27, now 14); swap
health in `--last` and `--window`. **Code:** Sindragosa's `Targets`, `Tanks`, `Walks`,
`Beacons`, `Definition`, `State`. **Shared code:** none; `pitfalls.md` has the
`Unit::Attack` trap.
