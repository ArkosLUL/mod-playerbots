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
dealers the same in all three: rogue, mage, death knight, hunter, enhancement shaman. No second off-tank, no
warlock (no soulstone), C no beacon. Reader `tools/botobs/bosses/sartharion.py` (`--summary`; `--waves`,
`--corridor`, `--drag`, `--offtank`, `--drakes`, `--realm`, `--targets`, `--windows`, `--defensives`,
`--beacon`, `--platform`, `--portal`, `--tankheal`, `--wavecover`, `--wavehots`, `--drakebreath`,
`--flamebreath`, `--loose`, `--deaths`), tests in `tools/botobs/tests/test_obsidian_sanctum.py`. Mechanics
and decisions: `docs/raids/obsidian-sanctum/sartharion.md`. Older rounds: `history/sartharion.md`.

## State

Done rule (the user): 25n met in window 96; the 10-man check is 8 of 10 clean kills per roster design at
10n. A kill counts only with three drake landings in `--offtank` (a `Tenebron`, `Shadron` and `Vesperon`
spot anchor each; `landing` is only inbound) unless Q10 says otherwise. **The 25-man play must not change**:
gate a 10-man change on what the 25-man rosters lack (a second off-tank, four or more bot healers).

**Fight model, both sizes.** Drag settles by 0:10. Flame Breath every 10 s from 0:08. Waves at 20 s, then
every 25 s, side random. Tenebron lands 0:31-0:40, Shadron 1:13-1:18, Vesperon 2:11-2:15. Eggs hatch at 1:20 into
six whelps, again at 2:22 if Tenebron lives. Acolytes: Shadron's (Gift of Twilight: Sartharion immune, +50%
fire) 1:29-1:33, Vesperon's (Twilight Torment: +75% fire and shadow taken, 1712 per damaging hit)
2:43-2:47, each again 32 s after it dies.

**At 25 (met).** Tenebron dead 1:22, Shadron 2:15, Vesperon 3:09, Sartharion 7:35 (medians). An acolyte dies
in 7-10 s, two realm trips a pull, 6% of the fight, three healers out. What killed: the main tank in a right
wave (out of every healer's reach 1.8-10.9 s), then Sartharion on the raid.

**At 10 (w97, 73 pulls).** Health: each drake 1.59M (25: 3.63M), Sartharion 4.08M (12.5M), acolyte 272k
(453k), whelp 91k, Lava Blaze 36k. 8.8M for 5 damage dealers is 1.8M each, 25 has 23.3M for 17, 1.4M each.
The five deal 25k a second together (4-6k each, as at 25). Squad of 7 (5 damage dealers, 2 of 3 healers) in
the realm 1:29-1:43, 2:13-2:35, 2:43-3:02, 3:05-3:21 ...: trips 15, 22 and 19 s (medians), 47-48% of 1:29 to
the first death; drakes lose 3.3k a second meanwhile, 17.4k otherwise. Tenebron dies ~2:00, Shadron and
Vesperon end a pull at 60% and 95% (medians), no drake but Tenebron ever died. Main tank ~30k health: Flame Breath 12k median
to 1:35, 17-19k under Gift (27k most), melee 2k to 1:35, 5-6k after; off-tank 3.5-4k a second from two
drakes. A `reset` is an empty platform: both tanks and the one healer dead, everyone else shifted (44
pulls, 315 alive, 249 shifted 0.3 s before the end, the rest just stripped).

**Composition status.** 25n: window 96 (62bd17742, r10) A 20 of 20 clean, B 17, C 18 (16 needed); all 57
kills of 62 with three landings. w94 (r9) 20/14/19, w92 (r8) 15/10/17, w91 (r7) 17/13/12. 10n: window 97
(a0e2d1def, r10) A 0 of 24, B 0 of 25, C 0 of 24, no kill.

**Open failures at 10, ranked (w97, 73 pulls):**

1. Realm trips take the fight: nothing but Tenebron dies. Q10.
2. The lone healer outside: first death of 34 pulls (A 12, B 11, C 11); in his last 8 s 9.8k from
   Lava Blazes, 8.2k whelps, 5.5k Lava Strike. r11 (two out, the off-tank's taunts).
3. The off-tank first: 13 pulls, with Shadron, Vesperon and blazes on him and one healer out. r11 helps.
4. The main tank first: 13 pulls (B 8), 12 of 16 waves under Gift with no healer out and 9 of 143 with one;
   0 of 281 waves with all three out (no Gift yet). r11, Q10.
5. Second whelp hatch (2:22, Tenebron alive past it): melee from whelps 43 dead in 20 pulls.
6. Shadron's landing with Tenebron alive, 1:17: Shadow Breath, 2 pulls.
7. One healer for five damage dealers under Torment: 36k taken a trip (24k Twilight Shift, 10k Torment) against ~22k
   health. Replayed with only the first squad healer's heals, 0% of them would die on the first trip, 3% on the second,
   29-36% on the Torment one (a floor: he would heal more). Watch from r11 on.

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
- r8 chase (`sartharion.chase`), r9 it yields to a landing and to another drake on him.
- r9 confirmed w96 (62 pulls): second off-tank on a drake 1 stretch, 5 of 235 drake taunts wasted (w92 four
  in five), Shadow Breath dead before the main tank 5 (35), melee dead behind a drake in Flame Breath 7, all B (26).
- r10 Q8 HoTs before each wave: confirmed w96 (round 11).
- r11 two bot healers stay out of the realm in a raid of three, the last living one never enters, an
  off-tank without a second one taunts adds off healers. Not pulled yet.

**Tried and rejected:**

- r3 split buttons (a button at each split while Shadron or Vesperon live): they went at
  0:20-1:10, where he takes the least, leaving none for the Gift and Torment waves. Replaced r5.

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
- Q8 (2026-11-30): HoTs on the main tank before a right wave (built r10). The two healers at (3227, 526)
  only if B still died in right waves: he died in 4 of 170 and 25n is met, so not built.

- Q10 (b) (2026-11-30, "for now"): 10n keeps both realms, with r11's one healer in and two out; (a) and (c) come
  back only if (b) does not kill.
- r11's 10n job changes (2026-11-30, yes): one healer in, the lone off-tank's taunts on adds off healers.

**Open questions:** none. Q9 (leave 3 s later for a right wave) is withdrawn: 25n is met without it.

**Explained, not defects:** `sartharion.wave` (252 flips) and `.corridor` (99) are each wave's
none-side-none cadence per bot, which the churn table counts as A-B-A; `.wavehot` the same per healer. The
main tank drops his target while Gift of Twilight is up (Sartharion immune); he keeps the aggro. The banner
lists `sartharion.brake` as absent on a pull where no damage dealer neared his threat, `.beacon` in a raid
with no holy paladin (10n C). After the main tank's death the stripped squad steps in and out of an empty realm
several times a second until the evade ends (327 of 340 visits under 3 s).

## Round 11 (window 97, build a0e2d1def, 10n; window 96, build 62bd17742, 25n, judges r10)

Read: window 97 jobs 1 and 5 (73 pulls with an end, all traces), window 96 jobs 1 and 4 (62 traces), both
through the reader, the new `--platform` and scratch scans.

**r10 verdict (w96 against w91-92): confirmed.**

| | right waves | died in | kinds of 7 | HoTs and shields | Regrowth | Riptide | Prayer of Mending |
|---|---|---|---|---|---|---|---|
| A | 185 (344) | 0 (1) | 5.76 (4.17) | 28.0k (22.7k) | 61% | 65% | 54% |
| B | 170 (267) | 4 (19) | 5.89 (4.02) | 27.5k (21.3k) | 60% | 73% | 67% |
| C | 195 (337) | 3 (10) | 5.69 (4.06) | 26.6k (21.7k) | 60% | 64% | 58% |

Renew, Rejuvenation, Lifebloom and Earth Shield 94-100%; taken level (40k). B's deaths in right waves 7.1% to
2.4%. 25n met: nothing of it is touched.

**Stop rules.** 10n not polished (0 of 73); not stuck (first 10n round).

**What ends the pulls.** 55 of 73 first deaths came with at least five bots in the realm, 7 more with some, 1 within
10 s after a trip, 10 with nobody in (A 5, B 2, C 3). 135 tanks and 70 healers died on the platform during a trip; 181 trips left one healer
out, 34 none.

| | pulls | reset / wipe | first death | first to die: healer / main tank / off-tank / damage dealer | damage dealers in the realm, 1:29 to it |
|---|---|---|---|---|---|
| A | 24 | 14 / 10 | 2:56 | 12 / 1 / 5 / 6 | 48% |
| B | 25 | 11 / 14 | 2:32 | 11 / 8 / 3 / 3 | 48% |
| C | 24 | 19 / 5 | 2:51 | 11 / 4 / 5 / 4 | 47% |

Wipe or reset is only whether the squad was out when the tanks fell. A typical pull, os12 `615_12` (C): squad in at 2:45, off-tank dead
2:50, the one healer 2:55, main tank 3:06, reset with seven alive in the realm.

**What the 25-man plan does wrong with ten:**

1. The squad took two of three healers (bug, fixed): `OsPortalSquadOf` kept one out at any size.
2. Nobody re-checks it (bug, fixed): 25 of 434 healer entries were by the last healer on the platform (w96 0 of
   304), os1 `615_101`: healer dead 2:59, both squad healers back in 3:07, tanks dead 3:20.
3. No second off-tank, whose job the adds on the raid are (bug, fixed): 1.6 class taunts on an add a pull, his
   10 at 25; an add on a healer 40 of 121 s, in 32 of them within 30 yd with every drake the off-tank's, room for 5.2.
4. All damage goes in for every acolyte (plan, Q10).
5. Not the trouble: positions, the gap healers, the beacon, opener, brake, per-member damage (as at 25), blazes while the
   damage dealers are out (0.3-2 alive, as at 25).

**Built:**

- `OsPortalSquadOf` takes the healers to keep out (Sartharion 2, solo drakes 1 as before): three bot healers send one,
  two send one, four and five still two.
- `LastPlatformHealer` (`sartharion.realm` `lasthealer`): the last living healer outside, player or bot, never enters.
- `OffTankAddTauntTarget`, only in a raid with no second off-tank: his class taunt on a Lava Blaze or whelp on a
  healer, while every landed drake is his and none is inbound.
- Bots only act for themselves; 25n unchanged: five bot healers, a second off-tank, no last-healer entry in w96.

**Reader:** `--platform` (in `--summary`): trips with the healers left out and platform deaths, the damage dealers' share, acolytes,
adds on healers, the off-tank's add taunts, who was alive and shifted at the end. Test `EmptyPlatform`.

**Q10 (plan): how ten players take the three drakes.** Shadron's acolyte makes Sartharion immune and his fire 50% stronger, so
at 25 the squad goes in and it dies in 7 s. At 10 an acolyte takes five damage dealers 15-22 s, Shadron's and Vesperon's
come back 32 s after each death, and the damage dealers spend half the fight on them. Nobody hits Sartharion while a drake lives,
so his immunity costs a 10-man nothing until Shadron is dead.
(a) The 10-man guide's way, three drakes up: ignore Shadron's portal and kill Shadron on the platform; go in only for
Vesperon's acolyte (all five damage dealers, one healer; a second if they die in there, failure 7), kill that one only
and come out. The price is +50% fire on the main
tank from 1:30 to Shadron's death (est. 3:10) without a break.
(b) Three drakes, both realms as now, with r11's one healer in and two out.
(c) Kill the drakes first (each passed alone at 10) and check Sartharion alone.
Recommended: (a). With all three healers out the main tank died in 0 of 281 waves, and 10 of 73 first deaths came outside the
trips. Reckoned from 17.4k a second on drakes: Shadron dead ~3:10, Vesperon ~5:30, Sartharion by 9-11 min; tight at ilvl 213. If two
windows of (a) kill in under half the pulls, (c) is the next question.

**Next window should show** (r11 alone, before Q10): every trip `2 healer(s) left out`, none 0; first deaths of a
lone healer under 10 of 60 (34 of 73); off-tank add taunts 4 or more a pull (medians A 3, B 1, C 1), an add on a healer under
15% of the time to the first death (medians A 19%, B 30%, C 18%); drakes off every tank no worse; no kill expected, the first death later than w97's (2:56 / 2:32 / 2:51). Watch: damage dealers dead in the
realm on the 2:43 trip (failure 7).

**Shared code touched:** `Shared/OSShared` (a defaulted parameter, the solo drakes unchanged).
