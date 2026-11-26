# Thorim polish log (25-man hard mode)

Reader: `tools/botobs/bosses/thorim.py` (`--deaths`, `--phase2`, `--blizzard`, `--chains`, `--shelters`,
`--ringcone`, `--colossus`, `--chainwait`, `--ringwait`, `--chaintiming`, `--spree`, `--stalled`; `raidtest.py
report` runs `--summary` on every counted pull). Rounds 1-32: `history/thorim.md`.

## State

**Fight model.** The start pack (a mock fight in the arena) dies first; Sif casts 62507 20 s after its last death, and
phase 2 must start within 150 s of that or she casts 62565 (normal mode: Thorim −30% health, no Sif). Phase 2 starts
only on a player's hit on Thorim from above z 430, allowed once the Rune Giant dies. The arena squad holds the adds; the
bot gauntlet squad (12, two healers) pulls the lever, clears the corridor's two trash packs under the Runic Smash lanes,
kills the Runic Colossus (the leader tanks him ~4.4 yd south of him; Smash 62339, a 3 s cast at his target every
15-22 s, 37k in a 10 yd frontal cone), the ramp's Honor Guards and Acolyte and the Rune Giant (held at
(2187.79, −432.78)), walks the balcony and hits him from `BALCONY_5`; the corridor tank jumps down at +5-12 s and
walks ~40 yd to the off-tank spot. No phase 2 by phase 1 + 5 min wipes the raid to the Lightning Orb. Lever to phase 2
runs 144-170 s in hard-mode pulls against the ~170 s deadline (w55; normal 172-191 s); segment medians: Colossus 22.7 s,
Giant 30.7 s, Giant dead to phase 2 21.6 s; what decides it is Runic Barrier on the Colossus, the corridor under the
smash, lane flips, and Colossus or Giant fights running 29-61 s. Phase 2: tanks hold him on the tank spot
(2110.75, −252.65), the waiting tank on the off-tank spot (2107.25, −252.65), a swap on every Unbalancing Strike; he
stands 4.5-4.8 yd off the tank spot, east (x ~2115.5) or, at 17% of cones, west by the off-tank spot (x ~2107); melee on
a 3-slot ring (r 8.8, slots ≥60° apart), ranged on 6 camp spots with shelter rows from the Lightning Charge cone (lit
orb 4.5-5.3 s ahead; on the west seat orb 2's rows for slots 0 and 2 and orb 1's for slot 4 lie 29-37° off the live
axis, inside the 37.5° cone); Chain Lightning every 15 s, each cast p50 0.07 s (p90 0.22) past a whole cycle after the
one before while the orb's cycle runs 15.0 s, so it drifts later through the fight: cast start after the lit stamp
p50 0.85, p90 2.0, max 3.1 s in w55 (w53b p90 1.1, max 1.5), a 0.5-0.6 s bar, a third of the events casting nothing
(pet seeds); 8 targets at ×1.5 a hop, hop 8 yd (8.9 when both carry Heroism/Bloodlust), **players only**; hard mode
adds Sif's Frostbolt Volley (−50% speed), Frostbolt (−65%), Blizzard (−65% in a zone) and Frost Nova (root).
Blizzard's bunny walks the core's fixed path once at ~7 yd/s, dropping a 10 s zone every 2 s; two ring slot points sit
~5 yd off its west and north legs. Killing Spree puts a rogue 3.3 yd behind him for 2.5 s.

**Rosters.** From window 34 every pool carries all eleven professions at 450 with their perks and enchants: compare
only windows from 35 on. Pools B and C send a bear as corridor tank, A a DK. Four healers at 25.

**What kills raids.** Hard mode at ilvl 226 is a race: the raid takes him 0.38-0.52 %/s, so a kill needs ~+190-230 s,
and the tanks fall first: first tank death p50 +153 s (98-203) over w55's 22 hard-mode pulls (w53b +160 s), the kills
at +124-203 s or none. Up to it the tanks take 6.1-10.1k/s (melee ~55%, Blizzard ~20%, Unbalancing Strike ~11%,
Volley ~8%) against 5.6-9.8k/s healed and 0.9-1.9k/s absorbed, and the four healers' mean mana runs 65% at phase 2's
start, 55% at +60 s, 38% at +120 s, 8% at +180 s (p50s); healers put ~60% of their effective healing on non-tanks.
After the first tank death Thorim's melee kills the raid. Deaths before the first tank death, w55: Chain Lightning 28
(w53b 9), Lightning Charge 24, Volley 9, Blizzard, Frost Nova, Frostbolt 1 each. Normal mode: kills with 0-4 deaths.

**Compositions** (w55, build 2676bc65a with R32, the first after the boss folder refactor; one pull per pool). Hard mode
in 22, normal mode in 8 (A uld10, uld19; B uld17; C uld3, uld9, uld12, uld27, uld30), all normal kills with 0-4
deaths. Hard-mode clean kills: A 2 (uld16 4, uld22 5), B 1 (uld11 4), C 0; other hard kills uld2 18, uld4 22, uld7 8,
uld25 7, uld28 15; 14 wipes at 4.1-49.1%. The report's done rule (A 4, B 2, C 5) counts normal-mode kills, which the
rule excludes. The refactor changed nothing measurable: `batch.py --verify` 30/30, note rates and gauntlet segments as
in w53b.

**Open failures, ranked** (w55, before the first tank death unless noted):
1. The race: tank attrition and healer mana (above). Question Q1 (a fifth healer), asked again in R33.
2. Chain Lightning 28: 16 in casts that started past the chain wait's 1 s cap (R33); camp-only chains 7 (uld8 3 and
   uld16 2 under orb 2 walks), slot to slot 9, tank to slot 4, the rest in the seed's group.
3. Lightning Charge 24 (camp ~17, ring ~6): rows in the live cone 47, stepped 36, hit 11, dead 5; slowed walkers on
   slot 5's long rows.
4. Volley 9, Blizzard, Frost Nova and Frostbolt 3.
5. Ring bots 20-26 yd out after a Blizzard step standing in the lit cone (w53b uld13, uld21); no probe shows why.
6. Late gauntlet: 8 of 30 pulls normal mode (C 5; uld3, uld9, uld30 after phase 1 deaths).
7. Phase 1 deaths 11 in 30 (Colossus Smash on gauntlet bots 3, uld30 Giant Stomp 3, Honor Guards 4, Champion 1).
8. Blizzard on the tanks (~20% of their intake; the user keeps the waiting tank there); self-res into hazards (shared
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
  live cone takes the cone step — partly held (R32).
- R31: phase 2 walks re-issue once stalled 500 ms; a tank bound for the off-tank spot holds its charges — held.
- R32: a ring Blizzard step never walks across the lit cone; a failed camp cone step is searched again each scan, with
  the full reach when the row lies in the live cone — partly held (w55: rows in the live cone stepped 36 of 47, hit
  11, dead 5, w53b 34 of 50, 17, 11; one Blizzard step across the cone, after the first tank death).
- R33: the chain wait (R26 camp, R29 ring) with no cast bar ends at the predicted cast + 0.5 s (last cast start plus
  whole 15 s cycles; only a prediction within lit + 3 s, capped there), not at lit + 1 s — pending.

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
  the lit orb ending in another group's jump wait for the cast, cap 1 s (R29; R33 moves the cap to the predicted cast).
- 2026-11-26: window 54's Q1 (a fifth healer) dropped as overtaken by the refactor; ask again only if the traces show
  the problem anew (w55 does: R33).

**Open questions:** Q1 of round 33 (a fifth healer for 25-man hard mode).

## Round 33 (window 55b: build 2676bc65a with R32, uld1-uld30)

**Data:** `window55b-thorim.md` (session scratchpad `window55r/window55b/`); its 30
traces (`603_61`-`603_91`, epochs 1795692193-1795693147); `thorim.py --summary/--deaths/--shelters/--ringcone/--stalled/
--chains/--chainwait/--ringwait/--blizzard/--spree` and the new `--chaintiming` on all 30; w53b's 28 traces for
comparison; `batch.py --verify`; session scratchpad `thorim_r33/` (`gaunt.py`, `early.py`, `cltiming.py`,
`cldelay.py`, `predict.py`, `chainpos.py`).

**Refactor check** (first build after `2676bc65a`): `batch.py --boss thorim --since 2676bc65a --verify` 30/30 pass all
18 checks; per-pull note rates within ~30% of w53b except `thorim.petrecall` 15 → 46; gauntlet segment medians
unchanged (Colossus 22.7 / 22.4 s, Giant 30.7 / 30.6 s, Giant dead to phase 2 21.6 / 21.5 s). No regression found.

**Per pull** (hard mode unless noted; before the first tank death, then the first tank death):
A: uld1 wipe 24.3% (CL 1, Volley 1, LC 1; +136 s), uld4 kill 22 (none; +151 s), uld7 kill 8 (LC 2; +156 s), uld10
normal kill 2, uld13 wipe 5.3% (Volley, Blizzard; +141 s), uld16 **kill 4** (CL 3; +203 s), uld19 normal kill 0, uld22
**kill 5** (LC 2, Volley, Frostbolt; +148 s), uld25 kill 7 (Volley 2, LC 2; +189 s), uld28 kill 15 (CL 1; +137 s).
B: uld2 kill 18 (none; +124 s), uld5 wipe 43.1% (LC 1; +98 s), uld8 wipe 18.4% (CL 3 camp, LC 2; +168 s), uld11
**kill 4** (LC 1; +186 s), uld14 wipe 14.3% (CL 2; +160 s), uld17 normal kill 0, uld20 wipe 31.6% (CL, LC; +118 s),
uld23 wipe 4.3% (Champion at +9 s, Volley; +168 s), uld26 wipe 49.1% (pickup swing, LC, Volley; +100 s), uld29
wipe 24.8% (CL, LC, Frost Nova; +138 s). C: uld3 normal kill 2, uld6 wipe 4.1% (LC 1, CL 4; +194 s), uld9 normal
kill 2, uld12 normal kill 0, uld15 wipe 40.0% (CL, LC; +117 s), uld18 wipe 14.7% (CL 6, LC 1; +180 s), uld21 wipe 8.8%
(CL 4, LC 4; +179 s), uld24 wipe 16.9% (Volley 2, LC 3, CL 1; +166 s), uld27 normal kill 0, uld30 normal kill 4.

**Stop rules:** waived for Thorim (user, 2026-11-24). Hard-mode clean kills A 2, B 1, C 0 of 10. Not polished.

**R32 verdict: held in B and C, partly in A.** `--shelters` rows in the live cone: A 26 (stepped 18, hit 8, dead 4:
uld22's two unstepped, uld25's two), B 13 (12, 1, 0), C 8 (6, 2, 1); all 47 (36, 11, 5) against w53b's 50 (34, 17,
11). Camp cone deaths before the first tank death 17 in 22 pulls (w53b 20 in 24). `--ringcone` Blizzard steps across
the lit cone 1 (uld1 +145.6 s, after the first tank death, 1 dead). R31: stalls of 1 s+ 0-5 a pull, cone hits on a
stalled bot 0, charges off the off-tank spot 0.

**Failure picked: Chain Lightning before the first tank death** (28, the top mechanic; w53b 9).
- `--chaintiming` over 22 hard pulls: 182 casts on 277 lit orbs; start after the lit p50 0.85, p90 2.0, max 3.1 s
  (w53b p50 0.72, p90 1.1, max 1.5); 65 started past 1 s, 37 past 1.5 s (w53b 37, 1); 16 of the 28 chain deaths came
  in casts started past 1 s. Each cast starts p50 68 ms, p90 218 ms past a whole 15 s cycle after the one before (w53b
  51 / 125) while the cone cycle is 14.98 s, so the chain drifts later through the fight.
- The waits for the chain end at lit + 1 s when no bar has started (`ThorimChainWaitDue`, `ThorimLightning.cpp:82` on
  Custom), so walkers set off before late casts. `--chainwait`: 234 camp waits, 112 released by the cap, 6 hit walking,
  chains with 4+ camp hits 3, camp chain deaths under orbs 1-2 before the first tank death 7 (w53b 120 by the cap, 0,
  0, 0). `--ringwait`: 333 ring waits, 187 by the cap, 20 hit walking.
- uld8 +115.5 s, orb 2: slot 1's three waiters released at +116.5 walked toward (2118.4, −285.3); the cast started at
  +117.1 (1.65 s after the lit) and landed at +117.8 from slot 2's walker through them at (2122.1, −276.3) into
  slot 0's row: 7 camp hits, slot 0's three dead at hops 5-7. uld14 +130.7 s: slot 1's three ring waiters released by
  the cap walked at +131.8 to (2116.1, −263.2), 8.0 yd from slot 2; cast at +132.1 (1.39 s), slot 2's two dead.
- **Classification: bug.** The strategy means those walks to wait for the chain (R26, R29); the 1 s cap was set on
  casts that started by 1.5 s.

**Fix** (Thorim files only, no size, mode or player branch): the tick records the cast start
(`chainLightningStartMs`); `ThorimChainWaitEndMs` (State R33 line) feeds `ThorimChainWaitDue` and
`ThorimChainWaitSetOff`, so both waits and their reach guards follow it. Reader `--chaintiming` (tested); boss doc.
`pb-check` passes.

**Replay** (`predict.py`, w55's 22 hard pulls): 60 of the 65 casts past 1 s would start inside the wait (16 deaths
before the first tank death in them, the most it can save); the wait's end grows on 118 of 277 lit orbs, p50 0.5 s,
p90 1.4 s, 54 of them orbs with no cast. On w53b: 37 of 37 held, ends grown p50 0.2 s.

**Next window should show** (hard-mode pulls):
- `--chainwait` / `--ringwait`: released by the cap well under w55's 112 of 234 / 187 of 333; waiters hit walking
  ~0 (6 / 20); camp chain deaths under orbs 1-2 before the first tank death ≤ 1 (7), chains of 4+ camp hits ≤ 1 (3).
- `--chaintiming`: deaths in casts started past 1 s well under 16; Chain Lightning before the first tank death under
  15 (28).
- No new cone deaths on waiters (w55: camp 5, 2 before the first tank death; ring 2); Thorim %/s not lower.

**Seen, not picked:** ring slot-to-slot chains not from late casts (uld18 +27.1 s: slot 1 re-solved 14° toward slot 0's
bodies resting 4.7 yd off their point; 4 dead); phase 1 deaths 11 (uld30 Giant Stomp 3, Colossus Smash 3); C's five
normal-mode pulls (three after phase 1 deaths); Lightning Charge 24.

**Q1 for the user (asked again; plan change, a roster choice):** should Thorim 25-man hard mode take a fifth healer in
place of an arena DPS (the roster's italic one: A holy priest, B resto druid, C holy paladin; the gauntlet squad
unchanged)? Why: the refactor build shows the same race. Over 22 hard-mode pulls the first tank died at p50 +153 s
(98-203) against the ~+190-230 s a kill needs at 0.38-0.52 %/s; up to it the tanks took 6.1-10.1k/s against
5.6-9.8k/s healed, and the four healers' mean mana ran 65% → 55% → 38% → 8% at +0/60/120/180 s. One healer more is
~25% more healing and mana for ~5% less damage (1 of 19 DPS). Recommended: yes.

**Shared code touched:** none (Thorim files, the Thorim reader and its test, the boss doc).
