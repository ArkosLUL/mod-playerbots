# Thorim polish log (25-man hard mode)

Reader: `tools/botobs/bosses/thorim.py` (`--deaths`, `--phase2`, `--blizzard`, `--chains`, `--shelters`,
`--slowdispel`, `--ringcone`, `--colossus`, `--chainwait`, `--ringwait`, `--chaintiming`, `--reaction`, `--frostnova`,
`--spree`, `--stalled`, `--drift`, `--swings`, `--strikes`, `--holderheals`, `--takes`, `--gauntlet`, `--giantsight`,
`--pettaunts`; the banner flags a starved server; `raidtest.py report` runs `--summary` on every counted pull).
Rounds 1-52: `history/thorim.md`.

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
~+8.5, 34.5, 60.5, 86, 112 … s, roots within 15 yd (exact 3D) for 6 s 4.8-5.2 s later, so the +112 root lands 1 s
into the +116 orb's warning; all four Magic). **His swing:** 1.5 s, each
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

**Pace.** Snapshot gaps 250 ms in w73, w76, w79b and w80; w78 ran 265 and every corridor fight ~5-10% longer
(Touch → phase 2 p50 146 s against 139-141), which is most of w78's 11 normal pulls (w79b on the same code: 4).

**What kills raids.** Hard mode at ilvl 226 is a race against the Lightning Charge ramp (his melee per second grows
(1 + 0.15 n)²): a kill needs ~+180-210 s at 0.46-0.54 %/s, and the tanks fall first, mostly to his melee (34 of 47
first tank deaths, w79b + w80), the bear first in 27 of 34 B and C pulls at p50 ~+155 s, then his melee on the raid.
Wipes end with him at A 6-10%, C 3-30%, B 8-36% (w80). Damage dealers' phase 2 losses (w79b + w80, 54 hard pulls):
the ring's Blizzard steps out of reach p50 277 bot-s a pull (59 a Blizzard), deaths before the first tank death 1.9 a
pull (Chain Lightning 60, Lightning Charge 22, Volley 14), the gauntlet squad's arrival (first damage ranged p50 +18.1
s, melee +11.2; ranged 67 yd from the jump edge at phase 2, held on the balcony to +12.7 s), shelter walks ~18 bot-s.
B's healers are at 7-9% mana by +180 s. Normal mode: 0-3 deaths. The gauntlet still loses hard mode now and then
(Colossus and Giant fights 29-38 s in w80's two normal pulls).

**Compositions** (build `314ce38e2` with R52: w80 job 5, one pull per pool). Hard mode in 28 of 30 (normal C uld12,
uld24). Hard-mode kills A 7, B 3, C 2 (w79b on R51, `3276e215c`: 6, 2, 3): 80% met by none.

**Open failures, ranked** (w79b + w80):
1. The race: tank attrition under the stack ramp; B 3 of 10, C 2 of 8 hard pulls killed (w80).
2. Chain Lightning before the first tank death: 60 in 54 hard pulls (in the seed's group 26, slot to slot 17, ring
   and camp 16, 10 of the 14 ring-camp crossings through a Blizzard-stepped melee).
3. Lightning Charge before the first tank death: 22, 10 of them at the +121 cone under the +112 Frost Nova root (R53).
4. Late gauntlet: 2 of 30 normal (w79b 4, w78 11 on a slower server).
5. The opening's taunt DR; Volley and Frostbolt before the first tank death; shared code: self-res into hazards, a
   healthstone stopping a walk.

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
  action`) — held: Giant-fight idle 14.5 (w78) / 6.4 (w79b) → 0.7 bot-s a pull; the fight's p50 unchanged at one pace.
- R53: a camp Frost Nova step under 2.5 yd walks (`ThorimFrostNovaStepShort`) — pending.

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

## Round 53 (window 80 job 5: build 314ce38e2 with R52; window 79b job 1: build 3276e215c, R51)

**Data:** `window80-thorim.md` (session scratchpad `window80/window80/`) and `window79b-thorim.md`
(`window79b/window79b/`), their 60 traces, against w78's 30. Read through `--gauntlet`, `--giantsight`, `--blizzard`,
`--chains`, `--shelters`, `--ringcone`, `--frostnova`, `--swings`; scratch in the session scratchpad `thorim_r53/`
(corridor clock per pull, the race per hard pull, phase 2 damage-dealer idle by cause, chain and cone deaths before
the first tank death, nova steppers). Phase 2 code is the same on both builds (only Obsidian Sanctum, Anub'arak and
Yogg-Saron changed between them besides R52), and both ran at 250 ms, so the 54 hard pulls pool for phase 2.

**Stop rules:** hard-mode kills A 7, B 3, C 2 of 10 (`thorim.py` hard-mode latch); not polished. Stuck: R50 ring
chain, R51 slow dispel, R52 gauntlet, this round the Frost Nova step; not stuck.

**Per pull** (w80, hard unless noted; outcome, deaths, first tank death): A uld1 wipe 31 (+154), uld4 kill 3 (none),
uld7 wipe 32 (+176), uld10 kill 2 (+173), uld13 wipe 32 (+27, Chain Lightning on the DK), uld16 kill 20 (+193), uld19
kill 3 (+117), uld22 kill 1 (none), uld25 kill 12 (+179), uld28 kill 3 (+154). B uld2 kill 5 (+188), uld5 wipe 30
(+153), uld8 wipe 30 (+114), uld11 kill 10 (+189), uld14 wipe 30 (+183), uld17 kill 1 (none), uld20 wipe 30 (+138),
uld23 wipe 30 (+135), uld26 wipe 30 (+136), uld29 wipe 31 (+156). C uld3 wipe 30 (+134), uld6 wipe 32 (+119), uld9
wipe 32 (+158), uld12 normal kill 1, uld15 wipe 32 (+153), uld18 wipe 32 (+171), uld21 kill 13 (+170), uld24 normal
kill 1, uld27 wipe 32 (+137), uld30 kill 8 (+167). Deaths: Thorim melee 369, Lightning Charge 72, Chain Lightning 53,
Strike 28, Volley 22, Frostbolt 12, Blizzard 7; phase 1 Smash 3, Stomp 2 (a healer and a ranged, neither stepped),
Cleave 2, Runic Smash 2.

**R52 verdict** (gauntlet damage dealers without a target in the Giant fight, bot-seconds a pull): w78 14.5, w79b 6.4,
w80 0.7 (A 13.4 / 7.4 / 0, B 21.2 / 2.7 / 0, C 9.0 / 9.1 / 2.1); 34 sight steps and 55 holds. Held on its mechanic.
The Giant fight p50 w78 29.2, w79b 27.6, w80 28.3 s, and Touch → phase 2 p50 146.4, 138.9, 141.1: no gain past the
noise at one pace. Normal pulls 11 → 4 → 2: w79b's 4 on R51 code at 250 ms says the server pace, not R52, took w78's
count down; R52 is worth at most a pull or two.

**Failure picked: the race (rank 1).** No bug found in it this round: the losses above are the user's Blizzard step,
the corridor squad's walk, the deaths before the first tank death, and the stack ramp itself (R45 Q1's bear swap
waits on a first death by ~+120 s; p50 ~+155). **Second, independent and small: camp Frost Nova steps that never
walk.** `--frostnova` (new count), 54 hard pulls before the first tank death: 1326 steppers, 172 still 2.5 s after
their step note, 81 of them rooted, half of the 162 roots on camp bots within 16 yd of her (171 camp roots in
all); 20 cone hits on rooted camp bots, 10 dead.

**Root cause.** w79b uld2 (`603_61`), Sif lands at +111.9 at (2123, −264): Uldyah stands 15.3 yd off her, `thorim.novastep`
`step` at +112.2, then casts Arcane Power and Arcane Blast (+112.5, +115.0; the +114.4 one broken by `thorim.novabreak`),
walks only for the +116 orb's shelter at +116.5, is rooted at +116.8 14.9 yd off her and dies to the +121 cone.
`ThorimFrostNovaClearSpot` returns the nearest point 16 yd off her, 0.7 yd away; `IsThorimPhase2WalkDue`
(`ThorimStands.cpp:199`) takes `GetDistance(spot) <= ULDUAR_THORIM_PHASE2_SPOT_TOLERANCE` (1.0) as arrived, and
`WorldObject::GetDistance(Position)` subtracts the bot's 1.5 yd reach, so a step under 2.5 yd never walks. The root is
`WorldObjectSpellAreaTargetCheck`'s exact 3D 15 yd. Rooted non-walkers stood 13.5-15.7 yd off her at the landing
(p50 14.6, one at 11.5), the unrooted ones mostly 15-16 (69 of 91). Steppers 13.5+ yd off her stood still in 170
of 320, those under 13.5 in 2 of 1006. The +116 orb is the one Frost Nova overlaps: 10 of the 22 Lightning
Charge deaths before the first tank death came at its +121 cone.

**Classification:** bug (the user's 2026-11-27 rule walks the camp to 16+ yd before her Frost Nova).

**Fix** (Thorim files only): `ThorimFrostNovaStepShort` (`ThorimFrostNova.cpp`): an unrooted bot stepping for this
landing whose phase 2 point is its step, still inside 16 yd of her and more than 0.5 yd
(`ULDUAR_THORIM_FROST_NOVA_STEP_ARRIVE`) from the step; `IsThorimPhase2WalkDue` keeps its walk due then. Reader
`--frostnova` counts steppers still 2.5 s after their step note and those rooted, with a test; boss doc § Hard mode
and § What a trace answers. 10 and 25, hard mode only (no Sif in normal mode); a real player is never moved.

**Next window should show** (`--frostnova`, before the first tank death): steppers still 2.5 s on near 0 (172 in 54)
and their roots near 0 (81); camp roots under 1.6 a pull (3.2); cone hits on rooted camp bots under 0.2 a pull (0.37);
Lightning Charge deaths at the +121 cone and before the first tank death down (10 and 22 in 54).

**Seen, not picked:** the Blizzard step's uptime (above; the user's tactic, ring points ~12 s covered a Blizzard); the
corridor ranged's balcony hold (~5 s each past the walk) and Heroism at +5.7 s p50 before the corridor squad lands
(~0.7% of his health if it waited), both too small to ask; chains from a Blizzard-stepped melee into a still camp
body (pass 2 of the step drops the camp; 16 deaths before the first tank death); arcane mages' Evocation at +45-55 s.

**Questions:** none new; R52 Q1 stands.

**Shared code touched:** none (Thorim Frost Nova and stands jobs, the Thorim reader and its test, the boss doc).
