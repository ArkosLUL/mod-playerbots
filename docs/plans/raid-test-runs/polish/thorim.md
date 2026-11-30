# Thorim polish log (25-man hard mode)

Reader: `tools/botobs/bosses/thorim.py` (`--deaths`, `--phase2`, `--blizzard`, `--chains`, `--shelters`,
`--slowdispel`, `--ringcone`, `--colossus`, `--runicsmash`, `--chainwait`, `--ringwait`, `--chaintiming`,
`--reaction`, `--frostnova`, `--spree`, `--stalled`, `--drift`, `--swings`, `--strikes`, `--holderheals`, `--takes`,
`--lateholds`, `--holds`, `--flips`, `--gauntlet`, `--startpack`, `--giantsight`, `--evade`, `--pettaunts`; the banner flags a
starved server; `raidtest.py report` runs `--summary` on every counted pull). Rounds 1-60: `history/thorim.md`.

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
44-50k health), then his melee takes the raid 30-50 s later. A raid has 4-7 tank cooldowns and externals
for the five holds from +106 to +186 s; moving them earlier (R60) moved the deaths later. The bear takes most (w90-93, +146 s: 14.2k/s,
warrior 10.6, DK 10.5, paladin 9.1; dead in that hold 24 of 53, 4 of 19, 7 of 27, 4 of 53). Wipes end at p50 A 6, B 10,
C 8%: ten more seconds kill. **B against A**: same damage, no paladin to hold half of it, no resto druid, its healers dry
by +180 s (the disc by +120).

**Compositions** (w93 jobs 2 and 5, build `59d5574f9`, R58-R60, 68 pulls): hard-mode kills A 13
of 21, B 6 of 25 (1 normal), C 12 of 22 (3 normal); w91 (R56-R58, 66) 18 of 20, 4 of 23, 8 of 23.

**Open failures, ranked** (w93, 64 hard pulls, 33 wipes: A 8, B 18, C 7):
1. The bear's second late hold (+146 or +166 s): first tank death in 23 of B's and C's 43 pulls, 13 wiped; R61.
2. The paladin tank's Divine Shield while holding him: 9 of A's and C's 40 pulls, 6 wiped; R61.
3. Healers dead before +106 s: 11 pulls, 3 kills. Six in the gauntlet (Colossus Smash 3), all wiped: next pick.
4. The strike ending a hold: 13 of 59 first tank deaths, three at +127 s on a covered tank of B, five at +167 s in C.
5. The DK's holds from +146 s: 15 of A's 17 first tank deaths.
6. Before the first tank death, a hard pull: Chain Lightning 0.84, Lightning Charge 0.38, Volley 0.34.
7. The late gauntlet: normal in 4 of 68.

**Fixes in place** (round: fix — verdict):
- R1-R55 (R1-R25 phase 1 and gauntlet logistics): `RingBodyBridgesChain`, `RelatchRingAnchor`, cannot-reach step; covered
  ring melee step out of Blizzard, `avoid aoe` off them (user); swap within 8 yd of the tank spot; class taunts from past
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
  +106 s hold held, no more kills, A worse in part by it (Round 61).
- R61: a bear with Survival Instincts spent opens on Barkskin and Frenzied Regeneration; no tank Divine
  Shield while two tanks live — pending.

**Tried and rejected:**
- A whole-ring rotation off the cone; trading bearings for Blizzard (R17); a bearing threshold for the ring re-latch (R13);
  the tank anchor east (breaks 11 of 18 camp points); a 10-20 yd bunny lookahead (R22).
- A body-clearance first pass for the camp cone step (R23, R47).
- The chain wait without a reach guard or with a fixed 1.5 s cap (R26); the ring step on its own side of the bunny's
  path, a 10 yd ring lookahead (R27); the ring chain wait from any jump (R29).
- Holding the holy paladin's Divine Plea (half healing, 15 s) off the late holds (R61): on 22% of the time, at 21 of 94 deaths.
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
- 2026-11-28: polished at 8 of 10 hard-mode kills per composition on one build, whatever the deaths (`--summary`).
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

**Open questions:**
1. **R60 Q1: should a paladin tank that falls under 40% in its turn from about +106 to +126 s get a healer's cooldown?**
   By your R58 Q1 answer healers put Pain Suppression, Guardian Spirit or Hand of Sacrifice at once on any tank under 40%
   from about +106 s on. In window 93 paladins of A and C had 41 such turns: 25 got one, none died in it (windows 90-91:
   38 turns with nothing used, 31 under 40%, none died). In 5 of the 41 it used Divine Shield, which round 61 stops. A's
   paladins took half of A's 48 healer cooldowns.
   - 1 (recommended): in that turn a paladin gets it only under 20%.
   - 2: keep 40% for every tank.
2. **R61 Q1: should the paladins that don't heal also put Hand of Sacrifice on the tanks late in the fight?** It moves 30%
   of the tank's damage to the paladin for 12 s, up to the paladin's own health. Today only healers protect a tank from
   about +106 s on. A bear's second turn after that (from +146 or +166 s) killed it first in 23 of 43 pulls of B and C,
   in 16 of them with a healer's cooldown already on it. At +146 s the other paladins still had Hand of Sacrifice ready:
   A 1.9, B 1.8 and C 2.7 a pull (A one damage dealer, B and C two, and in A and C the paladin tank that waits).
   - 1 (recommended): from +106 s on, one of them casts it on a bear, death knight or warrior that takes Thorim with no
     big cooldown of its own ready, on top of the healer's cooldown. A damage dealer casts Divine Shield first, so the
     moved damage hurts nobody (it loses about 0.15% of Thorim's health in damage); the waiting tank takes it on itself.
   - 2: only the waiting paladin tank does it (A and C).
   - 3: no, healers only.

## Round 61 (window 93 jobs 2 and 5: build 59d5574f9, R58-R60)

**Data:** `window93-thorim-25n-job2.md` and `-job5.md` (session scratchpad `window93/window93/`), all 68 traces, with w91's
66 and w90's 62 as baselines, through `--startpack`, `--lateholds`, `--takes` and the new `--flips`. Scratch `thorim_r61/`
(holds by class and time, replayed bear holds, hit-by-hit holds, Divine Shields, Divine Plea, Hands ready, healer mana).

**Stop rules:** A 13 of 21, B 6 of 25, C 12 of 22 hard-mode kills: not polished. Not stuck: both picks are new.

**Deaths** (68 pulls): Thorim melee 789, Lightning Charge 133, Chain Lightning 107, Strike 58, Volley 46, Blizzard 39,
Frostbolt 34.

**R59 verdict: held.** 68 pulls: no mob or bot on the rim, no stall of 6 s, no `thorim.packseek`; `thorim rim flee hold` 19
vetoes in 5 pulls; lever p50 28.4 s (28.4), max 40.2.

**R60 verdict: the targeted hold held, the race did not gain** (`--lateholds` to the first tank death, w91 → w93):
- +106 s holds of a bear, DK or warrior opened with a cooldown 0 of 38 → 49 of 50; first tank deaths in that hold A 1 →
  1, B 7 → 3, C 2 → 1. Paladins opened at +167 s in 12 of 14. Late holds with neither A 27 of 81 → 20 of 96, B 16 of 52 →
  2 of 74, C 40 of 84 → 33 of 82 (not only paladins': bears at +146 s 5 of 12, +186 s 5 of 5).
- The deaths moved to the next holds: first tank deaths at +146-166 s A 7 → 9 of 17, B 9 → 17 of 23, C 9 → 10 of 19. Of 132
  externals 53 went at once to a tank under 40% with its own cooldown running (w91 16 of 122), 38 to paladins. At +106 and
  +126 s such a covered dip cost 3 of 36 tanks with the external and 0 of 16 without one.
- **A** 13 of 21 against 18 of 20: p 0.07 (13 of 20: 0.13), against w90 and w91 (34 of 40) 0.06; first tank death before
  +185 s 9 of 21 against 3 of 20, p 0.09: chance is not excluded, w91's A was the best of three. R60's part: the paladin's
  Divine Protection saved to 10 stacks leaves it at critical health more often, so its Divine Shield (below; w90 1, w91 5,
  w93 10 pulls of A and C), two of A's eight wipes; and its turns took 24 of A's 48 externals (w91 14 of 45), so a DK's
  +146 s hold had nothing in 3 of 13 and killed 4 (w91 1 of 10).
- **B** 6 of 24 hard pulls against 4 of 23 (p 0.7), but first tank death p50 +122 → +165 s, and wipes past 20% 6 of
  19 → 1 of 18. **C** 12 of 19 against 8 of 21 (p 0.2), first tank death p50 +186 → +167 s: its two externals are gone by
  +126 s.

**Picked 1: the bear's second late hold.** It opens with nothing. The class triggers spent its other two survival cooldowns:
Frenzied Regeneration 41 of 42 times by +80 s (`medium health`, 3 min), Barkskin on `almost full health` (40.0, 1 min): in
the opening of 9 of 35 such holds (23 dead: B 14 of 17, C 9 of 18). B uld23 (`603_144`) +167.8: eight swings in 5.5 s, 11-21k
each, Barkskin and Hand of Sacrifice on. Replaying w93's 20 deaths with nothing of its own (Barkskin's 20% for 12 s, 3% a
second for 10 s): 11 bears alive at the moment they died, at 2-64%. Frenzied Regeneration heals 18k a cast.

**Picked 2: the paladin tank's Divine Shield.** Class `critical health` (rel 90) casts it while it holds Thorim; he leaves an
immune victim: A uld10 (`603_145`) +115.0 at 24%, he goes to the DK struck 8 s before at 34%, three times by +123.0
(`--flips`); the DK opens Icebound Fortitude and Vampiric Blood in 8 s, has neither at +147.7, dies at +159.1: wiped. In
w93's 40 A and C pulls 9 such casts, 6 onto a struck tank: 3 kills, the other 31 pulls 22; w90-93 5 of 15 against 69 of
105 (p 0.02). Forbearance also ends its Divine Protection.

**Classification:** both bugs: R54 Q1 ("opens on its longest ready survival cooldown, saved till then") and R57 Q1 ("tank
big cooldowns blocked outside a late hold's opener") mean these three too; my reading.

**Fix** (Thorim files only):
- `HOLD_FALLBACKS`: a taker with none of the six ready opens on Barkskin and Frenzied Regeneration, both (latched when none
  is left); they are no cover for the external (`ThorimLateHoldOpenerFor`, `holdCovered` unchanged).
- `thorim late hold cooldown hold` also holds `frenzied regeneration` and `divine shield`; `thorim late hold barkskin hold`
  from 5 stacks (~+76 s), so it is back by +146 s.
- A human bear's call names them too (`ThorimLateHoldCallFor`).
- Reader: `--flips`; `--lateholds` and `--holds` show the two, and count Divine Shield and Frenzied Regeneration spent
  outside; tests; boss doc § Late holds, § What a trace answers.
10 and 25, both modes; nothing presses a real player's buttons.

**Next window should show** (`--lateholds`, `--flips`):
- Bears' second late holds opened on Barkskin and Frenzied Regeneration in nearly all (w93 Barkskin 9 of 35, the other 0),
  neither spent outside from +76 s; dead in that hold under 14 of 35 (23), first tank death p50 B after +175 s (+165), C
  after +180 (+167).
- `Divine Shield by a tank` 0 with two tanks up, no flip under a shield; no paladin first tank death before +146 s (0 in 40).
- Hard-mode kills: A back to 8 of 10, C over 7 of 10, B over 4 of 10. Barkskin off the +106 s hold: first deaths in it
  still A 1, B 3, C 1 or fewer.

**Seen, not picked:** gauntlet healers dead (six wipes); threat flips from +15 to +85 s onto the struck tank (38 in 64 pulls,
no death); boomkins Innervate themselves (B 17, A 11) while B's priests sit at 5%; Divine Sacrifice (Divine Guardian, 20%
for 6 s) spent on class triggers; warriors cast Enraged Regeneration 4 times in 24 pulls.

**Questions:** R61 Q1, R60 Q1 with w93's numbers (State). **Shared code touched:** none.
