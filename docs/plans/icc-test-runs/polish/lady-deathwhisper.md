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
`42a171ef9`. 25N phase 1 drains to a break at a median 2:51 (2:41-3:45 on
`ab30657c7`; 7:05 under `f12edcb70`'s hold fire). 25H needs about 5 min of
phase 1: the break came in 13-20 of 30 on `b377e9b0b` to `f1cd37a61`, 0-3 on
`f094c7a60` to `5d8570dba`, then 6, 9 and 7 (4:39-6:01 on `ab30657c7`).

What kills 25H on `ab30657c7`: 30 wipes at 2:41-10:24 (median 32 deaths, best
28%), 23 with the barrier up, the first tank death a median 2:02 (2:19 on
`347e9b710`): fanatic melee 421 (14.0 a pull; 14.4 on `347e9b710`, 10.3-12.2
before `f094c7a60`), Shadow Cleave 121, adherent melee 119, Necrotic Strike
62, her melee 49, Shadow Bolt 34, Frostbolt Volley 33.

**Status on `ab30657c7`** (R15's code). 25N: A 10/10, B 9/10 (iccn5 6
deaths), C 10/10 clean, 30 kills at 4:07-5:45, median 0 deaths: done rule
met, `--guide` failing in 13 of 30 (19 before R16's reader fixes). 25H: A
0/10, B 0/10, C 0/10. R16 keeps the Deformed kite off the walls (stuck rule
waived) and fixes two reader rules.

**Open failures, ranked** (`--guide` FAIL pulls on `ab30657c7` with R16's
reader, 25H then 25N, 30 each, per A/B/C):

1. Reanimated adds die fast: 25H 30 (10/10/10), 25N 0; both kinds a median
   21 s against the 20 s rule. Decision 152 `risen` picks gained nothing over
   three windows. Per-dealer damage on adds isn't traced.
2. Deathchill Blast kicked: 25H 20 (6/8/6); 41 of 42 early landed Blasts had
   no kick duty, no free bot with a ready kick in reach.
3. Deathchill Bolts: 25H 17 (8/4/5, 7 on `347e9b710`), 25N 3 (0/1/2); 200 of
   220 unkicked bolts had no duty; unkicked 20.6% (16.8% on `347e9b710`), 23%
   near a Deformed against 16%.
4. Deformed Fanatic kited: 25H 16 (6/5/5), 25N 1 (0/0/1). R15 held its cause;
   the rest is the kite hop drifting into back corners and door passages, 55-68
   yd from the room's middle, where no spot is found and the tank stands (R16).
5. No dominated player dies: 25N 4 (1/2/1), 25H 7 (3/2/2). Splash from many
   sources, a boss doc known gap.
6. 25H, mostly in the 7 pulls reaching phase 2: wave cleared before the push 7
   (2/2/3), lust 3, center and next door's add tank 2 each; 1 each: Frostbolt
   rotation, pickup, tank share, shades, Divine Sacrifice, Frost Trap,
   Vampiric Might.
7. 25N, 1 each: Aura Mastery, tank share, shades, Vampiric Might, takeover
   cooldowns, push, Frost Resistance Aura.
8. 25H phase 1 collapse: fanatic melee 14.0 a pull against 10.3-12.2 before
   `f094c7a60`; the reanimated adds and the Deformed are its traced parts.
9. Healers spend about half their phase 1 effective healing on non-tanks
   (generic heal engine, not this boss's code).

Pass in every pull they apply to: 25N phase 2 pickup, lust, Frostbolt rotation,
reanimated adds, Deathchill Blast, Frost Trap, center; corners, area damage
held for Mind, Nitro and platform at both sizes; 25H Frost Resistance Aura,
Aura Mastery, takeover cooldowns.

**Fixes in place** (verdicts on `ab30657c7`, FAIL A/B/C).

- R1 fanatic threat cap (`ldw.addcap`): partial, kept; misses DoTs, splash and
  spells in flight.
- R2 shade-cast hold, R11 shade cast break (`ldw.castbreak shade`): 25N 1, 25H
  1.
- R2 entrance owner (`ldw.entrance`), Misdirection duty (`ldw.md`): works.
  R2 door stands: the 25H phase 2 add tank only.
- R3 tank pick (`TankPick` `threat` tier), R4 pickup tank (`ldw.pickup`):
  works.
- R3/R4 phase 1 ranged on her (decision 29, `DpsPick` `onBarrier`): heroic
  only.
- R5 Shadow Cleave stand (`ldw.cleave`): partial, kept; 25H Shadow Cleave
  deaths 121.
- R6 melee fanatics first under the barrier (42), healer stand (`ldw.heal`,
  41): works.
- R7 Deathchill Bolt kick duty (`ldw.kick`): bolts 25H 17 (8/4/5), 25N 3
  (0/1/2).
- R8 entrance add to the tank holding the fewest adds (56): works.
- R9 corners (64), R10 platform, R11 spare front stand (143): pass.
- R9 Frost Trap (64): 25H 1.
- R9 Deformed kite (65), R11 from the cast, R12 reach plus 6, hop 12, charges
  blocked: works on the tank in the open; its hops drift into back corners and
  door passages where no spot is found (R16).
- R9 shade escape, Nitro gating (66, 114), Aura Mastery, Divine Sacrifice
  (99): 25N Aura Mastery 1, 25H Divine Sacrifice 1.
- R9 takeover cooldowns (67): 25N 1, 25H 0.
- R9 spot interrupters, Frostbolt rotation (100): 25N 0, 25H 1.
- R11 stand walk release (`ldw.release`): works.
- R12 hold reverted: works; 25N done rule met on every build since.
- R12 `attack enemy player` block: works as a block; dominated deaths 25N 4,
  25H 7, the raid's area damage, pets and procs.
- R13 class interrupt hold (`LdwKickWasted`): works; Blast 25H 20, Bolts 17.
- R13 generic Polymorph block: works.
- R13 decision 152 `risen`: reanimated FAIL 29, 27, then 30, no gain.
- R13 Vampiric Might reader rule: 25N 1, 25H 1.
- R15 decision 179: holds for its cause. Melee `deformed` picks 0 (25H 224,
  25N 86); `ldw.dodge deformed` walks 25H 2861, 25N 481; 25H turns onto a
  non-tank back on a tank in 64 of 88 (48 of 72) after a median 1.5 s (2.4);
  Deformed kills before the first tank death 25H 7 in 7 pulls, all kiting tanks
  (14 in 9, melee 9), 25N 1 (5); kite FAIL 25H 16 (6/5/5), 25N 1 (0/0/1).
- R15 hazard band holds Blink and Disengage: 25N shades FAIL 1 (7), 1 blast in
  379 shades (8 in 398), 0 Blink or Disengage while chased (13).
- R16 kite hops within 45 yd of the room's middle, else an escape leg; the
  kiting tank's dodges and hazard band clear of its Deformed. Not run yet.
- R16 reader: takeover timed from the snapshot before the take, center from
  her tank's row; 25N takeover 8 to 1, center 5 to 0 on `ab30657c7`.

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
met on every build from `e01f91cf8` to `ab30657c7` (A 10, B 9, C 10), at worst
A 8 of 9 (`f6aff54e5`), but `f12edcb70` (A 10, B 6, C 8); no change may cost
25N.

**Open questions.** None open: (r11) answered by decision 170, (r14) by
decision 179.

## Round 16 (on `ab30657c7`)

**Read.** `w152-lady-deathwhisper-25n-job13.md`,
`w152-lady-deathwhisper-25h-job14.md`: 30 traces each; `--summary`, `--guide`,
`--kite` and `--shades` over all 60; scratch scripts for each Deformed kill
(victim, kiting or not, its range, the first tank death), kite act rows FAILED
and where their tank stood, swings on kiting tanks, unkicked Blasts and Bolts
(duty, a free bot with a ready kick in reach), reanimated add lifetimes, and
the takeover and center rule timings.

**Deaths.** 25N: 30 kills at 4:07-5:45, median 0 deaths: Consecration 10 (5
pulls, 6 in iccn5), fanatic melee 6, Starfall 2, the rest 1 each. 25H: 30
wipes, figures in State.

**Stop rules.** 25N meets the done rule (A 10, B 9, C 10), `--guide` fails in
13 of 30. The Deformed kite runs under decision 179's waiver and R15 held for
its own cause; nothing else was picked three rounds running.

**Verdict on R15** (its first window): decision 179 holds for its cause and
the Blink and Disengage hold works; figures under Fixes in place.

**Picked: the Deformed kite hop.** 25H: 35 kite act rows FAILED (25N 3); 18
Deformed swings on kiting tanks, 13 while the tank stood, 15 of them 45 yd or
more from the room's middle; 5 of the 7 kills before the first tank death came
there (icch24, icch22, icch10, icch27, icch16). Example: icch10 (A) Ichkam at
(-652.3, 2251.4) in a back corner, its Deformed 4.3 yd off, 5 hits from 0:37
to 0:47 while standing, dead at 0:47.5. icch25 (A) Icibaa: a Death and Decay
dodge, which keeps the target, walked it back into its Deformed's reach (3.3
yd). Two more were hit while moving (icch5 10.5 yd, icch3 a bear at 7.7 yd).
Causes: `FindLdwKiteSpot` took any hop inside the room radius, so hops walked
the tank into corners and door passages 55-68 yd from the middle where the
ring search finds nothing clear; the action then FAILED and the tank stood. A
kiting tank had no hazard for its own Deformed, so its dodges ignored it.

**Picked: two reader rules.** 25N takeover cooldowns: 7 of 8 FAILs were casts
2-102 ms before the snapshot that first showed the take. 25N center: all 5
FAILs had her at melee reach 4.6-8.4 yd off the middle with her tank on it.

**Fixes.**

1. `FindLdwKiteSpot` (`DeathwhisperKite.cpp`) takes hops only within 45 yd of
   the room's middle (`LDW_KITE_OPEN`); with none, `FindLdwChaserEscape`
   (`DeathwhisperHazards.cpp`) runs the shade escape's leg search away from the
   Deformed, so the tank always moves.
2. `BuildHazards` gives the kiting tank a `Deformed` hazard that never
   triggers, cleared at reach plus 12: its dodges end clear of the add and the
   hazard band holds its generic movers.
3. Reader: `--kite` counts swings on a kiting tank while it stood, those 45 yd
   or more out, and kite spots not found; `--guide` times a takeover from the
   snapshot before the take and reads her tank's position for center.

**Next window should show:** kite FAILED rows near 0 (25H 35, 25N 3); swings
on a standing kiting tank near 0 (13 of 18) and none 45 yd or more out (15);
Deformed kills before the first tank death near 0 (25H 7); kite FAIL under 25H
16; 25N done rule still met with the break near 2:51; 25N takeover and center
passing.

**Not picked**, not root-caused this round: reanimated 25H 30 (median 21 s,
per-dealer damage not traced); Blast 25H 20 and Bolts 25H 17 (no free bot with
a ready kick in reach); dominated 25N 4, 25H 7 (splash); 25H push 7.
