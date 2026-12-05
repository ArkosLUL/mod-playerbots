# Thorim polish log (25-man hard mode)

Reader: `tools/botobs/bosses/thorim.py` (`--help` lists its sections; the banner flags a starved server;
`raidtest.py report` runs `--summary` on every counted pull). Rounds 1-67: `history/thorim.md`.

## State

**Fight model.** The start pack dies first; Sif casts Touch of Dominion 62507 20 s after its last death, and phase 2
must start within ~151.5 s of it or she casts 62565 (normal mode: Thorim −30% health, no Sif). Phase 2 starts on a
player's hit on him from above z 430, once the Rune Giant is dead. The arena squad holds the adds; the bot gauntlet
squad (12, two healers) opens the gate (the lever bot's 10 s Opening 68398 from the pack's last death), clears two
trash packs under the Runic Smash lanes, kills the Runic Colossus (Smash 62339, 37k in a 10 yd frontal cone), the ramp's
guards and the Rune Giant, walks the balcony and hits him from `BALCONY_5`; Touch → phase 2 p50 135.5 s (w106), 149.3
(w107, R64's cast), 148.7 (w108), 144.4 (w109), 146.0 (w110); the Colossus dies in 16-19 s before Runic Barrier, 28-32 s if it
lands +9-11 s in (core RNG); phase 1 + 5 min wipes the raid. Phase 2 (Thorim 27.19 M): tanks hold him on the tank spot
(2110.75, −252.65), the waiting tank 3.5 yd west on the off-tank spot, a swap on every landed Unbalancing Strike
(instant, a 15 s debuff; +6.3 s, then every 20 s ±0.6 s; lands 20% at +6, ~50% by +106, 70% from +166 s); a dead tank loses its debuff (R46). Melee on a 3-slot ring (r 8.8, slots at anchor
+105/+180/+255°) composed off a lit cone ≥60° apart (R38); ranged on 6 camp spots ≥11.6 yd apart, leaving the Lightning
Charge cone (lit orb 4.5-5.3 s ahead; ±37.5°) by shelter rows, a cone step, or the nearest exit (R48). Chain
Lightning from +13 s every 15 s, p50 1.0-1.4 s after the lit, 8 targets at ×1.5 a hop (the 5th+ 30-100k), hop 8 yd,
**players only**. Hard mode adds Sif, all Magic: Volley (−50%, 4 s, every 13 s), Frostbolt (−65%, 4 s), Blizzard
(−65%; on the tank spot +107-127, +147-167, +187+ s) and Frost Nova (she lands at ~+8.5, 34.5, 60.5, 86, 112 … s, roots
within 15 yd for 6 s 4.8-5.2 s later). **His swing:** 1.5 s, each Lightning Charge stack (every 15 s from ~+16 s) +15%
melee haste and damage, strikes included; only a parried white swing hastens him further. **Taunt DR** (0x80000): 3 s,
65%, 42%, 27%, the fifth immune until 15 s after the last aura fades; Twin Howl counts (R41). **Cannot-reach:** a failed
chase path flags his chase target and he evades every hit and taunt until a chase move dispatches or he casts Chain
Lightning; phase 1 mobs too (R55-R56). **Healer priorities:** Cleanse 51-52, the strike heal 42, Dispel Magic 40-41, the
slow dispel 41, critical heals 30-37.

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

**Compositions.** w110 (R66's second build, 10 pulls a pool): clean A 7, B 5, C 7, at hard mode A 5, B 4, C 2;
normal mode 8 (A 2, B 1, C 5, kills with 0-2 deaths); hard wipes B 4 of 9, C 3 of 5, A 1 of 8; deaths a pull
Thorim melee 6.0, Chain Lightning 1.0, Lightning Charge 0.9. Hard clean A/B/C, normal: w109 5/1/1, 10; w108
7/0/1, 14.

**Open failures, ranked** (gauntlet w110; the rest w97: 63 hard pulls, 27 wipes, A 2, B 17, C 8):
1. The late gauntlet, 0.3-43 s late in 8: a fortified Honor Guard in 6 (R68); a 25-36 s Colossus (Runic Barrier,
   core RNG) in 4; a corridor pack over 25 s in 3; the lead's Colossus walk against the smash dodge (R67).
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
- R67: a lead past the last waypoint but short of the pull line while the smash runs walks the safe lane to it first
  (`ThorimLeadShortOfPullLine`) — pending (w111).
- R68: the user's ramp hold (answers below) for the bot leader, cap 11 s (`thorim.ramphold`) — pending.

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
- 2026-12-05 (R66 Q1, option 1): the leader holds at the hold spot while a ramp add is on him and pulls the Giant
  once they die, at the latest ~12 s after the last Iron Honor Guard engaged (only his engage stops the summons).

**Done** (the user, 2026-11-30: "Thorim is good enough"); reopened for R64-R68 by the notes above; no other rounds
unless asked.

**Answered, not built** (R63, option 1 each; Thorim done since):
1. **Q1, hold Thorim after the last tank** (Open failures 3): a hunter's Distracting Shot (6 s), its Deterrence (5 s),
   the second hunter's; a paladin with Divine Shield left uses it and taunts. ~8-12 s, 3-5% of him.
2. **Q2, the holder leaves the Lightning Charge cone** (Open failures 2): after that orb's Chain Lightning it steps 1-4
   yd aside within his reach, back after the discharge; he and the melee's back arc turn up to 40° for ~3 s.

## Round 68 (window 110: 30 pulls on R66's second build, 10 a pool; R67 is in window 111)

**Data:** `w110-thorim.md`, the per-pull `--gauntlet --corridor` output `v110/thorim/`, traces `603_116`-`603_145`
(`--ramp` on all 30, the `cast` rows of Hamstring 48639); core `boss_thorim.cpp`. Scratch `thorim_r68/`.
**Deaths a pull:** Thorim melee 6.0, Chain Lightning 1.0, Lightning Charge 0.9, Unbalancing Strike 0.4, Volley 0.4,
Blizzard 0.4, Frostbolt 0.2. Hard-mode clean kills A 5, B 4, C 2; hard mode 22 (A 8, B 9, C 5); normal mode 8
(A 2, B 1, C 5), kills with 0-2 deaths; hard wipes B 4, C 3, A 1.

**R67 verdict:** none yet; window 111 tests it. Baseline on R66 code: the Colossus engaged 4.7-16.9 s (p50 10.2)
after the last corridor pack, the lead's smash dodges on that walk 0-2.
**R66, second build: held.** Pack p50 15.2 s (w109 14.4 / 15.5), packs over 25 s 4 of 60 (1; 603_125's first
51.4 s, 603_122's 33.0 s), short re-dodges p50 26 a pull (31), Touch → phase 2 p50 146.0 s (144.4), hard mode 22
(20).

**Where the 8 late pulls went** (0.3-43 s past ~151.5 s): a fortified Honor Guard in 6 (116, 121, 127, 130, 138,
139), the only cause in 127 (0.3 s) and 138 (two guards, 2.5 s); a 24.7-35.6 s Colossus in 116, 121, 122, 130; a
corridor pack over 25 s in 122, 125, 139.

**Built: the user's answer to R66 Q1, option 1.** The ramp now (`--ramp`, all 30): the upper guard and the Acolyte take
the leader together 6.1-12.9 s after the Colossus dies (the foot guard earlier, on a melee in 9); he crosses the
hold spot 2.9-3.7 s later and the Giant engages 4.7-5.4 s after that, with the leader ~21 yd off him
(his aggro), 8.2-9.0 s after the last guard engaged. Fortified in 20 of 30 (two guards in 6, +232k p50); the
Giant dead +52.3 s after the Colossus in those against +45.0 s in the other 10 (p50), ramp adds dead +33.3 s. Core:
each Iron Honor Guard's `JustEngagedWith` sends `ACTION_IRON_HONOR_DIED` (`boss_thorim.cpp:1285-1286`), which
reschedules the Giant's summon to 20 s (`:1488-1489`); it then summons every 10 s (`:1512-1516`), and only his
engage cancels it (`:1463-1466`). Hamstring 48639 (−60% speed, 5 s; the guard's `EVENT_IH_GUARD_HAMSTRING`, 9 s
after its engage, every 9 s) hit the walking leader at +8.7-9.0 s after the last guard engaged in 17 of 30.

**Fix** (Thorim files only): the bot leader's tick (`UpdateThorimRampHold`, `ThorimGauntlet.cpp`) records each Iron
Honor Guard's first sight in combat (grid scan every 250 ms from the Colossus approach) and, once the Colossus doors
are open and the Giant is idle, latches every ramp add (Iron Honor Guard or gauntlet Acolyte) whose victim is him;
the Giant's own summons, by summoner, count for neither. `thorim.ramphold`: 1 while one of them lives and the
last guard engaged under 11 s ago (`ULDUAR_THORIM_RAMP_HOLD_CAP_MS`), 2 once they are dead, 3 at the cap; 2 and 3
stick. While 1, `ThorimGauntletLeadRuneGiant` holds and `ThorimGauntletRampHold` walks him to
`ULDUAR_THORIM_RUNE_GIANT_HOLD_SPOT` (also when within 3 yd but still on the Giant walk, whose combat booking it
lowers as the Giant hold does); the squad's picker already takes Acolytes first, then the nearest guard. Cap:
11 + 5.4 s walk + ~1.8 s of a Hamstring landing at +9 s + tick lag ≈ 18.7 s, under the 20 s; a second guard's
Hamstring on the walk (both guards on him) can still reach ~20 s. Reader `--ramp`: the hold's span and end, and the
Giant's engage after the last guard's (tests). Boss doc: the Walk paragraph, What a trace answers. 10 and 25 (the
core spawns the same ramp in both), both modes; a player leading is never held (bot leader only). The hold spot is
the existing Giant hold spot: no new coordinate.

**Next window should show** (on R67 + R68): `--ramp` a hold in each pull where an add took the leader, ending
with its adds dead or at the cap; the Giant engaged ≤ ~18.5 s after the last guard engaged and summoned by the
Giant 0 in every pull (any summon: lower the cap to 9-10 s); Runic Fortification on at most one add, health
well under +232k; the Giant dead p50 ≤ ~47 s after the Colossus (51.2); fewer late pulls from the ramp.

**Questions:** none new. **Shared code touched:** none.
