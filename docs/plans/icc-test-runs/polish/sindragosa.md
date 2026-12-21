# Polish log: Sindragosa (25N, 25H, 10N, 10H)

Trace slug `sindragosa`, raids `iccn` (25N, 10N) and `icch` (25H, 10H), DC
scenario `icc-sindragosa`: the raid is set on S (4449.19, 2484.57, 203.38)
on the balcony and the tank inside lair trigger 5604 at (4424.50, 2461.00),
24.2 yd off L, which flies her in; the tank walks to T and her landing
about 4 s later pulls. Comps: 25 2 tanks, 5 healers; 10 2 tanks, 2
healers. Reader `tools/botobs/bosses/sindragosa.py` (`--guide` for the
guide's and the plan's tactics, `--air`, `--model`, `--cold`, `--last`,
`--unchained`, `--tanks`, `--stands`, `--hits`, `--tail`), tests in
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

**Her chase.** She stops 20.75 yd off a still victim; one moving as she
chases, or 20.75-21.6 yd off as she re-paths, pulls her to contact (the
holder waits, `sg.stand` `hold`); a far new holder pulls her 16-31 yd.

**Layout (334-340 built r24, F and free out moved r25).** She is held at L
(4419.19, 2484.57) facing east, her side to the balcony: the holder waits
at T before every landing (the pull and each air release, the free tank
at F), so she lands facing it. The Cold run drifts her about 6 yd east a
Cold. Stands polar from her latched spot (θ from +x north toward +y west;
latched while she stands still, 2 yd drift; round L through the fly-in
and air phases): T 270°/18, M 13°/17, F 320°/14 (the free tank between
swaps, 293, 298, 357), S 0°/30, Tout 270°/27, free out 300°/27 turned 15°
then 30° toward her tail; Cold runs (366, r27): melee `step` on their own
line to 27 yd (M's line at L (4445.50, 2490.64)), ranged `own` to S,
other tanks the escapes 0°/30, 20°/30, 40°/31; A 320°/27, B 35°/28
(245); the Tail Smash point 90°/20. Last-phase beacons alternate,
A first; the free tank's beacon wait (326) 13 yd behind the beacon's spot
from her, else turned up to 120°. Air: stage (4453.0, 2484.57); beacon
pairs P1 (4426.0, 2479.57 and 2482.57) nearest her, P2 (4438.0, 2487.57
and 2490.57) and P3 (4438.0, 2471.57 and 2474.57) behind it; 10-man P1;
triangle centre (4434.0, 2481.07). At L every air spot is on S's side,
53° or more off her breath line. Bomb hides 3.5 yd behind a tomb, buffet
hides 4, each stepping 1 yd in while off the floor but never under 2.5
yd from its centre (r26). Warlock bots keep a Demonic Circle on S and
teleport when gripped (338); gripped hunters Disengage and mages Blink
toward their Cold spot onto a clear landing (367, r27). Floor z 203.4,
checked within 1.5 yd of L's height (the lower step at (4437.1, 2445.2)
z 199.5 fails); her snapshot z up to 3.4 yd over it.

**Heroic carriers (368, r27).** Six slots on five places: healers 1 and 3
node 455 (4444.19, 2454.57), 2 (4472.94, 2484.57); DPS 4 (4442.94,
2509.57), 5 node 557 (4464.19, 2464.57), 6 node 565 (4464.19, 2504.57);
each role its own first, then the other's. At L 21.8-22.4 yd apart,
21.5+ off S, M, F, T, 24+ off the Tail Smash point; `BACKLASH_KEEP` 21.5.
Only 455 lies within 38 yd of T; `free out` is 13 yd off it, the melee
step 19 off 4. Normal skips the places. Heal-range Cold nodes (grid)
(4444.19, 2459.57) and (4444.19, 2464.57) at L.

**Tomb model (359, r26).** Air tombs are held to a horizon 0.4 s after the
4th blast; each duty pass books per tomb what lands before it (casts,
channels, splash and chains, DoT and ground ticks, periodic trigger
auras, next swings and cleave partners) and a measured drain, and lets an
action through only while its top roll fits the tomb's spare over floor
(10%, 10-man 15%) plus margin (1%, 2%); drain prior 0.5%/s, swings 1.5x
top roll (r27). In the air ranged DPS take the open tomb in sight with
the most spare per tank or DPS attacker, kept at 75% of the best; melee
and tanks with a shut hide tomb an open one in reach (`near`); bomb
hides spread by tank and DPS takers only (r27). Boss doc Duties;
`sg.tombmodel`, `--model`, `359 hold`.

**Status on 4c6e27d26** (60 pulls, one per pool; 0 clean), closest and
median:

- A: 25N 5.4%, 17%; 25H 17%, 20%.
- B: 25N 15%, 19%; 25H 17%, 21%.
- C: 25N 13%, 19%; 25H 17%, 20%.

**Open failures**, ranked by `--guide` fails of those 60 pulls:

1. Last phase: `buffet peak` 58, `357 swap` 55, `buffet cover` 51,
   `healer hide` 43, `swap stacks` 26, `last covers` 24, `swap rhythm`
   23, `328 tomb arrival` 18.
2. Air tombs: `asphyxiation` 56, `359 hold` 47 (tombs high, not early
   breaks), `356 break` 43.
3. `front hits` 24; `131 tail smash` 26 (waived, 276).
4. `245 tomb spots` 22; `backlash` 14 (13 25H); `cold hits` 12; 25N
   Backlash deaths 41 (46).

**Fixes in place** (verdicts on 4c6e27d26)

- Hold or pass: r1-r10 (user answers below; the r2 holder, pets off a
  floored tomb, r3 tank stance, r4 raycast hides and crowded cast cut, r7
  no opener target, heroic stage walk clear of Instability, r10 re-pick,
  wait, tombed-holder taunt); animated 244-246, 248, 249, 131 wait; r11
  heal-range nodes, `COLD_HEAL_OUT` 36; r12 latch drop, swap taunt in 5
  yd of T; r14 floor height check, edge spots; r15/r16 stage detour; r17
  `COLD_CARRIER_LEAD_MS` 1000; r18 air floor 10% (15%), burst over 15%
  spare, prisoner heals (300); r21 alternating beacons; r23 326, 327; r24
  the rework 334-340 (`CIRCLE_USE` 36 back-out not applied).
- r25 357 (`357 swap` 55 fails). Back-outs not met: `SWAP_TAUNT_AFTER_MS`
  8-10 s (holder deaths at breaths), `HIDE_WALK_LEAD_MS` 3000 (a ranged
  bomb death after `wait`), melee tombs to 90° (melee `front hits`).
- r26 358 and 359: hold the tombs (no model-made early break, Frost Bomb
  deaths 35 to 1 at 25H) but high; Round 27. `BLOCK_KEEP` 2.5 kept.
- r27 (to judge): 366-368 and the tomb retune (Round 27).

**Ideas rejected**

- Her facing south with the raid east: an escape and spot B off the floor
  at the old hold spot. Holding her on the balcony (x 4450): S lands on
  its edge. Re-dragging her south in the last phase: the holder's walk
  round her sweeps breath and tail over the raid.
- A `sg.tombhp` probe: snapshots carry tomb health.
- Bomb hides on the nearest tomb within 5% of the healthiest (r3): all
  pile onto one; one hide tomb per bomb: against 142.
- A Frost Resistance Totem (r10): party-only. Skipping nodes whose walk
  crosses the Tail Smash zone: every one from S does. A heal-range node
  across her breath line (r11): Cleave killed its walk back.
  `COLD_HEAL_OUT` 34 (r12). A 2 yd floor height check off her snapshot z
  (r14): it sits 3.4 yd over the floor.
- Letting the F free tank cast for threat (r17): its low threat cost no
  holder.
- Burst cooldowns on held air tombs already at the wear line (r18): they
  overshoot the floor.
- A higher floor for every last-phase tomb (r21, r23): only covered ones
  need it. Covering a stacked hider's tomb (r23, r24): 25N last-phase
  Asphyxiation 340, then 189 ticks (72 without), `buffet cover` no better.
- Ground area spells aimed at a tomb (r25): its ice block fails the sight
  check; the AoE aims between tombs.
- Floor gates on aimed damage alone (r18-r25): splash, ground ticks and
  procs broke 62 25H air tombs early on d8e1b007f (359).
- Carrier places 23 yd apart, or clear of the melee step too (r27): no
  five fit the balcony.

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
50% stops its stand walk (197); the holder survives the first Cold:
heal-range Cold runs, HoTs before the grip, externals through the Cold and
the first landing, its button saved for the Cold (209); five healers at
25H (220, 244); healer carriers heal to 5 stacks once 209 is measured
(211, waiting); last phase: normal carriers cast to 2 Instability (lane
may tune 2-3), heroic ones stay silent, a holy paladin's Divine Shield or
a mage's Ice Block once, every carrier free under her 8% (244); last-phase
tomb spots 27 yd (lane may tune 26-31), raid healers hide behind B's tombs
too (245); tank buttons from 3 Buffet stacks (lane may tune 3-5),
externals at 5, no taunt from a tomb (246); last-phase melee chilled or
hiding wear the newest tomb to its floor (248); a rogue at its Chilled
stop casts Cloak of Shadows when ready and keeps attacking (249); 83, 211,
141, 197 and 209 numbers lane-tunable (250); heal-range Cold nodes on S's
side only (254); 25H Tail Smash hits fixed without asking (265); the free
tank off her, auto attack off (293); the last phase's free tank waits at F
between swaps, walks to T for each (298); DPS personal burst saved for air
tombs (299); asphyxiating prisoners healed where healers see them (300);
Ice Tomb health as the server has it (301); the last phase's free tank
hides from 1 Buffet stack behind the newest tomb at A or B, waiting 12 yd
off its beacon (326), takes her back at ≤ 2 stacks (327); she is held at
L facing east with the raid on the balcony at her north flank (334); the
test starts on the balcony (335); air tombs as a triangle of pairs (336);
the Cold run kept (337); warlocks leave Icy Grip by Demonic Circle (338);
last-phase spots mirrored (340); every air tomb held until the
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
ranged to their ground place (366); gripped hunters Disengage, mages
Blink, only onto a clear landing (367); six heroic carriers on five
balcony places 21.5+ yd apart, two sharing one, `CAST_REACH` 50, normal
unchanged (368, replacing 355). Done call: not done; baseline
f6aff54e5, 0 clean of 60 on 4c6e27d26.

**Open questions**: none.

## Round 27 (366-368, tomb retune; w203 on 4c6e27d26)

**Read:** decisions 366-368 with the user's amendments (ranged run to
their own ground place; one carrier shares another's place); w203 25H
job 1 and 25N job 2 (4c6e27d26, 30 pulls each, all wipes) with every
pull's `--guide`, `--model` and tomb snapshots; the DBC rows of Disengage
781 (leap back, about 15.5 yd, 25 s) and Blink 1953 (20 yd forward to
the first collision, 15 s), neither needing a facing.

**Deaths a pull** (4c6e27d26): 25N Frost Aura 12.5, her melee 7.2, Frost
Breath 3.2, Cleave 2.9, Chilled 2.2, Backlash 1.4, Blistering Cold 0.50,
Ice Tomb 0.47, Tail Smash 0.37, Asphyxiation 0.10; 25H Frost Aura 15.4,
her melee 6.9, Cleave 2.8, Chilled 1.8, Frost Breath 1.8, Ice Tomb 0.70,
Blistering Cold 0.53, Asphyxiation 0.23, Frost Bomb 0.03.

**Verdict on r26:** 359 keeps the tombs: no air tomb broke early at 25H
(29 pulls before), one at 25N 19.7 s early at 65% spare (not the
model's), 25H Frost Bomb deaths 35 to 1. But they stood high: a median
14% (25H) and 16% (25N) at the 4th blast (aim 11-13%), the release took a
median 2.4/3.2 s a pull (aim 2 s), and air-tomb Asphyxiation ticks rose to
36/57 a pull (21/40). The model shut tombs only about 6%/3% of the hold:
183 of 212 25H and 323 of 362 25N tombs over 13% at the blast were open
2 s before it; shut ones ended a median 11.8%/13.1%, the 2 s error +0.9/
+1.2 points (worst -7.7/-4.3). The raid dealt 145k a second of the 152k
the 23.2 s hold needed (25H), 115k of 127k (25N); DPS bots hid 67-76% of
it, melee had no target 6.8%/3.5% (their hide tomb shut), and the top
third of tombs had more healers hiding behind them (0.75 against 0.51
25H, 1.04 against 0.54 25N): bomb hides counted healers as takers. 358
holds; `300 prisoner heals` n/a.

**Built:**

- 366: `sg.cold` `step`, a melee DPS bot along her bearing to it (M's
  within 4.5 yd of her) to `COLD_STEP` 27 or its own range if farther,
  turned ±15° then ±30° off the floor, beacons, tombs and 23 yd of the
  Tail Smash point; `own`, ranged DPS and healers without a heal-range
  node, to S (30 yd along her bearing to S while S lies under 27 yd off
  her). The escapes stay for other tanks; the carriers' raid spots take
  the step for them.
- 367: `UpdateColdLeap`, the cold leap trigger and action
  (`ACTION_EMERGENCY` + 6.4, over the Cold walk): a hunter or mage on its
  Cold run within 29.5 yd, not falling nor carrying Unchained Magic
  (review: a Blink would stack Instability through 141's grip stop), its
  spell ready and its spot past the leap (15.5/20 yd) faces away from
  (hunter) or toward (mage) the spot and casts where the landing is on
  the floor, clear of beacons and tombs, 23 yd off the Tail Smash point;
  it walks the rest. `sg.leap`.
- 368: the rim nodes give way to six slots on five places (Layout), from
  a 1.25 yd lattice search: the farthest place from L least, 21.5 yd off
  each other and S, M, F, T, 24 off the Tail Smash point. None fit 23, so
  `BACKLASH_KEEP` 23 to 21.5. Slot 3 shares 455 with slot 1 (two healers;
  the only place in T's reach), last in the healer order so a 10H pair
  spreads.
- Tombs: ranged DPS pick open air tombs in sight by spare per tank or DPS
  attacker, keeping their target at 75% of the best (`AIR_PICK_KEEP`);
  melee and tanks `near` while their hide tomb is shut; bomb hides count
  only tank and DPS takers.

**Retunes and back-outs:** `DRAIN_PRIOR_PCT_S` 1.0 to 0.5 (r26's
condition met: 25N median 16%); `SWING_CRIT` 2.0 to 1.5 (met on 25N's 16%
with no model-made early break, melee tombs not split out): both back on
any model-made `359 hold` early break. Margins kept (the one break had 65%
spare). `BACKLASH_KEEP` 21.5: back to 23, places refit, if 25H `backlash`
on non-carriers widens past 14 pulls. `AIR_PICK_KEEP` 0.75: to 0.9 if
ranged targets churn (`--targets`). `COLD_STEP` 27 (26.5-29.5): to 28.5
on melee `cold hits`. 25N throughput caps its mean near 18%, so 11-13% may
be out of reach there by targeting alone.

**Navprobe:** places 2 (4472.94, 2484.57, 203.38) and 4 (4442.94,
2509.57, 203.38), between grid nodes; the melee step at L (4445.50,
2490.64) is floor-checked live.

**Reader.** `368 places` replaces `355 rim`; `366 cold runs` and `367
leap` new, sharing `free_grips` with `338 circle`; docstring `step`,
`own`, `near`, `sg.leap`, slots; `--unchained` sources say place. On
4c6e27d26 the new lines fail as they should (melee 0 of 31, ranged 0 of
19; 0 of 12 leaps). Tests.

**Code, shared code:** Sindragosa `Common`, `State`, `Walks`,
`Unchained`, `Targets`, `TombModel`, `Triggers`, `Actions`, `Definition`;
none shared.

**Next window should show:** `366 cold runs` and `367 leap` passing,
`cold hits` under 12, Blistering Cold deaths no higher (16 25H, 15 25N);
`368 places` 30/30 at 25H, `backlash` no wider (14); `359 hold` with no
early break and the median at the 4th blast nearer 11-13%, `356 break` 2
s or less, air-tomb Asphyxiation under 36/57 ticks a pull; `near` picks
in `--targets`.
