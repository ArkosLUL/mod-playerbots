# Polish log: Lady Deathwhisper (25N, 25H)

Trace slug `lady-deathwhisper`, raids `iccn` (25n) and `icch` (25h), DC scenario
`icc-deathwhisper`: Marrowgar set done, dropped on the stairs at (-540, 2211,
57.05); DC engages her on the main tank, cutting her intro; her room's
Deathspeakers despawned; the ICC zone buff is off. Comps: 25 3 tanks, 5 healers;
10 2 tanks, 2 healers. Reader `tools/botobs/bosses/lady_deathwhisper.py`
(`--summary` runs `--barrier`, `--pickup`, `--adds` and `--shades`; `--cleave`
reads the Shadow Cleave stand, `--healers` the healer stand, `--platform` who
stays on her platform and what took them off, `--kicks` the Frostbolt and
Deathchill Bolt kicks, `--guide` the video guide's tactics), tests in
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
Deformed 241.5: a swing kills cloth in one or two hits. Dark Transformation is
a 2.5 s cast nobody can kick; the fanatic swings as the Deformed the moment it
ends. Reanimated adds carry twice the 25N health at 25H (Cult Fanatic 543,855
against 271,928). Every fanatic kind casts Shadow Cleave on its victim, first
at 14-16 s, then every 9.5-11 s: a 104 degree cone (60 on 10N), 8 yd plus the
target's 1.5 yd reach, and anyone within 2 yd of the fanatic. Adherents melee
their victim and cast Deathchill Bolt on it (2 s, every 9-13 s, kickable);
Shroud of the Occult reflects spells, so only a physical kick lands on a
shrouded one (a Reanimated one only takes no magic damage, 71234, so any kick
lands). Adds open on a random player and go to healers on heal threat. Phase
2: every 12 s 3 shades (25H) each chase the player nearest its spawn bar her
victim, rooted 2 s, then 5.1-5.3 yd/s for 5 s; it blasts only on its own
victim, its first swing (71494 procs on its melee hit), 20 yd round the victim
for ~23k (25H; 25N hits the victim only). A bot mid-cast runs no triggers, so
it can't dodge until another bot's tick breaks the cast. Her combat reach is 6
(model 30893): Auto Shot needs 13.8 yd from her, and the generic flee moves a
caster targeting her inside 9.5 yd. Movement: reach melee and the stand walks
share `MOVEMENT_COMBAT`, so a reach move waits out the last walk's delay
(`IsWaitingForLastMove`).

The barrier no longer breaks early: mod-dungeon-scale's local commit `1092464`
(decision 43) keeps a creature's mana percent on a rescale, in every build from
`42a171ef9`. 25N phase 1 drains to a break at a median 2:50 (3:53 on
`f094c7a60`, 2:59 on `f6aff54e5`). 25H needs about 5 min of phase 1: the break
came in 16 of 30 on `b377e9b0b`, 13 on `6e62e1cd2`, 20 on `f1cd37a61`, none on
`f094c7a60`, 1 on `f6aff54e5` (2-75% mana left in the rest).

What kills 25H on `f6aff54e5`: 30 wipes at 1:51-6:12 (median 3:37), 30-34
deaths: fanatic melee 561 (18.7 a pull; 17.7 on `f094c7a60`, 10.3-12.2
before), Shadow Cleave 155, adherent melee 89, Necrotic Strike 48, Shadow Bolt
26, Deathchill Bolt 12, Deathchill Blast 9, Death and Decay 7.

**Status on `f6aff54e5`.** 25N: A 8/9 (iccn22 cut by the instance reset), B
10/10, C 10/10 clean, median 1 death, kills median 4:34 (5:27 on
`f094c7a60`): done rule met, not polished (decision 131) while the `--guide`
lines below fail. 25H: A 0/10, B 0/10, C 0/10.

**Open failures, ranked** (`--guide` FAIL pulls on `f6aff54e5`, 25H of 30 then
25N of 29):

1. Reanimated adds die fast: 25H 30 (10/10/10); 25N 0. With no tank dead yet
   16 of 41 adherents and 12 of 39 fanatics died within 20 s, about 3.6
   attackers on an adherent, 4.2 casters on a fanatic. Question 1.
2. Deformed Fanatic kited: 25H 20 (7/8/5), 25N 6 (1/2/3). Round 11 picked it.
3. Deathchill Bolts kicked: 25H 11 (4/4/3), 25N 8 (1/4/3).
4. Deathchill Blast kicked: 25H 13 (5/3/5), 25N 2.
5. Shades outrun: 25N 10 (3/4/3), 10 of 14 blasts with the victim mid-cast.
   Round 11 picked it.
6. No dominated player dies: 25N 7 (1/3/3), 25H 3.
7. Raid on her platform: 25H 7 (2/2/3); 25N 0.
8. 25N: wave cleared before the push 6 (1/4/1), Vampiric Might 4 (25H 3), two
   tanks share her 3, takeover cooldowns 3, center 2, lust 1.
9. 25H corners 3 (0/2/1).
10. 25H phase 1 collapse: fanatic melee 18.7 a pull, two builds above the
    pre-R9 10.3-12.2; the reanimated adds and the Deformed are its traced parts.
11. Healers spend about half their phase 1 effective healing on non-tanks
    (generic heal engine, not this boss's code).

Pass in every pull they apply to: 25N platform and corners, Frost Trap, area
damage held for Mind, Aura Mastery, Frost Resistance Aura, Divine Sacrifice,
Nitro, phase 2 pickup, 25N Frostbolt rotation. 25H reached phase 2 once.

**Fixes in place** (verdicts on `f6aff54e5`, pass/FAIL A, B, C).

- R1 fanatic threat cap (`ldw.addcap`): partial, kept; misses DoTs, splash and
  spells in flight.
- R2 shade-cast hold and no Dominate Mind duty while chased: works for casts
  begun after the shade; R11 breaks the ones begun before.
- R2 entrance owner (`ldw.entrance`), Misdirection duty (`ldw.md`): works.
  R2 door stands: the 25H phase 2 add tank only.
- R3 tank pick (`TankPick` `threat` tier): works.
- R3/R4 phase 1 ranged on her (decision 29, `DpsPick` `onBarrier`): heroic
  only.
- R4 pickup tank (`ldw.pickup`): works.
- R5 Shadow Cleave stand (`ldw.cleave`): partial, kept; 25H Shadow Cleave
  deaths 155.
- R6 melee fanatics first under the barrier (decision 42): works.
- R6 healer stand (`ldw.heal`, decision 41): works.
- R7 Deathchill Bolt kick duty (`ldw.kick`): works where a holder is in reach.
- R8 entrance add to the tank holding the fewest adds (decision 56): works.
- Guide round lines, 25N: two tanks share her 8/1, 9/1, 9/1, center 8/1, 9/1,
  10/0, lust 9/0, 9/1, 10/0, Vampiric Might 8/1, 9/1, 8/2 (25H 9/1, 8/2,
  10/0), dominated deaths 8/1, 7/3, 7/3 (25H 10/0, 7/3, 10/0), push 8/1,
  6/4, 9/1, Deathchill Blast 3/0, 4/1, 4/1 (25H 2/5, 2/3, 3/5), reanimated
  adds 25N 20/0 (25H 0/10 each).
- R9 corners (decision 64): works; 25H 10/0, 8/2, 9/1, 25N 29/0.
- R9 Frost Trap (64): works.
- R9 Deformed kite (65): fails, 25H 2/7, 0/8, 3/5; 25N 3/1, 3/2, 3/3; R11
  starts it at the cast and frees the stand walk.
- R9 shade escape, Nitro gating (66, 114): 25N shades 6/3, 6/4, 7/3, Nitro
  passes.
- R9 takeover cooldowns (67): 25N 9/0, 8/2, 9/1.
- R9 Aura Mastery, Divine Sacrifice (99): pass.
- R9 spot interrupters, Frostbolt rotation (100): bolts 25N 8/1, 6/4, 7/3,
  25H 6/4, 6/4, 7/3; rotation 25N 29/0.
- R10 platform hold, hunter line, straight walk, platform picks: works at 25N
  (12 FAIL to 0: 9/0, 10/0, 10/0), partial at 25H (14 to 7: 8/2, 8/2, 7/3).
- R11 Deformed kite from the cast, stand walk release (`ldw.release`), shade
  cast break (`ldw.castbreak`), spare front stand (decision 143), 25N platform
  hold fire (decision 148): verdict due.

**Tried and rejected.**

- Decision 29 at normal (R3, run on `98994c87b`): 25N gained nothing (the
  early break still ended 26 of 30 phase 1s) and lost 4 phase 1 tank deaths
  against 0, 30 deaths against 16; heroic only, per the decision.
- Nitro Boosts on every shade dodge (R2 to `f1cd37a61`): 25H 266 a window,
  25N 214, none left for a pickup; gated by decision 114 in Round 9.
- The R9 platform (`f094c7a60`): one ring for every class 3.3 yd behind her,
  an 8 yd return band with the generic movers free, the walk floor-checked
  from the bot: flee, reach spell and torch-post clips kept bots off it.
- 25N platform ranged hitting her with no add in reach (R10, `f6aff54e5`):
  the break came at a median 2:59 against 3:53; decision 148's fallback holds
  their fire in R11.

**User answers in force.** Three tanks, five healers at 25, two and two at 10
(decision 61). The video guide is the tactics source (decision 62). The loop
runs without asking; plan questions go to the user once per window (decision
12). Every mechanic the bots skip or botch in any pull is polished until they
do it in every pull it applies to, passed bosses too; polished needs the done
rule and every `--guide` line passing (decision 131). Phase 1: the raid on her
platform, each side's tank bringing its adds to the platform corners, a Frost
Trap between them (decision 64, replacing 13), the spare tank bringing its
adds to the Frost Trap spot (143); the Deformed Fanatic kited while casters
kill it (65); the takeover tank fires its damage cooldowns (67). Shades:
outrun, after the check that one blasts only on its victim (66); Divine
Sacrifice in turn for their blasts, Aura Mastery with Frost Resistance Aura in
turn for Frostbolt Volley (99); her tank dragging her off a shade deferred
(101). One fixed interrupter per adherent spawn spot, three players taking
turns on her Frostbolt, each with a backup (100). Nitro Boosts only where the
run decides a death (114). Curse of Torpor kicks and a death knight range tank
skipped (98). Hunters Misdirect the entrance add as it spawns (decision 14)
onto the tank holding the fewest adds (56). Phase 1 ranged stay on her while
melee kill the adds, heroic only (decision 29, with the Deformed and
Reanimated picks). 25N platform ranged with no add in reach hit her unless
25N breaks earlier or loses phase 1 tanks, then hold fire (148; held since
R11). A change runs at every difficulty unless its mechanic is heroic only or
a window shows normal loses by it (decision 30). Healers within 40 yd of the
tanks (41). Melee kill a Reanimated Adherent, then fanatics, before adherents
in phase 1 (42). mod-dungeon-scale keeps the mana percent on a rescale (43,
module commit `1092464`). A tank holding a Cult or Deformed Fanatic presses
its weakest defensive from 60%, the others from 35% (57, not built yet). Done
call: 25N met on `e01f91cf8`, `fbd076c73` (A 9, B 10, C 10), `0f8518b8e`,
`98994c87b` (A 10, B 9, C 10), `6e1e78f04`, `42a171ef9`, `b377e9b0b`,
`6e62e1cd2`, `f1cd37a61` (30 of 30 where not given), `f094c7a60` (A 9, B 10,
C 10) and `f6aff54e5` (A 8 of 9, B 10, C 10); no change may cost 25N.

**Open questions.**

1. Reanimated adds at 25H (FAIL in all 30): a melee spot interrupter stays on
   its spot's adherent (decision 100), 21-39% of melee phase 1 picks, while a
   Reanimated Adherent, immune to magic, gets about 3.6 attackers against
   twice the 25N health. Recommendation: a melee spot interrupter takes a
   Reanimated Adherent over its spot's adherent while that adherent casts
   nothing, the kick duty still pulling it back for a bolt.

## Round 11 (on `f6aff54e5`)

**Read.** `w147-lady-deathwhisper-25n-job13.md`,
`w147-lady-deathwhisper-25h-job14.md`: 29 25N traces (iccn22 `631_614`, cut by
the instance reset, left out) and 30 25H; `--guide` over all 59; scratch
scripts for tank deaths against Dark Transformation casts, reanimated add
lives and attackers, loose Deformed kills, tank walks past `ldw.door` turning
`none`, shade victims' casts at spawn; the core's fanatic script.

**Deaths.** 25N: 29 kills, median 1 death: fanatic melee 25 (14 pulls),
Starfall 2, Blade Flurry 2, Frostbolt Volley 2, Necrotic Strike 2, the rest 1
each. 25H: 30 wipes, 29 in phase 1, 30-34 deaths: fanatic melee 561, Shadow
Cleave 155, adherent melee 89, Necrotic Strike 48, Shadow Bolt 26, Deathchill
Bolt 12, Deathchill Blast 9, Death and Decay 7.

**Picked.**

- Deformed kite (26 FAIL, second after the reanimated adds' 30, which became
  question 1). `LdwDeformedOn` keyed on entry 38135
  (`DeathwhisperKite.cpp:40`), set only once the 2.5 s cast ends: 7 of 30 25H
  first tank deaths came 2.4-2.9 s after a Dark Transformation cast on that
  tank began (icch30, 19, 10, 25, 5, 16, 28; icch18 at 7 s), 25N iccn18 at
  2.6 s. Deformed kills: 26 before the first tank death, about 90 after.
- Stale stand walks, behind the loose Deformed. A tank's stand walk
  (`DeathwhisperActions.cpp:129`) kept running after `ldw.door` turned `none`,
  the reach move to its new pick waiting on it at the same priority: icch29's
  high tank lost its fanatic at 0:24.3 and walked to the corner until 0:29.8.
  Walks kept 1 s or more past the stand: 25H 165 in 30 pulls (median 2.4 s),
  25N 132 in 29 (2.1 s). Loose Deformed killed 2-4 melee each in icch29, 19,
  26, 23.
- Shades, 25N 10 FAIL. In 10 of 14 blasts the victim was mid-cast when its
  shade spawned 0-6 yd away; the shade-cast hold stops only new casts, and
  the dodge fired 0.6-1.5 s before the blast.
- Decision 143: the spare held its adds where it took them
  (`DeathwhisperTanks.cpp:243`), at 25H 0.1-0.8 fanatics on average.
- Decision 148: 25N breaks at a median 2:59 (2:39-3:42) against 3:53
  (3:04-5:00) on `f094c7a60`, ranged on her about 67% of their phase 1 picks
  against 44%; phase 1 tank deaths 3 on both builds, now at 0:30-2:20. The
  earlier break meets the fallback condition.

**Fix.** Deathwhisper files only, every difficulty and size unless noted.

- Kite: a Cult Fanatic casting Dark Transformation (70900 by difficulty) on
  the tank counts as the Deformed; the kite spot prefers the spare's front.
- Stand walk release: a moving bot tank whose last move is booked on a stand
  (within 0.1 yd), not kiting, with its stand ended, stops and clears the walk
  (`ldw.release`), from the door trigger.
- Shade cast break: the tick, every 100 ms, calls `RequestSpellInterrupt` on a
  bot victim within 15 yd of its live shade while a cast pins it
  (`ldw.castbreak`).
- Spare front stand: the `spare` holds the Frost Trap spot (-626.0, 2211.4)
  by the corner rule, `ldw.door` `front`.
- Normal platform hold: a platform damage dealer with no add in reach keeps
  her as its pick (`ldw.target` `hold`) and the brake zeroes damage on her;
  heroic unchanged.
- Reader: stand walks kept past the stand with releases in `--adds`, cast
  breaks and casts begun before the shade in `--shades`, `front` in the
  corners line; 5 tests. Shared code: none.

**Next window should show** (baseline `f6aff54e5`, 25H then 25N): stand walks
kept 1 s or more near 0 (165, 132) with `released` counts; no tank death 2-3 s
after a Dark Transformation cast on it (7 25H, 1 25N) and the Deformed kite
line lower (FAIL 20, 6); 25N blasts with the victim mid-cast near 0 (10 of 14)
and shades outrun lower (FAIL 10); the corners line holding with the spare
(25H FAIL 3) and the 25H platform line no worse (FAIL 7); the Frost Trap line
still passing, and `--cleave` showing no hits on the trap hunter at the
spare's stand; 25N breaking later than 2:59 with kills still clean and no
more than 3 phase 1 tank deaths.

**Previous fix verdict (Round 10, platform)**, pass/FAIL A, B, C: 25N works,
9/0, 10/0, 10/0 (FAIL 12 to 0); 25H partial, 8/2, 8/2, 7/3 (FAIL 14 to 7).
Side effect at 25N: ranged on her more, the break 54 s earlier, answered by
decision 148's hold.
