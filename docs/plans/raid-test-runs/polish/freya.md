# Freya polish log (25-man hard mode: all three Elders alive)

Reader: `tools/botobs/bosses/freya.py` (`--waves`, `--tanks`, `--beams`, `--ghouls`, `--blasts`, `--lows`, `--submerge`,
`--bombs`, `--crossings`, `--deaths`; `--summary` is the banner only). Rounds 1-19: `history/freya.md`.

## State

**Fight model.** Pulls file under `elder-stonebark` (aliased to `freya`): Freya's engage pulls the living Elders into
combat first. Hard mode is the banner's Elders line (their essence channels at the engage, else the empowers), a kill
counts at 3 of 3 (kill chest 62952); the report's hard mode column stays `-`. Six add waves, two each of lashers, trio
and Conservator, every 60 s or 5 s after the set dies:

- **Lashers** (10): spawn within 15 yd of Freya, submerged 5 s; every 10 s each casts Flame Lash, resets threat and
  charges a random player, at 8.0 yd/s; Detonate 15 yd on death. Army of the Dead's ghouls spawn on the DK and taunt
  within 15 yd of each ghoul (R20: he casts at the back line); the add tank picks up loose ones; melee bail from
  lashers under 15%, ranged shoot those first.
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

**Compositions.** Window 56 (build `6d49b57ea`, R19): only 12 valid pulls, all run while lane compile checks held
most of the CPU (bot update gaps 1-4 s; the runner voided 47 Freya pulls for freezes over 2 s), so slow bot
reactions: clean A 2 of 3, B 3 of 3, C 4 of 6, every kill 3 of 3 Elders; unclean A uld19 wipe 33, C uld6 wipe 32,
uld21 kill 6 (the old runner's `reset`). No polish verdict from it. Window 55d (build `82c682723`, 30 valid): clean
A 9, B 7, C 9 of 10; unclean A uld1 kill 9; B uld2 wipe 30, uld5 kill 8, uld23 kill 11; C uld27 wipe 32.

**Open failures, ranked** (windows 54 and 55d, 262 deaths):

1. Lasher waves on the back line: ~55 ranged and healer deaths to Flame Lash and lasher melee; opened the wipes of
   55d uld27 and 54 uld13 and uld14 (window 56's two wipes too, under load). Ghouls hold 70% of the lashers that
   wake onto a back line within 22 yd of the Army's caster, 56% farther: R20's Army walk (Q19) is the trial.
2. Add tank dies to the Snaplasher: 14 tanks dead under one in 53 pulls, then Snaplasher 31 deaths in 55d (18 in its
   two wipes).
3. Escape flips: 20 melee deaths in 55d, 2 in 54, 12.8 and 9.5 flips a pull; R19 fix, 0 deaths in window 56.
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
  avoid beams and bombs, both latches need their own last `MoveTo` — held in window 56's 12 loaded pulls (0 crossings,
  0 flip deaths), to confirm on a full window.
- R20: the Army's DK walks to within 8 yd of the camp anchor in the submerge and casts there (Q19) — pending.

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
- 2026-11-26: the DK whose turn it is walks to within 8 yd of the ranged camp anchor in the 5 s submerge and casts
  Army there, a one-window trial judged by `--submerge` (Q19).

**Open questions:** none.

## Round 20 (build 6d49b57ea: R19; window 56)

**Data:** `window56-freya.md`: 12 valid of 59 pulls, all from 18:38-18:59 local, inside the stretch from 18:15 where
lane compile checks held most of the CPU (bot update gaps 1-4 s). Traces `603_<inst>_elder-stonebark_<epoch>`: uld6
294/1795711111, uld1 305/1795711398, uld2 310/1795711492, uld18 309/1795711519, uld29 318/1795711660, uld22
315/1795711617, uld21 332/1795711859, uld19 340/1795712152, uld17 339/1795712106, uld30 342/1795712174, uld24
345/1795712227, uld27 350/1795712343. Scripts: `scratchpad/freya-r20/` (`verdict.py`, `blasts.py`).

**Stop rules:** not polished (12 of 30 pools valid; A 2 of 3, B 3 of 3, C 4 of 6 clean; uld21 is a chest kill the old
runner read as `reset`, unclean at 6 deaths). Not stuck: R19's flips killed nobody; this round builds Q19's answer.

**Deaths** (86, 65 of them in the two wipes): lasher melee 21, Flame Lash 17, Snaplasher 17, Freya melee 6, Nature
Bomb 5, Ground Tremor 4, Unstable Energy 4, Lightning Lash 4, own Iron Roots 3, other 5. A: uld1 0, uld22 1 (Flame
Lash, 3:00), uld19 wipe 33. B: uld2 1 (bomb), uld29 1 and uld17 1 (Snaplasher on a melee bot at 0:15 and 0:14). C:
uld18 1 (Freya melee 0:30), uld30 1 (lasher melee 5:18), uld24 5, uld27 4, uld21 6 (Freya melee 0:07, the bear to the
Snaplasher 3:31, two bombs, Flame Lash, Unstable Energy), uld6 wipe 32.

**The wipes carry the load's signature.** Each opened on a lasher wave that never ended: uld19's (0:09) lived 3:17,
9 lashers under the bail line, 5 of them 8 s+; uld6's (0:54) 3:40, 3 lingering. Every Eonar's Gift lived to heal
(uld19 4 of 4, uld6 5 of 6) against 0 of 10 and 0 of 9 in clean uld1 and uld27. uld6's second lasher wave got no
Army (307k on the back line); uld19's Army came at +2.6 s, the back line 33 yd from its DK, ghouls on 0 of 2. Not
root-caused: nothing here separates the strategy from 1-4 s update gaps.

**R19 verdict, only as far as 12 loaded pulls allow; it waits for the next window.** Per composition A/B/C:

- Melee beam dodges with a low lasher up ending in its blast 0 of 15/18/20 (55d 181 of 223); melee bails with a beam
  up ending in its reach 0 of 61/71/151 (149 of 444); camp bails 0 of 53/27/41 (25 of 171).
- Flips 21/33/54, 9.0 a pull (12.8); deaths within 6 s of one 0 (20).
- Cost: melee Detonate 2.3 hits a lasher wave (5.6); melee deaths in lasher waves 31, 28 of them in the wipes.
- R16-R18 not re-measured; no death points at them.

**Q19 baseline** (window 56: 23 lasher waves, 22 Armies, all by a melee DK): cast a median +1.6 s after the spawn
(0.1-6.0); the DK 9-40 yd from the camp anchor at the spawn (median 23), never within 8 at the cast. Ghouls held 35 of
the 54 lashers that woke onto the back line: 29 of 38 with the back line within 22 yd of the DK at the wake, 6 of 16
farther, the same split as Q19's 70% and 56%.

**Fix** (Q19, user 2026-11-26; Freya files only, any size or mode, no player branch):

- `freya army walk` (`ACTION_RAID + 2`; `IsFreyaArmyWalkDue`, `GetFreyaArmyWalkSpot` in `FreyaArmy.cpp`): while a
  lasher above the ghoul mark is submerged, the turn DK, not a tank, Army ready and free to walk, farther than
  `ULDUAR_FREYA_ARMY_CAMP_REACH` (8 yd) from the camp anchor, walks to `_ARMY_CAMP_STOP` (5 yd) from it on his
  bearing, turned in sweep steps off beams and bombs; `MOVEMENT_COMBAT`; latched 5 s while it is his last `MoveTo`;
  a `NoPath` casts in place.
- `IsFreyaSummonArmyDue` waits while that walk is due; at the wake, with no anchor, rooted or as a tank he casts where
  he stands, as before. `HasUncoveredFreyaLasher` takes `submergedOnly`.
- Reader: `--submerge` gives the walk orders and the cast's distance from the camp anchor (tested). Boss doc: "The
  Army is cast at the back line".

**Next window should show** (`--submerge` per lasher wave, against window 56):

- Walk orders in most waves whose DK started over 8 yd off; the cast within 8 yd of the anchor in most (0 of 22).
- Cast time a median under +4 s (+1.6), none walked past the wake.
- The back line within 22 yd of the caster at the wake in most waves; ghouls on more of the lashers that woke onto
  it (35 of 54); fewer waves with 100k+ back-line lasher damage; fewer back-line lasher deaths.
- The cost: melee Detonate (2.3 a wave) and melee lasher deaths no higher; lasher waves no longer.
- If the cast lands at the camp yet ghouls hold fewer: the DK walks back to melee after the 4 s channel and idle
  ghouls follow him.
- R19 on a full unloaded window: crossings near 0, no flip deaths.

**Questions:** none new. The trial ends after one window: report the `--submerge` figures above.

**Shared code:** none changed; `TryMoveTo`, `CanCastSpell`, `GetFreyaLasherCampSpot` are read.

