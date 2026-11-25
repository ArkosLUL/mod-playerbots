# Polish log: Yogg-Saron (25-man, Freya only)

## State

**Setup.** Trace slug `yogg-saron`, raid `uld`, DC scenario `uld-yogg` (`DcTestDungeonRegistry.cpp:437-450`): drop at
(1866, −24), start (1896, −25, 332.3) 84 yd out, doors close 15 s after the pull. Keeper mask Freya only, written as
instance data by the user's decision, so every kill counts as the hard mode chosen. Reader
`tools/botobs/bosses/yogg_saron.py` (`--summary` is `--phases` and `--burn`; the room gate is `--room`), tests in
`tools/botobs/tests/test_botobs.py` (`YoggPhases`); rounds 1-31 in `history/yogg-saron.md`. Window 35 is the first
on the professions rosters, so trends across it compare unlike rosters. From window 53 the pools are `uld1`-`uld30`,
ten copies of each design (pool n is A, B or C by (n−1) mod 3); windows up to 52 had two per design, so their kill
counts swing by a third a pull.

**Fight model.**

- **Phase 1** (126-156 s). Clouds orbit at 15.3 / 20.9 / 27.4 / 41.4 / 48.4 / 54.1 yd at 2.0 yd/s (the reader since
  r22; the code and `yogg.cloudreach` still hold the old 11.6-60.8 at 3.0, Q1 step 2). The 21.5 yd station sits in
  reach of orbits 1-3. Bot tanks pull Guardians onto the stack (6.5 yd), one focus per instance, melee stand in it and
  eat every nova, the back line holds the station. Sara needs ~11 deaths inside 15 yd. A nova gap (6 s after any
  death), a chain rule, a non-tank AoE hold and a free low Guardian taking the focus back (r23) space the novas. What
  kills: one nova from full on a 21-24k bar at a 10% resist roll (enhancement shaman, rogues), two low Guardians side
  by side, the handover walk. Melee lost here shrink every brain team, the platform and the phase 3 drag pool.
- **Phase 2** (275-360 s). A portal wave every 80 s; the brain team (10, melee first, exactly one healer) clears an
  illusion room, then the Brain until Induce Madness, holding at 32% while a tentacle lives. Phase 3 opens mid-stun
  with 1-4 tentacles. DKs cast their first Army of the Dead here.
- **Phase 3** (Brain at 30%). With no Thorim no Immortal Guardian dies; one spawns every 10 s 38-48 yd from Yogg
  (41-65 yd from the melee spot) and leaves stasis at +4 s onto a fixed melee (the roster's first), then heal threat
  sends it to a healer at the melee spot, one swing at 100% killing one at +5-10 s unless a tank taunts it first.
  Ranged stop at 30% (the user's floor) and burn Yogg under 12% (r25). Shadow Beacon every 45 s marks 3 Guardians,
  dragged to lanes; at each heal both tanks spend their taunts returning the healed marks (tier 0), and the spawn
  that left stasis with it reaches the healers with every taunt cooling. A tank swap spends the taker's taunt and
  sheds the holder for 8 s. Tanks die +160-207 s in whatever the pile; a kill needs 12% by ~+145 s.

**Compositions on 90d00fe28 (window 54, ten pulls each, r31).** None meets the done rule (clean A 2, B 0, C 1).

| Design | Kills | Clean | 12% crossed (+s into phase 3) | First tank death after 12% | Never under 12% |
|---|---|---|---|---|---|
| A | uld4 3, uld10 2, uld22 21, uld28 14 | 2 | 128-173 | +34-59 s, 2 kills untouched | uld1, uld13, uld19 |
| B | uld29 17 | 0 | 135-179 | +6-60 s, median +24 | uld5, uld8, uld26 |
| C | uld18 2, uld21 12 | 1 | 131-159 | +3-50 s, median +37 | uld6 |

Kills over the last four builds (2 per design, then 10): 2, 4, 1, then 7 of 30.

**Composition differences.**

1. **A loses melee to phase 1 novas** (window 54: 24 of 34 nova deaths, 8 of 10 A pulls; B 5, C 5): its enhancement
   shaman (11, rezzed into it) and rogues die from full at a 10% resist with nothing pressed. Bars and resists look
   alike across designs (A 21.2-25.6k, B 21.2-25.3k, C 22.7-26.4k); cause not found. Two of A's three
   never-under-12% pulls lost 4-6 melee in phase 1. On windows 35-37 B lost more; unlike rosters.
2. **B's tanks (prot warrior + bear) are the weakest phase 3 pair**: two 30 yd single taunts; B crosses 12% latest and
   loses a tank soonest after it (window 54 +6.4, +8.3 in two pulls).
3. **B's and C's ranged deal less in phase 3** (window 51: B 78-82k/s, C 71-82k/s, A 97-104k/s). Not root-caused.

**Open failures, ranked (90d00fe28, 30 pulls).**

1. Phase 3 collapse: 715 Guardian melee deaths, nearly all after the first tank death; tank lifetime, not a
   mechanism of its own.
2. Raiders killed before the first tank death: 103 (A 33, B 33, C 37; healers 28, ranged 41, melee 34). Of 75 by a
   Guardian under 16 s old: 37 never tanked (23 healers), 38 after a taunt faded. Causes: a swap's shed (r32's
   pick, 26 raider deaths with the healed holder's taunt ready), taunts spent on beacon returns (Q6, 22 kills),
   both tanks out of taunts otherwise.
3. Phase 1 novas: 34 (A 24). Death Ray 18 in phase 2.
4. Draggers killed by their healed marks: ~13 melee 34-40 yd out on the lanes.

Leads, not picked: a tank holding nothing leaves the pile; Captured Mercenary Soldiers once at the ranged spot (uld5
window 52); a chain-held Guardian waiting on a lower one under the floor; the DK's Death Grip (Guardians are
grip-immune), the warrior's Challenging Shout and the bear's Challenging Roar held and never cast; a swap taker with
one taunt spends it on a deferral; draggers press their defensive ~10 s before the heal; a phase 3 tank chasing back
to its platform target; the other tank's chain taunt missing 14 fades with its taunt ready; uld8's three ranged to a
Corruptor at phase 3 start. Older leads: history, rounds 17-20.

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
- r25 phase 3 ranged drop the Guardians for Yogg under 12% (Q3): kept (window 54: ranged 0.94-0.99 on Yogg after).
- r26 at most living tanks − 1 bot tanks drag a beacon mark: fixed (window 54: 0 tanks dragging beacon 3 in 26 pulls).
- r28 no dragger whose pet or summon an unmarked Guardian is hitting: fixed.
- r29 a bot tank faces its pile: kept. r30 a drag taunt's `missed` verdict waits past a hidden Drain Life: kept.
- r31 bots hold Army of the Dead in phase 3: fixed, kept (window 54: none cast, held 10-31 a pull, no ghoul drop).
- r32 a shedding swap holder at 70%+ taunts a Guardian on a raider (`shed taunt` / `shed defense`): pending.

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
Guardians woken by the back line, the raid working the next Guardian while a low one waits out its gap.

**Open questions.**

- **Q5 (r30, unanswered, not to be built until answered): a beacon mark with no free dragger.** Only a bot with its
  taunt ready and no unmarked Guardian on it claims, so a tank holding the pile never drags. When draggers run out,
  or a taunt misses with no spare, the mark heals on the pile and both tanks die within 10 s (uld3 window 51, uld5
  window 49). (a) Leave it. (b) When a mark has no free dragger, the bot tank holding fewer Guardians drags it, its
  own in tow, within r26's one-tank limit. **Recommended: (b)**, only when no other bot can claim.
- **Q6 (r32, unanswered, not to be built until answered): beacon returns against the spawn that comes with them.**
  See round 32. (a) Leave it. (b) At a release, a bot tank returns a healed mark only while the other tank keeps a
  taunt ready, or a paladin returns with Righteous Defense on the dragger and keeps Hand of Reckoning; the second
  return waits for a taunt. (c) A Guardian on a healer ranks with the returns (tier 0). **Recommended: (b).**

## Round 32 (2026-11-25, window 54 on build 90d00fe28: round 31)

**Data.** Report `window54-yogg-saron.md` (30 pulls, `uld1`-`uld30`). On all 30 traces: `--phase3`, `--burn`,
`--novas --phases`, `postmortem.py` death lists; scratch reads of each raider killed before the first tank death
(the killer's age, tanked before or not, each tank's taunt state as it came in) and of each swap's shed against
Guardians on raiders, the last now the reader's `swap sheds`.

Deaths (pool: outcome, deaths; before phase 3 / phase 3 before the first tank death):

- A: uld1 wipe 18.75%, 33 (nova 4, ray, Squeeze / 1); uld4 kill 3 (nova / 2); uld7 wipe 7.89%, 32 (nova 3, ray,
  Brain Link / 3); uld10 kill 2 (— / 2); uld13 wipe 17.28%, 33 (nova 3, ray 3 / 6); uld16 wipe 1.85%, 33 (nova,
  ray 2 / 3); uld19 wipe 22.63%, 33 (nova 6 / 0, a tank dead +59 s); uld22 kill 21 (— / 9); uld25 wipe 4.25%, 33
  (nova 2, ray / 3); uld28 kill 14 (nova 4 / 4).
- B: uld2 wipe 7.86%, 30 (ray / 4); uld5 wipe 22.96%, 30 (Hand of Sacrifice, ray, Corruptor / 0, tank +83 s); uld8
  wipe 26.13%, 31 (nova, Sara's Blessing, skull 3, Zealot / 7, 3 to a Corruptor; phase 3 at 9:24); uld11 7.39%, 31
  (nova / 4); uld14 8.22%, 30 (nova, ray 2 / 2); uld17 4.25%, 30 (— / 3); uld20 2.68%, 31 (nova, ray / 3); uld23
  9.41%, 30 (nova / 3); uld26 13.07%, 30 (ray 2 / 2); uld29 kill 17 (— / 5).
- C: uld3 6.49%, 32 (Sara's Blessing / 5); uld6 13.04%, 32 (— / 8); uld9 8.45%, 32 (— / 3); uld12 3.76%, 32 (ray /
  1); uld15 4.63%, 31 (nova / 3); uld18 kill 2 (ray 2); uld21 kill 12 (nova 2 / 3); uld24 3.51%, 32 (— / 4); uld27
  11.39%, 30 (Sara's Blessing, nova 2 / 7); uld30 3.34%, 32 (Grim Reprisal / 3).

**Verdict on r31 (Army of the Dead held in phase 3): fixed, kept.** Every pull reads `Army of the Dead : none, held
10-31`. No 8+ jump onto the tanks came from ghouls (three of 7-9, uld7 / uld13 / uld24, are beacon returns and
collapses). Beacon 3 had no tank dragging in any of 26 pulls that reached it. First tank death after 12%: A +34-59 s
with two kills untouched (window 52 +24-27), C median +37 (was +6-7), B median +24 (window 52's one crossing +54,
the other pull lost a tank before 12%; B was +2 on window 51): no regression shown. Guardian deaths 23.8 a pull
(26.5). Tank deaths at +110-160 s: 4 of 30, none near a ghoul drop.

**Stop rules.** Not polished: clean A 2, B 0, C 1 of 10. Not stuck: r29-r31 picked facing, a drag verdict and the
ghouls; this round picks the swap shed, a mechanism no round picked.

**Picked: a shedding swap holder leaves Guardians on raiders untaunted.** 103 raiders died before the first tank
death, 75 to a Guardian under 16 s old: 37 never tanked (23 healers), 38 after a tank's taunt faded. A swap
(holder under 50% with 3+ Guardians) spends the taker's taunt on the take and sheds the holder for 8 s, in which
`ControlPhaseThree` skips the holder's whole loose loop (`UldActions_YoggSaron.cpp:2029-2037` before the fix). The
holder is healed back within a second or two (uld28: 31% at the 10:38.37 swap, 89% at 10:38.77), its taunt ready.
uld28 10:36.3: a spawn 65 yd out left stasis at 10:40.3 onto Uleday, took Uledae on heal threat at 10:41.3, walked
in and killed her at 10:45.2; Uledaa had spent Hand of Reckoning and Righteous Defense on the take, and Uledam
(DK) held Dark Command through its shed at 87-100% once the spawn was in reach. Same in uld21 9:18.6 and uld22
9:50.9. New `--phase3` `swap sheds`: 67 sheds before a tank death, 46 with a Guardian on a raider, outside a beacon
drag or its return, inside the healed holder's reach (70%+, taunt off cooldown), those Guardians then killing 26
raiders within 12 s of the swap (A 10, B 6, C 10; 13 healers, 8 melee, 5 ranged).

Bug, not a plan change: the deferral rule (user) puts a Guardian on a raider before the pile while the holder can
take it, and the shed was there to let a low holder drop the pile, not to leave a raider to a full-power swing.

**Fix.** `ControlPhaseThree`: a shedding holder at `ULDUAR_YOGG_SARON_TANK_SWAP_TAKER_PCT` (70) or over runs the loose
loop over Guardians on a non-tank player at tier 1 only (the deferral's set: never a drag return or a Distracting
Shot hold); a cast notes `yogg.tankhold` `shed taunt` / `shed defense`. Its area spells stay blocked, so the pile
stays with the taker. Same at 10 and 25, normal and hard mode; only a bot holder sheds, so a player changes nothing.
Reader: `swap sheds` (`shed_openings`, `drag_spans`, tested). Boss doc: the swap paragraph, the notes table, the trace note.

**Next window must show:** `shed taunt` / `shed defense` in `yogg.tankhold` on most pulls with sheds; `swap sheds`
raiders killed under half of window 54's 26 over 30 pulls, per composition (A 10, B 6, C 10); healers killed before
the first tank death under 28; no shedding holder dead within 10 s of a shed taunt more than once a window. Back it
out if holders start dying in their shed.

**Question.** Q6 (State): 22 of the 29 young-Guardian kills with every taunt cooling (11 healers, 14 pulls) came
within ~5 s of return taunts. Each heal lands 10 s after its mark and the marks come every 45 s, in step with the 10 s
spawns, so the spawn leaving stasis with the heal arrives while both tanks' taunts cool on the returns (uld30
10:04.0: Growl and Righteous Defense on returns, Hand of Reckoning on another; the 10:01.6 spawn killed Ulefad at
10:08.5). Returns first is a target order (draggers waited ~8 s and died before tier 0), so the user picks.

**Seen, not picked.** A's phase 1 nova deaths (State, difference 1). The other tank's chain missed 14 taunt fades
with its taunt ready (`YoggSaronTauntFadesShort` asks for the chainer within the holder's distance + 5 yd; uld22
7:52.9's DK stood 33.6 yd off against 20.5 + 5).
