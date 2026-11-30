# Thorim polish log (25-man hard mode)

Reader: `tools/botobs/bosses/thorim.py` (`--deaths`, `--phase2`, `--blizzard`, `--chains`, `--shelters`,
`--slowdispel`, `--ringcone`, `--colossus`, `--runicsmash`, `--chainwait`, `--ringwait`, `--chaintiming`,
`--reaction`, `--frostnova`, `--spree`, `--stalled`, `--drift`, `--swings`, `--strikes`, `--holderheals`, `--takes`,
`--lateholds`, `--gauntlet`, `--giantsight`, `--evade`, `--pettaunts`; the banner flags a starved server;
`raidtest.py report` runs `--summary` on every counted pull). Rounds 1-57: `history/thorim.md`.

## State

**Fight model.** The start pack (a mock fight in the arena) dies first; Sif casts Touch of Dominion 62507 20 s after
its last death (the lever goes at that death), and phase 2 must start within ~151.5 s of it or she casts 62565
(normal mode: Thorim −30% health, no Sif). Phase 2 starts only on a player's hit
on Thorim from above z 430, allowed once the Rune Giant dies. The arena squad holds the adds; the bot gauntlet squad
(12, two healers) pulls the lever, clears the corridor's two trash packs under the Runic Smash lanes (5 s cast every
8 s, ~9-10k a hit; the dodge takes the other lane), kills the Runic Colossus (tanked ~4.4 yd
south of him; Smash 62339, 3 s cast, 37k in a 10 yd frontal cone; Runic Barrier −51% damage taken for 20 s, 10-24 s
after the engage), the ramp's Honor Guards and Acolyte and the Rune Giant (held at (2187.79, −432.78); Stomp knocks
back 10 yd round him every 8 s), walks the balcony and hits him from `BALCONY_5`; Touch → phase 2 p50 ~135-140 s.
No phase 2 by phase 1 + 5 min wipes the raid to the Lightning Orb. Phase 2 (Thorim 27.19 M): tanks hold him on the
tank spot (2110.75, −252.65), the waiting tank on the off-tank spot (2107.25, −252.65), a swap on every Unbalancing
Strike (instant, a 15 s debuff; +6.3 s, then every 20 s ±0.6 s); a dead tank loses its debuff (R46). Melee on a
3-slot ring (r 8.8, slots at anchor +105/+180/+255°, his melee range 9.08) composed off a lit cone ≥60° apart (R38);
ranged on 6 camp spots ≥11.6 yd apart, with shelter rows from the Lightning Charge cone (lit orb 4.5-5.3 s ahead;
±37.5°), a cone step, or the nearest cone exit (R48); a camp bot mid-cast runs no AI until the cast ends. Tanks avoid half
the strikes to +106 s and at +146 s, one in ten at +126 and +166 s; an avoided one swaps nobody. Chain
Lightning from +13 s every 15 s, landing p50 1.0-1.4 s after the lit, 8 targets at ×1.5 a hop (the 5th+ 30-100k), hop
8 yd, **players only**. Hard mode adds Sif: Volley (−50%, 4 s, every 13 s), Frostbolt (−65%,
4 s), Blizzard (−65% zones along a bunny walking ~7 yd/s; on the tank spot +107-127, +147-167, +187+ s) and Frost Nova (she lands at ~+8.5, 34.5, 60.5, 86, 112 …
s, roots within 15 yd (exact 3D) for 6 s 4.8-5.2 s later, so the +112 root lands 1 s into the +116 orb's warning; all
four Magic). **His swing:** 1.5 s, each Lightning Charge stack (every 15 s from ~+16 s) +15% melee haste and damage,
strikes included; only a parried white swing hastens him further. **Taunt DR** (0x80000): 3 s, 65%, 42%, 27%, the
fifth immune until 15 s after the last aura fades; Twin Howl counts (R41). **Cannot-reach:** a failed chase path
flags his chase target and he evades every hit and taunt until a chase move dispatches or he casts Chain Lightning;
phase 1 mobs too: the Giant on his tank after a Stomp, corridor guards on a pet (R55-R56). **Healer priorities:**
Cleanse 51-52, the strike heal 42, Dispel Magic 40-41 and the slow dispel 41, critical heals 30-37.

**Rosters.** Tanks: A paladin + DK, B warrior + bear, C paladin + bear. Healers: A holy paladin, disc, resto
shaman, resto druid; B holy paladin, disc, resto shaman, holy priest; C disc, resto shaman, holy priest, resto druid (four, all in the camp; Magic dispellers A 2, B 3, C 2). Every design
has an enhancement shaman, and a demo warlock (Felguard) in the gauntlet squad.

**What kills raids.** Hard mode at ilvl 226 is a race against the Lightning Charge ramp (his melee per second grows
(1 + 0.15 n)²): a kill needs ~+185-215 s at 0.46-0.54 %/s, and the tanks fall first to 3 s spikes (p50 59-63k against
44-50k health), then his melee takes the raid 30-50 s later. Bears and DKs die first; a paladin holder died first in
none of 85 holds before +160 s. Pulls with both tanks up at +127 s: hard-mode kills 13 of 18 (w90), 43 of 70
(w86, w88); without, 1 of 10 and 1 of 12. B's priests are at 0-2% mana from +105-125 s. Normal mode: 0-3 deaths.

**Compositions** (w90 job 4, build `fea718ac9`, R56 and R57, 30 pulls): hard-mode kills A 7 of 10 (3 wipes at 4.5-6.9%),
B 3 (6 wipes, 1 normal), C 4 (5 wipes, 1 normal); w88 (R56) 7/3/3; w86 (64 pulls) 17/21, 3/22, 11/21.

**Open failures, ranked** (w90, 28 hard pulls, 14 wipes):
1. The +106 s hold: 8 first tank deaths (bear 5, DK 2, warrior 1), every cooldown and external held (R57), 7 wiped;
   w86 and w88 11 of 82 (R58 Q1).
2. Tank deaths from +126 s: first in 8 of 18 (w86, w88 56 of 70); R58.
3. Chain Lightning before the first tank death 0.96 a hard pull (w86, w88 0.95), Lightning Charge 0.61 (0.48),
   Volley 0.43 (0.34).
4. Two pulls lost healers early (B uld17, C uld6: arena Champions, Lightning Charge) and fell from +79 s.
5. The late gauntlet: normal in 2 of 30 (w88 3, w86 9 of 64); Runic Smash no deaths in 60 pulls.

**Fixes in place** (round: fix — verdict):
- R1-R25, R27-R28, R32: phase 1 and gauntlet logistics, `RingBodyBridgesChain`, `RelatchRingAnchor`, cannot-reach
  step; covered ring melee step out of Blizzard (lead past other slots' jump, 11 yd off the bunny's walk, never across
  the lit cone), `avoid aoe` off ring melee (user); swap within 8 yd of the tank spot; class taunts from past 8 yd
  held while he's loose; camp cone step 45° off; channels break in the lit cone; gauntlet healers trail 15 yd — held.
- R26, R29, R33: camp walks for orbs 1-2 past another slot's body and ring walks under the lit orb ending in another
  group's jump wait for the chain (user), capped at the predicted cast + 0.5 s — partly held.
- R30-R31: `killing spree` held 5.5-9.0 s after the lit; stalled walks re-issue; waiting tank charges held — held.
- R36-R38: lit-orb camp cast breaks, ring side slots at ±105°, camp Frost Nova step (user), `ComposeRingSeparated` —
  held; Frost Nova step out of other groups' jump — mixed.
- R39-R49: the waiting tank swings only after its taunt (user); guardian taunt autocasts off (`b6ba65b80`, user); the
  bot he is on steps for a stale cannot-reach flag; Frost Nova walk back waits for the chain; holder first 3 s before
  each strike from +85 s (user); healers hold magic dispels in phase 2 (R51 exempts slowed walkers); a strike swap
  needs a taker at 50%+ or above the holder; camp chain wait on the real walk, cone exits, orb 0 (user) — held.
- R50: a ring walk under the lit orb from another group's jump waits if it adds a group (`RingJumpGroups`) — partly.
- R51-R55: the slow dispel in the lit cone (user R48 Q1); gauntlet damage dealers keep sight of the held Rune Giant; a
  camp Frost Nova step under 2.5 yd walks; the camp's Blizzard escape keeps 16 yd off a pending Frost Nova; a pet a
  phase 1 mob's cannot-reach flag holds is recalled (`ThorimUnreachablePets`) — held.
- R56: the Runic Smash dodge breaks casts, re-issues stalled or refused walks, holds charges; the gauntlet leader
  steps for the Giant's cannot-reach flag — held (smash deaths 8 in 64 pulls → 0 in 60, normal 9 → 5).
- R57 (R54 Q1): late holds (`ThorimLateHolds`): a late taker opens on its longest ready cooldown, one elected
  healer external after it; both held in phase 2 while two tanks live — held from +126 s, worse in the +106 s hold.
- R58: the external's range as the core measures it, re-elected each scan, its mana kept; a missed strike starts a
  new late hold (`thorim.holdextended`) — pending.

**Tried and rejected:**
- Balcony runner (user); the waiting tank stepping out of Blizzard (user, R18).
- A whole-ring rotation off the cone; the solver trading bearings for Blizzard (R17); a bearing threshold for the ring
  re-latch (R13); the tank anchor east (breaks 11 of 18 camp points); a 10-20 yd bunny lookahead (R22).
- A body-clearance first pass for the camp cone step (R23, R47).
- The chain wait without a reach guard or with a fixed 1.5 s cap (R26); the ring step on its own side of the bunny's
  path, a 10 yd ring lookahead (R27); the ring chain wait from any jump (R29).
- Kicking Sif's Frostbolt (`UNIT_FLAG_NOT_SELECTABLE`, R34); a Blizzard step inside his melee reach (R34); holding
  `reach melee` (R35); holding the waiting tank's weapon strikes (R40).
- R48 replays: a cone reach letting an expiring slow lapse; a chain wait only under 70% of the time left or released
  by a slow.
- Dispelling 62338 (Colossus) or 62942 (Giant): DispelType 0.
- The third tank for the bear (not asked, R54): C's is a DK, first to die in 20 of 22 A pulls.
- A smash dodge to the nearest safe-lane waypoint for bots between the lanes (R56): it pulls melee off their pack.

**User answers in force:**
- 2026-11-22/24: hold the arena group at the drop until Thorim is in combat; only the waiting tank stands on the
  off-tank spot and it does not step out of Blizzard; covered ring melee step out and walk back, `avoid aoe` off them;
  no balcony runner; the gauntlet tank waits at the lever and pulls the Colossus from his 30 yd stop, the Giant walked
  down to ~15 yd of the add fight, one more lane waypoint near y −360.
- Bot tanks spend defensives from their class triggers only, but for the late holds (R54 Q1 below).
- 2026-11-25 (orb 0 from 2026-11-29): camp walks for orbs 0-2 past another slot's body wait for the chain if the row
  or cone step stays in reach; ring walks and steps under the lit orb ending in another group's jump wait for the
  predicted cast (R50: from another group's jump too when the walk adds a group).
- 2026-11-26 (twice): keep 4 healers, no fifth; don't ask again unless something new changes the picture.
- 2026-11-27: the ring's side slots at anchor ±105°; camp and healers within 16 yd of Sif's landing walk to 16+ yd
  before her Frost Nova, ring melee and tanks stay.
- 2026-11-28: the waiting tank holds only its auto-attack on Thorim until its taunt lands.
- 2026-11-28: polished at 8 of 10 hard-mode kills per composition on one build, whatever the deaths
  (`thorim.py --summary` decides hard mode).
- 2026-11-29: healers put the holder first for ~3 s before each strike from the +88 s one on (R44).
- 2026-11-29 (R45 Q1): keep the bear on Thorim; swap B's and C's Thorim tank to the third tank only if the bear still
  dies first by ~+120 s. Not met through w88 (p50 B +155, C +174); w90's B +122 comes with R57's hold (R58 Q1).
- 2026-11-29 (R48 Q1, built R51): healers dispel Sif's slow off a camp bot in a lit cone during the 5 s warning, once
  per walker per orb, after the strike heal; R45's dispel hold stays for the rest.
- 2026-11-29 (R52 Q1, no): the gauntlet squad keeps its burst cooldowns for phase 2; improve it without them.
- 2026-11-29 (R54 Q1, yes; built R57): from the ~+126 s strike (8 stacks) each strike swap's taker opens its hold
  with its longest ready survival cooldown, held back before then, and healers put one external on each new holder in
  turn (Pain Suppression, Guardian Spirit, Hand of Sacrifice, then Lay on Hands).
- 2026-11-30 (R57 Q1, yes with one change): the externals held from phase 2's start, the external as the holder's own
  cooldown ends, tank big cooldowns blocked after ~+126 s outside a late hold's opener; Lay on Hands only to a holder
  under 20%, the other three at once under 40%.

**Open questions:**
1. **R58 Q1: when should the saved tank cooldowns start?** Since R54 Q1 the tanks keep their big survival cooldowns,
   and the healers Pain Suppression, Guardian Spirit and Hand of Sacrifice, until the swap at about +126 s of phase 2.
   From that swap on it works: a tank died in 8 of the 18 pulls that got there with both tanks alive, before in 56 of
   70. But in 8 of 28 hard-mode pulls a tank now dies in the hold just before it (+106 to +126 s) with everything
   unused, and 7 of the 8 wiped (before: 11 of 82). Sif's Blizzard lies on the tanks in that hold, so it hurts as much
   as the next one. Five bears, two death knights and a warrior died there, no paladin.
   - 1 (recommended): bear, death knight and warrior start one swap earlier, at about +106 s; a paladin starts at
     about +166 s; a healer's cooldown goes to a tank with no big one of its own ready, or at once to one under 40%.
     The 4 to 7 cooldowns then cover the five holds from +106 to +186 s instead of two each on the first ones.
   - 2: every tank starts one swap earlier, the rest as now: the holds from about +166 s get nothing.
   - 3: keep +126 s.

## Round 58 (window 90 job 4: build fea718ac9 with R56, R57 and Lay on Hands under 20%; window 88: R56 alone)

**Data:** `window90-thorim-25n-job4.md` and `window88-thorim.md` (session scratchpad `window9N/window9N/`), all 60
traces through `--summary`, `--lateholds`, `--runicsmash`, `--evade`, `--gauntlet`, w90 `--holderheals`, `--takes`,
`--strikes`; w86's 64 as the baseline. Scratch in `thorim_r58/` (first tank death by 20 s band and cover, healer to
holder distance, dips, strikes landed by time, holder intake).

**Stop rules:** hard-mode kills A 7, B 3, C 4 of 10: not polished. Not stuck: R53-R54 and R57 picked the race, each
another defect; its deaths moved.

**Deaths** (30 pulls): Thorim melee 311, Chain Lightning 57, Lightning Charge 54, Volley 23, Strike 20, Blizzard 16,
Frostbolt 8.

**R56 verdict: held.** w88 and w90 (60 pulls): smash deaths 0 (w86 8 in 64); first hold of the hit: re-target refused
0 (182), charge 0 (76), cast 3 (31), repeat refused 53 (28: not near zero), no dodge 58; normal mode 5 (9 in 64),
B uld11 188.6 s in w90 (Colossus engaged 104 s after the lever, no smash hit); lever to Colossus p50 A 64.7, B 65.2,
C 67.5 s; no Giant stretch on the leader.

**R57 verdict** (`--lateholds`, hard pulls, w86 → w90, takes as R57 counted them): opened with a cooldown A 11 of 98 →
27 of 43, B 3 of 50 → 20 of 29, C 2 of 95 → 14 of 37; an external 15 → 22, 13 → 20, 17 → 18; holder dead in it 30 →
10, 36 → 14, 45 → 14; outside them with two tanks up 5 spent (w86 nearly all). Of the pulls at +127 s with both tanks
up a tank still died first in A 2 of 8, B 3 of 4, C 3 of 6 (w86 and w88 19 of 30, 18 of 18, 19 of 22). But first tank
deaths before +127 s: A 2 of 10, B 5 of 9, C 3 of 9 (0 of 30, 8 of 26, 4 of 26), p50 A none, B +122, C +169. Non-tank
deaths before the first tank death 2.8 a hard pull (2.3).

**Lay on Hands under 20%:** no external came off cooldown while an elected Lay on Hands waited. The wait cost two
holders: A uld16's DK at +182.4 sat at 31-33% for 1.6 s with Lay on Hands elected, Hand of Sacrifice spent
and the priest dead (wiped at 5.9%); A uld22's DK at +167.0: the paladin stepped past 30 yd, Lay on Hands was elected
and stayed so for 31 s with Hand of Sacrifice ready again in range (killed anyway). Four more holds passed Hand of
Sacrifice over the same way (uld14 +167, uld7 +147 and +167). It went out late in uld4, uld10 and uld13 (kills).

**Failure picked: tanks dying uncovered** (a tank death began 12 of the 14 hard wipes).
- *The +106 s hold* (8 first tank deaths, all with every cooldown ready; each was under 40% for 1.2-5.9 s before):
  R54 Q1's "held back before then". Holder dips under 40% in 23 of 26 such holds, so a low-health valve would spend
  as much as an earlier start. Holds where the tank had used one of the six: 0 of 20 died (w86, w88), else 12 of 62.
  Plan change, R58 Q1.
- *Externals refused* (12 late holds in 7 pulls with Hand of Sacrifice ready and none given): the election measured 30
  yd centre to centre; the far camp spots are 31.3-31.8 yd off the tank spot, the core casts to 33 (class-trigger
  Hands of Sacrifice landed at 31.4-31.8 yd in w86): 8 holds, uld1, uld2, uld10, uld28. Sticky Lay on Hands: 4.
  Priests at 0-2% mana could not pay Pain Suppression (uld2 +156 to +195; uld5, uld8 for part of a hold).
- *The second 20 s of a hold after a missed strike*: no new window, so nothing again and the class nodes blocked: w90
  10 at +147 s, the five paladins lived, DK uld1, uld22, bear uld8, uld23, warrior uld5 all died in it.

**Classification:** the last two bugs (R54 Q1: an external on each hold, covered end to end), the first asked.

**Fix** (Thorim files only):
- `ExternalReady` and the slow dispel use `IsWithinCombatRange`; `ElectHoldExternal` picks anew every scan, an electee
  kept only against others of its own spell.
- `thorim external mana hold` (multiplier, `ThorimOverdrawsExternal`; the strike heal's picks too): no healer cast that
  leaves its unspent Pain Suppression, Guardian Spirit or Hand of Sacrifice unpayable while two tanks live.
- `ThorimTickLateHolds`: a strike due on the holder (20 s from the last landed, 1 s slack) that left no debuff starts
  a new hold (`ThorimStrikeMissedSince`, `thorim.holdextended`): its next ready cooldown and one more external; a
  human holder's call re-arms. My reading of R54 Q1's "each new holder".
- Reader `--lateholds`: those windows, holders dead in an earlier hold with what had been spent, the probe's count;
  tests; boss doc § Late holds, § What a trace answers.
10 and 25, both modes; nothing presses a real player's buttons.

**Next window should show** (`--lateholds`, new counting; w90 as baseline): externals in late holds above A 22 of 50,
B 20 of 32, C 18 of 38, and no hold with Hand of Sacrifice ready, the paladin alive and none given; missed-strike
holds (w90 A 7, B 3, C 1; dead in them 3, 3, 0) with an external each and fewer dead; `thorim.holdextended` matching
them; `thorim external mana hold` vetoes only at low mana; first tank deaths after +127 s under 8 of 18. The +106 s
hold stays (A 2, B 5, C 3 first tank deaths before +127 s) until R58 Q1.

**Seen, not picked:** C's two retribution paladins spend Hand of Sacrifice and Lay on Hands on class triggers by +60 s;
B uld17 and C uld6 fell from +79 s with healers dead early; Runic Smash repeats refused.

**Questions:** R58 Q1 (State). **Shared code touched:** none.
