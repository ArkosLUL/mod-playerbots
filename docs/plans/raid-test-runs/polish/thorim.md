# Thorim polish log (25-man hard mode)

Reader: `tools/botobs/bosses/thorim.py` (`--deaths`, `--phase2`, `--blizzard`, `--chains`, `--shelters`,
`--slowdispel`, `--ringcone`, `--colossus`, `--runicsmash`, `--chainwait`, `--ringwait`, `--chaintiming`,
`--reaction`, `--frostnova`, `--spree`, `--stalled`, `--drift`, `--swings`, `--strikes`, `--holderheals`, `--takes`,
`--gauntlet`, `--giantsight`, `--evade`, `--pettaunts`; the banner flags a starved server; `raidtest.py report` runs
`--summary` on every counted pull). Rounds 1-55: `history/thorim.md`.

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
cooldown was up at 2 of the 73 (R54 Q1). First tank death p50 (w86, hard) A +187, B +162, C +173 s. Wipes end with
him at A 0-23%, B 2-55%, C 4-22% (w86). B's healers are at 1-18% mana by +180 s (A 5-36%, C 2-32%). Normal mode:
0-3 deaths. **The late
gauntlet** (w86, 9 of 64 normal): corridor Runic Smash deaths in 4, the Giant's cannot-reach on the bear 2, the Giant
left on a healer up the ramp 1, a slow Colossus with no death 2 (C's squad deals ~85% of A's on him).

**Compositions** (build `02dde2f88` with R55: w86 jobs 1 and 2, 64 pulls). Hard-mode kills A 17 of 21 (job 1 8 of 10,
the done rule met), B 3 of 22 (14 wipes, 5 normal), C 11 of 21 (6 wipes, 4 normal); w84 8/2/1; A 6-10, B 0-3,
C 1-6 a 10-pull job for ten builds.

**Open failures, ranked** (w86):
1. The race: tank spikes under the stack ramp, no long cooldown up (R54 Q1); B 14 wipes in 22, C 6 in 21.
2. The late gauntlet: 9 of 64 (B 5, C 4; causes above).
3. Chain Lightning before the first tank death: 43 in 47 hard pulls (w84 17 in 26).
4. Lightning Charge 20, Volley 18 before the first tank death (w86, 47 hard pulls).
5. Corridor Runic Smash: ~9 players hit a pull, 153 of 554 with no dodge (between the lanes); Frost Nova 8 deaths.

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
- R43-R46: Frost Nova walk back waits for the chain; holder first 3 s before each strike from +85 s (user); healers
  hold magic dispels in phase 2 (R51 exempts slowed walkers); a strike swap needs a taker at 50%+ or above the
  holder — held.
- R47-R49: camp chain wait on the real walk, cone exits, orb 0 (user) — held.
- R50: a ring walk under the lit orb from another group's jump waits if it adds a group (`RingJumpGroups`) — partly
  held (slot-chain tank kills 3 → 0, ring-crossing deaths unchanged).
- R51-R53: the slow dispel in the lit cone (user R48 Q1); gauntlet damage dealers keep sight of the held Rune Giant
  (idle 14.5 → 0-8 bot-s a pull); a camp Frost Nova step under 2.5 yd walks — held.
- R54: the camp's Blizzard escape keeps 16 yd off a pending Frost Nova — held (Frost Nova deaths 10 → 3).
- R55: a pet a phase 1 mob's cannot-reach flag holds is recalled (`ThorimUnreachablePets`) — held (no gauntlet mob
  on a pet in 64 pulls, w84 2 for 49 s).
- R56: the Runic Smash dodge breaks casts, re-issues stalled or refused walks, holds charges; the gauntlet leader
  steps for the Giant's cannot-reach flag — pending.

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
- Not asked (R54): the third tank for the bear, since the user's +120 s condition is unmet (first tank death p50 B
  +162, C +173 s in w86) and C's third tank is a DK, first to die in 20 of 22 A pulls.
- Not built (R56): a dodge to the nearest safe-lane waypoint for bots between the lanes: no death in w86, and it
  pulls mid-corridor melee off their pack each cast.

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
  dies first by ~+120 s. Not met through w86.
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
  Suppression lands on a tank only at 10% or less (shared). B's wipes at 2-55% need ~10-40 s more tank life; my
  unmeasured estimate for the pair 15-30 s. Recommended: yes.

## Round 56 (window 86 jobs 1 and 2: build 02dde2f88 with R55)

**Data:** `window86-thorim-25n-job1.md` and `-job2.md` (session scratchpad `window86/window86/`): all 64 traces
through `--summary`, `--gauntlet`, `--evade` and the new `--runicsmash`, w82 and w84 (133) through `--runicsmash`.
Scratch in the session scratchpad `thorim_r56/` (victim tracks, Giant and tank positions, no-dodge lane classes).

**Stop rules:** hard-mode kills (`thorim.py` latch) A 8, B 2, C 6 in job 1, A 17 of 21, B 3 of 22, C 11 of 21 over
both: A meets the done rule, B and C do not; not polished. Not stuck: the late gauntlet is picked for the second
round (R55 the pet evade), the race (R53-R54) waits on Q1.

**Deaths** (64 pulls): Thorim melee 617, Chain Lightning 105, Lightning Charge 101, Strike 46, Volley 38, Blizzard 26,
Frostbolt 21, Runic Smash 9, Frost Nova 8; before the first tank death (the 47 hard pulls of job 1 and job 2's
first pull per pool, 56): Chain Lightning 43, Lightning Charge 20, Volley 18, Blizzard 6, his melee on non-tanks 6.
First tank death p50 A +187, B +162, C +173 s (w84 +178, +166, +145).

**R55 verdict** (`--evade`, C's Touch to phase 2): no gauntlet mob at full on a pet in 64 pulls (w84 2, 49 s; the one
pet stretch was an arena Evoker, 3.8 s); C made hard mode in 17 of 21 (w84 6 of 10), none of its 4 misses with an
evade; lever to the Colossus p50 (56 pulls) A 63.5, B 65.2, C 68.0 s (w84 hard 63.8, 63.1, 66.6). Held.

**The late gauntlet, B and C** (`--gauntlet`; Touch to phase 2, then the slow segment against p50 Colossus kill
21-26 s, Giant 26-28 s):
- B uld2 170.1 s: Colossus 37.6 s, Giant 32.7; Uldyas (Hurricane, then stunned) and Uldyax (Charge into the lane)
  dead to the smash at 1:16, a healer to the Colossus Smash at 2:11. B uld8 156.4: Colossus 32.8; Uldcax charged an
  Acolyte in the left lane 3.5 s before it fired. C uld6 167.0: the mage dead to it twice (a Blizzard channel, then a
  Fireball and a refused re-target); job 2's uld6 152.6: the same mage on Blizzard again.
- B uld11 (job 2) 195.6: the Giant's cannot-reach flag on the bear at the hold, 5.2 yd off, 23 s (3:08.9-3:31.9,
  after a Stomp at 3:07.2), he went 20.5 → 100%, 71.8 s on him. B uld20 151.8: the same 6.7 s, 0.3 s late.
- B uld17 188.1: the Giant stayed up the ramp (2160, −437, 438) on a healer then melee while the bear fought an Honor
  Guard at the hold, went to caster form and healed; five ranged 44 yd off and 20 yd below him without a target
  55 s (`--giantsight`), Giant 62.4 s. Not picked.
- C uld9 156.0, uld30 160.1: no death, Colossus 28.5 / 31.2 s, Giant 34.3 / 31.0. Not picked.

**Failure picked: the corridor Runic Smash dodge leaks** (`--runicsmash`, new; 4 of the 9 late pulls lost a damage
dealer to it, 7 pulls had a smash death and 4 of them went normal, against 5 of 57 without). Per window (w82 / w84 /
w86, 70 / 63 / 64 pulls): players hit 624 / 566 / 554, dead 4 / 6 / 8. First hold of the w86 victims: re-target
refused 182, no dodge 153, charge or leap 76, still walking 60, cast 31, repeat refused 28, stunned 16; deaths:
casts 4, charges 3, a refused re-target 1 (w82-86: casts 8, charges 6 of 18). Root causes (all against the doc's
"bots keep off the centre line the whole approach"):
- **Re-target refused:** uld2 0:39.1, the latch flipped while the squad walked in to the right lane's first
  waypoint; the left-lane dodge came back `wait ... hms 3555` (`IsWaitingForLastMove`, `MovementActions.cpp:1059`,
  the dodge's own earlier combat booking) and 8 bots walked on into the blast at 0:43.8.
- **Casts:** a channel blocks the issued walk (`Unit::IsMovementPreventedByCasting`, `Unit.cpp:4132`;
  `PointMovementGenerator` waits): uld2 Uldyas channelled Hurricane (snapshot cast 48467) through 2.3 s of his
  4.5 s, then a Whirling Trip stun, uld6 Uldwaq Blizzard; a preparing cast stops the bot's AI
  (`PlayerbotAI.cpp:340`), uld6's Fireball.
- **Charges:** uld8 Uldcax's Charge at 1:04.0 put him back by the left-lane Acolyte 1.3 s after his dodge; the
  repeat came back `blocked` during it, then `dup` (`IsDuplicateMove`, 5 s) until the hit at 1:07.5; uld23
  Uldrau's Disengage, uld8 Uldcau's too.
- **No dodge:** uld6 0:51.9, six melee and the bear at x 2225-2227 between the lanes: no lane index for bot or
  leader, so `ThorimResolveGauntletIndex` gives none and the trigger stays off. Not built (State § Tried).

Second, independent and small: **the Giant's cannot-reach flag on the gauntlet leader** (above; R42's step exists
for Thorim only, phase 2).

**Classification:** bugs (the strategy means the corridor squad to dodge every smash and the leader to hold the
Giant hitting him).

**Fix** (Thorim files only): `ThorimRunicSmashAction` breaks the bot's channel, then `ThorimReleaseStalledWalk` and
`ThorimReleaseRetargetedWalk` (the camp release's booking test, split out) before its walk; while the latch is armed
`thorim runic smash charge hold` blocks Charge, Blink, Disengage and Intercept's other actions for a corridor squad
bot past the portcullis below the floor (`ThorimRunicSmashArmed`); while its dodge is due `thorim runic smash cast
hold` zeroes cast-time and channelled spells and `ThorimTickRunicSmashCastBreaks` interrupts its cast with over
0.5 s left, at most every 3 s (`thorim.smashbreak`). The Giant: the leader's tick tracks his flag
(`thorim.giantunreach`); `ThorimUnreachableBy` returns him in phase 1 to the leader he is on once it has stood 1 s,
whoever it names, the step stays in the ramp box, `thorim giant hold` passes it. Reader `--runicsmash` and
`--evade`'s step count, with tests; boss doc § Runic Colossus, § Pets, the hold paragraph, § What a trace answers.
10 and 25, both modes; a real player's casts and moves are never touched.

**Next window should show** (`--runicsmash`): re-target refused, charge or leap, casting and repeat refused near zero
(w86 182, 76, 31, 28); smash deaths under w86's 8 in 64; `thorim.smashbreak` notes only in the approach; `--evade`:
no Giant stretch on the leader past ~3 s, `thorim unreachable step action` moves where one began; normal-mode pulls
fewer than 9 in 64; the corridor clock not worse (lever to Colossus p50 63-68 s).

**Seen, not picked:** the Giant left on a healer up the ramp (B uld17); C's slower Colossus; an arena Warbringer
85.5 s at full on the arena tank (C uld9 job 2); B's first tank death by +123 s in 5 of 13 hard pulls (p50 +162,
R45 Q1's condition unmet).

**Questions:** R54 Q1 stands (State § Open questions).

**Shared code touched:** none (Thorim jobs, actions, multipliers, definition and state, the Thorim reader and its
test, the boss doc).
