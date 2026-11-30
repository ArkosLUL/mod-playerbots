# Polish log: Yogg-Saron (25-man, Freya only)

## State

**Setup.** Trace slug `yogg-saron`, raid `uld`, DC scenario `uld-yogg` (`DcTestDungeonRegistry.cpp:512-525`): drop
at (1866, −24), start (1896, −25, 332.3) 84 yd out, doors close 15 s after the pull. Keeper mask Freya only, written
as instance data by the user's decision, so every kill counts as the hard mode chosen. Reader
`tools/botobs/bosses/yogg_saron.py` (`--summary` is `--phases` and `--burn`; also `--room`, `--pets`, `--rez`,
`--brain` `before the healer`, `--phases` `front line stepped back to the middle` and `the nova after Sara's`,
`--threat` `held low Guardians ... as a bot tank's target`, `--burn` `lust`, `--phase3` beacons `a bot tank on a
dragged mark`, `stagers over 5 yd off their spot` and `hunter shots by the nearest Guardian under 90%`, `--novas`
`rogues in phase 1`), tests `tools/botobs/tests/test_botobs.py` (`YoggPhases`), native test
`tools/nativetest/yogg_pile_test.cpp`; rounds 1-54 in `history/yogg-saron.md`. A report's deaths by mechanic count voided pulls too. Traces are RaidObs schema v17; pet
guids carry tag 2 (`guid >> 32`), guardians and totems 1; a pet's `cast` rows are the only sign it attacks; `dmg` rows
are damage on the roster only, so who hit a creature reads off the bots' snapshot targets (column 7); creature auras
are not recorded (a beacon heal reads off its `cast`).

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
  illusion room, then the Brain until Induce Madness. Brain per wave 1-3 ~20%, so four waves end it; a fifth loses
  the pull. Melee lost in phase 1 shrink the brain team and the platform's stunned damage, so tentacles pile up and
  never-crossing pulls open phase 3 on leftovers.
- **Phase 3** (Brain at 30%, Yogg set to 30% of 57.2M). With no Thorim no Immortal Guardian (571.5k) dies; one
  spawns every 10 s and goes to the roster's first melee, then on heal threat to a healer at the melee spot unless a
  tank taunts it first. A Guardian swings at 1 + 1.8 per Empowered stack (health / 10, cap 9). Ranged take Guardians
  to 30% (the user's floor), heaviest pile first, lowest health within it, and burn Yogg under 12%; melee put ~58%
  on Yogg, 25-30% on beacon-healed Guardians (the user's choice), 6-8% in gazes. Heroism at the 12% crossing (r51).
  Shadow Beacon every 45 s (+45, ~91, ~137, ~183) marks 3 Guardians, dragged to lanes by pre-staged draggers; a mark
  left within 20 yd of the pile at the heal resets it (0-20% → 30-50% in 6 s) and the tanks die in the next 20 s.
- **The clock decides the pull** (r39-r55). Kills crossed 12% by +132-187 s, most by +157; after 12% Yogg falls
  ~0.20%/s, before it 0.11-0.14%/s. A tank dies to 2-4 hits of 10-25k inside 2.5 s, from a 50-100% bar, with 2+
  Guardians at 70%+ on it; failed beacon drags put them there (13 of window 90's 21 wipes had a mark's heal reach
  3+ others before the first tank death).

**Compositions on r54 (window 90, fea718ac9; 30 pulls, 60 more of the same build not read).** None meets the done
rule (kills A 4, B 3, C 2 of 10; clean A 3, B 2, C 2).

| Design | Kills | 12% by +150.3 s | Crossed late | Never under 12% |
|---|---|---|---|---|
| A | 4 | 5, 4 killed | 2, 0 killed | 3 (uld10, 16, 25) |
| B | 3 | 3, 2 killed | 5, 1 killed | 2 (uld2, uld14) |
| C | 2 | 4, 1 killed | 3, 1 killed | 3 (uld3, 6, 12) |

Window 88 (r53): A 14, B 7, C 8 of 20. Kills per 10 over twelve builds: A 4-8, B 0-3.5, C 1-4.5.

**Open failures, ranked (windows 88 and 90, 51 wipes in 89 phase 3s).**

1. Failed beacon drags: 39 of 825 marks before a tank death reached 3+ others, 23 after a hunter's shot from under 18
   yd of the pile (r55). Left: 3 s taunts the pile tank takes back (uld26 10:44), an uncut Drain Life.
2. Tanks with no cooldown left at the end: 16 wipes ended with Yogg at 5% or less (Q15).
3. Never-crossing pulls 18: phase 2 leftovers (uld3's ranged on them all 100 s, uld6), a fifth portal wave.
4. Shadow Nova (26 deaths in window 90).

Leads (questions if picked): a health-gated nova gap (novas 7 s apart killing a melee each late in phase 1); mark
kicks too slow for the hunter's run; a chain floor keeping the next Guardian above ~45%; B's bear never battle
rezzes; ranged on a Corruptor in station reach (Q11 (b)).

**Shared code, not Yogg's.** Kings missing on rogues, warriors or DKs in some pulls (first deaths: A rogues 4 of 8,
B 6 of 16; A warriors with no blessing 4 of 10), paladins still blessing in combat at +25 s.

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
- r49 no cloud is a hazard in the handover (`YoggSaronCloudsCanWake`): fixed.
- r50 a bot tank leaves a phase 1 Guardian the gap or chain holds (`yogg.p1leave`): fixed in B and C, working in A.
- r51 Heroism at the 12% crossing (Q13 (a)): working; kept by the user.
- r52 a bot tank drops a dragged mark it still targets (`YoggSaronTankLeavesDraggedMark`, `yogg.tankhold` `leave
  mark`): fixed (pulled back by a bot tank 5 → 1 in ~600 marks, `leave mark` in 49 of 60 pulls).
- r53 a rogue Feints the phase 1 nova (`YoggSaronNovaFeintFor`, `yogg.novadef` `feint`): fixed in C (rogue nova
  deaths 1 in 60 pulls, were 8), working in B (6, was 9), not in A (5, was 5); 59% of the hits under Feint.
- r54 a stager short of its spot keeps walking through a gaze (`YoggSaronBeaconStageWalking`, `yogg.gaze`
  `stage`): fixed (off their spot with a gaze 19 of 183, were 132 of 320).
- r55 a hunter shoots a mark only where its heal misses the pile (`yogg.beaconshot`), a missed class taunt hands on
  after 0.3 s, the roar's presser keeps Concentration: unread.

**Tried and rejected.**

- User declined: a beacon-healed Guardian left alone (r3), phase 3 ranged on the lowest Crusher only (r7), a
  ranged-first brain team (r8).
- r9 joining any live tentacle (joiners 53-85 yd out); a low-mana healer sent last (r13); melee stepping out of
  the phase 1 nova (late on 44 of 74, woke Guardians); the tanks' area damage in the phase 1 hold (r20, Guardians
  off a tank twice as often); hunters Misdirecting fresh Guardians (r27, 4 raiders killed); piles by head count
  (r35); the heavier tank waiting out the lighter one's taunt until the ring (r37 draft: 9 of 214 takes moved); a
  handover walk lead holding the middle (bots still in the ring when it lit, boss doc). Feint in the shared
  defensive table (r53): it cuts area damage only, and that table's callers plan single-target hits too.

**User answers in force.** Done rule (2026-11-28): polished at 8 of 10 kills per composition on one build, whatever
the deaths. Keepers: Freya only. Phase 3: no leave-alone for healed Guardians; ranged take Guardians to 30% and keep
DoTs (Flame Shock included) on Yogg; a bot tank taunts a fresh Guardian on a non-tank before a swap while the holder
is over 35%; two piles 15 yd apart at the melee spot, fresh Guardians to the lighter pile, the swap kept for a tank
under 50% (Q7); the ranged take the heavier pile's Guardians first, to 30%, lowest health first (Q8 (a)). Q9 (a)
(2026-11-28): the pile work is closed; the next rounds aim at Yogg's pace to 12% by +150 s, bugs first (melee lost
before phase 3, B's phase 2 tentacle build-up, Death Rays on phase 2 walks, the brain team's return), a question
when one needs a new tactic. Q10 (a) (2026-11-28): in phase 3 proper pets with no killable leftover attack Yogg,
not their owner's Guardian. Q11 (b) (2026-11-28, kept): phase 3 pets keep killing a Corruptor however healthy,
since its curses cost dispel GCDs; never move them off it, kill it faster instead if it matters. Q12 (a)
(2026-11-28): a hunter with Deterrence ready claims a beacon mark before a paladin or DK with no defensive ready.
Pet autocasts (2026-11-29): r46's toggle for pets summoned in the fight stays Yogg-only (kept as is).
Rebirth form (2026-11-29): r47's form exit for Rebirth stays Yogg-only; the shared caster form mana line is kept.
Q13 (a) (2026-11-29): Heroism is held for the burn, cast when Yogg crosses 12% instead of early in phase 3; the
12% line stays.
Phase 2 goal: start phase 3 with at most one Crusher. Brain team melee first, exactly one healer; a finished bot
waits at the stage unless a live tentacle stands within 40 yd of it; the room healer heals a reprisal-held bot
first; exit lead 1.2×; the swap deferral covers any Guardian on a raider. Diminish Power: a bot tank breaks a
Crusher's channel once bots carrying its stack are below (Q2). Cloud geometry (Q1): re-derive phase 1 positions from
the measured orbits, one navprobed position change per round, the melee core first, picked only when it ranks
first. Phase 3 burn (Q3): under 12% the ranged leave the Guardians for Yogg. Healers hold the phase 3 melee spot at a
known cost. A feral druid drags last. Draggers are pre-staged. Left alone by choice: the shaman's Reincarnation onto
the stack, late Guardians woken by the back line, the raid working the next Guardian while a low one waits out its
gap. Q5 and Q6 dropped as overtaken by the refactor: ask again only if a window shows them anew.

Q14 (2026-11-29, no to (a)): Thorim stays caged, Freya stays the only keeper: more than one keeper is not a
hard-mode kill (the user). The done rule is unchanged; the Guardian wall is to be solved inside Freya only.

**User answer.** Q15 (a) (2026-11-30, yes, for one window; not built): hold the bot tanks' long buttons and the raid's saves until Yogg is under 13%, then chain them (round 55's text).

**Open questions.** None.

## Round 55 (2026-11-30, window 90 on build fea718ac9: round 54, 30 valid pulls)

**Data.** Report `window90-yogg-saron-25n-job2.md`, all 30 read with `--phase3`, `--burn`, `--novas`, `--phases`.
Scratch over windows 88 and 90 (90 traces): first tank deaths (pile weight, hits, cooldowns ready), every mark's
taunts and the others its heal reached, hunter shots against the pile, roars. Snapshot gaps 250 ms, no server lag.

**Deaths (30 pulls).** Guardian melee 648, Shadow Nova 26, Lunatic Gaze 64164 10 (7 after the first tank death, one on
a staging hunter), Drain Life 10, Death Ray 6, Deafening Roar 4, Crush 2, Squeeze 2, 64168 2, script kill 2, others 1
each.

**Verdict on r54: fixed in A, B and C.** Stagers over 5 yd off with a gaze: A 7 of 60, B 5 of 69, C 7 of 54 (132 of
320 before), 15 of 117 without one; 140 `stage` rows. Guards: one stager killed in a gaze walk (uld16 9:53), draggers
killed before the heal 23 of 323. Drags still failed (18 of 270 marks before a tank death reached 3+ others, 21 of 555
in window 88), for the cause below. Kills 9 of 30 (29 of 60 before), no regression call from one build.

**Stop rules.** Not polished (A 4, B 3, C 2 of 10). Not stuck: the drags were picked in r54 (gaze, fixed) and before
with other causes; this one is new.

**Picked: a hunter shoots its mark into the pile, a bug.** `HunterDrag` (`YoggSaronActions.cpp`) cast Distracting Shot
as soon as the mark had 5 s left, wherever the hunter stood. A staged hunter stands on its lane spot by then. A hunter
that takes a mark over (the first dragger's taunt missed, its 3 s ran out, or it died) is at the ranged station, 20 yd
from the piles, or on the walk to the north or south spot (42-44 yd, 6 s), which passes them. Once the shot lands
Deterrence stands it there and the mark stops 3-6 yd short of it. Hunter's distance to the nearest unmarked Guardian
at the shot, windows 88 and 90: under 18 yd 61 shots, 25 heals reached 3+ others; farther 101 shots, 7. Window 90: 11
of the 18 failed marks (uld4, 7, 9, 14, 15, 19, 23, 24, 25, 26, 30). uld14 (603_43): Ulegai's Dark Command missed
9:51.31, hunter Ulegaj claimed 9:52.81, shot 9:56.22 from (2006, -16), the mark stood at (1999, -17) to its heal at
10:01.50, 4 others reached. A first dps taunt that had not taken 1.6 s on is common: 22 of 206 in window 90, 45 of 423
in window 88 (magic hit, dps at the melee cap), each found only after 1.5 s.

**Fix.** `YoggSaronBeaconHunterStand`: with 5 s or less left the hunter shoots on its lane spot, or 26 yd from every
unmarked Guardian under 90% (the heal's 20 yd plus the mark's stop), else only when the mark's run out (1 s + 12 yd/s)
needs all the time left. With no time for its lane it walks to the nearest such point in shot range (collision-checked
sweep, latched, searched at most every 0.5 s, ties toward its lane), and once the shot holds it stops where it is
clear, where it used to walk on past the pile. From the station that point is 8-12 yd outward, on floor bots walk in
every trace (x 2022-2037); 52 of the 61 near shots had the time for it from their claim. A class taunt whose aura is
not on the mark after 0.3 s counts as `missed` at once (`...BEACON_TAUNT_BOUNCE_MS`), hunters excepted. Yogg-only;
without Thorim only, 10 and 25 alike; only bots claim marks, so a player changes nothing. Reader: `--phase3` `hunter
shots by the nearest Guardian under 90%` (`shot_bands`, `test_shot_bands_...`). pb-check green (58 TUs).

**Second fix: the paladin covering Deafening Roar dropped its aura in the cast, a bug.** Pressing Aura Mastery puts it
on cooldown, so `YoggSaronRoarPaladin` named the next paladin and `YoggSaronRoarAuraHeld` let the presser go: a ret
put Shadow Resistance or Retribution back 0.5-1.2 s into the 2.3 s cast, 64364 ended and the roar silenced the raid 4
s (uld1 603_32: press 9:50.81, Concentration off 9:51.28, 25 silenced 9:53.00, its three beacon taunts 3.7-4.0 s
late). Every holy paladin's press held, its class aura being Concentration. 49 of 280 roars (15 of 96 in window 90, in
15 pulls; 34 of 184 in window 88), the +30 and +90 s ones most, the second on the second beacon's claims. Now the
presser holds while its own Aura Mastery runs and nobody else switches once the roar is claimed. 25-man only, as the
roar.

**Next window.** `hunter shots ... under 18 yd` under 5 per 30 pulls (was 61 in 89), `yogg.beaconshot` mostly `spot`
and `clear`; marks reaching 3+ others before a tank death under 3% (7% in window 90, 4% in 88); `missed` 0.3-0.5 s
after a bounced taunt; no `Deafening Roar` line with a press and 12+ silenced (was 15 of 96). Guards: hunters killed
before the heal no higher than 5 of 62, ranged killed by a healed mark near the station none, no hunter back and forth
between two spots.

**Question Q15 (to the user): when should the tanks' big cooldowns and the raid's saves be used in phase 3?** Today
each bot presses them when its class rules see somebody low, mostly in the first minute with 1-3 Guardians on a tank
(window 90's bears: Frenzied Regeneration at a median +36 s, Survival Instincts +54 s), and the healed-pile rule adds
one. Over 51 wipes (windows 88 and 90) 16 ended with Yogg at 5% or less, about 25 s short. Where a bear died first
both of those were still cooling in 14 of 15; where a paladin died first he had not pressed Divine Protection in the
phase in 4 of 17; Hand of Sacrifice was ready on a living paladin in 42. The last hits come inside 2.5 s, so no
low-health rule is in time. (a) Hold the bot tanks' long buttons (Survival Instincts, Frenzied Regeneration, Shield
Wall, Last Stand, Divine Protection, Icebound Fortitude), Hand of Sacrifice, Pain Suppression and Guardian Spirit
until Yogg is under 13%, except on a pile a failed drag healed or a tank under 25%; from there a tank with 2+
Guardians at 70%+ on it always has one running, its own first, then the raid's in turn. (b) No hold, only the chain
under 13% with whatever is ready. (c) Leave it. Recommended: (a), for one window.

**Seen, not picked.** uld3's ranged spent all of phase 3 on two Crushers and a Corruptor. Nothing walks a dragger
toward a mark out of taunt reach (uld10 9:47, 2.3 s late; 7 marks in 90 pulls).
