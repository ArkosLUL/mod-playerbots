# Thorim polish log (25-man hard mode)

Reader: `tools/botobs/bosses/thorim.py` (`--deaths`, `--phase2`, `--blizzard`, `--chains`, `--shelters`,
`--ringcone`, `--colossus`, `--chainwait`, `--ringwait`, `--chaintiming`, `--reaction`, `--frostnova`, `--spree`,
`--stalled`, `--drift`, `--swings`, `--gauntlet`, `--pettaunts`; the banner flags a starved server; `raidtest.py
report` runs `--summary` on every counted pull). Rounds 1-41: `history/thorim.md`.

## State

**Fight model.** The start pack (a mock fight in the arena) dies first; Sif casts Touch of Dominion 62507 20 s after
its last death, and phase 2 must start within ~150 s of that or she casts 62565 (normal mode: Thorim −30% health, no
Sif); hard up to ~151.4 s, normal from ~152 s (`--gauntlet`). Phase 2 starts only on a player's hit on Thorim from
above z 430, allowed once the Rune Giant dies. The arena squad holds the adds; the bot gauntlet squad (12, two
healers) pulls the lever, clears the corridor's two trash packs under the Runic Smash lanes, kills the Runic Colossus
(the leader tanks him ~4.4 yd south of him; Smash 62339, a 3 s cast, 37k in a 10 yd frontal cone), the ramp's Honor
Guards and Acolyte and the Rune Giant (held at (2187.79, −432.78)), walks the balcony and hits him from `BALCONY_5`.
No phase 2 by phase 1 + 5 min wipes the raid to the Lightning Orb. Segment medians (w63): pull to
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
**His swing:** 1.5 s, each Lightning Charge stack (one a cone, every 15 s from ~+16 s) +15% melee haste and damage,
the tanks' slows hold him at 1.2x 90-98% of the time, so gaps run 1.8 / (1 + 0.15 n) s. Only a parried white swing
hastens him (`Unit::DealMeleeDamage`), never a special attack: parry-cut gaps (under 0.8 of the hasted swing) 3.3%
with ring melee in his front arc under 15% of the time, 8.3% at 25%+ (w63-w65). Killing Spree puts a rogue 3.3 yd
behind him for 2.5 s. **Guardian taunts:** Spirit Wolves' Twin Howl 58857 spends his **taunt DR** (0x80000); shared
code (`b6ba65b80`) turns bot guardians' taunt autocasts off at the summon (`raid.guardiantaunt`). **Cannot-reach:**
a failed chase path flags his chase target and he evades every hit and taunt, then regenerates; a victim change
keeps the flag until a chase move dispatches or he casts Chain Lightning (boss doc).

**Gate.** From `e976e0bd8` (w63) Thorim's nodes and tick run only while he is `IN_PROGRESS`, but for the
between-pulls rows (nature resistance, aspect hold, fall rescue, follow-master reset); the per-bot stale reset is a
fight-end reset (`70379252c`).

**Rosters.** From window 34 every pool carries all eleven professions at 450 with their perks and enchants: compare
only windows from 35 on. Tanks: A paladin + DK, B warrior + bear, C paladin + bear (bear or DK as corridor tank).
Four healers at 25 (user). Every design has an enhancement shaman (Feral Spirit).

**Pace.** The banner flags a pull with over 10% of its time in snapshot gaps past 350 ms (w58-w65 none).

**What kills raids.** Hard mode at ilvl 226 is a race against the Lightning Charge ramp (his melee per second on a
tank grows (1 + 0.15 n)², n +1 every 15 s): the raid takes ~65-68 points of his health by +140 s (w65 A 65.3, 67.9
without uld16's lockout, B 67.6, C 66.7; w64 68.8, 67.8, 66.5), so a kill needs ~+200 s, and the tanks fall first:
first tank death p50 A +184 (3 of 10 none), B +150, C +129 (w64 +169, +155, +168), by Thorim's melee mostly, then
Unbalancing Strike. After it Thorim's melee kills the raid. Deaths before the first tank death, w65's 26 hard pulls,
54 (w64's 28, 71): Chain Lightning 16 (25), Lightning Charge 13 (22), Volley 12 (7), Blizzard 4 (8), Frostbolt 3
(3), Frost Nova 2 (3), Dark Rune Champion 2, Unbalancing Strike 1 (2), Thorim melee 1 (1). Normal mode: kills with
0-1 deaths.

**Compositions** (w65, build 3309198bf with R41's Thorim-only guardian taunt toggle; one pull per pool; unstarved).
Hard mode in 26, normal in 4 (B uld2, uld17; C uld6, uld18), all kills. Hard-mode clean kills: A 4 (uld4 1, uld13
1, uld22 0, uld28 4), B 0, C 2 (uld21 5, uld27 4): 6 of 26 (w64 3 of 28). Other hard kill A uld7 21 (hard kills A
5/10, B 0/8, C 2/8). Wipes: A uld1, uld10, uld16, uld19, uld25 (1.1-27.6% left); B all eight (3.3-30.4%);
C uld3, uld9, uld12, uld15, uld24, uld30 (1.0-25.6%).

**Open failures, ranked** (w65):
1. The race: tank attrition under the stack ramp and healer mana (mana at +120 s A 37%, B 28, C 41; w64 38, 30,
   46); B 0 hard kills in w63-w65. Four healers stay.
2. Cannot-reach lockouts (R42): uld16, 39 s without damage, 97 → 100%.
3. Chain Lightning 16 before the first tank death: no cluster.
4. Lightning Charge 13 and Volley 12 (C 7) before the first tank death.
5. Late gauntlet: 4 of 30 normal mode (w64 2); Touch of Dominion to phase 2 p50 140.8 s (142.7). uld6 lever to
   Colossus 99.8 s: a corridor Iron Ring Guard sat at 100% on a felguard for 30 s (the cannot-reach evade, unprobed
   on corridor mobs).
6. Blizzard 4, Frostbolt 3, Frost Nova 2 before the first tank death.
7. Phase 1 (all pulls): Runic Smash 4, Colossus Smash 1.
8. Blizzard on the tanks (~23% of their intake; the user keeps the waiting tank there); self-res into hazards (shared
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
- R36: a lit orb breaks a camp bot's cast in the cone; a camp re-target clears its own booking — held (w60).
- R37: ring side slots at ±105° (user) — front-half melee fell in w61; camp Frost Nova step with cast breaks (user)
  — held (near-rooted 456 → 70 → 61).
- R38: `ComposeRingSeparated` solves held slots together — held (casts with two slots under 60° 67 → 2, slot-to-slot
  chain deaths 18 → 7); Frost Nova step out of other groups' jump — mixed (camp hops through a stepper w62 7, w63 3).
- R39: the waiting tank holds white swings on him until its taunt (user); reader `--swings` — held (melee started 0
  in every hold, w63 and w64).
- R40: the waiting tank's weapon strikes back, `melee` and on-next-swing strikes held (user) — held (w64: B and C
  +1.5 points by +140 s, first tank death 12-18 s later; A no gain).
- R41: bot guardians' taunt autocasts off (shared code since lane AT, `b6ba65b80`); reader `--pettaunts` — held
  (w65 phase 2 Twin Howls 127 → 23, stretches on a pet 101 → 15).
- R42: the bot he is on steps for his cannot-reach flag, whoever it names; reader `untouchable` splits the stale
  flag — pending.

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
- 2026-11-28: the guardian taunt toggle lives in shared code for every raid (R41 Q1; built by lane AT).
- 2026-11-28, ending "no end condition": polished at 8 of 10 hard-mode kills per composition on one build,
  whatever the deaths (`thorim.py --summary` decides hard mode).

**Open questions:** none.

## Round 42 (window 65: build 3309198bf with R41; window 64: build 75bd5a0f4 with R40)

**Data:** `window65-thorim.md` (session scratchpad `window65/window65/`); w65's 30 traces (epochs
1795887063-1795887332), w64's and w63's 30 each with `--summary`, `--pettaunts`, `--swings`, `--gauntlet`; scratch
in the session scratchpad `thorim_r42/` (per-composition aggregates, his health lost by +60/+100/+140 s from the
snapshots, unhurt mobs under attack, Thorim and the tanks through uld16's lockout).

**Pace:** unstarved (no pull flagged).

**Stop rules:** waived for Thorim (user, 2026-11-24). Hard-mode clean kills A 4, B 0, C 2 (the report's 4/2/4
counts uld2, uld17, uld6 and uld18, normal mode). Not polished.

**Per pull** (hard unless noted; kill or wipe, deaths, first tank death):
A: uld1 wipe 33 (+157), uld4 kill 1 (none), uld7 kill 21 (+197), uld10 wipe 33 (+107), uld13 kill 1 (none), uld16
wipe 32 (+173), uld19 wipe 32 (+196), uld22 kill 0 (none), uld25 wipe 32 (+172), uld28 kill 4 (+170).
B: uld2 normal kill 1, uld5 wipe 30 (+114), uld8 wipe 30 (+155), uld11 wipe 29 (+141), uld14 wipe 31 (+159), uld17
normal kill 0, uld20 wipe 31 (+146), uld23 wipe 30 (+159), uld26 wipe 30 (+154), uld29 wipe 30 (+135).
C: uld3 wipe 32 (+121), uld6 normal kill 0, uld9 wipe 32 (+136), uld12 wipe 32 (+168), uld15 wipe 31 (+107), uld18
normal kill 0, uld21 kill 5 (+168), uld24 wipe 32 (+115), uld27 kill 4 (+189), uld30 wipe 31 (+122).

**R41 verdict** (Twin Howl on Thorim; all 30 pulls, same reader on w64): `thorim.guardiantaunt` notes in every pull
(3-6); phase 2 Twin Howls 127 → 23 (0-3 a pull, one per summon), stretches on a pet or guardian 101 → 15, none over
5 s before the first tank death (w64 3; longest 4.7 s, uld1 +14.8, a summon's first howl, which lane AT now turns
off too); Thorim on a non-tank with a tank up, hard pulls, A 94 → 50 s, B 86 → 31, C 152 → 84; unanswered strikes
23 → 16. A's first tank death +169 → +184 (none 1 → 3); health by +140 s B 67.8 → 67.6, C 66.5 → 66.7, A 68.8 →
65.3 (67.9 without uld16). Held. C's earlier first tank death (+168 → +129) is one build.

**Failure picked: the race (rank 1), through its largest single loss this window, uld16's cannot-reach lockout.**
`603_150` (A, wipe at 27.6%): his health 97.0% at +17 s, 100% from +24 to +56.8 s, nothing landed on him for 39 s
(`--phase2`: held without losing health +17.2..+56.8 s; raid dealt 0.7 points by +60 s against 24.3-29.4 in A's
other pulls). Trace: 0.1 s after the paladin holder Uldkaa's pickup taunt (Hand of Reckoning 2:57.09; its damage
half 67485 fired, so he was off Uldkaa), the DK waiting tank Uldkam's swap taunt (`thorim unbalancing strike swap
action` OK 2:57.19) took him at 2:57.26 (Thorim moving, 3.9 yd); `thorim.unreach` = Uldkam at 2:57.49; by 2:58.00,
no taunt since, he was back on Uldkaa and stood at (2115.6, −256.7), 6.3 yd off Uldkaa on the tank spot, unmoving
to 3:37.2, while the flag still named Uldkam to 3:36.91, 130 ms after his next Chain Lightning cast (3:36.78, 500 ms
cast; none since 2:51.6, two skipped). Uldkam made 26 `thorim unreachable step action` moves, 0 by his victim.
Cause: core `ChaseMovementGenerator::SetNewTarget` (`TargetedMovementGenerator.cpp:75-80`) retargets his chase
without clearing the flag; `DoUpdate` clears it only on a root or stun, a lost target or a cast (`:230-237`), a
chase move ending (`:283-309`) or a dispatched path (`:194`), and Uldkaa stood inside his 8.25 yd stop distance, so
nothing re-pathed; `IsEvadingAttacks` (`Creature.h:138`) is any flag.
`ThorimUnreachableBy` (`ThorimTanks.cpp:206-226`) stepped only the bot the flag named. A bug: R15 meant the flag's
step to re-path his chase, which only his victim's move does.

**Fix** (Thorim files only): `ThorimUnreachableBy` returns him for the bot he is on, once any flag has stood
`ULDUAR_THORIM_UNREACH_GRACE_MS`, whoever it names; a named bot he is not on no longer steps. A fresh flag names
his victim anyway (`HasLostTarget` clears it otherwise), so R15's case is unchanged. The step (11.75 yd from his
centre) takes the holder past 8.25, his chase dispatches, the flag clears, and the positioning row walks it back.
10 and 25, normal and hard; a real player holding him steps himself. Reader: `untouchable` adds the seconds the
flag named someone he was not on and the step moves by his victim, with a test; boss doc § A failed chase path,
lesson in `docs/engine/raid-mechanics-lessons.md` § Range and reach.

**Next window should show** (hard pulls): no held-without-losing-health stretch over 5 s in phase 2; any span with
seconds naming someone he was not on followed within ~1.5 s by a step move by his victim and the flag back to 0
within ~2 s of it; no step moves except by his victim.

**Seen, not picked:** uld6's corridor guard on a felguard (rank 5; a pet's owner would have to move the pet);
Hand of Sacrifice deaths 2 (uld14, uld20; Yogg has its own fix, `94c3ef996`); parry-cut 16-21% in uld23, uld25,
uld30 with ring melee in his front arc 27-33% (rank 1, the cone-off slots); Volley 7 before the first tank death in C;
uld16's pickup and swap taunts 0.1 s apart (2:57.09, 2:57.19), two of his taunt DR steps for one swap.

**Questions:** none.

**Shared code touched:** none (Thorim files, the Thorim reader and its test, the boss doc, the reach lesson).
