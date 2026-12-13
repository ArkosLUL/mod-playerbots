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
the Deformed kite, its turns onto non-tanks, tanks left in its reach and each
kill, `--guide` the video guide's tactics), tests in
`tools/botobs/tests/test_lady_deathwhisper.py`. Mechanics and decisions:
`docs/raids/icecrown-citadel/lady-deathwhisper.md`. Older rounds:
`history/lady-deathwhisper.md`.

## State

**Fight model.** Phase 1: Mana Barrier keeps her health full out of her mana
(25N x1200, 25H x1500 mana modifier; 25H 6.4M mana against 33.5M health);
phase 2 starts on the first hit at least her remaining mana, wipes all threat,
and on heroic she can't be taunted. She never swings under the barrier (the
core returns before `DoMeleeAttackIfReady` while it holds). Berserk at 10:00
(core `EVENT_BERSERK`). Phase 1 waves of 7 at 25, the same every wave: the low
door fanatic-adherent-fanatic, the high door adherent-fanatic-adherent, 1 at
the entrance at x -524 on the stairs behind the raid; from 5 s, every 60 s (N)
or 45 s (H). Heroic phase 2 adds 3 from one door every 45 s, alternating. 25H
Cult Fanatic damage modifier 80.5 (25N 56.3), Deformed 241.5: a swing kills
cloth in one or two hits. Dark Transformation is a 2.5 s cast nobody can kick;
the fanatic swings as the Deformed the moment it ends. The Deformed runs 4 yd/s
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
`42a171ef9`. 25N phase 1 drains to a break at a median 2:55 (2:38-3:12 on
`eb505e4c1`; 7:05 under `f12edcb70`'s hold fire). 25H needs about 5 min of
phase 1: the break came in 13-20 of 30 on `b377e9b0b` to `f1cd37a61`, 0-3 on
`f094c7a60` to `5d8570dba`, then 6, 9, 7 and 7 (`eb505e4c1`).

What kills 25H on `eb505e4c1`: 30 wipes at 2:32-10:23 (median 32 deaths, best
24%), 23 with the barrier up, the first tank death a median 2:28 (2:02 on
`ab30657c7`): fanatic melee 441 (14.7 a pull; 14.0 on `ab30657c7`, 10.3-12.2
before `f094c7a60`), Shadow Cleave 128, adherent melee 113, Necrotic Strike
60, her melee 44, Frostbolt Volley 42, Shadow Bolt 26.

**Status on `eb505e4c1`** (R16's code). 25N: A 10/10, B 10/10, C 10/10 clean,
30 kills at 4:06-5:20, median 0 deaths: done rule met, `--guide` failing in 19
of 30 (13 on `ab30657c7`). 25H: A 0/10, B 0/10, C 0/10. R17 works the Deformed
kite on (stuck rule waived): tanks keep out of a Deformed they don't kite, her
phase 1 tank kites, no casts while kiting, no hops onto her platform.

**Open failures, ranked** (`--guide` FAIL pulls on `eb505e4c1`, 25H then 25N,
30 each, per A/B/C):

1. Reanimated adds die fast: 25H 27 (9/9/9), 25N 0. Decision 152 `risen`
   picks gained nothing over four windows. Per-dealer damage isn't traced.
2. Deathchill Blast kicked: 25H 22 (6/8/8), 25N 2 (0/0/2); on `ab30657c7` 41
   of 42 early landed Blasts had no kick duty, no free bot with a ready kick in
   reach.
3. Deathchill Bolts: 25H 11 (3/4/4; 17 on `ab30657c7`), 25N 4 (0/1/3).
4. Deformed Fanatic kited: 25H 10 (4/3/3; 16), 25N 0 (1). R16 held its cause;
   the rest is tanks in its reach while it is on another unit, her phase 1
   tank never kiting, heals cast while kiting, hops onto the platform (R17).
5. No dominated player dies: 25N 9 (3/3/3; 4), 25H 6 (1/2/3). Splash from
   many sources, a boss doc known gap.
6. Vampiric Might purged: 25N 6 (2/1/3; 1), 25H 1. Not root-caused.
7. 25H, mostly in the 7 pulls reaching phase 2: wave cleared before the push 7
   (2/3/2), lust 5 (2/3/0), Frostbolt rotation 4 (2/2/0), center 3, next
   door's add tank 2, shades 2, Frost Resistance Aura 1.
8. 25N: two tanks share her 3 (1/0/2), takeover cooldowns 2, push 2, lust 2,
   Frostbolt rotation 1.
9. 25H phase 1 collapse: fanatic melee 14.7 a pull against 10.3-12.2 before
   `f094c7a60`; the reanimated adds and the Deformed are its traced parts.
10. Healers spend about half their phase 1 effective healing on non-tanks
    (generic heal engine, not this boss's code).

Pass in every pull they apply to: 25N phase 2 pickup, reanimated adds, Frost
Trap, center, the Deformed kite, shades, Aura Mastery, Frost Resistance Aura;
corners, area damage held for Mind, Nitro and platform at both sizes; 25H
pickup, tank share, Frost Trap, Aura Mastery, Divine Sacrifice, takeover
cooldowns.

**Fixes in place** (verdicts on `eb505e4c1`, FAIL A/B/C).

- R1 fanatic threat cap (`ldw.addcap`): partial, kept; misses DoTs, splash and
  spells in flight.
- R2 shade-cast hold, R11 shade cast break (`ldw.castbreak shade`): 25N 0, 25H
  2.
- R2 entrance owner (`ldw.entrance`), Misdirection duty (`ldw.md`): works.
  R2 door stands: the 25H phase 2 add tank only (2).
- R3 tank pick (`TankPick` `threat` tier), R4 pickup tank (`ldw.pickup`):
  works.
- R3/R4 phase 1 ranged on her (decision 29, `DpsPick` `onBarrier`): heroic
  only.
- R5 Shadow Cleave stand (`ldw.cleave`): partial, kept; 25H Shadow Cleave
  deaths 128.
- R6 melee fanatics first under the barrier (42), healer stand (`ldw.heal`,
  41): works.
- R7 Deathchill Bolt kick duty (`ldw.kick`): bolts 25H 11 (3/4/4), 25N 4
  (0/1/3).
- R8 entrance add to the tank holding the fewest adds (56): works.
- R9 corners (64), R10 platform, R11 spare front stand (143), R9 Frost Trap:
  pass.
- R9 Deformed kite (65), R11 from the cast, R12 reach plus 6, hop 12, charges
  blocked: works on the tank in the open.
- R9 shade escape, Nitro gating (66, 114), Aura Mastery, Divine Sacrifice
  (99): pass but 25H shades 2.
- R9 takeover cooldowns (67): 25N 2, 25H 0.
- R9 spot interrupters, Frostbolt rotation (100): 25N 1, 25H 4.
- R11 stand walk release (`ldw.release`): works.
- R12 hold reverted: works; 25N done rule met on every build since.
- R12 `attack enemy player` block: works as a block; dominated deaths 25N 9,
  25H 6, the raid's area damage, pets and procs.
- R13 class interrupt hold (`LdwKickWasted`): works; Blast 25H 22, Bolts 11.
- R13 generic Polymorph block: works.
- R13 decision 152 `risen`: reanimated FAIL 29, 27, 30, then 27, no gain.
- R13 Vampiric Might reader rule: 25N 6, 25H 1.
- R15 decision 179: holds for its cause. Melee `deformed` picks 0;
  `ldw.dodge deformed` walks 25H 2449, 25N 433; 25H turns onto a non-tank back
  on a tank in 59 of 78 (64 of 88).
- R15 hazard band holds Blink and Disengage: 25N shades FAIL 0 (1).
- R16 kite hops within 45 yd of the room's middle, else an escape leg; the
  kiting tank's dodges clear of its Deformed: holds for its cause. Swings on a
  standing kiting tank 1 of 5 (13 of 18), none 45 yd or more out (15); kite
  spot not found 25H 13 (35), 25N 1 (3); Deformed kills before the first tank
  death 4 in 2 pulls (7 in 7), after it 10 (31).
- R16 reader: takeover and center rules; 25N takeover 2, center 0.
- R17 (Round 17): not run yet.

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
met on every build from `e01f91cf8` to `eb505e4c1` (A 10, B 10, C 10), at worst
A 8 of 9 (`f6aff54e5`), but `f12edcb70` (A 10, B 6, C 8); no change may cost
25N.

**Open questions.** None open: (r11) answered by decision 170, (r14) by
decision 179.

## Round 17 (on `eb505e4c1`)

**Read.** `w153-lady-deathwhisper-25n-job13.md`,
`w153-lady-deathwhisper-25h-job14.md`: 30 traces each; `--summary`, `--guide`
and `--kite` over all 60, `--barrier` and `--adds` for the break and first
tank death; scratch scripts for each Deformed kill (its killing blow, victim,
kiting or not, yards, the victim's moves, picks and casts before), her victim
while a Deformed was on her phase 1 tank, kite hops ending on the platform,
cast-time casts while kiting, and spans of a Deformed on a tank not holding
`ldw.kite`.

**Deaths.** 25N: 30 kills at 4:06-5:20, median 0 deaths: fanatic melee 4,
Consecration 3, Starfall 2, the rest 1 each. 25H: 30 wipes, figures in State.

**Stop rules.** 25N meets the done rule (A 10, B 10, C 10), `--guide` fails in
19 of 30. The Deformed kite runs under decision 179's waiver and R16 held for
its own cause; nothing else was picked three rounds running.

**Verdict on R16** (its first window): holds for its cause; figures under
Fixes in place. Kite FAIL 25H 10 (4/3/3) against 16 (6/5/5), 25N 0 (1).

**Picked: the Deformed kite's remaining kills.** 25H: 14 Deformed kills in 10
pulls (25N none), by cause:

1. A tank in its reach while it was on another unit: 8 kills in 7 pulls. The
   tank walked to it as a `loose` add while its taunt cooled, or stood by it
   with its own adds, then taunted it or drew its turn at 4-8 yd. Example:
   icch26 (B) Icicaz, its pick `loose`, ran `reach melee` from 2:39.4 to
   2:42.0 toward a Deformed chasing a ranged; it turned onto the tank at 7.0 yd
   and killed it with one 69,896 swing at 2:42.7. Causes: `BuildHazards`
   (`DeathwhisperHazards.cpp`) gave tanks no hazard for a Deformed they weren't
   kiting, and `TankPick` (`DeathwhisperTargets.cpp`) let a Deformed on a
   non-tank through as `loose` with the taunt cooling. Over all pulls a tank came within 9 yd of one on
   another unit 95 times in 26 25H pulls (25N 14 in 9).
2. Her phase 1 tank never kites: `LdwDeformedOn` (`DeathwhisperKite.cpp`)
   dropped her victim in phase 1 too, though she never swings under the
   barrier. A Deformed sat on her phase 1 tank in 4 25H pulls and 4 25N, one
   for 147 s; icch3 (C) Ichdaz died to it in 9.3 s.
3. A kiting tank pinned by its own heal: icch4 (A) Icheaa began a 2.5 s Holy
   Light at 2:50.7 and died at 2:53.0; 5 such casts in 5 25H pulls (Holy Light
   2, Flash of Light 2, Regrowth 1), 25N 0.
4. Hops onto her platform: 100 of 471 25H hops (25N 25 of 71) ended there;
   icch22 (A) Ichxaa dragged its Deformed onto it and one Shadow Cleave at
   3:47.0 killed 3 ranged.

The `ldw.kite` note lagged the cast by about 2 s: only the stand and door
walks wrote it, the kite itself ran at once (icch2 Ichcaz kite 23 ms after the
cast, note 1.9 s later).

**Fixes.** All bugs, inside decision 179's rules.

1. `BuildHazards`: a tank dodges every Deformed it isn't kiting, except her
   tank and the pickup after the barrier.
2. `TankPick`: skips a Deformed on a non-tank while the tank's taunt cools.
3. `LdwDeformedOn`: her victim is left out only after the barrier.
4. `IccLadyDeathwhisperKiteCastMultiplier` (`icc lady deathwhisper kite cast
   hold`, `DeathwhisperMultipliers.cpp`): a kiting tank starts no cast-time
   spell outlasting the add's walk to its kite trigger, sharing the shade
   hold's cast test.
5. `FindLdwKiteSpot`: rejects spots on her platform (x -625 or less, y
   2198-2225).
6. `LdwKiteDue` writes `ldw.kite`, so the note follows the kite trigger.
7. Reader `--kite`: platform hops, cast-time casts while kiting, spans on a
   tank not holding `ldw.kite`, tanks within 9 yd of one on another unit, and
   each kill with its victim, kiting or not, blow and yards; tested.

**Next window should show** (25H unless noted): Deformed kills by a tank in
its reach near 0 (8 of 14); tanks within 9 yd of one on another unit well
under 95 in 26 pulls (25N 14 in 9); spans on a tank not holding `ldw.kite`
near 0 (41 in 18 pulls, most of them the note lag); platform hops near 0 (100
of 471, 25N 25 of 71); casts while kiting 0 (5); kills before the first tank
death near 0 (4); kite FAIL under 10; R16's figures held; turns back on a tank
not below 59 of 78, adds never held not rising from the taunt skip; 25N done
rule still met with the break near 2:55.

**Not picked**, not root-caused this round: reanimated 25H 27; Blast 25H 22
and Bolts 25H 11 (no free bot with a ready kick in reach); dominated 25N 9,
25H 6 (splash); Vampiric Might 25N 6; 25H push 7; icch30 (C), a kiting tank
other adds had left at 0.5%.
