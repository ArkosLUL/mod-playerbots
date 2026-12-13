# Polish log: Lady Deathwhisper (25N, 25H)

Trace slug `lady-deathwhisper`, raids `iccn` (25n) and `icch` (25h), DC scenario
`icc-deathwhisper`: Marrowgar set done, dropped on the stairs at (-540, 2211,
57.05); DC engages her on the main tank, cutting her intro; her room's
Deathspeakers despawned; the ICC zone buff is off. Comps: 25 3 tanks, 5 healers;
10 2 tanks, 2 healers. Reader `tools/botobs/bosses/lady_deathwhisper.py`
(`--summary` runs `--barrier`, `--pickup`, `--adds` and `--shades`; `--cleave`
reads the Shadow Cleave stand, `--healers` the healer stand, `--platform` who
stays on her platform and what took them off, `--kicks` the Frostbolt and
Deathchill Bolt kicks and class interrupts wasted on nothing kickable, `--kite`
the Deformed kite, its turns onto non-tanks and its kills, `--guide` the video
guide's tactics), tests in `tools/botobs/tests/test_lady_deathwhisper.py`.
Mechanics and decisions: `docs/raids/icecrown-citadel/lady-deathwhisper.md`.
Older rounds: `history/lady-deathwhisper.md`.

## State

**Fight model.** Phase 1: Mana Barrier keeps her health full out of her mana
(25N x1200, 25H x1500 mana modifier; 25H 6.4M mana against 33.5M health);
phase 2 starts on the first hit at least her remaining mana, wipes all threat,
and on heroic she can't be taunted. Berserk at 10:00 (core `EVENT_BERSERK`).
Phase 1 waves of 7 at 25, the same every wave: the low door
fanatic-adherent-fanatic, the high door adherent-fanatic-adherent, 1 at the
entrance at x -524 on the stairs behind the raid; from 5 s, every 60 s (N) or
45 s (H). Heroic phase 2 adds 3 from one door every 45 s, alternating. 25H Cult
Fanatic damage modifier 80.5 (25N 56.3), Deformed 241.5: a swing kills cloth in
one or two hits. Dark Transformation is a 2.5 s cast nobody can kick; the
fanatic swings as the Deformed the moment it ends. The Deformed runs 4 yd/s
against a tank's 7-8, but lands swings up to 8.2 yd off while both move. It is
tauntable (creature immunity 204 carries no taunt immunity). A kiting tank
builds no threat on it, so a bot with threat on it (a melee that hit the
fanatic before the cast, anyone hitting the Deformed) passes the tank and draws
it; one Necrotic Strike killed a melee from full. Reanimated adds carry twice
the 25N health at 25H (Cult Fanatic 543,855 against 271,928). Every fanatic
kind casts Shadow Cleave on its victim, first at 14-16 s, then every 9.5-11 s:
a 104 degree cone (60 on 10N), 8 yd plus the target's 1.5 yd reach, and anyone
within 2 yd of the fanatic. Adherents melee their victim and cast Deathchill
Bolt on it (2 s, every 9-13 s, kickable); Shroud of the Occult reflects spells,
so only a physical kick lands on a shrouded one (a Reanimated one only takes no
magic damage, 71234, so any kick lands). Kickable: her Frostbolt
(InterruptFlags 15), Deathchill Bolt and Blast (47); her Shadow Bolt is not
(0). Adds open on a random player and go to healers on heal threat. Phase 2:
every 12 s 3 shades (25H) each chase the player nearest its spawn bar her
victim, rooted 2 s, then 5.1-5.3 yd/s for 5 s; it blasts only on its own
victim, its first swing (71494 procs on its melee hit), 20 yd round the victim
for ~23k (25H; 25N hits the victim only). A bot mid-cast runs no triggers, so
it can't dodge until another bot's tick breaks the cast. Blink and Disengage
aim off the caster's current target, not the shade. Her combat reach is 6
(model 30893): Auto Shot needs 13.8 yd from her, and the generic flee moves a
caster targeting her inside 9.5 yd. Movement: reach melee and the stand walks
share `MOVEMENT_COMBAT`, so a reach move waits out the last walk's delay
(`IsWaitingForLastMove`).

The barrier no longer breaks early: mod-dungeon-scale's local commit `1092464`
(decision 43) keeps a creature's mana percent on a rescale, in every build from
`42a171ef9`. 25N phase 1 drains to a break at a median 2:52 (2:37-3:15 on
`347e9b710`; 7:05 under `f12edcb70`'s hold fire). 25H needs about 5 min of
phase 1: the break came in 16 of 30 on `b377e9b0b`, 13 on `6e62e1cd2`, 20 on
`f1cd37a61`, none on `f094c7a60`, 1 on `f6aff54e5` and `f12edcb70`, 3 on
`5d8570dba`, 6 on `852104884`, 9 on `347e9b710` (4:28-5:25).

What kills 25H on `347e9b710`: 30 wipes at 2:09-10:23 (median 32 deaths, best
30%), 21 with the barrier up, the first tank death a median 2:19: fanatic melee
431 (14.4 a pull; 15.8 on `852104884`, 10.3-12.2 before `f094c7a60`), Shadow
Cleave 137, adherent melee 100, her melee 65, Frostbolt Volley 53, Necrotic
Strike 51.

**Status on `347e9b710`** (the same Deathwhisper code as `852104884`). 25N: A
10/10, B 10/10, C 10/10 clean, 30 kills at 4:04-5:50: done rule met, `--guide`
failing in 24 of 30. 25H: A 0/10, B 0/10, C 0/10. R15 builds decision 179's
Deformed fix (stuck rule waived) and holds Blink and Disengage near a shade.

**Open failures, ranked** (`--guide` FAIL pulls on `347e9b710`, 25H then 25N,
30 each, per A/B/C):

1. Reanimated adds die fast: 25H 27 (10/10/7), 25N 0. Decision 152 `risen`
   picks gained nothing over two windows.
2. Deformed Fanatic kited: 25H 20 (5/7/8), 25N 5 (1/3/1). At 25H it turned
   onto a non-tank 72 times, back on a tank in 48 after a median 2.4 s (36
   right after that tank's taunt; 41 taunts took one off a non-tank, in 18
   pulls), melee picked it 224 times; 14 kills before the first tank death in
   9 pulls (melee 9, 7 of them hitting another add in its reach; tanks 5). R15
   builds decision 179.
3. Deathchill Blast kicked: 25H 20 (9/6/5).
4. No dominated player dies: 25N 9 (2/4/3), 25H 5 (2/1/2). Splash from many
   sources, a boss doc known gap.
5. 25N shades outrun 7 (3/2/2, 0 on `852104884`): 4 of 8 blasts right after a
   Disengage or Blink (R15), 2 on healers whose shade kept pace (slowed, a known
   gap), 1 on a Grand Firestone cast left unbroken.
6. 25N: takeover cooldowns 7 (2/3/2), center 5 (1/2/2, a median 8-11 yd), two
   tanks share her 4 (3/1/0), wave cleared before the push 4 (1/0/3), Vampiric
   Might 2, Deathchill Bolts 2 (0/1/1).
7. 25H, in the 9 pulls reaching phase 2: wave cleared before the push 9
   (7/2/0, 2-10 adds up), Frostbolt rotation 4 (3/1/0), next door's add tank
   and lust 3 each, pickup, center and takeover cooldowns 1; phase 1:
   Deathchill Bolts 7 (1/3/3), Frost Trap 3 (0/1/2), Vampiric Might 2, corners
   1.
8. 25H phase 1 collapse: fanatic melee 14.4 a pull against 10.3-12.2 before
   `f094c7a60`; the reanimated adds and the Deformed are its traced parts.
9. Healers spend about half their phase 1 effective healing on non-tanks
   (generic heal engine, not this boss's code).

Pass in every pull they apply to: 25N phase 2 pickup, lust, Frostbolt rotation,
reanimated adds, Deathchill Blast, Frost Trap, corners; area damage held for
Mind, Aura Mastery, Nitro and platform at both sizes; 25H shades, Frost
Resistance Aura.

**Fixes in place** (verdicts on `347e9b710`, FAIL A/B/C).

- R1 fanatic threat cap (`ldw.addcap`): partial, kept; misses DoTs, splash and
  spells in flight.
- R2 shade-cast hold, R11 shade cast break (`ldw.castbreak shade`): 25N 7
  (3/2/2), 25H 0; see R15's Blink and Disengage hold.
- R2 entrance owner (`ldw.entrance`), Misdirection duty (`ldw.md`): works.
  R2 door stands: the 25H phase 2 add tank only.
- R3 tank pick (`TankPick` `threat` tier), R4 pickup tank (`ldw.pickup`):
  works.
- R3/R4 phase 1 ranged on her (decision 29, `DpsPick` `onBarrier`): heroic
  only.
- R5 Shadow Cleave stand (`ldw.cleave`): partial, kept; 25H Shadow Cleave
  deaths 137.
- R6 melee fanatics first under the barrier (42), healer stand (`ldw.heal`,
  41): works.
- R7 Deathchill Bolt kick duty (`ldw.kick`): bolts 25H 7 (1/3/3), 25N 2.
- R8 entrance add to the tank holding the fewest adds (56): works.
- R9 corners (64), R10 platform, R11 spare front stand (143): 25H corners 1.
- R9 Frost Trap (64): 25H 3 (0/1/2).
- R9 Deformed kite (65), R11 from the cast, R12 reach plus 6, hop 12, charges
  blocked: works on the tank; R13's melee leave one a tank holds gained nothing
  over two windows (25H 20, 25N 2 then 5), replaced by R15.
- R9 shade escape, Nitro gating (66, 114), Aura Mastery, Divine Sacrifice
  (99): pass.
- R9 takeover cooldowns (67): 25N 7 (2/3/2), 25H 1.
- R9 spot interrupters, Frostbolt rotation (100): 25N 0, 25H 4 (3/1/0).
- R11 stand walk release (`ldw.release`): works.
- R12 hold reverted: works; 25N clean 10/10/10 on three builds.
- R12 `attack enemy player` block: works as a block; dominated deaths 25N 9,
  25H 5, the raid's area damage, pets and procs.
- R13 class interrupt hold (`LdwKickWasted`): works; Blast 25H 20, Bolts 7.
- R13 generic Polymorph block: works.
- R13 decision 152 `risen`: reanimated FAIL 29 then 27, no gain.
- R13 Vampiric Might reader rule: 25N 2, 25H 2.
- R15 decision 179: melee never pick a Deformed; non-tanks walk out of its
  reach from the cast (`ldw.dodge deformed`, victim cast break `ldw.castbreak
  deformed`); a tank taunts one off a non-tank. Not run yet.
- R15 hazard band holds Blink and Disengage. Not run yet.

**Tried and rejected.**

- Decision 29 at normal (R3, run on `98994c87b`): 25N gained nothing (the
  early break still ended 26 of 30 phase 1s) and lost 4 phase 1 tank deaths
  against 0, 30 deaths against 16; heroic only, per the decision.
- Nitro Boosts on every shade dodge (R2 to `f1cd37a61`): 25H 266 a window,
  25N 214, none left for a pickup; gated by decision 114 in Round 9.
- The R9 platform (`f094c7a60`): one ring for every class 3.3 yd behind her,
  an 8 yd return band with the generic movers free, the walk floor-checked
  from the bot: flee, reach spell and torch-post clips kept bots off it.
- Decision 148's fallback, 25N platform ranged holding fire on her with no add
  in reach (R11, `f12edcb70`): the break moved from 2:59 to 7:05, 6 of 30
  pulls met her berserk, the Frost Trap starved; dropped by decision 170.
- R13 melee leave a Deformed only while a tank holds it (`852104884`,
  `347e9b710`): once it turned onto a melee no tank held it and every melee
  picked it.

**User answers in force.** Three tanks, five healers at 25, two and two at 10
(decision 61). The video guide is the tactics source (decision 62). The loop
runs without asking; plan questions go to the user once per window (decision
12). Every mechanic the bots skip or botch in any pull is polished until they
do it in every pull it applies to, passed bosses too; polished needs the done
rule and every `--guide` line passing (decision 131). Phase 1: the raid on her
platform, each side's tank bringing its adds to the platform corners, a Frost
Trap between them (decision 64, replacing 13), the spare tank bringing its
adds to the Frost Trap spot (143); the Deformed Fanatic kited while casters
kill it (65), melee never on it, non-tanks out of its reach from the cast, a
tank taunting one off a non-tank (179). The takeover tank fires its damage
cooldowns (67). Shades: outrun, after the check that one blasts only on its
victim (66); Divine Sacrifice in turn for their blasts, Aura Mastery with Frost
Resistance Aura in turn for Frostbolt Volley (99); her tank dragging her off a
shade deferred (101). One fixed interrupter per adherent spawn spot, three
players taking turns on her Frostbolt, each with a backup (100); on heroic a
melee spot interrupter leaves its idle spot adherent for a Reanimated Adherent
(152). Nitro Boosts only where the run decides a death (114). Curse of Torpor
kicks and a death knight range tank skipped (98). Hunters Misdirect the
entrance add as it spawns (decision 14) onto the tank holding the fewest adds
(56). Phase 1 ranged stay on her while melee kill the adds, heroic only
(decision 29, with the Deformed and Reanimated picks). 25N platform ranged with
no add in reach hit her (148), never holding fire (170). A change runs at every
difficulty unless its mechanic is heroic only or a window shows normal loses by
it (decision 30). Healers within 40 yd of the tanks (41). Melee kill a
Reanimated Adherent, then fanatics, before adherents in phase 1 (42).
mod-dungeon-scale keeps the mana percent on a rescale (43, module commit
`1092464`). A tank holding a Cult or Deformed Fanatic presses its weakest
defensive from 60%, the others from 35% (57, not built yet). Stuck rule waived
for the Deformed kite in decision 177's form (179): rounds go on while each
round's fix holds for its own cause, and stop once one fails. Done call: 25N
met on `e01f91cf8`, `fbd076c73` (A 9, B 10, C 10), `0f8518b8e`, `98994c87b` (A
10, B 9, C 10), `6e1e78f04`, `42a171ef9`, `b377e9b0b`, `6e62e1cd2`, `f1cd37a61`
(30 of 30 where not given), `f094c7a60` (A 9, B 10, C 10), `f6aff54e5` (A 8 of
9, B 10, C 10), `5d8570dba`, `852104884` and `347e9b710` (A 10, B 10, C 10
each), missed on `f12edcb70` (A 10, B 6, C 8); no change may cost 25N.

**Open questions.** None open: (r11) answered by decision 170, (r14) by
decision 179.

## Round 15 (on `347e9b710`)

**Read.** `w151-lady-deathwhisper-25n-job13.md`,
`w151-lady-deathwhisper-25h-job14.md`: 30 traces each; `--guide`, `--kite` and
`--shades` over all 60; scratch scripts for each Deformed's cast (bots within
12 yd, their picks and targets, its victims after the cast, the first tank
death), each 25N shade blast (the victim's casts and `ldw.dodge` notes before
it), taunts on a Deformed.

**Deaths.** 25N: 30 kills at 4:04-5:50, median 1 death: fanatic melee 13 (10
pulls), Explosive Trap 3, her melee 3, Consecration 2, the rest 1 each. 25H: 30
wipes, figures in State.

**Stop rules.** 25N meets the done rule (10/10/10), `--guide` fails in 24 of
30. The Deformed kite runs under decision 179's waiver; nothing else was picked
three rounds running.

**Verdict on R13** (its second window, FAIL A/B/C): melee leave a held
Deformed, no gain: 25H 20 (7/5/8) then 20 (5/7/8), 25N 2 then 5 (1/3/1).
Class interrupt hold, holding: Blast 25H 21 then 20 (9/6/5), Bolts 4 then 7
(1/3/3), 25N 2 then 2. `risen` picks: reanimated 29 then 27 (10/10/7). Vampiric
Might rule: 25N 2, 25H 2.

**Picked: the Deformed** (decision 179). 25H: 67 Deformed, 72 turns onto a
non-tank, 48 back on a tank after a median 2.4 s, 36 of them right after that
tank's taunt (41 taunts took one off a non-tank, in 18 pulls), 224 melee
`deformed` picks; 81 kills, 14 before the first tank death in 9 pulls. Of those,
melee 9: 7 standing in its reach on another add (4 to one Shadow Cleave at
0.7-0.9 yd, icch21), 2 targeting it; tanks 5, 4 while kiting. 25N: 24
Deformed, 13 turns, 8 back after a median 0.9 s, 86 melee picks, 5 kills
(melee 4, 3 off it; a tank 1). Example: icch25 (A) cast 3:44.2 on its tank
with melee 5.0-9.4 yd off; its tank dead at 3:46.6, it took the melee Icibar,
Icibai and Icibat in turn, Icibar picking `deformed` 2.7 yd off it. Causes:
`DpsPick` skipped it only while a tank held it (`DeathwhisperTargets.cpp:146`);
nothing moved a non-tank out of its reach; `TankPick` left a loose one to its
barrier side's tank alone.

**Picked: 25N shades.** 8 blasts in 398 shades (1 death); 13 Blink or
Disengage while chased (25H 3). 3 blasts right after a Disengage (iccn25 Icnzau
4:10.8, iccn19 Icntau 4:38.8, iccn2 Icncaj 3:55.3), 1 after a Blink (iccn13
Icnnag 2:58.3): each fired as `ldw.dodge` turned none just past 15 yd and leapt
back toward the shade, since both aim off the current target.

**Fixes.**

1. `DpsPick` skips a Deformed or transforming fanatic for every melee
   (`DeathwhisperTargets.cpp:146`).
2. Every non-tank bot gets a `Deformed` hazard (`DeathwhisperHazards.cpp`
   `BuildHazards`): its melee reach plus 6 yd, plus 12 for its victim
   (`LdwDeformedTrigger`), dodged from the cast's start with its own cast
   interrupted; the victim's cast is broken by any bot's tick
   (`LdwBreakShadeCasts`, `ldw.castbreak deformed`).
3. `TankPick` takes a Deformed on a non-tank ahead of every loose add, from
   any side: the nearest tank within 30 yd, taunt ready, that takes adds (one
   kiting none first); other tanks leave it (`DeathwhisperTargets.cpp:304`).
4. The hazard band also blocks Blink and Disengage
   (`DeathwhisperDefinition.cpp:112`).
5. Reader: `--kite` counts turns onto non-tanks, melee picks, walks out and
   cast breaks; `--shades` counts Blink or Disengage while chased.

**Next window should show:** melee `deformed` picks 0 (25H 224, 25N 86);
`ldw.dodge deformed` walks; a turned Deformed back on a tank in more than 48 of
72 and under 2.4 s; Deformed kills before the first tank death near 0 (25H 14,
25N 5); kite FAIL under 25H 20, 25N 5; 25N shades FAIL under 7 with 0 Blink or
Disengage while chased; 25N still 10/10/10 with the break near 2:52; melee
damage on adds beside a Deformed (held within its reach plus 8.5 yd) not
slowing the kill order.

**Not picked**, not root-caused this round: reanimated 25H 27; Blast 25H 20;
dominated 25N 9, 25H 5 (splash); 25N takeover cooldowns 7, center 5, tank
share 4, push 4; 25H push 9.
