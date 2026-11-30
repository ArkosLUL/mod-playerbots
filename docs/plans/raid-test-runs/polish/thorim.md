# Thorim polish log (25-man hard mode)

Reader: `tools/botobs/bosses/thorim.py` (`--deaths`, `--phase2`, `--blizzard`, `--chains`, `--shelters`,
`--slowdispel`, `--ringcone`, `--colossus`, `--runicsmash`, `--chainwait`, `--ringwait`, `--chaintiming`,
`--reaction`, `--frostnova`, `--spree`, `--stalled`, `--drift`, `--swings`, `--strikes`, `--holderheals`, `--takes`,
`--lateholds`, `--gauntlet`, `--giantsight`, `--evade`, `--pettaunts`; the banner flags a starved server;
`raidtest.py report` runs `--summary` on every counted pull). Rounds 1-56: `history/thorim.md`.

## State

**Fight model.** The start pack (a mock fight in the arena) dies first; Sif casts Touch of Dominion 62507 20 s after
its last death (the lever goes at that death), and phase 2 must start within ~151.5 s of it or she casts 62565
(normal mode: Thorim −30% health, no Sif); normal from ~151.9 s (`--gauntlet`). Phase 2 starts only on a player's hit
on Thorim from above z 430, allowed once the Rune Giant dies. The arena squad holds the adds; the bot gauntlet squad
(12, two healers) pulls the lever, clears the corridor's two trash packs under the Runic Smash lanes (5 s cast every
8 s, one lane at a time, ~9-10k a bunny hit; the dodge holds the other lane), kills the Runic Colossus (tanked ~4.4 yd
south of him; Smash 62339, 3 s cast, 37k in a 10 yd frontal cone; Runic Barrier −51% damage taken for 20 s, 10-24 s
after the engage), the ramp's Honor Guards and Acolyte and the Rune Giant (held at (2187.79, −432.78); Stomp knocks
back 10 yd round him every 8 s), walks the balcony and hits him from `BALCONY_5`; Touch → phase 2 p50 ~135-140 s.
No phase 2 by phase 1 + 5 min wipes the raid to the Lightning Orb. Phase 2 (Thorim 27.19 M): tanks hold him on the
tank spot (2110.75, −252.65), the waiting tank on the off-tank spot (2107.25, −252.65), a swap on every Unbalancing
Strike (instant, a 15 s debuff; +6.3 s, then every 20 s ±0.6 s); a dead tank loses its debuff (R46). Melee on a
3-slot ring (r 8.8, slots at anchor +105/+180/+255°, his melee range 9.08) composed off a lit cone ≥60° apart (R38);
ranged on 6 camp spots ≥11.6 yd apart, with shelter rows from the Lightning Charge cone (lit orb 4.5-5.3 s ahead;
±37.5°), a cone step, or the nearest cone exit (R48); a camp bot mid-cast runs no AI until the cast ends. Chain
Lightning from +13 s every 15 s, landing p50 1.0-1.4 s after the lit, 8 targets at ×1.5 a hop (the 5th+ 30-100k), hop
8 yd (8.9 under Heroism), **players only**. Hard mode adds Sif: Volley (−50%, 4 s, every 13 s), Frostbolt (−65%,
4 s), Blizzard (−65% zones along a bunny walking ~7 yd/s) and Frost Nova (she lands at ~+8.5, 34.5, 60.5, 86, 112 …
s, roots within 15 yd (exact 3D) for 6 s 4.8-5.2 s later, so the +112 root lands 1 s into the +116 orb's warning; all
four Magic). **His swing:** 1.5 s, each Lightning Charge stack (every 15 s from ~+16 s) +15% melee haste and damage,
strikes included; only a parried white swing hastens him further. **Taunt DR** (0x80000): 3 s, 65%, 42%, 27%, the
fifth immune until 15 s after the last aura fades; Twin Howl counts (R41). **Cannot-reach:** a failed chase path
flags his chase target and he evades every hit and taunt until a chase move dispatches or he casts Chain Lightning;
phase 1 mobs too: the Giant on his tank after a Stomp (w76-78 32-39 s, w86 23 and 6.7 s; R56), corridor guards on a
pet in their reach (w84, R55). **Healer priorities:**
Cleanse 51-52, the strike heal 42, Dispel Magic 40-41 and the slow dispel 41, critical heals 30-37.

**Gate.** From `e976e0bd8` Thorim's nodes and tick run only while he is `IN_PROGRESS`, but for the between-pulls rows.

**Rosters.** Tanks: A paladin + DK, B warrior + bear, C paladin + bear. Healers: A holy paladin, disc, resto
shaman, resto druid; B holy paladin, disc, resto shaman, holy priest; C disc, resto shaman, holy priest, resto druid (four, all in the camp; Magic dispellers A 2, B 3, C 2). Every design
has an enhancement shaman, and a demo warlock (Felguard) in the gauntlet squad.

**Pace.** Snapshot gaps 250 ms since w79b; at 265 ms (w78) every corridor fight ran ~5-10% longer and 11 pulls went
normal.

**What kills raids.** Hard mode at ilvl 226 is a race against the Lightning Charge ramp (his melee per second grows
(1 + 0.15 n)²): a kill needs ~+185-215 s at 0.46-0.54 %/s, and the tanks fall first to 3 s spikes, not a drain (w80-82,
73 first tank deaths: p50 59-63k in the last 3 s against 46-47k health, his melee 72-77%, the strike 9-12%), the bear
first in 41 of 51 B and C pulls, the DK in 20 of 22 A, then his melee on the raid 30-50 s later. A long survival
cooldown was up at 2 of the 73. First tank death p50 (w86, hard) A +187, B +162, C +173 s. Wipes end with him at
A 0-23%, B 2-55%, C 4-22% (w86). B's healers are at 1-18% mana by +180 s (A 5-36%, C 2-32%). Normal mode:
0-3 deaths. **The late
gauntlet** (w86, 9 of 64 normal): corridor Runic Smash deaths in 4, the Giant's cannot-reach on the bear 2, the Giant
left on a healer up the ramp 1, a slow Colossus with no death 2 (C's squad deals ~85% of A's on him).

**Compositions** (build `02dde2f88` with R55: w86 jobs 1 and 2, 64 pulls). Hard-mode kills A 17 of 21 (job 1 8 of 10,
the done rule met), B 3 of 22 (14 wipes, 5 normal), C 11 of 21 (6 wipes, 4 normal); w84 8/2/1; A 6-10, B 0-3,
C 1-6 a 10-pull job for ten builds.

**Open failures, ranked** (w86):
1. The race: tank spikes under the stack ramp, no long cooldown up (R57 builds R54 Q1); B 14 wipes in 22, C 6 in 21.
2. The late gauntlet: 9 of 64 (B 5, C 4; causes above).
3. Chain Lightning before the first tank death: 43 in 47 hard pulls (w84 17 in 26).
4. Lightning Charge 20, Volley 18 before the first tank death (w86, 47 hard pulls).
5. Corridor Runic Smash: ~9 players hit a pull, 153 of 554 with no dodge (between the lanes); Frost Nova 8 deaths.

**Fixes in place** (round: fix — verdict):
- R1-R16: phase 1 and gauntlet logistics (DPS hold until combat, arena anchors, lever, Giant walk, Colossus pull,
  corridor packs, lane waypoints, Rune Giant hold, balcony walk, flee and Revive Pet holds), `RingBodyBridgesChain`,
  off-tank spot (user), ring anchor and `RelatchRingAnchor`, cannot-reach step — held.
- R17-R25, R27-R28, R32: covered ring melee step out of Blizzard, `avoid aoe` off ring melee (user), the step lead
  past other slots' jump, 11 yd off the bunny's walk, never across the lit cone; swap within 8 yd of the tank spot;
  class taunts from past 8 yd held while he's loose; camp cone step 45° off the cone; channels break in the lit cone;
  gauntlet healers trail 15 yd — held.
- R26, R29, R33: camp walks for orbs 1-2 past another slot's body and ring walks under the lit orb ending in another
  group's jump wait for the chain (user), capped at the predicted cast + 0.5 s — partly held.
- R30-R31: `killing spree` held 5.5-9.0 s after the lit; stalled walks re-issue; waiting tank charges held — held.
- R36-R38: lit-orb camp cast breaks, ring side slots at ±105°, camp Frost Nova step (user), `ComposeRingSeparated` —
  held; Frost Nova step out of other groups' jump — mixed.
- R39-R49: the waiting tank swings only after its taunt (user); guardian taunt autocasts off (`b6ba65b80`, user); the
  bot he is on steps for a stale cannot-reach flag; Frost Nova walk back waits for the chain; holder first 3 s before
  each strike from +85 s (user); healers hold magic dispels in phase 2 (R51 exempts slowed walkers); a strike swap
  needs a taker at 50%+ or above the holder; camp chain wait on the real walk, cone exits, orb 0 (user) — held.
- R50: a ring walk under the lit orb from another group's jump waits if it adds a group (`RingJumpGroups`) — partly
  held (slot-chain tank kills 3 → 0, ring-crossing deaths unchanged).
- R51-R53: the slow dispel in the lit cone (user R48 Q1); gauntlet damage dealers keep sight of the held Rune Giant
  (idle 14.5 → 0-8 bot-s a pull); a camp Frost Nova step under 2.5 yd walks — held.
- R54: the camp's Blizzard escape keeps 16 yd off a pending Frost Nova — held (Frost Nova deaths 10 → 3).
- R55: a pet a phase 1 mob's cannot-reach flag holds is recalled (`ThorimUnreachablePets`) — held (no gauntlet mob
  on a pet in 64 pulls, w84 2 for 49 s).
- R56: the Runic Smash dodge breaks casts, re-issues stalled or refused walks, holds charges; the gauntlet leader
  steps for the Giant's cannot-reach flag — pending.
- R57 (R54 Q1): late holds (`ThorimLateHolds`): a late taker opens on its longest ready cooldown, one elected
  healer external after it; both held in phase 2 while two tanks live — pending.

**Tried and rejected:**
- Balcony runner (user); the waiting tank stepping out of Blizzard (user, R18).
- A whole-ring rotation off the cone; the solver trading bearings for Blizzard (R17); a bearing threshold for the ring
  re-latch (R13); the tank anchor east (breaks 11 of 18 camp points); a 10-20 yd bunny lookahead (R22).
- A body-clearance first pass for the camp cone step (R23, R47).
- The chain wait without a reach guard or with a fixed 1.5 s cap (R26); the ring step on its own side of the bunny's
  path, a 10 yd ring lookahead (R27); the ring chain wait from any jump (R29).
- Kicking Sif's Frostbolt (`UNIT_FLAG_NOT_SELECTABLE`, R34); a Blizzard step inside his melee reach (R34); holding
  `reach melee` (R35); holding the waiting tank's weapon strikes (R40).
- R48 replays: a cone reach letting an expiring slow lapse; a chain wait only under 70% of the time left; a wait
  released by a slow.
- Dispelling the Colossus' Runic Barrier (62338) or the Giant's Runic Fortification (62942): both DispelType 0.
- Not asked (R54): the third tank for the bear (R45 Q1's +120 s unmet; C's third tank is a DK, first to die in 20 of
  22 A pulls).
- Not built (R56): a dodge to the nearest safe-lane waypoint for bots between the lanes: no death in w86, and it
  pulls mid-corridor melee off their pack each cast.

**User answers in force:**
- 2026-11-22: hold the arena group at the drop until Thorim is in combat; off-tank spot (2107.25, −252.65), only the
  waiting tank stands there.
- 2026-11-23: no balcony runner, a faster gauntlet clear: the gauntlet tank waits at the lever and pulls the Colossus
  from his 30 yd stop, the Giant walked down to ~15 yd of the add fight, one more lane waypoint near y −360.
- 2026-11-24: covered ring melee step out of Blizzard and walk back, `avoid aoe` off ring melee; the waiting tank
  does not step out of Blizzard.
- Bot tanks spend defensives from their class triggers only, but for the late holds (R54 Q1 below).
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
  dies first by ~+120 s. Not met through w86.
- 2026-11-29 (R48 Q1, built R51): healers who remove Magic dispel Sif's slow off a camp bot in a lit cone during the
  5 s warning, one dispel per walker per orb, after the strike heal; R45's hold stays for everything else.
- 2026-11-29 (R52 Q1, no): the gauntlet squad keeps its burst cooldowns held for phase 2; keep improving the
  gauntlet team's performance without DPS cooldowns.
- 2026-11-29 (R54 Q1, yes; built R57): from the ~+126 s strike (8 stacks) each strike swap's taker opens its hold
  with its longest ready survival cooldown (Survival Instincts, Shield Wall or Last Stand, Divine Protection,
  Icebound Fortitude or Vampiric Blood), held back before then, and healers put one external on each new holder in
  turn (Pain Suppression, Guardian Spirit, Hand of Sacrifice, then Lay on Hands); this replaces "class triggers only"
  for those late holds.

- 2026-11-30 (R57 Q1, yes with one change): R57's readings of R54 Q1 stay (healers' four externals held from
  phase 2's start, the external as the holder's own cooldown ends, tank big cooldowns blocked after ~+126 s
  outside a late hold's opener), but Lay on Hands goes only to a holder under 20% (was 40%; the other three still
  go at once under 40%). Built by the orchestrator before R57's first window.

**Open questions:** none.

## Round 57 (no new window: R54 Q1 built on window 86's data; R56 merged, not pulled)

**Data:** `window86-thorim-25n-job1.md` and `-job2.md` (session scratchpad `window86/window86/`): all 64 traces
through the new `--lateholds`. Scratch in the session scratchpad `thorim_r57/` (tank cooldowns and externals by phase
and target, holder deaths by time into the hold, the ten spells' DBC rows).

**Stop rules:** w86 is R56's data (hard-mode kills A 17 of 21, B 3 of 22, C 11 of 21): A meets the done rule, B and
C do not; not polished. Not stuck: R53-R54 picked the race and waited on Q1, answered; this round builds it. No
verdict on R56 (merged, not pulled).

**Deaths:** as R56 (history): Thorim melee 617, Chain Lightning 105, Lightning Charge 101, Strike 46, Volley 38;
first tank death p50 A +187, B +162, C +173 s.

**Failure picked: the race (rank 1), building the user's R54 Q1 answer.** Baseline (`--lateholds` over w86's 55
hard pulls; a late hold is a tank-to-tank take at 8+ stacks): late holds A 98, B 50, C 95; opened with one of the
six cooldowns 11, 3, 2; given an external 15, 13, 17; holder dead in its hold 30, 36, 45. Where the six went (phase
2, 64 pulls): Survival Instincts 35, p50 +62 s, 2 from +120 s; Shield Wall 20, p50 +122; Last Stand 16, +138;
Divine Protection 26, +154; Icebound Fortitude 38, +114; Vampiric Blood 21, +136; phase 1 only 3 (SI 2, IBF 1).
Healer externals before +120 s: Pain Suppression 22 (19 on non-tanks), Guardian Spirit 25 (23), the holy paladins'
Lay on Hands 31 (25). The 38 first tank deaths inside a late hold fell 5, 9, 8, 6, 5 at 0-4 … 16-20 s into it, 5
past 20 s (a missed strike leaves one 40 s hold: uld22 `603_23`, the paladin +127.7 to +167.4).

**Classification:** plan change, answered yes (R54 Q1).

**Fix** (Thorim files only; new job `Jobs/ThorimLateHolds.{h,cpp}`):
- `ThorimTickLateHolds` (tick, 250 ms): a hold per change of his victim to another tank (`holdTank`, `holdSerial`),
  late with 8+ of 62279 on him at the take (`ULDUAR_THORIM_LATE_HOLD_STACKS`); `holdPair` while two tanks live;
  elects the external: first of Pain Suppression, Guardian Spirit, Hand of Sacrifice, Lay on Hands a bot healer can
  put on the holder (known, off cooldown, paid, range, sight), lowest guid, kept while it can (`thorim.external`).
- `thorim late hold cooldown action` (`ACTION_RAID + 4`): in the first 5 s the taker casts its first ready of Survival
  Instincts, Shield Wall, Last Stand, Divine Protection, Icebound Fortitude, Vampiric Blood, the next on a failed cast;
  latch `ThorimMine::lateHoldOpened` (`ThorimNoteLateHoldOpened`); `thorim.holdcd` notes the pick, `none`, `idle`.
- `thorim late hold external action` (`ACTION_RAID + 4`): the electee casts once 2 s+ into the hold and the holder's
  own cooldown has under 1 s left or the next strike (`ThorimNextStrikeAheadMs`, split out of the strike heal) is
  within the external's duration; at once under 40%; Lay on Hands only then (`ThorimNoteLateHoldExternal`).
- `thorim late hold cooldown hold` (Tank) and `thorim late hold external hold` (Heal) block the class nodes for the
  six and the four (`pain suppression`, `… on party`, `guardian spirit on party`, `hand of sacrifice on party`,
  `lay on hands`, `… on party`) while `holdPair`.
- A human holder gets the external; his turn call moves from 6 stacks to the first 5 s of a turn of his begun at
  8+ stacks (keyed on the victim, never `IsTank`: review fix) and names the same pick (`ThorimLateHoldOpenerFor`),
  `ULDUAR_THORIM_HUMAN_CALL_STACKS` gone.
- Reader `--lateholds` (per late hold: taker, health, stacks, opener, external or electee, death; totals; the six and
  four spent outside them) with tests, its totals in `--phase2`/`--summary`; boss doc § Late holds (new), § Known
  gaps, § What a trace answers; `docs/raids/README.md` § Calls to human tanks.
10 and 25, both modes: same timer and stack aura; a real player's buttons are never pressed, only called.

**Next window should show** (`--lateholds` per composition): late holds opened with a cooldown in most holds
whose taker had one (w86 11/98, 3/50, 2/95), `none` mostly a tank's second late hold; an external on most (15, 13,
17); nothing of the six or four outside the late holds while two tanks live; holders dead in their hold down (30,
36, 45) and first tank death later than A +187, B +162, C +173 s; non-tank deaths before it not up (Chain Lightning
43, Lightning Charge 20, Volley 18 in 56). R56's checks as its round says.

**Seen, not picked:** a missed Unbalancing Strike doubles a hold (uld22 above).

**Questions:** R57 Q1 (State § Open questions): my readings of R54 Q1 (externals held from phase 2's start, the
external after the holder's own cooldown, Lay on Hands only under 40%); recommended keep.

**Shared code touched:** none (Thorim job, state, tick, tanks, healing, classes and definition, the Thorim reader and
its test, the boss doc, one line of `docs/raids/README.md`).
