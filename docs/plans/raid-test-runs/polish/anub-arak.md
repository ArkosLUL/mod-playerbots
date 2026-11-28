# Polish log: Anub'arak (25-man heroic)

Reader `tools/botobs/bosses/anub_arak.py` (`--tanks`, `--burrowers`,
`--frenzy`, `--subcasts`, `--standin`, `--healers`, `--dps`, `--p1budget`,
`--phases`, `--swarm`, `--p3open`, `--p3waves`, `--threat`, `--spike`, `--pull`;
its `--summary` is the banner, `--p3open` and `--p3waves`), tests in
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
submerge 1.1-3.6M of them. A burrower off Permafrost under 80% casts Submerge
(67322, 2 s) and heals to full 2 s later, back 31 s on where it went down. A
stun stops the cast, a kick can't (PreventionType 0, r18); a stopped one tries
again 16 s after its cast began. Window 67: 147 casts, 137 went under, 57.5
burrower lives given back, 38.3 in phase 3 (`--subcasts`). Shadow Strike (8 s
cast, 40k, an interrupter per cast) is one burrower at a time, 30 s after the
pull and every 30.5 s. Penetrating Cold runs through phase 2. A burrower chases
to 5.0 yd and swings from up to 5.83 (r11); a side tank holding two reaches 9
Expose Weakness stacks, a landed hit then 15-19k on a bear, 13-15k on a DK,
11-14k on a warrior, 9-13k on a paladin (r3, matching the user's tanks).
**Spider Frenzy doubles a burrower's attack speed per other burrower within
12 yd (r17)**: landed-hit gaps on a tank 2.42 / 1.27 / 0.65 / 0.32 s with 0 / 1
/ 2 / 3 near, so three on one tank take 3 times a held pair's swings, four 8
times. Phase 3: Leeching Swarm takes 30% of current health about once a second,
tanks live on heals plus a chained defensive; each phase 3 wave must die inside
its 45 s (r10). In the submerge melee deal ~20k/s, nearly all on scarabs, ranged
~50k/s (toc5 P1 66k and 91k). Old core figures below are marked so.

**Phase 1 budget (r14-r18).** A phase 1 gives him the raid's damage less the
burrowers and scarabs taken while he is up (`--p1budget`); 1M is 2.83% of him.
Window 67: he loses P1 29.4 / 30.1 / 30.4% (A / B / C medians; window 66 30.4 /
29.4 / 31.6) and P1b 25.9 / 26.3 / 23.3 (25.1 / 22.0 / 25.7). Old core: raid
12.8-13.0M a P1b against CT, CU, CV's 14.8-15.0M (Deathsong 1.1-1.3M).

**What kills raids.** Window 67: 29 wipes, 2 before phase 3 (toc18 P2b, toc21
P1c, both C), 27 in phase 3, where a side tank dies under wave 7 or 8 and the
rest follow within 1-6 s, the other side tank taking the dead one's pair (P3
tank deaths with 2+ burrowers near one on it in the 10 s before: 82 of 149;
window 66 66 of 135). 15 pulls lost a side tank before phase 3 (window 66 11),
6 first in P1c (1): a late wave burrower that went under in P2b comes back at
full as the next wave lands, five for four slots, and one side tank holds three
(toc7, toc24, toc25, toc27, its DK gripping the third), or Mandibles carried out
of the submerge (toc28's DK 37 stacks, toc11). Phase 3 started at a
two-submerge median 5:39.8 / 5:37.0 / 5:40.9 (5:39); the one kill at 5:36.5.

**Compositions on e2c25d67a (window 67, r17's code, 30 valid pulls, kills A 1,
B 0, C 0).**

| Design | Clean / kills | Outcome |
|---|---|---|
| A | 1 / 1 of 10 (toc13, 3 deaths) | 9 phase 3 wipes; pre-P3 side tank deaths toc19 (P2b, spike), toc7, toc25, toc28 (P1c) |
| B | 0 / 0 | 10 phase 3 wipes; pre-P3 side tank deaths toc2 (P2b), toc11 (P1c), toc14 (P2), toc23 (P1b) |
| C | 0 / 0 | toc18 P2b and toc21 P1c before phase 3; 8 phase 3 wipes |

Window 66 A 2/2, B 0/1, C 0/1 clean/kills; window 65 A 2/3, B 0/0, C 0/0;
window 64 A 1/2, B 1/1, C 0/0.

**Open failures, ranked.**

1. Phase 3 side tank deaths: stuck and left by Q9 (picked r7, r8, r9, r11,
   r13). Its cascade is the four-in-one frenzy (r17).
2. Side tanks lost before phase 3 (picked r17, r18): window 67 15 of 30 (11),
   6 first in P1c (1), 5 in P2b (5), 2 in P2, 2 in P1b. r18 builds Q11 (the
   stand-in for a marked or dead side tank's pair while he is down) and Q12
   (stuns on Submerge), which also cut the P1c leftovers.
3. Burrowers submerging back to full off Permafrost: window 67 92 in phase 3
   (38.3 lives), 19 in P2b (8.5), 15 in P1c (5.4). Q12 built r18; a DK side
   tank carries no stun.
4. Mandibles on a side tank carried out of the submerge (toc28 Tcream 37
   stacks in P2b, 30 gained moving, 214k in its last 12 s; toc11 112k): a side
   tank in heroic phase 2 hits only scarabs on healers. Not looked at.
5. Opener: DPS dead to his melee in the first 35 s (window 67 toc7 one,
   window 64 toc10 three). Not looked at.
6. Main tank first in phase 3 (old core 11 of 28; C's bear 6 of 10); C's one
   class `tank` healer healed 11.7k/s against CT, CU, CV's 13.4k (r12).
7. r11's costs: DPS pulls off a side tank within 15 s 64 to 120, never back on
   a tank 18 to 35, `before its tank` picks 186 to 432 (r12).
8. Main tank 120 s+ defensives outside phase 3 at 50%+ per `--tanks` (13 of 39,
   window 54), likely a dip under 50% between rows, unproven.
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
  C, B's P1b flat; costs 5+ stack time and side tanks in the submerge. Kept.
- r17: side holds turn apart until the two holds stand 14 yd apart, for patches
  under 28 yd apart, toward R's side. Verdict r18: works in every composition
  (samples with the holds under 14 yd apart A 977 to 47, B 1,095 to 8, C 1,897
  to 89); kept, the kill drop traced elsewhere.
- r18 (Q11): heroic, while he is down and exactly one side tank is dead or
  marked, the main tank holds that side (`anub.standin`) on its hold; it ends at
  the emerge, the side tank back or the main tank lost, and the main tank
  neither gathers nor battle-reses while a burrower is on it. Verdict due
  window 68.
- r18 (Q12): a burrower casting Submerge gets a stun duty on the Shadow Strike
  list, victim first, only a stun in reach (`anubarak stun burrower submerge`,
  `anub.stunner`). Verdict due window 68.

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

**User answers in force.** Done rule (2026-11-28): polished at 8 of 10 kills
per composition on one build, whatever the deaths. The boss doc's user calls
(east tank pair in heroic, DPS split by side, the push, keep killing phase 3
waves, battle res as is, focus once the side tank carries 6+ stacks, heroic tank
jobs by class, Heroism waits for phase 3). r1's defensive keep from the pull.
Q1: polish with 4 healers. Q2: built r5; one code path with or without a real
player, a human tank keeps the flag's job. Q3: no re-issued hold walk. Q4, Q5:
dropped. Q6: built r9. Q7: built r11. Q8: answered r13, its waiver ended. Q9
(2026-11-28): leave phase 3 and work phase 1's damage on him; a new failure
needs no stuck waiver. Q10 (2026-11-28): built r16. Q11 (2026-11-29): built
r18. Q12 (2026-11-29): built r18 as stuns, since kicks can't stop Submerge.

**Open questions.** None.

## Round 18 (build e2c25d67a, window 67, changed)

**Data.** `window67-anub-arak.md` (30 valid pulls, r17's code). `--phases`,
`--frenzy`, `--p1budget`, `--burrowers`, `--tanks` and the new `--subcasts`
and `--standin` on all 30 and window 66's 30; `--scarabs` and `--healers` on
toc28 and toc7. Scratch scans, folded into `--subcasts` and `--standin`: the
Submerge casts and their outcome, 3+ burrowers on one side tank while he was
down.

**Deaths.** 937 in 30: burrower melee 637, his melee 111, Penetrating Cold 96,
Leeching Swarm 36, Mandibles 22, Shadow Strike 15, Freezing Slash 11, Impale 9.
Kill toc13 (A, 3). Wipes before phase 3: toc18 (C, 4:08, P2b), toc21 (C, 5:45,
P1c); 27 in phase 3.

**Stop rules.** Not polished (kills A 1, B 0, C 0). Not stuck: this round
builds Q11 and Q12; side tanks lost before phase 3 is picked a second time.

**Previous fix (r17).** Its target held in every composition: samples with a
burrower on each side tank and the holds under 14 yd apart A 977 to 47, B 1,095
to 8, C 1,897 to 89; one of each side's within 12 yd of the other's in them A 16
to 8, B 39 to 1, C 143 to 38; past 14 yd 10 of 25,167 (5 of 20,663). Side tank
deaths outside phase 3 A 9 to 5, B 17 to 7, C 11 to 17; tank deaths in the
submerge with 2+ near one on it 9 of 12 (15 of 20). Kills fell 4 to 1 (trend 3, 3, 4, 1), one
build. P1 and P1b flat, phase 3 at the same time. The new loss is P1c (first
side tank deaths 6, was 1): with a w4 leftover in P1c and both side tanks alive
5 of 8 pulls lost one there (window 66 0 of 6). The leftover is a w4 burrower
that went under in P2b (toc24 #333 at 13% on its DK side tank 9 yd off, back
4:53.5 as w5 landed 4:52.5); with five up one side holds three, its DK gripping
the third (toc7 4:58.2, toc25 4:59.7, toc27 4:58.2), dead 4-16 s later (toc24
444k taken, 390k healed in 12 s). In window 66 three such 3-on-one runs in P1c
lived 12-22 s (toc13, toc22, toc9); why these died isn't traced (toc25, toc27
took 8-9 heals in their last 12 s). toc28 and toc11's P1c side tanks died to
Mandibles (214k and 112k scarab in 12 s; Tcream 37 stacks in P2b). None of it
follows from the holds' spacing. Verdict: works, kept.

**Picked: Q11 and Q12, the user's answers of 2026-11-29.** Side tanks lost in
the submerge (2 picks) and the burrowers' self-submerges that seed the P1c
third.

- Four-in-one: `BurrowerOwners` (`AnubarakBurrowers.cpp`) gave a marked or dead
  side tank's pair to the other side; window 66 toc7, toc26, toc5 lost it 3-6 s
  later. 3+ on one side tank while he was down: window 67 8 runs in 7 pulls,
  45.5 s (window 66 14 in 10, 159 s).
- Self-submerge: the Shadow Strike rota never looked at 67322; kicks can't stop
  it (`Spell::EffectInterruptCast` needs PreventionType silence, 67322 has 0, no
  `SpellInfoCorrections` entry), stuns can (`Unit::SetStunned` calls `CastStop`;
  -207 has no stun). Window 67: 147 casts, 137 under, 57.5 lives back.

**Fix.** Q11: the tick latches `anub.standin` (heroic, `Submerged`, exactly
one side tank dead or marked, the main tank alive, unmarked, a tank);
`SideHolderGuid` makes the main tank that side's holder for `UsableSideTank`,
`BurrowerOwners` and `GetAnubarakBurrowerTankSide`, so it runs the side tank
pickup and hold on that side's hold. It ends at the emerge, the side tank
usable again or the main tank lost; the main tank skips the gather while a
selectable burrower is on it, so a hand-back happens at the hold. Q12:
`ComputeStrikeDuties` takes Submerge casters too; `AnubarakReadyInterrupt`
offers a Submerge caster only stuns in reach (`AnubarakSpellInReach`, moved
from the actions' `InSpellReach`), and the new `anubarak burrower casting
submerge` → `anubarak stun burrower submerge` at EMERGENCY+3.1 casts it, no
walk; the Hand reserve blocks it like the Shadow Strike interrupt. A human
main tank gets the side's job, and if it leaves the burrowers loose the
5 s human grace hands them to the bot side tank. Both run at 10 and 25, the
stand-in in heroic only, the stun in every difficulty. Reader `--subcasts`,
`--standin`, tests. Boss doc: the Submerge claim corrected, stand-in, Submerge
duty, known gaps, keys. No shared code. Review: the battle res pick
(`GetAnubarakBattleResTarget`) skips the main tank while a burrower is on it,
so B and C's bear stand-in doesn't shift out under its pair once no other
druid has Rebirth.

**Next window should show.** `--standin` spans in pulls with a side tank
marked or dead while he is down, the other side tank's peak at 2 in them, the
main tank alive through them and no main tank death within 10 s of an `emerge`
end; 3+ burrowers on one side tank while he was down well under 8 runs; side
tank deaths in the submerge under 12. `--subcasts` stunned casts in every
phase, under-share below 137 of 147 and lives back below 57.5; fewer w4
leftovers into P1c and P1c first side tank deaths under 6. P1 near 30%, P1b
near 25%.
