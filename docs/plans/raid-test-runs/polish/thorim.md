# Thorim polish log (25-man hard mode)

Reader: `tools/botobs/bosses/thorim.py` (`--deaths`, `--phase2`, `--blizzard`, `--chains`, `--shelters`,
`--ringcone`, `--colossus`, `--chainwait`, `--ringwait`, `--chaintiming`, `--reaction`, `--frostnova`, `--spree`,
`--stalled`, `--drift`, `--swings`, `--strikes`, `--holderheals`, `--takes`, `--gauntlet`, `--pettaunts`; the
banner flags a starved server; `raidtest.py report` runs `--summary` on every counted pull). Rounds 1-47:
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
Thorim melee 3 (2), Frost Nova 2 (1), Dark Rune Champion 1 (3), Unbalancing Strike 1. Normal mode: 0-1 deaths.

**Compositions** (w73 job 1, build `253ef11e8` with R47; one pull per pool; job 2 pending). Hard mode in 26, normal
in 4 (B uld2, uld26; C uld3, uld12: Touch of Dominion to phase 2 152.9-156.5 s). Hard-mode kills A 8 (the done rule
met), B 3, C 4 (w71 10, 3, 4). Wipes: A uld13, uld19 (27.8%, 18.5% left); B uld5, uld8, uld11, uld14, uld17
(5.5-27.8%); C uld6, uld18, uld24, uld27 (2.9-14.1%).

**Open failures, ranked** (w73):
1. The race: tank attrition under the stack ramp, the bear first in B and C.
2. Lightning Charge 29 before the first tank death (w69 12, w71 18): camp 26 (21 with him standing, 5 in uld13's
   +45.9 s cone, failure 4), melee 3. 36 of the 57 shelter walkers the cone hit were slowed (R45; R48 Q1); 81 walks
   with nothing in reach walked their row, 24 hit (R48).
3. Chain Lightning 23 (w71 47): 18 in 9 casts through a ring slot stepped out of Blizzard; slot 5's orb 0 steps (R47
   Q1).
4. The opening's taunt DR (a DR replay): 12 strike-swap and 6 pickup taunts immune before the first tank death in 7
   of 26 hard pulls (+20-47 s), built by the first swap at +13-19 s (R20 waits for the tank spot), pickups, class
   taunts and damage dealers (ret, cat, rogue) pulling him off the holder; uld13 +40.8 s: three taunts immune, he
   walked into the camp, the cone killed 5.
5. Pickups off a non-tank by a revived tank under 50% (no floor).
6. Late gauntlet: 4 of 30 normal (w71 1, w69 3); lever to Colossus engaged 66.7-77.8 s there, 49.7-71.7 in hard
   pulls; 7 hard pulls reached phase 2 within 7 s of the limit.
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
- R26, R29, R33: camp walks for orb 1 or 2 past another slot's body and ring walks under the lit orb ending in another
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
  waiters' cone hits off a standing boss 7 → 12, watch.
- R48: with no row or step in reach, the nearest cone exit (`ThorimCampConeStepOrExit`, note `exit`) — pending.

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
- 2026-11-25: camp walks for orb 1 or 2 past another slot's body wait for the chain (R26); ring walks and steps under
  the lit orb ending in another group's jump wait for the cast (R29; R33 moves the cap to the predicted cast).
- 2026-11-26 (answered twice): keep 4 healers, no fifth; don't ask again unless something new changes the picture.
- 2026-11-27: the ring's side slots at anchor ±105°; camp and healers within 16 yd of Sif's landing walk to 16+ yd
  before her Frost Nova, ring melee and tanks stay.
- 2026-11-28: the waiting tank holds only its auto-attack on Thorim until its taunt lands (R39-R40).
- 2026-11-28: polished at 8 of 10 hard-mode kills per composition on one build, whatever the deaths
  (`thorim.py --summary` decides hard mode).
- 2026-11-29: healers put the holder first for ~3 s before each strike from the +88 s one on (R44).
- 2026-11-29 (R45 Q1): keep the bear on Thorim; swap B's and C's Thorim tank to the third tank (B prot paladin, C
  blood DK) only if the bear still dies first by ~+120 s. Not met on w69-w73 (B +160, C +154): the bear stays.

- 2026-11-29 (R47 Q1, yes): the camp chain wait covers orb 0 too: slot 5 stands at home ~1 s until the chain
  lands, then takes its cone step only if the step is still in reach.

**Open questions:**
- R48 Q1 (plan): may healers dispel Sif's slow off a camp walker in a lit cone? See Round 48.

## Round 48 (window 73 job 1: build 253ef11e8 with R47; window 71: build 4011bd6f2 with R46)

**Data:** `window73-thorim-25n-job1.md` (session scratchpad `window73/window73/`); its 30 counted traces (epochs
1795953145-1795953185) with `--summary`, `--deaths`, `--chainwait`, `--shelters`, `--chains`, `--gauntlet`,
`--takes`, `--pettaunts`; w71's 30 traces re-read for the per-composition verdict; scratch in the session scratchpad
`thorim_r48/` (Lightning Charge deaths by boss movement and victim, camp death timelines with slows and notes, chain
wait margins, a row/step/exit replay, taunt DR replay, loose spans). Job 2 was not in.

**Stop rules:** done rule (user, 2026-11-28): hard-mode kills A 8, B 3, C 4 of 10: A meets it, B and C do not.
Stuck: R47 picked Chain Lightning, this round Lightning Charge on the camp; not stuck.

**Per pull** (hard unless noted; kill or wipe, deaths, first tank death, health left on a wipe):
A: uld1 kill 4 (+191), uld4 kill 0 (none), uld7 kill 2 (+187), uld10 kill 5 (none), uld13 wipe 33 (+188, 27.8%),
uld16 kill 1 (+171), uld19 wipe 31 (+161, 18.5%), uld22 kill 25 (+139), uld25 kill 4 (none), uld28 kill 15 (+193).
B: uld2 normal kill 0, uld5 wipe 31 (+113, 27.8%), uld8 wipe 30 (+184, 5.5%), uld11 wipe 30 (+154, 25.1%), uld14 wipe
31 (+122, 10.2%), uld17 wipe 30 (+156, 7.0%), uld20 kill 16 (+173), uld23 kill 19 (+182), uld26 normal kill 0, uld29
kill 22 (+165).
C: uld3 normal kill 1, uld6 wipe 32 (+111, 12.2%), uld9 kill 6 (+152), uld12 normal kill 0, uld15 kill 7 (+151),
uld18 wipe 32 (+175, 14.1%), uld21 kill 5 (+177), uld24 wipe 31 (+156, 7.8%), uld27 wipe 31 (+169, 2.9%), uld30 kill
13 (+136).
Deaths (all 30): Thorim melee 306, Lightning Charge 65, Chain Lightning 54, Unbalancing Strike 18, Blizzard 14,
Frostbolt 9, Volley 9; before the first tank death as in State.

**R47 verdict** (hard pulls, before the first tank death, w71 → w73): Chain Lightning A 7 → 9, B 9 → 3, C 31 → 11;
camp chain deaths at orbs 1-2 1; waits guarding a cone step 120 (A 47, B 25, C 48). Held for the chain. Waiters hit
by the cone 23, 20 dead (w71 7, 3): 4 in uld13's moving-boss cast; off a standing boss 12 of 331 waits (w71 7 of
376), all on walks taking over 55% of the time left at full speed, 10 slowed during or after the wait. Lightning
Charge A 13 → 14, B 0 → 10, C 5 → 5. One build, so watch, not a regression.

**Failure picked: Lightning Charge on the camp** (29 before the first tank death, the top mechanic, 12 → 18 → 29
over w69-w73). Classified against his movement from the lit to the cast: 21 camp deaths with him standing, 5 with
him walking 20 yd into the camp (uld13 `603_14` +45.9 s, State failure 4), 3 melee. Sif slowed or rooted 20 of the
21 before or during the walk (uld11 `603_10` +146.3 s, Uldfae, slot 5 orb 1, no wait: Frostbolt at −0.24 s, row 21.8
yd, 35.4° off the axis at the cast, 2° short of the edge), 10 after a chain wait. Healers have not dispelled since R45: Q1. The bug: when
the slowed bot's row is out of reach and no cone step lies in its reach, `ThorimRangedSpot`
(`ThorimCamp.cpp:357-374` before the fix) walks it to the row anyway, the longest way out, for slot 5 orb 0 across
the cone's axis. Replayed over w73's hard pulls (first shelter decision, zones ignored): 81 of 1073 shelter walks
took that fallback, the cone hit 24 (30%; row walks 27 of 819, steps 6 of 173) and killed 13 (8 before the first
tank death); walking the nearest point out of the cone within 20 yd and short of the row took 6 of the 24 out (4
dead), losing none.

**Fix** (Thorim files only): `ThorimCampConeStepOrExit` runs the cone step search in reach, else the same search out
to `min(20 yd, the row's distance)`, or 32 yd (`ULDUAR_THORIM_CAMP_CONE_EXIT_RADIUS`) when the row lies in the live
cone; `ThorimRangedSpot` and `ThorimCampWalkTarget` use it, the chain wait's affordability keeps the in-reach search;
the shelter note reads `slot N orb M exit`. Reader `--shelters` counts cone exits and their hits, with a test; boss
doc § Shelters and Chain Lightning. 10 and 25, both modes (normal mode rarely slows a walker); a real player's
own walk is untouched.

**Next window should show** (hard pulls, `--shelters`): cone exits in most pulls (w73 replay: 71 of the 81
fallbacks), exits hit well under 30%; camp Lightning Charge deaths with him standing before the first tank death
under 21 by a few; no rise in `--chainwait`'s camp chain deaths (exits end off the rows).

**Seen, not picked:** the opening's taunt DR (State failure 4: uld10 `603_11` +26.9 s strike, swaps at +27.3, 33.4
and 39.4 s immune, the DK held him to +48.2 s through the +46.9 s strike; double taunts 27, removing them cuts
modelled immune taunts 21 → 14); 4 normal pulls (late corridor); ring Blizzard steps in 9 of 13 lethal chains.

**Questions:**
- Q1 (plan, Thorim only): since R45 no bot healer dispels in phase 2, so Sif's Volley (−50%, every 13 s) and
  Frostbolt (−65%, her filler) stay on camp bots walking out of a lit cone: 36 of the 57 the cone hit on a shelter
  walk were slowed, most of the 21 camp deaths to it before the first tank death. Should bot healers who remove
  Magic (holy and disc priests, holy paladins) dispel Sif's slow off a camp bot standing in the lit cone during the
  5 s warning, one dispel per walker per orb, still after R44's strike heal? It costs a GCD or two per orb.
  Recommended: yes.

**Shared code touched:** none (Thorim camp and stands jobs, the Thorim state and constants, the Thorim reader and
its test, the boss doc).
