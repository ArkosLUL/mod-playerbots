# Polish log: Lady Deathwhisper (25N, 25H)

Trace slug `lady-deathwhisper`, raids `iccn` (25n) and `icch` (25h), DC scenario
`icc-deathwhisper`: Marrowgar set done, dropped on the stairs at (-540, 2211,
57.05); DC engages her on the main tank, cutting her intro; her room's
Deathspeakers despawned; the ICC zone buff is off. Comps: 25 2 tanks, 4 healers;
10 2 tanks, 2 healers. Reader `tools/botobs/bosses/lady_deathwhisper.py`
(`--summary` runs `--barrier`, `--adds` and `--shades`), tests in
`tools/botobs/tests/test_lady_deathwhisper.py`. Mechanics and decisions:
`docs/raids/icecrown-citadel/lady-deathwhisper.md`. Older rounds:
`history/lady-deathwhisper.md`.

## State

**Fight model.** Phase 1: Mana Barrier keeps her health full out of her mana
(25N x1200, 25H x1500 mana modifier); phase 2 starts on the first hit at least
her remaining mana, wipes all threat, and on heroic she can't be taunted. Phase 1
waves of 7 at 25 (3 per door, alternating 2+1 fanatic/adherent, 1 at the
entrance at x -524 on the stairs behind the raid) from 5 s, every 60 s (N) or
45 s (H); heroic phase 2 adds 3 from one door every 45 s. 25H Cult Fanatic damage
modifier 80.5 (25N 56.3), Deformed 241.5: a swing kills cloth in one or two hits.
Adds open on a random player and go to healers on heal threat; between waves
the tanks wait at their door stands. Phase 2: every 12 s 3 shades (25H) each
chase the player nearest its spawn bar her victim, rooted 2 s, then 5.1-5.3
yd/s for 5 s; the first swing lands at about 7 yd and blasts 20 yd round the
victim for ~23k (25H; 25N hits the victim only), on a raid Frostbolt Volley
keeps low. A bot mid-cast runs no triggers, so it can't dodge.

What kills 25H, two regimes on `0f8518b8e`. No barrier break (15 of 30): her
mana drains 0-0.12% a second with adds up, 0.05-0.52% with none
(`--barrier`; ranged on her 10-28% of phase 1), so phase 1 never ends;
fanatics on non-tanks (lost by a tank or never held) and Shadow Cleave beside a
tanked fanatic until a tank dies (1:16-9:01). Break at 14-33 s (15 of 30): a
phase 2 grind of Vengeful Blasts, Frostbolt Volley, fanatics, and her melee on
non-tanks at the open.

**Status on `0f8518b8e`.** 25N: A 10/10, B 10/10, C 10/10 clean (kills
1:47-4:13, 0-2 deaths): done rule met. 25H: A 0/10, B 0/10, C 0/10, all wipes,
28-33 deaths, 1:35-9:44 (median 4:27).

**Open failures, 25H, ranked** (30 pulls, `0f8518b8e`; before the first tank
death, 114 pull-minutes, in brackets):

1. Fanatic melee 330 (130). Non-tank deaths to adds: 97 lost by a tank, 78
   never held. 297 fanatic losses: the tank on a loose add in 216, the taker
   capped in the 6 s before in 193 (R3 fix).
2. Phase 1 without a break never ends (15 of 30 pulls): R3 decision 29 change.
3. Unexplained barrier break at 14-33 s (15 of 30): see Open questions.
4. Phase 2 (15 pulls): Vengeful Blast 74 (71), 58 of 59 blasts on a free victim
   the chase doesn't save; Frostbolt Volley 71 (45); her melee 85 (30), 22
   within 20 s of the open, while no tank is on her (a tank picks her only once
   she is on it or no add is left to it; both 50-60 yd off holding a wave).
5. Shadow Cleave 115 (34).
6. Necrotic Strike 40, adherent melee 33, Consecration 20 (Dominate Mind),
   Shadow Bolt 20, Death and Decay 14.

**Fixes in place.**

- R1 fanatic threat cap (`ldw.addcap`): partial, kept; misses DoTs, splash and
  spells in flight (193 of 297 25H takers capped in the 6 s before).
- R2 shade-cast hold and no Dominate Mind duty while chased: works; mid-cast
  victims 58 of 96 blasts to 1 of 59, Vengeful Blast deaths 131 to 74.
- R2 door stands (`ldw.door`), entrance owner (`ldw.entrance`), Misdirection
  duty (`ldw.md`): works; 9 of 653 phase 1 adds never held, first hold median
  3.1 s, entrance Misdirected in 84 of 94.
- R3 tank pick (`TankPick`: taunt-ready grab, held Cult or Deformed Fanatic
  at 95% risk `threat`, fanatics first): verdict due on the next window.
- R3 phase 1 ranged on her (decision 29, `DpsPick` `onBarrier`; casters still
  take a Reanimated Fanatic first): verdict due on the next window.

**Tried and rejected.** None yet.

**User answers in force.** Two tanks, four healers at 25 (decisions 7, 8). The
loop runs without asking; plan questions go to the user once per window
(decision 12). Phase 1 tanks wait 24 yd in front of their side's middle door
before each wave, not on her (decision 13, amended on Custom `b9db6b426`);
hunters Misdirect the entrance add onto the nearer tank as it spawns (decision
14). Phase 1 ranged damage dealers stay on her while melee kill the adds, on
every difficulty unless normal loses by it, then heroic only (decision 29).
Done call: 25N met on `e01f91cf8` (30 of 30), `fbd076c73` (A 9, B 10, C 10)
and `0f8518b8e` (30 of 30); no change may cost 25N.

**Open questions.**

- Unexplained barrier break (investigation, no user call): her mana goes from
  99.9% to 0 between two snapshots. 25N at 18-34 s in 26 of 30 pulls on
  `e01f91cf8`; 25H at 14-33 s in 15 of 30 on `0f8518b8e` (16 on `fbd076c73`,
  3 on `e01f91cf8`). No roster player's `dealt` jumps by 1M at a break. In 9
  of the 15 25H breaks a new Kor'kron Vanquisher (37035) is first seen in that
  snapshot on the rampart above (z 200, 67 yd off), and its respawns also come
  without a break: a lead, not a cause.

## Round 3 (`0f8518b8e`)

**Read.** `w130-lady-deathwhisper-25n-job3.md`, `w130-lady-deathwhisper-25h-job4.md`;
`--summary` of all 30 25H traces; scratch scripts over all 30 for deaths before
the first tank death by phase, fanatic losses with the tank's `ldw.target` and
taunt cooldown, wave holds, mana snapshots and Vanquisher sightings at each
break; `631_97` fanatic losses row by row.

**Deaths.** 25N: 30 kills, 0-2 deaths, 16 in all: 11 to players under Dominate
Mind (Maul, Blade Flurry, Sweeping Strikes and others), her melee 3. 25H: 30
wipes, 28-33 deaths; a pull: fanatic melee 11.0 (10.1 on `fbd076c73`), Shadow
Cleave 3.8, her melee 2.8, Vengeful Blast 2.5 (4.4), Frostbolt Volley 2.4.
Before the first tank death (114 pull-minutes, 78 on `fbd076c73`): fanatic
melee 130 (72 in phase 1, 58 in phase 2), Vengeful Blast 71, Frostbolt Volley
45, Shadow Cleave 34, her melee 30.

**Picked.** Adds lost by a tank: fanatic melee leads both phases, and R2 closed
the never-held side (9 of 653 phase 1 adds). Over the 297 fanatic losses before
the first tank death, the tank's `ldw.target` was a loose add in 216, a held
add in 75, her in 6; in the phase-1-only pulls its class taunt was cooling
down in 187 of 204; the taker had been capped (`ldw.addcap` 1) in the 6 s
before in 193.

Root cause: `TankPick` (`DeathwhisperTargets.cpp:141` on the base) takes the
nearest loose add before any held one, so a tank whose taunt is cooling down
walks off and stops hitting its fanatic; the damage dealers' 90% cap can't
recall threat already under way (DoTs ticking, splash, spells in flight, heal
threat), so the top rival passes 110% (melee) or 130% (ranged) and takes it.
`631_97` 3:54.2: tank Ichkam Dark Commands a loose add; Ichkag's Arcane Barrage
and a Corruption on Ichkam's fanatic carry it over, and at 3:57.2 it goes to
Ichkag.

**Fix (bug: tanks are meant to hold their adds).** `TankPick`
(`DeathwhisperTargets.cpp:165`) now picks: her while she is on the tank in
phase 2; a loose add of its own within taunt range while its class taunt is
ready (`EncounterHelpers::ClassTauntReady`), fanatics first, then the nearest
(`loose`); a held Cult or Deformed Fanatic whose top threat outside the tanks
reached 95% of the tank's (`LdwPullShare`, `DeathwhisperBrake.cpp:90`;
`LDW_TANK_RISK`), the highest ratio first, the current kept unless another's
is 0.1 higher (`threat`); else the nearest loose add, fanatics first; a held
add, the current first; her. 95% sits above the damage dealers' 90% cap, so
the tank answers a leak past the cap, not a damage dealer held at it. A
Reanimated Fanatic stays out of `threat` (review fix): uncapped and the
casters' first target, it would sit above 95% and pin the tank, which as a
warrior or bear can't hurt it; tanks held 33 of the 37 that rose in the 30
25H pulls, a warrior or bear in 21 holds. One code path,
every difficulty; a player tank is untouched. Reader `--adds`: per fanatic
loss the tank's pick and whether the taker was capped in the 6 s before
(`fanatic_losses`), tested. Shared code: none.

**Next window should show.** 25H `--adds` fanatic-loss line: `loose` well
under 216 of 297 and `threat` picks in `ldw.target`; fanatic losses (2.6 a
pull-minute) and non-tank deaths to lost adds (97, 0.85 a minute) down; never
held still near 9 of 653 phase 1 adds, first hold median about 3 s. 25N stays
at least 8 clean per composition.

**Decision 29 (the user's answer to Q3, after the round).** `DpsPick`
(`DeathwhisperTargets.cpp:90`): while Mana Barrier holds, a ranged bot
(`!IsMelee`, hunters too) skips every add but a Reanimated Fanatic, which a
caster still takes first since melee can't hurt it, and picks her (`boss`).
The entrance Misdirection duty and a player's skull still come first; tanks
and phase 2 are unchanged. One code path, every difficulty. Reader
`--barrier` (in `--summary`, tested): the break and her mana before it, the
drain a second with and without a live add, ranged phase 1 picks. Shared
code: none.

Baseline, `--barrier` over all 60 traces: 25H, the 15 pulls with no early
break drain 0-0.12%/s with adds up (most 0.04-0.10), 0.05-0.52 with none,
ranged on her 10-28% of phase 1, 13.7-100% left at the wipe; the other 15
break at 14-33 s from 99.9-100%. 25N: 28 break at 18-34 s from 98-100%;
`631_71` and `631_87` drain it by 2:45 and 2:51 (0.22%/s with adds up,
0.96-1.01 with none, ranged on her 53%).

**Next window should show (decision 29).** Ranged phase 1 picks nearly all
`boss` (rest `entrance`, `reanimated fanatic`). 25H: drain with adds up well
over 0.12%/s; pulls with no early break reach a drained break (from under 1%)
before the first tank death; phase 1 fanatic losses to ranged down (14 of 17
in `631_97`). Its cost, adds on melee alone: never held and first hold near
R2's (9 of 653, 3.1 s), non-tank deaths to adds not up; and a break mid-wave
with both tanks at the doors: her melee within 20 s of the phase 2 open not up
per open (22 in 15 opens). 25N must still show 8 of 10 clean per
composition, median kill near 1:56, deaths to adds near 1 in 30, and a
drained phase 1 under 2:45. If 25N loses clean pulls or kill time by it over
the trend, the rule goes heroic only (decision 29).

**Previous fix verdict (R2).**

- Shade-cast hold: works. 25H victim mid-cast 1 of 59 blasts (58 of 96);
  blasts a phase 2 pull 3.9 (6.0); Vengeful Blast deaths 74 (131) over 15
  phase 2 pulls (16): A 41 from 29 blasts, B 8 from 12, C 25 from 18. The 58
  free victims caught are the chase gap.
- Door stands, entrance owner, Misdirection duty: works. Both tanks at their
  stand for 44 of 64 later phase 1 waves; 9 of 653 phase 1 adds never held;
  first hold median 3.1 s (p75 5.3); entrance adds Misdirected in 84 of 94,
  median 0.6 s, held at 4.3 s. Non-tank deaths to never-held adds 78 (84)
  over 114 pull-minutes (78): A 28, B 26, C 24. Her melee rose to 85 (78), 30
  before the first tank death (25), 22 within 20 s of the open: the stands
  hold both tanks on a wave when the barrier breaks.
- 25N: A 10, B 10, C 10 clean, kills 1:47-4:13, 0-2 deaths, no Vengeful Blast
  death.
