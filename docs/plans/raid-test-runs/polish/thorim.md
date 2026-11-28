# Thorim polish log (25-man hard mode)

Reader: `tools/botobs/bosses/thorim.py` (`--deaths`, `--phase2`, `--blizzard`, `--chains`, `--shelters`,
`--ringcone`, `--colossus`, `--chainwait`, `--ringwait`, `--chaintiming`, `--reaction`, `--frostnova`, `--spree`,
`--stalled`, `--drift`, `--swings`, `--gauntlet`; the banner flags a starved server; `raidtest.py report` runs
`--summary` on every counted pull). Rounds 1-39: `history/thorim.md`.

## State

**Fight model.** The start pack (a mock fight in the arena) dies first; Sif casts Touch of Dominion 62507 20 s after
its last death, and phase 2 must start within ~150 s of that or she casts 62565 (normal mode: Thorim −30% health, no
Sif); hard up to ~151.4 s, normal from ~152 s (`--gauntlet`). Phase 2 starts only on a player's hit on Thorim from
above z 430, allowed once the Rune Giant dies. The arena squad holds the adds; the bot gauntlet squad (12, two
healers) pulls the lever, clears the corridor's two trash packs under the Runic Smash lanes, kills the Runic Colossus
(the leader tanks him ~4.4 yd south of him; Smash 62339, a 3 s cast, 37k in a 10 yd frontal cone), the ramp's Honor
Guards and Acolyte and the Rune Giant (held at (2187.79, −432.78)), walks the balcony and hits him from `BALCONY_5`.
No phase 2 by phase 1 + 5 min wipes the raid to the Lightning Orb. Segment medians (w63 hard and normal): pull to
lever ~28 s, lever to Colossus ~65, Colossus ~22, to the Giant ~22, Giant ~31, to phase 2 ~21. Phase 2: tanks hold
him on the tank spot (2110.75, −252.65), the waiting tank on the off-tank spot (2107.25, −252.65), a swap on every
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
0.8 of the hasted swing) w63 3.9% with the waiting tank's swings held (w62 7.2%), 2.5% (4.4%) with no ring melee in
his front half, 6.3% (8.9%) with 3+. Killing Spree puts a rogue 3.3 yd behind him for 2.5 s.

**Gate.** From `e976e0bd8` (w63) Thorim's nodes run only while he is `IN_PROGRESS` (his `JustEngagedWith` to the
reset or kill), but for the between-pulls rows (nature resistance, aspect hold, fall rescue, the follow-master
reset row); the per-bot stale reset is a fight-end reset (`70379252c`). w63 showed no change it explains.

**Rosters.** From window 34 every pool carries all eleven professions at 450 with their perks and enchants: compare
only windows from 35 on. Tanks: A paladin + DK, B warrior + bear, C paladin + bear (bear or DK as corridor tank).
Four healers at 25 (user).

**Pace.** The banner flags a pull with over 10% of its time in snapshot gaps past 350 ms (w58-w63 none).

**What kills raids.** Hard mode at ilvl 226 is a race against the Lightning Charge ramp (his melee per second on a
tank grows (1 + 0.15 n)², n +1 every 15 s): the raid takes him ~0.46-0.48 %/s (w63 mean 0.464, w62 0.477), so a
kill needs ~+200 s, and the tanks fall first: first tank death p50 A none in 5 of 9 (else +183-191 s), B +139, C
+156 (w62 A +189, 3 of 9 none, B +135, C +134), by Thorim's melee mostly, then Unbalancing Strike. After it
Thorim's melee kills the raid. Deaths before the first tank death, w63 hard pulls (w62): Chain Lightning 24 (35),
Lightning Charge 13 (8), Volley 9 (9), Thorim melee 5 (2), Frost Nova 5 (1), Blizzard 4 (5), Frostbolt 3 (1),
Unbalancing Strike 2 (0). Normal mode: kills with 0-4 deaths.

**Compositions** (w63, build e976e0bd8 with R39; one pull per pool; unstarved). Hard mode in 23, normal in 7 (A
uld19; B uld2, uld17, uld23; C uld12, uld21, uld24), all normal kills. Hard-mode clean kills: A 6 (uld4 4, uld7 4,
uld13 5, uld16 3, uld22 2, uld28 1), B 0, C 1 (uld27 4): 7 of 23 (w62 7 of 24). Other hard kills A uld1 19, uld10
6, uld25 11; C uld15 7 (11 of 23, w62 11 of 24; A 9 of 9). Wipes: B uld5, uld8, uld11, uld14, uld20, uld26, uld29
(all seven hard B); C uld3, uld6, uld9, uld18, uld30.

**Open failures, ranked** (w63):
1. The race: tank attrition under the stack ramp and healer mana; B 0 of 7 hard kills, B and C tanks fall first
   (+139, +156 s). With the waiting tank's weapon strikes held, his health lost per second fell in B (0.466 →
   0.433 %/s) and C (0.460 → 0.441), not in A (0.500 → 0.507), whose tanks' spells still went out; R40 gives the
   strikes back. Four healers stay.
2. Chain Lightning 24 before the first tank death: about half in the seed's group, the rest crossings, no cluster.
3. Lightning Charge 13: camp 9 (uld30: Sif landed among the camp at +34.6 s, 6 rooted, 3 dead to the +41 s cone;
   uld10 2), ring 4.
4. Late gauntlet: 7 of 30 normal mode (w62 6); Touch of Dominion to phase 2 p50 142.8 s (138.9), normal 153-162 s.
5. Volley 9; Frost Nova 5 (rooted camp hit by the cone 7, dead 4; w62 5 and 1).
6. Phase 1 (hard pulls): Runic Smash 4, Colossus Smash 1, Rune Giant 2 (w62 Runic Smash 2).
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
- R36: a lit orb breaks a camp bot's cast in the cone; a camp re-target clears its own booking — held (w60).
- R37: ring side slots at ±105° (user) — front-half melee fell in w61; camp Frost Nova step with cast breaks (user)
  — held (near-rooted 456 → 70 → 61).
- R38: `ComposeRingSeparated` solves held slots together — held (casts with two slots under 60° 67 → 2, slot-to-slot
  chain deaths 18 → 7; front arc 16.3% → 23.1%, w63 16.0%); Frost Nova step out of other groups' jump — not held in
  w62 (camp hops through a stepper 7 → 7, dead 5 → 11), w63 3 and 0.
- R39: the waiting tank holds white swings and melee-class strikes on him until its taunt (user); reader `--swings`
  parry-cut against the stacked swing — swing hold held (melee started 0 in every hold; parry-cut gaps with no
  front-half melee 4.4 → 2.5%), the strike hold cost B and C damage; strikes back in R40.
- R40: the waiting tank's weapon strikes back; `melee` and on-next-swing strikes on him stay held (user) — pending.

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
- Holding the waiting tank's weapon strikes (R39): they never hasten him, and B and C lost damage (R40).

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
- 2026-11-28: the waiting tank holds only its auto-attack on Thorim until its taunt lands, keeping weapon strikes,
  spells, buffs and defensives (R38 Q1, revised by R39 Q1; built in R39-R40).

**Open questions:** none.

## Round 40 (window 63: build e976e0bd8 with R39; window 62: build 0241babb6 with R38)

**Data:** `window63-thorim.md` and `window62-thorim.md` (session scratchpad `window63/window63/`,
`window62/window62/`); w63's 30 traces (epochs 1795864720-1795864996) and w62's 30 with `--summary`, `--swings`,
`--chains`, `--frostnova`, `--shelters`, `--ringcone`, `--gauntlet`; scratch in the session scratchpad
`thorim_r40/` (aggregates of those sections per composition, Thorim's spans on a non-tank against the tank deaths).

**Pace:** unstarved (no pull flagged).

**Stop rules:** waived for Thorim (user, 2026-11-24). Hard-mode clean kills A 6, B 0, C 1 (the report's raw 7/3/4
counts the seven normal-mode kills). Not polished.

**Shared gate change (`e976e0bd8`, with `70379252c` in the same build):** Thorim's rows outside the between-pulls
four now run only from his `JustEngagedWith` `IN_PROGRESS` (`boss_thorim.cpp:505-508`) to the reset or kill, the
whole of phase 1 and 2. w63 against w62 medians: pull to lever 28.2 s (27.3), lever to Colossus 65.0 (62.2), Giant
30.6 (28.9), Touch of Dominion to phase 2 142.8 (138.9), within their spread (120-166 s); normal mode 7 (6);
phase 2 pickup +0.2-6.3 s as before. Nothing in w63 points at it; watch the gauntlet segments next window.

**Per pull** (hard unless noted; deaths before the first tank death, then the first tank death):
A: uld1 kill 19 (CL 2, LC; +191), uld4 kill 4 (CL 3; +183), uld7 kill 4 (no tank death), uld10 kill 6 (LC 3,
Frostbolt; +187), uld13 kill 5 (none), uld16 kill 3 (none), uld19 normal kill 0, uld22 kill 2 (none), uld25 kill
11 (CL 3, Frost Nova, Volley, LC; +184), uld28 kill 1 (none).
B: uld2 normal kill 0, uld5 wipe (none; +119), uld8 wipe (CL, Volley, LC; +178), uld11 wipe (Frost Nova 2,
Blizzard; +139), uld14 wipe (CL 2, Volley; +137), uld17 normal kill 0, uld20 wipe (melee 2, CL; +139), uld23
normal kill 0, uld26 wipe (CL 4; +187), uld29 wipe (none; +147).
C: uld3 wipe (CL 2; +181), uld6 wipe (Volley; +119), uld9 wipe (CL, Frost Nova, Volley, melee, Unbalancing Strike;
+134), uld12 normal kill 0, uld15 kill 7 (CL 3; +192), uld18 wipe (Blizzard 2; +156), uld21 normal kill 2, uld24
normal kill 4, uld27 kill 4 (LC; +168), uld30 wipe (LC 3, Frostbolt; +136).

**R39 verdict** (hard pulls, w63 against w62). The swing hold: in all 23 pulls `melee` started 0 times in a hold,
the stop-swing action ran 6-13 times a pull, and the other casts on him were spells only (Icy Touch, Death Coil,
Judgement of Wisdom, Avenger's Shield, Faerie Fire (Feral), Hammer of Wrath, Pestilence). Parry-cut gaps A 6.6 →
3.0%, B 7.0 → 6.1, C 8.1 → 3.3 (all 7.2 → 3.9); with no front-half melee A 3.8 → 1.6, B 5.3 → 4.8, C 4.6 → 1.3
(4.4 → 2.5); one-swing gaps at a slowed pace 92.1 → 95.7%: held. The strike hold: Thorim's health lost A 0.500 →
0.507 %/s, B 0.466 → 0.433, C 0.460 → 0.441, opening 30 s 0.385 → 0.366; B's warrior and bear had only Faerie
Fire left to cast in a hold, A's DK and paladin kept Icy Touch, Death Coil, Judgement and Avenger's Shield. One build,
but it fits a damage loss. First tank death not earlier (A 5 of 9 none, w62 3; B +139, +135; C +156, +134). Time on
a non-tank with a tank up mean 4.1 s (3.4), nearly all after the first tank death in both windows (before it ≤3 s a
pull but uld9 8.0 s from +23.7 and uld18 6.0 s from +0); strike to swap p50 0.2 s, 7 unanswered (7). Ring front
arc 16.0% (23.1).

**Failure picked: the race (rank 1), through the user's R39 Q1 answer.** The strike hold costs damage in a race
decided by kill speed, and buys nothing: a parried special attack changes no timer (R39, `Unit.cpp:2044-2076`).
An on-next-swing strike (Heroic Strike, Maul, Cleave, Rune Strike) is the exception: it lands only on a swing, so
with `melee` held it never fires, and `SpellCastUsefulValue` (`SpellCastUsefulValue.cpp:21-27`) only reads a queued
one as not useful while the bot is `UNIT_STATE_MELEE_ATTACKING`, so a held bot would re-cast it every tick.

**Fix** (Thorim files only): `ThorimWaitingTankHoldMultiplier` (`ThorimMultipliers.cpp`) zeroes `melee` and only
the spells with `SPELL_ATTR0_ON_NEXT_SWING` or `SPELL_ATTR0_ON_NEXT_SWING_NO_DAMAGE` aimed at him while
`ThorimTankWaitingOnHolder`, instead of every `DmgClass` MELEE spell. The stop-swing action, the swap's taunt and
the take-boss action are untouched. Boss doc § Somebody has to hold the boss.

**Next window should show** (hard pulls): the hold line with melee started 0 and the weapon strikes among the other
casts (Heart Strike, Death Strike, Shield of Righteousness, Hammer of the Righteous, Mangle, Lacerate, Devastate,
Shield Slam, Revenge), no Heroic Strike, Maul, Cleave or Rune Strike; parry-cut gaps with no front-half melee near
w63's 2.5%; health lost per second in B and C back toward w62's 0.466 and 0.460 (w63 0.433, 0.441), A near 0.50;
first tank death not earlier (A 5 of 9 none, B +139, C +156); time on a non-tank before the first tank death not
higher.

**Seen, not picked:** Chain Lightning 24 (no cluster); uld30's Frost Nova landing among the camp (6 rooted, 3 dead
to the next cone); the late gauntlet (7 normal).

**Questions:** none.

**Shared code touched:** none (Thorim files and the boss doc).
