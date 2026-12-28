# ICC test runs: DC scenarios and runner support for Icecrown Citadel

Goal: the raid polish loop (`docs/systems/raid-test-runs.md`) can run
Icecrown Citadel (map 631) pulls on the roster pools `iccn1`-`iccn30` (25
normal) and `icch1`-`icch30` (25 heroic), like Ulduar, ToC and OS. The ICC
strategies are rebuilt (`docs/plans/icc-rebuild/`) but have no trace yet; this
work's first window gives `r14-closeout.PLAN.md` its traces.

## Status

**Loop stopped after window 156** (2026-12-14, the user's call). The seven
bosses still polished have fight-model sheets in [facts/](facts/).

**Restarted for the Lich King, Putricide and Sindragosa** (2026-12-15):
reworked from the animated guide, decisions 225-251; research tables in
[tactics/](tactics/). Decision 230's navprobe (core `ed844ed0e`) and its sweep
are done; the guide lanes merged (Sindragosa `ed7a0dd07`, Lich King
`2dd1298cc`, Putricide `bbd0d9f74`), every new spot probed. Window 157 ran
them on `bb27ea40b`, window 158 on `fffd5c2d1` (below). Warlock bots stock 5
Infernal Stones since window 158's build (the user's yes, 2026-12-15). Polish
rounds merged: Lich King r20 `58f1b37ab`, Putricide r20 `f102d396d`,
Sindragosa r11 `fffd5c2d1`.

**Loop stopped again after window 158** (the user, 2026-12-15). **Restarted
for one window** (the user, 2026-12-18): window 158's three questions are
decisions 252-254, the restart interview for the other bosses 255-268. One
round of lanes for the seven bosses still polished (the Blood-Queen's dais
probe, decision 259, before her lane), window 159 on all eleven bosses, then
the loop stops again. Lanes merged: Putricide r21 `c8a8c7f80`, Valithria r20
`0018e94ca`, Blood-Queen r21 `7f22c1a49`, Sindragosa r12 `6fa75de6c`, Lich
King r21 `2fb497539` (its two ranged focus seats probed: floor and sight
clear), Council r21 `176cebe3a`, Deathwhisper r20 `7f46b4b07`.

**Loop stopped after window 159** (2026-12-18). **Resumed** the same day
(the user): window 159's five questions are decisions 269-274, the Gunship
joins (275). Two boss groups take turns: A the Lich King and Sindragosa
(the Gunship once its row pulls), B Putricide and Deathwhisper. Both groups'
lanes start on window 159's reports; the group that merges first takes the
first window. DC lane `rt/dc-icc-c` builds decision 274 and the stage C row
([g-dc-stage-c.PLAN.md](g-dc-stage-c.PLAN.md)).

Deathwhisper r20's push hold (wave lead and cap) hit its back-out: 4 25H
wipes at the 10 min Berserk, over its 2; r21 backs it out.

Merged: Sindragosa r13 `c794edde5` (stuck on Tail Smash, docs only), Lich
King r22 `251390026`, Putricide r22 `1238aa296`, Deathwhisper r21
`8a026e2a0`, DC stage C `446c72a` (decision 274 adds nothing to re-pulled
rows: their first pull already got the refresh; rocket packs survive a wipe,
the core removes them only on a win). Gunship drop (-437.078, 2390.1,
191.233), spell 70446's Rampart landing, navprobed: floor on the mesh within
3 yd. Window 161 on `8a026e2a0`: group B plus the Gunship's first pulls on
`iccn1`-`iccn3` and `icch1`-`icch3`.

Window 160's questions answered (2026-12-19): decisions 276-284. Merged
since, first pulled in window 163: Lich King r23 `ff22e67b6` and r24 (decisions
277-279) `28812e801`, Deathwhisper r22 (284) `7a90cbe3f`, Sindragosa r14
`485befdb2` (stands, hides and dodges kept on the balcony floor: 329 deaths
were falls), Putricide r23 (280, 281) `b6da68d7d`.

Paused 2026-12-19 ~01:30 for a PC shutdown; **resumed** the same morning
(the user). Window 163 ran both groups on one build. The Gunship's gap list
and tactic table are in its
[facts sheet](facts/icecrown-gunship-battle.md); the interview gave
decision 286.

Merged since window 163: Lich King r25 `82bcf0976` (stuck, docs only),
Gunship r1 (286) `81843dbe3`, Putricide r24 `9423e1ad5` (280 backed out by
its own condition: 25H Expunged Gas 353, over 300), Sindragosa r15
`2d065a8dd` (stage detour points x 4453.0, y 2454.57-2472.57 and
2496.57-2514.57 every 3 yd, navprobed: all on the mesh at 203.39),
Deathwhisper r23 `e3a549843`. **The Gunship is done** on `81843dbe3`: 25N,
25H, 10N and 10H all meet the done rule.

Window 163's questions are answered: decisions 287-295. Lanes on them:
Lich King r26, Sindragosa r16 (293's spot navprobed: on the mesh at z
203.38, and 1.5 yd round it), Gunship r2 (295; it pulls again after). 294
waits for Putricide r26 (r25 began before it).

Merged since: Putricide r25 `28862ec37`, Lich King r26 (287-289)
`241489236`, Sindragosa r16 (292, 293) `a4720a670`, Gunship r2 (295)
`5f62397ad` (a personal-only add list in the shared burst gate, Gunship
entries only). Decisions 296 (Putricide r27) and 297 (Gunship r3) answer
the questions r25 and r2 raised.

Merged since: Putricide r26 (294) `6fc91c3e1`, Lich King r27 `add6f2e78`,
Sindragosa r17 `661eb2877`, Gunship r3 (297) `9e2893e33`. The user's
answers: decisions 298-302; Sindragosa r18 builds 298-300 on window 176's
pulls (25H direct heals landed about 30 times in 546 Asphyxiations on
`a4720a670`).

Merged since: Putricide r27 (296) `c65fdb234`, Lich King r28 `3f864d085`.
The user's answers: decisions 303-305. Putricide r29 builds 303 (r28 began
before it), Lich King r29 builds 304. 305 built outside the lanes
(`72125c6a8`, `PlayerbotAI::UpdateAI`). Then merged: Putricide r28
`a4e318304` (phase three spots forecast puddle growth). The user's answers:
decisions 306 (Putricide r29 builds it with 303) and 307 (the Shambling
investigation runs beside Lich King r29, which builds 304).

Merged since: Sindragosa r18 (298-300) `2d1369fdf`, Lich King r29 (304)
`1c76e5836`. The Shambling findings, lane fixes and five questions are in
[facts/the-lich-king-shambling.md](facts/the-lich-king-shambling.md); the
questions are with the user, with Sindragosa r18's (a raid healer inside an
asphyxiating prisoner's block) and Lich King r29's two.

The user's answers: decisions 308-313. Lich King r30 builds 308-310 and
312 with the findings' lane fixes on window 181's pulls; Sindragosa r20
builds 313 (r19 began before it). Lich King r29's two questions are
decisions 314 and 315, also for Lich King r30.

Merged since: Putricide r29 (303, 306; r28's spot forecast backed out by its
own condition) `4f06b0e10`. 305 holds on `6a0189be0`: no Ritual of Souls
channel ran past a pull's first second in 60 pulls. The user's answer:
decision 316, for Putricide r30 on window 182's pulls. Lich King r30 builds
the Shambling work on window 181's.

Merged since: Putricide r30 (316) `fecf2eaa0`, Lich King r30 (308-310,
312, 314, 315 and the Shambling lane fixes) `69c58383e`. Its healers'
square, polar (174°, 32.5) = (471.31, -2121.26), navprobed 5 by 5 at
1.25 yd, and its derived focus seat (487.06, -2130.57): all on the floor at
840.857 (controls past the edge read no floor or the 842.29 lip).

Merged since: Sindragosa r20 (313; its block spot goes through the hide
spots' floor check) `abed8d895`, Putricide r31 `9afb6ab40`. The user's
answers: decisions 317-321. Putricide r32 builds 317, 318 and 320, Lich
King r32 builds 319 and 321 (r31 began before them).

Merged since: Lich King r31 `56e84e0b1` (the engage-swing fix; its
healers' square moved to polar (181.5°, 34.9) = (468.74, -2125.57),
navprobed 5 by 5 at 1.25 yd: all on the floor at 840.857). A video study of
a real kill (the user's ask) writes
[facts/the-lich-king-video.md](facts/the-lich-king-video.md).

Merged since: Putricide r32 (317, 318, 320; the step-out spots come from
the shared hazard sweep) `55efd424b`, Sindragosa r21 `a3685abc6` (last
beacons alternate A/B; its question, the last-phase free tank's reset, is
with the user). The user's answers to the video study: decisions 322-324,
for Lich King r33 (r32 began before them).

Merged since: Lich King r32 (319, 321) `00b1d1cb9`. Its add-tank face spot
toward the 137° ice shard moves with the adds; the area it uses, x
475.5-479.5, y -2103.5 to -2099.5 at 1 yd, and the points (478.13,
-2102.27) and (476.78, -2100.59), navprobed: all on the floor at 840.857.

**Window 190, build `a3685abc6`** (2026-12-19): Sindragosa r21, 60 of 60
valid, no crash, no kill. 25N closest 8.8% (12%), medians 19-22%
(18-22%); 25H closest 16% (15%), medians 24-27% (21-25%), Asphyxiation 2.0
a pull (1.6). Sindragosa r22 starts on it; r21's question is with the
user.

**No new windows after window 191** (the user, 2026-12-19), until the
user resumed the loop the same evening after the video studies: Lich King
r33, Sindragosa r23 and Putricide r34 lanes, and windows again.

**Stopped after window 196** (the user, 2026-12-20: "Do not start new
windows or lanes when the current finishes", then "Let 196 run"). Start no
lane or window until the user restarts the loop. Next rounds then: Lich
King r34 polishes the plague handling so it kills the Shamblings at every
difficulty (decision 332, not 323's 25N back-out) and takes on 25H's
Remorseless Winter deaths; Sindragosa r24 keeps the free tank's
waits on the 203.4 floor and finds why the wipe point held once the swaps
ran; Putricide r35 on window 195.

**Window 197: the upstream merge check** (the user, 2026-12-20, after
merging upstream test-staging into Custom `2b308c666`, core `50b0f2639`, DC
`39445a2`): every automated Ulduar, ToC and OS boss at its default
difficulty and all twelve ICC bosses at 25N and 25H, 47 jobs, head
`9aed8c1b4` (the last built-source commit), `RT_MAX_RAIDS=90`. Eye of
Eternity got its DC scenario afterwards (DC `b157c02`, runner `39ee79826`).
To test 120 raids in this check, the user had 197 stopped at 13:16 once its
running pulls finished: window 198 reruns 197's jobs (pools with a pull
since the head count as done) plus 30-pool Malygos at `window.sh`'s default
of 120 raids, which later windows keep (the user, 2026-12-20). The stop
ended 33 jobs at once and their parallel reports ran the PC out of RAM;
reports now run two at a time (`3f854040a`).

**Windows 197-198, head `9aed8c1b4`** (2026-12-20): 48 of 48 jobs, 30
valid pulls each, no crash; 120 raids ran at once (gap p95 352 ms, p99 476,
max 2 s; host ~5 GB free). Clear drops against the last pre-merge build:
Putricide 25N 13 kills (20), median 29.5 deaths (2.5), Expunged Gas 6.4 a
pull now on top; Deathwhisper 25H 23 kills (30), clean 8/4/5 (10/9/8), her
melee and Frostbolt Volley 2.8 a pull each. Now one or two short of the done
rule: Blood Prince Council 25H 8/7/7 (25 kills, 29), Valithria 25H 9/7/9,
Mimiron 7/9/6. Everything else held (the done bosses still pass), Thorim (22
kills, 7 of 10) and Flame Leviathan (30, 9 of 10) improved; Lich King and
Sindragosa 0 kills, Putricide 25H 1, as before. Malygos' first run: 24
kills, clean 8/9/7 (baseline in `docs/raids/eye-of-eternity.md`). Not yet
told apart: the merge (it rewrote `MovementActions.cpp` and core spell
code) or the load (90-120 raids at once, at most 60 before). Window 199
(the user, 2026-12-20) reruns those five at most 60 at once, one more pull
a pool (`pulls` 2) on the same running build with `--skip-rebuild`, since
another session's uncommitted DC and RaidPov edits sit in the trees; start
nothing after it.

**Window 199, the same build at 60 raids** (2026-12-20): 150 of 150 valid,
gap p95 322 ms, p99 341, max 0.9 s. Four drops were the load: Putricide 25N
20 kills, clean 7/6/7, Expunged Gas 1.4 a pull; Deathwhisper 25H 27 kills,
clean 9/8/6, Frostbolt Volley 1.2; Council 25H 28, clean 10/9/8; Valithria
25H 29, clean 10/10/8. Mimiron's clean count fell (8/6/6 at 60, 7/9/6 at
120) but its own done rule (8 of 10 hard-mode kills a design, deaths aside)
holds over the build's 60: A 18, B 17, C 17 of 20, all hard mode (done
build `121c4cc83`: 27 of 30). Deaths a pull by phase (`mimiron.py
--phases`): P4 3.6-3.9 (3.7 on `121c4cc83`), P2 1.5 at 120 and 2.5 at 60
with one P2 wipe (1.1), the doc's open phase 2 storm; the merge left its
own code alone. The user kept 120 (decision 333) and had Mimiron looked
into; whether to polish its phase 2 storm is with the user.

**Sindragosa rework** (the user, 2026-12-20): her new layout, decisions
334-340 (her side to the balcony with the raid on it, tomb pairs, warlock
circles, a balcony start). DC gets the tank-only start point; Sindragosa
r24 builds the rest, then one window with Sindragosa alone at 25N and 25H,
and nothing starts after it. Mimiron's phase 2 storm: no answer, nothing
started. Done 2026-12-21: r24 merged (`f68d176a4`), window 200 on
`1d5de4ee3` at 60 raids, no kill. Median health left 25N 18/21/20% (A/B/C;
r23 on window 194 at 60 raids: 20/22/20), 25H 23/24/23% (26/28/27); 25H
early Asphyxiation 26 deaths (52). Guide: 334 hold fails 57 of 60 (one
25H pull: she sat 5 yd east of L facing east from the pull, 6 yd after a
Cold), 338 circle passes 49 of 60, Asphyxiation over 3 ticks in all 60. A
25H overhead recording sits in `D:\OBSRecordings\raid-pov\`
(`sindragosa-25h-20261221-0107-overhead`).

**Putricide feedback** (the user, 2026-12-21): decisions 341-345 (hit him
down to 83%, tanked at the eaten puddle's edge, speed boosts only with the
cloud close, Rejuvenation on the abomination, warlock circles); they build
as Putricide r35 only once the user says so (346).

**Window 201, head `0da797d16`** (2026-12-21, the user: "go with LK and
Putricide"): Lich King r34 (`f351e6398`, 347-351) and Putricide r35
(`0da797d16`, 341-345), 120 of 120 valid, at most 60 DC runs at once (gap
p95 320 ms, max 734). New points navprobed first: the Lich King's opening,
L1 and every 15° step of the drag on the placed platform (837 points on
840.857, 66 rays clear); Putricide's circle point and 1 yd round it on the
mesh. Lich King, no kill: 25H median health left A/B/C 69/72/70% (r33 on
`6bfeb8f2b`: 69/70/69), Remorseless Winter deaths 23 (167), but Shambling
melee 6.5 a pull (4.9) and Shockwave 5.2 (3.9); 25N medians 69/56/68%
(49/68/68), winter deaths 16 (44). Guide: 347 reach and 349 channels pass
60 of 60; 348 front 25N 30 of 30, 25H 9 of 30; 350a facing fails 47 of 60;
350b back fails 28 of 30 25H; 351 winter 25N 18 of 30, 25H 1 of the 20
that reached it; 308 plague fails 26 of 30 25H (Shamblings left with no
damage on them). Putricide: 25N 22 kills, 20 clean (r34: 20 and 20); 25H 2
kills (1), Expunged Gas 7.7 deaths a pull (12.5), Ooze Eruption 7.3 (4.2).
Guide: 342 meal's edge fails 60 of 60 (him 0-6 yd off it in 5-37% of
eats), 344 Rejuvenation fails 41 of 60 (32-84% of the time), 345 circle
passes 46 of 60, 343 boosts pass 33 of 34; 341 fails 22 of 25 but he spends
only 1.4-5.5 s at 83-84% with no add up. Lane questions with the user:
Lich King Q1 (keep the squares turning, not one jump) and Q2 (accept a
17-19.6 yd melee pile with 350a); Putricide Q1 (back 330 out if transition
deaths pass 200), Q2 (the 35% push lead from his own loss too), Q3 (the
group following a far meal). Then the user's EoE and OS feedback (353,
354). The loop stays stopped. The user's 25H overhead recordings on this
build sit in `D:\OBSRecordings\raid-pov\`:
`the-lich-king-25h-20261221-1230-overhead` (wipe at 69% in the first
winter) and `professor-putricide-25h-20261221-1241-overhead` (wipe at 69%,
21 dead to one Expunged Gas at video 5:14).

**Sindragosa r25, Sartharion r1, Malygos r1** (the user, 2026-12-21: "Yes,
proceed with Sindragosa, Sartharion and Malygos"): polish lanes building
decisions 355-357, 353 and 354, launched from Custom `ef207241e` (worktrees
`build-toc-wt/rt-polish-<slug>`; OS and EoE run on the ICC polish brief with
their raid in the prompt and start their polish logs). After all three
merge: one window with Sindragosa 25N and 25H, Sartharion `os` and Malygos
`eoe`, then stop. The Lich King and Putricide questions from window 201
stay open.

**Window 202, head `d8e1b007f`** (2026-12-21): Sartharion r1 `8feebd0f2`,
Malygos r1 `3a5668c88`, Sindragosa r25 `d8e1b007f`; 120 of 120 valid, 120
raids at once (gap p95 330 ms, p99 405, max 1 s; window 200 ran 60).
New spots navprobed first: Sartharion's nine pile and corridor points
(map 615), Sindragosa's free-out turns (4438.28, 2465.48) and (4442.57,
2471.07); Malygos' flank spots sit at r 26.8 on the 266.10 tier (doc
radii, map 616 has no mesh).
- Sartharion: clean 10/10/9 (os21 wiped to Flame Breath at 0:18, the
  open opener), median 4:40 (4:53). After the last drake the off-tanks
  stand a median 8 yd from the pile and 23 from him, within 8 yd 55% of
  the time (10-14% before), blazes on an off-tank 78% (59%); Misdirection
  94 onto the off-tank, 57 onto the second, 0 onto the main tank (66), its
  shots 231 on blazes, 85 on him; he never went to an off-tank after the
  drakes.
- Malygos: clean 10/7/10 (24 before), 2 wipes (6), Arcane Breath blast
  deaths 39 in 2 pulls (84 in 7). Guide: off-tank on the flank 28/30,
  Tricks onto the main tank 22/22, pool shift 24/27, aggro holders to the
  flank 6/6, DPS threat cap fails 19/30 (mostly in the first 10 s). Both
  wipes: the first breath on the main tank (0:13, 0:27) blew up on 21 of
  the raid still standing by it; open for the next round.
- Sindragosa, no kill: median health left 25N 16/19/17% (closest 7.5%;
  r24 18/21/20), 25H 19/22/22% (23/24/23). 25H Asphyxiation deaths 5 (26),
  25N 4 (8); ground AoE casts on tombs 1215 (25H) and 2069 (25N), none
  before; `355 rim` 30/30; breaths on both tanks 0 (25H) and 1 (25N);
  swaps right after a breath 50 of 93 (25H), 94 of 134 (25N). Worse: 25H
  Frost Bomb deaths 35 in 13 pulls (7), with 55 air tombs broken before
  the 4th blast (`299 air wear`); 25H Blistering Cold 33 (14); 25N Backlash
  46 (64). Open for the next round: tombs broken early, the swap timing.
The loop stops again.

**Sindragosa r26** (the user, 2026-12-21): builds decisions 358-359 (no
healing from inside an ice block; the tomb damage model), launched from
Custom after the window 202 report. Malygos' carrier-spot question and the
next Sartharion and Malygos rounds wait for the user.

**Window 203, head `4c6e27d26`** (2026-12-21): Sindragosa r26 alone, 60 of
60 valid, at most 60 raids at once (gap p95 318 ms, max 601). No kill:
median health left 25N 17/19/19% (closest 5.4%; r25 16/19/17), 25H
20/21/20% (19/22/22); every pull dies in her last phase (first deaths 25H
~5:00, 25N ~6:15). Tombs (r25 in brackets): air tombs broken before the 4th
blast 25H 0 (62), 25N 1 (31); 25H Frost Bomb deaths 1 (35 in 13 pulls); but
held higher and broken slower: median at the 4th blast 25H 14% (9), 25N 16%
(13), above 20% 57 and 136 of 363 and 448 (71, 132); break after the hold
per-pull median 25H 2.4 s (1.45), 25N 3.2 s (2.1), within 4 s 90% and 72%
(95, 80); Asphyxiation ticks in air tombs 36 and 57 a pull (21, 40), deaths
7 and 3 (5, 4). Guide: `359 hold` passes 12/30 25H, 1/30 25N; `356 break`
15/30, 2/30; `asphyxiation` 3/30, 1/30. For r27 (lane retune): the hold
margin and break pace, aiming at 11-13% at the blast and a 2 s break.
Decisions 360-370 and the r36/r27 question wait for the user; nothing
starts until then.

**Putricide r36, Sindragosa r27, Sartharion r2** (the user, 2026-12-21,
answering the nine questions): Putricide builds 360-362, 364, 365 (363
rejected); Sindragosa builds 366-368 with 366's ranged amendment, plus the
tomb hold and break retune window 203 asks for; Sartharion builds 369 (a, b,
d) and 370 (a). Launched from Custom. After all three merge: one window with
Putricide 25N+25H, Sindragosa 25N+25H and Sartharion `os`, then stop.

**Lich King r35** (the user, 2026-12-21, "1. A) 2. Yes 3. A) 4. Yes"):
builds 371 (a, c) and 372 (a), launched from Custom while the three above
run; it joins their window with the Lich King at 25N and 25H, which then
waits for all four merges.

Merged for that window: Sartharion r2 `81597a675`, Sindragosa r27
`fa23ac1c0`, Putricide r36 `1e3682d39`, Lich King r35 `910f38ce5` (every
square, AT and opening place at each 15° of the turn, and the circles 43 and
45 yd from C, on the platform's floor in navprobe).

**Window 204, head `910f38ce5`, then `533cbd94e`** (2026-12-21): the seven
jobs, 210 of 210 valid. Sindragosa's tomb model (r26) crashed the server
mid-window: another unit's cast target pointer dangled after its tomb
despawned (fixed `533cbd94e`, trap in `docs/engine/pitfalls.md`). Sartharion
and Putricide had finished; Sindragosa and the Lich King were rerun on the
fix (`w204b`, no restart, at most 60 raids at once, gap p95 321 ms).
- Sartharion `os`: 30 of 30 clean, meets the done rule. Off-tanks within 8 yd
  of the pile a median 96% (55), him 20 yd off; melee in a drake's reach 78%
  (71, aim 80); 3+ melee on a Lava Blaze 37% of its time (31, aim 50); the
  369 stack at 0:05-0:20 once in 30 pulls (11).
- Putricide (window 201 in brackets): 25H 8 clean (2), 25N 26 kills, 25 clean
  (22, 20), B 7 of 10 short. 80% transition's first 50 s 186 deaths in 30
  pulls (259 in 29), a median 0.5 a pull; Ooze Eruption 25H 101 (220). Moving
  29%/18% (38/30), 138/90 yd a minute (172/135); in reach of oozes 85%/83%
  (62/57). 25H wipes now follow a caught cloud: 14 deadly catches after 35%,
  6 in the 80% transition, 2 between; Expunged Gas 301.
  Not working: first damage still 5.6 s (aim 4.5). The opening places wait for
  the paladins' blessings (`pp.openheld` 3), so in 29 of 60 pulls the raid
  still stood at the entrance; in place or not, damage starts at 5-6 s, since
  no tank casts at him before a median 3 s and the opener hold (2 s on a
  tank, 5 s cap) ran late in 51 of 60. In 33 pulls a rogue's own Tricks went
  to a damage dealer, which also frees it from the hold (`RedirectRunning`
  takes any target); on Sindragosa the same Tricks does no harm, her tank
  holds her. First target not a tank in 4 and 6 pulls: `OPENING_MARGIN` 3 to
  5 due. The third warlock has no circle at the pull in 47 pulls (14 failed
  before): Affliction in the pull looked at, cause open, the pet hold
  suspected. 342 passes 0 of 60.
- Sindragosa, no kill: median health left 25H 20/23/19% (20/21/20), closest
  11%; 25N 19/20/16% (17/19/19), closest 9.8%. `367 leap` 24 and 27 of 30,
  `368 places` 30/30, no early tomb break, tombs at the 4th blast 13%/15%
  (14/16), break 2.3/3.0 s (2.4/3.2, aim 2), air Asphyxiation ticks 35/56
  (36/57). Melee step holds: 797 of 815 and 872 of 886 at 26-28 yd, so
  `COLD_STEP` stays. Blistering Cold deaths 36/55 (16/15), two r27 bugs:
  Disengage throws the hunter away from its place in 50 of 474 leaps (42 of
  them hit, none after a right one); `OwnColdSpot` takes `FloorOrEdge`'s
  edge spot 10-24 yd from her once S is under 27 yd off, with no check that
  it clears the blast (last phase, groups hit in 8 casts). 25H `backlash`
  fails 15 pulls (14 is the line), its hits 95 (140): `BACKLASH_KEEP` kept.
- Lich King, no kill: median lowest 25H 69/70/69%, best 62% (67); 25N
  69/68/67%, best 38%. 25H deaths before the first winter 219 (392), wipes in
  phase one 2 (10); 25N reached the second winter in 9 pulls (5). `371
  squares` 60 of 60, `371 his` 55 of 60, winter past 45 yd a median 100%
  (84/92), plague lost 20%/2% (42/11), 25H ghoul melee 25 (53). Turning
  deaths to Shamblings 151 (167): the health pace stays.
  Not working: `372 ghouls` 57%/56% on the free tank, reached in 11.6/11.8 s
  (aim 75%, 8 s). 25H Shockwave 210 (156), Shambling melee plus Shockwave
  374 (351): a member stands in a held Shambling's cone 26% of the time (9),
  25N 5% (4.5), `add tank` fails 26 pulls, so AT's back-out fires. 25H traps
  81 hits (4) in 7 pulls, each one blast on 7-14 members, a melee or its pet
  nearest it, 6 of 7 at 85-92 s with him on his far squares: melee cross a
  trap after him. First 10 s of the first winter: Shockwave 57 at 25N (43),
  38 at 25H (26).

Restarted for Putricide and Sartharion only (the user, 2026-12-22: "proceed
with Putricide", then "Let's try all 3" on decision 381): Putricide r37 and
Sartharion r3, then one window with Putricide at 25N and 25H and Sartharion
`os`, then stop. Lich King r36 waits for the user's own detailed feedback,
r35's question on a leftover Shambling with it. Sindragosa r28 (decisions
382-385, the user's feedback of 2026-12-22) has its go and launches only after
that window ("Sindragosa will start after the window with Putricide and
Sartarion"); she is not in it. After r28 merges, one window for her at 25N
and 25H, then stop (the user on 384: "let's test the one tomb spot"). Merged:
Sartharion r3 `d0c8db2a5`, Putricide r37 `18506d3c4`. Sindragosa r28 merged
2026-12-22 as `b126547b0` (382-385 whole; new places navprobed); window 206
runs her alone at 25H and 25N on it, then stop. Its aims, window 204 25H/25N:
wrong-way leaps 0 (24/25), ranged off S under 10% (33/33), walks after a Cold
0 (85/74%), last-phase hide walk under 15 yd (19-21), time moving there under
30% (33-36), last-phase Cold hits 0 (22/50), nobody but the prisoner frozen,
no rise in non-tank Buffet peaks (5/5). Lich King r36 (386) and Sartharion r4
(387) launched 2026-12-22 on the user's go; after both merge, one window with
the Lich King at 25N and 25H and Sartharion `os`, then stop. Sartharion r4
merged as `3cf1c3542`, Lich King r36 as `f77e72c6e` (386 whole; its new places
navprobed, 130 of 130 points on the floor, each off-tank stand in sight of its
middle stop; the first winter's clusters are mirrored to sit beside the walk's
end). Window 207 runs both on `f77e72c6e`, then stop. The Lich King's aims,
window 204 25H/25N: first two Shamblings dead by the winter in more than 19 and
23 of 30 / 7 and 0, the plague on them over 31 and 41% / 41 and 36% of their
lives, first tick under 31 and 22 s / 27 and 21, Shockwave deaths under 210 /
141, a member in a held one's front 5% (26), trap hits 0 (81), ghouls on their
holder 75% (56/57), the winter no later than 2:35 / 2:01. Its question is only
asked on a miss (second 25H Shambling dead in under 23 of 30 and the first two
in under 42 of 60): give every second ghoul wave back to the off-tank, since a
ghoul's death also adds a plague stack. Window 207 is done; the lane's
question is not asked (46 of 60). The same day the user agreed to Sindragosa
r29 (388) and Sartharion r5 (389, 391). Both merged the same day (`e6b08333b`,
`126acb949`), with a DC fix (`b64dc12`: a pull starts without a Misdirection or
Tricks left from the last one, for every boss). Window 208 runs the two (25H,
25N, `os`) on `e6b08333b`, then report and stop; aims and back-outs are in both
logs' newest rounds. The user agreed to 390, 392 and 393 the same day ("Yes do
that, then let me know whether the kill time got faster"): Lich King r37, Twin
Val'kyr r5 and Sindragosa r30 are built while window 208 runs. Then one window
(209) with the Lich King and Sindragosa at 25H and 25N and Twin Val'kyr
(`toc`) at 25H and 25N, a report with the kill times before and after, and
stop. Twin Val'kyr's before figure: 25H median 4:10 over 33 kills on
2026-12-20 (`9aed8c1b4`), 3:43 to 4:09 on the December builds before it
(`tv_kills.py`, engage to kill); 25N was never pulled. Window 208 is done.
Lich King r37 (`88258af4d`) and Twin Val'kyr r5 (`51896ce62`) merged, window 209
ran on `51896ce62` and is done. The same evening the user agreed to 394-398 (Trial of the
Crusader speed kills): the lanes were launched while window 209 ran; next
window 210 (Jaraxxus, Faction Champions and the Beasts at 25H) and
window 211 (Anub'arak alone at 25H), a report for each, and stop. Merged: the
Beasts r6 and Jaraxxus r1 (`542bcf078`), Faction Champions r17 (`9840f4b4f`);
window 210 ran on the latter and is done. Anub'arak r43 (`59a710cf1`) merged,
window 211 ran on it and is done: the loop is stopped again. Resumed 2026-12-23
for two rounds (400); round A's lanes launched the same day. Window 212 ran round
A on `9c5770c57` and is done. Round B merged: Freya r23 `370809452`, General Vezax
r18 `8064c29b3`, Algalon r49 `73429bd0b`, Thorim r70 `c117d1567`, Mimiron r44
`cae7cdec2`, the Lich King r38 `d7cf9fb65`. Window 213 ran on the last one and is
done. **One more round ordered** (2026-12-23, the user: "Ok let's build it", then
"Yes" to all agreed bosses and one test window after the merges): 404-407, as
Sindragosa r32, Assembly of Iron r11, Thorim r71, the Lich King r39, and one
lane for the three small fixes, Flame Leviathan r9, Auriaya r4 and Razorscale
r3. Then window 214 on all of them plus Mimiron r45 and Algalon r50, one report,
and stop. On that build two overhead recordings ("I want to get recordings for Iron
Assembly and Sindragosa on a new build"): Assembly of Iron in hard mode and
Sindragosa at 25H, each with the angle of its last one. All five lanes are
merged: the small fixes `9b0db364f`, Thorim `01a0825d3`, Assembly `1383507a9`,
Sindragosa `312c9ce0a`, the Lich King `4b2e8b66b`, whose tree window 214 runs
on. Two changes from outside the loop ride along, so read a shift in kill times
against them too: raid cooldowns wait until the tank holds the boss
(`262fc32ad`), and healthstones no longer stop a walk (`3cb310398`).

**One more round ordered** (2026-12-24): 409, as Thorim r72 (one lane, with Auriaya
r5, Algalon r51 and Assembly of Iron r12), Sindragosa r33 and the Lich King r40.
Then window 215 on those six bosses, Sindragosa and the Lich King at 25H and 25N,
the 25H recordings of those two (408), one report, and stop.
All three lanes are merged: the Lich King `85a34802b`, Thorim's lane `effcd9f40`,
Sindragosa `0a1cfda74` (new places navprobed). Window 215 runs on the last one, which
also carries a fix for Yogg-Saron's poison rule (`40719a8c2`, not pulled). World updates
up to 2026-12-24 went into the database before it. The Malygos speed kill
([plan](../malygos-speed-kill/malygos-speed-kill.PLAN.md)) is built beside it and gets
its own window.

Window 215 (2026-12-24, `0a1cfda74`) ran and is done, both recordings are made; the loop
stops here. Two builds went on: the Lich King r41 (410, then 412, `ae5c77305`) and the
speed kill (`d0bdaba21`), both in window 216 (25H, 25N, a recording; Malygos 25N and 10N
with the setting on, through `compose.build.yml` in the core's
`.agents/plans/worldserver-build/`). The Lich King r42 (413) is merged as
`9bf26f496`; window 217 ran on it (25H, 25N, a recording, and Malygos 25N with the speed
kill off) and is done. **One more round ordered** (2026-12-24): 414 and 415, as Malygos r3,
Putricide r38, one lane that moves the prediction into shared code with Thorim r73 on it
([g-predict.PLAN.md](g-predict.PLAN.md)), then the Lich King r43 (with 416), Sindragosa
r34 and one lane for Algalon r52, Yogg-Saron r1 and Anub'arak r44 on top of it. **Joined
the same evening** by Blood-Queen r22 (417), Rotface r15 (418) and Yogg-Saron r2 (419),
then by Sindragosa r35 (420) and three lanes of predictive healing (421): Putricide r39 with
Festergut r15, XT-002 r15 with Assembly of Iron r13, Sartharion r6 with Malygos r4.
**Window 218 was pulled forward** (the user, 2026-12-24 evening) onto what was merged at
`24171ceaa`: the Lich King r43, Sindragosa r34, Putricide r38 at 25H and 25N, Thorim r73.
Most of it is spoiled, below. **State at the PC's shutdown (2026-12-25, 01:00):**
- Merged since, not pulled: Blood-Queen r22 `c86acdb70`, the predictions for Algalon r52,
  Yogg-Saron r1 and Anub'arak r44 `388245af3`, Sindragosa r35 `e31714109`, Rotface r15
  `a3b2d8f1c` (all new places navprobed), Malygos r3 (its speed kill needs row 30021 of
  `2026_12_24_99_ai_playerbot_eoe_texts.sql` re-imported first).
- Yogg-Saron r2 (419) `2160d24e3`, its new places navprobed; the early turn from a gaze, its
  limits and the protected shout match what the research session asked for. With r1 in the
  same build, read both rounds' tables in his log.
- Run the full `pb-check` over everything since `24171ceaa` before the next build: the
  lanes were each green on their own, their merges were not checked together.
- Merged 2026-12-25: Sindragosa r36 `4b4da1b6c` and the Lich King r44 `b3823b9de` (423);
  Sartharion r6 with Malygos r4 `41aed3173` and XT-002 r15 with the Assembly of Iron r13
  `19aa1884a` (421). Malygos and XT-002 run without the prediction: a replay saved nobody on
  the first, XT-002's own bomb rule does the job on the second. Putricide r39 `08dd52122`, all
  seven changes of the video study (422), its new places navprobed; aims and back-outs in
  its log.
- Merged 2026-12-25: the fixes to the shared prediction (424) `b8de7eba4`, with Thorim r74 and
  the Lich King r45. In the replay a second healer on the same hit fell from 9-12% of the heals
  ahead to 4-5%, wrongly followed casts to none. The switch is `51aca15d6`, alone in its commit.
  With it off the forecast counts no healer's answer, so the Lich King's tanks press their
  saves more often: read saves beside tank deaths in the comparison.
- Merged 2026-12-25, pulled first in window 220: 421's last two, Festergut r15 (prediction left out, nobody
  dies) and Putricide's phase three r40, with items 9 to 11 of [g-predict.PLAN.md](g-predict.PLAN.md) part 4
  `ec63cfd84`; Blood Prince Council r22 (427; changes 1, 2, 3's first half, 4 and 6) `7a4835dc6`, its nodes
  43-47 navprobed: 5 and the looser threat brake are round 23. The comparison's setting
  `Playerbots.RaidPredictiveHealingAlternate` `a2aea4f09` goes out with `51aca15d6` before the upstream PR.
- Merged 2026-12-25, pulled first in window 222: Sindragosa r37 `9e5afc2f4` (healers in ice blocks kept
  attacking and lost the aura that shields them; tank swap waits for a hurt free tank; hides 21 yd off
  the far shadow), its hides navprobed.
- Merged 2026-12-25, for window 223: Halion r1 `50e0707f4` (his mouth off the raid, one lead home, heals
  at the entry), its places navprobed on map 724.
- Merged 2026-12-25, for window 223: Valithria r21 `37b29464c` (429; tanks at the pillars, free tank by his
  stand, pet heals that finish), its places navprobed.
- Lanes running: Sindragosa r38 (`rt/polish-sindragosa-r38` in `rt-polish-sindragosa`, 432 a and b), Lady
  Deathwhisper's first half of 431 (`rt-polish-vezax`).
- **Windows of 250-300 raids, back to back, with two lanes beside them** (426), job files in the
  scratchpad's `window219/` to `window222/`:
  - **219**, 2026-12-25 09:52-10:46 on `0cbe79887`. Freezes at 07:56 and 08:11-08:14 UTC voided pulls,
    Yogg-Saron's with Freya all of them; the runner repeated the rest. **Done:** Anub'arak r44 25H (25 of
    30 kills, A 9, B 8, C 8; kills only), Putricide r39 25N (30 of 30 clean, 7:06), Sindragosa r36 25N
    (30 of 30 clean, 7:27). Algalon r52 26 (A 9, B 7, C 10), one kill short in B. Sindragosa r36 25H
    15 kills, 10 clean (10 before), wipes mostly at 3-10%, Frost Aura 346 deaths. Putricide r39 25H 9
    of 10 valid pulls (9 of 23). The Lich King r45 25N 10 valid, 0 kills, best 30%. Ruby Sanctum
    25N: Halion 0 of 3 (26, 34, 49%; Cleave 100 deaths), the other three bosses 3 of 3 each, trash
    12 of 12.
  - **220**, 10:54-11:50 on `7a4835dc6`, and **221**, 12:14-13:12 on the same binary. Freezes voided more
    than half of both: the hourly memory cleanup (430), then the PC's processor taken by other
    sessions' video study (12:40, up to 12 s; it runs below normal priority since). Per boss, both
    windows together:
    - **Done:** Putricide r40 25H (25 of 30, all clean, A 9, B 8, C 8, wipes from Expunged Gas) and 25N
      (29 of 30 clean), Rotface r15 25N (30 of 30 clean, 3:59), Blood-Queen r22 25N (24 of 25 clean, 8 in
      each composition, 5:14 against her berserk at 5:30: a freeze costs the kill). Putricide's slower
      kills (25N 7:31, 7:06 before) come from load: 40% more pulls at once.
    - One short: Yogg-Saron with Freya 24 (A 7, B 8, C 9), 279 deaths to Immortal Guardians; the Council
      r22 25H 27 of 28 kills, 24 clean (A 9, B 8, C 7), median 3:25 (4:10), Flames 31 deaths; its 25N 21
      of 23 clean, all kills. XT-002 r15 at 226: 23 of 23 clean, all 52 pulls kills; at 213 9 of 10
      clean, all kills, but 13 of the 40 with a freeze wiped, to Tympanic Tantrum and Searing Light.
    - Yogg-Saron with no Keeper: 0 of 30 valid, but one of 60 pulls killed him (12:19, 6 deaths) and
      most wipes ended under 10%, by Immortal Guardians.
    - **Predictive healing on against off** (424), frozen pulls included on both sides. The Lich King
      25H, 45 and 45: his tank dead in phase one in 18 and 25 pulls, the free tank in 17 and 28,
      Infest deaths there 137 and 95, the first winter reached in 30 and 29, no kill, best 56%. Thorim,
      44 and 46: hard kills 17 and 21, a tank dead in one burst in 13 and 14, a cast heal under way at
      47 and 33% of the big hits; the bursts (70k in 2.5 s) outrun it. So it keeps the Lich King's
      tanks up at the raid's cost, and does nothing for Thorim.
    - **Malygos' speed kill r3**, 47 pulls: 45 kills, both wipes after losing a warlock in the first 35 s.
      Pools at the burn decide it: 4 pools 13 of 21 at 1 health, kill median 5:33; 3 pools 1 of 22,
      19% left, 7:49. All 14 burns before the third Vortex had 4 pools and 11 ended at 1 health; of the
      31 later ones 7 had 4. 46 of 233 sparks reached him (92 of 175). Next round: burn before the
      third Vortex more often, and keep a fourth spark while three warlocks hold three.
  - **222**, 13:43-15:07 on `9e5afc2f4`, 120 raids at once. World updates of 2-3.3 s (13:47, 13:56,
    14:06-14:08) spoiled most early pulls, with other sessions' containers on 4-8 cores beside it; at 14:30:01
    the world thread computed for 8.1 s, cause unknown (`freezewatch.py` records its call stack since).
    Kills in brackets count spoiled pulls too:
    - **Yogg-Saron with no Keeper: 13 of 30, all valid** (A 6, B 4, C 3), kills at 9:48-12:01. 16 of 17 wipes
      ended under 10%, most at 1-3%, at 10:22-13:34, to Immortal Guardians (619 deaths): time decides.
    - Festergut r15 at 245: 30 of 30 clean, 4:40; at 226 0 of 27, his 5 min berserk with 6-13% left.
    - Putricide r40 at 245: 4 of 4 clean (22 of 60); at 226 1 of 14, 10 min berserk with 3-36% left.
    - The Assembly r13 at 226: 24 of 24 clean (59 of 60), 4:30; at 213 4 of 9 (26 of 59), High Voltage 834
      deaths with only Steelbreaker left, a Fusion Punch death in 27 of 59 pulls.
    - Sartharion r6: 20 of 20 clean (54 of 54), 4:10.
    - Sindragosa r37 25H: 5 of 13, 3 clean (25 of 60; 15 of 30 before), Frost Aura 631 deaths.
    - The Lich King r45 25N: 4 valid, no kill in 60, best 38%, over the edge by a Val'kyr 662 deaths.
    After it: 10 Sartharion timing raids of the session "OS strategy simplification" on the same build (ten kills),
    then its `rt/os-rebuild` merged (`494a75ef1`).
  - **223**, 16:01-16:48 on `3d49bc45e`, at most 90 raids at once: no pull lost to a slow server. Its build turns off
    mod-dungeon-scale's "summons take their summoner's level" (the user, 2026-12-25): level 80 adds of a level 83
    boss have 9.7% less health, level 82 ones 3.3%, so add fights do not compare with earlier windows one to one.
    - 30 of 30 kills each: the rebuilt Sartharion (30 clean, 3:54; 4:10 before), Valithria r21 25H (29, 4:57; 6:16)
      and 25N (29, 5:25; 6:25), Malygos r4 with the speed kill off (28, 6:12), Lady Deathwhisper r24 25H (30, 6:38;
      8:07 and 40 of 60 before) and 25N (30, 4:15; 4:21). Next step of all six: `pull`, ten more a design on this build.
    - Halion r1 25N at 270: 12 of 13 clean, 4:42-4:54 (`rsn1` to `rsn3`; no kill in 3 before it).
    - Halion r1 25H at 283: 0 of 5 (`rsh1` to `rsh3`). Phase one ends near 2:00, then the raid falls in the Twilight
      Realm at 3:23-4:40 with him at 45-58%: his melee kills the tank, then Cleave and Dark Breath take the raid.
      One bot left alive in the physical realm keeps the wipe from counting, so each run idled ten minutes until
      Dungeon Clear gave up; the last two were stopped. Traces `724_129_halion_1798207820`,
      `724_125_halion_1798207814`, `724_195_halion_1798208850`. At their pace he would die at 7:51-8:46, berserk 8:00.
    - Deathwhisper r24's back-outs at 25H: only 3a's is met (10 deaths to her melee from 30 s after the break, over 8;
      ranged stopped 10.1% of that time, over 8%), for the next lane to weigh against 30 clean pulls. 8: ranged dealt
      6% less on her in phase one, which is 5 s shorter. 25N: none met.
    Then 100 raids of the session "OS strategy simplification" on the same build: Sartharion 10N 28 of 30 kills, the
    solo drakes 60 of 60 clean at 25 and 10. Both 10N wipes began with a tank dead at 3:01-3:05, to Sartharion
    (`615_220_sartharion_1798210596`) and to Vesperon (`615_221_sartharion_1798210606`), why not read yet. Its pulls of
    the day (map 615) stay until it has compared them; send it 223b's Sartharion report.
  - **223b**, 17:10-17:29 on the same build, no restart, 188 pulls, no slow server. Both batches together:

    | Boss | Clean | Median kill by design | Next step by the scoreboard |
    |---|---|---|---|
    | Sartharion | 60 of 60 | 3:53, 3:55, 3:59 | `tactics`, walking 10-11% |
    | Valithria 25H | 56 of 60, all kills | 4:58, 4:57, 4:59 | `positions`, walking 28-30% (up to 90 s) |
    | Valithria 25N | 59 of 60, all kills | 5:27, 5:17, 5:19 | `positions`, walking 29-30% (up to 94 s) |
    | Malygos, speed kill off | 57 of 60, all kills | 6:04, 6:15, 6:21 | `tactics`, raid stopped 13-16% (up to 34 s) |
    | Lady Deathwhisper 25H | 60 of 60 | 6:32, 6:30, 6:43 (target 6:35) | `positions`, healers' walks |
    | Lady Deathwhisper 25N | 60 of 60 | 4:13, 4:15, 4:13 | `done` |
    | Halion 25N at 270 | 30 of 31 | 4:42-4:54 | over the first bar, 10 to 11 a design |

    The first six hold 16 of 20 in every design: stable. That settles the two kept Malygos questions (where he is
    released, his threat stop): no change.
  - **224**, 17:30 to 18:21 on `f31924e91`, 30 valid pulls each. The first 90 pulls were voided by a freeze of 2.0-2.1 s
    at 17:39 (another session's compile check on 16 cores beside the raids) and repeated; the readers' figures count them.

    | Boss | Kills | Before | Next step by the scoreboard |
    |---|---|---|---|
    | Yogg-Saron r3, no Keeper | 21 of 30 (A 7, B 4, C 10) | 13 of 30 | `fix`: B, Immortal Guardians' melee |
    | Yogg-Saron r3, Freya | 29 of 30, median 9:44 | 24 of 30 | over the bar (428); `pull` |
    | Sindragosa r38 25H | 22 of 30, 20 clean (A 9, B 4, C 7), 6:20 | 15, 10 clean | `fix`: B to Cleave, C; then `positions` |
    | Lich King r46 25H | 0 of 30, median wipe 8:21, best 52% | 5:23-7:19 | `tactics`: the pace kills him at 17:34 |
    | Lich King r46 25N | 0 of 30, median 10:05, sixth death at 39-43% | 9:55-10:15 | `fix`: Val'kyr drops, 3.0 a pull |

    - Lich King r46 (25H; 25N): deaths on the way into phase two 1.1; 0.1 a pull (were 4.8; 0.3), Soul Shriek hits there
      1.0; 0.4 (4.2; 3.6), cooldowns kept for the first wave cast on it 106 of 116; 107 of 111: met. Pulls with an Ice
      Burst there 41 of 54; 17 of 59 (aim one in three): missed at 25H. Raiders killed by a Raging Spirit's first swing
      14; 33 (aim under 5): missed. Over the edge 10.8; 3.3 a pull, the first wave's Val'kyrs freed 65 of 126; 142 of
      146. His tank dead with the raid up in 19 of 54; 5 of 59 pulls. Infest killed 566 at 25H.
    - Sindragosa r38: tank dead from over 60% health 6 deaths in 5 of 30 pulls (was 16 in 12). Out of her sight in the
      last phase ranged 80%, healers 60%, melee 54% (aims 82, 66). Hand of Sacrifice missed in 14 of 18 pulls that asked
      for it, `cold healers` 30 of 30, `backlash` 28 of 30, `melee flank` 26 of 30.
    - Yogg-Saron r3 (no Keeper; Freya): ranged dead before the first tank 0.65; 0.28 a pull (were 2.03; 1.70). Area
      taunts 1.70 of 2.28; 0.97 of 1.21 asked for. No tank died in 33 of 57;
      29 of 29 pulls (was 8 of 30; 20 of 30). The Brain was at about 52% as the third trip opened, 436's line.
  - **225**, 18:32 to 19:19 on `5f85eeacb`, 30 valid pulls each where no other count stands:

    | Boss | Kills (clean) | Median kill | Before | Next step by the scoreboard |
    |---|---|---|---|---|
    | Lady Deathwhisper r25 25H | 30 (27; B 8 of 10) | 6:00, target 6:35 | 30, 6:34 | `pull` |
    | Lady Deathwhisper r25 25N | 30 (30) | 4:09 | 30, 4:13 | `pull` |
    | Halion r2 25N at 270 | 23 of 23 (23) | 4:36 | 4:47 | `pull` |
    | Halion r2 25H at 283 | 0 of 22, best 15%, 18%, 28% | - | 0 of 5, best 38% | `pull` by count, really `fix`: tanks, and a kill due at 8:10 |
    | Freya | 30 (29) | 5:34 | 6:07 | `pull` |
    | Anub'arak 25H | 27 | 7:21 | 25, 8:03 | `pull` |
    | Algalon | 23 (B 7 of 10) | 6:20 | 26 in each of the last two windows | `fix`: B |
    | Sartharion rewrite 25N; 10N | 30 (30); 28 | 3:58; 6:38 | 30, 3:55; 28, 6:27 | `pull` |
    | Shadron, Vesperon rewrite, 25N and 10N | 5 of 5 each | - | - | - |

    - Lady Deathwhisper r25 at 25H, all four changes stay: 12 deaths to her melee within 10 s of the break and a push hold of
      20.7 s (10; limits 15 and 24), a second fanatic on a tank after 4.0 s and 7 deaths to them (7; 6 s, 12), phase two 187 s,
      1.4 cleaves a pull on melee, 2 waves with adds left, 8 add deaths (2a; 189, 5, 5, 12). 3b misses its limits by a hair, 9
      deaths and ranged stopped 8.7% (8 and 8%), but was at 10 and 10.1% without it.
    - Halion r2 at 25H: the first tank inside lived past 4:00 in 13 of the 19 pulls that got in (aim 3 of 5), under 3:00 in 3;
      his entry external missed in 8. In 12 of the 19 he had no button left when he fell, the outside tank in 15 of 16. Phase
      one runs at a median 215k a second, phase three at 51 to 169k. Asked the user whether his heroic tanks get the
      predictive tank healing (recommended).
    - The area taunts of 437 go off now and are rarely due: 5 in 30 pulls on Freya, 2 on Anub'arak, 6 on Algalon.
    - A freeze at 18:34 as the raids loaded (3.7 s between snapshots) voided 12 Halion and 2 Lady Deathwhisper pulls; all repeated.
  - Timing window of the session "Raid strategy simplification" from 19:19 on the same build, alone on the server: 160 raids at
    90 at once with pmon on, into `build-toc-wt/perf/_pmon/rebuild-before`. Stopped at 19:44, its figures are worthless:
    pmon's samples waited for one global lock, so map threads waited for each other. With pmon fixed the same rows run
    into `rebuild-before-2` before window 226, and again after that session's last lane.
  - Ruby Sanctum pools: `rsn1`-`rsn26` and `rsh1`-`rsh25` exist, geared and audited; the rest up to 30 are made in the gap
    before 226's build. `eoe10`'s tank is re-geared.
  - The next restart brings changes of the session "Raid strategy simulation bottlenecks": empty instances unload after 1
    minute (the user's yes, so a run that returns to one empty for longer finds it reset), a database flush setting, weapon
    visuals, a hunter's pet check without the database `d77625567`, a logout that keeps the account's other bots online
    `f88549d52`. Its huge pages setting is out until the user says yes to it by name.
  - Freezes of 4.8, 2.1, 4.6 and 7.0 s at 16:46-16:48, no pull running: `rsn23` was being made and the window's empty
    raid instances were unloading, 1-2 s apart (their Chronicle logs close then). Inside 223 no gap passed 1.3 s.
  - **The raid progression loop is in** (`4f05c7836`, 2026-12-25, the user's "Yes"): new rounds run
    `build-toc-wt/raid-progression-lane.js`. Its first lane, the Lich King r46, went through without a fault.
  - Merged for 225: Halion r2 `acf3122c3`, Lady Deathwhisper r25 `5f85eeacb` (all ten places floor checked), the area
    taunts of 437 `21817d9dd` (`EncounterHelpers::CastAreaShout`; Halion's and Deathwhisper's came with their merges).
    The class strategies cast the shout through `CanCastSpell` too, so tanks never shout outside these fights; not
    touched, it would change every raid and dungeon.
  - `cbb0e0175` (cast targets that already despawned) had its first window, 224: no crash and no stuck bots seen.
  - Merged for 226: Lord Marrowgar r14 `3b8bff514` (435, all five; his seven places floor checked, two yards round too),
    Yogg-Saron r4 `1d71d22a7` (436, and design B's tanks), the Lich King r47 `69106b947` (433's 4 to 7, the first swing and the
    Ice Bursts of r46).
  - **226**, 21:28 to 22:33 on `b41aa01fd`, 90 raids at once, 30 valid pulls each. A run of freezes at 21:40 (one map thread
    alone 1 to 2.5 s a step, up to 5 s) voided over 50 pulls, all 30 of the Lich King 25H among them; all repeated, the
    freezes never came back, cause unknown. Yogg-Saron's and the Lich King's new code ran past the same part without one.

    | Boss | Kills | Median | Before | Next step |
    |---|---|---|---|---|
    | Lord Marrowgar r14 25H | 30 (30 clean) | 2:45 | 3:12 | `pull`: 10 more a design for the stable bar |
    | Lord Marrowgar r14 25N | 30 (30 clean) | 2:43 | 3:07 | the same |
    | Yogg-Saron r4, no Keeper | 22 (A 9, B 8, C 5) | - | 21 (7, 4, 10) | `fix`: C, 5 wipes to Immortal Guardians at 10:07, him at 8% |
    | Yogg-Saron r4, Freya | 29 (10, 9, 10) | 9:42 | 29, 9:44 | over the bar (428) |
    | Lich King r47 25H | 0, median wipe 10:41 | - | 8:21 | `tactics`: the pace kills him at 16:26 to 16:46, Berserk at 15:00 |
    | Lich King r47 25N | 0, sixth death 8:34 to 8:37, him at 39% | - | 10:05, 39 to 43% | `tactics`: the second winter |

    - Lord Marrowgar r14: all five changes of 435 stay. Melee in reach 72; 92% (32; 23, aim 80), floor falls 0 (28; 12), yards
      between storms 1,808; 1,647 (2,698; 2,193), `set behind` 0, deaths 12; 0, two baits in every pull. No cover at a landing
      12 and 11 of 60, design B's second.
    - Yogg-Saron r4: Heroism went off in 13 of the 18 pulls whose Brain was over 53% (aim 9 of 10); those trips took 25%, the
      others 22% (aim 27, "back to the user under 25"), 12 of 18 needed a fourth. 12% to the kill 53 s; a tank lost in 14
      of 30 pulls, a hair over change 2's back-out of 45%. Walks back to Sara 7 (234).
    - Lich King r47, 4 to 7 of 433 stay (25H; 25N): waves on one line 77; 47% (aim 70), freed a wave 0.64; 2.73 (0.66 at 25H,
      aim 1.3), over the edge 16.3; 0.6 a pull (10.8; 3.3, aim under 5). Defile hits on others 0.07; 0.37. Damage on him 73k;
      109k a second (48k at 25H, aim 60k). Infest deaths with more than 6 siphoners 1.84 a minute at 25H (4.75). Tank deaths
      0.07; 0.01 a minute. First swings killed 4; 10 (14; 33, aim under 5). Ice Burst in 10; 3 of 30 pulls. At 25H a Val'kyr
      lets go at a median 70% health after 20.3 s although the wave flies on one line: cause open.
    - 25N's second winter, 27 pulls: Raging Spirits killed 29, his strip 22; the top deaths a pull are his melee 7.7,
      Spirit Burst 7.3, Defile 6.4.
  - **r48 of the Lich King takes 433's 16 and 17 first**, with the cause of 25H's Val'kyrs; 8 and 9 come later, since Infest
    and tank deaths cost little now.
  - To ask the user: may an external go on Sindragosa's last tank when the breath being cast would kill him, at any Buffet
    stacks (r39's builder yes, its reviewer no, which is 246 today; r40 says first whether one would be ready).
  - **227**, 22:35 to 23:04 on `f1275fc03`, 90 raids at once, no freeze, no pull lost; ended early for the night:

    | Boss | Kills (clean) | Median | Before | Next step |
    |---|---|---|---|---|
    | Sindragosa r39 25H | 19 (11: A 4, B 4, C 3) | 6:23 | 22 (20) | `fix`: tanks dying in the last phase |
    | Sindragosa r39 25N | 30 (30) | 7:29 | - | `pull` |
    | Halion r3 25H | 0 of 30; sixth death 4:02 to 5:13, him at 49 to 37% | - | 0 of 22 | r4 is merged |
    | Halion r3 25N | 30 (30) | 4:40 | 23 of 23, 4:36 | `pull` |
    | Hodir rewrite | 30 (30) | 2:43, limit 2:55 | 2:50 | passed |
    | XT-002 rewrite | 29 (29) | 7:06, limit 7:35 | 7:22 | passed |
    | Blood-Queen 25N, before round 23 | 30 (30) | 5:12, Berserk 5:30 | 5:14 | - |
    | Council 25N, before round 23 | 2 of 2 | - | - | 28 pulls open |
    | Thorim, before round 75 | not started | - | - | 30 pulls open |

    - Sindragosa r39 at 25H: change 1 holds (she turned to a non-tank in 1 of 30 pulls, was 8; no Tricks target braked).
      Change 2 misses: Pain Suppression ready at the last phase in 12, Guardian Spirit in 13 of 30 (aim 20; was 7 and 4 of 29),
      and a tank died before the sixth death in 12 pulls (was 7 of 29, aim half of it), none of the 12 with an external ready;
      the first tank died at a median 96 s into the phase. Still to read: its back-out, a tank dead within 6 s of a later
      ground Cold in over 2 of 30 pulls. Change 3: she ran over 12 yd after 3 of 15 holders' deaths (4 of 11). r40 starts there.
    - Halion r3 at 25H, all changes stay: no first tank inside died within 15 s of the entry (was 6 of 19), 21 of 30 pulls
      reached phase three. In all 29 pulls that got inside that tank died, 23 s to 6 min after 75%, in 24 without a button of
      his own left. The kill would come at 7:52 to 8:34 at their pace, Berserk at 8:00. Two cone deaths between 0:30 and
      1:00, both after a tank's death at 0:46.
    - Recorded: `D:/OBSRecordings/raid-pov/sindragosa-25h-20261225-2239-overhead` (a kill).
  - Merged for 227: Halion r3 `d7d266eda`, Sindragosa r39 `f1275fc03`.
  - Merged for 228: Malygos' speed kill r5 `dda78e56e`, Halion r4 `79cf53b7c` (all five of 439). Halion r4 also let **every**
    warrior tank keep Demoralizing Shout on a boss (439's 3); since `f2afd9971` it is Halion's own row (442).
    By other sessions: the rewrites of Assembly of Iron, Auriaya, Razorscale, Ignis, Kologarn, Mimiron, Freya, Northrend
    Beasts, General Vezax and Flame Leviathan (`rr/*`), Naxxramas (`nx/*`). Anub'arak's rewrite waits for the user.
  - The server ran 54 to 60 update rounds a second with 90 raids in 227, 2 to 8 in 226. 227 has large memory pages on
    (`MALLOC_CONF`), but the PC was also quieter and the bosses others, so the cause is not separated.
  - **228 runs 120 raids at once** (2026-12-25, the user in the session "Raid strategy simulation bottlenecks"), large pages on,
    pmon off, no build beside it; tell that session when it starts. Back to 90 if the server slows down and pulls are lost.
  - `pb-check` now limits itself (the user's yes in another session): beside a test window two checks at once with 4 cores
    each, else four with 8; one more waits 5 minutes, then reports busy (exit 4).
  - Stopped for the night at 23:20 on the user's word, resumed 2026-12-26 at 10:35 on their "Yes" to windows 228 and 229.
  - **228**, from 10:45 on `984f04e1c`, up to 125 raids at once, no freeze, no pull lost, 299 of the 300 pulls in 33 minutes:

    | Boss | Kills (clean) | Median | Before | Next step |
    |---|---|---|---|---|
    | Halion r4 25H | 0 of 30, 20 of them past 7:55 | - | 0 of 30 | `tactics`: the kill would come at 7:49 to 8:29, Berserk at 8:00 |
    | Halion r4 25N | 30 (30) | 4:42 | 30, 4:40 | - |
    | Malygos, speed kill r5 | 30 (30) | 5:07 | 5:33 with four pools, 7:49 with three | `tactics`: kill time, decision 441 |
    | Razorscale rewrite | 30 (30) | 6:23.5, limit 6:32 | 6:21 | passed |
    | Assembly of Iron rewrite, hard | 30 (30) | 4:18.5, limit 4:20.6 | 4:13 | passed |
    | Auriaya rewrite | 30 (30) | 3:07.5, limit 3:20 | 3:15 | passed |
    | Kologarn rewrite | 30 (30) | 2:20.5, limit 2:23 | 2:19 | passed |
    | Naxxramas, first pulls, 3 a boss at 10N and 25N | all but Sapphiron and Thaddius | - | - | its own session |

    - Sapphiron 0 of 6, Thaddius 2 of 3 at 25N and 0 of 3 at 10N.
    - Halion r4 at 25H, all changes stay (r4; r3; `halion.py --ahead`): a tank dead within 4 s from 60% or more in 5 of 30;
      20 of 29 pulls, first inside tank dead before 50% in 4; 12 pulls (aim 3), next big hit finds him under 80% 4 and 10%; 22
      and 23% (aim 10), paladin casts in phase two 42; 8 a minute (aim 25), Beacon inside 95; 36%, Earth Shield 93; 0%, melee in
      front 30; 68% (aim 20), the boss weakened under a warrior 91 to 96; 0 to 73%, beams 0.03, Tail Lash 0.13 a minute.
      Its back-out "other raid deaths" fires, 7.8 a pull (2.1): 26 pulls now reach phase three, where Living Infernos and
      Embers kill the outside group (Blazing Aura 160, Ember melee 92, Inferno melee 66). Not backed out: read in r5.
      Damage a second 227k in phase one, 158k in phase two, 108k in phase three (outside 84k, inside 27k).
    - Malygos' speed kill r5 (r3 in brackets): 1 health before phase two in 14 of 30 (A 7, B 7, C 0), four pools in 26 (aim 8 of
      10), burn before the third Vortex in 21 (aim half), sparks reaching him 18 of 145 (46 of 233), renewals that lost ground 2 of
      71 (aim under 5%), no fall back. C has four pools in 8 of 10 and still keeps 0.3 to 5.5%: its burn is too weak. The swap
      ran in 5 pulls, 1 of them reached 1 health; 8 of the 9 burns after the third Vortex had four pools.
    - What his kill time is made of, medians: 171 s from the landing to the release, 43 of them waiting at 55%; 29 s to
      untouchable, fixed by the fight; 97 s of phase two to the kill (113 with 2 to 6% left, 180 with more). Released before the third
      Vortex 298 s, after it 355; three pools at the burn 378. Best 276, slowest 451.
  - Merged or about to be for 229: the Lich King r48 (433's 16 and 17, 440 c; heroic frees one Val'kyr a wave because she
    has 3.89M health and 15 dealers need 11 s for one, the wave is over the edge at 21), Sindragosa r40 (healers' deaths, Hand
    of Sacrifice, Guardian Spirit kept). All their places are floor checked on the broken and the whole platform.
  - Running: Malygos' speed kill r6 (441).
  - 229, 300 raids, on a new build: the Lich King r48 at 25N and 25H, Sindragosa r40 at 25H, Council 25N,
    `rebuild-pulls-3.json` (Ignis, Mimiron), `rebuild-pulls-4.json` (Vezax, Flame Leviathan, Freya, Northrend Beasts). It starts
    after the board merge, and with `AC_MIN_WORLD_UPDATE_TIME` 34 instead of 10 (the user's order in the session "Raid strategy
    simulation bottlenecks"). Lord Marrowgar r14's 10 more a design wait: the new board rule asks for them only before `done`.
    Thorim (30, before round 75) goes into 230.
  - Next lanes, two at once: Yogg-Saron r5 (C, and 440 a), Halion r5 at 25H (`tactics`), the Council r23, Blood-Queen normal
    (damage),
    Thorim's bursts, Algalon (B; mind his rewrite), Mimiron's 438 after his test pulls.
  - Behind those, bosses that already kill in every pull while the scoreboard asks for more (223b): Valithria 25H and 25N,
    `positions` (walking 28 to 30%, up to 94 s of a kill), would be the first lane of `raid-positions`; Sartharion, `tactics` (381
    wants a faster kill), once his rewrite's figures are the baseline; Lady Deathwhisper 25H, `positions` for the healers, to be
    read again on r25. Not on the list on purpose: Malygos with the speed kill off, `tactics`, since the user is happy with him as
    he is.
  - The 25H recordings of the Lich King, Putricide and Sindragosa (408) go beside them.
  - **229**, 11:32 to 12:29 on `360f5758b`, 34 ms between update rounds, up to 120 raids. One freeze of 2.7 s at 11:39:26, as 30
    raids entered Ulduar beside about 12 cores of builds and checks, spoiled 30 pulls each of the Lich King's two sizes (repeated),
    all Beasts pulls and 6 of Mimiron (their job allowed no repeat; rebuild jobs have `cap` 2 since):

    | Boss | Kills (clean) | Median | Before or limit | Next step |
    |---|---|---|---|---|
    | The Lich King r48 25N | 0 of 30, best 10%, median 32% | - | 0, best 24%, 35% | `tactics`: r49 runs |
    | The Lich King r48 25H | 0 of 30, best 40%, median 53% | - | 0, best 40%, 49% | the Val'kyrs' health (440 d) |
    | Sindragosa r40 25H | 22 (20: A 9, B 4, C 7) | 6:27 | 19 (11) | `fix` B: r41 runs |
    | Council 25N | 30 (27) | 3:26 | 3:41 | `tactics`, kill faster |
    | Ignis, Vezax, Freya rewrites | 30, 29 of 30, 30 | 2:43, 5:10, 5:41 | limits 2:46, 5:17, 5:42 | passed |
    | Mimiron rewrite, hard | 29 of 30 | 8:54 | limit 9:03 | passed; 438 may be built (r46) |
    | Flame Leviathan rewrite, hard | 30 | 4:47 | limit 4:42 | 30 more in 230 |
    | Northrend Beasts rewrite 25H | 30, none counts | 7:40 | limit 7:37 | again in 230 |

    - Lich King r48 at 25N (r47 in brackets), all changes stay: second winter deaths 2.9 a winter (8.1), a puddle's 29 (150), his
      strip's 4 (22), the sixth death after it in 24 of 30 (18). Missed: Spirit Burst deaths 7.7 a pull (7.3, aim 3) though
      the free tank soaks 86 of 126 waves (it died in 11, his tank in 7 of 63 Soul Reapers), spirits killed 45 there (29, aim 10),
      first swings 17 (10, aim 5).
    - At 25H: a Val'kyr freed a wave 0.74 (0.64, aim 0.75), 1.30 (1.15) with 14 or more dealers alive, 15.7 a pull over the edge
      (16.3, aim 15). Infest kills 1.24 a minute there (0.90). His health at the end did not
      move, so 440 d can be asked with these figures. `--window` reads a report's spoiled pulls too: use a copy without them.
    - Sindragosa r40, no back-out met: 46 healers among the first six dead (51, aim 30), 6.4 deaths per 1000 s on place 1 (aim 5, out
      over 9), a tank dead before the sixth in 5 of 30 (12), 3 paladins dead under a Hand (aim 2). Frost Aura kills B.
    - Recorded, all 25H from above: the Lich King `the-lich-king-25h-20261226-1136-overhead` (wipe, 51%), Sindragosa
      `sindragosa-25h-20261226-1156-overhead` (kill), and on the user's order Halion `halion-25h-20261226-1143-overhead` (wipe, 35%), Lady
      Deathwhisper `lady-deathwhisper-25h-20261226-1211-overhead` (kill), Valithria `valithria-dreamwalker-25h-20261226-1223-overhead` (kill).
      Yogg-Saron with no Keeper from a melee bot is filmed on 230's build, pool `uld31`.
  - **230**, from 12:41 on `eda8d51cc`, 270 raids, 30 each: Malygos' speed kill r6, Yogg-Saron r5 with no Keeper and with Freya, Putricide
    and Festergut 25N in the usual gear, Council 25H, Thorim before r75, Flame Leviathan and Northrend Beasts 25H again. Over
    at 13:32, up to 120 raids at once, no freeze, no pull lost:

    | Boss | Kills | Median | Before | Next step |
    |---|---|---|---|---|
    | Malygos, speed kill r6 | 30 | 4:38 | 5:07 | `tactics`: faster still |
    | Yogg-Saron r5, no Keeper | 29 (A 10, B 10, C 9) | 10:17 | 22 | over the bar (428) |
    | Yogg-Saron r5, Freya | 29 (10, 10, 9) | 9:46 | 29, 9:42 | over the bar (428) |
    | Putricide 25N, usual gear | 28 (9, 10, 9), wipes at 0.2 and 2.3% | 7:12 | 30, 7:31 | r41 in 231 |
    | Festergut 25N, usual gear | 30 | 4:15 | 30, 4:15 | - |
    | Council 25H | 30 | 3:31 | 26 of 28, 3:25 | - |
    | Thorim, before r75 | 22 (A 9, B 3, C 10) | 6:19 | 6:25 | `fix`: B |
    | Flame Leviathan rewrite, hard | 30 | 4:22 | limit 4:42 | passed |
    | Northrend Beasts rewrite 25H | 30 | 7:31 | limit 7:37 | passed |

    - Malygos r6, all aims met, everything stays: last add dead at T0+40 (71, aim 50), ranged in three pools 98% (26%, aim 70),
      no ranged or healer dead by T0+50, dead 0.4-1.6 s after phase three opens at 1 health (17 pulls). The 11 burns after
      the third Vortex kill at 5:44, the 19 before it at 4:19; the five pulls with two or three pools at 5:29 to 8:04.
    - Yogg-Saron r5, all aims met, everything stays: raiders killed by a Guardian before the first
      tank 0.63; 0.47 (1.73; 0.63), Righteous Defense from over 45 yd 0.1; 0 (3.0; 2.1), a tank lost in 8; 2 pulls (14; 1), first at
      +197 s, saves beside a health button 1.2 of 3.1 (440 a holds), no pull over 10 repeated totem calls, Heroism in the third trip
      16 of 17. Recorded with no Keeper from a melee bot: `yogg-saron-25n-20261226-1246-melee` (kill).
  - Merged for 231: Halion r5 25H `c71ec1328` (without Heroism at the pull: 439 lets it in only once clean pulls run out of
    time; its code is `95040290c`), Putricide r41 `506dd79cc` (ranged up to 36 yd from him), Yogg-Saron's totem check out of the shaman
    class into his own strategy `1af8f8df4` (442).
  - **231**, from 13:36 on `f7be4cbe4`, 282 raids: 30 each of the bosses below and 72 Naxxramas pulls for their own session
    (pools `naxx1`-`naxx30`, item level 200). Pulls over at 14:12, no freeze, no pull lost:

    | Boss | Kills | Median | Before | Next step |
    |---|---|---|---|---|
    | Halion r5, 25H | 0, best 11% at 8:24 | - | 0 | `fix` r6 |
    | Halion 25N | 30 | 4:43 | 30, 4:40 | - |
    | Putricide r41, 25H | 28 (A 10, B 9, C 9) | 6:39 | 25, 7:05 | - |
    | Algalon | 19 (6, 6, 7) | 6:18 | 23, 6:20 | `tactics` |
    | Lady Deathwhisper 25H | 30 | 6:08 | 30, 6:01 | - |
    | Lady Deathwhisper 25N | 30 | 4:13 | 30, 4:09 | - |
    | Blood-Queen 25H | 30 | 4:41 | 30, 4:46 | - |

    - Halion r5 at 25H: most pulls reach the Berserk at 8:00, so Heroism at the pull (439's 6, `95040290c`) is due in r6. Met: mouth
      deaths on entry 0.1 a pull (1.4, aim 0.3), entry after 20 s in 3 (6), carriers dead 6% (aim 4). Back-outs met: Halion on a
      non-tank after 50% 1.4 s a pull (out over 1), a Consumption held over 8 s 11% (out over 10), the outside tank dead within
      25 s of 50% in 5 of 29 (out over 1 in 10), raid deaths outside a mouth 6.1 a pull (2.6, out at 2 more).
    - Putricide r41 stays: 53 yards a bot-minute (55, aim 50, out at 55), eruptions on 9 or fewer in phases one and two
      25% (23, out over 30). Recorded: `professor-putricide-25h-20261226-1341-overhead` (kill).
    - Algalon: healing ahead holds (a tank dead in 4 s before Berserk in 5 of 30, aim 3, out at 7; a cast heal under way at 57%), so the
      lost kills come from elsewhere: 14 pulls reach Berserk, B dies most to Black Hole Explosion.
  - Merged for 232: Sindragosa r41 `73cf48c6f`, Lich King r49 `2cadd1343` (433's pick 9 in it). A Lich King pull won at 10% was
    booked as a wipe; mod-dungeon-clear `a060be9` waits for his last scene now.
  - **232**, 14:23 to 15:02 on `e548a2feb` (core `fb271727f`: player lookup without a lock), 30 pulls each, no freeze, no pull lost,
    2.7% of the snapshots over 400 ms late:

    | Boss | Kills | Median | Before | Next step |
    |---|---|---|---|---|
    | Lich King r49, 25N | 1 (C, 17:37), others at 18-40% | - | 0 | `tactics` r50 |
    | Sindragosa r41, 25H | 18 (A 9, B 4, C 5) | 6:28 | 22 (9, 4, 9) | `fix` r42 |
    | Anub'arak rewritten, 25H | 27, wipes at 0.1, 0.4, 8.8% | 7:43 (board) | 29 of 31, 7:21 | rounds after the timing run |
    | Faction Champions rewritten, 25H | 30 | 5:12 (board) | 30, 5:09 | held until the timing run is read |
    | XT-002 hard | 29 | 7:11 | 29, 7:06 | - |
    | Vezax hard | 27 (9, 9, 9) | 5:10 | 29, 5:11 | - |
    | Rotface 25H | 30 | 3:40 | 30, 3:42 | - |
    | Iron Assembly | 30 | 4:04 | 30, 4:18 | - |
    | Kologarn | 30 | 2:22 | 30, 2:20 | - |

    - **Most of these raids had no healthstones** (0 to 3 used against 9 to 19): Lich King 29 of 31, XT-002 28 of 30, Sindragosa 27 of 31,
      Anub'arak 21 of 30. The warlock channels Ritual of Souls alone, the two helpers never click the portal; seen in builds since 12
      December at least, not from `09ceb36e1`. Cost on Anub'arak: 1.2 deaths a pull with stones, 7.5 without. "Ritual of Souls PR" looks
      for the cause. Count the stones before judging a round on kills or deaths.
    - Sindragosa r41: totems and Divine Favor met (0, 77 before). Healers in the first six dead 35 (46, aim 30); place 1 stays ending in a
      death 23 of 154 (22 of 162), change 5's back-out met; a tank dead before the sixth in 9 of 30 (5, aim 6); stays begun under
      70% health end in a death 14 of 50, others 9 of 104. Frost Aura kills most (198).
    - Lich King r49: back from the sword 26 of 37 (17 of 32; healers 1 of 10); dead in the drain 5 of 42 (12 of 44); second winter
      1.6 dead a pull (2.9). A tank dead within 20 s of a lost Harvest 14 of 16 (21 of 27): change 3's back-out met, r50 decides.
      Vile Spirits kill most now, 12.1 a pull (7.7).
    - Filmed at 25H: `sindragosa-25h-20261226-1429-overhead` (kill), `the-lich-king-25h-20261226-1443-overhead` (wipe at 64%).
  - Merged for 233: Mimiron r46 (438's 1, 3, 4) `de3bef1c7`, Thorim r75 `60f627b19`; mod-dungeon-clear `f94f008` adds the row
    `uld-algalon-two-tanks`, proposal 22's try (two tanks, 19 damage dealers).
    - Healthstones, the cause ("Ritual of Souls PR", not fixed yet): the portal's helpers are kept in one list for the whole server, by
      the portal's guid, and copies of one raid give their portals the same guid. Both helpers join in 98% of raids that cast alone, in
      28% with 10 or more of the same boss at once. Bosses with places before the pull mostly get none even alone.
  - **233**, 15:11 to 15:48 on `60f627b19`, 270 pulls, 30 each and 90 for Naxxramas, no freeze, no pull lost, 1.6% of the snapshots over
    400 ms late:

    | Boss | Kills | Median | Before | Next step |
    |---|---|---|---|---|
    | Thorim r75 | 28, 27 hard (A 10, B 9, C 8) | 6:14 | 22, 21 hard (8, 3, 10), 6:19 | - |
    | Mimiron r46, hard | 29 | 8:25 | 29, 8:54 | - |
    | Algalon, two tanks | 14 (A 7, B 2, C 5) | 6:00 | 19 with three, 6:18 | `tactics` on three |
    | Putricide 25N | 30 | 7:06 | 28, 7:12 | - |
    | Jaraxxus rewritten, 25H | 30 | 3:27 (board) | 10 of 10, 3:25 | passed; rounds after the timing run |
    | Twin Val'kyr rewritten, 25H | 30 | 3:21 (board) | 30, 3:23 | with "Raid strategy simplification" |
    | Anub'Rekhan, Faerlina, Maexxna rewritten, 25 and 10 | 15 of 15 each | - | - | with the Naxx session |

    - Thorim r75, every aim met: off the spot 0.2 s a pull (3.9), swings on a non-tank 11 (55), Lightning Charge 8 dead in the camp (22).
    - Mimiron r46, every aim met: phase three 86 s (114), unit at 74% at its first landing (87%), melee out of reach 5.1 s a blast (6.5),
      sidesteps 784 yd (1,224).
    - Proposal 22's try fails: Algalon's swings kill 9.9 a pull and the pulls break from 3:30 on, so three tanks stay.
  - Merged for 234: Malygos r7 `030071f87`, speed kill only; Halion r6 `d8cbcb170`; Lich King r50 `be4cc1a46`.
  - **234**, 15:57 to 16:36 on `be4cc1a46`, speed kill setting on, 285 pulls, no pull lost, 1.1% of the snapshots over 400 ms late:

    | Boss | Kills | Median | Before | Next step |
    |---|---|---|---|---|
    | Lich King r50, 25N | 5 (A 3, B 2, C 0), 3 clean | 13:36 | 1 | `fix`, r51 runs |
    | Halion r6, 25H | 2 (A 2) at 8:00 and 8:14, best wipe 3.3% | 8:07 | 0 | `tactics`, r7 runs |
    | Halion 25N | 30 | 4:53 | 30, 4:43 | - |
    | Malygos r7, speed kill | 30 | 4:23, average 4:28 | 30, 4:38, average 5:05 | - |
    | Sindragosa 25N | 30 | 7:33 | 30, 7:30 | - |
    | Sartharion, three drakes | 30 | 3:58 | 30, 3:58 | - |
    | Shadron, Vesperon | 30 each | 0:31, 0:20 | 5 of 5 each | - |
    | Anub'Rekhan 25N, 10N | 30, 15 of 15 | 1:25, 1:31 | 2:34, 2:35 | with the Naxx session |

    - Lich King r50: no wave without a soaker (149 waves; 8 of 79), Spirit Burst deaths 7.6 a pull (12.1), raid hit a burst after the
      next cast 1.17 (1.95, aim 1.0). One back-out met, a quarter of the raid still crossing as the spirits wake in 19 of 149 (out over
      1 in 10): r51 judges what those waves cost. 23 of the 25 wipes are in his last phase.
    - Halion r6: he no longer sets off from a standing tank (3.5 a minute) and runs loose 0.18 s a minute after 50% (1.21). Back-outs met:
      carriers dead within 4 s 10% (out over 8), Infernos on the tank in phase one 73% (out under 75). Raids break near 5:40 at 28%.
    - Malygos r7, every aim met: burns before Vortex 3 in 26 (19), missed grips 0 (8), 63% or less at Vortex 2 in 30 (23), third spark in
      time 28.
    - Filmed at 25H: `the-lich-king-25h-20261226-1606-overhead` (wipe at 69%).
  - Merged for 235: Sindragosa r42 `a3fe36adb`, Algalon r53 `94dc0dac7`, Naxxramas `4a72ee0d8` and `62fd0e34d`, cheaper value lookups in the shared bot code
    `045405bef` (watch for ignored ready checks, invites, trades and loot).
  - **235**, 16:51 to 17:27 on `94dc0dac7`, speed kill setting off, 300 pulls, no freeze, no pull lost, 0.9% of the snapshots over 400 ms
    late:

    | Boss | Kills | Median | Before | Next step |
    |---|---|---|---|---|
    | Sindragosa r42, 25H | 26 (A 10, B 7, C 9), 25 clean | 6:15 | 18, 6:22 | `pull`, B one clean kill short |
    | Algalon r53 | 22 (A 9, B 7, C 6) | 6:18 | 19, 6:20 | `fix`, r54 runs |
    | Blood-Queen 25N | 30 | 5:14, Berserk at 5:30 | 30, 5:12 | kill time |
    | Lady Deathwhisper 25N | 30 | 4:10 | 30, 4:13 | - |
    | Naxxramas, 15 pulls each | 174 of 180: Gluth 25N 10, Grobbulus 25N 14, the rest 15 | - | - | with the Naxx session |

    - Sindragosa r42 stays: Judgement of Light on her 93% of the last phase (43, aim 70), free healers' casts walking 0.53 a second
      (0.31, aim 0.45), healers among the phase's first six dead 15 (35), a tank dead before the sixth 4 (9), healer mana at the end 67%
      (61). `cold hits` 3 (2) and `366 cold runs` 2 (1), out over 4. Filmed: `sindragosa-25h-20261226-1656-overhead` (kill).
    - Algalon r53 stays: no melee dead after four turns (11), Cosmic Smash 12 dead before Berserk (28), a star off late in 2 pulls (8);
      stars with three finishes or more 5 (9), aim 3 missed.
  - Merged for 237: Lich King r51 `144871173`, Halion r7 `a70e921dc` (its group heals inside and Innervate at every size: the class
    heals know no realm anywhere, decision 30). Its list: Lich King 25N, Halion 25H and 25N, Sindragosa 25H and 25N, Yogg-Saron with
    Freya, Blood-Queen 25H, 30 each, and what the Naxx session sends.
  - **236**, 17:27 to 18:07 on 235's build without a restart, 240 pulls, 30 each, no freeze, no pull lost, 0.9% of the snapshots late:

    | Boss | Kills (clean) | Median | Before | Next step |
    |---|---|---|---|---|
    | Lich King r50, 25H | 0, median wipe 52%, best 39% | - | 0, 54%, 40% | `tactics` |
    | Lady Deathwhisper 25H | 30 (26) | 6:01 | 30, 6:07 | `pull`, C one clean kill short |
    | Freya | 29 (29) | 5:37 | 30, 5:41 | - |
    | XT-002 | 30 (28) | 7:10 | 29, 7:11 | - |
    | Vezax | 27 (26) | 5:05 | 27, 5:09 | `pull`, A one clean kill short |
    | Ignis | 30 | 2:40 | 30, 2:43 | - |
    | Festergut 25N | 30 | 4:15 | 30, 4:15 | - |
    | Sartharion | 30 | 3:55 | 30, 3:57 | - |

    - Lich King 25H: every pull leaves phase two too weak. 12.6 raiders a pull go over the edge with a Val'kyr. 14 living damage
      dealers or more free 1.31 of the 3 Val'kyrs a wave, 10 to 13 free 0.43, fewer none; of 576 carried 177 lived. The unfreed
      carry for 20 s and still have 70% health. Infest deaths rise 1.36 a minute, most from the 14th cast on. His tank died with the
      raid up in 8 pulls (11 times), 2 of them at a Soul Reaper. Phase one is clean: no tank died in 30 pulls.
    - A job asks for one pull a raid *on that build*, so Sindragosa's 30 more were taken as
    done from 235: a second set on one build needs `"pulls": 2` in its job.
  - **237**, 18:08 to 18:53 on `748899009`, 270 pulls, 30 each, one freeze of 2.6 s, no pull lost, 1.76% of the snapshots late:

    | Boss | Kills (clean) | Median | Before | Next step |
    |---|---|---|---|---|
    | Lich King r51, 25N | 0 | - | 5 | judged below |
    | Sindragosa r42, 25H | 27 (22) | 6:23 | 26, 6:15 | `fix`, r43 runs |
    | Sindragosa 25N | 30 | 7:33 | 30, 7:28 | - |
    | Halion r7, 25H | 0, 7 pulls under 10% | - | 2, 4 pulls | `fix`, r8 runs |
    | Halion 25N | 30 | 4:48 | 30, 4:52 | - |
    | Yogg-Saron with Freya | 30 | 9:46 | 30, 9:45 | - |
    | Blood-Queen 25H | 30 | 4:42 | 30, 4:41 | - |
    | Gluth, Grobbulus, Kel'Thuzad 25N | 30, 15, 15, all | - | - | with the Naxx session |

    - Lich King r51: a Defile's target caught casting sets off after 305 ms (737) and no Defile hit five others (6): holds. Crossing at the
      cast before a Harvest Soul: a late burst hit 1.79 raiders each (1.17, out over 1.6), 6 of 40 victims died in the drain (10 of 71,
      out over 1 in 10), 16 of 40 Harvests lost (18 of 71). 238 plays it once more under r52.
    - Halion r7: Heroism at the pull brings 75% at 1:55 (2:04.5), but the inside tank went in later than 20 s after 75% in 10 pulls (0).
    - The server stood idle for ten minutes until the last report was written. A window frees its lock with its last pull, so the start
      scripts wait for that from 238 on.
  - The raid rebuild's timing run (160 raids, 90 at once, pmon on, nothing beside it) ran right after 238 on its build, 19:46 to 20:19,
    without the countdown settings: the raid code takes 23.6% of the bots' time (25.2%). The user keeps `AC_MIN_WORLD_UPDATE_TIME=34` and the `MALLOC_CONF` line
    (2026-12-26, "No, they are ok as is"). It holds the slot of the compile check.
  - **238**, 19:03 to 19:45 on `aeb1f818d`, 270 pulls, no freeze, no pull lost, 0.40% of the snapshots late, with the raid countdown
    (`raid-pre-pull`) on for this window only. It counted down 15 times each on the Champions, the Twins and Anub'arak and every raid
    pulled in time; its session reads the pulls.

    | Boss | Kills (clean) | Median | Before | Next step |
    |---|---|---|---|---|
    | Lich King r52, 25N | 7 (3) | - | 0 | `fix`, r54 with 446 |
    | Northrend Beasts 25H | 30 (30) | 6:32 | 30, 6:41 | - |
    | Jaraxxus 25H | 30 (29) | 3:24 | 30, 3:27 | - |
    | Faction Champions 25H | 30 (28) | 5:05 | 30, 5:12 | - |
    | Twin Val'kyrs 25H | 30 (30) | 3:16 | 30, 3:21 | - |
    | Anub'arak 25H | 25 (24) | 7:18 | 27, 7:43 | 30 pulls with his old fixes |
    | Razuvious, Gothik, 25N and 10N | 60 of 60 | - | - | with the Naxx session |
    | Four Horsemen, 25N and 10N | 0 of 30 | - | - | with the Naxx session |

    - From 238 on raids get their healthstones again (`aeb1f818d`: ritual helpers of parallel raids no longer mixed up). Of the bots
      under 35% health these used one, 237 and before against 238: Lich King 7% and 33%, Anub'arak 21% and 61%, Champions 58% and
      82%, Beasts 3% and 25%. Deaths before and after 238 compare only with that in mind.
    - Lich King r51's crossing before a Harvest Soul stays: a late burst hit 1.13 raiders each (1.79 in 237), 7 of 78 victims died in
      the drain.
    - Lich King r52: a heal is under way at 49% of the big hits on his tank in phase three (27%, aim 50), one healer killed casting it
      (out at 3). His tank still died with the raid up 44 times in 19 of 29 pulls. The free tank died to a burst in 8 of 161 waves of
      spirits. Setup A loses raiders to a Val'kyr's drop in 7 of 10 pulls, 1.3 of its first six deaths against 0.4 in B and C.
  - Next lanes: Lich King r54 (446) and r55 (447), Council r23, Blood-Queen normal
    faster, Valithria `positions`, Auriaya and Marrowgar faster. The rewritten ToC bosses wait for the
    timing run. No round on Hodir, XT-002, Kologarn, Razorscale, the Assembly, Mimiron, Freya, Flame Leviathan, the Beasts, Faction
    Champions or Anub'arak until "Raid strategy simplification" has merged its 30 old fixes (`rr/old-mistakes`); then 30 pulls of
    each changed boss, and Flame Leviathan's four picks (444). The Beasts get no fix there, so theirs ends with the timing run.
  - **239**, 20:19 to 20:51 on 238's build without a restart, right after the timing run, 250 pulls, no freeze, no pull lost, 1.29% of the
    snapshots late:

    | Boss | Kills | Clean | Median (last window) | Next |
    |---|---|---|---|---|
    | Valithria 25N / 25H | 30 / 30 | 30 / 29 | 5:27 / 4:58 | `positions` |
    | Council 25N / 25H | 30 / 30 | 30 / 29 | 3:19 (3:26) / 3:23 (3:31) | faster |
    | Lady Deathwhisper 25H | 29 | 29 | 6:02 (6:01) | - |
    | Vezax | 29 | 29 | 5:05 | - |
    | Rotface 25N | 30 | 30 | 3:56 | `positions` |
    | Auriaya | 30 | 30 | 3:10 | faster |
    | Thorim | 23 (28) | 17 | 6:27 (6:14) | `fix`: B 4 of 10, Chain Lightning 15 of the first 36 deaths |
  - Merged for 240: Algalon r54 `f67d3abe6`, Halion r8 `115ffff12`, Lich King r53 `c144511db` (445), Naxxramas' plague wing
    `639831fe2` (90 pulls, `b-plague.jobs.json`), Four Horsemen `f9419357b` (30 pulls), the old fixes `28a7d8489`: Hodir, XT-002,
    Kologarn, Razorscale, the Champions and Anub'arak play here, Mimiron, Freya, the Assembly and Flame Leviathan in 241. Aims, the last
    count in brackets:
    - Lich King r53, 25H: a ranged raider on a Val'kyr 1.5 s after she appears 70% (0); alive after the first wave 75% (51 of 79,
      change 1 out at 65% or less); fresh Shamblings lost 2 (9 of 91, out at 9 or with over 4 leaving a tank for a ranged raider);
      spirits lost 6 (9 of 83); deaths before the first wave 19 (25); first carriers without a hammer 8 (29 of 79); standing still 6 s
      (5.1, change 3 out below that). 25N: 321 of 357 carried lived, change 1 out under 85%.
    - Halion r8, 25H: his tank late only under a falling meteor; no add alive at 50% (out over 2 of 30); deaths to his mouth on the
      way in 0.1 a pull (out if the first healer comes over 6 s after the tank). 25N stays at 30 of 30. If 50% still comes after
      3:57, ask the user about Heroism in phase three.
    - Algalon r54, `algalon.py --upkeep --window`: explosions with nobody covering 20 (63); dead within 3 s of one 35 (49, out over
      60); a raised raider's health 88% (80), dead again 1 in 4; the bear's damage on stars 15k (102k), out at 2 pulls lost to him
      loose off a bear; stars over the band at the second Big Bang's cast 3 (4); stars paced off in its cast 0 (out at 4); B and C 8
      kills each.
  - **240**, 20:57 to 21:39 on `f9419357b`, 390 pulls, no freeze, no pull lost, 0.46% of the snapshots late:

    | Boss | Kills (clean) | Median | Before | Next step |
    |---|---|---|---|---|
    | Lich King r53, 25H | 0 | - | 0 | `fix`, below |
    | Halion r8, 25H | 0 | - | 0 | Heroism, asked; then `tactics` |
    | Algalon r54 | 28 (25) | 6:13 | 22, 6:18 | `pull`, in 240b |
    | Hodir / Kologarn / Razorscale, old fixes | 30 / 30 / 30 (all) | 2:39 / 2:21 / 6:14 | 2:39 / 2:16 / 6:18 | - |
    | XT-002, old fixes | 30 (29) | 7:21 | 30, 7:10 | `pull`, in 240b |
    | Faction Champions, old fixes | 29 (27) | 5:12 | 30, 5:12 | `positions` |
    | Anub'arak, old fixes | 30 (30) | 7:40 | 24 to 27 of 30, 7:43 | faster |
    | Loatheb, Noth, Heigan, 25N and 10N | 90 of 90 | - | - | with the Naxx session |
    | Four Horsemen, 25N and 10N | 30 of 30 | 2:26 / 2:58 | 0 of 30 | with the Naxx session |

    - Lich King r53, against window 236 (r50): 10 of 30 pulls reach 40% (3), median wipe at 46.5% (51), dropped 9.1 a pull (12.7), let go at
      half her health in the first wave 51 of 61 (47 of 79), freed a wave with 14 dealers or more 1.72 (1.31), damage on him in phase
      two 91k (76k). Aims: ranged on a Val'kyr at 1.5 s 81% (70), passengers alive after the first wave 45 of 61, 74% (75), fresh
      Shamblings lost 2 of 94 (2), Raging Spirits 7 of 88 (6), none left a tank for ranged. All of these stay.
    - Missed: no hammer in 9 s on 26 of 61 first carriers (8), and she stood still 3.5 s (6), under change 3's 5.1 s. Judge it with r54,
      which changes the stuns (446): out if her stops are no longer there.
    - **New, phase two's start:** 49 deaths before the first wave in 12 pulls (25 in 12). A Shambling alive past the first winter, in 4
      of 30 pulls (1), shot its Shockwave through the raid gathering in the middle, 43 dead; a Raging Spirit alive past it killed 8 with
      one Soul Shriek. Three wipes at 69%: traces `631_10`, `631_17`, `631_25`. Four pulls called a fourth Shambling (1). For round 56, `fix`.
    - Halion r8: 50% at a median 3:59.5 (4:08), so over the 3:57 that sends Heroism back to phase three: with the user. The rest is met or close: tank
      late in 3 pulls (10), 0 dead at his mouth (0.5 a pull), an add alive at 50% in 2 of 29 (3 of 24), half the dealers inside at 16.3 s (16.0,
      aim 15). Wipes at a median 23% (28%), five at 3% or less.
    - Algalon r54 met every aim: explosions nobody covered 15 (63), dead within 3 s of one 19 (49), a raised raider's health 90%, dead again 12
      of 47, the bear's damage on stars 11k (102k), stars over the band 2 (4), none paced off. All of it stays.
  - **240b**, 21:37 to 21:58 on the same build: Algalon 57 of 60 with 240's (clean A 19, B 18, C 19 of 20) and XT-002 60 of 60 (19 of 20
    each), so both meet the done bar. XT-002 stays open: melee behind the scrap pile lost sight of him and stood there, out of every
    healer's reach, until a Tympanic Tantrum. Fixed in `4c7902cf5`: 30 of 30 in 242, Tantrum deaths in 4 pulls (20 of 30).
  - **241**, built on `7bb049ffc` beside 240, 240 pulls: Sindragosa 25H and 25N, Mimiron, Freya, the Assembly, Flame Leviathan, 30 each,
    and Naxxramas' Four Horsemen (`e61e051dd`) and Razuvious, 30 each. Merged for it: Sindragosa r43 with 448 `7bb049ffc`,
    `nx/razuvious` `e61e051dd`. Her aims are in [her log](polish/sindragosa.md). Flame Leviathan's 30 pulls are the ones 444 waits for.
    - Sindragosa r43 met every aim: 28 kills (27 clean, 9 a design), median 6:15 (6:23); 25N 30 of 30, 7:24. Paladins dead within 13 s of a
      last-phase Hand 1 of 37 (10 of 83, aim 2), the holy paladin gave 6 of the 37 (42 of 83), no holder dead within 5 s of a dropped
      Hand, a tank dead before the 6th death in 2 of 30 (aim 6), no first swing on a non-tank in 58 landings. All of it stays.
    - The other seven setups won every pull: Mimiron 8:16, Freya 5:40, the Assembly 4:15, Flame Leviathan (A 4:30, B 4:14, C 4:45, target
      4:27), the Four Horsemen 25n 2:25 and 10n 2:54, Razuvious 25n 2:00 and 10n 2:55, medians. 444's round 10 started on it.
  - **241b**, 22:33 to 22:56 on 241's build, 30 more pulls each for the done bar, which all four now meet: Sindragosa 25H 56 kills of 60 (53
    clean, median 6:15), 25N 60 of 60 (7:22 to 7:27), Mimiron 60 of 60 (8:15 to 8:22), Freya 60 of 60 (59 clean, B 5:44). 451 keeps
    Sindragosa open.
  - **242**, from 22:56 on `3a9b15526`, 360 pulls: the Lich King 25H and 25N (r54, r55, 450), Halion 25H (449), XT-002, 30 each, and
    `naxx-rebuild/final-1.jobs.json` (240). Merged for it: Lich King r54 `ba31b7d2e` and r55 `3a9b15526`, 449 and 450 `97ddb58ee`,
    XT-002 `4c7902cf5`, `nx/razuvious` `9308d569e`. Aims are in the bosses' logs. `src/Ai/Raid/Naxx` is frozen until `final-4` has
    played, 242 to 245.
    - Halion 25H (449): 0 of 30, median wipe 18% (23% in 240), 28 of 30 ended by the Berserk. The kill would come at 8:11 to 8:32
      against 8:00. Raids now live, the damage is short by 3 to 6%. Next is the board's `tactics` step; his 1.3 health modifier is the question
      after that.
    - Lich King 25H (r54, r55): 0 of 30, median wipe 54.5% (46.5%). r54's stuns work. r55's fewer steps meet three of their outs: 23 dead in
      phase one (9), Shockwave killed 10 there (3), 42 leftover Shamblings (24) killed 27 more in the first winter. Round 56, `fix`, keeps the
      steps and mends the Shamblings.
    - Lich King 25N: 7 kills of 30 (7), 3 clean (3). r54's druids and healers win inside the sword more often (10 of 18 back,
      5 of 19 before), but hunters and warlocks lost 9 of 16, so 24 of 75 Harvests are still lost and his tank died 39 times in phase three (44).
      Val'kyr stuns and passengers met their aims, and so did r55 there (no traps, no steps).
    - XT-002 30 of 30, 7:07 to 7:16. Naxxramas' `final-1` won every pull, 30 each, but Kel'Thuzad 10n played only 8 of 30 (stopped at
      23:39 for 243). Its session reads the reports.
  - **243**, 23:48 to 00:18 on `b2819878e`, the last window of 2026-12-26, no new pulls from 00:11 because the PC went off at 00:30. Merged
    for it: `8394301c3`, `aaa722b1b`, `990f8963d` (`raid-waiting-places`), `b2819878e`. Both `raid-pre-pull` settings stood at 1 for it only
    (the user's yes); just the ToC scenarios count down. 30 pulls each:
    - The second countdown round: Twins 30 of 30 (3:18 to 3:26), Anub'arak 25H 27 of 30 (7:22 to 7:48). Its session reads them.
    - Flame Leviathan r10 30 of 30, medians A 3:30, B 3:28, C 3:38 (4:30, 4:14, 4:45), target 4:27 met. Both changes stay, see his log.
    - Sindragosa r44: 25H 27 of 30, 6:13 to 6:17 (28, 6:15); 25N 30 of 30, 7:18 to 7:31. The tomb rule works: 0.28 pair
      changes a damage dealer (1.14) and 4.0 s of walking (6.1) at 25H, nobody backs off. But the last tomb falls 2.7 s after the 4th bomb
      (2.0) at 25H and 3.1 s (2.7) at 25N, past change 2's out at 25H. The user ordered it (451), so it is their call.
    - Thorim r76: A 8, B 7, C 9 of 10. Camp deaths and Rebirths met their aims, B is still short. Next
      round: Chain Lightning's crossings.
    - `final-2`: Razuvious 25n and 10n and Gluth 25n won all 30, Gluth 10n 26 of 27; Grobbulus and Sapphiron did not play.
    - Recording: `sindragosa-25h-20261226-2352-overhead`, a kill.
  - **244**, the first of 2026-12-27, from 12:34 on `73ffa1ea8` (`38b8f5668` `rr/old-mistakes`, `740519929`) and mod-dungeon-clear
    `afaec99` (waiting places), 265 raids: 30 pulls each of Mimiron, Faction Champions 25H and Flame Leviathan for `rr/old-mistakes`, 30 of
    XT-002 for the done bar, 22 of Kel'Thuzad 10n, 3 of Gluth 10n, Grobbulus and Sapphiron 25n and 10n (30 each). Both `raid-pre-pull`
    settings at 0. Over at 13:05, no pull lost, 0.08% of the snapshots late:

    | Boss | Kills (clean) | Median | Before | Next step |
    |---|---|---|---|---|
    | Faction Champions 25H | 30 (30) | 4:59 | 29, 5:12 | `positions` |
    | Mimiron hard mode | 30 (26) | 8:14 | 30, 8:16 | two Frost Bomb mistakes, below |
    | Flame Leviathan, four towers | 30 (30) | 3:29 | 30, 3:29 | r11, below |
    | XT-002 | 29 (29) | 7:04 | 30, 7:07 | `pull` for the done bar |
    | Kel'Thuzad 10n / Gluth 10n | 22 of 22 / 3 of 3 | 7:43 / - | 30 of 30 with 242 / 29 of 30 with 243 | with the Naxx session |
    | Grobbulus 25n / 10n | 30 / 30 | 1:46 / 2:08 | - | with the Naxx session |
    | Sapphiron 25n / 10n | 30 / 30 | 2:44 / 3:24 | - | with the Naxx session |

    - `rr/old-mistakes` harms none of its three bosses: Mimiron's stuck Shock Blast escapes went from 17 to 0. Its session found two more
      old mistakes there, at the Frost Bomb, and asks the user; 30 pulls of Mimiron follow its merge.
    - XT-002's loss is on B, after 90 kills in a row (240, 240b, 242): 3 of its first 6 deaths are Searing Light.
  - **Lanes beside it, both merged since:** Lich King r56 `fix` (`56cd58548`) and Halion r9 `tactics` with its build (`a5e750673`, its two
    Ember tank spots navprobed: flat floor at 72.89).
    - r56's analyst: r55's steps are not what kills. The free tank dies on the way out to the first winter (r55's change 5) in 4 of 30
      pulls (0 in 240), its back to the Shamblings and out of its healers' reach; 45 of 48 Shambling kills follow a free tank's death. The
      way out goes, the steps stay.
    - r9's plan has four changes: Tricks and Misdirection to the tank with a threat brake, nobody stops for Corporeality, the Ember
      tank farther from the Inferno, Expose Armor from the rogue. Together 12 to 22 s of the 15 to 28 s a full raid is short. For the
      user once it has played: his 1.3 health modifier. Also asked: the raid countdown on Halion.
  - **245**, from 13:05 on `177bcd0c2` (452 merged, `72ef81b22` healthstones), 420 raids: 30 pulls each of Thorim, Yogg-Saron with Freya
    and Algalon for 452. It plays `final-3` (240) and tests the waiting places for the raid countdown session, with both `raid-pre-pull` settings at 1: `icc-festergut`
    25H, `uld-vezax` 25N and `naxx-patchwerk-west` 25N, 30 each, and no other Festergut, Vezax, Patchwerk or ToC job. A Patchwerk pull may wait 5 minutes for him to walk up.
    Over at 13:48, no pull lost, 0.63% of the snapshots late:

    | Boss | Kills (clean) | Median | Before | Next step |
    |---|---|---|---|---|
    | Thorim hard mode (r76, 452) | 25: A 10, B 6, C 9 | 6:25 | 24, same code | r77 `positions`, running |
    | Algalon (r54, 452) | 29 (25): 10, 10, 9 | 6:14 | 84 of 90, 6:12 | `pull` |
    | Yogg-Saron with Freya (452) | 28: 9, 9, 10 | 9:46 | 29 of 30, 9:42 | `pull` |
    | Noth 25n / 10n | 30 (30) / 30 (30) | 1:43 / 2:29 | - | with the Naxx session |
    | Heigan 25n / 10n | 30 (30) / 30 (30) | 2:02 / 2:29 | - | with the Naxx session |
    | Anub'Rekhan 25n / 10n | 30 (30) / 30 (30) | 1:23 / 1:29 | - | with the Naxx session |
    | Maexxna 25n / 10n | 30 (30) / 30 (30) | 1:29 / 1:55 | - | with the Naxx session |
    | Festergut 25H, General Vezax, Patchwerk (waiting places) | 30 each | - | - | with the countdown session |

    - 452 works: on Thorim 32 Rebirths, 20 of them out of a form, no failed try, B's damage dealers dead 63 s a pull (77). It moves no
      kill count outside chance on the three bosses.
    - Algalon's heals ahead hold: a tank dead from 60% or more in 3 of 30 pulls (14 of 60 before them), raid deaths 1.5 a pull (2.85).
      C's loss is Black Hole Explosion, 5 of its first 6 deaths.
    - Yogg-Saron's two losses both end on Immortal Guardians; the first 6 deaths of A's are Crush.
  - **246**, from 13:48 on `a5e750673`, mod-dungeon-clear `afaec99`, the countdown settings back at their defaults, 330 raids: `final-4`
    (Gothik, Thaddius, Patchwerk at 25n and 10n), the Lich King 25H and 25N for r56, Halion 25H and 25N for r9, XT-002 for the done bar. An
    overhead recording of the Lich King 25H runs beside it (408).
    Over at 14:25, no pull lost, 0.25% of the snapshots late:

    | Boss | Kills (clean) | Median | Before | Next step |
    |---|---|---|---|---|
    | Halion 25H (r9) | 8 (5), his first: A 4, B 1, C 3 | 7:54 (C) | 0 | r10 `fix` |
    | Halion 25N (r9) | 30 (29) | 4:30 | 30 (29), 4:48 | `tactics` |
    | Lich King 25H (r56) | 0, he ends at a median 51.5%, at best 44% | - | 0, 54.5% | r58 `tactics` |
    | Lich King 25N (r56) | 7 (3): A 4, B 2, C 1 | 13:27 | 7 (3) | r57 plays in 247 |
    | XT-002 | 30 (30) | 7:03 | 29 (29), 90 of 90 before that | meets the done rule |
    | Gothik 25n / 10n | 30 (30) / 30 (30) | 5:00 / 5:06 | - | with the Naxx session |
    | Thaddius 25n / 10n | 30 (30) / 30 (30) | 3:55 / 3:04 | - | with the Naxx session |
    | Patchwerk 25n / 10n | 30 (30) / 30 (30) | 2:12 / 2:40 | - | with the Naxx session |

    - Halion 25H: redirects 100% on a tank, no stops for threat or Corporeality; the armor debuff stands 79% of the time in the physical
      realm, 69% inside (aim 85). A tank dies from 60% health or more in 11 of 30 pulls, two hits in about a second; design B loses to Cleave.
      With 22 or more up at 8:00 he has 0.2 to 4.7% left.
    - Lich King 25H, r56: deaths before the first Val'kyrs 66 to 34, 67 of 76 passengers of the first wave live (54 of 77). Its way out
      meets two of its back-outs: 31 dead in phase one (23, out at 14), 21 of them to a Shockwave past the free tank's victim (10, out at 6).
      Later waves are the wall: 252 of 608 Val'kyrs freed, 1.95 a wave with 14 or more damage dealers up, 0.66 with 10 to 13.
  - **247**, 14:26 to 15:04 on `bffe98533`, 330 raids, none lost, 4.0% of the snapshots late (0.25% in 246; pings at p95 109 and 102 ms from
    14:30 to 14:50, 58 after, cause not looked into):

    | Boss | Kills (clean) | Median | Before | Next step |
    |---|---|---|---|---|
    | Flame Leviathan 25 (r11) | 30 (30) | 3:20 | 30, 3:29 | stays |
    | Flame Leviathan 10 (r11) | 30 (30) | 3:31 | 21 of 30, 4:29 | stays; a question to the user below |
    | Mimiron hard mode | 29 (28) | 8:24 | 30, 8:14 | with the simplification session: both Frost Bomb fixes good |
    | Lich King 25N (r57) | 8 (2): A 3, B 2, C 3 | 13:36 | 7 (3) | r59 |
    | Lich King 25H (r57) | 0, he ends at a median 51.0%, at best 41% | - | 0, 51.5%, 44% | r58 `tactics` |
    | Lady Deathwhisper 25H | 30 (29) | 6:06 | 30 (28), 6:07 | - |
    | Blood-Queen 25N / 25H | 30 (30) / 30 (30) | 5:13 / 4:40 | 25H 30 (30), 4:42 | 25N 0:15 before her Berserk: faster |
    | Sartharion 10n | 22 (22): A 8, B 5, C 9 | 6:32 | 28 of 30, twice on 12-25 | 30 more pulls in 249 |
    | Shadron, Vesperon | 30 (30) each | 0:33, 0:19 | 30 each, 0:31, 0:20 | - |

    - Flame Leviathan r11, means a pull: at 25 chased demolishers turn 1.37 times (aim 2) and lose 1.67 stacks in reach (2.6, aim 1.6), 5.8
      Rams (out 7), 0.33 vehicles lost (out 0.6), stuns 38.2 s apart (39.2), dry after a load 4.9% (out 6). At 10 5.39 stacks (aim 4.5),
      past 70 yd 9.6% of the time (aim 7), 3.96 yd/s (aim 3.7). Every change stays. At 10 he still loses 1.67 stacks while chased.
    - Lich King 25N, r57: back out of the sword 61 of 72; hunters 3 of 3, warlocks 6 of 6, holy paladin 1 of 1, restoration druids 0 of 6
      with Cyclone, which r58 takes out. Harvests lost 23 of 84, dead in the drain 12 (flag 8), Vile Spirits stunned by Intimidation 0 (61).
      Spirit Burst takes 10.1 raiders a pull.
    - Lich King 25H, r57, two windows on r56's way out: phase one dead 31, then 10; Shockwaves past the free tank's victim killed 21, then 5.
      So it varies by window, 20 and 13 a window on average, past its back-outs (14, 6). First wave 77 of 84 freed (70 of 76). Later waves the
      same wall: 1.99 of 3 with 14 or more damage dealers up, 0.52 with 10 to 13, 0.02 below; 13.8 raiders a pull dropped past the edge.
    - Lady Deathwhisper: Intimidation goes off, but never on a Deformed Fanatic (0 of its 21 stun lines in 30 pulls). It killed one raider in
      all 30, so nothing to gain there.
    - Sartharion 10n: no commit since 12-25 explains the drop. Every pull with a death before 2:45 was lost, 7 of 7 against 0 of 6 then.
  - **Merged for 247:** Flame Leviathan r11 (444's proposals 3 and 4, 453) `09afb7a39`, Mimiron's two Frost Bomb mistakes `424fa3623`, Lich
    King r57 `fix` at 25N (what loses Harvest Souls inside the sword) `b5283f61e`, Lady Deathwhisper's hunters stunning the Deformed Fanatic
    through their pet `bffe98533` (the check asked for a beast and got the hunter, so it never fired).
  - **248**, 15:05 to 15:42 on `a42696d50`, mod-dungeon-clear `5a469e8`, both pre-pull settings at 1, 360 raids, none lost, 2.6% of the snapshots
    late (pings at p95 90 ms until 15:20, 57 after; as in 247 a camera recording ran in the slow part, but 246 had one too):

    | Boss | Kills (clean) | Median | Before |
    |---|---|---|---|
    | Sindragosa 25H (r44) | 29 (26): A 8, B 8, C 10 clean | 6:20 | 27, 6:15 |
    | Sindragosa 25N (r44) | 30 (30) | 7:30 | 30, 7:25 |
    | XT-002 | 30 (30) | 7:09 | 30, 7:03 |
    | Flame Leviathan 25 / 10 (r11) | 30 (30) / 30 (29) | 3:34 / 3:26 | 3:20 / 3:31 |
    | Patchwerk west, Grobbulus 25n (countdown) | 30 (30) each | 2:18, 1:46 | with the countdown session |
    | Sapphiron 25n, Razuvious 10n, Loatheb 25n, Four Horsemen 25n | 30 (30) each | 2:49, 2:45, 2:55, 2:27 | with the Naxx session |
    | Gluth 10n | 29: A 9, B 10, C 10 | A 4:19, B 1:45, C 1:46 | with the Naxx session |

  - **249**, 15:42 to 16:25 (first pulls 16:01, after the instance reset) on `2a7609eb6`, the pre-pull settings back at their defaults, 220 of 315
    raids, none lost, 0.26% of the snapshots late: cut short with only the Naxx raids left, 30 at a time; their five jobs moved to 250.

    | Boss | Kills (clean) | Median | Before | Next |
    |---|---|---|---|---|
    | Gunship 25H (r4) | 30 (30) | 1:21 | 30, 2:36 | every aim met, r5 `build` (proposal 4) |
    | Gunship 25N (r4) | 30 (30) | 1:16 | 30, 2:02 | the same |
    | Sartharion 10n | 27 (27): A 9, B 10, C 8 | 6:17 | 22 in 247, 28 twice on 12-25 | none: 247 was chance, on the slowest server of the day |
    | Maexxna 25n / 10n | 30 (30) each | 1:30 / 2:00 | 30 each, 1:29 / 1:55 | with the contributions session |
    | Thaddius 25n / 10n | 30 (30) each | 3:56 / 3:07 | 30 each, 3:55 / 3:04 | with the Naxx session |

  - **250**, 16:25 to 16:52 on `1a067e078`, mod-dungeon-clear `ed0f6a8`, both pre-pull settings at 1 (every second raid counts down where the
    row can), 315 raids, none lost, 0.64% of snapshots late (Halion's second job counted the first one's pulls and started none):

    | Boss | Kills (clean) | Median | Before | Next |
    |---|---|---|---|---|
    | Halion 25H (r10) | 8 (8): A 4, B 2, C 2 | 7:45 | 8 (5), 7:51 | no gain (aim 15): r11 `fix`, its table in the polish log |
    | Halion 25N (r10) | 29 (29): C 9 | 4:30 | 30, 4:30 | the same lane |
    | Flame Leviathan 10 (r12, 457) | 30 (30) | 3:16 | 30, 3:27 to 3:32 | the throw while chased stays |
    | Valithria 25H / 25N | 30 (30) each | 4:57 / 5:16 | 30 each, 4:58 / 5:28 | 25N `positions` |
    | Lady Deathwhisper 25N | 30 (30) | 4:13 | 30, 4:10 to 4:13 | none |
    | Shadron 10n | 30 (30) | 0:43 | 5 of 5, 0:44 | none |
    | Heigan 25n / 10n | 30 (30) / 15 (15) | 2:04 / 2:36 | | with the Naxx session |
    | Razuvious 25n, Sapphiron 10n, Gluth 25n | 30, 15, 15, all clean | 2:02, 3:27, 2:18 | | with the Naxx session |

    Halion's countdown: 25H 3 of 15 kills with it, 5 of 15 without; 25N 14 and 15 of 15. Its three small faults go into r11.
  - **251**, 16:52 to 17:18 on `cae373483`, both pre-pull settings at 1, 210 raids, none lost, 2.3% of snapshots late. A second job on one boss and
    build adds no pulls: use the job's `pulls` and `cap`.

    | Boss | Kills (clean) | Median | Before | Next |
    |---|---|---|---|---|
    | Lich King 25H (r58) | 0, he has 50.5% left, best 40% | | 51.0%, best 41% | Bloodlust at wave two works; its changes 2, 4 and 5 out of bounds: r59 |
    | Lich King 25N (r58) | 12 (4): A 5, B 3, C 4 | 12:36 to 13:35 | 7, 7 and 8 | r59 `fix`: phase three, Spirit Burst |
    | Halion 25H (r10 again) | 3 (1) | 8:02 | 8 (8) in 250 | 11 of 60 in all, four back-outs met: r11 `tactics` |
    | Gluth 10n / 25n | 30 (30) each | 1:47 / 1:55 | | with the Naxx session |
    | Thaddius 10n / 25n | 30 (30) each | 3:06 / 3:56 | | with the Naxx session |

    Halion's countdown over both windows: 5 of 32 kills with it, 6 of 28 without, no harm and no gain; its session asks for no more pulls.
  - **252**, 17:18 to 17:47 on `3fdde6d96`, no countdown, 270 raids, none lost, 0.78% of snapshots late:

    | Boss | Kills (clean) | Median | Before | Next |
    |---|---|---|---|---|
    | Gunship 25H / 25N (r5) | 30 (30) each | 1:44 / 1:16 | 30 each, 1:21 / 1:16 | less walking, not faster: its log; the Army question is asked |
    | Algalon | 24: A 10, B 7, C 7 | 6:18 | 29, 6:14; 113 of 120 on r54 | the server: 1.4% late in his pulls, 0.1% in 245; 30 more in 254 |
    | Yogg-Saron alone | 28 | 10:06 | 29, 9:46 | over the user's bar (428) |
    | Anub'arak 25H | 29 (29) | 7:23 | 27, 7:22 | none |
    | Festergut 25N, Blood-Queen 25N | 30 (30) each | 4:14, 5:12 | 30 each, 4:16, 5:12 | none |
    | Valithria 25H, Vesperon 10n | 30 (29), 30 (30) | 5:04, 0:25 | 30, 4:57; new | none |

  - **253**, 17:47 to 18:28 on `547835028`, no countdown, 333 raids, 33 lost to one 3.0 s freeze at 18:11 and pulled again, 2.3% of snapshots late:

    | Boss | Kills (clean) | Median | Before | Next |
    |---|---|---|---|---|
    | Thorim (r77) | 26: A 9, B 9, C 8 | 6:24 | 24 | two outs met (walking 20.6 s, camp deaths 1.63 a pull): taken out, r78 |
    | Sindragosa 25H | 28 (28): B 8 | 6:22 | 29 (26), 6:26 | 57 of 60 on one strategy; its last tomb still falls late |
    | Sindragosa 25N | 30 (30) | 7:29 | 30, 7:34 | none |
    | Lady Deathwhisper 25H | 30 (29) | 5:58 | 30, 6:08 | none |
    | Festergut 25H, Beasts 25H, Flame Leviathan 25 | 30 (30) each | 3:49, 6:34, 3:26 | 30 each, 3:47, 6:36, 3:34 | none |
    | Naxx 25n: Heigan 30, Razuvious, Four Horsemen, Patchwerk, Loatheb 15 each | 90 (90) | 2:08, 2:00, 2:28, 2:13, 2:54 | | the Naxx rewrite is closed (`1ce709b1f`), its raid is one like the others |

    In the freeze Windows most likely did not run the server's core for 2.5 s (the bottlenecks session: two runnable threads whose CPU counters
    stood still, the only case in windows 228 to 253); what held the core is unknown. No boss or bot code points to it.
  - **254**, 18:26 to 18:59 on `cd3671c36`, no countdown, 300 raids, none lost. The PC ran out of memory at about 18:45 (free memory 4.8 GB at
    18:39, 1 MB at 18:45), and the pulls about then came out slower, at up to 4% of snapshots late (2.1% in the whole window):

    | Boss | Kills (clean) | Median | Before | Next |
    |---|---|---|---|---|
    | Lich King 25H (r58 with 461) | 0, he has 47.0% left, best 39% | | 50.5%, best 40% | 461 stays (below); r60 is 463's round one |
    | Gunship 25H / 25N (r5 with 462) | 30 (30) each | 1:42 / 1:16 | 30 each, 1:44 / 1:16 | 462 works, no long second freeze left: r6, 456's proposal 6 |
    | Algalon | 30 (26): A 9, B 9, C 8 | 6:18 | 24, 6:19 | 24 was chance |
    | Mimiron | 28 (26): A 10, B 9, C 9 | 8:15 | 29 (28), 8:24 | none |
    | Iron Assembly, Jaraxxus 25H | 30 (30) each | 4:13, 3:28 | 30 each, 4:15, 3:24 | none |
    | Sartharion 10n | 26 (26): A 10, B 9, C 7 | 6:36 | 27, 6:17 | slower, look again in a window with memory free |
    | Blood-Queen 25H | 30 (30) | 4:43 | 30, 4:39 | none |
    | Blood-Queen 25N | 23 (22): A 8, B 6, C 9 | 5:22 | 30, 5:11 | her Berserk, 0.3 to 2.7% left; no code changed, so most likely the memory: 30 more in 256 |

    461 against window 251, 30 pulls each: with 7 to 9 leftover Val'kyrs up and 14 or more damage dealers alive he loses 144k a second between waves
    (96k; aim 130k). Life Siphon kills 14 with 12 or more alive (10) and 104 in all (70, so the limit of 25 can only mean the first figure).
  - **255**, 19:00 to 19:34 on `b57adc3b1` (the countdown session's waiting places for Marrowgar and Blood-Queen are in it, switched off), no
    countdown, 300 raids, none lost, 1.8% of snapshots late:

    | Boss | Kills (clean) | Median | Before | Next |
    |---|---|---|---|---|
    | Halion 25H (r11), 60 pulls | 3 (3): A 2, B 1 | 7:44 | 11 of 60, 7:48 | about 8% less damage from the first seconds of phase one on: r12 `fix`, its polish log |
    | Halion 25N (r11) | 29 | 4:34 | 29 of 30, 4:30 | none |
    | Thorim (r78) | 27: A 10, B 8, C 9 | 6:25 | 26 | round 76's camp is back: camp deaths 1.00 a pull (1.63), walking 24.8 s |
    | Anub'arak 25H | 27: 9 a design | 7:22 | 30, 7:24 | Nerubian Burrowers kill 3.7 a pull (1.6): 30 more in 257 |
    | Deathwhisper 25N, XT-002, Vezax | 30 (30) each | 4:14, 7:07, 5:03 | 30 each, 4:12, 7:09, 5:09 | none |
    | Sartharion 25n, Festergut 25N | 30 (30) each | 4:00, 4:12 | 30 each, 3:55, 4:13 | none |
  - **256**, 19:48 to 20:30 on `7c35375cf` (mod-dungeon-clear `48971ac`), the countdown on every second raid, 330 raids, none lost, 0.57% of
    snapshots late, lowest free memory 4.7 GB:

    | Boss | Kills (clean) | Median | Before | Next |
    |---|---|---|---|---|
    | Lich King 25H (r59) | 0, he has 49.0% left, best 37% | | 47.0%, best 39% | Shockwaves on the way out: 10 into the raid, 30 dead (out over 7): `fix` |
    | Lich King 25N (r59) | **16** (6): A 6, B 6, C 4 | 13:04 to 13:48 | 12 (4) | r59's aims met, r61's baseline is read (polish log) |
    | Blood-Queen 25H / 25N | 30 / 30 (30) | 4:38 / 5:12 | 30, 4:43 / 23, 5:22 | none: 254's 23 was the memory |
    | Marrowgar 25H / 25N | 30 / 30 | 2:36 / 2:39 | | the countdown session: 31 dead in the first 25 s with it, 1 without; its fix is in 258 |
    | Thaddius 25n / 10n | 30 / 30 | 3:58 / 3:11 | 30 each, 3:56 / 3:06 | none |
    | Kel'Thuzad 25n / 10n | 30 / 30 | 6:30 / 7:51 | | `7e87675aa`: 10n again in 258 |
    | Gluth 25n | 30: A 9 clean | 1:56 | 30, 1:55 | none |
  - **257**, 20:32 to 21:04 on `94687f26f`, countdown on, 210 raids, none lost. The server was slow from 20:36 to 20:46 (5.2% of all snapshots late,
    70-80% in the burst at 20:44): 90 raids needed 13 to 14 cores, and two builds of other sessions and a pb-check ran beside them:

    | Boss | Kills (clean) | Median | Before | Next |
    |---|---|---|---|---|
    | Lich King 25H (r60, r61) | 0, he has **40.0%** left, best 36% | | 49.0%, best 37% | drops in waves 1 to 6 kill 3.6 a pull (8.6), 105k a second in phase two (82k), 15 of 30 reach phase three (1): r60 stays, r62 `fix` |
    | Lich King 25N (r61) | 9 (3): A 2, B 4, C 3 | 12:30 to 13:37 | 16 | not judged: the burst hit the Vile Spirits; 1.69 dead a wave (out over 1.33). Again in 259 |
    | Valithria 25H / 25N (r22) | 30 (30) each | 4:48 / 4:56 | 30, 5:01 / 5:16 | every aim met, no dream failed; zombies kill 30 a 30 kills at 25H (limit 28) |
    | Gunship 25H / 25N (r6) | 30 (30, 29) each | 1:32 / 1:12 | 30, 1:42 / 1:16 | ranged walk 24 and 42 yd more a pull (limit 230), no back-out met; asked whether it stays |
    | Anub'arak 25H | 26: A 8, B 9, C 9 | mean 7:37 | 27, 7:35 | no change: 191 of 210 over seven windows, his Burrowers cost most lost pulls: `fix` |

  - **258**, 21:05 to 21:26 on `0e72df4a2` (mod-dungeon-clear `899fd87`), countdown on, 156 raids, none lost, 1.2% late:

    | Boss | Kills (clean) | Median | Before | Next |
    |---|---|---|---|---|
    | Halion 25H (r12), 36 pulls | **14** (10) | 7:14 to 8:07 | 3 of 60, 11 of 60 before that | 75% at 1:48 (2:16), 47.6% at 4:00; dealers stopped 86 s a pull (out over 60): r13 |
    | Halion 25N (r12) | 29 (28) | 4:34 | 29, 4:34 | none |
    | Council 25H / 25N (r23) | 30 (30) / 30 (29) | 3:12 / 3:17 | 30, 3:24 / 3:20 | landings 0.7 and 1.0 a pull (2.1); 82 of 261 bombs go over 25 yd at 25H (16 of 275), but fewer land: kept |
    | Kel'Thuzad 10n | 30 (30) | 7:48 | 30, 7:51 | none |

    Its second Halion job ran 6 pulls instead of 30: a second row of the same boss needs `"pulls": 2, "cap": 3`. The other 24 play in 259.
  - **Merged for 249:** Gunship r4 (456's 1, 2, 3, 5 and the passenger fix `eda197f8a`) `2a7609eb6`.
  - **Merged for 250:** Halion r10 `fix` `1a067e078` (the clump stays out of the tank's beam gap), Flame Leviathan r12 `5e0b1fe0c`, Halion's
    waiting places `970aebdec`.
  - **Merged for 251:** Lich King r58 `tactics` `cae373483` (455's free tank, the way out, raid cooldowns and Bloodlust for the Val'kyrs), the Naxx
    session's Gluth and Thaddius changes `a514bdf78`.
  - **Merged for 252:** Gunship r5 `build` `3fdde6d96` (456's proposal 4). Its ten home places are ones bots already stood on; of the nine on the
    enemy deck bots stood within 1 yd of two and 1 to 3 yd of the rest, and navprobe does not see ships.
  - **Merged for 253:** Thorim r77 `build` `ce1386170` (459), the Naxx session's `547835028`.
  - **On Custom for 254:** `303bd9296` (462), `cd3671c36` (461).
  - **Merged for 255:** Halion r11 `tactics` `23c6940a5` (its six changes and their limits are in the polish log, the portal spots probed), Thorim
    r78 `bd100f2ff` (r77 taken out).
  - **Razorscale gets no `tactics` lane:** her second flight (2:20) is the whole gap to raids in like gear, and the way round it, the raid on her
    landing spot with Bloodlust at the first landing, was rejected by the user (2026-12-23, "depends too much on gear").
  - **Thorim r77** `positions`: planned, not built. No layout cuts the chains that cross from group to group (28 today, 29 in the best draft
    over 60 pulls): two thirds come around Sif's landings with the camp walking, wherever its homes are. Seven spots would save a camp bot 8 s
    of walking a pull and leave it under two healers 12% of the time (2%). Asked the user. Plan `polish/plans/thorim-r77-positions.md`;
    its reader fix is in: the walk judge knows the Lightning Charge cone.
  - **Merged for 256:** the Naxx session's `2d53e0bd4` (Thaddius, Kel'Thuzad), Lich King r59 `fix` `7a3e69e60` (Defiles carried back, a stone for
    the druid, r58's 2 and 5 out).
  - **256**, both countdown settings on: Lich King 25H and 25N (r59) with a recording, Marrowgar and Blood-Queen 25H and 25N (the countdown session's
    120 pulls), Thaddius and Kel'Thuzad 25n and 10n, Gluth 25n (the Naxx session's 150). Its first build recompiled every file and at the four
    jobs allowed beside a window would have taken over half an hour: stopped at 19:36 and started again at twelve, the raids being over.
  - **Merged for 257:** Gunship r6 `build` `966abcfb7` (456's proposal 6; its landing places on the enemy deck are ones bots stood on), Valithria r22 `positions` `7c35375cf` (portal healers stop 5.5 yd short of a portal, land in an arc, wait past each cloud;
    replayed 5:16 to 4:58 at 25N, 5:01 to 4:53 at 25H). It is in 256's build too, without pulls there. r21's changes 3 and 6 broke their
    limits at 25H (abominations 26 dead per 30 kills against 12, zombies 35 against 28) with 59 of 60 pulls clean: kept, the user told.
    Lich King r60 `build` `9c41f5107` (463's round one; 117 floor points and 50 sight lines probed, all good) and r61 `94687f26f` (465).
  - **257** runs no done boss (270): Deathwhisper, Sartharion and Festergut in 255 were filler on the board's word, the user asked why.
  - **Merged for 258:** Council r23 `fix` `1c3388590` (Bloodlust at 25N was held back by its own area spell hold), the Naxx session's `7e87675aa`
    (Kel'Thuzad), Halion r12 `build` `e188374c7` (464's 1, 3 and 4, round 11's lost damage back; no new places), the countdown session's
    `dd2ba5297` with mod-dungeon-clear `899fd87`.
  - **259**, 21:26 to 21:54 on `0e72df4a2`, the countdown on every second raid, 264 raids, none lost, 1.0% late, lowest free memory 13.3 GB:

    | Boss | Kills (clean) | Median | Before | Next |
    |---|---|---|---|---|
    | Lich King 25N (r61) | **17** (10): A 7, B 5, C 5 | 12:28 to 12:55 | 9 on the slow server, 16 | 1.03 dead to Spirit Bursts a wave (out over 1.33), 79k a second in phase three (70k): r61 stays |
    | Halion 25H (r12), the other 24 | 9: A 5, B 3, C 1 | 7:27 to 7:50 | | **23 of 60** (17 clean) with 258: A 11, B 7, C 5; r11 3 of 60 |
    | Hodir, Ignis, Loatheb 25N | 30 (30) each | 2:38, 2:36, 2:55 | | the countdown session reads them |
    | Rotface 25H / 25N | 30 (30) each | 3:38 / 3:54 | | the same |
    | Marrowgar, Blood-Queen 25H | 30 (30) each | 2:35, 4:39 | | the same |

  - **Merged for 260:** Lich King r62 `3f392d3a3` (the raid walks out of Frostmourne's bombs by their landing time; warlocks keep Shadowfury for the
    way out to the first winter; r59 and r60 stay). No new places. Its question waits for 260: may the free tank, due to leave for the first
    winter, let its own Shambling's running Shockwave cast end first (1.25 s)? Only if more than 2 stay unstopped.
  - **260**, 21:58 to 22:21 on `3f392d3a3`, the countdown on in every raid, 90 raids, none lost, lowest free memory 15.3 GB:

    | Boss | Kills (clean) | Median | Before | Next |
    |---|---|---|---|---|
    | Lich King 25H (r62) | 0: 44% left, best 35%, 7 under 40% | | 40%, best 36%, 13 under 40% (257) | 6 pulls end before 7:00 (2), 12.7 dead by minute eight (5.8): r64 finds out why |
    | Lich King 25N (r62) | 15 (6): A 5, B 4, C 6 | 12:52 to 13:21 | 17, 12:28 to 12:55 | read with r62's aims |
    | Sartharion 10N | 26 (25): A 10, B 8, C 8 | 6:28 | 26 | every design at 8 of 10; three of the four lost pulls with two drakes up. Ask to close |

  - **Merged for 261:** Lich King r63 `daadfde6a` (467), Sindragosa r45 `2aad9b056` (every air tomb gets its bots at once; the swap taunt comes from
    1.5 yd and no longer turns a breath). No new places in either.
  - **261**, 22:26 to 22:58 on `2aad9b056`, 120 raids, none lost, lowest free memory 11.6 GB, recordings of both at 25H:

    | Boss | Kills (clean) | Median | Before | Next |
    |---|---|---|---|---|
    | Lich King 25H (r62, r63) | 0: 40% left, best 31%, 14 under 40% | | 44%, 35%, 7 (260); 40%, 36%, 13 (257) | r64; a second sample in 263 |
    | Lich King 25N | 15 (9): A 6, B 3, C 6 | 12:21 to 12:53 | 15 | - |
    | Sindragosa 25H (r45) | 30 (30) | 6:13 to 6:19 | 28 | done rule met: ask to close |
    | Sindragosa 25N (r45) | 30 (30) | 7:19 to 7:24 | 30 | the same |

    - *r45 stays whole, every aim met.* Air phases with a tomb over 20% at the 4th blast 10 of 60 at 25H and 9 of 86 at 25N, the last tomb 2.0 and
      2.4 s after it, 318 of 359 and 369 of 430 tombs worn, no breath turned by a swap taunt.
    - *r62's bombs stay:* Spirit Bomb dead a sword trip 4.5 and 1.8 (16.1), two blasts within 2 s 3 and 6%, Wicked Spirits 0.6 and 0.5 a trip (260, 261).
    - *r62's Shadowfury hold looks harmful at 25H:* the free tank dead before phase two in 6 and 4 of 30 pulls (1; out over 4), ready on the way out in
      23 of 29 and 19 of 29 (aim 24), 5 and 7 Shockwaves into the raid there (aim 2, out over 5), 11 and 14 dead to them. Harmless at 25N. r64 decides.
    - *r63 kept for one more window, then judged:* members with neither cover 4.8 to 1.7 an Infest (aim 1.5), but 122 Infest deaths in phase two with 12 or more
      alive (185 in 260 without it, 96 in 257; aim 60, out over 85) and 35% mana at its end. Two thirds of these dead were under 60% health when it
      landed (61 of 94; 80 of 119 in 260; 54 of 73 in 257), so a later round tops up hurt raiders before each Infest.
  - **262**, 22:57 to 23:03 on `e0a6bebbe`, for the countdown session: Hodir 25N 30 of 30, all clean, 2:39 (2:38).
  - **Before 263:** the core and all modules recompiled for the core's `d18ccc150` (`LoadLocales`, off here) and the trace recorder's `e167a7c91`, both by the
    simulation session with the user's yes there, as was MySQL's cache of 16 GB instead of 32 (23:21).
  - **Merged for 263:** Halion r13 `0da2d59b4` (464's proposal 5: Heroism once a tank has held him for 5 s; hunters keep Misdirection for a landing and
    his tank pulls the Inferno from range; no new places), the countdown session's `f293774de` with mod-dungeon-clear `3fec334` (waiting places at 14 more
    bosses).
  - **263**, 23:40 to 00:11 on `f293774de`, 120 raids, no freeze, server stopped at 00:15 for the PC: Halion 25H 60 and 25N 30 (r13), Lich King 25H 30 (r63 again, a second
    sample), 225 countdown pulls the user approved in the countdown session, 15 each at 25N: Kologarn, Iron Assembly, Sartharion, Tenebron, Shadron,
    Vesperon, Baltharus, Saviana, Anub'Rekhan, Faerlina, Maexxna, Heigan, Four Horsemen, Sapphiron, Malygos (speed kill off). Its analysis is theirs.

    | Boss | Kills (clean) | Median | Before |
    |---|---|---|---|
    | Halion 25H (r13) | 22 of 60 (19): A 8, B 8, C 6 of 20 | 7:28 | 23 of 60 |
    | Halion 25N (r13) | 30 (30) | 4:30 | 29, 4:34 |
    | Lich King 25H (r63) | 0: 41.5% left, best 23%, 11 under 40% | | 40%, 31%, 14 (261) |
    | The 15 countdown bosses | 15 of 15 each, Malygos 14 | | |

    - *Halion r13 stays whole, but kills did not rise.* Met: 75% before the third meteor 57 of 60 (17; aim 48), 75% at 1:39 (1:49), late Infernos 2%
      (20; aim 6), stops outside 73 s (81), nobody of 57 Ember tanks dead, his tank inside late 2 of 60 (20). Just missed: both hunters 10k+ at a
      landing 72% (48; aim 75), the tank's ranged pull 78% (17; aim 80). Missed: 17 waves kill three or more (23; aim 10).
    - *What loses now:* his tank dies within 4 s from 60% or more with the raid up in 24 of 60 pulls (11 of 30), 43 Cleave deaths while a tank
      holds him, 2.13 raid deaths a minute in phase three, and C runs into the Berserk (10 of its 15 pulls without a clean kill), 0.4 to 3.5% left at 8:00.
    - *Lich King r63 covers the raid but saves nobody:* members with neither cover 2.0 an Infest (1.7 in 261, 4.8 without it), yet 152 Infest deaths in phase
      two with 12 or more alive (122 in 261; without it 185 in 260, 96 in 257; aim 60, out over 85). Healers' mana at
      its end 32% (35; 36 without it). Over its limit twice, but 467 is the user's: asked, with the advice to keep it until a round tops up hurt raiders.
  - **264**, 2026-12-28 13:22 to 13:52 on `a3b22a94c`, `3fec334`, `d18ccc150` (the user: "let's continue", "let other sessions know as well"), 120 raids, no
    freeze, p95 gap 319 ms, a recording of the Lich King at 25H:

    | Boss | Kills (clean) | Median | Before |
    |---|---|---|---|
    | Lich King 25H (r64) | 0: 39% left, best 33%, 18 under 40% | | 41.5%, 23%, 11 (263); 40%, 31%, 14 (261) |
    | Lich King 25N (r64) | 20 (9): A 6, B 6, C 8 | 11:59 to 13:01 | 15 (9) |
    | Heigan, Sartharion 25N, countdown | 30 each | 2:01, 3:58 | 15 of 15 each |
    | Iron Assembly 25N, countdown | 15 of 15 | 4:14 | 15 of 15 |

    - *r64 stays whole, no limit broken:* 134k/s on him with 13 or more siphoners up (72; aim 130), Life Siphon dead with 12 or more alive 8 (out over 25),
      Shadowfury ready 21 of 30 (aim 18), Shriek dead in the second Quake's first 4 s 1 in 21 pulls, strike deaths in phase two 3, the free tank dead before
      phase two 4 of 30 (out over 4: the one to watch). Phase two: 126k/s on him (108, 114), Infest deaths with 12 or more alive 91 (152, 122).
    - *What costs most now at 25H:* 172 of 493 die in 26 sword trips, 112 to Spirit Bombs (r66 is that); 50 deaths before the first Val'kyr wave, in 14 pulls;
      drops 3.3 a pull.
    - *New, for the round with 470's 3 and 4:* 16 die in the second winter's storm in its first 8 s, in 6 of 22 pulls, 13 of them casters or healers. They stand 7 to 10 yd from
      C when he turns at 40%, start at 1 to 2.5 s and are still inside at the first ticks from 4.2 s on. Idea: from 41% on ranged and healers
      already stand 28 to 30 yd out on their winter bearing, in reach of him. Script `window264/ana/w2.py`, `w2b.py`.
    - *The recording's wipe* (a leftover Shambling's Shockwave, 169k a hit, 13 dead in the first Val'kyr wave) is rare: leftovers reach phase two in 2 of 30
      pulls and killed 3. No fix of its own.
    - *Countdown, read by its session:* Iron Assembly and Heigan fine; Sartharion turns on a dealer at 8 to 13 s in 7 of 10 pulls with a warrior tank and
      the death knight took him in 2 of 20. Fix on `raid-waiting-places` (`18c9bb5a7`), its merge and new pulls wait for the user there.
  - **After 264, on its server** (the user's yes in the Malygos session, "Raid strategy simplification", for its rounds, merges and pulls): 30 Malygos at 25N and 30 at 10N with
    the speed kill off, then 10 raids with pmon with it off and, after a restart, 10 with it on. Its reading is theirs; it asks before it merges.
  - Both pmon runs of it were void: the runner counts valid pulls of the same head from before (give the row `"pulls": 2, "cap": 3`), a report folder that holds a
    report is refused, and SOAP times out right after "server ready".
  - **265**, 2026-12-28 14:21 to 14:52 on `1831815cc`, 120 raids, no freeze, p95 gap 311 ms, recordings of both at 25H:

    | Boss | Kills (clean) | Median | Before |
    |---|---|---|---|
    | Lich King 25H (r66) | 0: 39% left, best 21%, 17 under 40% | | 39%, 33%, 18 (264) |
    | Lich King 25N (r66) | 18 (9): A 4, B 7, C 7 | 12:23 to 12:30 | 20 (9) |
    | Putricide 25H (r42) | 27 (27): A 10, B 7, C 10 | 6:19 | 28, 6:57 (231) |
    | Putricide 25N (r42) | 30 (30) | 6:37 | 30, 7:06 (233) |

    - *LK r66 stays, the sword is solved:* trips entered with 15 or more and nobody dead at the return 24 of 26 (9 of 12; aim 8 in 10), 0.2 dead a trip, in at 90%
      health; dead in the sword 56 of 670 (172 of 493); 13 raised inside, none dead again; nobody under Z 1049 or past 28 yd. No warlock of wave one called for want of a
      circle (12 of 12). Second Quake 3 dead in its first 4 s in 20 pulls. The free tank dead before phase two 3 of 30. His own Shockwave went into the raid
      once on the way out, 13 dead.
    - *So 470's proposal 5 is due* (Bloodlust at the pull and past 10:05), after round 67.
    - *What costs most now at 25H:* drops 3.3 a pull (same), Infest with 12 or more alive 87 dead, 66 deaths before the first Val'kyr wave in 10 of 29 pulls, Vile
      Spirits 64 dead in 46 waves (13 in 15: more pulls live to see them; soaked by nobody 10), Ice Bursts 20, second winter 2.5 (3.6).
    - *Putricide r42:* casts on a stand walk melee 0.60 (0.08; aim 0.30), ranged 0.31 (0.01; 0.15), steps away from him 85 s (142; aim 90), melee walk P2/P3 170/111 yd a
      minute (181/122). *One limit broken:* 9 dead to Unbound Plague (1; out at 5). Seven are carriers who held it 13 to 21 s, five of them because the walk to the
      receiver took 5 to 9 s; median hold and walk are as before, walks over 6 s 14 of 389 (8 of 441). Six are ranged, so it need not be the melee's
      change. Round 43 finds the cause before anything goes back; with it the Expunged Gas wipes of B (13 of the first 18 dead in its 3 wipes).
  - **266**, 2026-12-28 15:10 to 15:31 on `cc967baf5`, 90 raids, no freeze, p95 gap 311 ms, 10 Malygos timing raids with the speed kill on before it (all valid):

    | Boss | Kills (clean) | Median | Before |
    |---|---|---|---|
    | Halion 25H (r14) | 21 of 60 (21): A 8, B 6, C 7 of 20 | 7:14 | 22 of 60, 7:28 (263) |
    | Halion 25N (r14) | 30 (29) | 4:28 | 30, 4:30 (263) |
    | Sartharion 25N, countdown | 30 (30) | 3:56 | |

    - *Halion r14, two limits broken.* Killed by his swings in the first 20 s after 50%: 16 (11; aim 3, out at 11). No other tank takes him there any more (22 pulls), but
      a damage dealer has him in 30 pulls (18). A dragon at step 7 or higher 19.9% of phase three (9.3; out over 10), the first tank dead at such a step in 10
      of 41 (6 of 37; out over 12).
    - *The rest of r14 stays:* outside dealers stand still 9 s a pull (73; aim 55), inside 4 s (0; out over 20), no other tank takes him at the pull (8), Cleave dead
      36 (43; aim 20) and 7 on a walk (24; aim 5), 4 long stays in the own patch with 5 dead (29, 17), outside tank dead within 25 s of 50% in 3 of 60. Raid deaths a
      minute in phase three 2.54 (2.77). Every failed pull ends in the Berserk after tank and raid deaths, a raid that stays whole kills him by 7:48 at the latest.
    - *Sartharion, read by its session:* a paladin tank keeps him 20 of 20, a warrior lost him to a frost mage's Deep Freeze in 2 of 10. Its next fix waits for the user there.
  - **267**, 2026-12-28 16:11 to 16:39 on `2ec4d1f28`, 90 raids, no freeze, p95 gap 330 ms, 10 Malygos timing raids with the speed kill off before it (all valid), recording of the
    Lich King at 25H:

    | Boss | Kills (clean) | Median | Before |
    |---|---|---|---|
    | Yogg-Saron, no Keeper (r6) | 25: A 9, B 8, C 8 | 10:04 | 28 |
    | Yogg-Saron, Freya (r6) | 26: A 9, B 7, C 10 | 9:45 | 28 |
    | Lich King 25H (r67) | 0: 39% left, best 16%, 18 under 40% | | 39%, 21%, 17 (265) |
    | Lich King 25N (r67) | 20 (4): A 7, B 6, C 7 | 11:42 to 12:50 | 18 (9) |

    - *Yogg r6 stays, no limit crossed* (no Keeper / Freya): dodges on the platform a median 283 / 229 s (417 / 361; aim under 300 / 270), Malady jumps 2.6 / 2.7 a pull
      (3.8), portals over 2 s late 4.4 / 4.0 (4.7 / 3.9). Hit by a Death Ray 17 / 21 (11 / 13, out over 22): the one to watch, so 30 more of both on the same code.
    - *LK r67, half of it works.* Between two trips ranged walk 26% (33; aim 30), melee 43% (47). Into the spirits by the Quake 6.3M (5.8; aim 8M). Spirit Bursts 3.5 dead a clean window, 3.6
      in 265 counted the same way.
    - *What it did not mend or made worse:* the second storm's first 8 s 17 dead in 23 winters (20; aim 3): in 5 pulls traced 6 of 14 stood still 4.6 s or longer although told to go, the
      other 8 ran at once, most from the far side through the middle, without boots. Ice Bursts there 41 dead (13), 42 of 184 spheres burst (18 of 160), the two shooters are too few or badly
      placed. At 25N Spirit Bursts 321 dead, 1.24 a wave (248, 1.03; out over 1.5), hits on three or more at once 344 (174): the new camp beside the middle is the suspect. r69 looks into all three.
    - *Fewer Infest deaths at 25H,* phase one 3 (22), phase two 0.59 a minute (0.85); no change of r67 explains it yet.
  - **268**, 2026-12-28 17:20 to 18:01 on `5149ee4bc` (the contributions session's shared raid fix, no fault), 180 raids, no freeze, p95 gap 313 ms, 10 Malygos timing raids before it,
    recordings of both ICC bosses at 25H:

    | Boss | Kills (clean) | Median | Before |
    |---|---|---|---|
    | Malygos 25N, his rebuild's round 1, speed kill off | 30 (30) | 6:10 to 6:16 | |
    | Malygos 10N, the same | 23: A 8, B 8, C 7 | 7:48 | 23, 7:37 |
    | Professor Putricide 25H (r43) | 29: A 10, B 9, C 10 | 6:14 | 27 |
    | Professor Putricide 25N (r43) | 29: A 10, B 10, C 9 | 6:34 | 30 |
    | Lich King 25H (r68) | 0: 40% left, best 17%, 11 under 40% | | 39%, 16%, 18 (267) |
    | Lich King 25N (r68) | 20 (1): A 7, B 5, C 8 | 12:45 to 12:58 | 20 (4) |

    - *Putricide r43 stays:* plague passes over 5 s 4 of 436 (20 of 389; aim 6), 4 plague deaths (9; out over 5), no blast on a kiter (2), eruptions on nine or fewer 107 of 372 (same). One heroic
      pull lost to gas at 4:48. What is left is walking, up to 44 s of a kill: r44 `positions`.
    - *Lich King r68, two Bloodlusts: go back to one in the second Val'kyr wave (460).* The later one works, he loses 5.7% in a first window with it, 3.6% without in 267. But only 8 of 30 pulls
      had one, the first at the pull brought phase two 2 s earlier, and phase two now deals 115k a second (130k): second winters begun with 20 or more alive 13 (19 in 267, 17 in 265; the study's
      back-out is fewer), dead to phase two's Infests 114 (64, 87; out over 110), most from its twelfth on. Dead in the second full wave 0.88, over the limit of 0.75, but 267 with the old rule had
      1.08, so that limit rested on a lucky base.
    - *Its lift of weak raiders before Infest stays for one more judgement:* 142 given a healer, 18 still under 60% at the hit (aim 15; 29 in 265, 11 in 267 without it). Its limit (110) broke, but
      longer phases two explain that. Judge it again with one Bloodlust.
    - *25N:* Spirit Bursts 1.45 dead a wave (1.24 in 267, 1.03 before r67; out over 1.5): r69 has it.
  - **269**, 18:04 to 18:42, a restart of 268's build with the speed kill on: 10 timing raids, then Malygos 25N 30 of 30, median 4:26 (A 4:22, B 4:37, C 4:44). Yogg-Saron r6 again: no Keeper
    27 (9 each), 10:09; Freya 29 (A 10, B 9, C 10), 9:43. With 267 that is 52 and 57 of 60 (the run log has two of 267's Freya pulls as kills whose traces end in `reset`).
  - **270**, 18:41 to 19:15 on `ec1f000a6`, speed kill off, 150 raids, no freeze, p95 gap 310 ms, 10 Malygos timing raids before it:

    | Boss | Kills (clean) | Median | Before |
    |---|---|---|---|
    | Malygos 25N, his rebuild's round 2 (`70e2e8723`) | 30 (30) | 5:56 and 6:09 | 30 |
    | Malygos 10N, the same | 28: A 10, B 9, C 9 | 7:51 | 23, 7:48 |
    | Halion 25H (r15), 60 pulls | 19 (16): A 10, B 4, C 5 of 20 | 7:15 | 21, 7:14 |
    | Halion 25N (r15) | 30 (30) | 4:24 | 30, 4:28 |

    - *Halion r15 stays, kills flat for the fourth round (23, 22, 21, 19 of 60).* Killed by his swings in the 20 s after 50%: 5 (16; aim 6). A dealer had him in 10 pulls in the first 7 s (20), 16 in
      the first 20 s (30); dealers leave at 4.9 s (3.6); 13 ticks of 45k just after (20; aim 4); Righteous Defense 19 times. Step 7 or higher 12.8% of phase three (19.9; aim 7, limit 10):
      the limit is missed, but going back would bring the 19.9 again; first tank dead there 10 of 44 (10 of 41). Embers 1.40 (1.37), Infernos on three or more 40 (40).
    - *Worse:* Cleave under a tank 49 dead (36), 18 of them on a walk past his mouth (7), and a tank gone from 60% or more within 4 s 38 times before 8:00 (31). The scoreboard asks for `tactics`.
  - **271**, 19:26 to 19:56 on `3877c84c9`, speed kill on, 150 raids, no freeze, p95 gap 318 ms, 10 Malygos timing raids before it:

    | Boss | Kills (clean) | Median | Before |
    |---|---|---|---|
    | Malygos 25N, speed kill, his rebuild's round 3 (`8e31f5fac`) | 30 (30) | 4:28 and 4:25 | 30, 4:26 |
    | Yogg-Saron, no Keeper (r7, `5b43255d2`) | 26: A 10, B 8, C 8 | 10:02 | 25 and 27 |
    | Yogg-Saron, Freya (r7) | 30 (30) | 9:48 | 28 and 29 |
    | Lich King 25H (r69 `1219911d2`, r70 `e9d9aac10`) | 0; under 40% in 19, best 12% | his health at the end 39% | 0; 11, best 17%; 40% |
    | Lich King 25N (the same) | 19 (11): A 7, B 4, C 8 | 13:17, 12:40, 12:36 (A, B, C) | 20 (1); 12:58, 12:45, 12:58 |

    - *Yogg-Saron r7 stays,* every aim met with and without Freya: nobody hits a mercenary, no ray on a link walk, 15 and 3 raiders hit by a ray (17, 21), 3.6 and 3.1 late into a portal
      (4.4, 4.0), the first tank dead before him in 5 pulls (8). The four lost pulls ended at 3.9 to 5.9%.
    - *Lich King r69 stays.* 25H, second winter: 5 dead in the storm's first 8 s (17), 13 hit three times or more (66), 20 of 175 spheres burst (42 of 184), 18 dead to Ice Burst (41; aim 15), 1 in a
      puddle (4), 2.7 dead each (3.9), Soul Shriek 17 (17). Into Raging Spirits 5.8M (6.3; out under 5.8): at the limit. 25N, Vile Spirits: 161 bursts on three or more (344), 1.08 dead a wave
      (1.24), 76% of the bursts on a tank (54). With 5 dead in the storm, r69's question about 440's edge stand is not asked.
    - *Lich King r70 stays, and r68's lift with it.* Bloodlust in the second wave in 25 of the 28 that reach it, dead to Infest in phase two 75 (114; out over 87), 127k a second there (115k), second
      winters begun with 20 or more alive 16 (13; aim 19).
    - *Dearest left at 25H:* 102 dead to Spirit Bursts between two trips, his tank dead with the raid up 16 times in 7 of 21 pulls: r72.
  - **272**, 19:56 to 20:24 on `d6ac4f7ee`, speed kill off, 240 raids, no freeze, p95 gap 371 ms (two capped builds of other sessions beside it):

    | Boss | Kills (clean) | Median | Before |
    |---|---|---|---|
    | Malygos 25N, round 3 | 30 (30) | 6:10 | 30, 5:56 and 6:09 |
    | Malygos 10N, round 3 | 29: A 10, B 10, C 9 | 7:49 | 28, 7:51 |
    | Yogg-Saron, no Keeper (r7 again) | 25: A 9, B 7, C 9 | 10:15 | 26, 10:02 |
    | Thorim (r78 again) | 28 (28): A 10, B 8, C 10 | 6:13 | 27 |
    | Blood-Queen 25H, 25N | 30 (30), 30 (30) | 4:40, 5:12 | 30, 30 |
    | Rotface 25H, 25N | 30 (30), 30 (30) | 3:34, 3:55 | 30, 30 |
  - **273**, 20:25 to 20:47 on `bdce08680`, speed kill off, 90 raids, no freeze, p95 gap 318 ms: the Lich King's r71, 25H 0 kills (best 15%, median 37.5%), 25N 17 (A 6, B 5, C 6);
    30 Sartharion pulls (os2, 5, 8 ... 29, a warrior as main tank, 3 each) for the countdown session's warrior fix (`5011a0c7c`): 30 (30), 3:58, judged fine by it.
  - **274:** speed kill on, Malygos' round 4 (`c534348a3`) 30 at 25N. It changes shared raid code: the "a tank has held him for 3 or 5 s" timer behind the hold on cooldowns runs once a tick, so a
    cooldown can wait up to 5 s longer after a boss leaves its tank. Beside it the Lich King's r71 30 a size and Halion's r15 60 at 25H again, to compare with 273 and 270. 20:54 to 21:17,
    p95 gap 321 ms: Malygos 30 (30), 4:22; Halion 27 (24), 7:09, 19 and 7:15 before, so the later cooldowns cost nothing; the Lich King 25H 0 (best 16%, median 39%), 25N 15 (A 7, B 1, C 7).
  - **275**, 21:21 to 21:44 on `ec5f27c32` (the druid's Rebirth change of the contributions session), speed kill off, 120 raids, p95 gap 312 ms: Malygos' round 4 at 25N 30 (30), 6:00;
    Halion r16 25H 27 (23: A 11, B 6, C 6), 7:22, 25N 30 (30), 4:32. 32 times a druid left its form for Rebirth, 31 were back in it, a median 1.5 s later, the last died first.
  - **276**, 21:48 to 22:20 on `fa6d0178e`, speed kill off, 90 raids, p95 gap 312 ms: 10 Malygos timing raids at 25N with pmon alone on the server, then the Lich King's r72 without r71, 25H 0
    (best 14%, median 39%), 25N 19 (A 6, B 5, C 8; 15 to 17 with r71); Malygos' round 4 at 10N 28, 8:00.
  - **277**, 22:26 to 22:33 on the same build, speed kill on: only the other 10 Malygos timing raids, all kills (`build-toc-wt/perf/_pmon/eoe-after4/speed`).
  - **278**, 23:18 to 23:45 on `41d2fb10d`, speed kill off, p95 gap 353 ms: the Lich King's r72 with 472's core fix, 25H 0 (best 14%, median 39.5%), 25N 21 (A 10, B 7, C 4); Halion r17
    25H 27 of 60 (25 clean: A 10, B 8, C 9), 7:26, 27 before too, 25N 30 (30), 4:36.
  - **279**, 23:49 to 00:13 on `215921d2f`, 60 raids, p95 gap 314 ms: only the Lich King's r73. 25H **1 kill, his first** (`icch29`, design B, 16:14, 1:14 past the Berserk, 33 deaths), median
    29% left, 19 of 30 under 40%; 25N 19 (A 6, B 5, C 8). r73 stays (its log).
  - **280**, 00:30 to 00:52 on `ded1e7e6a` (`rr/eoe`, which keeps healers without a target in combat mode in every raid, and the Lich King's r74), speed kill off, 90 raids, cut short because the PC
    went off at 01:00: Malygos 10N 29, 8:02 (his session wants 7:50), 25N 29, 6:09; Halion r17 25H 14 of 30 (A 8, B 2, C 4), 7:26, so the healer rule costs him nothing.
  - **281, first in the next session,** the same build, speed kill on: Malygos 30 at 25N, the Lich King's r74 30 a size with a 25H recording, Halion r17 30 more at 25H. Ready in the scratchpad's
    `window281/` (`start.sh`, `rec.sh`). Tell the Malygos session before and after; it builds its test server after it.
  - **472's core fix works** (277 and before without it): the second winter's first Raging Spirit came 1.0 to 1.7 s after its cast in all 52 pulls of 278, on the platform; without it 47 of 49 were
    late. Nobody falls. It is one uncommitted line in the core's working tree. The contributions session reported it on AzerothCore's #29058.
  - **The Lich King's r71 is out** (`fa6d0178e`, 471's own limit): Infest killed 45 and 36 of the seven at 25H, 27 before. 276 without it: 45 too, so that limit was chance. It stays out, since
    standing apart costs a hunter, mage or warlock 0.8k of 17.2k damage a second.
  - **Merged:** a pull's trace ends only when its own boss resets (`d6ac4f7ee`). Putricide's walks home count as needed (`bb5091a02`); his r44 `positions` found no layout that saves clear walking.
    Known, not built: Auriaya's `BelowFloor` teleports everybody under z 410 once she fights, a raid in Yogg-Saron's room too.
  - **Lanes merged:** Halion r16 (`36609c68a`, plan `polish/plans/halion-r16-tactics.md`: inside dealers ease off from outside step 6, Curse of Weakness), Lich King r72 (`0ef28c485`: the Defile
    at the return from his sword lands off the raid's way), Halion r17 (`41d2fb10d`: one outside healer stands while the other crosses under a meteor), Lich King r73 (`215921d2f`: 472's
    proposals 2 to 4), r74 (`f1305a8f3`: 5 and 6). None runs. **Next:** Halion: first why 11 healers died to meteors (r17's limit is 7, its log), then `tactics` (three rounds at 27 of 60); 472's proposal 7 once 281 meets proposal 2's limit, 279 just missed it.
  - **Questions to the user:** each raid healer of the Lich King heals a different member after an Infest, nearest to 90% first (asked at 18:45, recommended); Halion's design B with the paladin
    outside and the warrior inside; closing the bosses that win every pull; committing the core's floor line.
- Seen in passing by the docs audit session's "Silent failures" list (2026-12-25): a ranged bot under the
  floor for 96 s on the Council's trash at (4532, 2736), an Algalon tank at z 332 for 26 s on a
  constellation kite at (1602, -279), Halion's note `hal.burstlet` flipping every tick.
- For the lower gear, probed 2026-12-25, the `uld` (not 7, 13 and 15, whose templates disagree with
  their characters), `toc` and `os` rosters stand at tier 16, 16 and 14. Put them back to 14, 15
  and 13 once 421 is judged (`tier` line of the template, then `.dc test roster create <pool>`).
**Window 218** (`24171ceaa`, 2026-12-24 to 25), against window 217 for the Lich King. Freezes
of 2-10 s spoiled most of it, 23:40-23:51 and 00:07-00:22. Most likely the recording client, as
in window 219 (2026-12-25, 10:11-10:14): each message of its MultiBot addon ran a database
query per online bot on the main thread, and its logins here were 23:37, 23:51, 00:06:58 and
00:20. Fixed in `57ec350cd`: the camera's addons from the next recording, the query from the
next build; until then a player logged in with MultiBot freezes the raids too. Window 219 ran
clean beside two lanes' compile checks and the runner's reports.
- The Lich King r43, 25H, 16 valid pulls: 0 kills, best 63% (55%), median 68% (65%), 12 of 16
  reach the first winter (28 of 28). Four wipes in phase one: the free tank dies first, then a
  Shockwave or the ghouls take the raid, the main tank last. The free tank's Shamblings hit
  the raid with a Shockwave in 3. Deaths to spirits 26 and Ice Burst 38 in 12 first winters; over
  every pull, spoiled ones too, Soul Shriek 334 (57) and spirit melee 187 (65). First suspect
  414 b (the free tank takes Shamblings before spirits), then 28 yd for spheres; unproven.
- Its aims at 25H (25N, 23 valid pulls): first waves freeing one Val'kyr 5 of 11, two 1 of 11
  (first wave freed 44 of 57); dealers on the same one 96% (100%); over the edge 4.5 a pull
  (6.7); main tank lost in phase two 3 of 12 (3 of 22); heal under way there 52% (54%), up from
  43% (45%); leftover Shamblings kill 18 (16). **Back-outs met:** Infest 7.4 deaths a pull
  (over 5.9), paladin mana 14% at phase two's end (under 20%), first wave at 25N 77% (under
  89%). 25N: 0 kills, best 39% (32%), median 47% (44%).
- Sindragosa r34 (against window 215), 25H, 10 valid: 5 kills (10 of 30). A tank dead in one
  burst in 2 pulls (12 of 30; aim 5), heal under way at 38% of swings and 58% of breaths (30,
  23; aim 60), needless dodges 3.2 a pull (19.8; aim 5-8), Backlash on others 9.3 (11.4; aim 7-8).
  No back-out met. 25N, 24 valid: 23 kills, one wipe at 62% not looked into.
- Putricide r38, 25H, 23 valid: 9 kills (10 of 30), the closest wipe at 0.2%. 25N, 5 valid: 4 kills.
  His lines in the polish log are not read yet.
- Thorim r73, repeated from 00:41 with 30 raids, no freeze, 30 valid: 21 hard kills (42 of 60;
  aim 24), a tank dead in one burst in 16 (33 of 60; aim 8), heal under way at 43% (33; aim
  60). No back-out met: mana 50 and 33%, raid deaths 0.77 a minute. The heals ahead land
  but do not stop the bursts: 4 hits in 3.0 s for 77k.

**Window 217** (`9bf26f496`, 2026-12-24), against window 216. World ticks of 2-5 s from
18:47 to 18:54 spoiled the first round, so every pool was pulled again (28 of 30 valid at
25H, 30 at 25N, 30 Malygos). Not the build: 85 raids ran without one afterwards.
- The Lich King r42, 25H: 0 kills, best 55% (52%), median 65% (67%). **No main tank death in
  phase one** in 58 valid pulls (6 of 32 at 25H before) and one free tank death. All 28 reach
  phase two (31 of 32). Deaths a pull: phase one 0.3 (2.1), first winter 3.0 (4.0). A cast heal
  is under way at 70% of his hits (43%; aim 75%), no save on top of another (110 of 403),
  paladin mana 47% at its end, lowest 12% (3 of 58 under 25%). No back-out met.
- 25N: 0 kills, best 32% (29%), median 44% (41%), 8 reach phase three (13), within the spread.
- **Phase two is the wall now.** At 25H he loses 5% in its median 180 s, 2.3% in the first
  minute with 14-17 damage dealers alive and a Val'kyr up in nearly every sample. The tank
  is dead within 5 s of his first swing in 7 of 28 (10 of 31).
- Malygos 25N, speed kill off: 29 of 30, all kills clean, median 6:24 (28, 6:46). Kept.

**Window 216** (`d0bdaba21`, 2026-12-24) is done, 30 pulls each, against window 215:
- The Lich King r41, 25H: 0 kills, best 52% (61%), median 67% left (69%), 26 of 30 reach
  the first winter and 23 phase two. Deaths in phase one 68 (151), in the first winter 123
  (283). Main tank lost in phase one in 6 of the 32 pulls with the recording's two (r42's
  aim: 3 of 30). r41's aims: Shockwave and Pain and Suffering deaths there 7 (58);
  spirits 56 (aim 44) and Ice Burst 53 (aim 33) missed.
- 25N: 0 kills, best 29% (38%), median 41% (53%), 13 reach phase three (8). First winter
  deaths 67 (141), spirits 38 (aim 50).
- `412 redirects` passes 27 of 31 at 25H and 27 of 30 at 25N.
- **Phase two opens on the main tank** (25H, 31 pulls): his swings come 1.6 s apart, 40-88k
  each, and in 10 pulls the tank is dead within 5 s of the first one, 7 of them inside two
  swings. Only 3 of the 10 had used a save in the 12 s before. 413 covers phase one only:
  whether it runs here too, with a save on the first swing, is the user's question.
- Malygos: [the speed kill's plan](../malygos-speed-kill/malygos-speed-kill.PLAN.md).

Window 215 against window 214, 30 pulls each:
- Sindragosa r33: 25H 10 kills, 6 clean (6 of 36, 4 clean), 25N 30, 29 clean. Needless
  dodges 19.8 a pull (29.6), Backlash on others 11.4 (12.1; aim 6). `384 frozen` 3 of 30.
  Kept; her four questions are open.
- The Lich King r40: 0 of 30 at both, best 61% and 38%. Dropped bots die, 71 at 25H and
  180 at 25N, but 12 let go at 49.5-53.7 yd landed on the rim and 9 fought on: r41 fixes it.
- Thorim r72: 23 hard kills, 19 clean (20, 11). Colossus dead 72.2 s after the start of
  the jump (aim 66, back-out 70), Rune Giant alive 30.6 s (back-out 27): out goes the
  drag to the door, once the user agrees.
- Auriaya r5: 30, all clean. Sentry melee deaths 16 (aim 10, back-out 17), Sentries dead
  at 30 s, nobody under the floor, 35 reach walks held.
- Algalon r51: 26 kills, 19 clean (23, 16). Star deaths 11 (aim 14), Cosmic Smash 3, void 1.
- Assembly of Iron r12: 30, all clean, median 4:14. Last rune taken in 12 (aim 9), `late` 7
  (aim 5), the three short takes 88 s alone (back-out 92). Kept.

Window 214 (2026-12-23, `f43c5bc90`) ran and is done, both recordings are made. Against
windows 212 and 213; per boss figures are in the polish logs.
- Assembly of Iron r11: 59 of 60, all kills clean, median 4:09-4:14 (4:32). Kept.
  The last rune is taken in 17 of 60 (aim 22 of 50).
- Sindragosa r32: 25H 6 of 30, 4 clean (4, 0 clean), 25N 30 of 30, 29 clean, done rule
  met there. Kept. Needless dodges (a sum in our constants) and Backlash among
  carriers are open.
- The Lich King r39: 0 of 30 at both, best 48% (58%) and 38%. Nobody dies under the
  floor. Kept.
- Mimiron r45: 29 of 30, 27 clean (26 kills); C one clean kill short. Kept.
- Algalon r50: 23 of 30 (21). Star deaths in the cast 17: `684b578a7`'s back-out met.
- Thorim r71: 20 of 30 hard kills (43 of 62). The giants die at their doors but live
  4-6 s longer: both back-outs met, partly by the cooldown change below.
- Flame Leviathan r9: 30 of 30 clean, no gain from the throw; 10-man 29 of 38 as before.
- Razorscale r3: 49 of 49 clean. Auriaya r4: 58 of 58 clean, Sentry melee deaths up.
- **The cooldown change** (`9481747bb`, `262fc32ad`) also holds Bladestorm, Starfall,
  Cold Blood, Kill Command, Feral Spirit and Empower Rune Weapon now: none on Thorim's
  giants, half as many on Auriaya's Sentries.
- Its questions are answered (409); the Lich King feedback is still to come.
- From here on 408: a 25H recording of the Lich King, Putricide and Sindragosa with
  each test of theirs.

Window 213 (2026-12-23, `d7cf9fb65`), against windows 197-199 for Ulduar and 209
for the Lich King. Per boss figures are in the polish logs.
- Thorim r70: hard mode kept in 61 of 62 pulls (48 of 63), hard kills 43 (33).
  Kept. The tank still needs 27 s to the balcony: no gauntlet tank has Nitro
  Boosts on its boots, and gets none (405).
- Vezax r18: 52 of 55 (26 of 30), same time. Kept.
- Freya r23: 29 of 31 (30 of 30); the burn's own pulls 10 of 10, 26 s sooner.
  Kept: both wipes were lasher waves before it.
- Mimiron r44: 26 of 30 (52 of 60). Phase 2's timed Divine Sacrifice halved the
  storm's deaths, kept; phase 4's met its back-out, taken out in r45.
- Algalon r49: 21 of 30 (23). Both back-outs met: r50 takes the void walk out and
  puts a 1.5 s floor under the hide.
- The Lich King r38: 0 of 30 at 25H and 25N, best 58% and 39%, as before. The
  points of 402 and 403 hold; 25H gets to phase two in 19 pulls, as before.
- Merged: Algalon r50 `fe565c442`, Mimiron r45 `1a89945d4`. Neither has run: the
  server still runs `d7cf9fb65`.
- The Lich King's hymn question answers itself (casts 2-6 killed 5 at 25H, under
  10); Mimiron's on the main tank's phase 4 cast went out with those casts.

Window 212 (2026-12-23, `9c5770c57`), against window 198 for Ulduar and 209 for
Sindragosa. Per boss figures are in the polish logs.
- Flame Leviathan r8: 30 of 30 clean, mean 4:33 (5:34). Kept.
- Razorscale r2: 30 of 30 clean, median 6:22 (6:38), 2 deaths (11). Kept.
- Auriaya r3: 30 of 30 (29), 7 deaths (45), same time. Kept.
- Hodir r20: 30 of 30, median 2:50 (2:46). No gain, no harm. Kept.
- XT-002 r13: 3 kills in 60 pulls (30 of 30). Taken out, r14 `de477bcb0`.
- Assembly r10: 50 of 50 (28 of 30), median 4:32 (4:31). Kept.
- Sindragosa r31: 25N 29 kills (27), 23 clean (26); 25H 4 (2), tanks last 12 s
  longer in the last phase, the raid now falls to Frost Aura first. 399 (a)'s
  back-out fires by a hair; kept (404).
- Its questions are decision 404. Not built: Molgeim's tank off Runes of Death (1
  death in 50 pulls). 388's floor stays 40%.
- 31 XT-002 and 20 Assembly pulls had a server freeze of ~3 s in the fight and
  were pulled again; cause not found.

Window 211 (2026-12-22, `59a710cf1`, 25H, 30 of 30 valid), Anub'arak alone against
window 198. 398 is safe but no faster, so it stays and its follow-up is dropped.
- 27 kills (22; chance would give that gap one time in five), median 7:47 (7:44),
  171 deaths (317), kills A 9, B 10, C 8 of 10: the done rule is met.
- No back-out fires: 2 pulls lose a side tank to a burrower before phase 3 (4),
  opposite burrowers within 12 yd in 0.27% of phase 1 samples (line 2.5).
- The closer pairs only come with the patches 27-31 yd apart (10 of 16 waves; none
  of 14 at 31-34.5), and he loses no more health in those waves (15.3% against
  15.6), so aiming the patches for every pull is not worth building.

Window 210 (2026-12-22, `9840f4b4f`, 25H, 90 of 90 valid, 90 kills), against
window 198's 30 pulls a boss, times from the engage. No back-out fires.
- Beasts 6:31 (6:44), 26 deaths (40), clean 10/9/10. 396: Gormok dead at 97.2 s
  (105.6) with one snobold alive in 17 pulls and two in 13, the last one dead by
  +6.0 s (at most +11.3), the worms at +15.2; none alive then, one pull with a
  death in between (line 2), worm stage 144.3 s (146.9). 397: lust at +0.1 s (3.5),
  under 1 s in every pull, first cooldown at +1.1 (5.7), first daze 26.9% of his
  health (23.6), none outside a daze.
- Jaraxxus 3:30 (3:46), 28 of 30 under 3:40 (3), 19 deaths (22), all Fel
  Lightning, none after 12%. 394: 19.4 s from 12% to the kill (33), no DPS time on
  adds (45%).
- Faction Champions 5:09 (5:15): inside the 8 s that 30 pulls can tell apart,
  the aim was 5:03. 38 deaths (30), median 1, 13 without one (11), clean 10/10/10;
  the Rogue, Warrior, Enhancement, DK lineup 9 of 9 with 0-3. 395: health lost off
  the kill target 13% (8), no DoT off the rule, casters held 58.3% and healers 59.3
  (57.7, 61.2). The champions lose 130.2k a second (126.9; standard error of the
  difference 1.9), but the kill target 112.3k (116.5): the spreaders cast less at
  it (Affliction's three DoTs 31 casts a pull, 39 before).
- With the user: whether damage dealers kill adds again past 12% at 10 man when
  no add tank lives (recommended yes), and whether to work on 395's lost kill
  target damage (recommended: keep it as it is).

Window 209 (2026-12-22, `51896ce62`, 180 of 180 valid), against window 207 for the
Lich King, 208 for Sindragosa and 198 for Twin Val'kyr. The user's question was
whether the kills got faster: Twin Val'kyr yes, by 44 s; Sindragosa no; the Lich
King still has no kill.
- Twin Val'kyr r5 works: 25H 29 of 30 kills, a median 3:23 from the engage
  (4:07), 2:54-3:38 (3:17-4:58), 27 without a death; 25N, its first pulls, 30 of
  30 at 2:21. Neither twin in the stack melee's reach 12% of the held time (48;
  flat measure 7, 25), melee behind 93%. 78% of the steps bring her in (25N 76),
  under the lane's 80% line for a 9 yd step; not worth a round. The one wipe
  (toc17) fell apart from two Light Surge deaths in a Pact at 1:44. All six deaths
  in the 59 kills are on the stack, four of them hit by Eydis at 0:06-0:09.
- The study's stack on the portal (`TWIN_STACK_IN` 4 to 0) hangs on that 12%
  (its line is 10%, but it expected round 5 to leave 22%), so at most about half
  of its 16 s is left. With the user; recommended: leave it.
- Lich King r37, phase one: deaths 269 at 25H (413; aim under 206) and 8 at 25N
  (59), the winter reached in 25 and 30 of 30 (20, 30), pulls with two or fewer
  dead by then 16 and 29 (10, 22). Main tank deaths within 4 s of a step 7 and 1
  (24, 0), so the lane's healer-seat question is not asked; its back to him in 4
  and 3% of its walk (83, 85). Hunters killed by a Shambling 7 and 0 (38, 13), all
  at 25H from 2:35 on. Shamblings as before: 27, 22 and 8, 1 of 30 dead by the
  winter (26, 20 and 7, 3), the plague on them 65, 47 and 67, 38% of their lives.
- Two of its back-outs fire: `386 end` misses 11 of 25 and 8 of 30 (over 6), so
  steps from 85%, 5.5 s apart; `386 places` 9 of 30 at 25H (over 6), so backing
  up only from 120 degrees off.
- The raids now fall in the first winter and just after: the fifth death comes
  there in 13 and 15 pulls, in phase two in 5 and 12. At 25N it is the Shamblings
  taken into it (105 of the 200 early deaths there are Shockwave, 32 their
  melee), and the third one decides: it appears at 2:16.7 with him at 70-72%, the
  winter comes at 2:18-2:25. Over windows 207 and 209 (`lk209_third.py`) 14 of the
  20 pulls with a third one lost ten or more in the winter, 10 of the 35 with two.
  Best 25H 58%, 25N 39% and 12 of 30 under 50% (11).
- Sindragosa r30: 25N 27 of 30 kills (22), all three wipes roster A, 8:11 from
  the engage (8:14); 25H 2 of 30 (1), 6:49 (6:57). A tank died in the last phase
  in 5 pulls at 25N (11) and 28 at 25H (29), by her melee in 17 (14) and Frost
  Breath in 7 (12). Sixth death at 25H 78 s in (76).
- 393 stays: deaths to a breath at 3+ stacks, 25N / 25H: warrior 0 of 29 / 1 of
  12, druid 3 of 64 / 2 of 27, paladin 1 of 57 / 5 of 30, death knight 0 of 24 /
  2 of 17, so paladins and death knights 8, under its line of 12. Backlash splash
  at 25H 76 hits (121, aim under 90). `384 frozen` 14 bots in 4 pulls at 25N (9 in
  6), 3 in 3 at 25H.

Window 208 (2026-12-22, `e6b08333b`, 90 of 90 valid; one 2.0 s server freeze,
its 11 Sartharion pulls rerun), against window 207 for Sartharion and 206 for
Sindragosa (before r30's 393):
- Sartharion 30 of 30 kills, all clean (27, 26), median 0 deaths, 4:00 (3:58):
  safer, not faster. Every r5 aim met: Misdirection at every pull (3 without),
  killing breaths 0 (4 pulls), dead to a drake within 12 s of its landing 0
  (16), redirects on the main tank with a drake alive 0 (58). The brake costs a
  drake about 1 s to 80% and to its death; damage dealers held 4.4 s at the
  pull, 6.9 at most. Tenebron and Shadron together over 2 s in 1 pull (4.0 s).
- Sindragosa 25N 22 of 30 kills (15), 17 clean (7), by roster 9/4/9 (8/2/5);
  median deaths 3 (26). Kills 494 s (474): roster A 8:27 (8:06), C 8:18 (7:52).
  A tank died in the last phase in 11 pulls (21), roster B in 7 of its 10.
- 25H 1 of 30 (0), her first heroic kill (`icch10`, roster A, 7:01, 9 deaths);
  the wipes' median lowest 14/16/13%. A tank died in the last phase in 29 of
  30, the first by her melee in 14 and Frost Breath in 12. Sixth death 76 s
  into it (66), about 130 needed.
- Tank deaths to a breath at 3+ Buffet stacks, of such breaths, 25N / 25H:
  warrior 2 of 25 / 1 of 13, druid 3 of 53 / 5 of 19, paladin 1 of 63 / 7 of
  28, death knight 1 of 34 / 2 of 14. The before figures for 393.
- Works: Backlash splash 121 hits at 25H (271; last phase 84, aim under 90),
  own Backlash deaths 27 at 25N (57), melee wear 0 fails, last-phase
  Asphyxiation 0. Free casting under 5% (388c) changed nothing: 0.163% of her
  health a second (0.167).
- `384 frozen` missed: 9 bots in 6 pulls at 25N (9 in 6), 3 in 3 at 25H (0).
  The old tomb breaks a median 3.9 s before the next lands, as planned, but 25
  of 188 lone tombs at 25N and 20 of 94 at 25H broke under 3 s before it, and
  10 of those 45 froze someone against 1 of the other 237. A frozen bystander
  makes a second tomb, which then outlives the next landings too.
- A higher `break lead` is not the answer: a tomb gone 5 s or more early leaves
  about 10 hiders with Buffet, at 3-4 s 2-3. Over-40% time 7-8 s at 25N and 6-7
  at 25H (aim 10-11). The back-out "floor 30" fired on the frozen ones, but 40%
  is the user's number, so it goes to them. Still failing: `buffet peak` 58 of
  60, `buffet cover` 57, `357 swap` 56, `swap rhythm` 52, `swap stacks` 51,
  `healer hide` 36.

Window 207 (2026-12-22, `f77e72c6e`, 90 of 90 valid), against window 204 for the
Lich King (25H/25N) and 205 for Sartharion:
- Lich King, no kill. The plague works better: on the first Shambling 68/68% of
  its life (31/41), the second 48/40% (41/36), first tick after 21-22 s (31, 22 /
  27, 21); a fresh one lands on a Shambling in 260 of 290. First dead by the
  winter 26 and 7 of 30 (19 and 7), second 20 and 3 (23 and 0); of the 20 heroic
  pulls that reached the winter, 20 and 17. At 25N the winter comes at 2:20, as
  the first one is due to die (124 s old). Trap hits 3 (81), a member in a held
  one's front 9 and 8% (26), Shockwave deaths 159 and 163 (210 and 141), ghouls
  on their holder 54 and 58%, no better.
- But the walk costs lives and time: phase one deaths 413 (235) at 25H and 59
  (23) at 25N, 20 of 30 heroic pulls reach the winter (28), at 3:08 (2:35), at
  25N 2:20 (2:01). Two causes, `lk207_tank.py` and `lk207_hunter.py`:
  - the main tank: 24 of its 37 heroic deaths come within 4 s of a walk step, by
    two of his swings of 50-60k in 3 s from full health, all five healers
    walking too; it has its back to him in 82% of its walking samples;
  - Distracting Shot: it holds the Shambling 6 s, the off-tank's taunt 3, so
    the Shambling turns back to the hunter 3 s after the taunt; one forming
    within its reach swings at once. 33 of 56 shots at 25H and 14 of 40 at 25N
    ended in the hunter's death within 12 s, past the lane's back-out line of 3
    pulls. Deaths at 1:20-1:35: 55 (5) and 32 (0).
- Later phases as before: 25H best 63%, 25N best 38% with 11 of 30 under 50%.
- Sartharion 27 of 30 kills, 26 clean (28), median 3:58 (3:55). 387 works:
  Tenebron and Shadron alive together only in the 3 lost pulls (13), Tenebron
  dead a median 1:04; no Tricks on a melee at the pull (8 pulls). 387b stands:
  Shadron outlived Vesperon's first damage in one, already lost.
- Its three wipes (os15, os26, os27) are the pull: neither hunter cast
  Misdirection (in os26 no rogue Tricks either), he ran after healers and the
  off-tank, and a breath at 0:07 or 0:18 killed 11-20. No earlier trace has a
  pull with no Misdirection. The spell was refused: every hunter who missed it
  could cast it again after 3-28 s, though its cooldown is 30 s, so it was
  probably spent or lapsed in the half minute before the pull (unverified: the
  trace holds no casts before the engage).
- os6: Shadron turned on the main tank at 1:16, stopped 25 yd in front of
  Sartharion, and his breaths at 1:19 and 1:29 killed the 8 melee on it.
- Of the 17 deaths in the clean kills 16 are swings of a drake that just
  landed; Tenebron's killed in 8 pulls (4), over the 95 to 90% back-out line.

Window 206 (2026-12-22, `b126547b0`, Sindragosa alone, 60 of 60 valid), against
window 204 25H/25N:
- 25N 15 of 30 kills, 7 clean (0 in window 204): roster A 8 of 10, B 2, C 5;
  the 15 wipes at 0.4-13%. 25H 0 of 30, her lowest a median 14% (21), best
  1.1%. The sixth death of the last phase comes 66 s in at 25H (50) and 119 s
  at 25N (71); at the pace she loses health (0.27 and 0.23% a second) 35%
  takes about 130 and 155 s.
- Aims met: wrong-way leaps 0 of 873 (49 of 795), ranged off S 0 of 1287,
  walks after a Cold 4, hide walk 13-18 yd (19-21) at 25H and 5-13 at 25N,
  moving 23-26% (33-34) and 14-23% (34-35), holder's healers out of sight 3%
  and 0.5%, holder deaths round a ground Cold 5 of 122 (10 of 116) and 9 of
  151 (7 of 126).
- Missed: `384 frozen` caught 9 in 6 of 30 pulls at 25N (0 at 25H), past
  384's back-out line; Buffet peaks 6/7/6 at 25H (5/6/5) and 5/6/4.5 at 25N
  (5/5/6); last-phase Cold hits 20 at 25H (22) and 18 at 25N (50), 14 of the
  healers' 25 on one already frozen in a tomb, at her feet or on the spot;
  Backlash splash on others 271 hits at 25H (95) in 24 pulls, ranged at S and
  the free tank at F 15-19 yd off places 1-4 and 6.

Window 205 (2026-12-22, `18506d3c4`, 90 of 90 valid, no restart):
- Sartharion 29 of 30 kills, 28 clean, median 3:55 (window 204: 4:33). os11
  wiped: the main tank had changed side under him, so the breath at 0:38 went
  over ranged and healers (17 hit). os2 lost five to the breath at 0:07: he was
  on a melee bot before the tank had him (7 hit). Tenebron still lived at
  Shadron's first damage (about 1:10) in 13 of 30, for over 2 s in 7, longest
  in os2 (12.0 s) and os11 (17.7 s); the median Tenebron died 0.5 s before it.
  Shadron died a median 30.5 s before Vesperon's first damage, never after it.
  No wave hit the main tank (0 of 30).
- Putricide 25N 26 of 30 (25 clean, as before). 25H 10 of 30 (8), 8 clean; 11
  of 20 wipes at 31-34%, the 35% transition, to a gas cloud on its kiter: 17
  of 256 chases caught, 12 of 74 after 35%, all but 2 slowed first. After 35%
  a kiter hit by the green ooze's Ooze Eruption (72625, thrown about 15 yd/s)
  was caught with deaths in 6 of 17 chases, one not hit in 5 of 57: three
  looped back toward the slowed cloud (`thin` route), two were never slowed
  (no abomination by then). Next round (not ordered): the
  kiter's way and the green ooze's group apart by 15 yd, and no way that
  turns back toward the cloud. `361 casters and healers still` fails in all
  30 heroic pulls (20-26% of their time moving in five read).

**Putricide feedback** (the user, 2026-12-22): decisions 374-380 (first
slimes on the wall by the green tank, one kept all of P1-P2, him held near
the ooze's spawn, no 35% waiting spot, a planned kite route, walks round
slimes, no stack in the last phase). They answer r36's two questions and are
r37's scope, before window 204's Putricide findings above.

Merged since: Putricide r33 `31f80dc48` (untested). 317's back-out fired
(25N median kill 8:54, 5 wipes past 9:30): 39% kept, its question is with
the user. Sindragosa r22 `0a51a109f` (untested; r21's two retunes backed
out): the free tank Icy Grip leaves off her runs out to points navprobed
with her at H, (4445.09, 2503.66), (4439.50, 2507.95), (4432.99, 2510.65),
each and 1.5 yd round it on the mesh at 203.385. Its question (the
last-phase free tank's Buffet reset) is still with the user.

**Video studies** (the user, 2026-12-19, progress on both had stalled):
`facts/sindragosa-video.md` and `facts/professor-putricide-video.md`, each
from two 25H first kills. Their questions, answered as decisions 325-331,
replace the two above: Sindragosa's swap rhythm (tanks trade every 14-31 s, free tank
resets behind the newest tomb on either side; ours holds 34-53 s and dies),
Putricide's heroic 80% transition (raid waits north-east on the disc,
abomination spits four times, cloud dies in about 40 s) and the 37% hold.
Lane-only items are listed in each doc.

**Window 191, build `00b1d1cb9`** (2026-12-19): Lich King r32, 60 of 60
valid, no crash, no kill. 25N closest 38% (38%), medians 44-48% (49-69%),
10:26 (9:08); 25H closest 69% (69%), medians 71-73% (70-74%), Shambling
melee 8.8 a pull (7.8), Shockwave 5.8 (5.5). Of the 175 25H Shockwave
deaths 157 stood within 45° of the add's front, but only 43 adds had a tank
as target: most hit while loose, off the free tank.

**Window 192, build `9a634e662`** (2026-12-19): Sindragosa r22 alone, run
while the r23 lane works, as its baseline. 60 of 60 valid, no crash, no
kill. 25N closest 11% (8.8%), medians 19-20% (19-22%); 25H closest 17%
(16%), medians 24-29% (24-27%); Frost Aura 10.9 and 12.7 a pull (10.1,
13.2).

**Window 193, build `9a634e662`** (2026-12-20): Putricide r33 alone, the
r34 lane's baseline. The first run, at head `511fda367` (a plan-only commit
after the build), failed every job as stale; rerun at the built head. 60 of
60 valid, no crash. 25N 19 kills (15), clean 4/7/8, median deaths 2 (16),
9:05 (8:59), Mutated Plague 2.1 a pull (4.3). 25H no kill (2), closest 3.8%,
medians 71-73% (73-74%), Expunged Gas 16.5 a pull (13.9).

Merged since (2026-12-20), navprobed first:
- Sindragosa r23 `d0565f70f` (326, 327, a1 tomb cover, a2 reader). Free
  tank waits 13 yd past each beacon spot with her at H, A (4451.71,
  2453.93), B (4402.48, 2450.98), and 12 turned fallbacks each: all on the
  mesh at 203.38 except A's -20°, -40° (no floor, rejected by `FloorSpot`)
  and -60° (4438.91, 2451.67) on the lower step at 199.5, which passes
  `FloorSpot`'s 10 yd z slack. Next round: keep waits on the 203.4 floor.
- Putricide r34 `55814374a` (325, 330, 331, a1-a3): `ICC_PP_DISC_STACK`
  (4361.23, 3222.87) and its 2/4/6/8 yd rings, 33 points, all on the mesh
  at 389.40.
- Lich King r33 `545a25c98` (322-324): leftover spirit spots in phase two
  with him at the centre, (503.63, -2119.66), (505.40,
  -2117.89), (503.63, -2129.66), (505.40, -2131.43), each with its 1 yd
  square: all read 840.857 (the platform is off the mesh everywhere).

**Window 194, build `6bfeb8f2b`** (2026-12-20): Sindragosa r23, 60 of 60
valid, no crash, no kill. 25N closest 13% (11%), medians 20-22% (19-20%);
25H closest 19% (17%), medians 26-28% (24-29%); Frost Aura 10.8 and 11.8 a
pull (10.9, 12.7). The swaps now run (`--guide` over the 60 traces):
`swap rhythm` 25N 14 pass, 15 fail, holds mostly 21-31 s, outgoing stacks
up to 5-8; 25H 12 pass, 9 fail, holds 16-28 s. `328 tomb arrival` failed
16 of 29 25N pulls (some 12-18 s late) and 7 of 18 25H; `buffet cover`
failed 7 and 9; `asphyxiation` failed every pull. The wipe point held:
the holder deaths weren't the only cause.

**Window 195, build `6bfeb8f2b`** (2026-12-20): Putricide r34, 60 of 60
valid, no crash. 25N 20 kills (19), clean 7/5/8, median deaths 2.5 (2),
median pull 8:11 (9:05), Mutated Plague 3.4 a pull (2.1). 25H 1 kill (0,
pool B); A closest 15%, median 78%; C closest 14%, median 33%; Expunged
Gas 12.5 a pull (16.5), Ooze Eruption 4.2 (3.6).

**Window 196, build `6bfeb8f2b`** (2026-12-20): Lich King r33, 60 of 60
valid, no crash, no kill. 25N closest 38%, medians 49/68/68% (44-48%),
4:26 (10:26): most pulls now wipe in the first winter, spirit melee 6.4 and
Soul Shriek 5.5 a pull, so 323's 25N back-out (phase two in under 28 of
30, or median past 50%) fires. 25H closest 69%, medians 69-70% (71-73%),
Shambling melee 4.9 (8.8), Shockwave 3.9 (5.8), 323's 25H back-out holds;
Remorseless Winter now leads, 167 deaths in 24 pulls, the first ones in the
first winter (median 3:15).

**Window 189, build `55efd424b`** (2026-12-19): Putricide r32, 60 of 60
valid, no crash. 25N 15 kills (18), clean 5 / 4 / 6 (4 / 6 / 7), median 16
deaths (2), his melee 4.8 a pull (2.4), Mutated Plague 4.3 (1.7), 8:59
(7:52); 25H 2 kills (3), both group A: icch4 (2 deaths), icch10 (0); B
closest 26%, C 30%, Expunged Gas 13.9 a pull (8.5). Putricide r33 starts
on it.

**Window 188, build `56e84e0b1`** (2026-12-19): Lich King r31, 60 of 60
valid, no crash, no kill, no death at 0:00-0:02 (43 of 60 pulls before).
25N closest 38% (38%), medians 49-69% (53-68%), 9:08 (9:38); 25H closest
69% (69%), medians 70-74% (70-72%), Shambling melee 7.8 a pull (6.1),
Shockwave 5.5 (5.6), his melee 4.7 (6.5). Lich King r32 builds 319 and 321
on it.

**Window 187, build `9afb6ab40`** (2026-12-19): Putricide r31, 60 of 60
valid, no crash. 25N 18 kills (18), clean 4 / 6 / 7 (7 / 6 / 5), Mutated
Plague 1.7 a pull (5.8); 25H 3 kills (1), all group C: icch6 (6 deaths),
icch21 and icch30 (3); A closest 10%, B 48%, Expunged Gas 8.5 a pull
(10.7). Putricide r32 builds 317, 318 and 320 on it.

**Window 186, build `abed8d895`** (2026-12-19): Sindragosa r20, 60 of 60
valid, no crash, no kill. 25N closest 12% (13%), medians 18-22% (21-22%);
25H closest 15% (19%), medians 21-25% (29-41%), Asphyxiation 1.6 a pull
(5.1). Sindragosa r21 starts on it.

**Window 185, build `69c58383e`** (2026-12-19): Lich King r30, 60 of 60
valid, no crash, no kill. 25N closest 38% (39%), medians 53-68% (45-56%),
9:38 (11:35); 25H closest 69% (69%), medians 70-72% (72%), Shambling melee
6.1 a pull (13.4). Lich King r31 starts on it. The user: 6 Shambling
deaths a pull is still too many, 307 stays the main job. Regression: the
healers' square at 174° is 7 yd from where he engages; its healer dies to
his first swing at 0:00 in 26 25N and 17 25H pulls (none on `d4ae82a96`).

**Window 184, build `fecf2eaa0`** (2026-12-19): Putricide r30, 60 of 60
valid, no crash. 25N 18 kills (16), clean 7 / 6 / 5 (8 / 2 / 6), median 2
deaths, Mutated Plague 5.8 a pull (2.4); 25H 1 kill (2), icch16 (A, 5
deaths, 9:30), B closest 32% (28%), C 69%, medians 74-75%, Expunged Gas
10.7 a pull (11.5), 4:09 (5:14). Putricide r31 starts on it.

**Window 183, build `f9aa71797`** (2026-12-19): Sindragosa r19 crashed the
worldserver about 5 minutes in, no pull recorded: `CutFlooredTombCasts`
read another member's spell target after its ice tomb was gone. Fixed by
GUID lookup, `6fb397d49`. **Rerun (183b) on `6fb397d49`:** 60 of 60 valid,
no crash, no kill. 25N closest 13% (11%), medians 21-22% (18-22%); 25H
closest 19% (18%), medians 29-41% (24-37%), Asphyxiation 5.1 a pull (3.4).
Sindragosa r20 builds 313 on it.

**Window 182, build `67d59dd12`** (2026-12-19): Putricide r29, 60 of 60
valid, no crash. 25N 17 kills, clean 8 / 2 / 6 (8, clean 2 / 3 / 3), median
2 deaths; 25H the first heroic kills, icch28 (A, 1 death) and icch6 (C, 3),
group B closest 28%, Expunged Gas 11.5 a pull (13.8), 5:14 (3:36).

**Window 181, build `d4ae82a96`** (2026-12-19): Lich King r29, 60 of 60
valid, no crash, no kill. 25N closest 39% (39%), medians 45-56% (55-67%),
11:35 (10:25); 25H closest 69% (70%), medians 72% (72%), Shambling melee
13.4 a pull (13.9).

**Window 180, build `2d1369fdf`** (2026-12-19): Sindragosa r18, 60 of 60
valid, no crash, no kill. 25N closest 11% (12%), medians 18-22% (22-24%);
25H closest 18% (16%), medians 24-37% (37-55%), Asphyxiation 3.4 a pull
(5.9), Frost Aura 12.3 (10.1).

**Window 179, build `6a0189be0`** (2026-12-19): Putricide r28, 60 of 60
valid, no crash. 25N 8 kills, clean 2 / 3 / 3 (13, clean 5 / 1 / 7); 25H no
kill, closest 26% (27%), medians 72-74% (67-72%), Expunged Gas 13.8 a pull
(16.3).

**Window 178, build `3f864d085`** (2026-12-19): Lich King r28, 60 of 60
valid, no crash, no kill. 25N closest 39% (39%), medians 55-67% (65-67%),
10:25 (8:31); 25H closest 70%, medians 72% (72-73%), Shockwave 8.4 a pull
(7.3), Shambling melee 13.9 a pull (13.3).

**Window 177, build `c65fdb234`** (2026-12-19): Putricide r27, 60 of 60
valid, no crash. 25N 13 kills, clean 5 / 1 / 7 (5 / 1 / 5); 25H no kill,
closest 27% (15%), medians 67-72% (69-74%), Expunged Gas 16.3 a pull
(12.7).

**Window 176, build `1a2673e0e`** (2026-12-19): Sindragosa r17 25N and 25H,
Gunship r3 at all four difficulties, 180 of 180 valid, no crash. Sindragosa
no kill: 25N closest 12% (15%), medians 22-24% (23-25%); 25H closest 16%
(17%), medians 37-55% (38-46%), Asphyxiation 5.9 a pull (6.3). Gunship 25N
30 clean, 25H 29, 10N 30, 10H 30: still done, so it runs again only after
upstream merges.

**Window 175, build `add6f2e78`** (2026-12-19): Lich King r27, 60 of 60
valid, no crash, no kill. 25N closest 39% (38%), medians 65-67% (55-68%);
25H closest 70%, medians 72-73% (72-73%), Shockwave 7.3 a pull (9.8).

**Window 174, build `6fc91c3e1`** (2026-12-19): Putricide r26, 60 of 60
valid, no crash. 25N 13 kills, clean 5 / 1 / 5 (13, clean 12); 25H no kill,
closest 15% (31%), medians 69-74% (72-75%), Expunged Gas 12.7 a pull
(15.7).

**Window 173, build `670b6c835`** (2026-12-19): Gunship r2 at all four
difficulties, 120 of 120 valid, no crash: 25N 30 clean (27), 25H 30 (29),
10N 30, 10H 29. Still done.

**Window 172, build `a4720a670`** (2026-12-19): Sindragosa r16, 60 of 60
valid, no crash, no kill. 25N closest 15% (11%), medians 23-25% (21-26%);
25H closest 17% (25%), medians 38-46% (39-54%), Asphyxiation 6.3 a pull
(5.2).

**Window 171, build `241489236`** (2026-12-19): Lich King r26, 60 of 60
valid, no crash, no kill. 25N closest 38% (39%), medians 55-68% (67-69%);
25H closest 70% (71%), medians 72-73% (82-84%).

**Window 170, build `28862ec37`** (2026-12-19): Putricide r25, 60 of 60
valid, no crash. 25N 13 kills, clean 5 / 4 / 3 (15, clean 14); 25H no kill,
closest 31% (12%), medians 72-75% (69-74%), Expunged Gas 15.7 a pull
(12.1).

**Deathwhisper is done** on `407177dd1` (r23): 25N, 25H, 10N and 10H all meet
the done rule, so 290 and 291 are not built unless she falls back after an
upstream merge.

**Windows 168 and 169, build `407177dd1`** (2026-12-19): Deathwhisper r23,
120 of 120 valid, no crash. 25N 30 clean (30); 25H 30 kills, clean
10 / 9 / 8 (23, clean 4 / 5 / 3). The 10-man check: 10N 30 of 30 clean, 10H
28 kills, clean 9 / 9 / 10.

**Window 167, build `2d065a8dd`** (2026-12-19): Sindragosa r15, 60 of 60
valid, no crash, no kill. 25N closest 11% (6.9%), medians 21-26% (19-28%);
25H closest 25% (20%), medians 39-54% (30-46%).

**Window 166, build `9423e1ad5`** (2026-12-19): Putricide r24, 60 of 60
valid, no crash. 25N 15 kills, clean 3 / 5 / 6 (11), Mutated Plague 3.9 a
pull (7.6); 25H no kill, closest 12% (39%), medians 69-74% (78-80%).

**Windows 164 and 165, build `81843dbe3`** (2026-12-19): the Gunship r1,
no crash. 25N clean 9 / 9 / 9 (4 / 5 / 8), Cleave 0.9 deaths a pull (4.8);
25H 10 / 9 / 10. The 10-man check: 10N and 10H 30 of 30 clean.

**Window 163, build `ba5375e96`** (2026-12-19): both groups, 240 of 240
valid, no crash (windows 160 and 161 in brackets):

| Boss | 25n | 25h |
|---|---|---|
| Lich King r23-24 | closest 39% (39%), medians 67-69% (69-70%) | closest 71% (69%), medians 82-84% (71-72%): 277's 25H back-out fired |
| Sindragosa r14 | closest 6.9% (7.6%), medians 19-28% (22-23%), no fall (329 before) | closest 20% (27%), medians 30-46% (46-53%) |
| Putricide r23 | 11 (5, 3, 3) (8) | closest 39% (1.7%), medians 78-80% (71-73%) |
| Deathwhisper r22 | 30 (10, 10, 10) | 23, clean 4 / 5 / 3 (26, 8 / 5 / 5) |

**Window 162, build `8a026e2a0`** (2026-12-19): filler, the Gunship on every
pool, 60 of 60 valid kills, no crash. 25N 30 kills, clean 4 / 5 / 8, 1:54,
the enemy captain's Cleave 4.8 deaths a pull; 25H 30 kills, clean
10 / 9 / 10, 2:37, Cleave 1.6. 25H meets the done rule, 25N misses it on
Cleave deaths: polishing on (decision 285).

**Window 161, build `8a026e2a0`, DC `446c72a`** (2026-12-19): group B and
the Gunship's first pulls, 126 of 126 valid, no crash (window 159 in
brackets):

| Boss | 25n | 25h |
|---|---|---|
| Putricide r22 | 8 (3, 1, 4) (2), Mutated Plague 8.9 a pull, his melee 5.2 (10.0), Expunged Gas 4.0 (2.7) | 0, closest 1.7% (30%), medians 71-73% (71-75%), Expunged Gas 13.2 (14.5) |
| Deathwhisper r21 | 30 (10, 10, 10) | 26 (8, 5, 5) (26 (5, 6, 7)) |
| Gunship, first pulls | 3 of 3 clean (`iccn1`-`iccn3`), 1:36, Cleave 2.0 deaths a pull | 3 of 3 clean (`icch1`-`icch3`), 2:38 |

**Window 160, build `251390026`** (2026-12-19): group A, 117 of 120 pulls
valid (Sindragosa 25N cut at 27 by the stop file), no crash, no kill
(window 159 in brackets):

| Boss | 25n | 25h |
|---|---|---|
| Lich King r22 | closest 39% (39%), medians 69-70% (68-69%), Raging Spirit melee 6.6 a pull, his melee 6.3 (8.1) | closest 69% (69%), medians 71-72% (70-74%), Shambling melee 11.5 (9.4), Shockwave 9.7 (8.8) |
| Sindragosa, unchanged | closest 7.6% (16%), medians 22-23% (23%) | closest 27% (21%), medians 46-53% (31-44%) |

**Window 159, build `7f46b4b07`** (2026-12-18): the round above, all eleven
bosses. Reports in the session scratchpad `window159/`, no crash, 660 of 660
pulls valid. Kills (clean per design A, B, C; the boss's previous window in
brackets, 158 for Putricide, the Lich King and Sindragosa, else 156):

| Boss | 25n | 25h |
|---|---|---|
| Putricide | 2 (0, 2, 0), closest 0.2%, medians 11-17% (0, closest 65%) | 0, closest 30% (78%), medians 71-75%, Expunged Gas 14.5 a pull |
| Council | 30 (9, 10, 10) | 29 (8, 10, 8) (30 (5, 10, 10)) |
| Lich King | 0, closest 39% (39%), medians 68-69%; Inferno cast in 22 of 60 pulls (0) | 0, closest 69% (69%), medians 70-74% |
| Sindragosa | 0, closest 16% (13%), medians 23% | 0, closest 21% (25%), medians 31-44% |
| Valithria | 28 (10, 8, 10) (30 (10, 10, 10)) | 30 (9, 8, 9) (30 (9, 7, 8)) |
| Deathwhisper | 30 (10, 10, 10) | 26 (5, 6, 7) (28 (8, 7, 7)) |
| Blood-Queen | 30 (10, 10, 10) (29 (9, 10, 10)) | 30 (10, 10, 10) |
| Saurfang, Rotface, Festergut, Marrowgar | 30 (10, 10, 10) | 30 (10, 10, 10) |

**Window 158, build `fffd5c2d1`** (2026-12-15): polish rounds above. Reports
in the session scratchpad `window158/`, no crash, 180 of 180 pulls valid, no
kill (window 157 in brackets):

| Boss | 25n | 25h |
|---|---|---|
| Putricide | closest 65% (72%), medians 82-84% (79-83%), Mutated Slime 11.6 a pull (11.2), Ooze Eruption 6.2 (4.5) | closest 78% (78%), medians 80-81% (79-80%), Slime Puddle 11.3 (12.0), Ooze Eruption 8.3 (6.8) |
| Lich King | closest 39% (45%), medians 68% (69%), fights 4:31 (3:27), Shockwave 3.0 a pull (10.1), his melee 9.9 (2.9), Soul Shriek 5.7 (4.2) | closest 69% (69%), medians 69-70% (71-72%), Shockwave 7.9 (9.1), Shambling melee 7.1 (9.4) |
| Sindragosa | closest 13% (17%), medians 23-26% (23-29%), Frost Aura 11.1 (11.7), Cleave 82 deaths (95) | closest 25% (23%), medians 35-46% (37-51%), Cleave 72 (89), her melee 151 (202) |

**Window 157, build `bb27ea40b`** (2026-12-15): round animated for the three
bosses, 25N and 25H. Reports in the session scratchpad `window157/`, no crash,
180 of 180 pulls valid, no kill (window 156 in brackets):

| Boss | 25n | 25h |
|---|---|---|
| Putricide | closest 72%, medians 79-83% (18%), fights 3:10 (5:58), Mutated Slime 11.2 a pull (7.5) | closest 78%, medians 79-80% (12%), Slime Puddle 12.0 (6.8) |
| Lich King | closest 45%, medians 69% (39%), fights 3:27 (6:13), Shockwave 10.1 a pull, Raging Spirit melee 7.2 | closest 69%, medians 71-72% (71%), fights 3:14 (4:50) |
| Sindragosa | closest 17%, medians 23-29% (18%), Frost Aura 11.7 a pull (12.4) | closest 23%, medians 37-51% (27%) |

**Window 156, build `50b75b0cb`** (2026-12-14): round 19 (Putricide, Lich
King, Valithria r19, Sindragosa r10, Deathwhisper r19, Council and Blood-Queen
r20; Festergut, Rotface, Marrowgar and Saurfang unchanged per decisions 191
and 216), all 11 bosses at both difficulties, 25H with decision 205's zone
buff. Reports in the session scratchpad `window156/`, no crash, 660 of 660
pulls valid. Kills (clean per design A, B, C; the last window that ran the
boss in brackets):

| Boss | 25n | 25h (zone buff) |
|---|---|---|
| Marrowgar | 30 (10, 10, 10) | 30 (10, 10, 10) |
| Deathwhisper | 30 (10, 10, 10) | 28 (8, 7, 7) (25) |
| Festergut | 30 (10, 10, 10) | 30 (10, 10, 10) |
| Rotface | 30 (10, 10, 10) | 30 (10, 10, 10) |
| Putricide | 0, closest 18% (0.5%), medians 51-63% (22-47%), Expunged Gas 151 (49) | 0, closest 12% (20%) |
| Council | 29 (9, 10, 10) | 30 (5, 10, 10) (24), Empowered Shadow Lance 48 (105) |
| Blood-Queen | 29 (9, 10, 10), Shroud 21 deaths (128) | 30 (10, 10, 10) |
| Valithria | 30 (10, 10, 10) | 30 (9, 7, 8) (24) |
| Lich King | 0, closest 39% | 0, closest 71% |
| Saurfang | 30 (10, 10, 10) | 30 (10, 10, 10) |
| Sindragosa | 0, closest 18% | 0, closest 27% |

Putricide 25N fell back on round 19 at every design (closest and medians).

**Window 155, build `490b0daf0`** (2026-12-13): a short window for the three
bosses whose lanes merged while the rest waited on the user's answers:
Council and Blood-Queen r19, Deathwhisper r18 (decisions 212-214 and 57
built). Reports in the session scratchpad `window155/`, no crash, 180 of 180
pulls valid. Kills (clean per design A, B, C; window 154 in brackets):

| Boss | 25n | 25h (zone buff) |
|---|---|---|
| Deathwhisper | 30 (10, 10, 10) | 25 (6, 7, 4) (16), her melee 75 (178), Volley 45 (156) |
| Council | 29 (9, 8, 9) (30), Flames 27, Taldaram melee 20 | 24 (7, 6, 7) (28), Empowered Shadow Lance 105 (77) |
| Blood-Queen | 26 (7, 9, 9) (28), Shroud 128 deaths (55) | 29 (10, 9, 10) (30) |

**Window 154, build `72e8bfe59`, DC `ccd324e`** (2026-12-13): round 18
(Putricide, Council, Lich King, Valithria, Blood-Queen r18, Deathwhisper r17,
Festergut r14, Sindragosa r9; Rotface, Marrowgar and Saurfang unchanged per
decision 191), all 11 bosses at both difficulties, 25H for the first time
with decision 205's zone buff (every heroic pull started with it on 25/25
members and every pet). A power cut stopped the first run after 20 minutes;
the rerun on the same build kept its finished pulls (all of Putricide and
Council, Lich King 25N 1 and 25H 14; both Lich King reports rebuilt over all
30 pulls). Reports in the session scratchpad `window154/`, no crash, 660 of
660 pulls valid. Kills (clean per design A, B, C):

| Boss | 25n | 25h (zone buff) |
|---|---|---|
| Marrowgar | 30 (10, 10, 10) | 30 (10, 10, 10) |
| Deathwhisper | 30 (10, 10, 10) | 16 (3, 4, 5), her melee 178, Frostbolt Volley 156 |
| Festergut | 30 (10, 10, 10) | 30 (10, 10, 10) |
| Rotface | 30 (10, 10, 10) | 30 (10, 10, 10) |
| Putricide | 0, closest 0.5%, Expunged Gas 49 (126), Gaseous Bloat 48 (109) | 0, closest 20%, Expunged Gas 254 |
| Council | 30 (10, 10, 10) | 28 (7, 8, 5), Empowered Shadow Lance 77 (222) |
| Blood-Queen | 28 (8, 10, 10), Shroud 55 deaths (91) | 30 (10, 10, 10) |
| Valithria | 27 (8, 9, 7) | 24 (6, 6, 8) |
| Lich King | 0, closest 39% | 0, closest 71%, Shambling melee 318, Shockwave 252 |
| Saurfang | 30 (10, 10, 10) | 30 (10, 10, 10) |
| Sindragosa | 0, closest 21% | 0, closest 24% |

Valithria 25H: portal-healer Twisted Nightmares deaths 6 (30), first
portal-healer death at a median 4:07.

**Window 153, build `eb505e4c1`** (2026-12-13): round 17 (Putricide,
Council, Lich King, Valithria, Blood-Queen r17, Deathwhisper r16, Festergut
r13, Sindragosa r8; Rotface r14, Marrowgar r13 and Saurfang r7 unchanged per
decision 191), all 11 bosses at both difficulties; reports in the session
scratchpad `window153/`, no crash, 660 of 660 pulls valid. Kills (clean per
design A, B, C):

| Boss | 25n | 25h |
|---|---|---|
| Marrowgar | 30 (10, 10, 10) | 27 (9, 7, 10), Bone Slice 92 |
| Deathwhisper | 30 (10, 10, 10) | 0, closest 24%, 7 past the barrier |
| Festergut | 30 (10, 10, 10) | 23 (4, 6, 9), Gaseous Blight 230 |
| Rotface | 30 (10, 10, 10) | 30 (10, 8, 9) |
| Putricide | 0, closest 5.2%, Expunged Gas 126 (261 by the same count), Gaseous Bloat 109 (101) | 0, 79% |
| Council | 28 (9, 10, 8), Flames 28 | 7 (0, 3, 0), Empowered Shadow Lance 222 |
| Blood-Queen | 27 (7, 9, 10), Shroud 91 deaths | 2 (0, 0, 0), Shroud 795 |
| Valithria | 29 (9, 9, 10) | 0, peak median 75%, best 85% |
| Lich King | 0, closest 59% (median unchanged) | 0, 84% |
| Saurfang | 30 (10, 10, 10) | 30 (10, 10, 10) |
| Sindragosa | 0, closest 19% | 0, 73% |

Valithria 25H: portal-healer Twisted Nightmares deaths 30 (51), stacks at
death median 29; first portal-healer death at a median 4:05 (4:58), now
mostly to add melee (Blistering Zombie 46, Gluttonous Abomination 30).
Marrowgar 25H lost three design-B pulls with no Marrowgar or shared code
changed since `ab30657c7` (the first tank died to Bone Slice). Council 25N
wipes: Flames on two ranged at 4:14, Taldaram's tank at 1:57.

**Window 152, build `ab30657c7`** (2026-12-13): round 16 (Putricide,
Council, Lich King, Valithria, Blood-Queen r16, Deathwhisper r15, Rotface
r14, Marrowgar r13, Festergut r12, Saurfang and Sindragosa r7), all 11 bosses
at both difficulties; reports in the session scratchpad `window152/`, no
crash, 660 of 660 pulls valid. Valithria was stuck on `suppressers on her`
(trace reader only); the Lich King was stuck on `add tank` and built only
decision 190. Kills (clean per design A, B, C):

| Boss | 25n | 25h |
|---|---|---|
| Marrowgar | 30 (10, 10, 10) | 30 (10, 10, 10), Bone Slice 9 |
| Deathwhisper | 30 (10, 9, 10) | 0, closest 28% |
| Festergut | 30 (10, 10, 10) | 22 (3, 7, 8), Gaseous Blight 300 |
| Rotface | 30 (10, 10, 10) | 30 (8, 9, 10) |
| Putricide | 0, closest 27%, Expunged Gas 259 in 22 pulls (62 in 7), Gaseous Bloat 97 (168) | 0, 79% |
| Council | 30 (10, 10, 9) | 3 (2, 0, 0), Empowered Shadow Lance 217 |
| Blood-Queen | 29 (10, 10, 9), Shroud 27 deaths | 0, closest 0.7%, Shroud 815 |
| Valithria | 30 (9, 10, 9) | 0, peak median 70%, best 80% |
| Lich King | 0, closest 39% | 0, 85% |
| Saurfang | 30 (10, 10, 10) | 30 (10, 10, 10) |
| Sindragosa | 0, closest 23% | 0, 75% |

Valithria 25H: portal-healer Twisted Nightmares deaths 51 (38 on
`347e9b710`), first portal-healer death at a median 4:58 (3:43).

**Window 151, build `347e9b710`** (2026-12-13): round 15 (Putricide,
Council, Lich King, Valithria, Blood-Queen r15, Deathwhisper r14, Rotface
r13, Marrowgar r12, Festergut r11, Saurfang and Sindragosa r6), all 11 bosses
at both difficulties; reports in the session scratchpad `window151/`, no
crash, 660 of 660 pulls valid. Deathwhisper was stuck on the Deformed kite,
docs only. Round 16 builds decisions 179-190. Kills (clean per design A, B,
C):

| Boss | 25n | 25h |
|---|---|---|
| Marrowgar | 30 (10, 10, 10) | 28 (9, 8, 10), Bone Slice 63 (55 in two tank-death wipes) |
| Deathwhisper | 30 (10, 10, 10) | 0, closest 30% |
| Festergut | 30 (10, 10, 10) | 20 (3, 6, 9), Gaseous Blight 290 |
| Rotface | 30 (10, 10, 10) | 30 (8, 10, 9) |
| Putricide | 0, closest 3.6% | 0, 79% |
| Council | 29 (9, 9, 10) | 4 (0, 1, 1), Empowered Shadow Lance 270 |
| Blood-Queen | 26 (8, 8, 10), Shroud 94 deaths | 0, closest 1.3%, Shroud 745 |
| Valithria | 30 (10, 9, 10) | 0, peak median 70%, best 80% |
| Lich King | 0, closest 39% | 0, 86% |
| Saurfang | 30 (10, 10, 10) | 30 (10, 10, 10) |
| Sindragosa | 0, closest 14% | 0, 72% |

Valithria 25H: portal-healer Twisted Nightmares deaths 38 (19 on
`852104884`), first portal-healer death at a median 3:43 (4:08).

**Window 150, build `852104884`** (2026-12-12): round 14 (Putricide,
Council, Lich King, Valithria, Blood-Queen r14, Deathwhisper r13, Rotface
r12, Marrowgar r11 plus its floor-edge fix, Festergut r10, Saurfang and
Sindragosa r5), all 11 bosses at both difficulties; reports in the session
scratchpad `window150/`, no crash, 660 of 660 pulls valid. Putricide and
Rotface were stuck, docs only. Round 15 builds decisions 158-178; the user
held windows and lanes after 150 (2026-12-12) and lifted the hold on
2026-12-13. Kills (clean per design A, B, C):

| Boss | 25n | 25h |
|---|---|---|
| Marrowgar | 30 (10, 10, 10) | 29 (10, 9, 10), no fall deaths |
| Deathwhisper | 30 (10, 10, 10) | 0 |
| Festergut | 30 (10, 10, 10) | 21 (3, 7, 9), Gaseous Blight 270 |
| Rotface | 30 (10, 10, 9) | 29 (8, 7, 9) |
| Putricide | 0, closest 7.5% | 0, 79% |
| Council | 30 (10, 10, 10) | 4 (0, 0, 0) |
| Blood-Queen | 28 (8, 10, 9), Shroud 67 deaths | 1 (0, 0, 0), closest 1.5%, Shroud 815 |
| Valithria | 26 (10, 8, 8) | 0, peak median 75%, best 80% |
| Lich King | 0, closest 42% | 0, 84% |
| Saurfang | 30 (10, 10, 10) | 29 (10, 10, 9) |
| Sindragosa | 0, closest 23% | 0, 71% |

Valithria 25H: portal-healer Twisted Nightmares deaths 18 (89 of 120 on
`f12edcb70`); add melee now kills them (Blistering Zombie 52, Gluttonous
Abomination 30), first at a median 4:08 (3:19 on `5d8570dba`).

**Window 149, build `5d8570dba`** (2026-12-12): round 13 (Putricide,
Council, Lich King, Valithria, Blood-Queen r13, Deathwhisper r12, Rotface
r11, Marrowgar r10, Festergut r9, Saurfang and Sindragosa r4), all 11 bosses
at both difficulties; reports in the session scratchpad `window149/`, no
crash. Festergut's pulls mostly void: DC saw him engaged before its start
step (25n 26 of 30, 25h 16 of 30; none on `2ecfc013c`). Round 14 builds
decisions 149-157. Kills (clean per design A, B, C):

| Boss | 25n | 25h |
|---|---|---|
| Marrowgar | 30 (10, 10, 10) | 28 (8, 8, 10) |
| Deathwhisper | 30 (10, 10, 10) | 0, barrier mostly up |
| Festergut | 56 of 56 pulls, 4 valid | 23 of 47 pulls, 14 valid (0, 7, 1) |
| Rotface | 30 (10, 10, 10) | 30 (9, 8, 10) |
| Putricide | 0, closest 11%, median 60-61% | 0, 78-79% |
| Council | 29 (10, 9, 10) | 4 (0, 1, 0) |
| Blood-Queen | 25 (5, 8, 8), Shroud 219 deaths | 1 (0, 0, 0), Shroud 770 |
| Valithria | 30 (10, 9, 10) | 0, peak median 65-70%, best 80% |
| Lich King | 0, closest 45%, median 68% | 0, 84-86% |
| Saurfang | 30 (10, 10, 10) | 30 (10, 10, 10) |
| Sindragosa | 0, closest 24%, median 31-38% | 0, 70-78% |

**Window 148, build `f12edcb70`** (2026-12-12): round 12 (Putricide,
Council, Lich King, Valithria, Blood-Queen r12, Deathwhisper r11, Rotface
r10, Marrowgar r9, Festergut r8, Saurfang and Sindragosa r3), the enchant fix
and the runner's instance-reset fix; reports in the session scratchpad
`window148/`. The worldserver crashed at 16:34 UTC (a freed unit read through
a cached `UnitCalculatedValue`, fixed in `2ecfc013c`); Rotface, Blood-Queen
and Festergut 25n, Festergut 25h and Marrowgar reran on `2ecfc013c`
(`window148b/`). Kills (clean per design A, B, C):

| Boss | 25n | 25h |
|---|---|---|
| Marrowgar | 30 (10, 10, 10) | 27 (9, 8, 10) |
| Deathwhisper | 25 (10, 6, 8) | 0 |
| Festergut | 30 (10, 10, 10) | 23 (5, 5, 9) |
| Rotface | 30 (10, 10, 10) | 30 (9, 7, 9) |
| Putricide | 0, closest 12%, median 52-64% | 0, 76-84% |
| Council | 29 (8, 10, 10) | 0, closest 14% |
| Blood-Queen | 19 (2, 7, 6), Shroud 352 deaths | 0, closest 0.1% (Shroud 827) |
| Valithria | 27 (8, 8, 10) | 0 |
| Lich King | 0, closest 41%, median 68-69% | 0, 86-91% |
| Saurfang | 30 (10, 10, 10) | 30 (10, 10, 10) |
| Sindragosa | 0, closest 21%, median 25-32% | 0, 73-90% |

**Window 147, build `f6aff54e5`** (2026-12-12): round 11 (Putricide,
Council, Lich King, Valithria, Blood-Queen r11, Deathwhisper r10, Rotface
r9, Marrowgar r8, Festergut r7, Saurfang and Sindragosa r2), before the
enchant fix (decision 135); reports in the session scratchpad `window147/`.
44 pulls started 13:53-14:00 UTC ended `mapgone` (the raid instance reset
at 14:00 UTC, probably) yet counted; kills below leave them out. Kills
(clean per design A, B, C):

| Boss | 25n | 25h |
|---|---|---|
| Marrowgar | 27 of 28 | 10 of 11 |
| Deathwhisper | 29 of 29 (8, 10, 10) | 0 |
| Festergut | 19 of 19 | 18 of 28 (1, 6, 7) |
| Rotface | 30 (10, 10, 10) | 30 (9, 9, 9) |
| Putricide | 0, closest 34%, median 49-60% | 0, 79-83% |
| Council | 26 (7, 9, 7) | 0, closest 22% |
| Blood-Queen | 17 of 21 | 0, closest 3.4% (Shroud 807 deaths) |
| Valithria | 28 (9, 8, 8) | 0 |
| Lich King | 0, closest 46%, median 68% | 0, 86-92% |
| Saurfang | 30 (10, 10, 10) | 23 (6, 7, 10) |
| Sindragosa | 0, closest 20%, median 30% | 0, 68-91% |

**Window 145, build `f094c7a60`** (2026-12-12): the merged lanes (Festergut
r6, Rotface r8, Deathwhisper r9, Blood-Queen, Council, Putricide, Valithria,
Lich King r10, Saurfang and Sindragosa r1) plus an upstream merge; reports and `guide-sum.md` in the
session scratchpad `window145/`. Kills (clean per design A, B, C):

| Boss | 25n | 25h |
|---|---|---|
| Marrowgar | 30 (10, 8, 10) | 29 (10, 9, 10) |
| Deathwhisper | 30 (9, 10, 10) | 0 |
| Festergut | 32 of 32 (10, 10, 9; one C pool no valid pull) | 9 (1, 1, 5) |
| Rotface | 30 (10, 10, 10) | 29 (5, 9, 4) |
| Putricide | 0, closest 9.7% (8 before) | 0, wipes at 78-82% |
| Council | 26 (7, 6, 9) | 0 (13 before), wipes at 2:02 |
| Blood-Queen | 26 (8, 6, 7) | 1 |
| Valithria | 27 (7, 7, 9) | 0 |
| Lich King | 0, median 68%, closest 39% | 0, median 90% |
| Saurfang (smoke, 3 a size) | 3 | 1 |
| Sindragosa (smoke, 3 a size) | 0, 69-82% | 0, 85-97% |

Regressions: Putricide 25n Expunged Gas 4.7 to 18.4 deaths a pull since the
round 10 wall tanking; Council Taldaram's holder holds him 13% of the time
(Taldaram melee 10.2 a 25h pull). Berserk bosses slipped (Blood-Queen 25n
Shroud of Sorrow 1.8 to 7.2 a pull, Festergut 25h 15 to 9 kills); kills ran
1-2% longer, Marrowgar's too, the one boss with no round of its own between
the builds. Soulstones (decision 129) were dealt in
15 of 30 25h pulls, 13 of 77 carriers, 10 died stoned, 2 passed it on;
Unbound Plague killed 31 of ~960; the setting is off again. The victim
blink fired 11 times over 107 rooted mages and warlocks, 5 far mages stayed.

**Guide build `f1cd37a61`** (decision 62): the eleven video guide lanes are
merged and polishing waits for the user. Its window pulled each stage A boss
30 times at 25n and 25h on the decision 61 comps; clean pulls per design A, B,
C (kills of 30 in brackets):

| Boss | 25n | 25h | Before the guides (25n; 25h) |
|---|---|---|---|
| Marrowgar | 10, 10, 10 (30) | 10, 9, 10 (29) | done |
| Deathwhisper | 10, 10, 10 (30) | 0 (0) | passed; 0 |
| Festergut | 10, 10, 10 (30) | 2, 1, 8 (15): the 5:00 berserk | passed; 8, 6, 10 |
| Rotface | 10, 10, 10 (30) | 4, 2, 9 (29): Big Ooze melee | passed; 7, 6, 9 |
| Putricide | 2, 2, 4 (8) | 0 (0) | 0-2 kills; 0 |
| Council | 10, 10, 8 (30) | 3, 2, 4 (13) | 7, 9, 10; 4 kills |
| Blood-Queen | 8, 10, 10 (29) | 0 (1): Shroud of Sorrow, her berserk | passed; 1 kill |
| Valithria | 6, 6, 6 (22) | 0 (0) | 0-2 kills; 0 |
| Lich King | 0 (0), pulls last ~10 min | 0 (0) | 0; 0 |

Guide checks (`--guide`) that rarely pass, the leads for the next rounds:
Valithria's halves never run (`vd.side` never written), hunters on zombies 2 of
60, suppressers slowed 1 of 60; council vortex spread 1 of 60, kinetic bombs 4
of 60; Deathwhisper Deathchill Blast kicked 0 of 29 at 25h; Blood-Queen saved
buttons 2 of 30 at 25h; Festergut tank buttons at 3 Inhaled 11 of 60;
Putricide no add at a transition 3 of 51.

Guide questions the lanes left (each recommends keeping the current tactic;
all answered in decisions 63-97, no lane launched yet; then the extra
batch of every tactic a lane left out or kept different on its own judgment,
rows in each lane's tactic table, since the user disagrees with some, in
three parts of 10, the last ending with one line of server impossibilities):
all three parts answered in decisions 98-123; every guide question is
settled, and the lane briefs take decisions 63-123 on the user's go.

Phases 1-4 done. DC stage A is merged into `local/wrath-raid-tests`, start
fixes in DC `330a81b`; the runner takes raids `iccn` and `icch`. The smoke
window (w122, then w124 after `330a81b`) got a valid pull of every stage A row
on each of `iccn1`-`iccn3` and `icch1`-`icch3`, all traces `--verify` clean but
four (below).

| Boss | 25n | 25h | Leading deaths in the wipes |
|---|---|---|---|
| Marrowgar | 3 kills | 3 wipes | Bone Slice (84 of 92) |
| Deathwhisper | 3 kills | 3 wipes | Cult Fanatic melee, Shadow Cleave |
| Festergut | 3 kills | 1 kill, 2 wipes | the 5:00 berserk (Gaseous Blight) |
| Rotface | 3 kills | 3 kills, up to 18 deaths | Big Ooze melee, Vile Gas |
| Putricide | wipes | wipes | Ooze Eruption, Mutated Transformation, Expunged Gas, Gaseous Bloat; his melee at 25n |
| Council | 1 kill, 2 wipes | 3 wipes | Empowered Shadow Lance, Taldaram and Valanar melee, Flames |
| Blood-Queen | 3 kills | 3 wipes | Shroud of Sorrow from ~4:40 (berserk 5:30), Blood Mirror at the pull |
| Valithria | wipes | wipes | add melee (Gluttonous Abomination, Blistering Zombie), Lay Waste near 9:00 |
| Lich King | wipes | wipes | Shambling Horror melee, Shockwave, Infest; 25h never leaves phase one, 25n reached two once |

Next: one polish lane per wiping boss (`g-polish.PLAN.md`), each launched
only on the user's go; then stage B. Trace faults for RaidObs: two council 25n
traces reference an unnamed guid, two Blood-Queen 25h traces record a death
with both a blow and a cause.

ICC is not in the loop yet. Its bosses: Marrowgar, Deathwhisper, Festergut,
Rotface, Putricide, Blood Prince Council, Blood-Queen, Valithria, Lich King
(stage A). Pools `iccn1`-`iccn30` (25n) and `icch1`-`icch30` (25h) hold the
members of `uld1`-`uld3`, tier 16, created and re-geared on 2026-12-05 under
the ICC gear rules (`docs/systems/raid-test-runs.md`): normal 255.7-256.4,
heroic 264.8-265.4, at most one Ashen Verdict ring a member, the quill and
the wand worn by nobody. The lane brief is `g-polish.PLAN.md` beside this
file; each boss's log is `polish/<trace slug>.md` here, naming its scenario
and reader. Recheck the combat reaches stated in `deathbringer-saurfang.md`,
`sindragosa.md` and `blood-prince-council.md` against core `2026_11_06_01`,
which rewrote them after those docs were written.

## Decisions (the user, from 2026-12-05; record each later ICC answer here)

1. **Zone buff** (Strength of Wrynn / Hellscream's Warsong) off in every ICC
   row: `preData` `SetInstanceData(251, 0)` removes the aura, so every build is
   tested under the same condition. Live server: `ICC.Buff.Progressive` on,
   level 0 (5%), growing 5% per weekly lockout with a Lich King kill on the
   server. Only a kill by a raid with a real player counts (2026-12-06): core
   `inst` `RaidHasRealPlayer` wants a player in the instance, or in the group
   of one, with a client connection; bots and the DC driver have none, so test
   kills never raise it.
2. **Order:** stage A, then stage B, the Gunship last (stage C). The trash
   encounters with fork strategies of their own (Rotting Frost Giant, Stinky and
   Precious, Blood Prince trash, Svalna's Ymirjar, Rimefang and Spinestalker,
   the Sindragosa gauntlet's waves) get no rows.
3. **Sindragosa's prerequisite:** kill whelps, handlers and drakes on the fresh
   instance before the first pull (a new generic DC step), so the row tests
   Sindragosa alone.
4. **Loop:** ICC is made ready to join but joins only once Ulduar, ToC and OS
   are finished. Then a smoke window on the user's go (each built row once on
   `iccn1`-`iccn3` at 25n and `icch1`-`icch3` at 25h), then the loop's boss
   groups under its done rule, 25n on `iccn*` and 25h on `icch*` first, the
   10-man checks after.
5. **Where DC work lands:** DC worktree branch `rt/dc-icc` from
   `local/wrath-raid-tests` (the loop's rebuild builds DC's checked-out branch,
   so a broken commit there stalls it), compile checked, merged by hand between
   windows like earlier `rt/dc-*` lanes.
6. **Gear:** quill 49686 and wand 50204 are in
   `AC_PLAYERBOTS_UNOBTAINABLE_ITEMS` (`configurationOverrides/Playerbot.env`);
   all 60 ICC pools were re-geared on it and nobody wears either.
7. **Two tanks** for every ICC boss at 10 and 25 (2026-12-07): no lane proposes
   a third. Deathwhisper at 25 replaced by decision 61.
8. **Four healers at 25** stay unless a fifth is shown necessary (2026-12-07):
   first make the four perform, mana included (druids Innervate healers, not
   DPS). A fifth healer is asked only with evidence that nothing else closes
   the gap. Replaced by decision 61; druids still Innervate healers.
9. **Putricide ranged layout** (2026-12-07): casters and healers in one loose
   group on one side of his spot, hunters behind them, instead of rings round
   him.
10. **Valithria at 25** (2026-12-07): one raid healer and three portal
    healers instead of two and two; Suppressers die right after the
    skeletons, ahead of the other adds.
11. **Lich King phase one** (2026-12-07): damage dealers kill each Shambling
    Horror once the add tank holds it, keeping him above 70% while one lives,
    instead of leaving them to the plague.
12. **The loop runs without asking** (2026-12-07): rounds, merges and windows
    follow `docs/systems/raid-test-runs.md` `## The loop` for every ICC boss,
    wave 2 included; the user hears once per window and answers plan
    questions then.
13. **Deathwhisper add waves** (2026-12-07): tanks wait 24 yd in front of their
    side's middle door before each wave instead of on her; a door's spawn point
    sits in a walled passage that hides the side's other two doors.
14. **Deathwhisper entrance add** (2026-12-07): hunters Misdirect it onto the
    nearer tank as it spawns.
15. **Festergut spores at 25** (2026-12-07): ranged and healers form two spore
    groups instead of one far stack.
16. **Rotface Big Ooze** (2026-12-07): the two players whose oozes merge into a
    new Big Ooze take a physical immunity first: their own (Divine Shield, Ice
    Block, Deterrence), else a paladin bot's Hand of Protection, else none.
17. **Rotface healers on heroic** (2026-12-07): healers move to the outer ring
    if the newest window still shows early Vile Gas landing on melee or tanks.
18. **Blood Prince Council on heroic** (2026-12-07): Valanar and Taldaram get a
    tank each and a warlock tanks Keleseth and his nuclei; normal keeps one
    tank on both. Still two tanks (decision 7).
19. **Festergut threat redirection** (2026-12-07): hunters and rogues spend
    every Misdirection and Tricks of the Trade, on cooldown through the whole
    fight, on the tank holding him (the tank taking over around a swap), never
    on a damage dealer, so damage dealers stay under the threat brake as the
    raid's damage grows.
20. **Blood-Queen at 25 heroic** (2026-12-07): no fifth healer; two more rounds
    on her heroic deaths, then her 25H done rule is waived if no setup passes.
    The healer count is replaced by decision 61.
21. **Blood-Queen fear** (2026-12-07): one priest keeps its Fear Ward through
    the first Incite Terror for the second one's shadows carrier.
22. **Rotface healers on heroic, two healers** (2026-12-07): decision 17's
    outer ring needs at least 3 bot healers; with 2 they stay inside.
23. **Blood Prince Council on normal** (2026-12-07): while the tank holding
    Valanar and Taldaram is over 20 yd off his spot, the healers at his spot
    walk to within 36 yd of it.
24. **Putricide gas cloud** (2026-12-07): the abomination is still ridden only
    while puddles crowd his spot, but a rider holding 45+ energy stays mounted
    until the next cloud is slowed.
25. **Valithria kill order** (2026-12-07): worms before archmages.
26. **Valithria heroic zombies** (2026-12-07): on heroic, ranged kill zombies
    right after the suppressers.
27. **Blood-Queen Tremor Totem** (2026-12-07): each shaman bot drops Tremor
    Totem where its party stands, timed so a pulse lands just after each
    Incite Terror; its party stays within 30 yd of it through the fear, and
    its earth totem goes back after. Fear Ward (decision 21) still covers the
    shadows carrier.
28. **Marrowgar spikes** (2026-12-07): a Bone Spike holding a healer goes first
    for every damage dealer that reaches it.
29. **Deathwhisper phase 1** (2026-12-07): ranged damage dealers stay on her
    through phase 1 while melee kill the adds. Not gated to heroic if it
    clearly improves the fight overall; heroic only if normal loses by it.
30. **Heroic-only changes** (2026-12-07): a change runs at every difficulty
    unless the mechanic it answers exists only on heroic, or a window shows
    normal loses by it.
31. **Valithria abomination** (2026-12-07): after the worms, ahead of the
    archmages.
32. **Blood Prince heroic stand-in** (2026-12-07): Keleseth's stand-in
    (decision 18) is a DK damage dealer, then a paladin damage dealer, then a
    warlock.
33. **Lich King leftover spirits** (2026-12-07): phase 2 spirits nobody took
    are held 12+ yd north of the spare tank's spot, navprobed first.
34. **Blood-Queen 10-man Fear Ward** (2026-12-07): at every fear the keeper
    wards the first fear target without a ward.
35. **Blood-Queen melee groups** (2026-12-07): melee stand in five small groups
    (behind her, ±60°, ±120°) at every difficulty.
36. **Rotface Vile Gas overflow** (2026-12-07): on heroic, a healer or ranged
    left without an outer spot takes one about 16.5 yd out in the widest clear
    gap.
37. **Valithria zombies at every difficulty** (2026-12-08): decision 26 runs on
    normal too (decision 30).
38. **Putricide ooze stack** (2026-12-08): the players stacked on the ooze's
    target stay there until the ooze dies, at every difficulty.
39. **Lich King healers** (2026-12-08): four healers stay at 25; check the
    strategy against the guides instead. The healer count is replaced by
    decision 61.
40. **Blood-Queen at 25 heroic** (2026-12-08): replaces decision 20's waiver.
    Her 25H target stays 8 kills of 10, deaths not counted; check the strategy
    against the guides.
41. **Deathwhisper healers** (2026-12-08): healers stay within 40 yd of the
    tanks.
42. **Deathwhisper phase 1 melee** (2026-12-08): melee kill fanatics before
    adherents, at every difficulty.
43. **mod-dungeon-scale** (2026-12-08): two local module commits: the mana
    percent on a rescale is computed in floating point, and the gunship faction
    code skips a map with no players.
44. **Blood-Queen bite order** (2026-12-08): a bite goes to the damage dealer
    with the most damage done on her that the biter reaches in its 10 s,
    nearest as the tie-break, at every difficulty.
45. **Blood-Queen heal collisions** (2026-12-08): no change to the shared heal
    pick; at Blood-Queen only, raid healers may skip a member another healer's
    direct heal is already on, where that helps her fight.
46. **Blood-Queen threat redirection** (2026-12-08): hunters and rogues spend
    Misdirection and Tricks of the Trade on the main tank on cooldown, at every
    difficulty, as decision 19 does at Festergut.
47. **Lich King Infest shields** (2026-12-08): in phase one each priest bot
    shields members without Weakened Soul, lowest health first, from 8 s
    before each Infest, ahead of its other heals.
48. **Lich King Soul Reaper externals** (2026-12-08): planned externals (Hand
    of Sacrifice, Divine Guardian, Aura Mastery, Pain Suppression, Guardian
    Spirit) on each Soul Reaper, once the tank deaths at phase two's start are
    fixed.
49. **Marrowgar 10-man heroic spikes** (2026-12-08): at 10H, melee also break a
    Bone Spike holding a ranged player, walking out to it. Heroic only: there a
    spike has 113k health against 39k at 10N. Not built: decision 50.
50. **Marrowgar done** (2026-12-08): good enough as on `f89dd28f9` (25N, 25H and
    10N pass, 10H 6/6/9 clean); his 10H rule is waived and he gets no more
    rounds.
51. **Blood Prince stuck rule** (2026-12-08): waived for 25H Keleseth's
    Empowered Shadow Lance while each round's fix holds for its own cause;
    the rounds stop once one fails.
52. **Rotface main tank death** (2026-12-08): once no tank holds him for 2 s,
    the other tank takes him and hands the oozes to a DK or paladin damage
    dealer, as the one-tank rule does at the pull.
53. **Valithria kill order** (2026-12-08): skeleton, worm, suppresser, zombie,
    abomination, archmage, replacing the orders of decisions 10, 25, 31 and 37.
54. **Putricide heroic transition** (2026-12-08): on heroic the abomination's
    rider stays mounted from his 85% until phase two resumes and spends its
    phase one energy only on clouds (decision 24 still holds on normal).
55. **Blood-Queen mirror tank** (2026-12-08): one direct healer per design (not
    a discipline priest) puts the Blood Mirror tank first, at every difficulty.
56. **Deathwhisper entrance add** (2026-12-08): Misdirection puts it on the
    tank holding the fewest adds, the nearer on a tie, replacing decision 14's
    nearer tank.
57. **Deathwhisper tank defensives** (2026-12-08): a tank holding a Cult or
    Deformed Fanatic presses its weakest defensive first from 60% health; other
    tanks keep 35%. Every difficulty.
58. **Festergut spore bursts** (2026-12-08): for 8 s after each spore burst,
    and while he has 2-3 Inhaled Blight stacks and the tank he is on is under
    50%, the holy paladin and discipline priest heal that tank first. Festergut
    only; the shared heal pick stays unchanged.
59. **Lich King phase two Infests** (2026-12-08): decision 47's shields also
    before phase two Infests, once a window shows the phase one shields work.
60. **Putricide transition on normal** (2026-12-08): decision 54 runs on normal
    too.
61. **Guide comps** (2026-12-09): five healers at 25 for every ICC boss and
    three tanks for Deathwhisper at 25, within the guides' ranges; 10-man stays
    two tanks and two healers. Deathwhisper's third tank has no side or door
    stand of its own yet.
62. **Video guides** (2026-12-09): fold each boss's video guide into its
    strategy, drop the dead code, and add observability that shows whether each
    tactic happens (one lane per boss, `g-guides.PLAN.md`); then one window
    for kill data and no polish rounds after it until the user says. A guide
    tactic replaces an earlier answer on the same point: it replaced 17, 24,
    48, 53, 54 and 60, and amended 29 and 42.
63. **Guide questions kept** (2026-12-11): Marrowgar's healers stay next to
    him and the Bone Storm soaks stay a triangle; Saurfang gets no Divine
    Intervention on marks for now.
64. **Deathwhisper phase 1 corners** (2026-12-11): the guide's setup replaces
    decision 13: the raid on her platform between the pillars, each side's
    tank bringing its adds up the steps to the platform corners, a Frost Trap
    between them.
65. **Deathwhisper Deformed Fanatic** (2026-12-11): kited while casters kill
    it, as the guide does, instead of tanked in place.
66. **Deathwhisper shades** (2026-12-11): first find out whether a Vengeful
    Shade explodes only on reaching its target or on touching any player, then
    improve getting away from it. On `f1cd37a61` 25h, 43 blasts hit 150
    players and killed 38 in the 20 pulls past the barrier; 25n, 15 blasts hit
    one player each.
67. **Deathwhisper tank takeover** (2026-12-11): the tank taking her over fires
    its damage cooldowns, so damage dealers break less. Today tanks fire them
    when a real player orders the pull, where they are mostly wasted.
68. **Saurfang Frost Trap** (2026-12-11): hunters Frost Trap the beasts'
    spawn, the first one before the pull. Check how long an untriggered trap
    lasts against the first wave's timing.
69. **Saurfang beast kiting** (2026-12-11): a beast's target kites it, with
    Blink, and warlocks with a Demonic Circle placed before the pull.
70. **Saurfang opening spots** (2026-12-11): the raid takes its spread spots
    before the pull.
71. **Festergut questions kept** (2026-12-11): the swap at 9 Gastric Bloat
    (a bubble only when nobody can take him), and personals at Pungent Blight
    only for a bot the hit would leave under 25%.
72. **Festergut Hand of Sacrifice** (2026-12-11): a paladin casts it on the
    tank at 3 Inhaled Blight; the other healers keep HoTs on that paladin to
    offset the damage it takes over.
73. **Rotface rings** (2026-12-11): the two rings stay; find why bots still
    die on them and fix it.
74. **Putricide raid covers** (2026-12-11): Divine Sacrifice on each Ooze
    Eruption, Divine Sacrifice and Aura Mastery in turn in phase 3, built in
    Putricide's strategy alone (like Marrowgar's `lm.cover`), no change to
    the shared raid covers.
75. **Putricide plague soulstones** (2026-12-11): build the guide's soulstone
    way of handling phase 3 Mutated Plague beside the taunt rotation, a
    setting choosing between the two. On `f1cd37a61` 25n the plague killed 24
    in 5 of 30 pulls.
76. **Putricide plague heals** (2026-12-11): healers heal Mutated Plague
    holders first, a pick for Putricide alone; the shared heal pick stays.
77. **Council stacking** (2026-12-11): as the sheet, the raid stacks behind
    Keleseth in his phase, ranged and healers together in Taldaram's, instead
    of the spread grid.
78. **Council stair-top tanks** (2026-12-11): Valanar and Taldaram tanked on
    top of the stairs, as the sheet; new spots navprobed first.
79. **Council heroic tanks** (2026-12-11): the sheet's jobs, a tank on
    Keleseth (its blood DK where a design has one), the other on Valanar, a
    fury warrior on Taldaram, replacing decision 18's heroic split and 32's
    stand-in order. Revisit after some windows.
80. **Council tanks on normal** (2026-12-11): decision 79's jobs at normal
    too, replacing decision 18 there; backed out at 25N if a window puts it
    under its done rule.
81. **Blood-Queen Pact cover** (2026-12-11): Aura Mastery or Divine Sacrifice
    on each Pact of the Darkfallen, as the video.
82. **Valithria dream heals** (2026-12-11): try the video's tenacity hunter
    pet inside her, Beaconed by the holy paladins who Holy Light the pet, but
    the strategy must win without it; the main lever is building the
    Emerald Vigor stacks from the dream clouds.
83. **Sindragosa Instability** (2026-12-11): carriers keep the sheet's hold
    at 3 Instability in phases 1-2, not the video's full stop.
84. **Sindragosa healer carriers** (2026-12-11): healer carriers stop casting
    in phase 3 too, like the damage dealers.
85. **Sindragosa healer split** (2026-12-11): the sheet's 3 healers on the
    tanks and 2 on the raid, a pick in Sindragosa's strategy, not the shared
    heal engine.
86. **Lich King Defile spread** (2026-12-11): the raid spreads for each
    Defile, as WT and the video.
87. **Lich King Val'kyr drag** (2026-12-11): drag him to the Val'kyrs to
    cleave them, on a path keeping his frontal and the Raging Spirits' cones
    off the stack.
88. **Lich King edge casters** (2026-12-11): warlocks and hunters stand near
    the edge for the Val'kyrs and come back up with Demonic Circle: Teleport
    or Disengage.
89. **Blood-Queen first vampire** (2026-12-11): a hunter Misdirects onto the
    planned first vampire, the best single-target damage dealer, before her
    15 s bite, then back onto the tank (decision 46). The bite goes to the
    highest-threat player other than her tank, the Blood Mirror tank and a
    vampire (`VampiricBiteTargetSelector`).
90. **Lich King Enrage** (2026-12-11): no Anesthetic Poison; Tranquilizing
    Shot and stuns stay. On `f1cd37a61` 25H, 0-2 of a pull's 4-6 Enrages
    stayed up.
91. **Lich King ghouls** (2026-12-11): the Drudge Ghouls are cleaved down, as
    the sheet. On `f1cd37a61` their melee killed 182 at 25H, in all 30 pulls.
92. **Lich King add tank** (2026-12-11): the add tank holds the Horrors beside
    him at the throne side, facing them away from the raid, as the video's
    map; the spot navprobed first. On `f1cd37a61` Shockwave killed 161 at
    25H, in 28 of 30 pulls.
93. **Lich King Val'kyr Infernal** (2026-12-11): no Infernal stun for now,
    revisited later. On `f1cd37a61` Val'kyrs dropped 15 players in 5 of 30
    25N pulls.
94. **Lich King Vile Spirits** (2026-12-11): Army of the Dead, stuns and
    knockbacks on them wait until pulls meet Vile Spirits, then revisited.
    On `f1cd37a61` 8 of 30 25N pulls reached phase three, all wiped before
    the first Vile Spirits.
95. **Lich King spirit Divine Sacrifice** (2026-12-11): a paladin casts
    Divine Sacrifice when a Vile Spirit reaches the raid.
96. **Lich King healer split** (2026-12-11): the sheet's two healers on the
    tanks, one free, two on the raid, a pick in his strategy alone. On
    `f1cd37a61` a tank was the first death in 15 of 30 25H pulls.
97. **Lich King soulstones** (2026-12-11): the sheet's four warlock-to-target
    pairs cut to our three warlocks: two healers and the tank, a pick in his
    strategy alone. Dead bots already self-resurrect with a stone.
98. **Lane skips kept** (2026-12-11): Marrowgar's spread fallback (the stack
    works), Deathwhisper's Curse of Torpor kicks (decurse) and death knight
    range tank (only for a raid without a third tank), Aura Mastery on
    Festergut's spore bursts (no spore death before his berserk on
    `f1cd37a61`).
99. **Deathwhisper phase 2 covers** (2026-12-11): as the sheet, Divine
    Sacrifice in turn for the Vengeful Shades' blasts (a shade drifts toward
    one player, so its blast is seen coming; with decision 66) and Aura
    Mastery with Frost Resistance Aura in turn for Frostbolt Volley. On
    `f1cd37a61` 25H, Volley killed 59 in 15 of 30 pulls, the blasts 38.
100. **Deathwhisper interrupters** (2026-12-11): one fixed interrupter per
    adherent spawn spot in both phases, and three players taking turns on her
    phase 2 Frostbolt, each with a backup. On `f1cd37a61` 25H, Deathchill
    Blast was kicked 0 of 29 times; Deathchill Bolt and Blast killed 33.
101. **Deathwhisper shade drag deferred** (2026-12-11): her tank moving her
    off a shade waits; it mostly helps real players who miss the shades.
    Revisited with more data.
102. **Saurfang Army of the Dead** (2026-12-11): cast about 10 s before the
    pull, counted from his intro, which runs on fixed core timers and ends in
    his attack; the lane checks the exact time.
103. **Saurfang rogue stun** (2026-12-11): a rogue builds combo points on a
    Blood Beast and Kidney Shots it, a backup to Hammer of Justice.
104. **Festergut opening spots** (2026-12-11): the raid takes its spread spots
    before the pull where they lie outside his aggro range (checked first);
    the rest walk in at the pull. At 25H his 5:00 berserk decides the fight.
105. **Rotface Big Ooze** (2026-12-11): first find why the Big Ooze reaches
    the raid; the sheet's fixed kite arc only if our route is the cause. On
    `f1cd37a61` its melee killed 92 at 25H (28 of 30 pulls) and 31 at 25N,
    its first victims mostly melee, ranged and healers.
106. **Rotface carrier freedom** (2026-12-11): Hand of Freedom on a slowed
    Little Ooze carrier, since freeing it gets the carrier to the Big Ooze
    sooner (read as Hand of Freedom: Hand of Protection removes no slow and
    drops the carrier's threat, turning its ooze on the raid).
107. **Lane skips kept, part 2** (2026-12-11): Putricide AoE taunts
    (revisited once the soulstone setting of decision 75 shows; the lane's
    "none in the roster" is wrong, every design has warriors), Blood-Queen's
    clock-timed covers (her first Whirl's bolts land after the sheet's 2:10
    Divine Sacrifice ends).
108. **Putricide ooze target escape** (2026-12-11): the player the green ooze
    chases uses Blink or Demonic Circle where a check shows it frees the
    ooze's root, and Nitro Boosts to kite; the stack on that player follows.
    On `f1cd37a61` Ooze Eruption killed 254 at 25H (28 of 30 pulls), 47 at
    25N.
109. **Putricide wall puddle** (2026-12-11): the raid stands so his first
    slime puddle lands near a wall, and the abomination leaves that puddle to
    grow as its energy reserve, as the video.
110. **Putricide pets** (2026-12-11): hunter and warlock pets join the stack
    on the ooze's target to share the eruption, once a check shows pets take
    a share on our core.
111. **Council opening spots** (2026-12-11): the raid takes its spots for the
    first empowered Valanar phase before the pull, as decisions 70 and 104;
    first find what the boss doc's "pre-pull stands would catch bots walking
    through" means.
112. **Council Keleseth tank heals** (2026-12-11): healers focus Keleseth's
    tank early, before Dark Nuclei build up on it, a pick in the council's
    strategy alone. On `f1cd37a61` 25H, Empowered Shadow Lance killed 182 in
    20 of 30 pulls.
113. **Council bomb landing** (2026-12-11): a priest's Divine Hymn after a
    Kinetic Bomb lands, council only; Divine Sacrifice stays on the Empowered
    Shock Vortex. Revisited later. On `f1cd37a61` 25H, landings killed 28 in
    16 of 30 pulls.
114. **Nitro Boosts budget** (2026-12-11): neither the video nor the sheet
    names them, but real raids use them. Each lasts 5 s at +150% speed on a
    3 min cooldown (55004, 54861), so a bot gets one to three a fight: find
    each ICC fight's best uses, where the run decides a death, and keep
    routine walks from spending them. On `f1cd37a61` bots spent a median
    per pull of 18 at Blood-Queen (Pact walks past 12 yd), 20-23 at
    Valithria, 26 at 25N Lich King, 6-7 at Deathwhisper, 5 at Putricide,
    none at Marrowgar, Festergut, Rotface or the council; about three in
    four pool members wear them. Blood-Queen's Pact walks past 20 yd keep
    them: a fast stack ends the Pact's damage.
115. **Valithria dream speed** (2026-12-11): the dreaming paladin puts Aura
    Mastery on Crusader Aura for more flying speed, more clouds (decision
    82).
116. **Valithria suppresser Frost Nova** (2026-12-11): each half's mage
    stands on its side's suppresser path and Frost Novas them as they pass.
    On `f1cd37a61` the suppresser slow check passed in 1 of 60 pulls.
117. **Sindragosa phase 2 tombs** (2026-12-11): the sheet's six tombs, two
    columns of three 10 yd apart, replacing the video's pairs at the stair
    foot; placed on the far side (decision 120), spots navprobed first.
118. **Sindragosa spare Aura Mastery** (2026-12-11): in phase 3 one more Aura
    Mastery fires when the raid's health drops below a line the lane sets.
119. **Lane choices kept, part 3** (2026-12-11): no Lay on Hands on Valithria;
    Sindragosa's damage-dealer carriers take the free spot nearest the raid
    (revisited later); the Lich King's loose center stack (13 spots 6 yd
    apart) and Soul Reaper covers (an external plus the tank's own button, no
    Hand of Salvation); Blood-Queen's Pact spot and spread spots instead of
    the sheet's marker and rings (revisited later); and left out as server
    facts or real-player only: Marrowgar immunities against spikes, Bone
    Storm bleed and stamina gear, dotting Putricide's green ooze, Valithria
    zombie stuns, Corrosion, a portal lockout and respecs, voice calls, the
    bite macro, WeakAuras, weekly quests, keeping Darnavan alive (he spawns
    when the instance rolls the Deprogramming weekly as DC marks Marrowgar
    done: 8 of 30 pulls at 25N and at 25H on `f1cd37a61`, killing nobody).
120. **Sindragosa on the far side** (2026-12-11): the whole fight moves to the
    far-side balcony, so the raid keeps damage on her while she flies: the
    tank holds her there in phases 1 and 3 with the raid beside her, and
    drags her back north after each landing (she always lands at (4419.2,
    2484.6, 203.4)). Every position is redone there and navprobed first: tank
    spot, raid flank, Unchained Magic nodes, the Blistering Cold run, phase 3
    tomb spots, and the air phase's tomb columns (decision 117), replacing the
    stair stage at x 4346. Checked first too: that she is in range and sight
    from the balcony while she beacons from (4476.0, 2484.4, 247.9) and bombs
    from (4525.6, 2485.2, 245.1) (`boss_sindragosa.cpp:163-165`). The video
    says that side has less room.
121. **Saurfang Typhoon** (2026-12-11): the balance druid (designs A and B)
    knocks a chasing Blood Beast back with Typhoon, part of decision 69's
    kiting. Area damage on the beasts stays out (Resistant Skin).
122. **Putricide phase 3 far from the table** (2026-12-11): the tank taking
    him in phase 3 waits far from his table, so his walk delays the plague
    stack his melee applies; the 10 s cast still lands at any range. With
    decision 109: whenever the tank moves him in phases 1-2, he is dragged
    along the walls, so puddles landing in melee grow into the walls
    (Wowhead).
123. **Lich King edge walk** (2026-12-11): in the last few percent before
    40%, after the current Val'kyr wave is dead, the tank drags him toward
    the edge, so his walk back to the center (passive, attackable,
    `boss_the_lich_king.cpp:783-790`) is free damage. At 70% the lane checks
    whether moving him past the throne-side spot gains more.
124. **Sindragosa far side kept** (2026-12-11): although no floor spot
    reaches her at the bomb station (4525.6, 2485.2, 245.1), only while she
    rises, beacons and lands (about 5-8 s an air phase); judged in her first
    window on `--guide` air damage against the ground deaths it costs.
125. **Talents stay** (2026-12-11): the `balance pve` premade
    (`PremadeSpecLink.11.0.80`, `PremadeSpecGlyph.11.0`) is not changed, so
    decision 121's Typhoon duty finds no caster in the pools; it stays built
    for a druid that knows Typhoon.
126. **Stage B rows `icc-deathbringer-saurfang` and `icc-sindragosa`**
    (2026-12-11): built now, brief `g-dc-stage-b.PLAN.md`.
127. **Polish focus: mechanics in every pull** (2026-12-12): a polish round
    picks the mechanic bots skip or botch in the most pulls and judges a fix
    by the pulls in which it is done (`g-polish.PLAN.md` steps 3-4); deaths
    are evidence, stop rules unchanged. Each window message lists the
    mechanics missed on bosses that already pass (`--guide` on their newest
    pulls), and the user picks which of those get rounds.
128. **Stage B row limits accepted** (2026-12-12): `icc-sindragosa` pulls use
    her lair-trigger re-fly, never her first fly-in or Sindragosa's Fury; on
    heroic its setup evade spends one of the 50 attempts; the full `icc` run
    lists her on its roster.
129. **Putricide soulstones tried once** (2026-12-12): decision 75 stays
    built for heroic Unbound Plague; `Playerbots.IccPutricideSoulstone` goes
    on for one 25H Putricide window (set in `Playerbot.env`, checked in the
    container's env), then off until the user decides from that window.
130. **Putricide victim blink** (2026-12-12): decision 108 as built: Blink
    and Demonic Circle leave the root on, so a rooted mage bot blinks toward
    its stack group when that group's centre is over 20 yd off, and a
    warlock bot teleports to its circle when the circle is 10 yd or more
    nearer that centre; neither onto a hazard.
131. **Every mechanic in every pull** (2026-12-12): every mechanic the bots
    skip or botch in any pull is polished until they do it in every pull it
    applies to, on bosses that pass the done rule too; a round fixes as many
    as it can root-cause independently, worst first. A boss is polished only
    when the done rule holds and every `--guide` check passes in every pull
    it applies to (a check shown wrong is fixed in its reader). Replaces
    decision 127's "the user picks which passed bosses get rounds".
132. **Putricide soulstones stay off** (2026-12-12): the setting keeps its
    default while heroic Putricide wipes before Unbound Plague matters
    (window 145: 31 of ~960 deaths).
133. **Upstream merge slowdown research** (2026-12-12): one research lane
    compares each class's damage between builds `f1cd37a61` and `f094c7a60`
    to find what in the upstream merge slowed kills 1-2% (brief
    `g-merge-dps.PLAN.md`).
134. **Round 11 lanes** (2026-12-12): Putricide and Council first (window
    145 regressions), then Lich King, Valithria, Deathwhisper, Festergut,
    Blood-Queen, Rotface, Sindragosa and Marrowgar (decision 131); Saurfang
    gets a full 30-pull window before a lane.
135. **Weapon enchant scoring fix** (2026-12-12): since upstream #2870
    (`df858fb7d`, `StatsCollector.cpp` flat damage procs ×14) the scorer
    puts Giant Slayer (giants only) over Berserking, and maintenance
    re-enchants every pool bot before each pull. One lane (brief
    `g-enchant-fix.PLAN.md`) gives no value to a proc limited to a creature
    type and raises Berserking's fixed value to its worth, before window
    148. Evidence: `merge-dps-findings.md`.
136. **Core fixes are the new normal** (2026-12-12): the off-hand penalty on
    Frost Strike's off-hand hit and Lava Lash (core #28719) and the
    single-use rogue T9 discount (core #28409) stay; berserk-bound bosses are
    judged at that damage.
137. **Council Taldaram on heroic** (2026-12-12): Valanar's tank holds
    Taldaram on heroic too, for one window, replacing decision 79's fury
    warrior (it died in 60 of 60 window 145 pulls); if paired swings kill
    that tank in over a quarter of heroic pulls, the split comes back as a
    question.
138. **Saurfang slot 11 dropped** (2026-12-12): the door shut between it and
    the raid blinds it; its holder joins the stack; ten slots still meet
    Blood Nova's 25-man minimum.
139. **Saurfang beasts** (2026-12-12): stack ranged take the melee beast
    instead of a far one; melee hit theirs only once it is stunned or on a
    tank.
140. **Saurfang trap hunters** (2026-12-12): hunters hold slots 4 and 5 so
    trap walks stop sharing Blood Novas; stands 12.75 yd clear of slots 2
    and 3 (navprobe) only if shares remain.
141. **Sindragosa heroic Unchained Magic** (2026-12-12): its carriers stop
    casting about 6.5 s before each Icy Grip until Blistering Cold ends.
142. **Sindragosa bomb hides** (2026-12-12): Frost Bomb hides spread over
    every held ice tomb so melee wear each to 20% before the release.
143. **Deathwhisper spare tank** (2026-12-12): a phase 1 stand that brings
    its adds to the Frost Trap spot.
144. **Valithria suppressers** (2026-12-12): melee meet them from 80 yd, not
    50, so packs die before they channel.
145. **Marrowgar covers** (2026-12-12): at most one 8-minute cover (Divine
    Hymn, Tranquility) is dealt per Bone Storm, so the next storm keeps one.
146. **Lich King Defile** (2026-12-12): bots spread 3 s before Defile is
    due.
147. **Saurfang beast taunts keep the swap** (2026-12-12): the free tank's
    main taunt stays ready for the rune swap, Scent of Blood windows
    included: it goes to a loose beast only when it is back before the next
    rune or another tank covers the swap. A loose beast it can't take that way
    gets a second taunt spell with its own cooldown (Righteous Defense, Death
    Grip, Mocking Blow: whatever the pool tanks know). The lane reports which
    pool tanks have one and how often a scented beast went untaunted.
148. **Deathwhisper normal ranged with no add in reach** (2026-12-12): a
    platform ranged bot with no add in reach hits her on normal too; if a
    window shows 25N breaking earlier or losing tanks in phase 1, they hold
    fire until an add comes in reach instead.
149. **Sindragosa Unchained Magic at takeoff** (2026-12-12): a heroic carrier
    keeps its ground node when she takes off, until Instability drops.
150. **Marrowgar unoffered saves** (2026-12-12): a personal save a bot casts in
    its window without being dealt one counts as passing.
151. **Marrowgar Aura Mastery** (2026-12-12): a hook that deals it, added only
    if `--covers` shows it never dealt.
152. **Deathwhisper Reanimated Adherent** (2026-12-12): on heroic a melee spot
    interrupter leaves its idle spot adherent to take a Reanimated Adherent.
153. **Council Inferno ball keep-out** (2026-12-12): kept; while a ball waits,
    bots 16.5 yd or more from it hold every walk toward it (reach, heal and
    bomb walks) up to 3 s. The lane watches healing.
154. **Council heroic stand-in with one tank left** (2026-12-12): Keleseth's
    stand-in stays where its last grab left it and lets him come, walking
    only for nuclei and back into healer reach.
155. **Blood-Queen first vampire** (2026-12-12): the plan picks the eligible
    damage dealer with the most threat on her at 8 s; a brake holding the
    others at 95% of its threat until the bite only if a window still misses.
156. **Blood-Queen bite target waits** (2026-12-12): at every difficulty, a
    player handed to a frenzied bot, not held and over 3 yd off pauses its
    stand walk until bitten or handed on; dodges, the Pact and shadows still
    win.
157. **Valithria portal healers under Twisted Nightmares** (2026-12-12): the
    next Valithria round keeps them alive with their stacks rather than
    gathering more: the raid healer and any free healer heal a portal healer
    first as it leaves the dream, dreamers heal each other before her when
    one runs low; stacks still never drop. On `f12edcb70` a portal healer died
    first in all 30 25H pulls (median 3:23, first tank 5:37), 89 of 120 to
    Twisted Nightmares at a median 26 stacks, taking 52k against 27k healing
    in their last 10 s.
158. **Valithria ranged on suppressers** (2026-12-12): ranged take their
    half's suppressers from 80 yd of her too (extending decision 144), built
    only while the traces still show suppressers channelling on her.
159. **Lich King spirits after a role flip** (2026-12-12): the new holder
    keeps its Raging Spirits at the leftover spot until the free tank taunts
    them off, then walks to (0, 3); measure the taunt lag first.
160. **Blood-Queen ground bite hold** (2026-12-12): dropped at every
    difficulty, the air hold kept; judged by bite-pair splash in the window.
161. **Council 25H tank split** (2026-12-12): back to decision 18's split
    (a tank each on Valanar and Taldaram, a DK damage dealer standing in on
    Keleseth), unless the traces show paired swings no longer killing
    Valanar's tank in more than a quarter of 25H pulls.
162. **Council Empowered Shock Vortex runners** (2026-12-12): more stage
    nodes within reach west of Valanar, so no melee runner shares a ranged
    node; every new node navprobed by the orchestrator before the merge.
163. **Council prince owners at 6 Prison stacks** (2026-12-12): an owner
    rests at 6 Shadow Prison stacks outside Keleseth's phase, nucleus walks
    included.
164. **Rotface carriers wade a flood** (2026-12-12): a carrier above 50%
    health whose infection would otherwise lapse may wade into a flood to
    merge with a Big Ooze trailing through it, freed by Hand of Freedom.
165. **Putricide kites keep polishing** (2026-12-12): the stuck rule is
    waived for the kites; rounds keep polishing them.
166. **Saurfang Tricks of the Trade** (2026-12-12): the stun rogue casts it
    on the free tank at each wave, keeping decision 103's stun.
167. **Saurfang back spawns** (2026-12-12): the stack and the melee on him
    stay within reach of the back spawns; revisited once 166 and 168 have
    pulled.
168. **Saurfang held front beast** (2026-12-12): once the melee beast dies,
    melee and stack ranged take a held beast within 9 yd of his spot.
169. **Saurfang Frost Trap timing** (2026-12-12): each trap goes down right
    after the last Blood Nova before the wave.
170. **Deathwhisper hold-fire fallback** (2026-12-12): decision 148's
    fallback is dropped; platform ranged hit her on normal with no add in
    reach.
171. **Sindragosa spare air tombs** (2026-12-13): once the 3rd Frost Bomb
    blasts, bots break every held tomb no bot needs as a hide for the 4th,
    keeping two or three.
172. **Sindragosa tank opening** (2026-12-13): HoTs and shields on both tanks
    during her fly-in and a tank cooldown on her first hits, at every
    difficulty.
173. **Lich King first Defile spread** (2026-12-13): a Val'kyr chaser already
    in range of its Val'kyr prespreads too, to a spot keeping that range.
174. **Lich King Soul Reaper externals** (2026-12-13): from phase two,
    Pain Suppression and Guardian Spirit are held for the Soul Reaper
    victim; Hand of Sacrifice stays free.
175. **Saurfang kite start** (2026-12-13): a kite starts once the best
    slot's lead drops under 0.75 s with the beast within 22 yd.
176. **Marrowgar walk back** (2026-12-13): from 2 s before Bone Slice
    resumes, the main tank holds where it stands until the off-tank is
    beside it, then finishes the walk; only while he is within 8 yd of his
    spot.
177. **Rotface first cure keeps polishing** (2026-12-13): the stuck rule is
    waived for `first cure` while each round's fix holds for its own cause;
    the rounds stop once one fails (decision 51's form).
178. **Rotface kiter freed** (2026-12-13): the nearest non-tank paladin bot
    with Hand of Freedom ready walks to 25 yd of a kiter slowed near to a
    root in a flood, casts, and goes back; keyed on the kiter's slow, not
    the difficulty.
179. **Deathwhisper Deformed kite keeps polishing** (2026-12-13): the stuck
    rule is waived for the Deformed Fanatic kite in decision 177's form;
    melee never pick a Deformed Fanatic and walk out of its reach from the
    transform cast's start, and a tank taunts one off a non-tank.
180. **Putricide kiter healed first** (2026-12-13): from the bloat's landing
    a healer bot in reach heals the kiter while fewer than 2 direct heals are
    on it, at every difficulty.
181. **Putricide abomination out of puddles** (2026-12-13): the abomination
    driver stays out of slime puddles except one it is eating for energy;
    no healer is assigned to it.
182. **Putricide transition hold on heroic only** (2026-12-13): the hold
    before each phase transition and its check run on heroic only, where
    the transition casts two more experiments; on normal Tear Gas stuns the
    adds (decision 30).
183. **Marrowgar engage spot** (2026-12-13): when the engage leaves him off
    his spot, the main tank moves him onto it, at every difficulty; no wait
    inside the door.
184. **Marrowgar walk-back wait as built** (2026-12-13): decision 176's wait
    for the off-tank holds through the whole normal phase while he is within
    8 yd of his spot, as round 12 built it; the lane judges whether to cut
    it back to 2 s before Bone Slice resumes.
185. **Council runner nodes in Valanar's phase** (2026-12-13): while Valanar
    is empowered, ranged leave nodes 5, 8, 14 and 15 to melee runners and
    take nodes 20-28 yd off him.
186. **Council 10H tanks** (2026-12-13): 10H keeps one tank on Valanar and
    Taldaram (decision 161 names 25H), revisited only if a 10H test shows
    paired swings killing it.
187. **Sindragosa Backlash keeps polishing** (2026-12-13): the stuck rule is
    waived for `backlash`; rounds keep polishing it (decision 165's form).
188. **Sindragosa asphyxiation keeps polishing** (2026-12-13): the stuck rule
    is waived for `asphyxiation` in decision 177's form.
189. **Blood-Queen first vampire on group 1's spot** (2026-12-13): from 8 s
    the planned first vampire stands on group 1's spot, behind her toward
    the centre, so her bite pulls her onto the ramp spot; the first vampire
    is planned at 10-man too.
190. **Lich King externals from the first winter** (2026-12-13): decision
    174's hold on Pain Suppression and Guardian Spirit starts at the first
    winter; phase one stays free.
191. **Marrowgar, Rotface and Saurfang done** (2026-12-13): good enough as on
    `ab30657c7`; they get no more rounds and decision 131 no longer applies
    to them. Their open questions close unbuilt. Windows keep their jobs as
    regression checks.
192. **Lich King add tank and enrage keep polishing** (2026-12-13): the stuck
    rule is waived for `add tank` and `enrage` in decision 177's form. Next
    for `add tank`: melee leave the Shockwave cone of a held Shambling
    Horror, and the free tank's dodge keeps to the outer side.
193. **Valithria suppressers keep polishing** (2026-12-13): the stuck rule is
    waived for `suppressers on her` in decision 177's form.
194. **Valithria heroic stack limit** (2026-12-13): on heroic only (Twisted
    Nightmares, decision 30), a portal healer at 25 or more stacks keeps
    clear of group bursts and takes one cloud a dream, 13 s or more in, so
    its stacks carry, never drop, and grow about one a wave; plus the drafted
    heal fixes (a low dreamer under 2 s of damage over time or 25% health
    takes a cast heal even before Vigor carries; a kiting portal healer casts
    instants on itself). Judged by `--stacks`. Narrows decision 157's "rather
    than gathering more" above 25 stacks: at 30 or more stacks portal healers
    died about 3 times as often (9 at 40 or more) and mostly healed each
    other.
195. **Council heroic stand-in fights Keleseth** (2026-12-13): in his phase
    Keleseth's stand-in walks into his melee reach once per hold and fights
    him there; decision 154 still holds outside his phase.
196. **Sindragosa tombs after landing** (2026-12-13): once she lands, melee
    DPS keep breaking the released air tombs until every prisoner is out,
    skipping tombs in her front half, the tanks on her.
197. **Sindragosa healers heal a falling tank on the way** (2026-12-13): a
    healer bot in heal reach of a tank under 50% stops its stand walk and
    heals until the tank is back above 50%; Cold runs, splash dodges and
    hides still go first.
198. **Blood-Queen first vampire and walk back keep polishing** (2026-12-13):
    the stuck rule is waived for `first vampire` and `walk back` in decision
    177's form.
199. **Putricide heal-first narrowed** (2026-12-13): decision 180 applies only
    to a kiter whose cloud carries Regurgitated Ooze, with never more than
    half the other living healers on one kiter (at 10-man one of two, never
    the last).
200. **Lich King hunter on the Shambling** (2026-12-13): while a Shambling
    Horror lives in phase one, the hunter bot nearest it keeps within 30 yd
    of it on its C side, behind the cone, then returns to its node.
201. **Valithria suppresser ranged stay put** (2026-12-13): ranged keep their
    positions while the sight walk is measured; if 25H still fails
    `suppressers on her` in 10 or more pulls, each half's ranged wait 30-35
    yd out toward their half's doors between waves.
202. **Valithria two clouds a dream at the stack cap** (2026-12-13): replaces
    decision 194's one cloud: a refresh under 6 s of Vigor and the carrying
    cloud 13 s or more in, since one cloud cannot carry the stacks (dream
    entry to entry 46.5 s against Vigor's 40 s).
203. **Festergut holder heal is one window** (2026-12-13): decision 58 fires
    only 8 s past a burst with 2-3 stacks and the holder under 50%, all
    together.
204. **Festergut opening and Vile Gas keep polishing** (2026-12-13): the stuck
    rule is waived for `opening` and `vile gas` in decision 177's form.
205. **Heroic pulls with the full zone buff** (2026-12-13): 25H test pulls run
    with the 30% zone buff (Strength of Wrynn 30%, what live raids reach after
    six weekly Lich King kills), applied by the test runner to every member and
    pet, since the buff level is server-wide; live settings stay untouched.
    Normal pulls keep decision 1. Why: at 1.3 boss health (`DungeonScale.env`),
    about ilvl 265 and no buff, Putricide and the Lich King are out of reach
    even when played cleanly (heroic blocker analysis, window 153). Built:
    DC `ccd324e` (brief `g-heroic-buff.PLAN.md`), the buff re-added every DC
    tick to members, pets and guardians on heroic ICC boss rows; a live pull
    confirms it by the DC log line `zone buff on N/N member(s), X/X pet(s)`
    at each pull start and 73828 `aura` rows in the trace.
206. **Lich King heroic phase one unchanged for now** (2026-12-13): decisions
    11 and 91 stay; leaving the adds to the plague is revisited once heroic
    runs with decision 205's buff.
207. **Valithria heroic zombies before archmages** (2026-12-13): on heroic
    (zombies outrun players only there, decision 30) ranged kill zombies
    before archmages; melee keep the archmages and their interrupts. Narrows
    decision 62's order for ranged.
208. **Valithria heroic stack cap 30-35** (2026-12-13): raised from 25 once a
    window shows fewer zombie and worm deaths; amends decisions 194 and 202
    then.
209. **Sindragosa holder survives the first Cold** (2026-12-13): healers'
    Blistering Cold escape stays in heal range of the holder (about 27-32 yd
    from it, navprobed, out of her breath); tank healers load HoTs and shields
    on the holder before the grip; Pain Suppression, Guardian Spirit and Hand
    of Sacrifice cover the holder through the Cold and the first landing; the
    holder saves its own defensive for the Cold, replacing decision 172's
    cooldown on her first hits.
210. **Sindragosa 25H with seven healers** (2026-12-13): replaces decision 61's
    five for her at 25 heroic; every heroic source ran 7-8 since three healers
    carry Unchained Magic at once.
211. **Sindragosa heroic carriers heal to 5 stacks** (2026-12-13): healer
    carriers hold at 5 Instability stacks instead of decision 83's 3, once
    decision 209's result is measured.
212. **Deathwhisper adds stacked in front of her** (2026-12-13): at both
    difficulties the side tanks hold their adds between the two torch posts
    in front of her (the Frost Trap spot, navprobed), so cleaves and area
    damage hit adds and her together; replaces decision 64's corners. The
    fanatic threat cap is retuned so it doesn't silence that area damage.
213. **Deathwhisper fanatic stuns** (2026-12-13): melee and tanks rotate
    single-target stuns on each Cult Fanatic a tank holds.
214. **Deathwhisper Misdirection and Salvation** (2026-12-13): during the
    barrier hunters Misdirect onto the side tanks whenever it is ready, one
    hunter still keeping it for the entrance add (decisions 14 and 56);
    paladins put Hand of Salvation on damage dealers held by the threat cap.
215. **Putricide healers off the ooze stack** (2026-12-13): two healers stay at
    their spots and heal from there instead of stacking on the ooze's target;
    narrows decision 38.
216. **Festergut done** (2026-12-13): as decision 191; no more rounds, the
    jobs stay in windows as regression checks (60 of 60 clean on `72e8bfe59`).
    Closes his tank-button question.
217. **Putricide abomination eats under the cap** (2026-12-13): the driver
    neither eats nor draws its reserve while an eat would overflow its 100
    energy; it slashes or leaves the puddle instead.
218. **Lich King free tank fetches a far Shambling** (2026-12-13): when its
    Shambling Horror stands more than 8 yd off, the free tank walks to within
    5 yd of it, outward of it from C, then brings it back to AT.
219. **Sindragosa healer carriers pick first** (2026-12-13): healer carriers
    of Unchained Magic choose their grid nodes before damage-dealer carriers,
    so they get the nodes nearest the tanks; narrows decision 119.
220. **Sindragosa 25H keeps five healers** (2026-12-13): replaces decision
    210 for now; every heroic pool has exactly five healers, and decision 209
    is measured first.
221. **Valithria hunters balance two jobs** (2026-12-13): hunters stay off
    decision 201's door stands for their Distracting Shot on zombies over the
    kite ring, but must still use Frost Trap well on the adds' walk-in from the
    doors; the lane finds the placement and timing that serve both, measured
    on both.
222. **Valithria idle mage helps the other half** (2026-12-13): on a wave
    that brings six suppressers to one half, the other half's mage, once its
    own half is empty, Frost Novas the second pack.
223. **Valithria capped join** (2026-12-13): a dreamer at the stack cap may
    take its carrying cloud from 11.5 s in when another dreamer is within 8 yd
    of it; narrows decision 202's 13 s.
224. **Blood-Queen first-vampire brake at 85%** (2026-12-13): every damage
    dealer is held at 85% of the planned player's threat, released at 80%;
    replaces decision 155's 95% and 90%.
225. **Animated guide fold-in** (2026-12-15): the Lich King, Putricide and
    Sindragosa are reworked from the animated 25H guide
    (`build-icc-wt/_guides/text/<slug>.video.md` § From the animated guide);
    the server wins where it differs. The tactic tables and the questions'
    full context are `tactics/<slug>.md`; decisions 226-251 are the answers.
    Only these three bosses restart; the rest stay stopped.
226. **Lich King plague on the add pile** (2026-12-15, "the guide way but
    adjust to how our server works"): the first two Necrotic Plagues of
    phase 1 go to the add tank's pile and grow there to kill the adds; later
    plagues end more than 10 yd from every player and add, dispelled before
    the first tick. Damage dealers stay on him while the plague and the add
    tank handle the adds. Adapted to the server: the jump reaches 10 yd, not
    5; a 25H tick is 150k per stack, so a jump onto the add tank is removed
    before its first tick; Shamblings have 7.8M health at 25H; a Shambling
    left under 20% Frenzies on heroic until it dies and needs stuns.
    Replaces decisions 11, 91 and 206.
227. **Lich King shields before phase 2 Infests** (2026-12-15): priests
    shield before every Infest in phase 2 too, every difficulty; widens
    decision 47, its 8 s lead (lane may tune).
228. **Lich King redirects onto Raging Spirit tanks** (2026-12-15): in each
    winter a hunter or rogue attacking a Raging Spirit casts Misdirection or
    Tricks of the Trade on that spirit's tank; 10-man skips it (no hunter or
    rogue). Leftover spirits stay north (decision 33). Narrows the boss doc
    rule that sends redirects only onto his tank.
229. **Lich King phase 1 guide layout** (2026-12-15): the animated guide's
    trap squares: melee in a square round him on the stairs side, ranged by
    the ice pillar beside him away from the add tank, healers at the centre
    ring's edge, ranged and healers in a 2×2 grid of squares; players whose
    square a Shadow Trap lands in move to a free one; the add tank holds the
    adds further along the ring's edge. Every spot is checked with
    decision 230's navprobe before the merge. Replaces decision 119's centre
    stack.
230. **Navprobe reads gameobject floors** (2026-12-15, the user's request for
    the core fork's `src/tools/navprobe`): navprobe places a gameobject's
    collision model (`vmaps/GameObjectModels.dtree`, by display id, spawn
    position and rotation) for floor height and line of sight, destructible
    states included (the Arthas Precipice GO 202078 and its ice shards).
    Then every coordinate on a gameobject floor in ICC, Ulduar and ToC is
    re-checked with it.
231. **Lich King Infernal as backup Val'kyr stun** (2026-12-15): in waves 1-3
    a different warlock each wave drops Inferno on a carrier no other stun
    holds and that is not yet stun-immune. Replaces decision 93.
232. **Lich King second winter now** (2026-12-15): the second Remorseless
    Winter (40%) is worked on now, not deferred.
233. **Lich King guide additions** (2026-12-15): heroic: a tank holding a
    Shambling that Frenzies (under 20%) uses a defensive, as on Enrage; an
    Ice Sphere's target steps along the ring away from other players once
    its sphere is within 10 yd (lane may tune); the walk into phase 2 keeps
    out of a leftover Raging Spirit's Soul Shriek cone; heroic: priests
    shield before each Harvest Souls (decision 47's lead) and the raid cover
    rotation covers each Harvest Souls as it covers the return.
234. **Lich King numbers** (2026-12-15): decisions 33, 47, 146, 200 and 218
    (lane may tune).
235. **Putricide puddle pairs, the guide as written** (2026-12-15): each pair
    of puddles stays uneaten until the next pair lands, then is eaten down
    to a small leftover that regrows (its size: lane may tune). Replaces the
    reserve half of decision 109; decision 217 stays.
236. **Putricide guide layout in full** (2026-12-15): he is tanked beside the
    puddle being eaten, so the abomination eats and slashes together, with
    the raid stacked on him near his table. Replaces decision 9 and the
    phase 1-2 half of decision 122; new stands are navprobed before the
    merge.
237. **Putricide heroic transitions, the guide in full** (2026-12-15): at 80%
    and 35% everyone but decision 215's two healers stacks on him before the
    oozes pick; the gas cloud's target leaves at once and kites the slowed
    cloud through the stack while the green erupts; melee hit each new cloud
    for the first 1.5 s of its pick (lane may tune). Both oozes pick any
    player on our server. Heroic only (decision 30).
238. **Putricide Unbound Plague** (2026-12-15): passed from the 8th second in
    phases 1-2 (lane may tune within 6-10); in phase 3 it bounces freely
    inside the pack.
239. **Putricide phase 3 by his table, with Pain Suppression** (2026-12-15):
    the tank waits by his table (`ICC_PP_DRINK_STAND`) instead of wall spot
    30 and fights there; a discipline priest casts Pain Suppression on the
    damage dealer about to taunt a Mutated Plague stack. Replaces the phase 3
    half of decision 122.
240. **Putricide Blink away from the ooze** (2026-12-15): a rooted green ooze
    target that is a mage Blinks, a warlock uses Demonic Circle, away from
    the ooze to stretch its walk. Replaces decision 130.
241. **Putricide healers off the stack at 10-man too** (2026-12-15): decision
    215 holds at every size.
242. **Putricide guide additions** (2026-12-15): the abomination slashes its
    target while eating whenever the target is in melee reach; heroic: from
    82% and 37% it spits on no green ooze, so it meets the transition with
    90+ energy; normal: Bloodlust waits until Tear Gas's stun ends.
243. **Putricide numbers** (2026-12-15): decision 199, the plague pass
    second, the puddle leftover size and the 1.5 s cloud hits (lane may
    tune); decisions 215 and 217 stay the user's.
244. **Sindragosa Unchained Magic in the last phase** (2026-12-15): normal
    carriers cast up to 2 Instability stacks, then wait for them to drop
    (lane may tune within 2-3); heroic carriers stay silent; a holy paladin
    carrier uses Divine Shield and a mage carrier Ice Block once in the last
    phase; below 8% of her health every carrier casts freely, every
    difficulty. Five healers stay at 25H (decision 220). Replaces decision
    84 on normal.
245. **Sindragosa last-phase tombs at 27 yd** (2026-12-15): the tomb spots
    move to 27 yd from her (lane may tune within 26-31, navprobed before the
    merge); the raid healers of decision 85's split also hide behind spot
    B's tombs; tank healers still hide only where they reach the tank.
246. **Sindragosa tank cooldowns from 3 Buffet stacks** (2026-12-15): a tank
    about to take a last-phase Frost Breath at 3 or more Mystic Buffet stacks
    uses its own defensive (lane may tune within 3-5); healer externals stay
    at 5; no taunt from behind a tomb.
247. **Sindragosa keeps decision 171** (2026-12-15): spare air tombs still
    break after the 3rd bomb; the guide's hold to the 4th is declined.
248. **Sindragosa melee wear the newest tomb** (2026-12-15): in the last
    phase melee waiting out Chilled to the Bone, or hiding behind the newest
    tomb, hit it down to its floor, then go back to her; every difficulty.
249. **Sindragosa rogue Cloak** (2026-12-15): a rogue at its Chilled to the
    Bone stop uses Cloak of Shadows when ready and keeps attacking.
250. **Sindragosa numbers** (2026-12-15): decisions 83, 211, 117, 141, 171,
    197 and 209 (lane may tune).
251. **Restart-interview items for these bosses** (2026-12-15): item 1 is
    decision 241, 5 is 232, 6 is 226, 7 is 243, 8 is 234, 9 is 250. Items
    2-4 and 10-13 wait for the other bosses' restart.
252. **Putricide eats each puddle pair whole** (2026-12-18): the abomination
    eats each pair whole as it lands; the hold needed about 1 eat a second
    against the driver's 0.42. Replaces decision 235 and 243's leftover
    size; decision 217 stays.
253. **Lich King DPS on a living Shambling before the first winter**
    (2026-12-18): from 75%, while a Shambling Horror lives, damage dealers
    switch to it, and nobody takes him under 71% until it dies (both lane may
    tune). Replaces decision 226's damage dealers staying on him.
254. **Sindragosa healer carriers on S's side only** (2026-12-18): a healer
    carrying Unchained Magic gets heal-range Cold nodes on S's side of her
    breath line only, as r11 built them, so its walk back never crosses her
    front; no tank-side node.
255. **Blood-Queen keeps polishing** (2026-12-18): though window 156 met the
    done rule (25N 9/10/10, 25H 10/10/10 clean). Restart item 3 closed
    unasked: window 156's 60 first bites all landed on the planned player,
    6 of them ranged.
256. **Council stand-in walks back to Keleseth** (2026-12-18): once he has
    been off his stand-in 5 s (lane may tune), it walks into taunt range,
    one walk each time it loses him. Adds to decision 154. Window 156 25H:
    13 turns off a stand-in over 40 yd away, 12 of those players died.
257. **Council numbers** (2026-12-18): decisions 23, 153, 163, 185 and 161
    (lane may tune).
258. **Deathwhisper numbers** (2026-12-18): decision 57 (lane may tune);
    decision 41 stays the user's.
259. **Blood-Queen dais edge** (2026-12-18): the orchestrator navprobes the
    dais floor at x 4628-4640, y 2760-2780 before her lane; druids hold
    Force of Nature while she stands past the probed edge (a treant fell off
    and pulled Crimson Hall trash, window 155's only 25H wipe).
260. **Blood-Queen numbers** (2026-12-18): decisions 155, 189, 156, 224,
    114, 35 and 40 (lane may tune).
261. **Blood-Queen Aura Mastery at the Pacts only** (2026-12-18): it leaves
    the Whirl cover for the Pacts (decision 81); the Whirls keep their other
    raid cooldowns. A Whirl hit is shadow and arcane, resisted by the lower
    school, so Aura Mastery does nothing for it.
262. **Deathwhisper shade targets** (2026-12-18): a shade's target slowed by
    Frostbolt Volley comes first for magic dispels and Hand of Freedom, and
    the target uses its own escape (Feign Death, Vanish, Divine Shield, Ice
    Block) as the shade nears (that distance: lane may tune); a shade
    despawns without a blast then.
263. **Deathwhisper Deformed Fanatic slowed and stunned** (2026-12-18):
    ranged snare it while it chases its kiter, and it joins the stun
    rotation (adds to decision 213); decisions 65 and 179's hops stay. It
    is immune to roots only.
264. **Valithria numbers** (2026-12-18): decisions 144, 158, 194, 201, 202,
    223 and 208 within 30-35 stacks (lane may tune).
265. **Restart assumptions** (2026-12-18): lanes fix as botched mechanics
    (decision 131), without asking, Sindragosa's 25H Tail Smash hits, the
    Council's casts on idle princes, the Blood-Queen's Whirl estimate and
    Frenzy dispels, Valithria's voids avoided 6 s past their burn and the
    10N Gut Spray dodge. The three kept-as-built items went to the user one
    by one (266-268).
266. **Council Mass Dispel for Glittering Sparks** (2026-12-18): a priest
    casts Mass Dispel when 3 or more players carry it (lane may tune); single
    dispels stay for fewer. The cone hits everyone within 90 yd ahead of
    Taldaram, a median 4 carriers a cast, up to 22 at 25H.
267. **Valithria ranged interrupt Acid Burst** (2026-12-18): mages and
    shamans in range interrupt each Blistering Zombie's 750 ms Acid Burst
    (Counterspell, Wind Shear); an interrupted zombie never recasts it.
268. **Deathwhisper reanimated add orders stay** (2026-12-18): the tank
    pickup order and the melee kill order (decisions 42, 152) stay as built.
269. **Blood-Queen, Council and Valithria done** (2026-12-18): as decision
    191, on `7f46b4b07`; their open questions close unbuilt.
270. **Done bosses run only after upstream merges** (2026-12-18): a window
    after an upstream merge into Custom runs every done boss; other windows
    run none, whatever shared code changed. Replaces decisions 191's and
    216's regression jobs in every window.
271. **Putricide decision 109 retired** (2026-12-18): first puddles land where
    decision 236 puts them (19-28 yd off the middle); code serving only 109
    goes.
272. **Lich King focus walk kept** (2026-12-18): S2/S3 ranged walk 12-17 yd to
    stay in reach of the focus Shambling, as r21 built decision 253.
273. **Deathwhisper Deformed Fanatic stunned by Shadowfury and Intimidation
    too** (2026-12-18): adds to decision 263's stun rotation.
274. **DC clears cooldowns and Sated at the start of every run** (2026-12-18):
    before the first pull, as after a wipe. On `7f46b4b07` the Council's
    Divine Hymn was still cooling down from the window's previous boss at 20
    (25N) and 16 (25H) bomb landings, and Heroism was unusable in 32 of 60
    pulls.
275. **Gunship joins the loop** (2026-12-18): stage C through phases 1, 3 and
    4, then its facts sheet, tactic table and interview before any polish
    lane.
276. **Sindragosa Tail Smash keeps polishing** (2026-12-19): the stuck rule
    is waived for `131 tail smash` in decision 177's form, as 187 and 188.
277. **Lich King DPS on a held Shambling from the pull** (2026-12-19): at
    every difficulty, not from 75%; the 72% stop stays. Replaces decision
    253's 75% start.
278. **Lich King far plague carriers isolate** (2026-12-19): a phase-one pile
    plague whose carrier stands over 20 yd from the pile isolates instead of
    walking to it.
279. **Lich King free tank fetches from its AT side** (2026-12-19): a
    Shambling within 10 yd of him is fetched from its AT side, so its
    Shockwave points toward AT, not through the melee behind him. Amends
    decision 218.
280. **Putricide 25H energy saved for the transition clouds** (2026-12-19):
    from 82% on heroic the abomination driver spits on nothing until the
    transition, then on its cloud only, first bloat and re-pick (Putricide
    r22's option b). Back out if 25H Expunged Gas stays over 300 deaths or
    catches outside transitions double.
281. **Putricide 37% hold on normal too** (2026-12-19): the hold from 37%
    until the leftover cloud dies (45 s at most) and its `--guide` line run
    at every difficulty; the 82% hold stays heroic only. Amends decision 182.
282. **Putricide heroic 1.5 s melee window on every pick kept** (2026-12-19).
283. **Putricide heroic pre-stack 12 yd south of his table kept**
    (2026-12-19).
284. **Deathwhisper kicker for a shrouded Empowered Adherent** (2026-12-19):
    at every difficulty, when an Empowered Adherent gains Shroud of the
    Occult, the nearest free rogue or warrior walks to it and holds its kick
    for the next Deathchill Blast, off its fanatic pick until the Blast is
    kicked.
285. **Gunship keeps polishing** (2026-12-19): not done on window 162; facts
    sheet, tactic table and interview (decision 275), then polish lanes on
    25N's boarding party deaths to the enemy captain's Cleave.
286. **Gunship captain held along the near rail** (2026-12-19): at every
    difficulty the board tank drags the enemy captain along the rail facing
    the raid's ship to about 15 yd from the landing point `(lane may
    tune)`, his face toward the rail; the board healers keep the landing
    point. Cleave reaches 10 yd past his target in his front half
    ([facts](facts/icecrown-gunship-battle.md) § Gaps). The tactic table's
    three assumptions stand unless the user vetoes them.
287. **Lich King keeps polishing** (2026-12-19): the stuck rule is waived for
    `winter adds` and `226 plague` in decision 177's form, as 192 waives it
    for `add tank` (kept).
288. **Lich King Shambling focus from 75% on heroic** (2026-12-19): on heroic
    the DPS on a held Shambling starts at 75% again; on normal it stays from
    the pull. 277's heroic back-out fired (25H needs 60-86 s per Shambling,
    one comes every 60 s; his median low went from 71-72% to 82-84%), so
    heroic loses by it (decision 30). Amends decision 277.
289. **Lich King AT-side fetch kept** (2026-12-19): decision 279 stays at every
    difficulty although its 25N back-out fired (12 Shockwave deaths within
    10 yd of him, limit 5); the next round fixes the fetch walk, whose run
    carried the tank past its Shambling.
290. **Deathwhisper dominated deaths keep polishing** (2026-12-19): the stuck
    rule is waived for dominated deaths in decision 177's form. Next fix: the
    area hold starts earlier by the lasting spell's length (Consecration 8 s,
    a channel's).
291. **Deathwhisper push hold kept** (2026-12-19): it backs out only once over
    2 25H Berserk wipes in a window are decided by the hold's length, a wipe
    counting when her health left at Berserk would have fallen in the time
    held (icch10 3% after 26.8 s, icch18 2% after 45.1 s on `ba5375e96`).
292. **Sindragosa last-phase free tank hides behind B's tombs only**
    (2026-12-19): from Mystic Buffet, never behind A's, so a holder death
    pulls her south, where the drag spot brings her back to H.
293. **Sindragosa ground-phase free tank on her front flank** (2026-12-19): in
    ground phases the free tank waits 45° off her facing, 18 yd out, on the
    side away from M and S, auto attack off there (she parries from her
    front); a holder death then turns her away from the raid. With her at H
    the spot is (4438.73, 2497.30), 13.8 yd off T: navprobed on the mesh at
    z 203.38, and 1.5 yd round it. Replaces the free tank's place at M in
    decision 120.
294. **Putricide 239 graded at phase three's start** (2026-12-19): the check
    reads him by his table from his first phase-three swing until a Slime
    Puddle fouls spot 34.
295. **Gunship personal burst not held** (2026-12-19): bots use personal burst
    cooldowns in the Gunship fight instead of holding them; vetoes the
    tactic table's assumption 3. Assumptions 1 and 2 stand.
296. **Putricide heroic: no ooze spit in phase one either** (2026-12-19): on
    heroic the abomination spits on no green ooze before 82% too, so it
    meets the 80% transition with its energy (on `9423e1ad5` a P1 spit at
    88-96% left 30-34 energy and an unslowed first transition chase in 3 of
    29 pulls; no 25H eruption killed before 80%). Heroic only: transitions
    are a fight on heroic, a pause on normal. Amends decision 242.
297. **Gunship boarding party saves its burst for the mage** (2026-12-19):
    the boarding party's personal burst waits for the first enemy mage, whose
    death ends the freeze, instead of the boarders at about 0:12 (Gunship r2
    found it mostly cooling down by the mage, about 0:30). Amends decision
    295 for the boarding party.
298. **Sindragosa last-phase free tank at F** (2026-12-19): between swaps in
    the last phase the free tank waits at F as on the ground, held off her,
    and walks to T for each swap (Sindragosa r16's option a).
299. **Sindragosa air tombs worn lower, with more damage** (2026-12-19): at
    every difficulty air tombs are worn below 20% `(lane may tune)` and DoTs
    and area damage run closer to the floor than 25 points above it `(lane
    may tune)`, so the raid's damage brings every tomb to its floor by the
    release; damage dealers save their personal burst cooldowns for the air
    tombs. The raid's 83-93k a second fell short of the 2.6M five 25-man
    tombs need (tombs at a median 37% at the release).
300. **Sindragosa asphyxiating prisoners healed if reachable** (2026-12-19):
    the core drops 69700 (unattackable, -99% frost) when Asphyxiation starts,
    so heals are valid from then; the next round checks whether healers can
    reach a prisoner through the ice block and, if they can, heals them.
301. **Ice Tomb health left as the server has it** (2026-12-19): 652,626 in
    25-man traces against the DB's 453,600; no mod-dungeon-scale exclusion.
302. **Sindragosa first breath on the x 4439 middle prisoner deferred**
    (2026-12-19): ranged breaking that tomb first after touchdown (r17's
    option a) waits.
303. **Putricide heroic saves both transition spits for the cloud**
    (2026-12-19): on heroic the abomination spits on no ooze in the 80%
    transition until he resumes, and the 82% hold lasts until the driver
    has 90 energy, within its 45 s cap (Putricide r27's option c). Heroic
    only, like the 82% hold. Amends decisions 242 and 296.
304. **Lich King free tank's first Soul Reaper taunt covered**
    (2026-12-19): the free tank takes its defensive with the reaper taunt
    when under 70%, and the tank healers put it first from 5 s before the
    due Soul Reaper (Lich King r28's question). Every difficulty.
305. **Ritual of Souls click channel stops at the pull** (2026-12-19): a bot
    channelling a Ritual of Souls click stops it when its raid enters
    combat. Shared Base code, built outside the ICC lanes.
306. **Putricide phase three moves short, facing him** (2026-12-19): once a
    puddle fouls spot 34, the holder moves him to the clear spot nearest the
    fouled one, never back toward his table (Putricide r28's option b), and
    faces him while dragging him to any new spot instead of turning its back.
    Every difficulty. Amends decision 239 after spot 34 fouls.
307. **Lich King Shambling Horror handled with no deaths** (2026-12-19): the
    goal is no deaths to Shambling Horror melee at any difficulty (25H 13.9 a
    pull on `3f864d085`). A full investigation (guides, the web, core data,
    every death in the traces) comes first, then one tactic interview, then
    the lanes build it.
308. **Lich King every phase-one plague to the add pile** (2026-12-19): at
    every difficulty each phase-one Necrotic Plague goes to the free tank's
    pile to kill the Shamblings, and the trap squares or the pile move so a
    carrier reaches it before the first tick (navprobed before the merge).
    Replaces decisions 226's first-two rule and 278; amends 92 and 229
    where the move needs it.
309. **Lich King free tank kept alive under Shamblings** (2026-12-19): in
    phase one one tank healer heals only the free tank and the other the
    holder; the free tank gets an external (Pain Suppression, Hand of
    Sacrifice, Guardian Spirit, Divine Sacrifice) while it holds 2 or more
    Shamblings under a health line `(lane may tune)` or holds a Frenzied
    one. Every difficulty.
310. **Lich King heroic past 72% with one held Shambling** (2026-12-19): on
    heroic the 72% hold releases while at most one Shambling lives and the
    free tank holds it. Heroic only: only 25H stalls there (1-2 of 30
    pulls reached the first winter on `3f864d085`, 25N 30).
311. **Lich King: no rescue for a dead free tank** (2026-12-19): no
    soulstone, battle res or Shambling stand-in for now; the strategy is
    tuned so the free tank does not die.
312. **Lich King redirects onto the free tank at each emerge** (2026-12-19):
    Misdirection and Tricks of the Trade go onto the free tank as each
    Shambling emerges, at every difficulty, beside today's redirects onto
    the holder.
313. **Sindragosa raid healer inside an asphyxiating prisoner's block**
    (2026-12-19): once a tomb's prisoner asphyxiates, one raid healer bot
    hides inside its block, about 1.5 yd from the tomb's centre, to heal it
    (Sindragosa r18's option a); the round watches healer Frost Bomb deaths.
314. **Lich King defensive on every Soul Reaper taunt** (2026-12-19): the
    free tank takes a defensive with every reaper taunt at any health, and
    spends no other defensive from 15 s before the due Soul Reaper unless
    under 40% (Lich King r29's question 1). Every difficulty. Amends 304's
    70% line.
315. **Lich King free tank's taunt kept for Soul Reaper** (2026-12-19): from
    8 s (its taunt's cooldown) before the due Soul Reaper until the swap,
    the free tank taunts nothing else (Lich King r29's question 2). Every
    difficulty.
316. **Putricide heroic hold from 84%** (2026-12-19): the heroic gate before
    the 80% transition starts at 84%, not 82%, so a hold leaking 1.5-1.7%
    ends above 80% (Putricide r29's option b). Amends decision 182's 82%.
317. **Putricide hold from 39%** (2026-12-19): the hold before the 35%
    transition starts at 39%, not 37%, at every difficulty, so a hold
    leaking about 1.5% ends above 35% (Putricide r30's question 1, option
    b). Amends decision 281's 37%.
318. **Putricide ooze stackers step off a blast or goo** (2026-12-19): when
    an armed Choking Gas blast or landing Malleable Goo covers every point
    within 4 yd of the ooze's victim, the stackers step to the nearest
    clear spot, up to 30 yd off, and back once it lands (Putricide r30's
    question 2, option b). Every difficulty. Amends decision 38.
319. **Lich King Soul Reaper taunt during a Defile run** (2026-12-19): the
    swap taunt ranks above the Defile run, so the taker taunts while it
    runs (Lich King r30's question). Every difficulty.
320. **Putricide driver eats a new pair near full energy** (2026-12-19):
    from 96 energy the abomination driver still eats a newly landed puddle
    pair whole, the overflow lost, keeping its spit for the transition
    cloud (Putricide r31's question 3, option b). Every difficulty (decision
    30); it comes up on heroic, where the holds keep it full. Amends 217.
321. **Lich King Shamblings face away from the raid** (2026-12-19): the free
    tank turns its Shambling Horrors so their front (Shockwave) points away
    from where the raid stands, not merely outward from the centre. Every
    difficulty. On `69c58383e` 25H, 141 of 168 Shockwave deaths (88
    healers, 49 ranged) stood within 45° of the add's front: the adds near
    the add-tank spot (140°, 30) faced the tank on the rim, where healers
    and ranged stand at 140-180°, 25-40 yd out.
322. **Lich King trap squares kept** (2026-12-19): the raid keeps its phase
    one trap squares; one group near the pile, as in the kill videos, cannot
    dodge the Shadow Traps (the user; the video study's Q1, option a).
323. **Lich King: the plague kills the Shamblings** (2026-12-19): damage
    dealers stay on him all of phase one; the phase-one plagues on the pile
    (308) kill the Shamblings, the free tank keeps any leftover through the
    first winter, and the 72% hold goes. On heroic a Shambling under 20%
    (Frenzy) is still killed. Every difficulty (decision 30), with a
    back-out per difficulty if its phase one gets worse (the video study's
    Q2, option b). Replaces decisions 253, 277, 288 and 310; restores 226's
    damage dealers on him.
324. **Lich King leftover spirit beside him** (2026-12-19): a phase-two
    Raging Spirit nobody took is tanked beside him, its Soul Shriek turned
    away from the stack, so the stack's cleave kills it (the video study's
    Q3, option b). Every difficulty. Amends decision 33.
325. **Putricide abomination saves one puddle for the heroic 80% transition**
    (2026-12-19): from the 84% gate it eats the first puddle of the next
    pair whole as it lands, and the second only down to a small radius
    (lane may tune); that leftover regrows and is eaten in the transition
    for its spits (this reading agreed by the user). The user's
    words: "Save only 1 puddle (the second one in the pair) and eat it to a
    small radius". Heroic only: on normal Tear Gas stuns the raid and adds
    through the transition. Amends decision 252 (the video study's Q2).
326. **Sindragosa last-phase free tank resets behind the newest tomb**
    (2026-12-19): from 1 Mystic Buffet stack it hides behind the newest
    tomb at A or B, and on either beacon it walks ahead, waits 12 yd off
    the beacon and steps behind the tomb as it lands (the video study's Q1,
    option c). Every difficulty. Replaces decision 292.
327. **Sindragosa free tank takes her back at 2 Buffet stacks or less**
    (2026-12-19), was 1 (`SWAP_BUFFET_MAX`; the video study's Q2, option
    b). Every difficulty.
328. **Sindragosa free tank keeps waiting at F** (2026-12-19; the video
    study's Q3, option a). If a window on 326 shows it reaching its tomb
    more than 5 s after the tomb lands, the last phase's wait moves to
    about (325°, 18 yd) between T and A (option b, navprobed first).
329. **Sindragosa lust stays in the last phase** (2026-12-19; the video
    study's Q4, option a). Lust at the pull (option b) is tried once a
    window shows the tanks surviving the last phase's swaps.
330. **Putricide raid waits out the heroic 80% transition on the disc's
    north-east edge** (2026-12-19): the transition pre-stack moves from by
    his table to about (67.5°, 12 yd) from `ICC_PP_CENTER`, an estimate
    navprobed before merge; spot 22 stays for phases one and two (the video
    study's Q1, option b). Heroic only, as 325. Amends decision 237. If
    phase-one adds still live 24-28 s after it, the next step is tanking
    him there in phases one and two too (option c).
331. **Putricide hold before 35% starts at 37% again** (2026-12-19), every
    difficulty; 84% stays (the video study's Q3, option b). Replaces 317.
    Holding only while an add lives (option c) waits until 330 shortens
    phase-one add life.
332. **Lich King plague kills the Shamblings at every difficulty**
    (2026-12-20): 323's 25N back-out, fired on window 196, is not applied.
    The next round polishes the plague handling instead (each Necrotic
    Plague brought to the Shambling pile, its dispel timing, its stacks)
    until it kills the Shamblings before the first winter at both
    difficulties. The user's words: "I would rather polish the handling of
    plague so it kills shambling horrors instead of splitting the strategy
    by difficulty". Amends 323 (drops its per-difficulty back-out).
333. **Windows keep up to 120 raids at once** (2026-12-20), though bots
    play worse from 90 (window 199: Putricide 25N 13 kills at 90, 20 at 60
    on the same code). Read a boss's figures against pulls run at a like
    load before calling a drop a regression. The user's words: "Keep 120
    limit, investigate Mimiron".
334. **Sindragosa held at her landing spot, side to the balcony**
    (2026-12-20): replaces 120 and 124's hold at H and the drag. She stays
    at L (4419.19, 2484.57), facing east: before each landing (the pull and
    every air release) the holder waits at T 18 yd east of L, (4419.19,
    2466.57), navprobed on the floor at 203.38, so she lands facing it. The
    raid stands on the balcony (x 4434 on) at her north flank; her tail
    points west, its Tail Smash zone over the balcony's narrower west corner
    (the east edge lies 30 yd from her line, the west 25). Every stand keeps
    its place relative to her facing and the raid's flank, now mirrored:
    old absolute θ maps to 270 − θ (T 0 → 270, M 257 → 13, F 45 → 225, S
    270 → 0, A 310 → 320, B 235 → 35, the Tail Smash point 180 → 90).
    Floor-checked as now; new spots navprobed before the merge. The user:
    "Tank positioning should change and Sindragosa should stay
    perpendicular to the balcony with the raid on the balcony"; east chosen
    over west ("1. Yes").
335. **Sindragosa test start on the balcony** (2026-12-20): DC's
    `icc-sindragosa` teleport start sends the raid to the balcony, (4449.19,
    2484.57), and only the tank into lair trigger 5604 (box x 4367.1-4426.0,
    y 2426.5-2539.5), at (4424.50, 2461.00), 24.2 yd from L so the trigger
    rather than her sight starts the pull; both navprobed at 203.38. The
    tank walks to T while she flies in. The user: "the raid can position as
    it pleases" while the drakes die.
336. **Sindragosa air tombs as a triangle of pairs** (2026-12-20): replaces
    117's two columns of three. The two beacons of a pair stand about 3 yd
    apart, so cleaves and area damage hit both tombs, and each takes its
    partner's Ice Tomb hit too (Wowhead's pairs, 2 × 16k); HoTs and shields
    on beacons as now. Pairs over 10 yd apart (13 with a yard of parking
    each, as now). One pair nearest L, two side by side behind it toward the
    balcony stage, all between L and the stage ("2. A)"). 25N's fifth
    beacon and 10-man's two take slots the lane picks (lane may tune). The
    user: "two lanes of 3 to a triangle of pairs for easier cleave".
337. **Sindragosa Blistering Cold run kept** (2026-12-20, assumption): the
    holder still runs to Tout 27 yd along her front and waits, so she drifts
    about 6 yd east per Cold and the stands follow; each landing resets her
    to L.
338. **Sindragosa warlocks leave Icy Grip by Demonic Circle** (2026-12-20):
    before the pull each warlock bot puts its circle at its balcony stand,
    over 29.5 yd from her; once Icy Grip has pulled it in, it casts Demonic
    Circle: Teleport back instead of running the Cold. A new circle once the
    old one expires (6 min) or she drifts within 29.5 yd of it. The user:
    "Warlocks should be able to break Icy Grip by using Demonic circle
    teleport so they should be pre-casted before the pull".
339. **Sindragosa heroic Unchained Magic spots redone for the balcony**
    (2026-12-20): carriers' nodes re-picked on the probed grid for the new
    stands, same rules (24 yd off the raid's spots, 25 yd apart, healer
    carriers first, within 38 yd of T on the raid's side of her breath
    line). The user: "Unchained magic positioning adjusted accordingly".
340. **Sindragosa last-phase spots follow** (2026-12-20, assumption): tomb
    spots A and B (245) and the free tank's F (293, 298) keep their place
    relative to her facing and the raid's flank (334's mapping), so A and B
    land on the balcony. The rework builds as Sindragosa r24 with r24's
    leftovers (the free tank's waits on the 203.4 floor), then one window,
    Sindragosa alone at 25N and 25H, then the loop stops again ("3. Yes").
341. **Putricide heroic hits him down to 83%** (2026-12-21): from the 84%
    gate, damage dealers and the driver's slash keep on him while no add
    lives, down to 83%; under 83% the gate holds as now. The push's lead
    comes from his own health lost while the raid was on him, not the last
    add's kill rate. Why: in the 25H recording (trace
    `631_6_professor-putricide_1797795476`) no add lived 1:36-1:52 with him
    at 82.6%; the lead read 14 s off the add's ~130k a second against ~200k
    on him, and an add dies about 8 s before the next experiment, so every
    hold reached its cap and he met 80% at 2:55 with a cloud up; the driver
    idled 1:13-1:15, 1:36-1:52 and 2:16-2:29 (no add, him barred, the
    puddle saved). The user: "Let's try 83%" (82% was offered). The 37%
    hold before 35% is unchanged (assumption, not asked). Amends 316.
342. **Putricide tanked at the edge of the puddle being eaten** (2026-12-21):
    in P1-P2 with a driver, the holder brings him to the puddle the
    abomination is eating, wherever it lies, at its edge by its radius,
    stepping back as it grows; melee stand on his far side, clear of it with
    its growth; the driver eats from the edge nearest him and slashes him or
    the add. With nothing being eaten he stays where he is (assumption); P3
    unchanged (no abomination). The user: "tank should be holding Putricide
    near it but according to its size and melee should also adjust their
    positioning accordingly so that they are hitting Putricide back but not
    staying in the Slime", "Abomination should position itself in such a
    way as to eat the Slime and hit the boss/ooze at the same time".
    Replaces 236's turn only for a puddle within 10 yd of the spot.
343. **Putricide speed boosts only with the cloud close** (2026-12-21): the
    Gas Cloud's target fires Nitro Boosts, Sprint or Dash only once the
    cloud is within about 8 yd (lane may tune), not on its pick; class
    behaviour's Sprint and Dash are blocked in the fight otherwise (the
    recording: Sprint at 2:31, 3:01, 5:08, Dash at 2:34, 5:10). The user:
    "Bots should use nitro boosts and other movement speed buffs only when
    the orange ooze is close to them, not when it just targeted them".
344. **Putricide Rejuvenation on the abomination** (2026-12-21): one resto
    druid keeps its Rejuvenation on the ridden abomination while it is under
    about 92 energy (lane may tune). Revitalize (`spell_dru_revitalize`,
    15% a tick at rank 3) gives an energy target 8 (48540), about 6 a
    Rejuvenation; the fork's resto link probably takes rank 3 (unchecked in
    game). The user: "Make restoration druid occasionally cast rejuvenate on
    Abomination to benefit from Revitalize which gives energy".
345. **Putricide warlocks place Demonic Circle before the pull** (2026-12-21):
    at their group's spot, again once it expires (6 min) or the raid moves
    to his table in P3; the adhesive escape (`PutricideStack.cpp`) already
    teleports to an existing circle, none was ever placed. The user:
    "Warlocks should pre-cast Demonic Circle before the pull".
346. **Putricide build waits** (2026-12-21): 341-345 build as Putricide r35
    from Custom when the user says so ("Let's wait for tomorrow with
    Putricide"); tonight only 340's Sindragosa window runs.

Decisions 347-351 come from the user's Lich King feedback on the 25H overhead
recording (2026-12-21; trace `631_4_the-lich-king_1797794053`, video time =
trace time + about 11 s).

347. **Lich King melee opening stand** (2026-12-21): during the intro melee
    DPS stand close behind where the holder takes him, just outside his
    reach until the holder has him (his first victim within reach dies at
    0:00); the lane picks the spot, navprobed. Why: melee waited at the drop
    (529.3, -2124.5), 55-58 yd off him at the pull, on him 4-10 s later. The
    user: "The preposition for melee should be close to Lich King, at the
    start of the fight they spend a lot of time walking to him".
348. **Lich King held with room behind him** (2026-12-21): the holder keeps
    him where melee behind him stand outside every Shambling's cone and
    boundary with room to step off a Shadow Trap; the lane picks the spot
    (navprobed), moving L1 (180, 12) as far as that needs. Why: at trace
    1:20-1:31 eight melee hit him from 8-10 yd within 15 degrees of his
    facing, stepping out of Shambling 721's cone 133 times while it was
    tanked at AT, 14 yd behind him. The user: "Tanks should move LK a bit
    further so there is enough place for melee to position themselves
    behind the boss and be clear of trap".
349. **Lich King no channelled AoE in phase one** (2026-12-21): damage
    dealers cast no Blizzard, Hurricane, Volley, Mind Sear or Rain of Fire
    in phase one and stay on him; the ghouls are left for the plague (332).
    Phases two and three unchanged (assumption). The pull cast Blizzard 45,
    Volley 38, Mind Sear 33 and Hurricane 12 times. The user: "the ghouls
    will be handled by plague so it is more efficient to just continue
    hitting the boss with single target spells".
350. **Lich King Shambling cones off the raid, and stands kept** (2026-12-21,
    bugs): the free tank keeps every Shambling it holds facing where no
    member stands, the shard line when it can, also while it walks for a
    new one (`addtank reach` dropped `face`: at trace 2:17 the Blood tank,
    back from a death at 2:03 with Shambling 748 picked up 26 yd from the
    shard, waited for the emerging 853 and 748's Shockwave killed the shadow
    priest 6 yd off). A ranged bot returns to its square after a trap dodge:
    the priest's three dodges (0:18, 0:33, 0:49) each left it nearer him and
    it never walked back to square 3; at 3:40 two ranged stood 7 and 12 yd
    from C, nearer than any square. The user: "why Blood didn't position
    the shambling so it faces away from players?"
351. **Lich King dragged toward the winter spots before 70%** (2026-12-21):
    from about 73% (lane may tune), the holder drags him north toward the
    winter clusters, melee following behind him, the free tank and its
    Shamblings along, ranged and healers to squares on that side in reach,
    so at 70% each has a short walk past 45 yd. The south edge ends at 46 yd
    (165-195 degrees), too close to the 45 yd aura for winter spots there.
    Why: the first winter's cast came at 3:44.5 with 20 of 22 living bots
    within 40 yd of C; 5.5 s later only 5 stood past 45 yd, and about ten
    died to Remorseless Winter in its first 6 s. The user: "tank holding him
    should start dragging him towards the edge and other bots should start
    repositioning accordingly".
352. **Lich King build waits too** (2026-12-21): 347-351 build tomorrow
    with Putricide r35 (346), as Lich King r34, one window for both when
    the user says go ("Yes, tomorrow").

Decisions 353-354 are the user's feedback on Obsidian Sanctum and the Eye of
Eternity (2026-12-21), each with a read-only investigation over windows
197-198 (`9aed8c1b4`, 90-120 raids at once).

353. **Sartharion off-tanks join the melee pile once every drake is dead**
    (2026-12-21): the off-tanks (the 25-man second one included)
    bring the Lava Blazes into the melee pile to be cleaved and never
    taunt or take aggro on Sartharion. The user: "they join the melee and
    bring the adds to the melee pile so that they are cleaved down but
    off-tanks don't try to taunt or aggro the boss to themselves". Now:
    `OffTankAnchor` (`SartharionDrakes.cpp:390-431`) falls back to
    `OFFTANK_IDLE_SPOT` (3249.85, 563.38), a median 62 yd from him and 47
    from the pile in 29 pulls; the second off-tank has no OS hold and
    walks after its blazes by `rear flank` (40 yd from him); his boss lock
    (`SartharionMultipliers.cpp:54-87`) already zeroes their taunts on him.
    Settled (the user, "agree to all" but Misdirection): both off-tanks
    stand 4.5 yd behind the pile, 23.3 yd from his centre (turning to them
    needs 130% of the main tank's threat), under the damage dealers'
    90/80% threat brake. After the drakes, Misdirection goes onto the
    off-tank holding the Lava Blaze the hunter shoots, cast only while it
    shoots a blaze, never onto the main tank (the user: "Main tank should
    have accumulated tons of threat beforehand, I think it is better to
    missdirect lava blazes to off-tanks"). Today `RedirectTarget`
    (`SartharionTargets.cpp:249-264`) picks the off-tank whenever a blaze
    or whelp is in the room, whatever the hunter shoots: in window 198,
    after the drakes, 133 Misdirections onto the off-tank put 259 shots on
    blazes and 103 on Sartharion, and 66 went onto the main tank.
354. **Malygos damage dealers stand in a Power Spark's pool** (2026-12-21):
    when a spark's pool lies near him, non-tank damage dealers shift into
    it while still hitting him. The user: "when there is a Power Spark on
    the ground nearby they should adjust their positioning to still hit
    the boss and benefit from the spark dmg buff". The pool: 55852 on the
    corpse, 60 s, pulsing 55849 (+50% damage done) within 8.0 yd (traces:
    3012 of 3020 buffed samples within 8 yd). 39 of 44 sparks in 30 pulls
    were gripped, a median 7.5 yd from the stack, but 9 of those sat
    8.4-16 yd off it because the stack's 15 yd clamp
    (`EoEActions_Shared.cpp:54-64`) pushes it out (he parks a median 17.1 yd
    from the tank, not the doc's 22.8). Settled (the user, "agree with
    all"): the pool spot is the corpse moved up to 5 yd toward him, used
    only outside the breath cone (60°) and 15 yd from the tank spot, and
    within melee reach for the melee; casters take a pool out of melee
    reach without the melee; healers, tanks, the grip death knight and
    hunters stay put.
    Window 198's 6 Malygos wipes (25N, 24 of 30 clean) all came from Arcane
    Breath: 5 turned the cone onto the stack (a melee DPS held aggro after
    Tricks of the Trade, or the off-tank's taunt or threat from the stack
    mid-cast), 1 from a breathed melee walking back into the stack with the
    61079 explosion (5 s aura, 10 yd). Settled (the user, "agree with
    all"): the off-tank stands on a flank spot about 24 yd from the stack;
    in phase one DPS threat stops at 90% of the main tank's (lane may
    tune) and Tricks of the Trade goes only onto the main tank; anyone but
    the main tank who takes the breath or holds his aggro goes to that
    flank spot until the explosion is over.
    Both builds wait for the user's go.

Decisions 355-357 are the user's Sindragosa feedback on r24 (2026-12-21,
after its 25H overhead recording), each with a read-only investigation
over window 200 (`1d5de4ee3`), answered the same day. They build as
Sindragosa r25 only on the user's go.

355. **Sindragosa Unchained Magic carriers across the balcony's edge**
    (2026-12-21). The user: "Unchained magic positioning is wrong - they
    should be across the edge of the balcony". Now (25H): `PickUnchainedNode`
    (`SindragosaUnchained.cpp:180-252`, constants :31-39) puts DPS carriers
    on the platform south and west of her, 57-65 yd from S; only 44% of
    carrier ground samples stand on the balcony; splash 8 hits a pull, 114
    of 239 from the south platform. 25N skips the pick (:263-268): its
    Backlash hits only the carrier (0 of 5218 casts hit anyone; the 20 yd
    radius exists only on the heroic rows), so 25N stays as is (assumption,
    decision 30: the mechanic exists only on heroic). "The edge" read as the
    balcony's outer rim (assumption): its side facing her joins the
    platform with no drop. Rim nodes clear of T, Tout, M, S, F' and the Cold
    escapes by 24 yd: 455 (4444.19, 2454.57), 480 (4449.19, 2454.57), 505
    (4454.19, 2454.57), 531 (4459.19, 2459.57), 557 (4464.19, 2464.57), 583
    (4469.19, 2469.57), 610-612 (4474.19, 2479.57/2484.57/2489.57), all
    navprobed on the floor at 203.38; 610 and 612 have no floor 1 yd further
    out. 22 yd apart only 3 fit; 25H has 6 carriers. Only 455 and 480 reach
    T for healing (38 yd); DPS reach her from 455-505 at `CAST_REACH` 46,
    531-557 at 50 (lane may tune; the real limit is about 50.25). Settled
    (the user, "Agree"): all 6 carriers on the rim, the DPS at 505, 531 and
    557, healers at 455, 583 and 610, 7-10 yd from the next carrier (lane
    may tune), so each Backlash also hits 1-3 carriers (about 1k a hit
    today); `CAST_REACH` 50.
356. **Sindragosa tombs held at 10% until the 4th bomb, then broken at
    once** (2026-12-21), the triangle of pairs polished and cleaved down
    with area attacks. The user: "The tombs die too slow, they can wait at
    10% health for the 4th bomb and then explode them as soon as possible.
    The new tomb positionings should be polished and it they need to be
    cleaved down with AoE abilities more aggressively, currently they die
    too slow and it looks like there is a block on AoE". Now: air tombs
    already hold at 10% at 25-man (15% at 10-man), the kept bomb covers 5
    points higher (`SindragosaTargets.cpp:33-61`); at the 4th blast the
    median tomb still stands at 22.4% (25N) / 19.1% (25H), the raid's
    111k/135k a second is about 10% short of taking every tomb to 10%.
    Release comes 0.1 s after the 4th blast, then all tombs take a median
    9.4 / 8.9 s: everyone takes the same tomb (`PickTomb(AnyTomb)`,
    `:192-196`), melee after touchdown take only her back half (P2 alone,
    `UpdateRearTombs`, `SindragosaTick.cpp:269-280`). P1 (nearest her) lags
    15-18 points all hold and holds 19 of 25H's 39 tomb deaths. Two AoE
    blocks:
    - Ground-targeted AoE never lands on a tomb (Blizzard, Flamestrike,
      Volley, Rain of Fire, Hurricane, Shadowfury, Blood Boil 0 casts in 60
      pulls; Death and Decay 4): `PlayerbotAI::CastSpell` aims at the tomb's
      centre (`PlayerbotAI.cpp:3848-3852`), inside its Ice Block (gameobject
      201722, display 9244, size 1.5), and the core's sight check for a
      point (`Spell.cpp:6216-6245`) fails. Navprobed with the six blocks
      placed: every caster-to-tomb-centre line from the stage and three
      raid spots is blocked (24 of 24), all clear without them; the
      triangle's centre (4434.0, 2481.07), 7.6-10.3 yd from all six spots,
      is on the floor and in sight from all four. The core adds the tomb's
      combat reach (6 yd, `creature_model_info`) to an area spell's radius
      (`Spell.cpp:9650-9655`), so an 8 yd spell there reaches all six; so
      does nearly any AoE cast near the triangle, since pairs sit 13 yd
      apart.
    - `SindragosaMultipliers.cpp:132-135` zeroes every area spell once a
      held tomb within 12 yd of the bot or its target is under 25% (floor +
      15), a median 17 s into the 24 s hold.
    Proposed (vetoable): the covers hold at 10% too; ground AoE cast at the
    triangle's centre (a point clear of every block, lane may move it);
    the splash cut only for damage spells, measured from where the spell
    lands with its radius + 6 yd, at floor + 5 (lane may tune); multi-target
    spells (Cleave, Chain Lightning, Multi-Shot) cut only against a floored
    partner within 5 yd; at release each bot first breaks the tomb it hid
    behind, then spreads by health per attacker; for the first bomb ranged
    cast where they stand and start the hide walk just in time; 10-man
    keeps 15% (its tombs hold a quarter of the health). Settled (the user,
    2026-12-21): every tomb holds at 10% until the 4th bomb lands, spares
    included ("Hold every tomb at 10%"; ends `UpdateKeptTombs`' early spare
    break, `SindragosaWalks.cpp:1189-1235`, so the break after the 4th blast
    carries 5-6 tombs); after touchdown melee also break front-half tombs
    40° or more off her line to her tank and over 10 yd from her tank (lane
    may tune; reverses the earlier back-half-only rule); ranged start casts
    to land 0.4 s after the 4th blast (lane may tune); 25N's lone tomb stays
    in P1 ("No, keep as is for now").
357. **Sindragosa off-tank waits on the melee side near her head; swaps
    follow a breath** (2026-12-21). The user: "Off tank should wait on the
    opposite side (on the side with melee) but position himself closer to
    the head. The tank swap should be done after the breath so that both
    tanks are not hit with it, the tank that will handle the swap should
    position himself before the swap in such a way as to not endanger the
    raid when the swap is performed". Now: the free tank waits at F (θ225
    r18, south, front flank, `SindragosaCommon.h:76-85`); planned swaps run
    in the last phase only (`SindragosaTanks.cpp:116-155, 221-248`): walk to
    T 12 s after the breath starts, taunt from 16 s (`SWAP_WALK_MS`,
    `SWAP_TAUNT_MS`), about 6 s before the next breath; her turn at a swap
    is 0° median. Breaths hitting both tanks: 25N 3 of 412, 25H 4 of 332,
    3 of the 25H ones the outgoing tank walking back from A's Buffet hide
    across her front to F. Plan (the user's words, numbers lane may tune):
    the free tank waits at F' θ320 r14 (4429.91, 2475.57), north, 14 yd from
    T, outside the breath and Cleave (11.5 yd from the holder); its Cold run
    turns toward her head, θ300 r27 (4432.69, 2461.19); after a breath's
    cast ends the incoming tank walks to T and taunts from there, so she
    does not turn; the outgoing tank goes north to F' or its Buffet hide.
    Swaps stay last-phase only (Mystic Buffet is cast only there). Taunting
    right after the breath brings about 4 Buffet stacks into the next one
    instead of 2: if holder deaths at the breath rise, the lane may move
    the taunt to 8-10 s after it. F', its 315/325 variants and the Cold
    spot navprobed on the floor at 203.38.
358. **Sindragosa: no healing from inside an ice block** (2026-12-21):
    reverses 313 in the air and the last phase. No bot walks into a tomb's
    ice block to heal its prisoner: a real player cannot enter the solid
    block, and the guides call tombed players unhealable (the block breaks
    line of sight: `sindragosa.wowhead.md:69`, `sindragosa.wt25.md:81` under
    `build-icc-wt/_guides/text/`). Beacon targets keep their pre-shields and
    HoTs; prisoners are saved by breaking tombs in time. The user: "Yes, do
    that".
359. **Sindragosa tomb damage model** (2026-12-21): a model of each air
    tomb's incoming damage keeps every tomb alive until the 4th Frost Bomb
    lands and breaks them all as fast as possible after it. Before the
    blast it counts what will still land on a tomb (casts and missiles in
    flight, DoT and ground-AoE ticks left, splash and multi-target spells,
    pets, melee swings) and lets a bot add damage only while the tomb
    still survives it; after the blast everything lands at once. The 10%
    hold (356) becomes the model's target, lowered only while no tomb
    breaks early (lane may tune). Measures: no air tomb broken before the
    4th blast, every air tomb broken within a few seconds of it, tomb
    health at the blast as low as the model allows. The user: "we also
    need to make a comprehensive model to break tombs as fast as possible
    after the 4 bomb has landed but keep them alive before it lands".
    Window 202 showed the need: 55 25H air tombs broke early, 35 Frost Bomb
    deaths (7 before).

Decisions 360-365 are the user's Putricide feedback after window 201
(`0da797d16`, r35) and its 25H recording, plus answers to the r35 lane's
questions (2026-12-21). Measured over window 201's 30 25N + 30 25H traces
(scratchpad `pp_walk.py`, `pp_spot.py`, `pp_spawn.py`). They build as
Putricide r36 only on the user's go.

360. **Putricide 35% push lead off his own health loss** (2026-12-21): the
    r35 lane's question 2, as 341 did for 80%. The user: "Yes".
361. **Putricide casters and healers stand still while it works**
    (2026-12-21, the user: "Yes"). The user: "Bots spend too much time walking to a specific
    positions this hurts their DPS", and on the casters' group following
    him to a far meal (r35 question 3): "They need to reach him to be able
    to deal damage but I don't think they need to stand near the puddle".
    Now: in P1-P2 ranged move 29% (25N) / 39% (25H) of their alive time,
    melee 48% / 58%, a third of it dealing nothing. Casters and healers
    walk 121-149 yd a minute, 62-85 of it to their slots: slots hang off
    the spot (`SlotPos`, `PutricideStands.cpp:165-181`), and the spot moves
    about 4 times a minute, the group's bearing about 6 (puddles, bombs and
    goo in flight foul slots, `SlotUsable` :499-522); the rest is ooze
    stacking. Proposed: a caster or healer keeps its place while its
    target stays in reach (30 yd, hunters 35; healers their heal reach) and
    the place stays clear of puddles with growth, bomb gas and landing goo,
    on heroic 4.5 yd from the others (Unbound Plague); only then it walks
    the shortest way to a place meeting all of them. Slots only seed the
    pre-pull (364). Ooze stacking unchanged.
362. **Putricide tanked where the green ooze spawns** (proposed, reverses
    236's spot 22 in P1-P2). The user: "Are oozes a priority over the
    boss? They should be". They are (kill order ooze, cloud, him,
    `ResolveTarget`, `PutricideTargets.cpp:118-190`; melee within 30 yd
    of a live ooze hit it 83-100% of the time), but a ranged bot skips an
    add over 30 yd off (35 hunters, :147-150), and ranged stand over 30 yd
    from a live ooze 27-37% of its life, hitting him 76-78% of that. A
    new ooze spawns at the east tank stalker (4388, 3213), a median 40 yd
    from him (35-48); 6% of damage dealers stand within 30 yd of it; melee
    walking is mostly `reach melee` to adds (128-155 yd a minute). Options:
    (a) him tanked beside the green tank from the first Slime Puddle on
    (Wowhead: "drag Professor Putricide directly underneath the green ooze
    tank to wait for it, but only after the first Slime Puddle"; the
    video guide's map), new oozes spawning into the melee; cost: each
    ooze reaches its victim sooner, so more eruptions (25H Ooze Eruption
    deaths 7.3 a pull now); (b) the disc's north-east edge (330's option
    c), about 29 yd from the stalker; (c) spot 22 kept, ranged walking
    into reach of a live ooze. Settled (2026-12-21, the user: "C"): (c);
    a ranged bot over its reach from a live ooze walks the shortest way
    into reach of it (361's place rules), then keeps that place.
363. **Putricide melee chase a cloud only when it is near** (rejected,
    2026-12-21). Proposed: melee hit a Gas Cloud only within about 10 yd
    or while slowed. The user: "No, gas cloud needs to be killed so they
    need to chase it". Melee keep chasing clouds as now.
364. **Putricide pre-pull places** (builds in r36: the user's request, not
    put as a question). The user: "Bots need to
    pre-position before the fight so they don't spend so much time running
    to the boss at the start of the fight". Now the raid waits at the drop
    point 77 yd from his table; first damage at a median 5.5 s. His aggro
    reach is 23 yd (detection 20 + 3 levels, `Creature::GetAggroRange`).
    Proposed, as Festergut does: before the pull casters and healers take
    their opening places 26+ yd from his table (most of spot 22's group
    slots lie 23-32 yd off it), the rest and the melee wait just outside
    26 yd nearest their place; the tank pulls as now. Navprobed before
    merge.
365. **Putricide heroic 80% transition has no waiting spot** (2026-12-21,
    replaces 330 and the 80% part of 237's pre-stack). Asked: back 330
    out, the wait going back by his table (window 201: the transition's
    first 50 s killed 259 in 29 pulls, round 34: 273, 132 before 330, over
    the lane's 200). The user: "Why even have the waiting spot? I think we
    just drop it". At 80% nobody walks to a stack point: everyone keeps
    361's places and the ordinary ooze and cloud handling (stacking on a
    rooted victim, kiting) runs as in phases one and two. The 35% stack by
    his table stays.

Decisions 366-368 are the user's Sindragosa feedback on the r25 25H
recording (`sindragosa-25h-20261221-1921-overhead`, trace
`631_123_sindragosa_1797873761`, video = trace + 10 s). They build as
Sindragosa r27 only on the user's go.

366. **Sindragosa melee step out of Blistering Cold just past it**
    (2026-12-21). The user: "they should step just enough to dodge it as
    to not waste time walking back and forth to their usual place". The
    screenshot's clump is S (θ0 r30): ranged and healers stand there all
    ground phase and it is also their Cold escape (back 0.2 s after it
    lands). Icy Grip lands everyone on her centre (0.0-0.7 yd); they clear
    29.5 yd 4.3-4.5 s into the 5 s cast, so the run takes the whole cast.
    Melee (M, r17) run to S or escape 2 (θ20 r30), 13-14 yd from M, back a
    median 3.7 s after the Cold lands. The Cold reaches 25 yd from her, 3D,
    no body added (`Spell.cpp:9646-9662`: target reach only for a
    player-controlled caster); `COLD_RANGE` keeps 29.5. Settled: melee
    leave along their own line to 27 yd (lane may tune 26.5-29.5), not
    to the fixed escapes; about 1 s a Cold saved per melee. Amended
    (2026-12-21), the user: "also change the ranged position for Cold
    dodge to be the same position as their normal one": a ranged bot's
    Cold escape is its own ground-phase place (S, or its spread place
    round S), never escape 2 or 3; gripped, it runs straight back there.
367. **Sindragosa hunters Disengage and mages Blink out of Icy Grip**
    (2026-12-21). The user: "Do hunters use disengage to break from Ice
    Grip similar to how warlocks do? If no they should, mages can probably
    do this as well they just need to face away from Sindragosa". Now only
    warlocks (Demonic Circle). DBC: Disengage 781 leaps back (speed 20,
    rise 7.5: about 15.5 yd), 25 s cooldown; Blink 1953 20 yd forward, 15 s;
    the Cold comes every 65-70 s. Settled: once gripped, a hunter faces her
    and Disengages, a mage faces its escape and Blinks, each only with a
    landing on the floor clear of beacons and tombs, then walks the rest;
    cuts a ~30 yd run (4.3 s) to about 10-15 yd.
368. **Sindragosa Unchained Magic carriers spread** (proposed, amends 355).
    The user: "there is a whole balcony available but bots only use the
    right side of it... They should stand on the balcony just far enough
    from each other to not damage the other bots and as close to
    sindragosa as to not waste time running back and forth". The rim nodes
    are all on the east side because S and escapes 2-3 sit in the west
    half. Backlash reaches 20 yd (71045, radius index 9). On the probed
    grid (5 yd nodes, `sg_rim*.py`), outside the Tail Smash zone: at most
    5 carriers fit on the balcony 21.5 yd apart and off S, M, F', T (the
    5th 55 yd from her); 6 fit only 10-12 yd apart even with 366 freeing
    the west half (each Backlash hitting 1-3 carriers, about 1k each),
    39-55 yd from her (now 7-11 yd apart, 39-55). Off the balcony, on the
    platform south of her, 6 fit 21.5+ yd apart and off every raid spot,
    15-43 yd from her: 261 (4404.19, 2484.57), 207 (4394.19, 2464.57), 215
    (4394.19, 2504.57), 136 (4379.19, 2484.57), 269 (4404.19, 2524.57), 506
    (4454.19, 2459.57) (grid nodes, not yet checked against the breath or
    beacons). Options: (a) both halves of the balcony, 10-12 yd apart; (b)
    the platform, 20+ yd apart, no splash on anyone; (c) as now. Settled
    (2026-12-21): the balcony, both halves. The user: "It still better than
    the current version (I mean the balcony part of your suggestion). One
    carrier should overlap with one of the other carriers so that there is
    more space to spread for others". So six carriers take five places
    21.5+ yd apart and off S, M, F', T, the nearest to her the balcony
    allows; two carriers share one place (which two: lane's pick).

Decisions 369-370 are the user's Sartharion feedback on the 25N overhead
recording `sartharion-25n-20261221-1935-overhead` (trace
`615_124_sartharion_1797874579`, video = trace + 10 s), measured over window
202's 30 25N pulls (`os_q1.py`, `os_q2.py`, `os_tl.py` in the scratchpad).

369. **Sartharion damage dealers keep hitting a drake through a wave or a
    fissure** (2026-12-21, the user: "a, b, d, don't do c": (c), the
    ranged and healers spread in X slots, is rejected). The user: "At 1:47
    all non-tank bots stacked together even though Shadron was alive. Is this to dodge the lava waves?
    If so it should be adjusted, off tank held Shadron perfectly fine in a
    line so all non-tanks could attack Shadron without this waste of time".
    The stack is a fissure, then a wave: 20 bots left the realm at 1:33.5
    beside a Twilight Fissure cast on the raid hold (3248.6, 535.5) while
    they were in; `SartharionAvoidTwilightFissureAction` sends every non-tank
    to its first candidate, fissure X + 10 = (3258.6, 535.5), melee from X
    3240 walking through it, and `sartharion fissure first` (an Exclusive)
    vetoes their attacks; then the 1:35 right wave's `sartharion dodge
    movers hold` (`DodgeLive`) held `reach melee` to 1:41.8, though Shadron
    at (3234, 534.2) stood in that wave's safe lane. Damage resumed at
    ~1:39.7 (ranged), melee back in reach ~1:43. Window 202, melee with a
    drake landed: in a drake's reach 65%; out of reach walking to it 15%,
    within 10 s of a realm exit 10%, under a wave 8% (4% with its drake in a
    safe lane), in a fissure dodge 2%. 27 of 90 fissures landed exactly on a
    raid hold: `RaidLineX` gives ranged and healers one point (the 8 yd band
    is only an arrival tolerance), and a fissure moved a median 16 bots.
    Bots ran out-of-combat actions 196 times within 10 s of a realm exit.
    The 10-man already has `MeleeWaveStand` (melee hold a wave-safe point
    in the drake's reach) and the spent-fissure rule (`FissureHarmless`),
    both `LoneOffTankRaid`-gated. Proposed, both sizes (decision 30): (a)
    both rules at 25 too; (b) the fissure dodge takes the nearest candidate
    on the bot's own side, never across the fissure, and lets through
    attacks that need no step; (c) ranged and healers spread over the band
    in X slots instead of one point; (d, lane bug) a bot leaving the realm
    re-engages at once.
370. **Sartharion Lava Blazes land in the melee pile** (2026-12-21, the
    user: "Yes" to (a); amends 353). The user: "I don't see melee bots
    cleaving adds when only Sartharion is left. We probably need to make off-tanks drag adds to
    melee bots so that they cleave them". 353's stand is built
    (`OffTankPileStand`, 4.5 yd past the melee's stand, 23.3 yd from his
    centre, outside his 20.83 yd melee range). Window 202 after the drakes:
    off-tanks within 8 yd of the melee centroid a median 55% (41-93%); a
    blaze has 1+ melee within 8 yd 45% of its life, 3+ 35%; blazes sit on
    the off-tanks 66%, ranged 14%, healers 6%; 53 a pull, a median 5.7 s
    each. The melee area attacks fire (Divine Storm, Consecration, Death and
    Decay, Fan of Knives, Fire Nova, Magma Totem, Swipe; Death and Decay
    ticks hit blazes as often as him), so the gap is distance. Options: (a)
    the off-tank stands on the melee's stand or 1-2 yd past it (lane may
    tune), inside his melee range, where turning him takes 110% of the main
    tank's threat instead of 130%, still under the 90/80% threat brake (no
    off-tank braked in the recorded pull); (b) as now.

Decisions 371-373 are the user's Lich King feedback on the 25H recordings
`the-lich-king-25h-20261221-1903-overhead` (trace
`631_121_the-lich-king_1797872739`, video = trace + 10 s) and `…-1912-ranged`
(`631_122_the-lich-king_1797873249`), r34 code, measured over window 201's 30
25H pulls plus those two (`lk_adds.py`, `lk_ghoulhits.py`, `lk_bigplague.py`
in the scratchpad). The animated guide's phase one is re-read off one frame a
second of video 2:00-4:29 in `build-icc-wt/_guides/img/video/the-lich-king-traps/`
(named by video time, contact sheets in `sheets/`; the section itself is
`_guides/video-raw/lk-guide-hk1zwGAl0-4/lk-guide-p1.mp4`).

371. **Lich King phase one in the guide's trap squares** (2026-12-21, the
    user: (a) and (c), builds in r35; replaces 229's squares and 348's L1
    hold, amends 308). The user: "The positioning in Phase 1 is not how
    I want it. The video guide has good visual explanations during the
    shadow trap section so you need to make more screenshots to better
    understand concept of shadow trap segmenting". The guide (frames
    0214-0222): the floor beside him is cut into fixed squares about one
    trap circle wide (a trap's 5 yd circle nearly fills one), all touching:
    two joined corner to corner for him and the melee at the foot of the
    throne stairs, reaching over the centre ring's edge, and a 2×2 block
    for the two ranged groups and the healers inside the ring right beside
    them, one square spare. Each group spreads inside its square. A trap
    landing in a square takes it out and its group steps into the free
    square next to it; when traps fill his square the tank moves him into
    his second one and the melee follow. Traps pile up (four or five down
    at 2:20-2:22) and the groups end packed into the squares still free.
    The add tank holds its adds beside the squares, by the ice shard next to
    him in the plague part (4:00-4:08), where a carrier walks to them in a
    few yards. Ours: four points 10-21 yd apart (S1-S4 at 181-213°,
    18.5-35.5 yd), each group packed within 2.5 yd of its point
    (`SQUARE_SPREAD`) and moved whole to another point once a trap comes
    within 7.5 yd; the add tank spot (140°, 30) 23-39 yd from them; him held
    at L1 (180°, 12), melee stepping off traps one by one. Proposed: the
    guide's squares, sized and placed by the lane and navprobed, each group
    spread inside its own, the add tank beside the block in a carrier's
    reach of every square; (a) at the foot of the stairs as in the guide,
    or (b) beside L1, where 348 holds him now; and (c) the holder moves him
    into his second square when traps fill his first, or (d) he stays put
    and melee step off as now.
372. **Lich King ghouls on the free tank** (2026-12-21, the user: (a),
    builds in r35). The user: "Ghouls are
    just attacking whatever they want, the goal is to have them on an
    off-tank". Window 201 25H: a ghoul's victim was a tank 54% of the time
    (the holder included), a melee bot 37%, ranged 7%, a healer 2%; ghouls
    lived a median 41 s, stood within 10 yd of a live Shambling 46% of the
    time, and their melee killed 53 bots in 20 of 30 pulls. Melee hits on
    ghouls are splash (Death and Decay, Blade Flurry, Seal and Holy
    Vengeance, poisons, diseases: 10,414 triggered hits against 24 own casts
    over 10 pulls), so the ghouls stand in the melee round him. Cause: the
    free tank's taunt pick (`LichKingTanks.cpp`, its free tank branch) takes
    a loose Shambling first, holds its taunt while a Shambling is due or
    emerging, and otherwise taunts the nearest loose add, one at a time; the
    area taunt is warrior or druid only, with 3+ adds within 10 yd; the
    stand-in (a DPS death knight or paladin) acts only with no free tank.
    Options: (a) the free tank picks up each ghoul wave as it spawns (three
    within 10 yd of him every 30 s from 10 s) with its class's multi-target
    threat (lane's pick: Death and Decay on the spawn and Death Grip;
    Avenger's Shield and Righteous Defense; Thunder Clap, Swipe or an area
    taunt) and keeps them in its pile, a loose Shambling still first; (b)
    the stand-in takes every ghoul wave and holds it beside the free tank,
    inside the plague's 10 yd jump.
373. **Lich King plague onto the Shamblings** (the user's question, answered
    by measurement; the fixes ride on 371 and 372). The user: "Do non-tank
    bots pass their plague to shambling horrors? From what I see they die
    too slow probably because they have little to no stacks of plague". A
    carrier walks to the nearest add the free tank holds, ghoul or Shambling
    (`PlagueWalkSpot`). Over the 32 pulls, 218 plague carries (`--plague`)
    ended on a ghoul 26%, a Shambling 19%, lost 36% (`far` or `stranded`:
    the pile judged out of reach before the first tick, so the carrier
    isolated and was cleansed onto nothing), no add up 12%, still walking
    6%. Window 201's Shamblings lost a median 77% of their health in phase
    one (45% a minute); the 1903 recording's only 8.5% (2 of 8 plagues
    reached a Shambling, 4 lost). Stacks do build: 49 plagues of 10-19
    stacks jumped back onto members in 30 pulls (5+ stacks: tanks 31, melee
    13, ranged 12, healers 8), cleansed in a median 1.4 s, no plague deaths.
    The gaps are the far squares (371) and the ghouls dying in the melee
    instead of in the free tank's pile (372), so a plague can't hop ghoul to
    ghoul onto a Shambling, the guide's way to its 7-8 stacks.

Decisions 374-380 are the user's Putricide feedback (2026-12-22) on the 25H
recording `professor-putricide-25h-20261222-1122-overhead` (trace
`631_3_professor-putricide_1797931421`, video = trace + 10 s, r36 code),
measured there and over window 204's 60 pulls (`pp_catches.py`,
`pp_catches_all.py`, `pp_steps.py`, `pp_steps_all.py`, `pp_kite_replay.py`,
`pp_bot_walk.py` in the scratchpad). They build as Putricide r37, at every
difficulty (decision 30).

374. **Putricide's first slimes land on the wall by the green ooze tank**
    (2026-12-22; replaces 364's places on spot 22 and 271). The user: "At
    the start of the fight boss should be dragged under the green ooze tank
    and first two slimes should be dropped on the wall there as well by
    stacking the raid in one place on the wall", so that as it grows "half
    of it is like in the textures of the wall". Before the pull the raid
    waits stacked at W, the tank brings him from his table under the green
    tank and up to the stack, so the tank and melee reach him without
    leaving the wall, and everyone stays on W until the first pair has
    landed (10 s in, under two random players, no range limit), then steps
    out to 361's places and he goes to 376's spot. The user: "The stacking
    spot should be as close to the wall as possible so that when slime grows
    it is growing into the wall texture which means it doesn't fill the
    arena as much". W is (4399.0, 3231.5, 389.46), the wall 0.5-1 yd off at
    0-45°; a slime lands on its target's own position, so the stack parks
    tight on W (0.3 yd, not `PP_STAND_PARK`'s 0.75). On open floor there: 53%
    of a 20 yd slime, 59% of a 6 yd one, against 67% and 93% 4.5 yd off the
    wall (`pp_wall_best.py` in the scratchpad, a half-yard floor map).
    Navprobed: floor 0.5 yd all round W, sight clear to both ooze spawns and
    his table, the walks from it (47 yd) and from the drop point (63 yd)
    normal; 21 yd from the green ooze's spawn (4388, 3213). The corner at
    (4395.2, 3240.0) would leave 44% on the floor but lies 28 yd from that
    spawn, too far for 376. The holder and the driver (drinking at his table
    then) can draw a slime too. 364's
    readiness must stop missing the pull: on window 204 the raid was still
    at the drop point in 29 of 60, the places waiting on every paladin's
    blessing (`OPENING_WAIT_BLESSING`).
    Nobody backs off him while stacked. The user: "The hunter will most
    likely use his disengage when stacked on the wall because he is too
    close to the boss so we need to make him not do so". Two things would
    move a hunter: the class trigger "enemy too close for auto shot"
    (`disengage`, then `flee`, `GenericHunterStrategy.cpp:105`) and the
    place rule's own minimum distance (`AimOf`'s `floor`, `MeleeRange(boss)`
    + `HUNTER_DEAD_ZONE`), which calls a place that near him broken. Build:
    the wall stack is a held stand from the pull until the first pair has
    landed, so `IsPpMovementOwned` blocks Disengage and Blink and the stand
    hold blocks `flee`, and it never goes through the place rule. Proof in
    the trace: no Disengage (781), Blink or hunter off W before the first
    pair lands. Window 204 can't show it: 4 Disengages in 30 25H pulls and 0
    in 30 25N, none in the first 12 s, but no hunter stood near him then.
375. **Putricide's abomination keeps one wall slime all of P1-P2**
    (2026-12-22, the user: "Yes" to its size and end; replaces 325's
    reserve, amends 252 and 320). The user: "this one slime should be saved
    for most of the fight, so that Abomination always has something to eat.
    So he eats the first slime, the second one in this pair at the start of
    the fight is left and reduced to a small fraction. The other slime
    pairs during the fight are eaten". Of the first pair it eats one whole
    and trims the other, the one better into the wall, to about 5 yd; that
    one is never finished. Later pairs are eaten whole first. It may grow
    to about 20 yd (36 stacks, one spit's 12 eats) going into the 80% and
    35% transitions, and is eaten whole in the 35% one, before he takes the
    abomination back. Sizes and when it starts growing: lane may tune. If
    neither of the first pair lands by the wall the next pair's better one
    is saved (assumption). Why: 28 25H clouds caught their target in window
    204, killing 302; 15 were never slowed, the abomination under a spit's
    45 energy (0-29), and killed 215; in 13 of those 15 no slime lay on the
    floor. After 35% it had under 45 energy at 35 of 56 picks. A 5 yd slime
    regrows about 31 energy a 35 s cycle.
376. **Putricide held near the green ooze's spawn in P1-P2** (2026-12-22;
    replaces 236's spot 22 and 362 (c)'s choice of it, amends 342). The
    user: "the boss should be held near the place where the ooze spawns,
    but not strictly, it can be adjusted depending on slime pools, choking
    gas, etc". He is held near (4388, 3213), by the saved slime's edge
    where that keeps him close, stepping off slimes, gas bombs and blasts
    to the nearest clear ground and back once clear; he is no longer
    dragged to a far meal. 342's melee side and the driver's eat-and-slash
    spot stay. New green oozes then spawn within every damage dealer's
    reach and the cloud's spawn (4324, 3215) is 64 yd off. Watch: 25H Ooze
    Eruption deaths (101 in 30 pulls), as each ooze reaches a victim
    sooner. P3 stays by his table (239).
377. **Putricide's heroic 35% transition has no waiting spot** (2026-12-22,
    the user: "Yes"; replaces the 35% part of 237's pre-stack and 365's
    exception). As at 80%: everyone keeps their places near the saved slime
    with the ordinary ooze and cloud handling, and the raid walks to his
    table as P3 starts. The alcove by his table (50-58 yd off the centre)
    is a dead end: 9 of the 28 catches (112 dead) had the kiter past 45 yd
    on that side (bearings 70-121°), and there the code's 36 yd kite disk (`KiteEnd`, `PP_KITE_RADIUS`) points every leg
    back at the middle, into the cloud (`631_10_…1797887442` at 330.7 s,
    a 58 yd gap gone in 4.3 s, 23 dead).
378. **Putricide's kiter plans its whole route** (2026-12-22). The user:
    "when kiting, the bot should look ahead to predict that there is
    something that needs to be dodged, so that he chooses the kiting
    direction better". `PutricideKite.cpp` scores one 10 yd leg at a time.
    The recording at 209.8 s: a hunter with a 50 yd gap to a slowed cloud
    held at the wall (67°, 35.7) for 4.4 s, bombs 10 and 18 yd off on one
    side, then went one way, back and on again in 2 s and was caught at
    10.6 yd, 14 dead. Build: simulate the cloud's pursuit along candidate
    routes for the bloat's remaining time round slimes, gas, armed and
    arming blasts, walls and the alcove, take the one that keeps the widest
    smallest gap, start it while the way out is open, hold only where a way
    out remains, and keep the direction unless the route is newly blocked;
    healers' reach only breaks ties. Not r25's onward-leg rank again
    (backed out in r27: it looked one more leg ahead and gave up healers).
    An unslowed cloud (8.05 yd/s against 7) still catches a kiter on any
    route, so 375's energy carries those.
379. **Putricide's bots walk round a slime in one go** (2026-12-22). The
    user: "when bots are blocked by the slime pool, they go back and forth
    in small steps to try to get around it. This wastes a lot of time. We
    need to make bots go around it faster in less steps". The straight walk
    (`reach melee`, `set behind`, `reach spell`, the stand and place walk)
    enters the slime, `icc putricide dodge` turns it back out, and the two
    alternate about once a second: direction reversals within 6 yd of a
    slime a pull, 25H melee 98 with `reach melee`, ranged 44 and healers 19
    with `stand`; 25N ranged 118, healers 65, melee 49; a pull's bots spend
    128 (25H) and 166 (25N) bot-seconds in runs of three or more. In the
    recording six melee did it for 13-17 s from 84 s. Build: a walk whose
    line crosses a slime goes round its edge (with its growth) on the
    shorter clear side in one move, for every such walk; a target inside a
    slime is waited for at the edge nearest it. Kiters and ooze stackers
    may still wade.
380. **Putricide's last phase has no stack** (2026-12-22; replaces 238's
    phase 3 half, amends 361). The user: "The last phase is a dps race so we
    can't spend time walking to stack, we will see how it goes in the
    pulls". Today heroic P3 packs the raid through one function,
    `PlagueBounces` (`State/PutricideState.cpp:164`): packed slots, no
    places, no receivers, no carrier hazard, no spacing. Build: drop the
    pack, so P3 keeps P1-P2's places at every difficulty and a bot walks
    only into reach of him or out of a hazard. Assumption: Unbound Plague is
    then passed carrier to receiver from the 8th second as in P1-P2, not
    bounced. Judge in the pulls: P3 length, raid damage in it and Unbound
    Plague deaths against window 204.

r36's question on what bots do after an ooze explodes is closed, no change:
361's places already replaced 38's wait. The user hadn't seen them stand
still, and the traces agree: in the 12 s after an eruption with an ooze alive,
25H ranged move 67% of the time, stand in reach of it 31% and out of reach 1%;
25N 56%, 42% and 2% (`pp_after_ooze.py` in the scratchpad).

381. **Sartharion is done mechanically, polish goes on for kill time**
    (2026-12-22). The user: "Sartharion is done mechanically but I think it
    still can be polished a bit with the goal of decreasing the kill time".
    On `910f38ce5`: 30 of 30 clean, kills 4:16-5:07, median 4:33 (A 4:39,
    B 4:45, C 4:25). The user, 2026-12-22: "Let's try all 3": (a) at 25 the
    squad stays out of Vesperon's portal and finishes him if he is at about
    25% or less as it opens (lane may tune; 10-man has the like for Shadron,
    `sartharion.finishshadron`), else it goes in as now; (b) at 25 it stays
    out of Shadron's too and finishes him, undone if the main tank dies under
    Gift in 2 or more of 30 pulls; (c) after the drakes ranged stay on
    Sartharion, under 10% too, melee and off-tanks cleave the blazes, and a
    ranged takes only a blaze that is on a healer or a ranged (replaces the
    user's "nearest blaze" choice). 10-man's own portal choices stay. Built as
    Sartharion r3, tested in Putricide r37's window. Measured over those 30
    (`sarth_*.py` in the scratchpad), damage as his and the drakes' health:
    - Vesperon's trip, 2:41 for a median 19 s, 16 damage dealers inside: he
      has 18.8% (6-34%), the raid misses 1.8M, 21 s (12-37) at its pace after
      the drakes; finishing him instead takes 6.1 s (1.7-12.3) at the pace
      before it. His acolyte and Torment come 32 s after he lands and never
      if he is dead (`JustDied` resets his events, clears the portal and
      Torment), so he would fall before the 2:50 wave in most pulls.
    - Shadron's trip, 1:27 for 7.3 s: he has 51.5% (37-72%), 0.9M or 10 s
      missed, 14.9 s (8-32) to finish him. Gift then lasts to his death, 15 s
      for 6.7 s now (main tank's lowest under it a median 49%, 19% once), but
      Shadron's own +100% fire taken ends sooner.
    - After the drakes 85% of the raid's damage lands on him over 10%, 63%
      under it; ranged are on blazes 40% and 70% of that time. Blazes deal
      the raid 0.1k and 0.4k a second (at most 1.6k), nobody died there in 30
      pulls. All of it on him would save up to 15 s, less in fact: area
      damage on blazes does not carry over.
    - Not a loss: ranged with no target in the trace after a realm exit hit
      Shadron at full pace.
    - A kill near 4:00 loses the second use of 3 min cooldowns (the burst
      window opens at 1:10): the next thing to look at.

Decisions 382-385 are the user's Sindragosa feedback (2026-12-22), measured
over window 204's 60 pulls on `533cbd94e` (`sg_f4_*.py`, `np_sg_f4*.sh` in the
scratchpad). They build as Sindragosa r28, at every difficulty.

382. **Sindragosa hunters' Disengage always goes toward the dodge spot**
    (2026-12-22, a bug in 367). The user: "Fix the disengage so hunters fly to
    the direction where they need to dodge". 49 of 472 leaps went exactly
    backwards, away from the spot, and the Cold hit 41 of those hunters; 0 of
    the 423 right ones. All of them are our `icc sindragosa cold leap`, never
    the generic `disengage`. In the last snapshot (under 0.13 s old) before a
    right leap the hunter still faces the pull (233 of 233); before a wrong
    one it already faces its spot (30 of 32): the stand walk queued under Icy
    Grip's jump has started, and the leap uses the walk's facing, not the one
    the action set. Where it is overwritten was not found by reading
    (`SetOrientation`, `Spell::prepare`, `Unit::JumpTo`, `KnockbackFrom`, the
    `SMSG_MOVE_KNOCK_BACK` handler): find it, or stop the walk before facing.
    Mages' Blinks: 0 of 323 wrong. Done when no leap goes the wrong way.
383. **Sindragosa: one place for ranged, one for healers** (2026-12-22, amends
    209 and 366). The user: "The blistering cold dodge for ranged is still not
    the same as where they normally stand, we need to make a single
    positioning for this. Let's pick the one where warlocks drop their
    demonic circles". Then, on the overhead recording
    `sindragosa-25h-20261222-1110-overhead` (trace `631_1_sindragosa_1797930719`):
    "at 0:49 warlocks were at their circles, ranged DPS is near the circle but
    not on top of it like warlocks, at 0:52 they moved to another spot... my
    idea is for ranged dps to stand on the same position where the demonic
    circle is and eliminate this unnecessary walk". That place is the circles'
    ground, S at L (4449.19, 2484.57), 30 yd off her: stand, Cold dodge and
    circle. Cause: the stand is polar from her latch, so it moves whenever she
    does. In that pull she stood 4.6 yd off L, so the stand was 4.8 yd off the
    circles; the Cold moved her 6.2 yd more, and at 0:50-0:52 everyone walked
    after it (warlocks 11 yd). Window 204, ground phase, no carrier: before
    the grip 33-36% of ranged DPS stand over 3 yd off that ground, and after a
    Cold 85% (25H) and 70% (25N) walk a median 6.3 yd to the moved stand,
    though she is then 30.6 yd (median) from the circles. Healers walk more:
    all 747 of their `heal range` runs went to a node about 20 yd from S, back
    a median 3.8-5.6 s later, 431 not within 20 s, and so did 179 of a paladin
    under its Frost Resistance Aura (25 yd from M). The user: "Healers can
    stay as is, though if they also have such unnecessary walks we should
    remove them". On moving the holder to keep him in their reach: "No, tank
    shouldn't change the positioning, it risks breaking everything else,
    healers can stay at a different position than ranged dps so that they can
    heal the tank". So no tank place changes, and:
    - ranged DPS stand, dodge and drop circles at S;
    - healers stand and dodge at H, 29 yd east and 6 south of L (4448.19,
      2478.57), 6 yd from S. The holder at Tout stays within 38 yd of it in
      96-98% of ground Colds (S 1-2%) and she stays over 25.5 yd off it in
      93-98%. Floor and mesh fine, sight to T and Tout. The heal-range nodes
      go. The last phase is in 384;
    - a paladin under its Frost Resistance Aura steps out like the other melee
      (step to Tout 38 yd, the aura reaches 40);
    - S and H stay on that ground, first to last phase, while S lies 28-36 yd
      off her, and never follow her latch: not after a Cold, not when she
      lands off L. Past the band they move once, and the circle is cast anew.
      Done when nobody at S or H walks after a Cold. The air stage stays
      3.8 yd off S (S is under 12 yd from a beacon pair).
    Unchained Magic carriers keep their places (368), but place 5 moves to
    (45.5, -20.5) from L (4464.69, 2464.07, probed): (45, -20) is 21.26 yd
    from H, under `BACKLASH_KEEP`. Agreed ("Yes, remove the unnecessary
    Unchained Magic walk"): on heroic a carrier whose Unchained Magic ran out
    waits there for the next cast (0-5 s later) and leaves only if it is not
    picked: 240 of 520 were picked again within 6 s, after 34 yd of walking
    to S and back.
384. **Sindragosa last-phase tombs in one closer spot** (2026-12-22, replaces
    245's two spots and their alternation). The user: "Tombs in Phase 3 should
    be placed closer to the Sindragosa, melee can adjust to make space for it.
    The goal is to cut the time needed to move", then "The tomb can get closer,
    the dodge is just to assume position behind it so there is less walk when
    bots need to hide behind the tomb", then "One tomb spot sounds good". Now a
    hide starts 14-22 yd from the tomb for melee, 17.5-20 for ranged, and every
    role moves 33-36% of the phase. Polar from her (lane may tune 2 yd and 5°):
    - every last-phase tomb at 336°/20 (4437.46, 2476.44). M stays 13°/17, 12.1
      yd off it, the holder is 20.8 off. A tomb nearer than 20 saves melee at
      most 1-2 yd, since all must stand 12 yd off its landing (splash 10), and
      costs ranged as much: they stand at 30.
    - hides, all out of her sight for six turns of the block and eyes 0-12 yd
      up: melee 339°/24 (4441.60, 2475.97), 14 yd from M; ranged 339°/28
      (4445.33, 2474.54), 11 yd from S; holder healers 333°/28 (4444.14,
      2471.86), T (25.5 yd) and Tout (28.8) in sight. The block's sure shadow is
      only about 2 yd to each side of its middle.
    - S never sees T past this tomb, so holder healers stand on the tank's side
      all last phase, about (28, -20) from L (4447.19, 2464.57), T and Tout in
      sight. Floor and mesh fine at every place above.
    - T, Tout and F stay (383). F is 7.7 yd from the tomb, inside the splash:
      the free tank leaves it for each beacon already (326), so check he is
      12 yd off as the tomb lands.
    - node 455 is 20 yd from the ranged hide: no carrier with Instability there
      in the last phase.
    Why guides use two spots (Wowhead, the animated guide, checked for the
    user): the next tomb must not freeze those still behind the last one, and
    the last one stays as cover until the next is up. Wowhead's price for it:
    behind the far tomb healers lose the tank. Their beacon comes every 15 s,
    ours every 18-22. Window 204 (30 pulls): hides end a median 11-13 s after
    the landing, the next tomb lands at 20-21, and 2 s before that 9% of hides
    at 25H and 21% at 25N still ran. So with one spot:
    - as a beacon's player walks in, whoever still hides steps out to 12 yd and
      goes behind the new tomb as it lands, at worst one Buffet pulse (6 s);
      nobody starts a hide the next landing would cut short;
    - the old tomb breaks as the next one lands, as now.
    Back out to two spots if a last-phase beacon freezes anyone but its player
    in 3 or more of 30 pulls, or non-tanks' peak Buffet stacks rise.
385. **Sindragosa last-phase Cold dodged behind the tomb** (2026-12-22). The
    user: "In phase 3 it makes sense to dodge Blistering Cold behind the
    Tomb". The tomb does not stop the Cold (70123 ignores line of sight at
    every difficulty), so the dodge is 28 yd out in the tomb's shadow (384's
    ranged hide). One walk then dodges the Cold and drops Mystic Buffet, and
    Icy Grip skips anyone already out of her sight there. A tomb stood at the
    grip in 69 of 75 last-phase Colds and lasted until the Cold landed in 65.
    So in the last phase, T being the grip:
    - T-8 s or earlier (median 9.3): the beacon; its player walks to the spot,
      everyone else keeps 12 yd off. T-13 to T-0.1 (median 1.7): the tomb.
    - T: the grip pulls everyone she sees; one already hiding stays. Tanks do
      what they do now.
    - T+1 to T+6, the cast: melee, ranged and raid healers run round the block
      to 28 yd in its shadow, about 30 yd, 4.3 s, past 25 yd after 3.8.
      Disengage and Blink go that way and land clear of the tomb. A warlock
      teleports to its circle on S and walks the 11 yd on only if its Buffet
      is due. Holder healers dodge at their own hide or stand, both outside
      the Cold with the holder in sight.
    - After T+6 each stays hidden until its Buffet is gone (8 s at most),
      hitting the tomb. The next beacon goes out a median 4.8 s after the Cold
      lands (1.1 at least), its tomb 7 s later.
    - The tomb's own hold stays: `IsSgTombHeld` keeps the newest one up until
      the next tomb or until its prisoner is in danger (Asphyxiation 22.5 s
      in). If it breaks early, 28 yd is still outside the Cold.
    - No tomb up, or a beacon on the spot: S, H and the melee step, as on the
      ground. A heroic carrier with Instability goes to its place, never one
      under 21.5 yd from the hides.
    This also ends `OwnColdSpot`'s edge spots 10-24 yd off her: 16 of the 21
    healers hit in that phase were on its `own` run.
386. **Lich King phase one as one walk round the ring** (2026-12-22, the user's
    drawing, settled the same day; builds in r36). The user: "I am not
    happy with phase 1 positioning. I found another guide that I think should
    work better. Check the screenshot, it is a schematic of how the raid
    should move in Phase 1", then "The inner line is for off-tank holding
    Shambling horror, main tank is on the outer line with melee". Drawing:
    `build-icc-wt/_guides/img/the-lich-king-p1-walk.jpg`; its video's
    transcript (25H, a guild's PTR kills):
    `build-icc-wt/_guides/text/the-lich-king.techno-video.md`, phase one in
    lines 35-101. Replaces 371's squares, 351's drag, 348's hold and AT. Read
    off the drawing as (θ, yd from C), the stairs at 180 (10.8 px a yard, C at
    pixel 765, 632); navprobe: floor at every stop and 5 yd to its four sides,
    and each outer stop sees its middle one:
    - outer, him, the main tank and melee: (139, 33) (106, 32) (77, 30)
      (47, 34) (15, 33) (345, 30) (313, 32) (284, 32) (264, 43), 8 steps of
      15-19 yd;
    - middle, ranged and healers: (175, 38) (150, 27) (114, 22) (70, 18)
      (22, 20) (337, 19) (289, 19), then the inner line's last stops, 8-20 yd
      from the outer stop beside it;
    - inner, the off-tank and the Shamblings: (147, 16) (75, 8) (26, 14)
      (344, 15) (302, 16) (272, 19) (250, 24) (239, 32) (234, 42) (230, 50),
      9 steps of 9-16 yd, 5-12 yd from the middle line, 14-22 from the outer.
    From the video: melee, ranged and the Shamblings form a triangle, every
    Shambling facing the same way, away from both camps, so a plague carrier
    of either camp reaches the off-tank before the 5 s tick and is dispelled
    there; a hunter pulls the second and third Shambling in with Distracting
    Shot so it comes at a good angle, until the off-tank taunts it; a trap on
    the main tank is passed on one agreed side round him, never crossed;
    warlocks set their circles at the end place before the pull; the walk ends
    near the edge for the first winter (the user: yes). It names no moment to
    step and is heroic only.
    Fits our pace: window 204 25H cast a median 9 Shadow Traps before the
    first winter, at 2:35 (2:21-3:20, 28 of 30 pulls); 25N has none, 2:01.
    It also answers window 204's 25H: Shockwave 210 hits, a member in a held
    Shambling's cone 26% of the time, 81 trap hits from melee crossing one.
    Settled (the user: "1. Agree 2. Yes 3. Try it, the main thing to watch for
    are shamblings dying to plague, from what I see they still live too
    long"):
    - When to step: everyone one stop as a trap lands at any group's place,
      else stand and cast, catching up toward the end place on his health so
      all are there by 70%.
    - 25N, no traps: hold the first stop, walk to the end place before 70%.
    - Ghouls (replaces 372): a DPS death knight in the melee holds them there
      to be cleaved, off the plague's way to the Shamblings; the off-tank as
      in 372 with no DPS death knight in the raid.
    - The measure: how fast the plague kills the Shamblings. Window 204
      (`lk_shambling_life.py`, `lk_plague_uptime.py`; ticks read off health
      steps, since the trace names no jump): at 25H the first Shambling lives
      a median 124 s and 19 of 30 are dead by the winter, the second 64 s and
      23 of 30, the third 3 of 30 (up a median 18 s); at 25N 7 of 30 and 0 of
      30. The plague is on them only 31% and 41% of their lives (25H first and
      second; 25N 41% and 36%), its first tick 31 and 22 s after they appear;
      once on, stacks are fine (a median 3.4 and 7.9). Other damage takes 18%
      and 7%. So the gap is the plague's time on them, not its size.
387. **Sartharion round 4: big cooldowns on the drakes** (the user, 2026-12-22,
    builds in r4). (a) "Agree": at 25 burst is no longer held while Gift of
    Twilight makes Sartharion immune, as the bots hit a drake then
    (`SartharionBurstWindow` calls him their target at 25 whatever is up).
    (b) "Try it": at 25 the burst window opens on Tenebron, as at 10. The
    user's concern is two drakes alive at once ("It is important to avoid the
    situation of two drakes being alive at the same time"), and the overlap is
    Tenebron's with Shadron: 13 of 30 in window 205, by 12.0 and 17.7 s in
    its two unclean pulls, while Shadron dies a median 30.5 s (19.8 at least
    but for os2's 6.7) before Vesperon is hit. Undone if Shadron outlives
    Vesperon's first damage in 2 or more of 30 pulls. (c) "Leave as is": no
    Divine Protection on the Gift wave; no wave hits the main tank (0 of 30),
    the button covers him while the dodge takes him out of the healers' reach.
388. **Sindragosa round 29** (2026-12-22, out of window 206). The user: "1-4 yes
    to all but let Unchained Magic carriers cast freely from 5%", so (a) and (b)
    as proposed, (c) from 5%:
    (a) 384's one spot stays although its back-out line fired. Six of the nine
    frozen were the last tomb's own prisoners, freed or still inside as the
    next tomb landed on the same spot: break the old tomb about 4 s before the
    next lands, so its prisoner is 12 yd off.
    (b) The last-phase tomb falls too soon: it stands a median 13.5 s at 25N
    (15.8) and 11.5 at 25H (14.3), under its 20% floor after 8.1 and 7.1 s, and
    breaks with a median 3 and 2.5 hiders still carrying Buffet; the next one
    comes 20.5 s after it. Floor to 40% there.
    (c) 244's free casting from 8%: she takes a median 42 s from there (31-70
    in the 15 kills), carriers reach up to 19 Instability, and 49 killed
    themselves under 8% in 30 normal pulls, 23 of them at 3-8%. From 5%
    instead (the user's number, 3% was proposed), about 25 s; amends 244.
    (d) Without a question: the splash of the shared places on S and F, and why
    the tank on her dies first in B and C (10 and 9 of 10 pulls at 25N, A 2 of
    10; A tanks with a paladin and a death knight, B a warrior and a druid, C a
    druid and a paladin), by Frost Breath or melee at 3-7 Buffet stacks.
389. **Sartharion: damage dealers on a fresh drake** (2026-12-22, r4's question,
    the user: yes; builds in r5). A drake that just landed killed 16 raiders in 12 of
    window 205's pulls (os2 and os11 aside), often one past the off-tank's
    threat. Damage dealers stop at 90% of his threat until the drake
    is under 80%, as on Sartharion. Window 207: 16 of the 17 deaths in the clean
    kills are these; with it r4's 95 to 90% back-out for Tenebron is not needed.
390. **Lich King round 37** (2026-12-22, out of window 207, the user: "Yes do
    that"; builds in r37):
    (a) The main tank keeps facing him on every walk step, so it can block,
    parry and dodge, and its healers start their walk only once it has arrived.
    (b) No Distracting Shot: the off-tank taunts each new Shambling as it forms,
    as before r36.
391. **Sartharion round 5** (2026-12-22, out of window 207, agreed with 389), bug
    fixes: hunters and rogues keep
    Misdirection and Tricks for the pull; with him not yet on the main tank, it
    taunts and nobody stands in his front; a drake that turned on the main tank
    is brought back to its place. r5 also holds the damage dealers at every pull
    until the main tank has 20,000 threat, which the user was told of.
392. **Twin Val'kyr: bring a twin back into the melee's reach** (2026-12-22,
    the user: "Yes do that"; builds in r5; out of the user's question whether
    the tanks turn the twins away from the raid). They do: melee in reach stand behind their twin 92% of
    the held time (77 traces, `tv_behind.py`). But she often parks 2 yd from her
    tank, 13-14 yd off the stack, not at the lead point 5 yd before it: neither
    twin is in melee reach 26% of the time from 10 s after a camp change, and
    their health falls 0.31% a second then, 0.48 otherwise (`tv_reach.py`,
    `tv_reach2.py`). So whenever she parks out of reach, her tank steps toward the
    raid until she follows, then steps back
    (`TwinValkyrTankHoldAction::WalkToSpot`).
393. **Sindragosa: an external for a warrior or druid holder from 3 Buffet
    stacks** (2026-12-22, r29's question, the user: "Yes do that"; builds in
    r30; from 5 before, as others still are), where no button of its own is
    ready. 25N Frost Breaths at 3+ stacks killed 4 of 21 warriors,
    7 of 48 druids and 1 of 69 paladins and death knights.

394-398 come out of the speed-kill study
([toc-speedrun-study](../toc-speedrun-study/toc-speedrun-study.PLAN.md),
evidence, gain, risk and back-out per proposal in its `facts/`). The user on
2026-12-22: "Regarding Icehowl, do the change in the strategy code itself, not
in the shared one. Build the changes and do two tests as recommended". Both
tests are 25H: 394-397 in window 210, 398 alone in window 211. No other
proposal of the study is agreed.

394. **Jaraxxus: finish burn** (`lord-jaraxxus.md` proposal 1; est. 13 s). At
    12% health or less damage dealers stay on him and start no add; the assist
    tanks go on picking adds up, the melee portal hold is off.
395. **Faction Champions: DoTs on the iced melee champions**
    (`faction-champions.md` proposal 1; est. 14-25 s). Affliction and
    Demonology warlocks, the Shadow Priest and the Balance druid keep DoTs on
    the melee champions a death knight's ice duty names, besides the kill
    target. The user knows the priest and the druid get chased more.
396. **Beasts: the last two snobolds wait for Gormok's death**
    (`northrend-beasts.md` proposal 1; est. 8-10 s), unless one rides a healer;
    they die in the 15 s walk-in.
397. **Beasts: lust and burst as soon as Icehowl is stunned** (same file,
    proposal 4; est. 2 s), without the wait for a tank to hold him. The user:
    in the Beasts strategy itself, so `BurstWindowStrategy.cpp`,
    `BurstCooldowns.cpp` and every other shared file stay as they are.
398. **Anub'arak: burrower pairs about 17 yd apart** instead of 28
    (`anubarak.md` proposal 1; est. 28 s, low to medium confidence), so one area
    spell reaches all four. Nothing else changes in his fight in that window;
    out again if more side tanks die (4 of 30 pulls lose one to a burrower
    before phase 3 now).
399. **Sindragosa: healing in the last phase** (2026-12-23, out of
    [facts/sindragosa-last-phase.md](facts/sindragosa-last-phase.md); the user:
    yes to all three). Builds in r31, which starts only on the user's order:
    (a) Heroic healers carrying Unchained Magic heal in the last phase as in the
    ground phase: from their places, 21.5 yd off everyone, to 2 Instability
    stacks (lane may tune 2-3), then let it drop. Amends 244's silence for
    healers; heroic damage dealers stay silent, nobody asked. Between two drops
    a carrier sheds Mystic Buffet behind the tomb, never with Instability. Out
    again if 25H's first tank death doesn't come later, or more carriers and
    their neighbours die to Backlash or at 4 or more Buffet stacks than the
    holders it saves.
    (b) Pain Suppression, Guardian Spirit and Hand of Sacrifice also go on a
    low holder (from 40% health, lane may tune 30-50), from a carrier too, one
    at a time. The breath rule stays (246, 393).
    (c) Bug fixes: a lone able healer takes the holder (`RaidHealerCount(1)` is
    0 and it gets no duty now); the holder's healers cast on nobody else while
    it is under 60%; find why about 17 of 53 holders died at 6 or more Buffet
    stacks, past the swap.
    Every difficulty where the mechanic is the same (30). A sixth healer stays
    the fallback (220). The AzerothCore report on Unchained Magic's 80 s: not
    now.
400. **Loop resumed** (2026-12-23, the user: "let's resume the loop"), two
    rounds, a report for each, then stop. What to build on the Ulduar bosses is
    in [ulduar-speedrun-study](../ulduar-speedrun-study/ulduar-speedrun-study.PLAN.md),
    "What the user decided"; numbers are that plan's.
    - **Round A**, window 212: Sindragosa r31 (399) at 25H and 25N; Flame
      Leviathan (1, 2), Razorscale (3), Auriaya (4), Hodir (10), XT-002 (13)
      and the Assembly of Iron (12) at 25 man, hard mode where there is one.
    - **Round B**, window 213, built while 212 runs: Thorim (5, 6; 60 pulls),
      Algalon (14), Mimiron (11), Freya (15), Vezax (7, 8), and the Lich King
      r38 (402, 403) at 25H and 25N.
    Before figures: window 198's Ulduar pulls, 209's for Sindragosa and the Lich
    King. The study's round two (19-23) waits for its own order. Not in it:
    Putricide and Malygos' speed kill, each waiting for a user answer.
401. **Two 25H overhead recordings, the Lich King's turned 90 degrees to the
    right** (2026-12-23, the user), one pull each on pool `icch31`. A recording may run
    beside a window's raids, never beside its rebuild; film it at 60 raids or
    fewer, since bots play worse from 90 (333).
    - The Lich King on `59a710cf1` (r37): started the same day with
      `--at 511,-2114.5,840.9,0 --height 95` (99% of living bots in the
      picture, 86% in the old view).
    - Sindragosa on window 212's build (r31), once 60 raids or fewer are left,
      at her old angle ("Keep old angle for her"): no `--at` or `--height`.
    - The Lich King again on window 213's build (r38), the same day's order
      ("also make a recording after the new build with changes"), the turned view
      above, once 60 raids or fewer are left.
402. **Lich King feedback on the turned recording** (2026-12-23, the user; pull
    `631_1_the-lich-king_1798017519`, r37, video time = trace time + 10 s).
    For r38, built now and tested in window 213 at 25H and 25N (the user: "Yes to
    both"). Measured over it and window 209's 30 pulls at 25H. A snapshot row
    equal to the unit's last full one is written as `[guid]` alone: carry the
    last full row forward.
    - **Traps** ("walking in direction of their next step"): when a trap makes
      the raid step on, nobody dodges it separately, everyone walks straight to
      his next place. A trap arms after 5 s. The dodge stays for a trap that
      causes no step. Now 1089 of 2373 ranged walks to the next place begin with
      a dodge, 734 of them more than 60° off the way, and get there about 0.8 s
      later. Melee without a stand walk towards his next place.
    - **Ice pillars block sight** (bug, why the Unholy death knight died at 1:37
      in the video): the shards at (533.6, -2096.5), (473.7, -2096.5),
      (473.7, -2152.8) and (533.6, -2152.8) are solid until he quakes. A bot
      behind one fails `Attack()`'s sight check, drops its target, leaves the
      combat engine and stands there until the raid moves on; no healer sees
      it either. Four of 31 pulls, 13 bots for 11-21 s from 1:07 on, all at the
      first shard, four dead. Navprobe `los` with the shards placed (display
      9227): 13 of 13 frozen bots blocked, 56 of 56 working ones clear, all
      five healers blocked from him to his death. Fix: no stand, dodge or
      reach spot behind a shard, seen from his target and the healers, and a
      bot without sight walks round it. All four shards, every difficulty.
      The ghoul holder died in phase one in 9 of 31 pulls, the other eight
      mostly to ghoul hits.
    - **Leftover Shamblings** ("dps should help kill leftover Shamblings (without
      aggroing them from tank) while still having enough ranged dps killing ice
      spheres"): 33 taken into the first winter in 22 of 26 pulls; of the 10 at
      98% or more, 7 outlived it or the raid. Ranged have no target 59% of the
      winter: they shoot from 30 yd and stand a median 47 yd from the Shambling,
      with about two spheres up. So four ranged (lane may tune) keep to the
      spheres, the others stand within reach of the Shambling and kill it, then
      spirits; until the first spirit melee hit it before the ghouls (they take
      ghouls 69% of the first 10 s). The 90% threat brake stays. Amends 323.
    - **Infest at 3:28** ("We need to fix this"): 77 phase one Infest deaths in
      261 casts, 26 of them in the 11 casts he reached 70% within 6 s of: the
      raid runs to its winter places with Infest up and out of the healers'
      reach. Also, in the recording: a trap on the last stop slid the camp 21 yd,
      healers walked 4-9 s, one began Hymn of Hope as Infest landed. Fix: no
      Hymn of Hope or Divine Hymn from 8 s before Infest until it is healed
      off, healers finish their cast before leaving a trap, a slide as short
      as the traps allow, Infest healed first.
    - **Stop at 70% for Infest** (the user: yes): damage on him stops at about 71%
      (lane may tune) while Infest is up or due within 5 s, 10 s at most, and
      never past the next Shambling's summon. Not the 72% hold 323 dropped,
      which waited for Shamblings to die.
    - r38 also takes window 209's two back-outs: steps from 85%, 5.5 s apart, and
      backing up only from 120° off.
403. **Lich King, two more points** (2026-12-23, the user), for r38 with 402,
    measured over the same pulls; the replay's figures are estimates.
    - **Ranged help on a weak Shambling in phase one** ("Maybe ranged DPS can
      switch to help kill low hp Shambling so that the off-tank isn't
      overwhelmed with multiple Shamblings in Phase 1?"). In 55 of 67 cases the
      old one was above 50% when the next came; two or more are up 92 s a pull,
      three 17 s (about 2:17-2:34). 174 of 251 phase one deaths are to
      Shamblings with two or more up, and three up kills about three times as
      fast as two. Ranged stand a median 20 yd from the weakest one, 91% within
      30 yd, so nobody walks.
      Build: ranged shoot the weakest Shambling at 50% or less, from 20 s before
      the third is due, or while three are up, until it is dead (all three
      numbers: lane may tune). Single target only, 90% threat brake kept, the
      plague stays the main killer, every difficulty. Not when it would push
      his 70% past the next summon.
      Replay: three up 17 → 2 s, 70% about 11 s later, pulls that pass the
      fourth summon (3:17, a fresh Shambling in the winter) 3 → 11 of 25 without
      that guard. From 10 s before: 6 s, +9 s, 9 of 25. Half the ranged: 7.7 s,
      +7.6 s, 8 of 25. Ruled out: all ranged on every one from 35% (70% 14 s
      later, 14 of 25), which is why 253/277/288 was dropped. Amends 323.
    - **Pets in a winter** ("they better help kill other targets like
      Shamblings, etc"). Hunter and warlock pets spend 62% of the first winter
      inside the storm, 34% of their time on him and 21% on spheres; 49 of 122
      were gone before it ended, 32 last seen in the storm. He loses a median
      0.27% in the whole winter, so nothing is lost by leaving him. Cause: a bot
      with no target never recalls its pet, which keeps its last order, and a
      bot on a sphere sends its pet there too.
      Build: in a winter no pet goes for him or a sphere; it attacks a held
      Raging Spirit or a leftover Shambling or ghoul outside the 45 yd storm,
      else returns to its owner. Same threat brake. Mirror Image, treants and
      similar summons are not cast while he is the only target (all 33 mirror
      images went for him and were gone in the storm).
404. **Window 212's questions** (2026-12-23, the user: "Yes to all 1-5"). The
    first needs no build; the rest wait for the user's order of another round.
    - Sindragosa: heroic healers keep healing from their two places under
      Unchained Magic (399a), though its back-out line was just crossed.
    - Sindragosa: last-phase Guardian Spirits go only to the holder. Class
      actions put 21 of 116 heroic externals on others.
    - Flame Leviathan: a driver that kites or dodges refreshes a stack about to
      run out with one barrel in passing, when he is in range and the hull
      already faces him. Then a 10-man check, where only two demolisher gunners
      lift crates.
    - Auriaya: fix the off-tank falling under the floor on his walk to a loose
      Sentry (`603_1078`, `603_1103`, `603_122`; `MoveTo(WorldObject*,
      distance)` takes a height under the room's raised middle).
    - Razorscale: melee, like ranged, ignore a chained boss's facing unless she
      is casting.
405. **Window 213's questions** (2026-12-23, the user). Builds wait for the user's
    order of another round. Figures are window 213's (`d7cf9fb65`).
    - **Thorim: no Nitro Boosts on the gauntlet tanks.** Instead ("gauntlet tank
      can drag with backpedal the add that uses reflect shield closer to the
      doors he guards"): the tank walks the Runic Colossus back to his doors (GO
      194557, (2227.7, -413.3)), facing him. Over 64 pulls he spawns at y -396,
      comes forward to the squad and dies at y -384 to -386 (p50), 28 yd from
      the doors, the tank 26 yd from them, in a 20 s fight. So the walk on is
      about 23 yd shorter, 3-4 s. Melee follow behind him, healers keep 15 yd
      off the tank (Smash cone).
    - **Thorim: the same for the Ancient Rune Giant** ("Agree with the idea of
      backpedaling to the door"): still pulled down to the hold spot first, then
      from the last add's death walked back up to his doors ((2135.08,
      -417.905)). p50 over 64 pulls, seconds from the Colossus's death: pulled
      16.5 at 22 yd from the doors, the tank at the hold spot 21.0, the last of
      three adds dead 26.8 with him at 99%, dead 47.4 at 54 yd from the doors;
      the tank's 27 s run starts there.
      The user asked why he is held so far down: at the last add's death ranged
      stand 83 yd from the doors, melee 68, so the hold spot is just in range.
      The pull down costs no damage (nobody is on him before the adds are dead).
      Held at the doors throughout, the squad would walk 7-8 s without a target
      and the tank's run shorten by as much: no gain. Down and back up saves an
      estimated 5-7 s.
    - **Lich King: no cheats** ("remove them, we need to properly handle this
      mechanic like a real raid does"). Remove `lk.floorsnap`, both floors, and
      `IccRaidCheat` with it (no other caller). It fired 901 times in 29 of 60
      pulls and hid two faults of ours:
      1. **Second winter:** the platform is `DESTROYED`, without collision, for
         1.5 s from the cast's landing. `RingStandable` reads every state but
         `DAMAGED` as a whole ring, so 218 bots in 11 pulls were ordered to
         their ring places in that gap (`icc lich king stand`, all 218), and the
         path leads down through the missing floor: 174 sank, about 54 died.
         No bot sank before such an order (163 bots, a median 0.3 s, 3 of them
         over 0.6 s). Fix: the ring counts as down until `REBUILDING`, and no
         bot gets a new walk of any kind while the platform is `DESTROYED`; a
         walk under way goes on, a bot on its spur stands. Then all step out.
      2. **Phase two:** 98% of 2,322 dips under the floor are `reach melee` or
         `reach spell` towards a Val'kyr past the broken edge (r 57 p50, floor
         to 46-50), whose stop takes a height far below. Fix: with the ring
         down every walk ends on the floor; ranged shoot such a Val'kyr from
         the floor within range, melee leave it for a target they can reach.
      Back-out: none, the cheat stays out. A window counts deaths under the
      floor and dips (`scratchpad` readers are gone: build them into
      `--guide`).
      `lk.heroicbuff`, `lk.empoweredblood` and `lk.valkyrstun` sit behind
      upstream's `EnableICCBuffs`, off on this server, and are not used.
    - **Freya:** nobody is named to hold the Conservator when the add tank is
      dead; stays as is.
406. **Assembly of Iron from the recording** (2026-12-23, the user's four points
    on the filmed pulls). Figures: window 212's 50 kills (1. with the two filmed
    pulls). All four build in the next round.
    - **1. Steelbreaker's tank at the pull** ("just goes back and forth"). The
      bear has him for good at 7.8 s (median of 36 pulls), after 9 s in 14, the
      worst at 25; the DK at 0.5 s in all 16. The bear taunts him at 0.7 s,
      `iron assembly tank assignment` walks to the tank spot at once, `reach
      melee` walks back, so nothing he does builds threat and the boss returns
      to Brundir's or Molgeim's tank after each 3 s taunt. Fix: a tank walks to
      his spot only while he is his boss's victim; until then he stays in reach
      and hits. The other two tanks keep area threat off a boss that is not
      theirs until his own tank has him. Check: held for good within 4 s, no
      `reach melee` against the assignment walk.
    - **2. Ranged and healers running** ("allow them to attack or heal once they
      are not on the green rune"; "Molgeim's tank can drag him … in reach of
      ranged bots"). In 32 of 50 pulls `reach spell` and `iron assembly raid
      position` pull against each other, 16 s a pull on average and up to 75:
      27 yd walked per 5 s, ranged 38 yd from Molgeim, 11 casts per 5 s against
      52. A Rune of Death moves the stack 25 yd one way while the tank takes
      Molgeim to a rune the other way. Fix, both halves:
      a) the stack is no place to return to: a bot clear of every Rune of Death
         and Overload, and in range of its target (a healer: of the tanks it
         heals), stands and casts. It walks only out of a rune, into range, or
         to a Rune of Power the raid takes.
      b) Molgeim's tank picks a spot in the ranged's reach and clear of Runes of
         Death; a Rune of Power the raid refuses does not draw him away.
    - **3. No spells on the other two bosses** ("it doesn't make sense - once
      one boss is dead the other ones still alive get fully healed"). 138 of
      about 1,150 ranged actions a pull before Molgeim's death (12%) are "… on
      attacker" DoTs. Fix: block `Family::DebuffOnAttacker` for non-tanks until
      Steelbreaker is alone, as the Lich King's `icc lich king add dot hold`.
      Splash that comes with the rotation stays.
    - **4. Steelbreaker on Molgeim's last Rune of Power.** Molgeim's death does
      not remove it: one lay there in 50 of 50, a median 22 s left, 28 yd from
      Steelbreaker, a Rune of Death within 18.5 yd in 28 (first counted as 5: a
      snapshot omits an unchanged hazard list, which was read as empty).
      Replayed, the built rule takes the rune in 27 of 50, and refuses it for a
      Rune of Death in 14 and for under 15 s left in 9. Now everybody walks to
      the ring: 82 ranged casts in the first 10 s against 139 after, with every
      cooldown and Bloodlust just released. Fix: from Molgeim at about 10%
      ("Yes") his tank backpedals him towards the rune, ranged and melee stand
      on it, `rune of power hold` extended to this phase. When it ends he stays
      where he is and ranged take the ring around that place. Healers take
      their ring places at Molgeim's death ("Yes"), one at a time: the rune
      gives them nothing, and they keep Static Disruption off it.
      **Facing** ("he needs to be faced away so melee can attack him from
      behind"): backpedalling alone leaves him facing the rune. He stops short
      of it, then his tank crosses through him to the far side and stays in his
      melee range, so he turns on the spot with his back to the rune. Dragging
      him over the rune and out the other side ends the same, but he travels
      22 yd further.
      **Hunters** ("on the opposite side of the rune compared to Steelbreaker
      … or even get off it"): shots need 14 yd from his centre (5 yd plus
      both reaches; 14.3 seen in window 212). With his centre 11 yd from the
      rune's (lane may tune, 10-13.5) everybody fits on the 5 yd rune: melee on
      his side, 8 yd from him (reach 10.3), hunters on the far edge at 15,
      other ranged between. 5.5 yd, as for Molgeim, would leave them 10. A
      hunter who can't get 14.5 yd on the rune steps off it straight back.
      Same far-edge place at Molgeim's own runes: he is smaller (8.5 yd needed,
      10 there at 5.5), today hunters skip those runes. Only while it costs no
      `too close` walks.
      The doc's "never in the spread phase" is overruled, and its reason goes
      away while somebody stands further off: Static Disruption picks at random
      among players beyond 10 yd plus both reaches (19 yd from his centre), and
      1 of 315 casts hit anybody nearer. With nobody beyond, it picks anybody.
      The first one comes 0-36 s after Molgeim's death, 14 s median.
      Follows from a held place other than the designed one: ring floor checks,
      the Meltdown point and the swap partner's spot go by where he is held.
      Refused as today: a Rune of Death too close, too little time left.
      Navprobe the held places before the merge.
407. **Sindragosa's last phase from the recording** (2026-12-23, the user's four
    points on `sindragosa-25h-20261223-1230-overhead`, trace
    `631_212_sindragosa_1798021902`). (a) is a bug fix; (b)-(d) the user:
    "Yes, let's try them", then "Ok let's build it".
    Figures: window 212 (`9c5770c57`), 30 pulls at 25H, last phase to the
    sixth death. Fight facts:
    [facts/sindragosa-last-phase.md](facts/sindragosa-last-phase.md).
    - **(a) No step aside for a beaconed player walking past** (4:51-4:53).
      `WalksInOnTime` adds 2.5 s (`BEACON_LATE_MS`), so one arriving 1.9 s early
      counts as late and its walk becomes a hazard: 28 of 54 dodge walks a pull
      were from somebody who froze 10.5 yd or more away, 21 bot seconds. Build:
      the hazard is where it will be as the beacon runs out (its spot, or as far
      along its walk as it gets), never where it is now. Nitro Boosts count.
    - **(b) Ranged's last-phase place is beside the tomb** (5:05, "the default
      ranged dps position during last phase doesn't really needed"). They walk
      back to S, 18 yd, 29 times a pull. Place: about 31.5 yd from her along the
      tomb's line, 4 yd beside it, 12 yd or more off the tomb spot (no splash
      walk) and outside the Cold's 25 yd, so also their Cold run and the
      warlocks' circle, cast anew as the phase starts. Raid healers likewise. S
      stays for the ground phase. Navprobe before the merge.
    - **(c) Hide for the tick, not until the stacks are gone.** Mystic Buffet
      ticks every 6.0 s (within 0.1, six pulls) and skips whoever is out of her
      sight at that instant; the stacks run out 8 s after the last hit, wherever
      the player stands then. DBM shows real players the timer. Today bots hide
      at 3 stacks until clean: 7.7 s a hide for ranged, 8.0 melee, 11.7 healers,
      yet only 32% of ranged and 30% of melee are hidden at a tick a tomb
      covers. Build: behind the tomb 0.5 s before the tick (lane may tune
      0.3-1), out right after it. Ranged and raid healers at every tick a
      standing tomb covers (68% of them), no cast started that the step would
      cut. Replayed on the same pulls: 0.5 stacks on average against 1.5 now,
      about 15% less damage on the raid.
      **Melee and piled up stacks** (the user: "what if bots accumulate stacks
      … melee can't do peekaboo like ranged"). One missed tick clears them all,
      so melee need no tick after tick: at 2 stacks they go for the next covered
      tick, at 1 already if the tick after it has no tomb, auto attack off for
      it. Replayed: 1.1 on average against 1.65 now, at 3 or more 6% of the time
      against 28%, never above 4, about 4.6 trips a pull. Going only at 3 saves
      1.3 trips and keeps today's stacks (1.55): the fallback if she dies too
      slowly. Their last-phase place moves towards the tomb, 8 deg / 20.5 yd from
      her: (4439.49, 2487.42) at L, floor probed, still in reach (21.6) and out
      of her parrying front, 12.2 yd off the tomb spot, 12.0 to the hide against
      13.7 from M, so about 4 s a trip against about 10 now, walk back included.
      Everybody: one whose step came late or who was hit anyway stays behind the
      tomb for the next tick; at 3 or more the next covered tick comes before
      damage. Before the first tomb (17 s in) all get 2-3 stacks, unavoidable.
      The holder can't hide and keeps the swap.
      **Free tank** (the user asked whether it hides): it does, from 1 stack, so
      a clean one stands in sight and takes the next hit, 72 of 81 with a tomb
      up, and only 62 of 132 swaps go to a tank with none (38 at 1, 32 at 2 or
      more). Build: behind the tomb at every covered tick like ranged, clean or
      not. The one just relieved is hit once more if a tick comes within about
      3 s, its walk from T (47 of its 57 hits): unavoidable.
    - **(d) Healers carrying Unchained Magic heal from the tomb's far shadow**
      (amends 399a). They stand silent for 45% of all healer time and cast for
      4%, healing 1.5k a second against 13k for a free healer, while the raid
      takes 43-52k and gets 38-47k. Of the silent time 43% has no place (two
      places, three healer carriers), 23% waits for Instability, 15% walks
      between tomb and place, 7% has only another carrier within 20 yd. Place:
      about 51 yd from her, 5 yd beside the tomb's line on the side away from
      ranged: (4466.9, 2465.9) with her at L, on the floor, hidden in all four
      block rotations probed, so no Mystic Buffet while a tomb stands. 21.5 yd
      off ranged's place, 48 yd off the holder, so it heals the raid only. The
      floor ends by 54 yd; place 5 moves away from it. All healer carriers but
      one share it: Backlash is about 1.7k a stack and player hit against 13k or
      more a heal, so a carrier beside them isn't worth silence. To 4
      Instability (lane may tune 3-5), then let it drop. One stays on place 1
      for the holder, and another carrier near no longer silences it either.
    - **(e) Out again** if Backlash or carriers' deaths rise by more than the
      deaths to Frost Aura and Chilled to the Bone fall.
    - **After the 4th bomb** (question 3): they do help. 71% of damage dealers
      hit two or more tombs, 73% of their time until the last one breaks is on
      tombs, 20% frozen; all six are gone a median 2.9 s after the bomb (25N
      3.9), at worst 4.9 (8.6). In the film 3.1 s and 4.7 s. No change.
408. **A heroic recording with every test** (2026-12-24, the user: "the heaviest
    development is around LK/Putricide/Sindragosa right now so I want you to make
    heroic recordings of them each time a new test runs for them"). Each window
    that pulls one of the three ends with its 25H overhead recording on the same
    build, no order needed. Angles: the Lich King `--at 503,-2122.5,840.9,0
    --height 95` (411), Putricide and Sindragosa their defaults. The first two were
    ordered on `f43c5bc90`, window 214's build.
409. **Window 214's questions** (2026-12-24, the user: yes to 1-5 and 7, with two
    changes of its own). One build, one test window on the bosses below, then stop.
    - **(a) Cooldowns on adds** ("make no changes to the shared code, only in
      boss strategies themselves"): Bladestorm, Starfall, Cold Blood, Kill
      Command, Feral Spirit and Empower Rune Weapon are used again on Thorim's
      Runic Colossus and Ancient Rune Giant and on Auriaya's Sanctum Sentries.
      Only these six: the ones always saved for the boss stay saved. No rule of a
      boss can lift the shared holds (`ulduar burst window` on Thorim, `raid tank
      hold` on the Sentries, which rank as bosses), since vetoes multiply. So each
      boss gets a row of its own that casts them, as Icehowl's daze does
      (`IcehowlDazeBurstAction`): `DoSpecificAction` runs an action past every
      multiplier, so the row must keep the boss's own blocks itself.
    - **(b) Thorim's giants** are still dragged. The Ancient Rune Giant stops up
      to 5 yd short of today's door spot (2142.0, -425.5, 438.247), down the ramp
      (lane may tune), so melee keep reaching him. One more test: no gain with the
      cooldowns back, and the drag goes.
    - **(c) Algalon's later hide** goes: `684b578a7` out, everyone leaves 3 s
      early again.
    - **(d) Sindragosa's carriers** (amends 407d's "all healer carriers but one
      share it"): one healer carrier a place where there are places enough; one
      with another carrier inside its 20 yd stops at 1-2 Instability (lane may
      tune), the lone one keeps 4. Damage dealer place 5 moves out of the far
      shadow place's 20 yd. With it our own bug: last-phase places lie closer to
      the tomb than the dodge distance plus the parking tolerance.
    - **(e) Assembly of Iron:** the last rune is taken with 10 s left or more, not
      15 (lane may tune). Back to 15 if a taken rune at 10-15 s leaves
      Steelbreaker alone longer than a refused one (about 92 s).
    - **(f) Auriaya's floor** ("Can we make bots do not fall in the first place?"):
      yes. Of 39,000 reach walks in window 214's 58 pulls two aimed under the
      floor, both in one tick of `603_312`: their Sentry ran up the slope in the
      room's middle and its server height was over 2 yd under the floor there, so
      the floor lookup at its spot found the terrain 440 yd below, and a walk that
      long teleports a bot still out of combat. Her strategy holds reach walks
      while the lookup at the target's own spot lands under the room (z 410); a
      Sentry is past it a tick later. The off-tank's taunt walk, two of 778 rows
      aimed there, refuses such an end too. The rescue also stops asking for her
      in 3D range, for whatever still falls (pets fell in 2 pulls).
    - **(g) The Lich King's Val'kyr drops:** a bot dropped past the edge dies as a
      real player's fall kills it. A bot has no game client to make the fall, so
      the strategy does it. Nobody walks to or resurrects the body.
    - The user's Lich King feedback is still to come, for its own build unless it
      arrives before the merge.
410. **Lich King feedback: three winter groups, and the lost Shambling**
    (2026-12-24, the user on `the-lich-king-25h-20261224-1145-overhead`, pull 1,
    trace `631_1_the-lich-king_1798105630`). For r41. Figures: window 214's 30
    pulls a size (`f43c5bc90`), 30 first winters at 25N, 26 at 25H.
    - **The shadow damage is a strip, not a 104° cone.** `spell_custom_attr` 4
      (CONE_LINE) on all four Pain and Suffering ids makes the core test
      `HasInLine` with his combat reach (5.5) plus the target's (1.5): 7 yd each
      side of the line from him through his target, `spell_cone` unread. Over
      2,093 casts a median 5 victims within 7° (90% within 13°), while 9-11 more
      stood inside 52° unhit. Soul Shriek and Shockwave carry no such flag and
      stay 104° (60° and 90° on 10N). So the 60° between today's two clusters
      (386) buys nothing.
    - **Three tight groups** ("let's try 3 tight groups just far enough from each
      other that LK has to target them separately, both tanks need to position in
      such a way as to be able to quickly catch raging spirits from each group"),
      both winters, every size. From C: groups on r 54 at 215, 240.5 and 266 in
      the first winter, at -25.5, 0 and 25.5 in the second, each within 3 yd of
      its centre; the spirit tanks in the two gaps on r 62 at 227.75 and 253.25,
      then -12.75 and 12.75, spirits inward and facing out. Groups lie 24 yd
      apart, a tank's pile 12 yd from both neighbours, the strip reaching 7: one
      cast takes one pile. Every spot on the floor with the platform placed
      (display 9276). While the ring is down the same bearings on r 46.
      The free tank takes the 227.75 gap, beside the walk's last inner place
      (230, 50) where its Shamblings end up; the holder the other. Healers and
      ranged split evenly, a sphere guard or more a group; melee stand in the
      middle group while no spirit or leftover is held, else at one. Replaces the
      winter clusters, seats and spirit spots of 386 and 402. Lane may tune the
      radii and bearings within 5 yd, the split and the guards.
      Kept: a sphere dies before it arrives, now more than ever; its target has
      no spot 11 yd off everyone between the groups.
    - **Why the Shambling got loose:** a spirit tank's target is its Raging
      Spirit first, then a Shambling already held and settled, then the weakest
      add, a ghoul. In the pull one rose at 3:21, inside the winter: the free tank
      taunted it, hit ghouls, then the first spirit, 12 yd off at its fixed spot;
      each taunt ran out and the Shambling went back to the ranged. First winter
      deaths to Shamblings: 120 of 235 at 25N (20 of 30 pulls), 22 of 167 at 25H
      (3 pulls). Every one of those Shamblings had been on the free tank; in 106
      of the 142 it was alive and hitting a spirit, in 29 dead.
      Build: while the free tank has a living Shambling, held, loose or rising,
      it hits and taunts that before ghouls and spirits, walks to it until it
      holds it, then leads it to its gap. A spirit goes to the tank with less to
      hold, a Shambling counting as two, on a tie to the nearer one. Nobody else
      hits a Shambling its tank doesn't hold yet.
    - Judge: Shambling deaths in the first winter at most 20 in 30 pulls at 25N
      and 5 at 25H; spirit deaths (100 and 87) halved; Ice Burst deaths (7 and
      33) not up; a median of 7 or fewer hit by a strip (5). Over 7, or 25H deaths
      to the strip above 14: groups further apart or a fourth one, asked first.
411. **The Lich King's camera 8 yd right and 8 yd down** (2026-12-24, the user:
    "I want camera moved a bit to the right and bottom to better see bots during
    the end of Phase 1, move a little bit"): `--at 503,-2122.5,840.9,0 --height
    95`, from the next recording on. On 15 of window 215's pulls every living bot is
    in the picture in the last 45 s before 70% (99.1% before), 99.7% later on.
412. **Misdirection and Tricks in the winters** (2026-12-24, the user: "Can hunters
    misdirect Shambling and raging spirit during winter?", then "Yes, regarding
    hunters"). Built on r41's branch after its lane, both winters, every size.
    Today's rule waits until the spirit's tank holds it: ~8 s after it appears, on
    ~7 of 10 spirits; a Shambling gets one only while rising in phase one.
    - A hunter casts it on the tank a spirit is given to while the spirit is still
      rooted (3 s), and shoots the spirit as it breaks free.
    - The same for a Shambling that rises in a winter or isn't on its tank there:
      onto the free tank, before any spirit.
    - Two hunters take turns (30 s cooldown, a spirit every 20 s). Rogues use
      Tricks within its 20 yd.
413. **Predictive tank healing, and who takes what when a tank dies** (2026-12-24,
    the user on the 14:29 recording: "the whole raid was wiped by a single
    Shambling, why prot paladin decided to run?", then "I mostly agree with
    analysis but [...] we need to optimize the healing and survivability of tank
    holding LK. [...] I think the cause is from a healer angle" and "tanks receive
    massive damage from LK and Shamblings when they enraged/frenzied in phase 1.
    Can we try making healers predict such spikes and cast in anticipation?").
    Builds in r42, phase one, every size.

    Measured on window 215's 60 pulls (`0a1cfda74`):
    - The main tank died in phase one in 7 of 30 25H pulls; 3 of those reached the
      winter, the other 23 all did. Each time two hits about 1.9 s apart. 25H hits
      are a median 41-47k, p90 56-63k; 559 of 951 left him under half.
    - A cast heal for him was already under way at 37% of his hits, for the
      off-tank at 13-17% of a Shambling's (25% of a frenzied one's, median 48k,
      p90 60k, up to 100k). In the six deaths with every healer alive or nearly so,
      none was casting on him when the first hit landed; the next heals came 0.3-1.3
      s later, too late for the second, and 1,075 of 2,510 casts in the 1.5 s after
      a hit that left him under half went to someone else (`pri0`, his own healer,
      shielded two ranged with him at 42%, `631_112`).
    - Walking matters less: 0.9% of hits with at most one healer moving were
      followed by his death, 1.9% with three or more (7 and 4 deaths).
    - `PlayerbotAI::UpdateAI` interrupts a single-target heal whose target is at
      full health, so a heal cast ahead of a hit is thrown away.
    - 14.3 tank saves a pull go on him, 3.3 of them in the first 10 s, often two or
      three at once.
    - 45 of the 82 phase one Shockwave deaths came within 6 s of a tank's death. In
      the recording (`631_250_the-lich-king_1798115465`) the off-tank became holder
      0.2 s after his death, taunted him and ran 35 yd to the holder's place; the
      dead tank came back by Soulstone 0.3 s later, became the free tank and taunted
      the Shambling 0.1 s into its Shockwave cast from the raid's side: 17 died.

    Build:
    - (a) **Heals ahead of the hit.** For each tank, predict the next hits: his and
      each held Shambling's swing timer, sized by what that unit hits for in its
      state now (Enrage, Frenzy, Plague Siphon stacks), counted as landing. A tank
      healer starts its cast heal to land just after the next hit, at full health
      too, whenever the hits before a later heal could land would take the tank
      under a floor (lane may tune floor and lead). If the hit missed and the tank
      stays full, it lets the cast go just before it lands, as players do, to save
      mana. The paladin casts on the off-tank while its Beacon holds the main tank,
      so one heal serves both.
    - (b) **A spike is answered at once.** A tank a next hit could kill gets the
      instants and fastest heals of every healer in reach before any other heal or
      shield, 47's blanket included, each healer counted once so that they don't all
      spend on one hit.
    - (c) **Saves one at a time, ahead of the spike:** the tank's own button or one
      external for a Frenzied Shambling on the off-tank, high Siphon stacks, or a
      predicted death, never two at once, none spent at the pull unless he is
      about to die.
    - (d) **The healers keep casting while the main tank walks:** in a trap's reach
      they step just out of it, wait and heal, and follow once he has arrived (390
      sent them on for the whole step).
    - (e) **The off-tank stays put when the main tank dies** with a Shambling on it: it
      taunts him where it stands, its Shamblings still faced away, and he comes to it.
    - (f) **A main tank that comes back takes him again** once healed (lane may tune);
      the Shamblings never change hands for it.
    - (g) **No tank taunts a Shambling during its Shockwave cast**, or from where the
      turn would point it at a camp; it walks round first, unless the Shambling is
      on a non-tank.

    (a) needs the one shared change: `UpdateAI` spares a heal its strategy marked as
    cast ahead; nobody else marks any, so every other fight is as before.
    Judge, 25H: main tank deaths in phase one in 3 pulls or fewer (7), off-tank deaths
    in 3 (7), a cast heal under way at 75% of his hits (37%), 29 of 30 at the winter
    (26), no Shockwave killing 5 or more within 6 s of a tank's death (4 casts, 45
    deaths). Back out (a) if paladin mana at the end of phase one falls under 25%
    (49% now) or non-tank deaths in phase one rise.
414. **Window 216's and 217's questions** (2026-12-24, the user: 1 "Generally agree but is
    there a reason to spend defensive on a first swing specifically?", yes to 3, 4, 7, 12
    and 13, then "Yes to questions" on the rest). One round per boss, then one window.
    - (a) **The Lich King, phase two:** 413's rule runs there too, heals ahead of his hits
      and a save only when the next hits could kill; none kept for a first swing.
    - (b) **The off-tank takes a leftover Shambling first in phase two**, before any Raging
      Spirit, and holds it as in the winter. 11 outlived the first winter in windows 216
      and 217, 8 of them risen in its last 14 s before; two pulls of 58 in window 217,
      24 deaths.
    - (c) **Ice Spheres at 25H:** ranged shoot one from 28 yd off its target, not 18 (47 of
      232 burst); lane may tune.
    - (d) **Malygos speed kill, sparks:** banished much farther from him (now frozen a
      median 13 yd off, 14 of 64 kept), and the missed grips fixed.
    - (e) **After 5 minutes without enough sparks it burns with the pools it has**, two
      included, instead of going back to the normal Phase 1.
    - (f) **Treants, Army of the Dead and Shadowfiend wait in Phase 1**, both strategies,
      and go on the Nexus Lords; with Feral Spirit and Fire Elemental they stay out of the
      burn too. They stand on his centre, where his breath hits anything within ~2 yd from
      any side and explodes: 10 of 60 pulls had one, ~20 players each.
    - (g) 10 players stay on the normal Phase 1 (no 10-player roster has a warlock).
    - (h) **Sindragosa, last phase:** Unchained Magic carriers, the waiting tank and melee
      wait outside the next tomb's freeze area from the start, every walk in it held to the
      stand walk's rule (r33's question 1).
    - (i) Heroic: damage dealer carriers with no Instability yet stay with the ranged
      (question 2).
    - (j) Heroic: carriers stop casting from 37% until the last phase starts (question 3;
      lane may tune).
    - (k) The far shadow's carrier stops only for bots within 20.1 yd, not 20.5 (question
      4); back out if Backlash hits from its spot rise.
    - (l) **Putricide:** the player the Gas Cloud chases stays 15 yd from the group on the
      Volatile Ooze and never turns back toward the cloud. In the 2026-12-24 12:05 recording
      an eruption threw one into it, and one ran back to it; 22 died at once.
    - (m) **Thorim's Rune Giant drag stays:** kill time plus the run to the jump is 52.2 s
      with it (window 215) and 51.8 s without (213).
415. **Predictive tank healing on other bosses** (2026-12-24, the user: "The predictive
    healing worked for Lich King so I think we can use it for Thorim as well, should be a
    great fit there at high stacks. Maybe other bosses where we can do this? Anubarak last
    Phase comes to mind as well", then yes to moving it into shared code, "we still need to
    protect main tank because borrowers hit too fast", and for Yogg-Saron "maybe only for
    those Immortal Guardian hits that are on full HP"). This lifts 409's "no changes to the
    shared code" for this alone. A boss's own strategy turns it on, per phase; nothing else
    changes. Order: Thorim, then Algalon, Yogg-Saron and Anub'arak, and Sindragosa in her
    round.

    Tanks from 60% or more to dead within 4 s, 70% of the raid alive, newest 60 pulls:
    - Thorim 33 pulls, 58 deaths, 53 to his melee (median 4 hits in 2.8 s, at 6:19), a cast
      heal under way at the first hit in 6; 18 of the 33 killed, 25 of the other 27.
    - Yogg-Saron 29 pulls, 39 deaths, all but one to Immortal Guardians; 18 of 29 killed, 28
      of 31. Their hits follow their health: a median 17.8k at 90% and up, 15.3k at 75-90%,
      11.4k at 50-75%, 6.5k at 25-50%, 1.2k under 10%. Of all 65 such deaths, wipes'
      included, one at 90% or more was hitting in 54 and one at 50% or more in every one.
      So it counts only Guardians at 50% or more (lane may tune).
    - Algalon 26 pulls, 47 deaths, 36 to his melee; 19 of 26 killed, 30 of 34.
    - Anub'arak 25H, last phase: a main tank died in 16 of 58 pulls (17 of 26 deaths more
      than 6 s before the end), a side tank in 18 (34 of 53). Side tanks burst, at 9 stacks
      of Expose Weakness; the main tank is mostly ground down from under 60%. **Both are
      protected**, and no heal ahead goes to the raid, whose health feeds him.
    - Sindragosa 25H 12 of 30 pulls, 16 deaths, 9 to Frost Breath, 6 to melee: the breath
      is a cast, so the heal lands just after it.
416. **One Val'kyr at a time** (2026-12-24, the user: "Yes"; measured for their yes to "find
    out where the raid's damage goes in heroic phase two"). For r43, every size. Windows 216
    and 217, 59 pulls at 25H, 60 at 25N:
    - 63% of what the raid takes off anything in phase two at 25H comes off Val'kyrs, 29% off
      him (39% and 57% at 25N). Dealers aim at them 61% of their time.
    - One has 4.31M health and lets go at 50%, so a wave needs 6.5M in the 22.6 s a carry
      lasts, 286k a second. The raid does 190k with 17 dealers alive and puts 2.7M a wave
      on them, split over three: 33 of 142 let go in time in the first wave, 34 of 59 first
      waves free nobody, and 8.0 players a pull go over the edge (121 of 472 healers).
    - At 25N one has 1.00M and dies in 19.5 s: 145 of 163 in the first wave.
    - Build: every damage dealer on one Val'kyr until she lets go, then the next, one
      carrying a healer first; replaces melee on one and ranged on another. Damage cooldowns
      in phase two are saved for the waves (lane may tune when in a wave they go).
    - Judge at 25H: one freed in 90% of first waves (25 of 59), two in half of them (7),
      5 players a pull or fewer over the edge (8.0). Back out at 25N if fewer than 145 of 163
      are freed in the first wave.

417. **Blood-Queen: a shorter way to the bite and the Pact** (2026-12-24, the user: "The bot
    that will be kissed should walk towards the kisser so this happens faster" and "Wouldn't
    it be better if they calculate the place where they can all meet in shortest time?",
    then "Yes"). For r22, every size, measured on her 61 newest pulls:
    - (a) **The bite's target walks to the biter** just before the biter's frenzy is due (60 s
      after its last bite at 25, 75 s at 10), so the biter deals damage until then and bites
      almost at once. Today it waits, and the biter walks 22 yd, 3.1 s from the frenzy to the
      bite. How early it leaves: lane may tune. A real player picked as target is walked to,
      as today.
    - (b) **Pact members meet where the longest of their walks is shortest**, among places that
      hit no more raid members than today's fixed one, 6 yd south of the room's centre, and
      clear of Swarming Shadows. Replay of 270 heroic Pacts: 3.1 s and 23 hits on others
      today; the shortest walk alone 1.8 s and 19; with the limit on hits 1.9 s and 17.
418. **Rotface: half the walking** (2026-12-24, the user: "Can you investigate unnecessary
    dodges/walking? My gut feeling tells me there is a lot we can optimize", then "Yes" to
    all five). For r15, every size; reopens him (191). At 25H ranged walk 29% of the fight
    and healers 27%, only 5-8% of it a dodge; aim about 15% (estimate).
    - (a) After a dodge a bot stays at its new place while that is dry, in range and far
      enough from others, instead of walking 11 yd back, 145 times a pull. The 8 yd spacing
      is for Vile Gas, which exists only on heroic.
    - (b) No more changes between a normal and a spare place (about 105 a pull).
    - (c) Out of a flood toward the quarter that just dried: a third of the walks now end in
      the one that floods next.
    - (d) At the pull, the first free place in range, not a fixed one 42 yd away.
    - (e) The 25N fault: 6-8 ranged change places about 5 times a second for long stretches.
    - His tank stays where he is: of melee white hits he parries 0.4% and dodges 0.2%.
419. **Yogg-Saron with no Keeper** (2026-12-24, the user: "work on our current Yogg-Saron
    strategy with the goal of beating him without any keepers", then "Yes to 3 questions but
    also include other suggestions from 0 light research"). Proposals 1 to 4 of
    [yogg-zero-light](../yogg-zero-light/yogg-zero-light.PLAN.md) go into r2, for every
    Keeper count; 5, Army of the Dead kept for the end, only if 3 isn't enough, as it says
    there. The user's own remark, "bots don't move sideways in illusion room", is proposal 2.
    Window 218 pulls him with Freya, the one after it with no Keeper, in a DC row of its own.
420. **Sindragosa: melee cleave the last-phase tomb** (2026-12-24, the user: "What if we move
    Ice block in last phase perpendicular to melee so that they can also cleave it?", then on
    the plan below: "Why step back and not to the side to still hit boss?"; they do step to
    the side and never leave her reach). For r35, every size:
    - (a) The one tomb spot stays about where it is, moved some 1.5 yd toward melee so that
      one place reaches both her and the tomb from behind her front half. Not onto the melee
      side: everyone hides behind it, and healers there would stand 45 yd from the tank.
    - (b) Once the tomb has landed, melee slide about 4 yd along her flank to that place, and
      slide back before the next one lands (it freezes everyone within 10 yd). They hit her
      from every point of the way.
    - (c) A melee dealer that stops hitting her for Chilled to the Bone hits the tomb from there.
    - (d) As melee's cleave takes the tomb down, ranged go back to her (how many: lane may tune).
    - 388's 40% floor stays, and so do the tank places.
    - Measured on 31 heroic pulls, the last phase's first 98 s, thousands of damage a second on
      her / on tombs: ranged 56.9 / 12.1, melee 71.7 / 10.3, pets 14.1 / 2.8, raid 148 / 25.
      Melee stand 12.2 yd off the tomb, reach 8.8, and spend 19% of the phase not hitting her.
421. **Predictive healing for six more bosses** (2026-12-24, the user: "it still worth to build
    so that even lower gear raids can beat these bosses"), [g-predict.PLAN.md](g-predict.PLAN.md)
    part 3: Sartharion's Flame Breath, Malygos' Arcane Breath, XT-002's Gravity Bomb, the
    Assembly's Fusion Punch, Festergut's Pungent Blight, and Putricide's melee in phase three.
    In our gear the first five killed no tank in the newest 50-60 pulls, so they are judged in
    lower gear: window 218 also pulls XT-002 and the Assembly with the `os` raids (213) and
    Festergut and Putricide 25N with the `uld` (226) and `toc` (245) ones. Probe one pull of
    each first: Individual Progression holds these raids at tier 13 to 15. Sartharion and
    Malygos already run at 213, the lowest gear any raid of ours wears.
422. **Putricide's seven changes from the video study** (2026-12-25, the user to the study's
    session: "Pass all seven to the raid polish loop"; behind them "I still want to cut the
    unnecessary walks, I think currently bots move too much"). What, why, code places,
    back-outs, and the doc and reader rows to correct with the build:
    [the study](../putricide-video-study/putricide-video-study.PLAN.md) § Results; its figures
    for 2 to 6 come from a replay, not from pulls.
    - **All seven in one round, r39** (the user: "Have all Putricide changes in one round", not
      the study's three): 1 (never cross 80 or 35% from an experiment's cast until its add is
      dead, hold from 2% before), 2 and 3 (the raid's place in the heroic transitions, the ooze's
      stack called up to 12), 4 to 6 (stand where a dodge ends, melee at any point behind him, he
      moves only for a slime, bomb or goo), 7 (bite within 13 yd of the slime's middle). Each
      gets its own reader line, so its back-out can fire alone. 421's part for him and Festergut
      follows on top.
    - 1 replaces r38's push within 1%, whose back-out fired (8 of 44 crossings at 25H with an
      add up). 2 replaces 365's and 377's "no waiting spot" for the heroic transitions, 6
      replaces 376's way back to the spot; the user was told of 2 before picking.
    - 2's place (4364.6, 3225.6, 389.4) and eight points 9 yd round it navprobed 2026-12-25: all
      on floor, clear sight to his table and to both adds' spawns.
423. **Window 218's four questions, all yes** (2026-12-25).
    - The Lich King (r44, every size): (a) one melee keeps a stun for a Shambling's Shockwave
      while the raid runs past it, in phase one's moves and on the ways out to and in from the
      winter's edge; (b) in the first winter bots hold every damage cooldown of 2-3 minutes that
      would still be down as the first Val'kyr wave comes, some 90 s later.
    - Sindragosa (r36, every size): the holy paladin keeps Beacon of Light on the tank she is
      hitting, moved at each swap, as for the Lich King.
    - Ruby Sanctum's first 8 jobs join window 219, and the raid gets rounds beyond it.
424. **The shared prediction made ready for an upstream PR** (2026-12-25, the user: "I will make
    a PR with this model in the future so we need to make it properly", then "Fix all five, run
    comparison in the next window"), [g-predict.PLAN.md](g-predict.PLAN.md) part 4. Shared: one
    healer a hit, the cast followed and not its spell, a dying raider's heal never broken for a
    spike, Beacon of Light copies only where they land. Bosses: Thorim's Lightning Charge and
    the Shamblings' Shockwave forecast, the Lich King's discipline priest heals ahead last.
    The comparison: window 219's build, with `Playerbots.RaidPredictiveHealing` on and then off,
    30 pulls each of Thorim's hard mode and the Lich King 25H, both halves at the same number
    of raids and with nothing else running; the switch goes before the PR.
425. **Window 219 starts without the last lane** (2026-12-25, the user: "We should probably not
    wait for this lane, it will finish while the window runs"). Festergut r15, Putricide r40 and
    items 9 to 11 of g-predict part 4 go into the build after it.
426. **Smaller windows, so raids and lanes both always run** (2026-12-25, the user: "The window 219
    is massive, we need to manage the window size so that our machine is always doing something
    and test runs are running", then "2 lanes can run at once"). A window takes 250-300 raids; as
    it ends, the next starts on the newest build, and lanes fix the bosses of the one before.
    The loop no longer stops after a window (told to the user, who didn't object); tactic changes
    still go to them. Polish lanes run with the trace analyst on, never `analysis: "off"` (the
    same day, through the RaidObs session: its cost is to be compared with the 207 lanes
    before it). The comparison (424) no longer needs the PC to itself: a test setting
    turns the prediction on in every second raid of one window.
427. **Six Blood Prince Council changes from the video study** (2026-12-25, the user to the study's
    session: "Pass all six to the raid polish loop"):
    [the study](../council-video-study/council-video-study.PLAN.md) § Results has what, why, code
    places, order and back-outs. 2 without a shared stack (not 2b), 4 with Bloodlust at the pull.
    2 replaces 77 and ends the node rules of 162 and 185; 4 replaces the sheet's lust in
    Keleseth's phase; 5 softens "bombs only when low". 79, 154, 161 and 163 stay.
428. **Yogg-Saron needs kills, not clean kills, without a Keeper above all** (2026-12-25, the user:
    "Yogg-Saron is a hard fight so I don't think we need kills to be clean condition for it,
    especially 0 light"). Already his exception with Freya; the report now applies the exceptions
    itself (`c5227999c`).
429. **Eight Valithria changes from the video study** (2026-12-25, the user to the study's session):
    [the study](../valithria-video-study/valithria-video-study.PLAN.md) § Results has what, why, code
    places, order and back-outs. 2 at the spot in front of the columns ("With tanks back touching
    the column"), 4 as the mild 4b ("Let's try mild version first"), 5 with the door stand only in
    the 10 s before a wave. 9 and 10 are later tests. 5 replaces 201 and 207.
430. **No memory cleanup while raids run** (2026-12-25, the user: "Yes"): `window.sh` stops the
    `ac-mem-compact` container and cleans up at the restart instead. Its hourly run froze window 220
    for up to 4 s from 11:24 to 11:26.
431. **Eleven Lady Deathwhisper changes from the video study** (2026-12-25, the user to the study's
    session: "Agree with recommendations, for question 2 option A, also include 10, 11"): 1 to 11 of
    [the study](../deathwhisper-video-study/deathwhisper-video-study.PLAN.md) § Proposals, with 2a for
    the phase two waves; 12 is not built. 2a goes with 3b in one build, 2c is the way back. Changes 13
    (2a), 212 (10) and 42 (11, the push hold only); 291 stays, only the hold's end moves (4). A wave's
    group is chosen by who is nearest the threat stop, never by guid. `LDW_THREAT_CAP` is shared with
    the fanatic cap, so 3a's ranged need a constant of their own. 1: only bystanders wait for the
    unroot. 9: check first that bots see a fanatic's last cleave.
432. **Three saves and holds** (2026-12-25, the user: "Yes to all 3"):
    - a) Sindragosa's last phase: retribution paladins put Hand of Sacrifice on her tank under 35% health,
      once the healers' own saves are used.
    - b) Under her 5%, Unchained Magic carriers stop casting from just before an Icy Grip until Blistering
      Cold has hit. Else they still cast freely there (244).
    - c) Halion: a player a dragon turns on after his tank died runs to the tank's place until another
      tank taunts him.
433. **Sixteen Lich King changes from the video study** (2026-12-25, the user to the study's session: "Agree
    with all recommendations"): 1 to 13 and 15 to 17 of
    [the study](../lich-king-video-study/lich-king-video-study.PLAN.md) § Proposals, built in its order: 1 to 3
    with 10, then 4 to 7, then 8 and 9, then 11 to 13 and 15, then 16 and 17. 14 waits for a replay, 18 for a
    25H pull in phase three. Changes 86, 146 and 173 (5), 386 and 402 (11), 402's 90% threat stop (12), 416's
    follow for ranged and healers (7), 414 (9), 227 (8), 232 and 410 (16). 2 only together with 1, and in 1 the
    tank leaves at the cast itself. 25H is judged by how far it gets, 25N by kills. The Val'kyrs keep the 1.3
    health modifier until 4 is tested, then the user decides.
434. **The Assembly stays as it is** (2026-12-25, the user: "No, Iron Assembly is good"): no Pain Suppression or
    Hand of Sacrifice on a tank with no button left for a Fusion Punch, and no more rounds.
435. **Five Lord Marrowgar changes from the video study, in one round** (2026-12-25, the user to the study's session:
    "Pass all five to the loop and make them in one round"): 1 to 5 of
    [the study](../marrowgar-video-study/marrowgar-video-study.PLAN.md) § Proposals, each with its own figure in the
    table under them; if 1 comes out, 2 goes with it. Reopens him (191), changes the eight Coldflame baits to two
    (62), keeps 28, 63 and 145. The user knows that no video shows three soaks at 20 yd: the test decides.
436. **Heroism in the third brain trip with no Keeper** (2026-12-25, the user: "Yes to both"): when the Brain is still
    over 53% as the third trip's portals open, Heroism goes on the Brain instead of under 12% of Yogg-Saron.
437. **The refused area taunt is fixed on every boss that has it** (same answer): Freya, Algalon, Anub'arak, Halion and
    the Ruby Sanctum minibosses, with 30 test pulls each on Freya, Algalon and Anub'arak.
438. **Three Mimiron hard mode changes from the video study, in one round** (2026-12-25, the user to the study's session: "2.
    I think what we do is better (safer). Other points - agree"): 1, 3 and 4 of
    [the study](../mimiron-video-study/mimiron-video-study.PLAN.md) § Proposals, only after his rewrite (`rr/mimiron`) is
    merged and its test pull has run. 2 stays out. 1 brings back 20 of the Ulduar speedrun study, which waited for a later
    round. 3 is for melee only: the distances are shared by every role today, the tank's run stays.
439. **Heroic Halion from the video study, in one round after r3** (2026-12-25, the user to the study's session: "Maybe we can
    use predictive healing model for some abilities here?", then "Other suggestions - agree"): 1, 2, 4, 5 and the shout half
    of 3 of [the study](../halion-video-study/halion-video-study.PLAN.md) § Proposals. His tanks in both realms get the
    predictive tank healing on heroic. **Never change the bots' default talents, on any boss** ("Changing default bot talents
    is a no go"). 6 (Heroism early in phase one) waits until clean pulls run out of time and comes before his health; 7 (the
    Ember tank goes in for phase two) until the first tank inside still dies there with 1 to 5 built. Lay on Hands stays as it
    is, out of the predictive healing too ("Let's wait for now, I don't think Lay on Hands is a make or break change").
440. **Four answers after windows 226 and 227** (2026-12-26, the user: "Yes to all recommendations"):
    - a) Yogg-Saron: under 13% of his health Pain Suppression, Guardian Spirit and Hand of Sacrifice may go on a tank under
      Last Stand, Survival Instincts or Frenzied Regeneration: those only add health and no longer count as cover there.
    - b) Yogg-Saron: Heroism stays in the third Brain trip (436).
    - c) The Lich King: the raid's stand on the edge from 43% to 40% moves from (0, 34) to (345, 34), 9 yd.
    - d) The Val'kyrs keep their 1.3 health modifier for now; asked again once round 48 says why 25H frees so few.
441. **Malygos' speed kill is judged by kill time** (2026-12-26, the user: "I am mostly happy with Malygos speed kill but I want to
    change priority - now the goal is to improve the kill time, not necessarily bring him to 1 HP in one burn"). 1 health before
    phase two is only a means. Whether a held spark is spent early and how long the burn waits for a fourth pool after the
    third Vortex (both built in r5) follow from kill time. The strategy itself and the setting stay.
442. **What one boss needs goes into that boss's strategy, never into shared class code** (2026-12-26, the user in the session
    "Raid strategy simplification", on Demoralizing Shout; as in 409's first answer). Predictive healing stays the exception.
443. **Answers after windows 234 and 235** (2026-12-26, the user):
    - a) The Val'kyrs keep their 1.3 health modifier ("No, let's keep trying with the current Valkyrs"): 440 d is closed, not
      asked again.
    - b) The Lich King: the free tank may taunt Vile Spirits that fly past him ("Yes"). Changes 94 for the taunt only; Army of
      the Dead, stuns and knockbacks on them stay out.
    - c) Sindragosa's last phase: a retribution paladin may judge Light instead of Wisdom while the holy paladin is dead, in an
      ice block or out of her sight ("Yes").
    - d) The Lich King: 413's heals ahead of the hits on his tank run in phase three too ("Yes").
    - Open, the user asked for more detail: may place 1 in Sindragosa's last phase stand empty while every healer with Unchained
      Magic is under 70% health. Recommended no since window 235, see her log.
444. **Flame Leviathan 25 with four towers: all four changes of [the video study](../leviathan-video-study/leviathan-video-study.PLAN.md)
     § Proposals** (2026-12-26, the user to the study's session: "Pass all 4"). 1 first or with 2, 3 after 1, 4 only with 2, after
     `rr/old-mistakes` is merged and he has 30 pulls on it. 4 loosens the rule that a demolisher is topped up before it throws its
     gunner, only while a spare waits to take that gun. Unchanged: no pyrite shot before the pull, no hunters thrown, a real player
     keeps any seat in the cycle, no cheats, 10-man as it is. The study's kill times are replays about 0.8 stacks better than real
     pulls; navprobe the grid points of 1 before a merge.
445. **The Lich King at 25 heroic: everyone alive as the first Val'kyrs come** (2026-12-26, the user: "We also need to optimize
     previous LK phases so that all bots are alive before Valkyrs so that we have everyone to burn Valkyrs"). Round 53, 25H, every
     difficulty where the mechanic exists. Measured on window 236 (30 pulls, r50):
     - Before the first wave 25 died in 12 pulls: 8 in phase one, 14 in the first winter, 3 at the start of phase two. 11 to a
       Shambling Horror (melee, 2 a Shockwave), 8 to a Raging Spirit's melee, 3 tank deaths to him, 2 to 73787, one to Infest. 18
       stood again within 7 s by a battle rez, which phase two then misses. So 25 of 29 first waves had all 25 alive. List:
       window 236's `firstdead.txt`.
     - Even so, with all 18 damage dealers alive 59 of 95 carried lived; in the first wave 51 of 79, two of three in 16 of 22 pulls,
       all three in one. 13 more were let go too far out. The reader's `freed` misses a let-go whose last snapshot shows 51 to 53%
       (`FREED_PCT` 51): fix it first. Until the first
       Val'kyr lets go (12.4 s after the grab) the raid takes 7.2% of one's health a second off them, after it 4.7%: the other two
       are 25 yd out by then with 80 to 83% left, fly on to 47 to 53 yd, and the third goes over with 71%. At the first 12 s's speed
       all three would let go in 21 s, about when the third is lost. So the round also looks for that speed after the first one.
     - Later waves fall apart from there: 27 of the 40 dead between waves 1 and 2 fell, 46 of 49 before wave 3.
     - Aims: deaths before the first wave 25 to 8, battle rezzes left for phase two, 4.7% to 6.5% a second after the first let-go, 51
       of 79 alive after the first wave to 70.
446. **An area stun on all three Val'kyrs while they are close** (2026-12-26, the user: "maybe it makes sense to use Inferno first to
     stun all of them while they are close to each other"). Told the user: stuns already run on every carrier at once, damage on one.
     Inferno holds 2 s and shares the one diminishing-returns group (effect 64 triggers 22703, so `DIMINISHING_CONTROLLED_STUN`), so
     hammer then Inferno holds 7 s, Inferno then hammer 5; r53 deals the hammers first. Next Lich King round, every size, replayed
     first: a carrier without a hammer gets one area stun, the longest ready (Shockwave 4 s, Holy Wrath and Shadowfury 3 s, then War
     Stomp and Inferno 2 s), while the three are within its reach right after the grab. `Elect` in `Jobs/LichKingValkyrs.cpp` deals an
     area stun as if it hit one Val'kyr: count it for every carrier in its radius, so it does not use up a longer stun's full length.
447. **The Lich King's phase one: each group steps for itself** (2026-12-26, the user: "I think they move too much, everyone moves
     after each new trap even if they don't have to. For example - ranged, healers and off-tank moves even when the trap appeared on
     melee"; "the main rule to move is when group positions on the next step will drift too much apart and healers can't reach to
     heal everybody or ranged dps can't reach LK or shamblings. Of course the step to dodge the trap is kept"). Amends 386's "everyone
     one stop as a trap lands at any group's place". `UpdateRound` (`Jobs/LichKingRound.cpp`) keeps one row for all three lines:
     give each line its own stop.
     - A line steps when a trap fouls its own place, and when the others' next places would put it out of reach: a healer (38.5 yd)
       of the holder or the free tank, a ranged damage dealer of him or the Shamblings. Told the user: a third limit is the plague,
       whose carriers must reach the Shamblings before its first tick at 5 s.
     - Between the places as they are, the middle line is 8-40 yd from the outer line one stop ahead and 9-26 from the inner one one
       stop ahead (`window240/ring.py` in the scratchpad), so one stop apart mostly fits and two mostly do not.
     - Window 236, 25H: 5,787 walks to a next place in 30 pulls, about 8 a raider a pull.
     - The first winter starts at the edge nearest to the raid ("Yes, nearest"), no longer always at 240.5, so the health walk from 85%
       to 71.5% goes, and 25N, which has no traps, stands still until it steps out. navprobe: no floor at r 54 from 160 to 195 and at r 57
       from 160 to 200 (the stairs), so with the groups' 25.5 either way no side from about 130 to 230.
       The second winter already picks its side this way (`WINTER_SIDES`, `SideFouls` in `Jobs/LichKingStands.cpp`), but only from 0
       to 90 and 270; the raid opens phase one at 139-175. The warlocks' circle, set at the end place before the pull, loses its place.
     - Round 55, step `positions`, replayed before it is built, every size.
448. **Sindragosa's last phase: whose Hand of Sacrifice, and who judges Light** (2026-12-26, the user: "1. Yes 2. Keep it"). Both on
     every size, built into round 43:
     - a) A retribution paladin's Hand of Sacrifice goes ahead of the holy paladin's while that one carries Unchained Magic, and at the
       breath, Blistering Cold and landing covers. Amends 399b and 432 a. A retribution one was ready at 32 of the holy paladin's 42
       last-phase Hands; 2 of 41 retribution Hands cost their paladin its life, 8 of 42 holy ones.
     - b) 443 c stays and is built, though it covers only 2.3% of the last phase.
449. **Halion 25H: Heroism back in phase three** (2026-12-26, the user: "Yes to both"). At the pull (439's 6) 75% came 10 s sooner, but 50% at
     3:59.5, over the 3:57 set for it. Built in `5c3dc5f7d`.
450. **The Lich King's sword at normal: balance druids and holy paladins walk up to the Spirit Warden** (2026-12-26, the same answer), to 2.5
     yd as restoration druids do, for Bash and the paladin's nukes. Amends r49's stand. Built in `d5877f01b`.
451. **Sindragosa's air phase: one tomb pair a bot for all four bombs, nobody backs off a tomb** (2026-12-26, the user on the 22:02
     recording: "I am not happy with bots moving back and forth between the 3 tombs, I think they spend more time walking and lose dps then
     it help, if it is the opposite - tell me"; the affliction warlock ran from the tomb at 5:16, the survival hunter "wasted disengage
     instead of attacking the other tomb he can shoot"). Amends 142's bomb hides over every held tomb: dealt once, not at each bomb.
     - Window 241, 30 25H pulls: the changes cost 7% of the tombs' damage and bring nothing, but no kill time, since 302 of 360 tombs are at
       10% before the 4th bomb all the same and she lands 5.4 s after it.
     - The warlock and the hunter: the class rule "enemy too close", let loose as the tomb hold ends. 273 of 667 ranged and healer stays.
     - Round 44, step `build`: plan `polish/plans/sindragosa-r44-build.md` on its branch. Told the user it starts as a lane ends.
452. **Rebirth drops Moonkin and Cat Form on every boss** (2026-12-27, the user: "yes to both"), for druids who aren't tanking, in the
     shared druid code; the 65% mana line stays for everything else. An ordered exception to 442. Yogg-Saron's, Algalon's and Thorim's
     own copies go with it.
453. **Flame Leviathan's demolishers stand still to throw at 10-man too** (2026-12-27, the same answer); the seats at 10 stay as they are
     (444). Replay: 4:54 to 4:38.
454. **Shared changes are kept in a list for later PRs** (2026-12-27, the user: "I want to keep a list of them so that we can PR them
     later"): [shared-changes-upstream](../shared-changes-upstream/shared-changes-upstream.PLAN.md). A lane that changes shared code adds
     its row with the merge.
455. **Lich King phase two: the free tank stays at the camp with leftover adds while he is dragged to a Val'kyr** (2026-12-27, the user:
     "Yes but he should be in rage of healers to not die"). Amends 324, which keeps them beside him for the cleave: that holds whenever
     he is not dragged. 26 dead in 60 pulls as the adds turn on the way. The place counts only with healers in reach: a healer a Val'kyr
     carries or who is dead does not count, and with too few in reach he goes to them. Never the Lich King's holder, or nobody drags him.
     - Round 58, on what window 246 shows of round 56. Round 56's first try is in `6a60c4118` (`Jobs/LichKingStack.cpp`), taken out in
       `bf6bef3e3`; it had no healer check and moved the holder too.
456. **All six Gunship Battle changes from the 25H video study, and the passenger fix** (2026-12-27, the user to the study's session: "Pass
     all 6 suggestions and the fix"): § Proposals of [the study](../gunship-video-study/gunship-video-study.PLAN.md), its order: 1, 2, 3 and 5
     in one round, then 4, then 6 in a round of its own. Reopens a done boss. The aim is a faster kill with less walking, so 6 reports its
     yards apart.
     - Proposal 1 is general code by the user's choice, an exception to 442: in `PlayerbotAI::UpdateAI` the `shipPassenger` check must not
       hold on instance maps. A commit of its own. Once tested, its hash and result go into the Gunship docs: another session sends it upstream
       from there.
457. **Flame Leviathan's chased demolishers turn and throw at 10-man too** (2026-12-27, the user: "1,2 - yes"): 444's turn without its size
     gate, on the 1.67 stacks a pull they lost in reach while chased at 10.
458. **The raid pull countdown on Halion** (2026-12-27, the same answer): prepared by the countdown session once r10 is merged, 30 pulls
     with it beside 30 without. Heroism stays in phase three (449).
459. **Thorim's phase two camp gets seven places** (2026-12-27, the user: "3. Try it"): r77's layout, only the covered place moves. The gain
     asked for is walking, 8 s a camp bot a pull; it goes out by the plan's table. The seventh place moves off the edge, to (2097, -249,
     420.15): (2095, -247) has no floor a yard north or west of it, this one has 2 yd on every side. Out again after window 253: 2.6 s
     saved, 1.63 camp deaths a pull (0.87).
460. **Bloodlust on the heroic Lich King stays at the second Val'kyr wave** (2026-12-27, the user: "Yes to all 3"), as r58 built it.
461. **Heroic siphoners: ranged leave them alone until more than 12 are up** (2026-12-27, the same answer), and hit the Lich King. Amends
     433's pick 6 (more than 6). Aim: he loses 130k a second between waves with 7 to 9 up and 14 or more dealers (now 78k); out under 100k.
     Life Siphon kills more than 25 people in 30 pulls: back to 6 (window 251: 9 with 12 or more alive). Replaced by 463's second
     proposal: nobody shoots them, however many are up.
462. **Death knights hold Army of the Dead on the Gunship** (2026-12-27, the same answer), and nothing else: 295 stands for every other
     personal cooldown. Aim: a second freeze that starts in `retreat` lasts 16 to 18 s, not 28.
463. **All four proposals of the Val'kyr phase study go to the Lich King lanes, in its order** (2026-12-27, the user: "Pass all four to the
     loop in that order"): § Proposals and Order of [the study](../lich-king-valkyr-study/lich-king-valkyr-study.PLAN.md). What a lane itself
     finds wins where it contradicts the study, and its report says so. 443's 1.3 health stays.
     - Round one: 1 (warlocks, hunters and mages come back alone from a drop, their Val'kyrs are left alone) with 4 (hunters' seats). Judged
       on the share of these classes' drops that end on the floor, per class, and on drop deaths in waves one to six, not on kills. A spell
       that turns out not to work in the fall leaves its class out, its Val'kyrs are shot as today, and the user is told: no made-up jump.
     - Round two: 2 (nobody shoots siphoners on heroic). It replaces 461 and is built only after window 254: if 461's limit trips there (over
       25 dead to Life Siphon in 30 pulls), it is not built and the figures go to the user.
     - Round three: 3 (the seven stand apart from the pile), replaces 4 and moves the warlocks' circle. Its places are drafts checked for floor
       only, so `raid-positions` lays them out first.
464. **All five proposals of the second Halion study go to his lanes** (2026-12-27, the user's picks, recorded in
     [the study](../halion-breakthrough-study/halion-breakthrough-study.PLAN.md)): 1 (melee stay on Halion while Embers are up), 3 (Embers from
     6:35 on are left to their tank) and 4 (one retribution paladin inside judges Light) in one round, after round 11's lost damage is mended in
     the same round. 2, the raid pull countdown, is on by default for every boss that has it (`b2f0af436`, the user: "Turn it on, I am happy how
     it works"), so kill times shift by a few seconds from window 257 on; a window without it needs `Playerbots.RaidPrePull = 0`. 5 (Heroism at
     the pull) replaces 449 only once a window shows 75% at about 1:47. His health stays at 1.3: the user saw the figures and gave no word.
465. **Ranged stay on the Lich King through the Vile Spirits** (2026-12-27, the user to the question of round 59: "Try the LK phase 3 change
     you suggested"). Every size and difficulty; the free tank's soak and taunts stay. Out again if a wave's Spirit Bursts kill a fifth more
     (1.11 a wave at 25N in window 251, so over 1.33). Lich King r61. **Stays:** 1.03 a wave over 251 waves in window 259.
466. **Lady Deathwhisper, Festergut and Sartharion 25 are closed on the board** (2026-12-27, the user asked why they run, then "Yes" to closing
     them): they play again only after an upstream merge (270). Sartharion 10 stays open: 26 of 30 kills in window 254, design C 7 of 10. The
     loop fills no window with bosses at the done rule any more, whatever the board's "More pulls" and "New code" lists say.
     A second "Yes" the same evening closed XT-002, Vezax, Iron Assembly, Flame Leviathan (25 and 10), Jaraxxus, Northrend Beasts, Shadron and
     Vesperon (25 and 10, alone), Ignis, Algalon and Mimiron.
467. **Heals over time before each Lich King Infest** (2026-12-27, the user: "Can we maybe prepare for infest by pre-casting HoTs or something? I
     think this is something real players do"). Only the shields go up ahead today (47, 227). From about 8 s before an Infest druids put
     Rejuvenation and holy priests Renew on members with neither a shield nor a heal over time; Wild Growth, Circle of Healing and Chain Heal are
     kept to land right after the hit; a healer low on mana skips it. Every size and difficulty, his strategy alone. A round of its own (r63).
     - Measured, 30 pulls at 25H in window 257, 12 or more alive, no tanks: with a shield 0.5% of 8,346 hits end in death, without one but with
       Rejuvenation 0.2% of 1,230, any heal over time 0.9% of 2,191, neither 2.4% of 3,392 (81 of the 138 dead). An Infest finds 8 without a
       shield, 5 of them with nothing. In the 8 s before it the holy priest wands 3.4 times and casts Renew 0.9 times, the druid casts
       Rejuvenation 1.6 times, Nourish 1.5. Scripts and data: the session's scratchpad `window259/hot/` (`hot.py`, `sum.py`, `pre.py`).
     - Corrected by r63's lane, falls from a Val'kyr with Infest up left out: 60 of 119 dead had neither; 0.45% of the hits on a shield end in
       death, 0.94% with a heal over time only, 1.75% with neither.
468. **After windows 257 to 259** (2026-12-27, the user: "1. Yes / 2. Where this is needed? If it is only needed for a couple of bosses I would
     rather make it inside their strategy instead of changing shared code / 3. Yes"):
     - The Gunship keeps the ranged places of 456's proposal 6.
     - Raid buffs held back by the shared area damage check (`IsRaidAreaDamage` counts Bloodlust, auras, shouts and Horn of Winter): **nothing is
       built.** In 2 to 5 pulls each of 22 bosses no such hold delayed Bloodlust except the Council's at 25N, fixed in its own strategy (r23). Horn of
       Winter is held often at the Council, Deathwhisper and Valithria, but then at least 76% of the melee, hunters and tanks have the same buff from
       Strength of Earth Totem or an earlier Horn; at Sartharion the hold costs one Horn a pull, the one without it is the far second tank. Should a boss ever need it, the exemption goes into that boss's strategy (442).
     - Closed on the board: Blood Prince Council and Valithria (25H, 25N), Kel'Thuzad (10N, 25N), Gunship (25H, 25N).
469. **Malygos is closed on the board** (2026-12-27, the user: "I want to see a fresh Malygos recording, you can drop it from scoreboard"), the speed kill
     at a median 4:24 included. The recording: `D:/OBSRecordings/raid-pov/malygos-25n-20261227-2307-overhead/pull1.mp4`, a kill at 5:04.
470. **The third Lich King study's five proposals are all picked** (2026-12-27, the user in the research session: "Pass all five to the loop in that order"),
     `docs/plans/lich-king-endgame-study/lich-king-endgame-study.PLAN.md` § Proposals, on top of r64:
     - Round one: 1 (nobody dead at the return from Frostmourne) with 2 (the tanks leave earlier at the second Quake; r64's wait of 1.5 and 2.5 s there
       has to be fitted to it). Round two: 3 (winter spirits on one spot, the leftover killed first) with 4 (one crossing between two trips). Then 5
       (Bloodlust at the pull and in the first window after 10:05), only once 1 and 2 give clean trips.
     - 3 replaces the part of 410 that puts the spirits' tanks between the three winter groups, the groups stay. 5 replaces 460.
     - Judge a round by its "Works if", not by kills. "Nobody shoots the leftover spirit" is not picked, only the way out if 3 fails. The bear's
       Rebirth (1c) is a row of his strategy, never druid class code (442). 1a's place at 28 yd in the Frostmourne room has no floor data, so the first
       overhead recording checks it.
471. **After window 263** (2026-12-28, the user: "1. Yes / 2. Yes / 3. Yes / 4. How could this happen in the first place? Debuff is cleared before the pull is
     it not? / 5. Let's keep it for now, I don't see a direct correlation between the two currently / 6. Yes"):
     - Closed on the board: Sindragosa 25H and 25N, Sartharion 10N, Anub'arak 25H. Decision 408's recordings of Sindragosa end with her pulls.
     - The Lich King's free tank stands until his own Shambling's running Shockwave cast ends (at most 1.25 s) on the walk to the first winter (r66).
     - Halion: one melee more inside from 50% on, not from 6:15 (r14).
     - Heroism later at Halion: not built, the question was wrong. Death takes the debuff off (57723 and 57724 lack the attribute that keeps an aura
       through death; 243 of 243 bots that died with it on in 12 Lich King pulls lost it in that moment), so a wipe leaves it on survivors only.
     - 463's round three stays: warlocks, hunters and mages in places of their own in phase two, after 470's first round. r65's 3 to 11 more Infest deaths
       were an estimate: in window 261 as many died 14 to 30 yd out as at the pile (10; 9.3 at the pile's rate). Judged by the study's own limit, out if Infest deaths
       among the seven rise by more than 5 in 30 pulls.
     - r63's heals ahead of Infest stay. Next a round tops up raiders under 60% health before each Infest.
472. **The fourth Lich King study's proposals 1 to 7 are picked** (2026-12-28, the user in the research session), 8 is not:
     `docs/plans/lich-king-race-study/lich-king-race-study.PLAN.md` § Proposals, in this order:
     - 1, the core's floor fix for the late Raging Spirit, first, alone. Then 2 to 4 in one round (r73), 5 and 6 in the next, 7 in a round of its own once 2 holds by its "Works if".
     - The figures the rounds are judged against come from windows with r72 in and r71 out.
     - 1 is one line in the core's `instance_icecrown_citadel.cpp`, the same as in AzerothCore's open #29058, so it goes once that is merged.

## Facts

Paths: core scripts `src/server/scripts/Northrend/IcecrownCitadel/` (`inst` =
its `instance_icecrown_citadel.cpp`); DC = `modules/mod-dungeon-clear`
(`src/TestRun/DcTestDungeonRegistry.{h,cpp}` for rows, `Row`/`StartStep`
documented in the header).

- **Boss state ids:** Marrowgar 0, Deathwhisper 1, Gunship 2, Saurfang 3,
  Festergut 4, Rotface 5, Putricide 6, Blood Prince Council 7, Blood-Queen 8,
  Svalna 9, Valithria 10, Sindragosa 11, Lich King 12, Sindragosa gauntlet 13,
  Blood Prince door trash 14. Focus creatures use base entries on every
  difficulty.
- **Kill-order gate** (`inst` `CheckRequiredBosses` ~1824-1975): Deathwhisper
  needs 0; Gunship 1; Saurfang 2; Festergut, Rotface 3; Putricide 4, 5;
  Blood-Queen 7; Sindragosa 10, 13; Lich King 6, 8, 11 (each also its wing's
  chain back to 3). Marrowgar's and the council's scripts never call it. A
  failed check evades the boss and teleports the raid to Light's Hammer. Bots
  can't skip it (RBAC 13 is linked to the moderator role only). `preDone` lists
  satisfy it; 1 must precede 2 (Deathwhisper's DONE spawns the gunship and
  resets 2 to NOT_STARTED).
- **State reverts:** a boss's `Reset` sets its state NOT_STARTED, so a `preDone`
  boss that evades later (e.g. a prince pulled by the Blood-Queen raid) undoes
  its DONE. Despawn such a boss (`preDespawn` never calls `Reset`). A boss's
  first `Reset` comes at the instance's first full map update, not at creation;
  DC's pre-steps wait for it (DC `330a81b`, `docs/systems/raid-test-runs.md`
  traps).
- **`preDespawn`** reaches every DB spawn of an entry in the instance, never
  summons, and is no death: ICC's death-driven counters (whelps, drakes, door
  trash) never move.
- **Members enter before `preDone` runs**, so `OnPlayerEnter` sees the instance
  untouched: it is what un-hides Saurfang's event NPCs and casts the zone buff.
- **Roster:** `BossSpawnIndex` holds only kill-credit encounters with a DB
  spawn: Marrowgar 36612, Deathwhisper 36855, Deathbringer 37813, Festergut
  36626, Rotface 36627, Putricide 36678, Valanar 37970, Blood-Queen 37955, Lich
  King 36597. DC's 631 patch (`Data/Events/IcecrownCitadelEvents.cpp`) adds
  Keleseth 37972 and Taldaram 37973 on DBC bit 7 and Valithria's combat trigger
  38752 on bit 9 (`DungeonEncounter.dbc` bits stop matching boss-state ids after
  Blood-Queen). Not on it: Gunship (spell credit), Valithria 36789 (spell
  credit), Svalna 37126, Sindragosa 36853 (a summon), gauntlet controller 37503.
  `ValidateScenario` refuses a row with no rostered focus.
- **Heroic:** entry needs achievement 4530 / 4597, which
  `DcDungeonAccess::GrantEntry` grants. Each FAIL of Putricide, Blood-Queen,
  Sindragosa or Lich King spends one of 50 attempts (DC's pull cap is also 50);
  at 0 they are hidden. A fresh heroic instance keeps the heroic Lich King
  available (only a normal-mode upper-spire kill locks it, `inst` ~1145).
- **Instance team** comes from the group leader; it picks the Gunship's ships
  and captains and Saurfang's event NPC. The pools are all Alliance.
- **Entrance:** areatrigger 5670 → (76.8638, 2211.37, 30, 3.14965).
- **Areatriggers to keep drops and paths away from:** 5718 (4357.09, 2769.26,
  356.073), the Frozen Throne teleport; 5729 (4489.02, 2767.57, 351.101),
  Blood-Queen's 30-minute Blood Quickening event.
- **Every drop** is also the wipe revive point, so it lies inside the room's
  doors and boundary (`inst` ~132-148); navprobe it on the bot filter (point,
  and a path to the boss) and check aggro ranges per `docs/engine/pitfalls.md`.
  Gameobject floors (Gunship decks, Lich King platform) are invisible to
  navprobe; use core landing points there.

### Stage A: built

Every row: comps `Sized(25, 2, 4), Sized(10, 2, 2)`, the zone-buff `preData`,
pass `BossStateEquals(<id>, DONE)`. Drops navprobed, the Lich King's aside.

| Row | preDone | Start | Drop | Notes |
|---|---|---|---|---|
| `icc-marrowgar` | none | aggro | (-358, 2211, 42.32) | Inside his door (x < -338.09); he only attacks targets at x < -337. `preDespawn` 36724, 36725, 37012. |
| `icc-deathwhisper` | 0 | aggro | (-540, 2211, 57.05) | On the stairs, 32 yd from her room's Deathspeakers (`preDespawn` 36805, 36807, 36808, 36811, 36829); the floor at x -560 is 49.48. Areatrigger 5709's intro is cosmetic and cut by the engage. |
| `icc-festergut` | 0-3 | aggro | (4267.7, 3095, 360.39) | IN_PROGRESS arrives ~7 s in, when Putricide reaches his balcony (Putricide must live): check DC's start detection copes. Stinky 37025 stays. |
| `icc-rotface` | 0-3 | aggro | (4445.7, 3095, 360.39) | Same late IN_PROGRESS. Precious 37217 stays. |
| `icc-putricide` | 0-5 | `AggroStart({}, true)` | (4356.6, 3185, 389.4) | `preState` `BossStateTo(6, NOT_STARTED)`: the evade reruns `Reset`, which clears NOT_SELECTABLE. His `CanAIAttack` wants z 388-410 within 80 yd of (4356, 3211). `preDespawn` Festergut, Rotface: a pull of theirs sends him to watch. |
| `icc-blood-prince-council` | 0-3 | `AggroStart({}, true)` | (4640, 2769, 361.18) | `enterAt` the entrance: the raid reaches the drop after the pre-steps, moving within 60 yd of intro NPC 38004 (49 yd), whose `MoveInLineOfSight` starts the intro; the princes stand up ~15 s later. `preDespawn` the room trash 37571, 37662, 37665, 37666. Open: does engaging one prince pull the other two. |
| `icc-blood-queen` | 0-3, 7 | aggro | (4575, 2769, 400.14) | `preDespawn` 37970, 37972, 37973, 38004 (an evading prince would revert 7). HARD_RESET: she respawns 20 s after a wipe. |
| `icc-valithria` | 0-3 | `AggroStart({37868})` | (4270, 2484, 365.35) | Focus her combat trigger 38752, not her: she is friendly, and the archmages' Corruption on her leaves her own combat state before the pull in doubt. Engage a Risen Archmage (a summon, within DC's 200 yd scan). The repull's `IsEncounterInProgress` covers her fight, so DC needed no change; a wipe is a clean NOT_STARTED and re-arms in ~10-15 s. Open: wipe and kill detection, checked in the smoke window. |
| `icc-lich-king` | 0-8, 10, 11, 13 (1 before 2) | `GossipStart(38995, {{{10993, 0}}})`, waits for an attackable focus | (529.302, -2124.49, 840.857, 3.1765) | Spell 70860's landing on the platform. Tirion's intro (~60 s) replays every pull and ends with the Lich King aggressive and in combat with the zone, so no `engageAfterGossip`; HARD_RESET respawns Tirion 20 s after a wipe. Fight area within 90 yd of (503.63, -2124.66), 840 < z < 875. |

### Stage B: new generic DC steps

Built and merged (DC `f96e3c2`, decisions 126, 128), drops navprobed, not yet
pulled:

| Row | preDone | Start | Drop | Notes |
|---|---|---|---|---|
| `icc-deathbringer-saurfang` | 0-2 | `GossipStart({37200, 37187}, {{ScriptedPick(0)}})` | (-549.07, 2211.29, 539.22) | `replayEnter` reruns `OnPlayerEnter` after the pre-steps, which shows the event NPC and guards once Gunship is DONE. Saurfang attacks the nearest player at the intro's end. |
| `icc-sindragosa` | 0-3, 10, 13 | `TeleportStart(4449.19, 2484.57, 203.38)` on the balcony, outside lair trigger 5604; `tankPoint` (4424.50, 2461.00, 203.38) inside it, over 23 yd from L (DC `0836094`); `attackableFocus` | (4459.19, 2484.57, 203.38), outside 5604 | `preKill` whelps, handlers, Rimefang, Spinestalker at the entrance; waits up to 60 s for her; `preState` evade re-summons her at L 20 s later. Each pull's trigger re-flies and lands her, and the landing pulls the raid. |

Open until their first pulls: the trigger re-fly and the bots while she
flies, CAN_FLY after the re-summon, Muradin's scripted pick, the bots
seeing the restored NPCs, a full `icc` run with her on its roster.

- **`icc-sindragosa`** (decision 3): a step that kills entries on the fresh
  instance through the death hooks (whelps 37532, handlers 37531, then Rimefang
  37533 and Spinestalker 37534), after which she is summoned at (4818.70,
  2483.71, 287.06) and flies to land at (4419.19, 2484.57, 203.38); the start
  waits for her to be attackable. preDone 0,1,2,3,10,13. Roster patch for 36853.
  Wipe: HARD_RESET re-summons her at the land point 20 s later; open: whether
  she still carries CAN_FLY then and the lair areatrigger 5604 re-flies her.
  Drop near the land point (ground 203.38) or the teleporter landing (4356.58,
  2565.75, 220.402).
- **`icc-svalna`**: roster patch for 37126. `preDespawn` the gauntlet Ymirjar
  37132, 38125, 37127, 37134, 37133 so Crok's escort never pauses. Start:
  someone in areatrigger 5616 / 5617 / 5618 beside Crok (4356.9, 2673.27,
  349.47) starts his 37 s intro and the escort; at its end she revives a captain
  and lands passive, so the start must then engage her once attackable (a
  teleport start followed by an engage: a new combination). Open: escort
  duration, whether Revive Champion lands her with no dead captain, her state
  after each wipe path (Crok's death resets the whole walk).
- **`icc-deathbringer-saurfang`**: preDone 0,1,2. Needs (a) the event NPC (37200
  Alliance) and guards un-hidden after `preDone`, as a re-entry or a core hook,
  and (b) a C++-gossip pick (the menu has no DB id: option index on the NPC's
  own menu, action `ACTION_START_EVENT`). Each pull replays the intro (Alliance
  ~15 s after the walk); he is immune until it ends. He evades if any player is
  on a transport. Drop near the Rise teleporter (-549.073, 2211.29, 539.223),
  boundary x -565..-465.

### Stage C: Gunship

`icc-gunship`: pass `BossStateEquals(2, DONE)`, preDone 0,1; no killable focus
(captains hold at 1 hp, victory is the enemy ship's death), so a roster patch or
a DC change for a focus-less row. Start: board every member onto the docked raid
ship (their transport must be the ship; bots self-board within 1 s near a
transport), then gossip Muradin 36948 menu 10875 option 0 (Horde 36939, 10954).
Wipe: the core teleports the raid to the Rampart 8 s after FAIL and builds a new
ship 30 s later, colliding with DC's own teleport to the drop. Rocket packs
(Zafod 37184) survive a wipe. Dock position unknown offline (taxi path 1814):
DC boards by ship-local position. Built in DC `446c72a`.

## Phases

1. **DC stage A** (built). Each stage's DC work: rows through `IccRow` in
   `DcTestDungeonRegistry.cpp`, ids and points in the `DcIcecrownCitadel`
   namespace (`Data/Events/DungeonEventTables.h`), roster patches in
   `IcecrownCitadelEvents.cpp`, gtests in `t/TestTestDungeonRegistry.cpp` and
   `t/TestBossRoster.cpp`; read DC's `CLAUDE.md`, commits carry `Session:
   icc-test-runs <phase>`. Compile: `pb-check` doesn't cover DC; use a capped
   Docker syntax check of the changed DC files against the core and the fork
   (the session's `scratchpad/dccheck/dc-syntax-check.sh` is one, `DC=` selects
   the worktree). It compiles no gtest (those need a full build) and fails on
   two diagnostics outside this work: `DcActionShared.h:26` (clang mismatched
   tags) and `DcRosterManager.cpp:886` (g++ dangling reference).
2. **Runner** (built): raids `iccn` (25n) and `icch` (25h) in `tools/raidtest/`,
   a polish log per stage A encounter (`polish/<trace slug>.md`; a stage B or
   C row adds its own).
3. **Merge and build:** merge `rt/dc-icc` into `local/wrath-raid-tests`, capped
   rebuild under the server lock between windows
   (`docs/systems/raid-test-runs.md`).
4. **Smoke window** (decision 4, server actions only on the user's go):
   `postmortem.py --verify --probes --coverage` on each trace; failures go to DC
   (rows) or a polish lane (strategy). Hand the traces to `r14-closeout`.
5. **Stage B**, then **stage C**, each through phases 1, 3 and 4.
6. When ICC is in the loop: fold durable facts into
   `docs/raids/icecrown-citadel/` and DC's README, delete this folder.
