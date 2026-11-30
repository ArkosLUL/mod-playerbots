# Polish log: Anub'arak (25-man heroic)

Reader `tools/botobs/bosses/anub_arak.py` (`--help` lists its sections;
`--summary` is the banner, `--p3open` and `--p3waves`; `--race` the phase 3
race), tests in `tools/botobs/tests/test_anub_arak.py`. Older rounds:
`history/anub-arak.md`.

## State

**Setup.** Trace slug `anub-arak`, raid `toc`, DC scenario `totc-anubarak` (3
tanks at 25 and 10, 5 healers at 25 since DC `e97abe2` (Q18), 2 at 10). A
window pulls each pool `toc1`-`toc30`; a trace's instance id is not its pool,
map them through the report's pulls table. Names end in a role slot: tanks
`aa` (DC's main tank flag and its aggro start target: paladin A and C, warrior
B), `ab` (bear, B and C; A's holy paladin) or `am` (blood DK, A), `az` (prot
warrior A, prot paladin B, blood DK C). Heroic jobs by class (r5): on him A
`az` (warrior), B and C `ab` (bear); side 0 A `aa`, B `az`, C `aa` (all
paladins); side 1 A `am` (DK), B `aa` (warrior), C `az` (DK). Cat druids: A
`ar`, C `as`. Healers by guid: A `ab` holy paladin, disc, resto shaman, resto
druid; B `ac` holy paladin, disc, resto shaman, holy priest; C `ac` disc, `ad`
resto shaman, holy priest, resto druid; the fifth `ba` in each: A holy priest,
B resto druid, C holy paladin. All Alliance. The user's raid (all bots but
Deathsong, a human DK DPS; Horde; bear on him, side tanks Bulwark (paladin) and
Felesta (DK); holy paladin, Prayer, Tree, Elemena) killed 25H on the old core:
CT `649_1_anub-arak_1794829976`, CU `649_2_anub-arak_1794938939`, CV
`649_1_anub-arak_1795027085`.

**Fight model (core `36aa5ea3b` since window 64).** He submerges 80 s after the
engage and 74.5 s after each emerge, for 66.3 s; phase 3 at 30%, Berserk at 10
min; 35.35M health (server override). Heroic burrower waves (4, 753k each, 2
per side tank) come 11 s and 56 s into the first phase 1, 5 s and 50 s into
later ones, then every 45 s in phase 3 on the same timer (5:37.5, 6:22.5,
7:07.5 ...), so the late wave lands 24-24.5 s before the submerge. A submerge
brings 11-12 scarabs (212k, 20000 threat on a random player; Mandibles 1,800 a
stack per 3 s). A burrower off Permafrost under 80% casts Submerge (2 s), heals
to full 2 s later, back 31 s on; a stun stops it (a kick can't, r18), and it
retries 16 s after its cast began. Shadow Strike (40k) is every
burrower at once, 30 s after the pull and every 30.5 s, its 8 s cast halved per
other burrower within 12 yd; a casting burrower never swings. A burrower chases
to 5.0 yd and swings from up to 5.83; a side tank holding two reaches 9 Expose
Weakness, a landed hit then 15-19k on a bear, 13-15k a DK, 11-14k a warrior,
9-13k a paladin (r3). **Spider Frenzy doubles a burrower's attack speed per other burrower
within 12 yd (r17)**: gaps 2.42 / 1.27 / 0.65 / 0.32 s with 0 / 1 / 2 / 3 near.
Phase 3: Leeching Swarm takes 30% of current health (250 min) every second,
about 20% of it resisted under Aspect of the Wild, and heals him by what lands;
each phase 3 wave must die inside its 45 s (r10). Class nodes spend long
defensives on their own (r24); Icebound Fortitude, Shield Wall and Divine
Protection come back 120 s later, 2.7 waves.

**Phase 1 budget (r14-r19).** He loses P1 30.7 / 29.2 / 30.5% and P1b 25.4 / 25.9
/ 27.1% (window 70 medians, four healers), the kills CT, CU, CV 27.3-31.4 /
25.0-26.1. P1c runs a median 57-66 s with five healers (window 81), 43-55 with
four.

**What kills raids, 151 pulls of windows 87 and 89 (11 kills; details in the
boss doc's first Known gap).** The limit is tank survival under phase 3's second
and third wave, behind it the healers' mana; not damage.

- Damage: kills and wipes both 168k/s; waves take 67k/s of it, the swarm gives
  him back 52 / 54k/s, so a kill takes 157-236 s of phase 3.
- Tanks: first tank death +169 s in kills, +102 in wipes (A / B / C 101 / 67 /
  106); a wave with all three tanks alive at its landing loses one within 45 s in
  28 / 68 / 71% (first / second / third), a median 23 s in, its burrowers both
  up; side 1's tank first 51 of 72, the main tank 17, the paladin 4. Long
  defensives go +0-25 s, so none is ready for the second wave (+81 s).
- Mana: 63% at phase 3's start, 33% +60 s, 21% +90 s, 10% +120 s, kills too; raw
  heals on tanks 45k/s at +20 s, 31k/s +80-120, 24k/s +120.
- Same in kills and wipes: Heroism +15 s, 25 alive, the raid's health 24 / 27%.

**Compositions on fea718ac9 (window 90, r31's code again, 30 pulls).** A, B, C 0 /
0 (clean / kills) of 10 each: 28 phase 3 wipes, toc8 (B) and toc18 (C) in P1b.
Last four builds (clean/kills/pulls): A 0/0/10, 0/1/26, 1/1/26, 0/0/23; B
0/0/10, 0/0/25, 1/2/24, 1/2/24; C 0/0/10, 1/3/26, 1/4/23, 1/1/21. Window 90 is
like 89: phase 3 from 346 s, its first tank death +102 s (+99).

**Open failures, ranked.**

1. Phase 3 side tank deaths: stuck, left by Q9 (picked r7-r13); Q15, Q17 and Q20
   moved nothing, Q18 (a) B and C. Burrower melee 21.3 deaths a pull. Q21.
2. Healers dry by +120 s of phase 3 (r32).
3. Side tanks under the late wave or in the submerge (r17, r18, r22; stuck r23;
   Q16 (a) built r24).
4. The bear main tank, 47k health against 53-56k, dies first in 13 of B's and C's
   48 on his melee under the swarm, its long ones spent by +30 s (r12 rejected
   the order; keeping them to 50% untried).
5. Side merge (window 78 toc14, toc15). 6. Waves outliving into the next.
7. Penetrating Cold and the swarm on non-tanks (Cold 2.8 a pull).
8. Shadow Strike 0.7-0.9 a pull; the 4 and 8 s ones landed 0.15 a pull before the late stop, 0.53 and 0.67 in
   windows 89 and 90 (r33). The 2 s and shorter ones, 0.3-0.4 a pull, come from pile-ups.
9. A side 1 DK marked in the first submerge dies to the spike (window 87 toc16,
   toc18). Watch. 10. Mandibles 27, Impale 24, Freezing Slash 35 in 78. Watch.
11. Older: r11's DPS pulls off side tanks (r12); Q14's stand within 3.5 yd of a
   patch centre; reader `BURROWER_PERMAFROST_REACH` assumes reach 0.389.

**Fixes in place.**

- r1, r22 (Q15): heroic side tank 120 s+ defensives kept at 50%+ from the pull,
  through `Swarm`; r24 (Q16 a): at 35%+ through a phase 1's early wave. Work.
- r3: the hold walk backs up facing its burrowers on Permafrost. Half works.
- r5 (Q2): heroic tank jobs by class. r6: main tank keeps 120 s+ defensives at
  50%+ until `Swarm`, in it while one of its own runs; no snare taunts. Work.
- r7: open Shadow Strike duty skips job tanks. r9 (Q6): phase 3 melee take the
  phase 1 leftover (`left`). r11 (Q7): held means melee range. Work; r11 mixed.
- r15: the druid main tank stays in bear form. r16 (Q10): the late wave is left
  to its side tanks. r17: side holds turn 14 yd apart. Work; kept.
- r18 (Q11, Q12): submerge stand-in, Submerge stun duty. r20 (Q13 a): scarab
  victims stand at the gather. r22 (Q14): side melee in the submerge. Work.
- r26: the Cold self save skips a kept long one. Works.
- r29 (guide): area stuns on a victim's Shadow Strike casters; warriors keep
  Shockwave for it. Works. r30: Holy Wrath back on cooldown. Works.
- r31: Shadow Strike stopped in its last 2 s (Q20 a); kept by the user. r33: its stoppers chosen by reach, cost
  and own cast, handed on 0.5 s overdue; Holy Wrath from 8 yd; Silencing Shot waits too. Judge next window.
- r32 (in window 91, unjudged): cat druids' Innervate outranks Cat Form; Innervate, Shadowfiend and Mana
  Tide from 70% mana; warrior tanks shout burrowers and him.

**Ideas rejected.**

- r2: a bear side tank held in form between waves. r1/r3/r6: bigger hits on the
  test tanks. r3, r4: backing up to the centre; the rim crawl.
- r6: phase 3 healer throughput; blocking every tank button in the swarm chain.
  r7: the phase 3 DPS split. r8: a taunt cap; re-asking Q4, Q5.
- r9: melee onto a leftover no focus takes. r10: leaving phase 3 waves to the side
  tanks before his last 10 s. r12: the bear's phase 3 defensive order.
- r13: the 4 s settle. r14: the push's 0.75; phase 1 throughput.
- r17: ending the late wave's leave early. r18: backing r17 out; the stand-in in
  normal. r19: more Submerge stuns; the gathered melee's scarab time.
- r21: Shadow Strike as a death source alone. r25: Q16 as the early wave's cause.
  r27: Q17 (a), backed out. r30: r29's Holy Wrath keep.
- r29 (guides): add tanks by guide class; party layout; ignoring waves once low.
- r32: melee on him at the Berserk pace as a cause (a second wave kills a tank 67%
  under 5% of it, 72% at 30%+); the paladin judging Light in phase 3 (its
  judgements on burrowers a minute as before); letting phase 3 burrowers submerge
  under 80% (two waves' returns meet: 4 on a tank, 8 times a pair's swings);
  Hymn of Hope (feeds DPS casters before phase 3, 8 s of a healer in it).
- r33: "unstopped" as the late stop's cost (of 145 in window 89, 60 burrowers died mid cast, 44 were ended by Spell
  Lock or Silencing Shot, 21 landed); the burrower guard blocking a due kick (no veto in 108 pulls); two stops racing.

**User answers in force.** Done rule (2026-11-28): polished at 8 of 10 kills per
composition on one build, whatever the deaths. The boss doc's user calls (east
tank pair, DPS split by side, the push, keep killing phase 3 waves, battle res
as is, focus at 6+ stacks, tank jobs by class, Heroism waits for phase 3, scarabs
spread, the victim walks away, the raid stays low with no stamina-buff cancel).
r1's keep. Q2: one code path with or without a real player, a human tank keeps
the flag's job. Q3: no re-issued hold walk. Q4, Q5 dropped. Q6, Q7, Q10, Q11
built; Q8 answered r13. Q9 (2026-11-28): leave phase 3 and work phase 1's damage
on him; a new failure needs no stuck waiver. Q12-Q16 (2026-11-29) built r18-r24
(above); Q17 (a) built r26, backed out r27. Q18 (a): five healers at 25H. Q19
(2026-11-29): five healers stay; Anub'arak stays in the loop under its done rule,
checked against the web guides (`tools/guides/sources/toc.json` slug `anub-arak`,
text in `build-toc-wt/_guides/text/`); built r29. Q20 (a) (2026-11-29): built
r31; r32 backed it out and the user had it put back (2026-11-30): **the late stop
stays, later rounds don't back it out**; fewer unstopped casts under it are open.

**Open questions.** Q21 (2026-11-30, waits for the user; full text in round 32, history). Should all ranged DPS kill
the weaker side tank's burrowers first in heroic phase 3? A wave is four burrowers, two a side tank; the second
wave kills a tank within 45 s in 68% of pulls, side 1's (blood DK in A and C, warrior in B) first in 51 of 72, side
0's paladin in 4; burrowers hit them for 4.0-4.7k a second against 2.7-3.0k. Today half the ranged shoot each side.
(a) All ranged on the weaker tank's burrowers first (paladin, DK, warrior, druid), then the paladin's; melee stay.
(b) A side tank at 7+ Expose Weakness runs round its patch 10 s while its burrowers crawl. (c) (a), then (b) if
needed. (d) Neither. Recommended: (a).

## Round 33 (build fea718ac9, window 90, changed)

**Data.** `window90-anub-arak.md` (30 pulls, r31's code), window 89's 78 and window 87's 73 (stops at once) as the
baseline. Every Shadow Strike of the 181 pulls by how it ended (`--strikes`, new), timelines of all 61 landed 4 and
8 s ones of windows 89 and 90 (`interrupter` and `areastun` rows, the duty's acts and walks, own casts, positions),
each stop's miss by the burrower's sampled cast after it, every duty Holy Wrath by its yards.

**Deaths (30 pulls).** Burrower melee 653, his melee 127, Penetrating Cold 99, Leeching Swarm 37, Shadow Strike 27,
Freezing Slash 16, Impale 6, Mandibles 5.

**Stop rules.** Not polished (0 of 30). Failure 1 stuck under Q9, Q19 keeps the loop; the user set this round's failure
(the late stop's cost). r32 is in window 91: not judged here.

**What "unstopped" was.** Window 89's 145 of 1,306 4 s casts with no listed stop: 60 burrowers died mid cast, 31 were
ended by Spell Lock, 13 by Silencing Shot (neither counted, as in window 87's 50), 21 landed, the rest pets' stuns and late wipes.
The real cost is landed 4 and 8 s strikes: 11 in 73 pulls (87), 41 in 78 (89), 20 in 30 (90).

**Why a late stop fails (61 landed, more than one cause each).** In 32 a bot stood idle in reach 1 s before the end,
its kick or Hammer ready.

- 55: the duty sat on a bot out of reach. 30 on the victim tank, walking its hold past melee range (window 89 3:32.0
  toc26's paladin 5 > 18 yd, no stop, two mages at 21 yd): `ComputeStrikeDuties` gave a caster its victim
  whenever `AnubarakReadyInterrupt` found a kick, which checks no reach. 46 on a walker, the lowest guid with a kick
  off cooldown within 30 yd, refused (`wait`) or too slow (89 6:54.0: a rogue from 29 yd, a DK in melee free). At the
  cast's start a walker had 4 s and a second try.
- 16: a warlock with no mana held it for Shadowfury (`CanCastSpell` uses `TRIGGERED_IGNORE_POWER_AND_REAGENT_COST`),
  failed the cast and held it on.
- 16: a stop tried missed or came late. A DK tank's Mind Freeze misses 4%, a resto shaman's Wind Shear 7%, DPS 0-3%.
- Holy Wrath from over 8 yd ended 41 of 99 casts, from inside 120 of 132 (code allowed 12.5).
- 3 fit none of these. No multiplier ever vetoed the duty, and a busy or GCD-locked holder already lost it per tick.

Silencing Shot ends a Shadow Strike (87 of 87) and wasn't held for the last 2 s: 66 of 68 early in windows 89 and 90.

**Change (Anub'arak files only).** `Jobs/AnubarakBurrowers.cpp`: a stopper must be able to pay (`CanStopWith`);
`AnubarakReadyInterrupt` prefers a tool in reach; the victim takes its caster only in reach and free by the due
moment; else `StopOptionFor` ranks members by when they could stop it (in reach first, then a late own cast, then
the nearest walker; healers 0.25 s later), casters with the fewest in reach first; 0.5 s overdue the duty moves to
the next in reach, an area stun's too; a failed attempt passes the bot over 0.5 s (`anub.stopfail`); duties planned
from 2 s before the stop (an 8 s cast's walkers no longer leave 6 s early), memo 50 ms, Holy Wrath's reach 8 yd.
`interrupter` says `walk`. Burrower guard: silences wait for the last 2 s too. Reader: `--strikes` outcomes, misses,
landed ones with holders and idle bots; Spell Lock and Silencing Shot count as kicks, Holy Wrath reaches 9 yd.

**Next window should show.** `--strikes`: landed 4 and 8 s strikes 0.2 a pull or less (0.53, 0.67); "idle in reach" at
most 1 in 5 of them (32 of 61); killed 0.5 a pull (0.71, 0.9); 4 s casts landed or run out under 1% (3%); 4 s stops
still a median 2.0-2.2 s in, Silencing Shot's too; `interrupter` `walk` rare; `stopfail` a few a pull at most. Burrower
melee, Submerge stuns (`--subcasts`) and healers' figures not moved by this.
