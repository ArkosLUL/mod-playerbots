# Polish log: Yogg-Saron (25-man, Freya only)

## State

**Setup.** Trace slug `yogg-saron`, raid `uld`, DC scenario `uld-yogg` (`DcTestDungeonRegistry.cpp:437-450`): drop at
(1866, −24), start (1896, −25, 332.3) 84 yd out, doors close 15 s after the pull. Keeper mask Freya only, written as
instance data by the user's decision, so every kill counts as the hard mode chosen. Reader
`tools/botobs/bosses/yogg_saron.py` (`--summary` is `--phases` and `--burn`; the room gate is `--room`), tests in
`tools/botobs/tests/test_botobs.py` (`YoggPhases`), native test `tools/nativetest/yogg_pile_test.cpp`; rounds 1-36
in `history/yogg-saron.md`. From window 53 the pools are `uld1`-`uld30`, ten copies of each design (pool n is A,
B or C by (n−1) mod 3). A report's deaths by mechanic count every pull, voided ones too: read verdicts off the
valid pulls. Windows 56, 57 and 59 ran with no freeze, all 30 pulls valid. From window 59 traces are RaidObs
schema v16 (fewer proc rows; postmortem `--idle` not comparable with older traces).

**Fight model.**

- **Phase 1** (113-156 s). Clouds orbit at 15.3 / 20.9 / 27.4 / 41.4 / 48.4 / 54.1 yd at 2.0 yd/s (the reader since
  r22; the code and `yogg.cloudreach` still hold the old 11.6-60.8 at 3.0, Q1 step 2). The 21.5 yd station sits in
  reach of orbits 1-3. Bot tanks pull Guardians onto the stack (6.5 yd), one focus per instance, melee stand in it and
  eat every nova, the back line holds the station. Sara needs ~11 deaths inside 15 yd. A nova gap (6 s after any
  death), a chain rule, a non-tank AoE hold and a free low Guardian taking the focus back (r23) space the novas. What
  kills: one nova from full on a 21-24k bar at a 10% resist roll (enhancement shaman, rogues), two low Guardians side
  by side, a third nova 6-9 s after two others before the healers top the melee up, the handover walk. Melee lost
  here shrink every brain team, the platform and the phase 3 drag pool.
- **Phase 2** (275-440 s). A portal wave every 80 s; the brain team (10, melee first, exactly one healer) clears an
  illusion room, then the Brain until Induce Madness, holding at 32% while a tentacle lives. Phase 3 opens mid-stun
  with 1-5 tentacles, in most a Crusher at 2-100%, which the ranged kill first. DKs cast their first Army here. A
  long phase 2 (434-546 s) came before most collapses and phase 2 wipes up to window 57 (none in window 59).
- **Phase 3** (Brain at 30%). With no Thorim no Immortal Guardian dies; one spawns every 10 s 38-48 yd from Yogg
  (41-65 yd from the melee spot) and leaves stasis at +4 s onto a fixed melee (the roster's first), then heal threat
  sends it to a healer at the melee spot, one swing at 100% killing one at +5-10 s unless a tank taunts it first.
  Guardians run ~12 yd/s. A Guardian swings at 1 + 1.8 per Empowered stack (health / 10, cap 9): ×17.2 full, ×6.4 at
  30%. Ranged take Guardians to 30% (the user's floor), lowest health first, and burn Yogg under 12% (r25). Shadow
  Beacon every 45 s marks 3 Guardians, dragged to lanes; a mark swings from ~10 yd and hits a dragger for 15-40k, and
  a dragger it kills before the heal sends it back into the pile, where the heal resets 5-16 Guardians. Each tank
  holds its own pile 15 yd apart (r35, Q7), a loose Guardian going to the lighter pile by Empowered weight (r36). Tanks
  die in a 2-3 s burst, mostly 0.5-17 s after a beacon heal. A kill needs 12% by ~+150 s and the raid alive ~65-80 s
  more (Yogg falls 0.13-0.18%/s from 12%).
- **Taunt supply decides the split** (window 59, `--phase3` `every take`). The tank with a second taunt (A/C prot
  paladin: Hand of Reckoning + Righteous Defense on up to 3; B prot warrior: Taunt reset by Vigilance) takes every
  Guardian that comes loose while the other's single 8 s taunt (blood DK Dark Command, bear Growl) cools: 247 of its
  292 heavier takes, against 58 (24) the other way. The DK or bear taunts once per ~11 s, a third on the other tank's
  Guardians (swaps, chains). Of 326 Guardians leaving a tank for a raider, ~120 follow a beacon dragger's taunt, the
  rest raider threat (ranged ~115, healers 33, melee ~50).

**Compositions on 9dcd80ed2 (window 59, ten pulls each, r36).** None meets the done rule (clean A 2, B 1, C 2).

| Design | Kills | Clean | 12% crossed (+s) | First tank death (+s) | Never under 12% |
|---|---|---|---|---|---|
| A | uld10 6, uld13 3, uld16 19, uld22 4 | 2 | all 10, 130-182; 6 wipes at 4.0-11.9% | 157-203, median 190 | none |
| B | uld29 1 | 1 | 128-193 (uld2, 5, 8, 17, 23, 26, 29) | 124-227, median 181; uld29 untouched | uld11, 14, 20 |
| C | uld6 2, uld9 9, uld18 3, uld30 24 | 2 | 110-190 (uld3, 6, 9, 15, 18, 27, 30) | 112-209, median 166; uld6, 18 untouched | uld12, 21, 24 |

Kills over the last four builds (30 pulls each): 9, 5, 6, 9; clean 4, 5, 2, 5.

**Composition differences.**

1. **The paladin or warrior holds the heavier pile in 30 of 30 pulls** (mean weight 1.5×) and dies first in B 8 of
   9; in A and C the first death splits evenly between the two tanks.
2. **B's and C's healers run dry by +180 s** (window 55d): the four healers' mana summed 0-138 (B) and 0-105 (C)
   against A's 74-229; C has no holy paladin. A B priest started phase 3 at 8-25% in uld17 and uld26.
3. **B's and C's Yogg falls slowest**: 3 pulls each never under 12% (A none). Window 55d: B's leftover Crushers
   (median 44% at phase 3, A 22%) held the ranged 20-60 s.
4. **Collapses by +80 s**: window 56 seven, window 57 three, window 59 none (earliest first tank death +112 s).
5. **Phase 1 novas follow no design across builds.**

**Open failures, ranked (9dcd80ed2, 30 valid pulls).**

1. Phase 3 attrition collapse: 656 Guardian melee deaths (21.9 a pull; windows 55-57: 20.8, 21.2, 22.1), after the
   first tank death, mostly the heavier pile's tank. Picked r35 (two piles), r36 (weighed piles); r37 shows routing
   cannot balance it (taunt supply, above): Q8.
2. Phase 3 deaths before the first tank death: 71 (window 57 43); raiders killed by a fresh Guardian 17 (7, window
   56 25).
3. Before phase 3: 58 deaths (window 57 45); Shadow Nova 32, Death Ray 15.
4. Beacon heals reaching a pile: at 9 of 27 first-death beacons in window 57 (not re-read).

Leads, not picked: healer mana by +180 s (difference 2); B's and C's slow Yogg (difference 3); a blood DK's Death
Grip, never cast by the control (`CastYoggSaronTaunt`: Dark Command only); the lighter tank with its taunt ready
still losing the take (72, 35 inside the 15 yd ring); ties to the lower guid (65 against 26); a mark nobody taunted
reaching the pile; an uncut Drain Life holding a mark beside the pile; a late re-claim (≤3 s left) pulling a freed
mark to the pile; a phase 2 leftover Corruptor healed by every beacon; Challenging Shout / Roar never cast (6 s, no
threat). Older leads: history, rounds 17-20.

**Fixes in place.**

- Fixed or working: r1 bot-led raid walks in; r2 Brain melee spot; r3 Crusher area hold (r15, r20 add more); r4
  phase 3 class taunt hold; r5 ranged DoTs on Yogg, r8 Flame Shock (user); r6 nova ladder counts down; r7 Guardians
  by centre, pulled onto the stack; r8 spent portal clicks; r9 exit cast hold; r10 one healer per brain team; r11
  body detour held on a portal spot.
- r12 stage wait, join within 40 yd (user): fixed; reprisal heal first (user): fires. r13 sight regroup, casts cut
  under a Death Ray: fixed. r14 exit lead 1.2× (user): kept.
- r16 a bot tank breaks Diminish Power (user (b)): kept. r22 the break once that Crusher's stack is carried below
  (Q2): kept.
- r17 chain taunt at stasis end: fixed. Burst on phase 3 adds (shared `BurstCooldowns`): fixed on its own check.
- r18 swap deferral for a Guardian on a raider (user): kept. Phase 3 melee held at the spot: fixed.
- r19 back-line dodges stay outside the band: fixed. r20 AoE hold by `HitsNeighbours`: fixed for non-tanks. r21
  tanks keep their area threat under the phase 1 and leftover hold: fixed.
- r22 reader on the measured orbits (Q1 step 1). r23 a free low Guardian takes the phase 1 focus back: kept.
- r24 a warrior tank keeps Vigilance on the other tank: kept. r25 ranged burn Yogg under 12% (Q3): kept.
- r26 at most living tanks − 1 bot tanks drag a mark: fixed. r28 no dragger whose pet an unmarked Guardian hits:
  fixed. r29 a bot tank faces its pile: kept. r30 a drag's `missed` waits past a hidden Drain Life: kept.
- r31 Army of the Dead held in phase 3: kept. r32 a shedding holder at 70%+ taunts a Guardian on a raider: kept.
- r33-r34 a hunter dragger's Deterrence at the mark's reach + 10 yd, cooling hunters drag last: working, kept.
- r35 two piles 15 yd apart (Q7): working in part, kept (spots held; raiders killed by a fresh Guardian 25, 7, 17).
- r36 piles weighed by Empowered stacks (`YoggSaronPileWeight`): not working, kept as the right measure; it decides
  only when both tanks can taunt (first takes by the lighter pile 61% → 64%).
- r37 a bot tank keeps its tank form all fight (`yogg-saron tank form hold`): pending.

**Tried and rejected.**

- User declined: a beacon-healed Guardian left alone (r3), phase 3 ranged on the lowest Crusher only (r7), a
  ranged-first brain team (r8).
- Round 9's join of any live tentacle: joiners ended 53-85 yd out; narrowed in r12. A low-mana healer sent last
  (r13): withdrawn in r15.
- Melee stepping out of the phase 1 nova (findings doc): late on 44 of 74, woke Guardians.
- Holding the tanks' area damage in the phase 1 hold (r20): Guardians turned off a tank twice as often; backed out
  in r21.
- Hunters Misdirecting fresh Guardians onto a tank (r27, Q4): backed out in r28, 4 raiders killed by them.
- Sharing the piles by head count (r35): replaced by weight in r36.
- The heavier tank waiting out the lighter one's taunt cooldown until the 15 yd ring (r37 draft): at ~12 yd/s it
  would have moved 9 of 214 takes off a raider; dropped.

**User answers in force.** Keepers: Freya only. Phase 3: no leave-alone for healed Guardians; ranged take Guardians
to 30% and keep DoTs (Flame Shock included) on Yogg; a bot tank taunts a fresh Guardian on a non-tank before a swap
while the holder is over 35%; two piles 15 yd apart at the melee spot, fresh Guardians to the lighter pile, the swap
kept for a tank under 50%, positions derived from the code's or asked, navprobed by the orchestrator (Q7,
2026-11-26); if the split underperforms, fix how it is done rather than drop it, and ask only with evidence that it
cannot work. Phase 2 goal: start phase 3 with at most one Crusher. Brain team melee first, exactly one healer; a
finished bot waits at the stage unless a live tentacle stands within 40 yd of it; the room healer heals a
reprisal-held bot first; exit lead 1.2×; the swap deferral covers any Guardian on a raider. Diminish Power: a bot
tank breaks a Crusher's channel once bots carrying its stack are below (Q2). Cloud geometry (Q1): re-derive phase 1
positions from the measured orbits, one navprobed position change per round, the melee core first, picked only when
it ranks first. Phase 3 burn (Q3, built in r25): under 12% the ranged leave the Guardians for Yogg. Healers hold the
phase 3 melee spot at a known cost. A feral druid drags last. Left alone by choice: the shaman's Reincarnation onto
the stack, late Guardians woken by the back line, the raid working the next Guardian while a low one waits out its
gap. Q5 and Q6 dropped as overtaken by the refactor: ask again only if a window shows them anew.

**Open questions.**

- **Q8 (r37): how to even the two piles when taunts cannot.** The paladin or warrior holds the heavier pile in 30 of
  30 pulls because it has a second taunt and takes whatever comes loose while the DK's or bear's one 8 s taunt cools;
  waiting for that cooldown buys nothing (the Guardian is at the raider in 1-3 s). Options: (a) the ranged, who take
  Guardians to 30% lowest health first, take those on the heavier pile (by Empowered weight) first, so damage evens
  out what taunts cannot; (b) keep the routing and treat the paladin or warrior as the main pile, healer and external
  priority on it; (c) leave it. **Recommended: (a)**: a Guardian's weight is its health / 10, the ranged already
  spend most of their damage on Guardians over 30%, so only the order changes and Yogg loses nothing.

## Round 37 (2026-11-27, window 59 on build 9dcd80ed2: round 36, no freeze)

**Data.** Report `window59-yogg-saron.md` (30 pulls, all valid). On all 30 traces: `--phase3`, `--burn`; scratch reads
of every switch of a Guardian onto a tank before the first tank death (both piles' weight, the other tank's taunt
state, the Guardian's source and distance to its raider), every Guardian leaving a tank for a raider, the tanks'
taunts by aim, Guardian run speed, bear tanks' time out of bear form. An earlier lead of this round left uncommitted
edits (a taunt-cooldown wait, a reader line, the form hold): kept the form hold, rewrote the reader line, dropped
the wait.

Deaths (pool: outcome, deaths; before phase 3 / phase 3 before the first tank death, first tank death +s):

- A: uld1 wipe 7.92%, 33 (5 / 4, +202); uld4 wipe 11.90%, 32 (3 / 6, +162); uld7 wipe 9.75%, 32 (0 / 5, +157); uld10
  kill 6 (0 / 2, +192); uld13 kill 3 (0 / 2, +172); uld16 kill 19 (3 / 1, +202); uld19 wipe 4.04%, 33 (4 / 3, +203);
  uld22 kill 4 (0 / 3, +188); uld25 wipe 7.63%, 33 (4 / 1, +198); uld28 wipe 5.56%, 33 (0 / 2, +173).
- B: uld2 wipe 3.32%, 31 (2 / 2, +212); uld5 wipe 4.72%, 31 (2 / 2, +180); uld8 wipe 7.12%, 31 (2 / 3, +182); uld11
  wipe 12.79%, 30 (0 / 2, +160); uld14 wipe 14.24%, 31 (1 / 7, +165); uld17 wipe 6.10%, 31 (4 / 0, +227); uld20 wipe
  15.41%, 31 (3 / 3, +153); uld23 wipe 1.70%, 31 (2 / 1, +205); uld26 wipe 10.88%, 31 (1 / 0, +124); uld29 kill 1
  (0 / 1, none).
- C: uld3 wipe 7.39%, 31 (2 / 1, +209); uld6 kill 2 (1 / 1, none); uld9 kill 9 (0 / 1, +206); uld12 wipe 18.74%, 32
  (5 / 2, +112); uld15 wipe 4.90%, 32 (2 / 3, +174); uld18 kill 3 (1 / 2, none); uld21 wipe 15.50%, 32 (5 / 3,
  +157); uld24 wipe 13.91%, 32 (2 / 4, +140); uld27 wipe 10.38%, 32 (4 / 4, +158); uld30 kill 24 (0 / 0, +153).

By mechanic: Guardian melee 656, Shadow Nova 32, Death Ray 15, Drain Life 10, Lunatic Gaze 7, Curse of Doom 3.

**Verdict on r36 (piles weighed by Empowered stacks): not working, kept.** Against its checks: first takes by the
lighter pile by weight 324 of 510, 64% (61%, wanted over 70%), heavier 139 (141, wanted under 100); the dead tank
heavier in its last 10 s in 20 of 27 (21), median ratio 1.57 (1.32); first tank death A +190 (+197), B +181 (+165),
C +166 (+187); Guardian melee 21.9 a pull (22.1). Kills 9 (6), clean 5 (2), 11 wipes under 8%. Guards:
fresh on a raider 324 of 515, 63% (62%); raiders killed by a fresh Guardian 17 (7; window 56 25, noisy, no trend
call). The weight is the right measure but rarely gets to decide (below).

**Stop rules.** Not polished: clean A 2, B 1, C 2. Not stuck: the user's Q7 answer has the split fixed rather than
dropped until there is evidence it cannot work; this round brings that evidence and asks (Q8) instead of a third
routing change.

**Picked: the phase 3 collapse, why the piles stay uneven.** The paladin (A, C) or warrior (B) held the heavier mean
weight in 30 of 30 pulls. Every switch onto a tank of a Guardian on no tank (778 off a raider, 168 untargeted, 12
off a pet) before the first tank death: by the lighter pile 517, tied 91, heavier 350. Of the heavier ones the
paladin or warrior made 292, and in 247 every taunt of the lighter tank was cooling (paladin kit Hand of
Reckoning + Righteous Defense, DK Dark Command, Growl, Taunt with Vigilance resets); the DK or bear made 58 (24
cooling). `YoggSaronLighterPile` (`YoggSaronTanks.cpp:271`) only
defers to a lighter tank whose taunt is ready, so the tank with the second taunt (Righteous Defense; for the warrior,
Vigilance resets: 271 taunts against the bear's 165 in B) absorbs the overflow. To the first tank death the DK or
bear taunted once per ~11 s against an 8 s cooldown, 34% / 28% / 33% (A / B / C) of those on the other tank's
Guardians (swap and chain taunts). Demand: of 326 Guardians leaving a tank for a raider, ~120 followed a beacon
dragger's Hand of Reckoning, Dark Command or Distracting Shot, ~115 ranged threat, 33 heal threat, ~50 melee procs.
Ties went to the lower guid 65 against 26; a lighter tank with its taunt ready still lost the take 72 times (35
inside the 15 yd ring).

The earlier lead's fix (defer while the lighter tank's cooldown ends before the Guardian reaches the 15 yd ring)
cannot act: Guardians run 11.9 yd/s (median of 23,432 moving samples), so at the measured distances it would have
moved 9 of the 214 cooling takes off a raider (21 even at 8 yd/s; 33 more had no target). Routing is at its supply
ceiling: a plan change, Q8.

**Picked second, independent and small, a bug: bear tanks leave bear form.** The druid class nodes shifted a bear
tank to caster form 127 times in 20 pulls (22-80 s a pull, 834 s of it in phases 1-2) for Rejuvenation 156,
Regrowth 60, Mark of the Wild 12, Thorns 9, Remove Curse on the party, losing armor, threat and Growl; in uld12,
uld5, uld30, uld29, uld18 and uld8 for 3.5-12.9 s early in phase 3, and uld29's caster-form bear took a 37k
Guardian swing at +13.5 s.

**The change** (Yogg-Saron files only, no shared code): `yogg-saron tank form hold` (`YoggSaronDefinition.cpp`):
`caster form` blocked for bot tanks while the encounter runs (both engines carry the raid strategy). Reader:
`loose_takes` (every switch onto a tank of a Guardian on no tank: taker, its weight, the lightest other tank and
its weight) and `heavier_takes` (per taker, heavier takes with the lighter tank's taunt kit cooling,
`PILE_SHARE_KITS`), printed as `--phase3` `every take`, tested; review added `--forms` (each bot tank's time out
of its tank form by phase, `caster form` shifts, the hold's vetoes), tested. Doc: `yogg-saron.md` "Threat" (tank
form) and "The tanks in phase 3" (taunt supply). Same at 10 and 25, normal and hard mode; a human tank is
untouched.

**Next window must show:** `--forms`: no bot bear tank out of bear form while alive in the encounter (127 windows,
22-80 s a pull, P2 664 of 888 s); `yogg-saron tank form hold` vetoes on bear tanks; the bear's Growl count to the
first tank death not lower (B 165, C 158 in 10 pulls). `every take` should read as here (heavier takes mostly the
paladin's or warrior's, lighter tank cooling) until Q8 is answered.

**Seen, not picked.** Raiders killed by a fresh Guardian 17 (7). Phase 3 deaths before the first tank death 71 (43).
Deaths before phase 3 58 (45). Healer mana by +180 s and B's and C's slow Yogg (State, differences 2-3).
