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
then 30° toward her tail, escapes 0°/30, 20°/30, 40°/31, A 320°/27, B
35°/28 (245); the Tail Smash point 90°/20. Last-phase beacons alternate,
A first; the free tank's beacon wait (326) 13 yd behind the beacon's spot
from her, else turned up to 120°. Air: stage (4453.0, 2484.57); beacon
pairs P1 (4426.0, 2479.57 and 2482.57) nearest her, P2 (4438.0, 2487.57
and 2490.57) and P3 (4438.0, 2471.57 and 2474.57) behind it; 10-man P1;
triangle centre (4434.0, 2481.07). At L every air spot is on S's side,
53° or more off her breath line. Bomb hides 3.5 yd behind a tomb, buffet
hides 4, each stepping 1 yd in while off the floor but never under 2.5
yd from its centre (r26). Warlock bots keep a Demonic Circle on S and
teleport when gripped (338). Floor z 203.4, checked within 1.5 yd of L's
height (the lower step at (4437.1, 2445.2) z 199.5 fails); her snapshot z
up to 3.4 yd over it.

**Heroic carriers (355, r25).** Fixed rim nodes: healers 455 (4444.19,
2454.57), 583 (4469.19, 2469.57), 610 (4474.19, 2479.57); DPS 505
(4454.19, 2454.57), 531 (4459.19, 2459.57), 557 (4464.19, 2464.57); each
role its own first, then the other's; 7-11 yd apart, so a Backlash hits
1-3 carriers. Only 455 lies within 38 yd of T; `free out` is 13 yd off
455. Normal skips the nodes. Heal-range Cold nodes (grid) (4444.19,
2459.57) and (4444.19, 2464.57) at L.

**Tomb model (359, r26).** Air tombs are held to a horizon 0.4 s after the
4th blast; each duty pass books per tomb what lands before it (casts,
channels, splash and chains, DoT and ground ticks, periodic trigger
auras, next swings and cleave partners) and a measured drain, and lets an
action through only while its top roll fits the tomb's spare over floor
(10%, 10-man 15%) plus margin (1%, 2%). Boss doc Duties; `sg.tombmodel`,
`--model`, `359 hold`.

**Status on d8e1b007f** (60 pulls, one per pool; 0 clean), closest and
median:

- A: 25N 13%, 16%; 25H 14%, 19%.
- B: 25N 13%, 19%; 25H 17%, 22%.
- C: 25N 7.5%, 17%; 25H 19%, 22%.

**Open failures**, ranked by `--guide` fails of those 60 pulls:

1. Air tombs: `359 hold` 60/60 (broken before the 4th blast in 29 25H
   and 18 25N pulls), `asphyxiation` 51, `356 break` 32 (24 at 25N),
   `300 prisoner heals` 31 (n/a from r26: nobody in reach, 358).
2. Last phase: `buffet peak` 57, `357 swap` 55, `buffet cover` 52,
   `healer hide` 41, `swap rhythm` 29, `swap stacks` 25, `last covers`
   25, `328 tomb arrival` 21.
3. `front hits` 26; `131 tail smash` 25 (waived, 276).
4. `245 tomb spots` 26; `backlash` 21 (19 25H); `cold hits` 20; 25H
   Blistering Cold deaths 33 (14), 25N Backlash 46 (64).

**Fixes in place** (verdicts on d8e1b007f)

- r1-r10 hold or pass (user answers below): 85, 114, 118, 83, 84; the r2
  holder (wait, T 18, latch), pets off a floored tomb; r3 tank stance,
  141 and its cast cut; r4 142, raycast hide spots, heroic crowded cast
  cut; r5 149; r6 172; r7 no opener target for DPS, heroic stage walk
  clear of Instability; r8 196; r9 197; r10 209, re-pick and wait fix,
  tombed-holder taunt.
- animated (244-246, 248, 249, Tail Smash wait 131): mostly pass.
- r11 heal-range nodes on S's side, `COLD_HEAL_OUT` 36; r12 latch drop
  outside 29.5 yd, swap taunt within 5 yd of T; r14 floor height check
  (within 1.5 yd of L's height), edge spots; r15/r16 stage detour: hold.
- r17 heal-range Cold run for a healer carrier losing Unchained Magic by 1
  s after the landing (`COLD_CARRIER_LEAD_MS` 1000): holds.
- r18 air tomb floor 10% (10-man 15%), now the model's target; DPS
  personal burst only on air tombs over 15% spare (r26).
- r18 asphyxiating prisoner heals first where in sight (300). r21
  last-phase beacons alternate: works. r23 326 free hide and beacon wait
  (`FREE_WAIT_OFF` 13), 327 `SWAP_BUFFET_MAX` 2: hold.
- r24 the rework 334-340: holds. `CIRCLE_USE` 36: back-out not applied.
- r25 355 rim: works (30/30, 25H `backlash` 19 pulls on non-carriers,
  hits judged next round). 356: ground AoE lands (1215/2069 casts), the
  release breaks fast at 25H (median 1.5 s), not at 25N (24 fails, worst
  4.5-5 s); early breaks remain (Round 26). 357: one breath on both
  tanks, `357 swap` 55 fails (Round 26). Back-outs still open:
  `SWAP_TAUNT_AFTER_MS` to 8-10 s on more holder deaths at breaths,
  `HIDE_WALK_LEAD_MS` to 3000 on a ranged bomb death after a `wait`,
  melee tombs 40°/10 yd to 90° on more melee `front hits`.
- r26 (to judge): 358 and 359 (Round 26), with its retunes and
  back-outs.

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
last-phase spots mirrored (340); all six heroic carriers on the balcony's
rim, healers 455/583/610, DPS 505/531/557, `CAST_REACH` 50, normal
unchanged (355, replacing 119, 219, 339); every air tomb held until the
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
breaks early (lane may tune; 359, replacing 356's floor gates). Done
call: not done; baseline f6aff54e5, 0 clean of 60 on d8e1b007f.

**Open questions**: none.

## Round 26 (358-359; w202 on d8e1b007f)

**Read:** decisions 358-359; w202 25H job 1 and 25N job 2 (d8e1b007f, 30
pulls each, all wipes) with every pull's `--guide`, `--air` and tomb
snapshots; the core's `AuraEffect` tick timer, `Spell` state and cast
time, crit and damage bonus calls; the DBC area and trigger effects of
Blizzard, Rain of Fire, Hurricane, Volley, Consecration, Death and
Decay, Mind Sear and Explosive Trap.

**Deaths a pull** (d8e1b007f): 25N Frost Aura 10.7, her melee 6.4,
Cleave 4.0, Frost Breath 3.1, Chilled 3.1, Backlash 1.5, Blistering Cold
1.1, Tail Smash 0.37, Ice Tomb 0.27, Asphyxiation 0.13; 25H Frost Aura
13.4, her melee 7.3, Cleave 3.0, Frost Breath 2.4, Chilled 1.4, Frost
Bomb 1.2, Blistering Cold 1.1, Ice Tomb 0.70, Asphyxiation 0.17.

**Verdict on r25:** 355 works (`355 rim` 30/30). 356: ground AoE now
lands (1215 25H, 2069 25N casts on tombs, none before) and Asphyxiation
deaths fell (25H 26 to 5, 25N 8 to 4), `356 break` passes 22 of 30 25H
(median 1.5 s) but 6 of 30 25N (worst 4.5-5 s); air tombs still broke
before the 4th blast, 62 of 387 at 25H in 29 pulls, 31 of 449 at 25N in
18, and 25H Frost Bomb deaths rose to 35 in 13 pulls (7). 357: one
breath on both tanks in 60 pulls (7 of 744 before), but `357 swap` fails
55: 30 25H and 27 25N tank hand-overs came before any last-phase breath
and 59/48 over 8 s after one, deaths and late swaps not yet split.
Back-outs: `RELEASE_LAND_MS` and `SPLASH_FLOOR_MARGIN_PCT`'s are met
(bomb deaths behind early-broken tombs, held tombs broken early) and
superseded by 359; `SWAP_TAUNT_AFTER_MS`, `HIDE_WALK_LEAD_MS` and the
melee 40°/10 yd: not met.

**Failures picked** (the user's two, by decision):

- 359 early breaks: the floor gates stopped only aimed damage at the
  floor. Early-broken tombs went a median 1.85 s before the blast while
  survivors stood at a median 8.0% (25H) and 13.4% (25N) at it, losing
  about 2.1% a second at the floor to damage nobody aimed: Blade Flurry
  and cleaves off a neighbour, Chain Lightning, Death and Decay,
  Explosive Trap and Consecration ticks, DoTs and procs (tomb `dmg` rows
  were untraced, so per-source shares wait for r26's).
- 358 block heals: a raid healer stood inside an asphyxiating prisoner's
  ice block (313), which a player can't.

**Built:**

- 359: `SindragosaTombModel` (Duties). A ledger per held air tomb each
  duty pass, a horizon at the 4th blast plus 0.4 s, `SgAirActionFits`
  in the tomb multiplier (every Spell and Melee action), `SgAirAoeFits`
  in the tomb AoE, `SgSwingStops` in the hold node, `CutOverdraft`
  cutting booked casts on a tomb past its spare, longest first. Air
  tomb picks rank open tombs by spare; `lead` stays for closed ones
  after the 4th marker. Gone: the asphyxiation break (`AirBreakable`),
  the heroic blast hold (`BLAST_HOLD_MS`), the air DoT wear line, the
  splash line, `SgFirstHitMs`, `IsSgLeadCaster`, `ReleaseWaitMs`; the
  last phase's newest tomb keeps its floor rules. Tomb hits traced
  (`RaidObs::LogHitsOn` from the air phase on).
- 358: the block walk, its trigger and action, `BlockPrisoner` and the
  cover-tomb hold are gone; hides keep 2.5 yd off a tomb's centre
  (`BLOCK_KEEP`), so bomb hides step 3.5 to 2.5 and buffet hides 4 to 3.

**Retunes and back-outs** (lane-tunable numbers): margin 1% at 25, 2% at
10 (`MARGIN_PCT_25`, `_10`): up 1 point on any `359 hold` early break.
Drain floor 0.5%/s, prior 1%/s (`DRAIN_MIN_PCT_S`, `DRAIN_PRIOR_PCT_S`):
floor to 1.0 if early breaks persist with the `--model` error under
minus the margin; prior to 0.5 if the 25-man median at the blast tops
15%. Swing factors 2x top roll, pets 2x more (`SWING_CRIT`,
`PET_HITS`): to 1.5 if melee tombs sit over 15% at the blast with no
early break. Open at 1% spare (`OPEN_SPARE_PCT`), burst over 15%
(`AIR_BURST_SPARE_PCT`). `BLOCK_KEEP` 2.5: back to 2.0 if bomb deaths
behind tombs rise over d8e1b007f's 35 (25H).

**Navprobe:** none new; hide spots only move outward along rays already
raycast from the tomb.

**Reader.** `359 hold` replaces `299 air wear` (no air tomb gone before
its phase's 4th blast, each at floor + 10% or less then; on d8e1b007f it
fails 60 of 60). `--model`: per air phase with a 4th blast, each tomb's
health at it or how long before it broke, the model's projections at
-10, -5 and -2 s, its time per state, hits on it by spell from -10 s,
and the -2 s error on shut tombs. `313 block heals` and the block column
in `--air` gone. Tests.

**Code, shared code:** Sindragosa `TombModel` (new), `State`, `Tick`,
`Common`, `Targets`, `Walks`, `Heals`, `Multipliers`, `Triggers`,
`Actions`, `Definition`; none shared.

**Next window should show:** `359 hold` passing: no air tomb broken
before the 4th blast, the 25-man median at it 11-13% (8.0% 25H, 13.4%
25N), the `--model` error on shut tombs within the margin; `356 break`
median 2 s or less, 25N's worst under 4 s; 25H Frost Bomb deaths under
35 and Asphyxiation no higher (5 25H, 4 25N); `300 prisoner heals` n/a,
no healer within 2 yd of a prisoner.
