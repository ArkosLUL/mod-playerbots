# Thorim polish log (25-man hard mode)

Reader: `tools/botobs/bosses/thorim.py` (`--deaths`, `--phase2`, `--blizzard`, `--chains`, `--shelters`,
`--ringcone`, `--colossus`, `--chainwait`, `--ringwait`, `--chaintiming`, `--reaction`, `--frostnova`, `--spree`,
`--stalled`, `--drift`, `--swings`, `--strikes`, `--holderheals`, `--takes`, `--gauntlet`, `--pettaunts`; the
banner flags a starved server; `raidtest.py report` runs `--summary` on every counted pull). Rounds 1-45:
`history/thorim.md`.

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
(instant, a 15 s debuff; +8 s, then every 20 s ±0.6 s: `boss_thorim.cpp:523, 730-732`); a dead tank loses its
debuff, so a revived one meets a holder still carrying his (R46). He stands 4.5-4.8 yd off the tank spot; melee on a
3-slot ring (r 8.8, slots at anchor +105/+180/+255°, his melee range 9.08), composed off a lit cone ≥60° apart and off
the anchor (R38); ranged on 6 camp spots ≥11.6 yd apart with shelter rows from the Lightning Charge cone (lit orb
4.5-5.3 s ahead); a camp bot mid-cast runs no AI until the cast ends (R36 breaks such casts). Chain Lightning from
+13 s every 15 s (cast to cast 12-170 ms past whole cycles; a seed on a pet casts nothing), 8 targets at ×1.5 a hop,
hop 8 yd (8.9 under Heroism), **players only**. Hard mode adds Sif: Volley (−50% speed, 4 s), Frostbolt (−65%, 4 s),
Blizzard (−65% in a zone; its bunny walks a fixed path at ~7 yd/s dropping a 10 s zone every 2 s) and Frost Nova:
she lands at ~+8.5, 34.5, 60.5, 86, 112, 137 … s, casts 2.5 s later, roots everyone within 15 yd for 6 s 4.8-5.2 s
after the landing snapshot (all four Magic); the camp steps out of 16 yd for 6 s (R37), and a walk back that would
cross another group's jump as the chain lands waits (R43). **His swing:** 1.5 s, each Lightning Charge stack (one a
cone, every 15 s from ~+16 s) +15% melee haste and damage, the tanks' slows hold him at 1.2x 90-98% of the time; only
a parried white swing hastens him (`Unit::DealMeleeDamage`). Killing Spree puts a rogue 3.3 yd behind him for 2.5 s.
**Guardian taunts:** Spirit Wolves' Twin Howl 58857 spends his **taunt DR** (0x80000); shared code (`b6ba65b80`)
turns bot guardians' taunt autocasts off at the summon. **Cannot-reach:** a failed chase path flags his chase target
and he evades every hit and taunt; a victim change keeps the flag until a chase move dispatches or he casts Chain
Lightning (boss doc). **Healer priorities:** class dispels outrank every non-emergency heal (Cleanse 51-52, Dispel
Magic 40-41, critical heals 30-37, R44's strike heal 42); R45 blocks bot healers' magic dispels in phase 2.

**Gate.** From `e976e0bd8` Thorim's nodes and tick run only while he is `IN_PROGRESS`, but for the between-pulls rows
(nature resistance, aspect hold, fall rescue, follow-master reset); the per-bot stale reset runs at fight end.

**Rosters.** Every pool carries all eleven professions at 450 with their perks from window 34: compare windows from
35 on. Tanks: A paladin + DK, B warrior + bear, C paladin + bear. Healers: A holy paladin, disc,
resto shaman, resto druid; B holy paladin, disc, resto shaman, holy priest; C disc, resto shaman, holy priest, resto
druid (four at 25, user). Every design has an enhancement shaman (Feral Spirit).

**Pace.** The banner flags a pull with over 10% of its time in snapshot gaps past 350 ms (w58-w69 none counted).

**What kills raids.** Hard mode at ilvl 226 is a race against the Lightning Charge ramp (his melee per second on a
tank grows (1 + 0.15 n)², n +1 every 15 s): the raid takes ~65-69 points of his health by +140 s (w69 A 68.0, B
68.0, C 64.9; w68 68.7, 64.6, 68.3), so a kill needs ~+190-200 s, and the tanks fall first: first tank death p50 A
+138 (3 pulls none), B +154, C +142 (w68 +179, +119, +120). The bear falls first in 14 of 17 B/C hard pulls, now at
+110-191 s, p50 +153 (w68 11 of 13 at +115-122), taking ~6k/s of his melee held (no parry or block; warrior 3.9k,
paladin 4.1-4.9k). Revived tanks (soulstone 0.3-0.5 s after death, or Rebirth) swapped back in
under 50% 17 times in w69's 27 hard pulls, 13 dead within 3 s (R46). After the tanks his melee kills the raid.
Deaths before the first tank death, w69's 27 hard pulls (w68's 22): Chain Lightning 30 (16), Lightning Charge 12
(11), Volley 9 (4), Blizzard 7 (6), Thorim melee 4 (3), Dark Rune Champion 3, Unbalancing Strike 1, Frostbolt 1 (3).
Normal mode: kills with 0-6 deaths.

**Compositions** (w69 job 1, build e682fdec3 with R45; one pull per pool; unstarved; job 2 on the same build
pending). Hard mode in 27, normal in 3 (B uld26; C uld12, uld18), all kills. Hard-mode kills A 8 (the done rule
met), B 3, C 3 (w68 6, 0, 2; per pool in Round 46). Wipes: A uld19, uld25 (3.2%, 28.8% left); B uld5, uld8, uld11,
uld20, uld23, uld29 (6.2-25.5%); C uld3, uld6, uld15, uld24, uld27 (1.2-40.0%).

**Open failures, ranked** (w69):
1. The race: tank attrition under the stack ramp, the bear first in B and C; revived tanks swapped back in (R46).
2. Chain Lightning 30 before the first tank death (w68 16), 70 in all, 38 of them inside the seed's own group; camp
   chains of 4-8 camp hops.
3. Lightning Charge 12 before the first tank death; camp shelter walkers hit 36, 26 slowed (w68 22, 15): no healer
   cleanses the slows since R45.
4. Pickups off a non-tank by a revived tank under 50% (22 in 27 hard pulls, 9 dead within 3 s; no floor).
5. Late gauntlet: 3 of 30 normal (w68 8).
6. Volley 9, Blizzard 7, Frostbolt 1 before the first tank death.
7. Phase 1 (w69, all pulls): Cleave 4, Smash 2.
8. Blizzard on the tanks (the user keeps the waiting tank there); priest wand shots while he is on a tank; shared
   code: self-res into hazards, a healthstone use stopping a walk (`UseItemAction`).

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
- R44: healers put the holder first in the 3 s before each strike from +85 s (user) — held.
- R45: bot healers hold magic dispels in phase 2 (`thorim healer dispel hold`) — held (healer dispels 943 → 0, casts
  on a holder under 50% 48 → 59%, first tank death B +119 → +154, C +120 → +142).
- R46: a strike swap needs a taker at 50%+ or above the holder (`ULDUAR_THORIM_STRIKE_SWAP_TAKER_MIN_PCT`,
  `thorim.swaphold`) — pending.

**Tried and rejected:**
- Balcony runner: the user ruled it out (phase 2 with the squad deep in the corridor).
- The waiting tank stepping out of Blizzard: user no (R18); R19 found no step point out of hop range for a whole sweep.
- A whole-ring rotation off the cone: built and deleted (two whole-ring turns per orb cycle; boss doc).
- The solver trading bearings for Blizzard: removed in R17 (swung slots onto each other).
- A bearing threshold for the ring re-latch: left 16-29% (R13).
- Moving the tank anchor east: breaks 11 of 18 camp points (boss doc).
- A 10-20 yd lookahead of the bunny's walk instead of all of it (R22).
- A body-clearance first pass for the camp cone step: saved 4 of 16 dying walkers against 6 (R23).
- Replayed: the chain wait without a reach guard or with a fixed 1.5 s cap (R26); the ring step kept on its own
  side of the bunny's path, a 10 yd ring lookahead (R27); the ring chain wait from a spot already in another group's
  jump (R29).
- Kicking Sif's Frostbolt: she is `UNIT_FLAG_NOT_SELECTABLE` (R34).
- A Blizzard step inside his melee reach: no such point clears the zones and the other slots (R34 geometry).
- Holding `reach melee` for the ring (R34): drift and slot-to-slot chain deaths unchanged (R35).
- Holding the waiting tank's weapon strikes (R39): they never hasten him, and B and C lost damage (R40).

**User answers in force:**
- 2026-11-22: hold the arena group at the drop until Thorim is in combat; off-tank spot (2107.25, −252.65), only the
  waiting tank stands there.
- 2026-11-23: no balcony runner, a faster gauntlet clear: the gauntlet tank waits at the lever and pulls the Colossus
  from his 30 yd stop, the Giant walked down to ~15 yd of the add fight, one more lane waypoint near y −360.
- 2026-11-24: covered ring melee step out of Blizzard and walk back, `avoid aoe` off ring melee; the waiting tank
  does not step out of Blizzard.
- Bot tanks spend defensives from their class triggers only.
- 2026-11-25: camp walks for orb 1 or 2 past another slot's body wait for the chain (R26); ring walks and steps under
  the lit orb ending in another group's jump wait for the cast (R29; R33 moves the cap to the predicted cast).
- 2026-11-26 (answered twice): keep 4 healers, no fifth; don't ask again unless something new changes the picture.
- 2026-11-27: the ring's side slots at anchor ±105°; camp and healers within 16 yd of Sif's landing walk to 16+ yd
  before her Frost Nova, ring melee and tanks stay.
- 2026-11-28: the waiting tank holds only its auto-attack on Thorim until its taunt lands (R39-R40).
- 2026-11-28: the guardian taunt toggle lives in shared code for every raid (built by lane AT).
- 2026-11-28 (replaces 2026-11-24's "no end condition"): polished at 8 of 10 hard-mode kills per composition on one
  build, whatever the deaths (`thorim.py --summary` decides hard mode).
- 2026-11-29 (R43 Q1, yes): healers put the tank holding Thorim first for ~3 s before each Unbalancing Strike, from
  the +88 s strike on (R44).
- 2026-11-29 (R45 Q1): keep the bear on Thorim; swap B's and C's Thorim tank to the third tank (B prot paladin, C
  blood DK) only if the bear still dies first by ~+120 s. Judged on w69 job 1 (R46): not met, the bear stays.

**Open questions:** None.

## Round 46 (window 69 job 1: build e682fdec3 with R45; window 68: build 1c6935688 with R44)

**Data:** `window69-thorim-25n-job1.md` (session scratchpad `window69/window69/`); its 30 counted traces (epochs
1795942521-1795942564) with `--summary`, `--chains`, `--frostnova`, `--holderheals`, `--shelters` and the new
`--takes`; scratch in the session scratchpad `thorim_r46/` (first tank death by class, tank casts, revivals and
re-takes, health at +140 s). Job 2 (extra pulls on this build) was not in.

**Stop rules:** done rule (user, 2026-11-28): hard-mode kills A 8, B 3, C 3 of 10: A meets it, not polished. Stuck:
the race is picked a third round running (R44 strikes, R45 dispels, R46 swaps), each a different defect and tank
attrition moved (B first tank death +119 → +154); R47 reads stuck if it picks the race with tank deaths unchanged.

**R45 Q1 judged:** the bear is the first tank to die in B 6 of 9 hard pulls (+136.1-190.8; the warrior in 3,
+121.7-192.7) and C 8 of 8 (+110.0-188.9, 3 by +120): 14 of 17, p50 +153 s, against w68's 11 of 13 at +115-122.
Not "by ~+120 s", so the bear stays. If job 2's pulls show it back near +120 s, the answer's swap applies.

**Per pull** (hard unless noted; kill or wipe, deaths, first tank death, health left on a wipe):
A: uld1 kill 3 (none), uld4 kill 21 (+164), uld7 kill 3 (none), uld10 kill 3 (+187), uld13 kill 9 (none), uld16 kill
3 (+138), uld19 wipe 32 (+199, 3.2%), uld22 kill 2 (+119), uld25 wipe 33 (+136, 28.8%), uld28 kill 3 (+68, strike).
B: uld2 kill 9 (+191), uld5 wipe 30 (+154, 25.5%), uld8 wipe 31 (+152, 6.2%), uld11 wipe 30 (+157, 7.3%), uld14 kill
6 (+183), uld17 kill 3 (+136), uld20 wipe 30 (+138, 15.7%), uld23 wipe 31 (+193, 9.8%), uld26 normal kill 0, uld29
wipe 31 (+122, 10.2%).
C: uld3 wipe 32 (+179, 3.9%), uld6 wipe 32 (+118, 1.2%), uld9 kill 9 (+189), uld12 normal kill 1, uld15 wipe 32
(+146, 35.8%), uld18 normal kill 6, uld21 kill 23 (+154), uld24 wipe 32 (+110, 40.0%), uld27 wipe 31 (+137, 21.9%),
uld30 kill 5 (+117).
Deaths: before the first tank death as in State; then the tanks, then his melee on the raid (338 Thorim melee deaths
in all 30).

**R45 verdict** (hard pulls): healer Cleanse and Dispel Magic in phase 2 0 in all 27 (w68 943 in 22), `thorim healer
dispel hold` vetoes 16-72 a pull; damage dealers and tanks still dispel (31-78 a pull). From +15 s to the first tank
death with the holder under 50%, healer casts on him 565 of 961, 59% (w68 48%); aimed at him in the 3 s before
strikes from +85 s 1089 of 2310, 47% (44%). First tank death p50 A +138 (3 pulls none), B +154, C +142 (w68 +179,
+119, +120); hard kills A 6 → 8, B 0 → 3, C 2 → 3. Lightning Charge before the first tank death 12 (11); camp shelter
walkers hit 36, 26 slowed (22, 15), the cost of no slow cleanses. Held.

**Failure picked: the race, revived tanks swapped back in under 50%.** When a tank dies the other picks him up still
carrying its last Unbalancing Strike; the dead one loses its own, so once a soulstone (its own, 0.3-0.5 s after the
death) or Rebirth brings it back on the tank spot at 12-35%, `IsThorimStrikeSwapDue` (`ThorimTanks.cpp:292-329`: the
holder carries 62130, the bot doesn't, within 8 yd of the tank spot) is due at once and it taunts. `--takes` over
the 27 hard pulls: 246 strike swaps, 17 by a taker under 50% (A 3, B 8, C 6), 16 of them within 10 s of the taker's
own death and 14 on a strike 2+ s old; 13 of those takers died within 3 s (229 swaps at 50%+: 5). uld11 (`603_10`):
bear Uldfab dies +157.4, warrior Uldfaa (100%, struck 12.1 s before) picks him up +157.5, the bear soulstones +157.7
at 14%, `thorim unbalancing strike swap action` +158.2, Growl +159.0 at 19%, dead +159.3; the warrior then held alone
to +181.0 and the raid wiped at 7.3%. uld20 (`603_19`): the warrior soulstoned at 12% and swapped 0.6 s later off a
bear at 100%, dead +139.1. A bug: the swap exists to take him off a struck tank, not to hand him to one his next swing
kills; each case spends the res and a taunt and puts him back on the struck tank or the raid. Pickups off a non-tank
under 50% (22, 9 dead within 3 s) are left alone: the other choice is his swing on a non-tank.

**Fix** (Thorim files only): `ULDUAR_THORIM_STRIKE_SWAP_TAKER_MIN_PCT` 50 (`ThorimTanks.h`); `IsThorimStrikeSwapDue`
is false while the taker is under it and under the holder, so the struck holder keeps him until the taker is healed
past 50% or the holder, and the swap goes out then if the holder still carries the strike (review: a holder lower
than the taker, 2 of the 17, still swaps). Probe `thorim.swaphold` (`low` / `due`, `none` with no strike to answer,
so each held strike counts once; derived in that helper). 10 and 25, both modes (normal mode strikes too); the
trigger runs for bot tanks only, so a real player tank is never held and a bot taker behind a real player holder
waits the same. Reader `--takes` and a `tank takes` line in `--phase2` (the summary), with tests; boss doc
§ "Somebody has to hold the boss" and § "What a trace answers".

**Next window should show** (hard pulls; `--takes`, the summary's `tank takes` line): swaps by a taker under 50% near
0 (w69 17, 13 dead within 3 s) and `swaps held for the taker's health` in pulls with a revived tank; a revived tank's
next take at 50%+ and living past 3 s; tank deaths per pull lower and the wipes' health left lower (w69 B 6.2-25.5%,
C 1.2-40.0%); B and C hard kills above 3. Watch strikes on a holder kept through a held swap (`--strikes`): no more
strike kills than w69's 0 of 109 from +85 s.

**Seen, not picked:** Chain Lightning 30 before the first tank death (w68 16) and 38 of its 70 deaths inside the
seed's own group, camp chains of 4-8 hops (uld19 +192.6 s camp ×8, 4 dead; uld13 +132.5 s camp ×5, 3 dead); pickups
off a non-tank by a revived tank under 50%; slowed shelter hits up (above).

**Questions:** none.

**Shared code touched:** none (Thorim tanks job, the Thorim reader and its test, the boss doc).
