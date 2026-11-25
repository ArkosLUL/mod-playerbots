# Thorim polish log (25-man hard mode)

Reader: `tools/botobs/bosses/thorim.py` (`--deaths`, `--phase2`, `--blizzard`, `--chains`, `--shelters`,
`--ringcone`, `--colossus`, `--chainwait`, `--ringwait`, `--spree`, `--stalled`; `raidtest.py report` runs
`--summary` on every counted pull). Rounds 1-31: `history/thorim.md`.

## State

**Fight model.** The start pack (a mock fight in the arena) dies first; Sif casts 62507 20 s after its last death, and
phase 2 must start within 150 s of that or she casts 62565 (normal mode: Thorim −30% health, no Sif). Phase 2 starts
only on a player's hit on Thorim from above z 430, allowed once the Rune Giant dies. The arena squad holds the adds; the
bot gauntlet squad (12, two healers) pulls the lever, clears the corridor's two trash packs under the Runic Smash lanes,
kills the Runic Colossus (the leader tanks him ~4.4 yd south of him; Smash 62339, a 3 s cast at his target every
15-22 s, 37k in a 10 yd frontal cone), the ramp's Honor Guards and Acolyte and the Rune Giant (held at
(2187.79, −432.78)), walks the balcony and hits him from `BALCONY_5`; the corridor tank jumps down at +5-12 s and
walks ~40 yd to the off-tank spot. No phase 2 by phase 1 + 5 min wipes the raid to the Lightning Orb. Lever to phase 2
runs 139-179 s against the ~170 s deadline; what decides it is Runic Barrier on the Colossus (+11-12 s when it lands
early), the corridor under the smash, and lane flips. Phase 2: tanks hold him on the tank spot (2110.75, −252.65), the
waiting tank on the off-tank spot (2107.25, −252.65), a swap on every Unbalancing Strike; he stands 4.5-4.8 yd off the
tank spot, east (x ~2115.5) or, at 17% of cones, west by the off-tank spot (x ~2107); melee on a 3-slot ring (r 8.8,
slots ≥60° apart), ranged on 6 camp spots with shelter rows from the Lightning Charge cone (lit orb 4.6-4.9 s ahead;
the rows were solved with the apex on the tank spot, so on the west seat orb 2's rows for slots 0 and 2 and orb 1's
for slot 4 lie 29-37° off the live axis, inside the 37.5° cone); Chain Lightning every 15 s with a 0.5-0.6 s cast bar,
landing p50 1.05 s after the lit stamp, a third of the events casting nothing; 8 targets at ×1.5 a hop, hop 8 yd (8.9
when both carry Heroism/Bloodlust), **players only**; hard mode adds Sif's Frostbolt Volley (−50% speed), Frostbolt
(−65%), Blizzard (−65% in a zone) and Frost Nova (root). Blizzard's bunny walks the core's fixed path once at ~7 yd/s,
dropping a 10 s zone every 2 s; two ring slot points sit ~5 yd off its west and north legs. Killing Spree puts a rogue
3.3 yd behind him for 2.5 s.

**Rosters.** From window 34 every pool carries all eleven professions at 450 with their perks and enchants: compare
only windows from 35 on. Pools B and C send a bear as corridor tank, A a DK. Four healers at 25.

**What kills raids.** Hard mode at ilvl 226 is a race: the raid takes him 0.38-0.53 %/s, so a kill needs ~+190-230 s,
and the tanks fall first: first tank death p50 +160 s (86-193) over w53b's 24 hard-mode pulls, the kills at +173-192 s
or none. Up to it the tanks take 6.8-9.7k/s (melee ~55%, Blizzard ~20%, Unbalancing Strike ~11%, Volley ~8%) against
6.2-9.3k/s healed and 1.0-1.9k/s absorbed, and the four healers' mean mana runs 68% at phase 2's start, 58% at +60 s,
39% at +120 s, 16% at +180 s (p50s; a disc priest wanding at 0-2% by +160 s in uld13); healers put ~60% of their
effective healing on non-tanks. After the first tank death Thorim's melee kills the raid (355 of 524 deaths in w53b).
Deaths before the first tank death, w53b: Lightning Charge 26 (camp 20, ring 6), Chain Lightning 9, Volley 7,
Blizzard 6, Frost Nova 3, Frostbolt 3. Normal mode: kills with 0-1 deaths.

**Compositions** (w53b, R31's build ed8522b9b, one pull per pool uld1-uld30). Hard mode in 24, normal mode in 6
(phase 2 at 3:20-3:26: uld10, uld19 A; uld2, uld8, uld11 B; uld3 C), all six normal kills with 0-1 deaths. Hard-mode
clean kills: A 2 (uld7 3, uld28 3), B 1 (uld23 5), C 0; other hard kills uld13 19, uld15 7, uld18 8, uld22 11; 17
wipes at 0.1-39.5%. The report's done rule (A 4, B 4, C 1) counts the normal-mode kills, which the rule excludes.

**Open failures, ranked** (w53b, before the first tank death unless noted):
1. The race: tank attrition and healer mana (above). Question Q1 (a fifth healer).
2. Lightning Charge on the camp 20: rows inside the live cone 6 (west seat; 16 of 50 such bots left on the row, 14
   hit, 9 dead over all times; R32), walkers slowed or set off late short of their rows 11 (slot 5's 21.8-25.6 yd
   rows, slot 2 after the chain wait), opening and other 3.
3. Chain Lightning 9: one chain through slot 2's three melee (uld12 +162 s), low-health finishes.
4. Volley 7, Blizzard 6, Frost Nova 3 (uld21 +13.5 s two ranged).
5. Ring bots 20-26 yd out after a Blizzard step standing in the lit cone: uld13 +116 s (17 yd step north, 2 dead),
   uld21 +41 s (stranded 10 s, its walk back covered; 1 dead). No probe shows why no step or walk moved them out.
6. Late gauntlet: 6 of 30 pulls normal mode (lever to phase 2 172.8-178.8 s; hard pulls 138.8-169.1 s).
7. Blizzard on the tanks (~20% of their intake; the user keeps the waiting tank there).
8. Phase 1 deaths 5 in 30 (gauntlet healers: uld4 Stomp, uld16 Cleave); self-res into hazards (shared res code).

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
- R26: a camp walk for orb 1 or 2 past another slot's body waits for Chain Lightning (user) — held.
- R27: the bunny's next 8 yd of path counts as Blizzard for the ring — held.
- R28: a stepped ring bot clear of the hazards re-steps while another slot is in its jump — held.
- R29: a ring walk or step under the lit orb ending in another group's jump waits for the chain (user) — held.
- R30: `killing spree` held for ring bots outside 5.5-9.0 s after the lit stamp — held; a shelter row inside the
  live cone takes the cone step — partly held (w53b: 34 of 50 stepped, 3 hit; the 16 a failed first search left on
  the row 14 hit, 9 dead; R32).
- R31: phase 2 walks re-issue once stalled 500 ms; a tank bound for the off-tank spot holds its charges — held.
- R32: a ring Blizzard step never walks across the lit cone; a failed camp cone step is searched again each scan, with
  the full reach when the row lies in the live cone — pending.

**Tried and rejected:**
- Balcony runner: the user ruled it out (phase 2 with the squad deep in the corridor).
- The waiting tank stepping out of Blizzard: user no (R18); R19 found no step point out of hop range for a whole sweep.
- A whole-ring rotation off the cone: built and deleted (two whole-ring turns per orb cycle; boss doc).
- The solver trading bearings for Blizzard: removed in R17 (swung slots onto each other).
- A bearing threshold for the ring re-latch: left 16-29% (R13).
- Moving the tank anchor east: breaks 11 of 18 camp points (boss doc).
- A 10-20 yd lookahead of the bunny's walk instead of all of it (R22).
- A body-clearance first pass for the camp cone step: saved 4 of 16 dying walkers against 6 (R23).
- The chain wait without a reach guard or with a 1.5 s cap (R26 replay).
- The ring step kept on its own side of the bunny's path; a 10 yd ring lookahead (R27 replays).
- Backing R27 out after w46's 0/6 (R28): its target held.
- The ring chain wait also from a spot already in another group's jump (R29 replay).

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
  the lit orb ending in another group's jump wait for the cast, cap 1 s (R29).

**Open questions:** Q1 of round 32 (a fifth healer for 25-man hard mode).

## Round 32 (window 53b: build ed8522b9b with R31, uld1-uld30)

**Data:** `window53b-thorim.md` (session scratchpad `window53/window53b/`), regenerated with `raidtest.py report`;
`thorim.py --summary/--stalled/--shelters/--ringcone/--blizzard` on all 30 traces; corpus replays over the 94
hard-mode pulls since 11-24 18:00 (session scratchpad `thorim_r32/`).

**Per pull** (hard mode unless noted; before the first tank death, then the first tank death):
A: uld1 wipe 0.5% (Blizzard 2, Frostbolt 2; +188 s), uld4 wipe 28.8% (LC 2 on west-seat rows; +119 s), uld7 **kill 3**
(LC 3: a ring Blizzard step across the cone), uld10 normal kill 0, uld13 kill 19 (Volley 1, LC 2 ring; +193 s), uld16
wipe 0.1% (+161 s), uld19 normal kill 0, uld22 kill 11 (CL 3, LC 2 camp; +190 s), uld25 wipe 2.5% (Frostbolt,
Volley; +172 s), uld28 **kill 3** (LC 2 slowed camp; +187 s). B: uld2 normal kill 0, uld5 wipe 39.5% (+86 s), uld8
normal kill 1, uld11 normal kill 0, uld14 wipe 14.6% (LC 2 slowed slot 5; +123 s), uld17 wipe 8.4% (+139 s), uld20
wipe 21.7% (Volley; +116 s), uld23 **kill 5** (+179 s), uld26 wipe 15.3% (+106 s), uld29 wipe 17.0% (+137 s). C: uld3
normal kill 1, uld6 wipe 20.4% (LC 3 on west-seat rows; +159 s), uld9 wipe 6.1% (LC 1; +135 s), uld12 wipe 4.4%
(Volley, CL 3 in one chain, LC 2; +188 s), uld15 kill 7 (CL 1; +180 s), uld18 kill 8 (Volley, CL, LC; +173 s), uld21
wipe 28.3% (Frost Nova 2, LC 1 ring, CL 1; +115 s), uld24 wipe 1.0% (melee 2 at +25 s; +171 s), uld27 wipe 11.6%
(Frost Nova, LC 2; +120 s), uld30 wipe 9.8% (LC 3, Blizzard; +139 s).

**Stop rules:** waived for Thorim (user, 2026-11-24). Hard-mode clean kills A 2, B 1, C 0 of 10. Not polished.

**R31 verdict: held in A, B and C.** Stalls of 1 s or more 0-5 a pull (w51 3-9), nearly all a ranged bot's first
walk at +1.3-1.9 s or a rogue after Killing Spree; refused repeats 0-16 a pull (w51 12-43); cone hits on a stalled
bot 0, deaths while stalled 1 (uld5); chains through a stalled bot 0; charges from a tank while the other held him 0
in 30 pulls (w51 3 of 5). No opening chain death at +12 s.

**Failure picked: Lightning Charge before the first tank death** (26, the top mechanic; failure 2 and part of 5).
- Rows inside the live cone: `--shelters` (new count) shows 50 camp bots whose row lay within 40° of the live axis
  in 9 pulls; R30's cone step took 34 (3 hit, 2 dead) and left 16 on the row in uld4, uld6, uld12, uld27 (west
  seat; 14 hit, 9 dead), as `ThorimRangedSpot` (`UldEncounter_Thorim.cpp:1073`) latched `stepSought` after one
  search: uld27 +101.4 s, Ulecan searched at +102.1 s from home under a Volley that lifted 70 ms later (reach
  3.5 yd/s × 3.6 s), then walked 25 yd to its row at 35.6° and died there at +105.8 s; uld6 +146.4 s, slot 2's
  45° point lay 22 yd from home against the 20 yd cap (`ThorimCampConeStep`, `:879`), three dead on the rows at
  +151.2 s. Replay (search each 0.5 s, full
  reach for a row in the cone; no navmesh, speed from the bot's slows, the chain wait not modelled) over the 94
  pulls: of 87 unstepped walks to rows in the cone (44 hit, 27 dead) a step reachable before the cast exists for 65,
  26 of the hit and 14 of the dead; w53b 8 of 13 hit, 5 of 8 dead. It overstates: it finds a first-search step for
  47 walks the live code left on the row.
- uld7 +150.2 s: slot 0's three melee in Blizzard 4, 51-54° off orb 2's cone, got a `thorim sif blizzard action` step
  to (2126.25, −249.49), 53° off its far side; the walk passed 5.8 yd in front of him and the cast at +151.2 s killed
  all three. `ThorimRingBlizzardStep` (`:3700`) tested `RingWalkCrossesLitCone` only when the bot stood clear; 5 such
  orders over 94 pulls, 4 dead.
- **Classification: bug** (both): the strategy already means the camp and ring out of the lit cone.

**Fix** (Thorim files only, no size, mode or player branch): `RangedShelter::stepSoughtMs` lets a failed camp cone
step search again each `ULDUAR_THORIM_ENCOUNTER_SCAN_INTERVAL_MS` until it finds a point; `ThorimCampConeStep` takes
`ThorimConeReach` uncapped when the row lies in the live cone. Every `ThorimRingBlizzardStep` pass rejects a point
whose walk `RingWalkCrossesLitCone`. Reader: `--phase2` healers line, `--shelters` rows in the live cone,
`--ringcone` Blizzard steps across the lit cone (tested); boss doc. `pb-check` passes. Review: `--shelters` takes
a walker's row from its slot and orb (`ULDUAR_THORIM_SHELTER_SPOTS`), so a bot stepped on its first search counts
too; it counted only bots first noted heading to the row.

**Next window should show** (hard-mode pulls):
- `--ringcone`: Blizzard steps across the lit cone 0; no ring cone death walking for `thorim sif blizzard action`.
- `--shelters`: rows in the live cone stepped in nearly all (w53b 34 of 50), hits well under 17, deaths ≤ 3
  (w53b 11); camp cone deaths before the first tank death under 20 in 24 pulls; `--chains` camp crossings not up.
- R31 holding; first tank death and %/s not lower.

**Seen, not picked:** ring bots stranded 20-26 yd out in the lit cone (failure 5, needs a probe on the ring step
search); slowed walkers on slot 5's long rows; the gauntlet's late tail (6 normal-mode pulls); Frost Nova deaths at
+13.5 s.

**Q1 for the user (plan change, a roster choice):** should Thorim 25-man hard mode take a fifth healer in place of
an arena DPS (the roster's italic one: A holy priest, B resto druid, C holy paladin; the gauntlet squad unchanged)?
Why: the race is lost on the tanks, and the tanks on healing: healer mana runs 68% → 39% → 16% at +0/+120/+180 s,
the first tank death falls at p50 +160 s against the ~+205 s a kill needs, and up to it the tanks take 6.8-9.7k/s
against 6.2-9.3k/s healed. One healer more is ~25% more healing and mana for ~5% less damage (1 of 19 DPS).
Recommended: yes.

**Shared code touched:** none (Thorim files, the Thorim reader and its test, the boss doc).
