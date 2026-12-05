# Thorim polish log (25-man hard mode)

Reader: `tools/botobs/bosses/thorim.py` (`--help` lists its sections; the banner flags a starved server;
`raidtest.py report` runs `--summary` on every counted pull). Rounds 1-66: `history/thorim.md`.

## State

**Fight model.** The start pack dies first; Sif casts Touch of Dominion 62507 20 s after its last death, and phase 2
must start within ~151.5 s of it or she casts 62565 (normal mode: Thorim −30% health, no Sif). Phase 2 starts on a
player's hit on him from above z 430, once the Rune Giant is dead. The arena squad holds the adds; the bot gauntlet
squad (12, two healers) opens the gate (the lever bot's 10 s Opening 68398 from the pack's last death), clears two
trash packs under the Runic Smash lanes, kills the Runic Colossus (Smash 62339, 37k in a 10 yd frontal cone), the ramp's
guards and the Rune Giant, walks the balcony and hits him from `BALCONY_5`; Touch → phase 2 p50 135.5 s (w106), 149.3
(w107, R64's cast), 148.7 (w108), 144.4 (w109); the Colossus dies in 16-19 s before Runic Barrier, 28-32 s if it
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

**Compositions.** w109 (R66, 10 pulls a pool): clean A 6, B 3, C 8, at hard mode A 5, B 1, C 1; normal mode 10
(A 1, B 2, C 7, kills with 0-2 deaths); hard wipes B 6 of 8, A 2, C 1; deaths a pull Thorim melee 6.5, Chain
Lightning 1.4, Lightning Charge 1.1. Hard clean A/B/C, normal: w108 7/0/1, 14; w107 6/1/1, 7.

**Open failures, ranked** (gauntlet w109; the rest w97: 63 hard pulls, 27 wipes, A 2, B 17, C 8):
1. The late gauntlet, 3-58 s late: an early Runic Barrier (+8-13 s, 6 of 10); a fortified Honor Guard (R66 Q1); the
   lead's Colossus walk against the smash dodge (47 s in one, R67); Acolyte packs with many re-dodges.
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
  (`ThorimLeadShortOfPullLine`) — pending.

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

**Done** (the user, 2026-11-30: "Thorim is good enough"); reopened for R64-R67 by the notes above; no other rounds
unless asked. **Open, R66 Q1 (with the user; don't build):** the leader walks the upper Iron Honor Guard and the
Acolyte to the Giant, whose Runic Fortification (+100% health, +50% haste) catches a guard in 17 of 30 (w109: +234k,
Giant dead +9 s later). Option 1 (recommended): he stops at the hold spot while a ramp add targets him, the squad
kills them (Acolyte, then guard), he pulls the Giant then, at the latest ~12 s after the last guard engaged. Option
2: keep the walk.

**Answered, not built** (R63, option 1 each; Thorim done since):
1. **Q1, hold Thorim after the last tank** (Open failures 3): a hunter's Distracting Shot (6 s), its Deterrence (5 s),
   the second hunter's; a paladin with Divine Shield left uses it and taunts. ~8-12 s, 3-5% of him.
2. **Q2, the holder leaves the Lightning Charge cone** (Open failures 2): after that orb's Chain Lightning it steps 1-4
   yd aside within his reach, back after the discharge; he and the melee's back arc turn up to 40° for ~3 s.

## Round 67 (window 109: 30 pulls on R66, 10 a pool; w108 as baseline)

**Data:** `w109-thorim.md`, the per-pull `--gauntlet --corridor` output `v109/thorim/` (and `v108/`), traces
`603_110`-`603_139` (`--evade`, `--runicsmash`, `--ramp`), `postmortem.py --bot` on each pull's lead. Scratch
`thorim_r67/`. **Deaths a pull:** Thorim melee 6.5, Chain Lightning 1.4, Lightning Charge 1.1, Unbalancing Strike 0.6,
Volley 0.6, Blizzard 0.5, Frostbolt 0.3. Hard-mode clean kills A 5, B 1, C 1; normal mode 10 of 30 (A 1, B 2, C 7), all
kills with 0-2 deaths. B wiped 6 of its 8 hard pulls (w108 4 of 6: the same rate, more of them reached hard mode); A's
two wipes lost two healers to Chain Lightning by +42 s (uld4) or melee and ranged at 3:53 (uld28).

**R66 verdict: held.** Melee standing off the Acolyte ≤ 10 bot-s in 59 of 60 packs (max 13.9); packs over 25 s 1 of
60 (8); pack p50 14.4 / 15.5 s (15.4 / 16.7); `--evade` no corridor mob, only arena Commoners; `--runicsmash` 3.5 hits a
pull (1.4), no death, 11 of them one landing in 603_115; Touch → phase 2 p50 144.4 s (148.7), hard mode 20 of 30 (16),
C 3 of 10 (5+ expected).
**The re-dodges are R66's.** Short re-dodges p50 31 a pull (7), max 165; the move before them is `reach melee` in
93% (1,111 of 1,194): melee reach the Acolyte inside the band and the dodge takes them back, as R66 meant.
603_115's cat: `reach melee` to (2224.7, −291.9), 2.3 yd inside the line, dodged to (2221.6, −295.0) every ~0.7 s from
1:03.8 to 1:09.8. Pulls with 30+ have both packs p50 32.1 s against 27.7, mostly C (five melee in its squad, A and B
four), but long packs also collect more of them.

**Where the 10 late pulls went** (3-58 s past 150 s): an early Runic Barrier on the Colossus in 6. Scratch
`colossus.py`: without it he dies in 16.4-19.2 s; landing +9.0-11.4 s in at 50-68% he takes 27.9-32.2 s (115, 118,
119, 126, 133, 134, 138; 119 still made hard mode); core `EVENT_RC_RUNIC_BARRIER` 10-24 s after the engage, -51%
damage, no dispel. Then a fortified guard at the Giant (17 of 30, Giant dead +53.7 s after the Colossus against +44.7; 131's
Giant 46.6 s), and 603_123 (below, 58.5 s late).

**Picked: the lead's Colossus walk against the smash dodge** (603_123, uld27 C). Pack 2 died at 1:35.0 and the lead
(Ulecab, bear) engaged the Colossus at 2:28.4, 53.4 s later (others 5.3-15.7 s): 19 lead walks and 17 smash dodges.
At 1:23.2, mid-pack, `ThorimGauntletLeaderFighting` read false for a moment and the lead step walked him to the pull
line (2237.2, −360.5), so `AdvanceThorimGauntletLead` (`ThorimGauntlet.cpp:374`) set `leadNext` 7; `reach melee`
took him back to the pack at y −324..−345. Once it died, `ThorimGauntletLeadColossus` (`:438`) walked him straight at
the 29 yd stop, (2232.07, −357.36), then (2224.06, −356.41) once the right lane turned safe: both inside the band.
Still within waypoint 5's 10 yd radius, `IsThorimRunicSmashDodgeDue` (`ThorimColossus.cpp:229`) sent him back to it,
(2235.4, −329.05) / (2221.6, −328.01): y −329 ↔ −338 every ~2.5 s until he slipped past y −338 at 2:22. The lead
planned a leg across the hazard the dodge owns. Seen once in 60 pulls (w108-w109); the others' leads dodged 0-3 times.

**Fix** (Thorim files only): `ThorimLeadShortOfPullLine` — while the smash latch is armed, a lead past the last
waypoint but north of its 2 yd radius walks the safe lane to that waypoint first (`ThorimGauntletLeadStep`), and
`ThorimGauntletLeadColossus` waits until he is there. Both lanes' pull-line waypoints stand clear of the band, so the
leg never crosses it. Reader: `--gauntlet` prints the Colossus engage after the last corridor pack with the bot lead's
walks and smash dodges (tests). Boss doc: the Walk paragraph, What a trace answers. 10 and 25, both modes; a player
leading is never moved (the lead step is the bot lead's only). No new coordinate.

**Next window should show:** `--gauntlet` the Colossus engaged ≤ ~16 s after the last corridor pack in every pull,
the lead's smash dodges ≤ 3; the rest as w109 (Barrier RNG and Q1 set the late pulls).

**Seen, not picked:** the Acolyte re-dodges (a dodge only during the cast for melee on it, or melee on a guard outside
the band, would be plan changes; packs are the fastest yet); the Giant → phase 2 walk, p50 21.1 s, is ~185 yd of
travel (doors +6-9 s, `BALCONY_4` ~+16-18 s, the first hit from 25-33 yd); only a plan change cuts it (fighting
him where he stands, against the user's walk-down, or leaving before he dies).

**Questions:** none new; R66 Q1 stays open (State). **Shared code touched:** none.
