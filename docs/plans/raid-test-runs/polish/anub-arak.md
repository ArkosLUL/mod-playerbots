# Polish log: Anub'arak (25-man heroic)

Reader `tools/botobs/bosses/anub_arak.py` (`--tanks`, `--burrowers`,
`--frenzy`, `--subcasts`, `--standin`, `--scarabs`, `--healers`, `--dps`,
`--p1budget`, `--phases`, `--swarm`, `--p3open`, `--p3waves`, `--threat`,
`--spike`, `--pull`; its `--summary` is the banner, `--p3open` and
`--p3waves`), tests in `tools/botobs/tests/test_anub_arak.py`. Older rounds:
`history/anub-arak.md`.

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
Shadow Strike (8 s cast, 40k, an interrupter per cast) is one burrower at a
time, 30 s after the pull and every 30.5 s. Penetrating Cold runs through phase
2. A burrower chases to 5.0 yd and swings from up to 5.83 (r11); a side tank
holding two reaches 9 Expose Weakness stacks, a landed hit then 15-19k on a
bear, 13-15k on a DK, 11-14k on a warrior, 9-13k on a paladin (r3, matching the
user's tanks). **Spider Frenzy doubles a burrower's attack speed per other
burrower within 12 yd (r17)**: landed-hit gaps on a tank 2.42 / 1.27 / 0.65 /
0.32 s with 0 / 1 / 2 / 3 near, so three on one tank take 3 times a held pair's
swings, four 8 times. Phase 3: Leeching Swarm takes 30% of current health about
once a second, tanks live on heals plus a chained defensive; each phase 3 wave
must die inside its 45 s (r10). In the submerge melee deal ~20k/s, nearly all
on scarabs, ranged ~50k/s, 80% of it on burrowers since r16 (toc30). Old core
figures below are marked so.

**Phase 1 budget (r14-r19).** A phase 1 gives him the raid's damage less the
burrowers and scarabs taken while he is up (`--p1budget`); 1M is 2.83% of him.
Window 68: he loses P1 30.5 / 29.2 / 30.9% (A / B / C medians; window 67 29.4
/ 30.1 / 30.4) and P1b 27.3 / 26.1 / 25.8 (26.5 / 26.9 / 23.9). Old core: raid
12.8-13.0M a P1b against CT, CU, CV's 14.8-15.0M (Deathsong 1.1-1.3M).

**What kills raids.** Window 68: 27 wipes, toc8 (B) in P1c, 26 in phase 3,
where a tank dies 5-93 s in (median 58) and the rest follow: the first a
side tank's in 16 of 28 (window 67 20 of 27), the main tank's to his melee in
12 (7), A 5 of 9 as A's side tanks last longer. Kills reach wave 7 (6:22.5)
with him at 13.5-18.7% and wave 8 at 3.6-9.4%; wipes at 17-31% and 7-21%.
Before phase 3: 9 pulls lost a side tank (window 67 15), 6 of them a DK (C `az`
in 4 of 10), mostly holding a pair (frenzy load 4), 9 of the 17 deaths in the
submerge; Mandibles killed
22 before phase 3 and 29 in all, every one before the raid's first phase 3 tank
death. Phase 3 started at a median 5:34.6 / 5:40.6 / 5:35.5.

**Compositions on 1c6935688 (window 68, r18's code, 30 valid pulls, kills A 3,
B 0, C 0).**

| Design | Clean / kills | Outcome |
|---|---|---|
| A | 2 / 3 of 10 (toc28 1, toc7 4 deaths; toc1 7) | 7 phase 3 wipes; pre-P3 side tank deaths toc1 (P2b), toc25 (P1c) |
| B | 0 / 0 | toc8 P1c wipe, 9 phase 3 wipes; pre-P3 side tank deaths toc23, toc29 (P1c), toc8 (P2b) |
| C | 0 / 0 | 10 phase 3 wipes; pre-P3 DK side tank deaths toc12 (P1c), toc15 (P1b, P2b), toc18 (P2 twice, P2b, P1c), toc24 (P2b twice) |

Window 67 A 1/1, B 0/0, C 0/0 clean/kills; window 66 A 2/2, B 0/1, C 0/1;
window 65 A 2/3, B 0/0, C 0/0.

**Open failures, ranked.**

1. Phase 3 tank deaths: stuck and left by Q9 (picked r7, r8, r9, r11, r13).
   Its cascade is the four-in-one frenzy (r17).
2. Mandibles in the heroic submerge (picked r19, r20; Q13 (a) built r20):
   deaths windows 64-68 14, 7, 14, 22, 29 (window 68 A 7, B 8, C 14), raid
   Mandibles 0.69 → 1.42M a pull, rising in every composition since r16 put
   the ranged on the late wave there; toc29's bear main tank died in P1c to 21
   stacks.
3. Side tanks lost before phase 3 (picked r17, r18): window 68 9 of 30 (15), 6
   a DK, C's in 4 of 10; side tank deaths in the submerge A 1, B 2, C 6.
4. Burrowers submerging back to full: window 68 69 of 152 casts went under
   (137 of 147), 30.2 lives (57.5), 24.8 in phase 3; 54 of the 69 had no stun
   duty holder: no member with a stun ready in reach.
5. Main tank first in phase 3 (window 68 12 of 28); its chain spends Last Stand
   or Survival Instincts in the swarm's first seconds, mostly at 75-100%, as
   CT's bear did.
6. Opener: DPS dead to his melee in the first 35 s (window 68 toc28 one).
7. r11's costs: DPS pulls off a side tank within 15 s 64 to 120, never back on
   a tank 18 to 35, `before its tank` picks 186 to 432 (r12).
8. Main tank 120 s+ defensives outside phase 3 at 50%+ per `--tanks` (window 68
   A's warrior Shield Wall or Last Stand at 60-76% in 5 of 10), likely a dip
   under 50% between rows, unproven.
9. A running defensive blocks a ready long one (shared `RaidTankDefensive.cpp`,
   every boss using it pulled again).
10. Reader: `BURROWER_PERMAFROST_REACH` 6.389 assumes a burrower reach of 0.389,
    not 3 (`--p3waves` `unfrosted` likely undercounts). Unfixed (r11).

**Fixes in place.**

- r1: heroic side tank 120 s+ defensives kept at 50%+ from the pull until
  `Swarm`. Verdict r2: works.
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
  under 28 yd apart, toward R's side. Verdict r18: works in every composition;
  kept.
- r18 (Q11): heroic, while he is down and exactly one side tank is dead or
  marked, the main tank holds that side (`anub.standin`). Verdict r19: works:
  16 spans in 10 pulls (A 5, B 2, C 7), the other side at 2 at most, the main
  tank alive through all (lowest 31%); 3+ on one side tank while he was down 8
  runs to 1 (2 s); side tank deaths in the submerge 12 to 9.
- r18 (Q12): a burrower casting Submerge gets a stun duty on the Shadow Strike
  list, victim first, only a stun in reach (`anub.stunner`). Verdict r19:
  works: under 137 of 147 to 69 of 152 (A 45/47 to 18/39, B 41/44 to 21/56, C
  51/56 to 30/57), lives back 57.5 to 30.2, stuns in every phase but the first
  phase 1 (one cast).
- r20 (Q13 a): heroic, while he is down a gathered scarab victim never kites
  (stands within 10 yd of R, else walks to its slot; `anub.scarabkite`
  `stand`/`gather`), gathered melee DPS take a scarab in reach or within 10 yd
  of R and walk into its reach (`anub.gather` `reach`/`scarab`). Verdict due.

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
- r13: the 4 s settle hold as the second wave's gap; defensives saved for it.
- r14: the push's 0.75 margin; phase 1 throughput as a strategy bug.
- r17: ending the late wave's leave when its side tank drops low (r16's lever):
  the side tanks die in the submerge, not while he is up.
- r18: backing r17 out: its mechanic improved in all three compositions, and
  the new P1c deaths come from a third burrower and Mandibles, not spacing.
- r18: the stand-in in normal (its main tank picks up the raid's scarabs while
  he is down, one burrower a side a wave) and with both side tanks unusable
  (it would take all four).
- r19: more Submerge stuns: Kidney Shot and Maim need combo points on the
  burrower; the main tank's phase 3 chain as a bug (CT's bear opened it alike).
- r19: the gathered melee's out-of-reach scarab time alone: it was 49-52% before
  r16 (41% now), so not what rose.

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
heroic submerge only, phase 1 and normal keep the kite.

**Open questions.** None.

## Round 20 (build 1c6935688, window 68, changed)

**Data.** `window68-anub-arak.md` (30 valid pulls, r18's code); window 69 pulls
r18's second build and its report is not ready. Round 19's reads stand
(history); `--scarabs` rerun on toc30 `649_57_anub-arak_1795937063` only to
check the reader.

**Deaths.** As r19: 875 in 30, burrower melee 537, his melee 154, Penetrating
Cold 80, Leeching Swarm 36, Mandibles 29 (15 pulls, first a median 4:42; 22
before phase 3), Freezing Slash 16, Shadow Strike 14, Impale 9.

**Stop rules.** Not polished (kills A 3, B 0, C 0 of 10). Not stuck: Mandibles
picked r19 (question) and now; a third pick with it still present stops it.

**Previous fix.** r19 changed no code; r18's verdict (works) stands.

**Picked: Mandibles in the submerge, built as Q13 (a).** Root cause (r19): the
kite (`ScarabKiteStep`, `AnubarakStands.cpp:139`) steps its victim away from
the scarab, so one arriving from the rim walks it off the gather; gathered
melee took only a scarab within 10 yd of themselves (DPS branch 2) and never
stepped to one (`anubarak gather hold` blocks `reach melee`,
`AnubarakDefinition.cpp:233`). Window 68: 1,831 submerge stacks, 932 on kite
walks, 1,040 10+ yd off the gather; gathered melee 6,818 of 16,608
scarab-target seconds out of reach.

**Change.**

- `GetAnubarakScarabKite` (`AnubarakStands.cpp:681`): a gathered victim
  (`AnubarakGathers` plus `GatherCentre`: heroic, he is down) never kites,
  `anub.scarabkite` `stand` within 10 yd of R, else `gather`, leaving it to the
  RAID+0.5 gather node. Determination `hold` and the `none` cases come first, as
  before.
- `AnubarakScarabVictimStands` (`:775`): a non-tank gathered bot within 10 yd of
  R with a scarab on it takes no gather walk off its slot (`anub.gather`
  `stand`); farther out the gather walk takes it to its slot.
- `GetAnubarakGatherScarab` (`:736`): a gathered melee DPS bot whose target is a
  scarab within 10 yd of R stays in its reach (`scarab` when over 6 yd off its
  slot), else steps to 1.5 yd inside `GetMeleeRange`, refused on the spike's
  danger or path or within 8.5 yd of a patch (then the plain gather).
  `AnubarakGatherAction` walks it (`reach`), re-aimed past 3 yd.
- DPS branch 2 (`GatheredMeleeScarab`, `AnubarakTargets.cpp:109`): the nearest
  scarab in melee reach or within 10 yd of R.
- `ANUBARAK_GATHER_SCARAB_REACH` 10 (`AnubarakCommon.h`).
- Reader `--scarabs`: `reach` and `scarab` count as gathered melee, the
  walking-in seconds print; `GATHER_SCARAB_YD` reads the new constant; test
  `GatheredMeleeSteppingToAScarab`.
- Boss doc: node rows, gather, branch 2, Scarabs (user call), Known gaps, trace
  table.

No shared code. Normal, phase 1 and phase 3 run as before (`GatherCentre`
needs heroic with him down); a real player only changes who stands.

**Next window should show (r20's build).** `--scarabs`: submerge stacks on a
kite walk near 0 (932 of 1,831), stacks 10+ yd off the gather well under 1,040,
gathered melee out-of-reach time under 41% with `reach` seconds present, more
scarab lives mostly near the gather and shorter; Mandibles deaths (29, 22
before phase 3) and raid Mandibles (1.42M a pull) down in every composition.
Costs to watch: standing stacks within 10 yd (3-5 a victim expected), healer
Mandibles deaths, melee Impale deaths in the submerge.
