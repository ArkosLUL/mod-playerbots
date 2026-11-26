# Thorim polish log (25-man hard mode)

Reader: `tools/botobs/bosses/thorim.py` (`--deaths`, `--phase2`, `--blizzard`, `--chains`, `--shelters`,
`--ringcone`, `--colossus`, `--chainwait`, `--ringwait`, `--chaintiming`, `--spree`, `--stalled`, `--drift`,
`--gauntlet`; `raidtest.py report` runs `--summary` on every counted pull). Rounds 1-33: `history/thorim.md`.

## State

**Fight model.** The start pack (a mock fight in the arena) dies first; Sif casts Touch of Dominion 62507 20 s after
its last death, and phase 2 must start within ~150 s of that or she casts 62565 (normal mode: Thorim −30% health, no
Sif); w56: hard up to 151.3 s, normal from 152.5 s (`--gauntlet`). Phase 2 starts only on a player's hit on Thorim
from above z 430, allowed once the Rune Giant dies. The arena squad holds the adds; the bot gauntlet squad (12, two
healers) pulls the lever, clears the corridor's two trash packs under the Runic Smash lanes, kills the Runic Colossus
(the leader tanks him ~4.4 yd south of him; Smash 62339, a 3 s cast at his target every 15-22 s, 37k in a 10 yd
frontal cone), the ramp's Honor Guards and Acolyte and the Rune Giant (held at (2187.79, −432.78)), walks the balcony
and hits him from `BALCONY_5`; the corridor tank jumps down at +5-12 s and walks ~40 yd to the off-tank spot. No
phase 2 by phase 1 + 5 min wipes the raid to the Lightning Orb. Gauntlet segment medians A / B / C (w56): lever to
Colossus engaged 62.7 / 64.4 / 68.7 s, Colossus 20.0 / 23.3 / 26.4, to the Giant 20.8 / 22.6 / 23.2, Giant 24.8 /
30.8 / 29.0, Giant dead to phase 2 22.0 / 22.3 / 20.9; Dominion to phase 2 133.3 / 145.6 / 147.4. The Giant fight
decides it: all five normal-mode pulls of w56 ran it 34.5-37.5 s. Phase 2: tanks hold him on the tank spot
(2110.75, −252.65), the waiting tank on the off-tank spot (2107.25, −252.65), a swap on every Unbalancing Strike; he
stands 4.5-4.8 yd off the tank spot, east (x ~2115.5) or, at 17% of cones, west by the off-tank spot (x ~2107); melee
on a 3-slot ring (r 8.8, slots ≥60° apart, his melee range 9.08), ranged on 6 camp spots with shelter rows from the
Lightning Charge cone (lit orb 4.5-5.3 s ahead); Chain Lightning every 15 s, each cast p50 0.1 s past a whole cycle
after the one before, so it drifts later (w56 start after the lit p50 ~0.8, 68 of 198 past 1 s, 18 past 1.5 s), a
third of the events casting nothing (pet seeds); 8 targets at ×1.5 a hop, hop 8 yd (8.9 under Heroism), **players
only**; hard mode adds Sif's Frostbolt Volley (−50% speed), Frostbolt (−65%), Blizzard (−65% in a zone) and Frost
Nova (root). Sif is unselectable: nothing kicks her Frostbolt. Blizzard's bunny walks the core's fixed path once at
~7 yd/s, dropping a 10 s zone every 2 s; its west and north legs pass ~8.4-8.8 yd from him, so a covered slot's step
lands out of his reach (stepped ring bots 210-508 bot-s a pull, 85-98% of it out of reach: no point in reach clears
11 yd off the zones and 8.5 yd off the other slots). Killing Spree puts a rogue 3.3 yd behind him for 2.5 s.

**Rosters.** From window 34 every pool carries all eleven professions at 450 with their perks and enchants: compare
only windows from 35 on. Pools B and C send a bear as corridor tank, A a DK. Four healers at 25 (user).

**What kills raids.** Hard mode at ilvl 226 is a race: the raid takes him 0.40-0.54 %/s (p50 0.47), so a kill needs
~+190-230 s, and the tanks fall first: first tank death p50 +155 s (67-203) in 21 of w56's 25 hard-mode pulls (none in
four, all kills); by composition A ~+174, B +135, C +168. The corridor tank (DK, bear) dies first in 17 of 21; a bear
takes ~6.1-6.7k/s of his melee per share of time held, plate 4.1-4.7k/s. Up to it the tanks take 6.1-10.1k/s (melee
~55%, Blizzard ~20%, Unbalancing Strike ~11%, Volley ~8%) and the healers' mean mana at +120 s runs p50 44% (A), 31%
(B), 52% (C). After the first tank death Thorim's melee kills the raid. Deaths before the first tank death, w56 hard
pulls: Chain Lightning 23, Lightning Charge 20 (camp walkers 18, ring 2), Volley 4, Frostbolt 2, Blizzard 1 (50 in
25 pulls; w55 64 in 22). Normal mode: kills with 0-1 deaths.

**Compositions** (w56, build 6d49b57ea with R33; one pull per pool). Hard mode in 25, normal mode in 5 (B uld11,
uld26; C uld9, uld12, uld15), all normal kills. Hard-mode clean kills: A 6 (uld1 4, uld7 3, uld16 1, uld19 5, uld25 3,
uld28 4), B 1 (uld20 5), C 3 (uld3 4, uld27 5, uld30 3): 10 of 25 (w55 3 of 22). Other hard kills uld4 6, uld22 11,
uld6 17; 12 wipes at 0.6-27.4%, B 7 of its 8 hard pulls.

**Open failures, ranked** (w56, before the first tank death unless noted):
1. The race: tank attrition and healer mana (above); B's tanks fall first (+135 s). Four healers stay (user).
2. Chain Lightning 23: in the seed's group 8 (a stacked slot or camp spot), slot to slot 6, tank to slot 2, camp and
   ring 7; 11 through a Blizzard-stepped slot; 11 in casts started past 1 s. R34 takes the reach-melee share.
3. Lightning Charge 20: camp walkers 18, nearly all slowed (Volley, Frostbolt, Frost Nova) on 17-26 yd rows; a camp
   spot deep in the cone needs ~17 yd to its edge, past a slowed bot's ~10 yd. Camp chain waiters dead by the cone 9
   (5 before the first tank death; w55 5, 2) since R33's longer waits.
4. Late gauntlet: 5 of 30 normal mode, all B or C (bear corridor tank), Giant fights 34.5-37.5 s.
5. Volley 4, Frostbolt 2, Blizzard 1.
6. Phase 1: Runic Smash 5 (A's balance druid 3, hunter, C warrior), all mid-dodge with Iron Ring Guards on them.
7. Blizzard on the tanks (~20% of their intake; the user keeps the waiting tank there); self-res into hazards (shared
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
  held (w56 rows in the live cone 21, stepped 18, hit 4, dead 3; w55 47, 36, 11, 5).
- R33: the chain wait (R26 camp, R29 ring) with no cast bar ends at the predicted cast + 0.5 s — partly held (w56:
  waiters hit walking camp 0, ring 5, w55 6, 20; deaths in casts past 1 s 11, w55 16; but camp waiters dead by the
  cone 5 before the first tank death, w55 2).
- R34: `reach melee` held for ring melee on Thorim; the ring walks a bot out of his melee range to its slot point —
  pending.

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
- 2026-11-26 (answered twice): no fifth healer; keep 4 healers and keep polishing. Don't ask Q1 again unless
  something new changes the picture.

**Open questions:** none.

## Round 34 (window 56: build 6d49b57ea with R33, uld1-uld30)

**Data:** `window56-thorim.md` (session scratchpad `window56/window56/`); its 30 traces (`603_62`-`603_120`, epochs
1795707051-1795707748); `thorim.py --summary/--chaintiming/--chainwait/--ringwait/--chains/--shelters/--ringcone/
--blizzard/--stalled/--spree` on all 30, and the new `--drift`, `--gauntlet` and `--deaths` line; session scratchpad
`thorim_r34/` (`early.py`, `tanks.py`, `tankbreak.py`, `manacd.py`, `waiters.py`, `drift.py`, `reachmoves.py`,
`crossmovers.py`, `reachcone.py`, `gaunt2.py`, `at.py`).

**Per pull** (hard mode unless noted; deaths before the first tank death, then the first tank death):
A: uld1 **kill 4** (CL 1; +187 s), uld4 kill 6 (CL 2, LC 2; +200), uld7 **kill 3** (CL 1, LC 1; none), uld10 wipe
19.4% (CL 2, Volley 2, LC 1; +67), uld13 wipe 9.9% (CL 3, LC 2; +173), uld16 **kill 1** (none; none), uld19 **kill 5**
(CL 3, LC 1; none), uld22 kill 11 (CL 2, LC 1, Frostbolt; +176), uld25 **kill 3** (CL 2, Volley; none), uld28 **kill
4** (none; +121). B: uld2 wipe 18.0% (none; +147), uld5 wipe 15.6% (LC 1; +129), uld8 wipe 23.9% (CL, LC; +121),
uld11 normal kill 0, uld14 wipe 11.4% (none; +133), uld17 wipe 9.5% (CL 1; +156), uld20 **kill 5** (none; +137),
uld23 wipe 13.8% (LC 2, Frostbolt; +155), uld26 normal kill 0, uld29 wipe 27.4% (LC 1; +107). C: uld3 **kill 4** (LC,
Volley; +203), uld6 kill 17 (LC 1; +156), uld9 normal kill 0, uld12 normal kill 0, uld15 normal kill 1, uld18 wipe
22.2% (LC 4, CL 2, Blizzard; +123), uld21 wipe 0.6% (LC 1; +181), uld24 wipe 2.0% (CL 1; +148), uld27 **kill 5** (CL
2; +168), uld30 **kill 3** (none; +174). Phase 1: Runic Smash 5 (uld1, uld3, uld7, uld16, uld19).

**Stop rules:** waived for Thorim (user, 2026-11-24). Hard-mode clean kills A 6, B 1, C 3 of 10 (counted from the
traces' hard-mode latch). Not polished.

**R33 verdict: partly held (deaths in casts past 1 s A 9, B 0, C 2).** Over 25 hard pulls (w55 22): camp
waits 304, released by the cap 143 (w55 112 of 234); waiters hit walking camp 0, ring 5 (6, 20); camp chain deaths
before the first tank death 4 (7); casts past 1 s 68 of 198, past 1.5 s 18 (65 of 182, 37); deaths in casts past
1 s 11 (A 9, C 2; w55 16); Chain Lightning before the first tank death 23, 0.92 a pull (A 16, B 2, C 5; w55 28,
1.27). Cost: camp waiters dead by the cone 9, 5 before the first tank death (w55 5, 2), about half under orbs that
cast nothing.

**Failure picked: Chain Lightning before the first tank death** (23, the top mechanic). By cause: in the seed's group
8, slot to slot 6, tank to slot 2, camp and ring 7. `crossmovers.py`: in two lethal crossings a body stood where
`reach melee` had walked it off its slot.
- `ReachTargetAction::isUseful` wants `IsWithinCombatRange(target, 0.75)`, 0.75 + 1.5 + his 6.25 = 8.5 yd, inside the
  8.8 ring (`ThorimCommon.h:120`), and the `thorim movement guard` passes `Family::Reach`
  (`ThorimDefinition.cpp:168`), so it walks ring bots straight at him from wherever they stand. Ring bots' reach
  walks over 25 hard pulls: 1091, 280 ending past 20° off the slot's solved bearing; 172 right after a step's end,
  p50 14°, p90 109° off.
- uld25 +87.1: Uldtaf's step ended at 4:21.004 4.3 yd off slot 1's point (278°), counted arrived (`GetDistance` nets
  his 1.5 reach: 2.8 < 3) though 9.4 yd from him; `reach melee` walked slot 1 to (2114.5, −264.03), 27° off, 5.5 yd
  from slot 2 walking to its relaxed 330°; the chain crossed slot 2 → slot 1, 2 dead. uld7 +26.9: reach walks at
  +19-20 s left slot 2 at 37-42° against its 77°; tank → slot 2 → slot 1, 1 dead.
- **Classification: bug.** The ring means bots to hold their slot bearing (solver ≥60° apart); a generic mover
  undoes it. Reach walks crossing the lit cone: 1 of 163 under a lit orb, so the cone is not the issue.

**Fix** (Thorim files only, no size, mode or player branch): `thorim ring reach hold` blocks `Reach` for a ring bot on
the floor with a slot whose target is Thorim (`ThorimRingOwnsReach`); `ThorimRingWantsMove` also walks a bot out of
his melee range (`IsWithinMeleeRange`) to its slot point when the point lies in range. Reader `--drift` (and
`--gauntlet`, `--deaths`' before-the-first-tank-death line), tested; boss doc (also its stale Sif Frostbolt kick line).

**Next window should show** (hard-mode pulls, `--drift` to the first tank death):
- reach melee moves ~0 (w56 759, 164 ending past 20° off); ring bots past 20° off the slot ≤ 10% (w56 12.2%, reach
  2.4 points of it); past 9.0 yd from him not above w56 (5.3%, per pull 3.6-11.0%).
- Chain Lightning slot to slot plus tank to slot before the first tank death under 8 (8); all of it under 20 (23).
- Thorim %/s not lower (p50 0.47).

**Seen, not picked:** the late gauntlet (5 normal-mode pulls, all B/C, Giant fights 34.5-37.5 s); B's race (7 of 8
hard wipes, mana +120 s p50 31%); camp Lightning Charge on slowed walkers (18); Blizzard-stepped melee out of reach
(geometry); Runic Smash 5 in phase 1; R33's camp waiters dead by the cone.

**Questions:** none (Q1 answered: four healers).

**Shared code touched:** none (Thorim files, the Thorim reader and its test, the boss doc).
