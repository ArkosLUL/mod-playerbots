# Polish log: Lady Deathwhisper (25N, 25H)

Trace slug `lady-deathwhisper`, raids `iccn` (25n) and `icch` (25h), DC scenario
`icc-deathwhisper`: Marrowgar set done, dropped on the stairs at (-540, 2211,
57.05); DC engages her on the main tank, cutting her intro; her room's
Deathspeakers despawned; the ICC zone buff is off. Comps: 25 2 tanks, 4 healers;
10 2 tanks, 2 healers. Reader `tools/botobs/bosses/lady_deathwhisper.py`
(`--summary` runs `--barrier`, `--pickup`, `--adds` and `--shades`), tests in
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
Deformed 241.5: a swing kills cloth in one or two hits. Adds open on a random
player and go to healers on heal threat; between waves the tanks wait at their
door stands. Phase 2: every 12 s 3 shades (25H) each chase the player nearest
its spawn bar her victim, rooted 2 s, then 5.1-5.3 yd/s for 5 s; the first
swing lands at about 7 yd and blasts 20 yd round the victim for ~23k (25H; 25N
hits the victim only), on a raid Frostbolt Volley keeps low. A bot mid-cast
runs no triggers, so it can't dodge.

What kills 25H on `98994c87b`: the barrier breaks early (7-38 s) in 23 of 30
pulls, and the threat reset leaves her on the ranged (on her through phase 1,
decision 29) while both tanks hold 1-4 adds 31-65 yd off: she kills 0-10
non-tanks per open over 1-29 s. Then a phase 2 grind of fanatics, Vengeful
Blasts, Frostbolt Volley and her own melee and Frostbolts on the tanks. The 7
pulls with no early break lose a tank to fanatics at 0:30-1:29 and wipe at
57-72% mana by 2:29.

**Status on `98994c87b`.** 25N: A 10/10, B 9/10, C 10/10 clean (kills
1:45-5:23, 0-7 deaths): done rule met. 25H: A 0/10, B 0/10, C 0/10, all wipes,
28-33 deaths, 1:23-7:47 (median 3:29).

**Open failures, 25H, ranked** (30 pulls, `98994c87b`; non-tank deaths before
the first tank death, 93 pull-minutes):

1. Her melee 137, 128 of them in the 23 phase 2 opens (A 51 in 8, B 24 in 7,
   C 53 in 8): R4 pickup tank.
2. Fanatic melee 55 (51 in phase 2), Shadow Cleave 21; fanatic losses 110,
   1.2 a pull-minute.
3. Vengeful Blast 37, Frostbolt Volley 32, Death and Decay 12.
4. The first tank's death: her in phase 2 in 13 pulls (melee, an unkicked
   Frostbolt, Volley), adds in 16 (7 in phase 1, the no-break pulls).
5. Unexplained early break: see Open questions.

**Fixes in place.**

- R1 fanatic threat cap (`ldw.addcap`): partial, kept; misses DoTs, splash and
  spells in flight (49 of 110 25H takers capped in the 6 s before).
- R2 shade-cast hold and no Dominate Mind duty while chased: works; mid-cast
  victims 58 of 96 blasts to 1 of 59, Vengeful Blast deaths 131 to 74.
- R2 door stands (`ldw.door`), entrance owner (`ldw.entrance`), Misdirection
  duty (`ldw.md`): works; 6 of 233 25H phase 1 adds never held before the first
  tank death, wave first-hold median 3.3 s.
- R3 tank pick (`TankPick` `threat` tier): works; 25H fanatic losses 2.6 to
  1.2 a pull-minute, on a loose-add pick 216 of 297 to 34 of 110.
- R3/R4 phase 1 ranged on her (decision 29, `DpsPick` `onBarrier`): heroic
  only since R4; at 25H drain up, no-break pulls still die (R4 verdict).
- R4 pickup tank (`ldw.pickup`, `TankPick` `pickup`, redirects onto it):
  verdict due on the next window.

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
heroic only since normal lost by it on `98994c87b` (decision 29). Done call:
25N met on `e01f91cf8` (30 of 30), `fbd076c73` (A 9, B 10, C 10), `0f8518b8e`
(30 of 30) and `98994c87b` (A 10, B 9, C 10); no change may cost 25N.

**Open questions.**

- Unexplained barrier break (investigation, no user call): her mana goes from
  84-100% to 0 between two snapshots, 25N at 6-38 s in 26 of 30 pulls and 25H
  at 7-38 s in 23 of 30 on `98994c87b`. Her health holds 99.3-100% across all
  49, so it is no single hit (the excess over her mana would land on her
  health): her mana reaches 0 by a path the trace doesn't record (no aura on
  her, no max health of hers). A lead, not a cause: in 9 of 15 25H breaks on
  `0f8518b8e` a new Kor'kron Vanquisher (37035) on the rampart above was first
  seen in that snapshot.

## Round 4 (`98994c87b`)

**Read.** `w132-lady-deathwhisper-25n-job3.md`,
`w132-lady-deathwhisper-25h-job4.md`; `--barrier --pickup --adds` over all 60
traces and the 30 25H of `0f8518b8e`; scratch scripts for non-tank deaths
before the first tank death by blow, phase 1 deaths per build, each tank's
pick, adds and yards through the 25H opens (`631_93`, `631_96` row by row),
the first tank's killer, NPC casts before each break.

**Deaths.** 25N: 30 kills, 0-7 deaths, 30 in all (16 on `0f8518b8e`): her
melee 7 (ranged at the open, 0:14-0:46), fanatic melee 7, Shadow Cleave 5,
Consecration 3; 4 tanks died to fanatics in phase 1 (0:28-1:29). 25H: 30
wipes, 28-33 deaths; a pull: fanatic melee 8.4 (11.0), her melee 7.1 (2.8),
Shadow Cleave 3.8, Frostbolt Volley 2.5, Vengeful Blast 1.8 (2.5). Non-tank
deaths before the first tank death (93 pull-minutes, 114 on `0f8518b8e`): her
melee 137 (30), fanatic melee 55 (130), Vengeful Blast 37 (71), Frostbolt
Volley 32 (45), Shadow Cleave 21 (34).

**Picked.** Her melee at the phase 2 open. 23 of 30 25H pulls broke early
(15 on `0f8518b8e`); `--pickup` open spans 1.1-29.0 s, median 19.0, with 128
non-tank deaths (19 in 15 opens on `0f8518b8e`). 25N opens median 3.8 s, 6
deaths.

Root cause: `TankPick` (`DeathwhisperTargets.cpp:167` on the base) takes her
only once she is on the tank or no add is left to it, and at the break both
tanks hold adds (`ldw.target` `held` through the span). On heroic nobody can
taunt her, and the brake (`UpdateBrake`) holds damage dealers at 90% of a tank
that never comes, so she walks the threat ladder of the ranged. `631_93` 0:28:
Ichbam 36 yd off with 4 adds, Ichbaa 57 yd with 2; she kills 10 non-tanks in
28.6 s, Ichbam picks her at +24.3 once its adds are dead. Decision 29 feeds it:
ranged pick her 95-97% of phase 1, so every one is on her at the reset.

**Fix (bug: a tank is meant to take her).** `LdwUpdatePickup`
(`DeathwhisperTanks.cpp:114`, from the tick): in phase 2 while her victim is
no tank, latch the bot tank with the fewest adds on it, the nearer to her on a
tie (`ldw.pickup`), until she is on a tank or it drops out. `TankPick` takes
her for it right after her own tank (`pickup`), before any add;
`LdwRedirectTank` sends Misdirection and Tricks to it, not the main tank.
Fewest adds over nearest: it drags fewer fanatics into the raid, for up to 21
yd more walk in the 14 of 23 25H opens where it was the farther. On normal the
walk brings it inside the swap taunt's 30 yd. One code path, every
difficulty; a human tank taking her clears the latch. Reader `--pickup` (in
`--summary`, tested): each phase 2 span of 1 s or more with her on no tank,
the tank that ended it, the pickup with its yards and adds, deaths to her
melee. Shared code: none.

**Decision 29 at 25N.** Lost by it on `98994c87b`: early break unchanged (26
of 30 against 28), the 4 drained phase 1s 2:35-3:05 (2:45-2:51), but 4 phase
1 tank deaths to fanatics against 0 (1 on `fbd076c73`), phase 1 deaths 16
against 1, deaths 30 against 16, her melee 7 against 3, iccn2 not clean.
`DpsPick` (`DeathwhisperTargets.cpp:94`) gates `onBarrier` on `IsHeroic`; 10H
keeps it.

**Next window should show.** 25H `--pickup`: a pickup latched in each open,
open spans well under the 19 s median, deaths to her melee in the opens well
under 5.6 an open; her melee before the first tank death well under 137; the
pickup tank not dying to her plus its adds faster than the first tank death
now (13 pulls to her). 25N: ranged phase 1 picks back on the kill order
(`--barrier` `boss` 20-53% as on `0f8518b8e`, not 91-100%), no phase 1 tank
death, opens near 3.8 s, at least 8 clean per composition.

**Previous fix verdict (R3).**

- Tank pick: works, every composition. Fanatic losses before the first tank
  death 110 (297) over 93 pull-minutes (114), 1.2 a minute (2.6): A 2.3 to
  1.2, B 3.0 to 1.2, C 2.7 to 1.2; on a loose-add pick 34 (216), `threat` 66;
  taker capped in the 6 s before 49 (193). Non-tank deaths to lost adds 35
  (97), 0.38 a minute (0.85): A 18, B 10, C 7.
- Decision 29 at 25H: mixed. Ranged on her 95-97% of phase 1; drain with adds
  up 0.17-0.44%/s (0-0.12); no-break pulls 7 (15), but each lost a tank to
  fanatics at 0:30-1:29 (1:16-9:01) and wiped at 57-72% mana by 2:29; at the
  23 opens it put every ranged on her (her melee above).
- 25N: A 10, B 9, C 10 clean, kills 1:45-5:23, median 1:59 (1:56).
