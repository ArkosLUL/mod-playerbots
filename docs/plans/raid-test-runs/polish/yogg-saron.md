# Polish log: Yogg-Saron (25-man, Freya only)

## State

**Setup.** Trace slug `yogg-saron`, raid `uld`, DC scenario `uld-yogg` (`DcTestDungeonRegistry.cpp:437-450`): drop at
(1866, −24), start (1896, −25, 332.3) 84 yd out, doors close 15 s after the pull. Keeper mask Freya only, written as
instance data by the user's decision, so every kill counts as the hard mode chosen. Reader
`tools/botobs/bosses/yogg_saron.py` (`--summary` is `--phases` and `--burn`; the room gate is `--room`), tests in
`tools/botobs/tests/test_botobs.py` (`YoggPhases`); rounds 1-32 in `history/yogg-saron.md`. Window 35 is the first
on the professions rosters, so trends across it compare unlike rosters. From window 53 the pools are `uld1`-`uld30`,
ten copies of each design (pool n is A, B or C by (n−1) mod 3); windows up to 52 had two per design, so their kill
counts swing by a third a pull. Window 55 is the first build after the boss folder refactor (`2676bc65a`):
`batch.py --split-at 2676bc65a` moved no metric against window 54 and no `yogg.*` probe went silent.

**Fight model.**

- **Phase 1** (126-156 s). Clouds orbit at 15.3 / 20.9 / 27.4 / 41.4 / 48.4 / 54.1 yd at 2.0 yd/s (the reader since
  r22; the code and `yogg.cloudreach` still hold the old 11.6-60.8 at 3.0, Q1 step 2). The 21.5 yd station sits in
  reach of orbits 1-3. Bot tanks pull Guardians onto the stack (6.5 yd), one focus per instance, melee stand in it and
  eat every nova, the back line holds the station. Sara needs ~11 deaths inside 15 yd. A nova gap (6 s after any
  death), a chain rule, a non-tank AoE hold and a free low Guardian taking the focus back (r23) space the novas. What
  kills: one nova from full on a 21-24k bar at a 10% resist roll (enhancement shaman, rogues), two low Guardians side
  by side, a third nova 6-9 s after two others before the healers top the melee up (uld3 window 55: five at once),
  the handover walk. Melee lost here shrink every brain team, the platform and the phase 3 drag pool.
- **Phase 2** (275-360 s). A portal wave every 80 s; the brain team (10, melee first, exactly one healer) clears an
  illusion room, then the Brain until Induce Madness, holding at 32% while a tentacle lives. Phase 3 opens mid-stun
  with 1-4 tentacles. DKs cast their first Army of the Dead here.
- **Phase 3** (Brain at 30%). With no Thorim no Immortal Guardian dies; one spawns every 10 s 38-48 yd from Yogg
  (41-65 yd from the melee spot) and leaves stasis at +4 s onto a fixed melee (the roster's first), then heal threat
  sends it to a healer at the melee spot, one swing at 100% killing one at +5-10 s unless a tank taunts it first.
  Ranged stop at 30% (the user's floor) and burn Yogg under 12% (r25). Shadow Beacon every 45 s marks 3 Guardians,
  dragged to lanes; a mark runs ~12 yd/s and hits a dragger for 15-40k, and a dragger it kills before the heal
  sends it back into the pile, where the heal resets 5-11 Guardians and both tanks die within ~18 s. At each heal
  both tanks spend their taunts returning the healed marks. A tank swap spends the taker's taunt and sheds the
  holder for 8 s. A priest healer is at 0-10% mana by +180 s in 10 pulls. A kill needs 12% by ~+145 s;
  from 12% Yogg falls 0.13-0.19%/s, so the tanks must last ~65 s more.

**Compositions on 2676bc65a (window 55, ten pulls each, r32).** None meets the done rule (clean A 3, B 2, C 1).

| Design | Kills | Clean | 12% crossed (+s into phase 3) | First tank death after 12% | Never under 12% |
|---|---|---|---|---|---|
| A | uld4 5, uld7 7, uld13 2, uld22 1 | 3 | 114-166 | +18-59 s, median +36; 3 kills untouched | uld16 |
| B | uld2 4, uld8 5, uld20 24 | 2 | 134-183 | +16-69 s, median +53; uld14 lost both before | uld5, uld11, uld26, uld29 |
| C | uld9 7, uld15 2, uld21 7 | 1 | 119-151 | +37-64 s, median +45; uld15 untouched | uld6, uld18 (uld3 wiped in phase 2) |

Kills over the last four builds (6, 6, 30, 30 pulls): 4, 1, 7, 10. Eleven wipes ended with Yogg at 1.8-5.5%.

**Composition differences.**

1. **Phase 1 novas follow no design across builds**: window 54 A 24 / B 5 / C 5, window 55 A 16 / B 8 / C 20 (uld3
   alone 9). Bars and resists look alike across designs (A 21.2-25.6k, B 21.2-25.3k, C 22.7-26.4k).
2. **B's tanks (prot warrior + bear) are the weakest phase 3 pair**: two 30 yd single taunts; B crosses 12% latest
   (4 of 10 never in window 55).
3. **B's and C's ranged deal less in phase 3** (window 51: B 78-82k/s, C 71-82k/s, A 97-104k/s). Not root-caused.

**Open failures, ranked (2676bc65a, 30 pulls).**

1. Phase 3 collapse: 567 Guardian melee deaths (18.9 a pull, window 54 23.8), most after the first tank death. Its
   trigger in 8 of 20 wipes (uld5, uld6, uld11, uld16, uld18, uld24, uld25, uld29): a beacon heal reaching 5-11
   pile Guardians, both tanks dead within 18 s; in 7 a dragger had died before its mark's heal.
2. Draggers dead before their mark's heal: 23 of 331 drag taunts (A 9, B 6, C 8); hunters 9 of 22 shots
   (r33's pick), paladins and DKs 14, their own button often spent on an earlier beacon.
3. Raiders killed in phase 3 before the first tank death: 76 (A 24, B 30, C 22; healers 15; window 54 103).
4. Phase 1 novas: 44 (A 16, B 8, C 20). Death Ray 15 in phase 2.

Leads, not picked: an uncut Drain Life holding a mark beside the pile (uld11 10:32, 4.8-5.0 s); a late re-claim
(≤3 s left) pulling a freed mark to a bot at the pile (uld16, uld25, uld8; uld29 by a tank's taunt); a phase 2
leftover Corruptor at 100% healed by every beacon (uld28); healer mana at +180 s; a tank holding nothing leaves the
pile; a chain-held Guardian waiting on a lower one under the floor; the warrior's Challenging Shout and the bear's
Challenging Roar never cast; a swap taker with one taunt spends it on a deferral; the other tank's chain taunt
missing fades with its taunt ready (`YoggSaronTauntFadesShort`: chainer within the holder's distance + 5 yd). Older
leads: history, rounds 17-20.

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
- r25 phase 3 ranged drop the Guardians for Yogg under 12% (Q3): kept (window 55: ranged 0.94-0.99 on Yogg after).
- r26 at most living tanks − 1 bot tanks drag a beacon mark: fixed.
- r28 no dragger whose pet or summon an unmarked Guardian is hitting: fixed.
- r29 a bot tank faces its pile: kept. r30 a drag taunt's `missed` verdict waits past a hidden Drain Life: kept.
- r31 bots hold Army of the Dead in phase 3: fixed, kept.
- r32 a shedding swap holder at 70%+ taunts a Guardian on a raider (`shed taunt` / `shed defense`): fixed (window
  55: swap-shed raider kills 26 → 5; 2 holders dead within 10 s of 35 shed casts, both in a collapse): kept.
- r33 a hunter dragger presses Deterrence once its shot holds the mark within 10 yd, and stands facing it (Yogg
  kept out of its front in a gaze where a heading allows): pending.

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
while the holder is over 35%. Phase 2 goal: start phase 3 with at most one Crusher. Brain team melee first, exactly
one healer; a finished bot waits at the stage unless a live tentacle stands within 40 yd of it; the room healer heals
a reprisal-held bot first; exit lead 1.2×; the swap deferral covers any Guardian on a raider. Diminish Power: a bot
tank breaks a Crusher's channel once bots carrying its stack are below (Q2). Cloud geometry (Q1): re-derive phase 1
positions from the measured orbits, one navprobed position change per round, the melee core first, picked only
when it ranks first. Phase 3 burn (Q3, built in r25): under 12% the ranged leave the Guardians for Yogg. Healers hold
the phase 3 melee spot at a known cost. Left alone by choice: the shaman's Reincarnation onto the stack, late
Guardians woken by the back line, the raid working the next Guardian while a low one waits out its gap. Q5 (a mark
with no free dragger) and Q6 (beacon returns against the spawn with them) dropped as overtaken by the refactor:
ask again only if a window shows them anew (window 55: a mark nobody taunted 8 of 306, reaching at most 2 others;
raiders killed before the first tank death down to 76).

**Open questions.** None.

## Round 33 (2026-11-26, window 55 on build 2676bc65a: round 32, first build after the boss folder refactor)

**Data.** Report `window55-yogg-saron.md` (30 pulls, `uld1`-`uld30`). On all 30 traces: `--phase3`, `--burn`,
`--novas --fervor`, `--phases`, `postmortem.py` death lists; `batch.py --split-at 2676bc65a` over windows 54-55;
`yogg.*` note counts per pull against window 54; scratch reads of each beacon's drag taunts, the draggers' deaths
before the heal and the hunters' Deterrence, now the reader's `draggers killed before the heal`.

Deaths (pool: outcome, deaths; before phase 3 / phase 3 before the first tank death):

- A: uld1 wipe 3.81%, 32 (nova / 2); uld4 kill 5 (nova 2 / 2); uld7 kill 7 (nova 2 / 5); uld10 wipe 5.43%, 33
  (nova 3, Crush, ray / 2); uld13 kill 2 (nova / 1); uld16 wipe 17.38%, 33 (nova 5, Squeeze, ray / 2); uld19 wipe
  3.34%, 30 (— / 0); uld22 kill 1 (— / 1); uld25 wipe 5.00%, 30 (nova, Brain Link / 7); uld28 wipe 4.31%, 29 (nova
  / 2).
- B: uld2 kill 4 (— / 2); uld5 wipe 14.28%, 30 (— / 11); uld8 kill 5 (ray / 3); uld11 wipe 14.45%, 30 (Crush, ray
  3, skull / 3); uld14 wipe 11.88%, 31 (Sara's Blessing / 3); uld17 wipe 5.02%, 30 (— / 1); uld20 kill 24 (nova /
  1); uld23 wipe 3.61%, 29 (nova 2 / 3); uld26 wipe 14.83%, 30 (ray 3 / 1); uld29 wipe 28.56%, 30 (nova 5, Squeeze
  2, ray 2, Corruptor 2 / 2).
- C: uld3 wipe in phase 2 at 7:14, 31 (nova 9, then Squeeze 6, Dark Volley 4, Corruptor 5, illusion rooms);
  uld6 wipe 21.74%, 32 (nova 2, Crush 2, Corruptor / 4); uld9 kill 7 (skull 2 / 0); uld12 wipe 2.83%, 32 (— / 2);
  uld15 kill 2 (nova / 1); uld18 wipe 12.13%, 30 (nova 3, ray / 4); uld21 kill 7 (nova 2, ray / 3); uld24 wipe
  1.80%, 32 (— / 3); uld27 wipe 5.11%, 32 (nova 3 / 4); uld30 wipe 2.14%, 30 (nova, ray / 1).

**Refactor.** No regression read: `batch.py --split-at 2676bc65a` moved no metric (every range overlaps), every
`yogg.*` key still fires at window 54's rate within noise (`brainteam` / `portalslot` notes 237 → 171 a pull, the
widest drop), nova cooldowns press as before (`novadef` 8.3 → 8.7, `novaext` 2.9 → 3.0,
`novaraid` 2.1 → 2.2). Kills 7 → 10, clean 3 → 6, Guardian deaths 23.8 → 18.9 a pull.

**Verdict on r32 (a shedding holder taunts a Guardian on a raider): fixed, kept.** `swap sheds` raiders killed:
5 (A 0, B 1, C 4) against window 54's 26 (A 10, B 6, C 10); 35 shed casts (A 14, B 14, C 7) over 18 pulls. Two
holders died within 10 s of one (uld20 Uldoaa 10:08.6, uld10 Uldeaa 11:25.5), both inside a beacon collapse, not
in the shed. Raiders killed before the first tank death 103 → 76, healers 28 → 15.

**Stop rules.** Not polished: clean A 3, B 2, C 1 of 10. Not stuck: r30-r32 picked a drag verdict, the ghouls and
the swap shed; this round picks the hunters' drag deaths, a mechanism no round picked.

**Picked: hunter draggers dead before their mark's heal.** 8 of 20 wipes opened with a beacon heal reaching
5-11 pile Guardians and both tanks dead within 18 s; in 7 a dragger had died first, and in 5 of those
(uld6, uld16, uld18, uld25, uld29) a hunter. Hunters were killed before the heal on 9 of 22 Distracting Shots,
0.3-3.5 s after the shot, with Deterrence ready on 19 of the 22 and pressed on none.

uld6 10:05.810: Uldwak shoots the mark (…707) from its north-east spot (2017.0, 5.3) with 5.2 s left; the mark
leaves the pile at 10:06.76 and covers 26 yd in 2.2 s (~12 yd/s), Uldwak goes 83% → 60% → dead at 10:09.17; the
mark is back on Uldwaa at the pile by 10:11.5 and the heal at 10:11.05 reaches 7 others; Uldwab dies +6.2 s,
Uldwaa +8.3 s. uld16 9:53.889: Uldkaj's shot, Uldkaj dead 9:57.270, Uldkah (DK, at the pile after a missed taunt)
claims and taunts the freed mark 2.0 s before the heal: 7 reached, tanks dead +11.2 / +17.7 s. uld29 9:02.341:
Uleeau's shot, Uleeau dead 9:05.219, the tank Uleeaa's Taunt takes it 47 ms later: tanks dead +5.6 / +6.6 s.

Cause: `yogg-saron beacon hunter hold` blocks Deterrence for the whole drag (`YoggSaronDefinition.cpp:217-218`), on
the reading that it "undoes the pull". It doesn't: 19263's pacify (aura 25) only sets `UNIT_FLAG_PACIFIED`
(`AttackStop` commented out, `HandleAuraModPacify`), so the Guardian's Distracting Shot taunt holds; it only blocks
casting the shot (20736 `PreventionType` 2). Deterrence is 100% parry from the front (`RollMeleeOutcomeAgainst`
needs `HasInArc(M_PI)` and no cast) and 100% deflect for 5 s, which covers a mark that arrives ~2.5 s after a shot
made with ≤5 s left. `NextPhysicalDefensive` has no hunter row, so `yogg.dragdef` never fires for one. A bug: the
drag intends the hunter to hold the mark through the heal.

**Fix.** `YoggSaronHunterDeterrenceMark` (Beacon job): a hunter whose claimed mark carries its Distracting Shot,
targets it and stands within 10 yd (`…_BEACON_DETERRENCE_REACH`), Deterrence castable. `yogg-saron beacon defensive`
turns it to the mark and casts 19263 by id (`yogg.dragdef` `deterrence`); `HunterDrag` then holds it in place facing
the mark instead of walking. The class `deterrence` stays held, so it still can't go up before the shot. Same at 10
and 25, normal and hard mode; only bot hunters drag, a player changes nothing. No shared code. Reader `--phase3`:
`draggers killed before the heal` (`dragger_deaths`, tested; window 55 23 of 331, hunters 9 of 22, Deterrence 0).
Boss doc: the hunter bullet, the trace note. Review: facing the mark puts Yogg in the gaze arc at every hunter
spot (pile 17-32° off Yogg; window 55's dragging hunters took 64164 ticks of 4.5-5.3k), so during a gaze
`YoggSaronHunterDeterrenceHeading` keeps the mark within 80° and Yogg 100°+ off where a heading allows.

**Next window must show:** `yogg.dragdef` `deterrence` on most hunter shots; hunters killed before the heal at most
3 of the window's shots (window 55: 9 of 22), per composition (A 4, B 2, C 3); fewer beacon heals reaching 5+ pile
Guardians after a hunter shot (window 55: 5). Back it out if hunters die anyway under Deterrence (parried swings
absent, i.e. facing fails).

**Seen, not picked.** Paladin and DK draggers killed before the heal (14), then a late re-claim pulling the freed
mark to a bot at the pile (Leads). uld11 10:32: two marks' Drain Life ran 4.8 and 5.0 s uncut and one healed 9.3
yd from the pile (11 reached). uld3's phase 1: novas at 1:24.7, 1:33.4 and 1:39.7 killed five melee at 58-60%.
