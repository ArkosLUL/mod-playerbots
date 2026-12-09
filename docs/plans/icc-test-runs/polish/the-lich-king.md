# Polish log: The Lich King (25N, 25H)

Trace slug `the-lich-king`, raids `iccn` (25n) and `icch` (25h), DC scenario
`icc-lich-king`: every earlier boss set done, dropped at the core's Frozen
Throne landing point (529.3, -2124.49, 840.86), a gameobject floor navprobe
can't see; DC picks Tirion's gossip, his intro (about 60 s) replays every pull
and ends with the Lich King attacking; Tirion respawns 20 s after a wipe; the
ICC zone buff is off. Comps: 25 2 tanks, 5 healers; 10 2 tanks, 2 healers.
Reader `tools/botobs/bosses/the_lich_king.py` (sections in its docstring;
`--summary` prints `--shamblings`, `--shockwave`, `--spirits`, `--shriek`
and `--infest`; `--guide` judges the video guide's tactics), tests in
`tools/botobs/tests/test_the_lich_king.py`.
Mechanics and decisions: `docs/raids/icecrown-citadel/the-lich-king.md`.
Older rounds: `history/the-lich-king.md`.

## State

**Done rule:** 8 of 10 clean kills (at most 5 deaths) per roster design at 25n
and at 25h on one build, then the 10n and 10h checks. No done call yet.

**Fight model** (builds `71cd04ca2` to `f89dd28f9`):

- Phase one: the holder at L1 (180°, 12), him at (179°, 19.5). Ghouls spawn
  beside him (155-205°, 20-24 yd) at 10 s then every 30 s; Shamblings spawn in
  front of him among the raid (2-18 yd from C) at about 0:16, then every
  60.4-61.1 s. Each is in zone combat from its spawn, passive 5 s, then
  attacks its top threat, else a random non-tank (core
  `boss_the_lich_king.cpp` `StartMovementEvent`). A ghoul wave emerges about
  5 s before each Shambling.
- Health: him 79.3M (25n) and 134.1M (25h), a Shambling 5.2M and 7.8M. With
  every DPS on him the raid takes him to 76-79% by 1:20 at 25n and 86-93% at
  25h. Since r4 the DPS start on a Shambling once it stands at its tank: on
  `f89dd28f9` 87 of 101 die at 25n, 5 of 59 at 25h.
- A Shambling's swing on a non-tank is 30-78k and kills in under half a
  second. Its Shockwave (every 20-25 s, 1.25 s cast) goes at its victim from
  wherever it stands and hits the cone plus anyone within 2 yd of its centre
  at any bearing; a victim change mid-cast turns the cone. Its Enrage (1 s
  cast, 11-14 s then 20-25 s, +200% damage) came 3-4 times a pull on
  `f89dd28f9`; a stun cancels the cast.
- Misdirection and Tricks of the Trade move all their caster's threat, on any
  unit, to the recipient for 4 s and 6 s, past every brake; since r8 they go
  only onto the holder while the caster's pick is him.
- Infest lands at about 0:07, 0:30, 0:52, 1:15 and 1:38, at 25h on 24-25
  members for 14.0k (median, absorbs included), half a non-tank's 26-34k; its
  ticks (2k, +15% a tick) then kill a cloth member in about 5 s. On
  `f89dd28f9` the first clears; died a cast at the second A 0, B 3.7, C 0;
  third 7.3, 9.4, 5.4; fourth 11.1, 4.8, 12.3; then the tanks fall and his
  melee and the adds finish the raid: wipes 1:19-2:22, never out of phase
  one. Members shielded at the hit: 0.6-3.2 a cast. Raid cooldowns landed on
  0-2 of 4-20 Infests a pull (generic class nodes, never planned).
- At 25n Infest also kills in phase two (Quake + 14 s, then 22.5 s): 121 on
  `f89dd28f9` (A 74, B 25, C 22), 85 of them after a tank death there.
- At 25n each winter a Raging Spirit (2.66M) spawns every 20 s, rooted 3 s,
  then attacks its top threat. Since r6 DPS wait until it has stood 3 s at a
  tank. A killed spirit lives a median 36-40 s, so the third and often the
  second outlive the winter of about 70 s.
- Soul Shriek, a 15 yd cone at its victim, turns on the raid wherever a spirit
  tank walks through its spirit: at the Quake hold and on phase two's walk
  in. Deaths on `f89dd28f9`: phase two 97, first winter 47, second 21, three
  16.
- Phase two's entry at 25n (`f89dd28f9`): a tank dies within 11 s of its
  start in A 2 of the 10 pulls reaching phase two, B 6 of 7, C 6 of 9; 16 of
  those 28 deaths the bear druid's (B, C), to Raging Spirit melee (15-30k a
  swing) and Soul Shriek (16-21k). The first Soul Reaper comes about 34 s
  into phase two. Cause not yet traced.

**Compositions on `f89dd28f9`** (10 pulls each, all wipes, 0 of 10 clean):

| | 25n | 25h |
|---|---|---|
| A | 4:34-13:24, phase two 10, winter2 6, three 2; Infest 82, Soul Shriek 59, spirit melee 42, Remorseless Winter 38 | 1:34-2:06; Infest 148, ghouls 52, Shambling 47, his melee 41 |
| B | 4:15-9:55, phase two 7, winter2 1, three 1; spirit melee 82, his melee 64, Soul Shriek 53, Infest 25 | 1:19-1:51; Infest 95, his melee 67, Shambling 55, ghouls 52 |
| C | 4:30-14:26, phase two 9, winter2 3, three 2; spirit melee 73, Soul Shriek 69, his melee 51, Shockwave 27 | 1:32-2:22; Infest 111, ghouls 69, Shambling 59, his melee 50 |

**Open failures**, ranked by deaths over the 60 pulls on `f89dd28f9`:

1. Infest: 354 at 25h (all phase one), 134 at 25n (phase two 121). r9's
   shields and round guide's raid cooldowns target it.
2. His melee: 158 at 25h, 135 at 25n (phase two 104).
3. Raging Spirit melee at 25n: 197 (winter1 82, phase two 54, winter2 36);
   with phase two's entry tank deaths (B, C).
4. Soul Shriek at 25n: 181 (phase two 97, first winter 47).
5. Drudge Ghoul melee 173 and Shambling melee 161 at 25h.

**Fixes in place:**

- r1: no non-tank on-attacker DoTs, no healer target pickers, no Army of the
  Dead in phase one and the winters; the free tank taunts Shamblings first.
  Verdict: works in all six comps.
- r2: the free tank taunts and picks a Shambling in its emerge's last 1.5 s,
  and spares ghouls its taunt 55.5-63 s after the last Shambling appeared.
  Verdict: works at 25n and for 25h's first Shambling.
- r3 (decision 11): DPS kill each held Shambling; a per-Shambling threat
  brake; every non-holder off him at 72% while a Shambling lives. Verdict:
  works at 25n; at 25h kills stay rare.
- r4: a Shambling is killable only once held at its tank; melee step out of
  its 2 yd boundary. Verdict: works.
- r5: winter healers first in the tank cluster; DPS brake on held Raging
  Spirits. Verdict: works in A and C, partial in B.
- r6: DPS take a Raging Spirit only once settled at a tank for 3 s.
  Verdict: works in all three (first-winter spirit melee 111 to 47).
- r7 (decision 33): phase two's leftover spirit held 16 yd north of the free
  tank's spot; melee behind their spirit. Verdict: works in A and C, partial
  in B; cost: his melee there 129 to 154.
- r8: Misdirection and Tricks only on the holder. Verdict: works in all six
  comps; cost: 25h Shamblings killed 12 to 5 of about 60.
- r9 (decision 47): phase one Power Word: Shield blanket from 8 s before each
  Infest (`lk.infest`). Verdict: pending.
- guide (decision 62): the video guide folded in: Enrage stunned in its cast
  and Tranquilized at any global cooldown; a reaper swap and an external on
  every Soul Reaper; one raid cooldown per Infest and heroic return; a
  non-paladin holder; Val'kyr melee/ranged split and the 41% push; phase
  three 32 yd out; lust again in phase three. Verdict: pending (`--guide`).

**Ideas tried and rejected:**

- Taunting 2.5 s before the emerge (reasoned in r2, never pulled): the 3 s
  aura fades first, and a taunt only matches top threat, so healing threat
  retakes it before the free tank hits it.
- A threat brake alone against spirit flips (r5): the taunt matches only the
  threat DPS built before it, and spells in flight, procs and DoTs carry a
  braked DPS past 130% by the aura's end.

**User answers in force:** the ICC decisions in
`docs/plans/icc-test-runs/icc-test-runs.PLAN.md`: zone buff off, loop order,
two tanks only (7), druids Innervate healers (8), DPS kill each Shambling once
the add tank holds it, him above 70% while one lives (11, in since r3),
phase two's leftover spirits held 12+ yd north of the spare tank's spot (33,
built r7), Infest shields in phase one (47, built r9), and before phase two
Infests once a window shows phase one's work (59), five healers at 25 (61),
the video guides folded in, then one window for kill data and no polish
rounds until the user says (62). Decision 48 (externals once phase two's
entry is fixed) is replaced by round guide's external on every Soul Reaper.

**Open questions** (recommendation after each):

1. Spread for each Defile (WT; VG "spread for Defile")? No: keep the target
   run; Defile killed 8 at 25n on `f89dd28f9`.
2. Drag him to the Val'kyrs to cleave them (WH)? No: his frontal and the
   spirits' cones would move with him through the stack.
3. Warlocks and hunters near the edge for the Val'kyrs (WH)? No: no bot code
   takes them back up.
4. Anesthetic Poison on an Enrage (WH)? No: bots don't manage weapon poisons.
5. Cleave the ghouls down (VG sheet)? No: they are the plague's fodder, and
   the curers deliver it to the pile.
6. The add tank beside him at the throne side (VG phase one map)? No: the
   pile at A keeps Shockwave off the holder and melee.
7. A warlock's Infernal as a Val'kyr stun (VG)? No: its impact stun on a
   flying carrier is untested, and the kit rotation already chains stuns.
8. Army of the Dead, stuns and knockbacks on Vile Spirits (VG)? No: bots
   can't aim ghouls or a knockback away from the stack; the soaker and
   ranged handle them.
9. Divine Sacrifice when a Vile Spirit reaches the raid (VG)? No: its burst
   hits within 5 yd, and Divine Sacrifice is in the Infest turn.
10. The sheet's healer split (two on the tanks, one flexible, two on the
    raid)? No: the shared healer engine has no per-healer assignment.
11. Soulstones on two healers, the balance druid and his tank (VG)? No: a
    warlock-wide change outside this boss.

**Watch next** (the window after round guide):

- `--guide` per pull: `enrage` open 0 with `stopped` above 0; `reaper swap`
  every one; `reaper cover` two thirds or more, `lk.external` notes on each;
  `infest cover` half or more, `lk.cover` notes at each Infest; `return
  cover` every heroic return; `lust` PASS; `tanks` PASS in A and C (B has no
  paladin); `valkyr split` every wave; `valkyr drops` 0; `push` no bucket
  past 41%; `side` 28 yd or more (was 18.7).
- r9 (`--infest`): `lk.infest` windows in every phase one pull, members
  shielded at each 25h hit well above 0.6-3.2.
- Cost: healer throughput while Divine Hymn or Tranquility channel; the
  Shambling melee and Shockwave deaths with stunners leaving casts; Val'kyr
  drops at 25n after the 41% push.

## Round guide

**Read:** the video guide `_guides/text/the-lich-king.video.md` with its
sheet maps (`img/sheet/the-lich-king/`), the review's section on it, and the
older WT and WH guides where it is silent. Baseline `--guide` (new reader
section) on the four newest traces, build `f89dd28f9`: 25n
`631_12_the-lich-king_1796730473` (A), `631_20_the-lich-king_1796730471`
(A), 25h `631_59_the-lich-king_1796730553` (C),
`631_60_the-lich-king_1796730550` (A). `postmortem.py --coverage` on
`631_20` and `631_60`: every silent node handles a phase those pulls never
reached or a case that never arose (totem swap), none dead.

**Baseline** (25n `631_12`, `631_20`; 25h `631_59`, `631_60`):

| Line | `631_12` | `631_20` | `631_59` | `631_60` |
|---|---|---|---|---|
| enrage | 4: tranq 3, open 1 FAIL | 4: tranq 4 PASS | 3: tranq 2, open 1 FAIL | 3: tranq 1, gone 1, open 1 FAIL |
| reaper swap | - | 2/2 PASS | - | - |
| reaper cover | 0/1 FAIL | 0/7 FAIL | - | - |
| infest cover | 0/12 FAIL | 0/20 FAIL | 1/4 FAIL | 2/4 PASS |
| lust | PASS | PASS | PASS | PASS |
| tanks | paladin holder FAIL | FAIL | FAIL | FAIL |
| valkyr split | 1/2 FAIL | 3/9 FAIL | - | - |
| valkyr drops | 0 PASS | 0 PASS | - | - |
| push | - | 17 DPS on a bucket past 41% FAIL | - | - |
| side | - | 18.7 yd FAIL | - | - |

No Enrage was cut short in its cast (`stopped` 0 everywhere); no return from
Frostmourne.

**Root cause, Enrage:** `AssignTranquilize` picked a hunter only while
`CanCastSpell` passed in the 250 ms duty pass, global cooldown and casting
included, so a busy hunter was skipped and nothing else answered on normal.

**Tactics changed** (all difficulties unless the mechanic is heroic only):

- Enrage: two stunners per cast, global cooldown under the cast's time left,
  dropping their cast; hunters assigned at any global cooldown, kept, and
  pulled off a cast for a landed Enrage; chained stuns on one no hunter
  answers (`Jobs/LichKingControl.cpp`, `State/LichKingTick.cpp` reads the
  cast).
- Soul Reaper: the free tank taunts on every one; one external per victim
  (Pain Suppression, Hand of Sacrifice, Guardian Spirit; `lk.external`).
- Infest: one raid cooldown per hit in phases one and two and per heroic
  return, in turn over Aura Mastery, Divine Sacrifice, Anti-Magic Zone,
  Divine Hymn, Tranquility (`lk.cover`); their class nodes blocked in phases
  one and two (`Jobs/LichKingInfest.cpp`).
- Tanks: a non-paladin holder first (`PreferredHolder`).
- Val'kyrs: melee on the first carrier, ranged on the second; the free tank
  out of the pool; from 41% in phase two no buckets and no siphoner pick.
- Phase three anchor 32 yd out (`SIDE_R`, was 20); lust also in phase three
  once no Raging Spirit lives.
- Review: the cover holder's cast is broken inside its window (it waited on
  `CanCastSpell`, so a healer mid heal or moving missed it); the add tank's
  Enrage button waits while a stun holds the Shambling.

**Answers replaced:** plan decision 48 (externals waited on phase two's
entry); the boss doc's WH lines "swap once the tank has nothing left",
"Enrage answered by hunters only, stuns only on heroic Frenzy", "lust in
phase one" and balanced Val'kyr buckets.

**Dead code removed:** `ReaperUncovered` (`LichKingTanks.cpp`),
`HoldsRagingSpirit` and the balanced `DealBuckets` (`LichKingValkyrs.cpp`;
`IccBalancedGroupSizes` stays, Blood-Queen, Marrowgar and Saurfang use it),
the reader's "Frenzy is heroic only" branch. `ICC_BUCKET_MARKERS`,
`IccRtiNameForBucket` and `IccEnsureIconOn` have no caller but sit in shared
`ICCSharedHelpers`, left alone.

**Not applicable:** heroic Spirit Warden (normal only here); the sheet's
"Wicked Spirits" are two adds, both handled; dragging him to the edge at 40%
(he walks to C wherever he stands).

**New coordinates** (z 840.857, gameobject floor, navprobe can't read it):
phase three anchors (him) east (503.63, -2156.66), west (503.63, -2092.66);
holder (503.63, -2159.66), (503.63, -2089.66); free tank (505.00,
-2160.42), (502.26, -2088.90); stack centres (503.63, -2151.66),
(503.63, -2097.66), nodes within 4 yd of them.

Shared code: none.

**Next window should show:** see Watch next.
