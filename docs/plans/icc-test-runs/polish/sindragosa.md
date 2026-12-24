# Polish log: Sindragosa (25N, 25H, 10N, 10H)

Trace slug `sindragosa`, raids `iccn` (25N, 10N) and `icch` (25H, 10H), DC
scenario `icc-sindragosa`: the raid is set on S (4449.19, 2484.57, 203.38) on
the balcony and the tank inside lair trigger 5604 at (4424.50, 2461.00), 24.2 yd
off L, which flies her in; the tank walks to T and her landing about 4 s later
pulls. Comps: 25 2 tanks, 5 healers; 10 2 tanks, 2 healers. Reader
`tools/botobs/bosses/sindragosa.py` (`--guide` for the guide's and the plan's
tactics, `--aims`, `--air`, `--model`, `--cold`, `--last`, `--unchained`,
`--collapse`, `--lastheal`, `--ahead`, `--cleave`, `--tanks`, `--stands`,
`--hits`, `--tail`; `--window <report>` pools the guide's fails, the aims, the
heals ahead and the time on her and the tomb), tests in `tools/botobs/tests/test_sindragosa.py`. Mechanics, layout and decisions:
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
(4466.66, 2465.93).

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

**Status on 0a1cfda74** (window 215): 25N 30 of 30 kills, 29 clean, done rule
met; 25H 10 of 30 (A 5, B 2, C 3), 6 clean, closest wipes 0.2, 0.2, 0.9, 0.9%,
sixth last-phase death 98 s in with 27% of her health gone. Deaths at 25H: Frost
Aura 268, melee 140, Cleave 91, Frost Breath 71, Backlash 45, Chilled 39. 10-man
not pulled. Rounds 34 and 35 are built, neither pulled yet.

**Open failures**, `--guide` fails of 30 pulls each (25H, 25N):

1. Last phase: `357 swap` 29, 28; `buffet peak` 29, 15; `407 ticks` 27, 22;
   `buffet cover` 22, 28; `399 low cover` 20 of 25, 8 of 17; `swap rhythm` 16,
   20; `swap stacks` 15, 19; `388 old tomb` 15, 11; `384 moving` 18, 0; `384
   tomb spot` 17, 3.
2. `backlash` 29, 4; `383 carrier wait` 27, 0; `244 purge` 15, 1.
3. Air: `asphyxiation` 19, 27; `359 hold` 17, 25; `356 break` 10, 24.
4. `melee flank` 27, 30; `338 circle` 22, 28; `cold healers` 25, 20; `383 healer
   ground` 16, 20; `front hits` 12, 2; `131 tail smash` 9, 7 (waived, 276);
   `cold hits` 5, 14; `383 holder cold` 6, 0.

**Fixes in place**

- r1-r24 (history), r25 357, r26 358, 359, r27 366-368, r28 382-385, r29 388 a-c
  and places that give way, r30 393, r31 399 a-c, r32 404 and 407 a-d: hold, no
  back-out pending.
- r33, 409d: holds, no back-out fired. Needless dodges a 25H pull 29.6 to 19.8
  (expected 15-20), their time halved; Backlash on another carrier 11.6 to 7.8,
  on others 12.1 to 11.4 (expected 9-10, missed: 8.8 of it not from heal
  places); places shared 68 to 44%, silent healers 36 to 34%.
- r34, 414 h-k and 415, and r35, 420: not pulled.

**Causes found on 0a1cfda74, not fixed**

- *Backlash on others:* 2.7 of 11.4 a pull from a beaconed carrier or one on a
  Cold run, in 6 pulls at most, up to 19 hit at once: no good answer found.
- *Beacon of Light* on the tank she is not on for 42% of the ground and 50% of
  the last phase at 25H, 36 and 51% at 25N (question 1).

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
her (415). Done call: not done; baseline f6aff54e5, 28 clean of 60 on 51896ce62.

**Open question** (details in Round 35):

1. May the paladin keep Beacon of Light on the tank that holds her? Yes.

## Round 35 (420, the user's order; nothing pulled since round 34)

**Read:** decisions 420 and 388, both window 215 reports (60 last phases on
0a1cfda74, the build before r34), the core's area target search. No verdict on
r34: its aims and back-outs stay (below).

**What the traces say of 0a1cfda74.** Melee at 25H could hit her for 55% of the
last phase, a tomb for 9%, neither for 35%: 11 hidden, 7 chilled before the
first tomb, 5 chilled beside one, 4 between two, 4 walking, 3 in the Cold. The
order's 19% counted chilled time only. Before the first tomb, between two and in
the Cold no place helps, so the aim is 28%, not 8%. Ranged were on her for 33%:
every one of them wore each new tomb.

**Built**

- *(a)* The tomb spot 5° and 1 yd nearer melee, 338°/19: both of 384's margins
  are used up.
- *(b)* `MT`, 4 yd along her flank from M2: 19.0 yd off her, 8.2 off the tomb,
  93° off her facing. Open once a tomb stands, shut 3 s before the next lands
  and while she stands over 21 yd off it. Both places and the way between them
  reach her.
- *(c)* A chilled melee dealer hits the tomb from there, and no longer waits at
  M2 while anyone is beaconed (414 h kept it off the old tomb for the splash:
  the 3 s cover that).
- *(b), from the review:* no Killing Spree while anyone is beaconed. From MT the tomb is always in its
  10 yd, and on 0a1cfda74 it left 2 of the 7 frozen on the old tomb. A walk begun during one stood
  still up to 4.7 s (28 times, 60 pulls), as each refused retry restarted the wait of the stall
  release (`IccSindragosaBossWalkAction::WalkTo`); now 0.5 s.
- *(d)* Ranged stay on her. Only those hiding, chilled or without sight of her
  wear the new tomb, plus as many `hands` as it needs to be gone 4 s before the
  next lands: its health over the time left, less 3000 a second per melee dealer
  and 1500 per ranged one, one hand per 5000. The break call counts with the
  same rates, so it comes earlier.

**Cleave.** Area attacks reached the tomb from M2 already: the core adds the
tomb's 6 yd to the spell's radius. Melee's splash took about 2k a second off it,
so the slide gives time on target, not cleave. What cost cleave was the hold: from
65% of the tomb's health, about 5 s after a landing, no area attack near it ran,
on her neither. One that hits at once now runs to 50%, one that lasts still
stops at 65%. A tomb should reach 40% about 8 s after landing (7), be let go
about 11 s after it (14), mostly to melee and hiders, and go 4 s before the next
as now.

**Checked on paper** (all sizes, her drift from 4 yd west to 14 east): the
holder's healers reach T at 26 yd and Tout at 30 from their hide, their line 6.4
yd or more past the tomb; every stand but MT and F is 12 yd or more off a
landing; every hide but melee's 28 off her; no carrier place lost that was not
already. The far shadow kept its place, 0.5 yd beside the line instead of 5: 5
beside the turned line lost place 3.

**Unprobed, at L:** tomb (4436.81, 2477.45); MT (4438.16, 2485.56); M2 (4439.10,
2489.43); S2 (4444.71, 2468.03), normal (4445.35, 2468.60); HT heroic (4444.92,
2464.41); far shadow (4466.66, 2465.93); hides: melee (4440.94, 2477.08), ranged
(4445.15, 2474.08), Cold (4445.66, 2475.45), holder's healers (4444.57,
2472.74); places 3 (4473.52, 2486.30), 4 (4443.13, 2510.55), 5 and 6 (4463.74,
2505.45).

**Next window must show** (`--window`, its `cleave` block; 25H, 25N in brackets):

| | 0a1cfda74 | Expected | Back out |
|---|---|---|---|
| melee on neither | 35% (33) | 28 (26) or less | over 35 (33) |
| melee on her | 55% (56) | more | under 50 |
| ranged on her | 33% (41) | 39 (47) | under 33 (41) |
| damage a second on her | 145k (109k) | 155k (116k) | under 145k (109k) |
| tombs gone under 3 s before the next | 28 of 130 (14 of 164) | no more | over a third (a fifth) |
| frozen without a beacon | 7 in 3 pulls (0) | 5 or fewer (0) | over 7 (3) |

Back out what fired: melee time or frozen players, MT; ranged time or damage,
the hands; late tombs, 5000 a hand down to 3500 first, then the hands.

**From round 34, still to judge** (`--ahead`, `--aims`; its text is in the
history). Expected at 25H: 5 pulls or fewer of 30 with a tank dead from 60% in 4
s (12), a cast heal under way at 60% of last-phase swings and breaths (30, 23),
needless dodges 5-8 a pull (19.8; 25N 18.1), Backlash on others 7-8 (11.4), 12
kills or more (10; 25N 30). Back-outs:

- Heals ahead, spikes kept: healer mana at the sixth death under 50% or the
  lowest healer's median under 10% (62, 23; 25N 45, 20); deaths before the first
  tank's over 2.2 a minute (1.63; 25N 0.6); or tanks still dying so in over 8.
- (h): first tank death before 70 s (80), or `384 frozen` over 8 of 30 (3).
- (i): Backlash on others from `spot park` over 4 a pull (2.7), or from her 7%
  down over 6 a pull that gets there (3.9).
- (j): 25H kills under 6 or the sixth death before 93 s (98).
- (k): Backlash from the far shadow over 2 a pull (1.1).

**Question 1** (from round 34). *The holy paladin's Beacon of Light copies his
heals to one tank.* Half of the time it sits on the tank she is not hitting, so
his heals on the raid do not reach the one who needs them. May he keep it on the
tank that holds her, as for the Lich King, moved at each swap (one instant cast)?
Yes: his heals on hurt players then heal that tank too.

**Reader:** `--cleave`, also in `--window`; `sg.tombhands`. **Code:** Sindragosa's
`Common`, `Targets`, `Walks`, `Unchained`, `Multipliers`, `Actions`, `Definition`, `State`, `Tick`.
**Shared code:** none.
