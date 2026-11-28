# Thorim polish log (25-man hard mode)

Reader: `tools/botobs/bosses/thorim.py` (`--deaths`, `--phase2`, `--blizzard`, `--chains`, `--shelters`,
`--ringcone`, `--colossus`, `--chainwait`, `--ringwait`, `--chaintiming`, `--reaction`, `--frostnova`, `--spree`,
`--stalled`, `--drift`, `--swings`, `--strikes`, `--gauntlet`, `--pettaunts`; the banner flags a starved server;
`raidtest.py report` runs `--summary` on every counted pull). Rounds 1-43: `history/thorim.md`.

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
(instant, a 15 s debuff; +8 s, then every 20 s ±0.6 s: `boss_thorim.cpp:523, 730-732`); he stands 4.5-4.8 yd off
the tank spot; melee on a 3-slot ring (r 8.8, slots at anchor +105/+180/+255°, his melee range 9.08), composed off a
lit cone ≥60° apart and off the anchor (R38 solves them together); ranged on 6 camp spots ≥11.6 yd apart with
shelter rows from the Lightning Charge cone (lit orb 4.5-5.3 s ahead); a camp bot mid-cast runs no AI until the cast
ends (R36 breaks such casts). Chain Lightning from +13 s every 15 s (cast to cast 12-170 ms past whole cycles; a seed
on a pet casts nothing), 8 targets at ×1.5 a hop, hop 8 yd (8.9 under Heroism), **players only**. Hard mode adds
Sif: Volley (−50% speed), Frostbolt (−65%), Blizzard (−65% in a zone; its bunny walks a fixed path at ~7 yd/s
dropping a 10 s zone every 2 s) and Frost Nova: she lands at ~+8.5, 34.5, 60.5, 86, 112, 137 … s, casts 2.5 s
later, roots everyone within 15 yd for 6 s 4.8-5.2 s after the landing snapshot (all four Magic); the camp steps out
of 16 yd for 6 s (R37), and a walk back that would cross another group's jump as the chain lands waits (R43).
**His swing:** 1.5 s, each Lightning Charge stack (one a cone, every 15 s from ~+16 s) +15% melee haste and damage,
the tanks' slows hold him at 1.2x 90-98% of the time; only a parried white swing hastens him
(`Unit::DealMeleeDamage`). Killing Spree puts a rogue 3.3 yd behind him for 2.5 s. **Guardian taunts:** Spirit
Wolves' Twin Howl 58857 spends his **taunt DR** (0x80000); shared code (`b6ba65b80`) turns bot guardians' taunt
autocasts off at the summon (`raid.guardiantaunt`). **Cannot-reach:** a failed chase path flags his chase target
and he evades every hit and taunt; a victim change keeps the flag until a chase move dispatches or he casts Chain
Lightning (boss doc).

**Gate.** From `e976e0bd8` Thorim's nodes and tick run only while he is `IN_PROGRESS`, but for the between-pulls rows
(nature resistance, aspect hold, fall rescue, follow-master reset); the per-bot stale reset is a fight-end reset.

**Rosters.** From window 34 every pool carries all eleven professions at 450 with their perks and enchants: compare
only windows from 35 on. Tanks: A paladin + DK, B warrior + bear, C paladin + bear. Four healers at 25 (user). Every
design has an enhancement shaman (Feral Spirit).

**Pace.** The banner flags a pull with over 10% of its time in snapshot gaps past 350 ms (w58-w67 none).

**What kills raids.** Hard mode at ilvl 226 is a race against the Lightning Charge ramp (his melee per second on a
tank grows (1 + 0.15 n)², n +1 every 15 s): the raid takes ~65-71 points of his health by +140 s (w67 A 70.8, B
65.0, C 66.0; w66 66.1, 65.0, 64.9), so a kill needs ~+190-200 s, and the tanks fall first: first tank death p50 A
+154, B +121, C +167 (w66 +137, +133, +119), w67's 28 hard pulls by his melee 17, Unbalancing Strike 6, Lightning
Charge 2, Blizzard 2, Volley 1. Strikes on tanks from +85 s (`--strikes`): w67 121, 15 killed a holder struck at
14-80%, the struck at the hit p50 92%, 27% of healer casts in the 3 s before aimed at him (R44 targets this); before
+85 s none killed. After the tanks his melee kills the raid. Deaths before the first tank death, w67's 28 hard
pulls (w66's 24): Chain Lightning 35 (24), Lightning Charge 12 (15), Volley 12 (9), Blizzard 5 (7), Thorim melee 4
(3), Frostbolt 3 (2), Frost Nova 2 (3), Dark Rune Warbringer 1 (1). Raid DPS +0-100 s p50 126-130k (w66). Normal
mode: kills with 0-2 deaths.

**Compositions** (w67, build e2c25d67a with R43; one pull per pool; unstarved). Hard mode in 28, normal in 2 (B
uld26, C uld6), both kills. Hard-mode kills: A 7 (uld1 2, uld4 3, uld7 17, uld10 25, uld16 6, uld25 3, uld28 2), B 0
of 9, C 3 (uld9 17, uld15 11, uld21 5) (w66 A 4, B 0, C 0). Wipes: A uld13, uld19, uld22 (4.3-9.4% left); B all
nine (5.2-44.9%); C uld3, uld12, uld18, uld24, uld27, uld30 (0.6-33.1%).

**Open failures, ranked** (w67):
1. The race: tank attrition under the stack ramp; B's tanks fall first (+121 s p50, 0 hard kills two builds
   running). Strike kills 15 of 121 strikes on tanks from +85 s; R44 puts the holder first before them (user).
2. Chain Lightning 35 before the first tank death (1.25 a pull, w66 1.0); none through Frost Nova walk-backs now.
3. Volley 12 (C 10) and Lightning Charge 12 before the first tank death.
4. Late gauntlet (w66: 6 of 30 normal, B 4); w67 only uld26 and uld6 normal.
5. Late pickups after a phase 2 flag on a non-tank (w66: uld1 +13.8 s, uld20 +9.4, uld19 +8.3, uld6 +7.5).
6. Blizzard 5, Frostbolt 3, Frost Nova 2 before the first tank death.
7. Phase 1 (w67, all pulls): Runic Smash 2, Impale 1, Dark Rune Warbringer 1.
8. Blizzard on the tanks (the user keeps the waiting tank there); self-res into hazards (shared res code); a
   healthstone use stops a walking bot (`UseItemAction` StopMoving, shared); bears cast no Survival Instincts or
   Frenzied Regeneration in the 30 s before dying (class triggers, shared).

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
- R41: guardian taunt autocasts off, shared since lane AT (`b6ba65b80`) — held.
- R42: the bot he is on steps for a stale cannot-reach flag — held.
- R43: a camp bot's Frost Nova walk back waits for Chain Lightning when the chain would land mid-walk and the walk
  crosses another group's jump — held (w67 before the first tank death: chain hits on walkers 4, dead 0, against
  w66 13, 9; 15 waits, 4 at the +34 s landing).
- R44: healers put the holder first in the 3 s before each strike from +85 s (user) — pending.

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
- 2026-11-29 (R43 Q1, yes): healers put the tank holding Thorim first for ~3 s before each Unbalancing Strike, from
  the +88 s strike on as asked (R44).

**Open questions:** none.

## Round 44 (window 67: build e2c25d67a with R43; window 66: build 8b01793b7 with R42 and lane AT)

**Data:** `window67-thorim.md` (session scratchpad `window67/window67/`); w67's 30 traces (epochs
1795904674-1795904896) with `--summary`, `--frostnova`, `--deaths`, `--gauntlet` and the new `--strikes`; scratch in
the session scratchpad `thorim_r44/` (strike rows with holder health 3 s before, heal casts by target in the window,
per-composition strike totals, R43 walk-back totals, per-pull race figures).

**Stop rules:** done rule (user, 2026-11-28): hard-mode kills A 7, B 0, C 3 of 10. Not polished. Stuck: no failure
picked three rounds running (R42 cannot-reach, R43 walk-back chains, R44 strikes).

**Per pull** (hard unless noted; kill or wipe, deaths, first tank death):
A: uld1 kill 2 (+155), uld4 kill 3 (+181), uld7 kill 17 (+135), uld10 kill 25 (+155), uld13 wipe 32 (+137), uld16
kill 6 (+127), uld19 wipe 32 (+181), uld22 wipe 32 (+152), uld25 kill 3 (+154), uld28 kill 2 (+169).
B: uld2 wipe 31 (+127), uld5 wipe 31 (+116), uld8 wipe 31 (+122), uld11 wipe 31 (+127), uld14 wipe 31 (+121),
uld17 wipe 30 (+87), uld20 wipe 31 (+103), uld23 wipe 31 (+120), uld26 normal kill 1, uld29 wipe 30 (+167).
C: uld3 wipe 30 (+167), uld6 normal kill 0, uld9 kill 17 (+187), uld12 wipe 32 (+122), uld15 kill 11 (+191), uld18
wipe 32 (+167), uld21 kill 5 (+177), uld24 wipe 32 (+155, 0.6% left), uld27 wipe 32 (+151), uld30 wipe 32 (+110).

**R43 verdict** (`--frostnova`, hard pulls, before the first tank death): walks back 666, held for the chain 15 (4 at
the +34 s landing, C only), chain hits on bots still walking 4, dead 0 (w66 480, 13, 9; w65 659, 3, 0). Held: the
deaths it targeted stopped, though few walks needed the hold. Chain Lightning before the first tank death rose to 35
in 28 pulls (w66 24 in 24), none through a walk back.

**Failure picked: tank attrition at Unbalancing Strike (rank 1), the user's Q1.** 15 of w67's 121 strikes on tanks
from +85 s killed the holder (A 6 of 52, B 6 of 26, C 3 of 43), struck at 14-80% of 45-61k for 20-47k; 6 of the 28
first tank deaths. Healers were on others: of 2473 healer casts started in the 3 s before those strikes, 656 (27%)
aimed at the holder (scratch per strike: 603_181 +147.5 s Uldcab 82.6% three seconds out, 49.6% at the hit, 11 of 22
casts on him; 603_172 +187.5 s Uldmaa 72.9% to 35.9%, 0 of 20; 603_160 +107.2 s Uldoaa 100% to 50.0%, 7 of 21).
Before +85 s no strike killed (the struck at p50 90-100%). Plan change answered yes by the user (Q1, 2026-11-29).

**Fix** (Thorim files only): `ThorimTickUnbalancingStrike` (new `ThorimHealing.cpp`, from the tick) times the last
strike off its 15 s debuff on any group member (max duration less the remaining), a new strike once 5 s past the
last; the next is whole 20 s periods on, the window open from 3 s before to 1 s past, so a killing or missed strike
still predicts. `ThorimStrikeHealTarget`: a bot healer above critical health, the window open, the predicted strike
at +85 s or later on the phase 2 clock, Thorim's victim a tank under 95% within heal range and sight
(`thorim.strikeheal` holder/free). `thorim strike heal action` at `ACTION_CRITICAL_HEAL + 12` (above every class heal,
below `ACTION_RAID` movement): Power Word: Shield when he has none and no Weakened Soul, then the first
`CastRaidThroughputHeal` heal whose cast lands before the strike, then any; in a camp or ring chain wait only
instants, as `ThorimChainWaitCastHoldMultiplier` holds for cast actions. 10 and 25, normal and hard; a real player
holder is healed the same, a real player healer heals as he likes. The waiting tank ("struck tank second" in Q1)
keeps the generic lowest-health pick. Reader `--strikes` and a `strikes` line in `--phase2` (the summary), with
tests; boss doc § "Somebody has to hold the boss" and § "What a trace answers".

**Next window should show** (hard pulls, `--strikes` / the summary's `strikes` line, strikes on tanks from +85 s):
healer casts in the 3 s before aimed at the holder well above w67's 27% (656 of 2473), `strike heal on` 2-4 healers
p50; the struck at the hit above w67's p50 92% and kills under w67's 15 of 121; Unbalancing Strike first tank deaths
under 6 of 28 and the first tank death later than A +154, B +121, C +167. Watch Chain Lightning deaths before the
first tank death (35): w67's chains land at ~+87, 102, 117 … s, so the +88 and +148 s windows open as a chain lands
and the +108 and +168 s ones ~2 s after one (w67, all 30 pulls' strikes from +85 s: 20 within 0.5 s after a
landing, 30 ~5 s after one).

**Seen, not picked:** B's tanks fall first (+121 s p50; warrior + bear); Volley 10 before the first tank death in C;
uld24 wiped at 0.6%.

**Questions:** none.

**Shared code touched:** none (Thorim files, the Thorim reader and its test, the boss doc).
