# Thorim polish log (25-man hard mode)

Reader: `tools/botobs/bosses/thorim.py` (`--deaths`, `--phase2`, `--blizzard`, `--chains`, `--shelters`,
`--slowdispel`, `--ringcone`, `--colossus`, `--chainwait`, `--ringwait`, `--chaintiming`, `--reaction`, `--frostnova`,
`--spree`, `--stalled`, `--drift`, `--swings`, `--strikes`, `--holderheals`, `--takes`, `--gauntlet`, `--pettaunts`;
the banner flags a starved server; `raidtest.py report` runs `--summary` on every counted pull). Rounds 1-50:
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
bearing to the orb at the cast), a cone step when a row is out of reach, or the nearest cone exit (R48); a camp bot
mid-cast runs no AI until the cast ends. Chain Lightning from +13 s every 15 s, landing p50 1.0-1.4 s after the lit
(a seed on a pet casts nothing), 8 targets at ×1.5 a hop (the 4th ~25k, the 5th+ 30-100k), hop 8 yd (8.9 under
Heroism), **players only**. Hard mode adds Sif: Volley (−50% speed, 4 s, every 13 s), Frostbolt (−65%, 4 s, her
filler on a random player), Blizzard (−65% in a zone; its bunny walks a fixed path at ~7 yd/s dropping a 10 s zone
every 2 s) and Frost Nova: she lands at ~+8.5, 34.5, 60.5, 86, 112, 137 … s, roots everyone within 15 yd for 6 s
4.8-5.2 s later (all four Magic; the strongest slow applies). **His swing:** 1.5 s, each Lightning Charge stack (one
a cone, every 15 s from ~+16 s) +15% melee haste and damage, strikes included; the tanks' slows hold him at 1.2x
90-98% of the time; only a parried white swing hastens him. **Taunt DR** (0x80000): 3 s, 65%, 42%, 27%, the fifth
immune until 15 s after the last aura fades; Twin Howl counts (R41). **Cannot-reach:** a failed chase path flags his
chase target and he evades every hit and taunt; a victim change keeps it until a chase move dispatches or he casts
Chain Lightning. **Healer priorities:** Cleanse 51-52, R44's strike heal 42, Dispel Magic 40-41 and R51's slow
dispel 41, critical heals 30-37; a dispel takes a random Magic aura.

**Gate.** From `e976e0bd8` Thorim's nodes and tick run only while he is `IN_PROGRESS`, but for the between-pulls rows
(nature resistance, aspect hold, fall rescue, follow-master reset); the per-bot stale reset runs at fight end.

**Rosters.** Tanks: A paladin + DK, B warrior + bear, C paladin + bear (the third tank sits out). Healers: A holy
paladin, disc, resto shaman, resto druid; B holy paladin, disc, resto shaman, holy priest; C disc, resto shaman, holy
priest, resto druid (four at 25, user; all in the camp; Magic dispellers A 2, B 3, C 2). Every design has an
enhancement shaman (Feral Spirit).

**Pace.** The banner flags a pull with over 10% of its time in snapshot gaps past 350 ms (w58-w76 none counted).

**What kills raids.** Hard mode at ilvl 226 is a race against the Lightning Charge ramp (his melee per second on a
tank grows (1 + 0.15 n)², n +1 every 15 s): a kill needs ~+180-210 s at 0.46-0.54 %/s (his health p50 ~43% at +120
s, ~27% at +150 in every build since w73), wipes run 0.33-0.48, and the tanks fall first: first tank death p50 w76 A
+167 (3 of 9 none), B +155, C +174; over w73-w76's 78 hard pulls his melee made
51 of 69 first tank deaths, strikes 10, the cone 3, Blizzard 3, Chain Lightning 2. B's healers are at 2-29% mana by
+180 s. Then his melee kills the raid. Before the first tank death, w76's 27 hard pulls: Chain Lightning 20 (camp 12,
ring 8), Volley 9, Lightning Charge 6 (camp 6), Thorim melee 5, Blizzard 4, Frostbolt 2, Frost Nova 1, Dark Rune
Champion 1 (w73's two jobs: 75 and 55). Normal mode: 0-2 deaths.

**Compositions** (build `dae5037c9` with R48 and R49: w76 job 1, one pull per pool; R50 and R51 not pulled). Hard
mode in 27 of 30, normal in A uld19, B uld26, C uld3. Hard-mode kills A 5, B 1, C 5 (R47's build: job 1 8, 3, 4; job
6 6, 1, 3): 80% met by none.

**Open failures, ranked** (w76):
1. The race: tank attrition under the stack ramp, the bear first in most B and C pulls.
2. Chain Lightning 20 before the first tank death: ring crossings 13 in 6 casts (walks under the lit orb from another
   group's jump, R50; a cone-held slot recomposed onto, uld20; opening chains under lust), camp 7 (one through an
   R48 exit, uld10, 4 dead).
3. Lightning Charge: camp 6 before the first tank death (w73 26 and 10, R48); it hit 23 of the 342 slowed camp bots
   in the lit cone, 14 dead (R51); on the tanks (orbs 4 and 5) 10 deaths over 78 pulls, 3 of them the first.
4. The opening's taunt DR: swaps, pickups and class taunts immune before the first tank death, built by the first
   swap at +13-19 s (R20 waits for the tank spot), pickups and a melee DPS pulling him off the holder (w76 uld6).
5. Pickups off a non-tank by a revived tank under 50% (no floor).
6. Late gauntlet: 3 of 30 normal (w73 9 of 60).
7. Volley, Blizzard, Frostbolt before the first tank death; Blizzard on the tanks; priest wand shots on a held boss;
   shared code: self-res into hazards, a healthstone stopping a walk.

**Fixes in place** (round: fix — verdict):
- R1-R16: phase 1 and gauntlet logistics (DPS hold until combat, arena anchors, lever, Giant walk, Colossus pull,
  corridor packs, lane waypoints, Rune Giant hold, balcony walk, flee and Revive Pet holds), `RingBodyBridgesChain`,
  off-tank spot (user), ring anchor and `RelatchRingAnchor`, cannot-reach step — held.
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
- R45: bot healers hold magic dispels in phase 2 (`thorim healer dispel hold`) — held; R51 exempts slowed walkers.
- R46: a strike swap needs a taker at 50%+ or above the holder — held.
- R47: the camp chain wait tests the walk the bot takes, cone steps included — held.
- R48: with no row or step in reach, the nearest cone exit (`ThorimCampConeStepOrExit`, note `exit`) — held (camp
  cone deaths before the first tank death 26/10 → 6).
- R49: the camp chain wait covers orb 0 (`ULDUAR_THORIM_CHAIN_WAIT_ORBS`, user R47 Q1) — held (41 waits, no cone
  hit).
- R50: a ring walk under the lit orb from another group's jump waits if it adds a group (`RingJumpGroups`) —
  pending.
- R51: the slow dispel in the lit cone (`thorim slow dispel action`, user R48 Q1) — pending.

**Tried and rejected:**
- Balcony runner (user); the waiting tank stepping out of Blizzard (user, R18; R19 found no point out of hop range).
- A whole-ring rotation off the cone (two turns per orb cycle); the solver trading bearings for Blizzard (R17, swung
  slots onto each other); a bearing threshold for the ring re-latch (R13); the tank anchor east (breaks 11 of 18
  camp points); a 10-20 yd bunny lookahead (R22).
- A body-clearance first pass for the camp cone step (R23: saved 4, lost 6; R47: in reach for 12 of 46 slot 5 orb 0
  steps).
- Replayed: the chain wait without a reach guard or with a fixed 1.5 s cap (R26); the ring step on its own side of
  the bunny's path, a 10 yd ring lookahead (R27); the ring chain wait from any jump (R29: 7 chains grew; R50 keeps
  the exemption for walks adding no group).
- Kicking Sif's Frostbolt (`UNIT_FLAG_NOT_SELECTABLE`, R34); a Blizzard step inside his melee reach (no clear point,
  R34); holding `reach melee` (R35: nothing changed); holding the waiting tank's weapon strikes (R40: lost damage).
- Replayed (R48): a cone reach letting an expiring slow lapse (4 hits saved, 2 lost); a chain wait only for walks
  under 70% of the time left (unholds walks past other bodies); a wait released when a slow lands (saves none).

**User answers in force:**
- 2026-11-22: hold the arena group at the drop until Thorim is in combat; off-tank spot (2107.25, −252.65), only the
  waiting tank stands there.
- 2026-11-23: no balcony runner, a faster gauntlet clear: the gauntlet tank waits at the lever and pulls the Colossus
  from his 30 yd stop, the Giant walked down to ~15 yd of the add fight, one more lane waypoint near y −360.
- 2026-11-24: covered ring melee step out of Blizzard and walk back, `avoid aoe` off ring melee; the waiting tank
  does not step out of Blizzard.
- Bot tanks spend defensives from their class triggers only.
- 2026-11-25 (orb 0 from 2026-11-29, R47 Q1): camp walks for orbs 0-2 past another slot's body wait for the chain if
  the row or cone step stays in reach (R26, R49); ring walks and steps under the lit orb ending in another group's
  jump wait for the predicted cast (R29, R33; R50: from another group's jump too when the walk adds a group).
- 2026-11-26 (answered twice): keep 4 healers, no fifth; don't ask again unless something new changes the picture.
- 2026-11-27: the ring's side slots at anchor ±105°; camp and healers within 16 yd of Sif's landing walk to 16+ yd
  before her Frost Nova, ring melee and tanks stay.
- 2026-11-28: the waiting tank holds only its auto-attack on Thorim until its taunt lands (R39-R40).
- 2026-11-28: polished at 8 of 10 hard-mode kills per composition on one build, whatever the deaths
  (`thorim.py --summary` decides hard mode).
- 2026-11-29: healers put the holder first for ~3 s before each strike from the +88 s one on (R44).
- 2026-11-29 (R45 Q1): keep the bear on Thorim; swap B's and C's Thorim tank to the third tank (B prot paladin, C
  blood DK) only if the bear still dies first by ~+120 s. Not met through w76: the bear stays.
- 2026-11-29 (R48 Q1, yes; built R51): bot healers who remove Magic (holy and disc priests, holy paladins) dispel
  Sif's slow off a camp bot standing in a lit cone during the 5 s warning, one dispel per walker per orb, after R44's
  strike heal; R45's phase 2 dispel hold stays for everything else.

**Open questions:** None.

## Round 51 (no new window: the user's R48 Q1 built on window 76's data; R50 merged, not pulled)

**Data:** `window76-thorim-25n-job1.md` (session scratchpad `window76/window76/`; build `dae5037c9` with R48 and
R49), already read in R50; its 27 hard-mode traces through the new `--slowdispel` for a baseline; scratch in the
session scratchpad `thorim_r51/` (each trace's `--slowdispel` totals and their sum).

**Stop rules:** hard-mode kills A 5, B 1, C 5 of 10 on `dae5037c9`, none at 80%. Stuck: R48 picked the camp cone, R49
the user's orb 0, R50 the ring chain; this round builds the user's R48 Q1; not stuck.

**R50 verdict:** none, not pulled (window 76 ran R48 and R49, judged held in R50).

**Change: the user's R48 Q1 (yes, 2026-11-29).** Since R45 (`thorim healer dispel hold`) no bot healer dispels in
phase 2, so Sif's Volley (−50%, 4 s, every 13 s) and Frostbolt (−65%) stay on camp bots that must walk out of a lit
cone: in w73, 36 of the 57 shelter walkers the cone hit were slowed (R48). Baseline (w76, 27 hard pulls,
`--slowdispel`): 340 lit orbs with a cone; 342 camp members stood in the cone under Volley or Frostbolt, not rooted,
within the 4.8 s warning; the cone hit 23 and killed 14 (before the first tank death 258, 11 hit, 4 dead). Before
R45, healer dispels ran ~43 a pull (w68, 943 in 22 pulls).

**Fix** (Thorim files only): `ThorimSlowDispelTarget` (`ThorimHealing.cpp`): a Heal-role priest or paladin (holy and
disc priests, holy paladins), alive, in phase 2 and the 4.8 s after the lit (`state.lightningOrbLitMs`,
`ULDUAR_THORIM_LIGHTNING_CHARGE_WARNING_MS`), picks the nearest member within its spell's max range and in sight
that counts (`MemberCounts`), stands on the floor, `TakesRangedSpot`, is not rooted, carries Volley or Frostbolt
(62580/62604, 62583/62601), stands in the lit cone (`InLightningChargeConeRanged`) and has taken no dispel this orb
(`ThorimMine::slowDispelLitMs`); `CanCastSpell` gates it. `thorim slow dispel action` (`ACTION_CRITICAL_HEAL + 11`:
the strike heal at 42 first, class heals 30-37 after) casts Dispel Magic or Cleanse; `ThorimNoteSlowDispel` stamps
the walker's orb and writes `thorim.slowdispel` (healer, the walker as text). R45's block still vetoes the class
dispel actions; the new action is not on its list and is a plain `Action` (no `Spell` family), so the chain wait's
cast hold leaves it alone; the dispel is instant. 10 and 25 (both spell ids), both modes (normal mode has no Sif in
phase 2: nothing fires); a real player in the camp is dispelled like a bot, a real healer dispels as he likes.
Reader `--slowdispel` (per orb: the slowed in the cone, dispels with healer and delay, whether a slow fell within
0.5 s, cone hits and deaths dispelled apart) with tests; boss doc, the dispel hold paragraph and § What a trace
answers.

**Next window should show** (hard pulls, `--slowdispel`): dispels on most slowed camp members in the cone (w76
baseline 342 in 27 pulls, ~13 a pull), nearly all taking the slow, few `off the slowed`; cone hits and deaths on
those walkers under w76's 23 and 14 (11 and 4 before the first tank death); camp Lightning Charge deaths before the
first tank death at or under 6; healer mana at +180 s no lower than w76's (B 2-29%). R50's checks stand
(`--ringwait`, ring-crossing chain deaths under 13).

**Seen, not picked:** rooted walkers in the cone are left out (the answer names the slow; Frost Nova has its own
step); Volley 9 and Frostbolt 2 deaths before the first tank death (w76) are damage, not the slow.

**Questions:** none.

**Shared code touched:** none (Thorim healing job, state, triggers, actions and definition, the Thorim reader and its
test, the boss doc).
