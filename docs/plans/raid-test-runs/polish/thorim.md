# Thorim polish log (25-man hard mode)

Reader: `tools/botobs/bosses/thorim.py` (`--deaths`, `--phase2`, `--blizzard`, `--chains`, `--shelters`,
`--slowdispel`, `--ringcone`, `--colossus`, `--runicsmash`, `--chainwait`, `--ringwait`, `--chaintiming`,
`--reaction`, `--frostnova`, `--spree`, `--stalled`, `--drift`, `--swings`, `--strikes`, `--holderheals`, `--takes`,
`--lateholds`, `--holds`, `--hands`, `--innervates`, `--flips`, `--gauntlet`, `--startpack`, `--giantsight`, `--evade`, `--pettaunts`;
the banner flags a starved server; `raidtest.py report` runs `--summary` on every counted pull). Rounds 1-62: `history/thorim.md`.

## State

**Fight model.** The start pack dies first; Sif casts Touch of Dominion 62507 20 s after its last death (the lever goes
at that death), and phase 2 must start within ~151.5 s of it or she casts 62565 (normal mode: Thorim −30% health, no
Sif). Phase 2 starts only on a player's hit on him from above z 430, allowed once the Rune Giant dies. The arena squad
holds the adds; the bot gauntlet squad (12, two healers) pulls the lever, clears two trash packs under the Runic Smash
lanes, kills the Runic Colossus (Smash 62339, 37k in a 10 yd frontal cone), the ramp's guards and the Rune Giant, walks
the balcony and hits him from `BALCONY_5`; Touch → phase 2 p50 ~135-140 s, phase 1 + 5 min wipes the raid. Phase 2
(Thorim 27.19 M): tanks hold him on the tank spot (2110.75, −252.65), the waiting tank on the off-tank spot 3.5 yd west,
a swap on every landed Unbalancing Strike (instant, a 15 s debuff; +6.3 s, then every 20 s ±0.6 s; lands on 20% of tanks
at +6, 45-50% by +106, 55-65% at +126-146, 70% from +166 s); a dead tank loses its debuff (R46). Melee on a 3-slot ring
(r 8.8, slots at anchor +105/+180/+255°) composed off a lit cone ≥60° apart (R38); ranged on 6 camp spots ≥11.6 yd
apart, with shelter rows from the Lightning Charge cone (lit orb 4.5-5.3 s ahead; ±37.5°), a cone step, or the nearest
exit (R48). Chain Lightning from +13 s every 15 s, p50 1.0-1.4 s after the lit, 8 targets at ×1.5 a hop (the 5th+
30-100k), hop 8 yd, **players only**. Hard mode adds Sif, all Magic: Volley (−50%, 4 s, every 13 s), Frostbolt (−65%, 4
s), Blizzard (−65%; on the tank spot +107-127, +147-167, +187+ s) and Frost Nova (she lands at ~+8.5, 34.5, 60.5, 86,
112 … s, roots within 15 yd for 6 s 4.8-5.2 s later). **His swing:** 1.5 s, each Lightning Charge stack (every 15 s from
~+16 s) +15% melee haste and damage, strikes included; only a parried white swing hastens him further. **Taunt DR**
(0x80000): 3 s, 65%, 42%, 27%, the fifth immune until 15 s after the last aura fades; Twin Howl counts (R41).
**Cannot-reach:** a failed chase path flags his chase target and he evades every hit and taunt until a chase move
dispatches or he casts Chain Lightning; phase 1 mobs too (R55-R56).
**Healer priorities:** Cleanse 51-52, the strike heal 42, Dispel Magic 40-41, the slow dispel 41, critical heals 30-37.

**Rosters.** Tanks: A paladin + DK, B warrior + bear, C paladin + bear. Healers: A holy paladin, disc, resto
shaman, resto druid; B holy paladin, disc, resto shaman, holy priest; C disc, resto shaman, holy priest, resto druid
(all in the camp; Magic dispellers A 2, B 3, C 2). Each has an enhancement shaman and a demo warlock (Felguard).

**What kills raids.** Hard mode at ilvl 226 is a race against the Lightning Charge ramp (his melee per second grows (1 +
0.15 n)²): a kill needs ~+185-215 s at 0.46-0.54 %/s, and the tanks fall first to 3 s spikes (p50 59-63k against 44-50k
health), then his melee takes the raid 30-50 s later. A raid has 4-7 tank cooldowns and externals for the five holds
from +106 to +186 s; moving them earlier (R60) moved the deaths later. The bear takes most (w90-93, +146 s: 14.2k/s,
warrior 10.6, DK 10.5, paladin 9.1). Since R62 a tank dies in the hold's tail (w97 first tank deaths p50 17.1 s in, B 20
of 21 and C 10 of 17 past 12 s), where every cover has run out and the strike (34-47k on a 50-59k tank, often 0.6 s
after a swing) ends it: 17 of 47. After the last tank 20-24 bots are up at 4-7% (A, C, half of B), live 17-29 s and take
only 3.5-4.5% (he walks between victims). **B against A**: same damage, no paladin to hold half of it, no resto druid,
its healers dry by +160 s.

**Compositions** (w97 jobs 3 and 7, build `a0e2d1def`, R62, 65 pulls): hard-mode kills A 17 of 20 (passes), B 7 of 24, C
12 of 21; first two per pool A 17, B 6, C 11 of 20. w96 (R61): A 15 of 22, B 2 of 20, C 11 of 20. Outside the six pools
re-geared before w96 (7, 8, 13, 14, 15, 26) w93 / w96 / w97: A 11 of 17, 13 of 18, 13 of 16; B 5 of 18, 2 of 14, 6 of
17; C 10 of 20, 9 of 18, 10 of 19.

**Open failures, ranked** (w97, 63 hard pulls, 27 wipes: A 2, B 17, C 8):
1. The tail of a late hold, bare: first tank death past 12 s in B 20 of 22, C 10 of 17, A 4 of 8, the strike the blow in
   17; R63. The holder's Lightning Charge cone hits in its last 4 s before 9 (Q2).
2. The end after the last tank (Q1): B 5 of 17 and C 5 of 8 wipes end under 3%, A's two under 3%.
3. B's healers dry: two or more at 3% mana or less at 15 of its 22 first tank deaths; R63.
4. Holds from +186 s: dead A 4 of 14, B 1 of 3, C 6 of 9 (paladins without Divine Protection: R63; bears with nothing).
5. Before the first tank death, a hard pull: Chain Lightning 0.90, Lightning Charge 0.73, Volley 0.32.
6. Healers dead before +106 s: 6 pulls, 5 kills; in the gauntlet 2. The late gauntlet: normal in 2 of 65.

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
- R61: a bear without Survival Instincts opens on Barkskin and Frenzied Regeneration; no tank Divine
  Shield while two tanks live — held.
- R62 (R61 Q1): `ThorimHands`: a bear, DK or warrior in a late hold with no cooldown of its own takes a Hand of
  Sacrifice from a shielded damage dealer, else the waiting tank; kept off Avenging Wrath till then — held, deaths moved
  into the tail.
- R63: a second Hand in the hold from a second damage dealer, externals after the Hand; a balance druid's Innervate on a
  healer; a paladin tank keeps Avenging Wrath until Divine Protection is spent; Heroism once the corridor's ranged damage
  dealers are down — pending.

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
- 2026-11-28: the waiting tank holds only its auto-attack on Thorim until its taunt lands.
- 2026-11-28: polished at 8 of 10 hard-mode kills per composition on one build, whatever the deaths.
- 2026-11-29 (R44): healers put the holder first ~3 s before each strike from +88 s on; (R45 Q1) keep the bear on Thorim,
  B's and C's third tank instead only if it dies first by ~+120 s (w97 p50 +181).
- 2026-11-29 (R48 Q1): healers dispel Sif's slow off a camp bot in a lit cone, once per walker per orb, after the strike
  heal; R45's dispel hold stays for the rest.
- 2026-11-29 (R52 Q1, no): the gauntlet squad keeps its burst cooldowns for phase 2.
- 2026-11-29 (R54 Q1): a late swap's taker opens on its longest ready survival cooldown, saved till then; healers put one
  external on a holder (Pain Suppression, Guardian Spirit, Hand of Sacrifice, Lay on Hands).
- 2026-11-30 (R57 Q1): the externals held from phase 2's start, tank big cooldowns blocked outside a late hold's opener;
  Lay on Hands only to a holder under 20%, the other three at once under 40%.
- 2026-11-30 (R58 Q1, option 1): bear, DK and warrior open from the ~+106 s swap, a paladin from ~+166 s; a healer's
  cooldown to a tank with no big one ready; the missed-strike hold stays.
- 2026-11-30 (R60 Q1, no): the healer's cooldown stays under 40% for a paladin too.
- 2026-11-30 (R61 Q1, option 1, built R62): from ~+106 s one paladin that doesn't heal puts Hand of Sacrifice on a bear,
  DK or warrior that takes him with no big cooldown ready, on top of the healer's; a damage dealer shields first, the
  waiting tank takes it on itself. R62's paladin held off Avenging Wrath once a tank is bare stays.
- 2026-11-30 (window 98's batch, yes to all): R63's second Hand of Sacrifice in the same hold and its Heroism hold stay;
  R63 Q1 option 1 and R63 Q2 option 1, to build in R64 (both texts below).

**Done** (the user, 2026-11-30: "Thorim is good enough"): window 99 (R63, 44b8df78f) hard-mode kills 18, 7, 13 of 20 (first two
pulls a pool; normal-mode kills 0, 2, 2). No more rounds unless the user asks; round 64 was stopped before any edit, so the two
answers below are agreed but not built.

**Answered, not built:**
1. **R63 Q1: may the raid hold Thorim for some seconds after its last tank died?** Today nobody does: he kills about one
   bot a second, walking from one to the next. In window 97's 27 wipes mostly 20-24 of 25 still lived when the last tank
   fell; 12 wipes (A 2, B 5, C 5) ended with him at 3% or less, 6 s of a whole raid's damage. Taunts work on him.
   - 1 (recommended): once no tank is alive, a hunter fires Distracting Shot (a 6 s taunt; he walks ~25 yd to it), then
     uses Deterrence (5 s without a melee hit); then the second hunter; a paladin that still has Divine Shield uses it
     and taunts him (he hits the immune paladin while the taunt lasts, as on Algalon by your Q16 answer). About 8-12 s
     without a death, 3-5% of his health, and no cost before that moment.
   - 2: paladins only (the second Hand leaves about one shield a pull). 3: no.
2. **R63 Q2: should the tank holding Thorim step out of the Lightning Charge cone?** Both tanks stay on their spots and
   eat it: the holder is hit in one of seven charges, 13-26k from +95 s, and in the last 4 s before 19 of 88 first tank
   deaths in windows 96-97; without those hits 17 of the 88 would have lived past that moment.
   - 1 (recommended): after that orb's Chain Lightning the holder steps 1-4 yd sideways inside his melee reach, so he
     only turns, and back after the discharge. Risk: he turns up to 40° for ~3 s and the melee's back arc with him.
   - 2: keep.

## Round 63 (window 97 jobs 3 and 7: build a0e2d1def, R62; window 96 jobs 2 and 6: R61)

**Data:** `window97-thorim-25n-job3.md` and `-job7.md`, `window96-thorim-25n-job2.md` and `-job6.md` (the prompt's
window 96 path, `-job3.md`, doesn't exist), all 127 traces with w90, w91 and w93 as baselines. Scratch `thorim_r63/`
(per-pull dataset, hold replays, strikes, mana, cones, the opening by 5 s). Six pools were re-geared between w95 and
w96: every figure set against w93 below leaves them out in all three windows.

**Stop rules:** A passes (17 of 20), B and C don't. Not stuck: R61's and R62's targets are gone, the tail is new.

**R61 verdict: held** (w93 / w96 / w97). Bears' second late hold opened on Barkskin 6 of 28, 18 of 19, 27 of 28, on
Frenzied Regeneration 0, 19, 27; spent outside from 5 stacks 48, 0, 0; tank Divine Shields 9, 0, 0. Dead in that hold 19
of 28, 10 of 19, 14 of 28: the opening alone did not save it. Kept.

**R62 verdict: held, per design** (bare holds to the first tank death, w96 → w97, all pools):
- A Hand A 0 of 7 → 8 of 11, B 1 of 12 → 20 of 24, C 1 of 17 → 23 of 23; 47 of 51 from a shielded damage dealer, p50
  +2.3 s; casters dead within 13 s 2 of 51; shields without a Hand 3 of 50. Holder dead with one A 3 of 8, B 13 of 20, C
  9 of 23 (49%, target 35%), without one 23 of 34 in w96.
- w93 / w96 / w97: Avenging Wraths a pull from 5 stacks A 0.9, 0.9, 0.9, B 1.7, 1.5, 1.2, C 1.9, 1.9, 1.5; Thorim's health
  a second to the first tank death A .485, .486, .502, B .495, .462, .488, C .483, .474, .482: nothing lost. First tank
  death p50 A 191, 188, 194, B 163, 160, 182, C 167, 170, 187 s; in late holds p50 A 11, 17, 13, B 14, 14, 16, C 7, 17,
  18 s in. Nothing to back out.

**Deaths** (65 pulls): Thorim melee 676, Lightning Charge 101, Chain Lightning 99, Strike 61, Volley 43, Blizzard 26.

**Picked (B and C): the bare tail.** Barkskin, Frenzied Regeneration, the Hand and the external all go up in a hold's
first 3 s and last 8-12 s (the Hand p50 9: its caster's 28.5k runs out). The 34 such bear holds of B and C: 16 dead, all
13.6-20.6 s in, none before. Bug: R54 Q1 and R61 Q1 mean the tank covered through its hold. Replayed hit by hit on
w97's: a second Hand as the first breaks B 12 → 7 dead of 16, C 5 → 0 of 18, B's holds without those two 3 → 0 of 7; one
Hand later 0-3 better; the external after the Hand instead of with it B 14 → 12 of 17, w93 C 4 → 1 of 8, never worse.
The second damage dealer could shield in 16 of 41 holds at +12 s, 8 more but for Avenging Wrath's marker. It leaves the
+186 s bare hold without one: bears died there in 4 of 4 with it.
**Picked 2 (B): the healers' mana.** Two or more at 3% or less at 15 of 22 first tank deaths; B's balance druid casts
Innervate on itself at 40% (23 of 41 pulls) or never, though it sits at p50 52-74% to the end. A and C have a cat that
gives one.
**Picked 3 (C, A): Divine Protection locked.** Paladin tanks cast their second Avenging Wrath at +180-185 s; its 30 s
marker refused Divine Protection in 11 of 26 holds due to open (A 5, C 6), 4 died (C 3). R62 saw this for damage dealers
only.
**Picked 4 (all): Heroism at +6.2 s p50**, before the 9 corridor damage dealers reach him (melee +11.6 s, ranged land
+16.8 s): he loses 0.11 %/s to +10 s, 0.38 to +20, then 0.6. 11 s later is worth ~0.8% (regression over 303 pulls with
his health at +10 s: 0.05% a second, ± 0.05), and takes its wider chain hop off the +12 s chain. Nine wipes ended at
1.3% or less. All four bugs in my reading: the intent is in the answers above and the burst gate's. R61 Q1 says "one of
them casts it": the second paladin in the same hold, and kept off Avenging Wrath too, is my reading.

**Fix** (Thorim files only):
- `ThorimHands`: `handAgainDone`, a second Hand from a damage dealer only, `thorim.handreserve2` (a second damage dealer
  kept off Avenging Wrath: about 0.1% of Thorim more); `ThorimHandOnHolder` counts 5 s from the election, and
  `ExternalDue`'s bare branch waits for it (under 40% still at once).
- `thorim innervate action` (`ACTION_HIGH + 9`, the class node's rank), `thorim innervate hold`.
- `thorim late hold wrath hold` (Tank): from 5 stacks with two tanks up while Divine Protection is ready.
- `thorim lust hold`: while a corridor ranged damage dealer is alive above the floor line, 25 s at most.
- Reader: `--innervates`; second Hands, deaths past 12 s, paladins under their marker, Heroism against the landing;
  tests; boss doc § Late holds, § The opening, § Somebody has to hold the boss, § Known gaps, § What a trace answers.
10 and 25, both modes, the same code with a real player (a human healer gets the Innervate, a human holder the Hands; a
human shaman's Heroism is his own).

**Next window should show:**
- `--hands`: a second Hand in half of B's and C's bare holds (0), holder dead past 12 s B under 6 of 20 (12), C under 3
  of 23 (6); `--lateholds` deaths past 12 s falling, first tank death p50 B past +187, C past +195.
- `--innervates`: one on a healer by a ranged damage dealer in nearly every B and A pull at ~+90-120 s, none on itself;
  B's first tank deaths with two healers at 3% mana or less under half (15 of 22).
- paladins due under Avenging Wrath's marker 0 (11 of 26); Heroism p50 ~+18.5 s, as the last corridor ranged damage
  dealer lands (p50 +18.3), never past +26; his health at +60 s 0.5-0.8% lower, opening chain deaths under lust (10 in
  119) to 0.
- Kills: C 16 of 20, B 10+ of 20, A still 8 of 10.

**Seen, not picked:** a paladin tank's own Lay on Hands (Forbearance) cost its Divine Protection once; Chain Lightning
through the waiting ranged.

**Questions:** R63 Q1, Q2 (State). **Shared code touched:** none.
