# Polish log: Lady Deathwhisper (25N, 25H)

Trace slug `lady-deathwhisper`, raids `iccn` (25n) and `icch` (25h), DC scenario
`icc-deathwhisper`: Marrowgar set done, dropped on the stairs at (-540, 2211,
57.05); DC engages her on the main tank, cutting her intro; her room's
Deathspeakers despawned; the ICC zone buff is off. Comps: 25 3 tanks, 5 healers;
10 2 tanks, 2 healers. Reader `tools/botobs/bosses/lady_deathwhisper.py`
(`--summary` runs `--barrier`, `--pickup`, `--adds` and `--shades`; `--cleave`
reads the Shadow Cleave stand, `--healers` the healer stand, `--platform` who
stays on her platform and what took them off, `--kicks` the Frostbolt and
Deathchill Bolt kicks, `--kite` the Deformed kite, `--guide` the video guide's
tactics), tests in `tools/botobs/tests/test_lady_deathwhisper.py`. Mechanics
and decisions: `docs/raids/icecrown-citadel/lady-deathwhisper.md`. Older
rounds: `history/lady-deathwhisper.md`.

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
against a tank's 7-8, but lands swings up to 8.2 yd off while both move.
Reanimated adds carry twice the 25N health at 25H (Cult Fanatic 543,855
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
`f094c7a60`, 2:59 on `f6aff54e5`, 7:05 under `f12edcb70`'s hold fire). 25H
needs about 5 min of phase 1: the break came in 16 of 30 on `b377e9b0b`, 13 on
`6e62e1cd2`, 20 on `f1cd37a61`, none on `f094c7a60`, 1 on `f6aff54e5` and
`f12edcb70` (icch6, a phase 2 wipe at 10:15 with her at 60%).

What kills 25H on `f12edcb70`: 30 wipes at 2:21-10:15 (median 3:41), 29 in
phase 1: fanatic melee 503 (16.8 a pull; 18.7 on `f6aff54e5`, 10.3-12.2 before
`f094c7a60`), Shadow Cleave 139, adherent melee 86, Necrotic Strike 61, Shadow
Bolt 34, Deathchill Bolt 18.

**Status on `f12edcb70`.** 25N: A 10/10, B 6/10, C 8/10 clean, 25 kills: done
rule missed (B), 6 pulls meeting her berserk under the R11 hold; pull median
8:36 (4:22, 5:27, 4:34 on the three builds before). 25H: A 0/10, B 0/10, C
0/10.

**Open failures, ranked** (`--guide` FAIL pulls on `f12edcb70`, 25H then 25N,
30 each, per A/B/C):

1. Reanimated adds die fast: 25H 29 (10/10/9), 25N 2. Question 1.
2. Frost Trap between corners: 25N 29 (9/10/10), 25H 3 (0/2/1). The hold
   starved it; reverted in R12.
3. Deformed Fanatic kited: 25H 26 (9/8/9), 25N 12 (3/4/5). Picked in R11 and
   R12 (built in R9): a third pick still failing makes it stuck.
4. Deathchill Blast kicked: 25H 17 (7/6/4), 25N 1.
5. Deathchill Bolts kicked: 25H 14 (2/6/6), 25N 4 (0/2/2).
6. No dominated player dies: 25N 10 (0/5/5), 25H 3 (2/0/1). R12 blocked the
   generic pick; splash and pets killed most victims, still open.
7. 25N berserk: 6 pulls (iccn24, 14, 29, 8, 18 wipes, iccn5 a 32-death kill),
   breaking at 8:10-9:50; the hold's, reverted in R12.
8. 25N: two tanks share her 5 (2/1/2), push 5 (2/1/2; 25H 1), takeover
   cooldowns 5 (0/3/2), Vampiric Might 4 (25H 2), center 4, shades 2,
   Frostbolt rotation 2.
9. 25H phase 1 collapse: fanatic melee 16.8 a pull against 10.3-12.2 before
   `f094c7a60`; the reanimated adds and the Deformed are its traced parts.
10. Healers spend about half their phase 1 effective healing on non-tanks
    (generic heal engine, not this boss's code).

Pass in every pull they apply to: 25N phase 2 pickup, lust, area damage held
for Mind, Frost Resistance Aura, Aura Mastery, Nitro; corners, platform and
area damage held for Mind at both sizes. 25H reached phase 2 once.

**Fixes in place** (verdicts on `f12edcb70`, pass/FAIL A, B, C).

- R1 fanatic threat cap (`ldw.addcap`): partial, kept; misses DoTs, splash and
  spells in flight.
- R2 shade-cast hold, R11 shade cast break (`ldw.castbreak`): works; 25N
  blasts 14 to 2, none on a victim mid-cast, shades 10/0, 8/2, 10/0.
- R2 entrance owner (`ldw.entrance`), Misdirection duty (`ldw.md`): works.
  R2 door stands: the 25H phase 2 add tank only.
- R3 tank pick (`TankPick` `threat` tier), R4 pickup tank (`ldw.pickup`):
  works.
- R3/R4 phase 1 ranged on her (decision 29, `DpsPick` `onBarrier`): heroic
  only.
- R5 Shadow Cleave stand (`ldw.cleave`): partial, kept; 25H Shadow Cleave
  deaths 139.
- R6 melee fanatics first under the barrier (42), healer stand (`ldw.heal`,
  41): works.
- R7 Deathchill Bolt kick duty (`ldw.kick`): works where a holder is in reach.
- R8 entrance add to the tank holding the fewest adds (56): works.
- Guide round lines, 25N: two tanks share her 8/2, 9/1, 8/2, center 9/1, 9/1,
  8/2, push 8/2, 9/1, 8/2, Vampiric Might 8/2, 9/1, 9/1 (25H 9/1, 9/1, 10/0),
  dominated deaths 10/0, 5/5, 5/5 (25H 8/2, 10/0, 9/1), Deathchill Blast 9/0,
  7/0, 4/1 (25H 3/7, 2/6, 3/4), reanimated adds 9/1, 9/1, 10/0 (25H 0/10,
  0/10, 1/9).
- R9 corners (64), R10 platform, R11 spare front stand (143): works, 60/0
  each; R11 took 25H corners from FAIL 3 and platform from 7 to 0.
- R9 Frost Trap (64): worked to `f6aff54e5`; 25N 1/9, 0/10, 0/10 under the
  hold (25H 10/0, 8/2, 9/1).
- R9 Deformed kite (65), R11 from the cast: fails, 25H 0/9, 2/8, 1/9, 25N
  5/3, 6/4, 4/5 (FAIL 20 to 26, 6 to 12).
- R9 shade escape, Nitro gating (66, 114), Aura Mastery, Divine Sacrifice
  (99): pass.
- R9 takeover cooldowns (67): 25N 10/0, 7/3, 8/2.
- R9 spot interrupters, Frostbolt rotation (100): bolts 25N 10/0, 8/2, 8/2,
  25H 8/2, 4/6, 4/6; rotation 25N 10/0, 9/1, 9/1.
- R11 stand walk release (`ldw.release`): works; walks kept 1 s or more past
  the stand 25N 132 to 73 over a phase 1 2.4 times longer, 25H 165 to 68.
- R12 hold reverted, kite at reach plus 6 with a 12 yd hop and charges
  blocked, `attack enemy player` blocked: verdict due.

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
  pulls met her berserk, the Frost Trap starved; R12 hits her again
  (question 2).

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
Reanimated picks). 25N platform ranged with no add in reach hit her, holding
fire if 25N breaks earlier or loses phase 1 tanks (148); the hold cost 25N, so
they hit her pending question 2. A change runs at every difficulty unless its
mechanic is heroic only or a window shows normal loses by it (decision 30).
Healers within 40 yd of the tanks (41). Melee kill a Reanimated Adherent, then
fanatics, before adherents in phase 1 (42). mod-dungeon-scale keeps the mana
percent on a rescale (43, module commit `1092464`). A tank holding a Cult or
Deformed Fanatic presses its weakest defensive from 60%, the others from 35%
(57, not built yet). Done call: 25N met on `e01f91cf8`, `fbd076c73` (A 9, B
10, C 10), `0f8518b8e`, `98994c87b` (A 10, B 9, C 10), `6e1e78f04`,
`42a171ef9`, `b377e9b0b`, `6e62e1cd2`, `f1cd37a61` (30 of 30 where not given),
`f094c7a60` (A 9, B 10, C 10) and `f6aff54e5` (A 8 of 9, B 10, C 10), missed
on `f12edcb70` (A 10, B 6, C 8); no change may cost 25N.

**Open questions.**

1. Reanimated adds at 25H (FAIL in 29 of 30): a melee spot interrupter stays
   on its spot's adherent (decision 100), 21-39% of melee phase 1 picks, while
   a Reanimated Adherent, immune to magic, gets about 3.6 attackers against
   twice the 25N health. Recommendation: a melee spot interrupter takes a
   Reanimated Adherent over its spot's adherent while that adherent casts
   nothing, the kick duty still pulling it back for a bolt.
2. Should 25N ranged on her platform keep hitting her when no add is in their
   reach? Recommendation: yes, and drop the second half of decision 148 (hold
   fire if 25N breaks her barrier earlier). Round 11 made them hold fire: on
   `f12edcb70` the barrier broke at a median 7:05 instead of 2:59, 6 of 30
   pulls reached her 10 minute berserk, Frostbolt Volley killed 111, and
   composition B had only 6 clean pulls of 10. While they hit her
   (`f6aff54e5`) all 29 pulls were kills, 28 of them clean, with 3 phase 1
   tank deaths, as many as on the build before. Round 12 already went back to
   hitting her.

## Round 12 (on `f12edcb70`)

**Read.** `w148-lady-deathwhisper-25n-job13.md`,
`w148-lady-deathwhisper-25h-job14.md`: 30 traces each; `--guide`, `--barrier`
and `--kite` over all 60, `w147`'s for comparison; scratch scripts for phase 1
picks by role, the Frost Trap hunter's due waits by its target state, Deformed
kite timelines and tank deaths, act rows while kiting, the killers of
dominated players; the core's berserk timer and Dark Transformation.

**Deaths.** 25N: 25 kills; Frostbolt Volley 111 (6 pulls), her melee 52 (7),
Cult Fanatic melee 30 (16), Death and Decay 11, Consecration 3. 25H: 30 wipes,
fanatic melee 503, Shadow Cleave 139, adherent melee 86, Necrotic Strike 61,
Shadow Bolt 34, Deathchill Bolt 18.

**Why 25N fell: the hold.** The break moved from a median 2:59 (2:39-3:42, 29
pulls, `f6aff54e5`) to 7:05 (5:21-9:50, 30); her drain from 0.32 to 0.095% a
second with an add up, 0.805 to 0.37 with none. Ranged read `hold` in 58-70%
of their phase 1 picks; melee were on her about 48% on both builds. The 6
unclean pulls broke at 8:10-9:50 and met the 10:00 berserk; phase 2 lasted
1:30-2:10 as before, so the kite change took no part. Not a one-build noise
call: the hold's own picks and drain account for it. The Frost Trap FAIL is
the hold too: casts every 55-60 s (5-41 s on `f6aff54e5`); the trap hunter's
due wait was a median 12.1 s while `hold` (384 waits) against 3.5-4.5 s on an
add or her, its tick alternating `drop target` (99) and the hold's target
action (62) above the trap (61.5).

**Picked.**

- The hold: the 6 unclean B/C pulls, Frost Trap 29. Reverted.
- Deformed kite, 25H 26, 25N 12. The trigger at reach plus 2 (about 7 yd):
  kite moves began 5.9-7.1 yd from the add, which still hit at up to 8.2 yd
  while both moved (icch2 Ichcab 2:00.0-2:06.1, a 39k Necrotic Strike then a
  48k killing swing; icch14 1:03.1, the tank stood while the add closed from
  14 to 6.9 yd and the killing hit came 34 ms after the move). Tanks charged
  while `ldw.kite` read 1: 25H 20 times in 16 pulls, 25N 13 in 10 (icch3
  0:29.18, a bear's Feral Charge into the transforming fanatic, dead at
  0:29.65). Deformed melee killed 24 25H tanks while they kited, 10 tanks not
  kiting, 55 others.
- Dominated deaths, 25N 10, 25H 3. The generic `attack enemy player` (55)
  fired in 28 of 30 25N pulls (193 act rows) and all 30 25H (289): iccn14's
  Icnoai killed the dominated Icnoak with 28.8k. It was the only generic
  picker on a victim. Review: a damage dealer had picked the victim with it
  before 6 of the 17 25N dominated deaths; splash (Consecration, Blade Flurry,
  Death and Decay, Starfall, Seed of Corruption) and pets killed the other 11,
  and all 3 at 25H (Consecration, Hurricane, Mind Sear, Volley, Seed), open.

Not picked: reanimated adds (question 1), 25H Deathchill Blast 17 and Bolt
kicks 14, 25H Frost Trap 3.

**Fix.** Deathwhisper files only, every difficulty and size.

- Hold reverted: `DeathwhisperTargets.cpp/.h`, `DeathwhisperMultipliers.cpp`,
  `DeathwhisperActions.cpp/.h`, `DeathwhisperTriggers.cpp/.h` back to hitting
  her; R11's other changes kept.
- Kite: `LDW_KITE_MARGIN` 2 to 6, `LDW_KITE_HOP` 8 to 12; block
  `lady deathwhisper kite charges` (`Family::Charge`, tanks, while
  `LdwKitesDeformed`).
- Block `lady deathwhisper dominated players`: `attack enemy player`, every
  role, while the fight is live.
- Reader: `--kite` (each `ldw.kite` span up to its tank's death, the
  Deformed's melee on a kiting tank, another tank or others, charges while
  kiting), 2 tests; `hold` marked
  `f12edcb70` only. Shared code: none.

**Next window should show** (baseline `f12edcb70`): 25N breaking near 2:59
again, no berserk pull (6) and the done rule met; no `ldw.target` `hold`; the
Frost Trap passing at 25N (FAIL 29); the Deformed kite lower (25H 26, 25N 12),
`--kite` with no charges while kiting (25H 20, 25N 13) and fewer kiting tanks
dead (25H 24, 25N 1); 25N dominated deaths lower (10; 25H's 3 were splash)
with no `attack enemy player` act rows; R11's gains holding (walks kept 73
and 68, shades FAIL 2, corners and platform 0).

**Previous fix verdict (Round 11)**, pass/FAIL A, B, C:

- Kite from the cast: fails; 25H 0/9, 2/8, 1/9 (FAIL 20 to 26), 25N 5/3, 6/4,
  4/5 (6 to 12).
- Stand walk release: works; walks kept 1 s or more 25N 132 to 73, 25H 165 to
  68; 458 and 388 released.
- Shade cast break: works at 25N; blasts 14 to 2, victims mid-cast 10 to 0,
  shades FAIL 10 to 2 (10/0, 8/2, 10/0); 159 breaks, 318 hold vetoes.
- Spare front stand: works; 25H corners FAIL 3 to 0, platform 7 to 0.
- 25N hold fire: costs 25N (above), reverted.
