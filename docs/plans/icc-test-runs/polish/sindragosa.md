# Polish log: Sindragosa (25N, 25H, 10N, 10H)

Trace slug `sindragosa`, raids `iccn` (25N, 10N) and `icch` (25H, 10H), DC
scenario `icc-sindragosa`: the raid waits on the balcony outside lair trigger
5604, then is set 35 yd south of L (4419.19, 2484.57, 203.38) inside it,
which flies her in; her landing about 4 s later pulls. Comps: 25 2 tanks, 5
healers; 10 2 tanks, 2 healers. Reader `tools/botobs/bosses/sindragosa.py`
(`--guide` for the guide's and the plan's tactics, `--air`, `--cold`,
`--last`, `--unchained`, `--tanks`, `--stands`, `--hits`, `--tail`), tests in
`tools/botobs/tests/test_sindragosa.py`. Mechanics, layout and decisions:
`docs/raids/icecrown-citadel/sindragosa.md`. Older rounds:
[history](history/sindragosa.md).

## State

**Fight model.** Ground phase, then an air phase 50 s in and every 110 s
while above 35%; at 35% the last phase (Mystic Buffet, last-phase beacons
every 18-22 s), no more air phases. Air phase: she rises where she stands,
flies to the beacon point (4476.0, 2484.4, 247.9), casts 2/5/2/6 beacons,
hangs at the far station for all four bombs (blast 5.5 s after each marker,
sight-blocked by tombs), and lands at L 5.5 s after the 4th. Air damage only
as she rises, beacons and lands. Ice Tombs 652,626 in 25-man traces; they
land about 17 s before the 3rd blast, the 4th marker drops about 0.5 s after
the 3rd blast, the release comes about 6 s after it, and Asphyxiation (8% max
health per s) starts about 1.4 s before the release and strips the tomb's 99%
frost cut (69700). At touchdown she faces her holder on the drag spot and
stops at x 4426-4431 within about 1 s; the x 4426 tomb column and the H tomb
then lie in her back half, the x 4439 column 45-59° off her facing, its
middle tomb (4439.0, 2484.57) on her breath line. Blistering Cold: Icy Grip
(33.5 s after the pull, 32-37 s after she touches down) pulls everyone onto
her (a forced Icy Grip jump 70122 cast on her), then a 5 s cast, 25 yd. Tail
Smash 20 s after the pull, 16-20 s after she touches down, then every 22-27
s: 1 s cast, 20 yd round a point 20 yd behind her; one due during the Cold
cast fires as it lands. A holder within 5 yd of her makes her facing noise
(0°/180° flips at 0 yd), swinging a Tail Smash's zone. Cleave chains 10 yd
off her victim through her front half. What kills raids: Frost Aura once the
holder or healers fall, her melee, Asphyxiation in air tombs still standing
after touchdown, Cleave and Frost Breath on the raid, Frost Aura on Mystic
Buffet stacks in the last phase; 25H Backlash and Frost Bomb (150-200k a hit
at 25H, also on a prisoner still in its tomb). 25H runs under the 30% zone
buff (decision 205) from 72e8bfe59.

**Her chase (core `ChaseMovementGenerator`).** She stops 20.75 yd off a
still victim (both combat reaches 20.25 plus 0.5). A victim that moves while
she chase-moves, or stands 20.75-21.6 yd off (her melee range) when she
re-paths (after every cast), pulls her to contact; the r2 holder waits for
her (`sg.stand` `hold`). A new holder far off pulls her 16-31 yd across.

**Layout (decision 120)**: hold spot H (4426.0, 2484.57), her facing north;
drag spot (4446.75) while she lies over 2 yd south of H and for every tank
after the air release. Stands polar from her latched spot (latched while she
stands still, 2 yd drift; round L through the fly-in): T 0°/18, M 257°/17, F
45°/18 (293; the ground's free tank, at H (4438.73, 2497.30)), S 270°/30,
Tout 0°/27, escapes 270°/30, 250°/30, 230°/31, A 310°/27, B 235°/28 (245; at
H A (4443.36, 2463.89), B (4409.94, 2461.63)); a last-phase beacon takes B
only while a tomb sits within 6 yd of A. Heal-range escape on the probed
Unchained grid, S's side only (29.5-36 yd off her, 25-32 off Tout, 45° off
her breath line); heroic healer carriers' nodes under the same rule, at x
4374-4429, y 2430-2458. Air: stage (4453.0, 2484.57), tomb columns x 4426 and
4439 at y 2471.57, 2484.57, 2497.57 (10-man (4432.5, 2478.07), (4432.5,
2491.07)); stage detours x 4453.0, y 2454.57-2472.57 and 2496.57-2514.57,
checked by the bot's navmesh path. Floor z 203.4 (a lower step at (4437.1,
2445.2) z 199.5); her snapshot z reads up to 3.4 yd over the floor.

**Status on a4720a670** (60 pulls, one per pool; 0 clean), closest and
median:

- A: 25N 16%, 23%; 25H 17%, 38%.
- B: 25N 15%, 23%; 25H 25%, 46%.
- C: 25N 17%, 25%; 25H 18%, 40%.

**Open failures**, ranked by pulls missed (`--guide` fails, 60 pulls, r17
reader):

1. `asphyxiation` 60/60, `spare tombs` 55: raid damage on tombs. 25H 6.3 a
   pull (5.2) from longer pulls; per prisoner unchanged.
2. `front hits` 43 (25N 19, 25H 24), counted with a tank up: her first
   breath after touchdown on the x 4439 middle prisoner (r17 question), hits
   within 6 s of a holder death, 25N last-phase free tank at M (r16
   question).
3. Last phase: `buffet peak` 32/37, `healer hide` 19, `last covers` 17,
   `245 tomb spots` 15, `tomb pace` 8, `swap stacks` 8, `245 B healers` 7,
   `244 unchained last` 6, `chilled last` 5; few B tombs (A 119 of 158
   beacons). Not root-caused.
4. Colds: `cold healers` 36 (25H 25, r17 fix), `cold aura` 15, `cold drift`
   10, `cold hits` 6, `cold cover` 4.
5. `131 tail smash` 24/60 (waived, 276): last-phase casts after a holder
   change.
6. `tank heal` 15, `tomb victim` 13, 25H `backlash` 13, `melee flank` 12,
   `grip hots` 11, `249 cloak` 11; 25N Backlash 40 deaths (22), mostly in a
   wipe's last minute.
7. Pass every pull: `293 free flank`, `292 free hide` (16 graded),
   `opening`, `first swing`, `fly-in hots`, `cold button`, `air tombs`,
   `air damage`, `heal split`, `balcony floor`, `cover deals`.

**Fixes in place** (verdicts on a4720a670)

- r1 far side (120); air tombs (117), heal split (85), Nitro (114), spare AM
  (118) pass; Instability hold (83, 84) holds.
- r2 holder (wait, T 18, latch while still, drag spot); pets off a floored
  held tomb hold.
- r3 tank stance from her fly-in: `opening` passes; heroic grip stop (141)
  and its cast cut: `unchained grip` 2 fails.
- r4 bomb hide spread (142); hide spots raycast from the tomb; heroic
  crowded cast cut: hold.
- r5 heroic carriers keep their node into the air while unstable (149).
- r6 spare air tombs from the 3rd blast (171); fly-in HoTs and shields (172)
  pass.
- r7 no ICC opener target for DPS: `first swing` passes; heroic stage walk
  waits clear of Instability.
- r8 melee DPS break air tombs in her back half after touchdown (196).
- r9 healers stop their stand walk for a falling tank (197).
- r10 decisions 219 and 209, the re-pick and wait fix, the tombed-holder
  taunt: hold.
- animated (244-246, 248, 249, Tail Smash wait 131): mostly pass.
- r11 heal-range nodes on S's side, `COLD_HEAL_OUT` 36; r12 latch drop
  outside 29.5 yd, healer carriers' nodes on S's side (254), swap taunt
  within 5 yd of T: hold.
- r14 floor height check, edge spots: hold.
- r15 heroic blast hold `BLAST_HOLD_MS` 4000: holds; back-out at 25H
  Asphyxiation over 0.40 deaths per air-phase prisoner (0.35; 0.31).
- r15/r16 stage detour, path-checked: works, 25H Frost Bomb 20 deaths in 14
  pulls to 7 in 5.
- r16 ground free tank at F, held off her (293): works, 25H ground Cleave on
  non-tanks with a tank on her 17 to 2, breath 19 to 13; its low threat cost
  nothing at holder deaths. Carrier nodes 24 yd off F: one Backlash on it.
- r16 last-phase free tank hides behind B's tombs only (292): passes 16/16
  graded, few B tombs.
- r17 heal-range Cold run for a healer carrier whose Unchained Magic ends by
  1 s after the landing (`COLD_CARRIER_LEAD_MS` 1000): to judge.

**Ideas rejected**

- Her facing south with the raid east: an escape and spot B off the floor at
  H, and a holder south of her can't drag her north.
- Holding her on the balcony itself (x 4450): S lands on its edge.
- Re-dragging her south in the last phase: the holder would walk round her,
  sweeping breath and tail over the raid.
- A `sg.tombhp` probe: snapshots already carry every tomb's health.
- Bomb hides on the nearest tomb within 5% of the healthiest (r3): all pile
  onto one tomb.
- Back to one hide tomb per bomb: against 142.
- A Frost Resistance Totem by the holder (r10): party-only, never dropped.
- Skipping nodes whose walk crosses the Tail Smash zone: every damage dealer
  node's walk from S crosses it, so walks wait instead.
- A west heal-range node as fallback (r11): its walk back to S is what
  Cleave killed.
- Backing `COLD_HEAL_OUT` out to 34 (r12): misses traced elsewhere.
- A 2 yd floor height check (r14): her z sits 3.4 yd over the floor at H.
- The blast hold at normal (r15): costs Asphyxiation, one 25N death saved.
- Backing the blast hold out on 25H Asphyxiation 6.3 a pull (r17): per
  prisoner unchanged, the rise is longer pulls.
- Letting the F free tank cast for threat (r17): holder deaths showed no
  cost from its low threat.

**User answers in force** (`icc-test-runs.PLAN.md` Decisions): every
difficulty and size, a design without the class skips the job (30);
Instability hold (83); healer carriers stop in the last phase (84, heroic
only since 244); healer split (85); Nitro budget (114); air tombs (117);
spare Aura Mastery (118); damage-dealer carriers on the free node nearest the
raid (119, narrowed by 219: healer carriers pick first); far side (120, 124:
kept, judged on air damage); every mechanic in every pull (131); heroic grip
stop (141); bomb hides over every held tomb (142); a heroic carrier keeps its
ground node into the air until Instability drops (149); two or three held
tombs kept for the 4th bomb, the rest broken (171, kept by 247); HoTs and
shields on both tanks through her fly-in (172); the stuck rule waived for
`backlash` until it passes (187), for `asphyxiation` (188) and `131 tail
smash` (276) while each round's fix holds for its own cause; melee DPS keep
breaking air tombs after she lands (196); a healer in heal reach of a tank
under 50% stops its stand walk (197); the holder survives the first Cold:
heal-range Cold runs, HoTs before the grip, externals through the Cold and
the first landing, its button saved for the Cold (209; r11 retuned its 34 yd
to 36); five healers at 25H (220, over 210, restated by 244); healer
carriers heal to 5 stacks once 209 is measured (211, waiting); last phase:
normal carriers cast to 2 Instability (lane may tune 2-3), heroic ones stay
silent, a holy paladin's Divine Shield or a mage's Ice Block once, every
carrier free under her 8% (244); last-phase tomb spots 27 yd (lane may tune
26-31), raid healers hide behind B's tombs too (245); tank buttons from 3
Buffet stacks (lane may tune 3-5), externals at 5, no taunt from a tomb
(246); last-phase melee chilled or hiding wear the newest tomb to its floor
(248); a rogue at its Chilled stop casts Cloak of Shadows when ready and
keeps attacking (249); 83, 211, 117, 141, 171, 197 and 209 numbers
lane-tunable (250); heal-range Cold nodes and healer carriers' nodes on S's
side only, no tank-side node (254); 25H Tail Smash hits are a botched
mechanic to fix without asking (265); the last phase's free tank hides
behind B's tombs only (292); the ground's free tank waits on her front flank
with auto attack off (293). Done call: not done; baseline f6aff54e5, 0 clean
of 60 on a4720a670.

**Open questions:** round 16's: where the last phase's free tank waits
between swaps (recommended: F, held off her like the ground's). Round 17's:
the post-touchdown breath on the x 4439 middle prisoner (recommended: ranged
break that tomb first after touchdown).

## Round 17 (build a4720a670, first window)

**Read:** the 25N job 1 and 25H job 2 window reports; `--guide` (r16 and
r17 readers), `--hits`, `--tanks`, `--air`, `--cold`, `--last` on all 60
pulls and on 2d065a8dd's 60; holder deaths with the free tank alive;
free-tank hits, deaths and Backlash; healer distances at Cold landings
against their Unchained Magic timing.

**Deaths a pull** (25N; 25H): Frost Aura 9.3; 10.5, her melee 6.7; 7.4,
Asphyxiation 5.1; 6.3, Cleave 3.4; 2.6, Frost Breath 2.8; 3.1, Chilled 1.9;
0.9, Backlash 1.3; 0.4, Ice Tomb 0.8; 0.17, Blistering Cold 0; 0.33, Frost
Bomb 0.03; 0.23.

**Verdict on r16.** Fix 1 (path-checked stage detour) works in A, B and C:
25H Frost Bomb 20 deaths in 14 pulls to 7 in 5, 25N 1. 293 (F) works: 25H
ground Cleave on non-tanks with a tank on her 17 to 2, breath 19 to 13;
ground totals breath 104 to 63, Cleave 52 to 48, the rest with no tank up
(breath 21, Cleave 34) or within 6 s of a tank death (24, 8). `293 free
flank` failed 58 of 60 on the r16 reader only because Icy Grip's forced jump
70122 counted as a cast on her; positions held 0-3% on the raid's side. 292
passes 16 of 16 graded, but last-phase beacons went A 119, B 39. Review fix
(F off carrier nodes): one 25H Backlash on the free tank, walking to F.

**Reviewer points.** (1) The flank tank's zero threat: 25H ground holder
deaths with it alive 47 (45); its taunt median 0.3 s after the death on both
builds, her swing back onto a tank median 1.9 s (2.8); her melee on non-tanks
with a tank up on the ground 25H 21 in 9 pulls (25 in 9), 25N 18 in 3 (7 in
2; 12 of them iccn1 5:16-5:31 after a landing). Soulstone self-resurrection
(47882) explains icch26 0:08 and icch23 6:03. No harm shown; no change. (2)
Its walk back to F from a Cold: no Cleave or breath hit on it with a Cold
walk in the 3 s before; its ground hits all came at F, its ground deaths
mostly tombed at landings. No change.

**25H Asphyxiation 6.3 against the 5.5 back-out.** Per prisoner unchanged:
8.4 ticks mean on both builds, freed p50 8.2 s and p90 11.7 s after the
release on both, tomb health at the hold's end median 38% (39%), spare
health at the 4th bomb 52% (51%). Pulls ran longer with fewer bomb deaths:
91 air phases (84), 542 prisoners (497), 0.35 deaths per prisoner (0.31).
Blast hold code unchanged since 2d065a8dd: kept, back-out restated per
prisoner at 0.40.

**Picked 1: 25H `cold healers`** (25 of 30 pulls; 192 of 270 landings, 71%,
against 187 of 229, 82%). 70 of the 78 misses were healer carriers whose
Unchained Magic dropped in the 6 s before the landing, left on far nodes
(183, 251, 375, 350, 180, 226; 40-69 yd off the holder) on `sg.cold`
`unchained N` or a late `heal range` re-pick. More of them live into a Cold
now that fewer die to Frost Bombs; rounds 11 and 13 named this. Root cause:
`UpdateCold` (`SindragosaWalks.cpp`) sends a carrier to its node while the
aura lasts and re-picks only once it drops, too late to reach heal range.
Fix (bug, every mode; only heroic carriers have nodes): a heal-range runner
without Instability whose Unchained Magic ends by 1 s after the Cold lands
(`UnchainedEndsInCold`, `COLD_CARRIER_LEAD_MS` 1000 against the cast's time
left) runs as a non-carrier from the start. Heroic carriers cast nothing
from the grip stop on, so it gains no Instability on the way. Back-out: drop
the lead if 25H `backlash` fails over 13 pulls or a Cold hit lands on a
healer carrier on its heal-range run.

**Picked 2: reader.** `293 free flank` leaves out Icy Grip's forced jump;
`front hits` grades only while a tank bot lives untombed and counts the rest
apart (25N 19, 25H 24 failing; 26 and 30 on the r16 reader). Tests.

**Not built:** the post-touchdown breath on the x 4439 middle prisoner
(question below); 25N last-phase Cleave (r16 question); the last phase's
`buffet peak` 32/37, not root-caused.

**Question for the user.** After each touchdown her first Frost Breath hits
the prisoner on the x 4439 column's middle spot (4439.0, 2484.57), on her
breath line; once Asphyxiation starts its tomb no longer cuts frost, so the
breath lands in full (icch9 Ichjan 49,524 at 1:37.9): about 10 25H and 12
25N hits. Options: (a) after touchdown ranged break that tomb first (a
target-order change); (b) leave that spot empty when there are fewer beacons
than spots (25N only, 5 of 6); (c) leave it. Recommended: (a), which covers
every mode and only reorders tombs ranged break anyway.

**Code, shared code:** `SindragosaWalks.cpp`; reader and tests; shared
none.

**Next window should show:** 25H `cold healers` back to 82% or more, near
no miss by a healer carrier whose Unchained Magic dropped before the landing
(`--cold`); 25H `backlash` failing at most 13 pulls and no Cold hit on a
healer carrier's heal-range run; `293 free flank` passing; 25H Asphyxiation
at most 0.40 deaths per air-phase prisoner (`--air`).
