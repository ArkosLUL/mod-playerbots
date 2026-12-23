# Polish log: Sindragosa (25N, 25H, 10N, 10H)

Trace slug `sindragosa`, raids `iccn` (25N, 10N) and `icch` (25H, 10H), DC
scenario `icc-sindragosa`: the raid is set on S (4449.19, 2484.57, 203.38) on
the balcony and the tank inside lair trigger 5604 at (4424.50, 2461.00), 24.2 yd
off L, which flies her in; the tank walks to T and her landing about 4 s later
pulls. Comps: 25 2 tanks, 5 healers; 10 2 tanks, 2 healers. Reader
`tools/botobs/bosses/sindragosa.py` (`--guide` for the guide's and the plan's
tactics, `--aims`, `--air`, `--model`, `--cold`, `--last`, `--unchained`,
`--collapse`, `--lastheal`, `--tanks`, `--stands`, `--hits`, `--tail`; `--window
<report>` pools the guide's fails and the aims), tests in
`tools/botobs/tests/test_sindragosa.py`. Mechanics, layout and decisions:
`docs/raids/icecrown-citadel/sindragosa.md`. Older rounds:
[history](history/sindragosa.md).

## State

**Fight model.** Ground, an air phase 50 s in and every 110 s above 35%, then
the last phase (Mystic Buffet every 6.0 s on all in her sight then, 8 s; a
beacon every 18-22 s, its tomb about 7 s later). Air: she flies to the beacon
point (4476.0, 2484.4, 247.9), casts 2/5/2/6 beacons, bombs four times from the
far station (markers 6 s apart, each blast 5.5 s after its marker, tombs block
sight) and lands at L 5.5 s after the 4th; air damage only as she rises, beacons
and lands. Ice Tombs (652,626 at 25, 301) land about 0.25 s before the 1st
marker, so the 4th blast comes about 23.9 s after them and Asphyxiation (8% a s,
22.5 s after landing) 1.4 s before it. Blistering Cold: Icy Grip 33.5 s after
the pull (32-37 s after touchdown), skipping holders of her Tank Marker 71038
(her melee in the last 30 s), then a 5 s cast, 25 yd. Tail Smash 20 s after the
pull (16-20 s after touchdown), then every 22-27 s, 1 s cast, 20 yd round a
point 20 yd behind her; one due in the Cold cast fires as it lands; a holder
within 5 yd of her makes her facing noise. Cleave chains 10 yd off her victim
through her front; Frost Breath is a 24° cone (10N 75°), 60 yd, plus anyone
within 2 yd of her centre. 25H Frost Bomb hits 150-200k, prisoners too; 25H runs
under the 30% zone buff (205). Heroic's last phase is lost to healing: Unchained
Magic silences 2.7 of the 5 healers for 30 of every 32.6 s (80 on the real
server, the user: no report now), and Frost Aura on Buffet stacks takes the raid
first.

**Layout (334-340 r24, F and free out r25, S, H, HT and one tomb spot r28).**
She is held at L (4419.19, 2484.57) facing east, her side to the balcony: the
holder waits at T before every landing (the pull and each air release, the free
tank at F), so she lands facing it. The Cold run drifts her about 6 yd east a
Cold. Stands polar from her latched spot (θ from +x north toward +y west;
latched while she stands still, 2 yd drift; round L through the fly-in and air
phases): T 270°/18, M 13°/17, F 320°/14 (the free tank between swaps, 293, 298,
357), Tout 270°/27, free out 300°/27 turned 15° then 30° toward her tail, the
last phase's tomb 333°/20 (384); the Tail Smash point 90°/20. Ground stands that
stay while S lies 28-36 yd off her latch (383): S (4449.19, 2484.57) ranged DPS
and circles, H (4448.19, 2478.57) healers, HT (4447.19, 2464.57) the last
phase's holder healers. **Last phase (407, r32), all off her latch:** S2
(4444.75, 2465.93) ranged DPS, raid healers, their Cold run and the circles, M2
(4439.49, 2487.44) melee, both just outside the tomb's 12 yd splash; HT there
(4445.15, 2464.43) on heroic; the far shadow (4466.90, 2465.87) heroic healer
carriers. Cold runs, hides, air stage, beacon pairs: boss doc. Floor z 203.4.

**Heroic carriers (368, r27; 383, r28; r29).** Six slots on five places:
healers 1 and 3 (4444.19, 2454.57), 2 (4472.94, 2484.57); DPS 4 (4442.94,
2509.57), 5 (4464.69, 2464.07), 6 (4464.19, 2504.57); each role its own
first, then the other's; `BACKLASH_KEEP` 21.5 off each other, S, H, M, F and
T. Each gives way up to 5 yd, on the floor, to the spots the raid uses that
phase as they drift, else stays, fouled. A carrier waits there from 29 to 42 s
after the last Unchained Magic cast (`stay N`). As Instability starts it picks
once: a slot or where it stands (`park`), the fewest players in reach where it
will drop. Last phase (407, r32): the least stacked healer carrier on place 1
(286°/41 off her latch, 24 yd from the holder), shedding Buffet from 3 stacks,
every other one in the far shadow, to 4 Instability; without a floor place there
one on place 2, in her sight. 3 shut; damage dealers silent. Normal skips the
places.

**Buffet clock (407, r32).** `sg.tick` counts her casts, read off members'
auras, 6 s on when nobody seen is hit. Every role reads `Jobs/SindragosaBuffet`:
is the next cast covered by the newest tomb, when to step, which casts to skip.

**Tomb model (359, r26, r27; boss doc Duties).** Holds air tombs to 0.4 s
after the 4th blast, floor 10% (10-man 15%). `--model`, `359 hold`.

**Status on 9c5770c57** (w212, 60 pulls): 25N 29 of 30 kills, 23 clean; 25H 4
kills (A 2, B 1, C 1), none clean, best wipe 3.8%. At 25H the raid falls first:
sixth last-phase death 86 s in with 20% of her health gone by then, first tank
82 s; 129 of the first 180 deaths to Frost Aura or Chilled. 10-man not pulled.
Round 32 is built on it, not pulled yet.

**Open failures**, ranked by `--guide` fails of those pulls (25N/25H):

1. Last phase: `407 ticks` 30/30, `buffet cover` 30/30, `buffet peak` 30/29,
   `357 swap` 29/28, `swap stacks` 30/20, `swap rhythm` 29/17, `384 hide walk`
   15/28, `388 old tomb` 20/15, `399 low cover` 10 of 13/18 of 24.
2. The swapper 6-20 s late from a Cold run or the beacon wait, or never clean
   with no tomb up.
3. Air tombs: `asphyxiation` 30/21, `359 hold` 29/13, `356 break` 25/7.
4. `melee flank` 30/29, `cold healers` 18/27, `383 healer ground` 17/19, `383
   carrier wait` 26, `cold cover` 4/10, `383 holder cold` 1/9.
5. `cold hits` 12/9, `backlash` 0/25, `131 tail smash` 6/17 (waived, 276),
   `front hits` 4/14.

**Fixes in place**

- Hold or pass: r1-r24 (history; user answers below), r25 357 with
  `HIDE_WALK_LEAD_MS` 3000, r26 358 and 359 (`BLOCK_KEEP` 2.5), r27 366, 368.
- r28 382, 383's ranged ground, 384's walks and 385's shadow hold; its
  re-picks and `blocked` dodges replaced in r29, its hide from 3 stacks in r32.
- r29: 388 a-c, places that give way, one pick, hiding healers' ticks, Cold
  spots: hold; `384 frozen` and time over 40% missed.
- r30 393: holds, no back-out.
- r31, 399 a-c: holds (Round 32's verdict); (a)'s back-out fired by a hair (11
  charged deaths), kept by the user (404), its two shared places replaced by
  407d.
- r32, 404 and 407 a-d: on `f43c5bc90` (window 214) 25H 6 kills of 30, 4 clean (4,
  0 clean), A 5, B 0 (closest 2.8%, median 16%), C 1; 25N 30 kills, 29 clean (29,
  23), done rule met there. 25H, old in brackets: sixth death 100.5 s (86), her
  health lost by it 26% (20), first tank death 93 s (82), stacks 1.09 (1.54),
  hidden at a covered cast ranged 74, healers 68, melee 53, free tank 59% (32, 61,
  30, 44), long walks 15 (29), Guardian Spirit off the holder 1 of 17, silent
  healer time 36% (46), melee on her 46% (40). (b), (c) and 404 hold; no back-out.
  Missed: (a) 29.6 needless dodges a pull (28), (d) Backlash on others 12.1 (3.3).

**Causes found in window 214, not fixed**

- *Needless dodges.* The last phase's raid places lie 12.3 yd off the tomb spot
  (`LAST_RAID_OFF_TOMB`, melee 12.2), a bot parks within 1 yd (`PARK`) and dodges
  from 12 yd (`SPLASH_TRIGGER`): it can stop inside its own trigger. Of 78 dodges a
  pull 38 start at 9-12.5 yd, 0.2-0.6 s each. Fix: places at the trigger plus
  `PARK`, or the trigger down towards the splash's own radius.
- *Backlash.* 363 bursts in 30 pulls. Carriers share places: the far shadow place
  140 bursts, 311 others hit, 14 dead (118 hits on carriers beside it; dealers on
  place 5 55, place 6 21, inside its 20 yd); place 1 196 bursts, 222 hits; place 2
  75, 114, 4 dead. Question: one carrier a place, the second bursts at 1-2 stacks,
  place 5 out of the far place's 20 yd.

**Ideas rejected**

- Her facing south with the raid east: an escape and spot B off the floor
  at the old hold spot. Holding her on the balcony (x 4450): S lands on
  its edge. Re-dragging her south in the last phase: the holder's walk
  round her sweeps breath and tail over the raid.
- Bomb hides on the nearest tomb within 5% of the healthiest (r3): all
  pile onto one; one hide tomb per bomb: against 142.
- A Frost Resistance Totem (r10): party-only. Skipping nodes whose walk
  crosses the Tail Smash zone: every one from S does. A healers' Cold run
  across her breath line (r11): Cleave killed its walk back. A 2 yd floor
  height check off her snapshot z (r14): it sits 3.4 yd over the floor.
- Covering a stacked hider's tomb (r23, r24): 25N last-phase Asphyxiation
  340, then 189 ticks (72 without), `buffet cover` no better. The user's 40%
  for every last-phase tomb (388) replaces it.
- Ground area spells aimed at a tomb (r25): its ice block fails the sight
  check; the AoE aims between tombs.
- Carrier places 23 yd apart, or clear of the melee step too (r27): no
  five fit the balcony.
- Last-phase heal places on the tank's far side (195°/30, 234°/39, 252°/44;
  r31): clear, but 7-9 s across her breath line. A third one or 3 Instability:
  3.1 and 3.0 casts a window for 2.6, 6 s at 4+ Buffet for 5. Low cover at 40%
  (r31 replay): 13 of 55 deaths still under it for 17 at 35%.
- Melee hiding from 3 stacks (r32 replay): 1.55 stacks, 26% at 3+, for 1.15 and
  6% from 2: 407c's fallback. Ranged 4 yd beside the tomb's line (r32): one or
  two block rotations of four hide it, so S2 lies 5 yd off.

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
heroic's all but one from the tomb's far shadow (407d, amending 399a), normal
damage dealers to 2 (lane may tune 2-3), heroic ones silent (244), a holy
paladin's Divine Shield or a mage's Ice Block once, every carrier free under her
5% (244, 388); tank buttons from 3 Buffet stacks (lane may tune 3-5), externals
at 5 (246), at 3 on a warrior or druid holder with no button ready (393), on any
holder under 40% health (lane may tune 30-50; 35), carriers' too, one at a time
(399b); a lone able healer on the holder, its healers on nobody else under 60%
(399c); no taunt from a tomb (246); last-phase melee chilled or hiding wear the
newest tomb to its floor (248); a rogue at its Chilled stop casts Cloak of
Shadows when ready and keeps attacking (249); 83, 211, 141, 197 and 209 numbers
lane-tunable (250); 25H Tail Smash hits fixed without asking (265); the free
tank off her, auto attack off (293); the last phase's free tank waits at F
between swaps, walks to T for each (298); DPS personal burst saved for air tombs
(299); asphyxiating prisoners healed where healers see them (300); Ice Tomb
health as the server has it (301); the last phase's free tank waits 12 yd off a
beacon to hide (326), takes her back at ≤ 2 stacks (327); a beacon is a hazard
only where it will freeze (407a), ranged stand beside the last-phase tomb
(407b), ranged, healers and the free tank hide for every Buffet cast a tomb
covers, 0.5 s early (lane may tune 0.3-1), melee from 2 stacks (407c); last-phase
Guardian Spirits only on the holder (404); she is held at L facing east, the raid
on the balcony at her north flank (334); the test starts on the balcony (335); air
tombs as a triangle of pairs (336); the Cold run kept (337); warlocks leave Icy
Grip by Demonic Circle (338); every air tomb held until the 4th bomb, then
broken at once, ground AoE between the tombs, melee on tombs 40° or more off her
line to her tank and over 10 yd from it, ranged casts landing 0.4 s after the
4th blast, 25N's lone tomb stays in P1 (356, replacing 171 and 247); the free
tank waits at F 320°/14 on the melee side toward her head, its Cold run 300°/27,
the swap right after the breath from T, last phase only; the taunt may move to
8-10 s after the breath if holder deaths rise (357; r31 uses it to shed first);
no bot heals from inside an ice block, air or last phase, beacons keep their
pre-shields and HoTs (358, reversing 313); a damage model keeps every air tomb
alive until the 4th Frost Bomb lands and breaks them all as fast as possible
after it, the 10% hold its target, lowered only while no tomb breaks early (lane
may tune; 359, replacing 356's floor gates); melee leave the Cold along their
own line to 27 yd (lane may tune 26.5-29.5), ranged to S (366); gripped hunters
Disengage, mages Blink, only onto a clear landing (367); six heroic carriers on
five balcony places 21.5+ yd apart, two sharing one, `CAST_REACH` 50, normal
unchanged (368, replacing 355); a leap always toward the dodge spot (382);
ranged DPS fixed on S, healers on H, nobody walks after a Cold, heroic carriers
wait at their place (383); one last-phase tomb spot 20 yd off her (lane may tune
2 yd and 5°), hides by role (384, replacing 245), kept though its back-out
fired: the old tomb broken about 4 s before the next lands (lane may tune 3-5),
the last phase's floor 40% (388); the last-phase Cold dodged behind the tomb
(385); no tank place or tank run changes. Done call: not done; baseline
f6aff54e5, 28 clean of 60 on 51896ce62.

**Open questions:** none. 388's 40% floor stays though its back-out fired: the
late break freezes people, not the floor; look at it once 407 is judged.

## Round 32 (404's Guardian Spirits, 407; w212 on 9c5770c57)

**Read:** decisions 399, 404, 407, the facts sheet, the scripts behind 407
re-run, w212's 60 pulls (25H and 25N, 30 last phases each) through `--guide`,
`--lastheal` and the new `--aims`.

**Deaths (30 pulls):** 25H Frost Aura 429, melee 191, Chilled 69, Cleave 59,
Frost Breath 58, Backlash 17, Ice Tomb 12, Blistering Cold 11, others 10. 25N,
last phase: Frost Aura or Chilled 42, own Backlash 27 of 109.

**Verdict on r31** (25H, `--lastheal`; table in the boss doc): met: first tank
death 82 s (over 80), holder first 19 of 30 (under 70%), carriers 0.13 casts and
2.2k, time at 4+ Buffet 7%, casts on the low holder 91%. Nearly: external ready
at the holder's death 7 of 19 (a third), deaths at 6+ stacks 2 of 19 (10%).
Missed: two healers or fewer able 64% (55), healers' Backlash on others 164
(100), `399 low cover` 16 of 67 dips (70%), charged deaths 11 (kept, 404). 25N:
29 kills, 23 clean, no back-out.

**Causes:** decision 407's, held on the same pulls: the hide starts at 3 stacks
and lasts till clean, so a cast a tomb covers (295 of 431) finds 32% of ranged
and 30% of melee hidden; S lies 18 yd from the hide; a late arrival's walk was a
hazard along its whole length; carriers have two places, a relay and 2 stacks.

**Built,** a commit each, last phase only, every difficulty and size but (d):

1. *407a* `a02501403`: the hazard is where the beacon will freeze (`FreezeSpot`).
2. *404* `4e0e41a99`: no class Guardian Spirit but on the holder.
3. *407b* `0f6cc5276` with `9cf70b507` (take both out together): S2 for ranged
   and raid healers, their Cold run and the circles; M2; a dodge there clears 12
   yd, else S2 itself fouls.
4. *407c* `ddeea6660`: `Jobs/SindragosaBuffet`, one clock (`sg.tick`) every
   role reads; hides at every covered cast, melee at 2 stacks.
5. *407d* `e94e584f1`, heroic: far shadow, healers to 4 Instability on normal too.
6. *Review:* a far shadow the tomb leaves in her sight (6% of covered casts on
   w212's tombs) sheds at 3 stacks; the 3-stack cut reaches channels, heals
   aside; the holder's healers time their step from HT.

**Off the decision's letter:** S2 lies 5 yd beside the line, not 4: there one or
two block rotations of four hide a point, so its sight would change from tomb to
tomb. Far shadow at 51 yd where the floor allows, else 50 to 47, S2 and HT
turned off it. HT follows her latch like S2. The holder's healers stay behind
the tomb between casts; chilled bots hide at every covered one. The free tank's
beacon wait keeps 21.5 yd off the far shadow. **No floor place** (her about 13
yd east): old place 2, in her sight, one healer at a time; the rest silent,
hiding for the casts.

**Lane numbers:** behind the tomb 0.5 s before the cast (0.3-1); 4 Instability
(3-5); covered until 3.5 s before the next landing.

**Next window must show** (`sindragosa.py --window <report>`, to the sixth death):

| | 25H now (25N) | Aim |
|---|---|---|
| (a) dodges from a beacon freezing over 10.5 yd off, a pull | 28 (54) | 5 |
| (b) ranged walks to the stand over 10 yd, a pull | 29 (62) | 8 |
| (b) ranged time on her; casts on her a second | 30%, 0.22 (33%, 0.24) | 40%, up |
| (c) out of sight at a covered cast: ranged, healers, melee, free tank | 32, 61, 30, 44% (32, 88, 31, 42) | 75, 70, 40, 75% |
| (c) stacks off the tanks; melee at 3+ | 1.5, 28% (1.5, 34%) | 0.8, 10% |
| (c) a hide: ranged, melee, healers | 7.7, 8.0, 11.7 s | 3.5, 5 s, - |
| (c) swaps to a clean tank | 68 of 133 (84 of 241) | 75% |
| (d) healer time: carrier casting, silent | 5, 46% (9, 28%) | 20, 25% |
| (d) healing a second: free, hidden, carrier, silent | 13.8, 13.2, 9.9, 1.5k | - |
| (d) Backlash hits off carriers, a pull | 3.3 (0) | 6 or fewer |
| Guardian Spirits off the holder | 11 of 23 (16 of 29) | 0 |
| first tank death | 82 s (130) | 75 s or later |
| sixth death; her health lost by then | 86 s, 20% (146 s in 6 pulls) | 110 s, 27% |

**Back-outs**

- (a) `384 frozen` over 8 pulls of 30 (25N 5, 25H 3): the walk a hazard again.
- 404: fewer than 12 Guardian Spirits on the holder in 30 25H pulls (12): the
  block holds them back.
- (b) `cold hits` over 14 of 30 at 25H (9; 25N 12), or ranged on her under 30%:
  S again, hides as built.
- (c) Her health lost a second under 0.20% (0.23) with the sixth death before
  100 s: melee go at 3 stacks, ranged too if their time on her is under 30%.
  First tank death before 75 s: the free tank from 1 stack again.
- (d) = (e), 25H, among the first six deaths of 30 last phases: Backlash and
  carriers' (3 and 56 of 180) up by more than Frost Aura and Chilled (129) fall,
  with the sixth death no later than 86 s. Whole phases, a phase: 0.27 and 6.3
  against 16.5. 25N, where only the cap changed: 0.9 and 0.77 against 1.4; own
  Backlash deaths over 36 in 30 pulls (25): 2 again.
- 25N under 26 kills of 30 (29) or 20 clean (23): (c) first, then (b).

**Navprobe**, z 203.4, y with her at L; 6 and 13 yd east take y -6 and -13, the
tomb (4437.01, 2475.49) too.

| Place | x | y | Her sight |
|---|---|---|---|
| S2 | 4444.75 | 2465.93 | in sight |
| M2 | 4439.49 | 2487.44 | in sight |
| HT normal; heroic | 4447.19; 4445.15 | 2464.57; 2464.43 | any |
| far 51, 50, 49 | 4466.90, 4466.01, 4465.12 | 2465.87, 2466.33, 2466.78 | hidden |
| far 48, 47 | 4464.23, 4463.34 | 2467.23, 2467.69 | hidden |
| S2 for far 50, 49, 48, 47 | 4444.07, 4443.35, 4442.59, 4441.82 | 2465.41, 2464.95, 2464.53, 2464.17 | in sight |
| HT for far 50, 49, 48, 47 | 4444.30, 4443.48, 4442.69, 4441.93 | 2464.30, 2464.11, 2463.86, 2463.55 | any |
| hides: melee, tank | 4441.12, 4440.57 | 2474.81, 2473.67 | hidden |
| hides: ranged at most, holder healers | 4444.14, 4443.44 | 2471.86, 2470.57 | hidden |
| place 1 | 4430.49 | 2445.16 | in sight |

Place 5: (4473.51, 2486.33) at L, (4472.94, 2484.57) at both others. The bots
probe S2, HT and the far places live. By the grid the far places have no floor
at 13 yd. At L with far 51: S2 25.2 and HT 24.2 off place 1, HT 13.7 off the
tomb, T 47.7 off the far shadow. 10-man: the same places, fewer people on them;
its one healer carrier takes place 1, from 3 Buffet stacks the far shadow.

**Reader:** `--aims`, `--window`, `407 ticks` (for `healer hide`, `326 free
hide`, `328 tomb arrival`); `244`, `298`, `368`, `tank heal` follow the places.
**Code:** Sindragosa's `Beacons`, `Buffet` (new), `Support`, `Targets`,
`Unchained`, `Walks`, `Actions`, `Multipliers`, `Definition`, `State`, `Tick`.
**Shared code:** none.
