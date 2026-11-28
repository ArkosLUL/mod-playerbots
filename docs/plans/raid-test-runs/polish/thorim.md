# Thorim polish log (25-man hard mode)

Reader: `tools/botobs/bosses/thorim.py` (`--deaths`, `--phase2`, `--blizzard`, `--chains`, `--shelters`,
`--ringcone`, `--colossus`, `--chainwait`, `--ringwait`, `--chaintiming`, `--reaction`, `--frostnova`, `--spree`,
`--stalled`, `--drift`, `--swings`, `--gauntlet`; the banner flags a starved server; `raidtest.py report` runs
`--summary` on every counted pull). Rounds 1-37: `history/thorim.md`.

## State

**Fight model.** The start pack (a mock fight in the arena) dies first; Sif casts Touch of Dominion 62507 20 s after
its last death, and phase 2 must start within ~150 s of that or she casts 62565 (normal mode: Thorim −30% health, no
Sif); hard up to ~151.4 s, normal from ~152 s (`--gauntlet`). Phase 2 starts only on a player's hit on Thorim from
above z 430, allowed once the Rune Giant dies. The arena squad holds the adds; the bot gauntlet squad (12, two
healers) pulls the lever, clears the corridor's two trash packs under the Runic Smash lanes, kills the Runic Colossus
(the leader tanks him ~4.4 yd south of him; Smash 62339, a 3 s cast, 37k in a 10 yd frontal cone), the ramp's Honor
Guards and Acolyte and the Rune Giant (held at (2187.79, −432.78)), walks the balcony and hits him from `BALCONY_5`.
No phase 2 by phase 1 + 5 min wipes the raid to the Lightning Orb. Segment medians (w61 hard): lever to Colossus
~62 s, Colossus ~22, to the Giant ~21, Giant ~27, to phase 2 ~22. Phase 2: tanks hold him on
the tank spot (2110.75, −252.65), the waiting tank on the off-tank spot (2107.25, −252.65), a swap on every
Unbalancing Strike; he stands 4.5-4.8 yd off the tank spot; melee on a 3-slot ring (r 8.8, slots at anchor
+105/+180/+255° from R37, before that ±90°; his melee range 9.08), the slots composed off a lit cone ≥60° apart and
off the anchor (R38 solves them together when one alone can't); ranged on 6 camp spots with shelter rows from the
Lightning Charge cone (lit orb 4.5-5.3 s ahead); a camp bot mid-cast runs no AI until the cast ends (R36 breaks such
casts). Chain Lightning every 15 s, p50 0.1 s past a whole cycle after the one before; 8 targets at ×1.5 a hop, hop
8 yd (8.9 under Heroism), **players only**. Hard mode adds Sif: Volley (−50% speed), Frostbolt (−65%), Blizzard
(−65% in a zone; its bunny walks a fixed path at ~7 yd/s dropping a 10 s zone every 2 s) and Frost Nova: she
teleports every ~26 s, starts a 2.5 s cast 2.5 s later, and roots everyone within 15 yd for 6 s, the root landing
4.8-5.2 s after the landing snapshot (all four Magic); since R37 the camp steps out of 16 yd (649 of 652 in w61).
Sif is unselectable. **His swing is 1.5 s and parry-hastened**: 39.9% of the gaps between his landed swings on one
tank run under 1.2 s (w61), 39.4% even with no ring melee in his front half; the holder and the waiting tank stand
in his front half for every gap. Killing Spree puts a rogue 3.3 yd behind him for 2.5 s.

**Rosters.** From window 34 every pool carries all eleven professions at 450 with their perks and enchants: compare
only windows from 35 on. Pools B and C send a bear as corridor tank, A a DK. Four healers at 25 (user).

**Pace.** The banner flags a pull with over 10% of its time in snapshot gaps past 350 ms (w58-w61 none).

**What kills raids.** Hard mode at ilvl 226 is a race: the raid takes him ~0.45-0.56 %/s, so a kill needs
~+190-230 s, and the tanks fall first: first tank death in 21 of w61's 24 hard pulls, p50 A +167 s (2 of 10 had
none), B +129, C +169 (w60 A 187, B 136, C 162), by Thorim's melee mostly, then Unbalancing Strike. Healer mana at
+180 s 1-45% (w61). After the first tank death Thorim's melee kills the raid. Deaths before the first tank death,
w61 hard pulls (w60): Chain Lightning 38 (19), Lightning Charge 13 (12), Volley 5 (7), Thorim melee 5 (2), Frostbolt
3 (1), Blizzard 3 (6), Frost Nova 0 (2). Normal mode: kills with 0-3 deaths.

**Compositions** (w61, build 26ff1522a, R37; one pull per pool; unstarved). Hard mode in 24, normal in 6 (B uld11,
uld17, uld23, uld26; C uld9, uld24), all normal kills. Hard-mode clean kills: A 5 (uld4 2, uld13 1, uld19 3, uld22
5, uld25 3), B 0, C 2 (uld21 0, uld30 5): 7 of 24 (w60 7). Other hard kills A uld1 6, uld7 7, uld10 9, uld28 7; C
uld15 7 (12 hard kills of 24, w60 15). Wipes: A uld16; B uld2, uld5, uld8, uld14, uld20, uld29; C uld3, uld6,
uld12, uld18, uld27.

**Open failures, ranked** (w61):
1. The race: tank attrition (Thorim melee, parry-hastened; the 0-front gaps still 39.4% under 1.2 s, so the tanks'
   own attacks are the parry source left: Q1) and healer mana; B's tanks fall first (+129 s). Four healers stay.
2. Chain Lightning 38 before the first tank death: slot to slot 16 (w60 4), 7 through cone compositions under
   60° (R38), 9 through bodies off slot points 61-113° apart; camp spots stacked by the Frost Nova step (R38);
   the seed's group 15 (w60 5).
3. Late gauntlet: 6 of 30 normal mode (w60 6), Touch of Dominion to phase 2 152.8-169.0 s, all B and C (bear
   corridor tank): lever to Colossus 71.5-80.0 s, the Giant 32-41 s.
4. Lightning Charge 13 (w60 12).
5. Volley 5, Thorim melee on non-tanks 5, Frostbolt 3, Blizzard 3.
6. Phase 1: Stomp 2, Cleave, Smash, Iron Ring Guard 2, Dark Rune Champion (one each unless noted).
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
- R36: a lit orb breaks a camp bot's cast in the cone past its set-off; a camp re-target clears the bot's own combat
  booking while an orb is lit — held (w60).
- R37: ring side slots at anchor ±105° (user) — front-half melee fell (gaps with 3+ there 52.7% → 33.5%), gaps
  under 1.2 s only 42.0% → 39.9%, first tank death not later, slot-to-slot chain crossings 2 → 13 (R38); camp Frost
  Nova step with cast breaks (user) — held (near-rooted camp 456 → 70); reader `--frostnova` — held.
- R38: `ComposeRingSeparated` solves the held slots (a living floor bot in them) together when the per-slot pass
  breaks 60°; the Frost Nova step first keeps out of other groups' chain jump; reader close-slot casts in `--chains`, camp hops through a stepper in
  `--frostnova` — pending.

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

**Open questions:** R38 Q1 (the waiting tank's melee).

## Round 38 (window 61: build 26ff1522a with R37; window 60: build 35c2d6b00 with R36)

**Data:** `window61-thorim.md` (session scratchpad `window61/window61/`); w61's 30 traces (epochs
1795851323-1795851644) and w60's 30 with `--summary`, `--swings`, `--frostnova`, `--chains`, `--gauntlet`; scratch
in the session scratchpad `thorim_r38/` (a replay of `SolveRingBearings` on each lit orb matched 889 of 903 noted
slot answers within 4°).

**Pace:** unstarved (no pull flagged).

**Stop rules:** waived for Thorim (user, 2026-11-24). Hard-mode clean kills A 5, B 0, C 2 (the report's raw 5/4/4
counts six normal-mode kills: B uld11, uld17, uld23, uld26; C uld9, uld24). Not polished.

**Per pull** (hard unless noted; deaths before the first tank death, then the first tank death):
A: uld1 kill 6 (CL, LC; +167), uld4 kill 2 (no tank death), uld7 kill 7 (CL 2, Blizzard, LC; +167), uld10 kill 9
(CL 5, Frostbolt, melee; +184), uld13 kill 1 (none; +173), uld16 wipe (LC 3, Blizzard 2, CL; +122), uld19 kill 3
(no tank death), uld22 kill 5 (CL 2, Volley; +165), uld25 kill 3 (Frostbolt, LC; +122), uld28 kill 7 (CL 4, LC,
melee; +191).
B: uld2 wipe (CL 3, melee; +118), uld5 wipe (CL; +139), uld8 wipe (none; +139), uld11 normal kill 3, uld14 wipe (CL,
melee; +121), uld17 normal kill 0, uld20 wipe (none; +107), uld23 normal kill 0, uld26 normal kill 0, uld29 wipe
(CL 2; +136).
C: uld3 wipe (CL, LC; +160), uld6 wipe (CL 5; +118), uld9 normal kill 0, uld12 wipe (CL 5, LC; +175), uld15 kill 7
(LC 2, CL, Frostbolt, Volley; +187), uld18 wipe (CL 3, Volley 2; +155), uld21 kill 0 (no tank death), uld24 normal
kill 1, uld27 wipe (Volley, LC, melee; +185), uld30 kill 5 (CL, LC; +169).

**R37 verdict.** Side slots (hard pulls, +15 s to the first tank death, w61 against w60): gaps on one tank 1,318
(1,450), under 1.2 s 39.9% (42.0%), with 3+ front-half melee 33.5% (52.7%): A 17.3% (53.0), B 45.2 (50.2), C 44.8
(54.8); under 1.2 s A 39.4% (44.2), B 37.1 (40.9), C 41.8 (39.9); gaps with no front-half melee still 39.4% under
1.2 s in both windows; his landed swings on the tanks 0.442/s (0.472), 5.62k/s (6.00k). First tank death not later
(A +167, B +129, C +169). Held on its target in A, partly in B and C, no gain on the race yet. Frost Nova step: held
in every composition: camp within 16 yd 652, stepped 649, past 15 yd at the root 574 (w60 92), near-rooted 70 (456):
A 29 of 304, B 9 of 135, C 32 of 213; rooted camp cone hits 4 (12), 3 dead; Frost Nova deaths 0 (2).

**Failure picked: Chain Lightning, 38 before the first tank death (w60 19), two causes, both R37 side effects.**
- **Ring slots composed into each other's jump.** Crossings before the first tank death (156 casts; w60 158): slot to
  slot 13 (2) with 16 deaths (4), tank to slot 0 (6). The side slots now sit 75° off the back slot, so a lit cone
  over one leaves the greedy `SolveRingBearings` (`ThorimRing.cpp`, its per-slot loop with the relax pass) no
  separated answer, and the relax pass takes the nearest out-of-cone bearing next to a neighbour: e.g. A uld10
  +177.7 s slot 2 latched 43 solved 17, 49° off slot 1, 3 dead; B uld14 +12.0 s slot 2 solved 352, 27° off slot 1.
  Replayed on every hard-mode lit orb: the greedy breaks 60° in 152 of 301 (w60 149 of
  304) and leaves two slot points inside 8.5 yd in 95 (w60 42), a slot within 60° of the anchor in 16 (w60 67).
  Any single cone leaves 135° of the 240° the anchor allows, so three slots 60° apart always fit.
  Review: only 5 of the 13 (7 of 16 dead; w60 1 of 2) crossed slots solved under 60° apart; 8 (9 dead) crossed
  slots solved 61-113° apart through bodies 0.7-7.6 yd apart, off their points, 4 with a stepped slot.
- **Frost Nova steps stacked camp spots.** `ThorimFrostNovaClearSpot` took the nearest point 16 yd off Sif for each
  bot, blind to other bodies: camp-only chains of 4+ hits 11 (w60 2), 9 camp dead; uld6 +87.4 s slot 4's pair
  stepped from 3.4 to 13 yd off her onto (2142, −262), 8.1 yd from slot 2's pair, the chain ran 4 → 2 → 3, 2 dead;
  uld22 +87.2 s slots 1 and 0 stepped 6.7 yd apart, 6 hit, 2 dead.
  New reader count: 7 hops between camp spots through a stepper before the first tank death, 5 dead.

**Fix** (Thorim files only):
- `ComposeRingSeparated` (`ThorimRing.cpp`): when a per-slot answer breaks separation, the three slots are solved
  together on the 2° grid round the anchor, out of the cone, 60° off the anchor and each other, in latched order;
  the largest turn off the latched bearing smallest, then the total, then the move from the last composition.
  Replayed: 0 of 301 orbs with a pair inside 8.5 yd or a slot within 60° of the anchor, the largest turn the same
  (~38° on the orbs it re-solves), total turn 28° → 41° an orb. Review: both passes count only slots a living
  floor bot holds (10-man runs one or two ring melee; an empty slot pushed a held one aside); with three held the
  answers are unchanged (replica, 300 cones).
- `ThorimFrostNovaClearSpot`: passes 18 yd and 12 yd from Thorim first keep the step out of the chain jump (5.5 yd
  plus both reaches) of every floor body outside the bot's camp spot, a bot stepping for this landing counted at
  its step point, then the old two passes; a still bot keeps its place in the first passes only when clear of them.
- Reader: `--chains` counts casts with two slots' `solved` bearings under 60° apart (w61 67 of 201 hard-mode casts,
  w60 26 of 200) and the slot-to-slot crossings in them; `--frostnova` counts chain hops between camp spots through
  a stepper and the deaths past them (tests). Boss doc § Only the covered slot moves, Hard mode, What a trace answers.

**Next window should show** (hard pulls, before the first tank death): `--chains` casts with two slots solved under
60° near 0 and slot-to-slot crossings between slots solved under 60° near 0 (w61 5 of 13, 7 dead; not the 8
through bodies off their points), Chain Lightning deaths down about that much; tank-to-slot
crossings still near 0; `--frostnova` camp hops through a stepper near 0 (w61 7, 5 dead) with stepping and past
15 yd at the root not worse (649 and 574 of 652); ring front arc (summary, w61 hard mean 16.3%) and moves per ring
bot a minute not much higher; `--swings` 3+ front gaps near 33%.

**Seen, not picked:** the late gauntlet (6 of 30 normal mode, all B and C; lever to Colossus 71.5-80.0 s against a
hard median ~62, the Giant 32-41 s against ~27); the seed's-group chain deaths 15 (w60 5), mostly camp pairs.

**Questions:**
- **Q1. Should the waiting tank stop hitting Thorim while the other tank holds him?** Parked by the user until
  `--swings` still showed the gaps with no ring melee in his front half near 40% under 1.2 s: w61 39.4% (w60 39.4%).
  The fast gaps left come from the two tanks, both in his front half where he parries, each parry cutting his next
  swing on the holder by 0.6 s; the waiting tank needs no threat, since the swap is a taunt. Recommended: yes, it
  stops auto-attack and weapon strikes on him until its taunt lands, keeping buffs and defensives. Expected: fewer
  gaps under 1.2 s, slower damage on the holder, a later first tank death.

**Shared code touched:** none (Thorim files, the Thorim reader and its test, the boss doc).
