# Polish log: Lady Deathwhisper (25N, 25H)

Trace slug `lady-deathwhisper`, raids `iccn` (25n) and `icch` (25h), DC scenario
`icc-deathwhisper`: Marrowgar set done, dropped on the stairs at (-540, 2211,
57.05); DC engages her on the main tank, cutting her intro; her room's
Deathspeakers despawned; the ICC zone buff is off. Comps: 25 2 tanks, 4 healers;
10 2 tanks, 2 healers. Reader `tools/botobs/bosses/lady_deathwhisper.py`
(`--summary` runs `--barrier`, `--pickup`, `--adds` and `--shades`; `--cleave`
reads the Shadow Cleave stand, `--healers` the healer stand), tests in
`tools/botobs/tests/test_lady_deathwhisper.py`. Mechanics and decisions:
`docs/raids/icecrown-citadel/lady-deathwhisper.md`. Older rounds:
`history/lady-deathwhisper.md`.

## State

**Fight model.** Phase 1: Mana Barrier keeps her health full out of her mana
(25N x1200, 25H x1500 mana modifier; 25H 6.4M mana against 33.5M health);
phase 2 starts on the first hit at least her remaining mana, wipes all threat,
and on heroic she can't be taunted. Phase 1 waves of 7 at 25 (3 per door,
alternating 2+1 fanatic/adherent, 1 at the entrance at x -524 on the stairs
behind the raid) from 5 s, every 60 s (N) or 45 s (H); heroic phase 2 adds 3
from one door every 45 s. 25H Cult Fanatic damage modifier 80.5 (25N 56.3),
Deformed 241.5: a swing kills cloth in one or two hits. Every fanatic kind
casts Shadow Cleave on its victim, first at 14-16 s, then every 9.5-11 s: a
104 degree cone (60 on 10N), 8 yd plus the target's 1.5 yd reach, and anyone
within 2 yd of the fanatic. Adds open on a random player and go to healers on
heal threat; between waves the tanks wait at their door stands. Phase 2: every
12 s 3 shades (25H) each chase the player nearest its spawn bar her victim,
rooted 2 s, then 5.1-5.3 yd/s for 5 s; the first swing lands at about 7 yd and
blasts 20 yd round the victim for ~23k (25H; 25N hits the victim only), on a
raid Frostbolt Volley keeps low. A bot mid-cast runs no triggers, so it can't
dodge.

The barrier no longer breaks early: mod-dungeon-scale's local commit `1092464`
(decision 43) keeps a creature's mana percent on a rescale, in every build from
`42a171ef9`. 25N phase 1 now drains to a break at 2:41-4:19 (median 2:50). 25H
drains a median 0.27-0.35% a second per composition, needing about 5 min of
phase 1; no 25H pull got there (21-71% left at the wipe).

What kills 25H on `42a171ef9`: every pull wipes in phase 1. A fanatic pile
kills the first tank in all 30, at 0:30-4:08 (median 1:18; A 1:38, B 1:15,
C 1:19): 1-5 fanatics on it, 3-8 up, 80-217k taken in its last 10 s, from
fanatic melee, Necrotic Strike and Shadow Cleave. Melee spent 64-68% of phase 1
on adherents: fanatics lived a median 41.5 s (120 of 276 dead by the first
tank death), adherents 20.5 s (210 of 264). Then the cascade: fanatic melee
18.6 deaths a pull, Shadow Cleave 6.7, Necrotic Strike 2.3.

**Status on `42a171ef9`.** 25N: A 10/10, B 10/10, C 10/10 clean (kills
3:58-5:52, median 4:12, 0-5 deaths; slower than 1:44-5:11 only because phase 1
now runs in full): done rule met. 25H: A 0/10, B 0/10, C 0/10, all wipes,
29-33 deaths, 1:45-4:53 (median 2:41).

**Open failures, 25H, ranked** (30 pulls, `42a171ef9`; 50 pull-minutes before
the first tank death):

1. The first tank dies under a fanatic pile in phase 1 in 30 of 30 pulls: R6
   (decision 42).
2. Shadow Cleave 201 deaths, 19 before the first tank death; melee bystander
   hits before it 361, 254 of all 395 on bots reading `blocked`.
3. Fanatic melee 559 deaths (24 before the first tank death), Necrotic Strike
   69, adherent melee 28.
4. The barrier needs about 5 min of phase 1 at 0.3% a second; no pull lasted
   past 4:53.
5. A dying tank with under 2 healers in 40 yd over its last 10 s in 5 of 30;
   a tank holding adds had none 10-22% of the time: R6 (decision 41).
6. Phase 2, unseen on `42a171ef9`: on `6e1e78f04` Vengeful Blast 36, her melee
   35, Frostbolt Volley 31 non-tank deaths before the first tank death.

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
  composition, too slow for the tanks to outlast.
- R4 pickup tank (`ldw.pickup`, `TankPick` `pickup`, redirects onto it):
  works in every composition (Round 5 verdict).
- R5 Shadow Cleave stand (`ldw.cleave`, `DeathwhisperCleave.cpp`): partial,
  kept. Before the first tank death ranged and healer bystander hits 25 and 9
  (121, 45 on `6e1e78f04`), Shadow Cleave deaths 19 (42); melee 361 in 50
  pull-minutes (396 in 76), mostly `blocked` in a pile.
- R6 melee fanatics first while the barrier holds (decision 42) and healer
  stand (`ldw.heal`, `DeathwhisperHealers.cpp`, decision 41): verdict due.

**Tried and rejected.**

- Decision 29 at normal (R3, run on `98994c87b`): 25N gained nothing (the
  early break still ended 26 of 30 phase 1s) and lost 4 phase 1 tank deaths
  against 0, 30 deaths against 16; heroic only, per the decision.

**User answers in force.** Two tanks, four healers at 25 (decisions 7, 8). The
loop runs without asking; plan questions go to the user once per window
(decision 12). Phase 1 tanks wait 24 yd in front of their side's middle door
before each wave, not on her (decision 13, amended on Custom `b9db6b426`);
hunters Misdirect the entrance add onto the nearer tank as it spawns (decision
14). Phase 1 ranged damage dealers stay on her while melee kill the adds,
heroic only since normal lost by it on `98994c87b` (decision 29). A change runs
at every difficulty unless its mechanic is heroic only or a window shows normal
loses by it (decision 30). Healers stay within 40 yd of the tanks (decision
41). Melee kill fanatics before adherents in phase 1, at every difficulty
(decision 42). mod-dungeon-scale keeps the mana percent on a rescale (decision
43, module commit `1092464`). Done call: 25N met on `e01f91cf8` (30 of 30),
`fbd076c73` (A 9, B 10, C 10), `0f8518b8e` (30 of 30), `98994c87b` (A 10, B 9,
C 10), `6e1e78f04` (A 10, B 10, C 10) and `42a171ef9` (30 of 30); no change may
cost 25N.

**Open questions.** None.

## Round 6 (`42a171ef9`)

**Read.** `w139-lady-deathwhisper-25n-job3.md`,
`w139-lady-deathwhisper-25h-job4.md`; `--barrier`, `--cleave` and `--adds` over
all 60 traces; scratch scripts for deaths by blow before the first tank death,
the first tank death (adds on it, damage and heals in its last 10 s, healers
in 40 yd), add lifetimes, melee picks before it and healer positions.

**Deaths.** 25N: 30 kills, 0-5 deaths, 36 in all, none over 6 of one
mechanic (fanatic melee 6, her melee 6, Consecration 4). 25H: 30 wipes, 29-33
deaths, all in phase 1; by blow A/B/C: fanatic melee 178/191/190, Shadow Cleave
69/51/81, Necrotic Strike 25/26/18, adherent melee 12/11/5. Non-tank deaths
before the first tank death (50 pull-minutes, 76 on `6e1e78f04`): fanatic
melee 24, Shadow Cleave 19, Dominate Mind victims' spells 14, her Shadow Bolt
3, Dark Martyrdom 2, adherent melee 1, Death and Decay 1, Hand of Sacrifice 1.

**Picked.** The change set is decisions 41 and 42; failure 1 is decision 42's
target and nothing ranked below it is both independent and small.

- Decision 42: the first tank died to a fanatic pile in phase 1 in all 30 25H
  pulls. `DpsPick` (`DeathwhisperTargets.cpp`) ranked melee by the physical
  school order, adherents first, so melee held adherents 64-68% of the time
  before the first tank death and fanatics 21-23% (deformed 0-2%).
- Decision 41: 25H healers stood at a median x -581 (y 2206-2213), 54 yd from
  her and about 35 yd from each door stand; in icch5 and icch2 at (-575, 2209),
  39-41 yd from both. Past `HealDistance` 38.5 yd `PartyMemberToHeal` adds
  30 to health, so a tank there drew no healer unless under 70% and 30 points
  below everyone nearer. A tank holding adds had no healer in 40 yd A 13%,
  B 22%, C 10% of the time
  (2.9-3.3 of 4 on average); the first tank to die averaged under 2 over its
  last 10 s in icch5 (1.6), icch2 (0.8), icch27 (0.0, its healer dead),
  icch20 (2.0) and icch29 (2.0).

**Fix (both plan answers).**

- `MeleeBarrierTier` in `DpsPick`: while the barrier holds, melee rank Deformed
  Fanatic, Cult Fanatic, Empowered Adherent, Cult Adherent, Reanimated
  Adherent, then her; hunters, casters and phase 2 keep their order. Every
  difficulty; the fanatic cap still skips a capped fanatic.
- `DeathwhisperHealers.cpp`, from the tick: a bot healer over 38 yd from any
  live, undominated tank (humans included) latches the first fitting spot:
  within 35 yd of every tank, nearest; else the min-max spot within 37; else
  one within 35 yd of more tanks than it now has within 38. Candidates on its
  line to, and rings round, the midpoint of the two tanks farthest apart,
  clear of every cleave cone (`LdwClearOfCleaves`, exposed from
  `DeathwhisperCleave.cpp`) and hazard, on a path crossing no hazard, on the
  floor and in sight of every tank, six tries. The walk (`icc lady deathwhisper
  healer`, `ACTION_MOVE + 7`, below the generic heal reach) ends at the spot,
  within 35 yd of every tank, or when the spot loses a tank, a cone or a
  hazard. A cleave stand, a Dominate Mind duty or a shade comes first. Probe
  `ldw.heal` (`in`, `walk`, `blocked`, `yield`); the scan now lists the raid's
  tanks every 200 ms. Reader: `--healers` (tested, not in `--summary`),
  `--adds` names the first dead tank with its healers over its last 10 s,
  `--barrier` adds melee picks. Shared code: none.

**Next window should show.**

- 25H `--barrier` melee picks: fanatic and deformed above half of phase 1,
  adherent well under 64-68%.
- 25H the first tank death later than 0:30-4:08 (median 1:18) or absent, fewer
  than 3-8 fanatics up at it; fanatic melee deaths under 18.6 a pull; melee
  cleave bystander hits on `blocked` bots under 254.
- 25H `--healers`: a tank holding adds with no healer in 40 yd under 10-22% of
  the time; the dying tank's last 10 s at 3 or more healers in most pulls;
  `ldw.heal` mostly `walk` and `in`, few `blocked`.
- 25N: at least 8 clean per composition; adherents now die last for melee, so
  watch adherent melee (2 deaths now) and Deathchill Bolt deaths.

**Previous fix verdict (R5 cleave stand).** Partial, kept; its mechanic is
Shadow Cleave on bystanders.

- 25H before the first tank death, melee/ranged/healer bystander hits: A
  171/19/4 (180/65/13 on `6e1e78f04`), B 107/6/3 (92/47/14), C 83/0/2
  (124/9/18); deaths by the blow A 8, B 7, C 4 (42 in all). Over 50 pull-minutes
  against 76, so ranged and healers fell 4-5 times, melee rose a minute.
- The bystander's stand at the hit: `blocked` 254, `walk` 116, `parked` 11,
  `clear` 8, `duty` 6, unset 3: the cone model holds (19 on `parked`/`clear`);
  melee in a pile on one tank find no spot in reach (`blocked`).
- 25N: 92 bystander hits over 126 pull-minutes, no death; A 10, B 10, C 10
  clean.
