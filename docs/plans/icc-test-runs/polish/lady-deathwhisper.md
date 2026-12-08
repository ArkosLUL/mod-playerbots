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
phase 1: on `b377e9b0b` 16 of 30 25H pulls got there, at 3:50-5:26.

What kills 25H on `b377e9b0b`: all 30 wipe at 2:07-10:05 (median 4:36; A
2:11-7:18, B 2:48-4:55, C 4:15-10:09). The first tank dies at 0:21-8:33
(median about 3:22), 21 of 30 in phase 1, the high door's tank first in 18 of
those 21; A's DK tank died first in 9 of 10, B's bear in 8 of 10. Over their
last 10 s the 30
dying tanks took fanatic melee 1570k, Deathchill Bolt 519k, adherent melee
469k, Necrotic Strike 367k, Shadow Cleave 233k. Up to then the high door's
tank held 2.64 adherents and 0.76 fanatics on average, the low's 1.35 and
0.89. Non-tank deaths: phase 1 before the first tank death 117, after it 387;
phase 2 before 59, after 256.

**Status on `b377e9b0b`.** 25N: A 10/10, B 10/10, C 10/10 clean (kills
3:52-6:03, median 4:10, 0-5 deaths): done rule met. 25H: A 0/10, B 0/10,
C 0/10, all wipes, 29-33 deaths.

**Open failures, 25H, ranked** (30 pulls, `b377e9b0b`):

1. The first tank dies in phase 1 in 21 of 30, under adherents' melee and
   Deathchill Bolts on top of fanatic melee: 1731 bolts before it (18.4 a
   minute), 1468 landed, 166 kicked. R7 (`ldw.kick`).
2. The high door's tank holds twice the low's adherents: the high door spawns
   two a wave, and the entrance add goes to the nearer tank, the high one 88
   times against 46 (its stand 0.6 yd nearer). Question Q1.
3. Phase 2 (reached in 16 of 30): her melee 90 deaths; at the break the
   pickup tank stood 16-65 yd off her.
4. The cascade after the first tank death: fanatic melee 353 deaths, adherent
   melee 109, Shadow Cleave 96, Necrotic Strike 28.
5. Healers spend about half their phase 1 effective healing on non-tanks:
   generic heal engine, not this boss's code.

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
  verdict due.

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
C 10), `6e1e78f04` (A 10, B 10, C 10), `42a171ef9` (30 of 30) and `b377e9b0b`
(30 of 30); no change may cost 25N.

**Open questions.**

- Q1 (amends decision 14): the 25-man entrance add goes to the bot tank
  nearest it, which is the high door's tank in 88 of 134 phase 1 spawns on
  `b377e9b0b`, the side already taking two adherents a wave; that tank died
  first in 18 of 21 phase 1 tank deaths. Give it instead to the bot tank with
  the fewest adds on it when it spawns, the nearer one on a tie? Recommended:
  yes, at every difficulty (10H phase 2 keeps her tank excluded); the
  Misdirection duty follows the owner as it does now.

## Round 7 (`b377e9b0b`)

**Read.** `w140-lady-deathwhisper-25n-job1.md`,
`w140-lady-deathwhisper-25h-job2.md`; `--adds`, `--kicks` and `--barrier`
over all 60 traces, and the 30 25H traces of `42a171ef9` for the bolts;
scratch scripts for deaths by blow split by phase and the first tank death,
each tank's adds up to it, the dying tank's last 10 s by source and the heals
on it, healer cover and heal targets, spawns per door, every adherent's bolt
(landed, kicked, kickers in reach) and kicks on shrouded adherents by school.

**Deaths.** 25N: 30 kills, 0-5 deaths, 37 in all (fanatic melee 13,
Necrotic Strike 3, the rest player and pet spells, Consecration 4 and Maul 3
the most); no Deathchill Bolt death. 25H: 30 wipes, 29-33 deaths; by blow
fanatic melee 353, adherent melee 109, Shadow Cleave 96, her melee 90,
Deathchill Bolt 59, Frostbolt Volley 31, Necrotic Strike 28, Vengeful Blast
24, Deathchill Blast 19, Shadow
Bolt 19. Non-tank deaths before the first tank death: phase 1 117 (fanatic
melee 52), phase 2 59.

**Picked.** Failure 1, the first tank death in phase 1; this round takes its
bolt share, a bug against the doc's counter ("Interrupt").

- The dying tank's last 10 s, summed over 30: Deathchill Bolt 519k and
  adherent melee 469k behind fanatic melee 1570k; the high door's tank (2.64
  adherents on it) died first in 18 of 21 phase 1 tank deaths.
- Bolts before the first tank death: 1731 (18.4 a minute), 1618 on a tank,
  1468 landed (85%), 166 kicked (10%). On `42a171ef9`: 3.3 a minute, 79 of 167
  kicked (47%).
- Root cause: the counter was generic, the bot on an adherent kicks its bolt
  (doc row "melee and hunters take adherents first"). Decision 42 took melee
  off adherents in phase 1 (1-20% of melee picks) and decision 29 keeps heroic
  ranged on her, so no bot had an adherent as target, and the generic
  interrupts only kick the bot's own target. A bot with a kick stood in reach
  of 1610 of 1730 casts (melee within 5 yd of 877).
- Shroud: on shrouded adherents physical kicks stopped 47 of 48 bolts, spell
  kicks 48 of 97; on bare ones magic 159 of 166, physical 82 of 82. The doc's
  "shrouded ones can't be kicked" was wrong.

**Fix.**

- `LdwUpdateBoltKicks` (`DeathwhisperInterrupts.cpp`), from the tick every
  100 ms: each Cult or Reanimated Adherent casting a Deathchill Bolt with no
  duty, lowest guid first, goes to the lowest-guid free bot with a kick ready
  in reach (`LdwReadyInterrupt`); free is alive, undominated, not mid-cast, on
  no kick or CC duty and, once the barrier is down, without a kick in reach of
  her. The duty drops with the cast or once the holder can't kick. Probe
  `ldw.kick` (bot to adherent, `0` released), state `kickDuty`.
- `LdwReadyInterrupt` tries only physical kicks (Kick, Pummel, Shield Bash) on
  a shrouded adherent. Review: a Reanimated one was first held to them too,
  but 71234 is -100% magic damage taken, not an immunity, so it isn't.
- Node `icc lady deathwhisper bolt kick` at `ACTION_RAID + 7.5`, above the
  cleave stand; a plain action, so no brake or shade-cast multiplier holds it.
  Every difficulty, both phases.
- Reader: `--kicks` counts the bolts up to the first tank death (on a tank,
  landed, kicked, under `ldw.kick`, kicked by its holder, kicks by spell);
  `--adds` adds the dying tank's last 10 s by source with the healing that
  landed, and each tank's average fanatics and adherents held up to then;
  `--summary` caps waves at 5, entrance adds at 3, blasts at 4 (1.9-3.3 KB
  over the 60 pulls). Six tests. Shared code: none.

**Next window should show.**

- 25H `--kicks`: well over 10% of bolts kicked and well under 85% landed
  before the first tank death, `ldw.kick` on most of them, its holder doing
  most kicks; Deathchill Bolt deaths under 59.
- 25H `--adds`: the dying tank's Deathchill Bolt share of its last 10 s down;
  the first tank death later than a median 3:22, fewer than 21 of 30 in
  phase 1; more pulls reaching phase 2 than 16.
- 25N: at least 8 clean per composition; the kick node must not pull melee
  off fanatics (`--barrier` melee picks still mostly fanatic).

**Previous fix verdict (R6).** Works in every composition, kept.

- Decision 42 (melee fanatics first): 25H melee phase 1 picks fanatic 68-89%,
  adherent 1-20% (64-68% adherent on `42a171ef9`); fanatic melee deaths 18.6
  to 11.8 a pull, Shadow Cleave 6.7 to 3.2; the first tank death median 1:18
  to about 3:22, in phase 1 21 of 30 instead of 30.
- Decision 41 (healer stand): a 25H tank holding adds had no healer in 40 yd
  0-15% of the time (10-22% before; one pull 44%, its tank dead at 0:21).
- 25N: A 10, B 10, C 10 clean, no Deathchill Bolt death.
