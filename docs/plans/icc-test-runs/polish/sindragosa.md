# Polish log: Sindragosa (25N, 25H, 10N, 10H)

Trace slug `sindragosa`, raids `iccn` (25N, 10N) and `icch` (25H, 10H), DC
scenario `icc-sindragosa`: the raid is set on S (4449.19, 2484.57, 203.38)
on the balcony and the tank inside lair trigger 5604 at (4424.50, 2461.00),
24.2 yd off L, which flies her in; the tank walks to T and her landing
about 4 s later pulls. Comps: 25 2 tanks, 5 healers; 10 2 tanks, 2
healers. Reader `tools/botobs/bosses/sindragosa.py` (`--guide` for the
guide's and the plan's tactics, `--air`, `--model`, `--cold`, `--last`,
`--unchained`, `--collapse`, `--tanks`, `--stands`, `--hits`, `--tail`), tests in
`tools/botobs/tests/test_sindragosa.py`. Mechanics, layout and decisions:
`docs/raids/icecrown-citadel/sindragosa.md`. Older rounds:
[history](history/sindragosa.md).

## State

**Fight model.** Ground, an air phase 50 s in and every 110 s above 35%,
then the last phase (Mystic Buffet every 6 s on all in her sight, 8 s,
stacking; a beacon every 18-22 s, its tomb about 7 s later). Air: she
flies to the beacon point (4476.0, 2484.4, 247.9), casts 2/5/2/6 beacons,
bombs four times from the far station (markers 6 s apart, each blast 5.5
s after its marker, tombs block sight) and lands at L 5.5 s after the
4th; air damage only as she rises, beacons and lands. Ice Tombs (652,626
at 25, 301) land about 0.25 s before the 1st marker, so the 4th blast
comes about 23.9 s after them and Asphyxiation (8% a s, 22.5 s after
landing) 1.4 s before it. Ice Tomb 70157 skips a unit already carrying
it, so a beacon pair takes 2 x 16k but one tomb each. Asphyxiation strips
69700 (99% frost cut, untargetable): the prisoner is healable, in sight
only within about 2-2.3 yd of its block's centre, where no bot goes
(358). A point inside a tomb's ice block fails the core's sight check, so
ground area spells aimed at a tomb never land; the core adds the tomb's 6
yd combat reach to an area spell's radius. Blistering Cold: Icy Grip 33.5
s after the pull (32-37 s after touchdown), skipping holders of her Tank
Marker 71038 (her melee in the last 30 s), then a 5 s cast, 25 yd. Tail
Smash 20 s after the pull (16-20 s after touchdown), then every 22-27 s,
1 s cast, 20 yd round a point 20 yd behind her; one due in the Cold cast
fires as it lands; a holder within 5 yd of her makes her facing noise.
Cleave chains 10 yd off her victim through her front; Frost Breath is a
24° cone (10N 75°), 60 yd, plus anyone within 2 yd of her centre. 25H
Frost Bomb hits 150-200k, prisoners too; 25H runs under the 30% zone buff
(205). Her fly-in ends facing east 4.7-5.7 yd off L.

**Her chase** (boss doc Layout): a far new holder pulls her 16-31 yd.

**Layout (334-340 r24, F and free out r25, S, H, HT and one tomb spot
r28).** She is held at L (4419.19, 2484.57) facing east, her side to the
balcony: the holder waits at T before every landing (the pull and each
air release, the free tank at F), so she lands facing it. The Cold run
drifts her about 6 yd east a Cold. Stands polar from her latched spot (θ
from +x north toward +y west; latched while she stands still, 2 yd drift;
round L through the fly-in and air phases): T 270°/18, M 13°/17, F
320°/14 (the free tank between swaps, 293, 298, 357), Tout 270°/27, free
out 300°/27 turned 15° then 30° toward her tail, the last phase's tomb
333°/20 (384); the Tail Smash point 90°/20. Ground stands that stay while
S lies 28-36 yd off her latch (383): S (4449.19, 2484.57) ranged DPS and
circles, H (4448.19, 2478.57) healers, HT (4447.19, 2464.57) the last
phase's holder healers. Cold runs: melee `step` on their own line to 27
yd (M's at L (4445.50, 2490.64)), ranged, healers to their stand, in the
last phase all behind the newest tomb at 28 yd (385), other tanks the
escapes 0°/30, 20°/30, 40°/31. Hides behind the last-phase tomb from her:
melee +3°/4 yd, ranged and raid healers +3°/8, holder healers -3°/8. The
free tank waits 13 yd behind the beacon's spot from her (326). Air: stage
(4453.0, 2484.57); beacon pairs P1 (4426.0, 2479.57 and 2482.57) nearest
her, P2 (4438.0, 2487.57 and 2490.57) and P3 (4438.0, 2471.57 and
2474.57) behind it; 10-man P1. Bomb hides 3.5 yd behind a tomb, buffet
hides as above, tanks' 4, each stepping 1 yd in while off the floor but
never under 2.5 yd from its centre (r26). Floor z 203.4.

**Heroic carriers (368, r27; 383, r28; r29).** Six slots on five places:
healers 1 and 3 (4444.19, 2454.57), 2 (4472.94, 2484.57); DPS 4 (4442.94,
2509.57), 5 (4464.69, 2464.07), 6 (4464.19, 2504.57); each role its own
first, then the other's; `BACKLASH_KEEP` 21.5 off each other, S, H, M, F and
T. Each gives way up to 5 yd, on the floor, to the spots the raid uses that
phase as they drift, else stays, fouled (1 and 3 all last phase). A carrier
waits there from 29 to 42 s after the last Unchained Magic cast (`stay N`).
As Instability starts it picks once: a slot or where it stands (`park`), the
fewest players in reach where it will drop. Normal skips the places.

**Tomb model (359, r26; boss doc Duties).** Air tombs are held to a
horizon 0.4 s after the 4th blast: an action goes through only while its
top roll fits the tomb's spare over floor (10%, 10-man 15%) plus margin
(1%, 2%); drain prior 0.5%/s, swings 1.5x top roll, ranged pick by spare
per attacker, `near` picks, hides by tank and DPS takers (r27).
`sg.tombmodel`, `--model`, `359 hold`.

**Status on b126547b0** (60 pulls, one per pool): 25N 15 of 30 kills, 7
clean (A 8 and 4, B 2 and 0, C 5 and 3); 25H none, closest median A 12%, B
and C 15%.

**Open failures**, ranked by `--guide` fails of those 60 pulls:

1. Last phase: `buffet peak` 59, `buffet cover` 58, `357 swap` 56, `swap
   stacks` 43, `healer hide` 41, `swap rhythm` 40, `384 hide walk` 39, `last
   covers` 19.
2. Air tombs: `asphyxiation` 46, `359 hold` 44, `356 break` 29.
3. `melee flank` 55, `cold healers` 45, `383 healer ground` 39, `383 carrier
   wait` 27 of 30.
4. `backlash` 24 (all 25H), `cold hits` 23, `131 tail smash` 20 (waived,
   276), `front hits` 19.

**Fixes in place** (verdicts on b126547b0)

- Hold or pass: r1-r10 (user answers below; the r2 holder, pets off a
  floored tomb, r3 tank stance, r4 raycast hides and crowded cast cut, r7
  no opener target, heroic stage walk clear of Instability, tombed-holder
  taunt); animated 244, 246, 248, 249, 131 wait; r12 latch drop, swap taunt
  in 5 yd of T; r14 floor height check, edge spots; r15/r16 stage detour;
  r18 air floor 10% (15%), burst over 15% spare, prisoner heals (300); r23
  326, 327; r24 the rework 334-340; r27 366, 368.
- r25 357: back-outs not met: `SWAP_TAUNT_AFTER_MS` 8-10 s (holder deaths at
  breaths), `HIDE_WALK_LEAD_MS` 3000 (a ranged bomb death after `wait`),
  melee tombs to 90° (melee `front hits`).
- r26 358 and 359: no early break, tombs high. `BLOCK_KEEP` 2.5 kept.
- r28 382, 383's ranged ground, 384's walks and 385's shadow hold; its
  re-picks and `blocked` dodges replaced in r29.
- r29 (to judge): 388 a-c, carrier places and picks, hiding healers' ticks,
  Cold spots (Round 29).
- r30 (to judge): 393 (Round 30).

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
- Letting the F free tank cast for threat (r17): its low threat cost no
  holder.
- Burst cooldowns on held air tombs already at the wear line (r18): they
  overshoot the floor.
- Covering a stacked hider's tomb (r23, r24): 25N last-phase Asphyxiation
  340, then 189 ticks (72 without), `buffet cover` no better. The user's 40%
  for every last-phase tomb (388) replaces it.
- Ground area spells aimed at a tomb (r25): its ice block fails the sight
  check; the AoE aims between tombs.
- Floor gates on aimed damage alone (r18-r25): splash, ground ticks and
  procs broke 62 25H air tombs early on d8e1b007f (359).
- Carrier places 23 yd apart, or clear of the melee step too (r27): no
  five fit the balcony.
- A last-phase tomb at 336° (384's number): M and H 12.1 and 10.9 yd off
  it against the 12 yd dodge; 333° gives 13.0 and 11.6 (r28).

**User answers in force** (`icc-test-runs.PLAN.md` Decisions): every
difficulty and size, a design without the class skips the job (30);
Instability hold (83); healer carriers stop in the last phase (84, heroic
only since 244); healer split (85); Nitro budget (114); spare Aura Mastery
(118); every mechanic in every pull (131); heroic grip stop (141); bomb
hides over every held tomb (142); a heroic carrier keeps its ground node
into the air until Instability drops (149); HoTs and shields on both
tanks through her fly-in (172); the stuck rule waived for `backlash`
until it passes (187), for `asphyxiation` (188) and `131 tail smash` (276)
while each round's fix holds for its own cause; melee DPS keep breaking
air tombs after she lands (196); a healer in heal reach of a tank under
50% stops its stand walk (197); the holder survives the first Cold: HoTs
before the grip, externals through the Cold and the first landing, its
button saved for the Cold (209, its heal-range runs replaced by 383); five
healers at 25H (220, 244); healer carriers heal to 5 stacks once 209 is measured
(211, waiting); last phase: normal carriers cast to 2 Instability (lane
may tune 2-3), heroic ones stay silent, a holy paladin's Divine Shield or
a mage's Ice Block once, every carrier free under her 5% (244, 388);
tank buttons from 3 Buffet stacks (lane may tune 3-5), externals at 5
(246), at 3 on a warrior or druid holder with no button ready (393), no
taunt from a tomb (246); last-phase melee chilled or hiding wear the newest tomb to its floor (248); a rogue at its Chilled
stop casts Cloak of Shadows when ready and keeps attacking (249); 83, 211,
141, 197 and 209 numbers lane-tunable (250); 25H Tail Smash hits fixed without asking (265); the free
tank off her, auto attack off (293); the last phase's free tank waits at F
between swaps, walks to T for each (298); DPS personal burst saved for air
tombs (299); asphyxiating prisoners healed where healers see them (300);
Ice Tomb health as the server has it (301); the last phase's free tank
hides from 1 Buffet stack behind the newest tomb, waiting 12 yd off its
beacon (326), takes her back at ≤ 2 stacks (327); she is held at
L facing east with the raid on the balcony at her north flank (334); the
test starts on the balcony (335); air tombs as a triangle of pairs (336);
the Cold run kept (337); warlocks leave Icy Grip by Demonic Circle (338);
every air tomb held until the
4th bomb, then broken at once, ground AoE between the tombs, melee on
tombs 40° or more off her line to her tank and over 10 yd from it, ranged
casts landing 0.4 s after the 4th blast, 25N's lone tomb stays in P1
(356, replacing 171 and 247); the free tank waits at F 320°/14 on the
melee side toward her head, its Cold run 300°/27, the swap right after
the breath from T, last phase only; the taunt may move to 8-10 s after
the breath if holder deaths rise (357, replacing 328's wait move); no bot
heals from inside an ice block, air or last phase, beacons keep their
pre-shields and HoTs (358, reversing 313); a damage model keeps every air
tomb alive until the 4th Frost Bomb lands and breaks them all as fast as
possible after it, the 10% hold its target, lowered only while no tomb
breaks early (lane may tune; 359, replacing 356's floor gates); melee
leave the Cold along their own line to 27 yd (lane may tune 26.5-29.5),
ranged to S (366); gripped hunters Disengage, mages
Blink, only onto a clear landing (367); six heroic carriers on five
balcony places 21.5+ yd apart, two sharing one, `CAST_REACH` 50, normal
unchanged (368, replacing 355); a leap always toward the dodge spot
(382); ranged DPS fixed on S, healers on H, nobody walks after a Cold,
heroic carriers wait at their place (383); one last-phase tomb spot 20 yd
off her (lane may tune 2 yd and 5°), hides by role (384, replacing 245),
kept though its back-out fired: the old tomb broken about 4 s before the
next lands (lane may tune 3-5), the last phase's floor 40% (388); the
last-phase Cold dodged behind the tomb (385); no tank place or tank run
changes. Done call: not done; baseline f6aff54e5, 7 clean of 60 on
b126547b0.

**Open questions:** none.

## Round 30 (393; built before round 29 was pulled)

**Built:** `CoverStacks` (`Jobs/SindragosaSupport.cpp`): the holder's external
is due from 3 Buffet stacks when it is a warrior or druid with no tank button
ready or running, from 5 otherwise. Healers, range, order and the swap's
priority as before.

**Baseline** (b126547b0, 60 pulls, now in `--tanks`
and `hard_breaths`): last-phase breaths on a tank at 3+ stacks, tank deaths
within 1 s of landing, 25N / 25H: warrior 3 of 20 / 3 of 12, druid 8 of 49 / 6
of 18, paladin 4 of 57 / 4 of 23, death knight 1 of 26 / 2 of 14.

**Limit of the fix:** 5 of the 31 deaths meet its condition (warrior or druid
at 3-4 stacks, no button, no external) and a healer had an external ready in
one of them. 21 of the 31 began the breath under 45% health: the tank's health
as the breath starts decides more than the external.

**Next window must show:** `246 breath buttons` misses down; warrior and druid
deaths at 3-4 stacks with neither button nor external 0 where an external was
ready; paladin and death knight breath deaths not up (6 of 83 / 6 of 37).
**Back-out:** to 5 for every class if those rise past 12 in 60 pulls.

**Reader:** `hard_breaths`, `--tanks` lists them, `246 breath buttons` follows
393. **Shared code:** none.

## Round 29 (388; w206 on b126547b0)

**Read:** decisions 388, 384, 385, 368, 244-248; w206 25H job 1 and 25N
job 2 (30 pulls each) with every pull's `--guide`, `--last`, `death.acts`
and `dmg` rows; the figures below are over all 60.

**Deaths a pull:** 25N Frost Aura 6.8, her melee 3.4, Frost Breath 2.7,
Cleave 1.8, Chilled 1.7, own Backlash 1.7, Blistering Cold 0.37, Ice Tomb
0.30, Tail Smash and Asphyxiation 0.20; 25H Frost Aura 13.7, melee 6.6,
Cleave 3.7, Frost Breath 2.9, Chilled 2.1, Blistering Cold 0.60, Ice Tomb
0.50, Tail Smash 0.33, Backlash 0.30, Asphyxiation 0.20.

**Verdict on r28:** 25N 0 to 15 kills (A 8, B 2, C 5; 4, 0, 3 clean); 25H
none, medians 12/15/15%. 382 (0 wrong leaps), 383's ranged ground (1 pull)
and 384's walks (5-13 / 13-18 yd), `moving` and holder sight met. Missed:
`384 frozen` (its back-out line, 6 of 30 pulls), Buffet peaks up, last-phase
Cold hits 18/20, 25H Backlash 95 to 271 hits.

**Causes**

- *Frozen by another's beacon (9):* 6 the old tomb's prisoner, freed
  0.2-1.4 s before the landing or still inside; 2 beside its ice block,
  where the splash sweep finds no spot (`sg.splash` `blocked` 5-7 s); 1 by
  Icy Grip. No hider: they leave 4.5 s before.
- *Tombs die early:* 65% at 4.8/3.9 s, 40% at 6.6/5.7, 20% at 8.0/6.8,
  then 3.7/4.25% a second of what had landed.
- *25H Backlash:* ground 94, air 69, last 108. F drifts to 16 yd off places
  1 and 3; 5 is 17.5 yd off HT; 2 19.9 off the air stage. A cast in flight
  as Unchained Magic lands gives a stack, the carrier loses its slot (erased
  and handed on in the same pass, or none free) and drops it 17-54 yd into
  a walk across S or H.
- *First tank death by roster (25N 2, 10, 9 of 10):* swap timing, stacks,
  healers in reach and heals alike; damage taken is not (boss doc, Known
  gaps). One bug in all rosters: a healer hiding from Buffet lost every tick
  to a loop of `dps assist` setting her as its target and `hold` clearing
  it, so it cast 50/58% of its hide against 84/86% outside, and with the
  holder under 60% tank-duty healers stood idle 27-29% of it (7% outside).
- *Last-phase Cold:* 12 of 18 (25N) and 6 of 20 (25H) hit players already in
  a tomb, 20 yd off her or gripped to her feet: not avoidable on one spot.
  Of the free 20, 9 ran to a carrier place she had drifted within 8-25 yd
  of; ranged with every turn fouled stood 0-15 yd off her.

**Built** (coordinates with her at L)

- (a) `UpdateTombBreak` (`sg.tombbreak`) lets the newest tomb go so it
  breaks 4 s before the next landing: `TOMB_BREAK_LEAD_MS` 4000 (3-5 s) plus
  0.5 s and its health over 6000/7000 a second per living untombed ranged
  DPS bot, 9 s at most. Measured 7.7k/9.0k at 90-65%; the lower rate holds
  4 s with little leak (3 to 5.4 s over gaps of 18.7-22 s). Prisoners walk
  0.3 s after, 12 yd off in 2-3 s, so by 1-2 s before the landing nobody
  has an order to stand at the spot. A dying prisoner still opens it first.
- (b) `TOMB_FLOOR_PCT` 40 at both sizes, wear line 65%. Tombs should stand
  16/15 s.
- (c) `UNCHAINED_FREE_PCT` 5.
- (d) Places give way to the raid's spots, up to 5 yd, floor-checked; one
  pick per Instability, by the fewest players in reach where it drops,
  staying put included (`spot park`), in the air too. Offline on w206's
  windows: ground 137 to 79, air 70 to 6, last 252 to 18 players in reach.
  T, M, F, S, H, HT unmoved.
- Hiding healers keep their target. Cold: carriers' runs and fouled ones
  turn round her, a spot she drifts to is picked again. A dodge the sweep
  can't place goes straight out.

**Baselines and aims** (25N / 25H)

| Line | w206 | Aim |
|---|---|---|
| 384 frozen | 9 in 6 pulls / 0 | 0 |
| 388 old tomb, before the next landing | 6.8 / 8.0 s, 30 of 158 and 9 of 65 under 3 | 3-5 s, none under 3 |
| tomb stands (before the 6th death) | 13.5 / 11.5 s | 16 / 15 |
| tomb over its floor | 8.0 / 6.8 s over 20%, 7.3 / 6.5 over 40% | about 11 / 10 over 40% |
| hiders stacked at the break | 3 / 2.5 | 0-1 |
| Buffet peaks, melee / ranged / heal | 5/6/4.5, 6/7/6 | 4 or under |
| own Backlash deaths | 49 under 8%, 23 at 3-8%, 36 under 5% / 9 | under 36, none over 5% |
| her loss a second under 8% | 0.16% / 0.12% (3 pulls) | no lower |
| Backlash splash | 0 / 271 (94, 69, 108) | under 90 |
| first tank death, A B C | 2, 10, 9 / 10, 10, 9 of 10 | fewer |
| 6th death after 35% | 119 / 66 s | later |
| 388 hide heals | 50 of 84% / 58 of 86% | 85% of it or more |
| 385 free Cold hits | 6 / 14 | 0 |

**Back-outs:** (a) `frozen` in 3 of 30 pulls with leads of 3 s or more: two
spots, back to the user; median lead over 5.5 s: rates to 7500/8500, under
3: to 4500/5500. (b) last-phase Asphyxiation in 5 of 30 pulls, or `frozen`
from tombs still standing: floor 30. (c) none (the user's number); report
if her loss under 5% falls below 0.17% a second or 25N kills drop. (d) more
than 150 hits: `BACKLASH_KEEP` 23 for `park` only; `spot park` with 5
victims: ties to the slot.

**Navprobe** (x y): 5 in the last phase (4468.68, 2463.96), drifted (4467.1,
2461.7), (4469.1, 2463.8); 2 in the air (4474.50, 2484.57), drifted (4476.8,
2487.0), (4472.8, 2489.0); 1 and 3 as F drifts (4444.7, 2454.0), (4447.3,
2450.9), (4446.4, 2450.2), (4440.4, 2453.5); 4 (4441.2, 2512.5); 6 (4464.9,
2508.5), (4462.4, 2507.6). Each is floor-checked live from the old place and
falls back to it.

**Reader:** `388 old tomb` (for `tomb pace`), `388 hide heals`,
`--collapse`, `--unchained` hits by phase and place, `--last` tomb lives,
`385 last cold` with frozen ones apart, `spot park`; 5%, 40%. Tests.

**Code, shared code:** Sindragosa `State`, `Tick`, `Beacons`, `Common`,
`Targets`, `Unchained`, `Walks`, `Actions`; none shared.
