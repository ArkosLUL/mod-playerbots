# Freya polish log (25-man hard mode: all three Elders alive)

Reader: `tools/botobs/bosses/freya.py` (`--waves`, `--tanks`, `--beams`, `--ghouls`, `--blasts`, `--lows`, `--submerge`,
`--bombs`, `--crossings`, `--deaths`; `--summary` is the banner only). Rounds 1-18: `history/freya.md`.

## State

**Fight model.** Pulls file under `elder-stonebark` (aliased to `freya`): Freya's engage pulls the living Elders into
combat first. Hard mode is the banner's Elders line (their essence channels at the engage, else the empowers), a kill
counts at 3 of 3 (kill chest 62952); the report's hard mode column stays `-`. Six add waves, two each of lashers, trio
and Conservator, every 60 s or 5 s after the set dies:

- **Lashers** (10): spawn within 15 yd of Freya, submerged 5 s; every 10 s each casts Flame Lash, resets threat and
  charges a random player, at 8.0 yd/s; Detonate 15 yd on death. Army of the Dead's ghouls taunt within 15 yd of each
  ghoul; the add tank picks up loose ones; melee bail from lashers under 15%, ranged shoot those first.
- **Trio** (Snaplasher, Storm Lasher, Water Spirit): die within 11 s of each other or revive. The Snaplasher's
  Hardened Bark gives 30-50k swings; the add tank chains his own buttons and the healers' externals under it.
- **Conservator**: Grip (pacify) unless under a spore, Nature's Fury.
- **Eonar's Gift** every ~45 s heals Freya and her adds ~30-60% if alive 12 s; ranged kill it, melee fill under 5
  ranged.
- **Hard mode**: Ground Tremor, Iron Roots, Unstable Sun Beams (8 yd); after the adds Nature Bombs every 18 s; Berserk
  at 10 min.

**What kills raids.** (1) A lasher wave on the back line: the pack wakes onto ranged and healers out of the ghouls'
reach, Flame Lash and melee kill one every few seconds, the wave outlives the next spawn and the trio lands on it. (2)
The add tank dies to the Snaplasher, mostly in a second trio wave with his buttons and the externals cooling (Q8,
accepted), then the loose Snaplasher kills a bot every 2-3 s. (3) Melee handed between the beam dodge and the lasher
bail, eating Unstable Energy and Detonate, 3-6 dead at once (R19).

**Rosters** ("Roster drafts", ilvl 226): A blood DK add tank, B and C bear add tanks; four healers.

**Compositions** (window 55d, build `82c682723`, the first after the boss folder refactor; 30 valid pulls, all 3 of 3
Elders). Clean A 9, B 7, C 9 of 10, with the three `reset` pulls read as the kills they were (R19); not polished, B
short. Unclean: A uld1 kill 9; B uld2 wipe 30, uld5 kill 8, uld23 kill 11; C uld27 wipe 32. Window 54 (build
`90d00fe28`, before the refactor, 23 pulls): A 7 of 8, B 5 of 8, C 6 of 7. The refactor moved code unchanged (function
bodies compared) bar the Army tick, and changed nothing measurable: 4.9 deaths a pull against 5.0.

**Open failures, ranked** (windows 54 and 55d, 262 deaths):

1. Lasher waves on the back line: ~55 ranged and healer deaths to Flame Lash and lasher melee; opened the wipes of
   55d uld27 and 54 uld13 and uld14. Ghouls hold 70% of the lashers that wake onto a back line within 22 yd of the
   Army's caster, 56% farther (Q19).
2. Add tank dies to the Snaplasher: 14 tanks dead under one in 53 pulls, then Snaplasher 31 deaths in 55d (18 in its
   two wipes).
3. Escape flips (R19): 20 melee deaths in 55d, 2 in 54, 12.8 and 9.5 flips a pull.
4. Unstable Energy outside the flips (16 in 55d: uld29's back line 5 at 1:02, uld19's melee 3 at 4:00), Nature Bomb 8,
   Sunbeam 8: not root-caused; lead: the camp's walk back ends inside a live beam (R19).

**Fixes in place** (round: fix — verdict):

- R1: area taunt hold while Freya lives; Righteous Defense held while its target is on another tank — held.
- R2: Unstable Sun Beam trigger 8 yd, clearance 11, beam escapes biased toward Freya — held.
- R3: `freya reach held pack` (ranged walk to a ghoul-held pack) — held where tested.
- R4: melee `reach melee`, charges and set behind held out of a low lasher's blast — held.
- R6: ranged shoot a low lasher hitting a player first — held.
- R7: lasher tail before the trio (Q5); the camp gather stands down for Gift takers; add tank buttons held for the trio
  and chained (Q2) — held.
- R8: the Snaplasher hold dropped; a loose Snaplasher is kited while slower, else killed in the split; threat shed only
  against a living add tank — held (10-man kite fired).
- R9: healers' class externals kept for the add tank, one layer at a time, spell range checked, a risen add tank's
  holds by entry — held.
- R10: externals allowed on the main tank (Q9); a back-line low lasher before the Gift (Q6, narrowed) — partly held.
- R11: a walk away from a Gift its taker targets is cut; melee fill the Gift under 5 ranged (Q10) — held.
- R12: the add tank's own button waits out a running external — held.
- R13: no walk or charge into a live Nature Bomb — held.
- R14: the bomb escape's static-floor fallback; `freya reach gift` round the lashers (Q11) — held.
- R15: Gift takers hold their DoT spreads — held.
- R16: only a damage-cut button holds the externals (Q14); the next external 1.5 s early (Q15) — held.
- R17: a melee bot kills the low lasher chasing it instead of bailing — held.
- R18: add tank's last resort at 50% under lashers (Q16); submerge walk-out dropped (Q17); the chase rule with a trio
  or Conservator up (Q18) — held (R19).
- R19: escapes share hazards: the melee beam dodge avoids low lashers' blasts (sparing its chaser), the lasher bails
  avoid beams and bombs, both latches need their own last `MoveTo` — pending.

**Tried and rejected:**

- A 16 yd lattice from every lasher (`45d9a3e36`): halved melee damage, 2 of 10 lashers died, faster wipe.
- The Snaplasher hold (R3, R5): its bark never ran out (passive procs) and siblings revived meanwhile; dropped in R8
  (user, Q4).
- Walking the back line off a submerged pack (R14-R17 trial): cleared it but left it out of the ghouls' reach, damage
  not down; dropped in R18 (user, Q17).
- The add tank's externals at 25% (R14): replaced by Q14 (R16).
- Withholding damage from the Snaplasher for a burn (Q8 option b): breaks the trio sync.

**User answers in force:**

- 2026-11-22: DC despawns the Elder trash. The add tank keeps his buttons for the trio and chains them once the
  Snaplasher is stacked, healers put Pain Suppression, Guardian Spirit, Hand of Sacrifice on him then (Q2). Ranged walk
  to a ghoul-held pack (Q3). Ranged finish a lasher tail under one lasher's health before the trio (Q5).
- 2026-11-22/23: no Snaplasher hold; kite a loose one only while slower, otherwise (25-man always) the raid kills it in
  the normal split (Q4, Q7).
- 2026-11-23: a low lasher hitting the back line before the Gift (Q6); externals allowed on the main tank (Q9); melee
  fill the Gift while under 5 ranged live (Q10); accept two trio waves close together (Q8); the Gift walk round the
  lashers (Q11); a third healer at 10-man (Q13); only damage-cut buttons hold the externals (Q14); the next external
  1.5 s early (Q15).
- 2026-11-24: last resort at 50% while lashers hit the add tank (Q16); back to round 13's camp (Q17); a chased melee bot
  kills its chaser first with a trio or Conservator up too, the chaser ahead of the Gift (Q18).

**Open questions:** Q19 (round 19): the Army caster at the back line.

## Round 19 (build 82c682723: the refactor with R18; window 54 on 90d00fe28)

**Data:** `window55d-freya.md` (30 valid, uld21's first froze), `window54-freya.md` (23 valid, cut). Traces
`env/dist/logs/botobs/603_<inst>_elder-stonebark_<epoch>.ndjson` as listed there. Scripts:
`scratchpad/freya-r19/` (`verdict.py`, `rank.py`, `pingpong.py`, `flips.py`, `crossdest.py`, `latchidle.py`,
`closeorder.py`, `armygap.py`, `fndiff.py`).

**The `reset` pulls were kills.** All five (55d uld19, uld17, uld24; 54 uld15, uld21) cast kill chest 62952 with 3 of
3 Elders, and DC logged `bossState(9)==3` and success; the sixth Freya `reset` in the corpus (window 16 uld1) too, and
no `reset` trace lacks the chest. Freya never dies: `DamageTaken` casts the chest and sets DONE
(`boss_freya.cpp:340-344`); RaidObs reads the state one map update later (`RaidObsLifecycle.cpp:315-361`). DC's
teardown (`ReviveAndSendHome`: `CombatStop`, teleport) drops the raid's combat with her, she evades, and
`BossAI::_Reset` sets NOT_STARTED (`ScriptedCreature.cpp:648-666`, no DONE guard; `InstanceScript::SetBossState`
allows DONE to NOT_STARTED), so the close reads `reset`. Playerbots.log, 55d's 31 runs: all 26 kills closed before
`TESTRUN END`, all 3 resets after. Reader fixed: the chest overrules the end record (`pull_outcome`, tested). The runner
needs a change: `tools/raidtest/pulls.py` `read_facts` takes `outcome` from the end record, so its table and done rule
still count these as `reset`; take Freya's from `freya.pull_outcome`, or count a `reset` whose DC run verdict is
success as a kill. Thorim (25 of 238) and Mimiron (2 of 204) also have `reset` traces; worth the same check.

**Stop rules:** 55d A 9, B 7, C 9 of 10 clean, every kill 3 of 3: not polished, B short. New failure, not stuck.

**R17/R18 verdict: held.** Per composition A/B/C, window 55d (54), baseline windows 14-24:

- Q18: melee bails from their own chasing lasher 6/8/3 over 60 lasher waves (15/11/19 over 46; 405 in 30 pulls);
  chases of 5 s+ 0 (2/4/0; 19), none walking 20 yd (2; up to 73).
- Q16: lasher piles with a button held under 50% (snapshot health) 1/3/2 of 79 (2/3/4 of 76; 39 of 67); add-tank
  deaths in a pile 0/1/0 (1/1/2; 8): 55d uld5's bear died to a pile's Flame Lash at 2:50.5 from 73%, a held Barkskin.
- Q17: back line within 18 yd of a lasher at the wake 83% (71%; round 13: 10-14 of 14); ghouls on the lashers that
  woke onto it 32/46, 30/47, 12/33, 59% (70%; round 13: 61%); back-line damage 30 s after the wake 100k+ in 6 of 60
  waves (9 of 46; 9 of 42): round 13's camp again, as asked.

**Deaths 55d** (146): Snaplasher 31, Unstable Energy 25, Flame Lash 21, lasher melee 18, Nature Bomb 8, Detonate 8,
Sunbeam 8, other 27. Unclean pulls: uld1 the DK add tank twice in a pull-opening trio (0:18, 0:20, under Vampiric
Blood), then 5 melee at 1:47.5 after flips; uld2 3 melee to 4 Detonates after a flip (2:23), then a 2 min Conservator
wave with trio 2 on it, the bear bare at 5:13, collapse; uld5 the bear in a lasher pile (2:50) and 5 more lasher
deaths to 3:10; uld23 the bear in both trios (1:09, 3:10), 6 melee at 3:59.3-3:59.9 after flips; uld27 the first
lasher wave onto the back line 38 yd from the Army's DK (ghouls on 1 of 5), 8 ranged deaths by 2:06, both trios on it.

**Failure picked: the beam dodge and the lasher bail hand melee back and forth.** 22 melee deaths within 6 s of a
dodge/bail flip (55d 20 in 6 pulls, 54 2); flips 383 (55d) and 218 (54), so not a refactor regression.

- 55d uld1 Uldxay: 1:43.606 dodge to (2352.9, -55.5), lashers 9-12 yd off, Detonate 8.6k at 1:44.457; 1:45.259 bail to
  (2365.3, -55.5), back by the beams, Unstable Energy at 1:46.5; 1:47.024 dodge west again, Detonate 1:47.466, two
  Unstable Energy ticks, dead at 1:47.547 (42.2k over 7 hits). Three melee beside him died in the same 3 ms.
- `--crossings`, 55d (54): melee dodges given with a low lasher up ending in its blast 181 of 223 (93 of 139); melee
  bails given with a beam up ending inside its 8 yd 149 of 444 (54 of 362); back-line camp bails (`forced`) 25 of 171
  (6 of 136); back-line dodges 1 of 265 (0 of 228), which have the lasher third. The camp's walk back to its spot
  (`combat`, no escape, left alone by R19) ends inside a beam's 8 yd 222 of 504 times with a beam up (123 of 384): a
  lead for the back line's Unstable Energy, not checked.
- Code: the dodge (`ACTION_RAID + 4`) sweeps bombs, beams and `GetFreyaEscapeLasherPositions`, empty for melee
  (`FreyaHazards.cpp:98` at `82c682723`, from `1da20d43b`: "owing them the pile is the lattice"); the bail
  (`ACTION_RAID + 3`, `StepOutOfBlasts`, `FreyaActions.cpp:1104`) sweeps only the low lashers. Both latches returned
  true after the other's walk replaced theirs (the bail 29 times in 55d), idling the bot where the other left it.

**Classification: bug.** The boss doc's rule is that every escape routes around all three hazards because escapes
reading only their own kind alternate; the bails and the melee dodge broke it.

**Fix** (Freya files only, any size or mode, no player branch):

- `GetFreyaEscapeLasherPositions` gives every non-tank the low lashers, a melee bot's sparing its own chaser as its
  bail does: melee beam dodges, bomb escapes and kites route round them.
- `StepOutOfBlasts` (melee bail, `freya ranged camp`'s bail) sweeps live beams at `_SUN_BEAM_CLEARANCE` and bombs at
  `_NATURE_BOMB_CLEAR_RADIUS` with the blasts, falling back to the blasts alone as before.
- The dodge's and the bails' latches hold only while their spot is the bot's last `MoveTo`.
- Reader: `--crossings` (tested); the banner's outcome from the kill chest (tested).

**Next window should show** (`freya.py --crossings`, `--blasts`):

- Melee dodges into a low blast and bails (melee and back line) into a beam near 0 (55d: 181 of 223, 149 of 444, 25
  of 171); flips well under 12.8 a pull; no death within 6 s of a flip (20).
- The cost: melee Detonate hits per lasher wave no higher (55d 337 over 60 waves), melee deaths in lasher waves no
  higher.
- R16-R18 still holding.

**Question 19.** Back-line lasher deaths are the largest family left (~55 over the two windows) and the Army's ghouls
reach the back line only near their DK. Over these 105 lasher waves with an Army: back line within 22 yd of the
caster at the wake, ghouls held 114 of 163 lashers that woke onto it (70%), 100k+ back-line damage in 5 of 61 waves, 17
back-line deaths in the 30 s after the wake; farther, 55 of 98 (56%), 9 of 44, 24. Options: (a) leave it; (b) the DK
whose turn it is walks to within 8 yd of the ranged camp anchor during the 5 s submerge and casts Army there (ghouls
spawn on him and taunt 15 yd). Recommendation: (b) as a one-window trial judged by `--submerge`; the link is a
correlation, and his walk costs a few seconds of melee.

**Shared code:** none changed; `FindNearestPositionClearOfHazards` and the `last movement` value are read.
