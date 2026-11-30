# Thorim polish log (25-man hard mode)

Reader: `tools/botobs/bosses/thorim.py` (`--deaths`, `--phase2`, `--blizzard`, `--chains`, `--shelters`,
`--slowdispel`, `--ringcone`, `--colossus`, `--runicsmash`, `--chainwait`, `--ringwait`, `--chaintiming`,
`--reaction`, `--frostnova`, `--spree`, `--stalled`, `--drift`, `--swings`, `--strikes`, `--holderheals`, `--takes`,
`--lateholds`, `--holds`, `--gauntlet`, `--startpack`, `--giantsight`, `--evade`, `--pettaunts`; the banner flags a
starved server; `raidtest.py report` runs `--summary` on every counted pull). Rounds 1-59: `history/thorim.md`.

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
4 s), Blizzard (−65% zones along a bunny walking ~7 yd/s; on the tank spot +107-127, +147-167, +187+ s) and Frost Nova
(she lands at ~+8.5, 34.5, 60.5, 86, 112 … s, roots within 15 yd (exact 3D) for 6 s 4.8-5.2 s later, so the +112 root
lands 1 s into the +116 orb's warning; all four Magic). **His swing:** 1.5 s, each Lightning Charge stack
(every 15 s from ~+16 s) +15% melee haste and damage,
strikes included; only a parried white swing hastens him further. **Taunt DR** (0x80000): 3 s, 65%, 42%, 27%, the
fifth immune until 15 s after the last aura fades; Twin Howl counts (R41). **Cannot-reach:** a failed chase path
flags his chase target and he evades every hit and taunt until a chase move dispatches or he casts Chain Lightning;
phase 1 mobs too: the Giant on his tank after a Stomp, corridor guards on a pet (R55-R56). **Healer priorities:**
Cleanse 51-52, the strike heal 42, Dispel Magic 40-41 and the slow dispel 41, critical heals 30-37.

**Rosters.** Tanks: A paladin + DK, B warrior + bear, C paladin + bear. Healers: A holy paladin, disc, resto
shaman, resto druid; B holy paladin, disc, resto shaman, holy priest; C disc, resto shaman, holy priest, resto druid
(all in the camp; Magic dispellers A 2, B 3, C 2). Each has an enhancement shaman and a demo warlock (Felguard).

**What kills raids.** Hard mode at ilvl 226 is a race against the Lightning Charge ramp (his melee per second grows
(1 + 0.15 n)²): a kill needs ~+185-215 s at 0.46-0.54 %/s, and the tanks fall first to 3 s spikes (p50 59-63k against
44-50k health), then his melee takes the raid 30-50 s later. Bears and DKs die first, a paladin almost never before
+146 s. Pulls with both tanks up at +127 s: hard-mode kills 29 of 47 (w91), 26 of 40 (w90); without, 1 of 17 and 3 of
17. **B against A** (w90, w91, 81 pulls): same damage (Thorim at +125 s 39%); no paladin to hold half of it, so a tank
dead before +127 s in 20 of 41 (A 7 of 40); no resto druid, so its disc is at 8% mana at +120 s (A 28%) and its bear in
the +106 s hold healed 7.5k/s (C's 9.0k/s), dead in 11 of 23 (C's 5); healers dead early twice as often (below).

**Compositions** (w91 jobs 4 and 8, build `59007f607`, R56-R58, 66 pulls): hard-mode kills A 18 of 20 (9 and 9 of 10:
done), B 4 of 23, C 8 of 21 (2 normal); w90 (R56, R57, 61 pulls) 16 of 20, 6 of 20, 7 of 21.

**Open failures, ranked** (w91, 64 hard pulls, 34 wipes: A 2, B 19, C 13):
1. The +106 s hold: 10 first tank deaths (B 7), all but one wiped (w90 14); R60.
2. Healers dead before +106 s (w90, w91: A 5 of 40, B 10 of 41, C 11 of 40 pulls; 3 kills, else 56 in 95): Chain
   Lightning 10 of 39, five at +27 s; Lightning Charge 9, five at +46 s (Frost Nova's root ending on Volley and Blizzard
   slows); Volley 8, four at +44 s.
3. First tank deaths from +127 s: A 10 of 18 pulls (one before +185), B 11 of 11 (7), C 17 of 18 (7); R60. The strike
   ending a hold killed 25 tanks from +160 s, p50 at 48%.
4. Before the first tank death Chain Lightning 1.05 a hard pull (w90 0.96), Lightning Charge 0.33, Volley 0.36.
5. The late gauntlet: normal in 2 of 66 (w90 4 of 61).
6. A start-pack mob out of sight holds the pull: 1 of 589 pulls; R59.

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
  steps for the Giant's cannot-reach flag — held.
- R57 (R54 Q1): late holds (`ThorimLateHolds`): a late taker opens on its longest ready cooldown, one elected
  healer external after it; both held in phase 2 while two tanks live — held from +126 s.
- R58: the external's range as the core measures it, re-elected each scan, its mana kept; a missed strike starts a
  new late hold (`thorim.holdextended`) — held.
- R59: no `flee` up the arena's rim, a bot on it jumps down, a stalled start-pack mob is sought
  — pending.
- R60 (R58 Q1): late holds from 6 stacks, a paladin's own from 10; the external to a holder with none ready — pending.

**Tried and rejected:**
- A whole-ring rotation off the cone; the solver trading bearings for Blizzard (R17); a bearing threshold for the ring
  re-latch (R13); the tank anchor east (breaks 11 of 18 camp points); a 10-20 yd bunny lookahead (R22).
- A body-clearance first pass for the camp cone step (R23, R47).
- The chain wait without a reach guard or with a fixed 1.5 s cap (R26); the ring step on its own side of the bunny's
  path, a 10 yd ring lookahead (R27); the ring chain wait from any jump (R29).
- Kicking Sif's Frostbolt (`UNIT_FLAG_NOT_SELECTABLE`, R34); a Blizzard step inside his melee reach (R34); holding
  `reach melee` (R35); holding the waiting tank's weapon strikes (R40).
- R48 replays: a cone reach letting a slow lapse; a chain wait only under 70% of the time left or released by a slow.
- Dispelling 62338 (Colossus) or 62942 (Giant): DispelType 0.
- The third tank for the bear (R54): C's is a DK, first to die in 20 of 22 A pulls.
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
- 2026-11-26 (twice): keep 4 healers; don't ask again without something new.
- 2026-11-27: the ring's side slots at anchor ±105°; camp and healers within 16 yd of Sif's landing walk to 16+ yd
  before her Frost Nova, ring melee and tanks stay.
- 2026-11-28: the waiting tank holds only its auto-attack on Thorim until its taunt lands.
- 2026-11-28: polished at 8 of 10 hard-mode kills per composition on one build, whatever the deaths (`--summary`).
- 2026-11-29: healers put the holder first for ~3 s before each strike from the +88 s one on (R44).
- 2026-11-29 (R45 Q1): keep the bear on Thorim; swap B's and C's Thorim tank to the third tank only if the bear still
  dies first by ~+120 s (w91 B's p50 +122 s: judge it on R60's window).
- 2026-11-29 (R48 Q1, built R51): healers dispel Sif's slow off a camp bot in a lit cone during the 5 s warning, once
  per walker per orb, after the strike heal; R45's dispel hold stays for the rest.
- 2026-11-29 (R52 Q1, no): the gauntlet squad keeps its burst cooldowns for phase 2.
- 2026-11-29 (R54 Q1, yes; built R57): a late swap's taker opens on its longest ready survival cooldown, saved till
  then; healers put one external on a holder (Pain Suppression, Guardian Spirit, Hand of Sacrifice, Lay on Hands).
- 2026-11-30 (R57 Q1, yes with one change): the externals held from phase 2's start, tank big cooldowns blocked
  outside a late hold's opener; Lay on Hands only to a holder under 20%, the other three at once under 40%.
- 2026-11-30 (R58 Q1, option 1, built R60): bear, DK and warrior open from the ~+106 s swap, a paladin from ~+166 s; a
  healer's cooldown to a tank with no big one of its own ready, or at once to one under 40%; R58's missed-strike hold
  stays.

**Open questions:**
1. **R60 Q1: should a paladin tank under 40% in the hold at about +106 s get a healer's saved cooldown?** Since R60 (your
   answer to R58 Q1) the healers put Pain Suppression, Guardian Spirit or Hand of Sacrifice at once on any tank that falls
   under 40% from about +106 s of phase 2 on. In the last 121 pulls a paladin tank fell under 40% in 31 of its 38 holds
   there with nothing used, under 20% in 7, and died in none. So where it has that hold most pulls spend one of two or
   three healer cooldowns on it, and from about +166 s the other tank may find none left.
   - 1 (recommended): before about +126 s a paladin gets it only under 20%.
   - 2: keep 40% for every tank.

## Round 60 (window 91 jobs 4 and 8: build 59007f607, R56-R58; R59 not judged)

**Data:** `window91-thorim-25n-job4.md` and `-job8.md` (session scratchpad `window91/window91/`), all 66 traces through
`--summary`, `--lateholds`, `--gauntlet`, `--holderheals`, `--strikes`; w90's 61 as the baseline. Per-hold intake, healing
and dips became `--holds`; scratch `thorim_r60/` (healers by design, deaths before the first tank death, externals
ready and not given, Thorim's health by time).

**Stop rules:** hard-mode kills A 18 of 20, B 4 of 23, C 8 of 21: not polished. Not stuck: R58's defects are gone.

**Deaths** (66 pulls): Thorim melee 741, Chain Lightning 147, Lightning Charge 122, Strike 62, Volley 54, Blizzard 45.

**R58 verdict: held** (`--lateholds` to the first tank death, w90 → w91):
- Externals in late holds A 30 of 52 → 42 of 60, B 20 of 30 → 31 of 32, C 30 of 43 → 37 of 56. Late holds with Hand of
  Sacrifice ready, its paladin alive and none given A 13, B 8 → 0, 0; Pain Suppression or Guardian Spirit B 7, C 5 → 0, 0.
- Missed-strike holds: 24 (4 with an external, none with its own, 14 dead) → 22 (19, 7, 10 dead: A 1 of 7, B 7 of 8, C 2
  of 7); `thorim.holdextended` 23.
- `thorim external mana hold` 413 vetoes, all at 9% mana or less, p50 2%.
- Both tanks up at +127 s: first tank death before +185 s A 5 of 15 → 1 of 18, B 5 of 10 → 7 of 11, C 8 of 15 → 7 of 18;
  hard-mode kills 13 of 15 → 17 of 18, 6 of 10 → 4 of 11, 7 of 15 → 8 of 18. A gained all of it: its DK and paladin
  open again by +166 s, a bear has one cooldown. From +186 s C's eight holds had nothing, six died.
- The +106 s hold, unchanged: first tank deaths A 1, B 7, C 2.

**B against A** (w90 and w91, 81 hard pulls; State § What kills raids). First tank death of B's 31 wipes: before +106 s 7,
in the +106 s hold 13, later 11; of A's 6: 1, 2 (it killed after 4 more), 3. Without an early healer death A kills 32 of
35, B 10 of 31, C 14 of 29. A swing at +106 s: DK 16k, bear 15-16k, warrior 14k, paladin 13-14k.

**Classification:** plan change, answered yes (R58 Q1 option 1).

**Fix** (Thorim files only):
- `ULDUAR_THORIM_LATE_HOLD_STACKS` 8 → 6 (the 6th lands ~+91 s; 125 swaps at +104-110 s had 6-7, every +86 s one 5),
  `ThorimLateHoldOpenStacks` 10 for a paladin (9 at +147, 10-11 at +167). `holdLate` became
  `holdStacks`; the human tank's call uses the same thresholds.
- `ExternalDue`: 2 s into the hold, to a holder with none of the six running, begun in the hold (`holdCovered`, read off
  the aura, a human's too) or ready. Gone: the cast as its own cooldown ends or ahead of the next strike. Under 40% (Lay
  on Hands 20%) at once, as before.
- My readings: one cooldown a hold, so a tank that opened gets no second but under 40%; a ready one left unused 5 s into a
  hold that should open counts as none ready (a DK short of runes, a human who does not press); a paladin before ~+166 s
  has one ready, so a missed strike's new hold gives it nothing but the 40% rule.
- Reader: `--lateholds` from 6 stacks (a paladin's `its own saved`, the health an external went out at, lowest health,
  `neither`), `--holds`, `--deaths` names the healers dead before the first tank death; tests; boss doc § Late holds,
  § Known gaps, § What a trace answers.
10 and 25, both modes: stacks and auras only; nothing presses a real player's buttons.

**Next window should show** (`--lateholds` to the first tank death, w91 in brackets):
- +106 s holds of a bear, DK or warrior opened with a cooldown in nearly all (0 of 36), first tank deaths in the hold B 2 or
  fewer of 20 (7 of 23), A and C 0-1 (1, 2); paladins `its own saved` to +147 s, Divine Protection at +167 or +187 s.
- Late holds with neither A 25 of 79, B 16 of 52, C 39 of 83 → paladins' before +166 s only; at +186 s C's 8 of 8 → under
  half. Externals on a holder that opened only under 40% (`at N%`).
- First tank death p50 B after +160 s (+122), hard-mode kills B from 17% toward its 10 of 31 without early healer deaths
  and up; A still 9 of 10. If strikes ending a hold still kill as many (25 from +160 s), ask for the external at the strike.
- R59's checks as its round says.

**Seen, not picked:** early healer deaths (failure 2) are the next pick, B's other half; a bear's extra dip under 40% on top
of Survival Instincts (20 of 28 at +126 s) still takes an external; Hand of Sacrifice's healer died within 13 s of 8 of 63
casts; no cooldown before +106 s (9 tanks died of 42 that fell under 20%, most with healers already dead).

**Questions:** R60 Q1 (State). **Shared code touched:** none.
