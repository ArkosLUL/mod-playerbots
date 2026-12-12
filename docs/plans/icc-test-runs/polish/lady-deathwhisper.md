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
the Deformed kite and its kills, `--guide` the video guide's tactics), tests in
`tools/botobs/tests/test_lady_deathwhisper.py`. Mechanics and decisions:
`docs/raids/icecrown-citadel/lady-deathwhisper.md`. Older rounds:
`history/lady-deathwhisper.md`.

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
against a tank's 7-8, but lands swings up to 8.2 yd off while both move. A
kiting tank builds no threat on it, so melee on it pass 110% and it turns on
them. Reanimated adds carry twice the 25N health at 25H (Cult Fanatic 543,855
against 271,928). Every fanatic kind casts Shadow Cleave on its victim, first
at 14-16 s, then every 9.5-11 s: a 104 degree cone (60 on 10N), 8 yd plus the
target's 1.5 yd reach, and anyone within 2 yd of the fanatic. Adherents melee
their victim and cast Deathchill Bolt on it (2 s, every 9-13 s, kickable);
Shroud of the Occult reflects spells, so only a physical kick lands on a
shrouded one (a Reanimated one only takes no magic damage, 71234, so any kick
lands). Kickable: her Frostbolt (InterruptFlags 15), Deathchill Bolt and Blast
(47); her Shadow Bolt is not (0). Adds open on a random player and go to
healers on heal threat. Phase 2: every 12 s 3 shades (25H) each chase the
player nearest its spawn bar her victim, rooted 2 s, then 5.1-5.3 yd/s for 5 s;
it blasts only on its own victim, its first swing (71494 procs on its melee
hit), 20 yd round the victim for ~23k (25H; 25N hits the victim only). A bot
mid-cast runs no triggers, so it can't dodge until another bot's tick breaks
the cast. Her combat reach is 6 (model 30893): Auto Shot needs 13.8 yd from
her, and the generic flee moves a caster targeting her inside 9.5 yd.
Movement: reach melee and the stand walks share `MOVEMENT_COMBAT`, so a reach
move waits out the last walk's delay (`IsWaitingForLastMove`).

The barrier no longer breaks early: mod-dungeon-scale's local commit `1092464`
(decision 43) keeps a creature's mana percent on a rescale, in every build from
`42a171ef9`. 25N phase 1 drains to a break at a median 2:50 (again on
`5d8570dba`; 7:05 under `f12edcb70`'s hold fire). 25H needs about 5 min of
phase 1: the break came in 16 of 30 on `b377e9b0b`, 13 on `6e62e1cd2`, 20 on
`f1cd37a61`, none on `f094c7a60`, 1 on `f6aff54e5` and `f12edcb70`, 3 on
`5d8570dba`.

What kills 25H on `5d8570dba`: 30 wipes at 2:47-10:29 (median 3:36, 32
deaths), 27 in phase 1: fanatic melee 507 (16.9 a pull; 10.3-12.2 before
`f094c7a60`), Shadow Cleave 131, adherent melee 91, Necrotic Strike 73, Shadow
Bolt 27, her melee 25, Frostbolt Volley 22, Death and Decay 16.

**Status on `5d8570dba`.** 25N: A 10/10, B 10/10, C 10/10 clean, 30 kills at
4:12-5:31: done rule met. 25H: A 0/10, B 0/10, C 0/10.

**Open failures, ranked** (`--guide` FAIL pulls on `5d8570dba`, 25H then 25N,
30 each, per A/B/C):

1. Reanimated adds die fast: 25H 30 (10/10/10), 25N 0. Decision 152 built in
   R13.
2. Deformed Fanatic kited: 25H 20 (9/4/7), 25N 7 (3/3/1). Picked in R11, R12
   and R13: still failing on R13's build makes it stuck.
3. Deathchill Blast kicked: 25H 17 (7/4/6). R13 kick hold.
4. Deathchill Bolts kicked: 25H 12 (3/2/7), 25N 3. R13 kick hold.
5. No dominated player dies: 25N 8 (2/2/4), 25H 5 (2/2/1). Splash from many
   sources, a boss doc known gap.
6. Push waits for the wave: 25N 6 (2/3/1), 25H 3. Her mana drains 0.4-1% a
   second during holds with no damage on her in the trace; cause unfound.
7. 25N: center 5 (0/2/3; 25H 1), takeover cooldowns 5 (0/5/0), two tanks share
   her 3, shades 3, Vampiric Might 3 (1/1/1 under R13's reader rule; 25H 1),
   Frostbolt rotation 1, lust 1 (25H 1). 25H: Frost Trap 3 (0/3/0), Divine
   Sacrifice 1, phase 2 add door 1.
8. 25H phase 1 collapse: fanatic melee 16.9 a pull against 10.3-12.2 before
   `f094c7a60`; the reanimated adds and the Deformed are its traced parts.
9. Healers spend about half their phase 1 effective healing on non-tanks
   (generic heal engine, not this boss's code).

Pass in every pull they apply to: 25N phase 2 pickup, area damage held for
Mind, Frost Resistance Aura, Aura Mastery, Nitro, Frost Trap; corners, platform
and area damage held for Mind at both sizes.

**Fixes in place** (verdicts on `5d8570dba`, FAIL A/B/C).

- R1 fanatic threat cap (`ldw.addcap`): partial, kept; misses DoTs, splash and
  spells in flight.
- R2 shade-cast hold, R11 shade cast break (`ldw.castbreak`): works; 25N
  shades 3.
- R2 entrance owner (`ldw.entrance`), Misdirection duty (`ldw.md`): works.
  R2 door stands: the 25H phase 2 add tank only.
- R3 tank pick (`TankPick` `threat` tier), R4 pickup tank (`ldw.pickup`):
  works.
- R3/R4 phase 1 ranged on her (decision 29, `DpsPick` `onBarrier`): heroic
  only.
- R5 Shadow Cleave stand (`ldw.cleave`): partial, kept; 25H Shadow Cleave
  deaths 131.
- R6 melee fanatics first under the barrier (42), healer stand (`ldw.heal`,
  41): works.
- R7 Deathchill Bolt kick duty (`ldw.kick`): works where a holder is in reach
  with its kick ready; generic interrupts spent the kicks (R13).
- R8 entrance add to the tank holding the fewest adds (56): works.
- R9 corners (64), R10 platform, R11 spare front stand (143): works, 0 FAIL.
- R9 Frost Trap (64): works again with the hold gone; 25N 0, 25H 0/3/0.
- R9 Deformed kite (65), R11 from the cast, R12 reach plus 6, hop 12, charges
  blocked: works on the tank (charges while kiting 25H 20 to 0, 25N 13 to 0;
  Deformed swings on kiting tanks 25H 7 with 1 death, 25N 0); FAIL 25H 26 to
  20, 25N 12 to 7, the rest melee it killed.
- R9 shade escape, Nitro gating (66, 114), Aura Mastery, Divine Sacrifice
  (99): pass, 25H Divine Sacrifice 1.
- R9 takeover cooldowns (67): 25N 0/5/0.
- R9 spot interrupters, Frostbolt rotation (100): bolts 25H 3/2/7, 25N 3;
  rotation 25N 1.
- R11 stand walk release (`ldw.release`): works.
- R12 hold reverted: works; 25N clean 10/10/10 (10/6/8), Frost Trap 25N 29 to
  0, no berserk pull.
- R12 `attack enemy player` block: works as a block, every act row vetoed;
  dominated deaths 25N 10 to 8, 25H 3 to 5, all splash.
- R13 melee leave a tank-held Deformed, class interrupt hold, generic
  Polymorph block, decision 152 `risen`, Vampiric Might reader rule: verdict
  due.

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
turns on her Frostbolt, each with a backup (100); on heroic a melee spot
interrupter leaves its idle spot adherent for a Reanimated Adherent (152).
Nitro Boosts only where the run decides a death (114). Curse of Torpor kicks
and a death knight range tank skipped (98). Hunters Misdirect the entrance add
as it spawns (decision 14) onto the tank holding the fewest adds (56). Phase 1
ranged stay on her while melee kill the adds, heroic only (decision 29, with
the Deformed and Reanimated picks). 25N platform ranged with no add in reach
hit her, holding fire if 25N breaks earlier or loses phase 1 tanks (148); the
hold cost 25N, so they hit her pending question 2. A change runs at every
difficulty unless its mechanic is heroic only or a window shows normal loses
by it (decision 30). Healers within 40 yd of the tanks (41). Melee kill a
Reanimated Adherent, then fanatics, before adherents in phase 1 (42).
mod-dungeon-scale keeps the mana percent on a rescale (43, module commit
`1092464`). A tank holding a Cult or Deformed Fanatic presses its weakest
defensive from 60%, the others from 35% (57, not built yet). Done call: 25N
met on `e01f91cf8`, `fbd076c73` (A 9, B 10, C 10), `0f8518b8e`, `98994c87b`
(A 10, B 9, C 10), `6e1e78f04`, `42a171ef9`, `b377e9b0b`, `6e62e1cd2`,
`f1cd37a61` (30 of 30 where not given), `f094c7a60` (A 9, B 10, C 10),
`f6aff54e5` (A 8 of 9, B 10, C 10) and `5d8570dba` (A 10, B 10, C 10), missed
on `f12edcb70` (A 10, B 6, C 8); no change may cost 25N.

**Open questions.**

1. Should 25N ranged on her platform keep hitting her when no add is in their
   reach? Recommendation: yes, and drop the second half of decision 148 (hold
   fire if 25N breaks her barrier earlier). Round 11 made them hold fire: on
   `f12edcb70` the barrier broke at a median 7:05 instead of 2:59, 6 of 30
   pulls reached her 10 minute berserk, Frostbolt Volley killed 111, and
   composition B had only 6 clean pulls of 10. Hitting her again on
   `5d8570dba`, all 30 pulls were clean kills. Round 12 already went back to
   hitting her. Answered: plan decision 170, the fallback is dropped.

## Round 13 (on `5d8570dba`)

**Read.** `w149-lady-deathwhisper-25n-job13.md`,
`w149-lady-deathwhisper-25h-job14.md`: 30 traces each; `--guide`, `--kite` and
`--kicks` over all 60; scratch scripts for the Deformed's kills with the
killer's pick and the kiting tank, class interrupts by target and her cast,
unkicked bolts against a kicker in reach on cooldown, Polymorph casts and auras
on adds, Vampiric Might answers against the add's death, dominated players'
killing blows, reanimated add lifetimes, her mana under the push hold.

**Deaths.** 25N: 30 kills; fanatic melee 21 (14 pulls), Necrotic Strike 3, her
melee 3, Blade Flurry 2, Windfury 2. 25H: 30 wipes (median 32 deaths), fanatic
melee 507, Shadow Cleave 131, adherent melee 91, Necrotic Strike 73, Shadow
Bolt 27, her melee 25, Frostbolt Volley 22, Death and Decay 16.

**Picked.**

- Deformed kite, 25H 20, 25N 7 (third pick). R12 held on the tanks; the
  Deformed killed 14 before the first tank death in 9 25H pulls (melee on it 5,
  melee on another fanatic 5, ranged 1, tanks 3) and 78 after (11 FAIL pulls
  are that cascade only); 25N 13 in 7 pulls, all melee, 9 on it. Melee hit it
  by the barrier tier while the kiting tank's threat stands still, pass 110%
  and draw it: iccn28 `631_445` 1:21.8, Icoeai killed while the add's victim
  column still showed its kiting tank 12 yd off, then Icoean. `DpsPick`
  (`DeathwhisperTargets.cpp:146`) never left a held Deformed to the casters,
  as decision 65 has it.
- Deathchill Blast 25H 17, Bolts 25H 12, 25N 3. The generic class interrupts
  fire on her Shadow Bolt, which can't be kicked: up to the first tank death
  615 on her in 25H phase 1 (Wind Shear 385, Spell Lock 138, Shield Bash 46,
  Mind Freeze 45), 1930 at 25N; 259 of 265 kicked Shadow Bolts landed (first
  10 25N pulls); 260 (25N 221) more on adds: 108 (56) in a Curse of Torpor,
  118 (121) in Dark Transformation or Empowerment, 35 (39) in nothing. Of 144
  unkicked 25H bolts, 85 had a kicker in reach whose kick was cooling down
  from her, as had 17 of 29 Blasts; all 28 landed Blasts had no duty, nobody
  free with a ready kick in reach.
- Reanimated adds 25H 30: 0-4 of a pull's 2-9 died within 20 s, adherents a
  median 15-53 s. Decision 152 built.
- Generic Polymorph: 1430 casts on adds before the first tank death at 25H, no
  aura landed (the duty's on dominated players: 29 in 10 pulls). Blocked.
- Vampiric Might 25N 8: of 11 unanswered buffs, 8 were on adds dead within 3 s
  (6 within 0.7 s), 2 had a duty with no cast in 3 s, 1 no duty. The reader
  owed purges nobody could cast: now 25N 3 (1/1/1), 25H 1.

Not picked: dominated deaths 25N 8, 25H 5, as the block holds and the killers
are splash from many sources (25N Blade Flurry 2, Consecration, Death and
Decay, Explosive Trap, Hammer of the Righteous, Maul, a pet's Thunderstomp;
25H Blizzard, Flamestrike, Thunderstorm, a pet's Cleave and melee, Frost
Fever), stunned victims too; push 25N 6 (cause unfound); 25N takeover
cooldowns 5 (all B) and center 5, not reached.

**Fix.** Deathwhisper files only, every difficulty and size unless noted.

- `DpsPick` (`DeathwhisperTargets.cpp:146`): melee skip a Deformed or
  transforming fanatic a tank holds (`LdwIsDeformed`,
  `DeathwhisperKite.cpp:33`).
- `IccLadyDeathwhisperKickHoldMultiplier` (`DeathwhisperMultipliers.cpp:74`,
  `LdwKickWasted` in `DeathwhisperInterrupts.cpp:184`): a class interrupt on
  her outside a Frostbolt or an add outside a Deathchill Bolt or Blast (Curse
  of Torpor too, decursed per decision 98), or a spell one on a shrouded
  adherent, scores 0.
- Block `lady deathwhisper add polymorph` (`DeathwhisperDefinition.cpp:115`).
- Decision 152, heroic: `IdleSpotRisen` (`DeathwhisperTargets.cpp:327`), a
  melee spot interrupter takes a Reanimated Adherent while its spot's adherent
  casts nothing kickable (`ldw.target` `risen`).
- Reader: `--kicks` WASTED KICKS, `--kite` its kills split at the first tank
  death, `--guide` Vampiric Might owing no purge on an add dead within 3 s; 3
  tests. Shared code: none.

**Next window should show** (baseline `5d8570dba`): wasted kicks near 0 (25H
615 on her and 260 on adds, 25N 1930 and 221), Deathchill Blast and Bolt FAILs
down (25H 17 and 12, 25N 3), Curse of Torpor landing more (whole pulls 25H
519, 25N 37) with decurse keeping up; Deformed kills before the first tank
death near 0 (25H 14 in 9 pulls, 25N 13 in 7) and the kite FAIL down (25H 20,
25N 7), the Deformed still dying (casters on it); `risen` picks at 25H and
reanimated adds FAIL below 30; no generic Polymorph on an add (1430); 25N
still clean 10/10/10 with the break near 2:50.

**Previous fix verdict (Round 12)**, FAIL A/B/C:

- Hold reverted: works; 25N clean 10/6/8 to 10/10/10, Frost Trap 29 to 0, no
  berserk pull, break back to a median 2:50.
- Kite reach plus 6, hop 12, charges blocked: works on the tank, charges while
  kiting 25H 20 to 0, 25N 13 to 0, Deformed swings on kiting tanks 25H 7 (1
  death; 24 tank deaths on `f12edcb70`), 25N 0; kite FAIL 25H 26 (9/8/9) to 20
  (9/4/7), 25N 12 (3/4/5) to 7 (3/3/1), the rest the Deformed killing melee.
- `attack enemy player` blocked: works as a block, every act row vetoed;
  dominated deaths 25N 10 (0/5/5) to 8 (2/2/4), 25H 3 to 5 (2/2/1), all splash.
