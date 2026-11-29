# Thorim polish log (25-man hard mode)

Reader: `tools/botobs/bosses/thorim.py` (`--deaths`, `--phase2`, `--blizzard`, `--chains`, `--shelters`,
`--ringcone`, `--colossus`, `--chainwait`, `--ringwait`, `--chaintiming`, `--reaction`, `--frostnova`, `--spree`,
`--stalled`, `--drift`, `--swings`, `--strikes`, `--holderheals`, `--gauntlet`, `--pettaunts`; the banner flags a
starved server; `raidtest.py report` runs `--summary` on every counted pull). Rounds 1-44: `history/thorim.md`.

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
Sif: Volley (−50% speed, 4 s), Frostbolt (−65%, 4 s), Blizzard (−65% in a zone; its bunny walks a fixed path at ~7
yd/s dropping a 10 s zone every 2 s) and Frost Nova: she lands at ~+8.5, 34.5, 60.5, 86, 112, 137 … s, casts 2.5 s
later, roots everyone within 15 yd for 6 s 4.8-5.2 s after the landing snapshot (all four Magic); the camp steps out
of 16 yd for 6 s (R37), and a walk back that would cross another group's jump as the chain lands waits (R43).
**His swing:** 1.5 s, each Lightning Charge stack (one a cone, every 15 s from ~+16 s) +15% melee haste and damage,
the tanks' slows hold him at 1.2x 90-98% of the time; only a parried white swing hastens him
(`Unit::DealMeleeDamage`). Killing Spree puts a rogue 3.3 yd behind him for 2.5 s. **Guardian taunts:** Spirit
Wolves' Twin Howl 58857 spends his **taunt DR** (0x80000); shared code (`b6ba65b80`) turns bot guardians' taunt
autocasts off at the summon (`raid.guardiantaunt`). **Cannot-reach:** a failed chase path flags his chase target
and he evades every hit and taunt; a victim change keeps the flag until a chase move dispatches or he casts Chain
Lightning (boss doc). **Healer priorities:** class dispels outrank every non-emergency heal (Cleanse 51-52, Dispel
Magic 40-41, critical heals 30-37), Cleanse also R44's strike heal 42.

**Gate.** From `e976e0bd8` Thorim's nodes and tick run only while he is `IN_PROGRESS`, but for the between-pulls rows
(nature resistance, aspect hold, fall rescue, follow-master reset); the per-bot stale reset is a fight-end reset.

**Rosters.** From window 34 every pool carries all eleven professions at 450 with their perks and enchants: compare
only windows from 35 on. Tanks: A paladin + DK, B warrior + bear, C paladin + bear. Healers: A holy paladin, disc,
resto shaman, resto druid; B holy paladin, disc, resto shaman, holy priest; C disc, resto shaman, holy priest, resto
druid (four at 25, user). Every design has an enhancement shaman (Feral Spirit).

**Pace.** The banner flags a pull with over 10% of its time in snapshot gaps past 350 ms (w58-w68 none counted).

**What kills raids.** Hard mode at ilvl 226 is a race against the Lightning Charge ramp (his melee per second on a
tank grows (1 + 0.15 n)², n +1 every 15 s): the raid takes ~65-69 points of his health by +140 s (w68 A 68.7, B
64.6, C 68.3; w67 70.8, 65.0, 66.0), so a kill needs ~+190-200 s, and the tanks fall first: first tank death p50 A
+179, B +119, C +120 (w67 +154, +121, +167). In B and C the bear falls first in 11 of 13 hard pulls (+115-122 s):
held, it takes 5.8-6.1k/s of his melee (0.48 landed swings/s, no parry or block) against warrior 3.9k, paladin
4.1-4.9k, DK 6.2k (with Death Strike). w68's 19 first tank deaths: his melee 14, Unbalancing Strike 2, one each
Frostbolt, Blizzard, Lightning Charge. With the holder under 50% (+15 s to the first tank death) healers cast 48% on
him and 19% dispels (B 26%, holy paladins 44%): R45 targets this. After the tanks his melee kills the raid. Deaths
before the first tank death, w68's 22 hard pulls (w67's 28): Chain Lightning 16 (35), Lightning Charge 11 (12),
Blizzard 6 (5), Volley 4 (12), Thorim melee 3 (4), Frostbolt 3 (3), Unbalancing Strike 1, Whirlwind 1. Normal mode:
kills with 0-3 deaths.

**Compositions** (w68, build 1c6935688 with R44; one pull per pool; unstarved). Hard mode in 22, normal in 8 (A
uld10; B uld11, uld26; C uld3, uld15, uld18, uld24, uld27), all kills. Hard-mode kills: A 6 (uld1 2, uld4 0, uld7 0,
uld13 3, uld16 2, uld19 18), B 0 of 8, C 2 (uld9 3, uld30 7) (w67 A 7, B 0, C 3). Wipes: A uld22, uld25, uld28
(7.2-25.8% left); B all eight (6.0-37.8%); C uld6, uld12, uld21 (0.5-21.9%).

**Open failures, ranked** (w68):
1. The race: tank attrition under the stack ramp; the bear falls first in B and C (B 0 hard kills three builds
   running). Healer dispels with the holder low (R45); the bear's intake is Q1.
2. Late gauntlet: 8 of 30 normal (C 5; w67 2). Corridor pack 2 engaged to the Colossus engaged 30-50 s in C's normal
   pulls against 19-26 s in its hard ones.
3. Chain Lightning 16 before the first tank death.
4. Lightning Charge 11 before the first tank death; 15 of 22 camp shelter hits were slowed.
5. Late pickups after a phase 2 flag on a non-tank (w66: uld1 +13.8 s, uld20 +9.4, uld19 +8.3, uld6 +7.5).
6. Blizzard 6, Volley 4, Frostbolt 3 before the first tank death.
7. Phase 1 (w68, all pulls): Runic Smash 4, Smash 3, Cleave 2, Mortal Strike 2.
8. Blizzard on the tanks (4.9 M before the first tank death in 22 pulls; the user keeps the waiting tank there);
   priest wand shots while he is on a tank (262 in 22 pulls); self-res into hazards (shared res code); a healthstone
   use stops a walking bot (`UseItemAction` StopMoving, shared).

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
- R43: a camp bot's Frost Nova walk back waits for the chain when it would land mid-walk across another group's
  jump — held.
- R44: healers put the holder first in the 3 s before each strike from +85 s (user) — held (w68 strike kills 5 of 92
  against 15 of 121, casts aimed at him 44% against 27%).
- R45: bot healers hold their magic dispels through phase 2 (`thorim healer dispel hold`) — pending.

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

- 2026-11-29 (R45 Q1, yes): keep the bear on Thorim through window 69; swap B's and C's Thorim tank to the
  third tank (B prot paladin, C blood DK) only if the bear still dies first by ~+120 s.

**Open questions:** None.

## Round 45 (window 68: build 1c6935688 with R44; window 67: build e2c25d67a with R43)

**Data:** `window68-thorim.md` (session scratchpad `window68/window68/`); its 30 counted traces (epochs
1795936890-1795938109; the 18 voided by the 07:21:14 UTC freeze ignored) with `--summary`, `--strikes`,
`--shelters`, `--gauntlet` and the new `--holderheals`; scratch in the session scratchpad `thorim_r45/` (tank
intake by class, healer casts by spell and target, auras the dispels removed, roots against Blizzard ticks,
corridor packs).

**Stop rules:** done rule (user, 2026-11-28): hard-mode kills A 6, B 0, C 2 of 10. Not polished. Stuck: no failure
picked three rounds running (R43 walk-back chains, R44 strikes, R45 healer dispels); R44 and R45 both work the race,
so a third race round with tank attrition unchanged reads as stuck.

**Per pull** (hard unless noted; kill or wipe, deaths, first tank death):
A: uld1 kill 2 (none), uld4 kill 0 (none), uld7 kill 0 (none), uld10 normal kill 0, uld13 kill 3 (+167), uld16 kill
2 (+170), uld19 kill 18 (+191), uld22 wipe 32 (+179), uld25 wipe 31 (+165), uld28 wipe 33 (+121).
B: uld2 wipe 30 (+154), uld5 wipe 30 (+67), uld8 wipe 30 (+138), uld11 normal kill 0, uld14 wipe 31 (+118), uld17
wipe 29 (+119), uld20 wipe 31 (+82), uld23 wipe 31 (+138), uld26 normal kill 1, uld29 wipe 29 (+118).
C: uld3 normal kill 0, uld6 wipe 32 (+116, 0.5% left), uld9 kill 3 (+196), uld12 wipe 32 (+122), uld15 normal kill
0, uld18 normal kill 3, uld21 wipe 31 (+120), uld24 normal kill 1, uld27 normal kill 1, uld30 kill 7 (+115).
Deaths: before the first tank death as in State; then the tanks (his melee 14 of 19 first deaths), then his melee on
the raid.

**R44 verdict** (`--strikes`, hard pulls, strikes on tanks from +85 s): 92, killed 5 (A 1 of 44, B 2 of 26, C 2 of
22; w67 6 of 52, 6 of 26, 3 of 43); the struck at the hit p50 100% (w67 92%); healer casts in the 3 s before aimed
at him 846 of 1933, 44% (w67 27%); strike heal on p50 4 healers; strike first tank deaths 2 of 19 (w67 6 of 28).
Held.

**Failure picked: the race, tanks dying to his melee (14 of 19 first tank deaths).** In the 6 s before each first
tank death healers cast 343 times: 71 dispels (the holy paladins 35 of their 70), 12 wand shots. From +15 s to the
first tank death with the holder under 50%, 854 healer casts: 407 on him (48%), 160 dispels (19%; B 26%), 12 wand;
the holy paladins 81 Cleanses of 185 casts against 58 on him. Root cause: the class dispel nodes outrank every heal
(`GenericPaladinStrategy.cpp:53-56` Cleanse at `ACTION_DISPEL` + 1/2, `GenericPriestStrategy.cpp:44-46` Dispel
Magic 40-41; critical heals 30, R44's strike heal 42), and Sif's Volley keeps a Magic debuff on someone: the 943
healer dispels (22 hard pulls, phase 2 to the first tank death) removed Volley 695, Frost Nova 159, Frostbolt 46
(aura removals within 0.7 s). Volley and Frostbolt are 4 s slows, Frost Nova a 6 s root; rooted ring melee took no
Blizzard tick in 293 roots, and the camp steps out of Nova (R37). uld29 (`603_30`, +117.7 s): bear Uleeab 88% →
38% → 22% → 4% over 6 s; holy paladin Uleeac cast Cleanse 5 times, holy priest Uleeaf a potion, two Dispel Magics,
Prayer of Healing and a shield on healers, disc Uleead 2 casts on him and a wand shot. A bug: the strategy puts the
healers on the holder (R44, the user's), and Cleanse beats even its strike heal.

**Fix** (Thorim files only): `thorim healer dispel hold`, a `Block` in `ThorimDefinition.cpp` on `cleanse`,
`cleanse magic on party`, `dispel magic` and `dispel magic on party` for the Heal role while `ThorimPhase2Active`.
Damage dealers and tanks still dispel (shadow priests 394, rets 317, prot paladins 83 casts in the 22 pulls), so a
walker can be freed. 10 and 25, both modes (normal mode has nothing to dispel in phase 2); a real player healer is
untouched, a real player holder healed the same. Reader `--holderheals` and a `holder casts` line in `--phase2`
(the summary), with tests; boss doc § "Somebody has to hold the boss" and § "What a trace answers".

**Next window should show** (hard pulls; `--holderheals`, the summary's `holder casts` line): healer dispels in
phase 2 near 0, `thorim healer dispel hold` veto rows in every hard pull; with the holder under 50%, casts on him
above w68's 48% (407 of 854); casts aimed at him before strikes above 44%; the first tank death later than A +179,
B +119, C +120. Watch Lightning Charge before the first tank death (11) and slowed shelter hits (15 of 22): healers
no longer clear walkers' slows.

**Seen, not picked:** the late gauntlet (8 normal, C 5; Touch of Dominion to phase 2 152-184 s; corridor pack 2
engaged to the Colossus engaged 30-50 s in C's normal pulls, 19-26 s in its hard ones, lever to pack 2 alike); the
bear's intake (Q1); priest wand shots while he is on a tank (262, 12 with the holder under 50%).

**Questions:**
- **Q1. Should Thorim take B's and C's third tank instead of the bear?** In B and C the bear is the first tank to die
  in 11 of 13 hard-mode pulls, at +115-122 s, while A's paladin and DK last to +165-191 s: with no parry or block it
  takes ~6k/s of his melee against the warrior's 3.9k and the paladin's 4.1-4.9k, and B has had no hard-mode kill
  in three builds. Taking the roster's third tank for this boss (B: prot paladin beside the warrior; C: blood DK
  beside the paladin) would likely bring B and C near A, but Thorim would stop being tested with a bear tank.
  Recommended: not yet. Keep the bear through window 69 to see what R45's healing does, and swap only if the bear
  still falls first by ~+120 s.

**Shared code touched:** none (Thorim definition, the Thorim reader and its test, the boss doc).
