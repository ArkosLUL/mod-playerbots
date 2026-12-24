# Polish log: Anub'arak (25-man heroic)

Trace slug `anub-arak`, raid `toc`, DC scenario `totc-anubarak`, pools `toc1`-`toc30` (design A/B/C by
(n-1) mod 3), 3 tanks and 5 healers at 25. Reader `tools/botobs/bosses/anub_arak.py` (`--help`; for this
round `--ahead --window <report>`), tests in `tools/botobs/tests/test_anub_arak.py`. Mechanics,
decisions and the roster table: `docs/raids/trial-of-the-crusader/anubarak.md`. Rounds 1-42: `git show
0d6a8c262^:docs/plans/raid-test-runs/polish/anub-arak.md` and `.../polish/history/anub-arak.md` there; round 43:
[history](history/anub-arak.md).

## State

**Fight model.** He submerges 80 s after the engage and 74.5 s after each emerge, for 66.3 s; phase 3 at
30%, Berserk at 10 min; 35.35M health. Heroic burrower waves (4, 753k each, 2 a side tank) land 11 and 56 s
into the first phase 1, 5 and 50 s into later ones, every 45 s in phase 3. A burrower off Permafrost under
80% submerges and comes back full. It chases to 5.0 yd and swings from up to 5.83. Spider Frenzy doubles its
attack speed per other burrower within 12 yd. Phase 3: Leeching Swarm takes 30% of current health a second
and heals him by it; a side tank dies under one burrower never, two 0.4% a second, three 5.6%.

**What kills raids** (60 pulls read one by one on r40-r42's code, 17 wipes by first tank death): the main
tank on his melee under the swarm 6, a side tank on the hold under a pair 4, a third submerge 4 (all A), the
opener with phase 1's leftovers alive 3, a tank patch lost in phase 2 1.

**Status on `59a710cf1`** (window 211, 30 pulls, r43): kills A 9, B 10, C 8 of 10, the done rule met; clean 8, 9,
7; median kill 7:47. Deaths: burrower melee 98 (9 pulls), Penetrating Cold 27, his melee 19, Impale 11, Mandibles
9, Shadow Strike 3. Side tanks lost to a burrower before phase 3: 2 of 30 pulls (`649_24`, on a wave with a tank
patch missing; `649_26`, in the submerge). Third wipe `649_15`, 3.2% left. Before, on `9aed8c1b4` (window 198,
r42): 5, 7, 10 of 10; clean 4, 5, 8; 7:44; burrower melee 201; 4 pulls losing a side tank.

**Open failures, ranked** (r43 and r44 each only carry out an order; r44's is 1 and 2):

1. The main tank under the swarm with the healers dry, its long defensives spent by +30 s: lost with the raid up in 9
   of the 58 pulls of the two builds that reached phase 3, 16 deaths (`--ahead --window`).
2. A side tank on the hold under a pair: 16 of 58 pulls, 27 deaths. Untried: the patch kept between tank and
   burrowers; the top-off line by what a tank holds. Sends from 26% (the study's proposal 3) are not agreed.
3. A's third submerge: phase 3 from 7:15 on. The user wants it after two submerges. Not looked into.
4. The opener: wave 7 on phase 1's leftovers.
5. Kiters dead to the spike before phase 3 (67 in 188 pulls), most on a `patch+hand` plan with no Hand.
6. Penetrating Cold 1.3 a pull; Shadow Strike 0.2.

**Fixes in place** (all kept, all work unless said):

- Side tanks: r1, r22, r24 long defensives kept for `Swarm`; r3 hold walks back up; r5 heroic jobs by class;
  r11 held means melee range (mixed); r16 the late wave is left to them; r17 holds 14 yd apart; r18 the
  stand-in; r34 no re-picked Cleave; r40 phase 3's leash and the send meet.
- Main tank: r6 long defensives until `Swarm`; r15 the druid stays in bear form; r36 no detours on the anchor.
- Damage dealers: r9 `left`; r22 side melee in the submerge; r37 (Q22 c) phase 3's ranged on the side whose
  tank holds more; r39 sends from 22% (kills 15 of 66 to 50 of 63); r38 no Life Tap or idle tools in the swarm.
- Stops: r7, r31 (Q20 a), r33 Shadow Strike stopped in its last 2 s; r18 Submerge stuns; r29, r30 area stuns.
- Healing and mana: r26 Cold saves; r32 Innervate, mana cooldowns from 70%, the warriors' shout; r35 mana hold
  (gains little).
- Kite: r42 (Q26) no kite ends on a tank patch, spike passes near one ranked down.
- r43: burrower pairs about 17 yd apart on patches 27-34.5 yd apart, the ranged's shared side, ground spells on
  the wave's shared point (decision 398). Safe, no faster (window 211).
- r44: tanks' heals timed to the next hits in phase 3. Not yet played.

**Ideas rejected** (reasons in the old log): burrowers held at the patch centre (melee crossed the slow);
holds 8 yd apart (Toctaz dead at 1:36); bigger hits on test tanks; forms between waves; backing up to the
centre; the rim crawl; a taunt cap; phase 3 waves left to the side tanks before his last 10 s; another bear
defensive order; the 4 s settle and the push's 0.75; ending the late wave's leave early; ignoring waves once
low; melee's Berserk pace as a cause; sends at once or one of a pair early; Heroism moved; a bare side's
burrowers sent under; more Submerge stuns. Of heals ahead, in r44's replays: a floor of 30 or 40% (38 and 36 of 43
tanks outlived, against 38 at 20%, for 38 and 54 casts a minute against 24), the swarm in the forecast (no tank more,
twice the casts), two healers (33).

**User answers in force.** Decision 415 (2026-12-24): heals ahead in the last phase for the main tank and the side
tanks, "we still need to protect main tank because borrowers hit too fast", none for the raid. Done rule: 8 of 10 kills per
composition on one build, whatever the deaths (2026-11-28); "Anubarak is good enough" (2026-12-05, `3aa1dd053`); decision 398 reopens him for this change
only. Q2: one code path with or without a real player, no bot-only branch. Q3: no re-issued hold walk. Q18,
Q19: five healers at 25H. Q20 (a): the late Shadow Strike stop stays. Q22 (c): phase 3's ranged on the side
holding more, the weaker tank's on a tie, melee keep their split. Q23, Q24 (a): sends from 22%. Q25: Light and
Vampiric Embrace stay, don't ask again. Q26: side patches never stop the spike's kite. The raid should reach
phase 3 after two submerges. Army of the Dead and sends from 26% (the study's proposals 2, 3): not agreed.

**Open questions.** None. Aiming the two tank patches 27-31 yd apart for every pull is dropped: a wave in one
spell's reach takes no more of his health (window 211).

## Round 44 (HEAD `711076b22`, judged on `9aed8c1b4` and `59a710cf1`, changed)

**Task.** `g-predict.PLAN.md` part 2: the shared predictive tank healing in phase 3, both on him and on the burrowers,
without feeding him more than it is worth.

**Read.** The 60 newest traces (30 a build, 2026-12-20 and 22; 58 reach phase 3) with `--ahead --window`, and a replay
of heals ahead and instants on them.

**The failure.** 17 of the 58 pulls lost a tank with 70% of the raid up, 43 deaths; only 12 went from 60% or more to
dead within 4 s, the rest were ground down. His swing takes up to 25-29k, 43% of the bear's 62k; a burrower at 9 stacks
of Expose Weakness 16-18k every ~1.2 s with its partner near. Together, in one heal's cast (1.7 s): 25% of the pool in
the median and 53% at p95 on him, 25 and 82% under burrowers. The healers are dry (40% mana a minute in, 22% after two),
and a cast heal is under way at 61% of those hits already: it is a matter of which tank gets it, and when.

**The fix.** `Jobs/AnubarakPredict.cpp`, rows at `ACTION_CRITICAL_HEAL + 12.8` (spike) and `+ 12.6` (ahead), over the
swarm's own urgent heals, under the walks and the rescues.

- Only a tank with him or a burrower on it, for the paladin's Beacon too. One with a carrier at risk or on its own
  floor stays out.
- Paladin, shaman and druid ahead, all healers on spikes.
- Review: a burrower going under doesn't count as a hitter, and a walking healer stays out too.
- Off the floor, not topped: 20%. The wave to come is already off in the forecast, so 20% is only for what no swing
  timer shows, Freezing Slash (11.5k) or a burrower's second swing (11-13k).
- The swarm itself stays out of the forecast: it takes a share of what is left and kills no tank.
- Replay: 38 of 43 deaths outlived (21 on spikes alone), 11 of 13 on him and 27 of 30 under burrowers, 24 casts a
  minute, 13 of them off the raid. The swarm takes 22.4k a second off the tanks against 22.2k.

**Next window should show** (25H, 30 pulls, `anub_arak.py --ahead --window <report>`)

| | Was (58 pulls: 28, then 30) | Aim | Back out |
|---|---|---|---|
| Pulls losing a tank in phase 3, 70% of the raid up | 17 (10, 7) | 4 of 30 at most | 9 or more |
| of them with him on it / under burrowers | 9 / 16 pulls, 16 / 27 deaths | 2 / 4 pulls | - |
| Kills | 49 (22, 27) | 27 of 30 at least | under 24 |
| The swarm off the tanks, a second to the first tank death | 23.3k (23.5, 23.2) | the same | over 26k |
| Healer mana at +60 / +120 s of phase 3 | 40 / 22% | the same | under 30 / 12% |
| Raid deaths a minute to the first tank death | 0.52 (0.61, 0.44) | the same | over 0.80 |

The share of hits with a cast heal under way (61%) has no aim: the replay leaves it where it is. If only raid deaths
meet their line, the druid goes back to the carriers first. A next lever if healers run dry: the top-off of a tank at
90% in the swarm's own heals, now that a hit's heal no longer hangs on it.
