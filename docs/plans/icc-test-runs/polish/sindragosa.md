# Polish log: Sindragosa (25N, 25H, 10N, 10H)

Trace slug `sindragosa`, raids `iccn` (25N, 10N) and `icch` (25H, 10H), DC
scenario `icc-sindragosa`: the raid is set on S (4449.19, 2484.57, 203.38) on
the balcony and the tank inside lair trigger 5604 at (4424.50, 2461.00), 24.2 yd
off L, which flies her in; the tank walks to T and her landing about 4 s later
pulls. Comps: 25 2 tanks, 5 healers; 10 2 tanks, 2 healers. Reader
`tools/botobs/bosses/sindragosa.py` (`--guide` for the guide's and the plan's
tactics, `--air`, `--model`, `--cold`, `--last`, `--unchained`, `--collapse`,
`--lastheal`, `--tanks`, `--stands`, `--hits`, `--tail`), tests in
`tools/botobs/tests/test_sindragosa.py`. Mechanics, layout and decisions:
`docs/raids/icecrown-citadel/sindragosa.md`. Older rounds:
[history](history/sindragosa.md).

## State

**Fight model.** Ground, an air phase 50 s in and every 110 s above 35%, then
the last phase (Mystic Buffet every 6 s on all in her sight, 8 s, stacking; a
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
server, the user: no report now), and the holder dies where two or fewer can
heal it.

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
phase's holder healers. Cold runs: boss doc. Hides behind the last-phase tomb
from her: melee +3°/4 yd, ranged and raid healers +3°/8, holder healers -3°/8.
The free tank waits 13 yd behind the beacon's spot from her (326). Air stage,
beacon pairs, bomb hides: boss doc. Floor z 203.4.

**Heroic carriers (368, r27; 383, r28; r29).** Six slots on five places:
healers 1 and 3 (4444.19, 2454.57), 2 (4472.94, 2484.57); DPS 4 (4442.94,
2509.57), 5 (4464.69, 2464.07), 6 (4464.19, 2504.57); each role its own
first, then the other's; `BACKLASH_KEEP` 21.5 off each other, S, H, M, F and
T. Each gives way up to 5 yd, on the floor, to the spots the raid uses that
phase as they drift, else stays, fouled. A carrier waits there from 29 to 42 s
after the last Unchained Magic cast (`stay N`). As Instability starts it picks
once: a slot or where it stands (`park`), the fewest players in reach where it
will drop. Last phase (399, r31): healers relay over two places, 1 at 286°/41
off her latch, 24 yd from the holder, and 2 for the raid, shedding Buffet
behind the tomb from 3 stacks; 3 shut; damage dealers silent. Normal skips
the places.

**Tomb model (359, r26, r27; boss doc Duties).** Holds air tombs to 0.4 s
after the 4th blast, floor 10% (10-man 15%). `--model`, `359 hold`.

**Status on 9c5770c57** (window 212, 60 pulls): 25N 29 of 30 kills, 23 clean;
25H 4 kills, none clean, best wipe 3.8%. Next lead at 25H: the raid now falls
first, 104 of the first 180 last-phase deaths with both tanks up (38 of 171),
melee 49, healers 38, to Frost Aura (63) and Chilled (24), 89 at 2-5 Buffet
stacks (before, 18 of the 38 at 0-1). Likely, not checked: healing went to the
tanks, and stacks are not shed in time.

**Status on 51896ce62** (60 pulls, one per pool): 25N 27 of 30 kills, 26
clean (A 7, B 10, C 9 of 10: only A short, all three wipes its); 25H 2 kills
(A 1, B 1), C's median 12%, 53 of the last 59 last phases lost the holder
first. 10-man not pulled.

**Open failures**, ranked by `--guide` fails of those pulls (25N/25H):

1. Last phase: `buffet peak` 29/30, `buffet cover` 29/28, `357 swap` 27/25,
   `swap stacks` 28/18, `swap rhythm` 27/18, `399 low cover` 17/27, `384 hide
   walk` 12/25, `healer hide` 16/11, `388 old tomb` 16/11 (107 of 560 tombs
   break under 3 s before the next lands: 10 of window 208's 45 froze somebody,
   1 of its other 237).
2. The swapper 6-20 s late from a Cold run or the beacon wait, or never clean
   with no tomb up (7 of 25H's 18 holder deaths at 6+ stacks).
3. Air tombs: `asphyxiation` 29/20, `359 hold` 29/17, `356 break` 22/11.
4. `melee flank` 28/28, `cold healers` 23/27, `383 healer ground` 23/19, `383
   carrier wait` 26, `cold cover` 9/14, `383 holder cold` 0/11.
5. `cold hits` 12/15, `backlash` 0/23, `131 tail smash` 3/17 (waived, 276),
   `front hits` 3/12.

**Fixes in place**

- Hold or pass: r1-r10 (user answers below; the r2 holder, pets off a
  floored tomb, r3 tank stance, r4 raycast hides and crowded cast cut, r7
  no opener target, heroic stage walk clear of Instability, tombed-holder
  taunt); animated 244, 246, 248, 249, 131 wait; r12 latch drop, swap taunt
  in 5 yd of T; r14 floor height check, edge spots; r15/r16 stage detour;
  r18 air floor 10% (15%), burst over 15% spare, prisoner heals (300); r23
  326, 327; r24 the rework 334-340; r27 366, 368.
- r25 357: back-outs not met: `HIDE_WALK_LEAD_MS` 3000 (a ranged bomb death
  after `wait`), melee tombs to 90° (melee `front hits`).
- r26 358 and 359: no early break, tombs high. `BLOCK_KEEP` 2.5 kept.
- r28 382, 383's ranged ground, 384's walks and 385's shadow hold; its
  re-picks and `blocked` dodges replaced in r29.
- r29: 388 a-c, places that give way, one pick, hiding healers' ticks, Cold
  spots: hold; `384 frozen` and time over 40% missed (Round 31).
- r30 393: holds, no back-out.
- r31, 399 a-c, on 9c5770c57 (window 212): tanks outlive the old rules by 12 s
  (first tank death 79 s for 66), 25H 4 kills for 2. Figures: boss doc. (a)'s
  back-out fires by a hair: charged deaths 11 in 30 pulls (0 in w209's 30),
  holder-first losses 19 (27); 3 of the 11 fell in the last seconds of a kill.
  Kept by the user (404). (b), (c) and 25N's line hold.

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
waiting); last phase: normal carriers cast to 2 Instability (lane may tune 2-3),
heroic healers too from places 21.5 yd off everyone, shedding Buffet behind the
tomb in between, heroic damage dealers silent (399a, amending 244), a holy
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
health as the server has it (301); the last phase's free tank hides from 1
Buffet stack behind the newest tomb, waiting 12 yd off its beacon (326), takes
her back at ≤ 2 stacks (327); she is held at L facing east with the raid on the
balcony at her north flank (334); the test starts on the balcony (335); air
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

**Open questions:** 388's floor: r29's own back-out (30% if tombs still
standing freeze somebody) fired, but 40% is the user's number. Recommended:
keep 40%, since it is the late break, not the floor, that freezes, and look at
that break after 399 is judged. Agreed, for the next round (404): last-phase
Guardian Spirits only for the holder (class actions put 21 of 116 25H externals on
damage dealers and other healers).

## Round 31 (399; w208 on e6b08333b, w209 on 51896ce62)

**Read:** decision 399 and its facts sheet, its figures re-run; both windows'
120 pulls, 25H and 25N, through `--guide`, `--last`, `--collapse` and the new
`--lastheal`.

**Deaths a pull (w209):** 25N Frost Aura 1.4, Asphyxiation 0.67, Frost Breath
0.60, melee 0.53, own Backlash 0.47, Chilled 0.30. 25H Frost Aura 10.6, melee
8.4, Cleave 4.3, Frost Breath 2.0, Chilled 2.0, Blistering Cold 0.53, Tail
Smash 0.53, Ice Tomb 0.47.

**Verdict on r29** (25N/25H, w208 then w209): 25N 15 to 22 to 27 kills.

| Line | b126547b0 | Aim | Now | |
|---|---|---|---|---|
| 384 frozen, pulls | 6 / 0 | 0 | 6, 4 / 3, 3 | missed |
| old tomb's lead | 6.8 / 8.0 s | 3-5, none under 3 | 3.8, 4.0 / 3.7, 3.9, 19% under 3 | half |
| tomb stands, over 40% | 14.3, 7.3 / 12.3, 6.5 s | 16, 11 | 16.3, 7.3 / 16.3, 6.6 | half |
| hiders stacked at its break | 3 / 2.5 | 0-1 | 2, 2 / 2, 1 | half |
| Buffet peaks melee, ranged, heal | 5, 6, 4.5 / 6, 7, 6 | 4 | 5, 5, 3 / 6.5, 6, 4 | healers |
| own Backlash deaths | 49 / 9 | under 36 | 27, 17 / 3, 0 | met |
| Backlash on others | 271 | under 90 | 121, 76 | met |
| first tank death | 21 / 29 | fewer | 11, 5 / 29, 28 | 25N |
| hide heals against outside | 60, 67% | 85% | 103, 102% | met |

**r30** (w209): 393 holds: paladins and death knights died to 8 breaths at 3+
stacks, under its line of 12; `246 breath buttons` misses 0 and 1 (3, 3).

**Causes at 25H** (59 last phases, 53 lose the holder first)

- *Silence:* two healers or fewer able 68% of the time, 47 of the 53 deaths.
- *Externals:* one ready at 43 of 53, 33 of the 51 ready ones on a silent
  healer. To the pull's end the holder fell under 35% 261 times with one ready
  and none on it; 12 got it in 2 s.
- *Lone healer:* no duty, 12 deaths in 268 s. *Low holder:* 39% of its healers'
  casts under 60% went elsewhere, as party heals rank above the job's pick.
- *Deaths at 6+ stacks* (15, 18 with later tank deaths) come not past the swap
  but at the breath that ends their own hold, begun at 2-3 stacks. The first
  breath ends about 17 s in, as the first tomb lands; the free tank was elected
  at once at 2, took a third walking and met the next breath at 6-7. Holds begun
  before 32 s: 5 of 62 died from 0-1 stacks, 9 of 13 from 2-3.

**Built** (heroic (a); (b), (c) every difficulty)

- (a) `RelayHealers`, `RelayStops`, `LastHealSpot` in
  `Jobs/SindragosaUnchained`: State, and the boss doc's Duties. To 2
  Instability, shed from 3 Buffet; nobody goes out while her Icy Grip is near.
- (b) `COVER_LOW_PCT` 35 in `AssignCover`; Hand of Sacrifice from 50% of the
  paladin's own health (it died in 6 of 16 last-phase ones). No class action
  adds a second one to a covered holder (`GetSgCoveredHolder`).
- (c) `AssignHealers` deals a lone healer the tanks, and a relayed one its
  place's side, 1 tanks, 2 raid, out of the split; `GetSgLowHolder` (60%)
  and the multiplier `icc sindragosa holder heal`; `ShedsFirst` in
  `UpdateSwap`: a free tank at 2 stacks sheds first while the holder has 4 or
  fewer and a tomb stands or lands within 2 s.

**Next window (25H, `--lastheal`)**

| | Before (59 phases) | Aim |
|---|---|---|
| first tank death, median; holder first | 66 s; 53 | over 80 s; under 70% |
| two healers or fewer able | 68% | under 55% |
| a carrier's casts, effective healing; the raid's | 0.03, 1.2k; 2.9k a second | 0.08, 2.0k; 5k |
| its time at 4+ Buffet | 1% | under 20% |
| deaths charged to carriers | 4 | see (a) |
| healers' Backlash on others | 143 | under 100 |
| an external ready at the holder's death | 43 of 53 | under a third |
| `399 low cover` dips met | 12 of 261 (25N 7 of 97) | 70% |
| casts on the low holder | 61% (25N 60%) | 90% |
| holder deaths at 6+ stacks | 15 of 53 | under 10% |

**Back-outs**

- (a) 399's: heroic healers silent again if 25H's median first tank death is
  still 66 s or less, or if charged deaths rise over 4 in 59 last phases by
  more than holder-first losses fall under 53. Over 20% of carrying time at 4+
  Buffet: shed from 2.
- (b) 40% if over half the holder deaths still have one ready, 30% if over half
  have none left. Over 13 holy paladins dead under their own Hand of Sacrifice
  in 60 25H pulls (13; 25N 5): out of the low cover.
- (c) Over 16 tank deaths to breaths at 3-5 stacks in 60 25H pulls (10): the old
  election.
- 25N under 22 clean of 30 (26): (b) or (c), as (a) never runs there.

**Navprobe**, place 1 in heroic's last phase, z 203.38, with her latched at L,
6 and 13 yd east of it; clearance at L to T (the holder; heal reach 38), F, the
tomb, the holder healers' hide, HT, Tout and `free out` (Cold runs only):

| From her | x | y | T | F | tomb | hide | HT | Tout | free out |
|---|---|---|---|---|---|---|---|---|---|
| 286°/41 | 4430.49 | 2445.16, 2439.16, 2432.16 | 24.2 | 30.4 | 31.0 | 28.5 | 25.6 | 16.8 | 16.2 |
| 286°/39 | 4429.94 | 2447.08, 2441.08, 2434.08 | 22.3 | 28.5 | 29.3 | 27.1 | 24.6 | 15.0 | 14.4 |
| 284°/40 | 4428.87 | 2445.76, 2439.76, 2432.76 | 23.0 | 29.8 | 30.8 | 28.7 | 26.2 | 15.3 | 15.9 |

S, H and M lie 36-44 yd off all three, the other hides 30 or more. The bot
probes them live from T and shuts the place if none stands. Place 2 (4472.94,
2484.57) is unchanged, 57 yd off T: raid healing only.

**Reader:** `--lastheal` (`last_healing`), `399 low cover`; `357 swap` within
10 s of the breath, `244 unchained last` and `healer hide` allow the relay.

**Code:** Sindragosa's `State`, `Tick`, `Unchained`, `Walks`, `Heals`,
`Support`, `Tanks`, `Multipliers`, `Definition`. **Shared code:** none.
