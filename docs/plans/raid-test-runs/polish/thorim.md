# Thorim polish log (25-man hard mode)

Reader: `tools/botobs/bosses/thorim.py` (`--deaths`, `--phase2`, `--blizzard`, `--chains`, `--shelters`,
`--ringcone`, `--colossus`, `--chainwait`, `--ringwait`, `--chaintiming`, `--reaction`, `--frostnova`, `--spree`,
`--stalled`, `--drift`, `--swings`, `--strikes`, `--holderheals`, `--takes`, `--gauntlet`, `--pettaunts`; the
banner flags a starved server; `raidtest.py report` runs `--summary` on every counted pull). Rounds 1-46:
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
3-slot ring (r 8.8, slots at anchor +105/+180/+255°, his melee range 9.08; C's 10 melee put 4 in one slot), composed
off a lit cone ≥60° apart and off the anchor (R38); ranged on 6 camp spots ≥11.6 yd apart, slots 1, 3 and 5 only
~18-19 yd from him, with shelter rows from the Lightning Charge cone (lit orb 4.5-5.3 s ahead) or a cone step when a
row is out of reach; a camp bot mid-cast runs no AI until the cast ends. Chain Lightning from
+13 s every 15 s, landing p50 1.0-1.4 s after the lit (a seed on a pet casts nothing), 8 targets at ×1.5 a hop (the
4th ~25k, the 5th+ 30-100k), hop 8 yd (8.9 under Heroism), **players only**. Hard mode adds Sif: Volley (−50% speed,
4 s), Frostbolt (−65%, 4 s), Blizzard (−65% in a zone; its bunny walks a fixed path at ~7 yd/s dropping a 10 s zone
every 2 s) and Frost Nova: she lands at ~+8.5, 34.5, 60.5, 86, 112, 137 … s, casts 2.5 s later, roots everyone
within 15 yd for 6 s 4.8-5.2 s after the landing snapshot (all four Magic). **His swing:** 1.5 s, each Lightning
Charge stack (one a cone, every 15 s from ~+16 s) +15% melee haste and damage, strikes included; the tanks' slows
hold him at 1.2x 90-98% of the time; only a parried white swing hastens him (`Unit::DealMeleeDamage`). Spirit
Wolves' Twin Howl 58857 spends his **taunt DR** (0x80000; R41).
**Cannot-reach:** a failed chase path flags his chase target and he evades every hit and taunt; a victim change keeps
the flag until a chase move dispatches or he casts Chain Lightning. **Healer priorities:** class dispels
outrank every non-emergency heal (Cleanse 51-52, Dispel Magic 40-41, critical heals 30-37, R44's strike heal 42); R45
blocks bot healers' magic dispels in phase 2.

**Gate.** From `e976e0bd8` Thorim's nodes and tick run only while he is `IN_PROGRESS`, but for the between-pulls rows
(nature resistance, aspect hold, fall rescue, follow-master reset); the per-bot stale reset runs at fight end.

**Rosters.** Tanks: A paladin + DK, B warrior + bear, C paladin + bear (the third tank sits out). Healers: A holy
paladin, disc, resto shaman, resto druid; B holy paladin, disc, resto shaman, holy priest; C disc, resto shaman, holy
priest, resto druid (four at 25, user). Every design has an enhancement shaman (Feral Spirit).

**Pace.** The banner flags a pull with over 10% of its time in snapshot gaps past 350 ms (w58-w71 none counted).

**What kills raids.** Hard mode at ilvl 226 is a race against the Lightning Charge ramp (his melee per second on a
tank grows (1 + 0.15 n)², n +1 every 15 s): by +140 s the raid takes 63-76 points of his health in kills, 55-72 in
wipes (w71), so a kill needs ~+180-210 s, and the tanks fall first: first tank death p50 A none (5 of 10), B +165, C
+182 (w69 +138, +154, +142). The bear falls first in 15 of 17 B/C hard pulls with a tank death (one by +120 s),
taking ~6k/s of his melee held (no parry or block; warrior 3.9k, paladin 4.1-4.9k); its class AI casts Survival
Instincts and Frenzied Regeneration once each in phase 2. Late strikes kill tanks at 61-87% (7 of w71's 11 strike
kills). After the tanks his melee kills the raid. Deaths before the first tank death, w71's 29 hard pulls (w69's 27):
Chain Lightning 47 (30), Lightning Charge 18 (12), Blizzard 9 (7), Volley 4 (9), Dark Rune Champion 3 (3), Thorim
melee 2 (4), Frostbolt 2 (1), Frost Nova 1. Normal mode: kills with 0-6 deaths.

**Compositions** (w71 job 1, build `4011bd6f2` with R46; one pull per pool; unstarved; job 2 pending). Hard mode in
29, normal in 1 (B uld29). Hard-mode kills A 10 (the done rule met), B 3, C 4 (w69 8, 3, 3; per pool in Round 47).
Wipes: B uld2, uld8, uld11, uld14, uld17, uld26 (0.5-27.3% left); C uld3, uld6, uld9, uld18, uld21, uld27
(1.8-22.4%); 7 of the 12 under 8%.

**Open failures, ranked** (w71):
1. The race: tank attrition under the stack ramp, the bear first in B and C; raid damage by +140 s lower in wipes.
2. Chain Lightning 47 before the first tank death (w69 30), 75 in all. By pattern (48 in deadly casts): slot 5's
   cone steps (orbs 0, 1) between slot 3 and the ring 16 (orb 0 12, R47 Q1), ring Blizzard steps 12, C's 4-melee
   slot 5, slot to slot 4, low camp bodies 5, the opening's flee 4.
3. Lightning Charge 18 before the first tank death (w69 12).
4. Pickups off a non-tank by a revived tank under 50% (w71 12, 11 dead within 3 s; no floor).
5. Volley 4, Blizzard 9, Frostbolt 2 before the first tank death.
6. Late gauntlet: 1 of 30 normal (w69 3). Phase 1 (w71, all pulls): Smash 5, Cleave 1.
7. Blizzard on the tanks (the user keeps the waiting tank there); priest wand shots while he is on a tank; shared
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
- R23-R24: camp cone step 45° off the cone; channels break in the lit cone; ring walks across the lit cone hold —
  held.
- R25: gauntlet healers trail 15 yd short of the leader — held.
- R26, R29, R33: camp walks for orb 1 or 2 past another slot's body and ring walks under the lit orb ending in another
  group's jump wait for the chain (user), capped at the predicted cast + 0.5 s — partly held.
- R30: `killing spree` held for ring bots outside 5.5-9.0 s after the lit stamp — held.
- R31: phase 2 walks re-issue once stalled 500 ms; the waiting tank holds its charges — held.
- R36: a lit orb breaks a camp bot's cast in the cone; a camp re-target clears its own booking — held.
- R37: ring side slots at ±105° (user); camp Frost Nova step with cast breaks (user) — held.
- R38: `ComposeRingSeparated` — held; Frost Nova step out of other groups' jump — mixed.
- R39-R40: the waiting tank holds only its white swings until its taunt (user) — held.
- R41: guardian taunt autocasts off, shared for every raid since lane AT (`b6ba65b80`, user) — held.
- R42: the bot he is on steps for a stale cannot-reach flag — held.
- R43: a camp bot's Frost Nova walk back waits for the chain when it would land mid-walk across another group's
  jump — held.
- R44: healers put the holder first in the 3 s before each strike from +85 s (user) — held.
- R45: bot healers hold magic dispels in phase 2 (`thorim healer dispel hold`) — held.
- R46: a strike swap needs a taker at 50%+ or above the holder (`ULDUAR_THORIM_STRIKE_SWAP_TAKER_MIN_PCT`,
  `thorim.swaphold`) — held (swaps under 50% 17 → 6, dead within 3 s 13 → 3).
- R47: the camp chain wait tests the walk the bot will take, a cone step when its row is out of reach or in the lit
  cone (`ThorimCampWalkTarget`, `thorim.campchainwait`) — pending.

**Tried and rejected:**
- Balcony runner: the user ruled it out (phase 2 with the squad deep in the corridor).
- The waiting tank stepping out of Blizzard: user no (R18); R19 found no step point out of hop range for a whole sweep.
- A whole-ring rotation off the cone: two whole-ring turns per orb cycle (built and deleted).
- The solver trading bearings for Blizzard: removed in R17 (swung slots onto each other).
- A bearing threshold for the ring re-latch: left 16-29% (R13).
- Moving the tank anchor east: breaks 11 of 18 camp points.
- A 10-20 yd lookahead of the bunny's walk instead of all of it (R22).
- A body-clearance first pass for the camp cone step: R23 saved 4 of 16 dying cone walkers against 6; R47's replay
  found a point in reach for 12 of 46 slot 5 orb 0 steps.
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
- 2026-11-28 (replaces 2026-11-24's "no end condition"): polished at 8 of 10 hard-mode kills per composition on one
  build, whatever the deaths (`thorim.py --summary` decides hard mode).
- 2026-11-29 (R43 Q1, yes): healers put the holder first for ~3 s before each strike from the +88 s one on (R44).
- 2026-11-29 (R45 Q1): keep the bear on Thorim; swap B's and C's Thorim tank to the third tank (B prot paladin, C
  blood DK) only if the bear still dies first by ~+120 s. Not met on w69 or w71: the bear stays.

- 2026-11-29 (R47 Q1, yes): the camp chain wait covers orb 0 too: slot 5 stands at home ~1 s until the chain
  lands, then takes its cone step only if the step is still in reach.

**Open questions:** None.

## Round 47 (window 71 job 1: build 4011bd6f2 with R46; window 69: build e682fdec3 with R45)

**Data:** `window71-thorim-25n-job1.md` (session scratchpad `window71/window71/`); its 30 counted traces (epochs
1795947764-1795947807) with `--summary`, `--takes`, `--deaths`, `--chains`, `--frostnova`, `--shelters`,
`--chainwait`; scratch in the session scratchpad `thorim_r47/` (tank deaths by class, his health at +140 s, damage
by role, chain hops with each bot's notes, a bridge classifier, a cone-step replay, unheld orb 1-2 steps). Job 2
was not in.

**Stop rules:** done rule (user, 2026-11-28): hard-mode kills A 10, B 3, C 4 of 10: A meets it, not polished. Stuck:
the race was picked R44-R46, each a different defect, and tank attrition moved again (first tank death p50 B +154 →
+165, C +142 → +182); this round picks Chain Lightning, so not stuck.

**R45 Q1 judged:** the bear dies first in B 6 of 8 hard pulls with a tank death (+117-187; the warrior in 2, +72 by
Chain Lightning, +174) and C 9 of 9 (+156-200); by ~+120 s only uld8 (+117, Blizzard). Not met: the bear stays.

**Per pull** (hard unless noted; kill or wipe, deaths, first tank death, health left on a wipe):
A: uld1 kill 8 (none), uld4 kill 6 (none), uld7 kill 1 (+187, strike), uld10 kill 5 (none), uld13 kill 6 (+151),
uld16 kill 5 (none), uld19 kill 1 (none), uld22 kill 2 (+119), uld25 kill 3 (+188), uld28 kill 5 (+67, strike).
B: uld2 wipe 30 (+174, 14.3%), uld5 kill 13 (+165), uld8 wipe 30 (+117, 27.3%), uld11 wipe 31 (+187, 3.5%), uld14
wipe 31 (+171, 0.5%), uld17 wipe 31 (+72, 26.3%), uld20 kill 15 (+135), uld23 kill 0 (none), uld26 wipe 31 (+160,
4.1%), uld29 normal kill 1.
C: uld3 wipe 32 (+160, 2.2%), uld6 wipe 32 (+188, 7.5%), uld9 wipe 32 (+177, 22.4%), uld12 kill 7 (+187), uld15 kill
5 (+200), uld18 wipe 30 (+167, 16.2%), uld21 wipe 31 (+184, 1.8%), uld24 kill 2 (none), uld27 wipe 32 (+156, 5.7%),
uld30 kill 7 (+180).
Deaths (all 30): Thorim melee 290, Chain Lightning 75, Lightning Charge 31, Unbalancing Strike 20, Blizzard 14,
Volley 11, Frostbolt 8, Smash 5, Frost Nova 4; before the first tank death as in State. His health at +140 s: kills
23.7-37.1%, B wipes 27.5-40.6%, C wipes 32.6-44.9%.

**R46 verdict** (hard pulls, `--takes`): strike swaps by a taker under 50% 6 (A 1, B 1, C 4; w69 17), dead within
3 s 3 (13), each a taker above its holder, which the rule allows; 10 swaps held for the taker's health. Tank deaths
later (above), hard kills A 8 → 10, B 3 → 3, C 3 → 4. Held. Revived-tank pickups under 50% 12, 11 dead within 3 s.

**Failure picked: Chain Lightning, a camp walk to a cone step the chain wait never tests.** The largest pattern of
the 48 deaths in deadly casts before the first tank death is slot 5 (home (2131.5, −245.0), ~19 yd from him): its
rows for orbs 0 and 1 lie 25.6 and 21.8 yd off, so it steps 9-10 yd clockwise to 12.5-17 yd from Thorim, between
slot 3's home (2132.5, −257.5, 2 bodies) and the ring's east slot. 6 chains through it, 16 dead: uld14 (`603_13`)
+102.2 s orb 0, Ulegah at (2131.5, −248.9) on `slot 5 orb 0 step`, 7.0 yd to slot 3: 2 dead (Ulegaf 24.9k at hop
4); uld18 (`603_18`) +117.4 s orb 1, Uldmaf at (2129.3, −250.2) on `slot 5 orb 1 step`, 7.9 yd from slot 3's
waiting warlocks, 5.4 yd to ring slot 2 out of Blizzard: 4 dead (32-102k, hops 5-8); uld30 (`603_27`) +162.4 s:
4 dead. Code (before the fix): `ThorimCampChainWait` (`ThorimCamp.cpp:131-157`) tested the bridge on the row walk
only; the bot then walks to the cone step `ThorimRangedSpot` picks (`:329-341`), untested. Over w71's hard pulls
before the first tank death 98 of 253 orb 1-2 cone steps walked unheld, 67 past another slot's body at the lit
(review: slots as at the lit; 77 by each bot's last slot), 7 of those hit by the chain. In 30 of the 67 the row
walk passed one too, so the row test ran and the reach or due check let them go: the row-only test let 37 through,
5 hit. A bug: the user's 2026-11-25 rule holds orb 1-2 camp walks past another slot's body, and a cone-step walk
is one. Orb 0 (12 of the 16) is outside the rule: Q1.

**Fix** (Thorim files only): `ThorimCampWalkTarget` returns the walk the bot will take, its row, or the cone step
when it stands unrooted in the lit cone and the row lies in it or is out of reach in time (the same search the
positioning uses); `ThorimCampChainWait` tests that walk for the tolerance and the bridge, then the unchanged
affordability (row or step still in reach after the wait). Probe `thorim.campchainwait` (`wait row`, `wait step`,
`none` at the end); reader `--chainwait` counts waits guarding a cone step, with tests; boss doc § Lightning Charge
camp (the step's premise, the wait's walk, the probe). 10 and 25, both modes (orbs light without Sif); a real player
is a body the walk is tested against, its own walk untouched.

**Next window should show** (hard pulls, `--chainwait`, before the first tank death): waits guarding a cone step at
orbs 1-2 in most pulls (w71 replay: 37 unheld step walks the row test missed); chain hits on orb 1-2 steppers
walking unheld 12 → about 7 (the wait covers 5; 5 on walks past no other slot's body and 2 the reach or due check
let go stay), chain deaths through orb 1-2 steps 0 (w71 5: slot 5 orb 1 4, slot 1 orb 2 1);
waiters hit by the cone no higher than w71's 7 (3 dead) in 417 waits; Chain Lightning before the first tank death
under 47 by about those 5 (orb 0's 12 stay until Q1).

**Seen, not picked:** ring Blizzard steps crossing slots or camp homes (12 chain deaths); C's 4-melee ring slot (5
at hop 4); revived-tank pickups under 50%; Heroism spent +3.5-6.5 s into phase 2 while the tanks fall at +150-200 s
(a plan change, no estimate); his health at +140 s higher in wipes even with 2 early deaths (uld2 40.6%, uld6
37.1%), not traced to a cause.

**Questions:**
- Q1 (plan, Thorim only): the camp waits for Chain Lightning only under orbs 1 and 2 (your 2026-11-25 call). Under
  orb 0 slot 5's home lies deep in the cone and its row is 25.6 yd off, so it takes a cone step that ends 12.5-17 yd
  from Thorim between slot 3's two bodies and the ring's east slot; the chain, landing ~1.0-1.4 s after the orb
  lights, ran through those steppers in 5 casts in w71 and killed 12 before the first tank death. Should orb 0 join
  the wait, so slot 5 stands at home ~1 s until the chain lands and then steps (only when the step is still in reach
  after the wait)? It costs slot 5 that second and its cast on orb 0's cones. Recommended: yes.

**Shared code touched:** none (Thorim camp job, the Thorim reader and its test, the boss doc).
