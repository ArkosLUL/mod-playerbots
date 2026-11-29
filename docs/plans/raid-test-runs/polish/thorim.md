# Thorim polish log (25-man hard mode)

Reader: `tools/botobs/bosses/thorim.py` (`--deaths`, `--phase2`, `--blizzard`, `--chains`, `--shelters`,
`--ringcone`, `--colossus`, `--chainwait`, `--ringwait`, `--chaintiming`, `--reaction`, `--frostnova`, `--spree`,
`--stalled`, `--drift`, `--swings`, `--strikes`, `--holderheals`, `--takes`, `--gauntlet`, `--pettaunts`; the
banner flags a starved server; `raidtest.py report` runs `--summary` on every counted pull). Rounds 1-48:
`history/thorim.md`.

## State

**Fight model.** The start pack (a mock fight in the arena) dies first; Sif casts Touch of Dominion 62507 20 s after
its last death, and phase 2 must start within ~150 s of that or she casts 62565 (normal mode: Thorim −30% health, no
Sif); hard up to ~151.4 s, normal from ~152 s (`--gauntlet`). Phase 2 starts only on a player's hit on Thorim from
above z 430, allowed once the Rune Giant dies. The arena squad holds the adds; the bot gauntlet squad (12, two
healers) pulls the lever, clears the corridor's two trash packs under the Runic Smash lanes, kills the Runic
Colossus (tanked ~4.4 yd south of him; Smash 62339, 3 s cast, 37k in a 10 yd frontal cone), the ramp's Honor Guards
and Acolyte and the Rune Giant (held at (2187.79, −432.78)), walks the balcony and hits him from `BALCONY_5`. No
phase 2 by phase 1 + 5 min wipes the raid to the Lightning Orb. Phase 2 (Thorim 27.19 M): tanks hold him on the tank
spot (2110.75, −252.65), the waiting tank on the off-tank spot (2107.25, −252.65), a swap on every Unbalancing
Strike (instant, a 15 s debuff; +6.3 s, then every 20 s ±0.6 s: `boss_thorim.cpp:523, 730-732`); a dead tank loses
its debuff, so a revived one meets a holder still carrying his (R46). He stands 4.5-4.8 yd off the tank spot; melee
on a 3-slot ring (r 8.8, slots at anchor +105/+180/+255°, his melee range 9.08; C's 10 melee put 4 in one slot),
composed off a lit cone ≥60° apart and off the anchor (R38); ranged on 6 camp spots ≥11.6 yd apart, slots 1, 3 and 5
~18-19 yd from him, with shelter rows from the Lightning Charge cone (lit orb 4.5-5.3 s ahead; ±37.5° off his
bearing to the orb at the cast) or a cone step when a row is out of reach; a camp bot mid-cast runs no AI until the
cast ends. Chain Lightning from +13 s every 15 s, landing p50 1.0-1.4 s after the lit (a seed on a pet casts
nothing), 8 targets at ×1.5 a hop (the 4th ~25k, the 5th+ 30-100k), hop 8 yd (8.9 under Heroism), **players only**.
Hard mode adds Sif: Volley (−50% speed, 4 s, every 13 s), Frostbolt (−65%, 4 s, her filler on a random player),
Blizzard (−65% in a zone; its bunny walks a fixed path at ~7 yd/s dropping a 10 s zone every 2 s) and Frost Nova:
she lands at ~+8.5, 34.5, 60.5, 86, 112, 137 … s, roots everyone within 15 yd for 6 s 4.8-5.2 s later (all four
Magic; the strongest slow applies). **His swing:** 1.5 s, each Lightning Charge stack (one a cone, every 15 s from
~+16 s) +15% melee haste and damage, strikes included; the tanks' slows hold him at 1.2x 90-98% of the time; only a
parried white swing hastens him. **Taunt DR** (0x80000): 3 s, 65%, 42%, 27%, the fifth immune until 15 s after the
last aura fades; Twin Howl counts (R41), Death Grip did not in w73 uld13. **Cannot-reach:** a failed chase path
flags his chase target and he evades every hit and taunt; a victim change keeps it until a chase move dispatches or
he casts Chain Lightning. **Healer priorities:** class dispels outrank every non-emergency heal (Cleanse 51-52,
Dispel Magic 40-41, critical heals 30-37, R44's strike heal 42).

**Gate.** From `e976e0bd8` Thorim's nodes and tick run only while he is `IN_PROGRESS`, but for the between-pulls rows
(nature resistance, aspect hold, fall rescue, follow-master reset); the per-bot stale reset runs at fight end.

**Rosters.** Tanks: A paladin + DK, B warrior + bear, C paladin + bear (the third tank sits out). Healers: A holy
paladin, disc, resto shaman, resto druid; B holy paladin, disc, resto shaman, holy priest; C disc, resto shaman, holy
priest, resto druid (four at 25, user). Every design has an enhancement shaman (Feral Spirit).

**Pace.** The banner flags a pull with over 10% of its time in snapshot gaps past 350 ms (w58-w73 none counted).

**What kills raids.** Hard mode at ilvl 226 is a race against the Lightning Charge ramp (his melee per second on a
tank grows (1 + 0.15 n)², n +1 every 15 s): a kill needs ~+180-210 s at 0.46-0.54 %/s, wipes run 0.33-0.48, and the
tanks fall first: first tank death p50 A ~+189 (3 of 10 none), B +160, C +154 (w71 none, +165, +182), the bear
first in most B/C pulls (~6k/s of his melee held; Survival Instincts and Frenzied Regeneration once each). B's
healers are at 2-29% mana by +180 s. Then his melee kills the raid. Before the first tank death, w73's 26 hard pulls
(w71's 29): Lightning Charge 29 (18), Chain Lightning 23 (47), Blizzard 7 (9), Volley 5 (4), Frostbolt 4 (2),
Thorim melee 3 (2), Frost Nova 2 (1), Dark Rune Champion 1 (3), Unbalancing Strike 1; w73 job 6's 25: Chain
Lightning 17, Lightning Charge 12, Volley 8, Thorim melee 7, Blizzard 5, Frostbolt 3, Frost Nova 2, Strike 1.
Normal mode: 0-2 deaths.

**Compositions** (build `253ef11e8` with R47: w73 jobs 1 and 6, two pulls per pool). Hard mode in 51 of 60,
normal in A uld10; B uld2, uld23, uld26; C uld3, uld9, uld12 twice, uld18 (Touch of Dominion to phase 2 past
~152 s). Hard-mode kills A 8 + 6, B 3 + 1, C 4 + 3 (job 1 + job 6; w71 10, 3, 4 of 10): 80% met by none.

**Open failures, ranked** (w73):
1. The race: tank attrition under the stack ramp, the bear first in B and C.
2. Lightning Charge 29 before the first tank death (w69 12, w71 18; job 6 12): camp 26 (21 with him standing, 5 in
   uld13's +45.9 s cone, failure 4), melee 3. 36 of the 57 shelter walkers the cone hit were slowed (R45; R48 Q1);
   81 walks with nothing in reach walked their row, 24 hit (R48).
3. Chain Lightning 23 (w71 47; job 6 17): 18 in 9 casts through a ring slot stepped out of Blizzard; by orb over
   both jobs, orb 0 10 (camp 5), 2 9, 5 6, 6 5, 1 4, 3 4, 4 2; slot 5's orb 0 steps (R49).
4. The opening's taunt DR: 12 swap and 6 pickup taunts immune before the first tank death in 7 of job 1's 26 hard
   pulls (+20-47 s), built by the first swap at +13-19 s (R20 waits for the tank spot), pickups, class taunts and
   ret, cat or rogue pulling him off the holder; uld13 +40.8 s: three immune, he walked into the camp, the cone
   killed 5.
5. Pickups off a non-tank by a revived tank under 50% (no floor).
6. Late gauntlet: 9 of 60 normal (job 6 5; w71 1 of 30); job 1's lever to Colossus 66.7-77.8 s there, 49.7-71.7
   in hard pulls, 7 of which reached phase 2 within 7 s of the limit.
7. Volley, Blizzard, Frostbolt before the first tank death; Blizzard on the tanks (the user keeps the waiting tank
   there); priest wand shots on a held boss; shared code: self-res into hazards, a healthstone stopping a walk.

**Fixes in place** (round: fix — verdict):
- R1-R16: DPS hold until he is in combat; arena anchors (user); lever touch and wait; Giant walk on the Colossus
  doors; Colossus from his 29-30 yd stop, squad within 20 yd (user); Rune Giant hold; balcony walk;
  `RingBodyBridgesChain`; off-tank spot (user); corridor packs one at a time; ring anchor at the spots' midpoint,
  `RelatchRingAnchor`; lane waypoints near y −360; cannot-reach step; corridor flee and Revive Pet holds — held.
- R17-R20: covered ring melee step out of Blizzard, `avoid aoe` off ring melee (user); swap within 8 yd of the tank
  spot; class taunts from past 8 yd held while he's loose, anchor exempt — held.
- R21-R22, R27-R28, R32: Blizzard step lead past the camp's and other slots' jump, 11 yd off the bunny's walk, never
  across the lit cone — held.
- R23-R25: camp cone step 45° off the cone; channels break in the lit cone; ring walks across it hold; gauntlet
  healers trail 15 yd — held.
- R26, R29, R33: camp walks for orbs 1-2 past another slot's body and ring walks under the lit orb ending in another
  group's jump wait for the chain (user), capped at the predicted cast + 0.5 s — partly held.
- R30-R31: `killing spree` held outside 5.5-9.0 s after the lit; stalled walks re-issue; waiting tank charges held —
  held.
- R36-R37: a lit orb breaks camp casts in the cone, a camp re-target clears its own booking; ring side slots at
  ±105°, camp Frost Nova step (user) — held.
- R38: `ComposeRingSeparated` — held; Frost Nova step out of other groups' jump — mixed.
- R39-R42: the waiting tank swings only after its taunt (user); guardian taunt autocasts off for every raid
  (`b6ba65b80`, user); the bot he is on steps for a stale cannot-reach flag — held.
- R43-R44: a Frost Nova walk back across another group's jump waits for the chain; holder first 3 s before each
  strike from +85 s (user) — held.
- R45: bot healers hold magic dispels in phase 2 (`thorim healer dispel hold`) — held; leaves walkers slowed (Q1).
- R46: a strike swap needs a taker at 50%+ or above the holder — held.
- R47: the camp chain wait tests the walk the bot takes, cone steps included — held for the chain (47 → 23);
  waiters' cone hits off a standing boss 7 → 12, watch (job 6: 10 hit, 4 dead, of 330 early waits).
- R48: with no row or step in reach, the nearest cone exit (`ThorimCampConeStepOrExit`, note `exit`) — pending.
- R49: the camp chain wait covers orb 0 (`ULDUAR_THORIM_CHAIN_WAIT_ORBS`, user R47 Q1) — pending.

**Tried and rejected:**
- Balcony runner (user); the waiting tank stepping out of Blizzard (user, R18; R19 found no point out of hop range).
- A whole-ring rotation off the cone (two turns per orb cycle); the solver trading bearings for Blizzard (R17, swung
  slots onto each other); a bearing threshold for the ring re-latch (R13); the tank anchor east (breaks 11 of 18
  camp points); a 10-20 yd bunny lookahead (R22).
- A body-clearance first pass for the camp cone step (R23 saved 4 of 16 dying cone walkers against 6; R47: a point
  in reach for 12 of 46 slot 5 orb 0 steps).
- Replayed: the chain wait without a reach guard or with a fixed 1.5 s cap (R26); the ring step on its own side of
  the bunny's path, a 10 yd ring lookahead (R27); the ring chain wait from another group's jump (R29).
- Kicking Sif's Frostbolt (`UNIT_FLAG_NOT_SELECTABLE`, R34); a Blizzard step inside his melee reach (no clear point,
  R34); holding `reach melee` (R35: nothing changed); holding the waiting tank's weapon strikes (R40: lost damage).
- Replayed (R48): a cone reach letting an expiring slow lapse (118 of 1073 decisions change, 4 hits saved, 2 lost);
  a chain wait only for walks under 70% of the time left (drops 170 of 331 waits, 10 of 12 cone hits, then unheld past
  other bodies); a wait released when a slow lands (0.15-1.1 s gained slowed, none of three dead waiters saved).

**User answers in force:**
- 2026-11-22: hold the arena group at the drop until Thorim is in combat; off-tank spot (2107.25, −252.65), only the
  waiting tank stands there.
- 2026-11-23: no balcony runner, a faster gauntlet clear: the gauntlet tank waits at the lever and pulls the Colossus
  from his 30 yd stop, the Giant walked down to ~15 yd of the add fight, one more lane waypoint near y −360.
- 2026-11-24: covered ring melee step out of Blizzard and walk back, `avoid aoe` off ring melee; the waiting tank
  does not step out of Blizzard.
- Bot tanks spend defensives from their class triggers only.
- 2026-11-25, orb 0 added 2026-11-29 (R47 Q1): camp walks for orbs 0-2 past another slot's body wait for the chain
  (R26, R49), only if the row or cone step is still in reach after it; ring walks and steps under the lit orb ending
  in another group's jump wait for the cast (R29; R33 moves the cap to the predicted cast).
- 2026-11-26 (answered twice): keep 4 healers, no fifth; don't ask again unless something new changes the picture.
- 2026-11-27: the ring's side slots at anchor ±105°; camp and healers within 16 yd of Sif's landing walk to 16+ yd
  before her Frost Nova, ring melee and tanks stay.
- 2026-11-28: the waiting tank holds only its auto-attack on Thorim until its taunt lands (R39-R40).
- 2026-11-28: polished at 8 of 10 hard-mode kills per composition on one build, whatever the deaths
  (`thorim.py --summary` decides hard mode).
- 2026-11-29: healers put the holder first for ~3 s before each strike from the +88 s one on (R44).
- 2026-11-29 (R45 Q1): keep the bear on Thorim; swap B's and C's Thorim tank to the third tank (B prot paladin, C
  blood DK) only if the bear still dies first by ~+120 s. Not met on w69-w73 (B +160, C +154): the bear stays.

- 2026-11-29 (R48 Q1, yes): bot healers who remove Magic (holy and disc priests, holy paladins) dispel Sif's
  slow off a camp bot standing in a lit cone during the 5 s warning, one dispel per walker per orb, after R44's
  strike heal.

**Open questions:** None.

## Round 49 (window 73 jobs 1 and 6: build 253ef11e8 with R47; R48 merged, not pulled)

**Data:** `window73-thorim-25n-job1.md` and `window73-thorim-25n-job6.md` (session scratchpad `window73/window73/`;
job 6 is a second pull per pool on the same build); their 60 traces (epochs 1795953145-1795955045), 51 in hard
mode, with `--chainwait` and `--chains`; scratch in the session scratchpad `thorim_r49/` (an orb 0 camp walk replay:
bridge test, reach after the wait, chain hops; chain deaths by orb; job 6 per composition and R47's waits).

**Stop rules:** done rule (user, 2026-11-28): hard-mode kills A 8 + 6, B 3 + 1, C 4 + 3 of 10 + 10 on one build,
none at 80%. Stuck: R47 picked Chain Lightning, R48 Lightning Charge; this round builds the user's R47 Q1; not stuck.

**R48 verdict:** none, not pulled.

**Per pull, job 6** (hard unless noted; kill or wipe, deaths, first tank death; job 1's in history, Round 48):
A: uld1 wipe 31 (+188), uld4 kill 3 (+182), uld7 kill 2 (+187), uld10 normal kill 0, uld13 wipe 31 (+136), uld16
kill 3 (none), uld19 kill 24 (+188), uld22 wipe 33 (+158), uld25 kill 2 (+167), uld28 kill 0 (none).
B: uld2 wipe 31 (+156), uld5 wipe 30 (+150), uld8 kill 10 (+167), uld11 wipe 29 (+164), uld14 wipe 31 (+190), uld17
wipe 30 (+121), uld20 wipe 29 (+186), uld23 normal kill 2, uld26 wipe 30 (+136), uld29 wipe 30 (+171).
C: uld3 kill 26 (+179), uld6 wipe 32 (+137), uld9 normal kill 0, uld12 normal kill 0, uld15 kill 8 (+181), uld18
normal kill 0, uld21 kill 9 (+199), uld24 wipe 32 (+120), uld27 wipe 32 (+193), uld30 wipe 32 (+122).
Deaths (all 30): Thorim melee 378, Chain Lightning 56, Lightning Charge 45, Unbalancing Strike 20, Blizzard 15,
Volley 15, Frostbolt 12, Frost Nova 5; before the first tank death as in State. R47's orb 1-2 waits there: 330, 111
guarding a cone step; waiters 1 chain dead, 10 cone hit, 4 dead.

**Change: the user's R47 Q1 (yes, 2026-11-29).** Orb 0's cone covers slot 4 (home (2142.0, −250.5), row 4.9 yd
south) and slot 5 (home (2131.5, −245.0), row 25.6 yd off at (2113.0, −227.35), so it takes a ~10 yd cone step
when the row is out of reach). Before the change `ThorimCampChainWait` returned at once for orb 0
(`ULDUAR_THORIM_CHAIN_WAIT_ORBS = {1, 2}`, `ThorimCamp.cpp:64`, tested at `:188-191`), so those walks ran while the
chain landed.

Evidence (51 hard pulls, before the first tank death): 66 orb 0 lits; Chain Lightning deaths by orb: 0 10 (camp 5),
2 9, 5 6, 6 5, 1 4, 3 4, 4 2. Orb 0 camp walks: slot 5 62 steps and 61 row walks, slot 4 106 rows and 1 step.
Replayed (the straight walk within 8 yd of a floor player outside the slot at the lit; set-off at the landing, else
lit + 1 s; reach 7 yd/s × the strongest slow × the time left of 4.3 s; a row walker may count its nearest point 45°
off the cone): 52 of 62 slot 5 steps wait (5 more bridge but lose reach), 10 of 61 slot 5 row walks (they step
after), 18 of 106 slot 4 rows, about 1.6 waits a pull. The chain hit 7 walking slot 5 steppers in 4 casts; in 2,
home lay off every earlier hop's 8 yd (`603_157` uld2 job 6 +85.9 s, Uldyae at hop 5; `603_176` uld15 job 6
+40.9 s, Uldjar at hop 4): 4 dead from that hop on. The other 5 were seeds or hops off a slot 5 partner, 0 dead.
The cone hit none of the 62 slot 5 steps (row walks 13, 5 dead).

**Fix** (Thorim files only): `ULDUAR_THORIM_CHAIN_WAIT_ORBS` = {0, 1, 2}. The wait's tests are unchanged: the walk
the bot will take (`ThorimCampWalkTarget`), bridging another slot's body, a row or cone step still in reach from the
set-off; after it R48's step or exit runs. `ThorimCampSetOffMs` (cast breaks) follows the list: slot 4's bridging
row walk now keeps a cast ending before its wait does; slot 5's row cannot beat the cone from the set-off (25.6 yd
against ~23), so its cast still breaks at once. Reader `--chainwait` counts orb 0 and adds a line per orb (lit, camp
chain deaths, waits, waiters hit by the chain and the cone), with tests; boss doc § Shelters and Chain Lightning. 10
and 25, both modes (orbs light without Sif); a real player is a body the walk is tested against, its own walk
untouched.

**Next window should show** (hard pulls, before the first tank death, `--chainwait`'s orb 0 line): orb 0 waits in
most pulls (replay ~1.6 a pull), most guarding a cone step; orb 0 camp chain deaths under w73's 5 per 51 pulls;
orb 0 waiters hit by the cone no more than a few (none of w73's 62 slot 5 steps); R48's exits, if any, after a slow
lands in the wait.

**Seen, not picked:** orb 5 (no rows, its cone away from the camp) with 5 camp chain deaths, not traced; 9 of 60
normal pulls (job 6 5).

**Questions:** none new; R48 Q1 is still with the user.

**Shared code touched:** none (Thorim camp job, the Thorim reader and its test, the boss doc).
