# Polish log: Yogg-Saron (25-man, Freya only)

## State

**Setup.** Trace slug `yogg-saron`, raid `uld`, DC scenario `uld-yogg` (`DcTestDungeonRegistry.cpp:437-450`): drop at
(1866, −24), start (1896, −25, 332.3) 84 yd out, doors close 15 s after the pull. Keeper mask Freya only, written as
instance data by the user's decision, so every kill counts as the hard mode chosen. Reader
`tools/botobs/bosses/yogg_saron.py` (`--summary` is `--phases` and `--burn`; the room gate is `--room`), tests in
`tools/botobs/tests/test_botobs.py` (`YoggPhases`); rounds 1-33 in `history/yogg-saron.md`. Window 35 is the first
on the professions rosters, so trends across it compare unlike rosters. From window 53 the pools are `uld1`-`uld30`,
ten copies of each design (pool n is A, B or C by (n−1) mod 3); windows up to 52 had two per design. Window 55 is the
first build after the boss folder refactor (`2676bc65a`): no metric moved against window 54. A report's deaths by
mechanic count every pull, voided ones too: read verdicts off the valid pulls (window 55d: a server stall voided
its first 30, which hold 254 of its 260 `a script kill` deaths and 83 of 85 raiders killed by raiders' spells).

**Fight model.**

- **Phase 1** (126-156 s). Clouds orbit at 15.3 / 20.9 / 27.4 / 41.4 / 48.4 / 54.1 yd at 2.0 yd/s (the reader since
  r22; the code and `yogg.cloudreach` still hold the old 11.6-60.8 at 3.0, Q1 step 2). The 21.5 yd station sits in
  reach of orbits 1-3. Bot tanks pull Guardians onto the stack (6.5 yd), one focus per instance, melee stand in it and
  eat every nova, the back line holds the station. Sara needs ~11 deaths inside 15 yd. A nova gap (6 s after any
  death), a chain rule, a non-tank AoE hold and a free low Guardian taking the focus back (r23) space the novas. What
  kills: one nova from full on a 21-24k bar at a 10% resist roll (enhancement shaman, rogues), two low Guardians side
  by side, a third nova 6-9 s after two others before the healers top the melee up, the handover walk. Melee lost
  here shrink every brain team, the platform and the phase 3 drag pool.
- **Phase 2** (275-360 s). A portal wave every 80 s; the brain team (10, melee first, exactly one healer) clears an
  illusion room, then the Brain until Induce Madness, holding at 32% while a tentacle lives. Phase 3 opens mid-stun
  with 1-5 tentacles, in most a Crusher at 2-100%, which the ranged kill first. DKs cast their first Army here.
  uld3 wiped in phase 2 in windows 55 and 55d (phase 2 504 s in 55d).
- **Phase 3** (Brain at 30%). With no Thorim no Immortal Guardian dies; one spawns every 10 s 38-48 yd from Yogg
  (41-65 yd from the melee spot) and leaves stasis at +4 s onto a fixed melee (the roster's first), then heal threat
  sends it to a healer at the melee spot, one swing at 100% killing one at +5-10 s unless a tank taunts it first.
  Ranged stop at 30% (the user's floor) and burn Yogg under 12% (r25). Shadow Beacon every 45 s marks 3 Guardians,
  dragged to lanes; a mark runs ~12 yd/s, swings from ~10 yd and hits a dragger for 15-40k, and a dragger it kills
  before the heal sends it back into the pile, where the heal resets 5-11 Guardians. One pile, swapped on danger (the
  user's choice): it sits on one tank, which held a median 5.3 Guardians (2.3-9) in the 30 s before the first tank
  death against the other's 2.5 (0.3-5.3), and falls from 75-95% to dead in 2-3 s, under the 50% swap line for
  about a second. A swap moves the taker's taunts' worth: Righteous Defense up to 3 and a taunt, every other class
  one. A kill needs 12% by
  ~+145-190 s; from 12% Yogg falls 0.13-0.19%/s, so the tanks must last ~65 s more.

**Compositions on 82c682723 (window 55d, valid pulls, ten each, r33).** None meets the done rule (clean A 4, B 0,
C 0).

| Design | Kills | Clean | 12% crossed (+s) | Yogg's fall +10-70 s (%/s) | First tank death (+s) | Never under 12% |
|---|---|---|---|---|---|---|
| A | uld1 1, uld4 9, uld7 5, uld13 5, uld19 4, uld28 8 | 4 | 137-189 | 0.10-0.16, median 0.145 | 158-216; 3 kills untouched | none |
| B | uld23 7 | 0 | 158-193 | 0.07-0.14, median 0.10 | 76-198, median 165 | uld2, 5, 11, 14, 20, 26, 29 |
| C | uld21 29, uld30 7 | 0 | 133-157 | 0.11-0.16, median 0.13 | 120-203, median 159 | uld6, 18, 24, 27 (uld3 phase 2) |

Kills over the last four builds (6, 30, 30, 30 pulls): 1, 7, 10, 9; clean 0, 3, 6, 4.

**Composition differences.**

1. **B and C lose the phase 3 race; A wins it.** A's tanks (prot paladin + blood DK) last to ~+200 s and its Yogg
   falls fastest. B's (prot warrior + bear) and C's (prot paladin + bear) first tank dies at +76-203 s, before 12%
   in 11 of 16 wipes; the bear held 0.8-2.2 Guardians on average against the other tank's 1.7-3.6.
2. **B's and C's healers run dry by +180 s**: the four healers' mana summed 0-138 (B) and 0-105 (C) against A's
   74-229; C has no holy paladin.
3. **B's Yogg falls slowest**: bigger leftover Crushers (median 44% at phase 3, A 22%) hold the ranged 20-60 s, and
   in uld14 / uld20 the brain team took a median 36-38 s to reach the station (A median 16 s). Guardian samples at
   90%+ health: A 16-23%, B 16-48%, C 18-36%.
4. **Phase 1 novas follow no design across builds** (window 54 A 24 / B 5 / C 5, window 55 A 16 / B 8 / C 20).

**Open failures, ranked (82c682723, 30 valid pulls).**

1. Phase 3 attrition collapse: 624 Guardian melee deaths (20.8 a pull; windows 54-55: 23.8, 18.9), most after the
   first tank death. Its trigger is now the pile's holder dying (Q7); a beacon heal reaching 5+ came within 25 s
   before it in 2 of 21 wipes (window 55: 8 of 20).
2. Raiders killed in phase 3 before the first tank death: 80 (A 34, B 21, C 25; window 55 76).
3. Before phase 3: 89 deaths, uld3's phase 2 wipe 31 of them; novas 35, Death Ray 16.
4. Draggers dead before their mark's heal: 18 of 319 drag taunts (A 4, B 5, C 9); hunters 4 of 27 shots (r34's pick).

Leads, not picked: healer mana by +180 s (difference 2); leftover Crusher health and slow brain-team returns
(difference 3); a mark nobody taunted reaching the pile; an uncut Drain Life holding a mark beside the pile; a late
re-claim (≤3 s left) pulling a freed mark to a bot at the pile; a phase 2 leftover Corruptor at 100% healed by every
beacon; a tank holding nothing leaves the pile; the warrior's Challenging Shout and the bear's Challenging Roar
never cast (their 6 s taunt adds no threat, 1161 / 5209 are aura 11 only); the other tank's chain taunt missing
fades with its taunt ready. The shared fight state reads as missing after 2 s with no tick
(`YOGG_SARON_STATE_STALE_MS`), which only a stall reaches; stalls void the pull. Older leads: history, rounds 17-20.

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
- r19 back-line dodges stay outside the band: fixed. r20 AoE hold by `HitsNeighbours`: fixed for non-tanks.
- r21 tanks keep their area threat under the phase 1 and leftover hold: fixed.
- r22 reader on the measured orbits (Q1 step 1): reader. r23 a free low Guardian takes the phase 1 focus back: kept.
- r24 a warrior tank keeps Vigilance on the other tank in phase 3: kept.
- r25 phase 3 ranged drop the Guardians for Yogg under 12% (Q3): kept.
- r26 at most living tanks − 1 bot tanks drag a beacon mark: fixed.
- r28 no dragger whose pet or summon an unmarked Guardian is hitting: fixed.
- r29 a bot tank faces its pile: kept. r30 a drag taunt's `missed` verdict waits past a hidden Drain Life: kept.
- r31 bots hold Army of the Dead in phase 3: fixed, kept.
- r32 a shedding swap holder at 70%+ taunts a Guardian on a raider: fixed, kept.
- r33 a hunter dragger presses Deterrence and stands facing its mark: working, kept (hunters killed before the heal
  9 of 22 → 4 of 27; none killed under Deterrence).
- r34 Deterrence at the mark's melee reach + 10 yd; a hunter with it cooling drags after those with it: pending.

**Tried and rejected.**

- User declined: a beacon-healed Guardian left alone (r3), phase 3 ranged on the lowest Crusher only (r7), a
  ranged-first brain team (r8).
- Round 9's join of any live tentacle: joiners ended 53-85 yd out; narrowed in r12. A low-mana healer sent last
  (r13): withdrawn in r15.
- Melee stepping out of the phase 1 nova (findings doc): late on 44 of 74, woke Guardians.
- Holding the tanks' area damage in the phase 1 hold (r20): Guardians turned off a tank twice as often; backed out
  in r21.
- Hunters Misdirecting fresh Guardians onto a tank (r27, Q4): backed out in r28, 4 raiders killed by them.

**User answers in force.** Keepers: Freya only. Phase 3: no leave-alone for healed Guardians; ranged take Guardians
to 30% and keep DoTs (Flame Shock included) on Yogg; a bot tank taunts a fresh Guardian on a non-tank before a swap
while the holder is over 35%; one pile, swapped on danger (two piles rejected before the polish loop; Q7 asks
again). Phase 2 goal: start phase 3 with at most one Crusher. Brain team melee first, exactly one healer; a finished
bot waits at the stage unless a live tentacle stands within 40 yd of it; the room healer heals a reprisal-held bot
first; exit lead 1.2×; the swap deferral covers any Guardian on a raider. Diminish Power: a bot tank breaks a
Crusher's channel once bots carrying its stack are below (Q2). Cloud geometry (Q1): re-derive phase 1 positions from
the measured orbits, one navprobed position change per round, the melee core first, picked only when it ranks first.
Phase 3 burn (Q3, built in r25): under 12% the ranged leave the Guardians for Yogg. Healers hold the phase 3 melee
spot at a known cost. A feral druid drags last. Left alone by choice: the shaman's Reincarnation onto the stack, late
Guardians woken by the back line, the raid working the next Guardian while a low one waits out its gap. Q5 and Q6
dropped as overtaken by the refactor: ask again only if a window shows them anew.

**Open questions.**

- **Q7 (r34): split the phase 3 pile across both tanks?** Today one tank holds it and the other swaps in only once
  the holder is under 50%. In window 55d the holder carried a median 5.3 Guardians in the 30 s before the first tank
  death against the other tank's 2.5, the more loaded tank died first in 18 of 26 pulls, and holders fell from 75-95%
  to dead in 2-3 s (uld15 11:04: a paladin under 10 Guardians, the bear beside it at 100% with one). The swap cannot
  fix that: it moves Righteous Defense's 3 plus a taunt, every other class one Guardian; DK takers moved the pile in
  2 of 17 swaps. B and C, whose second tank is a bear, lose their first tank at a median +159-165 s, before Yogg
  reaches 12% in 11 of 16 wipes. Recommended: two piles 15 yd apart at the melee spot, outside each other's
  Consecration and Swipe, both in the healers' reach; a fresh or loose Guardian goes to the tank holding fewer, the
  swap stays for a tank under 50%. The cost: a second spot to navprobe, and the AoE tanks lose the Guardians wandering
  between piles.

## Round 34 (2026-11-26, window 55d on build 82c682723: round 33, 60 raids at once)

**Data.** Reports `window55d-yogg-saron.md` (60 pulls, 30 valid) and `window55-yogg-saron.md`. On the 30 valid traces:
`--phase3`, `--summary`, `--brain`; `postmortem.py --death` on first tank deaths; scratch reads of each hunter shot
(Deterrence press and the mark's distance, earlier presses, first swing, death), the tanks' Guardian counts before the
first tank death, swap outcomes by taker class, and healer mana. The reader's `draggers killed before the heal` now
also prints `cooling at`.

**The stall.** Window 55d's world ticks reached 5.4 s from 14:27 to 14:31 local while its first batch was in phase 2-3;
the runner voided pulls 1-30 (frozen 2.4-11.5 s) and re-pulled them as 31-60. The `a script kill` deaths sit in the
voided pulls (254 of 260; valid pulls hold one each in uld2, uld3, uld14, uld24, uld25, uld29), and so do the raiders
killed by raiders' spells (83 of 85): insanity. In void uld25 (603_25) bots acted at a third of their rate with 1-6
snapshots per 10 s instead of 40, and its 18 script kills fall inside the stall. Everything below reads pulls 31-60.

Deaths (pool: outcome, deaths; before phase 3 / phase 3 before the first tank death):

- A: uld1 kill 1 (— / 1); uld4 kill 9 (nova 2 / 1); uld7 kill 5 (nova 2, ray / 1); uld10 wipe 7.12%, 33 (ray / 9);
  uld13 kill 5 (Crush, ray / 3); uld16 wipe 1.52%, 32 (— / 6); uld19 kill 4 (— / 4); uld22 wipe 6.72%, 32 (nova,
  ray, Brain Link / 1); uld25 wipe 7.30%, 31 (— / 5); uld28 kill 8 (— / 3).
- B: uld2 wipe 24.24%, 31 (nova 2, skull, Brain Link 2 / 1); uld5 wipe 15.88%, 31 (nova 3, ray / 2); uld8 wipe 5.97%,
  30 (skull / 2); uld11 wipe 12.94%, 31 (nova 2, ray / 2); uld14 wipe 14.39%, 31 (nova 2, a pet / 1); uld17 wipe
  9.42%, 31 (nova / 3); uld20 wipe 21.34%, 31 (ray 2, skull 2 / 5); uld23 kill 7 (— / 1); uld26 wipe 12.24%, 31 (nova
  2, Brain Link / 2); uld29 wipe 23.55%, 31 (nova 3, ray 2, Brain Link 2 / 2).
- C: uld3 wipe in phase 2, 31 (nova 7, Corruptor 5, Suit of Armor 4, ray 3); uld6 wipe 15.01%, 32 (nova 3, ray 2,
  skull / 1); uld9 wipe 5.70%, 31 (— / 0); uld12 wipe 2.11%, 32 (nova / 3); uld15 wipe 7.98%, 32 (nova, skull / 3);
  uld18 wipe 13.76%, 32 (Sara, nova 2 / 4); uld21 kill 29 (ray / 4); uld24 wipe 15.36%, 31 (Influence, skull / 8);
  uld27 wipe 14.76%, 32 (nova / 2); uld30 kill 7 (— / 0).

**Verdict on r33 (hunter draggers press Deterrence): working, kept.** Hunters killed before the heal: 4 of 27 shots
(A 1 of 14, B 2 of 4, C 1 of 9) against window 55's 9 of 22 (A 4, B 2, C 3); Deterrence on 16 of 27 shots, no hunter
killed under it. No collapse opened on a hunter's death (window 55: 5); 9 heals reaching 5+ had a hunter's shot among
their drags, 6 of them after the first tank death. The four deaths: three shot with Deterrence cooling, spent 34-43 s
earlier (uld2 Uldyaj 11:13.957 and uld10 Uldeaj 9:40.344 outside a drag, uld18 Uldmak 9:25.447 on the beacon before),
each dead 2.7-3.0 s after the shot to a 36-42k swing. uld29 Uleeaj shot 9:54.892 into a Drain Life on another raider
(9:53.640, uncut 5 s): the mark turned at the channel's end, ran in and struck once at 9:59.516 from ~10 yd, 24.4k on
the hunter at 85%, before the 10 yd gate had opened for a tick (it turned at ~14 yd, 9:58.98). uld4 (+1.4 s, 16.6k)
and uld10 Uldeau 11:10.566 (+4.1 s, absorbed; pressed 0.9 s after the gate opened) took the first swing before their
press too; uld24 Uldsau's (+2.2 s, 12.4k) came after its mark's heal at +0.7 s, outside the drag. Valid draggers killed
before the heal 18 of 319 (window 55: 23 of 331).

**Stop rules.** Not polished: clean A 4, B 0, C 0 of 10. Not stuck: r32 picked the swap shed, r33 and r34 the hunter
drag.

**Picked: the phase 3 collapse, a plan question (Q7).** In window 55 a beacon heal opened 8 of 20 collapses; here 2
of 21. The first tank death now follows attrition on the pile (State, phase 3): uld15 C 10:55-11:04, the paladin
Uldjaa under 10 Guardians went 87% → 27% → 63% → dead while the bear Uldjab stood at 96-100% with one, its Growls
spent on loose and chained Guardians, and no swap came: the paladin crossed 50% for under a second. uld5, uld12, uld18
and uld26's holders fell from 76-94% to dead in 2.4-2.7 s. Swaps, by taker:
paladin 27, druid 29, DK 17 (the pile moved in 2), warrior 8. The pile is one by the user's choice, so splitting it is
Q7, not a fix.

**Second, small: hunter Deterrence timing and readiness** (bug: r33 intends the hunter to hold the mark through the
heal). `YoggSaronHunterDeterrenceMark` gated on 10 yd, the mark's own swing reach (`IsWithinMeleeRange`: both combat
reaches + 4/3 + leeway), so the press raced the first swing; it now gates on `mark->GetMeleeRange(bot)` +
`ULDUAR_YOGG_SARON_BEACON_DETERRENCE_LEAD` (10 yd, ~0.8 s of the run), still after the victim switch. Pressed at the
switch at worst, it lasts past a heal that comes ≤5 s after the shot. `YoggSaronBeaconDraggerOrder` puts a hunter
whose Deterrence is cooling at the mark (`GetSpellCooldownDelay` past the order's taunt window) after the ready
hunters, bears still last: 9 of 27 shots went out cooling. Same at 10 and 25, normal and hard mode; only bot hunters
drag. No shared code. Reader: `cooling at` on `draggers killed before the heal`, tested.

**Next window must show:** `yogg.dragdef` `deterrence` before the mark's first swing (hits on a hunter dragger
between the shot and the press: 2 of 16 here); `cooling at` under 9 of the shots where another hunter was ready;
hunters killed before the heal at most 2. Q7 open: phase 3 still ends on the pile.

**Seen, not picked.** Healer mana by +180 s and B's slow Yogg (State, differences 2-3). uld3 wiped in phase 2 again.
