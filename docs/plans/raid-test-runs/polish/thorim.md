# Thorim polish log (25-man hard mode)

Reader: `tools/botobs/bosses/thorim.py` (`--deaths`, `--phase2`, `--blizzard`, `--chains`, `--shelters`,
`--slowdispel`, `--ringcone`, `--colossus`, `--runicsmash`, `--chainwait`, `--ringwait`, `--chaintiming`,
`--reaction`, `--frostnova`, `--spree`, `--stalled`, `--drift`, `--swings`, `--strikes`, `--holderheals`, `--takes`,
`--lateholds`, `--holds`, `--hands`, `--innervates`, `--flips`, `--gauntlet`, `--highvictim`, `--cc`, `--startpack`,
`--giantsight`, `--evade`, `--pettaunts`; the banner flags a starved server; `raidtest.py report` runs `--summary` on every
counted pull). Rounds 1-63: `history/thorim.md`.

## State

**Fight model.** The start pack dies first; Sif casts Touch of Dominion 62507 20 s after its last death, and phase 2
must start within ~151.5 s of it or she casts 62565 (normal mode: Thorim −30% health, no Sif). Phase 2 starts only on a
player's hit on him from above z 430, allowed once the Rune Giant dies. The arena squad holds the adds; the bot gauntlet
squad (12, two healers) opens the gate (from the pack's last death the lever bot casts Opening 68398 on the lever, 10 s;
R64), clears two trash packs under the Runic Smash lanes, kills the Runic Colossus (Smash 62339, 37k in a 10 yd frontal
cone), the ramp's guards and the Rune Giant, walks the balcony and hits him from `BALCONY_5`; Touch → phase 2 p50
~135-140 s, phase 1 + 5 min wipes the raid. Phase 2 (Thorim 27.19 M): tanks hold him on the tank spot (2110.75,
−252.65), the waiting tank on the off-tank spot 3.5 yd west, a swap on every landed Unbalancing Strike (instant, a 15 s
debuff; +6.3 s, then every 20 s ±0.6 s; lands on 20% of tanks at +6, 45-50% by +106, 55-65% at +126-146, 70% from +166
s); a dead tank loses its debuff (R46). Melee on a 3-slot ring (r 8.8, slots at anchor +105/+180/+255°) composed off a
lit cone ≥60° apart (R38); ranged on 6 camp spots ≥11.6 yd apart, with shelter rows from the Lightning Charge cone (lit
orb 4.5-5.3 s ahead; ±37.5°), a cone step, or the nearest exit (R48). Chain Lightning from +13 s every 15 s, p50 1.0-1.4
s after the lit, 8 targets at ×1.5 a hop (the 5th+ 30-100k), hop 8 yd, **players only**. Hard mode adds Sif, all Magic:
Volley (−50%, 4 s, every 13 s), Frostbolt (−65%, 4 s), Blizzard (−65%; on the tank spot +107-127, +147-167, +187+ s)
and Frost Nova (she lands at ~+8.5, 34.5, 60.5, 86, 112 … s, roots within 15 yd for 6 s 4.8-5.2 s later). **His
swing:** 1.5 s, each Lightning Charge stack (every 15 s from ~+16 s) +15% melee haste and damage, strikes included; only
a parried white swing hastens him further. **Taunt DR** (0x80000): 3 s, 65%, 42%, 27%, the fifth immune until 15 s
after the last aura fades; Twin Howl counts (R41). **Cannot-reach:** a failed chase path flags his chase target and he
evades every hit and taunt until a chase move dispatches or he casts Chain Lightning; phase 1 mobs too (R55-R56).
**Healer priorities:** Cleanse 51-52, the strike heal 42, Dispel Magic 40-41, the slow dispel 41, critical heals 30-37.

**Rosters.** Tanks: A paladin + DK, B warrior + bear, C paladin + bear. Healers: A holy paladin, disc, resto
shaman, resto druid; B holy paladin, disc, resto shaman, holy priest; C disc, resto shaman, holy priest, resto druid
(all in the camp; Magic dispellers A 2, B 3, C 2). Each has an enhancement shaman and a demo warlock (Felguard).

**What kills raids.** Hard mode at ilvl 226 is a race against the Lightning Charge ramp (his melee per second grows (1 +
0.15 n)²): a kill needs ~+185-215 s at 0.46-0.54 %/s, and the tanks fall first to 3 s spikes (p50 59-63k against 44-50k
health), then his melee takes the raid 30-50 s later. A raid has 4-7 tank cooldowns and externals for the five holds
from +106 to +186 s; moving them earlier (R60) moved the deaths later. The bear takes most (14.2k/s at +146 s, paladin
9.1). Since R62 a tank dies in the hold's tail (w97 p50 17.1 s in), where every cover has run out and the strike
(34-47k on a 50-59k tank) ends it. After the last tank 20-24 bots are up at 4-7% (A, C, half of B), live 17-29 s and
take only 3.5-4.5% (he walks between victims). **B against A**: same damage, no paladin to hold half of it, no resto
druid, its healers dry by +160 s.

**Compositions.** w106 (after the upstream merge, `891b80df7`, one pull per pool 16-30): clean A 5 of 5, B 2 of 5, C 3
of 5; hard mode 14 of 15; deaths a pull Thorim melee 6.1, Chain Lightning 1.7, Lightning Charge 0.9 (11-30's build 8.1,
1.8, 1.8). w99 (R63, `44b8df78f`, first two pulls a pool): hard-mode kills 18, 7, 13 of 20.

**Open failures, ranked** (w97, 63 hard pulls, 27 wipes: A 2, B 17, C 8):
1. The tail of a late hold, bare: first tank death past 12 s in B 20 of 22, C 10 of 17, A 4 of 8, the strike the blow in
   17; R63. The holder's Lightning Charge cone hits in its last 4 s before 9 (Q2).
2. The end after the last tank (Q1): B 5 of 17 and C 5 of 8 wipes end under 3%, A's two under 3%.
3. B's healers dry: two or more at 3% mana or less at 15 of its 22 first tank deaths; R63.
4. Holds from +186 s: dead A 4 of 14, B 1 of 3, C 6 of 9 (paladins without Divine Protection: R63; bears with nothing).
5. Before the first tank death, a hard pull: Chain Lightning 0.90, Lightning Charge 0.73, Volley 0.32.
6. Healers dead before +106 s: 6 pulls, 5 kills; in the gauntlet 2. The late gauntlet: normal in 2 of 65, w106 1 of 15;
   R64's 10 s lever cast adds to it.

**Fixes in place** (round: fix — verdict):
- R1-R55 (R1-R25 phase 1 and gauntlet logistics): cannot-reach step; covered ring melee Blizzard step (user); swap within
  8 yd of the tank spot; class taunts from past 8 yd held while he's loose; camp cone step 45° off; gauntlet healers trail
  15 yd; `killing spree` held 5.5-9.0 s after the lit; stalled walks re-issue; waiting tank charges held; lit-orb camp cast
  breaks; camp Frost Nova step and Blizzard escape (user); the waiting tank swings only after its taunt (user); guardian
  taunts off (user); holder first 3 s before each strike (user); healers hold magic dispels (user); a strike swap needs a
  taker at 50%+ or above the holder; gauntlet sight of the Rune Giant; pets off cannot-reach mobs — held.
- R26, R29, R33, R50: camp and ring walks whose jump adds a group wait for the chain (user) — partly held. Frost Nova step
  out of other groups' jump (R38) — mixed.
- R56: the Runic Smash dodge breaks casts, re-issues refused walks, holds charges; the leader steps for the Giant's
  cannot-reach flag — held. R59: no `flee` up the arena's rim, a stalled start-pack mob is sought — held.
- R57-R58, R60: `ThorimLateHolds`: from 6 stacks (a paladin 10) a late taker opens on its longest ready cooldown, else one
  elected healer external, both held while two tanks live; a missed strike starts a new late hold — held.
- R61: a bear without Survival Instincts opens on Barkskin and Frenzied Regeneration; no tank Divine Shield while two
  tanks live — held. R62 (R61 Q1): `ThorimHands`: a bear, DK or warrior in a late hold with no cooldown of its own takes
  a Hand of Sacrifice from a shielded damage dealer, else the waiting tank; kept off Avenging Wrath till then — held,
  deaths moved into the tail.
- R63: a second Hand in the hold from a second damage dealer, externals after the Hand; a balance druid's Innervate on a
  healer; a paladin tank keeps Avenging Wrath until Divine Protection is spent; Heroism once the corridor's ranged are
  down — held (w99, the manual pulls).
- R64 (manual notes): a bot's lever cast (`ThorimIsLeverBot`, Opening's 10 s); inner smash lanes, the dodge only short
  of the clearance line; a platform-held bot Thorim takes drops; no class crowd control in phase 2 — pending.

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
- 2026-11-29: (R44) healers put the holder first ~3 s before each strike from +88 s on; (R45 Q1) keep the bear on
  Thorim, B's and C's third tank instead only if it dies first by ~+120 s; (R48 Q1) healers dispel Sif's
  slow off a camp bot in a lit cone, once per walker per orb, after the strike heal, R45's dispel hold stays for the
  rest; (R52 Q1, no) the gauntlet squad keeps its burst cooldowns for phase 2; (R54 Q1) a late swap's taker opens on its
  longest ready survival cooldown, saved till then; healers put one external on a holder (Pain Suppression, Guardian
  Spirit, Hand of Sacrifice, Lay on Hands).
- 2026-11-30: (R57 Q1) the externals held from phase 2's start, tank big cooldowns blocked outside a late hold's opener;
  Lay on Hands only to a holder under 20%, the other three at once under 40%; (R58 Q1, option 1) bear, DK and warrior
  open from the ~+106 s swap, a paladin from ~+166 s; a healer's cooldown to a tank with no big one ready; the
  missed-strike hold stays; (R60 Q1, no) the healer's cooldown stays under 40% for a paladin too; (R61 Q1, option 1,
  built R62) from ~+106 s one paladin that doesn't heal puts Hand of Sacrifice on a bear, DK or warrior that takes him
  with no big cooldown ready, on top of the healer's; a damage dealer shields first, the waiting tank takes it on
  itself; R62's paladin held off Avenging Wrath once a tank is bare stays; (window 98's batch, yes to all) R63's second
  Hand of Sacrifice in the same hold and its Heroism hold stay, R63 Q1 and Q2 option 1 to build (texts below).
- 2026-12-01 manual notes (R64): the lever takes a player's use time and stays the off-tank's under a player's lead;
  the squad ready at the gate as the pack dies; a few steps aside from the corridor's smash; no Polymorph on phase 2
  adds; no platform bot drawing Thorim into the corridor.

**Done** (the user, 2026-11-30: "Thorim is good enough"); the 2026-12-01 manual notes reopened it for R64 only. No more
rounds unless the user asks.

**Answered, not built** (R63, option 1 each):
1. **Q1, hold Thorim after the last tank dies** (Open failures 2; taunts work on him): once no tank is alive, a hunter
   fires Distracting Shot (a 6 s taunt; he walks ~25 yd to it), then uses Deterrence (5 s without a melee hit); then the
   second hunter; a paladin that still has Divine Shield uses it and taunts him (he hits the immune paladin while the
   taunt lasts, as on Algalon by the user's Q16 answer). About 8-12 s without a death, 3-5% of his health.
2. **Q2, the holder leaves the Lightning Charge cone** (hit in one of seven charges, 13-26k from +95 s, in the last 4 s
   before 19 of 88 first tank deaths in w96-97): after that orb's Chain Lightning the holder steps 1-4 yd sideways inside
   his melee reach, so he only turns, and back after the discharge. Risk: he turns up to 40° for ~3 s and the melee's
   back arc with him.

## Round 64 (the user's manual raid of 2026-12-01 on fork `5288814be`; w106 after the merge as baseline)

**Data:** `603_1_thorim_1796134889` (P1, wipe), `…1796137611` (P2, stopped in normal mode), `…1796137978` (P3, kill), a
real player (Deathsong, melee) in each; window 106's report (15 bot-only pulls, `891b80df7`). Scratch `thorim_r64/`.
**Deaths:** P1 31 (Thorim melee 20, Lightning Charge 8, Chain Lightning 2, Volley 1; first tank +188.6 s), P2 1, P3 3
(Lightning Charge 2, Frostbolt 1). **After the merge:** w106 (State, Compositions) shows nothing the merge broke.
**R63, where shown:** Innervates on a healer by a ranged damage dealer (P1, P3); Heroism +18.9 s with the corridor's
ranged down +18.4 (P3) — held. P1's one bare hold (+187.5 s): the elected paladin cast no Hand, the holder died 1.1 s
later; seen once.

**The notes, all built** (none left a real choice open):
1. *Off-tank didn't use the lever* (P2). A player at the gate leads (`HumanInGauntlet`), and the lever was the bot
   leader's (`ThorimLeverWaiting`, `IsThorimLeverDue`, `UpdateThorimGauntletLead`): no bot went. The player cast
   Opening 15.2 s after the last pack mob; Touch → phase 2 167.3 s, normal mode. Fix: `ThorimIsLeverBot` (the leader
   pick without players) waits, casts and latches; the pack seek skips it.
2. *Instant lever.* GO 194264 (lock 1845) opens with 68398 Opening: 10 s, 5 yd, broken by moving or damage; P2's
   player cast it (`cast` row, ct 10000). Bots sent `CMSG_GAMEOBJ_USE`: the gate opened 0.0-0.7 s after the last pack
   mob in all 17 bot-led pulls (P1, P3, w106). Fix: the lever bot stops and casts 68398 on it; the latch notes the open.
3. *Thorim on Mindflay* (P1). He took Mindflay (ranged, platform hold (2138, −296, 438.2)) at +2.8 s and walked to
   (2219, −290) in the corridor, 115 yd off the tank spot, for 24 s while `ThorimBalconyHoldSpot` kept the priest up.
   Fix: the hold releases Thorim's victim (`thorim.openingreleased`), which jumps down. His first victim up there was a
   melee or tank (no hold) in 70 of 72 bot pulls.
4. *Polymorph in phase 2.* P3: two mages cast 38 on one Dark Rune Warbringer from +7 to +54 s (P2 2). Fix:
   `thorim phase 2 cc hold` (Role::Any, the class `cc` casts). Phase 1's 9-24 a pull stay: the note names phase 2.
5. *Squad ready at the gate.* Its damage dealers reached 12 yd of the gate 2.8-8.1 s after it opened (P1, P3), 3.4-7.4
   in w106: the 10 s cast now covers that walk. Leaving the pack earlier would slow its last kills; nothing more built.
6. *Smash dodge across the room.* 62465: 10 yd round each bunny plus reach (11.3 yd 2D max over 605 hits). Innermost
   bunnies x 2222.06 (Left Hand) and 2234.95 (Right Hand): the centre line takes both, so the least step ends at x ≥
   2234.56 or ≤ 2222.45. The lanes sat at x 2237-2242 / 2212-2219 (swap 23-30 yd) and the dodge ran until a lane
   radius. Fix: `ThorimClearOfRunicSmash` (x past the row by 10 + reach + 1) gates the dodge; waypoints 0-5 move onto
   their own row's inner bunny column, x 2235.4 / 2221.6 (swap ~14 yd); the last pair stays.

**Cost:** the cast holds the gauntlet ~5-10 s (the leader used to move 0.1-1.9 s after the open, the squad 3-8 s
behind). w106's Touch → phase 2 margins: −7.5 to 29.1 s, p50 14.5; its 1.3, 6.9 and 8.3 s pulls would likely go normal.
The note asks for the use time, so it is built as asked.

**Fix** (Thorim files only): ThorimGauntlet.cpp/.h, ThorimActions.cpp, ThorimStartPack.cpp, ThorimOpening.cpp,
ThorimColossus.cpp, ThorimCommon.cpp/.h, ThorimState.cpp/.h (`ThorimNoteLeverPulled` gone), ThorimDefinition.cpp.
Reader: `--gauntlet` Opening casts and the squad at the gate, `--highvictim`, `--cc`; tests; boss doc. 10 and 25, both
modes, one code path with a real player (he only takes the lead; the lever stays a bot's).

**Points to navprobe** (lane waypoints 0-5; z 412.17548 for 0-1, 412.1348 for 2-5, right 2 at 412.13434; each on the x
of a hand bunny column, bunnies every ~14 yd of y):
- left: (2235.4, −265.08844), (2235.4, −275.81122), (2235.4, −294.62448), (2235.4, −310.15308), (2235.4, −318.66003),
  (2235.4, −329.0533)
- right: (2221.6, −264.77167), (2221.6, −275.85248), (2221.6, −295.01193), (2221.6, −307.44992), (2221.6, −318.20795),
  (2221.6, −328.0144)

**Next window should show:** `--gauntlet` an Opening by the gauntlet tank 0-5 s after the last pack mob, the gate ~10 s
later with 9 of 9 damage dealers within 12 yd; Touch → phase 2 p50 within ~10 s of w106's 135.5; `--runicsmash` hits
and deaths no higher than w106's; `--highvictim` longest under 5 s; `--cc` phase 2 at 0.

**Questions:** none new; R63 Q1 and Q2 stay agreed and unbuilt (State). **Shared code touched:** none.
