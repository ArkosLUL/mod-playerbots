# Thorim polish log (25-man hard mode)

Reader: `tools/botobs/bosses/thorim.py` (`--deaths`, `--phase2`, `--blizzard`, `--chains`, `--shelters`,
`--ringcone`, `--colossus`, `--chainwait`, `--ringwait`, `--chaintiming`, `--reaction`, `--frostnova`, `--spree`,
`--stalled`, `--drift`, `--swings`, `--strikes`, `--holderheals`, `--takes`, `--gauntlet`, `--pettaunts`; the
banner flags a starved server; `raidtest.py report` runs `--summary` on every counted pull). Rounds 1-49:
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
Chain Lightning. **Healer priorities:** class dispels outrank every non-emergency heal (Cleanse 51-52, Dispel Magic
40-41, critical heals 30-37, R44's strike heal 42).

**Gate.** From `e976e0bd8` Thorim's nodes and tick run only while he is `IN_PROGRESS`, but for the between-pulls rows
(nature resistance, aspect hold, fall rescue, follow-master reset); the per-bot stale reset runs at fight end.

**Rosters.** Tanks: A paladin + DK, B warrior + bear, C paladin + bear (the third tank sits out). Healers: A holy
paladin, disc, resto shaman, resto druid; B holy paladin, disc, resto shaman, holy priest; C disc, resto shaman, holy
priest, resto druid (four at 25, user; all in the camp). Every design has an enhancement shaman (Feral Spirit).

**Pace.** The banner flags a pull with over 10% of its time in snapshot gaps past 350 ms (w58-w76 none counted).

**What kills raids.** Hard mode at ilvl 226 is a race against the Lightning Charge ramp (his melee per second on a
tank grows (1 + 0.15 n)², n +1 every 15 s): a kill needs ~+180-210 s at 0.46-0.54 %/s (his health p50 ~43% at +120
s, ~27% at +150 in every build since w73), wipes run 0.33-0.48, and the tanks fall first: first tank death p50 w76 A
+167 (3 of 9 none), B +155, C +174 (w73 A ~+188, B ~+162, C +154/+179); over w73-w76's 78 hard pulls his melee made
51 of 69 first tank deaths, strikes 10, the cone 3, Blizzard 3, Chain Lightning 2. B's healers are at 2-29% mana by
+180 s. Then his melee kills the raid. Before the first tank death, w76's 27 hard pulls: Chain Lightning 20 (camp 12,
ring 8), Volley 9, Lightning Charge 6 (camp 6), Thorim melee 5, Blizzard 4, Frostbolt 2, Frost Nova 1, Dark Rune
Champion 1 (w73 job 1's 26: 75, Lightning Charge 29, Chain Lightning 23; job 6's 25: 55). Normal mode: 0-2 deaths.

**Compositions** (build `dae5037c9` with R48 and R49: w76 job 1, one pull per pool). Hard mode in 27 of 30, normal in
A uld19, B uld26, C uld3. Hard-mode kills A 5, B 1, C 5 (R47's build: job 1 8, 3, 4; job 6 6, 1, 3): 80% met by
none.

**Open failures, ranked** (w76):
1. The race: tank attrition under the stack ramp, the bear first in most B and C pulls.
2. Chain Lightning 20 before the first tank death: ring crossings 13 in 6 casts (walks under the lit orb from another
   group's jump, R50; a cone-held slot recomposed onto, uld20; opening chains under lust), camp 7 (one through an
   R48 exit beside slot 1, uld10 +161 s, 4 dead).
3. Lightning Charge: camp 6 before the first tank death (w73 26 and 10, R48); on the tanks orbs 4 and 5 hit one in 157
   of 275 casts (12-29k), 10 tank deaths over 78 pulls, 3 of them the first.
4. The opening's taunt DR: swaps, pickups and class taunts immune before the first tank death, built by the first
   swap at +13-19 s (R20 waits for the tank spot), pickups and a melee DPS pulling him off the holder (w76 uld6:
   5 times to +23 s, then held 8.6 yd off the tank spot to +46 s).
5. Pickups off a non-tank by a revived tank under 50% (no floor).
6. Late gauntlet: 3 of 30 normal (w73 9 of 60).
7. Volley, Blizzard, Frostbolt before the first tank death; Blizzard on the tanks (the user keeps the waiting tank
   there); priest wand shots on a held boss; shared code: self-res into hazards, a healthstone stopping a walk.

**Fixes in place** (round: fix — verdict):
- R1-R16: DPS hold until he is in combat; arena anchors (user); lever touch and wait; Giant walk on the Colossus
  doors; Colossus from his 29-30 yd stop, squad within 20 yd (user); Rune Giant hold; balcony walk;
  `RingBodyBridgesChain`; off-tank spot (user); corridor packs one at a time; ring anchor at the spots' midpoint,
  `RelatchRingAnchor`; lane waypoints near y −360; cannot-reach step; corridor flee and Revive Pet holds — held.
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
- R45: bot healers hold magic dispels in phase 2 (`thorim healer dispel hold`) — held; leaves walkers slowed (Q1).
- R46: a strike swap needs a taker at 50%+ or above the holder — held.
- R47: the camp chain wait tests the walk the bot takes, cone steps included — held.
- R48: with no row or step in reach, the nearest cone exit (`ThorimCampConeStepOrExit`, note `exit`) — held (camp
  cone deaths before the first tank death 26/10 → 6); one exit bridged a chain (uld10).
- R49: the camp chain wait covers orb 0 (`ULDUAR_THORIM_CHAIN_WAIT_ORBS`, user R47 Q1) — held (41 waits, none hit
  by the cone; orb 0 camp chain deaths 1, w73 1 + 4).
- R50: a ring walk under the lit orb from another group's jump waits if it adds a group (`RingJumpGroups`) —
  pending.

**Tried and rejected:**
- Balcony runner (user); the waiting tank stepping out of Blizzard (user, R18; R19 found no point out of hop range).
- A whole-ring rotation off the cone (two turns per orb cycle); the solver trading bearings for Blizzard (R17, swung
  slots onto each other); a bearing threshold for the ring re-latch (R13); the tank anchor east (breaks 11 of 18
  camp points); a 10-20 yd bunny lookahead (R22).
- A body-clearance first pass for the camp cone step (R23 saved 4 of 16 dying cone walkers against 6; R47: a point
  in reach for 12 of 46 slot 5 orb 0 steps).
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
- 2026-11-25, orb 0 added 2026-11-29 (R47 Q1): camp walks for orbs 0-2 past another slot's body wait for the chain
  (R26, R49), only if the row or cone step is still in reach after it; ring walks and steps under the lit orb ending
  in another group's jump wait for the cast (R29; R33 moves the cap to the predicted cast; R50 from another group's
  jump too when the walk adds a group).
- 2026-11-26 (answered twice): keep 4 healers, no fifth; don't ask again unless something new changes the picture.
- 2026-11-27: the ring's side slots at anchor ±105°; camp and healers within 16 yd of Sif's landing walk to 16+ yd
  before her Frost Nova, ring melee and tanks stay.
- 2026-11-28: the waiting tank holds only its auto-attack on Thorim until its taunt lands (R39-R40).
- 2026-11-28: polished at 8 of 10 hard-mode kills per composition on one build, whatever the deaths
  (`thorim.py --summary` decides hard mode).
- 2026-11-29: healers put the holder first for ~3 s before each strike from the +88 s one on (R44).
- 2026-11-29 (R45 Q1): keep the bear on Thorim; swap B's and C's Thorim tank to the third tank (B prot paladin, C
  blood DK) only if the bear still dies first by ~+120 s. Not met on w69-w76 (B +155-164, C +154-179): the bear stays.

- 2026-11-29 (R48 Q1, yes): bot healers who remove Magic (holy and disc priests, holy paladins) dispel Sif's
  slow off a camp bot standing in a lit cone during the 5 s warning, one dispel per walker per orb, after R44's
  strike heal.

**Open questions:** None.

## Round 50 (window 76 job 1: build dae5037c9 with R48 and R49; window 73 jobs 1 and 6: build 253ef11e8 with R47)

**Data:** `window76-thorim-25n-job1.md` (session scratchpad `window76/window76/`) and `window73-thorim-25n-job1.md`,
`-job6.md` (`window73/window73/`); their 90 traces (78 hard), read through the reader's `ShelterWalks`, `ChainWaits`,
`--chains`, `--phase2`, `--takes`; scratch in the session scratchpad `thorim_r50/` (per pull: deaths before the first
tank death by group, shelter kinds, orb lines, race marks; chain bridges through exits; the cone on the tanks; the
ring replay). No second job on `dae5037c9` was on disk.

**Stop rules:** hard-mode kills A 5, B 1, C 5 of 10, none at 80%. Stuck: R47 picked the camp chain, R48 the camp
cone, R49 the user's orb 0; this round the ring chain; not stuck.

**Did R48 or R49 cause A's and B's drop and the deaths' rise? Neither.** Before the first tank death the raid lost
less: 48 deaths in 27 hard pulls (w73 75 in 26, 55 in 25), camp Lightning Charge 6 (26, 10), camp Chain Lightning 12
(7, 12). The race did not move: his health at +120 / +150 s p50 A 43 / 25%, B 45 / 30, C 44 / 27 (w73 41-45 /
25-30), the tanks' healed against taken 0.96-0.97 (0.95-0.97). The kills sit inside R47's own spread: its job 6 gave
A 6 of 9, B 1 of 9, C 3 of 7. The median rose with the wipes (16, w73 job 1 11), every one after the first tank
death. A's first tank death p50 +167 (+189, +187): uld1 a strike at +108, uld22 the cone on the DK at +136, the rest
melee.

**R48 verdict: held.** 113 exits (81 before the first tank death: 7 hit, 2 dead); camp row walks hit 3 of 443 (w73
33 of 603, 27 of 633). Once an exit bridged a chain: uld10 `603_12` +160.9 s orb 1, Uldeaj's exit to (2128.67,
−266.74) ended 5.4 yd from slot 1's three bodies; slot 1 ×3 → 8.3 yd → Uldeaj → slots 3-4, 4 dead (2 healers), the
DK dead 4 s later. **R49 verdict: held.** 38 orb 0 lits before the first tank death, 41 waits (34 guarding a cone
step), none hit by the cone; orb 0 camp chain deaths 1 (w73 1 + 4).

**Per pull** (hard; kill or wipe, deaths, first tank death): A uld1 wipe 33 (+108), uld4 kill 0, uld7 kill 3, uld10
wipe 32 (+167), uld13 kill 2 (+165), uld16 kill 2 (+192), uld22 wipe 32 (+136), uld25 wipe 32 (+160), uld28 kill 1;
B uld2 wipe 30 (+119), uld5 wipe 31 (+136), uld8 wipe 31 (+164), uld11 wipe 31 (+155), uld14 wipe 30 (+160), uld17
kill 20 (+188), uld20 wipe 31 (+72), uld23 wipe 29 (+12), uld29 wipe 29 (+186); C uld6 wipe 32 (+167), uld9 wipe 32
(+141), uld12 kill 3, uld15 wipe 31 (+173), uld18 kill 6 (+175), uld21 kill 12 (+181), uld24 kill 7 (+183), uld27
wipe 32 (+117), uld30 kill 6 (+174); normal uld19, uld26, uld3. Deaths (all 30): Thorim melee 384, Lightning Charge
56, Chain Lightning 43, Strike 27, Blizzard 16, Volley 13, Frostbolt 10.

**Failure picked: Chain Lightning before the first tank death (20, the top mechanic there), ring walks under the lit
orb from another group's jump.** 13 of the 20 crossed ring slots, and two ended B pulls through the tanks. uld23
`603_24` +11.2 s lit: slot 0 re-solved 256 → 309; its bots, in tank Uldrab's jump after his `reach melee`, walked to
(2120.54, −261.32), 3.3 yd from slot 1's bodies; slot 1 ×3 → 4.8 yd → slot 0 ×3 → 5.4 yd → tanks, Uldraa dead.
uld20 `603_20` +71.3 s: slot 1 cone-held (`thorim.ringconehold hold`, solved 213, standing at its old 327), slot 2
re-solved to 319 walked onto it from the tanks' jump; slot 1 ×3 → slot 2 ×3 → both tanks dead. Cause:
`ThorimRingChainWait` (`ThorimRing.cpp:690-692` before the fix) let any bot already in another group's jump walk
(R29's clear-spot rule), even into a group it did not bridge. Over the 78 hard pulls: 97 such walks under a lit orb
into a new group's jump (86 not waited); chains hit those walkers 14 times, 33 dead from their hop on (13 before the
first tank death).

**Classification:** bug against the user's 2026-11-25 answer (walks ending in another group's jump wait); the
exemption was R29's own.

**Fix** (Thorim files only): `RingJumpGroups` returns the groups (each slot, the tanks, everyone else) whose floor
bodies, and for the destination other slots' points, lie within the jump; the wait holds unless every group at the
destination is already at the spot. Replay (player-only hop model: nearest unhit floor player within 8 yd, 8.9 both
lusted, 8 targets, 401 of 514 chains before the first tank death reproduced; a new waiter stands where it set off):
84 new waits over 78 pulls; before the first tank death, in the 25 chains they touch, hits at hop 4+ 27 → 14,
crossings 11 → 6, tanks at hop 4+ 4 → 2, 4 shrink (uld23's tank, w73 job 6 uld2 +85.9 s's 3 dead), none grow;
after it hop 4+ 24 → 25, 1 grows. uld20 stays: slot 2's Uldoag already stood in slot 1's jump after `reach melee`.
10 and 25, both modes; a player counts as a body and a slot member like a bot. Boss doc § "A ring move under the lit
orb waits for the chain".

**Next window should show** (hard pulls, before the first tank death): `--ringwait` waits up ~1 a pull, p50 under
1 s, few waiters hit by the cone; `--chains` ring-crossing chain deaths under w76's 13 in 27 pulls and no tank killed
through a slot-to-slot chain; R48's camp cone deaths near 6.

**Seen, not picked:** a cone-held ring slot recomposed onto (7 lits in 78 pulls, 2 chains, 9 dead; uld20); the cone
on the tanks (open failure 3; moving a tank is a plan change; uld22 w76 and w73 job 6's uld13 and uld26 lost their
first tank to it at +136 s); R48's exit bridge (uld10, once); Volley 9 before the first tank death.

**Questions:** none new; R48 Q1 is still with the user.

**Shared code touched:** none (Thorim ring job and the boss doc).
