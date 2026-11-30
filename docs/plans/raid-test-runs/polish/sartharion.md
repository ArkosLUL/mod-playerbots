# Polish log: Sartharion (25N and 10N, three drakes)

Trace slug `sartharion`, raid `os`, DC scenario `os-sartharion`: dropped on the platform's south floor
at (3236, 500), 52 yd from him; DC engages him on the main tank; every trash entry despawned (his engage
calls in every creature within 500 yd); all three drakes up, the hard mode. A wipe despawns the drakes
still alive or killed in the pull and respawns them 20 s later. Comps: 25 3 tanks, 5 healers (one holy
paladin), a hunter or two; 10 2 tanks, 3 healers, 5 damage dealers. 25 main tank / off-tank / second
off-tank: A prot paladin / prot warrior / blood DK, B prot warrior / prot paladin / bear, C prot paladin /
blood DK / bear. 10 (members by name suffix): main tank / off-tank, healers (the first one named goes into
the realm): A prot paladin / blood DK, disc priest, holy paladin, resto shaman; B prot warrior / bear, disc
priest, holy paladin, resto shaman; C prot paladin / bear, disc priest, resto shaman, holy priest. Damage
dealers the same in all three: rogue, mage, frost death knight, hunter, enhancement shaman. No second off-tank, no
warlock (no soulstone), C no beacon. Reader `tools/botobs/bosses/sartharion.py` (`--summary`; `--waves`,
`--corridor`, `--drag`, `--offtank`, `--drakes`, `--realm`, `--targets`, `--windows`, `--defensives`,
`--beacon`, `--platform`, `--pace`, `--portal`, `--tankheal`, `--wavecover`, `--wavehots`, `--drakebreath`,
`--flamebreath`, `--loose`, `--deaths`), tests in `tools/botobs/tests/test_obsidian_sanctum.py`. Mechanics
and decisions: `docs/raids/obsidian-sanctum/sartharion.md`. Older rounds: `history/sartharion.md`.

## State

Done rule (the user): 25n met in window 96; the 10-man check is 8 of 10 clean kills per roster design at
10n. A kill counts only with three drake landings in `--offtank` (a `Tenebron`, `Shadron` and `Vesperon`
spot anchor each; `landing` is only inbound). **The 25-man play must not change**: gate a 10-man change on
`LoneOffTankRaid` (no second off-tank at the pull), as all of r12 and r13 is.

**Fight model, both sizes.** Drag settles by 0:10. Flame Breath every 10 s from 0:08. Waves at 20 s, then
every 25 s, side random. Tenebron lands 0:31-0:40, Shadron 1:13-1:18, Vesperon 2:11-2:15. Eggs hatch at 1:20 into
six whelps, again at 2:22 if Tenebron lives; Tenebron dead before 1:20 hatches none. Acolytes: Shadron's (Gift
of Twilight: Sartharion immune, +50% fire) 1:29-1:33, Vesperon's (Twilight Torment: +75% fire and shadow taken,
1712 per damaging hit) 2:43-2:47, each again 32 s after it dies. An acolyte runs to the squad and fights within
10 yd of the portal; it outlives its drake.

**At 25 (met).** Tenebron dead 1:22, Shadron 2:15, Vesperon 3:09, Sartharion 7:35 (medians). An acolyte dies
in 7-10 s, two realm trips a pull, 6% of the fight, three healers out.

**At 10 (w100, 73 pulls).** Health: each drake 1.59M (25: 3.63M), Sartharion 4.08M (12.5M), acolyte 272k
(453k), whelp 91k, Lava Blaze 36k; tanks and main tank ~30k, damage dealers ~22k. Tenebron 32% at 1:12, 9% at Shadron's
first acolyte, dead 1:54; Shadron 63% and Vesperon 96% at 2:43; Shadron died once (5:04). The drakes lose 22.6k a second with the
squad out (20k without Heroism), 2.7k with it in; 38-40k at 0:57-1:08, Heroism up and all five in reach (6.5-7.5k each), 16k at 1:12-1:24
after the off-tank dragged Tenebron to Shadron's spot. Melee out of reach 37%: 56% of the time under a wave, 31% else. A trip 20 s, an acolyte's
life 16 s (first), 20-21 s later; half the damage dealers shifted 52% of 1:29 to the first death. Off-tank in his last 10 s:
5.6k a second taken, 3.0k healed (Shadron 2.0k, Vesperon 1.4k, blazes 0.8k, Torment procs 0.5k, whelps 0.3k). Healers' mana 62% at 2:00,
50% at 3:00, 46% at 4:00, 26% at 5:00, so about 6:00.

**Can (b) kill? Not expected, r13 included** (model of drake rates and trips; it gives w100 Shadron dead 6:10; the one pull that
killed him did at 5:04, the longest had him at 14% at 5:33). Rates are damage a second on the drakes with the squad out, without Heroism: w100 20k: Shadron 6:10, kill 11:08; r13 at
21.5k with the mage out: Shadron 4:50-5:10, kill 9:15-9:35; with Q13 (a) 24.5k: 4:11, 7:53; 27k: 6:45; 29k: 6:10;
33k, every damage dealer always in reach: 5:00. The healers last to about 6:00, the raid's first death is at 3:08, its longest pull 6:14.

**Composition status.** 25n: window 96 (62bd17742, r10) A 20 of 20 clean, B 17, C 18 (16 needed); all 57
kills of 62 with three landings. 10n, no kill: window 97 (a0e2d1def, r10) 0 of 24 / 25 / 24; window 98 (b59b5c059,
r11) 0 of 25 / 24 / 26; window 100 (6b58fc1e0, r12) 0 of 24 / 26 / 23.

**Open failures at 10, ranked (w100, first deaths of 73 pulls: off-tank 21, healer 16, main tank 14, melee 11, ranged 11):**

1. Under Torment or the trips, 2:05-4:20: 54 pulls, 28 of them after 3:20. Off-tank, main tank (15 of 42 Flame Breaths under both
   auras killed him) and healers fall while the squad is in; the trips take the fight: (b) itself.
2. The first trip, 1:33-1:46: the off-tank or a healer dead in 13 (1 / 8 / 4; w98 4), to whelps, Tenebron and Shadron. Tenebron
   dead by then: 0 of 10, alive 13 of 63. r13 (wave stand, mage out); Q13.
3. Melee out of reach 37%: half of it behind the off-tank's drake walks (205 yd a pull), a fifth standing still in a wave's gap
   (r13), a quarter on the way to and from the portal.
4. A melee on Tenebron before 1:00 (his melee or breath): 4.

**Fixes in place (all confirmed at 25 unless said):**

- r1 portal walks go onto the portal; shifted bots skip the opener. r4 portal use waits for the server's
  7.78 yd sphere.
- r2 area taunts zeroed for assist tanks near him. r3 Q1 gap healers under a left wave; Q2 Tenebron's spot
  (3266, 561).
- r5 Q3 main tank buttons only at a Gift or Torment wave or under 25%. r7 Q5 his last button held for the
  first Torment wave, no Avenging Wrath, Lay on Hands (Q7) or Divine Shield on himself. r8 a warrior keeps
  Demoralizing Shout on him.
- r6 threat brake, 90% / 80%. r8 drag: the corner is left only once Sartharion has stopped.
- r7 Q4 beacon on the main tank; r8 Q6 its paladin goes into the realm last.
- r8 chase (`sartharion.chase`), r9 it yields to a landing and to another drake on him; second off-tank off the drakes.
- r10 Q8 HoTs before each wave.
- r11 (10): two healers out, the last living one never enters, the lone off-tank's taunts on adds off healers.
- r12 (10), verdict in round 13: retreat and entry health, realm focus, the burst on Tenebron, melee off the landing, spent fissures,
  main tank button under both auras, healers' X, Fire Resistance Aura. Kept; the user is being asked about them.
- r13 (10): Q11, Q12, melee's stand under a wave; not pulled yet.

**Tried and rejected:**

- r3 split buttons (a button at each split while Shadron or Vesperon live): they went at
  0:20-1:10, where he takes the least, leaving none for the Gift and Torment waves. Replaced r5.
- r12 healers' externals on the main tank under both auras: Pain Suppression is in the realm, Hand of Sacrifice (30 yd)
  out of his reach; only C's Guardian Spirit would count.
- r13 melee's return to the platform (they walk to the raid line): 18 times in 73 pulls on a drake, the rest at 0:08.

**User answers in force:**

- Q1 (2026-11-29, yes): under a left wave two healers take the main tank's gap (Y ~508, X 3240-3250),
  the rest stay; right waves stay split. Built r3.
- Q2 (2026-11-29, yes): Tenebron's tank spot (3266, 561), its right-wave fallback (3266, 535.5). Built r3.
- Q3 (2026-11-29, yes): the main tank spends its defensives at any wave while Gift of Twilight or Twilight
  Torment is up, and at 25% health. Built r5.
- Q4 (a) (2026-11-30, yes): the holy paladin keeps Beacon of Light on the main tank all fight. Built r7.
- Q5 (a) (2026-11-30, yes): no Avenging Wrath for the main tank; while Vesperon lives his last
  defensive waits for the first Torment wave; a paladin skips the Gift. Built r7.
- Q6 (a) (2026-11-30, yes): the portal squad's healers are the lowest-guid ones without the beacon duty;
  the beacon paladin goes only when too few others are left. Built r8.
- Q7 (2026-11-30, yes): the paladin main tank's own Lay on Hands stays barred while his last button waits.
- Q8 (2026-11-30): HoTs on the main tank before a right wave (built r10).
- Q10 (b) (2026-11-30, "for now"): 10n keeps both realms, with r11's one healer in and two out; (a) (ignore
  Shadron's portal) and (c) (drakes first) come back only if (b) does not kill, after a fair try: not built, not asked.
- r11's 10n job changes (2026-11-30, yes): one healer in, the lone off-tank's taunts on adds off healers.
- Q11 (a) (2026-11-30, yes): Vesperon's acolyte first when both are fresh. Built r13.
- Q12 (a) (2026-11-30, yes): the mage stays out on every trip and kills blazes and whelps, then the drake. Built r13.
- r12's 10n choices (2026-11-30, yes): tank buttons under both auras and no hold under 25%, realm retreat under 30% and entry
  at 60%, Fire Resistance Aura, realm focus by lowest health, burst on Tenebron.

**Open questions:** Q13 (round 13). Q9 (leave 3 s later for a right wave) is withdrawn.

**Explained, not defects:** `sartharion.wave` (252 flips) and `.corridor` (99) are each wave's
none-side-none cadence per bot, which the churn table counts as A-B-A; `.wavehot` the same per healer. The
main tank drops his target while Gift of Twilight is up (Sartharion immune); he keeps the aggro. The banner
lists `sartharion.brake` as absent on a pull where no damage dealer neared his threat, `.beacon` in a raid
with no holy paladin (10n C), `.platformdealer` at 25. After the main tank's death the stripped squad steps in and out of an empty realm
several times a second until the evade ends. `--drakes` counts a dead Tenebron's stale last row as loose. A window's second pull of a
pool starts with Heroism and long cooldowns spent. A late entry at Shadron's second acolyte (2:18-2:23) mostly waits out the 2:25 wave.

## Round 13 (window 100, build 6b58fc1e0, 10n, judges r12; builds Q11 and Q12)

Read: window 100 jobs 2 and 4 (73 pulls, all traces), window 98's 75 for the baseline; the reader, scratch scans.

**r12 verdict: the raid lives 13 s longer and fewer die shifted; the two fixes meant to add damage did nothing.** w98 in brackets:

| | pulls | first death | end | died shifted | Tenebron dead | melee out of reach | pulls with a late entry at Shadron's 2nd / Vesperon's 1st |
|---|---|---|---|---|---|---|---|
| A | 24 | 3:05 (2:55) | 4:12 (3:31) | 0.5 (2.1) | 1:53 (2:04) | 39% (42) | 19 of 24 (19 of 25) |
| B | 26 | 3:03 (2:53) | 3:45 (3:15) | 0.5 (1.4) | 1:55 (2:00) | 36% (34) | 19 of 26 (20 of 24) |
| C | 23 | 3:11 (2:57) | 3:48 (3:32) | 1.0 (2.3) | 1:54 (2:03) | 37% (35) | 16 of 23 (18 of 26) |

- **Met:** died shifted under 1 (1.9), retreats 5.3 a pull (6.8 / 4.4 / 4.6), damage dealers lost first in the realm 8 of 73 (15 of 75).
- **Half:** Tenebron at 1:12 32% (53%), at Shadron's first acolyte 9% (25%), dead 1:54 (2:03), not 1:45; every pull still hatched.
  Flame Breaths under both auras: 15 of 42 killed him, 21% of pulls (22 of 43, 29%), not 10%. First death 3:08 (2:55), not 3:10.
- **Missed:** late entries (54 of 73 pulls, 57 of 75; the share met by a fissure fell from 1.3 a pull to 0.7, the rest wait out the
  2:25 wave or walk 28 yd from the east spot). Melee out of reach (37%, 37%): the landing walk is gone (15.5 to 0.3 s a pull), and
  the same seconds went into running after the drakes the off-tank drags.
- **Costs.** (1) The first trip: the off-tank or a healer dead at 1:33-1:46 in 13 of 73 (4 of 75). Whelps live 42 s (28) since
  Heroism and potions are gone when they hatch, and Shadron's first acolyte 16 s (13). With Tenebron dead at the acolyte 0 of 10, alive 13 of 63. (2) The first Torment wave met a
  button in 50 of 63 (65 of 65), since none is held under 25%; the main tank died in it in 2 (2). Both come from choices the
  user is being asked about, so neither is backed out: burst on Tenebron took 16 points more off him, and the kept button saved nobody.

**Where the damage goes.** Out of reach 103 melee-seconds a pull, 5.5k a second each: 53 while the off-tank walks a drake (landings 72 yd,
out of a wave and back 116), 31 to and from the portal, 20 standing still in a wave's gap. `615_43` 0:45-0:54: Tenebron stays on his spot under a
left wave, the corridor dodge sends melee from (3254, 563) to Y 551, 13 yd off him, and they stand there 7 s though (3255, 559) is as clear:
`reach melee` is held while a wave lives, and `drake rear` fires only for a bot not behind him. `615_39` 0:48-0:53 the same at the right wave's spot, 12 yd along one gap.

**Built, all only in a raid with one off-tank** (25n unchanged):

1. **Q11**: Vesperon's acolyte counts 10% lower, so it goes first when both are fresh and stays so. It will seldom matter: of 68 overlaps in 73
   pulls 5 were fresh, the rest met a Shadron's already worked on, which r12's nearest-death rule finishes.
2. **Q12**: `PlatformDealer`, struck with the squad: the lowest-guid mage bot. All three designs bring one (arcane), so no composition is without;
   a raid with none keeps out its lowest-guid other caster bot, one with no caster nobody. His death picks no other. While an acolyte is up he
   kills adds within 30 yd, blazes before whelps and the lowest health first, then the drake; between trips he is on the drake. He
   does 2.7k a second in the realm against 6.5k outside, the biggest loss of the five.
3. **Melee's stand under a wave** (bug, `MeleeWaveStand`): in reach of their drake on ground the wave misses, outside the breaths and fissures.
   Review: never ahead of its flank, where a parry hastens the drake on the off-tank; in w100 only such a point was clear
   16% of melee's wave seconds on a drake.

Reader: `--platform` (both acolytes up, which of two fresh ones died first, what the dealer kept out hit), `--pace` (Tenebron at the first acolyte, melee out of reach under
a wave), tests. Shared code: none.

**Q13 (plan): how does a 10-man get Tenebron dead before the first realm trip?** Today the lone off-tank leaves Tenebron's spot at 1:07 and drags him, at about
40%, 45 yd west to meet Shadron: for 12 s he loses 16k a second instead of 38k, 15% of his health, and he is at 9% when the acolyte
comes; the squad then leaves him, Shadron and six whelps on the off-tank for 20 s (failure 2). (a) Shadron is held where Tenebron and Vesperon are, the east rim (3266, 556), taunted as
he comes into range, so nothing is dragged west at 1:07 and east at 2:05, and melee stand outside Flame Breath; and the squad enters the first portal only once a Tenebron at
15% or less is dead (4-7 s, one more breath under Gift). Costs: Shadron is on a healer or caster for 2-4 s, and the walk to the portal is 28 yd, not 16.
(b) Only the second: no new spot. (c) As now. Recommended: (a); it holds whatever Q10's answer becomes.

**Can (b) kill?** No, not with r12, Q11, Q12 and the wave stand: see State. (b) needs 28k a second on the drakes with the squad out, without
Heroism; the raid does 20k, r13 brings about 1.5k and longer trips. The same model with Shadron's portal ignored kills at 7:32 with 21.5k, 6:20 with 25k.

**Next window should show** (30 pulls): melee out of reach under a wave below 40% (56%), in all below 32% (37%); Tenebron dead at the first acolyte in a third
of the pulls (10 of 73); off-tank or healer dead at 1:30-1:50 under 8% (18%); `kept out` with no entry, adds over half of his time with an acolyte up;
an add on a healer under 12% of the time (16%); the drakes lose 24k with the squad out (22.6k). No kill expected. Watch: trips longer
than 24 s, melee killed by Shadow Breath or Flame Breath under a wave, the mage's deaths.
