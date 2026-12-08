# Polish log: Lady Deathwhisper (25N, 25H)

Trace slug `lady-deathwhisper`, raids `iccn` (25n) and `icch` (25h), DC scenario
`icc-deathwhisper`: Marrowgar set done, dropped on the stairs at (-540, 2211,
57.05); DC engages her on the main tank, cutting her intro; her room's
Deathspeakers despawned; the ICC zone buff is off. Comps: 25 2 tanks, 4 healers;
10 2 tanks, 2 healers. Reader `tools/botobs/bosses/lady_deathwhisper.py`
(`--summary` runs `--barrier`, `--pickup`, `--adds` and `--shades`; `--cleave`
reads the Shadow Cleave stand, `--healers` the healer stand, `--kicks` the
Frostbolt and Deathchill Bolt kicks), tests in
`tools/botobs/tests/test_lady_deathwhisper.py`. Mechanics and decisions:
`docs/raids/icecrown-citadel/lady-deathwhisper.md`. Older rounds:
`history/lady-deathwhisper.md`.

## State

**Fight model.** Phase 1: Mana Barrier keeps her health full out of her mana
(25N x1200, 25H x1500 mana modifier; 25H 6.4M mana against 33.5M health);
phase 2 starts on the first hit at least her remaining mana, wipes all threat,
and on heroic she can't be taunted. Phase 1 waves of 7 at 25, the same every
wave: the low door fanatic-adherent-fanatic, the high door
adherent-fanatic-adherent, 1 at the entrance at x -524 on the stairs behind
the raid; from 5 s, every 60 s (N) or 45 s (H). Heroic phase 2 adds 3 from one
door every 45 s, alternating. 25H Cult Fanatic damage modifier 80.5 (25N 56.3),
Deformed 241.5: a swing kills cloth in one or two hits. Every fanatic kind
casts Shadow Cleave on its victim, first at 14-16 s, then every 9.5-11 s: a
104 degree cone (60 on 10N), 8 yd plus the target's 1.5 yd reach, and anyone
within 2 yd of the fanatic. Adherents melee their victim and cast Deathchill
Bolt on it (2 s, every 9-13 s, kickable); Shroud of the Occult reflects
spells, so only a physical kick lands on a shrouded one (a Reanimated one only
takes no magic damage, 71234, so any kick lands).
Adds open on a random player and go to healers on heal threat; between waves
the tanks wait at their door stands. Phase 2: every 12 s 3 shades (25H) each
chase the player nearest its spawn bar her victim, rooted 2 s, then 5.1-5.3
yd/s for 5 s; the first swing lands at about 7 yd and blasts 20 yd round the
victim for ~23k (25H; 25N hits the victim only), on a raid Frostbolt Volley
keeps low. A bot mid-cast runs no triggers, so it can't dodge.

The barrier no longer breaks early: mod-dungeon-scale's local commit `1092464`
(decision 43) keeps a creature's mana percent on a rescale, in every build from
`42a171ef9`. 25N phase 1 drains to a break at 2:41-4:19 (median 2:50). 25H
drains a median 0.27-0.35% a second per composition, needing about 5 min of
phase 1: 25H pulls got there in 16 of 30 on `b377e9b0b` (3:50-5:26), 13 on
`6e62e1cd2` (3:44-5:21).

What kills 25H on `6e62e1cd2`: all 30 wipe at 2:00-10:01 (median 4:47; A
4:35-8:54, B 3:08-7:40, C 2:00-10:01). The first tank dies at 0:19-9:17
(median about 3:32), 21 of 30 in phase 1, the high door's tank first in 15 of
those 21. Fanatic melee led the dying tank's last 10 s in 17 of the 21. Its
health falls fast: of the 17 seen under 35%, the median lived 3.6 s more
(0.3-12.0), and 4 more died with no snapshot under 35%. Over its last 20 s
the defensive ladder pressed Barkskin 6 times, Frenzied Regeneration 3,
Divine Protection 2, 5 others once, and found none ready 3. Up to the first
tank death the high door's tank held 2.05 adherents and 0.80 fanatics on
average, the low's 1.17 and 0.78.

**Status on `6e62e1cd2`.** 25N: A 10/10, B 10/10, C 10/10 clean (kills
3:52-5:38, median 4:14, 0-5 deaths): done rule met. 25H: A 0/10, B 0/10,
C 0/10, all wipes, 28-34 deaths.

**Open failures, 25H, ranked** (30 pulls, `6e62e1cd2`):

1. The first tank dies in phase 1 in 21 of 30, fanatic melee leading; the
   35% defensive valve fires a median 3.6 s before death. Question Q2.
2. The high door's tank holds more adherents: the high door spawns two a
   wave, and the nearer-tank rule gave the high tank 115 of 174 entrance
   adds, 52 of them while it held more adds than the low. R8 (decision 56).
3. Phase 2 (reached in 13 of 30): her melee 64 deaths, Frostbolt Volley 50.
4. The cascade after the first tank death: fanatic melee 323 deaths, adherent
   melee 137, Shadow Cleave 85, Necrotic Strike 33.
5. Healers spend about half their phase 1 effective healing on non-tanks
   (generic heal engine, not this boss's code); at the open, in 2 pulls the
   high door's tank died by 0:23 with at most 1 healer in 40 yd.

**Fixes in place.**

- R1 fanatic threat cap (`ldw.addcap`): partial, kept; misses DoTs, splash and
  spells in flight (49 of 110 25H takers capped in the 6 s before, on
  `98994c87b`).
- R2 shade-cast hold and no Dominate Mind duty while chased: works; mid-cast
  victims 58 of 96 blasts to 1 of 59, Vengeful Blast deaths 131 to 74.
- R2 door stands (`ldw.door`), entrance owner (`ldw.entrance`), Misdirection
  duty (`ldw.md`): works; 6 of 233 25H phase 1 adds never held before the first
  tank death, wave first-hold median 3.3 s.
- R3 tank pick (`TankPick` `threat` tier): works; 25H fanatic losses 2.6 to
  1.2 a pull-minute, on a loose-add pick 216 of 297 to 34 of 110.
- R3/R4 phase 1 ranged on her (decision 29, `DpsPick` `onBarrier`): heroic
  only; 25H ranged on her 60-99% of phase 1, drain a median 0.27-0.35%/s per
  composition.
- R4 pickup tank (`ldw.pickup`, `TankPick` `pickup`, redirects onto it):
  works in every composition (Round 5 verdict).
- R5 Shadow Cleave stand (`ldw.cleave`, `DeathwhisperCleave.cpp`): partial,
  kept; 25H Shadow Cleave deaths 201 on `42a171ef9`, 96 on `b377e9b0b`.
- R6 melee fanatics first while the barrier holds (decision 42): works; melee
  phase 1 picks fanatic 68-89%, adherent 1-20% (64-68% adherent before);
  fanatic melee deaths 18.6 to 11.8 a pull, Shadow Cleave 6.7 to 3.2; first
  tank death median 1:18 to about 3:22.
- R6 healer stand (`ldw.heal`, decision 41): works; a tank holding adds had no
  healer in 40 yd 0-15% of the time (10-22% before), one pull 44%.
- R7 Deathchill Bolt kick duty (`ldw.kick`, `DeathwhisperInterrupts.cpp`):
  works; 25H bolts before the first tank death kicked 10% to 69%, landed 85%
  to 29%, Deathchill Bolt deaths 59 to 43; the first tank death didn't move.
- R8 entrance add to the tank holding the fewest adds (decision 56,
  `EntranceTankPick` in `DeathwhisperTanks.cpp`): verdict due.

**Tried and rejected.**

- Decision 29 at normal (R3, run on `98994c87b`): 25N gained nothing (the
  early break still ended 26 of 30 phase 1s) and lost 4 phase 1 tank deaths
  against 0, 30 deaths against 16; heroic only, per the decision.

**User answers in force.** Two tanks, four healers at 25 (decisions 7, 8). The
loop runs without asking; plan questions go to the user once per window
(decision 12). Phase 1 tanks wait 24 yd in front of their side's middle door
before each wave, not on her (decision 13, amended on Custom `b9db6b426`);
hunters Misdirect the entrance add as it spawns (decision 14) onto the tank
holding the fewest adds, the nearer on a tie (decision 56). Phase 1 ranged
damage dealers stay on her while melee kill the adds, heroic only since normal
lost by it on `98994c87b` (decision 29). A change runs at every difficulty
unless its mechanic is heroic only or a window shows normal loses by it
(decision 30). Healers stay within 40 yd of the tanks (decision 41). Melee kill
fanatics before adherents in phase 1, at every difficulty (decision 42).
mod-dungeon-scale keeps the mana percent on a rescale (decision 43, module
commit `1092464`). Done call: 25N met on `e01f91cf8` (30 of 30),
`fbd076c73` (A 9, B 10, C 10), `0f8518b8e` (30 of 30), `98994c87b` (A 10, B 9,
C 10), `6e1e78f04` (A 10, B 10, C 10), `42a171ef9`, `b377e9b0b` and
`6e62e1cd2` (30 of 30 each); no change may cost 25N.

**Open questions.**

- Q2 (amends the boss doc's defensive windows): a 25H tank's only health
  window is under 35%, and it presses the weakest ready button. On
  `6e62e1cd2` the first tank to die in phase 1 lived a median 3.6 s past 35%
  (17 seen there; 4 more died from above it), so the button came too late or
  too small. Open a window at 60% while the tank holds a Cult or Deformed
  Fanatic, still weakest first, keeping 35% for the rest? Recommended: yes, at
  every difficulty (decision 30), with 25N's cooldown use read in the window
  after. Failure 1 was picked in R6 and R7: a fix for it next round is its
  third.

## Round 8 (`6e62e1cd2`)

**Read.** `w142-lady-deathwhisper-25n-job1.md`,
`w142-lady-deathwhisper-25h-job2.md`; `--kicks`, `--barrier`, `--adds` and
`--healers` over all 60 traces; scratch scripts for the entrance adds the new
rule would move, and each phase 1 dying tank's health and `ldw.defensive`
answers over its last 20 s.

**Deaths.** 25N: 30 kills, 0-5 deaths (median 1), 27 in all: fanatic melee
5, her melee 4, the rest player and pet spells (2 each at most); no Deathchill
Bolt death. 25H: 30 wipes, 28-34 deaths; by blow fanatic melee 323, adherent
melee 137, Shadow Cleave 85, her melee 64, Frostbolt Volley 50, Deathchill
Bolt 43, Necrotic Strike 33, Shadow Bolt 25, Deathchill Blast 21, Vengeful
Blast 19.

**Picked.** The change set is decision 56, failure 2, as the window assigned.
Failure 1 ranks first, but its next lever, a defensive window, is a plan
change (Q2), and nothing else ranked is both independent and small.

- `--adds` `held until`, 25H: the high door's tank 2.05 adherents and 0.80
  fanatics on average, the low's 1.17 and 0.78; the high door's tank died
  first in 15 of 21 phase 1 tank deaths.
- Entrance adds, 25H: 174, the high tank owning 115, the low 55. At first
  sighting 63 went to the tank holding more other adds, 52 of them the high
  tank (40 adherents, 23 fanatics); 107 of 174 went to the one holding the
  fewest, 41 on a tie. 25N: the high tank 90 of 93, 14 to the one holding more.
- Root cause: `NearestEntranceTank` (`DeathwhisperTanks.cpp:55`) took the
  nearest fitting tank, whatever it held; the high stand is 0.6 yd nearer.

**Fix.**

- `EntranceTankPick` (`DeathwhisperTanks.cpp`): of the bot tanks that fit
  (undominated, not her tank in phase 2), the one with the fewest other live
  adds on it, the nearer to the add on a tie. Latched at first sighting and
  re-picked the same way when the owner stops fitting, as before; the
  Misdirection duty follows the owner unchanged. Every difficulty; 10H's phase
  2 entrance add keeps her tank out, leaving one candidate.
- `FewestAddsTank` now also picks the phase 2 pickup tank (`LdwUpdatePickup`),
  unchanged in behaviour: she is not in the add list.
- Reader: `--adds` totals the pull's entrance adds by owner, with how many went
  to the tank holding the fewest other adds at first sighting and how many of
  those on a tie; each entrance line lists every tank's other adds then. Three
  tests; `--summary` 2.0-3.3 KB over the 60 pulls. Shared code: none.

**Next window should show.**

- 25H `--adds` `entrance adds`: almost all on the tank holding the fewest (107
  of 174 now), the low tank owning well over 55 of about 174.
- 25H `held until`: the high tank's adherent lead (2.05 against 1.17)
  narrower; the high door's tank first to die in fewer than 15 of the phase 1
  tank deaths.
- 25N: at least 8 clean per composition; only 14 of its 93 entrance adds
  change owner.

**Previous fix verdict (R7).** Works on its mechanic in every composition,
kept.

- 25H bolts before the first tank death, kicked and landed: A 477 and 224 of
  706, B 394 and 147 of 553, C 320 and 136 of 468; in all 69% kicked (10% on
  `b377e9b0b`), 29% landed (85%). `ldw.kick` was on 1148, its holder made
  1074 of the 1191 kicks. Deathchill Bolt deaths 59 to 43.
- The outcome didn't move: first tank death median 3:22 to about 3:32, 21 of
  30 in phase 1 on both builds; phase 2 reached in 13 against 16, one build,
  no regression call.
- 25N: nearly every bolt kicked (0-1 landed a pull); melee phase 1 picks
  fanatic 33-45%, adherent 0-13%, the rest her; A 10, B 10, C 10 clean.

