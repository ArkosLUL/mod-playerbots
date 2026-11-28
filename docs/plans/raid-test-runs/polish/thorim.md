# Thorim polish log (25-man hard mode)

Reader: `tools/botobs/bosses/thorim.py` (`--deaths`, `--phase2`, `--blizzard`, `--chains`, `--shelters`,
`--ringcone`, `--colossus`, `--chainwait`, `--ringwait`, `--chaintiming`, `--reaction`, `--frostnova`, `--spree`,
`--stalled`, `--drift`, `--swings`, `--gauntlet`, `--pettaunts`; the banner flags a starved server; `raidtest.py
report` runs `--summary` on every counted pull). Rounds 1-42: `history/thorim.md`.

## State

**Fight model.** The start pack (a mock fight in the arena) dies first; Sif casts Touch of Dominion 62507 20 s after
its last death, and phase 2 must start within ~150 s of that or she casts 62565 (normal mode: Thorim −30% health, no
Sif); hard up to ~151.4 s, normal from ~152 s (`--gauntlet`). Phase 2 starts only on a player's hit on Thorim from
above z 430, allowed once the Rune Giant dies. The arena squad holds the adds; the bot gauntlet squad (12, two
healers) pulls the lever, clears the corridor's two trash packs under the Runic Smash lanes, kills the Runic Colossus
(tanked ~4.4 yd south of him; Smash 62339, 3 s cast, 37k in a 10 yd frontal cone), the ramp's Honor Guards and
Acolyte and the Rune Giant (held at (2187.79, −432.78)), walks the balcony and hits him from `BALCONY_5`. No phase 2
by phase 1 + 5 min wipes the raid to the Lightning Orb. Phase 2 (Thorim 27.19 M): tanks hold him on the tank spot
(2110.75, −252.65), the waiting tank on the off-tank spot (2107.25, −252.65), a swap on every Unbalancing Strike
(+8 s, then every 20 s: `boss_thorim.cpp:523, 730-732`); he stands 4.5-4.8 yd off the tank spot; melee on a 3-slot
ring (r 8.8, slots at anchor +105/+180/+255°, his melee range 9.08), composed off a lit cone ≥60° apart and off the
anchor (R38 solves them together); ranged on 6 camp spots ≥11.6 yd apart with shelter rows from the Lightning Charge
cone (lit orb 4.5-5.3 s ahead); a camp bot mid-cast runs no AI until the cast ends (R36 breaks such casts). Chain
Lightning from +13 s every 15 s (cast to cast 12-170 ms past whole cycles; a seed on a pet casts nothing), 8 targets
at ×1.5 a hop, hop 8 yd (8.9 under Heroism), **players only**. Hard mode adds Sif: Volley (−50% speed), Frostbolt
(−65%), Blizzard (−65% in a zone; its bunny walks a fixed path at ~7 yd/s dropping a 10 s zone every 2 s) and Frost
Nova: she lands at ~+8.5, 34.5, 60.5, 86, 112, 137 … s, casts 2.5 s later, roots everyone within 15 yd for 6 s
4.8-5.2 s after the landing snapshot (all four Magic); the camp steps out of 16 yd for 6 s (R37), so the +34 s
landing's walks back start ~+40.4 s, against the chain cast at +41.4-41.7 s (R43). **His swing:** 1.5 s, each
Lightning Charge stack (one a cone, every 15 s from ~+16 s) +15% melee haste and damage, the tanks' slows hold him at
1.2x 90-98% of the time; only a parried white swing hastens him (`Unit::DealMeleeDamage`). Killing Spree puts a
rogue 3.3 yd behind him for 2.5 s. **Guardian taunts:** Spirit Wolves' Twin Howl 58857 spends his **taunt DR**
(0x80000); shared code (`b6ba65b80`) turns bot guardians' taunt autocasts off at the summon (`raid.guardiantaunt`).
**Cannot-reach:** a failed chase path flags his chase target and he evades every hit and taunt; a victim change keeps
the flag until a chase move dispatches or he casts Chain Lightning (boss doc).

**Gate.** From `e976e0bd8` Thorim's nodes and tick run only while he is `IN_PROGRESS`, but for the between-pulls rows
(nature resistance, aspect hold, fall rescue, follow-master reset); the per-bot stale reset is a fight-end reset.

**Rosters.** From window 34 every pool carries all eleven professions at 450 with their perks and enchants: compare
only windows from 35 on. Tanks: A paladin + DK, B warrior + bear, C paladin + bear. Four healers at 25 (user). Every
design has an enhancement shaman (Feral Spirit).

**Pace.** The banner flags a pull with over 10% of its time in snapshot gaps past 350 ms (w58-w66 none).

**What kills raids.** Hard mode at ilvl 226 is a race against the Lightning Charge ramp (his melee per second on a
tank grows (1 + 0.15 n)², n +1 every 15 s): the raid takes ~65-69 points of his health by +140 s (w66 A 66.1, B
65.0, C 64.9; w65 65.3, 67.6, 66.7), so a kill needs ~+200 s, and the tanks fall first: first tank death p50 A +137,
B +133, C +119 (w65 +172 (3 none), +150, +129; w63 +185, +139, +156), by his melee, then Unbalancing Strike: 10 of
w66's 24 first tank deaths were a holder struck at 36-63% (the swing before 15-18k, the strike 27-37k, max health
52-66k), 5 at the +107 s strike with his 7th stack (w63 4 of 23). After it his melee kills the raid. Deaths before
the first tank death, w66's 24 hard pulls, 65 (w65's 26, 54): Chain Lightning 24 (16), Lightning Charge 15 (13),
Volley 9 (12), Blizzard 7 (4), Thorim melee 3, Frost Nova 3 (2), Frostbolt 2 (3), Unbalancing Strike 1, Dark Rune
Warbringer 1. Raid DPS +0-100 s p50 126-130k. Normal mode: kills with 0-2 deaths.

**Compositions** (w66, build 8b01793b7 with R42 and lane AT's shared guardian taunt toggle; one pull per pool;
unstarved). Hard mode in 24, normal in 6 (B uld2, uld5, uld14, uld20; C uld3, uld9), all kills. Hard-mode kills: A 4
(uld13 4, uld19 15, uld22 22, uld25 9), B 0 of 6, C 0 of 8 (w65 A 5, B 0, C 2). Wipes: A uld1, uld4, uld7, uld10,
uld16, uld28 (2.6-35.1% left); B all six (2.4-42.8%); C all eight (0.3-21.2%).

**Open failures, ranked** (w66):
1. The race: tank attrition under the stack ramp, now earlier (C two builds running, A and B this build); strike
   deaths 10 of 24 first tank deaths; healer mana at +120 s 22-63%. Four healers stay. Q1 below.
2. Chain Lightning 24 before the first tank death; 9 from bots walking back from a Frost Nova step (R43).
3. Lightning Charge 15 and Volley 9 before the first tank death.
4. Late gauntlet: 6 of 30 normal (w65 4), B 4 of 10 (Colossus 33-35 s, Giant 37-54 s against A's medians 18.5 and
   28), which caps B at 6 of 10 under the done rule.
5. Late pickups after a phase 2 flag on a non-tank: uld1 +13.8 s, uld20 +9.4, uld19 +8.3, uld6 +7.5 (14-20k on
   non-tanks).
6. Blizzard 7, Frost Nova 3, Frostbolt 2 before the first tank death.
7. Phase 1 (all pulls): Runic Smash 5, Cleave 2, Iron Honor Guard 2.
8. Blizzard on the tanks (the user keeps the waiting tank there); self-res into hazards (shared res code); a
   healthstone use stops a walking bot (`UseItemAction` StopMoving, shared).

**Fixes in place** (round: fix — verdict):
- R1-R14: no DPS pick before Thorim is in combat; arena anchors once he is (user); lever from touching distance,
  lever wait; Giant walk once the Colossus doors open; Colossus from his 29-30 yd stop, squad gathered within 20 yd
  (user); Rune Giant hold; balcony walk; `RingBodyBridgesChain`; off-tank spot (user), only the tank he hits takes
  the tank spot; corridor packs one at a time; ring anchor at the tank spots' midpoint, `RelatchRingAnchor`; lane
  waypoints near y −360 — held.
- R15-R16: cannot-reach step; corridor flee hold, Revive Pet hold on Sif's clock — held.
- R17-R20: covered ring melee step out of Blizzard, `avoid aoe` off ring melee (user); swap within 8 yd of the tank
  spot; class taunts from past 8 yd held while he's loose, anchor exempt — held.
- R21-R22, R27-R28, R32: Blizzard step lead past the camp's and other slots' jump, 11 yd off the bunny's walk, never
  across the lit cone — held.
- R23-R24: camp cone step 45° off the cone; channels break in the lit cone; ring walks across the lit cone hold — held.
- R25: gauntlet healers trail 15 yd short of the leader — held.
- R26, R29, R33: camp walks for orb 1 or 2 past another slot's body and ring walks under the lit orb ending in another
  group's jump wait for the chain (user), capped at the predicted cast + 0.5 s — partly held.
- R30: `killing spree` held for ring bots outside 5.5-9.0 s after the lit stamp — held.
- R31: phase 2 walks re-issue once stalled 500 ms; the waiting tank holds its charges — held.
- R36: a lit orb breaks a camp bot's cast in the cone; a camp re-target clears its own booking — held.
- R37: ring side slots at ±105° (user); camp Frost Nova step with cast breaks (user) — held.
- R38: `ComposeRingSeparated` — held; Frost Nova step out of other groups' jump — mixed.
- R39-R40: the waiting tank holds only its white swings until its taunt (user) — held.
- R41: guardian taunt autocasts off, shared since lane AT (`b6ba65b80`) — held (w66 Twin Howls 0 in all 30, toggles
  in every pull, 2 short stretches on a pet).
- R42: the bot he is on steps for a stale cannot-reach flag — held (w66 no stretch held without losing health, 0 s
  naming someone he was not on).
- R43: a camp bot's walk back from its Frost Nova step waits for Chain Lightning when the chain would land mid-walk
  and the walk crosses another group's jump; `--frostnova` walk-back counts — pending.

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
- Bot tanks spend defensives from their class triggers only.
- 2026-11-25: camp walks for orb 1 or 2 past another slot's body wait for the chain (R26); ring walks and steps under
  the lit orb ending in another group's jump wait for the cast (R29; R33 moves the cap to the predicted cast).
- 2026-11-26 (answered twice): no fifth healer; keep 4 healers. Don't ask about a fifth healer again unless something
  new changes the picture.
- 2026-11-27: the ring's side slots at anchor ±105°; camp and healers within 16 yd of Sif's landing walk to 16+ yd
  before her Frost Nova, ring melee and tanks stay.
- 2026-11-28: the waiting tank holds only its auto-attack on Thorim until its taunt lands (R39-R40).
- 2026-11-28: the guardian taunt toggle lives in shared code for every raid (built by lane AT).
- 2026-11-28 (replaces 2026-11-24's "no end condition"): polished at 8 of 10 hard-mode kills per composition on one
  build, whatever the deaths (`thorim.py --summary` decides hard mode).

**Open questions:**
- Q1 (R43): healers top off the holder in the ~3 s before each predicted Unbalancing Strike from the +88 s strike on?
  Recommended yes.

## Round 43 (window 66: build 8b01793b7 with R42 and lane AT; window 65: build 3309198bf with R41)

**Data:** `window66-thorim.md` (session scratchpad `window66/window66/`); w66's 30 traces (epochs
1795894621-1795895477) with `--summary`, `--pettaunts`, `--gauntlet`, `--chains`, `--frostnova` (w65's too), uld23's
`--swings`; scratch in the session scratchpad `thorim_r43/` (w63-w66 per-composition aggregates, first tank deaths,
holder health at each strike, healer casts a minute, per-bot DPS, chain hops through walk-backs).

**Stop rules:** done rule (user, 2026-11-28): hard-mode kills A 4, B 0, C 0. Not polished.

**Per pull** (hard unless noted; kill or wipe, deaths, first tank death):
A: uld1 wipe 33 (+119), uld4 wipe 31 (+107), uld7 wipe 33 (+127), uld10 wipe 33 (+177), uld13 kill 4 (+159), uld16
wipe 32 (+107), uld19 kill 15 (+193), uld22 kill 22 (+147), uld25 kill 9 (+147), uld28 wipe 33 (+107).
B: uld2 normal kill 2, uld5 normal kill 1, uld8 wipe 31 (+207), uld11 wipe 29 (+151), uld14 normal kill 1, uld17
wipe 28 (+113), uld20 normal kill 1, uld23 wipe 30 (+115), uld26 wipe 31 (+127), uld29 wipe 30 (+139).
C: uld3 normal kill 0, uld6 wipe 32 (+121), uld9 normal kill 0, uld12 wipe 32 (+179), uld15 wipe 32 (+165), uld18
wipe 32 (+107), uld21 wipe 31 (+120), uld24 wipe 31 (+119), uld27 wipe 32 (+116), uld30 wipe 31 (+108).

**R42 verdict:** no stretch held without losing health in any pull (w65 uld16 39 s); 0.0 s of any flag naming
someone he was not on; 4 flags (uld1 7.1 s, uld20 6.2, uld19 2.4, uld6 2.0), all on his victim at the pickup; step
moves 0. Held. **Lane AT:** `raid.guardiantaunt` toggles (Spirit Wolf Leap, Twin Howl off) 4-6 in all 30; Twin Howl
casts 0 in both phases (w65 23); stretches on a pet 2 (uld18 3.5 s, uld22 1.6 s). Held.

**The race** (hard pulls, w63 → w64 → w65 → w66): first tank death p50 A +185 → +168 → +172 → +137, B +139 → +155 →
+150 → +133, C +156 → +168 → +129 → +119; health by +140 s A 69.5 → 68.8 → 65.3 → 66.1, B 66.2 → 67.8 → 67.6 → 65.0,
C 65.2 → 66.5 → 66.7 → 64.9; heal casts on tanks a minute A 45.6 → 40.3, B 44.5 → 38.8 (w65 → w66), dispels flat.
Strike deaths: uld4 50%, uld16 55%, uld28 63% (A), uld18 36%, uld30 43% (C) at +107 s; uld7, uld22, uld25, uld26 at
+127-147 s; uld8 +207 s. uld16 (`603_132`): the DK at 77% took 17.9k at 4:52.50, his 7th charge 4:52.50, the strike
27.4k at 4:53.44 on 42.6%. Not a bug; Q1.

**Failure picked: Chain Lightning before the first tank death (24, the top mechanic there), through the Frost Nova
walk back.** 12 of the 24 at the +42 s chain in 5 pulls. The step's window ends 6 s after the landing scan
(`ThorimFrostNova.cpp:162-167`), so the +34 s landing's steppers set off home at ~+40.4 s; the chain's cast starts
at +41.4-41.7 s in 26 of 54 hard pulls (w65-w66), landing ~0.5 s later; walks back p50 1.65 s, p90 5.4 s.
`ThorimFrostNovaStep` (`:177-211`) returned `none` and nothing held the walk. uld16 +42.0 s: two R4 bots, then
Uldkad and Uldkap walking from their steps back to R6 between R4 and R5 (`none` 3:47.63, 3:47.94; chain 3:48.60),
then the two R5 bots, dead at hops 5-6 (26.8k, 26.9k); uld18 (`603_137`) 8 hops through bots walking back to R1 and
R2, 4 dead; uld11, uld7 alike. New `--frostnova` counts before the first tank death: w66 480 walks back, 13 chain
hits on bots still walking, 9 dead; w65 659, 3, 0 (the seed's luck; same exposure). A bug: R38 keeps the step out
of other groups' jumps and R26 holds camp walks past another slot's body for the chain (user); the walk back did
neither.

**Fix** (Thorim files only): `ThorimFrostNovaWalkBackHeld` (`ThorimFrostNova.cpp`): once the window ends, a bot
that stepped for this landing, within 3 yd of its step, still and unrooted, stays (`thorim.novastep` = `wait`) while
the chain would land before its walk ends (run speed + 0.5 s, at most 3 s), the walk passes within the jump of a
floor body outside its camp spot (`ThorimCampWalkBridgesChain`, now exported) and the step does not, and the step is
in no zone or lit cone; one decision per landing. `ThorimChainLightningLandsWithin` (`ThorimLightning.cpp`): a cast
bar, else the last cast start plus whole 15 s cycles (0.5 s slack) plus its cast time. 10 and 25, hard mode (no Sif
in normal); a real player walks his own way and counts as a body. Reader `--frostnova` walk-back counts with a test;
boss doc § Hard mode.

**Next window should show** (hard pulls, `--frostnova` before the first tank death): `wait` walk-backs at the +34 s
landing in most pulls; chain hits on bots still walking back down to the stacked-step cases (w66 13, 9 dead: a
replay of the fix holds uld16's 2, uld18's 1 and uld7's 5, with 8 of the 9 deaths, not uld11's 4 and uld12's 1,
whose steps stood in another camp spot's jump, uld11's slot 0 and 1 steps 1.8 yd apart); Chain Lightning deaths
there under 24; no new cone or Blizzard hits on held bots (`--shelters`, `--blizzard`).

**Seen, not picked:** B's late gauntlet (rank 4); late pickups (rank 5); uld1's +42 s chain through healers walking
to `slot 5 orb 0 step` (orb 0, outside R26's orbs); bears cast no Survival Instincts or Frenzied Regeneration in the
30 s before dying (class triggers, shared).

**Questions:**
- Q1 (plan, Thorim only): Unbalancing Strike lands every 20 s from +8 s, predictable to ~0.1 s, and 10 of 24 first
  tank deaths this window were the holder struck at 36-63%: the swing before (15-18k) plus the strike (27-37k) kill a
  52-66k tank below ~65%. Should healers put the holder first in the ~3 s before each predicted strike from the
  +88 s one on, the struck tank second? It moves healing they already cast, no new cooldowns, but it is a healing
  assignment. Recommended: yes.

**Shared code touched:** none (Thorim files, the Thorim reader and its test, the boss doc).
