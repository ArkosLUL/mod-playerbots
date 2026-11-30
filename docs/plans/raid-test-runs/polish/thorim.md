# Thorim polish log (25-man hard mode)

Reader: `tools/botobs/bosses/thorim.py` (`--deaths`, `--phase2`, `--blizzard`, `--chains`, `--shelters`,
`--slowdispel`, `--ringcone`, `--colossus`, `--runicsmash`, `--chainwait`, `--ringwait`, `--chaintiming`,
`--reaction`, `--frostnova`, `--spree`, `--stalled`, `--drift`, `--swings`, `--strikes`, `--holderheals`, `--takes`,
`--lateholds`, `--holds`, `--hands`, `--flips`, `--gauntlet`, `--startpack`, `--giantsight`, `--evade`, `--pettaunts`; the banner flags a
starved server; `raidtest.py report` runs `--summary` on every counted pull). Rounds 1-61: `history/thorim.md`.

## State

**Fight model.** The start pack (a mock fight in the arena) dies first; Sif casts Touch of Dominion 62507 20 s after
its last death (the lever goes at that death), and phase 2 must start within ~151.5 s of it or she casts 62565
(normal mode: Thorim −30% health, no Sif). Phase 2 starts only on a player's hit
on Thorim from above z 430, allowed once the Rune Giant dies. The arena squad holds the adds; the bot gauntlet squad
(12, two healers) pulls the lever, clears the corridor's two trash packs under the Runic Smash lanes (5 s cast every
8 s, ~9-10k a hit; the dodge takes the other lane), kills the Runic Colossus (tanked ~4.4 yd
south of him; Smash 62339, 3 s cast, 37k in a 10 yd frontal cone; Runic Barrier −51% damage taken for 20 s, 10-24 s
after the engage), the ramp's Honor Guards and Acolyte and the Rune Giant (held at (2187.79, −432.78); Stomp knocks
back 10 yd round him every 8 s), walks the balcony and hits him from `BALCONY_5`; Touch → phase 2 p50 ~135-140 s.
No phase 2 by phase 1 + 5 min wipes the raid to the Lightning Orb. Phase 2 (Thorim 27.19 M): tanks hold him on the
tank spot (2110.75, −252.65), the waiting tank on the off-tank spot (2107.25, −252.65), a swap on every Unbalancing
Strike (instant, a 15 s debuff; +6.3 s, then every 20 s ±0.6 s); a dead tank loses its debuff (R46). Melee on a
3-slot ring (r 8.8, slots at anchor +105/+180/+255°, his melee range 9.08) composed off a lit cone ≥60° apart (R38);
ranged on 6 camp spots ≥11.6 yd apart, with shelter rows from the Lightning Charge cone (lit orb 4.5-5.3 s ahead;
±37.5°), a cone step, or the nearest cone exit (R48); a camp bot mid-cast runs no AI until the cast ends. Tanks avoid half
the strikes to +106 s and at +146 s, one in ten at +126 and +166 s; an avoided one swaps nobody. Chain
Lightning from +13 s every 15 s, landing p50 1.0-1.4 s after the lit, 8 targets at ×1.5 a hop (the 5th+ 30-100k), hop
8 yd, **players only**. Hard mode adds Sif: Volley (−50%, 4 s, every 13 s), Frostbolt (−65%,
4 s), Blizzard (−65% zones along a bunny walking ~7 yd/s; on the tank spot +107-127, +147-167, +187+ s) and Frost Nova
(she lands at ~+8.5, 34.5, 60.5, 86, 112 … s, roots within 15 yd (exact 3D) for 6 s 4.8-5.2 s later, so the +112 root
lands 1 s into the +116 orb's warning; all four Magic). **His swing:** 1.5 s, each Lightning Charge stack
(every 15 s from ~+16 s) +15% melee haste and damage,
strikes included; only a parried white swing hastens him further. **Taunt DR** (0x80000): 3 s, 65%, 42%, 27%, the
fifth immune until 15 s after the last aura fades; Twin Howl counts (R41). **Cannot-reach:** a failed chase path
flags his chase target and he evades every hit and taunt until a chase move dispatches or he casts Chain Lightning;
phase 1 mobs too: the Giant on his tank after a Stomp, corridor guards on a pet (R55-R56). **Healer priorities:**
Cleanse 51-52, the strike heal 42, Dispel Magic 40-41 and the slow dispel 41, critical heals 30-37.

**Rosters.** Tanks: A paladin + DK, B warrior + bear, C paladin + bear. Healers: A holy paladin, disc, resto
shaman, resto druid; B holy paladin, disc, resto shaman, holy priest; C disc, resto shaman, holy priest, resto druid
(all in the camp; Magic dispellers A 2, B 3, C 2). Each has an enhancement shaman and a demo warlock (Felguard).

**What kills raids.** Hard mode at ilvl 226 is a race against the Lightning Charge ramp (his melee per second grows
(1 + 0.15 n)²): a kill needs ~+185-215 s at 0.46-0.54 %/s, and the tanks fall first to 3 s spikes (p50 59-63k against
44-50k health), then his melee takes the raid 30-50 s later. A raid has 4-7 tank cooldowns and externals for the five
holds from +106 to +186 s; moving them earlier (R60) moved the deaths later. The bear takes most (w90-93, +146 s:
14.2k/s, warrior 10.6, DK 10.5, paladin 9.1; dead in that hold 24 of 53, 4 of 19, 7 of 27, 4 of 53). Wipes end at p50 A
6, B 10, C 8%: ten more seconds kill. **B against A**: same damage, no paladin to hold half of it, no resto druid, its
healers dry by +180 s (the disc by +120).

**Compositions** (w93 jobs 2 and 5, build `59d5574f9`, R58-R60, 68 pulls): hard-mode kills A 13
of 21, B 6 of 25 (1 normal), C 12 of 22 (3 normal).

**Open failures, ranked** (w93, 64 hard pulls, 33 wipes: A 8, B 18, C 7):
1. The bear's second late hold (+146 or +166 s): first tank death in 23 of B's and C's 43 pulls, 13 wiped; R61, R62.
2. The paladin tank's Divine Shield while holding him: 9 of A's and C's 40 pulls, 6 wiped; R61.
3. Healers dead before +106 s: 11 pulls, 3 kills. Six in the gauntlet (Colossus Smash 3), all wiped: next pick.
4. The strike ending a hold: 13 of 59 first tank deaths, three at +127 s on a covered tank of B, five at +167 s in C.
5. The DK's holds from +146 s: 15 of A's 17 first tank deaths (7 with nothing left: R62).
6. Before the first tank death, a hard pull: Chain Lightning 0.84, Lightning Charge 0.38, Volley 0.34.
7. The late gauntlet: normal in 4 of 68.

**Fixes in place** (round: fix — verdict):
- R1-R55 (R1-R25 phase 1 and gauntlet logistics): `RingBodyBridgesChain`, `RelatchRingAnchor`, cannot-reach step; covered
  ring melee Blizzard step (user); swap within 8 yd of the tank spot; class taunts from past
  8 yd held while he's loose; camp cone step 45° off; gauntlet healers trail 15 yd; `killing spree` held 5.5-9.0 s after the
  lit; stalled walks re-issue; waiting tank charges held; lit-orb camp cast breaks; ring side slots ±105°; camp Frost Nova
  step (user), its walk back and Blizzard escape; the waiting tank swings only after its taunt (user); guardian taunts off
  (user); holder first 3 s before each strike from +85 s (user); healers hold magic dispels, but for walkers in the lit
  cone (user); a strike swap needs a taker at 50%+ or above the holder; gauntlet sight of the Rune Giant; pets off
  cannot-reach mobs — held.
- R26, R29, R33, R50: camp and ring walks whose jump adds a group wait for the chain (user), capped at the predicted cast
  + 0.5 s — partly held. Frost Nova step out of other groups' jump (R38) — mixed.
- R56: the Runic Smash dodge breaks casts, re-issues refused walks, holds charges; the leader steps for the Giant's
  cannot-reach flag — held.
- R57-R58 (R54 Q1): `ThorimLateHolds`: a late taker opens on its longest ready cooldown, one elected healer external, both
  held while two tanks live; a missed strike starts a new late hold — held.
- R59: no `flee` up the arena's rim, a bot on it jumps down, a stalled start-pack mob is sought — held.
- R60 (R58 Q1): late holds from 6 stacks, a paladin's own from 10; the external to a holder with none ready — the
  +106 s hold held, no more kills, A worse in part by it.
- R61: a bear without Survival Instincts opens on Barkskin and Frenzied Regeneration; no tank Divine
  Shield while two tanks live — pending (not pulled).
- R62 (R61 Q1): `ThorimHands`: a bear, DK or warrior in a late hold with no cooldown of its own takes a Hand of
  Sacrifice from a shielded damage dealer, else the waiting tank; one of them kept off Avenging Wrath — pending.

**Tried and rejected:**
- A whole-ring rotation off the cone; trading bearings for Blizzard (R17); a bearing threshold for the ring re-latch (R13);
  the tank anchor east; a 10-20 yd bunny lookahead (R22).
- A body-clearance first pass for the camp cone step (R23, R47).
- The chain wait without a reach guard or with a fixed 1.5 s cap (R26); the ring step on its own side of the bunny's
  path, a 10 yd ring lookahead (R27); the ring chain wait from any jump (R29).
- Holding the holy paladin's Divine Plea off the late holds (R61): on 22% of the time, at 21 of 94 deaths.
- Shielding at the strike, before the swap (R62): the swap follows it by 0.2 s p50. A second Hand in one hold (R62,
  replayed): 3 more of 38 alive, and the next hold left without.
- Kicking Sif's Frostbolt (`UNIT_FLAG_NOT_SELECTABLE`, R34); a Blizzard step inside his melee reach (R34); holding
  `reach melee` (R35); holding the waiting tank's weapon strikes (R40).
- R48 replays: a cone reach letting a slow lapse; a chain wait only under 70% of the time left or released by a slow.
- Dispelling 62338 (Colossus) or 62942 (Giant): DispelType 0.
- The third tank for the bear (R54): C's is a DK, first to die in 20 of 22 A pulls.
- A smash dodge to the nearest safe-lane waypoint for bots between the lanes (R56): it pulls melee off their pack.

**User answers in force:**
- 2026-11-22/24: hold the arena group at the drop until Thorim is in combat; only the waiting tank stands on the
  off-tank spot and it does not step out of Blizzard; covered ring melee step out and walk back, `avoid aoe` off them;
  no balcony runner; the gauntlet tank waits at the lever and pulls the Colossus from his 30 yd stop, the Giant walked
  down to ~15 yd of the add fight, one more lane waypoint near y −360.
- Bot tanks spend defensives from their class triggers only, but for the late holds (R54 Q1 below).
- 2026-11-25 (orb 0 from 11-29): camp walks for orbs 0-2 past another slot's body wait for the chain if the row or cone
  step stays in reach; ring walks and steps under the lit orb ending in another group's jump (R50: or from one, adding a
  group) wait for the predicted cast.
- 2026-11-26 (twice): keep 4 healers; don't ask again without something new.
- 2026-11-27: the ring's side slots at anchor ±105°; camp and healers within 16 yd of Sif's landing walk to 16+ yd
  before her Frost Nova, ring melee and tanks stay.
- 2026-11-28: the waiting tank holds only its auto-attack on Thorim until its taunt lands.
- 2026-11-28: polished at 8 of 10 hard-mode kills per composition on one build, whatever the deaths.
- 2026-11-29 (R44): healers put the holder first ~3 s before each strike from +88 s on.
- 2026-11-29 (R45 Q1): keep the bear on Thorim; B's and C's third tank instead only if the bear still dies first by
  ~+120 s (R60's window: p50 +165 s, so it stays).
- 2026-11-29 (R48 Q1): healers dispel Sif's slow off a camp bot in a lit cone during the 5 s warning, once per walker per
  orb, after the strike heal; R45's dispel hold stays for the rest.
- 2026-11-29 (R52 Q1, no): the gauntlet squad keeps its burst cooldowns for phase 2.
- 2026-11-29 (R54 Q1, yes; built R57): a late swap's taker opens on its longest ready survival cooldown, saved till
  then; healers put one external on a holder (Pain Suppression, Guardian Spirit, Hand of Sacrifice, Lay on Hands).
- 2026-11-30 (R57 Q1, yes with one change): the externals held from phase 2's start, tank big cooldowns blocked
  outside a late hold's opener; Lay on Hands only to a holder under 20%, the other three at once under 40%.
- 2026-11-30 (R58 Q1, option 1, built R60): bear, DK and warrior open from the ~+106 s swap, a paladin from ~+166 s; a
  healer's cooldown to a tank with no big one ready, or at once to one under 40%; the missed-strike hold stays.
- 2026-11-30 (R60 Q1, no): the healer's cooldown stays under 40% for a paladin too.
- 2026-11-30 (R61 Q1, option 1, built R62): from ~+106 s one paladin that doesn't heal puts Hand of Sacrifice on a bear,
  DK or warrior that takes him with no big cooldown ready, on top of the healer's; a damage dealer shields first, the
  waiting tank takes it on itself.

**Open questions:** none.

## Round 62 (no new pulls; window 93 jobs 2 and 5 as baseline, build 59d5574f9)

**Data:** the two w93 reports, its 64 hard-mode traces (w90-91 beside them) through `--lateholds` and the new `--hands`, core
source and Spell.dbc. Scratch `thorim_r62/` (bare holds, readiness, replays, class Hands, swap delay).

**Stop rules:** not polished (A 13, B 6, C 12 of 20+). R61 is merged and not pulled: no verdict.

**Task:** build R61 Q1's answer (option 1). **Bare hold** = a late hold of a bear, DK or warrior with none of the six in
its opening: w93 63 to the first tank death (A 13, B 18, C 32), holder dead in 38 (A 7, B 14, C 17), at p50 8 s. Class
triggers put 15 Hands on them, all but one by an unshielded damage dealer, at p50 8% health.

**What the question missed: Avenging Wrath locks the shield.** `spell_pal_immunities` refuses Divine Shield under 61987, the
30 s marker Avenging Wrath leaves; damage dealers cast their second at +120-140 s, so at +146 s both of B's and C's were
locked in nearly every pull. Of w93's 60 bare holds over 2.5 s one could shield in 31 (A 7 of 13, B 7 of 17, C 17 of 30),
but for the marker in 56 (10, 17, 29). Mana never the limit (36%+).

**Rules checked in the core:** the Hand moves 30% (DBC) of what is left after Pain Suppression and the rest, so it
multiplies with the healer's, for 12 s or until the caster's max health has moved, a shielded caster's share counted and
absorbed (28.5k damage dealer, 49k tank; broken early in 19 of 60). A second caster's Hand replaces the first. 64205 on the
target refuses it. The shield's immunity suppresses its wearer on Thorim's list (`ShouldBeSuppressed`), its cast gives a
buff's threat: it can't pull him. Both are on the GCD, so the Hand lands 1.5 s after the shield.

**Replay** of the 38 deaths with R61's two on the bears (Hand at +2.5 s, 28.5k): alive where they died A 4 of 7, B 12 of 14,
C 10 of 17, against 0, 7, 8 with R61 alone; at +1 s 6, 11, 12; the waiting tank's at +0.8 s 6, -, 12.

**Fix** (Thorim files only; `Jobs/ThorimHands.*`, doc § Late holds):
- Every 250 ms elect `thorim.hand`: shielded damage dealer (6 s left), one that can shield and pay both, else a waiting
  paladin tank at 60%+ (a 3 s spike moves 18k of its 49k) with the strike 12 s+ off, so it is healed before it takes him.
  Bot paladins that don't heal only; a human's own Hand counts as the one running, a human holder gets it. Nothing under
  Berserk, on a holder struck under 2 s ago (the swap is coming), under 64205; no shield 2 s before a strike.
- One at a time: waits for a running Hand; the healers' election skips Hand of Sacrifice while one runs or is on its way
  (first 5 s), then takes it; `thorim hand party hold` keeps class Hands off meanwhile.
- `thorim hand wrath hold`: with two tanks up, from 5 stacks, once a tank but a paladin has none ready, one damage dealer
  (`thorim.handreserve`) keeps Avenging Wrath and the class Hand until he has cast. Costs at most one Avenging Wrath (~0.1%
  of Thorim) of one paladin. My reading of "casts Divine Shield first": without it B has no shield at +146 s.
- Row at `ACTION_EMERGENCY + 4`, over the Flash of Light a shielded paladin under 80% casts at 89.
- Reader: `--hands`; `--lateholds` counts a non-healer's Hand no longer as an external; tests; boss doc.
10 and 25, both modes, the same code with a real player.

**Next window should show** (`--hands`, to the first tank death; R61 comes in the same window):
- A Hand on 8 of 10 bare holds (w93 15 of 63), from a shielded damage dealer in most (0), p50 under +3.5 s; waiting tanks'
  few, in A and C only. Casters dead within 13 s: 2 or fewer. Shields with no Hand: 1 in 10 or fewer.
- Holder dead in a bare hold with a Hand under 35% (w93 all bare holds 60%); DK's third hold in A included.
- `thorim.handreserve` in every pull with a bare hold; Avenging Wraths by damage dealers from 5 stacks down from A 19, B 40,
  C 35 by about one in a pull of B and C; Thorim's health per second to the first tank death not below w93's.
- Kills as R61's round says; B's over 6 of 20 first.

**Seen, not picked:** gauntlet healers dead; class `protect party member` Hands at under 10%, unshielded, outside bare holds
(of 64 in w90-93's 185 pulls from +76 s 18 were on a covered holder; 21 of the 64 holders died within 5 s).

**Questions:** none. **Shared code touched:** none.
