# Polish log: Yogg-Saron (25-man, Freya only)

## State

**Setup.** Trace slug `yogg-saron`, raid `uld`, DC scenario `uld-yogg`: drop at (1866, −24), start (1896, −25) 84 yd
out, doors close 15 s after the pull. Keeper mask Freya only by the user's decision, so every kill counts as the hard
mode chosen. Reader `tools/botobs/bosses/yogg_saron.py` (`--summary` is `--phases` and `--burn`; `--cycles` (r57) and the
rest per `--help`), tests `tools/botobs/tests/test_botobs.py` (`YoggPhases`), native tests
`tools/nativetest/yogg_*_test.cpp`; rounds 1-56 in `history/yogg-saron.md`. Traces: pet guids carry tag 2
(`guid >> 32`), guardians and totems 1; a pet's `cast` rows are the only sign it attacks; `dmg` rows are damage on the
roster only, so who hit a creature reads off the bots' snapshot targets; creature auras are not recorded.

**Fight model.**

- **Phase 1** (113-156 s). Clouds orbit at 15.3 / 20.9 / 27.4 / 41.4 / 48.4 / 54.1 yd at 2.0 yd/s (the reader since
  r22; the code and `yogg.cloudreach` still hold the old 11.6-60.8 at 3.0, Q1 step 2). Bot tanks pull Guardians onto
  the stack (6.5 yd), one focus per instance, melee stand in it and eat every nova, the back line holds the 21.5 yd
  station. Sara needs ~11 deaths inside 15 yd. A nova gap (6 s after any death), a chain rule, a non-tank AoE hold
  and a free low Guardian taking the focus back (r23) space the novas; since r50 a bot tank leaves a held Guardian.
  A nova takes 75-95% of a melee bar (median landed ~15.6k, tail 22.7-25k); pools under one nova die from full:
  rogues (Feint since r53), the enhancement shaman 21.4-23.7k (and its Reincarnation onto the stack).
- **Handover** (Sara's death to the ring, 18 s). Tanks and melee take the Guardians to the anchor (21.5 yd, bearing
  109°); clouds lose their auras at +4 s (r49).
- **Phase 2** (275-440 s). A portal wave every 80 s; the brain team (10, melee first, exactly one healer) clears an
  illusion room, then the Brain until Induce Madness. A wave takes ~20% of it, three need 23.3% each: the door opens at
  +24 s, the team stands on the Brain at +35 and leaves at +55, ~1% a second, so the late portal entries (mean 2.9 s,
  last 10 s, mostly Death Rays) and the last tentacle decide. Windows 91 and 93 (120 pulls): 3 waves 10 pulls, 10
  kills; 4 waves 101, 46; 5 waves 8, none; 1 wiped before. A 4th wave opens phase 3 with 1.6M of tentacles against
  0.6M (0.9 Crushers and 1.55 Corruptors against 0.4 and 1.0), the ranged on them 47% of its first 40 s against 13%,
  12% crossed at +151 s against +136. After wave 3 the Brain stands at a median A 36.7, B 39.8, C 34.1%.
- **Phase 3** (Brain at 30%, Yogg set to 30% of 57.2M). With no Thorim no Immortal Guardian (571.5k) dies; one
  spawns every 10 s and goes to the roster's first melee, then on heal threat to a healer at the melee spot unless a
  tank taunts it first. A Guardian swings at 1 + 1.8 per Empowered stack (health / 10, cap 9). Ranged take Guardians
  to 30% (the user's floor), heaviest pile first, lowest health within it, and burn Yogg under 12%; melee put ~58%
  on Yogg, 25-30% on beacon-healed Guardians (the user's choice), 6-8% in gazes. Heroism at the 12% crossing (r51).
  Shadow Beacon every 45 s (+45, ~91, ~137, ~183) marks 3 Guardians, dragged to lanes by pre-staged draggers; a mark
  left within 20 yd of the pile at the heal resets it (0-20% → 30-50% in 6 s) and the tanks die in the next 20 s.
- **The clock decides the pull** (r39-r56). Crossing 12% by +150 s kills (windows 91 and 93: 46 of 55, later 10 of 48);
  after 12% Yogg falls ~0.20%/s, before it 0.11-0.14%/s. A tank dies to 2-4 hits of 10-25k inside 2.5 s, from a
  50-100% bar, with 2+ Guardians at 70%+ on it; failed beacon drags put them there.

**Compositions on r56 (window 93, 59d5574f9; 60 valid pulls, both reports).** None meets the done rule.

| Design | Kills | In 3 waves | 12% by +150.3 s | Crossed late | Never under 12% |
|---|---|---|---|---|---|
| A | 11 of 20 | 3, 3 killed | 8, 8 killed | 11, 3 killed | 1 |
| B | 9 of 20 | 0 | 6, 6 killed | 9, 3 killed | 5 |
| C | 8 of 20 | 5, 5 killed | 10, 7 killed | 8, 1 killed | 2 |

Wipes by Yogg's lowest: 13 at 5% or less, 24 under 12%, 8 above. Window 91 (r55): A 9, B 7, C 12 of 20
(C 2 in three waves). Kills per 10 over 14 builds: A 4-8, B 0-4.5, C 1-6.

**Open failures, ranked (windows 91 and 93).**

1. Four and five waves, 109 of 119 (r57; the user's goal is three).
2. Tanks with no cooldown left at the end (r56, Q16).
3. Failed beacon drags: 54 of 1126 marks before a tank death reached 3+ others (r55 did not lower it).
4. Never-crossing pulls, 8 of 60 in window 93; the fifth wave among them.
5. Shadow Nova (67 deaths in window 93).

Leads (questions if picked): half the melee leave phase 3 for a Sanity Well; rogues' Sprint and the dead Charge node on
the walk to the Brain; a health-gated nova gap; mark kicks too slow for the hunter's run; a chain floor keeping the
next Guardian above ~45%; B's bear never battle rezzes; ranged on a Corruptor in station reach (Q11 (b)).

**Shared code, not Yogg's.** Kings missing on rogues, warriors or DKs in some pulls, paladins still blessing in combat
at +25 s.

**Fixes in place.**

- Fixed, working or kept: r1 bot-led walk in; r2 Brain melee spot; r3, r15, r20 Crusher area hold; r4 phase 3 class
  taunt hold; r5, r8 ranged DoTs on Yogg, Flame Shock; r6 nova ladder; r7 Guardians by centre onto the stack; r8
  spent portal clicks; r9 exit cast hold; r10 one healer per brain team; r11 portal-spot detour hold; r12 stage wait,
  40 yd join, reprisal heal first; r13 sight regroup, Death Ray cast cut; r14 exit lead 1.2×; r16, r22 a bot tank
  breaks Diminish Power once its stack is below (Q2); r17 chain taunt at stasis end, burst on phase 3 adds; r18 swap
  deferral, phase 3 melee held at the spot; r19 back-line dodges outside the band; r20-r21 non-tank AoE hold by
  `HitsNeighbours`, tanks keep area threat; r22 reader on measured orbits; r23 a free low Guardian takes the phase 1
  focus back; r24 warrior Vigilance on the other tank; r25 ranged burn under 12% (Q3); r26 at most living tanks − 1
  bot tanks drag; r28 no dragger whose pet a Guardian hits; r29 tank faces its pile; r30 `missed` waits past a hidden
  Drain Life; r31 Army held in phase 3; r32 a 70%+ shedding holder taunts a Guardian off a raider; r33-r34 hunter
  Deterrence at reach + 10 yd, cooling hunters last; r37 tanks keep tank form.
- r35 piles 15 yd apart (Q7), r36 weighed by Empowered stacks, r38 ranged on the heavier pile (Q8 (a)): kept (Q9).
- Fixed: r40 no walk toward a Death Ray, channels cut, other-level walks dropped; r41-r42 pets skip a leftover a
  lane heal resets, else hit Yogg (Q10 (a)); r43 nova Hand of Sacrifice only while the caster survives it
  (`yogg.sachold`); r46 in-combat pet autocast (`yogg.petautocast`); r47 a moonkin or cat leaves its form for
  Rebirth (`yogg.rebirthform`); r48 the reprisal hold while a healer is on its way down (`yogg.reprisalwait`).
- r44-r45 marks fullest first to the best-covered draggers, Wrath held while Divine Protection is ready, ready
  hunters before bare paladins and DKs (Q12 (a)): kept.
- r49 no cloud is a hazard in the handover: fixed. r50 a bot tank leaves a phase 1 Guardian the gap or chain holds: fixed
  in B and C, working in A. r51 Heroism at the 12% crossing (Q13 (a)): working, kept. r52 a bot tank drops a dragged
  mark it still targets: fixed. r53 a rogue Feints the phase 1 nova: fixed in C, working in B, not in A. r54 a stager
  keeps walking through a gaze: fixed.
- r55 a hunter shoots a mark only where its heal misses the pile (`yogg.beaconshot`): working (shots under 18 yd 25 in
  120 pulls, were 61 in 90), but marks reaching 3+ others did not fall; the roar's presser keeps Concentration: fixed (3
  of 381 silenced, were 49 of 280).
- r56 the bot tanks' long buttons and the raid's saves held until Yogg is under 13%, then one at a time on a tank with
  2+ Guardians at 70%+ (`YoggSaronTankSaves`, `YoggSaronSaveTurn`, `yogg.saveturn`; Q15 (a), one window): cover works,
  kills do not move (Q16).
- r57 the portal walk round Death Rays and first to the click, spots traded only for a shorter longest walk, the first
  tentacle the farthest (Stormwind, Chamber), the Brain's finish by the team's pace: unread.

**Tried and rejected.**

- r57 on recorded traces: a longer portal spread lead (simulated: nothing beyond the ray fixes); farthest cluster first
  in Icecrown (door -1 s, walk +1 s); the bench line 60 to 50 Sanity (trips cost a median 13, max 52, but half the melee
  already leave phase 3 for a well).
- User declined: a beacon-healed Guardian left alone (r3), phase 3 ranged on the lowest Crusher only (r7), a
  ranged-first brain team (r8).
- r9 joining any live tentacle (joiners 53-85 yd out); a low-mana healer sent last (r13); melee stepping out of
  the phase 1 nova (late on 44 of 74, woke Guardians); the tanks' area damage in the phase 1 hold (r20, Guardians
  off a tank twice as often); hunters Misdirecting fresh Guardians (r27, 4 raiders killed); piles by head count
  (r35); the heavier tank waiting out the lighter one's taunt until the ring (r37 draft: 9 of 214 takes moved); a
  handover walk lead holding the middle (bots still in the ring when it lit). Feint in the shared defensive table
  (r53): it cuts area damage only.

**User answers in force.** Direction (2026-11-30): with 3 brain room cycles instead of 4 there are fewer tentacles to
clean up in phase 3 and more damage on Yogg, so the strategy is optimized to reach phase 3 (the Brain at 30%) in 3.
Done rule (2026-11-28): polished at 8 of 10 kills per composition on one build, whatever the deaths. Keepers: Freya only. Phase 3: no leave-alone for healed Guardians; ranged take Guardians to 30% and keep
DoTs (Flame Shock included) on Yogg; a bot tank taunts a fresh Guardian on a non-tank before a swap while the holder
is over 35%; two piles 15 yd apart at the melee spot, fresh Guardians to the lighter pile, the swap kept for a tank
under 50% (Q7); the ranged take the heavier pile's Guardians first, to 30%, lowest health first (Q8 (a)). Q9 (a)
(2026-11-28): the pile work is closed; the next rounds aim at Yogg's pace to 12% by +150 s, bugs first, a question
when one needs a new tactic. Q10 (a) (2026-11-28): in phase 3 proper pets with no killable leftover attack Yogg,
not their owner's Guardian. Q11 (b) (2026-11-28, kept): phase 3 pets keep killing a Corruptor however healthy,
since its curses cost dispel GCDs; never move them off it, kill it faster instead if it matters. Q12 (a)
(2026-11-28): a hunter with Deterrence ready claims a beacon mark before a paladin or DK with no defensive ready.
(2026-11-29): r46's pet autocast toggle and r47's form exit for Rebirth stay Yogg-only.
Q13 (a) (2026-11-29): Heroism is held for the burn, cast when Yogg crosses 12% instead of early in phase 3; the
12% line stays.
Phase 2 goal: phase 3 starts with at most one Crusher. Brain team melee first, exactly one healer; a finished bot
waits at the stage unless a live tentacle stands within 40 yd of it; the room healer heals a reprisal-held bot
first; exit lead 1.2×; the swap deferral covers any Guardian on a raider. Diminish Power: a bot tank breaks a
Crusher's channel once bots carrying its stack are below (Q2). Cloud geometry (Q1): re-derive phase 1 positions from
the measured orbits, one navprobed position change per round, the melee core first, picked only when it ranks
first. Phase 3 burn (Q3): under 12% the ranged leave the Guardians for Yogg. Healers hold the phase 3 melee spot at a
known cost. A feral druid drags last. Draggers are pre-staged. Left alone by choice: the shaman's Reincarnation onto
the stack, late Guardians woken by the back line, the raid working the next Guardian while a low one waits out its
gap. Q5, Q6 dropped: ask again only if a window shows them anew.

Q14 (2026-11-29, no to (a)): Thorim stays caged, since more than one keeper is not a hard-mode kill.

Q15 (a) (2026-11-30, yes, for one window; built in r56): hold the tanks' long buttons and the raid's saves until Yogg is
under 13%, then chain them. Now Q16.

**Open questions** (wording in round 57). Q16: the held saves after their window. Q17: the exit lead 1.2× or 1.0×.

## Round 57 (2026-11-30, windows 91 on 59007f607 (r55) and 93 on 59d5574f9 (r56), 120 valid pulls; the user's direction: three cycles)

**Data.** All four reports, all 120 traces with `--brain`, `--portals`, `--crush`, `--phase3`, `--burn`, `--saves` and the
new `--cycles`; scratch: where each late entry lost its time, a simulation of the portal walks on the recorded Death
Rays, and of the room clears on the recorded entries (doors 25.0 / 23.3 / 26.5 s against a real 25.0 / 21.6 / 25.9).

**Verdict on r55.** Hunter shots under 18 yd of the pile: working (12 and 13 in 60 pulls, were 61 in 90; wanted under 10).
Marks reaching 3+ others before a tank death: not better, 25 of 544 and 29 of 582 (4.8%, was 4.7%). Aura Mastery kept
through the roar: fixed (3 of 381 silenced, were 49 of 280). Draggers killed before the heal 36 of 628.

**Verdict on r56 (the saves held to 13%): not a clear gain.** It does what it was built for: from 13% a tank with 2+ full
Guardians has a save running 65% of the time (29% in window 91; A 52, B 81, C 69), the first tank death came at Yogg
4.2% (6.7%), 11 before 13% (14). But kills are 28 of 60 in both (A 9 to 11, B 7 to 9, C 12 to 8), wipes at 5% or less 13
(8), 12% was crossed at +152 s (148), by +150 in 24 pulls (31), and draggers killed before the heal 47 of 657 (7.2%,
was 5.7%; the guard was 6%). Given the crossing it helped: by +150 s 21 of 24 killed (25 of 31), later 7 of 28 (3 of 20).
Buttons before 13% 85 own and 33 of the raid's (131 and 101): over the 40 wanted, all but 21 after a heal or under 25%.

**What keeps raids from three cycles.** Brain lost per wave (A 21.9, 18.9, 19.8; B 21.7, 17.8, 19.2; C 21.8, 20.4, 20.9 in
four-cycle pulls) against 23.3 needed; short after wave 3 by A 6.7, B 9.8, C 4.1. The same pace all along (~1% a second
with nine on it; burst already on the Brain, 6186 of 6302 melee casts), so it is seconds: door +24.0, walk 10.9, exit
5.3, 20 s of hitting. Three-cycle pulls (A 3, C 7, B none) had doors 2 s earlier (22 against 24), 222 damage seconds a
wave against 206, 8.3 melee in wave 3 against 6.3-7.7.

1. **Portal entries, 2.9 s late on average, the last 10 s** (1756 of 4699 over 2 s). Late ones by cause, overlapping: a
   walk held for a ray 89% (standing 3.2 s, dodging away 2.0 s each); a Sanity walk booked just before kept for up to
   5 s (325); sent to a spot over 3 yd farther by the open's re-pairing (395, median 8.9 s late); on its spot and dodging
   from the open portal (117; uld4 603_166 10.5 s); dodging into reach of its target, 27 yd off; feared 166.
2. **The last tentacle**, first hit at +17 s though a bot kills one in 8-9 s: nearest first left the farthest to the last
   bot in. With all in by 3 s the doors were 22.8 / 18.9 / 23.3 (Stormwind, Icecrown, Chamber).
3. Melee benched at Sanity under 60: 2.1 in wave 3. Not changed (Tried and rejected).
4. The hold: no pull reached it before wave 3; there 9 of 13 finished and 4 (uld4, 29, 30, 15) held DoTs from 36% with
   8-10 s left and ended at 30.5-31.6%.
5. The exit (Q17). Deaths in the team: 13 in 356 waves; three-cycle pulls had no fewer in phase 1 (0.8 against 1.0).

**What a 4th cycle costs phase 3**: State, Fight model (leftovers, the ranged's first 40 s, the 12% crossing). What the
platform gives up for the team: tentacles take 49k/s with the team up, 35k/s with it below, 69k/s stunned; the team does
85k/s on the Brain.

**Built.**

- Portal walk (`YoggSaronPortals`, pure `YoggSaronPortalRun`): a blocked walk takes a clear 10 yd leg round the ray; with
  the portal open a run no ray can reach goes ahead of the dodge; the click outranks the dodge and works under `rti`
  `skull`; dodges stay by the spot; the walk takes over other booked walks, stays on once begun, and its hold on reach and
  the body detour covers the walk too. At the open spots are traded only while the longer of two walks gets shorter; the
  first wave's plan is remade 16 s ahead. Simulated: mean 1.55 to 0.63 s, last 6.0 to 2.9 s, no bot in a ray.
- Rooms: the first tentacle is the farthest free one in Stormwind and the Chamber. Simulated on real entries: doors 25.0
  to 21.2 and 26.5 to 23.2, damage seconds 164 to 196 and 150 to 200.
- Brain hold (pure `YoggSaronBrainPace`): held only while the team's own pace still finishes in time. The accepted hold at
  32%, the stage wait, one healer and the exit lead are as they were. A player: his target counts as taken, his portal
  leaves the bots' spots, a mark of his is always allowed; the code is one path.

Yogg-only. The Death Ray test itself is unchanged for every other walk. pb-check green.

**Next window** (`--cycles`). Raids in three cycles: C most, A half, B some (was 8 of 60). Entries: mean under 1.5 s, last
under 5; `yogg.rayportal` `side` and `dash` seen, `held` far down. Doors Stormwind 21, Chamber 23, Icecrown 20; Brain per
wave 23%+. Guards: Death Ray deaths no more than 23 in 120 pulls; deaths in the rooms (13 in 356 waves), reprisal holds;
no bot pacing between two legs; nobody charmed.

**Q16 (the saves held to 13%, one window done).** Today the tanks keep their big cooldowns, and the raid keeps Hand of
Sacrifice, Pain Suppression and Guardian Spirit, until Yogg is under 13%. Result: tanks were protected more than twice
as long at the end (65% of the dangerous time, before 29%) and died later (Yogg at 4.2%, before 6.7%). But the kills did
not change (28 of 60 both times), and the raiders who drag marked Guardians now get no save: 47 of 657 died before the
heal, before 36 of 628. (a) Keep it, but let a dragger get a save again before the heal. (b) Keep it as it is. (c) Drop
it. Recommended: (a), for one more window: of the raids that reached 12% late, 7 of 28 killed him, before 3 of 20.

**Q17 (when the brain team leaves).** Each bot leaves the Brain early enough to walk out at 1.2 times the time its walk
needs. In 119 pulls melee came out with 2.3 s to spare (worst single case 0.3 s, every other pull at least 1.5 s).
Nobody who decided to leave was caught. (a) Cut it to 1.0: each bot hits the Brain 0.9 s longer, about 0.8% of the Brain
a wave, 2.3% over three, and B is missing 9.8%. The cost: about 1.4 s to spare, and being late is a certain death.
(b) Keep 1.2. Recommended: (a).
