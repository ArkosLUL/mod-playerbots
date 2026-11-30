# Polish log: Anub'arak (25-man heroic)

Reader `tools/botobs/bosses/anub_arak.py` (`--help` lists its sections;
`--summary` is the banner, `--p3open` and `--p3waves`; `--race` the phase 3
race; `--p3sides` phase 3's waves by side), tests in
`tools/botobs/tests/test_anub_arak.py`. Older rounds:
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

**What kills raids (61 pulls of window 91, 13 kills; 170 of 87-90, 11; the boss
doc's first two Known gaps).** Tank survival under phase 3's second and third wave,
behind it the healers' mana; not damage.

- Damage: kills and wipes deal the same; waves take 67k/s, the swarm gives him back
  51-54k/s, so a kill takes 157-236 s of phase 3.
- Tanks, window 87-90 > 91: the first dies a median +102 > +112 s (A 115, B 112, C
  109); with all three alive at its landing a wave loses one within 45 s in 26 > 23%
  (first), 69 > 45% (second), 74 > 59% (third). First dead in 91: side 1's 35, the
  main tank 15, the paladin 5. New waves outlived with all three tanks 0 / 1 / 2 /
  3+: A 5 / 6 / 3 / 5, B 8 / 6 / 5 / 0, C 6 / 6 / 6 / 3.
- Mana: 62% at phase 3's start, 34% +60 s (as before), 17% +120 s (11): A, C 18, B
  14. Heals on tanks with the overheal 45k/s +20 s, 32k/s +80-120, 28k/s +120 (25).
- B (1 of 20; 18 wipes, him at 11% like A's and C's): no cat druid, so +0.9
  Innervates a pull from r32 (A +3.0, C +2.3); side 1 a warrior, first dead in 16 of
  19 (DKs 19 of 40), median death +112 s (+152, +151), 1.9 long defensives a death
  (DKs 5.7-7.2: Vampiric Blood, Anti-Magic Shell, Icebound), more swarm on him (7.4k/s
  against 5.4-5.9), half his global cooldowns lost to Cleave (r34); its second wave
  has 106 of 400% health left at +40 s (A 86, C 38). Not threat: 1.1 s loose on side
  1 a pull (A 2.8, C 3.0).

**Compositions on 59007f607 (window 91, r32's code, 61 pulls).** A, B, C 3/5, 0/1, 3/7
(clean / kills) of 20, 20, 21. Last four builds (clean/kills/pulls): A 3/5/20, 0/0/10,
0/1/26, 1/1/26; B 0/1/20, 0/0/10, 0/0/25, 1/2/24; C 3/7/21, 0/0/10, 1/3/26, 1/4/23.
Need 8 of 10 each.

**Open failures, ranked.**

1. Phase 3 side tank deaths: stuck, left by Q9 (picked r7-r13); r32's mana and Q21
   (r34) work on it. Burrower melee 18.7 deaths a pull (21.3).
2. Healers at 17% by +120 s of phase 3, 34% at +60 (r32 half works).
3. Side tanks under the late wave or in the submerge (r17, r18, r22; stuck r23;
   Q16 (a) built r24).
4. The bear main tank, 47k health against 53-56k, dies first in 10 of B's and C's 40
   (13 of 48) on his melee under the swarm, its long ones spent by +30 s (r12 rejected
   the order; keeping them to 50% untried).
5. Side merge (window 78 toc14, toc15). 6. Waves outliving into the next: watch the
   paladin holding 3+ under Q21.
7. Penetrating Cold and the swarm on non-tanks (Cold 2.8 a pull).
8. Shadow Strike 0.64 a pull; landed 4 and 8 s ones 0.41 (0.53, 0.67; r33). The 2 s and
   shorter ones, 0.3 a pull, come from pile-ups.
9. A side 1 DK marked in the first submerge dies to the spike (window 87 toc16,
   toc18). Watch. 10. Freezing Slash 23, Impale 22, Mandibles 10 in 61. Watch.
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
- r32: cat druids' Innervate outranks Cat Form; Innervate, Shadowfiend and Mana Tide from 70% mana; warrior tanks
  shout burrowers and him. Works, kept: 4 of 108 > 13 of 61 kills, Innervate most of it.
- r34 (Q21 a): heroic phase 3's ranged on the weaker side tank's burrowers first. A queued Cleave isn't picked again.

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
- r34: B's threat (above); r32's shout as what won A and C (C has no warrior tank, and gained most).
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
stays, later rounds don't back it out**. Q21 (a) (2026-11-30): yes, built r34: in heroic phase 3 all ranged DPS
shoot the burrowers of the weaker side tank first (paladin strongest, then death knight, warrior, druid), then the
other side's; melee stay; this replaces the DPS split by side for ranged in heroic phase 3 only.

**Open questions.** None.

## Round 34 (build 59007f607, window 91, changed)

**Data.** `window91-anub-arak-25h-job5.md` and `-job7.md` (61 pulls, r32's code; r33 not in it), windows 87, 89 and 90
(181 pulls) as the baseline. Over all 242: `race_rows`, `healer_mana`, `attack_power_shouts`, per phase 3 wave each
side's burrower deaths and each tank death, each first tank death's last 8 s, tank casts, `loose_side_rows`; windows
91 and 87-90 the DPS bots' targets and `anub.dps` per side.

**Deaths (61 pulls).** Burrower melee 1,143, his melee 179, Penetrating Cold 168, Leeching Swarm 55, Shadow Strike 39,
Freezing Slash 23, Impale 22, Mandibles 10, Divine Sacrifice 1.

**Stop rules.** Not polished (A 5, B 1, C 7 kills of 20, 20, 21). Failure 1 stuck under Q9; Q19 keeps the loop and the
user set this round's change (Q21).

**Verdict on r32 (windows 89-90 > 91): works, kept.** Kills 4 of 108 > 13 of 61: A 1 of 36 > 5 of 20, B 0 of 36 > 1 of
20, C 3 of 36 > 7 of 21; the first tank dies +100 > +112 s (A 102 > 115, B 68 > 112, C 110 > 109).

- Innervate did most: cat druids' casts a pull 0.83 and 0.92 > 2.75, failed tries 240 and 273 > 5.6 and 6.5, all
  druids' A 5.1 > 8.1, C 3.2 > 5.6, B 4.2 > 5.1 (no cat). Mana at +120 s A 10 > 18%, C 10 > 18%, B 13 > 14; healers'
  casts a minute there 40, 39, 37 > 44, 45, 40; the cats deal 6.3 and 7.0 > 9.3 and 8.8k/s in phase 3.
- Mana cooldowns: first Shadowfiend 3:04-4:04 > 1:50-2:48, Mana Tide 5:20-6:05 > 1:15-1:30; phase 3 casts a bot 0.34-0.57
  and 0.49-0.68 > 0.53-0.86 and 0.84-0.95. B has only these and the shout: one kill, mana +1 at +120 s.
- Shout: 0.2 and 0 (A), 0.5 and 0 (B) a minute > 1.6 and 1.8, 2.0 and 1.6. His hits on A's main tank 18.3 > 16.0k in
  phase 3; B's side 1 burrower hits at 7+ stacks 12.2 > 11.7k (10.5 hoped). C has none and gained most.
- Missed: mana 34% at +60 s (45 hoped, 33) and 17% at +120 (25, 11); heals on tanks with overheal 32.5k/s at +80-120
  (38, 31), 27.6 after +120 (24). Strikes landed 0.88 and 0.97 > 0.74, killed 0.64 a pull.

**B against A and C.** In State. Its wipes end like theirs; it never gets past the third wave: the warrior died under
it in all 5 pulls that reached it with three tanks (A lost one in 3 of 8, C in 5 of 9).

**Found under it, B's own bug.** `GetAnubarakSideTankAoe` picked Cleave every tick while it already waited for the next
swing (`CastSpell` of an on-next-swing spell always succeeds), at `ACTION_RAID + 2.5` over the whole class rotation:
196 Cleave casts a contact minute, 17 global cooldowns a minute (A's warrior on him 33), Shield Slam 1.9 (9.9),
Revenge 1.2 (6.7), 2.0k/s dealt against 3.7k. Independent of Q21, small.

**Change (Anub'arak files only).** Q21 (a): `AnubarakWeakerSide` (`Jobs/AnubarakTanks.cpp`, by `SideTankClassRank`, r5's
order); `GetAnubarakDpsTarget` gives a ranged bot in heroic `Swarm` the weaker side's focus, else the other's, both ahead
of a scarab (`anub.dps` `weak`, `strong`); threat caps as before; no weaker side (one dead or marked, two of one class):
the split. Cleave: a queued one isn't picked again (`anub.saoe` `queued`), `heroic strike` vetoed while one is queued.
Reader: `--p3sides`. No shared code.

**Next window should show (30 pulls; r33 and r34 in it).** `--p3sides`: ranged `weak` first, over half their seconds to
side 1's second death; side 1's two dead a median +20-25 and +30-35 s (27-40 and 38-52), side 0's +37 and +45 (32-39 and
41-56); ranged samples on side 1's 45%+ (31-41). With three tanks alive the second wave kills one in 35% or less (45),
the third in 50% or less (59); the first dead tank side 1's in under half (35 of 55), **the paladin's share no more than
20% (9)**; side tank holding 3+ no oftener. B's warrior: 28+ global cooldowns a contact minute (17), Shield Slam 7+,
3k/s dealt, Cleave under 60 (196). r33's marks (`history`). Mana as here.
