# Polish log: Yogg-Saron (25-man, Freya only)

## State

**Setup.** Trace slug `yogg-saron`, raid `uld`, DC scenario `uld-yogg`: start 84 yd out. Keeper mask Freya only by the
user's decision, so every kill counts as the hard mode chosen. Reader `tools/botobs/bosses/yogg_saron.py` (`--help`),
tests `test_botobs.py` and `tools/nativetest/yogg_*_test.cpp`; rounds 1-62 in `history/yogg-saron.md`. **Pools 7, 8,
13, 14, 15, 26 were re-geared between windows 95 and 96: out of every comparison with windows up to 95**. Traces: pet
guids carry tag 2 (`guid >> 32`), guardians and totems 1; `dmg` rows are damage on the roster only, so who hit a
creature reads off the snapshot targets; creature auras are not recorded.

**Fight model.**

- **Phase 1** (113-156 s). Clouds orbit at 15.3 / 20.9 / 27.4 / 41.4 / 48.4 / 54.1 yd at 2.0 yd/s (the reader; the
  code still holds 11.6-60.8 at 3.0, Q1 step 2). Bot tanks pull Guardians onto the stack (6.5 yd), melee stand in it
  and eat every nova (75-95% of a bar, median 15.6k, tail 25k), the back line holds 21.5 yd. Sara needs ~11 deaths
  inside 15 yd. A nova gap (6 s), a chain rule, a non-tank AoE hold and a free low Guardian taking the focus back
  space the novas. Rogues (Feint since r53) and the enhancement shaman die from full.
- **Handover** (Sara's death to the ring, 18 s). The tanks take the Guardians (2.1 alive) to the anchor (21.5 yd,
  bearing 109°) and finish them with the ranged; the melee wait at the ranged spot (r62). Novas there kill 0-2 melee a
  design a window (4-11 before), Sara's own nova 2-4 out of reach; 1.1-1.9 Guardians reach the ring. Clouds lose
  their auras at +4 s (r49).
- **Phase 2** (265-356 s). A portal wave every 80 s; the brain team (10, melee first, exactly one healer) clears an
  illusion room, then the Brain until Induce Madness; three waves need 23.3% each. Four waves in 107: A 4, B 5, C 2 of
  20 (105: 5, 5, 1). The door opens at +18 to +25 s (+0.7 s for each melee a ranged replaces, +0.11 s per second of
  Reprisal hold, +1.1 s per second of mean entry), the walk to the Brain takes 10.7 s, the team leaves with 4.4 s. A
  melee more in wave 3 is worth ~1.9% of the Brain. A trip costs a median 10-12 Sanity, p99 36-40. A Brain Link pair
  that goes below together keeps its link (only a 10 yd vertical gap breaks it): 2 Sanity a second each past 20 yd.
- **Phase 3** (Brain at 30%, Yogg set to 30% of 57.2M). With no Thorim no Immortal Guardian (571.5k) dies; one spawns
  every 10 s and goes to the roster's first melee, then on heal threat to a healer at the melee spot unless a tank
  taunts it first. A Guardian swings at 1 + 1.8 per Empowered stack (health / 10, cap 9). Ranged take Guardians to 30%
  (the user's floor), heaviest pile first, lowest health within it, and burn Yogg under 12%; melee put ~58% on Yogg,
  25-30% on beacon-healed Guardians (the user's choice; since r60 only to 12%), 6-8% in gazes. Shadow Beacon (+45,
  ~91, ~137, ~183) marks 3 Guardians, dragged to lanes by pre-staged draggers; a mark left within 20 yd of the pile at
  the heal resets it (0-20% → 30-50% in 6 s) and the tanks die in the next 20 s. Pets kill a leftover Corruptor
  however full (Q11 (b)); a full one 74-85 yd off the ranged spot holds them 86-205 s.
- **Raiders dead when phase 3 opens decide the pull**: 107, with nobody dead 33 of 51 killed, with somebody 0 of 9
  (A 1, B 5, C 3 pulls; 3, 11, 3 bodies).
- **The end** (107): 55 pulls reached 12%; by +150 s 22 of 28 killed, later 11 of 27. The other 5 (4 in four waves)
  never did. Three-wave pulls with nobody dead (105 and 107) and a full Corruptor 74-85 yd off at phase 3: 12% at
  +171 to +181 s, 2 of 7 killed (pets 90%+ on Yogg: +145 s, 51 of 59).
- Before 12% Yogg falls 0.13%/s, after 0.25 (0.27 in a heal's 20 s since r60, 0.14 in gazes). The tanks hold weight
  98 in a heal, 84 outside. The first tank dies a median +30.7 s after 12% (A 28.2, B 31.5, C 32.6).

**Compositions** (window 107, build 4d5cf030b: r62 after the upstream merge, 2 pulls a pool).

| Design | Clean | Kills (105) | In 3 waves | Killed in 3, in 4 | Killed with nobody dead, bodies | 12% by +150 s, later: killed |
|---|---|---|---|---|---|---|
| A | 8 of 20 | 11 (18) | 16 | 11 of 16, 0 of 4 | 11 of 19, 0 of 1 | 8 of 12, 3 of 7 |
| B | 9 of 20 | 12 (11) | 15 | 10 of 15, 2 of 5 | 12 of 15, 0 of 5 | 5 of 5, 7 of 13 |
| C | 9 of 20 | 10 (13) | 18 | 10 of 18, 0 of 2 | 10 of 17, 0 of 3 | 9 of 11, 1 of 7 |

Kills within chance of 105's 42 of 61 before the merge.

**Open failures, ranked (window 107).**

1. The end: 22 of 27 wipes died after 12%, 16 of them crossing after +150 s. Pets on a far full Corruptor (Q21); B's
   pace (13 of 18 crossings late); tanks lost from 12% (Q18 stays).
2. Four waves: A 4, B 5, C 2 (r61 wanted under 3, 4, 0); 4 of the 5 wipes that never reached 12%.
3. Raiders dead when phase 3 opens: B 5 pulls (uld26 both, 7 bodies).
4. Failed marks (103): 12 of 603 in 10 pulls, 2 killed; 5 by hunters.

Leads (questions if picked): a tank under Sara's Fervor runs with its Guardians (54 in 125 pulls, none died); a
paladin's or DK's drag taunt as late as a hunter's shot (bare draggers die on 40%+ marks: 19 of 34 at 70%+); a
handed-on mark taunted from the pile; a hold lost after its taunt (13 in 180 pulls); a Crusher's cone on the melee
stack at the first wave (uld8 603_7, 8 dead); a reset with 25 alive (uld17 603_16 at 7:19); a health-gated nova
gap (DoTs alone take 2%/s off a held Guardian); Reprisal holds resuming under 70%; a ranged bot inside the room only
at 0:46-0:49 (`--room`, 3 pulls a design in 107).

**Shared code, not Yogg's.** Window 101 pulled before the paladins were done (44 of 63 bless after the pull): B 35%,
C 21%, A 10% of the melee fought phase 1 without Kings. DC's readiness or the blessing code.

**Fixes in place.**

- Fixed, working or kept: r1 bot-led walk in; r2 Brain melee spot; r3, r15, r20 Crusher area hold; r4 phase 3 class
  taunt hold; r5, r8 ranged DoTs on Yogg; r6 nova ladder; r7 Guardians by centre; r8 spent portal clicks; r9 exit cast
  hold; r10 one healer per brain team; r11 portal-spot detour hold; r12 stage wait, 40 yd join, reprisal heal first;
  r13 sight regroup, Death Ray cast cut; r16, r22 Diminish Power break (Q2); r17 chain taunt, burst on adds; r18 swap
  deferral, phase 3 melee spot; r19 back-line dodges; r20-r21 non-tank AoE hold, tanks keep theirs; r23 free low
  Guardian; r24 Vigilance; r25 ranged burn under 12% (Q3); r26 tanks − 1 drag; r28 no dragger whose pet a Guardian
  hits; r29 tank faces its pile; r30 `missed` waits past a hidden Drain Life; r31 Army held; r32 a shedding holder
  taunts off a raider; r33-r34 hunter Deterrence, cooling hunters last; r35-r36, r38 piles; r37 tank form.
- Fixed: r40 no walk toward a Death Ray; r41-r42 pets skip a leftover a lane heal resets, else hit Yogg (Q10 (a)); r43
  nova Hand of Sacrifice only while its caster survives; r46 in-combat pet autocast; r47 form exit for Rebirth; r48
  reprisal hold while a healer comes.
- r44-r45 marks fullest first to the best-covered draggers, Wrath held for Divine Protection (Q12 (a)): kept.
- r49 no cloud is a hazard in the handover: fixed. r50 a bot tank leaves a held phase 1 Guardian: fixed in B and C,
  working in A. r51 Heroism at the 12% crossing (Q13 (a)): kept. r52 a bot tank drops a dragged mark: fixed. r53
  rogues Feint the nova: fixed in C, working in B, not in A. r54 a stager keeps walking through a gaze: fixed.
- r55 a hunter shoots a mark only where its heal misses the pile (`yogg.beaconshot`); the roar's presser keeps
  Concentration: fixed (4 of 184 silenced).
- r56 saves held until Yogg is under 13%, then chained (Q15 (a)); r58 a dragger before its heal excepted (Q16 (a)):
  kept.
- r57 portal walk round Death Rays, farthest tentacle first, the Brain's finish by the team's pace: fixed (three
  waves). r58 exit lead 1.0×, poison hold: fixed (0 charmed in 1109 exits).
- r59 a dragger walks its lane once it has taunted, into reach when out of it; bots off on a well drag last; hunters
  drag from the drag spots, shoot at 5.5 s and at their shot's range; marks by `YoggSaronDragPairs`: fixed in A and B,
  working in C; kept.
- r60 melee leave a beacon-healed Guardian under 12%, gazes as before (Q18 (a)): kept (first tank death +30.7 s).
- r61 the room healer heals a held mate before walking to its station, no `flee` below, ranged facing spots off the
  tentacle: fixed (healer on foot 10-16%, flee trades 0). Walk in from 120 yd: not (role late in 3 pulls a design).
  Bench line 50 on the last trip: working, kept with r63 (its Insane back-out was Brain Link's).
- r62 Q20 (c): fixed. (b) melee at the ranged spot in the handover; (a) a bear tank's Rebirth in phase 2; a Fervor
  tank's run ends off the ranged spot.
- r63 a Brain Linked bot below takes its partner's tentacle (share `linked`): unread.

**Tried and rejected.**

- r60's Q19 (out in r62): saves for a tank in danger before 13% kept no tank; own buttons only would not help.
- r57, simulated: a longer portal spread lead; farthest cluster first in Icecrown. r61: a nova gap of 10 s in the
  handover (a quarter of its kills are DoTs alone, inside the gap).
- User declined: a beacon-healed Guardian left alone (r3), phase 3 ranged on the lowest Crusher only (r7), a
  ranged-first brain team (r8).
- r9 joining any live tentacle; a low-mana healer last (r13); melee stepping out of the phase 1 nova; the tanks' area
  damage in the phase 1 hold (r20); hunters Misdirecting fresh Guardians (r27); piles by head count (r35); the heavier
  tank waiting out the lighter one's taunt (r37); a handover walk lead; Feint in the shared table (r53).

**User answers in force.** Direction (2026-11-30): phase 3 in 3 brain room cycles, so there are fewer tentacles there
and more damage on Yogg. Done rule (2026-11-28): 8 of 10 kills per composition on one build, whatever the deaths.
Keepers: Freya only. Phase 3: no leave-alone for healed Guardians; ranged take Guardians to 30% and keep DoTs on Yogg;
a bot tank taunts a fresh Guardian on a non-tank before a swap while the holder is over 35%; two piles 15 yd apart,
fresh Guardians to the lighter, the swap kept for a tank under 50% (Q7); the ranged take the heavier pile first, to
30%, lowest health first (Q8 (a)). Q9 (a): the pile work is closed; aim at Yogg's pace to 12% by +150 s, bugs first,
a question for a new tactic. Q10 (a): phase 3 proper pets with no killable leftover attack Yogg. Q11 (b): pets keep
killing a Corruptor however healthy; never move them off it. Q12 (a): a hunter with Deterrence ready claims a mark
before a bare paladin or DK. r46's toggle and r47's form exit stay Yogg-only. Q13 (a): Heroism when Yogg crosses 12%;
the 12% line stays. Phase 2: at most one Crusher at phase 3; brain team melee first, exactly one healer; a finished
bot waits at the stage unless a live tentacle stands within 40 yd; the room healer heals a reprisal-held bot first;
the swap deferral covers any Guardian on a raider; a bot tank breaks Diminish Power once bots carrying its stack are
below (Q2). Cloud geometry (Q1): re-derive phase 1 positions from the measured orbits, one navprobed change a round,
only when it ranks first. Q3: under 12% the ranged leave the Guardians for Yogg. Healers hold the melee spot at a
known cost. A feral druid drags last. Draggers are pre-staged. Left alone by choice: Reincarnation onto the stack,
late Guardians woken by the back line, the raid working the next Guardian while a low one waits.

Q14 (no): Thorim stays caged, more than one keeper is not a hard-mode kill. Q15 (a): the tanks' long buttons and the
raid's saves wait until Yogg is under 13%, then chain; Q16 (a): a dragger gets a save before its heal (r59: kept).
Q17 (a): exit lead 1.0× of the walk, floor 3 s. Q18 (a): melee stay on Yogg once he is under 12%, gazes as today, the
rest of r3's rule untouched (kept). Q20 (c), both (2026-11-30): (a) in phase 2 the bear tank leaves its form once to
battle rez when no Guardian or Crusher is on it; (b) the melee stand at the ranged spot from Sara's death until phase
2 starts, target rules unchanged, the tanks and ranged finish the Guardians.

**Open questions.** Q21 (round 63).

## Round 63 (2026-12-05, window 107 on build 4d5cf030b: rounds 61 and 62 after the upstream merge, 60 valid pulls)

**Data.** `w107-yogg-saron.md`, `yoggphases107.txt`; the 60 traces and window 105's 61 (r61 alone, before the
merge) through `--phases`, `--rez`, `--burn`, `--burnmelee`, `--saves`, `--cycles`, `--forms`, `--phase3`,
`--brain`, `--room`, `--sanity`. Scratch over both: the pets' time on Yogg against his fall, each Corruptor at phase
3, curse uptime, Brain Link ticks below by pair and room, the Insane raiders' Sanity.

**Deaths (60 pulls).** Guardian melee 900 (the wipes), Shadow Nova 61, Lunatic Gaze 64164 15, Drain Life 8, Hand of
Sacrifice 6, others fewer. Insane below 5 in 2 pulls (0 in 105).

**Stop rules.** Not polished: clean A 8, B 9, C 9 of 20. Not stuck: the end's picks were the saves (r56) and melee
under 12% (r60); the far Corruptor was only Q11 (r43).

**Verdict on r62: fixed in all three** (105 is the base: r61 without r62).

| | A | B | C | wanted |
|---|---|---|---|---|
| (b) Melee killed by novas, Sara's death to the ring (Sara's own apart; 105: 5, 4, 11) | 0 | 2 | 0 | 1, 1, 1 |
| (b) Melee from the ranged spot at the ring, median (105: 25 yd) | 0.0 | 0.0 | 0.0 | under 3 yd |
| (b) Guardians alive at the ring (105: 0.75, 1.4, 1.5) | 1.55 | 1.1 | 1.9 | 1.0, 0.9, 1.4 |
| (a) Pulls with a bear Rebirth | - | 5 | 2 | -, 4, 2 |
| (a) Out of form per Rebirth | - | 1.6-1.9 s | 1.6-1.9 s | 3 s |
| Pulls with bodies at phase 3 (bodies) | 1 (3) | 5 (11) | 3 (3) | 2 (2), 4 (7), 2 (3) |

No back-out met: back line lost 1 in the window, no bot tank, melee dead within 60 s of the ring 1, 0, 1; Dark Volley
hits 0, no form exits in phases 1 and 3. B's bodies are uld26's two pulls (7; one four-wave, one 286 s phase 2). Q18
stays: first tank death from 12% at +30.7 s, over its +30 line. Q19 stays out: crossings killed 60% (103 67%, 105
81%, 106 64%), the drop at the merge build.

**Verdict on r61** (105 / 107; base window 101).

| | A | B | C | wanted |
|---|---|---|---|---|
| Pulls in four waves (5, 6, 0) | 5 / 4 | 5 / 5 | 1 / 2 | under 3, 4, 0 |
| Melee in wave 3 (6.8, 5.5, 7.4) | 7.8 / 7.5 | 7.1 / 6.6 | 8.4 / 8.5 | 8.0, 6.7, 8.3 |
| Reprisal hold seconds a wave (10.9, 13.7, 11.8) | 11.1 / 7.6 | 10.6 / 12.5 | 10.4 / 11.4 | 8, 10, 9 |
| `healer on foot` (46, 38, 48%) | 10 / 13% | 18 / 16% | 10 / 10% | 15% |
| Pulls with 5+ `flee` trades | 0 / 0 | 0 / 0 | 0 / 0 | 0 |
| Pulls with a role's last bot inside after 0:30 | 4 / 3 | 3 / 3 | 1 / 3 | 0 |

Healer and flee fixed; the bench line working; four waves and the walk-in not (a ranged bot enters at 0:46-0:49).
Guards: melee `low` well walks 6.2, 5.5, 6.9 (5.0, 4.0, 6.1; out at +2: no); deaths below to Reprisal or a gaze 3
(out over 10: no); Insane below 5 in 2 four-wave pulls: **the bench line's back-out is met**. Four were Brain Link
pairs drained to 0 below (Sanity before the trip: Ulecah 50, Ulecay 62 in uld27 603_28; Uldtaf 54, Uldtax 57 in
uld25 603_29), the fifth caught by Induce Madness 6.6 yd from the way out. Ulecay passed the old line 60 too and 105
ran the same line with none, so the drain is the cause: **kept with r63's fix**, re-armed below.

**Picked: the end** (22 of 27 wipes died after 12%; 17 of those in three waves). By +150 s 22 of 28 crossings were
killed, later 11 of 27. The one cause found that a bot rule decides: the pets on a full leftover Corruptor. Of the
three-wave pulls with nobody dead in 105 and 107, 9 had the pets on Yogg under 60% of the time to 12% (90%+: 12% at
+145 s, 51 of 59 killed); each opened phase 3 with a Corruptor at 79-100% holding the pets 58-89% of it, Yogg falling
0.106%/s (0.128). Seven stood 74-85 yd from the ranged spot (station reach 43.5) and lived 86-205 s: 12% at +171 to
+181 s, 2 killed (uld3 603_4: 81%, 84 yd, dead at +162 s, pets on Yogg 7%). The two within reach (20-24 yd): +153
and +156 s, both killed. Its curses barely land (Apathy on 0.05 raiders). The pets' ~6k/s is 0.010%/s of Yogg, half
the slower fall. Moving them is Q11 again: a question.

**Second, a bug: Brain Link pairs below** (independent, small). A pair linked before the click goes down together
and keeps the link; `YoggSaronBrainLinkTarget` walks no bot under z 300 and `YoggSaronTickIllusionShare` gave each
end its own tentacle or group. uld27 603_28: Ulecah and Ulecay in Icecrown 23-38 yd apart from 7:46 to 8:11, 24
ticks each, Sanity 46 → 0. Window 107: 454 ticks below (103: 126, 105: 296), Icecrown 167, Stormwind 165, Chamber
102, Brain 20; ten pairs with 10+ ticks, two with a healer.

**Built** (Yogg-only; 10 and 25; any Keepers; a player partner leads).

- `YoggSaronLinkedTentacle` (`YoggSaronIllusions.cpp`, share tick): a bot whose Brain Link partner is alive in its
  room takes only the partner's target (a healer partner: the tentacle nearest it); of two bots the lower GUID
  leads. Share `linked`; its own tentacle or group stays latched. `YoggSaronBrainLinkPartner` split out.
  Review: a leader with nothing left takes the partner's target too; `staged`, it sent the partner back to
  its own group.
- Reader `--phase2` `Brain Link below`; test `link_ticks_below`.

pb-check green.

**Next window.**

| | A | B | C |
|---|---|---|---|
| `Brain Link below` ticks (107: 454, 7.6 a pull) | under 2.5 a pull | under 2.5 | under 2.5 |
| Raiders with 10+ ticks below (20) | 0-2 | 0-2 | 0-2 |
| Insane below (5) | 0 | 0 | 0 |
| `linked` shares | 3+ | 3+ | 3+ |

**Back out r63** if waves with a `linked` share open their door 2 s or more later than the rest (`--cycles`) or
four-wave pulls pass 13. **Back out the bench line** if two raiders go Insane below in pulls without a link below.

**Q21. Pets and a far leftover Corruptor (Q11 asked again, now with kill counts).** Recommended: (a). Sometimes phase
3 starts with a nearly full Corruptor Tentacle from phase 2 standing 74-85 yd from the raid. The pets (about six, ~1k
damage a second each) then spend 86-205 s killing it, because Q11 (b) keeps them on it. In those pulls Yogg reaches
12% about 30 s later, and that time decides most wipes: 2 of 7 such pulls were kills, against 51 of 59 with the pets
on Yogg. The Corruptor itself costs little: its curses get dispelled.

- (a) Pets skip a Corruptor over 50% that stands outside the ranged station's reach (43.5 yd from the ranged spot)
  and hit Yogg; one in reach or under 50% they still kill. About 6k a second more on Yogg, half of his slower fall in
  those pulls.
- (b) Keep Q11 (b): pets kill any leftover Corruptor first.
