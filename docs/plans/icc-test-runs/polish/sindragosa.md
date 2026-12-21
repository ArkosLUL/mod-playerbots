# Polish log: Sindragosa (25N, 25H, 10N, 10H)

Trace slug `sindragosa`, raids `iccn` (25N, 10N) and `icch` (25H, 10H), DC
scenario `icc-sindragosa`: the raid is set on S (4449.19, 2484.57, 203.38)
on the balcony and the tank inside lair trigger 5604 at (4424.50, 2461.00),
24.2 yd off L, which flies her in; the tank walks to T and her landing
about 4 s later pulls. Comps: 25 2 tanks, 5 healers; 10 2 tanks, 2
healers. Reader `tools/botobs/bosses/sindragosa.py` (`--guide` for the
guide's and the plan's tactics, `--air`, `--cold`, `--last`, `--unchained`,
`--tanks`, `--stands`, `--hits`, `--tail`), tests in
`tools/botobs/tests/test_sindragosa.py`. Mechanics, layout and decisions:
`docs/raids/icecrown-citadel/sindragosa.md`. Older rounds:
[history](history/sindragosa.md).

## State

**Fight model.** Ground, an air phase 50 s in and every 110 s above 35%,
then the last phase (Mystic Buffet every 6 s on all in her sight, 8 s,
stacking; a beacon every 18-22 s, its tomb about 7 s later). Air: she
flies to the beacon point (4476.0, 2484.4, 247.9), casts 2/5/2/6 beacons,
bombs four times from the far station (blast 5.5 s after each marker,
tombs block sight) and lands at L 5.5 s after the 4th; air damage only as
she rises, beacons and lands. Ice Tombs (652,626 at 25, 301) land about
17 s before the 3rd blast; the 4th marker drops 0.5 s after it, the
release about 6 s later. Ice Tomb 70157 skips a unit already carrying it,
so a beacon pair takes 2 x 16k but one tomb each. Asphyxiation (8% a s;
last phase 22.5 s after landing) strips 69700 (99% frost cut,
untargetable): the prisoner is healable, in sight only within about 2 yd
of its block's centre. A point inside a tomb's ice block fails the core's
sight check, so ground area spells aimed at a tomb never land; the core
adds the tomb's 6 yd combat reach to an area spell's radius. Blistering
Cold: Icy Grip 33.5 s after the pull (32-37 s after touchdown), skipping
holders of her Tank Marker 71038 (her melee in the last 30 s), then a 5 s
cast, 25 yd. Tail Smash 20 s after the pull (16-20 s after touchdown),
then every 22-27 s, 1 s cast, 20 yd round a point 20 yd behind her; one
due in the Cold cast fires as it lands; a holder within 5 yd of her makes
her facing noise. Cleave chains 10 yd off her victim through her front;
Frost Breath is a 24° cone (10N 75°), 60 yd, plus anyone within 2 yd of
her centre. 25H Frost Bomb hits 150-200k, prisoners too; 25H runs under
the 30% zone buff (205). Her fly-in ends facing east 4.7-5.7 yd off L.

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
53° or more off her breath line. Warlock bots keep a Demonic Circle on S
and teleport when gripped (338). Floor z 203.4, checked within 1.5 yd of
L's height (the lower step at (4437.1, 2445.2) z 199.5 fails); her
snapshot z up to 3.4 yd over it.

**Heroic carriers (355, r25).** Fixed rim nodes: healers 455 (4444.19,
2454.57), 583 (4469.19, 2469.57), 610 (4474.19, 2479.57); DPS 505
(4454.19, 2454.57), 531 (4459.19, 2459.57), 557 (4464.19, 2464.57); each
role its own first, then the other's; 7-11 yd apart, so a Backlash hits
1-3 carriers. Only 455 lies within 38 yd of T; `free out` is 13 yd off
455. Normal skips the nodes. Heal-range Cold nodes (grid) (4444.19,
2459.57) and (4444.19, 2464.57) at L.

**Status on 1d5de4ee3** (60 pulls, one per pool; 0 clean), closest and
median:

- A: 25N 14%, 18%; 25H 20%, 23%.
- B: 25N 15%, 21%; 25H 21%, 24%.
- C: 25N 14%, 20%; 25H 15%, 23%.

**Open failures**, ranked by `--guide` fails of those 60 pulls:

1. Air tombs: `asphyxiation` 60/60, `299 air wear` 58, `300 prisoner
   heals` 47; the median tomb 22.4%/19.1% at the 4th blast, all broken a
   median 9.4/8.9 s after the release (r25).
2. Last phase: `buffet peak` 51, `healer hide` 41, `buffet cover` 33,
   `swap stacks` 29, `swap rhythm` 28, `328 tomb arrival` 22/53, `last
   covers` 22.
3. `front hits` 29; `131 tail smash` 28 (waived, 276).
4. `245 tomb spots` 21; `backlash` 20 (all 25H; r25); `cold hits` 18;
   25N carriers dying to their own Backlash 2.1 a pull, last phase.

**Fixes in place** (verdicts on 1d5de4ee3)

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
- r15 heroic blast hold `BLAST_HOLD_MS` 4000: holds; back-out at 25H
  Asphyxiation over 0.40 deaths per air-phase prisoner.
- r17 heal-range Cold run for a healer carrier losing Unchained Magic by 1
  s after the landing (`COLD_CARRIER_LEAD_MS` 1000): works; back-out
  (over 13 25H `backlash`) met, but the hits came mostly from DPS carriers
  south (355): judged again on the rim nodes.
- r18 air tomb floor 10% (10-man 15%), DoT wear line 15 over it; DPS
  personal burst only on air tombs above it (299). Back-outs: floor up
  toward 20% (25%) on over 2 held tombs broken before the 4th blast;
  wear line toward 25 if DoTs overshoot.
- r22 ground blocks on every side: back-out met, not applied (every air
  pair lies on S's side at L).
- r18 asphyxiating prisoner heals first (300); r20 block heals (313). Off
  if 25H healer Frost Bomb deaths pass 0.3 a pull.
- r21 last-phase beacons alternate: works. r23 326 free hide and beacon
  wait (`FREE_WAIT_OFF` 13), 327 `SWAP_BUFFET_MAX` 2: hold.
- r24 the rework 334-340: holds (`334 hold` failed only on the reader's
  3 yd at the pull, now 6; `336 tomb pairs` 9 fails, `338 circle` 11, no
  death below the floor, `tomb pace` 9). Tomb cover 10 points for 8 s:
  back-out met, cover off in r25. `CIRCLE_USE` 36: back-out not applied,
  missed ports had circles too near her (Round 25).
- r25 (to judge): 355-357 (Round 25), with its retunes and back-outs.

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
- The blast hold at normal (r15): costs Asphyxiation, one 25N death saved;
  backing it out at 25H (r17): longer pulls, not more per prisoner.
- Letting the F free tank cast for threat (r17): its low threat cost no
  holder.
- Burst cooldowns on held air tombs already at the wear line (r18): they
  overshoot the floor.
- Ground block heals air-only (r20) or S's side only (r21): prisoners past
  her died 84 times in 60 pulls (33).
- A higher floor for every last-phase tomb (r21, r23): only covered ones
  need it. Covering a stacked hider's tomb (r23, r24): 25N last-phase
  Asphyxiation 340, then 189 ticks (72 without), `buffet cover` no better.
- Ground area spells aimed at a tomb (r25): its ice block fails the sight
  check; the AoE aims between tombs.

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
between swaps, walks to T for each (298); air tombs worn below 20%, DoTs
closer than 25 points over the floor (both lane may tune), DPS personal
burst saved for air tombs (299); asphyxiating prisoners healed where
healers reach them (300); Ice Tomb health as the server has it (301); one
raid healer bot inside each asphyxiating prisoner's block, about 1.5 yd
from the centre, watching healer Frost Bomb deaths (313); the last phase's
free tank hides from 1 Buffet stack behind the newest tomb at A or B,
waiting 12 yd off its beacon (326), takes her back at ≤ 2 stacks (327);
she is held at L facing east with the raid on the balcony at her north
flank (334); the test starts on the balcony (335); air tombs as a
triangle of pairs (336); the Cold run kept (337); warlocks leave Icy Grip
by Demonic Circle (338); last-phase spots mirrored (340); all six heroic
carriers on the balcony's rim, healers 455/583/610, DPS 505/531/557,
`CAST_REACH` 50, normal unchanged (355, replacing 119, 219, 339); every
air tomb held at 10% (15% 10-man) until the 4th bomb, then broken at
once, ground AoE between the tombs, the splash cut at floor + 5 from where
a spell lands, multi-target only against a floored partner within 5 yd,
melee on tombs 40° or more off her line to her tank and over 10 yd from
it, ranged casts landing 0.4 s after the 4th blast (numbers lane may
tune), 25N's lone tomb stays in P1 (356, replacing 171 and 247); the
free tank waits at F 320°/14 on the melee side toward her head, its Cold
run 300°/27, the swap right after the breath from T, last phase only;
the taunt may move to 8-10 s after the breath if holder deaths rise (357,
replacing 328's wait move). Done call: not done; baseline f6aff54e5, 0
clean of 60 on 1d5de4ee3.

**Open questions**: none.

## Round 25 (355-357; w200 on 1d5de4ee3)

**Read:** decisions 355-357 (the user's feedback on r24's 25H recording)
and their investigations; w200 25N job 1 and 25H job 2 (1d5de4ee3, 30
pulls each, all wipes) with every pull's `--guide`, `--air` and
`--unchained`; the core's point sight check and area radius; the DBC
effects of Blizzard, Rain of Fire, Hurricane, Volley, Flamestrike and
Death and Decay.

**Deaths a pull** (1d5de4ee3): 25N Frost Aura 13.5, her melee 5.9,
Chilled 2.8, Cleave 2.8, Frost Breath 2.2, Backlash 2.1 (carriers' own,
last phase), Ice Tomb 0.53, Asphyxiation 0.27; 25H Frost Aura 14.6, her
melee 6.9, Cleave 2.8, Frost Breath 2.7, Chilled 1.5, Asphyxiation 0.87,
Ice Tomb 0.63, Backlash 0.17.

**Verdict on r24:** the rework holds. `334 hold` failed 57 pulls, every
fail at the pull with her facing east 4.7-5.7 yd off L, where her fly-in
ends: a reader tolerance, now 6 yd there. `336 tomb pairs` 9 fails (8
25N), `338 circle` 11, `tomb pace` 9 (target 10), `front hits` 29 (40),
`131 tail smash` 28 (31), no death below the floor; `245 tomb spots` 21
(19). r22's `free out` question is superseded by 357. Back-outs: the
tomb cover's is met (`buffet cover` 33 of 57 graded, over 20; 25N
last-phase Asphyxiation 189 ticks from the guide's ground count, over
150): applied. `CIRCLE_USE`'s (toward 40 on `sg.circle` `0` after a
drift) is met on its words only: 6 of 7 traced circles behind missed
ports lay 12-24 yd off her, too near: not applied.

**Failures picked** (the user's three, by decision):

- 355 Backlash: 25H carriers splashed 8 players a pull, 114 of 239 hits
  from DPS carriers the grid put on the platform south and west of her,
  57-65 yd from S; 44% of carrier ground samples on the balcony.
- 356 air tombs: the median tomb stood at 22.4% (25N) and 19.1% (25H) at
  the 4th blast and the release took 9.4/8.9 s. Causes: everyone took one
  tomb at the release (`PickTomb(AnyTomb)`); melee took only her back half
  after touchdown (P2); ground AoE never landed (aimed inside the ice
  block: Blizzard, Flamestrike, Volley, Rain of Fire, Hurricane 0 casts in
  60 pulls, Death and Decay 4); the splash cut zeroed every area spell
  within 12 yd of a held tomb under floor + 15, a median 17 s into the
  24 s hold; P1 lagged 15-18 points and held 19 of 25H's 39 tomb deaths.
- 357 swap and free tank: breaths hit both tanks 3 of 412 (25N) and 4 of
  332 (25H), three of the 25H ones the outgoing tank walking from A's
  hide across her front to F 225°.

**Built:**

- 355: `PickUnchainedNode` takes only the six rim nodes, its role's first
  (a DPS node over `UNCHAINED_CAST_REACH` 50 off her last); one holding
  Instability takes the nearest free rim node, clear walks first. The
  grid clear rules, sight tries and the healer side rule are gone.
- 356: kept and spare tombs gone (`UpdateAirHold`): every air tomb holds
  at its floor until the release. Once four markers are counted,
  `lastBlastMs` marks the last blast; ranged raid DPS lead (`lead`, a
  held tomb in sight outside melee range, spread by health per attacker),
  and a spell whose first hit lands 0.4 s after it (`RELEASE_LAND_MS`)
  passes the floor, the multiplier and the cast cut. The release and
  ground leftovers spread the same way, each bot's hide tomb first.
  `IccSindragosaTombAoeAction` (`ACTION_RAID` + 2.5, `sg.aoe`): ranged
  DPS or a DK casts its first ready ground AoE between the live air
  tombs. Splash cut: damaging area spells only, radius + 6 yd from where
  they land, at floor + 5 (`SPLASH_FLOOR_MARGIN_PCT`); multi-target ones
  only against a floored tomb within 5 yd of the target; a ground cast
  splashing one is cut. Melee tombs (`melee`): 40° off her line to her
  victim, over 10 yd from it. Bomb hides: a ranged bot over 1 yd off its
  hide waits, casting, until its run plus 2 s (`HIDE_WALK_LEAD_MS`) is
  left (`bomb <tomb> wait`).
- 357: F 320°/14, `COLD_FREE` 300°/27; the swapper is elected once the
  breath's cast ends (`breathEndMs`), walks to T at once and taunts there
  (`SWAP_TAUNT_AFTER_MS` 0).
- r24's back-out: the tomb cover is gone (`UpdateTombCovers`,
  `sg.tombcover`); the last phase holds only its newest tomb.

**Retunes and back-outs** (lane-tunable numbers): `SWAP_TAUNT_AFTER_MS`
to 8000-10000 if holder deaths at last-phase breaths rise over
1d5de4ee3; `RELEASE_LAND_MS` to 1000 on a Frost Bomb death behind a tomb
broken before the blast; `SPLASH_FLOOR_MARGIN_PCT` to 10 if held tombs
break before the 4th blast (`299 air wear`); `HIDE_WALK_LEAD_MS` to 3000
on a ranged bomb death after a `wait`; melee 40°/10 yd back to 90° if
`front hits` on melee rise; rim nodes: none to tune before a window.

**Navprobe:** F (4429.91, 2475.57), free out (4432.69, 2461.19), rim
nodes and the triangle centre already probed. Free out's turns, unprobed:
(4438.28, 2465.48) and (4442.57, 2471.07). The AoE point is dynamic.

**Reader.** `--guide`: `355 rim`, `356 break` (every tomb standing at the
release gone within 4 s), `356 aoe` (a ground AoE in every air phase with
two tombs), `356 melee tombs` (replaces `rear tombs`), `357 swap` (each
swap within 6 s after a breath, no breath on both tanks); `spare tombs`
and `kept tombs` retired; `299 air wear` grades breaks before the 4th
blast; `293 free flank` grades her breath cone (30°), not the raid's
side; `334 hold` allows 6 yd after the pull. `--air`: the release line
(each tomb's time to go), prisoners' tombs by nearest inmate. Tests.

**Code, shared code:** Sindragosa `Common`, `State`, `Tick`, `Walks`,
`Targets`, `Tanks`, `Unchained`, `Multipliers`, `Triggers`, `Actions`,
`Definition`; none shared.

**Next window should show:** `356 break` passing in most pulls (release to
gone under 4 s), `356 aoe` and `sg.aoe` in every air phase, `356 melee
tombs` passing; `asphyxiation` ticks and Asphyxiation deaths no higher,
`299 air wear` fails down, no Frost Bomb death behind a tomb broken
before its blast; 25H `355 rim` passing and `backlash` under 20; `357
swap` passing, no breath on both tanks, holder deaths at last-phase
breaths no higher; `293 free flank` passing; `334 hold` passing; 25N
last-phase Asphyxiation under 189 ticks, `buffet cover` read against 33.
