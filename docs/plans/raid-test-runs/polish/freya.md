# Freya polish log (25-man hard mode: all three Elders alive)

Reader: `tools/botobs/bosses/freya.py` (`--waves`, `--tanks`, `--beams`, `--ghouls`, `--blasts`, `--lows`, `--submerge`,
`--bombs`, `--crossings`, `--reach`, `--deaths`; `--summary` is the banner only). Rounds 1-21: `history/freya.md`.

## State

**Fight model.** Pulls file under `elder-stonebark` (aliased to `freya`): Freya's engage pulls the living Elders into
combat first. Hard mode is the banner's Elders line (their essence channels at the engage, else the empowers), a kill
counts at 3 of 3 (kill chest 62952); the report's hard mode column stays `-`. Six add waves, two each of lashers, trio
and Conservator, every 60 s or 5 s after the set dies:

- **Lashers** (10): spawn within 15 yd of Freya, submerged 5 s; every 10 s each casts Flame Lash, resets threat and
  charges a random player, at 8.0 yd/s; Detonate 15 yd on death. The Army's DK walks to the camp anchor in the
  submerge and casts there (R20), its ghouls taunt within 15 yd of each ghoul; the add tank picks up loose ones; melee
  bail from lashers under 15%, ranged shoot those first.
- **Trio** (Snaplasher, Storm Lasher, Water Spirit): die within 11 s of each other or revive. The Snaplasher's
  Hardened Bark gives 30-50k swings; the add tank chains his own buttons and the healers' externals under it.
- **Conservator**: Grip (pacify) unless under a spore, Nature's Fury.
- **Eonar's Gift** every ~45 s heals Freya and her adds ~30-60% if alive 12 s; ranged kill it, melee fill under 5
  ranged.
- **Hard mode**: Ground Tremor, Iron Roots, Unstable Sun Beams (8 yd); after the adds Nature Bombs every 18 s; Berserk
  at 10 min.

**What kills raids.** (1) The B/C bear add tank dies, mostly to a lasher pile out of every healer's range (the camp
gather holds healers on the ranged anchor), then rises from his soulstone into the pile or the Snaplasher, and the next
wave has no add tank: loose lashers or the Snaplasher kill a bot every few seconds. (2) A lasher wave on the melee or
back line that outlives the next spawn. (3) The add tank dies to the Snaplasher with his buttons spent in a long lasher
wave or pacified by the Conservator's Grip (Q8, accepted).

**Rosters** ("Roster drafts", ilvl 226): A blood DK add tank, B and C bear add tanks; four healers.

**Compositions.** Window 68 (build `1c6935688`: core `36aa5ea3b`, lane AT's guardian taunts, R20): clean A 10, B 7,
C 7; unclean B uld5 kill 7, uld17 wipe 31, uld20 wipe 31; C uld6 kill 6, uld21 kill 10, uld24 wipe 29 (Berserk: two
Gifts healed Freya alone from 24% and 38%). Window 58 (R20, old core): A 10, B 8, C 8, done. Window 57 (binary
without R20): A 10, B 7, C 8. Window 70 pulls R21's build (reader and docs only, no bot change) as a variance re-read;
R22 is first pulled in the window after.

**Open failures, ranked** (window 68, 142 deaths):

1. B/C add tank: 18 deaths in 10 of 20 pulls (7-8 in 4 of 20 on each build before), ahead of the collapse in 5 of
   the 6 unclean pulls; under lashers with no healer within 38.5 yd 25% of the time (8-13%), 5 of his 8 lasher-wave
   deaths so (`--reach`). R22 builds Q20 (a).
2. Lasher waves: Flame Lash 35, lasher melee 27; uld20's second wave killed 24 with no add tank left, uld21 8, uld24
   7.
3. Snaplasher 24: 10 on the add tank (7 after a soulstone rise, 2 within 5 s of it), 11 in uld17 after the bear died
   pacified with his buttons spent in a 2:12 lasher wave.
4. Nature Bomb 7, Unstable Energy 5, Sunbeam 3: not root-caused (R19 lead: the camp's walk back ends in a live beam).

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
- R19: escapes share hazards: the melee beam dodge avoids low lashers' blasts, the lasher bails avoid beams and bombs,
  both latches need their own last `MoveTo` — held (window 56).
- R20: the Army's DK walks to within 8 yd of the camp anchor in the submerge and casts there (Q19) — held (windows 58,
  68: cast at the camp in 102 of 118 waves, ghouls on 87-88% of the lashers that woke onto the back line).
- R22: a tank under lashers with no healer within `HealDistance` gets the nearest bot healer, walked to heal range 18 yd
  off every lasher, back to the camp 5 s after his last lasher (Q20 (a); `freya reach lasher tank`, `freya.healreach`)
  — not yet pulled.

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
  Army there (Q19; a one-window trial, held, kept since Freya was marked done on it).
- 2026-11-29: while a tank holds lashers with no bot healer in heal range, the nearest bot healer leaves the camp
  to heal range of him, 18 yd from every lasher, and goes back to the camp after (Q20 (a)).

**Open questions:** None.

## Round 22 (on Custom f0337e8dd; window 68 judged, window 70 not in)

**Data:** `window68-freya.md` (30 valid, build `1c6935688`), as in R21; window 70 pulls R21's build, which changed no
bot code, and its report is not in. Traces: `--reach` on uld5 `603_237_…_1795939687`, uld24 `603_219_…_1795939526`,
uld20 `603_216_…_1795939477`; one scratch pass over all 30 for the gaps in the add tank's lasher holds
(`scratchpad/freya-r22/gaps.py`).

**Stop rules:** not polished (B 7, C 7). Not stuck: the add tank's heal reach is picked for the second round, the first
with a fix.

**Deaths** (142, as R21): Flame Lash 35, lasher melee 27, Snaplasher 24, Ground Tremor 21 (19 at Berserk in uld24),
Nature Bomb 7, Unstable Energy 5, Lightning Lash 5, Freya melee 4. The B/C bear's 8 lasher-wave deaths: uld5 1:04 and
1:07, uld20 0:30, uld24 3:14, uld6 3:34, uld9 3:41, uld8 1:10, uld26 4:35.

**Failure picked:** R21's first, the B/C add tank under lashers with no healer within 38.5 yd (25% of his lasher time,
5 of his 8 lasher-wave deaths with 0 in range). `--reach` reproduces it: uld5 47.6 of 47.6 s bare, the nearest healer a
median 46 yd off, both deaths with 0 in range; uld24 34.2 of 44.5 s, 43 yd, death at 3:14 with 0; uld20 15.2 of 31.1 s,
38 yd, death at 0:30 with 0. Cause (R21): `IsFreyaRangedCampDue` (`FreyaLashers.cpp`) holds every healer within 15 yd
of the camp anchor while a lasher lives, with no case for a tank out of range, and `PartyMemberToHeal` scores a member
past `HealDistance` 30 points healthier (`PartyMemberToHeal.cpp:64-67`, `:88-95`), so the camp's healers stay on the
main tank (uld24: 130k on him in the bear's 34 s bare). The user answered Q20 (a), so this round builds it.

**Fix:**

- Election (`UpdateFreyaTankHeal`, new `Jobs/FreyaHealing.cpp`): `TickFreya` runs it on every bot healer, per-ms memo,
  into `FreyaTankHealState` (`freya.healreach`, healer → tank). A tank holds lashers while one targets him and
  `_TANK_HEAL_GRACE_MS` (5 s) after: over window 68's 60 lasher waves the gaps between samples with a lasher on the add
  tank ran p90 0.7 s, p95 3.8 s, 110 of 1722 past 3 s (re-taunts after each Flame Lash reset), so without it the sent
  healer walks out and back every reset. Per held tank in GUID order the nearest bot healer free to walk and not sent
  elsewhere is sent, unless another healer is within `HealDistance` of the tank. A real player healer in range counts
  as that cover and is never sent: Q20's recommendation, and the answer's "no bot healer" read under the rule that a
  player only takes over a job he is doing. The cover test leaves out the sent healer, so he keeps the job once there.
- `freya reach lasher tank` (`ACTION_RAID + 1`) while he is farther than `HealDistance`: the first spot on rings round
  the tank at `HealDistance` - 3, then 6 yd closer down to 18, turned in sweep steps from his bearing, 18 yd from every
  lasher not chasing him, clear of bombs and beams, `ValidateFloorPoint`ed, in the tank's line of sight; latch 3 s,
  retry 1 s, `MOVEMENT_COMBAT`, never cutting a cast.
- `IsFreyaRangedCampDue` stands down for a sent healer after its blast bail, so he stays out and still bails; once he
  is released the gather walks him back.
- 10 and 25, normal and hard: the election counts whoever is up; nothing reads difficulty.

**Reader:** `--reach` adds per tank row the healers sent to him in the wave and their `freya reach lasher tank` orders
(an order counts for the tank its healer's latest `freya.healreach` note named); test extended. Boss doc: the
known-open gap is now the job; "What a trace answers" has the note and the new `--reach` fields.

**Next window should show** (B/C, `--reach`): a healer sent in the waves where the bear's pile sits 40+ yd from the
camp, with orders; bare time near A's 5-11% (25%; 8-13% the two builds before); no add tank lasher-wave death with 0
healers in range (5 of 8); fewer add tank deaths (18 in 10 of 20 pulls) and fewer collapses after one. Watch the cost:
back-line and main tank deaths in lasher waves with one healer away, the sent healer's own deaths (Flame Lash charges
off the ghoul cover), and churn (many sends or orders per healer per wave).

**R21 verdict:** reader and docs only, nothing to judge. Window 70 re-reads the variance on R21's build.

**Shared code:** none changed; `PartyMemberToHeal`, `ValidateFloorPoint`, `RaidObs::ObsGuidMap`, `RaidInstanceState`
read.

**Review:** Freya files only, one path for 10/25 and normal/hard, a real player healer only as cover (Q20's
recommendation). Reproduced: `--reach` on uld5, uld24, uld20 as cited; window 68's gaps p90 729 ms, p95 3780 ms
over 1722. Fixed: the walk (`ACTION_RAID + 1`) outranked the gather's blast bail (`ACTION_RAID`), so a sent healer
still out of reach walked on inside a low lasher's blast; it now yields there. A spot needs a straight walk entering
no hazard circle: one far round the tank was walked to through the pile. The reach test took the exact ring radius,
which float rounding overshoots on 47% of outer-ring spots (the bearing-first one 46%); it allows `CONTACT_DISTANCE`
now. The reader's new docstring went (comments rule).

