# Polish log: Yogg-Saron (25-man, Freya only)

## State

**Setup.** Trace slug `yogg-saron`, raid `uld`, DC scenario `uld-yogg` (`DcTestDungeonRegistry.cpp:437-450`): drop at
(1866, −24), start (1896, −25, 332.3) 84 yd out, doors close 15 s after the pull. Keeper mask Freya only, written as
instance data by the user's decision, so every kill counts as the hard mode chosen. Reader
`tools/botobs/bosses/yogg_saron.py` (`--summary` is `--phases` and `--burn`; the room gate is `--room`), tests in
`tools/botobs/tests/test_botobs.py` (`YoggPhases`); rounds 1-30 in `history/yogg-saron.md`. Window 35 is the first
on the professions rosters (all eleven at 450, perks and profession enchants), so trends across window 35 and
earlier compare unlike rosters. From window 53 the pools are `uld1`-`uld30`, ten copies of each design (pool n is
A, B or C by (n−1) mod 3); windows up to 52 had two per design, so their kill counts swing by a third a pull.

**Fight model.**

- **Phase 1** (129-156 s). Clouds orbit at 15.3 / 20.9 / 27.4 / 41.4 / 48.4 / 54.1 yd at 2.0 yd/s (the reader since
  r22; the code and `yogg.cloudreach` still hold the old 11.6-60.8 at 3.0, Q1 step 2). The 21.5 yd station sits in
  reach of orbits 1-3 and wakes 4-6 of a phase 1's 12-17 Guardians. Bot tanks pull Guardians onto the stack (6.5 yd),
  one focus per instance, melee stand in it and eat every nova, the back line holds the station. Sara needs ~11 deaths
  inside 15 yd. A nova gap (6 s after any death, a Guardian under 30% is not killable), a chain rule, a non-tank AoE
  hold and a free low Guardian taking the focus back (r23) space the novas. What kills: two low Guardians side by
  side, one nova from full on a bar of 21.5-23.9k (enhancement shaman, rogues, a warrior), bars left at 62-70%, and
  Guardians piling up off the stack. The handover walk (Sara dead to the ring, 18 s) is where most phase 1 deaths
  land. Melee lost here shrink every brain team, the platform and the phase 3 drag pool.
- **Phase 2** (275-357 s). A portal wave every 80 s; the brain team (10, melee first, exactly one healer) clears an
  illusion room, then hits the Brain until Induce Madness at 60 s, holding at 32% while a tentacle lives and
  finishing at 8 s left whatever the platform holds. The platform never clears a wave (stock grows each cycle), so
  phase 3 opens mid-stun with 1-4 tentacles (Crusher 2.69M, Corruptor 0.81M). DKs cast their first Army of the Dead
  here (3:41-5:10 into the pull).
- **Phase 3** (Brain at 30%). With no Thorim no Immortal Guardian dies; one spawns every 10 s at ~40 yd from Yogg
  and leaves stasis at +4 s onto a fixed melee unless a taunt or hit comes first, then runs to its threat top, often
  a healer at the melee spot (one swing kills one, 25-75k). Ranged stop at 30% (the user's floor), so only tank,
  area and gaze-time melee damage takes a Guardian to Weakened. Phase 3 ranged rank a Crusher tier 0 (above
  Guardians). Shadow Beacon every 45 s marks 3 Guardians that are dragged to lanes (one tank, then DKs / paladins,
  hunters, bears); a mark nobody drags heals the tanks' pile and both tanks die in 5-12 s. Draggers die mid-drag,
  so the pool shrinks each beacon. Three things land at +135-185 s together: beacon 3, the 12% crossing (ranged burn
  Yogg from there, r25: 0.13-0.19%/s, ~60-90 s to the kill) and, until r31, a DK's second Army of the Dead dropping
  the 7-12 Guardians its ghouls held for 40 s. The race is then the tanks' life under 10-16 Guardians.

**Compositions on f306fd18b (window 52, one pull per pool, r30).** None meets the done rule.

| Design | Pools | Outcome: Yogg's end, deaths |
|---|---|---|
| A | uld1, uld4 | uld1 6.53%, 32; uld4 7.55%, 33 |
| B | uld2, uld5 | uld2 kill, 18; uld5 8.92%, 30 |
| C | uld3, uld6 | uld3 10.42%, 32; uld6 10.09%, 32 |

Phase 3 to 12%: A 139-141 s, B 140-176 s, C 149-184 s. First tank death after 12%: A +24-27 s, uld2 +54 s, uld5
−6 s (before it), C +6-7 s. Window 51 (r29, c9b718c29): kills uld1 A 2, uld4 A 4, uld2 B 6, uld6 C 11. Kills over the
last four builds 0, 2, 4, 1 of 6.

**Composition differences** (22 pulls on windows 35-37; designs per the roster table, 25-man fields 2 tanks, 4
healers, 19 DPS):

1. **B loses its melee in phase 1** more often (4 of 8 pulls lost 3-6 melee in one nova tick; C 1, A 1). No
   composition cause found.
2. **B's tanks (prot warrior + bear) are the weakest phase 3 pair**: two 30 yd single taunts, no Righteous Defense
   or Death Grip; fresh Guardians on a raider a median 1.5-2.1 s a pull (A 0.3-1.5, C 0.3-1.0); behind them 27-39%
   of the pile time (A 29-35%, C 26-31%). r24's Vigilance helps on its own target.
3. **B's and C's ranged deal less in phase 3** (window 51: B 78-82k/s, C 71-82k/s, A 97-104k/s). Not root-caused.
4. **C is closest** on older windows: its bear (Growl only) is the weak half.

**Open failures, ranked (f306fd18b, 6 pulls).**

1. Phase 3 Immortal Guardians, 159 in window 52 (77 in window 51), nearly all in the collapse after both tanks die.
   The ghoul drop (r31's pick): first tank death within 25 s of it in uld1, uld4, uld5, uld6; uld6 and uld4 also
   took beacon 3's heal on the pile (11 and 5 Guardians reached) as the drop landed.
2. Healers killed before the collapse: 6 in window 52 (1 in window 51), five by a fresh Guardian no tank held,
   spawned 39-56 yd from the tanks at the pile, first victim a fixed melee, then the healer by heal threat, one
   swing at 100%.
3. Draggers killed by their marks and taunts that don't take (window 52: 12 `missed`, a hand-off to a hunter 5 s
   late in uld6 left beacon 3's mark 13 yd from the pile).
4. Phase 1: novas 5 (uld3's enhancement shaman three times through rezzes), Death Ray 3 in phase 2.

Leads, not picked: a tank holding nothing leaves the pile in phase 3 (uld1: Uldxam to a Sanity Well, Uldxaa to a
drag stage) and a fresh Guardian walks to the healers untaunted; Captured Mercenary Soldiers (Thorim's arena
adds, Barbed Shot, Wing Clip) fought at the ranged spot in uld5 phase 3 and killed 2 (origin unknown, once); a
chain-held Guardian on the stack waits on a lower one parked under the 35% floor while both bleed (window 37); the
DK tank's Death Grip, the warrior's Challenging Shout and the bear's Challenging Roar are held by the phase 3 taunt
hold and never cast by the control; a swap taker with one taunt (warrior, bear) spends it on a deferral and takes
the pile 8 s later; draggers press their own defensive at the taunt, ~10 s before the heal (12 of 26 presses on
windows 49-51); a phase 3 tank keeps its platform target and chases back to it (uld5 window 49); r29 retargets for
facing only while every lead is past 1.5. Older leads: history, rounds 17-20.

**Fixes in place.**

- Fixed or working: r1 bot-led raid walks in; r2 Brain melee spot; r3 Crusher area hold (r15, r20 add more); r4
  phase 3 class taunt hold; r5 ranged DoTs on Yogg, r8 Flame Shock (user); r6 nova ladder counts down; r7 Guardians
  by centre, pulled onto the stack; r8 spent portal clicks; r9 exit cast hold; r10 one healer per brain team; r11
  body detour held on a portal spot.
- r12 stage wait, join within 40 yd (user): fixed; reprisal heal first (user): fires. r13 sight regroup, casts cut
  under a Death Ray: fixed. r14 exit lead 1.2× (user): kept.
- r16 a bot tank breaks Diminish Power (user (b)): kept, 0-2 Crushes on a breaking tank a window, none lethal.
- r17 chain taunt at stasis end: fixed. Burst on phase 3 adds (shared `BurstCooldowns`): fixed on its own check.
- r18 swap deferral for a Guardian on a raider (user): kept; tank deaths within 10 s of one: 1 in window 52.
  Phase 3 melee held at the spot: fixed.
- r19 back-line dodges stay outside the band: fixed (0 inside, 0 back-line nova hits in windows 29-37).
- r20 AoE hold by `HitsNeighbours`, tank's stack attack killable first: fixed on its target for non-tanks.
- r21 tanks keep their area threat under the phase 1 and leftover hold: fixed (turns 2.5 a minute, Dark Volley 0).
- r22 reader on the measured orbits and the station's cost per orbit (Q1 step 1): reader.
- r22 Diminish Power break once that Crusher's stack is carried below (Q2): kept (window 35).
- r23 a free low Guardian takes the phase 1 focus back outside the handover too: kept (window 37).
- r24 a warrior tank keeps Vigilance on the other tank in phase 3: kept (window 39).
- r25 phase 3 ranged drop the Guardians for Yogg under 12% (Q3): kept (window 52: ranged 0.69-0.98 on Yogg after
  it).
- r26 at most living tanks − 1 bot tanks drag a beacon mark: fixed (window 52: every tank dragging 0 of 22 marks).
- r28 no dragger whose pet or summon an unmarked Guardian is hitting: fixed (pets held 0 marks in windows 49-52).
- r29 a bot tank faces its pile (`yogg-saron tank pile facing`): kept (window 52: behind 31/32% A, 33/29% B,
  28/29% C out of / in gazes, window 51 30/32%).
- r30 a drag taunt's `missed` verdict waits 1 s past a Drain Life that hid the switch: fixed, kept (window 52: 0 of
  12 verdicts with the mark on its dragger within 1 s, window 51 2 of 6).
- r31 bots hold Army of the Dead in phase 3 (`yogg-saron phase 3 army hold`): pending.

**Tried and rejected.**

- User declined: a beacon-healed Guardian left alone (r3), phase 3 ranged on the lowest Crusher only (r7), a
  ranged-first brain team (r8).
- Round 9's join of any live tentacle: joiners ended 53-85 yd out; narrowed in r12. A low-mana healer sent last
  (r13): withdrawn in r15, no case seen.
- Melee stepping out of the phase 1 nova (findings doc): late on 44 of 74, woke Guardians.
- Holding the tanks' area damage in the phase 1 hold (r20): Guardians on the stack turned off a tank 5.7 a minute,
  was 2.7-3.4; backed out for tanks in r21.
- Hunters Misdirecting fresh Guardians onto a tank (r27, Q4, one window): backed out in r28; 10 of 43 shots inside
  the stasis, misdirected ones on a raider as often as the rest, 4 raiders killed by them.

**User answers in force.** Keepers: Freya only. Phase 3: no leave-alone for healed Guardians; ranged take Guardians
to 30% and keep DoTs (Flame Shock included) on Yogg; a bot tank taunts a fresh Guardian on a non-tank before a swap
while the holder is over 35%. Phase 2 goal: start phase 3 with at most one Crusher. Brain team melee first, exactly
one healer; a finished bot waits at the stage unless a live tentacle stands within 40 yd of it; the room healer heals
a reprisal-held bot first; exit lead 1.2×; the swap deferral covers any Guardian on a raider, fresh or slipped (judged
by tank deaths within 10 s of a deferral). Diminish Power: a bot tank breaks a Crusher's channel once bots carrying
its stack are below, without waiting for the rest of the team (Q2, 2026-11-24). Cloud geometry (Q1, 2026-11-24):
re-derive phase 1 positions from the measured orbits, one navprobed position change per round, the melee core first,
picked only when it ranks first. Phase 3 burn (Q3, 2026-11-25, built in r25): once Yogg is under 12%, ranged leave
the Guardians and put everything on him; judged by Yogg's end and the time from 12% to the tank deaths. Healers
hold the phase 3 melee spot at a known cost (boss doc). Left alone by choice: the shaman's Reincarnation onto the
stack, late Guardians woken by the back line, the raid working the next Guardian while a low one waits out its gap.

**Open questions.**

- **Q5 (r30, unanswered, not to be built until answered): a beacon mark with no free dragger.** Only a bot with its
  taunt ready and no unmarked Guardian on it claims, so a tank holding the pile never drags. When draggers run out,
  or a taunt misses with no spare, the mark heals on the pile: uld3 (window 51: two draggers for three marks, the
  bear's Growl missed) and uld5 (window 49: three for three, a Dark Command missed) each lost both tanks within 10 s
  of that heal and wiped at 16-21%. (a) Leave it. (b) When a mark has no free dragger, the bot tank holding fewer
  Guardians drags it, its own Guardians in tow, still within r26's one-tank limit: the heal then reaches its few
  Guardians and spares the main pile and the other tank, who holds every fresh spawn alone for ~15 s.
  **Recommended: (b)**, only when no other bot can claim.

## Round 31 (2026-11-25, window 52 on build f306fd18b: round 30)

**Data.** Reports `window52-yogg-saron.md`, `window51-yogg-saron.md`. Window 52 traces `603_7…1795621931`,
`603_10…1795622295`, `603_8…1795621963`, `603_11…1795622377`, `603_9…1795622163`, `603_12…1795622417` (uld1, uld4,
uld2, uld5, uld3, uld6) with `--phase3`, `--burn`, `--facing`; window 51's six with `--phase3`, `--burn`;
`postmortem.py --death` on every healer death; scratch reads of Guardians on ghouls and each pre-collapse killer's
victims.

Deaths by mechanic (phase 1 / 2 / 3):

- uld1 (A) wipe 6.53%: — / Death Ray 1 / Guardian 30 (2 healers to fresh ones first), script kill 1.
- uld4 (A) wipe 7.55%: nova 1 / Death Ray 1, Grim Reprisal 1 / Guardian 30.
- uld2 (B) kill: — / Death Ray 1 / Guardian 16, gaze 1 (tanks 11:15-11:18, the kill 11:24).
- uld5 (B) wipe 8.92%: — / — / Guardian 27, Captured Mercenary Soldier 3.
- uld3 (C) wipe 10.42%: nova 3 (one enhancement shaman, rezzed twice) / Brain Link 1, Squeeze 1 / Guardian 26,
  gaze 1.
- uld6 (C) wipe 10.09%: nova 1 / skull gaze 1 / Guardian 30.

**Verdict on r30 (a `missed` verdict waits out a hidden Drain Life): fixed, kept, not the cause of the drop.**
`missed taunts` (verdicts / mark on its dragger within 1 s / at a Drain Life's end): A uld1 2/0/0, uld4 0; B uld2
2/0/0, uld5 1/0/0; C uld3 5/0/1, uld6 2/0/0; window 51 had 2 of 6 on the dragger. The new condition is the old one
(`UldEncounter_YoggSaron.cpp:1711-1720`) plus a ≤1 s wait after a hidden channel, so it only delays a verdict, never
adds one: the misses' rise (6 → 12) is taunts that didn't take. Every mark had a claim. The drop sits in the tanks'
life after 12% (first tank death A +24-27 s, was none; uld2 +54, was +65; C +6-7, uld6 was +69), outside the drag
code; window 51's four kills are the top of a 0 / 2 / 4 / 1 series. r29 held: behind share out of / in gazes A
31/32%, B 33/29%, C 28/29%.

**Stop rules.** Not polished: no composition has a clean kill on f306fd18b (uld2 B 18 deaths). Not stuck: phase 3
Guardians lead, but r31 picks a mechanism no round picked (the ghoul drop, a lead since r28).

**Picked: Army of the Dead's ghouls drop their Guardians on the tanks together.** A DK casts its first Army in
phase 2 (3:41-5:10 into the pull) and the second ~6 min later, +108-121 s into phase 3 in 9 of 11 phase 3s on
windows 51-52 (+195-203 s in the other two). New `--phase3` line `Army of the Dead` (all 11):

| Pull | Cast | On ghouls up to | Last off them | Beacon 3 heal | 12% | Tanks after, 10 s | First tank death |
|---|---|---|---|---|---|---|---|
| w52 uld1 A | +121 s | 12 | 10:51.4 | 10:38.2 | 10:29.4 | 1 → 14 | 10:55.9 |
| w52 uld4 A | +108 | 11 | 10:37.0 | 10:39.6 | 10:32.4 | 1 → 14 | 10:56.3 |
| w52 uld2 B | +117 | 8 | 10:41.4 | 10:28.6 | 10:21.5 | 3 → 12 | 11:15.3 |
| w52 uld5 B | +115 | 8 | 10:45.5 | 10:35.7 | 11:05.2 | 4 → 12 | 10:59.1 |
| w52 uld3 C | +113 | 11 | 10:53.4 | 10:44.1 | 11:19.7 | 4 → 14 | 11:27.1 |
| w52 uld6 C | +110 | 7 | 10:37.5 | 10:36.6 | 10:35.7 | 6 → 16 | 10:41.3 |
| w51 uld1 A | +113 | 8 | 10:35.5 | 10:35.2 | 10:25.0 | 1 → 12 | none (kill) |
| w51 uld5 B | +115 | 8 | 10:30.7 | 10:35.3 | 11:11.7 | 0 → 10 | 11:13.8 |
| w51 uld6 C | +121 | 7 | 10:43.6 | 10:40.9 | 10:23.7 | 3 → 13 | 11:33.1 |

w51 uld2 (+195 s) dropped 13 at 11:43.8 and lost Uldyaa at 11:49 (kill 12:01); w51 uld4 (+203 s) was a kill 1 s
after its drop. In the nine early drops the release falls within 14 s of beacon 3's heal and from 41 s before to
22 s after the 12% crossing; 4 of 9 lost their first tank within 25 s of it (5 of 11 with the late two). How it
kills:

- uld4: the ghouls held the pile, so the paladin tank Ulduaa held nothing, claimed the north mark (Hand of
  Reckoning 10:29.1, its Drain Life ran 5 s uncut); the drop at 10:37.0 put Guardians back on him at the lane, the
  heal at 10:39.6 reached 5 of them (9-31% → 40-71%), both tanks died 10:56-10:58.
- uld6: the drop (10:32.7-10:37.5) and beacon 3 together; the first dragger's Dark Command didn't take
  (10:26.3), the hunter who shot it 5 s later died at 10:33.6, the second hunter took it 2.4 s before the heal
  13 yd from the pile: 11 Guardians healed, tanks dead +4.8 / +12.4 s.
- uld1: with the pile on ghouls, Uldxam walked to a Sanity Well (10:21.4) and Uldxaa to the north drag stage
  (10:23.2); a fresh Guardian from (1942.7, −15.3), 53 yd from the nearer tank, went Uldxay → Uldxad → Uldxae and
  one-shot Uldxae at 100% (40.4k, 10:28.0) with no tank taunt; the drop at 10:51.4 put 14 on the tanks and
  Uldxaa died 4.5 s later.

Cause: the strategy keeps every Guardian on the two tanks and works them there; the ghouls are an untracked third
holder whose 40 s ends, by the cooldown's arithmetic, on top of beacon 3 and the burn. A bug of the same kind as
r28 (a summon taking Guardians off the pile) and the Crusher pet-spell hold, not a plan change: no tank, target,
position or assignment moves.

**Fix.** `UldDefinition_YoggSaron.cpp`: `yogg-saron phase 3 army hold`, `Role::Any`, `YoggSaronInPhase3`, blocks
`army of the dead`. Phase 2's cast and every other summon stay. Reader `--phase3`: `Army of the Dead` (casts, peak
on the ghouls by `ghoul_hold`, tested, the tanks' count at the last sample and their most in 10 s, tank deaths in 25
s, the hold's veto count). Boss doc: the hold's bullet, the claims sentence, the trace note. Same code at 10 and
25, normal and hard mode; a human DK keeps his own button. No shared code.

**Next window must show:**

- `Army of the Dead : none, held N` on every pull with a living DK in phase 3 (N > 0 where one's cooldown came
  back), and no jump of 8+ Guardians onto the tanks inside 10 s in `Guardians per tank`.
- Beacon 3 without a tank dragging in A (window 52: uld1 and uld4 had one), and its heal reaching fewer of the
  pile than window 52's 11 / 5.
- First tank death after 12% later than window 52's per composition (A +24-27 s, B +54 s, C +6-7 s), judged per
  composition over the ten pulls each; Guardian deaths under window 52's 26.5 a pull. Back the hold out if the
  tanks die earlier between +110 and +160 s with the pile they now keep.

**Question.** Q5 stands (State).

**Seen, not picked.** Five of window 52's six pre-collapse healer deaths: fresh Guardians spawned 39-56 yd from the
tanks, first victim a fixed melee (Uldxay, Uldvay, Uldzax, Uldway), then a healer by heal threat, one swing at
100% (25-75k) before any tank taunt reached it (open failure 2). uld5's Captured Mercenary Soldiers (State).
