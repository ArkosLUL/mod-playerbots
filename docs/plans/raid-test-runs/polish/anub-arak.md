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

**Compositions on b9de8e356 (window 89, r31's code, 78 pulls).**

| Design | Clean / kills of 26 | Outcome |
|---|---|---|
| A | 0 / 1 (toc19, 11 dead) | 23 phase 3 wipes; toc10 in P1, toc16 in P1b |
| B | 0 / 0 | 23 phase 3 wipes; toc29 in P1b, toc8 and toc29 in P1c |
| C | 1 / 3 (toc12 0, toc27 11, toc6 13) | 23 phase 3 wipes |

Last four builds (clean/kills/pulls): A 0/1/26, 1/1/26, 0/0/23, 1/2/10; B
0/0/26, 1/2/24, 1/2/24, 0/1/10; C 1/3/26, 1/4/23, 1/1/21, 1/3/10.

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
8. Shadow Strike 0.7 a pull: r31's late stop leaves 11% of 4 s casts unstopped (4% before it); it stays (user).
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
- r31: Shadow Strike stopped in its last 2 s (Q20 a); kept by the user, see r32.
- r32: cat druids' Innervate outranks Cat Form; Innervate, Shadowfiend and Mana
  Tide from 70% mana; warrior tanks shout burrowers and him. Judge next window.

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

**Open questions.** Q21, below.

## Round 32 (build b9de8e356, window 89, changed)

**Data.** `window89-anub-arak-25h-job1.md` (30 pulls) and `-job2.md` (48), r31's
code; `window87-*` job1 and job2 (73 pulls, r30's code) as the baseline. Over
all 151: phase 3's start, his health at each landing, damage, the swarm, heals
and mana per 20 s (now `--race`), wave lives and DPS picks, each first tank
death's last 8 s, tank long and outside defensives, every mana tool, `act` rows.

**Deaths (78 pulls).** Burrower melee 1,665, his melee 331, Penetrating Cold 219,
Leeching Swarm 71, Shadow Strike 55, Freezing Slash 35, Mandibles 27, Impale 24.

**Stop rules.** Not polished (A 1, B 0, C 3 of 26). Failure 1 stuck under Q9;
Q19 keeps the loop. Failure 2 is new.

**Verdict on r31 (Q20 a), window 87 > 89: backed out, then put back before any pull
(the user, 2026-11-30).** 4 s stops moved (a median
0.13 > 2.08 s in), but the side tanks' burrowers landed as before: hits a
contact second before phase 3 A 0.373 / 0.357 > 0.366 / 0.367 (paladin / side
1), B 0.353 / 0.359 > 0.352 / 0.373, C 0.375 / 0.340 > 0.371 / 0.347; burrower
damage a second in phase 3 A 3.0 / 4.5k > 2.7 / 4.7k, B 2.4 / 4.3k > 3.0 / 4.4k,
C 2.6 / 3.6k > 2.8 / 4.0k. The cost: 4 s casts unstopped 50 of 1,325 > 145 of
1,306, strikes landed 0.59 > 0.88 and killed 0.52 > 0.71 a pull (A 0.58 > 0.54, B
0.46 > 0.77, C 0.52 > 0.81). Burrower melee 21.0 > 21.3 a pull.

**What the kills did (11 kills, 132 wipes that reached phase 3). The limit is tank
survival first and healing (mana) second, not damage.** Same damage, Heroism,
raid health and mana as wipes (State); their first tank lived 169 s against 102,
their waves died in 37 and 43 s against 47 and 60+, phase 3 took 4 new waves
against 3, and he stood lower at each landing (24.6 / 17.1 / 9.8% at 6:22 / 7:07 /
7:52 against 28.3 / 19.9 / 13.4). Phase 3 from before the 5:37.5 wave (7 of 73 in
window 89): 2 kills, 3 wipes at 4-7%, 2 early wipes.

**Failure 2: the healers run dry.** Found in the action rows:

- The cat druids (A `ar`, C `as`) tried `anubarak innervate healer` 60 times a
  phase 3 minute and cast none (0.9 a pull before it). Its node sat at 26; the
  prerequisite drops Cat Form, then the class `cat form` (28) shifts back before
  the cast, 11 times a minute, 70% of phase 3 in cat, damage 0.84-0.89 of phase
  1's where other melee do 1.1-1.2. toc19 (kill): 524 tries, 1 cast.
- Shadowfiend (two priests) and Mana Tide wait for the class 50% and 40%: first
  casts at a median 3:19 and 5:35, so phase 3 saw 0.42 and 0.57 a bot (cooldown 5
  min). Innervates waited for 50%: 2 a druid in 9 min, 3 fit.

**Failure under it, small: no attack power debuff.** Warrior tanks' Demoralizing
Shout is the last default action: A's main tank 0.2 a minute in phase 1, 0 in
phase 3; B's side 1 tank 0.5 and 0. It takes 10.8% off a burrower's hit, 10.5%
off his. B's side 1 tank dies first in 15 of its 23, its first tank a median 67 s in.

**Change.** r31 backed out (put back after, see the verdict). Innervate's node to
`ACTION_MEDIUM_HEAL + 8.5`, from caster form only out of a feral form, at 70%
mana; `anubarak shadowfiend due` and `anubarak mana tide due` at 70% (heroic);
`anubarak demoralize due` (every difficulty), held while a burrower no tank holds in
melee, but its own side's, is in the shout's 10 yd (review). Anub'arak files only. Reader:
`--race`; `--healers` counts Shadowfiend, Mana Tide and the Innervate tries.

**Next window should show.** `--healers`: cat druids 2+ Innervates a pull, under
10 failed acts; first Shadowfiend and Mana Tide about 2:00, phase 3 casts 0.8+ a
bot. `--race`: mana 45%+ at +60 s (33), 25%+ at +120 (10), still 60%+ at its
start (63); heals on tanks with overheal 38k/s+ at +80-120 s (31); shouts 1.5+
a minute, B's side 1 hits at 7+ stacks 10.5k (11.8k). First tank death past 102
s. Strikes landed and killed as in window 89 (0.88, 0.71 a pull), the late stop kept.

**Q21. In heroic phase 3, should all ranged DPS kill the weaker side tank's
burrowers first?** Each wave is four burrowers, two on each of the two side tanks.
When phase 3's second wave comes up with all three tanks alive, one of them is dead
within 45 s in 68% of pulls, usually 23 s after the wave came up, with both its
burrowers still alive. The first tank to die was the one on side 1 (the blood death
knight in A and C, the warrior in B) in 51 of 72 pulls and the paladin on side 0 in
4: burrowers hit the paladin for 2.7-3.0k a second and side 1's tank for 4.0-4.7k.
Today half of the ranged DPS shoot each side, so on both sides one burrower dies
about 30 s after the wave came up and the other about 43 s.
(a) All ranged DPS shoot the burrowers of the weaker tank first (the order is
paladin, death knight, warrior, druid), then the paladin's; melee stay as they are.
By the damage, side 1's two should die about 20 and 30 s in, side 0's about 37 and
45. A small change to the target order, against the "DPS split by side" call.
(b) A side tank at 7 or more Expose Weakness runs round its Permafrost patch for
about 10 s while its burrowers crawl after it at 20% speed, so the stacks run out.
By the hit sizes that takes off about 60% of its burrower damage, but it's new
movement and the tank builds less threat while it runs.
(c) (a) now, and (b) if (a) isn't enough. (d) Neither.
Recommended: (a).
