# Thorim polish log (25-man hard mode)

Reader: `tools/botobs/bosses/thorim.py` (`--help` lists its sections; the banner flags a starved server;
`raidtest.py report` runs `--summary` on every counted pull). Rounds 1-65: `history/thorim.md`.

## State

**Fight model.** The start pack dies first; Sif casts Touch of Dominion 62507 20 s after its last death, and phase 2
must start within ~151.5 s of it or she casts 62565 (normal mode: Thorim −30% health, no Sif). Phase 2 starts on a
player's hit on him from above z 430, once the Rune Giant is dead. The arena squad holds the adds; the bot gauntlet
squad (12, two healers) opens the gate (the lever bot's 10 s Opening 68398 from the pack's last death), clears two
trash packs under the Runic Smash lanes, kills the Runic Colossus (Smash 62339, 37k in a 10 yd frontal cone), the ramp's
guards and the Rune Giant, walks the balcony and hits him from `BALCONY_5`; Touch → phase 2 p50 135.5 s (w106), 149.3
(w107, R64's cast), 148.7 (w108); phase 1 + 5 min wipes the raid. Phase 2 (Thorim 27.19 M): tanks hold him on the tank spot
(2110.75, −252.65), the waiting tank 3.5 yd west on the off-tank spot, a swap on every landed Unbalancing Strike
(instant, a 15 s debuff; +6.3 s, then every 20 s ±0.6 s; lands on 20% of tanks at +6, 45-50% by +106, 55-65% at
+126-146, 70% from +166 s); a dead tank loses its debuff (R46). Melee on a 3-slot ring (r 8.8, slots at anchor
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

**Compositions.** w108 (R65, 10 pulls a pool): clean A 9, B 4, C 9 of 10, at hard mode A 7, B 0, C 1; normal
mode 14 of 30 (C 8, all deathless); B's 4 wipes; deaths a pull Thorim melee 3.5, Lightning Charge 0.8, Chain
Lightning 0.7 (w107 hard mode A 6, B 1, C 1, normal 7).

**Open failures, ranked** (gauntlet w108; the rest w97: 63 hard pulls, 27 wipes, A 2, B 17, C 8):
1. The late gauntlet, normal mode 14 of 30 (w107 7), 0.5-43 s late: the leader drags an Honor Guard into the Giant's
   Runic Fortification, ~8 s in 23 (R66 Q1); C's Acolyte packs, 26-37 s in 6 of its pulls, and a corridor guard's
   cannot-reach on the tank, 9 and 29 s (both R66).
2. The tail of a late hold, bare: first tank death past 12 s in B 20 of 22, C 10 of 17, A 4 of 8, the strike the blow in
   17; R63. The holder's Lightning Charge cone hits in its last 4 s before 9 (Q2).
3. The end after the last tank (Q1): B 5 of 17 and C 5 of 8 wipes end under 3%, A's two under 3%.
4. B's healers dry: two or more at 3% mana or less at 15 of its 22 first tank deaths; R63.
5. Holds from +186 s: dead A 4 of 14, B 1 of 3, C 6 of 9 (paladins without Divine Protection: R63; bears with nothing).
6. Before the first tank death, a hard pull: Chain Lightning 0.90, Lightning Charge 0.73, Volley 0.32.

**Fixes in place** (round: fix — verdict):
- R1-R55, held: the user's ring Blizzard step, camp Frost Nova step and Blizzard escape; waiting
  tank swings only after its taunt; guardian taunts off; holder first 3 s before each strike; healers hold magic
  dispels; cannot-reach step; swap within 8 yd of the tank spot; class taunts from past 8 yd held while he's loose; camp
  cone step 45° off; gauntlet healers trail 15 yd; `killing spree` held 5.5-9.0 s after the lit; stalled walks
  re-issue; waiting tank charges held; lit-orb camp cast breaks; strike swap taker at 50%+ or above the holder; the
  Giant's gauntlet sight; pets off cannot-reach mobs.
- R26, R29, R33, R50: camp and ring walks whose jump adds a group wait for the chain (user) — partly held; R38's Frost
  Nova step out of other groups' jump — mixed.
- R56: the smash dodge breaks casts, re-issues refused walks, holds charges; the leader's Giant cannot-reach step.
  R59: no `flee` up the arena's rim; a stalled start-pack mob is sought. Both held.
- R57-R63, held (R62: deaths into the tail): `ThorimLateHolds` (from 6 stacks, a paladin 10, a late taker opens
  on its longest ready cooldown, else one elected healer external, both held while two tanks live; a missed strike
  starts a new one); a bear without Survival Instincts opens on Barkskin and Frenzied Regeneration; no tank Divine
  Shield while two tanks live; `ThorimHands` (a bear, DK or warrior in a late hold with no cooldown takes a shielded
  damage dealer's Hand of Sacrifice, else the waiting tank's; that paladin skips Avenging Wrath till then; a second
  dealer's Hand, externals after it); a balance druid's Innervate on a healer; a paladin tank keeps Avenging Wrath
  until Divine Protection is spent; Heroism once the corridor's ranged are down.
- R64 (manual notes): the lever bot's 10 s Opening; inner smash lanes, the dodge only short of the
  clearance line; a platform-held bot Thorim takes drops; no phase 2 crowd control — held (smash hits 7.7 → 3.2 a
  pull), ~14 s more Touch → phase 2.
- R65: in the corridor packs no `set behind` or melee reach over the smash line while the latch is armed; a pack's tank
  dodges under 2 yd past the line, to 4 yd past — held for guards (re-dodges 109 → 7 a pull, smash hits 1.4), not the
  Acolyte (R66).
- R66: melee reach the corridor Acolyte; a bot steps for a gauntlet mob's cannot-reach flag on him — pending.

**Tried and rejected:**
- A whole-ring rotation off the cone; trading bearings for Blizzard (R17); a bearing threshold for the ring re-latch (R13);
  the tank anchor east; a 10-20 yd bunny lookahead (R22); a body-clearance pass for the camp cone step (R23, R47); the
  chain wait without a reach guard or with a 1.5 s cap (R26), from any jump (R29); a 10 yd ring lookahead (R27).
- Divine Plea held off the late holds (R61): on 22% of the time, at 21 of 94 deaths. Shielding at the strike,
  before the swap (R62): the swap follows it by 0.2 s p50.
- Delaying the only Hand to the tail, or the external to the strike (R63, replayed): 0-3 alive of 16 and 18. A swap off a
  holder under 40% (R63): 39 of B's 66 surviving late holds dip there too.
- Kicking Sif's Frostbolt (not selectable); a Blizzard step inside his melee reach (R34); holding `reach melee` (R35);
  holding the waiting tank's weapon strikes (R40); a chain wait under 70% of the time left or released by a slow (R48).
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

**Done** (the user, 2026-11-30: "Thorim is good enough"); reopened for R64-R66 by the notes above; no other rounds
unless asked. **Open:** R66 Q1.

**Answered, not built** (R63, option 1 each):
1. **Q1, hold Thorim after the last tank dies** (Open failures 3): a hunter's Distracting Shot (a 6 s taunt; he walks
   ~25 yd to it), then its Deterrence (5 s unhit), then the second hunter's; a paladin with Divine Shield left uses it
   and taunts him (he hits the immune paladin meanwhile, as on Algalon, user Q16). ~8-12 s without a death, 3-5% of
   his health.
2. **Q2, the holder leaves the Lightning Charge cone** (one charge in seven hits it, 13-26k from +95 s, in the last 4 s
   before 19 of 88 first tank deaths, w96-97): after that orb's Chain Lightning it steps 1-4 yd aside within his melee
   reach, so he only turns, and back after the discharge; he and the melee's back arc turn up to 40° for ~3 s.

## Round 66 (window 108: 30 pulls on R65, 10 a pool; w107 as baseline)

**Data:** `w108-thorim.md`, the per-pull reader output `v108/thorim/`, traces `603_184`-`603_215` (`--gauntlet`,
`--corridor`, `--runicsmash`, `--evade`, the new `--ramp`). Scratch `thorim_r66/`.
**Deaths a pull:** Thorim melee 3.5, Lightning Charge 0.8, Chain Lightning 0.7, Unbalancing Strike 0.2, Blizzard 0.2,
Volley 0.2. Hard-mode clean kills A 7, B 0, C 1 of 10; normal mode 14 of 30, C 8 of 10 (all deathless kills); B 4 wipes.

**R65 verdict: held for the guards, not the Acolyte.** Short re-dodges 109 → 7 a pull, `--runicsmash` hits 3.2 → 1.4, no
smash death, pack p50 15.4 / 16.7 s (16.1 / 17.8). But packs over 25 s rose to 8 of 60 (2): A 0, B 0, C 7 in 6 pulls
(the eighth is 603_192's evade below). In each C tail pack melee stood 81-139 bot-seconds past the Acolyte's reach under
the reach hold while it healed itself unkicked (603_196 pack 1: 30 → 66 → 92%, 36.1 s). Touch → phase 2 p50 148.7 s
(149.3), normal mode 14 (7).

**Where the 14 late pulls went** (0.5-43 s past ~151.5 s): mainly a fortified Honor Guard (Q1) in 202, 203, 205, 190,
194 (0.5-5.4 s late); a C Acolyte tail pack in 188, 191, 196, 204, 211, 215 (all but 188 with a fortified guard too);
a corridor guard's evade in 192 (29.1 s; 214 lost 9.3 s and held hard mode by 1 s); two fortified guards in 184 (Giant
44.4 s); a fortified guard and a 28.8 s Colossus in 200.

**Picked 1: melee held off the Acolyte.** It stands at its spawn x ~2227.5, short of both clearance lines, and is the
gauntlet's first target; `ThorimRunicSmashReachHeld` (`ThorimColossus.cpp`) holds melee clear of the line from any reach
ending short of it, and the latch is armed the whole pack fight, so melee never reach it and its kicks go with them.
New `--corridor` count, melee standing off the Acolyte: tail packs 81-139 bot-s, the rest p50 ~8.

**Picked 2: a corridor guard's cannot-reach flag on the gauntlet tank.** `--evade`: 603_192 an Iron Ring Guard at full
health 1.9 yd off Uldkam 0:52.6-1:21.7 (29.1 s) with 11 bots near it targetless, pack 1 39.6 s; 603_214 2.5 yd off
Uldtam, 9.3 s. Both tanks stood on the right lane's deep dodge spot by waypoint 1, (2218.5, −276). The chase sets the
flag on a failed path and clears it only on the next one, which a target standing still never prompts; only the Giant's
flag on the leader was answered (R56).

**Fix** (Thorim files only):
- `ThorimRunicSmashReachHeld` skips the Dark Rune Acolyte (`NPC_DARK_RUNE_ACOLYTE_G`): melee reach it over the line and
  the dodge brings them back, R64's behaviour for it alone.
- Any bot's unreachable step answers a gauntlet mob attacking him past the portcullis below the floor line whose flag
  names him, held 1 s per bot (`ThorimGauntletFlaggingMob`, `ThorimTanks.cpp`; note `thorim.gauntletunreach` per bot,
  was `thorim.giantunreach`); its point stays in the ramp box or the corridor and, with the latch armed, no nearer the
  centre than his dodge allows (`ThorimRunicSmashSpotClear`). The review keyed it on the bot the flag names instead
  of the leader: under a player's lead the bot tank still holds the packs.
- Reader `--ramp` (new) and the `--corridor` standoff count, with tests; boss doc (Runic Colossus, Pets, Known gaps'
  walk to the Giant, What a trace answers). 10 and 25, both modes, one code path with or without a player (a player
  is never moved). No new fixed point to navprobe: the step's point is computed and cut at walls as before.

**Next window should show:** `--corridor` melee standing off the Acolyte under ~10 bot-s a pack, packs over 25 s at most
2 of 60, short re-dodges under ~40 a pull, `--runicsmash` hits at most ~3 a pull; `--evade` no corridor mob on the tank
past ~3 s; Touch → phase 2 p50 ~145 s, hard mode 20+ of 30, C 5+ of 10; `--ramp` unchanged until Q1 is answered.

**Seen, not picked:** followers 2-4 s behind the leader's gather before the Colossus pull; the balcony (first melee
latch to the hit 3.2 s).

**Q1 (a plan change: the ramp adds before the Giant).** The leader takes the upper Iron Honor Guard and the Acolyte
first in all 30 pulls (~7 s after the Colossus dies) and walks on to the Giant with them. In 23 a guard still on him
stood 20-50 yd off the Giant at 52-100% when he engaged, inside Runic Fortification (+100% health, +50% haste): +233k
health p50; ramp adds dead +34.6 s and Giant +52.7 s after the Colossus (p50), against +23.5 / +44.3 s in the 7 where
the adds had turned to melee. Five late pulls missed by 0.5-5.4 s, mainly on that. **Option 1 (recommended):** the
leader stops at the hold spot while a ramp add targets him, the squad kills the adds on him first (the Acolyte, then
his guard), and he pulls the Giant once they are dead, at the latest ~12 s after the last Honor Guard engaged (the
Giant summons another 20 s after it): ~8 s in ~3 of 4 pulls, for a pull ~4 s later. Option 2: keep the walk.

**Questions:** Q1. R65's review question (melee off the Acolyte) is dropped: melee reach it again. **Shared code
touched:** none.
