# Thorim polish log (25-man hard mode)

Reader: `tools/botobs/bosses/thorim.py` (`--help` lists its sections; the banner flags a starved server;
`raidtest.py report` runs `--summary` on every counted pull). Rounds 1-64: `history/thorim.md`.

## State

**Fight model.** The start pack dies first; Sif casts Touch of Dominion 62507 20 s after its last death, and phase 2
must start within ~151.5 s of it or she casts 62565 (normal mode: Thorim −30% health, no Sif). Phase 2 starts on a
player's hit on him from above z 430, once the Rune Giant is dead. The arena squad holds the adds; the bot gauntlet
squad (12, two healers) opens the gate (the lever bot's 10 s Opening 68398 from the pack's last death; R64), clears two
trash packs under the Runic Smash lanes, kills the Runic Colossus (Smash 62339, 37k in a 10 yd frontal cone), the ramp's
guards and the Rune Giant, walks the balcony and hits him from `BALCONY_5`; Touch → phase 2 p50 135.5 s (w106), 149.3 s
with R64's cast (w107); phase 1 + 5 min wipes the raid. Phase 2 (Thorim 27.19 M): tanks hold him on the tank spot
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
kill needs ~+185-215 s at 0.46-0.54 %/s; tanks fall first to 3 s spikes (p50 59-63k against 44-50k health), his melee
takes the raid 30-50 s later. A raid has 4-7 tank cooldowns and externals for the five holds from +106 to +186 s;
spending them earlier (R60) moved the deaths later. The bear takes most (14.2k/s at +146 s, paladin 9.1). Since R62 a
tank dies in the hold's tail (w97 p50 17.1 s in), every cover spent, to the strike (34-47k on a 50-59k tank). After the
last tank 20-24 bots stand at 4-7% (A, C, half of B), live 17-29 s and take only 3.5-4.5% (he walks between victims).
**B against A**: same damage, no paladin to hold half, no resto druid, healers dry by +160 s.

**Compositions.** w107 (R64, 30 pulls, 10 a pool): clean A 9, B 2, C 4 of 10, at hard mode A 6, B 1, C 1; 7 pulls
normal mode, all clean; deaths a pull Thorim melee 6.5, Chain Lightning 1.8, Lightning Charge 1.1. w106: hard mode
14 of 15.

**Open failures, ranked** (gauntlet w107; the rest w97: 63 hard pulls, 27 wipes, A 2, B 17, C 8):
1. The late gauntlet: normal mode in 7 of 30 (w106 1 of 15): R64's lever cast, the corridor packs' re-dodges (R65); the
   Rune Giant at ~38k/s (28.5 s) against the Colossus's 53k/s, unread.
2. The tail of a late hold, bare: first tank death past 12 s in B 20 of 22, C 10 of 17, A 4 of 8, the strike the blow in
   17; R63. The holder's Lightning Charge cone hits in its last 4 s before 9 (Q2).
3. The end after the last tank (Q1): B 5 of 17 and C 5 of 8 wipes end under 3%, A's two under 3%.
4. B's healers dry: two or more at 3% mana or less at 15 of its 22 first tank deaths; R63.
5. Holds from +186 s: dead A 4 of 14, B 1 of 3, C 6 of 9 (paladins without Divine Protection: R63; bears with nothing).
6. Before the first tank death, a hard pull: Chain Lightning 0.90, Lightning Charge 0.73, Volley 0.32.

**Fixes in place** (round: fix — verdict):
- R1-R55 (R1-R25 phase 1 and gauntlet logistics): the user's covered ring melee Blizzard step, camp Frost Nova step and
  Blizzard escape, waiting tank swinging only after its taunt, guardian taunts off, holder first 3 s before each strike,
  healers holding magic dispels; cannot-reach step; swap within 8 yd of the tank spot; class taunts from past 8 yd held
  while he's loose; camp cone step 45° off; gauntlet healers trail 15 yd; `killing spree` held 5.5-9.0 s after the lit;
  stalled walks re-issue; waiting tank charges held; lit-orb camp cast breaks; a strike swap needs a taker at 50%+ or
  above the holder; gauntlet sight of the Rune Giant; pets off cannot-reach mobs — held.
- R26, R29, R33, R50: camp and ring walks whose jump adds a group wait for the chain (user) — partly held. Frost Nova step
  out of other groups' jump (R38) — mixed.
- R56: the Runic Smash dodge breaks casts, re-issues refused walks, holds charges; the leader steps for the Giant's
  cannot-reach flag — held. R59: no `flee` up the arena's rim, a stalled start-pack mob is sought — held.
- R57-R58, R60: `ThorimLateHolds`: from 6 stacks (a paladin 10) a late taker opens on its longest ready cooldown, else one
  elected healer external, both held while two tanks live; a missed strike starts a new late hold — held.
- R61: a bear without Survival Instincts opens on Barkskin and Frenzied Regeneration; no tank Divine Shield while two
  tanks live — held. R62: `ThorimHands`: a bear, DK or warrior in a late hold with no cooldown takes a shielded damage
  dealer's Hand of Sacrifice, else the waiting tank's; that paladin skips Avenging Wrath till then — held, deaths into
  the tail.
- R63: a second damage dealer's Hand in the hold, externals after the Hand; a balance druid's Innervate on a healer; a
  paladin tank keeps Avenging Wrath until Divine Protection is spent; Heroism once the corridor's ranged are down — held.
- R64 (manual notes): the lever bot's 10 s Opening (`ThorimIsLeverBot`); inner smash lanes, the dodge only short of the
  clearance line; a platform-held bot Thorim takes drops; no phase 2 crowd control — held (smash hits 3.2 a pull, w106
  7.7), at ~14 s more Touch → phase 2.
- R65: in the corridor packs no `set behind` or melee reach over the smash line while the latch is armed; a pack's tank
  dodges under 2 yd past the line, to 4 yd past — pending.

**Tried and rejected:**
- A whole-ring rotation off the cone; trading bearings for Blizzard (R17); a bearing threshold for the ring re-latch (R13);
  the tank anchor east; a 10-20 yd bunny lookahead (R22); a body-clearance pass for the camp cone step (R23, R47); the
  chain wait without a reach guard or with a 1.5 s cap (R26), from any jump (R29); a 10 yd ring lookahead (R27).
- Holding the holy paladin's Divine Plea off the late holds (R61): on 22% of the time, at 21 of 94 deaths.
- Shielding at the strike, before the swap (R62): the swap follows it by 0.2 s p50.
- Delaying the only Hand to the tail, or the external to the strike (R63, replayed): 0-3 alive of 16 and 18. A swap off a
  holder under 40% (R63): 39 of B's 66 surviving late holds dip there too.
- Kicking Sif's Frostbolt (not selectable); a Blizzard step inside his melee reach (R34); holding `reach melee` (R35);
  holding the waiting tank's weapon strikes (R40); a chain wait under 70% of the time left or released by a slow (R48).
- Dispelling 62338 or 62942: DispelType 0. The third tank for the bear (R54): C's is a DK, first to die in 20 of 22 A pulls.
- A smash dodge to the nearest safe-lane waypoint for bots between the lanes (R56): it pulls melee off their pack.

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
- 2026-11-29: (R44) healers put the holder first ~3 s before each strike from +88 s; (R45 Q1) keep the bear on Thorim,
  B's and C's third tank instead only if it dies first by ~+120 s; (R48 Q1) healers dispel Sif's slow off a camp bot in
  a lit cone, once per walker per orb, after the strike heal, R45's dispel hold for the rest; (R52 Q1, no) the gauntlet
  squad keeps its burst cooldowns for phase 2; (R54 Q1) a late swap's taker opens on its longest ready survival
  cooldown, saved till then; healers put one external (Pain Suppression, Guardian Spirit, Hand of Sacrifice, Lay on
  Hands) on a holder.
- 2026-11-30: (R57 Q1) externals held from phase 2's start, tank big cooldowns blocked outside a late hold's opener; Lay
  on Hands only to a holder under 20%, the other three at once under 40%; (R58 Q1, option 1) bear, DK and warrior open
  from the ~+106 s swap, a paladin from ~+166 s; a healer's cooldown to a tank with no big one ready; the missed-strike
  hold stays; (R60 Q1, no) the healer's cooldown stays under 40% for a paladin too; (R61 Q1, option 1) from ~+106 s a
  paladin that doesn't heal puts Hand of Sacrifice on a bear, DK or warrior taking him with no big cooldown ready, on
  top of the healer's; a damage dealer shields first, the waiting tank takes it on itself; R62's Avenging Wrath hold
  stays; (window 98, yes to all) R63's second Hand and Heroism hold stay, R63 Q1 and Q2 option 1 to build (below).
- 2026-12-01 manual notes (R64): the lever takes a player's use time and stays the off-tank's under a player's lead;
  the squad ready at the gate as the pack dies; a few steps aside from the corridor's smash; no Polymorph on phase 2
  adds; no platform bot drawing Thorim into the corridor.
- 2026-12-05 (R65): win back the hard-mode time R64's Opening cast costs, keeping the bots' real 10 s cast on the lever.

**Done** (the user, 2026-11-30: "Thorim is good enough"); reopened for R64 and R65 by the notes above. No more rounds
unless the user asks.

**Answered, not built** (R63, option 1 each):
1. **Q1, hold Thorim after the last tank dies** (Open failures 3; taunts work on him): once no tank lives, a hunter's
   Distracting Shot (a 6 s taunt; he walks ~25 yd to it), then its Deterrence (5 s without a melee hit), then the second
   hunter's; a paladin with Divine Shield left uses it and taunts him (he hits the immune paladin while it lasts, as on
   Algalon by the user's Q16 answer). ~8-12 s without a death, 3-5% of his health.
2. **Q2, the holder leaves the Lightning Charge cone** (one charge in seven hits it, 13-26k from +95 s, in the last 4 s
   before 19 of 88 first tank deaths in w96-97): after that orb's Chain Lightning it steps 1-4 yd sideways inside his
   melee reach, so he only turns, and back after the discharge. Risk: he and the melee's back arc turn up to 40° for ~3 s.

## Round 65 (window 107: 30 pulls on R64, 10 a pool; w106 as baseline)

**Data:** `w107-thorim.md`, the per-pull reader output `v107/thorim/`, traces `603_208`-`603_237` (`--gauntlet`,
`--runicsmash`, `--highvictim`, `--cc`, the new `--corridor`), w106's 15 to compare. Scratch `thorim_r65/`.
**Deaths a pull:** Thorim melee 6.5, Chain Lightning 1.8, Lightning Charge 1.1, Unbalancing Strike 0.6, Volley 0.5,
Blizzard 0.4. Hard-mode clean kills A 6, B 1, C 1 of 10; 7 pulls went normal mode, all clean kills.

**R64 verdict, held:** Opening by the gauntlet tank 0.1-0.7 s after the last pack mob in 30 of 30, the gate 10.2-10.8 s
after it; damage dealers within 12 yd at the open p50 5 of 9 (expected 9), the rest in 0.4-1.7 s. `--runicsmash` 96
hits (3.2 a pull, w106 7.7), 1 death; `--highvictim` over 5 s in 2; `--cc` phase 2 0. The cost: Touch → phase 2 p50
149.3 s (135.5), normal mode 7 of 30 (1 of 15).

**Where the time went** (p50 from the gate's opening, w107 / w106): to pack 1 12.7 / 15.5, pack 1 16.1 / 16.0, to pack
2 6.7 / 5.1, pack 2 17.8 / 14.8, to the Colossus 10.9 / 12.0, Colossus 20.2 / 19.5, Giant 28.5 / ~27, Giant to phase 2
20.8 / 22.5; gate to phase 2 158.8 / 155.3. So ~10 s of the 14 is the cast (kept, the user's note) and the rest has to
come out of the corridor. The packs die at ~31-35k/s against the Colossus's 53-55k/s, damage dealers on the move 43% of
a pack fight against ~10% on him. Ruled out: Acolyte heals (0.3 landed a pull, kicks work); an earlier cast (the lever
unlocks only at the 6th pack death, core `_trashCounter >= 6`); walk speed; the balcony.

**Picked: melee ping-pong across the smash line in the pack fights.** `--corridor`: 109 short re-dodges (under 8 yd) a
pull, p50 88.5, 26-279, nearly all melee (w106 2.5). The move before them over the window: `set behind` 1,899,
`reach melee` 1,377, ending short of the line in 99.8%. 603_234: Uldmas, Uldmaw, Uldmat `reach melee` to (2224.34,
−284.68), 1.89 yd inside the line, at 0:49.8, 0:50.1, 0:50.3, each dodged back to x 2221.6 within 1.1 s, Uldmas again at
0:51.6. Root cause: R64 put waypoints 0-5 0.84 yd past the line (`ThorimCommon.cpp:26`); the tank holds its pack 0-1 yd
past it (82% of rows), the mobs 0-3 yd toward the centre, so 65% (p50, 33-97%) of the tank-held pack mob rows sit in
the band both smashes reach, and every melee walk to them crosses the line that `IsThorimRunicSmashDodgeDue`
(`ThorimColossus.cpp:229`) pulls them back over. Pulls with few re-dodges fight both packs in ~26 s, with many 37-52 s.

**Fix** (Thorim files only):
- `thorim runic smash behind hold` (any role, `Family::SetBehind`) while the latch is armed (`ThorimDefinition.cpp:252`).
- `thorim runic smash reach hold` (non-tanks, `Family::Reach`): a melee bot clear of the line keeps out of a reach whose
  stop (melee distance plus both reaches from its target) is short of it (`ThorimRunicSmashReachHeld`).
- A tank with a living gauntlet mob on it dodges only under 2 yd past the line, to 4 yd past it at the waypoint's y, cut at
  walls by `CheckCollisionAndGetValidCoords` from the waypoint, else the waypoint (`ThorimRunicSmashDodgeSpot`), so its
  mobs follow it out of the band. `MoveToLaneSpot` split from `MoveToGauntletWaypoint`, same move.
- Reader `--corridor` with tests; boss doc (Runic Colossus, What a trace answers). 10 and 25, both modes, one code path
  with or without a player in the squad.

**Points to navprobe** (the tank spot at reach 1.5, between R64's lanes and the old ones at 2237-2242 / 2212-2219): x
2238.56 left, 2218.45 right, at each lane waypoint 0-5's y. Navprobed (orchestrator): 11 of 12 on the mesh
(distToPoly 0.04-0.08); left 2 (y −294.62) is 1.04 yd off it, the mesh ending near x 2237.2 there (2.6 yd past the smash
line), where the dodge's raycast clips the spot.

**Next window should show:** `--corridor` melee short re-dodges under ~15 a pull (109), tank-held guard rows in the
band under ~25% (p50 64.5%; the review split the Acolyte out), damage dealers moving under ~25% (43%), both packs
~26-28 s together (33.9), both holds' vetoes above 0; `--runicsmash` hits at most ~3.2 a pull; Touch → phase 2 p50
~141-143 s, normal mode under 3 of 30.

**Seen, not picked:** the Rune Giant at ~38k/s for 28.5 s against the Colossus's 53k/s over 20 s; pulling pack 1 back
out of smash reach (~5 s, pack 1 only; a plan change, after this window's numbers).

**Review: the Acolyte stays in the band.** A caster, it doesn't follow the tank's deeper dodge: `--corridor` puts it
there p50 84.5% (24-100%) of its fight in w107 (603_234: pack 2's at x 2229-2231 for 20 s, healing itself 19 → 85%).
It is the gauntlet's first target (`ThorimTargets.cpp:196`), and melee spent p50 16% (4-33%) of their pack-fight
snapshots clear of the line with it as target and a reach stop inside the band, p50 16.5% more inside the band on it;
under R65's reach hold those become standing idle, the melee kicks on it included. If the packs don't speed up, the
question (a target order change): should melee take a guard the tank holds outside the band while the Acolyte stands
inside it? Recommended: yes, ranged keep it first.

**Questions:** none new; R63 Q1 and Q2 stay agreed and unbuilt (State); the review's Acolyte question above waits for
the window. **Shared code touched:** none.
