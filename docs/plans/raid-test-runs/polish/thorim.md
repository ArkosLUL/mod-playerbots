# Thorim polish log (25-man hard mode)

Reader: `tools/botobs/bosses/thorim.py` (`--deaths`, `--phase2`, `--blizzard`, `--chains`, `--shelters`,
`--slowdispel`, `--ringcone`, `--colossus`, `--runicsmash`, `--chainwait`, `--ringwait`, `--chaintiming`,
`--reaction`, `--frostnova`, `--spree`, `--stalled`, `--drift`, `--swings`, `--strikes`, `--holderheals`, `--takes`,
`--lateholds`, `--gauntlet`, `--startpack`, `--giantsight`, `--evade`, `--pettaunts`; the banner flags a starved server;
`raidtest.py report` runs `--summary` on every counted pull). Rounds 1-58: `history/thorim.md`.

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
none of 85 holds before +160 s. Pulls with both tanks up at +127 s: hard-mode kills 26 of 40 (w90), 43 of 70
(w86, w88); without, 3 of 17 and 1 of 12. B's priests are at 0-2% mana from +105-125 s.

**Compositions** (w90 jobs 4 and 7, build `fea718ac9`, R56 and R57, 61 pulls): hard-mode kills A 16 of 20, B 6 of 20 (2
normal, one stall), C 7 of 21 (2 normal); w88 (R56, 30 pulls) 7/3/3; w86 (64) 17/3/11. R58 runs in w91.

**Open failures, ranked** (w90, 57 hard pulls, 28 wipes):
1. The +106 s hold: 14 first tank deaths, every cooldown and external held (R57), 11 wiped; w86 and w88 11 of 82
   (R58 Q1).
2. Tank deaths from +126 s: first in 25 of 40 (w86, w88 56 of 70); R58.
3. Chain Lightning before the first tank death 0.96 a hard pull (w86, w88 0.95), Lightning Charge 0.61 (0.48),
   Volley 0.43 (0.34).
4. Healers dead early (job 4's B uld17, C uld6).
5. The late gauntlet: normal in 4 of 60 (w88 3 of 30, w86 9 of 64).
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
  steps for the Giant's cannot-reach flag — held (smash deaths 8 in 64 pulls → 0 in 60, normal 9 → 5).
- R57 (R54 Q1): late holds (`ThorimLateHolds`): a late taker opens on its longest ready cooldown, one elected
  healer external after it; both held in phase 2 while two tanks live — held from +126 s, worse in the +106 s hold.
- R58: the external's range as the core measures it, re-elected each scan, its mana kept; a missed strike starts a
  new late hold (`thorim.holdextended`) — pending.
- R59: no `flee` up the arena's rim, a bot on it jumps down, a stalled start-pack mob is sought
  (`thorim.packseek`) — pending.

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
- 2026-11-26 (twice): keep 4 healers, no fifth; don't ask again without something new.
- 2026-11-27: the ring's side slots at anchor ±105°; camp and healers within 16 yd of Sif's landing walk to 16+ yd
  before her Frost Nova, ring melee and tanks stay.
- 2026-11-28: the waiting tank holds only its auto-attack on Thorim until its taunt lands.
- 2026-11-28: polished at 8 of 10 hard-mode kills per composition on one build, whatever the deaths
  (`thorim.py --summary` decides hard mode).
- 2026-11-29: healers put the holder first for ~3 s before each strike from the +88 s one on (R44).
- 2026-11-29 (R45 Q1): keep the bear on Thorim; swap B's and C's Thorim tank to the third tank only if the bear still
  dies first by ~+120 s. Not met (w90's B +122 comes with R57's hold).
- 2026-11-29 (R48 Q1, built R51): healers dispel Sif's slow off a camp bot in a lit cone during the 5 s warning, once
  per walker per orb, after the strike heal; R45's dispel hold stays for the rest.
- 2026-11-29 (R52 Q1, no): the gauntlet squad keeps its burst cooldowns for phase 2.
- 2026-11-29 (R54 Q1, yes; built R57): from the ~+126 s strike (8 stacks) each strike swap's taker opens its hold
  with its longest ready survival cooldown, held back before then, and healers put one external on each new holder in
  turn (Pain Suppression, Guardian Spirit, Hand of Sacrifice, then Lay on Hands).
- 2026-11-30 (R57 Q1, yes with one change): the externals held from phase 2's start, the external as the holder's own
  cooldown ends, tank big cooldowns blocked after ~+126 s outside a late hold's opener; Lay on Hands only to a holder
  under 20%, the other three at once under 40%.

**Open questions:**
1. **R58 Q1: when should the saved tank cooldowns start?** Since R54 Q1 the tanks keep their big survival cooldowns,
   and the healers Pain Suppression, Guardian Spirit and Hand of Sacrifice, until the swap at about +126 s of phase 2.
   From that swap on it works: a tank died in 25 of the 40 pulls that got there with both tanks alive, before in 56 of
   70. But in 14 of 57 hard-mode pulls a tank now dies in the hold just before it (+106 to +126 s) with everything
   unused, and 11 of the 14 wiped (before: 11 of 82). Sif's Blizzard lies on the tanks in that hold, so it hurts as much
   as the next one. In the first 28 pulls five bears, two death knights and a warrior died there, no paladin.
   - 1 (recommended): bear, death knight and warrior start one swap earlier, at about +106 s; a paladin starts at
     about +166 s; a healer's cooldown goes to a tank with no big one of its own ready, or at once to one under 40%.
     The 4 to 7 cooldowns then cover the five holds from +106 to +186 s instead of two each on the first ones.
   - 2: every tank starts one swap earlier, the rest as now: the holds from about +166 s get nothing.
   - 3: keep +126 s.

## Round 59 (window 90 job 7: build fea718ac9, R56 and R57; R58 not judged)

**Data:** `window90-thorim-25n-job7.md` (session scratchpad `window90/window90/`); the picked stall
`603_193_thorim_1796029512` (uld11, B) tick by tick; all 589 Thorim traces from 2026-11-29 12:00 on (windows 86, 88
and 90 among them, 92 pulls in 88 and 90) through `--startpack` and a pre-lever flee count; both w90 jobs through
`--summary`. Scratch `thorim_r59_*.py`.

**Stop rules:** hard-mode kills A 16 of 20, B 6 of 20, C 7 of 21: not polished. Not stuck: the stall was never picked.

**Deaths** (job 7, 32 pulls): Thorim melee 324, Chain Lightning 60, Lightning Charge 42, Volley 28, Strike 18, Blizzard
18. First tank deaths +106 to +126 s 6 of 29 hard pulls (2 killed), from +127 s in 17 of 22 (State).

**The stall.** Five of the six start-pack mobs died by 0:36; nobody could attack the sixth.
- 0:06-0:16 balance druid Uldfas (gauntlet squad) kites a Captured Mercenary Soldier with the generic `flee` (five 5 yd
  hops) to the floor's north-east edge, (2161.0, −229.4), 42.6 yd from the centre. 0:16.160 the next hop, (2166.0,
  −229.5), climbs the stands there, z 420.15 → 431.6, and comes to rest at (2167.05, −228.62, 428.91); the Soldier
  follows to (2165.25, −228.82, 425.92).
- Over z 425 off the balcony `NearThorimEncounter` is false, so the druid has no squad, no walk back (the gather walk was
  refused at 0:16.97 by its own flee booking); it casts alone, no heal reaches it from 0:27.9, it dies at 0:45.
- The Soldier takes Uldfav (gate) as victim and stays on the rim for 44 minutes at 73.08%: it moves and snaps back ~1 yd
  (the core's `ChaseMovementGenerator` re-dispatches every update while its victim is out of sight), reaches (2177.3,
  −242.9, 429.4) by 10:00, deals no damage, never evades (raids have no no-path evade).
- Waiting from 0:45: the eight living gauntlet damage dealers pick it every tick (`thorim.dpstarget`), `AttackAction::Attack`
  refuses it without line of sight (`thorim dps priority action` FAILED), `dps assist` gives them Thorim, `drop target`
  takes him off again; nobody walks to it. The twelve arena bots pick nothing (`ThorimInArenaBox` ends at z 425). The
  bear leader stands at the lever, still `GO_FLAG_NOT_SELECTABLE` (five of six deaths). Healers top up. The raid is in
  combat with the Soldier, and Thorim with the zone.
- DungeonClear did nothing wrong but has no pull timeout; the chase jitter is the core's. Neither is changed.

**Other pulls:** none of the other 588 had 2 s without a living pack mob losing health before the lever (pulled 22-41 s);
no other mob was on the rim. Bots: 9 of 1945 pre-lever flees aimed past 43 yd of the centre, eight at this slope; five
climbed. w90 uld11 (603_164, the same pool) mage Uldfat stood at z 428.9 from 0:14 to its death at 5:12, off the books.

**Classification:** bugs (the strategy means every bot on the floor, and the pack dead).

**Fix** (Thorim files only; new `Jobs/ThorimStartPack`):
- `thorim rim flee hold`: a split bot's `flee` whose hop ends past 43 yd of the centre.
- `NearThorimEncounter` counts the rim (`OnThorimArenaRim`; not a balcony side), and `thorim rim drop action` jumps a bot
  down to 30 yd from the centre (not a seeker).
- `ThorimTickStartPack`: 6 s without a living pack mob losing health latches the farthest-out one (`thorim.packseek`);
  the gauntlet squad's non-healers but its bot leader walk to it until they see it (`thorim pack seek action`), a floor
  point that sees it if the path ends short. Followers seeking do not gather.
- Reader `--startpack`, tests; boss doc § The arena adds, § Known gaps (Lever), § Phase 1 split, § What a trace answers.
10 and 25, both modes, with or without a real player (a real leader's followers seek the same way). Not navprobed (no
Docker in a lane): the seek and the drop take heights, paths and sight from the live map.

**Next window should show** (`--startpack`): no bot or mob on the rim 1 s or more, or a bot there with a rim drop within a
second; `thorim rim flee hold` vetoes in a few pulls; no `thorim.packseek` latch (a latch means a stall: its mob must die
after it); lever p50 unchanged (28.4 s). The stall was 1 in 589, so a clean window alone proves little.

**Questions:** R58 Q1 (State, w90's numbers updated). **Shared code touched:** none.
