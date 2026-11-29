# Thorim polish log (25-man hard mode)

Reader: `tools/botobs/bosses/thorim.py` (`--deaths`, `--phase2`, `--blizzard`, `--chains`, `--shelters`,
`--slowdispel`, `--ringcone`, `--colossus`, `--chainwait`, `--ringwait`, `--chaintiming`, `--reaction`, `--frostnova`,
`--spree`, `--stalled`, `--drift`, `--swings`, `--strikes`, `--holderheals`, `--takes`, `--gauntlet`, `--giantsight`,
`--pettaunts`; the banner flags a starved server; `raidtest.py report` runs `--summary` on every counted pull).
Rounds 1-53: `history/thorim.md`.

## State

**Fight model.** The start pack (a mock fight in the arena) dies first; Sif casts Touch of Dominion 62507 20 s after
its last death (the lever goes at that death), and phase 2 must start within ~151.5 s of it or she casts 62565
(normal mode: Thorim −30% health, no Sif); normal from ~151.9 s (`--gauntlet`). Phase 2 starts only on a player's hit
on Thorim from above z 430, allowed once the Rune Giant dies. The arena squad holds the adds; the bot gauntlet squad
(12, two healers) pulls the lever, clears the corridor's two trash packs under the Runic Smash lanes, kills the Runic
Colossus (tanked ~4.4 yd south of him; Smash 62339, 3 s cast, 37k in a 10 yd frontal cone; Runic Barrier −51% damage
taken for 20 s, 10-24 s after the engage), the ramp's Honor Guards and Acolyte and the Rune Giant (held at (2187.79,
−432.78); Stomp knocks back 10 yd round him every 8 s), walks the balcony and hits him from `BALCONY_5`; Touch → phase
2 p50 140 s. No phase 2 by phase 1 + 5 min wipes the raid to the Lightning Orb. Phase 2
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

**Pace.** Snapshot gaps 250 ms since w79b; at 265 ms (w78) every corridor fight ran ~5-10% longer and 11 pulls went
normal (2-4 at 250).

**What kills raids.** Hard mode at ilvl 226 is a race against the Lightning Charge ramp (his melee per second grows
(1 + 0.15 n)²): a kill needs ~+185-215 s at 0.46-0.54 %/s, and the tanks fall first to 3 s spikes, not a drain (w80-82,
73 first tank deaths: p50 59-63k in the last 3 s against 46-47k health, his melee 72-77%, the strike 9-12%; intake
and healing level to then), the bear first in 41 of 51 B and C pulls, the DK in 20 of 22 A, then his melee on the
raid 30-50 s later. A long survival cooldown was up at 2 of the 73 (R54 Q1). Raid damage over +0-120 s: A and B
~133k/s, C ~127k (its ranged 51k against 61-64k). Wipes end with him at A 0-10%, B 1-24%, C 4-28% (w82). Damage
dealers' phase 2 losses (w79b + w80): the ring's Blizzard steps out of reach p50 277 bot-s a pull, deaths before the
first tank death 1.9 a pull, the gauntlet squad's arrival (first damage ranged +18 s, melee +11 s), shelter walks ~18
bot-s. B's healers are at 2-7% mana by +180 s (A 26%, C 25-35%). Normal mode: 0-3 deaths; the gauntlet loses hard
mode in ~2 of 30 pulls.

**Compositions** (build `cf8f4be34` with R53: w82 job 2, one pull per pool). Hard mode in 28 of 30 (normal C uld3,
uld6). Hard-mode kills A 6, B 0 (7 wipes at 1.2-3.4%), C 2 (w81 on R52 code, `67df0b13c`: 8, 2, 4); A 6-10, B 0-3,
C 2-5 for eight builds; 80% met by none.

**Open failures, ranked** (w80-82):
1. The race: tank spikes under the stack ramp, no long cooldown up (R54 Q1); B 0 of 10, C 2 of 8 hard pulls killed.
2. Chain Lightning before the first tank death: 21 in 28 hard pulls (w82; w79b + w80 60 in 54).
3. Lightning Charge before the first tank death: 11 (w82).
4. Frost Nova: 10 deaths (w82; w80 3, w81 1): ring melee at the +8.4 s landing (the user's rule keeps them), camp
   bots walked in by the Blizzard escape (R54), a step re-search that finds nothing under a fresh lit cone, slowed
   long steps.
5. Late gauntlet: 2 of 30 normal; the opening's taunt DR; Volley and Frostbolt before the first tank death; shared
   code: self-res into hazards, a healthstone stopping a walk.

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
  held (slot-chain tank kills 3 → 0, ring-crossing deaths unchanged).
- R51: the slow dispel in the lit cone (user R48 Q1) — held (cone deaths on slowed camp walkers 0.52 → 0.16 a pull;
  A's healer mana at +180 s 35% → 23%).
- R52: gauntlet damage dealers keep sight of the held Rune Giant — held (idle 14.5 → 0.7 bot-s a pull).
- R53: a camp Frost Nova step under 2.5 yd walks (`ThorimFrostNovaStepShort`) — held (before the first tank death
  steppers still 2.5 s on 93-97 → 4, camp roots 3.1 → 1.5 a pull); no cost to B seen.
- R54: the camp's Blizzard escape keeps 16 yd off a pending Frost Nova (`ThorimCampBlizzardEscape`) — pending.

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
- Not asked (R54): the third tank for the bear, since the user's +120 s condition is unmet (first tank death p50 B
  +163, C +136 s in w82) and C's third tank is a DK, first to die in 20 of 22 A pulls.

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

**Open questions:**
- **R54 Q1 (plan): survival cooldowns on a schedule at the late holds?** From the ~+126 s strike (8 stacks) each
  strike swap's taker opens its hold with its longest ready cooldown (Survival Instincts, Shield Wall or Last Stand,
  Divine Protection, Icebound Fortitude or Vampiric Blood), held back before then, and healers put one external on
  each new holder in turn (Pain Suppression, Guardian Spirit, Hand of Sacrifice, then Lay on Hands); reverses "class
  triggers only". Today one was up at 2 of 73 first tank deaths: bears spend Survival Instincts at p50 +73 s, Pain
  Suppression lands on a tank only at 10% or less (shared). B's 7 wipes at 1.2-3.4% need ~10 s more tank life, C
  ~20-40 s; my unmeasured estimate for the pair 15-30 s. Recommended: yes.

## Round 54 (window 82 job 2: build cf8f4be34 with R53; window 81 job 3: build 67df0b13c, R52 code)

**Data:** `window82-thorim-25n-job2.md` (session scratchpad `window82/window82/`) and `window81-thorim.md`
(`window81/window81/`), with w80's 30 as a second R52 baseline: all 90 traces through every reader section. Scratch
in the session scratchpad `thorim_r54/`: the race by composition, tank cooldowns and externals, tank intake by 20 s,
first tank deaths' last 3 s, camp roots by cause, Frost Nova deaths. Between w81 and w82 only R53 changed Thorim.

**Stop rules:** hard-mode kills (`thorim.py` latch) w82 A 6, B 0, C 2, w81 A 8, B 2, C 4; not polished. Not stuck:
R53 and this round pick the race, a plan change, asked as Q1.

**Per pull** (w82, hard unless noted; outcome, deaths, first tank death, a wipe's end health): A uld1 kill 4 (none),
uld4 wipe 32 (+136, 1.1%), uld7 kill 2 (+155), uld10 kill 5 (none), uld13 wipe 33 (+168, under 0.1%), uld16 kill 3
(+167), uld19 wipe 33 (+167, 4.4%), uld22 wipe 32 (+182, 10.2%), uld25 kill 3 (+136), uld28 kill 0 (none). B uld2
wipe 30 (+119, 21.4%), uld5 wipe 30 (+122, 23.7%), uld8 wipe 27 (+169, 3.4%), uld11 wipe 31 (+178, 1.5%), uld14 wipe
31 (+136, 3.0%), uld17 wipe 30 (+173, 1.2%), uld20 wipe 30 (+156, 2.3%), uld23 wipe 30 (+175, 2.1%), uld26 wipe 30
(+180, 3.2%), uld29 wipe 30 (+151, 15.0%). C uld3 and uld6 normal kills 2 and 1, uld9 wipe 31 (+115, 25.2%), uld12
wipe 32 (+154, 28.2%), uld15 wipe 32 (+118, 28.1%), uld18 wipe 31 (+113, 4.5%), uld21 wipe 30 (+118, 26.8%), uld24
wipe 32 (+183, 4.5%), uld27 kill 8 (+198), uld30 kill 6 (+167). Deaths: Thorim melee 448, Chain Lightning 54,
Lightning Charge 49, Strike 29, Volley 20, Frostbolt 14, Frost Nova 10, Blizzard 10; phase 1 Runic Smash 3, Honor
Guard 3, Smash 2, Cleave 2. Before the first tank death: Chain Lightning 21, Lightning Charge 11, Frost Nova 7, his
melee on non-tanks 6, Frostbolt 6, Volley 5 (a pull: A 2.6, B 0.7, C 3.0; w80 and w81 1.1-1.7, 1.1-1.8, 2.5-2.8).

**R53 verdict** (`--frostnova`, before the first tank death, w80 / w81 → w82 over 28 / 27 → 28 hard pulls): steppers
still 2.5 s on 93 / 97 → 4, rooted 45 / 46 → 4; camp roots 86 / 84 → 41; cone hits on rooted camp bots 10 / 2 → 3;
nova cast breaks 85 / 92 → 10. Held. **No cost to B seen:** its raid damage over +0-60 / 60-120 / 120-150 s 138.8 /
132.4 / 150.7k/s against 132.9 / 129.0 / 144.5k (w80 + w81), his health at +180 s 10.1% against 16.3%, deaths before
the first tank death 0.7 a pull against 1.1 / 1.8, first tank death p50 +163 against +156 s, healer mana at +120 s
31% against 19%; its 0 kills are 7 wipes at 1.2-3.4%. Frost Nova deaths rose (3, 1 → 10: ring melee 4 and a tank,
whom the user's rule keeps in place, and 5 camp), none from a short step (below).

**Failure picked: the race (rank 1), a plan change (Q1).** Raid damage over the first 120 s is A 133, B 133-139, C
127k/s; his health at +180 s p50 A 9.5, B 10.1, C 14.6%; kills land at +185-216 s. Both tanks' intake and their
healing plus absorbs stay level up to the first tank death (+140-160 s: 11-12k/s each way); the 73 first tank deaths
(w80-82) took p50 59-63k in their last 3 s against 46-47k health, his melee 72-77%, the strike 9-12%, and had a long
cooldown up twice (Survival Instincts 1, Pain Suppression 1; Hand of Sacrifice or Divine Guardian 16). In 83 hard
pulls: Survival Instincts 52, p50 +73 s, 2 from +126 s; Shield Wall 34, p50 +102 s; Last Stand 29, p50 +135 s; Pain
Suppression on a tank 27, from `PartyMemberToProtect` (`PartyMemberToHeal.cpp:203`, a tank at 10% or less);
Guardian Spirit 11. B's healers reach +180 s at 7% mana (A 26, C 35). No bug: the class triggers spend them as
written, by the user's choice.

**Second, independent and small: the camp's Blizzard escape walks into Sif's Frost Nova**, after R53 the largest
cause of camp roots before the first tank death: 18 of w82's 41 (w80 18 of 86, w81 4 of 84). uld2 (`603_30`): Sif
lands +112.3 at (2133, −242); Uldyae, 3.4 yd off her, steps at +112.7 toward (2124.6, −228.4), 16.0 yd off; at
+113.9 a zone takes over (`thorim sif blizzard action`, forced) and walks her to points 8.2, 9.5, 10.2 and 3.9 yd off
Sif; the nova roots and kills her at +117.4, 7.9 yd off. uld9 (`603_38`) Ulddau the same from +113.7. Cause:
`ThorimCampBlizzardEscape` (`ThorimCamp.cpp:473`) searches only the zones (11 yd), the 32 yd cap and the lit cone.
The other camp nova deaths: uld16 Uldkap's step re-search found nothing when the +16 s orb lit (`none` at +11.5) and
she walked back in; uld9 Ulddac crossed her radius arriving from the balcony; uld27 Ulecad stepped from 4.3 yd under
a Frostbolt slow.

**Classification:** bug (the user's 2026-11-27 rule puts the camp 16+ yd off her before her Frost Nova).

**Fix** (Thorim files only): while her nova is pending and the bot is unrooted, `ThorimCampBlizzardEscape` searches
first with her 16 yd circle added, else the zones only. Reader `--frostnova` counts camp roots after an accepted
Blizzard step ending inside 16 yd of her between the landing and the root, with a test; boss doc § Hard mode,
§ Known gaps and § What a trace answers. 10 and 25, hard mode only (no Sif in normal); a real player is never moved.

**Next window should show** (`--frostnova`, before the first tank death): roots after a Blizzard step inside 16 yd
near 0 (18 in 28); camp roots near 1.0 a pull (1.5); camp Frost Nova deaths down (5); Blizzard deaths not up (10).

**Seen, not picked:** ring melee killed by the +8.4 s landing's nova at 29-54% health (uld4 two, uld19); the nova
step's re-search failing under a fresh lit cone (uld16); B's healer mana.

**Questions:** Q1 (State § Open questions): survival cooldowns on a schedule from the ~+126 s strike; recommended yes.

**Shared code touched:** none (Thorim camp job, the Thorim reader and its test, the boss doc).
