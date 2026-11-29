# Thorim polish log (25-man hard mode)

Reader: `tools/botobs/bosses/thorim.py` (`--deaths`, `--phase2`, `--blizzard`, `--chains`, `--shelters`,
`--slowdispel`, `--ringcone`, `--colossus`, `--chainwait`, `--ringwait`, `--chaintiming`, `--reaction`, `--frostnova`,
`--spree`, `--stalled`, `--drift`, `--swings`, `--strikes`, `--holderheals`, `--takes`, `--gauntlet`, `--giantsight`,
`--pettaunts`; the banner flags a starved server; `raidtest.py report` runs `--summary` on every counted pull).
Rounds 1-51: `history/thorim.md`.

## State

**Fight model.** The start pack (a mock fight in the arena) dies first; Sif casts Touch of Dominion 62507 20 s after
its last death (the lever goes at that death), and phase 2 must start within ~151.5 s of it or she casts 62565
(normal mode: Thorim −30% health, no Sif); normal from ~151.9 s (`--gauntlet`). Phase 2 starts only on a player's hit
on Thorim from above z 430, allowed once the Rune Giant dies. The arena squad holds the adds; the bot gauntlet squad
(12, two healers) pulls the lever, clears the corridor's two trash packs under the Runic Smash lanes, kills the Runic
Colossus (tanked ~4.4 yd south of him; Smash 62339, 3 s cast, 37k in a 10 yd frontal cone; Runic Barrier −51% damage
taken for 20 s, 10-24 s after the engage), the ramp's Honor Guards and Acolyte and the Rune Giant (held at (2187.79,
−432.78); Stomp knocks back 10 yd round him every 8 s), walks the balcony and hits him from `BALCONY_5`. Gauntlet p50
(w76, 60 pulls): lever → Colossus engaged 63 s, Colossus 21.6, Giant engaged → dead 29, Giant → phase 2 21;
Touch → phase 2 p50 140 s (w73 139). No phase 2 by phase 1 + 5 min wipes the raid to the Lightning Orb. Phase 2
(Thorim 27.19 M): tanks hold him on the tank spot (2110.75, −252.65), the waiting tank on the off-tank spot (2107.25,
−252.65), a swap on every Unbalancing Strike (instant, a 15 s debuff; +6.3 s, then every 20 s ±0.6 s); a dead tank
loses its debuff (R46). Melee on a 3-slot ring (r 8.8, slots at anchor +105/+180/+255°, his melee range 9.08)
composed off a lit cone ≥60° apart (R38); ranged on 6 camp spots ≥11.6 yd apart, with shelter rows from the Lightning
Charge cone (lit orb 4.5-5.3 s ahead; ±37.5°), a cone step, or the nearest cone exit (R48); a camp bot mid-cast runs
no AI until the cast ends. Chain Lightning from +13 s every 15 s, landing p50 1.0-1.4 s after the lit, 8 targets at
×1.5 a hop (the 5th+ 30-100k), hop 8 yd (8.9 under Heroism), **players only**. Hard mode adds Sif: Volley (−50%, 4 s,
every 13 s), Frostbolt (−65%, 4 s), Blizzard (−65% zones along a bunny walking ~7 yd/s) and Frost Nova (she lands at
~+8.5, 34.5, 60.5, 86 … s, roots within 15 yd for 6 s 4.8-5.2 s later; all four Magic). **His swing:** 1.5 s, each
Lightning Charge stack (every 15 s from ~+16 s) +15% melee haste and damage, strikes included; only a parried white
swing hastens him further. **Taunt DR** (0x80000): 3 s, 65%, 42%, 27%, the fifth immune until 15 s after the last
aura fades; Twin Howl counts (R41). **Cannot-reach:** a failed chase path flags his chase target and he evades every
hit and taunt until a chase move dispatches or he casts Chain Lightning; the Giant does it too (w76 and w78 uld8:
regen to full, 32-39 s lost). **Healer priorities:** Cleanse 51-52, the strike heal 42, Dispel Magic 40-41 and the slow
dispel 41, critical heals 30-37.

**Gate.** From `e976e0bd8` Thorim's nodes and tick run only while he is `IN_PROGRESS`, but for the between-pulls rows.

**Rosters.** Tanks: A paladin + DK, B warrior + bear, C paladin + bear. Healers: A holy paladin, disc, resto shaman,
resto druid; B holy paladin, disc, resto shaman, holy priest; C disc, resto shaman, holy priest, resto druid (four, all
in the camp; Magic dispellers A 2, B 3, C 2). Every design has an enhancement shaman.

**Pace.** No pull flagged starved through w78, but w78's snapshot gaps ran 265 ms against w73's and w76's 250: every
corridor fight ran ~5-10% longer (Touch → phase 2 p50 146 s).

**What kills raids.** Hard mode at ilvl 226 is a race against the Lightning Charge ramp (his melee per second grows
(1 + 0.15 n)²): a kill needs ~+180-210 s at 0.46-0.54 %/s, wipes run 0.33-0.48, and the tanks fall first, mostly to
his melee (51 of 69 first tank deaths over w73-w76). B's healers are at 1-26% mana by +180 s. Before the first tank
death (w78, 19 hard pulls): Chain Lightning 15 (after a ring crossing 9), Thorim melee 5, Volley 4, Lightning Charge 4,
Frost Nova 3, Frostbolt 2. Normal mode: 0-3 deaths. **And the gauntlet loses hard mode:** normal pulls lose time over
several fights, the Colossus most (Runic Barrier in 11 of 11 normal fights at p50 +12.9 s, 13 of 19 hard at +15.5),
the Giant (+6 s) and the packs; R52 targets the Giant fight's idle damage dealers.

**Compositions** (build `1bab554cb` with R50 and R51: w78 job 3, one pull per pool). Hard mode in 19 of 30 (normal A
uld1, uld13, uld25; B uld5, uld8, uld17, uld26; C uld3, uld12, uld18, uld27). Hard-mode kills A 7 (all its hard pulls),
B 0, C 2 (w76: 5, 1, 5): 80% met by none.

**Open failures, ranked** (w78):
1. Late gauntlet: 11 of 30 normal (w76 12 of 60, w73 9 of 60); every one of A's misses.
2. The race: tank attrition under the stack ramp, B 0 of 6 and C 2 of 6 hard pulls killed.
3. Chain Lightning before the first tank death: 15 in 19 pulls, 9 after a ring crossing (w76 13 in 27).
4. The opening's taunt DR; pickups off a non-tank by a revived tank under 50%.
5. Volley, Blizzard, Frostbolt before the first tank death; the cone on the tanks; shared code: self-res into
   hazards, a healthstone stopping a walk.

**Fixes in place** (round: fix — verdict):
- R1-R16: phase 1 and gauntlet logistics (DPS hold until combat, arena anchors, lever, Giant walk, Colossus pull,
  corridor packs, lane waypoints, Rune Giant hold, balcony walk, flee and Revive Pet holds), `RingBodyBridgesChain`,
  off-tank spot (user), ring anchor and `RelatchRingAnchor`, cannot-reach step — held.
- R17-R20: covered ring melee step out of Blizzard, `avoid aoe` off ring melee (user); swap within 8 yd of the tank
  spot; class taunts from past 8 yd held while he's loose — held.
- R21-R22, R27-R28, R32: Blizzard step lead past other slots' jump, 11 yd off the bunny's walk, never across the lit
  cone — held.
- R23-R25: camp cone step 45° off the cone; channels break in the lit cone; gauntlet healers trail 15 yd — held.
- R26, R29, R33: camp walks for orbs 1-2 past another slot's body and ring walks under the lit orb ending in another
  group's jump wait for the chain (user), capped at the predicted cast + 0.5 s — partly held.
- R30-R31: `killing spree` held 5.5-9.0 s after the lit; stalled walks re-issue; waiting tank charges held — held.
- R36-R38: lit-orb camp cast breaks, ring side slots at ±105°, camp Frost Nova step (user), `ComposeRingSeparated` —
  held; Frost Nova step out of other groups' jump — mixed.
- R39-R42: the waiting tank swings only after its taunt (user); guardian taunt autocasts off (`b6ba65b80`, user); the
  bot he is on steps for a stale cannot-reach flag — held.
- R43-R44: Frost Nova walk back waits for the chain; holder first 3 s before each strike from +85 s (user) — held.
- R45: bot healers hold magic dispels in phase 2 — held; R51 exempts slowed walkers.
- R46: a strike swap needs a taker at 50%+ or above the holder — held.
- R47-R49: camp chain wait on the real walk, cone exits, orb 0 (user) — held.
- R50: a ring walk under the lit orb from another group's jump waits if it adds a group (`RingJumpGroups`) — partly
  held: tanks killed through a slot chain before the first tank death 3 → 0, ring-crossing deaths 0.48 → 0.47 a pull.
- R51: the slow dispel in the lit cone (user R48 Q1) — held: cone deaths on slowed camp walkers 0.52 → 0.16 a pull
  (hits 0.85 → 0.58), 138 of 139 dispels took the slow; A's healer mana at +180 s p50 35% → 23%.
- R52: gauntlet damage dealers keep sight of the held Rune Giant (`thorim giant sight hold`, `thorim giant sight step
  action`) — pending.

**Tried and rejected:**
- Balcony runner (user); the waiting tank stepping out of Blizzard (user, R18).
- A whole-ring rotation off the cone; the solver trading bearings for Blizzard (R17); a bearing threshold for the ring
  re-latch (R13); the tank anchor east (breaks 11 of 18 camp points); a 10-20 yd bunny lookahead (R22).
- A body-clearance first pass for the camp cone step (R23, R47).
- The chain wait without a reach guard or with a fixed 1.5 s cap (R26); the ring step on its own side of the bunny's
  path, a 10 yd ring lookahead (R27); the ring chain wait from any jump (R29).
- Kicking Sif's Frostbolt (`UNIT_FLAG_NOT_SELECTABLE`, R34); a Blizzard step inside his melee reach (R34); holding
  `reach melee` (R35); holding the waiting tank's weapon strikes (R40).
- R48 replays: a cone reach letting an expiring slow lapse; a chain wait only for walks under 70% of the time left; a
  wait released when a slow lands.
- Dispelling the Colossus' Runic Barrier (62338) or the Giant's Runic Fortification (62942): both DispelType 0.

**User answers in force:**
- 2026-11-22: hold the arena group at the drop until Thorim is in combat; off-tank spot (2107.25, −252.65), only the
  waiting tank stands there.
- 2026-11-23: no balcony runner, a faster gauntlet clear: the gauntlet tank waits at the lever and pulls the Colossus
  from his 30 yd stop, the Giant walked down to ~15 yd of the add fight, one more lane waypoint near y −360.
- 2026-11-24: covered ring melee step out of Blizzard and walk back, `avoid aoe` off ring melee; the waiting tank
  does not step out of Blizzard.
- Bot tanks spend defensives from their class triggers only.
- 2026-11-25 (orb 0 from 2026-11-29): camp walks for orbs 0-2 past another slot's body wait for the chain if the row
  or cone step stays in reach; ring walks and steps under the lit orb ending in another group's jump wait for the
  predicted cast (R50: from another group's jump too when the walk adds a group).
- 2026-11-26 (answered twice): keep 4 healers, no fifth; don't ask again unless something new changes the picture.
- 2026-11-27: the ring's side slots at anchor ±105°; camp and healers within 16 yd of Sif's landing walk to 16+ yd
  before her Frost Nova, ring melee and tanks stay.
- 2026-11-28: the waiting tank holds only its auto-attack on Thorim until its taunt lands.
- 2026-11-28: polished at 8 of 10 hard-mode kills per composition on one build, whatever the deaths
  (`thorim.py --summary` decides hard mode).
- 2026-11-29: healers put the holder first for ~3 s before each strike from the +88 s one on (R44).
- 2026-11-29 (R45 Q1): keep the bear on Thorim; swap B's and C's Thorim tank to the third tank only if the bear still
  dies first by ~+120 s. Not met through w78.
- 2026-11-29 (R48 Q1, built R51): healers who remove Magic dispel Sif's slow off a camp bot in a lit cone during the
  5 s warning, one dispel per walker per orb, after the strike heal; R45's hold stays for everything else.

- 2026-11-29 (R52 Q1, no): the gauntlet squad keeps its burst cooldowns held for phase 2; keep improving the
  gauntlet team's performance without DPS cooldowns.

**Open questions:** None.

## Round 52 (window 78 job 3: build 1bab554cb with R50 and R51)

**Data:** `window78-thorim.md` (session scratchpad `window78/window78/`), its 30 traces; against them w76 jobs 1 and 3
(60, `dae5037c9`) and w73 jobs 1 and 6 (60, `253ef11e8`). Read through `--gauntlet`, `--slowdispel`, `--ringwait`,
`--chains` (`ChainBridges` split by ring crossing), `--deaths`, `--phase2`, the new `--giantsight`; scratch in the
session scratchpad `thorim_r52/` (corridor segments per pull, snapshot pace, mob regen, idle bots by bearing).

**Stop rules:** hard-mode kills A 7, B 0, C 2 of 10; not polished. Stuck: R49 orb 0, R50 ring chain, R51 slow
dispel, this round the gauntlet; not stuck.

**Per pull:** A every hard pull killed (deaths 1-9), normal uld1, uld13, uld25 (0-1); B hard pulls all wiped (30-31),
normal kills uld5, uld8, uld17, uld26 (0-1); C kills uld9 3, uld30 17, wipes uld6, uld15, uld21, uld24, normal uld3,
uld12, uld18, uld27 (0-3). Deaths: Thorim melee 222, Chain Lightning 43, Lightning Charge 33, Strike 16, Volley 15.

**Why hard mode is lost** (Touch → phase 2; hard up to 150.5 s, normal from 151.9): w78 p50 146.4 s (p75 156.8), w76
139.8 (149.3), w73 139.1 (147.6). Neither R50 nor R51 runs before phase 2: `RingJumpGroups` needs `ringLatched`,
`ThorimSlowDispelTarget` a lit orb and `ThorimPhase2Active`; no other shared or Ulduar code changed between
`dae5037c9` and `1bab554cb` (Anub'arak, Yogg-Saron, Algalon only). W78's server ran slower (snapshot gap mean 265 ms
in 28 of 30 pulls, 250 in w73 and w76), and every corridor segment with it (pack 1 16.0 → 17.6 s, pack 2 16.7 → 18.9,
Colossus 21.6 → 23.2). Normal against hard pulls (w78 p50): Colossus 26.6 / 21.3 s (Barrier in 11 of 11 / 13 of 19,
p50 +12.9 / +15.5 s), Giant 33.0 / 26.8, packs and gaps 1-2 s each.

**Failure picked: damage dealers idle beside the held Rune Giant.** `--giantsight` (w76 + w78, 90 pulls): 1473
bot-seconds without a target during the Giant fight (16 a pull; 25 in the 23 normal pulls, up to 100), in 56 pulls.
Melee idle by place: compass bearing 120° off him 2-4 yd 91% of their snapshots, 4-6 yd 100%, 150° 4-6 yd 53%, every
other bearing under 13%. 245 of 264 idle stretches began after an accepted `set behind`. uld26 `603_119` (normal,
Touch → phase 2 153.5 s): Ulebay, Ulebar, Ulebaw `set behind` to (2184.8, −430.5, 427.9), 4.3 yd from him at 150°,
then `thorim dps priority action` FAILED every 10 s and loot and chat actions ran: 25-26 s each, 80 bot-seconds.
Cause: there the bot's line of sight to him fails, so `AttackersValue::IsValidTarget` (LOS) fires `invalid target`
→ `drop target` (logged before 39 of 77 w78 stretches) and `Attack` refuses him (`AttackAction.cpp:149`); nothing
moves a bot out but a Stomp or his death. `SetBehindTargetAction` (`MovementActions.cpp:2927-2963`) never tests
sight. Also ranged that chased a guard onto his platform (2160-2165, −436, 438), up to 45 bot-seconds.

**Classification:** bug (the squad is meant to kill him; nothing intends idling).

**Fix** (Thorim files only): `ThorimGiantBehindBlind` (`ThorimGauntlet.cpp`): a gauntlet non-healer bot, not the
Giant's victim or the bot leader, phase 1, the Giant in combat within 30 yd and its current target, with the
`set behind` spot it would walk to (the nearer of `GetNearPoint` at his facing ±108° that passes
`CheckCollisionAndGetValidCoords`) failing the bot's own LOS test (`isInLineOfSight` from the spot's eye to his
hit-sphere point); `thorim giant sight hold` blocks `SetBehind` then (review: it first vetoed on either spot, also
for a bot whose nearer spot was in sight; w78's accepted set-behind spots sat 893 of 1255 at bearings 75-135° off
him, 62 at 225-315°). `ThorimGiantSightStep`: the same bot, not moving, victimless or on him, its noted pick the
Giant and no LOS to him, walks (`thorim giant sight step action`, `ACTION_RAID + 1`) to the first point on a ring round him (melee
his melee range − 1, ranged its own distance clamped to 30 yd; 15° steps out from its own bearing) on the ground,
reachable and in sight. Reader `--giantsight` with a test; boss doc § Giant hold and § What a trace answers. 10 and
25, both modes; a real player is never moved, a real leader changes nothing.

**Estimated gain** (an idle bot-second ~1/9 s): ~5 of the 23 normal pulls turn hard (w78 uld18, uld26; w76 uld1,
uld19, uld6).

**Next window should show** (`--giantsight`): idle bot-seconds in the Giant fight near 0 (w76 + w78: 16 a pull),
none starting after `set behind`, sight steps and holds where they would have; the Giant fight p50 under 29 s;
fewer normal-mode pulls than 11 of 30 on a server pace near w76's (check the snapshot gap); no new Stomp or Rune
Detonation deaths among stepped bots.

**R50 verdict** (19 hard pulls against w76's 27): ring waits 27.2 a pull (26.4), waiters hit by the cone 0.68 (0.63);
ring-crossing chain deaths before the first tank death 9 (0.47 a pull; 0.48); tanks killed through a slot chain 0
(3). Partly held: the tank kills stopped, the crossing deaths did not drop. A 2, B 0, C 0 waiter chain deaths before
the first tank death.

**R51 verdict:** slowed camp bots in the lit cone 195 (10.3 a pull; w76 12.7), dispelled 139, 138 taking the slow
(A 45 of 64, B 53 of 56, C 41 of 75); cone hits on them 11 (0.58 a pull; 0.85), deaths 3 (0.16; 0.52), before the
first tank death 9 and 1 (11 and 4 in 27). Held. Healer mana at +180 s: A p50 23% (w76 35), B 1-26% (2-27), C 18-40%.

**Seen, not picked:** the Giant's cannot-reach evade after a Stomp knocks his tank uphill (w76 and w78 uld8, both
normal; 2 of 150 pulls); corridor Acolyte heals on Iron Ring Guards (1-10 s a pull); B's race.

**Questions:**
- **Q1. Should the gauntlet squad spend its burst cooldowns on the Runic Colossus and the Rune Giant?** Today
  `HoldBurstUntilTankEngagedMultiplier` and `UlduarBurstWindowMultiplier` hold every burst until Thorim is on the
  floor, so the corridor runs at base damage while 15-37% of pulls lose hard mode by 1-20 s, and A's three misses
  this window were all that. Bursting the two big fights (trinkets, Icy Veins, Rapid Fire, Bestial Wrath and the
  like, not Heroism) would cut several seconds; the cost is those cooldowns are down for the phase 2 opening, back by
  ~+45 s (2 min) or ~+105 s (3 min), and the arena squad's are untouched. Recommended: yes, personal burst only, on
  those two units.

**Shared code touched:** none (Thorim gauntlet job, triggers, actions, definition, the Thorim reader and its test,
the boss doc).
