# Polish log: Yogg-Saron (25-man, Freya only)

## State

**Setup.** Trace slug `yogg-saron`, raid `uld`, DC scenario `uld-yogg`: drop at (1866, −24), start (1896, −25) 84 yd
out, doors close 15 s after the pull. Keeper mask Freya only by the user's decision, so every kill counts as the hard
mode chosen. Reader `tools/botobs/bosses/yogg_saron.py` (`--summary` is `--phases` and `--burn`; the rest per
`--help`), tests `test_botobs.py` and `tools/nativetest/yogg_*_test.cpp`; rounds 1-57 in
`history/yogg-saron.md`. **Pools 7, 8, 13, 14, 15, 26 were re-geared between windows 95 and 96 (2026-11-30): out of every
comparison with windows up to 95** (48 pulls a window: A 16, B 14, C 18). Traces: pet guids carry tag 2 (`guid >> 32`),
guardians and totems 1; a pet's `cast` rows are the only sign it attacks; `dmg` rows are damage on the
roster only, so who hit a creature reads off the bots' snapshot targets; creature auras are not recorded.

**Fight model.**

- **Phase 1** (113-156 s). Clouds orbit at 15.3 / 20.9 / 27.4 / 41.4 / 48.4 / 54.1 yd at 2.0 yd/s (the reader since
  r22; the code and `yogg.cloudreach` still hold the old 11.6-60.8 at 3.0, Q1 step 2). Bot tanks pull Guardians onto
  the stack (6.5 yd), one focus per instance, melee stand in it and eat every nova, the back line holds the 21.5 yd
  station. Sara needs ~11 deaths inside 15 yd. A nova gap (6 s after any death), a chain rule, a non-tank AoE hold
  and a free low Guardian taking the focus back (r23) space the novas; since r50 a bot tank leaves a held Guardian.
  A nova takes 75-95% of a melee bar (median ~15.6k, tail 25k); pools under one nova die from full: rogues (Feint since
  r53), the enhancement shaman.
- **Handover** (Sara's death to the ring, 18 s). Tanks and melee take the Guardians to the anchor (21.5 yd, bearing
  109°); clouds lose their auras at +4 s (r49).
- **Phase 2** (275-440 s). A portal wave every 80 s; the brain team (10, melee first, exactly one healer) clears an
  illusion room, then the Brain until Induce Madness. A wave takes ~20% of it, three need 23.3% each: the door opens at
  +24 s, the team stands on the Brain at +35 and leaves at +55, ~1% a second, so the late portal entries (mean 2.9 s,
  last 10 s, mostly Death Rays) and the last tentacle decide. Windows 91 and 93 (120 pulls): 3 waves 10 pulls, 10
  kills; 4 waves 101, 46; 5 waves 8, none; 1 wiped before. A 4th wave opens phase 3 with 1.6M of tentacles against
  0.6M (0.9 Crushers and 1.55 Corruptors against 0.4 and 1.0), the ranged on them 47% of its first 40 s against 13%,
  12% crossed at +151 s against +136.
- **Phase 3** (Brain at 30%, Yogg set to 30% of 57.2M). With no Thorim no Immortal Guardian (571.5k) dies; one
  spawns every 10 s and goes to the roster's first melee, then on heal threat to a healer at the melee spot unless a
  tank taunts it first. A Guardian swings at 1 + 1.8 per Empowered stack (health / 10, cap 9). Ranged take Guardians
  to 30% (the user's floor), heaviest pile first, lowest health within it, and burn Yogg under 12%; melee put ~58%
  on Yogg, 25-30% on beacon-healed Guardians (the user's choice), 6-8% in gazes.
  Shadow Beacon every 45 s (+45, ~91, ~137, ~183) marks 3 Guardians, dragged to lanes by pre-staged draggers; a mark
  left within 20 yd of the pile at the heal resets it (0-20% → 30-50% in 6 s) and the tanks die in the next 20 s.
- **The clock decides the pull** (r39-r56). Crossing 12% by +150 s kills (windows 91 and 93: 46 of 55, later 10 of 48);
  after 12% Yogg falls ~0.20%/s, before it 0.11-0.14%/s. A tank dies to 2-4 hits of 10-25k inside 2.5 s, from a
  50-100% bar, with 2+ Guardians at 70%+ on it; failed beacon drags put them there.

**Compositions** (windows 91 on r55 and 93 on r56, the six pools out). None meets the done rule; r57, r58 unpulled.

| Design | Kills 91, 93 | In 3 waves | 12% by +150.3 s, window 93 | Crossed late | Never |
|---|---|---|---|---|---|
| A | 6, 9 of 16 | 2 of 32, 2 killed | 6, 6 killed | 9, 3 killed | 1 |
| B | 6, 7 of 14 | 0 of 28 | 5, 5 killed | 5, 2 killed | 4 |
| C | 11, 8 of 18 | 7 of 36, 7 killed | 9, 7 killed | 7, 1 killed | 2 |

Brain a wave (median %, waves 1-3) A 23.3 / 19.1 / 20.9, B 22.4 / 18.2 / 20.2, C 22.8 / 21.3 / 21.3; after wave 3 of a
four-wave pull A 37.8, B 39.4, C 34.5. With every pool 28 of 60 killed in both; 14 builds A 4-8, B 0-4.5, C 1-6 of 10.

**Open failures, ranked (windows 91 and 93).**

1. Four and five waves, 109 of 119 (r57, r58; the user's goal is three).
2. Tanks with no cooldown left at the end (r56, Q16 (a)).
3. Failed beacon drags: 54 of 1126 marks before a tank death reached 3+ others.
4. Never-crossing pulls, 8 of 60 in window 93; the fifth wave among them.
5. Shadow Nova (67 deaths in window 93).

Leads (questions if picked): a covered dragger under a 70%+ mark (31 of 87 dead); the Brain hold's 5.5 s exit, sized for
the old lead; rogues' 3 s poisons in combat (102 in 120 pulls); half the melee leave phase 3 for a Sanity Well; rogues'
Sprint and the dead Charge node on the walk to the Brain; a health-gated nova gap; mark kicks too slow for the hunter's
run; a chain floor keeping the next Guardian above ~45%; B's bear never battle rezzes; ranged on a Corruptor (Q11 (b)).

**Shared code, not Yogg's.** Kings missing on rogues, warriors or DKs in some pulls, paladins still blessing in combat
at +25 s.

**Fixes in place.**

- Fixed, working or kept: r1 bot-led walk in; r2 Brain melee spot; r3, r15, r20 Crusher area hold; r4 phase 3 class
  taunt hold; r5, r8 ranged DoTs on Yogg, Flame Shock; r6 nova ladder; r7 Guardians by centre onto the stack; r8 spent
  portal clicks; r9 exit cast hold; r10 one healer per brain team; r11 portal-spot detour hold; r12 stage wait, 40 yd
  join, reprisal heal first; r13 sight regroup, Death Ray cast cut; r14, r58 exit lead 1.2×, 1.0×; r16, r22 a bot tank
  breaks Diminish Power once its stack is below (Q2); r17 chain taunt at stasis end, burst on phase 3 adds; r18 swap
  deferral, phase 3 melee held at the spot; r19 back-line dodges outside the band; r20-r21 non-tank AoE hold by
  `HitsNeighbours`, tanks keep area threat; r23 a free low Guardian takes the phase 1
  focus back; r24 warrior Vigilance on the other tank; r25 ranged burn under 12% (Q3); r26 at most living tanks − 1
  bot tanks drag; r28 no dragger whose pet a Guardian hits; r29 tank faces its pile; r30 `missed` waits past a hidden
  Drain Life; r31 Army held in phase 3; r32 a 70%+ shedding holder taunts a Guardian off a raider; r33-r34 hunter
  Deterrence at reach + 10 yd, cooling hunters last; r37 tanks keep tank form.
- r35 piles 15 yd apart (Q7), r36 weighed by Empowered stacks, r38 ranged on the heavier pile (Q8 (a)): kept (Q9).
- Fixed: r40 no walk toward a Death Ray, channels cut, other-level walks dropped; r41-r42 pets skip a leftover a
  lane heal resets, else hit Yogg (Q10 (a)); r43 nova Hand of Sacrifice only while the caster survives it;
  r46 in-combat pet autocast; r47 a moonkin or cat leaves its form for Rebirth; r48 the reprisal hold while a healer
  is on its way down.
- r44-r45 marks fullest first to the best-covered draggers, Wrath held while Divine Protection is ready, ready
  hunters before bare paladins and DKs (Q12 (a)): kept.
- r49 no cloud is a hazard in the handover: fixed. r50 a bot tank leaves a phase 1 Guardian the gap or chain holds: fixed
  in B and C, working in A. r51 Heroism at the 12% crossing (Q13 (a)): working, kept. r52 a bot tank drops a dragged
  mark it still targets: fixed. r53 a rogue Feints the phase 1 nova: fixed in C, working in B, not in A. r54 a stager
  keeps walking through a gaze: fixed.
- r55 a hunter shoots a mark only where its heal misses the pile (`yogg.beaconshot`): working, but marks reaching 3+
  others did not fall; the roar's presser keeps Concentration: fixed.
- r56 the bot tanks' long buttons and the raid's saves held until Yogg is under 13%, then one at a time on a tank with
  2+ Guardians at 70%+: cover works, kills do not move (Q16 (a)).
- r57 the portal walk round Death Rays and first to the click, spots traded only for a shorter longest walk, the first
  tentacle the farthest (Stormwind, Chamber), the Brain's finish by the team's pace: unread. The
  reviewer flagged the farthest-first order as needing the user's agreement: they were told, it is being asked.
- r58 a dragger's saves before its heal, one at a time; exit lead 1.0×, poison hold (`yogg-saron exit poison hold`): unread.

**Tried and rejected.**

- r57 on recorded traces: a longer portal spread lead (simulated: nothing beyond the ray fixes); farthest cluster first
  in Icecrown (door -1 s, walk +1 s); the bench line 60 to 50 Sanity (half the melee already leave phase 3 for a well).
- User declined: a beacon-healed Guardian left alone (r3), phase 3 ranged on the lowest Crusher only (r7), a
  ranged-first brain team (r8).
- r9 joining any live tentacle; a low-mana healer sent last (r13); melee stepping out of the phase 1 nova (late,
  woke Guardians); the tanks' area damage in the phase 1 hold (r20); hunters Misdirecting fresh Guardians (r27,
  4 raiders killed); piles by head count (r35); the heavier tank waiting out the lighter one's taunt until the ring
  (r37); a handover walk lead holding the middle.
  Feint in the shared defensive table (r53): it cuts area damage only.

**User answers in force.** Direction (2026-11-30): reach phase 3 (the Brain at 30%) in 3 brain room cycles, not 4, so
there are fewer tentacles in phase 3 and more damage on Yogg. Done rule (2026-11-28): 8 of 10 kills per composition on
one build, whatever the deaths. Keepers: Freya only. Phase 3: no leave-alone for healed Guardians; ranged take
Guardians to 30% and keep DoTs (Flame Shock) on Yogg; a bot tank taunts a fresh Guardian on a non-tank before a swap
while the holder is over 35%; two piles 15 yd apart at the melee spot, fresh Guardians to the lighter pile, the swap
kept for a tank under 50% (Q7); the ranged take the heavier pile's Guardians first, to 30%, lowest health first (Q8
(a)). Q9 (a): the pile work is closed; the next rounds aim at Yogg's pace to 12% by +150 s, bugs first, a question
when one needs a new tactic. Q10 (a): in phase 3 proper pets with no killable leftover attack Yogg, not their owner's
Guardian. Q11 (b): phase 3 pets keep killing a Corruptor however healthy, since its curses cost dispel GCDs; never
move them off it, kill it faster if it matters. Q12 (a): a hunter with Deterrence ready claims a beacon mark before a
paladin or DK with no defensive ready. r46's pet autocast toggle and r47's form exit for Rebirth stay Yogg-only. Q13
(a): Heroism is held for the burn, cast when Yogg crosses 12%; the 12% line stays. Phase 2 goal: phase 3 starts with
at most one Crusher. Brain team melee first, exactly one healer; a finished bot waits at the stage unless a live
tentacle stands within 40 yd of it; the room healer heals a reprisal-held bot first; the swap deferral covers any
Guardian on a raider. Diminish Power: a bot tank breaks a Crusher's channel once bots carrying its stack are below
(Q2). Cloud geometry (Q1): re-derive phase 1 positions from the measured orbits, one navprobed position change per
round, the melee core first, picked only when it ranks first. Phase 3 burn (Q3): under 12% the ranged leave the
Guardians for Yogg. Healers hold the phase 3 melee spot at a known cost. A feral druid drags last. Draggers are
pre-staged. Left alone by choice: the shaman's Reincarnation onto the stack, late Guardians woken by the back line,
the raid working the next Guardian while a low one waits out its gap. Q5, Q6 dropped: ask again only if a window shows
them anew.

Q14 (2026-11-29, no to (a)): Thorim stays caged, since more than one keeper is not a hard-mode kill.

Q15 (a) (2026-11-30, yes, built in r56): hold the tanks' long buttons and the raid's saves until Yogg is under 13%, then
chain them. Q16 (a) (2026-11-30, yes, one more window): keep it, but a dragger gets a save again before its heal, as
before r56. Q17 (a) (2026-11-30, yes): the exit lead is 1.0× of the walk, floor 3 s (the user cut the 5 s one along with
2× on 2026-10-07); its other rules stay.

**Open questions.** None; r57's farthest-first tentacle order is being asked.

## Round 58 (2026-11-30, builds the user's answers to Q16 and Q17; round 57 is merged and not pulled, so not judged)

**Data.** All reports of windows 91 and 93, their 120 traces with `--brain`, `--saves` and `--cycles`; scratch over each
drag's saves and each melee exit. The six re-geared pools are out of every figure below (48 pulls a window), as told.

**Stop rules.** Not polished (window 93: A 9 of 16, B 7 of 14, C 8 of 18). Not stuck: user answers.

**Q17 (a) built.** `ULDUAR_YOGG_SARON_EXIT_LEAD_SAFETY` 1.2 to 1.0: 5.3 to 4.4 s for the melee's usual 31 yd. Leaving
still latches, the exit hold reads the same lead, ranged and healers keep their 3 s.

- **No 5 s floor is in force.** It belonged to 2× (2026-09-16); the user cut both to 1.5× and 3 s (2026-10-07,
  `084777152`), then the factor to 1.2× (2026-11-23). 4.4 s breaks no floor in force. Were 5 s meant to hold, 1.0×
  would gain 0.3 s a melee, not 0.9.
- Replayed on 2227 melee exits (the same walks, 0.9 s less lead): to spare A 1.4 s (p10 1.1, worst 0.6), B 1.4 (1.1,
  0.9), C 1.4 (1.1, 0.7). Walks median 3.0 s, p90 3.2, max 4.0; nobody was charmed after deciding.
- The one exit with 0.3 s to spare (uld5 603_34, wave 3) was a rogue's 3 s `instant poison` begun 6.7 s before the end:
  an item action, outside the cast hold's `Spell` family. At 1.0× the starts that charm a rogue double (1.7 s of them,
  were 0.8), so `yogg-saron exit poison hold` names the four poison actions under the exit hold's own rule.

**Q16 (a) built.** The chain from 13%, the tanks' button hold and the raid save hold stay; a dragger before its heal is
the exception, at any health of Yogg's (`YoggSaronDraggerSaveOpen`).

- A dragger is a raider pulling a mark: a bot from claim to release (the heal), a human with a mark on him, a human tank
  only with no unmarked Guardian on him too. One code path with or without a player.
- As before r56, two ways: the drag node (a healer or paladin, a bare dragger under a 40%+ mark) and the class saves at
  30%, which `yogg-saron raid save hold` now lets through when their target is such a dragger.
- Window 91 without the hold: 34 saves on 25 of 536 drags, 20 of them by class rules on covered DKs and paladins (the
  node alone would have restored 14), 4 of the 25 killed. Five were on top of a running one (uld23 603_255: three within
  1 s), so one at a time, as the chain does.
- A dragging bot tank keeps its held button and reads as having one: 0 of 27 killed before the heal in window 93 with
  neither (under 25% it still gets both). No dragging or returning paladin gives Hand of Sacrifice.
- The chain outranks the drag node: from 13% a due tank still gets the caster first.

**Draggers killed before the heal** (`--saves`, `drags to the heal`, new): window 91 A 14 of 169, B 11 of 175, C 9 of 192,
all 34 of 536 (6.3%); window 93 17 of 191, 7 of 150, 13 of 192, all 37 of 533 (6.9%). 70%+ marks killed 17 of 24 bare
draggers, 31 of 87 covered. Saves reach 5% of drags, so expect half a point.

**Yogg-only.** Reader: `--saves` `drags to the heal`, the dragger reason split at the heal, tests. pb-check green.

**Not touched, as asked:** round 57's portal walk, tentacle order and Brain hold. Its hold still reads a 5.5 s exit
(`ULDUAR_YOGG_SARON_BRAIN_FINISH_LEAD_MS`), so finishes start about a second earlier than needed. The reviewer flagged r57's
farthest-first tentacle order as needing the user's agreement; they were told and are being asked.

**Next window.** With all pools it reads against window 98 only if that ran r57 alone; against 91 and 93 without the six.
Per design (pulls without the six: A 16, B 14, C 18):

| | A | B | C |
|---|---|---|---|
| Melee left at the decision / to spare | 4.4 / 1.4 s | 4.4 / 1.4 s | 4.4 / 1.4 s |
| Short of 30% after wave 3, r58's 2.3% alone (91, 93: 7.8, 9.4, 4.5) | 5.5 | 7.1 | 2.2 |
| Three-wave pulls, r57 and r58 (91, 93: 2 of 32, 0 of 28, 7 of 36) | half | some | most |
| Saves on draggers before the heal (none in 93) | 8-10 | 8-10 | 5-8 |
| Draggers killed, of drags (93: 8.9, 4.7, 6.8%) | under 8.3% | under 6.3% | under 5.5% |
| Tank cover from 13% (93: 52, 85, 71%) | 45%+ | 75%+ | 60%+ |

`--brain` `melee exits`: left 4.4 (5.3), surfacing 1.4 (2.3), p10 over 1.0, charmed after deciding 0. `on a running one` 0.
Wipes with Yogg at 5% or less under 13 of 60. Revert to 1.2× on a melee charmed after deciding or over two exits under
0.5 s in a window; drop the dragger saves if they cost a design's tank cover its floor above.
