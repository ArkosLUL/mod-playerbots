# Polish log: Lady Deathwhisper (25N, 25H)

Trace slug `lady-deathwhisper`, raids `iccn` (25n) and `icch` (25h), DC scenario
`icc-deathwhisper`: Marrowgar set done, dropped on the stairs at (-540, 2211,
57.05); DC engages her on the main tank, cutting her intro; her room's
Deathspeakers despawned; the ICC zone buff is off. Comps: 25 2 tanks, 4 healers;
10 2 tanks, 2 healers. Reader `tools/botobs/bosses/lady_deathwhisper.py`
(`--summary` runs `--barrier`, `--pickup`, `--adds` and `--shades`; `--cleave`
reads the Shadow Cleave stand), tests in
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

The early barrier break is not a hit: mod-dungeon-scale's creature reset
(`ResetCreatureIfNeeded`, `src/DungeonScale.cpp:4599` of that module) keeps
mana as `GetPower(POWER_MANA) / GetMaxPower(POWER_MANA)`, an integer division
that is 0 for any mana not full, so her mana drops to 0 and her next hit ends
phase 1. On `6e1e78f04` her mana and both Risen Deathspeaker Servants' (36844)
fell to 0 in the same snapshot in all 41 early breaks (25N 25, 25H 16, at
0:17-0:33). Health survives through the module's local commit `60bac83`. A
reset follows an adjusted player count change, a config reload or a forced
update on a player entering or leaving.

What kills 25H on `6e1e78f04`: 16 of 30 pulls break early; the pickup tank
takes her in every open within 2.5-11.4 s and her melee kills 33 there. The 14
pulls with no early break all lose a tank to a fanatic pile in phase 1
(0:18-3:34), with 2-8 fanatics up and 1-5 on the dying tank. Then the cascade:
fanatics on non-tanks (fanatic melee 12.9 a pull, 8.4 on `98994c87b`), Shadow
Cleave, Vengeful Blasts, Frostbolt Volley, her melee and Frostbolts on the
tanks.

**Status on `6e1e78f04`.** 25N: A 10/10, B 10/10, C 10/10 clean (kills
1:44-5:11, median 1:57, 0-3 deaths): done rule met. 25H: A 0/10, B 0/10,
C 0/10, all wipes, 28-33 deaths, 1:32-7:46 (median 3:40).

**Open failures, 25H, ranked** (30 pulls, `6e1e78f04`; non-tank deaths before
the first tank death, 76 pull-minutes):

1. The first tank dies in phase 1 under a fanatic pile in 15 of 30 pulls
   (B 8, C 4, A 3), every no-break pull among them; plan question 3.
2. Shadow Cleave 42 deaths (21 on `98994c87b`); 562 hits on players other than
   the cleaver's victim (melee 396, ranged 121, healers 45): R5 cleave stand.
3. Fanatic melee 54 (55).
4. Vengeful Blast 36 (37), her melee 35 (137), Frostbolt Volley 31 (32), Death
   and Decay 8 (12).
5. The first tank's death in phase 2: her in 9 pulls (melee, Frostbolt,
   Volley), fanatics in 6.
6. The early break (dungeon-scale reset): plan question 1.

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
  only since R4; 25H ranged on her 63-100% of phase 1, no-break pulls still
  lose a tank to fanatics (question 3). 25N back on the kill order (22-59%).
- R4 pickup tank (`ldw.pickup`, `TankPick` `pickup`, redirects onto it):
  works in every composition (Round 5 verdict).
- R5 Shadow Cleave stand (`ldw.cleave`, `DeathwhisperCleave.cpp`): verdict due
  on the next window.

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
loses by it (decision 30). Done call: 25N met on `e01f91cf8` (30 of 30),
`fbd076c73` (A 9, B 10, C 10), `0f8518b8e` (30 of 30), `98994c87b` (A 10, B 9,
C 10) and `6e1e78f04` (A 10, B 10, C 10); no change may cost 25N.

**Open questions** (to the user, each with a recommendation).

1. Patch mod-dungeon-scale's mana reset to float division
   (`(float)GetPower / (float)GetMaxPower`), a local module commit beside
   `60bac83`. Shared: every mana creature it rescales. Recommended: yes; phase 1
   then runs in full everywhere. The 5 25N pulls with no early break on
   `6e1e78f04` still killed clean at 4:09-5:11, so 25N holds without the early
   break.
2. A healer stand: healers keep within 40 yd of the tanks, in phase 1 between
   the door stands, in phase 2 near her tank. On `6e1e78f04` 25H a tank holding
   adds in phase 1 had no healer in 40 yd 15% of its time (3.2 of 4 on
   average); her tank in phase 2 15% (2.2 of 4). Recommended: yes.
3. Heroic phase 1 kill order: every no-break 25H pull loses a tank to a fanatic
   pile at 0:18-3:34 (1:16-9:01 on `0f8518b8e`, before ranged stayed on her).
   Recommended: melee take fanatics before adherents in heroic phase 1, or
   casters back on fanatics while any is up (decision 29 amended).

## Round 5 (`6e1e78f04`)

**Read.** `w135-lady-deathwhisper-25n-job3.md`,
`w135-lady-deathwhisper-25h-job4.md`; `--barrier --pickup --adds --shades`
over all 60 traces; scratch scripts for the first tank death (phase, killer,
adds on it, 10 s damage and heals), non-tank deaths before it by blow, healers
in 40 yd of each tank, Shadow Cleave hits by role, bystander angle and target,
creature mana per snapshot round each break, `DungeonScale.cpp`
`ResetCreatureIfNeeded`, the core cone target check and the fanatic AI.

**Deaths.** 25N: 30 kills, 0-3 deaths, 14 in all: Dominate Mind victims' spells
9, fanatic melee 3, her melee 2. 25H: 30 wipes, 28-33 deaths; a pull: fanatic
melee 12.9 (8.4), Shadow Cleave 4.5 (3.8), her melee 3.6 (7.1). Non-tank deaths
before the first tank death (76 pull-minutes, 93 on `98994c87b`): fanatic melee
54 (55), Shadow Cleave 42 (21), Vengeful Blast 36 (37), her melee 35 (137),
Frostbolt Volley 31 (32), Death and Decay 8 (12). First tank death: phase 1
fanatic pile 15, phase 2 her 9, phase 2 fanatics 6.

**Picked.** Shadow Cleave on bystanders: the largest killer a bot fix can
reach. The first-ranked failure, phase 1 fanatic piles, is a kill order call
(question 3). Before the first tank death the cleave hit 562 players other than
its victim (melee 396, ranged 121, healers 45; 42 deaths by the blow); per
composition melee/ranged/healers A 180/65/13, B 92/47/14, C 124/9/18. Melee
bystanders stood 0-30 degrees off the fanatic's facing in 205 hits, 30-60 in
137, beyond 60 in 54; their own target was another add on the same tank in
195, an add held elsewhere in 121, the cleaver itself in 39, other 41, mostly
2-6 yd from the fanatic's tank. 25N: 52 bystander hits, no death.

Root cause: the boss doc meant melee behind the fanatics, through generic tank
facing and rear flank, but rear flank (and `SetBehind`) covers only the bot's
own target. A bot on an adherent or another tank's add stands in front of
every other fanatic in the pile; nothing in the encounter knew where any cone
pointed.

**Fix (bug: melee are meant out of the cleave).** `DeathwhisperCleave.cpp`,
from the tick: each non-tank bot within 1 yd of a live fanatic's cone (aimed at
the fanatic's victim, 8 yd plus the bot's reach, 104 degrees, anywhere inside
2.5 yd) latches the nearest spot 2 yd clear of every cone and every
`LdwHazardsFor` hazard: melee on a ring at melee range less 1.5 yd round its
target, the rest up to 10 yd from where they stand, no farther from their
target; each candidate is LOS- and floor-checked, nearest first, six at most.
Park within 0.75 yd, unpark past 2.5. The stand drops when the target changes,
a melee target moves 2 yd, a cone comes within 1 yd of the spot, or a ranged
bot has no fanatic within 6 yd of its cone. `icc lady deathwhisper cleave`
walks there (`ACTION_RAID + 7`, below the dodge); `lady deathwhisper cleave
hold` (`OwnMovement`, non-tanks) keeps only attacks, reach, the cleave walk,
both dodges, the Dominate Mind duty and battle res while a stand is held. No
clear spot: `blocked`, retried after 500 ms. Every difficulty (decision 30: the
cleave exists on all four); same code with a real player in the raid, whose
fanatics count as anyone's. Probe `ldw.cleave` (`walk`, `parked`, `blocked`,
`clear`); reader `--cleave` (tested, not in `--summary`). Shared code: none.

**Review fix.** The walk (`ACTION_RAID + 7`) outranks reach heal, battle res
and the Dominate Mind duty walk, so it pulled those bots back to the spot while
a fanatic stood near it. A stand reached once now lets go when its bot is moved
2.5 yd off onto cone-free ground, and a bot on a Dominate Mind duty takes none
(`ldw.cleave` `duty`).

**Next window should show.** 25H `--cleave`: bystander hits before the first
tank death well under 562 (melee under 396), Shadow Cleave deaths under 42,
and most remaining hits on bots reading `blocked` or `walk`, few on `parked` or
`clear` (those would mean the cone model is off). Fanatic melee and her melee
before the first tank death not above 54 and 35. 25N: at least 8 clean per
composition, kills not slower than 1:44-5:11 (median 1:57), its 52 bystander
hits down.

**Previous fix verdict (R4 pickup tank).** Works in every composition; its
mechanic is her melee in the phase 2 open.

- 25H: a pickup latched in all 16 opens and took her each time. Open span
  median A 6.4 s (8 opens), B 6.1 (2), C 8.0 (6), all 2.5-11.4 s (19.0 median
  on `98994c87b`); deaths to her melee in the opens A 12, B 3, C 18, 2.1 an
  open (5.6; A 51 in 8, B 24 in 7, C 53 in 8). Before the first tank death her
  melee killed 35 (137): A 13, B 3, C 19. C stays highest, 3.0 an open.
- 25N: every open picked up, median 2.3-3.0 s, 2 deaths in them (C); ranged
  phase 1 picks back on the kill order (`--barrier` `boss` 22-59%, 91-100% on
  `98994c87b`), no phase 1 tank death; A 10, B 10, C 10 clean.
