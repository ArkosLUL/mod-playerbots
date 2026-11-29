# Freya polish log (25-man hard mode: all three Elders alive)

Reader: `tools/botobs/bosses/freya.py` (`--waves`, `--tanks`, `--beams`, `--ghouls`, `--blasts`, `--lows`, `--submerge`,
`--bombs`, `--crossings`, `--reach`, `--deaths`; `--summary` is the banner only). Rounds 1-20: `history/freya.md`.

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
without R20): A 10, B 7, C 8.

**Open failures, ranked** (window 68, 142 deaths):

1. B/C add tank: 18 deaths in 10 of 20 pulls (7-8 in 4 of 20 on each build before), ahead of the collapse in 5 of
   the 6 unclean pulls; under lashers with no healer within 38.5 yd 25% of the time (8-13%), 5 of his 8 lasher-wave
   deaths so (`--reach`). Q20.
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

## Round 21 (build 1c6935688: core 36aa5ea3b, lane AT, R20; window 68)

**Data:** `window68-freya.md` (30 valid), against windows 57 (19:52 binary, no `freya army walk` order: R20 not in it)
and 58 (22:34, R20), 30 pulls each, all on disk. Traces read: uld5 `603_237_elder-stonebark_1795939687`, uld24
`603_219_…_1795939526`, uld20 `603_216_…_1795939477`, uld17 `603_261_…_1795940035`, uld15
`603_245_…_1795939866`; the rest through scratch aggregates (`scratchpad/freya-r21/`).

**Stop rules:** not polished (B 7, C 7). Not stuck: a new failure.

**Deaths** (142; 112 and 130 before): Flame Lash 35, lasher melee 27, Snaplasher 24, Ground Tremor 21 (19 at Berserk in
uld24), Nature Bomb 7, Unstable Energy 5, Lightning Lash 5, Freya melee 4 (14-19 before). B uld5: bear 1:04, 1:07,
4:34, 3 more; uld17: bear to the Snaplasher 2:18 under the Grip, then it ran loose, 11 dead to it; uld20: bear 0:30, again
4:07, second lasher wave 24 dead. C uld6: bear 3:34, 4:54; uld21: 8 melee and ranged to lashers 1:53-3:05; uld24: bear
3:14, 5:41, then Freya alone 5:49-10:07 with 18 alive, Gifts at 8:03 and 9:33 healed her from 24% and 38%.

**What the new core and lane AT moved: nothing the traces show.** Per hit, lasher melee, Flame Lash and the Snaplasher
are flat on every tank class (bear Snaplasher swing median 25.8k against 24.1k and 23.5k; Flame Lash 11.8k); piles on
the add tank (4+ lashers in 8 of 39 waves, 15 and 9 before), healing on him under them (4.2k/s, 3.9 and 4.8) and his
Snaplasher cover (own 68%, external 34%, bare 27%; 70/37/22, 71/40/19) the same. Twin Howl: 0 casts on both cores, 148
`raid.guardiantaunt` off notes. The core's Freya script change (`19084e6f5`) is a rename. Ghoul Taunt 43263 casts are
gone from traces since `17607cb8b` put them on the untargeted-proc skip list; holds read off targets are up. B and C at
7 sit in the earlier builds' range (window 57 B 7): not a regression on one build.

**What did move: the B/C add tank's lasher piles out of heal range.** `--reach` over B/C: under lashers 936 s, 235 s of
it with no healer within 38.5 yd (25%; 96 of 759 and 89 of 1124 before), 7 waves bare 10 s+ (4, 3), 5 of his 8
lasher-wave deaths with no healer in range (2 of 4, 0 of 6); his mean gap to Freya in lasher waves 17 yd (10, 14). A's
DK: 11% bare, no death. Why the piles land farther now is not root-caused: the first wave spawned with Freya a median
15 yd off her anchor (18 in window 57, 7 in 58), and no Freya or core-script change explains it.

**Root cause** (plan, not bug):

- uld5: at 0:10 the bear walked to the first pack at (2316, -60), 43 yd from Freya, and held two lashers there 48 s
  with every healer 41-58 yd off (the main tank had all four in range); 8% at 1:03, dead 1:04, risen at 14%, dead 1:07.
- uld24: second wave, 2:54-3:14, the bear 14 yd from Freya, the healers 46-60 yd off on the camp, 34 s bare; the four
  put 130k on the main tank meanwhile; dead at 3:14, five melee after him by 3:28.
- uld20: first wave, 15 s of 31 bare, dead at 51% to two Flame Lashes 1 ms apart (30k) plus a swing.
- Code: `IsFreyaRangedCampDue` (`FreyaLashers.cpp:136-176`) holds every healer within `_HEALER_CAMP_TOLERANCE` (15 yd) of
  the camp anchor while a lasher lives, with no case for a tank out of range; `TryFreyaLasherPickup` tanks lashers
  where they are and the boss doc's pickup adds no movement. Closing the gap is a new position: Q20.

**Reader:** `--reach` (per lasher wave, each tank but Freya's: time under the wave's lashers with no healer and with one
in 38.5 yd, the nearest healer's median gap, his deaths with the healers in range then; tested). Boss doc: R20
verified, the heal-reach gap as known-open, `--reach` and the Ghoul Taunt trace gap in "What a trace answers".

**R20 verdict: held.** Windows 58/68 against 57: walk ordered in 47/52 of 59 waves (0), cast within 8 yd of the anchor
in 51/51 (2), a median +3.1/+3.6 s after the spawn (+1.7), the back line within 22 yd of the caster in 58/57 (35),
ghouls on 161 of 183 and 196 of 225 lashers that woke onto it (89 of 159), waves with 100k+ back-line lasher damage 1/3
(8), back-line deaths to the wave's lashers within 30 s of the wake 4/8 (19). The cost: casts up to +13-16 s, past the
wake.

**Next window:** nothing built; it re-reads the variance. With Q20 answered, R22 builds it and `--reach` judges it
(bare time near A's 5-11%, no add tank death with no healer in range).

**Q20 (plan change).** In a lasher wave the add tank tanks loose lashers where they stand, and the camp gather keeps
every healer within 15 yd of the lowest-GUID ranged DPS, so a pile 40+ yd from the camp goes unhealed; in window 68 that
killed the B/C bear in 5 of his 8 lasher-wave deaths, and his death came ahead of the collapse in 5 of 6 unclean pulls. (a) While a lasher hits a tank and
no healer is in range of him, the bot healer nearest him leaves the camp to within heal range, at least 18 yd from every
lasher, and goes back once another healer reaches him or no lasher hits him; (b) the add tank walks his pile toward the
camp until a healer is in range, pulling lashers nearer the back line; (c) keep as is. Recommended: (a), one healer
and no lasher moved toward the back line; a real player healer in range counts as cover.

**Shared code:** none changed; `TryFreyaLasherPickup`, `IsFreyaRangedCampDue`, `GetFreyaRangedCampAnchor` read.

**Review:** reader and docs only, Freya files only; Q20 is a new position, rightly asked. Reproduced: `--reach` on
uld5 47.6 of 47.6 s bare, both deaths with 0 in range; uld24 34.2 of 44.5 s; uld20 15.2 of 31.1 s; B/C bare 96/759,
89/1124, 235/936 s and 2/0/5 deaths with 0 in range over windows 57/58/68. All 8 window-68 lasher-wave deaths were to a
lasher, in no overlapping lasher wave, so `--reach` listing every death in the wave miscounts none here. The boss doc's
R20 "before" is builds 11-26 17:13 and 19:52 (Army at the anchor 5 of 103 and 2 of 59). Fixed: reflowed three ragged
boss doc paragraphs (one 158-column line) and spelled out the 5 of 8.
