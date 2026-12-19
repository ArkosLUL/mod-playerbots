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
as she rises, beacons and lands. Ice Tombs 652,626 in 25-man traces (left so,
301); they land about 17 s before the 3rd blast, the 4th marker drops about
0.5 s after the 3rd blast, the release comes about 6 s after it, and
Asphyxiation (8% max health per s) starts about 1.4 s before the release and
strips the tomb's 99% frost cut and untargetability (69700): the prisoner is
healable from then, but its ice block (GO 201722) blocks sight, so only from
within about 2 yd of its centre. At touchdown she faces her holder on the
drag spot and stops at x 4426-4431 within about 1 s; the x 4426 tomb column
and the H tomb then lie in her back half, the x 4439 column 45-59° off her
facing, its middle tomb (4439.0, 2484.57) on her breath line. Blistering
Cold: Icy Grip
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
45°/18 (the free tank between swaps, 293 and 298; at H (4438.73, 2497.30),
13.8 yd off T; its walk to B passes 2 yd from her), S 270°/30,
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

**Status on 1a2673e0e** (60 pulls, one per pool; 0 clean), closest and
median:

- A: 25N 12%, 23%; 25H 23%, 43%.
- B: 25N 18%, 24%; 25H 21%, 55% (four wipes at 2:24-3:24).
- C: 25N 17%, 22%; 25H 16%, 37%.

**Open failures**, ranked by pulls missed (`--guide` fails, 60 pulls, r18
reader):

1. `asphyxiation` 60/60, `spare tombs` 53: raid damage on tombs (r18
   builds 299; `299 air wear`, `299 cooldowns` 60/60).
2. `front hits` 42 (25N 19, 25H 23), counted with a tank up: her first
   breath after touchdown on the x 4439 middle prisoner (302, deferred),
   hits within 6 s of a holder death, the last-phase free tank at T or M
   (r18 builds 298; `298 last flank` 36/36).
3. Last phase: `buffet peak` 31/37, `245 tomb spots` 19, `healer hide` 17,
   `last covers` 13, `swap stacks` 12, `244 unchained last` 8, `tomb pace`
   8, `245 B healers` 7/25, `chilled last` 5; few B tombs. Not root-caused.
4. `131 tail smash` 17 (waived, 276): last-phase casts after a holder
   change.
5. `tank heal` 16, `tomb victim` 15, 25H `backlash` 13, `melee flank` 13,
   `grip hots` 10, `far side` 6.
6. Colds: `cold drift` 13, `cold healers` 10 (25H 4), `cold aura` 8, `cold
   cover` 8, `cold hits` 5.
7. `300 prisoner heals` 41/44 graded (r18 builds 300).
8. Pass every pull: `293 free flank`, `292 free hide` (17 graded),
   `fly-in hots`, `cold button`, `air tombs`, `heal split`, `balcony
   floor`, `rear tombs`, `246 breath buttons`, `last beacons`.

**Fixes in place** (verdicts on 1a2673e0e)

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
  Asphyxiation over 0.40 deaths per air-phase prisoner (0.33; 0.35).
- r15/r16 stage detour, path-checked: works, 25H Frost Bomb 20 deaths in 14
  pulls to 7 in 5.
- r16 ground free tank at F, held off her (293): works, 25H ground Cleave on
  non-tanks with a tank on her 17 to 2, breath 19 to 13; its low threat cost
  nothing at holder deaths. Carrier nodes 24 yd off F: one Backlash on it.
- r16 last-phase free tank hides behind B's tombs only (292): passes 16/16
  graded, few B tombs.
- r17 heal-range Cold run for a healer carrier whose Unchained Magic ends by
  1 s after the landing (`COLD_CARRIER_LEAD_MS` 1000): works, 25H healers in
  reach at 98% of landings (71%), `cold healers` 4 (25); `backlash` 13, at
  the back-out line.
- r18 the last phase's free tank at F between swaps (298): to judge.
- r18 air tomb floor 10% (10-man 15%), wear line 15 over it; DPS personal
  burst only on air tombs above it (299): to judge. Back-outs: floor up
  toward 20% (25%) on over 2 held air tombs broken before the 3rd blast in a
  window (0); margin up toward 25 if DoTs overshoot.
- r18 an asphyxiating prisoner in sight heals first (300): to judge.

**Ideas rejected**

- Her facing south with the raid east: an escape and spot B off the floor at
  H, and a holder south of her can't drag her north.
- Holding her on the balcony itself (x 4450): S lands on its edge.
- Re-dragging her south in the last phase: the holder would walk round her,
  sweeping breath and tail over the raid.
- A `sg.tombhp` probe: snapshots already carry every tomb's health (RaidObs
  records no damage to tombs).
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
- Burst cooldowns on held air tombs already at the wear line (r18): they
  overshoot the floor; burst goes to unheld or still-high air tombs.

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
with auto attack off (293); the last phase's free tank waits at F between
swaps and walks to T for each (298); air tombs worn below 20% (lane may
tune), DoTs and area damage closer to the floor than 25 points above it
(lane may tune), DPS personal burst saved for air tombs (299); asphyxiating
prisoners healed where healers reach them (300); Ice Tomb health left as the
server has it (301); ranged breaking the x 4439 middle tomb first after
touchdown deferred (302). Done call: not done; baseline f6aff54e5, 0 clean
of 60 on 1a2673e0e.

**Open questions:** round 18's: raid healers hide inside the ice block to
heal its asphyxiating prisoner (recommended: yes, see Round 18).

## Round 18 (build 1a2673e0e, first window)

**Read:** the 25N job 1 and 25H job 2 window reports; `--guide` (r18
reader) and `--air` on all 60 pulls; Asphyxiation deaths per air-phase
prisoner; Frost Bomb hits on players inside a block; healer-bot casts on
asphyxiating prisoners against the healer's range; tomb snapshot health as
the hold ends; the last phase's free-tank stands and casts.

**Deaths a pull** (25N; 25H): Frost Aura 9.2; 10.1, her melee 7.0; 8.2,
Asphyxiation 4.6; 5.9, Frost Breath 4.2; 2.7, Cleave 3.8; 3.1, Chilled 1.2;
0.7, Backlash 0.6; 0.4, Frost Bomb 0; 0.1.

**Verdict on r17.** Works in A, B and C: 25H `cold healers` fails 4 pulls
(25), healers in reach at 241 of 246 Cold landings (98%; 71%); 25N 6. 25H
`backlash` 13, at the back-out line (over 13), and the one 25H Cold hit
(`escape 3`) was not on a heal-range run: kept. The r15 blast hold holds:
0.33 25H deaths per air-phase prisoner over 535 (0.35), 25N 0.27 over 499.
`293 free flank` passes 60/60.

**Built 298** (the user's). `OnFlank` (`SindragosaState.cpp`) restrains the
last phase's free tank as on the ground: at F, no target, braked, auto
attack off, unless it is the elected swapper and its taunt has not missed.
Unchained raid spots keep off F in the last phase too. Baseline: `298 last
flank` fails all 36 graded pulls, 0 s at F, 16-68 s at T or M, with casts on
her. Risk: its F-to-B buffet hide walk passes about 2 yd from her centre.

**Built 299** (the user's; numbers lane-tuned). Air tomb floor 10% at 25,
15% at 10 (`AIR_TOMB_FLOOR_PCT_25`, `_10`), wear line 15 points over it
(`AIR_TOMB_WEAR_MARGIN_PCT`), so DoTs and area damage stop at 25% (30%); the
last phase keeps 20% (40%) and 25. On 1a2673e0e no held air tomb broke
before the 3rd blast: 1,034 tombs, lowest 13%, median 38% as the hold ended;
`299 air wear` 0-10 worn and 4-27 high a pull. DPS bots fire personal burst
(offensive potion included) only on an air tomb unheld or above its wear
line (`IsSgBurstTomb`), never elsewhere before the last phase; the Ice Tomb
joins the shared `AllowPersonalBurstOnAdds`. `299 cooldowns` fails 60/60
(none on air tombs). Back-outs: floor back toward 20% (25%) on over 2 held
air tombs broken before the 3rd blast in a window (0 now); margin back toward
25 if tombs held at the wear line drop under the floor before the 3rd blast.
No 10-man traces: its 15% is untested. Review: no Army of the Dead, Summon
Gargoyle, Mirror Image, Force of Nature or Fire Elemental Totem while a bot
targets a held tomb (`IsSgOnHeldTomb`), since the hold can't stop what they
summon at the floor.

**Built 300** (the user's), checked first. Asphyxiation strips 69700, but
the ice block (GO 201722) blocks sight: healer-bot casts on asphyxiating
prisoners came from 0.3-2.3 yd (24) and one from 3.3; prisoners whose
nearest healer stood 0-2 yd off were healed in 14 of 97, 2-4 yd 0 of 338.
`GetSgHealTarget` (`SindragosaHeals.cpp`) now ranks a prisoner without 69700
first, like a beacon, still checking sight and range. `300 prisoner heals`
fails 41 of 44 graded (mostly 0-2 of 1-9 in reach healed).

**Question for the user.** Healers hide from bombs 3.5 yd behind a tomb,
outside its block, so 300 reaches few prisoners. Options: (a) a raid healer
bot (`sg.healer` 2) hides inside the block, about 1.5 yd from the tomb
centre, once that tomb's prisoner asphyxiates; (b) every healer does; (c)
leave it. Players inside a block took no Frost Bomb hit on 1a2673e0e (7 bomb
hits in all). Recommended: (a), watching healer bomb deaths.

**Reader.** New `298 last flank`, `299 cooldowns` (replaces `cooldowns
saved`), `299 air wear`, `300 prisoner heals`; tests.

**Code, shared code:** Sindragosa `State`, `Unchained`, `Targets`,
`Multipliers`, `Actions`, `Walks`, `Common`, `Heals`, `Definition`; shared:
the `ICCScripts.cpp` loader calls `AddSC_IccSindragosaBotScripts`, which
registers the Ice Tomb with `AllowPersonalBurstOnAdds`; `BurstCooldowns` and
`BurstWindowStrategy` unchanged.

**Next window should show:** `298 last flank` passing with no rise in
`front hits`; `299 cooldowns` passing; `299 air wear` more tombs worn, at
most 2 broken before the 3rd blast; Asphyxiation deaths per air-phase
prisoner under 0.33 (25H) and 0.27 (25N), at most 0.40; `300 prisoner heals`
passing where graded.

