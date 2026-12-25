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
heals ahead, the time on her and the tomb and the paladin's beacon), tests in `tools/botobs/tests/test_sindragosa.py`. Mechanics, layout and decisions:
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
not pulled. On 24171ceaa (r34, window 218, much of it lost to server
freezes): 25H 5 of 10 valid pulls, 25N 23 of 24, a wipe at 62%. Rounds 35 and 36
are built, neither pulled yet.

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
- r34, 414 h-k and 415: holds on ten 25H pulls, no back-out fired. A tank dead in
  one burst in 2 (12 of 30; aim 5 of 30), a cast heal under way at 38% of swings
  and 58% of breaths (30, 23; aim 60, swings missed), needless dodges 3.2 a pull
  (19.8; aim 5-8), Backlash on others 9.3 (11.4; aim 7-8, missed).
- r35, 420, and r36, 423: not pulled.

**Causes found on 0a1cfda74, not fixed**

- *Backlash on others:* 2.7 of 11.4 a pull from a beaconed carrier or one on a
  Cold run, in 6 pulls at most, up to 19 hit at once: no good answer found.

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
her (415); the holy paladin's Beacon of Light on that tank, moved at each swap
(423). Done call: not done; baseline f6aff54e5, 28 clean of 60 on 51896ce62.

**Open question:** none. Round 36's is done: the shared forecast counts only
Beacon copies that land (plan decision 424).

## Round 36 (423, the user's order; ten 25H and ten 25N pulls of 24171ceaa read)

**Order:** the holy paladin keeps Beacon of Light on the tank she is hitting,
moved at each swap, every size, as for the Lich King. Round 35's question 1,
answered yes; nothing else in this round.

**What the traces say of 24171ceaa** (`--light`). The class node keeps the first
tank it picked until the 90 s run out. On her tank: ground 65%, last phase 48%
(25N 58, 56). Of the last phase it was off him 27% with the paladin able to
cast, 12% silent, 8% with the holder under 60%, 3% in ice. Of 46 new holders 21
got it, after a median 2.2 s (25N 35 of 58, 5.5 s). 77% of his direct heals
reached her tank, 45% as a copy; 19% were copied to the other (25N 72, 44, 24).

**Built, from the Lich King's files**

- *The cast* (+4.75, under spikes, Hand of Freedom and beacon heals, over the
  heal ahead and the stand walk; the Buffet hide and the carrier's walk go
  first): when it is missing on the holder or has under 5 s left, he is within
  60 yd and in sight, and no holder under 60% waits for a direct heal. So one on
  the right tank is not cast again before it runs low. The class beacon nodes
  are held while she is live.
- *The heals:* a heal on the beaconed tank makes no copy. So with it on the hurt
  holder a tank-side paladin heals the lowest other hurt member whose heal it
  copies. The heal ahead takes the same one. A holder under 60% in the last
  phase still gets the direct heal (399c); a prisoner of his side and a free tank
  hurt worse than the holder keep their turn.

**The cases asked for**

| Case | What the beacon does |
|---|---|
| air phase | she hits nobody: stays on the living tank that has it, re-cast there only under 5 s, on the holder when it is gone; moves at touchdown |
| the paladin in an ice block, or silent (his Unchained Magic hold; heroic from 37% to the last phase) | not cast; stays where it is and moves on his first free cast. A carrier still allowed to cast pays one Instability for it, normal and heroic |
| her tank dies | `sg.tank` names the other living tank within 0.25 s, the beacon follows on his next free cast; no living tank, no cast |
| the holder in an ice block | not cast until he is out |
| two holy paladins | both on her tank: the two auras stack, each copies its own heals. No roster of ours has two, so untested |
| no holy paladin | nothing (10-man designs without one) |

**Copies that do not land.** A copy needs the tank within 60 yd *and* in sight
of the paladin, and the tank's 53651 on the healed member. Read on eight pulls:
715 of about 755 landed, 13 of 14 misses looked into had an ice block between
paladin and tank. The heal on the other member is picked by that test. The
shared forecast still counts every copy: the review took fa9432542's fix to it
back out, as 423 is Sindragosa's alone and the Lich King, Thorim, Algalon,
Yogg-Saron and Anub'arak, which use it too, would need new pulls. Worth making
with the next change to `RaidPredictiveHealing`, which pulls them anyway.

**Replayed** on the same pulls, 1.25 s to each cast: on her tank 99% of the
ground and 79% of the last phase (25N 99, 93), 6.7 casts a pull (7.0; 25N 11.0
for 9.1). What stays off at 25H is the paladin's silence and ice.

**Next window must show** (`--window`, its beacon block; 25H, 25N in brackets):

| | 24171ceaa | Expected | Back out |
|---|---|---|---|
| on her tank, ground | 65% (58) | 90 (95) | under 70 (75) |
| on her tank, last phase | 48% (56) | 75 (88) | under 55 (65) |
| a new holder without it | 2.2 s (5.5), 21 of 46 (35 of 58) got it | 3 s or less, most | - |
| casts a paladin | 7.0 (9.1), none early | about the same | over 10 (14), or over 1 early a pull |
| direct heals reaching her tank | 77% (72) | 88 (88) | under 75 (70) |
| his mana, last phase's start and end | 72, 39% (76, 47) | about the same | under 55 or 20 (60 or 30) |

Back out: the shares or the heals, the whole cast (class nodes back); casts,
re-cast only on a change that held 3 s; mana, the heals on others (heal the
holder directly, the beacon still follows). His heals ahead now more often land
as copies, so 415's share of swings with a heal under way should rise over 38%.

**From round 35, still to judge** (420, built in e31714109, in the same next
window; `cleave` block; its text is in the history):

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

**Reader:** `--light`, also in `--window`; `--window --jobs <n>`. **Code:** Sindragosa's
`Heals`, `Predict`, `Actions`, `Triggers`, `Definition`. No tank place or run
touched. **Shared code:** none.
