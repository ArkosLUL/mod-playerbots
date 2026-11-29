# Polish log: Anub'arak (25-man heroic)

Reader `tools/botobs/bosses/anub_arak.py` (`--help` lists its sections;
`--summary` is the banner, `--p3open` and `--p3waves`), tests in
`tools/botobs/tests/test_anub_arak.py`. Older rounds: `history/anub-arak.md`.

## State

**Setup.** Trace slug `anub-arak`, raid `toc`, DC scenario `totc-anubarak` (3
tanks at 25 and 10, 4 healers at 25, 2 at 10). A window pulls each pool
`toc1`-`toc30` once (design by (n-1) mod 3, ten per design); a trace's instance
id is not its pool, map them through the report's pulls table. Names end in a
role slot: tanks `aa` (DC's main tank flag and its aggro start target: paladin
A and C, warrior B), `ab` (bear, B and C; A's holy paladin) or `am` (blood DK,
A), `az` (prot warrior A, prot paladin B, blood DK C). Heroic jobs by class
(r5): on him A `az` (warrior), B and C `ab` (bear); side tanks A `aa` + `am`, B
`aa` + `az`, C `aa` + `az`; side 1 is A `am`, B `aa`, C `az` (the DK in A and
C). Healers by guid: A `ab` holy paladin, disc, resto shaman, resto druid; B
`ac` holy paladin, disc, resto shaman, holy priest; C `ac` disc, `ad` resto
shaman, holy priest, resto druid (one class `tank` healer). `aa` is every
roster's lowest guid. The pools are all Alliance. The user's raid (all bots but
Deathsong, a human DK DPS; Horde) killed 25H on the old core: kills CT
`649_1_anub-arak_1794829976` and CU `649_2_anub-arak_1794938939`, wipe CV
`649_1_anub-arak_1795027085`; bear Ecoterrorist on him, side tanks Bulwark
(paladin) and Felesta (DK).

**Fight model (core `36aa5ea3b` since window 64).** He submerges 80 s after the
engage and 74.5 s after each emerge, for 66.3 s; phase 3 at 30%, Berserk at 10
min. Heroic burrower waves (4, level 83, 753k each, 2 per side tank) come 11 s
and 56 s into the first phase 1, 5 s and 50 s into later ones, then every 45 s
in phase 3 on the same timer (5:37.5, 6:22.5, 7:07.5 ...), so the late wave (2,
4, 6) lands 24-24.5 s before the submerge. A phase 1 takes no scarabs; a
submerge 11-12 (212k each, 20000 threat on a random player, a hit every 2 s
inside 7.7 yd, each adding a minute of Mandibles at 1,800 a stack per 3 s). A
burrower off Permafrost under 80% casts Submerge (67322, 2 s) and heals to full
2 s later, back 31 s on where it went down. A stun stops the cast, a kick can't
(PreventionType 0, r18); a stopped one tries again 16 s after its cast began.
Shadow Strike (40k, an interrupter per cast) is every burrower at once, 30 s
after the pull and every 30.5 s; Spider Frenzy halves its 8 s cast per other
burrower within 12 yd, a held pair's 4 s (r21). Penetrating Cold runs through
phase 2. A burrower chases to 5.0 yd and swings from up to 5.83 (r11); a side
tank holding two reaches 9 Expose Weakness stacks, a landed hit then 15-19k on
a bear, 13-15k on a DK, 11-14k on a warrior, 9-13k on a paladin (r3, matching
the user's tanks). **Spider Frenzy doubles a burrower's attack speed per other
burrower within 12 yd (r17)**: landed-hit gaps on a tank 2.42 / 1.27 / 0.65 /
0.32 s with 0 / 1 / 2 / 3 near, so three on one tank take 3 times a held pair's
swings, four 8 times. Phase 3: Leeching Swarm takes 30% of current health about
once a second, tanks live on heals plus a chained defensive; each phase 3 wave
must die inside its 45 s (r10). In the submerge melee dealt ~20k/s, nearly all
on scarabs, ranged ~50k/s, 80% on burrowers (r16-r21).

**Phase 1 budget (r14-r19).** A phase 1 gives him the raid's damage less the
burrowers and scarabs taken while he is up (`--p1budget`); 1M is 2.83% of him.
Window 70: he loses P1 30.7 / 29.2 / 30.5% (A / B / C medians; window 68 30.5
/ 29.2 / 30.9) and P1b 25.4 / 25.9 / 27.1 (27.3 / 26.1 / 25.8). Old core: raid
12.8-13.0M a P1b against CT, CU, CV's 14.8-15.0M (Deathsong 1.1-1.3M).

**What kills raids.** Window 70: 26 wipes, toc5 (B) in P1c, 25 in phase 3,
where the first tank death came a median 61 s in (5-134) and the rest follow.
Kills toc4, toc11, toc27 met wave 7 (6:22.5) at 15.9-19.6% and wave 8 at
3.4-11.8%. Before the first phase 3 tank death Penetrating Cold and the swarm
killed 68 non-tanks in windows 69-70 (cold 40, swarm 28), Mandibles 20. Before
phase 3 window 70 lost a tank in 7 pulls (window 68 9), 9 of 17 tank deaths in
a submerge, 8 to burrowers under the late wave (Q14). Phase 3 started at a
median 5:37.1 / 5:38.4 / 5:33.3.

**Compositions on f3e80e652 (window 70, r20's code, 30 valid pulls, kills A 2,
B 1, C 1).**

| Design | Clean / kills | Outcome |
|---|---|---|
| A | 2 / 2 of 10 (toc4 5, toc7 5 deaths) | 8 phase 3 wipes; tank deaths before P3 toc13 (P2b, P1c), toc25 (P1b) |
| B | 1 / 1 (toc11 4) | toc5 P1c wipe (both side tanks dead in P2b), 8 phase 3 wipes (toc2 after a third submerge); toc14 (P1c) |
| C | 0 / 1 (toc27 29) | 9 phase 3 wipes; the DK toc18 4 times, toc15 (P2b); toc9's bear standing in (P2b) |

Window 69 (r18's second build) A 1/3, B 0/1, C 0/1 clean/kills; window 68 A
2/3, B 0/0, C 0/0; window 67 A 1/1, B 0/0, C 0/0.

**Open failures, ranked.**

1. Phase 3 tank deaths: stuck, left by Q9 (picked r7, r8, r9, r11, r13); the
   four-in-one frenzy cascade (r17). r22 builds Q15 (window 70: phase 3 side
   tanks spent 25 of 55 long defensives at 50%+, 20 of 53 first phase 3 side
   tank deaths came after one).
2. Side tanks lost in the submerge under the late wave (picked r17, r18, r22 as
   Q14's build; stuck at r23 if still present): window 70 9 holder deaths in
   submerges, 10 burrowers carried into the next phase 1 (`--sidemelee`).
3. Mandibles (picked r19, r20; r20 works): deaths 29 → 13 (window 68 → 70).
4. Penetrating Cold and the swarm on non-tanks before phase 3's first tank
   death (68 in windows 69-70); unread.
5. Burrowers submerging back to full: window 70 73 of 162 casts went under,
   30.5 lives, 22.8 in phase 3; r19: the rest had no stun ready in reach.
6. Main tank first in phase 3 (window 68 12 of 28), its chain spent in the
   swarm's first seconds, as CT's bear's.
7. Opener: DPS dead in the first 35 s (window 70 toc2, toc6).
8. r11's costs: DPS pulls off a side tank within 15 s 64 to 120, never back on
   a tank 18 to 35, `before its tank` picks 186 to 432 (r12).
9. Main tank 120 s+ defensives outside phase 3 at 50%+ (window 68 A's warrior
   5 of 10), likely a dip under 50% between rows, unproven.
10. A running defensive blocks a ready long one (shared `RaidTankDefensive.cpp`).
11. Reader: `BURROWER_PERMAFROST_REACH` 6.389 assumes a burrower reach of 0.389,
    not 3 (`--p3waves` `unfrosted` likely undercounts).

**Fixes in place.**

- r1: heroic side tank 120 s+ defensives kept at 50%+ from the pull until
  `Swarm`. Verdict r2: works. r22 (Q15): through `Swarm` too; verdict due.
- r3: the hold walk backs up facing its burrowers while all are on Permafrost
  (`anub.backup`). Verdict r4: half works.
- r5: heroic tank jobs by class (Q2), the main tank taunts him off a bot side
  tank. Verdict r6: works.
- r6: heroic main tank keeps its 120 s+ defensives at 50%+ until `Swarm`, and in
  `Swarm` while one of its own runs; tanks with a job never snare-taunt.
  Verdict r7: works in A and B, partly in C.
- r7: the open Shadow Strike fallback skips side tanks and the pickup tank.
  Verdict r8: works in B; A and C unchanged.
- r9 (Q6): heroic phase 3 melee take their side's phase 1 leftover over the
  Berserk pace and him (`anub.dps` `left`). Verdict r10: works in B and C; kept.
- r11 (Q7): a burrower is held, for the 4 s settle and the 6+ stack call, while
  in the core's melee range of its tank. Verdict r12: works; since mixed.
- r15: the druid main tank stays in bear form all fight but for its own battle
  res. Verdict r16: works.
- r16 (Q10): each phase 1's late wave is left to its side tanks while both are
  usable (`anub.lateleft`) and dies in the submerge. Verdict r17: works in A and
  C, B's P1b flat; costs 5+ stack time, side tanks in the submerge and (r19)
  scarabs: the ranged leave them. Kept.
- r17: side holds turn apart until the two holds stand 14 yd apart, for patches
  under 28 yd apart, toward R's side. Verdict r18: works in every composition.
- r18 (Q11): heroic, while he is down and exactly one side tank is dead or
  marked, the main tank holds that side (`anub.standin`). Verdict r19: works
  (16 spans, main tank alive through all, 3+ on one side tank 8 runs to 1).
- r18 (Q12): a burrower casting Submerge gets a stun duty on the Shadow Strike
  list, victim first, only a stun in reach (`anub.stunner`). Verdict r19:
  works: under 137 of 147 to 69 of 152, lives back 57.5 to 30.2.
- r20 (Q13 a): heroic, while he is down a gathered scarab victim never kites
  (`anub.scarabkite` `stand`/`gather`), gathered melee DPS step into reach of a
  scarab within 10 yd of R (`anub.gather` `reach`/`scarab`). Verdict r21:
  works in every composition: Mandibles deaths A 7 → 4, B 8 → 6, C 14 → 3.
- r22 (Q14): heroic submerge side melee (`anub.sidemelee`, `anub.dps` `side`):
  the first two living melee bots of a side's group take its focus from its
  tank's first hold until it has no burrower. Verdict due.

**Ideas rejected.**

- r2: a bear side tank held in Dire Bear Form between waves (shifts back late).
- r1/r3/r6: bigger hits on the test side tanks: hit sizes and max health match
  the kills'.
- r3: backing up on the walk to the centre; r4: the rim crawl.
- r6: phase 3 healer throughput (first 40 s match the kills); blocking every
  tank button in the swarm chain.
- r7: phase 3 DPS split (matches CT's); r8: the refactor as a regression.
- r8: capping a side tank's class taunt at two; re-asking Q4 and Q5.
- r9: melee onto a leftover no focus takes.
- r10: leaving phase 3 waves to the side tanks before his last 10 s.
- r12: the bear main tank's phase 3 defensive order; spent tank patches under
  the second phase 3 wave.
- r13: the 4 s settle hold as the second wave's gap; defensives saved for it
  (the kills' side tanks had theirs cooling too; Q15 reopens it on health).
- r14: the push's 0.75 margin; phase 1 throughput as a strategy bug.
- r17: ending the late wave's leave when its side tank drops low (r16's lever):
  the side tanks die in the submerge, not while he is up.
- r18: backing r17 out: its mechanic improved in all three compositions, and
  the new P1c deaths come from a third burrower and Mandibles, not spacing.
- r18: the stand-in in normal (its main tank takes the submerge's scarabs) or
  with both side tanks unusable (all four; r21: the main tank marked, toc5).
- r19: more Submerge stuns: Kidney Shot and Maim need combo points on the
  burrower; the main tank's phase 3 chain as a bug (CT's bear opened it alike).
- r19: the gathered melee's out-of-reach scarab time alone (49-52% before r16,
  so not what rose).
- r21: Shadow Strike before phase 3: 7 of 370 casts landed; phase 3's come
  from the cascade's clusters casting in 0.25-2 s.

**User answers in force.** Done rule (2026-11-28): polished at 8 of 10 kills
per composition on one build, whatever the deaths. The boss doc's user calls
(east tank pair in heroic, DPS split by side, the push, keep killing phase 3
waves, battle res as is, focus once the side tank carries 6+ stacks, heroic tank
jobs by class, Heroism waits for phase 3, scarabs: spread the stacks, the victim
walks away). r1's defensive keep from the pull. Q1: polish with 4 healers. Q2:
built r5; one code path with or without a real player, a human tank keeps the
flag's job. Q3: no re-issued hold walk. Q4, Q5: dropped. Q6: built r9. Q7:
built r11. Q8: answered r13, its waiver ended. Q9 (2026-11-28): leave phase 3
and work phase 1's damage on him; a new failure needs no stuck waiver. Q10
(2026-11-28): built r16. Q11 (2026-11-29): built r18. Q12 (2026-11-29): built
r18 as stuns, since kicks can't stop Submerge. Q13 (a) (2026-11-29, built r20):
while he is down in heroic, a scarab's victim within 10 yd of the gather stands,
one outside walks to it, and gathered melee may step into reach of a scarab
within 10 yd of the gather; this sets aside "the victim walks away" for the
heroic submerge only, phase 1 and normal keep the kite. Q14 (2026-11-29,
built r22): in the heroic submerge the first two melee of each side's
`anub.dside` group walk to their side's focus while a burrower of their side is
held, stay until their side has none, then walk back; the rest keep the
scarabs. Q15 (2026-11-29, built r22, a stuck waiver inside Q9's span): heroic
side tanks keep their 120 s+ defensives at 50%+ through phase 3 too.

**Open questions.** None.

## Round 22 (build f3e80e652, window 70, changed)

**Data.** No new window: `window70-anub-arak-25h-job2.md` (30 valid pulls,
r20's code) as in r21. New `--sidemelee` on all 30; `--tanks` on toc29; a
scratch scan of each side's focus and melee stand over its held span.

**Deaths.** As r21: 875 in 30, burrower melee 521, his melee 135, Penetrating
Cold 98, Leeching Swarm 63, Shadow Strike 25, Freezing Slash 15, Mandibles 13,
Impale 5. Kills toc4, toc7 (A), toc11 (B), toc27 (C).

**Stop rules.** Not polished (kills A 2, B 1, C 1). Not stuck: this round
builds the user's Q14 and Q15. Failure 2 is now picked a third time (r17, r18,
r22), so it is stuck at r23 if still present; failure 1 runs under Q15's waiver.

**Previous fix.** r21 changed nothing; r20's verdict (works) stands.

**Failure 2: side tanks in the submerge under the late wave (Q14).**

- `--sidemelee` baseline, window 70, per submerge and side whose tank held a
  burrower (A 40, B 42, C 40 rows): the first two melee of the side's
  `anub.dside` group stood within 6 yd of a side burrower 1 / 3 / 2% of the
  held span, at the gather 89 / 87 / 88%; 91 / 85 / 89% of their 0.26-0.32M a
  row went on scarabs. The side's last burrower died a median 39.0 / 41.8 /
  42.6 s into the submerge; 5 / 3 / 2 burrowers were carried into phase 1; 2 /
  3 / 4 side holder deaths came in submerges.
- Scratch: over those spans a side focus was latched in 17,696 of 21,029
  samples (84%), a melee stand (4.5 yd off it, 8 off every patch) existed in
  14,096 of them (80%), flipping a median twice a span.
- Built (`AnubarakBurrowers.cpp:389` `TrackSideMelee`, from `RefreshDpsFocus`):
  heroic, while he is down, a side latches (`sideMeleeOn`) once a burrower it
  owns (`BurrowerOwners`) is held by its `SideHolderGuid` (stand-in included),
  until it owns none; its first two living melee bots by guid of `anub.dside`
  go into `anub.sidemelee` (an ObsGuidSet). `AnubarakSideMeleeFocus`
  (`AnubarakTargets.cpp:265`): an unmarked holder gets its side's focus if it
  is alive, selectable, has a stand (`MeleeReachesBurrower`) and the bot is not
  threat capped on it. `GatherState` (`AnubarakStands.cpp:212`) leaves such a
  bot out of the gather unless a scarab is on it within 15 yd (Q13 a: a victim
  outside R walks to it); `GetAnubarakDpsTarget` picks it after `loose`
  (`anub.dps` `side`) and notes `anub.gather` `side`, so the reader's gather
  centre drops it. No focus with a stand, or capped: it gathers until one
  returns. A dead one of the two is replaced by the next melee bot; a marked
  one keeps its slot and kites.
- Reader: `--sidemelee` (`side_melee_rows`, test `SideMeleeInTheSubmerge`),
  reading `anub.sidemelee` or, on older traces, the first two melee of the
  group. Boss doc: Side melee paragraph, gather, Known gaps, trace table.
- Review: no heroic submerge DPS used `anubarak melee burrower stand` before,
  and unlike the gather walk it had no spike guard (the dodge hold doesn't
  block it). Its trigger now skips a dodge-held bot and the walk waits
  (`anub.mstand` `wait`) while its way crosses the spike's track. Window 70's
  9 holder deaths in submerges came +2.7 to +37.9 s in (median +17.6), so
  the early ones (+2.7, +12-15 s) likely stay.

**Failure 1: phase 3 side tank long defensives (Q15).** r21's read: 25 of 55
went at 50%+ in phase 3, 20 of 53 first phase 3 side tank deaths after one.
Built: `AnubarakSideTankDefensiveKept` (`AnubarakSideTanks.cpp:398`) drops its
phase gate, so heroic keeps a 120 s+ pick at 50%+ in `Swarm` too. `--tanks`
prints the phase 3 count (`swarm_long_defensive_rows`; toc29 1 of 2).

Both heroic only, at 10 and 25. A real player changes only who holds: a human
side tank holds by guid, a human melee is outside `anub.dside`. No shared code.

**Next window should show.** `--sidemelee`: the duty melee within 6 yd of a
side burrower well over half the held span (1-3% before), most of their damage
on burrowers, the last side burrower dead before a median 30 s into the
submerge (39-43 s), fewer carried (10) and fewer holder deaths in submerges
(9); walks per row low (flipping stands would show there). `--tanks`: phase 3
side tank long defensives at 50%+ near 0 (25 of 55), phase 3 side tank deaths
with one kept absent. Costs: Mandibles deaths and scarab lives near the gather
(`--scarabs`, 13 deaths), melee Impale or Shadow Strike deaths in the submerge.
