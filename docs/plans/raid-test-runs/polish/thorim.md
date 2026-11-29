# Thorim polish log (25-man hard mode)

Reader: `tools/botobs/bosses/thorim.py` (`--deaths`, `--phase2`, `--blizzard`, `--chains`, `--shelters`,
`--slowdispel`, `--ringcone`, `--colossus`, `--chainwait`, `--ringwait`, `--chaintiming`, `--reaction`, `--frostnova`,
`--spree`, `--stalled`, `--drift`, `--swings`, `--strikes`, `--holderheals`, `--takes`, `--gauntlet`, `--giantsight`,
`--evade`, `--pettaunts`; the banner flags a starved server; `raidtest.py report` runs `--summary` on every counted
pull). Rounds 1-54: `history/thorim.md`.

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
hit and taunt until a chase move dispatches or he casts Chain Lightning; phase 1 mobs too: the Giant on his tank after
a Stomp (w76, w78 uld8: 32-39 s), corridor guards on a pet standing in their reach (w84 uld9, uld12: 21-28 s, both
normal mode). **Healer priorities:** Cleanse 51-52, the strike heal 42, Dispel Magic 40-41 and the slow dispel 41,
critical heals 30-37.

**Gate.** From `e976e0bd8` Thorim's nodes and tick run only while he is `IN_PROGRESS`, but for the between-pulls rows.

**Rosters.** Tanks: A paladin + DK, B warrior + bear, C paladin + bear. Healers: A holy paladin, disc, resto shaman,
resto druid; B holy paladin, disc, resto shaman, holy priest; C disc, resto shaman, holy priest, resto druid (four, all
in the camp; Magic dispellers A 2, B 3, C 2). Every design has an enhancement shaman, and a demo warlock (Felguard) in
the gauntlet squad.

**Pace.** Snapshot gaps 250 ms since w79b; at 265 ms (w78) every corridor fight ran ~5-10% longer and 11 pulls went
normal.

**What kills raids.** Hard mode at ilvl 226 is a race against the Lightning Charge ramp (his melee per second grows
(1 + 0.15 n)²): a kill needs ~+185-215 s at 0.46-0.54 %/s, and the tanks fall first to 3 s spikes, not a drain (w80-82,
73 first tank deaths: p50 59-63k in the last 3 s against 46-47k health, his melee 72-77%, the strike 9-12%; intake
and healing level to then), the bear first in 41 of 51 B and C pulls, the DK in 20 of 22 A, then his melee on the
raid 30-50 s later. A long survival cooldown was up at 2 of the 73 (R54 Q1). First tank death p50 (w84) A +178, B
+166, C +145 s. Raid damage over +0-120 s: A and B ~133k/s, C ~127k. Wipes end with him at A 0.6-26%, B 2-20%, C 0-16%
(w84). Damage dealers' phase 2 losses (w79b + w80): the ring's Blizzard steps out of reach p50 277 bot-s a pull,
deaths before the first tank death 1.9 a pull, the gauntlet squad's arrival (first damage ranged +18 s, melee
+11 s), shelter walks ~18 bot-s. B's healers are at 1-18% mana by +180 s (A 5-36%, C 2-32%). Normal mode: 0-3
deaths. Hard mode lost in 15 of 160 pulls (w80-84: C 12, B 3, A 0), mostly 1-8 s late; C's gauntlet squad deals ~85%
of A's on the Colossus.

**Compositions** (build `75012ce89` with R54: w84 job 2, one pull per pool). Hard mode in 26 of 30 (normal C uld9,
uld12, uld24, uld27). Hard-mode kills A 8 (the done rule met on this build), B 2, C 1 (w82 6, 0, 2; w81 8, 2, 4);
A 6-10, B 0-3, C 1-5 for nine builds.

**Open failures, ranked** (w82-84):
1. The race: tank spikes under the stack ramp, no long cooldown up (R54 Q1); B 2 of 10, C 1 of 6 hard pulls killed.
2. The late gauntlet: C 4 of 10 normal (w84): two the corridor evade on a Felguard (R55), two a slower corridor and
   Honor Guards outliving the Giant's engage by ~17 s (hard p50 10-12).
3. Chain Lightning before the first tank death: 17 in 26 hard pulls (w82 21 in 28).
4. Lightning Charge 7, Volley 7 before the first tank death (w84).
5. Frost Nova 3 deaths (w82 10); shared code: self-res into hazards, a healthstone stopping a walk, Hand of Sacrifice
   killing its paladin (3).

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
- R51: the slow dispel in the lit cone (user R48 Q1) — held.
- R52: gauntlet damage dealers keep sight of the held Rune Giant — held (idle 14.5 → 0-8 bot-s a pull).
- R53: a camp Frost Nova step under 2.5 yd walks (`ThorimFrostNovaStepShort`) — held.
- R54: the camp's Blizzard escape keeps 16 yd off a pending Frost Nova (`ThorimCampBlizzardEscape`) — held (Frost
  Nova deaths 10 → 3).
- R55: a pet a phase 1 mob's cannot-reach flag holds is recalled (`ThorimUnreachablePets`) — pending.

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
  +166, C +145 s in w84) and C's third tank is a DK, first to die in 20 of 22 A pulls.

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
  dies first by ~+120 s. Not met through w84.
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

## Round 55 (window 84 job 2: build 75012ce89 with R54)

**Data:** `window84-thorim-25n-job2.md` (session scratchpad `window84/window84/`): all 30 traces through `--summary`,
`--frostnova`, `--gauntlet`, `--giantsight` and the new `--evade`; w80-82 (130 pulls) through `--evade` and the
gauntlet clock. Scratch in the session scratchpad `thorim_r55/`: corridor packs per pull, squad damage per segment,
the Giant's adds, mob and pet timelines.

**Stop rules:** hard-mode kills (`thorim.py` latch) A 8, B 2, C 1, plus four normal C kills: A meets the done rule on
this build, B and C do not; not polished. Not stuck: R53 and R54 picked the race, a plan change waiting on Q1; this
round picks the late gauntlet.

**Per pull** (hard unless noted; outcome, deaths, first tank death, a wipe's end health): A uld1 kill 4 (+157), uld4
kill 6 (+189), uld7 kill 14 (+196), uld10 kill 7 (+195), uld13 wipe 32 (+120, 26.1%), uld16 kill 1 (none), uld19
kill 2 (none), uld22 wipe 32 (+178, 0.6%), uld25 kill 7 (+168), uld28 kill 3 (none). B uld2 wipe 29 (+166, 10.0%),
uld5 wipe 31 (+137, 11.2%), uld8 wipe 29 (+121, 10.5%), uld11 wipe 30 (+181, 2.1%), uld14 wipe 31 (+161, 8.9%),
uld17 wipe 29 (+172, 5.1%), uld20 wipe 30 (+153, 20.3%), uld23 kill 5 (+188), uld26 wipe 31 (+187, 4.7%), uld29 kill
7 (+180). C uld3 wipe 32 (+172, 0.7%), uld6 wipe 32 (+135, 15.6%), uld9 normal kill 0, uld12 normal kill 0, uld15
wipe 31 (+188, 2.4%), uld18 wipe 33 (+154, 2.6%), uld21 wipe 31 (+125, under 0.1%), uld24 normal kill 1, uld27 normal
kill 3, uld30 kill 5 (+134). Deaths: Thorim melee 347, Chain Lightning 59, Lightning Charge 37, Strike 29, Volley 18,
Frostbolt 15, Blizzard 10, Frost Nova 3, Hand of Sacrifice 3; phase 1 Smash 2, Whirlwind 2, Runic Smash 1. Before the
first tank death (26 hard pulls): Chain Lightning 17, Volley 7, Lightning Charge 7, his melee on non-tanks 6,
Blizzard 2, Frost Nova 2, Champion Whirlwind 2, Strike 1, Frostbolt 1 (a pull: A 1.6, B 1.9, C 1.7; w82 2.6, 0.7,
3.0).

**R54 verdict** (`--frostnova`, before the first tank death, w82 → w84 over 28 → 26 hard pulls): camp roots after a
Blizzard step inside 16 yd of Sif 18 → 5 (A 0, B 5 in uld20 and uld23, C 0); camp roots 41 → 27 (1.5 → 1.0 a pull);
steppers still 2.5 s on 4 → 2; Frost Nova deaths 10 → 3, Blizzard deaths 10 → 10. Held.

**Why C went normal** (`--gauntlet`): Touch of Dominion to phase 2 176.5 / 169.2 / 152.5 / 164.4 s in uld9 / uld12 /
uld27 / uld24, against 123.7-149.4 in the 26 hard pulls; lever to the Colossus' engage 88.0 / 89.2 / 72.8 / 78.0 s
(hard p50 A 63.8, B 63.1, C 66.6), the Giant engaged to dead 37.0 / 21.1 / 37.3 / 36.2 s (hard p50 28).
- uld9 and uld12: an Iron Ring Guard back at full health on the demo warlock's Felguard (`--evade`) for 20.8 s
  (0:47.2-1:08.0, `603_37`) and 28.2 s (1:19.8-1:48.0, `603_38`), 2.5 yd off it, 11 and 10 bots within 40 yd
  targetless. In uld9 from 0:54 to 1:08 the bear spammed Maul and Growl, the warlock recast Immolate and Corruption
  every 1.1-1.3 s, and the guard stayed at 100% on the Felguard, which stood still losing health: the cannot-reach
  evade (`TargetedMovementGenerator.cpp:177`, `:335` set the flag on a failed path; `Creature::IsEvadingAttacks`;
  only a dispatched chase move clears it, which a victim standing in reach never gives). Without it uld12 lands
  ~141 s, uld9 ~156 s. No gauntlet mob held a pet 2 s in w80-82's 130 pulls; the last was R18's uld3 (21 s).
- uld27 (1 s late) and uld24 (13 s): no evade; pack 2 dead at +59 / +64 s (hard p50 54), and the Honor Guards
  outlived the Giant's engage by 16.6 / 17.4 s (hard A p50 10, B 12). C's squad (bear, resto druid, holy priest,
  cat, ret, rogue, two warriors, hunter, two warlocks, mage) deals 42.8k/s on the Colossus against A 50.2, B 46.0.

**Failure picked: the late gauntlet** (rank 2; the race, rank 1, waits on Q1). It cost C four of ten pulls, which no
phase 2 change gets back; the evade on a pet hit two of the four, but alone
lost only uld12 (uld9 ~156 s without it).

**Classification:** bug (the corridor squad is meant to clear the packs, and Thorim's own cannot-reach flag already
has an answer, R15 and R42).

**Fix** (Thorim files only): during the split, a bot whose pet a creature in combat is on with any cannot-reach flag
for `ULDUAR_THORIM_UNREACH_GRACE_MS` (1 s) recalls it (`ThorimUnreachablePets`, `ThorimRecallUnreachablePet` in
`ThorimPets.cpp`, on the pet leash row at the 2 s recall interval; `thorim.petunreach` notes the mob). The walk home
leaves the stop distance, so the chase dispatches and the flag clears. Reader `--evade` (any phase 1 mob back at
full health on a victim 2 s or more after damage) with tests; boss doc § Pets, § What a trace answers. 10 and 25,
both modes; only bots' own pets, so a real player's pet is never moved.

**Next window should show** (`--evade`): no gauntlet mob at full on a pet for long (w84 2, 49 s); `thorim.petunreach`
recalls only where a flag stood; Touch to phase 2 under 150 s for C in more pulls (w84 6 of 10); the corridor clock
(lever to the Colossus p50 63-67 s) and pet deaths not worse.

**Seen, not picked:** the Giant's Honor Guards outliving his engage (hard 0.6-20 s, normal C 17-28 s) and C's weaker
squad damage; a phase 1 flag on a bot (w82 an Honor Guard 13.8 s on a melee, the Giant 10.2 s, both hard kills);
Hand of Sacrifice killing its paladin (shared); B's healer mana at +180 s 1-18%.

**Questions:** R54 Q1 stands (State § Open questions).

**Shared code touched:** none (Thorim pets job and state, the pet leash trigger and action, the Thorim reader and its
test, the boss doc).
