# Thorim polish log (25-man hard mode)

Reader: `tools/botobs/bosses/thorim.py` (`--deaths`, `--phase2`, `--blizzard`, `--chains`, `--shelters`,
`--ringcone`, `--colossus`, `--chainwait`, `--ringwait`, `--chaintiming`, `--reaction`, `--frostnova`, `--spree`,
`--stalled`, `--drift`, `--swings`, `--gauntlet`; the banner flags a starved server; `raidtest.py report` runs
`--summary` on every counted pull). Rounds 1-36: `history/thorim.md`.

## State

**Fight model.** The start pack (a mock fight in the arena) dies first; Sif casts Touch of Dominion 62507 20 s after
its last death, and phase 2 must start within ~150 s of that or she casts 62565 (normal mode: Thorim −30% health, no
Sif); hard up to ~151.4 s, normal from ~152 s (`--gauntlet`). Phase 2 starts only on a player's hit on Thorim from
above z 430, allowed once the Rune Giant dies. The arena squad holds the adds; the bot gauntlet squad (12, two
healers) pulls the lever, clears the corridor's two trash packs under the Runic Smash lanes, kills the Runic Colossus
(the leader tanks him ~4.4 yd south of him; Smash 62339, a 3 s cast, 37k in a 10 yd frontal cone), the ramp's Honor
Guards and Acolyte and the Rune Giant (held at (2187.79, −432.78)), walks the balcony and hits him from `BALCONY_5`.
No phase 2 by phase 1 + 5 min wipes the raid to the Lightning Orb. Segment medians (w60 hard) lever to Colossus
~62 s, Colossus ~21, to the Giant ~21, Giant ~27, Giant dead to phase 2 ~22; w60's normal-mode pulls lost 4-13 s
over several segments (lever to Colossus 66-86 s, Giant 26-38 s). Phase 2: tanks hold him on the tank spot
(2110.75, −252.65), the waiting tank on the off-tank spot (2107.25, −252.65), a swap on every Unbalancing Strike;
he stands 4.5-4.8 yd off the tank spot; melee on a 3-slot ring (r 8.8, slots at anchor +105/+180/+255° from R37,
before that ±90°; his facing p10 −23°, p50 −6.5°, p90 +17° off the anchor; his melee range 9.08); ranged on 6 camp
spots with shelter rows from the Lightning Charge cone (lit orb 4.5-5.3 s ahead); a camp bot mid-cast runs no AI
until the cast ends (R36 breaks such casts). Chain Lightning every 15 s, p50 0.1 s past a whole cycle after the one
before, a third of the events casting nothing; 8 targets at ×1.5 a hop, hop 8 yd (8.9 under Heroism), **players
only**. Hard mode adds Sif: Volley (−50% speed), Frostbolt (−65%), Blizzard (−65% in a zone; its bunny walks a
fixed path at ~7 yd/s dropping a 10 s zone every 2 s, its west and north legs ~8.4-8.8 yd from him, so a covered
slot's step lands out of his reach) and Frost Nova: she teleports every ~26 s, starts a 2.5 s cast 2.5 s later, and
roots everyone within 15 yd for 6 s, the root landing 4.8-5.2 s after the landing snapshot (all four Magic; ~89% of
roots end early, mostly by dispels); ~3.8 camp bots stand within 16 yd of a landing, 81% of them rooted (w58, w60).
Sif is unselectable. **His swing is 1.5 s and parry-hastened** (no `NO_PARRY_HASTEN`): 42-45% of the gaps between
his landed swings on one tank run under 1.2 s; with 3+ melee within 9.6 yd in his front half they average 1.80 s,
with none 2.0-2.1 s (`--swings`); the waiting tank stands in his front half and attacks for nearly every gap.
Killing Spree puts a rogue 3.3 yd behind him for 2.5 s.

**Rosters.** From window 34 every pool carries all eleven professions at 450 with their perks and enchants: compare
only windows from 35 on. Pools B and C send a bear as corridor tank, A a DK. Four healers at 25 (user).

**Pace.** The banner flags a pull with over 10% of its time in snapshot gaps past 350 ms. w56 14-49% per pull, w57
up to 42%, w58 and w60 none; Thorim's health curve was the same in w56 and w58 (same code), so starved windows
still compare on the race.

**What kills raids.** Hard mode at ilvl 226 is a race: the raid takes him ~0.50 %/s to the first tank death
(health p50 72/41/25/12-13% at +60/120/150/180 s, w56 and w58 alike), so a kill needs ~+190-230 s, and the tanks
fall first: first tank death in 21 of w60's 24 hard pulls, p50 A +187 s (3 of 9 had none), B +136, C +162 (w58 A
154, B 117, C 169), by Thorim's melee mostly, then Unbalancing Strike. Healer mana at +180 s 11-49% in the report's
four hard-mode summaries (w60). After the first tank death Thorim's melee kills the raid. Deaths before the first
tank death (or the end), w60 hard pulls: Chain Lightning 19 (crossings slot to camp most), Lightning Charge 12
(camp 8; w58 26, camp 24), Volley 7, Blizzard 6, Frost Nova 2, Thorim melee 2, Frostbolt 1. Normal mode: kills
with 0-1 deaths.

**Compositions** (w60, build 35c2d6b00, R36; one pull per pool; unstarved). Hard mode in 24, normal in 6 (A uld22;
B uld2, uld20; C uld3, uld18, uld27), all normal kills. Hard-mode clean kills: A 6 (uld1 0, uld4 3, uld7 2, uld13
0, uld16 2, uld28 3), B 1 (uld29 4), C 0: 7 of 24 (w58 3 of 27). Other hard kills A uld25 25; B uld14 6; C uld9 9,
uld12 7, uld15 12, uld21 20, uld24 9, uld30 8 (15 hard kills of 24, w58 5 of 27). Wipes: A uld10, uld19; B uld5,
uld8, uld11, uld17, uld23, uld26; C uld6.

**Open failures, ranked** (w60):
1. The race: tank attrition (Thorim melee, parry-hastened: 53% of the gaps on a tank have 3+ front-half melee, w58
   57%; R37 moves the side slots) and healer mana; B's tanks fall first (+136 s). Four healers stay (user).
2. Late gauntlet: 6 of 30 normal mode (w58 3, w57 6), Touch of Dominion to phase 2 154-163 s; no single segment.
3. Chain Lightning 19 before the first tank death (w58 18): slot to camp, camp to slot, tank to slot.
4. Lightning Charge 12 (camp 8); of the camp's, rooted ones (R37 Frost Nova step).
5. Volley 7, Blizzard 6, Frost Nova 2, Frostbolt 1.
6. Phase 1: Stomp 2, Whirlwind, Cleave, Smash (one each).
7. Blizzard on the tanks (~23% of their intake; the user keeps the waiting tank there); self-res into hazards (shared
   res code); a healthstone use stops a walking bot (`UseItemAction` StopMoving, shared).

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
- R29: a ring walk or step under the lit orb ending in another group's jump waits for the cast (user) — held; its
  cap R33.
- R30: `killing spree` held for ring bots outside 5.5-9.0 s after the lit stamp — held; a shelter row inside the
  live cone takes the cone step — held (R32).
- R31: phase 2 walks re-issue once stalled 500 ms; a tank bound for the off-tank spot holds its charges — held.
- R32: a ring Blizzard step never walks across the lit cone; a failed camp cone step is searched again each scan —
  held.
- R33: the chain wait (R26 camp, R29 ring) with no cast bar ends at the predicted cast + 0.5 s — partly held.
- R34: `reach melee` held for ring melee — no effect on its target; backed out in R35 — confirmed.
- R35: reader `--swings` — held.
- R36: a lit orb breaks a camp bot's cast in the cone past its set-off (`thorim.castbreak`); a camp re-target clears
  the bot's own combat booking while an orb is lit — held (w60: late calls 32% → 6%, camp cone deaths 24 → 8).
- R37: ring side slots at anchor ±105° (user); camp Frost Nova step with cast breaks (user); reader `--frostnova`,
  cone windows from the cone's cast row — pending.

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
- 2026-11-27: the ring's side slots at anchor ±105° (R35 Q1; the waiting tank's melee from the off-tank spot stays
  for a later round, if `--swings` still shows the 0-front gaps under 1.2 s near 40%); camp and healers within 16 yd
  of Sif's landing walk to 16+ yd before her Frost Nova, ring melee and tanks stay (R35 Q2).

**Open questions:** none.

## Round 37 (window 60: build 35c2d6b00 with R36; window 58: build 20de5e95b, R33 code)

**Data:** `window60-thorim.md`, `window58-thorim.md` (session scratchpad `window60/window60/`, `window58/window58/`);
w60's 30 traces (epochs 1795730763-1795730809) and w58's 30 with `--deaths`, `--reaction`, `--shelters`,
`--swings`, `--chains`, `--gauntlet` and the new `--frostnova`; scratch in the session scratchpad `thorim_r37/`.

**Pace:** w60 unstarved (no pull flagged).

**Stop rules:** waived for Thorim (user, 2026-11-24). Hard-mode clean kills A 6, B 1, C 0 (the report's raw 7/3/3
counts six normal-mode kills: A uld22, B uld2 and uld20, C uld3, uld18 and uld27, Touch of Dominion to phase 2
154-163 s). Not polished. The report's 10 wipes are 9 (uld5, uld6, uld8, uld10, uld11, uld17, uld19, uld23, uld26).

**Per pull** (hard unless noted; deaths before the first tank death, then the first tank death):
A: uld1 kill 0 (no tank death), uld4 kill 3 (none; +197), uld7 kill 2 (no tank death: Thorim melee, LC), uld10
wipe (CL, LC; +181), uld13 kill 0 (no tank death), uld16 kill 2 (Volley; +190), uld19 wipe (CL 4, Blizzard 2, LC;
+149), uld22 normal kill 0, uld25 kill 25 (CL 3, Blizzard 2; +163), uld28 kill 3 (LC 2; +187).
B: uld2 normal kill 0, uld5 wipe (Frostbolt, LC, melee; +117), uld8 wipe (none; +152), uld11 wipe (Blizzard, CL,
Volley; +84), uld14 kill 6 (none; +173), uld17 wipe (LC 2; +136), uld20 normal kill 0, uld23 wipe (none; +134),
uld26 wipe (Volley; +104), uld29 kill 4 (Frost Nova, Volley; +173).
C: uld3 normal kill 1, uld6 wipe (Volley; +172), uld9 kill 9 (CL 4, Volley; +187), uld12 kill 7 (LC 2; +156), uld15
kill 12 (CL 4, LC; +188), uld18 normal kill 0, uld21 kill 20 (LC; +162), uld24 kill 9 (CL 2, Blizzard, Frost Nova;
+147), uld27 normal kill 0, uld30 kill 8 (Volley; +121).

**R36 verdict: held in every composition.** Hard pulls before the first tank death, w60 against w58 (the cone
windows now taken from the cone's cast row, so both windows re-read): shelter calls past 0.8 s A 21 of 319 (91 of
264), B 13 of 241 (75 of 262), C 11 of 201 (86 of 258); 246 `thorim.castbreak` notes; re-targets refused by the
bot's own walk 1 (47); cone hits on sheltering walkers 21 (45), 8 dead (22); camp Lightning Charge deaths 8 (24).
Lightning Charge deaths before the first tank death, pulls with one: A 4 (10), B 3 (11), C 4 (5).

**Failures picked: the two answered questions** (the race and the camp's rooted cone deaths; user 2026-11-27).
- **Side slots on his front/back boundary.** `SlotBearing` (`ThorimRing.cpp:50`) put the slots at anchor +90/+180/
  +270°; his facing runs p10 −23°, p50 −6.5°, p90 +17° off the anchor (six w60 hard pulls), so one side slot is in
  his front half most of the time: melee within 9.6 yd counted by 15° band put 18.9% at anchor ±75-90° and 23.5% at
  ±90-105°. `--swings` w60: 1,450 gaps on one tank, 42.0% under 1.2 s, 52.7% with 3+ front-half melee (w58 44.6%,
  57.3%).
- **Rooted camp under the cone.** `--frostnova` before the first tank death, w60 (w58): 148 (160) landings, camp
  within 16 yd 564 (613), none stepping, past 15 yd at the root 92 (85), rooted 456 (505); rooted camp hit by the
  cone up to 4.8 s past the root's end 12 (13), 4 dead (7); Frost Nova deaths 2 (2).

**Fix** (Thorim files only):
- `SlotBearing` places the slots at anchor +105/+180/+255° (`ULDUAR_THORIM_RING_SIDE_SLOT_BEARING`).
- New job `ThorimFrostNova.{h,cpp}`: `ScanThorimSifLanding` (tick, floor bots, every 250 ms, `FindNearestCreature`)
  stamps `sifSpot`/`sifLandedMs` on a move over 1 yd; `ThorimFrostNovaStep`, from `TryGetThorimPhase2Spot`'s Ranged
  branch (opening and the rest), for 6 s after the stamp replaces the point of an unrooted bot when it or the point
  lies within 16 yd of her: nearest point within 20 yd, 16 off her, 11 off zones, 45° off a lit cone, walk clear of
  zones, 18-32 yd from Thorim (else 12-32), ties to the old point, a still bot 16+ yd off her keeping its place if
  it passes (review); latched per landing, re-searched each scan while missing or covered; note `thorim.novastep`.
  `ThorimTickFrostNovaCastBreaks` breaks a pinning cast that would make the step late (`thorim.novabreak`); the
  positioning action breaks a channel while stepping; `ThorimReleaseRetargetedCampWalk` also runs in the window.
- Reader: `--frostnova` (tested); `cone_casts` takes the 62466 cast row (damage rows without one), so cones that hit
  nobody count in `--shelters`, `--ringcone` and `--reaction` (tested). Boss doc § Phase 2, Hard mode, What a trace
  answers.

**Next window should show** (hard pulls, before the first tank death): `--swings` gaps with 3+ front-half melee well
under 53% and gaps under 1.2 s under 42%, first tank death later than A +187 / B +136 / C +162; Chain Lightning
deaths not above 19 (`--chains`, slot to camp and camp to slot); `--frostnova` camp within 16 yd mostly stepping and
past 15 yd at the root (w60 0 and 92 of 564), near-rooted well under 456, rooted camp cone hits under 12; Frost Nova
deaths near 0; Lightning Charge and healer mana not worse.

**Seen, not picked:** the late gauntlet (6 of 30 normal mode, time lost over several segments); a healthstone use
stops a walking bot (`UseItemAction.cpp:337-341`, shared).

**Questions:** none.

**Shared code touched:** none (Thorim files, the Thorim reader and its test, the boss doc).
