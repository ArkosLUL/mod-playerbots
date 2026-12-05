# Thorim polish log (25-man hard mode)

Reader: `tools/botobs/bosses/thorim.py` (`--help` lists its sections; the banner flags a starved server;
`raidtest.py report` runs `--summary` on every counted pull). Rounds 1-68: `history/thorim.md`.

## State

**Fight model.** The start pack dies first; Sif casts Touch of Dominion 62507 20 s after its last death, and phase 2
must start within ~151.5 s of it or she casts 62565 (normal mode: Thorim −30% health, no Sif). Phase 2 starts on a
player's hit on him from above z 430, once the Rune Giant is dead. The arena squad holds the adds; the bot gauntlet
squad (12, two healers) opens the gate (the lever bot's 10 s Opening 68398 from the pack's last death), clears two
trash packs under the Runic Smash lanes, kills the Runic Colossus (Smash 62339, 37k in a 10 yd frontal cone), the ramp's
guards and the Rune Giant (a guard summoned 20 s after the last guard's engage, then every 10 s until he is pulled;
adds near him at his engage get Runic Fortification), walks the balcony and hits him from `BALCONY_5`; Touch → phase 2
p50 135.5 s before R64's cast (w106), 144-149 s since (w107-w111); the Colossus dies in 16-19 s before Runic Barrier,
28-32 s if it lands +9-11 s in (core RNG); phase 1 + 5 min wipes the raid. Phase 2 (Thorim 27.19 M): tanks hold him on
the tank spot (2110.75, −252.65), the waiting tank 3.5 yd west on the off-tank spot, a swap on every landed Unbalancing
Strike (instant, a 15 s debuff; +6.3 s, then every 20 s ±0.6 s; lands 20% at +6, ~50% by +106, 70% from +166 s); a dead
tank loses its debuff (R46). Melee on a 3-slot ring (r 8.8, slots at anchor +105/+180/+255°) composed off a lit cone
≥60° apart (R38); ranged on 6 camp spots ≥11.6 yd apart, leaving the Lightning Charge cone (lit orb 4.5-5.3 s ahead;
±37.5°) by shelter rows, a cone step, or the nearest exit (R48). Chain Lightning from +13 s every 15 s, p50 1.0-1.4 s
after the lit, 8 targets at ×1.5 a hop (the 5th+ 30-100k), hop 8 yd, **players only**. Hard mode adds Sif, all Magic:
Volley (−50%, 4 s, every 13 s), Frostbolt (−65%, 4 s), Blizzard (−65%; on the tank spot +107-127, +147-167, +187+ s)
and Frost Nova (she lands at ~+8.5, 34.5, 60.5, 86, 112 … s, roots within 15 yd for 6 s 4.8-5.2 s later). **His
swing:** 1.5 s, each Lightning Charge stack (every 15 s from ~+16 s) +15% melee haste and damage, strikes included; only
a parried white swing hastens him further. **Taunt DR** (0x80000): 3 s, 65%, 42%, 27%, the fifth immune until 15 s after
the last aura fades; Twin Howl counts (R41). **Cannot-reach:** a failed chase path flags his chase target and he evades
every hit and taunt until a chase move dispatches or he casts Chain Lightning; phase 1 mobs too (R55-R56). **Healer
priorities:** Cleanse 51-52, the strike heal 42, Dispel Magic 40-41, the slow dispel 41, critical heals 30-37.

**Rosters.** Tanks: A paladin + DK, B warrior + bear, C paladin + bear. Healers: A holy paladin, disc, resto
shaman, resto druid; B holy paladin, disc, resto shaman, holy priest; C disc, resto shaman, holy priest, resto druid
(all in the camp; Magic dispellers A 2, B 3, C 2). Each has an enhancement shaman and a demo warlock (Felguard).

**What kills raids.** Hard mode at ilvl 226 races the Lightning Charge ramp (his melee a second grows (1 + 0.15 n)²): a
kill needs ~+185-215 s at 0.46-0.54 %/s; tanks fall first to 3 s spikes (p50 59-63k on 44-50k health), the raid
30-50 s later. 4-7 tank cooldowns and externals cover the five holds from +106 to +186 s; spent earlier (R60) they
moved the deaths later. The bear takes most (14.2k/s at +146 s, paladin 9.1). Since R62 a tank dies in the hold's tail
(w97 p50 17.1 s in), every cover spent, to the strike (34-47k on 50-59k). After the last tank 20-24 bots stand at 4-7%
(A, C, half of B), live 17-29 s, taking only 3.5-4.5% (he walks between them).
**B against A**: same damage, no paladin to hold half, no resto druid, healers dry by +160 s.

**Compositions.** w112 (R68's hold): clean A 9, B 4, C 8, at hard mode A 5, B 1, C 2; hard mode 17 (A 6, B 7, C 4),
normal 13 (kills, 0-3 deaths); hard wipes A 1 of 6, B 5 of 7, C 2 of 4; deaths a pull Thorim melee 6.3, Chain
Lightning 1.0, Lightning Charge 0.8. w111 (R67, the walk): clean A 7, B 7, C 6, at hard mode 6/6/5; hard mode 27; hard
wipes A 2, B 2, C 3 of 9 each. Hard clean A/B/C: w110 5/4/2, w109 5/1/1.

**Open failures, ranked** (gauntlet w111-w112; the rest w97: 63 hard pulls, 27 wipes, A 2, B 17, C 8):
1. The late gauntlet: w111 3 (a fortified Honor Guard in all 3, Barrier in 2, a slow corridor), w110 8 (fortified
   guards 6, Barrier 4, a pack over 25 s 3), w112 13 (~7 the ramp hold's).
2. The tail of a late hold, bare: first tank death past 12 s in B 20 of 22, C 10 of 17, A 4 of 8, the strike the blow in
   17; R63. The holder's Lightning Charge cone hits in its last 4 s before 9 (Q2).
3. The end after the last tank (Q1): B 5 of 17 and C 5 of 8 wipes end under 3%, A's two under 3%.
4. B's healers dry: two or more at 3% mana or less at 15 of its 22 first tank deaths; R63.
5. Holds from +186 s: dead A 4 of 14, B 1 of 3, C 6 of 9 (paladins without Divine Protection: R63; bears with nothing).
6. Before the first tank death, a hard pull: Chain Lightning 0.90, Lightning Charge 0.73, Volley 0.32.

**Fixes in place** (round: fix — verdict):
- R1-R55, held (and the user answers below): the Blizzard escape; guardian taunts off; healers hold magic dispels;
  cannot-reach step; swap within 8 yd of the tank spot; class taunts from past 8 yd held while he's loose; camp
  cone step 45° off; gauntlet healers trail 15 yd; `killing spree` held 5.5-9.0 s after the lit; stalled walks
  re-issue; waiting tank charges held; lit-orb camp cast breaks; strike swap taker at 50%+ or above the holder; the
  Giant's gauntlet sight; pets off cannot-reach mobs.
- R26, R29, R33, R50: camp and ring walks whose jump adds a group wait for the chain (user) — partly held; R38's Frost
  Nova step out of other groups' jump — mixed.
- R56: the smash dodge breaks casts, re-issues refused walks, holds charges; the leader's Giant cannot-reach step.
  R59: no `flee` up the arena's rim; a stalled start-pack mob is sought. Both held.
- R57-R63, held (R62: deaths into the tail): the late-hold answers below (`ThorimLateHolds` from 6 stacks, a paladin
  10; `ThorimHands`, a second Hand); a bear without Survival Instincts opens on Barkskin and Frenzied Regeneration;
  no tank Divine Shield while two tanks live; a balance druid's Innervate on a healer; a paladin tank keeps Avenging
  Wrath until Divine Protection is spent; Heroism once the corridor's ranged are down.
- R64 (manual notes, all held): the lever bot's 10 s Opening (~14 s more Touch → phase 2); inner smash lanes, the
  dodge only short of the clearance line; a platform-held bot Thorim takes drops; no phase 2 crowd control.
- R65: no `set behind` or melee reach over the smash line in the packs while the latch is armed; a pack's tank dodges
  under 2 yd past the line, to 4 yd past — held (re-dodges 109 → 7 a pull) but for the Acolyte.
- R66: melee reach the Acolyte; a bot steps for a gauntlet mob's cannot-reach flag on him — held (packs over 25 s
  8 → 1 of 60, no corridor evade); cost: short re-dodges 7 → 31 a pull.
- R67: a lead short of the pull line while the smash runs walks the safe lane to it (`ThorimLeadShortOfPullLine`) —
  neutral (Colossus p50 10.3-10.9 s after the last pack, 10.2 before), kept.

**Tried and rejected:**
- A whole-ring rotation off the cone; trading bearings for Blizzard (R17); a bearing threshold for the ring re-latch (R13);
  the tank anchor east; a 10-20 yd bunny lookahead (R22); a body-clearance pass for the camp cone step (R23, R47); the
  chain wait without a reach guard or with a 1.5 s cap (R26), from any jump (R29); a 10 yd ring lookahead (R27).
- Divine Plea held off the late holds (R61): on 22% of the time, at 21 of 94 deaths. Shielding at the strike,
  before the swap (R62): the swap follows it by 0.2 s p50.
- Delaying the only Hand to the tail, or the external to the strike (R63, replayed): 0-3 alive of 16 and 18. A swap off a
  holder under 40% (R63): 39 of B's 66 surviving late holds dip there too.
- Kicking Sif's Frostbolt (not selectable); a Blizzard step inside his reach (R34); holding `reach melee` (R35); the
  waiting tank's weapon strikes held (R40); a chain wait under 70% of the time left or released by a slow (R48).
- Dispelling 62338 or 62942: DispelType 0. The third tank for the bear (R54): C's is a DK, first to die in 20 of 22 A pulls.
- A smash dodge to the nearest safe-lane waypoint from between the lanes (R56): pulls melee off their pack.
- Holding the leader below for the ramp adds (R68, cap 11 s): capped 30 of 30, the Giant dead 2.9 s later p50, 9
  summons; reverted R69.

**User answers in force:**
- 2026-11-22/24: hold the arena group at the drop until Thorim is in combat; only the waiting tank stands on the
  off-tank spot and does not step out of Blizzard; covered ring melee step out and walk back, `avoid aoe` off them; no
  balcony runner; the gauntlet tank waits at the lever, pulls the Colossus from his 30 yd stop, walks the Giant down.
- Bot tanks spend defensives from their class triggers only, but for the late holds (R54 Q1 below).
- 2026-11-25 (orb 0 from 11-29): camp walks for orbs 0-2 past another slot's body, and ring walks ending in another group's
  jump, wait for the chain.
- 2026-11-26 (twice): keep 4 healers; don't ask again without something new.
- 2026-11-27: the ring's side slots at anchor ±105°; camp and healers within 16 yd of Sif's landing walk to 16+ yd
  before her Frost Nova, ring melee and tanks stay.
- 2026-11-28: the waiting tank holds only its auto-attack on Thorim until its taunt lands; polished at 8 of 10 hard-mode
  kills per composition on one build, whatever the deaths.
- 2026-11-29: (R44) healers put the holder first ~3 s before each strike from +88 s; (R45 Q1) the bear stays on
  Thorim, B's and C's third tank instead only if it dies first by ~+120 s; (R48 Q1) healers dispel Sif's slow off a
  camp bot in a lit cone, once per walker per orb, after the strike heal, R45's dispel hold for the rest; (R52 Q1, no)
  the gauntlet squad keeps its burst cooldowns for phase 2; (R54 Q1) a late swap's taker opens on its longest ready
  survival cooldown, saved till then; healers put one external (Pain Suppression, Guardian Spirit, Hand of Sacrifice,
  Lay on Hands) on a holder.
- 2026-11-30: (R57 Q1) externals held from phase 2's start, tank big cooldowns blocked outside a late hold's opener; Lay
  on Hands only under 20%, the other three at once under 40%; (R58 Q1, 1) bear, DK and warrior open from the ~+106 s
  swap, a paladin from ~+166 s; a healer's cooldown to a tank with no big one ready; the missed-strike hold stays; (R60
  Q1, no) the healer's cooldown stays under 40% for a paladin too; (R61 Q1, 1) from ~+106 s a paladin that doesn't heal
  puts Hand of Sacrifice on a bear, DK or warrior taking him with no big cooldown ready, on top of the healer's; a
  damage dealer shields first, the waiting tank takes it on itself; R62's Avenging Wrath hold stays; (w98, yes to all)
  R63's second Hand and Heroism hold stay, R63 Q1 and Q2 option 1 to build (below).
- 2026-12-01 manual notes (R64): the lever takes a player's use time and stays the off-tank's under a player's lead;
  the squad ready at the gate as the pack dies; a few steps aside from the corridor's smash; no Polymorph on phase 2
  adds; no platform bot drawing Thorim into the corridor.
- 2026-12-05 (R65, w108): win back the hard-mode time R64's Opening cast costs, keeping the bots' real 10 s lever
  cast; ~15 s from the walks between the Colossus, the Giant and Thorim.
- 2026-12-05 (R66 Q1): "Try it" on the ramp hold; built R68, R69 reverted it to the walk on w112's loss.

**Done** (the user, 2026-11-30: "Thorim is good enough"); reopened for R64-R69 by the notes above; no other rounds
unless asked.

**Answered, not built** (R63, option 1 each; Thorim done since):
1. **Q1, hold Thorim after the last tank** (Open failures 3): a hunter's Distracting Shot (6 s), its Deterrence (5 s),
   the second hunter's; a paladin with Divine Shield left uses it and taunts. ~8-12 s, 3-5% of him.
2. **Q2, the holder leaves the Lightning Charge cone** (Open failures 2): after that orb's Chain Lightning it steps 1-4
   yd aside within his reach, back after the discharge; he and the melee's back arc turn up to 40° for ~3 s.

## Round 69 (window 112: 30 pulls on R68, 10 a pool; window 111 on R67 as baseline)

**Data:** `w112-thorim.md`, `w111-thorim.md`; per-pull `--gauntlet --corridor --ramp` in `v112/thorim/`, `--gauntlet
--corridor` in `v111/thorim/` plus `--gauntlet --ramp` on w111's 30 traces (`603_1`-`603_30`); w112's are `603_31`-
`603_60`. Core `boss_thorim.cpp`. Scratch `thorim_r69/`.
**Deaths a pull** (w112): Thorim melee 6.3, Chain Lightning 1.0, Lightning Charge 0.8, Unbalancing Strike 0.3, Blizzard
0.2, Volley 0.2, Frostbolt 0.2, Smash 0.1. Hard mode 17 (w111 27); hard-mode clean A 5, B 1, C 2 (6/6/5); hard wipes
B 5 of 7, A 1 of 6, C 2 of 4; normal 13, kills with 0-3 deaths.

**R68 verdict: a loss, reverted.** Touch → phase 2 p50 150.9 s (w111 144.8). Colossus death → Giant engaged 30.6 s
(21.7), Giant life 23.2 s (26.6) by `--gauntlet`. By `--ramp` (p50, from the Colossus's death; w111 in brackets):

| | adds dead | Giant engaged | Giant dead | after the last guard's engage | summons |
|---|---|---|---|---|---|
| w112 hold | +28.1 s | +27.1 s | +52.5 s | 17.8 s (16.1-26.1) | 9 of 30 |
| w111 walk | +30.4 s | +15.8 s | +49.6 s | 8.7 s (8.4-9.0) | 0 of 30 |

Where the hold loses the time:
1. **It never sees the adds dead.** They live 19.8 s p50 past the last guard's engage under the squad's whole damage
   (23.7 walked on), so the 11 s cap ended all 30 holds (`thorim.ramphold` 3), his adds alive in every one.
2. **The walk after it is dead time.** Hold end → Giant aggro 5.1-15.0 s (p50 6.5): the leader walks ~21 yd to aggro,
   then brings him down; the Giant engages 0.5 s p50 after the adds die and is untouched until then (100% at their
   death; walked on 95% p50, 85-100). He dies 23.3 s after them (18.8).
3. **Summons.** An engage past 20 s from the last guard's drew one in 9 of 30. In `603_32` and `603_44` the summoned
   guard took the leader at the Giant and pulled him (0.0 yd, same snapshot, 20.0 s after the last guard); the spawn
   event, re-armed by `events.Repeat(10s)` (`:1516`) after his engage cancelled it (`:1466`), kept a guard coming every
   10 s (five and four more): Giant life 51.2 / 48.8 s, Touch → phase 2 178.4 / 190.3 s, normal mode.

Gain: the adds die 2.3 s sooner and fortification p50 +126k (203k). Net −2.9 s p50 (−1.8 s without summons), and the
floor alone (the ~5 s walk from the hold spot once the adds are dead) outweighs a fortified guard's ~2-5 s, so no cap
wins: a shorter one only walks on with the adds sooner, which is R67. With w111's ramp segment (Touch − (Giant dead −
49.6)), 7 of w112's 13 late pulls make it (`603_32`, `_37`, `_41`, `_42`, `_49`, `_56`, `_60`); the other 6 are
Barrier (`_36`, `_57`) and slow corridors (lever → Colossus 72-89 s, p50 63).
**R67: neutral, kept.** Colossus engaged after the last corridor pack p50 10.9 s (w111) / 10.3 (w112), 7.5-16.4 / 5.9-17.5,
against 10.2 (4.7-16.9) on R66; the lead's smash dodges on it 0-2 / 0-3.

**Change (Thorim files only): R68 reverted to R67's walk.** `ThorimGauntletRampHold`, `UpdateThorimRampHold`, the
`ThorimRampHold` state and `thorim.ramphold` removed; `src/Ai/Raid/Uld/Thorim` equals `922fa0edd^`. Reader `--ramp`:
the hold line goes; a guard first seen within 10 yd of the Giant where he stands now, not only his spawn, counts as
summoned (the two loops above had read as five ramp guards); the Giant's engage after the last guard's stays (tests).
Boss doc: the walk paragraph keeps the trial's numbers and the summon loop; What a trace answers.

**Next window should show** (R67 code again): Touch → phase 2 p50 ~145 s, hard mode 25+ of 30; `--ramp` the Giant
engaged ~9 s after the last guard and summoned 0 in every pull, Giant dead ~+50 s after the Colossus.

**Seen, not picked:** the only ramp win measured is adds off the leader at the engage: w111's 9 pulls with none
fortified had the Giant dead +45.5 s after the Colossus against +50.4 s (w108: +44.3 against +52.7); getting there
means someone peeling the leader's guards below, a plan change not asked (Thorim is done). B's 5 hard wipes of 7 are
phase 2's late holds (Open failures 2-4), one build.

**Questions:** none new. **Shared code touched:** none.
