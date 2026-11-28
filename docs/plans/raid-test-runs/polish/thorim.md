# Thorim polish log (25-man hard mode)

Reader: `tools/botobs/bosses/thorim.py` (`--deaths`, `--phase2`, `--blizzard`, `--chains`, `--shelters`,
`--ringcone`, `--colossus`, `--chainwait`, `--ringwait`, `--chaintiming`, `--reaction`, `--frostnova`, `--spree`,
`--stalled`, `--drift`, `--swings`, `--gauntlet`; the banner flags a starved server; `raidtest.py report` runs
`--summary` on every counted pull). Rounds 1-38: `history/thorim.md`.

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
+105/+180/+255°, his melee range 9.08), the slots composed off a lit cone ≥60° apart and off the anchor (R38 solves
them together when one alone can't); ranged on 6 camp spots with shelter rows from the Lightning Charge cone (lit
orb 4.5-5.3 s ahead); a camp bot mid-cast runs no AI until the cast ends (R36 breaks such casts). Chain Lightning
every 15 s, p50 0.1 s past a whole cycle after the one before; 8 targets at ×1.5 a hop, hop 8 yd (8.9 under
Heroism), **players only**. Hard mode adds Sif: Volley (−50% speed), Frostbolt (−65%), Blizzard (−65% in a zone;
its bunny walks a fixed path at ~7 yd/s dropping a 10 s zone every 2 s) and Frost Nova: she teleports every ~26 s
(landings ~+8.5, 34, 60, 86, 112, 137 … s), starts a 2.5 s cast 2.5 s later, and roots everyone within 15 yd for
6 s, the root landing 4.8-5.2 s after the landing snapshot (all four Magic); the camp steps out of 16 yd (R37).
Sif is unselectable. **His swing:** 1.5 s, each Lightning Charge stack (one a cone, every 15 s from ~+16 s) +15%
melee haste and damage, the tanks' slows hold him at 1.2x 90-98% of the time, so gaps run 1.8 / (1 + 0.15 n) s.
Only a parried white swing hastens him (`Unit::DealMeleeDamage`), never a special attack: parry-cut gaps (under
0.8 of the hasted swing) w62 7.2% (w61 4.7%), 4.4% (2.2%) with no ring melee in his front half, 8.9% (9.1%) with
3+ (R39; the old "under 1.2 s" share was the haste). Killing Spree puts a rogue 3.3 yd behind him for 2.5 s.

**Rosters.** From window 34 every pool carries all eleven professions at 450 with their perks and enchants: compare
only windows from 35 on. Tanks: A paladin + DK, B warrior + bear, C paladin + bear (bear or DK as corridor tank).
Four healers at 25 (user).

**Pace.** The banner flags a pull with over 10% of its time in snapshot gaps past 350 ms (w58-w62 none).

**What kills raids.** Hard mode at ilvl 226 is a race against the Lightning Charge ramp (his melee per second on a
tank grows (1 + 0.15 n)², n +1 every 15 s): the raid takes him ~0.48 %/s (w62 mean 0.477, w61 0.489), so a kill
needs ~+200 s, and the tanks fall first: first tank death p50 A +180 s (3 of 9 none), B +135, C +133 (w61 A 167,
B 136, C 169), by Thorim's melee mostly, then Unbalancing Strike. After it Thorim's melee kills the raid. Deaths
before the first tank death, w62 hard pulls (w61): Chain Lightning 32 (38), Volley 8 (5), Lightning Charge 7 (13),
Blizzard 4 (3), Thorim melee 2 (5), Frostbolt 1 (3), Frost Nova 1 (0). Normal mode: kills with 0-3 deaths.

**Compositions** (w62, build 0241babb6, R38; one pull per pool; unstarved). Hard mode in 24, normal in 6 (A uld19;
B uld5, uld14, uld26; C uld3, uld15), all normal kills. Hard-mode clean kills: A 5 (uld4 1, uld10 4, uld13 0, uld16
3, uld25 1), B 1 (uld17 5), C 1 (uld21 1): 7 of 24 (w61 7). Other hard kills A uld1 6, uld7 18; C uld6 7, uld24 15
(11 of 24, w61 12). Wipes: A uld22, uld28; B uld2, uld8, uld11, uld20, uld23, uld29; C uld9, uld12, uld18, uld27,
uld30.

**Open failures, ranked** (w62):
1. The race: tank attrition under the stack ramp and healer mana; B and C tanks fall first (+133-135 s). Parries
   are a few percent of his melee (R39). Four healers stay.
2. Chain Lightning 32 before the first tank death: casts within 7 s of a Sif landing with camp stepping 40, 21 dead
   (other casts 103, 14 dead; w61 34/10 and 104/25); the +117 s cast (landing ~+112 s, root ~+117) 19 dead in 6
   pulls: steppers mid-walk line up across camp spots (uld28: 8 camp hits 5-6 yd apart, 5 dead) and Blizzard-stepped
   ring slots stand in a neighbour's jump (uld1: slot 1 → slot 0 stepped 2.4 yd, 3 dead).
3. Late gauntlet: 6 of 30 normal mode (w61 6), now one A (uld19); Touch of Dominion to phase 2 151.7-166.2 s: lever
   to Colossus 68.5-77.9 s, Colossus 23.7-33.3, Giant 28.9-39.7.
4. Volley 8, Lightning Charge 7.
5. Ring front arc after R38 23.1% (w61 16.3%), gaps with 3+ front-half melee 48.5% (33.5%): ~5 more points of
   parry-cut gaps there, a small cost.
6. Phase 1: Runic Smash 3 (2 pulls).
7. Blizzard on the tanks (~23% of their intake; the user keeps the waiting tank there); self-res into hazards (shared
   res code); a healthstone use stops a walking bot (`UseItemAction` StopMoving, shared).

**Fixes in place** (round: fix — verdict):
- R1-R5: no DPS pick before Thorim is in combat; arena anchors once he is (user); lever from touching distance; the
  leader walks to the Rune Giant once the first Colossus doors open; a corridor bot past `BALCONY_5` may hit him —
  held.
- R6-R9: `RingBodyBridgesChain` breaks the deadband; gauntlet non-healers don't trail the leader while fighting;
  off-tank spot (user), only the tank he hits takes the tank spot; corridor packs one at a time — held.
- R10-R14: lever wait, Colossus pulled from his 29-30 yd stop, Rune Giant hold, balcony walk, holder arrival 1 yd
  exact, ring anchor at the tank spots' midpoint plus `RelatchRingAnchor`, lane waypoints near y −360, squad
  gathered within 20 yd before the Colossus pull (user) — held.
- R15-R16: cannot-reach step; corridor flee hold, Revive Pet hold on Sif's clock — held.
- R17-R20: covered ring melee step out of Blizzard, `avoid aoe` off ring melee (user); swap only within 8 yd of the
  tank spot; class taunts from past 8 yd held while he's on a non-tank or nobody, anchor exempt; the anchor with its
  taunt cooling gets no spot while he's loose — held.
- R21-R22, R27-R28, R32: Blizzard step lead passes out of the camp's and other slots' jump, 11 yd off the bunny's
  remaining walk, its next 8 yd counted as Blizzard, re-step while in another slot's jump, never across the lit
  cone — held.
- R23-R24: camp cone step 45° off the cone; channels break in the lit cone; ring walks across the lit cone hold —
  held.
- R25: gauntlet healers trail 15 yd short of the leader — held.
- R26, R29, R33: camp walks for orb 1 or 2 past another slot's body and ring walks under the lit orb ending in
  another group's jump wait for the chain (user), capped at the predicted cast + 0.5 s — partly held.
- R30: `killing spree` held for ring bots outside 5.5-9.0 s after the lit stamp — held.
- R31: phase 2 walks re-issue once stalled 500 ms; the waiting tank holds its charges — held.
- R34: `reach melee` held for ring melee — no effect, backed out in R35.
- R35: reader `--swings` — its "under 1.2 s" read was Lightning Charge haste; replaced in R39.
- R36: a lit orb breaks a camp bot's cast in the cone; a camp re-target clears its own booking — held (w60).
- R37: ring side slots at ±105° (user) — front-half melee fell in w61; camp Frost Nova step with cast breaks (user)
  — held (near-rooted 456 → 70 → 61).
- R38: `ComposeRingSeparated` solves held slots together — held (casts with two slots under 60° 67 → 2, slot-to-slot
  chain deaths 18 → 7; front arc 16.3% → 23.1%); Frost Nova step out of other groups' jump — not held (camp hops
  through a stepper 7 → 7, dead 5 → 11).
- R39: the waiting tank holds white swings and melee-class strikes on him until its taunt takes him (user);
  reader `--swings` parry-cut against the stacked swing, slowed pace, hold line — pending.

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
- The ring chain wait also from a spot already in another group's jump (R29 replay).
- Kicking Sif's Frostbolt: she is `UNIT_FLAG_NOT_SELECTABLE` (R34).
- A Blizzard step inside his melee reach: no such point clears the zones and the other slots (R34 geometry).
- Holding `reach melee` for the ring (R34): drift and slot-to-slot chain deaths unchanged (R35).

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
- 2026-11-27: the ring's side slots at anchor ±105°; camp and healers within 16 yd of Sif's landing walk to 16+ yd
  before her Frost Nova, ring melee and tanks stay.
- 2026-11-28: the waiting tank stops auto-attack and weapon strikes on Thorim until its taunt lands, keeping buffs
  and defensives (R38 Q1, built in R39).

**Open questions:** R39 Q1 (the waiting tank's weapon strikes back).

## Round 39 (window 62: build 0241babb6 with R38; window 61: build 26ff1522a with R37)

**Data:** `window62-thorim.md` and `window61-thorim.md` (session scratchpad `window62/window62/`,
`window61/window61/`); w62's 30 traces (epochs 1795857473-1795857683) and w61's 30 with `--summary`, `--chains`,
`--frostnova`, `--swings`, `--gauntlet`; scratch in the session scratchpad `thorim_r39/` (swing gaps by Lightning
Charge stack, slowed pace, tank casts on him by holder and waiter, chains after Sif landings).

**Pace:** unstarved (no pull flagged).

**Stop rules:** waived for Thorim (user, 2026-11-24). Hard-mode clean kills A 5, B 1, C 1 (the report's raw 6/4/3
counts the six normal-mode kills). Not polished.

**Per pull** (hard unless noted; deaths before the first tank death, then the first tank death):
A: uld1 kill 6 (CL 3, Volley; +189), uld4 kill 1 (none; +190), uld7 kill 18 (CL 3, Blizzard 2, Volley, LC; +161),
uld10 kill 4 (no tank death), uld13 kill 0 (none), uld16 kill 3 (Volley; +180), uld19 normal kill 0, uld22 wipe
(LC; +166), uld25 kill 1 (none), uld28 wipe (CL 5, Volley 2, Frost Nova; +156).
B: uld2 wipe (none; +121), uld5 normal kill 0, uld8 wipe (CL, Frostbolt, Volley; +145), uld11 wipe (none; +86),
uld14 normal kill 1, uld17 kill 5 (none; +106), uld20 wipe (CL 4, Volley, melee; +136), uld23 wipe (none; +135),
uld26 normal kill 0, uld29 wipe (CL 2, LC 2, Volley; +154).
C: uld3 normal kill 0, uld6 kill 7 (none; +118), uld9 wipe (CL 2, LC 2, melee; +166), uld12 wipe (CL 4, Blizzard,
LC; +123), uld15 normal kill 0, uld18 wipe (none; +117), uld21 kill 1 (none), uld24 kill 15 (none; +158), uld27
wipe (CL 8, Blizzard; +134), uld30 wipe (none; +133).

**R38 verdict** (hard pulls, w62 against w61). Ring composition: casts with two slots solved under 60° apart 2 of
208 (67 of 201), slot-to-slot crossings 6 (14), slot-to-slot chain deaths before the first tank death 7 (18):
held in every composition. Its cost: ring front arc 23.1% (16.3%; A 21.1/10.5, B 27.6/23.8, C 21.3/17.8), gaps with
3+ front-half melee 48.5% (33.5%). Frost Nova step: camp within 16 yd 560, stepped 556, past 15 yd at the root 489,
near-rooted 61 (70); camp hops through a stepper 7 (7), dead past them 11 (5): not held. Chain Lightning deaths
before the first tank death 32 (38); in the seed's group 32 (21), mostly camp chains after a landing.

**Failure picked: the race (rank 1), through the user's R38 Q1 answer, and the measure that judges it.**
- **Parry haste comes only from white swings.** `Unit::DealMeleeDamage` (core `Unit.cpp:2044-2076`) is the only
  attack-timer cut; `AttackerStateUpdate` (`Unit.cpp:2834-2858`) casts an on-next-swing strike instead of the white
  swing; a parried spell strike changes no timer. So the waiting tank's weapon strikes never hastened him.
- **The "under 1.2 s" share was Lightning Charge haste.** 62279's effect 2 is aura 138 at 15 a stack (DBC). Over
  w62's hard pulls the modal gap per stack count ran 1.8 s (0), 1.4 (2), 1.1 (4), 0.9-1.0 (6), 0.7 (9+), i.e.
  1.8 / (1 + 0.15 n); one-swing gaps at the 1.2x slowed pace 90-98% in every composition. Parry-cut gaps (under
  0.8 of the hasted 1.5 s): w61 4.7% (0-front 2.2%, 3+ 9.1%), w62 7.2% (4.4%, 8.9%), against the 39-40% "under
  1.2 s" read R35-R38 judged by. The waiting tank's share is at most the 0-front 2-4%.
- uld7 (DK and paladin tanks), casts on him while waiting: Icy Touch 30, Death Coil 27, Judgement of Wisdom 12,
  Heart Strike 12, Shield of Righteousness 10, Hammer of the Righteous 10, Death Strike 7.

**Fix** (Thorim files only; the user's answer as given):
- `ThorimTankWaitingOnHolder` (`ThorimTanks.cpp`, probe `thorim.tankhold`): a bot tank in phase 2 while Thorim's
  victim is another tank, human or bot. `thorim waiting tank stop swing action` (`ACTION_RAID + 1`) runs
  `AttackStop` on a swing at him; `ThorimWaitingTankHoldMultiplier` (`Melee | Spell`) zeroes `melee` and every
  `DmgClass` MELEE spell aimed at him. Spells, slows, buffs and defensives stay; the swap's `DoSpecificAction`
  taunt and the take-boss action are untouched, and the taunt matches the holder's threat.
- Reader `--swings`: Lightning Charge stacks, parry-cut against the stacked swing, one-swing gaps at a slowed pace,
  and the hold line (time, melee starts, swings stopped, taunts, other casts and procs on him); tests. Boss doc
  § Only the covered slot moves, Somebody has to hold the boss, Known gaps, What a trace answers.

**Next window should show** (hard pulls): the hold line with melee started ~0, only spells among the other
casts and no melee procs (Seal of Vengeance, Infected Wounds); parry-cut gaps with no front-half melee below w62's
4.4% (toward ~2%); one-swing gaps at a slowed pace still 90%+; time on a non-tank with a tank up not higher (w62
mean 3.4 s, p50 1.5); strike to swap unchanged; health lost not slower than ~0.48 %/s; first tank death not earlier
(A +180, B +135, C +133). Expected gain small: at most ~2-4% of gaps.

**Seen, not picked:** the +117 s chain over the Frost Nova steppers (rank 2, 19 dead in 6 pulls; R38's step point
test misses bodies mid-walk); the late gauntlet (6 normal, one A); the front-arc cost of R38.

**Questions:**
- **Q1. Should the waiting tank use its weapon strikes on Thorim again, holding only its auto-attack?** R39 built
  your answer as given, but this core hastens him only on a parried white swing, so the held weapon strikes (Heart
  Strike, Shield of Righteousness, Hammer of the Righteous, Devastate, Mangle …) only cost damage in a race decided
  by kill speed. The measure behind the question was also wrong: parry-cut gaps are 4.7-7.2%, not ~40%, and the
  waiting tank can account for at most 2-4%. Recommended: yes, keep the auto-attack stop for one window to measure
  it, and let the strikes go out again.

**Shared code touched:** none (Thorim files, the Thorim reader and its test, the boss doc).
