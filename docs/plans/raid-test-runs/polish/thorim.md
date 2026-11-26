# Thorim polish log (25-man hard mode)

Reader: `tools/botobs/bosses/thorim.py` (`--deaths`, `--phase2`, `--blizzard`, `--chains`, `--shelters`,
`--ringcone`, `--colossus`, `--chainwait`, `--ringwait`, `--chaintiming`, `--spree`, `--stalled`, `--drift`,
`--swings`, `--gauntlet`; `raidtest.py report` runs `--summary` on every counted pull). Rounds 1-34:
`history/thorim.md`.

## State

**Fight model.** The start pack (a mock fight in the arena) dies first; Sif casts Touch of Dominion 62507 20 s after
its last death, and phase 2 must start within ~150 s of that or she casts 62565 (normal mode: Thorim −30% health, no
Sif); hard up to ~151.4 s, normal from ~152 s (`--gauntlet`). Phase 2 starts only on a player's hit on Thorim from
above z 430, allowed once the Rune Giant dies. The arena squad holds the adds; the bot gauntlet squad (12, two
healers) pulls the lever, clears the corridor's two trash packs under the Runic Smash lanes, kills the Runic Colossus
(the leader tanks him ~4.4 yd south of him; Smash 62339, a 3 s cast, 37k in a 10 yd frontal cone), the ramp's Honor
Guards and Acolyte and the Rune Giant (held at (2187.79, −432.78)), walks the balcony and hits him from `BALCONY_5`.
No phase 2 by phase 1 + 5 min wipes the raid to the Lightning Orb. Segment medians (w56) lever to Colossus 63-69 s,
Colossus 20-26, to the Giant 21-23, Giant 25-31, Giant dead to phase 2 21-22; normal-mode pulls lose the time in
the Giant fight (w56 34.5-37.5 s) or before the Colossus (w57 up to 82 s). Phase 2: tanks hold him on the tank spot
(2110.75, −252.65), the waiting tank on the off-tank spot (2107.25, −252.65), a swap on every Unbalancing Strike; he
stands 4.5-4.8 yd off the tank spot; melee on a 3-slot ring (r 8.8, slots at anchor +90/+180/+270°, his melee range
9.08), the two side slots on his front/back boundary; ranged on 6 camp spots with shelter rows from the Lightning
Charge cone (lit orb 4.5-5.3 s ahead); Chain Lightning every 15 s, p50 0.1 s past a whole cycle after the one before,
a third of the events casting nothing; 8 targets at ×1.5 a hop, hop 8 yd (8.9 under Heroism), **players only**. Hard
mode adds Sif: Volley (−50% speed), Frostbolt (−65%), Blizzard (−65% in a zone; its bunny walks a fixed path at
~7 yd/s dropping a 10 s zone every 2 s, its west and north legs ~8.4-8.8 yd from him, so a covered slot's step lands
out of his reach) and Frost Nova: she
teleports every ~26 s, starts a 2.5 s cast 2.5 s later, and roots everyone within 15 yd for 6 s (all four Magic;
~89% of roots end early, mostly by dispels). Sif is unselectable. **His swing is 1.5 s and parry-hastened** (no
`NO_PARRY_HASTEN`): 40-43% of the gaps between his landed swings on one tank run under 1.2 s; with 3+ melee within
9.6 yd in his front half they average 1.80 s, with none 2.0-2.1 s, faster within the pull in 34 of 44 (1-2 melee
slowest, 2.4 s; w56+w57, `--swings`); the waiting tank stands in his front half and attacks for nearly every gap.
Killing Spree puts a rogue 3.3 yd behind him for 2.5 s.

**Rosters.** From window 34 every pool carries all eleven professions at 450 with their perks and enchants: compare
only windows from 35 on. Pools B and C send a bear as corridor tank, A a DK. Four healers at 25 (user).

**What kills raids.** Hard mode at ilvl 226 is a race: the raid takes him ~0.49 %/s to the first tank death, so a kill
needs ~+190-230 s, and the tanks fall first: first tank death p50 w57 +138 s (A 163, B 128, C 137; w56 156) in 22 of
24 hard pulls. Up to +100 s the tanks take p50 6.9k/s (w56 6.4): Thorim melee 3.3 (3.0), Blizzard 1.6, Unbalancing
0.8, Volley 0.6; healer mana at +120 s p50 A 48%, B 34%, C 47%. After the first tank death Thorim's melee kills the
raid. Deaths before the first tank death, w57 hard pulls: Chain Lightning 21, Lightning Charge 20 (camp 20, 12 of
them rooted by Frost Nova), Volley 7, Frostbolt 3, others 3 (54 in 24 pulls; w56 50 in 25). Normal mode: kills with 0
deaths.

**Compositions** (w57, build 42db19dba with R34; one pull per pool). Hard mode in 24, normal mode in 6 (A uld25; B
uld11, uld17; C uld6, uld18, uld24), all normal kills with 0 deaths. Hard-mode clean kills: A 2 (uld13 5, uld22 0), B 0,
C 2 (uld21 4, uld27 2): 4 of 24 (w56 10 of 25, w55 3 of 22). Other hard kills A uld4 7, uld10 7, uld28 6; 17 wipes at
1.4-35.9%, all 8 of B's hard pulls.

**Open failures, ranked** (w57, before the first tank death unless noted):
1. The race: tank attrition (Thorim melee, parry-hastened by the side slots and the waiting tank; Q1) and healer mana;
   B's tanks fall first (+128 s). Four healers stay (user).
2. Chain Lightning 21: by slot to slot, camp to slot, tank to slot and the seed's group; slot-to-slot deaths over
   phase 2 11 (w56 11).
3. Lightning Charge 20, all camp walkers: 12 rooted by Frost Nova at the lit (roots ~+2.2 s, dispels +2.7-4.7 s;
   Q2), the rest slowed (Volley, Frostbolt, Blizzard) on 17-27 yd rows.
4. Late gauntlet: 6 of 30 normal mode (A 1, B 2, C 3), Giant fights 28.5-38.8 s.
5. Volley 7, Frostbolt 3, Blizzard 1, Frost Nova 1.
6. Phase 1: uld16's two melee to an Iron Honor Guard and a Cleave.
7. Blizzard on the tanks (~23% of their intake; the user keeps the waiting tank there); self-res into hazards (shared
   res code).

**Fixes in place** (round: fix — verdict):
- R1: the DPS picker opens nothing before Thorim is in combat — held.
- R2: arena anchors only once Thorim is in combat (user) — held.
- R3: lever used from touching distance; bot leader walks to the Rune Giant — held (gated in R5).
- R4: a corridor bot past `BALCONY_5` may hit Thorim (`ThorimBalconyHitAllowed`) — held.
- R5: Giant walk only once the first Colossus doors open — held.
- R6: `RingBodyBridgesChain` breaks the deadband for a chain bridge — held.
- R7: gauntlet non-healers don't trail the leader while fighting — held.
- R8: off-tank spot (2107.25, −252.65) (user); only the tank he hits takes the tank spot — held.
- R9: corridor packs one at a time — held.
- R10: lever wait (user), Colossus pulled from the stop (user), Colossus cache scanned near his spawn — held.
- R11: Rune Giant hold (user), balcony walk from the ramp box, holder arrival 1 yd exact — held.
- R12: hold walk lowers the Giant-walk booking; Colossus stop at 29 yd — held.
- R13: ring anchor at the tank spots' midpoint plus `RelatchRingAnchor`; lane followers take the leader's waypoint —
  held.
- R14: lane waypoints near y −360 (user), squad gathered within 20 yd before the Colossus pull — held.
- R15: cannot-reach step for a floor bot Thorim can't reach — held.
- R16: corridor flee hold, Revive Pet hold on Sif's clock — held.
- R17: covered ring melee step out of Blizzard, `avoid aoe` held off ring melee (user) — held.
- R18: the swap fires only within 8 yd of the tank spot — held.
- R19: class taunts from past 8 yd held while he's on a non-tank or nobody, anchor exempt — held.
- R20: the anchor with its taunt cooling gets no spot while he's loose — held.
- R21: the Blizzard step's lead passes stay out of the jump of the camp and the other slots — held.
- R22: the step's first round stays 11 yd off the bunny's remaining walk — held.
- R23: a camp bot short of time for its row takes a cone step 45° off the cone; channels break in the lit cone —
  held.
- R24: a ring walk that would cross the lit cone holds; a stepped ring bot in the lit cone with no zone-clear point
  steps past 45° anyway — held.
- R25: gauntlet healers trail to 15 yd short of the leader (`ThorimGauntletTrailSpot`) — held.
- R26: a camp walk for orb 1 or 2 past another slot's body waits for Chain Lightning (user) — held; its cap R33.
- R27: the bunny's next 8 yd of path counts as Blizzard for the ring — held.
- R28: a stepped ring bot clear of the hazards re-steps while another slot is in its jump — held.
- R29: a ring walk or step under the lit orb ending in another group's jump waits for the chain (user) — held; its
  cap R33.
- R30: `killing spree` held for ring bots outside 5.5-9.0 s after the lit stamp — held; a shelter row inside the
  live cone takes the cone step — held (R32).
- R31: phase 2 walks re-issue once stalled 500 ms; a tank bound for the off-tank spot holds its charges — held.
- R32: a ring Blizzard step never walks across the lit cone; a failed camp cone step is searched again each scan —
  held.
- R33: the chain wait (R26 camp, R29 ring) with no cast bar ends at the predicted cast + 0.5 s — partly held.
- R34: `reach melee` held for ring melee, out-of-reach ring bots walked to their slot point — no effect on its
  target, more melee in his front half; backed out in R35 (pending).

**Tried and rejected:**
- Balcony runner: the user ruled it out (phase 2 with the squad deep in the corridor).
- The waiting tank stepping out of Blizzard: user no (R18); R19 found no step point out of hop range for a whole sweep.
- A whole-ring rotation off the cone: built and deleted (two whole-ring turns per orb cycle; boss doc).
- The solver trading bearings for Blizzard: removed in R17 (swung slots onto each other).
- A bearing threshold for the ring re-latch: left 16-29% (R13).
- Moving the tank anchor east: breaks 11 of 18 camp points (boss doc).
- A 10-20 yd lookahead of the bunny's walk instead of all of it (R22).
- A body-clearance first pass for the camp cone step: saved 4 of 16 dying walkers against 6 (R23).
- The chain wait without a reach guard or with a fixed 1.5 s cap (R26 replay).
- The ring step kept on its own side of the bunny's path; a 10 yd ring lookahead (R27 replays).
- Backing R27 out after w46's 0/6 (R28): its target held.
- The ring chain wait also from a spot already in another group's jump (R29 replay).
- Kicking Sif's Frostbolt: she is `UNIT_FLAG_NOT_SELECTABLE` (R34).
- A Blizzard step inside his melee reach: no such point clears the zones and the other slots (R34 geometry).
- Holding `reach melee` for the ring (R34): drift past 20° 12.2% → 13.2%, slot-to-slot chain deaths 11 → 11, swing
  gaps with 3+ front-half melee 48% → 57% (R35).

**User answers in force:**
- 2026-11-22: hold the arena group at the drop until Thorim is in combat; off-tank spot (2107.25, −252.65), only the
  waiting tank stands there.
- 2026-11-23: no balcony runner, make the gauntlet clear faster; the gauntlet tank waits at the lever and pulls the
  Colossus from his 30 yd stop; the Giant is walked down to ~15 yd of the add fight; one more lane waypoint near
  y −360.
- 2026-11-24: covered ring melee step out of Blizzard and walk back, `avoid aoe` off ring melee; the waiting tank
  does not step out of Blizzard.
- 2026-11-24: keep polishing Thorim on the 226 rosters with no end condition; the stop rules stay waived for him, as
  for Algalon, and he is not closed on mechanics.
- Bot tanks spend defensives from their class triggers only.
- 2026-11-25: camp walks for orb 1 or 2 past another slot's body wait for the chain (R26); ring walks and steps under
  the lit orb ending in another group's jump wait for the cast (R29; R33 moves the cap to the predicted cast).
- 2026-11-26 (answered twice): no fifth healer; keep 4 healers and keep polishing. Don't ask about a fifth healer
  again unless something new changes the picture.

**Open questions:** Q1 (R35) side slots behind his front half; Q2 (R35) Frost Nova step-out. Both in round 35.

## Round 35 (window 57: build 42db19dba with R34; window 56: build 6d49b57ea with R33)

**Data:** `window57-thorim.md` and `window56-thorim.md` (session scratchpad `window57/window57/`, `window56/window56/`);
w57's 30 traces (`603_61`-`603_98`, epochs 1795717942-1795718670) and w56's 30; `thorim.py --summary/--drift/
--gauntlet/--chains/--chaintiming/--shelters/--ringcone` and the new `--swings` on all 60; scratch scripts in the
session scratchpad `thorim_r35/`.

**Per pull** (hard mode unless noted; deaths before the first tank death, then the first tank death):
A: uld1 wipe 24.4% (LC 3, Volley 2; +111 s), uld4 kill 7 (LC 2, Blizzard; +121), uld7 wipe 3.7% (LC 6, Volley 2, CL;
+187), uld10 kill 7 (Frostbolt 2, Volley; +167), uld13 **kill 5** (none; +107), uld16 wipe 24.2% (LC; +139; phase 1
Honor Guard, Cleave), uld19 wipe 3.5% (LC 3, CL 2, Frostbolt; +188), uld22 **kill 0**, uld25 normal kill 0, uld28 kill
6 (CL; +163). B: uld2 wipe 12.4% (CL 4, Volley, LC; +164), uld5 wipe 26.9% (none; +123), uld8 wipe 35.9% (CL 2, Frost
Nova, melee; +119), uld11 normal kill 0, uld14 wipe 22.9% (none; +107), uld17 normal kill 0, uld20 wipe 20.8% (CL 2;
+131), uld23 wipe 13.9% (CL 2, LC; +147), uld26 wipe 15.7% (CL; +125), uld29 wipe 6.2% (none; +143). C: uld3 wipe 21.7%
(CL 3; +72), uld6 normal kill 0, uld9 wipe 21.6% (CL, LC; +137), uld12 wipe 2.1% (CL; +118), uld15 wipe 7.9% (LC 2, CL,
Volley; +170), uld18 normal kill 0, uld21 **kill 4** (none; +179), uld24 normal kill 0, uld27 **kill 2** (none; none),
uld30 wipe 1.4% (none; +94).

**Stop rules:** waived for Thorim (user, 2026-11-24). Hard-mode clean kills A 2, B 0, C 2 (traces' hard-mode latch;
the report's raw 3/2/5 counts six normal kills). Not polished.

**R34 verdict: no effect on its target; backed out.** Over 24 hard pulls (w56 25): `reach melee` walks 0 (1091), but
ring time past 20° off the slot 13.2% (12.2%; A 13.0, B 12.6, C 14.0), past 9 yd 5.8% (5.3%); Chain Lightning before
the first tank death 21 (23; A 4, B 11, C 6 against 16, 2, 5); slot-to-slot chain deaths over phase 2 11 (11). Thorim
%/s to min(first tank death, +100 s) p50 0.487 (0.491). Against it: ring moves per bot-minute ~4.6 (3.6), and the
gaps between his swings on a tank with 3+ melee in his front half 57% of all (48%), landed swings on the tanks
0.46/s (0.44), his melee on the tanks 3.3k/s (3.0), first tank death p50 +138 s (+156), hard clean 4 of 24 (10 of 25).
Not called a regression on one build (w55 was 3 of 22), but it bought nothing and the walk to the boundary slot
points plausibly feeds the parry haste below.

**Failure picked: the race, Thorim's melee on the tanks.** Root cause (new): his swing is parry-hastened.
- `creature_template` 32865/33147: `BaseAttackTime` 1500, one weapon (`creature_equip_template` 45900 only),
  `flags_extra` 524289 | 0x80000000, no `NO_PARRY_HASTEN` (0x8); `Unit.cpp:2044-2075` cuts a parried creature's
  timer by 40% of its swing (to 20% when under 60%). Gaps under 1.2 s are therefore parries: 34.7-47.1% of the gaps on
  one tank (w56 n 1371, w57 n 1248).
- By melee within 9.6 yd in his front half over the gap: w56 0 / 1-2 / 3+ mean 2.11 / 2.42 / 1.80 s (under 1.2 s
  34.7 / 33.1 / 47.1%), w57 2.00 / 2.37 / 1.82 s (40.7 / 30.2 / 46.2%). uld30 w57 (tank dead +94 s): 3+ in 71% of
  gaps, mean 1.40 s against 2.82 with none; three swings in 1 s killed the holder (4:35.6-4:36.6).
- Front-half melee sit at 70-90° off his facing (80% of them in w57, 68% in w56): the side slots at anchor ±90°
  (`ThorimRing.cpp:51-54`, `SlotBearing`) are on the boundary by construction (boss doc kept 90° for chain margin).
- The waiting tank stands in his front half within 9.6 yd for ~100% of gaps and attacks (w57 first 8 traces: maul
  193, mangle 86, devastate 42 ... as often as the holder), so the 0-front bucket still runs 35-41% under 1.2 s.
- **Classification: plan change** (slot positions, the waiting tank's job): Q1.

**Fix** (Thorim files only): R34 backed out (`ThorimRing.cpp/.h`, `ThorimDefinition.cpp` match be3165c75). Reader
`--swings` (tested), boss doc: the reach paragraph, the parry-haste measurement, Frost Nova's real timing (5.1 s from
teleport to root, so escapable), the reader entry.

**Next window should show** (hard pulls; `--drift`, `--swings`):
- `reach melee` walks back to ~1000; drift past 20° about 12-13%.
- gaps with 3+ front-half melee back near 48%, landed swings on the tanks ~0.44/s, first tank death p50 ≥ +150 s.
- Chain Lightning before the first tank death not above 23. If the race does not recover, w57's drop was noise.

**Seen, not picked:** Frost Nova roots at the lit (Q2): she lands 5.1 s before the root (2.5 s wait + 2.5 s cast,
`ct` 2500), not 2.5 s as the boss doc had it; w57 12 of 20 camp Lightning Charge deaths before the first tank death
were rooted (w56 6 of 19), roots mostly +2.1-2.5 s after the lit, dispels at +2.7-4.7 s too late for a 17-27 yd row.
Healers dispel Sif's Magic slows ~0.34 casts/s. The late gauntlet (6 normal). B's race (8 of 8 hard wipes).

**Questions:**
- **Q1. Pull the ring's side slots behind his front half?** His swing is parry-hastened, and with 3+ melee in his
  front half it comes every 1.80 s against 2.0-2.1 s with none (~15% more of his melee, about half the tanks'
  intake, the race that kills every wipe). The side slots sit at anchor ±90°, exactly on the boundary. Moving them to
  ±105° keeps them behind with the facing jitter seen (front-half melee are 70-90° off), at the cost of the
  side-to-back gap: 10.7 yd instead of 12.4 against Chain Lightning's 8.5 yd reach. A second lever: the waiting tank
  stops meleeing from the off-tank spot (it takes him with the taunt anyway). Recommended: ±105° now, the waiting
  tank later if `--swings` still shows the 0-front gaps under 1.2 s near 40%.
- **Q2. Step ranged out of Sif's Frost Nova?** She teleports, then roots everyone within 15 yd 5.1 s later for 6 s.
  A rooted camp bot cannot leave a lit cone: 12 of 20 camp Lightning Charge deaths before the first tank death in
  w57. The 16 yd back-off was rejected for damage only (2-4% of incoming). Recommended: yes, camp and healers within
  16 yd of her landing spot walk to 16+ yd during the 5 s (ring melee and tanks stay).

**Shared code touched:** none (Thorim files, the Thorim reader and its test, the boss doc).
