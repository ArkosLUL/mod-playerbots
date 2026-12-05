# Polish log: Yogg-Saron (25-man, Freya only)

## State

**Setup.** Trace slug `yogg-saron`, raid `uld`, DC scenario `uld-yogg`: start 84 yd out. Keeper mask Freya only by the
user's decision, so every kill counts as the hard mode chosen. Reader `tools/botobs/bosses/yogg_saron.py` (`--help`),
tests `test_botobs.py` and `tools/nativetest/yogg_*_test.cpp`; rounds 1-63 in `history/yogg-saron.md`. **Pools 7, 8,
13, 14, 15, 26 were re-geared between windows 95 and 96: out of every comparison with windows up to 95**. Traces: pet
guids carry tag 2 (`guid >> 32`), guardians and totems 1; `dmg` rows are damage on the roster only, so who hit a
creature reads off the snapshot targets and the `cast` rows; creature auras are not recorded.

**Fight model.**

- **Phase 1** (113-156 s). Clouds orbit at 15.3 / 20.9 / 27.4 / 41.4 / 48.4 / 54.1 yd at 2.0 yd/s (the reader; the
  code still holds 11.6-60.8 at 3.0, Q1 step 2). Bot tanks pull Guardians onto the stack (6.5 yd), melee stand in it
  and eat every nova (75-95% of a bar, median 15.6k, tail 25k), the back line holds 21.5 yd. Sara needs ~11 deaths
  inside 15 yd. A nova gap (6 s), a chain rule, a non-tank AoE hold and a free low Guardian taking the focus back
  space the novas. Rogues (Feint since r53) and the enhancement shaman die from full.
- **Handover** (Sara's death to the ring, 18 s). The tanks take the Guardians (2.1 alive) to the anchor (21.5 yd,
  bearing 109°) and finish them with the ranged; the melee wait at the ranged spot (r62). Novas there kill 0-2 melee a
  design a window, Sara's own nova 2-4 out of reach; 1.1-1.9 Guardians reach the ring; clouds lose auras at +4 s.
- **Phase 2** (265-356 s). A portal wave every 80 s; the brain team (10, melee first, exactly one healer) clears an
  illusion room, then the Brain until Induce Madness; three waves need 23.3% each. Four waves in 108: A 3, B 2, C 1 of
  20 (107: 4, 5, 2). The door opens at +18 to +25 s (+0.7 s for each melee a ranged replaces, +0.11 s per second of
  Reprisal hold, +1.1 s per second of mean entry), the walk to the Brain takes 10.7 s, the team leaves with 4.4 s. A
  melee more in wave 3 is worth ~1.9% of the Brain. A trip costs a median 10-12 Sanity, p99 36-40. A Brain Link pair
  that goes below together keeps its link (only a 10 yd vertical gap breaks it): 2 Sanity a second each past 20 yd.
- **Phase 3** (Brain at 30%, Yogg set to 30% of 57.2M). With no Thorim no Immortal Guardian (571.5k) dies; one spawns
  every 10 s 38-48 yd from Yogg (the ranged spot is 39 yd out), rooted 4 s unless hit, then goes to the roster's first
  melee, or on heal threat to a healer at the melee spot, unless a tank taunts it first; a hit inside the 4 s wakes it
  onto the hitter (r64). A Guardian swings at 1 + 1.8 per Empowered stack (health / 10, cap 9). Ranged take Guardians
  to 30% (the user's floor), heaviest pile first, lowest health within it, and burn Yogg under 12%; melee put ~58% on
  Yogg, 25-30% on beacon-healed Guardians (only to 12%), 6-8% in gazes. Shadow Beacon (+45, ~91, ~137, ~183; heals
  ~11 s later) marks 3 Guardians, dragged to lanes by pre-staged draggers; a mark left within 20 yd of the pile at the
  heal resets it (0-20% → 30-50% in 6 s) and the tanks die in the next 20 s. Pets kill a leftover Corruptor however
  full (Q11 (b)); a full one 74-85 yd off the ranged spot holds them 86-205 s.
- **Raiders dead at phase 3**: nobody, 42 of 52 killed; somebody, 3 of 8 (107: 33 of 51, 0 of 9).
- **The end** (108): 58 pulls reached 12%; by +150 s 26 of 31 killed, later 19 of 27; the 2 others were four-wave B
  wipes. Crossings at +152-166 s land just past the third heal (~+148 s), so the burn takes two. Median crossing with
  pets on Yogg: A 145.9, B 154.0, C 143.4 s. Eleven pulls had the pets under 60% on Yogg to 12% (6 killed).
- Before 12% Yogg falls 0.13%/s, after 0.22-0.25 (0.27 in a heal's 20 s, 0.14 in gazes), so the burn takes 40-48 s.
  The first tank dies a median +35.2 s after 12% (A 35.1, B 29.5, C 36.9; 24 pulls lost none).

**Compositions** (window 108: r63, 2 pulls a pool).

| Design | Clean | Kills (107) | In 3 waves | Killed in 3, in 4 | Killed with nobody dead, with bodies (bodies) | 12% by +150 s, later: killed |
|---|---|---|---|---|---|---|
| A | 14 of 20 | 17 (11) | 17 | 15 of 17, 2 of 3 | 17 of 19, 0 of 1 (2) | 12 of 13, 5 of 7 |
| B | 10 of 20 | 13 (12) | 18 | 13 of 18, 0 of 2 | 13 of 16, 0 of 4 (10) | 6 of 6, 7 of 12 (2 never) |
| C | 10 of 20 | 15 (10) | 19 | 14 of 19, 1 of 1 | 12 of 17, 3 of 3 (3) | 8 of 12, 7 of 8 |

**Open failures, ranked (window 108).**

1. The end: 13 of 15 wipes died after 12% (lowest 1.7-5%). Pets under 60% on Yogg in 5 (Q21); 5 crossed by +150 s and
   lost the tanks at +22-39 s (Q18 stays); B's pace (12 of 18 crossings late).
2. Fresh Guardians on non-tanks: stasis releases (r64, 29 woken, 14 killed); the first phase 3 Guardian on the
   surfacing first melee at +4 s (5 pulls; 107: 9); taunts running out short (14 died); healers at a mark + 15-20 s
   after a Growl fades.
3. Brain Link ticks below in A (3.7 a pull): ranged pairs on one target 21-28 yd apart at cast range, a follower
   before its leader has a target, a healer partner walking off, melee on opposite sides of the Brain.
4. Raiders dead when phase 3 opens: B 4 pulls (10 bodies), none killed. Four waves: 6 (both never-12% wipes).

Leads (questions if picked): a tank under Sara's Fervor runs with its Guardians; a paladin's or DK's drag taunt as
late as a hunter's shot; a handed-on mark taunted from the pile; failed marks (103: 12 of 603); a Crusher's cone on
the melee stack at the first wave; a health-gated nova gap; Reprisal holds resuming under 70%; a ranged bot inside the
room only at 0:46-0:49; pets' splash on a stasis Guardian (a Felguard's Cleave 6 in 108); `--phase3` `phase 2
leftovers` misses a tentacle first sampled after phase 3 opens (uld20 B 603_21 1796473674: a full Corruptor 48 yd out
held the pets 99%).

**Shared code, not Yogg's.** Window 101 pulled before the paladins had blessed (44 of 63 after the pull).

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
  reprisal hold while a healer comes; r49 no cloud hazard in the handover; r52 a bot tank keeps a dragged mark; r54 a
  stager stops in a gaze; r55 a hunter shoots a mark only where its heal misses the pile, the roar's presser keeps
  Concentration; r57 portal walk round Death Rays, farthest tentacle first, the Brain's finish by the team's pace; r58
  exit lead 1.0×, poison hold; r62 Q20 (a) and (b).
- Kept by the user's choice: r44-r45 marks fullest first, Wrath held for Divine Protection (Q12 (a)); r51 Heroism at
  12% (Q13 (a)); r56 saves under 13%, chained (Q15 (a)); r58 a dragger's save before its heal (Q16 (a)); r60 melee
  leave a beacon-healed Guardian under 12% (Q18 (a)).
- Partial: r50 a bot tank leaves a held phase 1 Guardian (fixed in B and C, working in A); r53 rogues Feint the nova
  (fixed in C, working in B, not in A); r59 drag lanes and hunter drags (fixed in A and B, working in C); r61 room
  healer, flee and facing fixed, the walk in from 120 yd not; bench line 50 on the last trip kept (0 Insane in 108).
- r63 a Brain Linked bot below takes its partner's tentacle (share `linked`): fixed in B and C, working in A.
- r64 non-tank areas held off a Guardian the threat gate refuses, Starfall off in phase 3 (`yogg.p3reach`): unread.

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

**Open questions.** Q21 (round 63 in history, unanswered): pets skip a Corruptor over 50% outside the ranged station's
reach and hit Yogg (a, recommended), or keep Q11 (b). 108 adds 5 wipes with the pets under 60% on Yogg.

## Round 64 (2026-12-05, window 108: round 63, 60 valid pulls)

**Data.** `w108-yogg-saron.md`; the 60 traces through `--phases`, `--cycles`, `--sanity`, `--burn`, `--rez`,
`--phase2`, `--phase3`, `--burnmelee`, `--saves`, window 107's 60 as the base. Scratch: Brain Link ticks below by
pair, door times of `linked` waves, the end by crossing time and pets on Yogg, each phase 3 Guardian's first victim
against its spawn and the casts before it, Starfall's casts and stars by target.

**Deaths (60 pulls).** Guardian melee 639 (the wipes), Shadow Nova 40 in 23 pulls, Death Ray 9, Curse of Doom 7,
Lunatic Gaze 7, Squeeze 5, Drain Life 5, Hand of Sacrifice 3. Insane below 0.

**Stop rules.** Not polished: clean A 14, B 10, C 10 of 20. Not stuck: a new root cause, not the end's saves (r56),
melee under 12% (r60) or the far Corruptor (Q21).

**Verdict on r63: fixed in B and C, working in A.**

| | A | B | C | wanted |
|---|---|---|---|---|
| `Brain Link below` ticks a pull (107) | 3.7 (6.3) | 0.9 (9.8) | 1.0 (6.6) | under 2.5 |
| Raiders with 10+ ticks below (107) | 4 (6) | 0 (8) | 0 (6) | 0-2 |
| Insane below (107: 5 in all) | 0 | 0 | 0 | 0 |
| `linked` shares | 19 | 8 | 15 | 3+ |

A's ticks: ranged pairs on one target 21-28 yd apart at cast range (uld25 Stormwind, uld7 Icecrown), a follower before
its leader has a target (uld25 Chamber 7:28), a healer partner walking off (uld1 Chamber), melee 28-31 yd apart round
the Brain (uld13). No back-out met: `linked` waves opened their door a median +20.1 s against +19.7 (A 21.3 / 19.6,
B 20.0 / 19.7, C 19.9 / 19.6); four-wave pulls 6 (A 3, B 2, C 1; 107: 11); no Insane below, so the bench line stays.

**The end, not picked.** 15 wipes, 13 past 12%. Pets under 60% on Yogg (Q21): uld1 A, uld5 B, uld20 B, uld29 B, uld3
C. Crossed by +150 s, tanks dead at +22-39 s: uld25 A, uld12 C twice, uld15 C, uld21 C. Others: uld16 A, uld2 B (a
tank before 12%), uld23 B. Its bot-rule cause is Q21, still with the user; nothing built for it.

**Picked: stasis releases** (independent, small). A fresh Guardian is rooted 4 s; a hit ends that
(`JustEngagedWith` → `EngageFromStasis`, `boss_yoggsaron.cpp:2018`, `SetInCombatWithZone`) and it swings at the
hitter, a non-tank dying in one swing. 108: 1039 phase 3 Guardians seen from their spawn, 29 woken onto a non-tank (A
12, B 10, C 7) killing 14 (A 1, B 8, C 5); 107: 34, killing 22. By the cast: Starfall 7, a Felguard's Cleave 6,
Thunderstorm 4, Deep Wounds 2, one each of Heroic Strike, Blade Twisting, Sinister Strike, Explosive Shot, Holy
Vengeance, Fire Shield, Thunderstomp, none 3. uld9 C 603_11 9:53: Ulddan's Thunderstorm woke one, 3 died; uld17 B
603_18 +156.8 s: Uldlas's Starfall, Uldlas and Uldlav died.

Root cause: `YoggSaronPhase3AreaMultiplier` (`YoggSaronMultipliers.cpp`) held only its named list, and measured only
round the target. Thunderstorm, Divine Storm, Whirlwind and Bladestorm centre on the caster, and Starfall passed
nothing: its spell is a self aura whose trigger 53198 hits 2 random enemies within 30 yd of the caster each second for
10 s, from a ranged spot on the spawn ring. Of 106 Starfalls in phase 3 only 4 had an untanked Guardian within 34 yd at
the cast, so a cast-time test misses the next spawn; its stars hit Guardians 1711 times and Yogg 312 (~5 a pull).

**Built** (Yogg-only; 10 and 25; any Keepers; a player is never held).

- `YoggSaronPhase3AreaMultiplier`, before the worth count: a non-tank's `HitsNeighbours` action, named-list action or
  periodic trigger hitting enemies holds while a Guardian the threat gate refuses stands within its reach (largest
  effect radius, the trigger's included, else 8 yd, plus the Guardian's 4; round the caster for caster and cone
  targets, else the target). A lasting area also holds while that reach touches the spawn ring
  (`…_GUARDIAN_SPAWN_MIN_RANGE` 38): Starfall is off at the ranged spot, Bladestorm at the melee spot is not.
  `yogg.p3reach` `<action> fresh <guid>` / `<action> spawn`. Pets are not covered. Review: a periodic trigger
  counts only if its spell has a radius, so Arcane Missiles' single-target one is not held.
- Reader `--phase3` `stasis releases`; test `stasis_release`. Boss doc: the hold, Starfall's targeting corrected.

pb-check green.

**Next window.**

| | A | B | C |
|---|---|---|---|
| `stasis releases` (108: 12, 10, 7) | under 8 | under 7 | under 5 |
| Raiders those killed (1, 8, 5) | 0-1 | under 4 | under 3 |
| Starfall and Thunderstorm among the causes (11) | 0-1 in all | | |
| `yogg.p3reach` | `starfall spawn` with a balance druid | | |
| r63: Brain Link ticks a pull, Insane below | under 2.5, 0 | under 2.5, 0 | under 2.5, 0 |

**Back out r64** if the median crossing with pets on Yogg comes 5 s or more later in a design (145.9, 154.0, 143.4)
or kills fall under 40 (45).
