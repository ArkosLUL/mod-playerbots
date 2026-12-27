# Polish history: Valithria Dreamwalker

## Round 1 (traces on `71cd04ca2`)

**Read:** w124 reports `w124-valithria-dreamwalker-25n-job5.md`, `-25h-job6.md`; traces
`631_30_…1796592472` (iccn1 A), `631_17_…1796591108` (iccn2 B), `631_13_…1796590970` (iccn3 C),
`631_5_…1796636680` (icch1 A), `631_28_…1796592332` (icch2 B), `631_16_…1796591068` (icch3 C).

**Deaths by killer per pull** (cascade = first five deaths inside 30 s):

- iccn1 32: skeleton 16, abomination 7, archmage 5, zombie 2, worm 2; cascade 8:51.
- iccn2 31: skeleton 19, abomination 7, archmage 3, zombie 2; cascade 8:58.
- iccn3 31: skeleton 12, abomination 10, zombie 4, worm 4, archmage 1; cascade 8:28.
- icch1 32: abomination 17, zombie 12, worm 2, archmage 1; cascade 5:00, 6 zombie deaths before.
- icch2 30: abomination 17, zombie 12, worm 1; cascade 4:41, 9 zombie deaths before (4 healers).
- icch3 31: zombie 20, abomination 9, Twisted Nightmares 1, skeleton 1; cascade 4:44.

**Picked: zombie melee** (51, the first deaths in five of six pulls). Of 44 on 25H, 29 were ring
kiters and 5 `blocked` kiters, killed 7.26-7.65 yd centre to centre by a zombie at 7.7-8.0 yd/s.

Root causes (lines as of `71cd04ca2`):

- Heroic zombies run 8 yd/s: `Creature::InitEntry` takes the difficulty row's `speed_run` 1.14286
  (rows 38723, 38733; 25N's 38170 has 0.714286). Snapshots agree: 25H zombies moved at 7 yd/s or
  more 33/38/33% of their moving time, 25N 0%. The doc's "5 yd/s against a player's 7" held for
  normal only.
- Their swing lands within 7.66 yd while both run (`GetMeleeRange` 5 yd floor, `Object.cpp:1763`
  leeway 2.66), but kite legs kept only 6 yd (`ValithriaKite.cpp:28`). Replaying the leg choice on
  the snapshots, 4-35 samples a pull picked a leg passing inside 7.66 yd. iccn3 Icndal 1:33-1:41:
  ccw legs from 39 yd closed to 7.6 yd on a zombie cutting the ring at 4-5 yd/s.
- Snare gaps on heroic: a slow counted while any `MOD_DECREASE_SPEED` aura sat on the zombie
  (`ValithriaControl.cpp:121`), so a decayed Chains of Ice blocked the next snare and a flat one
  lapsed before anyone was elected; icch1 Ichbak: Frost Shock ran out at 1:30.9, the zombie went
  4.0 → 8.0 yd/s, the next Concussive Shot came at 1:32.511, the kill at 1:33.007 from 7.61 yd.
  `CanCastSpell` ignores mana and runes (`PlayerbotAI.cpp:3588`, `TRIGGERED_IGNORE_POWER_AND_REAGENT_COST`),
  so rune-less death knights were elected and failed (DK snare acts FAILED 14/40, 10/31, 5/18, 9/28),
  re-elected each scan: icch1 1:15-1:23 the zombie ran unslowed while Ichbal and Ichbah failed.
  A snare in flight left the zombie unslowed for the next scan, so a second bot cast too (icch1
  1:22.534 Concussive Shot, 1:22.775 Frost Shock; 1-8 such pairs a pull). Kiters were electable,
  though the kite hold lets them only kite.

**Fix** (`ValithriaControl.cpp`, `ValithriaKite.cpp`, `ValithriaState.*`, `ValithriaTick.cpp`,
`ValithriaActions.cpp`):

- A zombie needs a snare unless a slow on it lasts over 1 s more and it runs under 90% of its
  victim's speed; the snarer must pay for the spell (mana, runes) and not be kiting; a failed snarer
  sits out 1.5 s; a cast holds that zombie's next election 1 s.
- Kite legs keep the zombie's running reach plus 2.5 yd (about 10), or, already inside it, never
  close in; endpoints stay 12 yd off. Replay: no leg inside 7.66 yd, `blocked` 0.2-0.8% of kite
  samples (was 1.0-3.9%).
- Probe `vd.health` (her health floored to 5%) and reader sections `--health`, `--chase`.

**Next window should show:** 25H zombie deaths well under 12 a pull and none of the kiter-at-7.6-yd
shape; `--chase` share at 7 yd/s or more falling from about 35% toward the run-in from the door;
DK snare FAILED acts near zero (`postmortem.py --bot`); 25N zombie deaths 0-2. `--health` gives
25N's peak and when it stalls: size question 1 on it.

**Previous fix:** none (first round). Shared code: none touched.

## Round 2 (traces on `6fb528b18`)

**Read:** w125 reports `w125-valithria-dreamwalker-25n-job5.md`, `-25h-job6.md` (30 valid pulls each,
one per pool); `--mana`, `--health` and kill and snapshot scans over all 60 traces; timelines from
`631_161_…1796644620` (iccn2 B), `631_155_…1796644565` (iccn4 A), `631_99_…1796644305` (icch1 A).

**Deaths a pull by mechanic:**

- 25N A: Lay Waste 14.8, abomination 6.3, zombie 2.9, Gut Spray 2.1; B: 13.3, 6.5, Gut Spray 3.0,
  zombie 2.8; C: 9.7, 9.5, zombie 3.7, Gut Spray 2.5. Lay Waste's first death median 8:33.
- 25H A: zombie 14.5, abomination 12.4, Gut Spray 2.2, worm 1.7; B: 14.6, 9.7, worm 2.6, Gut Spray
  2.2; C: abomination 13.4, zombie 13.0, worm 2.3, Gut Spray 1.4. Zombies' first death median 1:16.

**Previous fix (round 1, zombies): failed** in every composition. Zombie deaths a pull: 25H A 14.5,
B 14.6, C 13.0 (12, 12, 20 on `71cd04ca2`); 25N 2.9, 2.8, 3.7 (2, 2, 4). `--chase` share at 7 yd/s
or more still 28-41% on 25H. The kill shape persists: icch2 (`631_107_…`) Ichcav 2:29, Ichcal 4:32,
Ichcaq 5:19 died on the ring at 7.5 yd to a zombie at 7.9-8.0 yd/s whose last snare was 0.7-19 s old.

**Picked: 25N's clock, through the healers** (the cascade's ~680 deaths at 25N; decision 8 sets the
healer work first).

Root causes (lines as of `6fb528b18`):

- Raid healers run dry, portal healers never: all 60 raid-duty healers fell under 5% mana at 25N
  (median 4:14) and spent 34% of their living time there, against none of 60 portal healers (25H: 58
  of 62 at 3:29, 30%; 1 of 58). The split (`ValithriaHealers.cpp:67-75`) gives raid duty to the two
  lowest-guid non-paladins, the disc priest and resto shaman in every design: the "priests and
  shamans heal her less" figure is that duty.
- Innervate went to damage dealers: resto druids hold portal duty, and their self-Innervate
  (`RestoDruidStrategy.cpp:82`, `medium mana` at 25) never outranks `icc valithria heal` at 63
  (`ValithriaDefinition.cpp:52`): 1 cast in 30 pulls. Balance druids cast it on themselves under
  40% mana (`BalanceDruidStrategy.cpp:203`, 43). Only cat druids give it to a healer, under 15%
  (`CatDruidStrategy.cpp:103`, 41, all on raid healers).
- Raid healers topped the raid: they heal her only while everyone within 40 yd is at 85%
  (`ValithriaHealers.cpp:229`), false 43% of the pre-cascade time at 25N (61% at 25H). The generic
  engine then put 2564 of 4141 player casts at 25N on targets at 65% or more, Power Word: Shield 859
  of them. Overheal on raid members, Beacon of Light's free transfers aside: raid duty 31% at 25N,
  25% at 25H (portal 83%, 64%, paid by Vigor).
- Raid healers' heals on her are worth little: no Vigor reaches them, while a portal paladin's Holy
  Light on her went from ~21k at 0:00 to ~99k at 5:00 (iccn2 Icncac's Glyph of Holy Light splash, a
  tenth of it: median 2071 → 9870). They cast 44% of the heals aimed at her at 25N (4356 of 9925),
  by that ratio about a fifth of her healing at most. So this fix moves the clock little: question 1.
- Suppressers: 0.8-1.4 channel on her on average over 0-7 min in 8 pulls at 25N (−8 to −14%
  healing taken), 1.5-2.2 in 6 at 25H; 10-13 alive from 7:00 in 12 pulls at 25N, when she stalls:
  question 2.

**Fix** (`ValithriaHealers.*`, `ValithriaActions.*`, `ValithriaTriggers.*`, `ValithriaDefinition.cpp`):

- `icc valithria innervate` at `ACTION_RAID + 3.5`, above the heal node: every druid bot but a tank,
  outside Dream State, Innervates the healer with the least mana under 60% in range and sight,
  itself included, skipping portal-duty healers and anyone carrying Emerald Vigor; `innervate` and
  `innervate on healer` blocked while she is live.
- Raid healers heal her unless a tank within 40 yd is under 85% or anyone else under 65%; replayed
  on the snapshots, that blocks them 27% of the pre-cascade time at 25N (43% at 25H).
- Reader `--mana`: per healer its duty, casts and share on her, first time and share of time under
  5% mana, Innervates taken; each Innervate with its target's mana; overheal by duty, beacon aside.

**Next window should show:** in `--mana`, Innervates on raid-duty healers from resto, balance and cat
druids, about 3 per druid, none self-cast by a damage dealer; raid healers' `dry` share under 34%
at 25N and 30% at 25H, their first dry later than 4:14 and 3:29; raid duty's share of casts on her
above 44% and 35%, its overheal under 31% and 25%; no more worm or tank deaths before the cascade.
Her 80% mark gains a little at most.

**Checks read on icch1** (`631_99_…`): no death inside a Dream State window, `owned` on both
abomination tanks, the paladin's beacon `her`, and the 25-stack cap held portal healers out (Ichbab
after 4 dreams, Ichbae at 25 by 5:11).

**Shared code:** none touched; the generic Innervates are blocked by name inside this encounter only.

## Round 3 (traces on `3a80eba9f`)

**Read:** w127 reports `w127-valithria-dreamwalker-25n-job5.md`, `-25h-job6.md` (30 valid pulls each,
one per pool); `--mana`, `--health`, suppresser snapshot counts and pre-cascade deaths over all 60
traces, and the same over w125's 60 on `6fb528b18` for the comparison; zombie kills classified by
kite state and snare age over the 30 heroic traces; `--suppressers` on `631_159_…1796654227` (iccn2 B).

**Deaths a pull by mechanic:**

- 25N A: Lay Waste 12.5, abomination 6.0, zombie 3.4, worm 2.3, Gut Spray 2.2; B: 9.4, 8.3, zombie
  4.5, worm 2.9, Gut Spray 1.8; C: 13.6, 6.7, zombie 3.8, Gut Spray 2.8, Volley 1.6. Lay Waste's first
  death median 8:37.
- 25H A: zombie 15.5, abomination 10.0, Gut Spray 2.2, worm 2.1, Twisted Nightmares 1.4; B: 12.8,
  10.4, worm 3.2, Gut Spray 2.3; C: 14.8, 11.5, Gut Spray 3.1, worm 1.3. Zombies' first death median
  0:54.

**Previous fix (round 2, healer mana): worked on its target; the clock did not move.** Raid-duty
healers' share of alive time under 5% mana, `6fb528b18` → `3a80eba9f`: 25N A 33 → 23%, B 39 → 29%,
C 29 → 23%; 25H A 30 → 19%, B 31 → 24%, C 27 → 17%. First dry (median): 25N A 4:20 → 5:15, B 4:06 →
4:12, C 4:20 → 5:01; 25H A 3:36 → 3:56, B 3:02 → 3:07, C 3:39 → 3:30. B, with one non-tank druid
(balance), moved least. Innervates: 171 at 25N (resto 58, cat 60, balance 53) and 107 at 25H, every
one on a raid-duty healer; w125 had 67 balance and 2 resto self-casts. Raid duty's share of
all healer casts on her 44 → 50% (25N), 40 → 47% (25H); its overheal on raid members 31 → 25%, 25 →
20%. Her 80% mark: 17 of 30 on both builds (peak medians A 85 → 82.5, B 75 → 75, C 77.5 → 82.5);
25H 55-65% on both. Worm and tank deaths before the cascade (first five deaths inside 30 s) did not
fall: 25N worm 0.7 → 1.5 a pull, tank 0.2 → 0.3; 25H worm 0.6 → 0.8, tank 0.2 → 0.6. One build, so
no regression call.

**Picked: plan decision 10**, the user's yes to both round 2 questions, aimed at 25N's clock.

- Her healing rides on Vigor (round 2: a portal paladin's Holy Light on her ~21k at 0:00, ~99k at
  5:00; raid healers carry none). The split (`ValithriaHealers.cpp:92` as of `3a80eba9f`, `wanted =
  IsRaid25Man(bot) ? 2 : 1`) kept two of four healers off the portals at 25.
- Suppressers sat in tier 1 with worms (`ValithriaTargets.cpp:36-52`: skeleton and archmage 0, worm
  and suppresser 1, zombie and abomination 2). Mean channelling on her at 25N: 1.1-1.7 over
  1:00-6:00, 3.2-4.4 over 7:00-8:00, 6.6-7.3 over 8:00-9:00 (−30-70% healing taken while she stalls);
  25H 1.0-2.2 over 1:00-5:00, 3.0-3.5 over 5:00-6:00, 4.4-6.2 over 6:00-7:00. 54 spawned a pull at
  25N and 36 at 25H; those killed lived a median 22.7 s (25N) and 23.3 s (25H) from their first
  sample, p75 29.2 s and 32.4 s.

**Fix** (`ValithriaHealers.*`, `ValithriaTargets.cpp`, `ValithriaTick.cpp`):

- `AssignHealers` keeps one raid healer at both sizes, never the last bot healer; its unused `bot`
  parameter is dropped. The lowest-guid non-paladin takes it, the disc priest in every design; the
  portals go to A paladin, shaman, druid; B paladin, shaman, holy priest; C shaman, holy priest,
  druid. 10-man is unchanged (one and one).
- `TierOf`: skeleton 0, suppresser 1, archmage 2, worm 3, zombie and abomination 4. Archmages now
  rank strictly below skeletons too; worms stay below archmages.
- Reader `--suppressers`: per minute, mean suppressers alive and channelling Suppression (snapshot
  casting column 70588), and how many spawned, how many were gone before the end and their median
  life; test added.

**Next window should show:** `--heal` one raid and three portal healers at 25, `--waves` three claims
a wave; `--suppressers` channelling at 25N under 3.2-4.4 over 7:00-8:00 and under 6.6-7.3 over
8:00-9:00 (25H under 3.0-3.5 over 5:00-6:00), killed suppressers' median life under 22.7 s; her 80%
mark in more than 17 of 30 at 25N and before ~6:30, 25H past 65%. Watch, as costs of the change: the
lone raid healer's dry share (17-29% now), deaths before the cascade (25N 3.2-4.9 a pull, 25H
6.2-8.5), and archmage deaths at 25N (Volley 34, archmage melee 36, Column 6, Mana Void 4).

**Shared code:** none touched.

## Round 4 (traces on `d98c29b4a`)

**Read:** w129 reports `w129-valithria-dreamwalker-25n-job5.md`, `-25h-job6.md` (30 valid pulls
each, one per pool). Over all 60 traces and w127's 60 on `3a80eba9f`: deaths by mechanic and
composition, health marks, suppressers per minute, add lives, the raid healer's mana; per add-melee
death the killer's age, the bots targeting it and the victim's healing; abomination kills against
`vd.tank` and `vd.kite`; tank deaths' damage and healing; heroic zombie kills' speed, snare age and
snare-class bots in reach. `postmortem --death 1`/`--bot Ichqai` on icch16 (`631_166_…1796660832`);
`--abominations` on iccn28 (`631_152_…1796660753`); `--waves` on iccn8 and icch1.

**Deaths a pull by mechanic:**

- 25N A: abomination 10.4, worm 7.4, zombie 4.9, Gut Spray 2.5, archmage 2.3; B: abomination 12.5,
  zombie 4.9, Gut Spray 3.2, worm 3.1, Lay Waste 1.7; C: abomination 7.9, worm 6.6, zombie 5.3,
  archmage 3.4, Volley 2.5.
- 25H A: zombie 12.5, abomination 8.9, worm 6.4, Gut Spray 1.9; B: 11.4, 8.2, worm 6.2, Gut Spray
  1.7; C: 12.6, 8.6, worm 5.4, Gut Spray 2.1.

**Previous fix (round 3): suppressers worked in every composition; her clock moved only at 80%.**

- Suppressers channelling on her, `3a80eba9f` → `d98c29b4a`: 25N over 7:00-8:00 A 3.2 → 2.7, B 4.4
  → 2.5, C 3.9 → 2.3; over 8:00-9:00 6.6 → 5.1, 7.3 → 3.8, 6.6 → 4.5; 25H over 5:00-6:00 3.0 → 2.1,
  3.1 → 1.8, 3.5 → 1.9. Killed ones' median life 25N 22.5-23.3 → 17.0-17.3 s, 25H 22.3-25.5 →
  16.9-18.0 s.
- Split as asked: one raid and three portal healers, three claims a wave. The lone raid healer's
  share under 5% mana: 25N A 4%, B 25%, C 14%; 25H A 5%, B 11%, C 9%.
- Her marks: 60% and 70% within 10 s of `3a80eba9f` in every 25N composition (A 2:38, 4:35; B 3:00,
  4:49; C 2:40, 4:47). 80% in A 6 → 7, B 3 → 4, C 8 → 7 of 10, medians A 6:30 → 5:40, B 7:50 →
  6:21, C 6:27 → 6:25. 25H peaks 55-65% → 50-70%.
- Costs, one build so no regression call: worm melee 25N 2.0 → 5.7 a pull, 25H 2.2 → 6.0 (killing
  worms' median age 9 → 15 s and 11 → 18 s; 160 of 171 and 174 of 180 had no bot targeting them).
  25N archmage melee 36 → 72, Volley 34 → 51. Deaths before the cascade 25N A 3.8 → 4.5, B 4.9 →
  6.3, C 3.2 → 5.6; cascade A 8:21 → 7:00, B 8:04 → 6:48, C 8:17 → 7:44. First tank death 25N 8:37
  → 7:08, 25H 4:59 → 4:21.

**Picked: abomination melee** (565, the most deaths; 25N 308, 25H 257).

- Kills by an abomination a live tank held, of anyone but that tank: 57 at 25N, 60 at 25H, the
  holder a median 24-25 yd off it. In 45 and 41 of them the holder was kiting a zombie (25N A 20,
  B 18, C 7; 25H A 18, B 12, C 11); tanks kited while holding one 18-38 s a pull at 25N, 14-17 s at
  25H.
- Root cause: `Kiting` (`ValithriaKite.cpp:80` as of `d98c29b4a`) exempted a tank only while
  `HoldsAbomination` (`ValithriaTanks.cpp:49-54`), true once the abomination's victim is the tank. A
  tank given an abomination still on someone else, with a zombie after it, kited the ring instead;
  the kite (emergency +5, an exclusive hold) outranks the taunt (raid +7) and the target action, so
  it never went for its abomination. iccn28: Icoeaa held one from 6:34.8 and kited a `ring cw` leg
  until 7:32 while it killed six, three of them healers.
- The rest is plan-level: both tanks dead (92, 116), more abominations than tanks (115, 40), the
  tank itself (44, 41).

**Fix** (`ValithriaKite.cpp`, `ValithriaTanks.*`):

- `OwnedAbomination`, the tank's assigned abomination while alive; `HoldsAbomination` and the taunt
  read it. `Kiting` exempts a tank with one assigned, on it yet or not, so the tank taunts it back or
  walks to it and face-tanks the zombie meanwhile, as the doc's ring-kite decision intends.
- Reader `--abominations` (not in `SUMMARY`): per abomination melee death, its own tank, held by
  another tank and that tank's kite leg, or held by none; the time tanks kited while holding one;
  test added.

**Next window should show:** `--abominations` kills while the holding tank kited near 0 (45 at 25N,
41 at 25H) and tanks' kiting while holding near 0 s (`vd.tank` lapses up to 0.5 s after its
abomination dies); kills by a held abomination of others well under 57 and 60. Watch, as costs:
tank deaths to zombie melee (the first tank death was a zombie's in 10 of 30 at 25N, 9 at 25H), the
first tank death (7:08, 4:21) and the cascade's start.

**Questions for the user:**

1. **Worms ahead of archmages?** Since worms rank after suppressers and archmages, their bites kill
   5.7 a pull at 25N and 6.0 at 25H (2.0 and 2.2 when they shared a tier with suppressers); the
   worms that kill have lived 15-18 s with no bot attacking them. A worm has 70k health at 25N (112k
   at 25H). Choice: skeleton, suppresser, worm, archmage, or keep archmages ahead of worms.
   Recommended: worms ahead; they die in seconds, archmages wait that long, suppressers keep their
   place.
2. **Heroic zombies earlier?** On 25H zombies kill ~12 a pull, nearly all while their victim kites: an
   8 yd/s zombie catches a 7 yd/s kiter whenever no snare holds (158 of 234 kiting kills had none
   cast for 8 s), and zombies live ~30 s because they rank last. Choice: on heroic, ranged take
   zombies right after suppressers (still ranged only), or keep them last. Recommended: right after
   suppressers on heroic; normal zombies (5 yd/s) stay last.

**Shared code:** none touched.

## Round 5 (traces on `4f95646ef`)

**Read:** w131 reports `w131-valithria-dreamwalker-25n-job3.md`, `-25h-job4.md` (30 valid pulls
each, one per pool), and w129's 60 on `d98c29b4a` for the verdict. Over each build's 60 traces:
deaths by mechanic per composition, `--abominations`, loose abomination kills against the tanks'
first deaths, first tank death and its mechanic, her marks. On `4f95646ef` also `--lives` per
composition, the adds up at each worm and zombie kill, healing on tanks in their last 15 s, and
`vd.target` time by role; `--lives` on iccn2 (`631_67_…1796666818`) and icch4 (`631_64_…1796666843`).

**Deaths a pull by mechanic:**

- 25N A: abomination 10.7, worm 5.1, zombie 4.4, Gut Spray 3.3, Lay Waste 2.4, Volley 2.2; B: 12.0,
  worm 5.2, zombie 4.4, Gut Spray 2.7, Volley 1.8; C: 8.8, zombie 5.9, worm 4.0, Gut Spray 3.3, Lay
  Waste 2.6.
- 25H A: zombie 12.6, abomination 9.2, worm 5.2, Gut Spray 1.8; B: zombie 9.5, 8.3, worm 7.0, Gut
  Spray 2.6; C: zombie 13.6, 8.3, worm 4.9, Gut Spray 2.0.

**Previous fix (round 4): worked in every composition.**

- Kills by an abomination whose holding tank kited a zombie, `d98c29b4a` → `4f95646ef`: 25N A 20 →
  0, B 18 → 0, C 7 → 0; 25H A 18 → 0, B 12 → 0, C 11 → 0. Tanks' kiting while holding one, median a
  pull: 25N 21.2, 20.8, 7.8 s → 0.1, 0.1, 0.3 s (max 0.6, the `vd.tank` lapse); 25H 11.0, 6.9, 6.0 s
  → 0.1 s.
- Kills of others by an abomination a live tank held: 25N 57 → 9, 25H 60 → 15.
- Costs, one build so no regression call: abomination deaths a pull unchanged (25N 10.3 → 10.5, 25H
  8.6 → 8.6); held by none 207 → 263 and 156 → 186; own-tank kills 44 → 43 and 41 → 57; first tank
  death to abomination melee 8 → 10 of 30 at 25N, 4 → 17 at 25H, to a zombie 10 → 5 and 9 → 7.
- Her 80% mark at 25N in A 7 → 9, B 4 → 3, C 7 → 6 of 10; two kills (C). 25H peaks 50-70% → 55-65%.

**Picked: worm melee (314) and heroic zombie melee (357)**, as plan decisions 25 and 26 answer
round 4's questions; abominations rank first but are plan-level (question 1).

- Worms (`--lives`): killers a median 12-18 s old per composition; 124 of 143 at 25N and 151 of 171
  at 25H never targeted by a bot; all worms lived a median 6-11 s. An archmage was up at 126 and 151
  of those kills; no skeleton or suppresser at 17 and 38.
- Heroic zombies: killers 27-32 s old, a bot had them targeted a median 8-22% of their samples, 111
  of 357 never; zombies lived 26-30 s. No skeleton or suppresser was up at 150 of the 357 kills.
- Root cause: `TierOf` (`ValithriaTargets.cpp:37-55` as of `4f95646ef`) ranked archmages (2) ahead
  of worms (3) and zombies last with abominations (4).

**Fix** (`ValithriaTargets.cpp`): `TierOf(entry, heroic)`: skeleton 0, suppresser 1, worm 3,
archmage 4, abomination 5; a zombie 2 on heroic, else 5 beside abominations. Melee still never take
a zombie, so on heroic only ranged move to them; review added: nobody takes a zombie at 1 health,
already bursting. Reader `--lives` (not in `SUMMARY`): per add kind its median life, its melee
kills, the killer's age and the share of its samples a bot targeted it; test added.

**Next window should show:** worm killers targeted above 0% in `--lives` and worm melee under 4.8 a
pull at 25N and 5.7 at 25H, at least the kills with no skeleton or suppresser up (17, 38) gone; on
25H zombies living and their killers aged under 26-32 s, targeted above 8-22%, zombie melee under
11.9 a pull. Watch, as costs: 25N archmage deaths (melee 49, Volley 47, Column 6, Mana Void 6) and
heroic Acid Burst deaths (5), since more zombies now burst beside their kiter.

**Question for the user:**

1. **Abominations ahead of archmages?** Abominations kill the most (10.5 a pull at 25N, 8.6 at 25H)
   and live 26-53 s under a tank, because damage dealers take them last: melee spend 11-14% of their
   time on them and 26-27% on archmages. Two tanks (decision 7) can't hold a third: 137 kills came
   while every live tank held one, and abomination melee made 10 of 30 first tank deaths at 25N and
   17 at 25H, ahead of the cascade (312 kills after both tanks' first deaths). Archmages kill ~3.6 a
   pull at 25N (melee, Volley, Column, Mana Void), ~0.6 at 25H. Choice: damage dealers take a
   tank-held abomination right after worms (skeleton, suppresser, worm, abomination, archmage;
   heroic zombies stay third for ranged), or keep it last. Recommended: ahead, at both difficulties;
   the costs are each abomination's five worms sooner, which now rank above it, and archmages casting
   longer.

**Shared code:** none touched.

## Round 6 (traces on `a0320f695`)

**Read:** w133c reports `w133c-valithria-dreamwalker-25n-job2.md`, `-25h-job3.md` (30 valid pulls
each, but they list 29 and 24; regenerated with `raidtest.py report --head a0320f695 --pulls 1` for
all 30), w131's 60 on `4f95646ef` for the verdict. Over each build's 60 traces: deaths by mechanic
per composition, `--abominations`, `--lives`. On `a0320f695` also zombie target switches and their
cause (heal, taunt, targeting), the zombie kills' last 8 s, every Gut Spray application against the
abomination's target, distance and bearing, and Twisted Nightmares stacks at death, in-dream damage
against healing, and dreamers' casts by class.

**Deaths a pull by mechanic:**

- 25N A: abomination 9.3, Gut Spray 3.9, zombie 3.9, archmage melee 3.5, worm 3.4, Lay Waste 3.1,
  Volley 2.8; B: 11.7, zombie 4.8, worm 3.5, Gut Spray 3.4, archmage 1.9; C: 9.1, zombie 5.4, worm
  4.5, Gut Spray 3.5, Volley 3.0.
- 25H A: abomination 11.9, zombie 7.4, worm 4.2, Gut Spray 3.7, Twisted Nightmares 1.2; B: 11.2,
  zombie 8.1, worm 3.6, Gut Spray 2.7, Twisted Nightmares 1.9; C: 10.2, zombie 6.7, worm 6.3, Gut
  Spray 3.0, Twisted Nightmares 1.4.

**Previous fix (round 5): heroic zombies worked in every composition; worms mixed.**

- Heroic zombie melee a pull, `4f95646ef` → `a0320f695`: A 12.6 → 7.4, B 9.5 → 8.1, C 13.6 → 6.7;
  zombie life 29 → 16 s, killer age 28 → 19 s, targeted 13% → 24%, never-targeted killers 111 → 53.
- Worm melee a pull: 25N A 5.1 → 3.4, B 5.2 → 3.5, C 4.0 → 4.5; 25H A 5.2 → 4.2, B 7.0 → 3.6,
  C 4.9 → 6.3. Worm life 9 → 5 s (25N), 9 → 7 s (25H), but the killers are still never targeted
  (94 of 114, 122 of 141), 11 s old, a median 7 worms up; at the kills the bots' commonest pick was
  suppressers in 56/57 (25N/25H), skeletons in 35/49, worms in only 22/35. 25N worm deaths before
  4:00 53 → 55, 4:00-6:00 29 → 8.
- Costs, one build so no regression call: 25H abomination melee 8.6 → 11.1 a pull (held by none 186
  → 270, after both tanks' first deaths 150 → 214); 25N archmage melee 49 → 77, Volley 47 → 74, Lay
  Waste 58 → 71; 25H Acid Burst 5 → 10.

**Picked: Gut Spray (202), with Twisted Nightmares (47) as a small independent second.** Abominations
and 25N zombies rank above it but need a kill-order call (questions 1 and 2); worms already moved.

- Gut Spray: 1220 applications at 25N (tank 735, melee 361), 946 at 25H; cleanses work (nearly all
  off before 11 s). Deaths 25N melee 44, tank 25, ranged 25, heal 14; 25H melee 42, tank 29, ranged
  17, heal 6. Melee hit while not its target, 25N/25H: in its cone while on another add 208/173,
  within 2.2 yd on another add 68/47, within 2.2 yd while attacking it 60/60 (at its back ~1.2 yd
  out). A held abomination's spray hit bystanders in 110 of 735 casts at 25N (271 hit), 79 of 544 at
  25H (192); they were on that abomination 82/77, suppressers 67/37, archmages 43/45, skeletons 43/21.
- Root cause: nothing moved a non-tank out of it. `Danger` (`ValithriaHazards.cpp:96-112` on
  `a0320f695`) knew columns and bursts only, and the generic `SetBehindTargetAction`
  (`MovementActions.cpp:2906`) parks melee at max(distance, melee range / 2) less both reaches,
  1.2-1.5 yd from an abomination's centre, where the cone hits at any bearing (boundary radius at
  least 2 yd; engine pitfalls).
- Twisted Nightmares: all 47 on portal healers, 27 inside Dream State at 12-24 stacks, below the
  25-stack skip. Inside dreams the DoT dealt 14.5M against 14.6M healing received. Shaman portal
  healers cast 1263 times in dreams, 1063 of them totems (Flametongue 344, Mana Spring 289, Stoneskin
  251, Wrath of Air 189) against Riptide 42, Chain Heal 24, Healing Wave 22; deaths to it per
  portal-healer seat: shaman 20 of 29 (16 in a dream), priest 12 of 21, paladin 12 of 20, druid 3 of
  20. Root cause: the generic totem nodes keep firing in Dream State, where a flying shaman leaves its
  totems behind.

**Fix:**

- `ValithriaHazards.cpp`: a third danger, `spray` (boss doc, Duties: Spray dodge): within 2.75 yd
  of an abomination on someone else, or in its cone widened to 120°, a bot walks forced to the
  nearest of 4 collision-checked spots clear of every cone (140°) and core (3.25 yd): melee round
  their target in reach, off its front; ranged round themselves in spell reach; healers near her.
  Spots may lie past the 30 yd disc, as abominations sit 24-45 yd out. A human is never moved.
- `ValithriaMultipliers`: `icc valithria dream totems` zeroes every totem cast and Call of the
  Elements in Dream State.
- Reader `--spray` (not in `SUMMARY`), test added.

**Next window should show:** `vd.dodge spray` spans; melee bystander hits in `--spray` well under
341 (25N) and 296 (25H) over 30 pulls; Gut Spray deaths under 3.6 a pull at 25N and 3.1 at 25H,
melee's under 44 and 42; no damage cost: abomination lives (median 39 s 25N, 46 s 25H) and
abomination melee not up. No totem cast inside Dream State; Twisted Nightmares deaths under 47,
shamans' under 20.

**Questions for the user:**

1. **Abominations ahead of archmages** (round 5, still open). Abomination melee since rose to 11.1 a
   pull at 25H and stays 9-12 everywhere, most with no tank holding one; still recommended: ahead,
   at both difficulties.
2. **On normal, zombies ahead of archmages?** Zombie melee is 4.7 a pull at 25N and isn't a bot
   bug: zombies follow threat, so each changes victim ~6.6 times, mostly to a healer that healed (596
   switches) or a tank that taunted it off one (325); 97 of 141 victims had kited in their last 8 s,
   26 never did (it turned on them in reach). Heroic's ranged-on-zombies-third (decision 26) cut
   zombie melee there by over a third. Choice: at 25N and 10N ranged take zombies right after worms
   (skeleton, suppresser, worm, zombie, archmage, abomination; with question 1 also yes,
   abominations before archmages), or keep them last. Recommended: yes; the cost is archmages
   living longer, whose deaths already rose (archmage melee 77, Volley 74 over 30 pulls).

**Shared code:** none touched.

## Round 7 (traces on `ba0a7ffd7`)

**Read:** w137 reports `w137-valithria-dreamwalker-25n-job1.md`, `-25h-job2.md` (30 valid pulls
each, all listed). Over the 60 traces: deaths by mechanic per composition, `--spray`,
`--abominations`, `--lives`, peak health and first tank death, shamans' totem casts inside Dream
State, Twisted Nightmares deaths by class, and damage dealers' live time per `vd.target` pick (now
in `--adds`).

**Deaths a pull by mechanic:**

- 25N A: abomination 9.2, zombie 5.2, Lay Waste 2.9, Volley 2.7, worm 2.5, Gut Spray 2.5, archmage
  melee 1.9; B: 13.9, zombie 4.8, worm 3.1, Lay Waste 2.1, Gut Spray 2.0, archmage 1.8; C: 5.5,
  zombie 5.0, worm 3.9, Lay Waste 3.1, Gut Spray 3.0, archmage 2.6, Volley 1.6. Kills: iccn13 (A,
  2 deaths), iccn6 (C, 4), iccn9 (C, 3), at 7:50-8:06.
- 25H A: abomination 12.0, zombie 6.9, worm 3.8, Gut Spray 2.9, Twisted Nightmares 2.0, Volley 1.5;
  B: 13.0, zombie 6.9, worm 2.8, Gut Spray 2.6, Twisted Nightmares 1.5; C: 10.1, zombie 7.8, worm
  5.1, Gut Spray 2.4, Twisted Nightmares 1.6, Lay Waste 1.2.

**Previous fix (round 6): Gut Spray worked at 25N in every composition and at 25H A and C; the
totem block worked.**

- Gut Spray deaths a pull, `a0320f695` → `ba0a7ffd7`: 25N A 3.9 → 2.5, B 3.4 → 2.0, C 3.5 → 3.0;
  25H A 3.7 → 2.9, B 2.7 → 2.6, C 3.0 → 2.4. Melee bystander hits 25N 341 → 189 (A 60, B 64, C 65),
  25H 296 → 227 (78, 69, 80); bystander hits by place, 25N cone 200, core 49; 25H 198, 77. Melee
  deaths to it 25N 44 → 30, 25H 42 → 43. `vd.dodge spray` spans 4858 (25N), 3962 (25H).
- No damage cost on one build: abomination life median 25N 39 → 36/43/43 s (A/B/C), 25H 46 →
  36/38/46 s; abomination melee a pull 25N 9.3/11.7/9.1 → 9.2/13.9/5.5, 25H 11.9/11.2/10.2 →
  12.0/13.0/10.1.
- Totems: none of 3073 shaman totem casts fell inside Dream State (175 shaman dreams). Shamans'
  Twisted Nightmares deaths 20 → 10, but paladins' 12 → 18 and druids' 3 → 14, so the total held:
  47 → 50 (A 1.2 → 2.0, B 1.9 → 1.5, C 1.4 → 1.6).

**Picked: abomination melee (637) and zombie melee (366), through the user's kill-order answers:
decision 31, and decision 26 extended to normal by decision 30.**

- Abominations: 238/278 (25N/25H) of the deaths came from one nobody held, 38/64 from its own tank,
  10/9 from one another tank held. Damage dealers' live time per pick over the 30 pulls: 25N melee
  archmage 24%, abomination 12%; ranged archmage 24%, abomination 7%; 25H melee 27%, 11%; ranged
  15%, 8%. Abominations lived a median 36-46 s.
- Zombies at 25N: ranged spent 12% of their live time on them (25H 23%, where they rank third);
  they lived a median 28 s (25H 17-19 s), and their killers were 39-51 s old and never targeted
  (median share 0%; 25H 11-20%).
- Root cause: `TierOf` (`ValithriaTargets.cpp:40-59` on `ba0a7ffd7`) ranked a held abomination
  last (5, archmages 4) and a normal zombie last too (5, heroic 2).

**Fix:**

- `ValithriaTargets.cpp` `TierOf`: skeleton 0, suppresser 1, zombie 2, worm 3, abomination 4,
  archmage 5, at every difficulty. Zombies stay ranged only, abominations only once a tank holds
  them.
- Reader `--adds`: melee and ranged bots' live time per pick, each bot cut at its first death;
  `TIERS` in the new order; test updated.

**Next window should show:**

- 25N ranged time on zombies up from 12% toward 23%; 25N zombie life under 28 s; zombie melee under
  150 (25N A/B/C 5.2/4.8/5.0 a pull).
- Damage dealers' time on abominations above 7-12% and on archmages below 15-27%; abomination life
  under 36-46 s; abomination melee under 286 (25N) and 351 (25H), held by none under 238/278.
- Costs, read before any regression call: archmage melee 63/22, Volley 52/25, Mana Void, Column of
  Frost; worm melee 95/117, now behind zombies for ranged; Acid Burst 6/16; Gut Spray on melee, now
  on held abominations ahead of archmages (melee bystander hits 189/227, melee deaths to it 30/43).
  If 25N loses by zombies third across builds, decision 30 sends them back to heroic only.

**Questions for the user:** none.

**Shared code:** none touched.

## Round 8 (traces on `42a171ef9`)

**Read:** w139 reports `w139-valithria-dreamwalker-25n-job7.md`, `-25h-job8.md` (30 valid pulls
each, all listed). Over the 60 traces: deaths by mechanic per composition and before the first tank
death, `--abominations`, `--lives`, `--adds`; each worm kill against the adds within 50 yd and the
bots' picks then; worm batch sizes; Volley casts, landings and kicks; tank taunts by target; each
first tank death against the raid healer's yards, mana, casts and healing (now `--tanks`).

**Deaths a pull by mechanic:**

- 25N A: Volley 6.1, Lay Waste 5.4, worm 5.0, archmage melee 4.2, abomination 2.6, zombie 1.7; B:
  abomination 7.4, worm 4.8, archmage 3.5, Volley 3.1, zombie 3.0, Gut Spray 2.7, Lay Waste 2.5; C:
  worm 7.1, archmage 5.5, Volley 4.4, abomination 4.4, zombie 2.0, Lay Waste 1.7. Kills: iccn13 (A,
  5 deaths, 7:52), iccn3 (C, 1, 8:08).
- 25H A: zombie 7.7, worm 6.0, abomination 5.6, Volley 5.2, archmage 2.6, Gut Spray 1.8, Twisted
  Nightmares 1.7; B: abomination 7.9, zombie 7.1, worm 4.9, Volley 2.8, Gut Spray 2.1; C: zombie
  8.1, abomination 7.0, worm 4.9, Volley 3.8, archmage 2.5.
- Before the first tank death: 25N A 13.6 (worm 4.9, archmage 1.9, Volley 1.7), B 8.1 (worm 3.1), C
  8.1 (worm 4.6); 25H A 13.1 (zombie 4.6, worm 4.6, Twisted Nightmares 1.5), B 5.5 (zombie 2.2,
  worm 1.5), C 7.6 (zombie 3.8, worm 1.5).

**Previous fix (round 7): worked for abominations in every composition and for 25N zombies.**

- Abomination melee a pull, `ba0a7ffd7` → `42a171ef9`: 25N A 9.2 → 2.6, B 13.9 → 7.4, C 5.5 → 4.4;
  25H A 12.0 → 5.6, B 13.0 → 7.9, C 10.1 → 7.0. Held by none 238/278 → 95/127. Damage dealers' time
  on abominations 25N melee 12 → 17%, ranged 7 → 9%, 25H 11 → 19%, 8 → 10%; on archmages 25N 24 →
  16%, 24 → 12%, 25H 27 → 15%, 15 → 12%. Abomination life 25N 28 s, 25H 41 s.
- 25N zombie melee A 5.2 → 1.7, B 4.8 → 3.0, C 5.0 → 2.0; ranged time on them 12 → 22%, life 28 →
  19 s. 25H unchanged as expected (6.9/6.9/7.8 → 7.7/7.1/8.1).
- Costs, one build so no regression call: worms 95/117 → 169/158 (abominations die sooner, 8 worms
  each), Volley 52/25 → 136/118, archmage melee 63/22 → 132/65, 25N Lay Waste 81 → 96; Gut Spray
  75/79 → 49/52. 25N peak 80%+ in 21 → 25 of 30, clean kills 3 → 2.

**Picked: abomination melee (349), through the tank deaths that loose them.** Worms (327) rank
second and need a kill-order call (question 1).

- ~93% of abomination melee came after the first tank death (25N 0.7/0.1/0.1 a pull before it, 25H
  under 0.5). First tank deaths by blow: abomination 11/13, Gut Spray 4/6, zombie 4/5 (25N/25H).
- Of 22 (25N) and 25 (25H) first tank deaths with the raid healer alive, the tank stood past 40 yd
  from it at the death and 5 s before in 9 and 11, mostly 45-65 yd from her (iccn20 Icnuaa 52 yd
  off for 15 s, icch24 Ichzab 64). In its last 15 s the raid healer healed it a median 0 (within
  reach 11.7k/17.5k) and cast on her 38/89 times.
- Root cause: `GetVdHealTarget` (`ValithriaHealers.cpp:240-248` on `42a171ef9`) counted only members
  within `HEAL_CHECK_RANGE` 40 yd, so a far tank under 85% never sent the raid healer off her, and
  the heal walk kept it within 36 yd of her. A bug: the raid healer exists to keep the raid up.

**Fix** (`ValithriaHealers.cpp`, `ValithriaActions.cpp`, `ValithriaTriggers.cpp`): a raid healer
heals her only while no tank anywhere is under 85% (others within 40 yd under 65% as before). With a
tank past 40 yd under 85% and nobody within 40 yd hurt, `GetVdTankToReach` has the heal node walk it
to 25 yd from the lowest such tank (`MoveTo` on the tank); inside 40 yd the generic heal takes over.
Reader `--tanks` (in `SUMMARY`), test added.

**Next window should show:** in `--tanks`, first tank deaths with the raid healer 40+ yd off under
9/11 and its healing on them above 0; first tank death later than 25N 7:31, 25H 4:55; abomination
melee under 144/205. Costs: her 80% mark (25N 25 of 30) and heal-her casts; the raid healer's deaths
before the first tank death (8/5) and its mana.

**Questions for the user:** question 1 (worms ahead of suppressers), in State.

**Shared code:** none touched.

## Round 9 (traces on `6e62e1cd2`)

**Read:** w142 reports `w142-valithria-dreamwalker-25n-job10.md`, `-25h-job11.md` (30 valid pulls
each, all listed). Over the 60 traces: deaths by mechanic per composition and before the first tank
death, `--tanks` per first tank death, `--lives` and `--suppressers` per add kind; each worm kill
against her yards and the adds alive within 50 yd; Gut Spray tank deaths against cleanse casts and
early aura removals (25N).

**Deaths a pull by mechanic:**

- 25N A: Volley 5.8, archmage melee 5.7, worm 5.1, abomination 3.9, Lay Waste 3.4, zombie 2.8; B:
  abomination 6.3, worm 5.9, archmage 3.4, Volley 3.2, zombie 3.0, Lay Waste 2.9; C: archmage 6.5,
  worm 6.3, Volley 6.1, abomination 4.1, zombie 3.3, Lay Waste 2.1. No kill.
- 25H A: worm 8.5, zombie 7.3, abomination 5.6, Volley 2.6, Twisted Nightmares 1.6; B: abomination
  8.3, zombie 7.5, worm 4.3, Twisted Nightmares 2.6, Gut Spray 2.0, Volley 2.0; C: zombie 7.0,
  abomination 6.8, worm 5.5, Volley 3.9, Twisted Nightmares 2.1, Gut Spray 2.0.
- Before the first tank death: 25N A 12.6 (worm 4.2, archmage 2.5, zombie 1.7), B 10.6 (worm 4.6),
  C 9.3 (worm 4.0, zombie 1.8); 25H A 12.4 (worm 5.4, zombie 4.0), B 7.9 (zombie 3.3, worm 1.6), C
  10.0 (zombie 3.5, worm 3.2).

**Previous fix (round 8): failed; abomination melee unchanged in every composition.**

- Abomination melee a pull, `42a171ef9` → `6e62e1cd2`: 25N A 2.6 → 3.9, B 7.4 → 6.3, C 4.4 → 4.1;
  25H A 5.6 → 5.6, B 7.9 → 8.3, C 7.0 → 6.8.
- First tank deaths with the raid healer alive and 40+ yd off it at the death and 5 s before: 25N 9
  of 22 → 8 of 23, 25H 11 of 25 → 8 of 23. Its healing on those tanks in their last 15 s, a median
  0 → 3.1k/1.1k, against 13.0k/12.2k on tanks within reach. It was under 5% mana at 7 and 12 of
  them.
- First tank death median 7:31 → 7:41, 4:55 → 5:12: 25N A 8:22 → 8:05, B 6:49 → 7:01, C 6:44 →
  7:41; 25H A 5:56 → 5:29, B 3:25 → 5:04, C 4:47 → 5:31.
- One build, no regression call: 25N clean kills 2 → 0, Volley 136 → 151, archmage melee 132 → 156;
  25H Twisted Nightmares 43 → 63, worm 158 → 183.

**Picked: worm melee (356), through plan decision 53.**

- Killers never targeted (`--lives`): 149 of 173 (25N), 138 of 183 (25H), median worm life 5.8 s.
  At the kill the worm stood a median 17 yd from her (quartiles 11-22, 1 of 355 past 50 yd), so the
  resolver's 50 yd reach covered it, while a zombie stood within 50 yd at 138/129 kills and a
  suppresser at 129/126.
- Root cause: `TierOf` (`ValithriaTargets.cpp:38-57` on `6e62e1cd2`) ranked worms fourth:
  melee took them only once no skeleton or suppresser stood within 50 yd, ranged once no zombie
  did either. Skeletons stay ahead: one stood within 50 yd at 84/50 of the kills, so the new order
  reaches at most 89/133 of them, the most at 25H.
- No second fix: abomination melee (350) is at its third pick; of the 16 tank deaths to Gut Spray
  at 25N, the blow was the spray's opening 9-13k hit on a tank low from melee, and cleanses already
  remove 581 of 584 sprays on tanks early.

**Fix** (`ValithriaTargets.cpp`): `TierOf` skeleton 0, worm 1, suppresser 2, zombie 3 (ranged
only), abomination 4 (held), archmage 5. Reader `TIERS` follows the order; `--lives` counts each
kind's kills with an add ahead of it in `TIERS` within 50 yd of her (`ahead`).

**Next window should show:** worm melee under 173/183 and its killers never targeted under 149/138
(`--lives`), worm kills with no skeleton near her (kills minus `ahead`) under 89/133; worm deaths
before the first tank death under 25N 4.2/4.6/4.0 and 25H A 5.4 a pull.
Costs: suppressers channelling (a median 1.50/1.39 a minute), suppresser life 17.5/18.7 s, her 80%
mark (25N 26 of 30), 25H zombie melee 7.3/7.5/7.0 a pull and zombie life 18.9/17.0 s.

**Questions for the user:** none; round 8's question 1 is answered by decision 53.

**Shared code:** none touched.

## Round guide (no window; video guide folded in on top of `af3983128`)

**Read:** `_guides/text/valithria-dreamwalker.video.md` with its sheet map
(`img/sheet/valithria-dreamwalker/positions.png`) and the guide review's Valithria section; the boss
doc; the core script for suppressers (passive, channel only standing in her melee reach), zombies
(Acid Burst interruptible, stun immune) and Crusader Aura's flight speed (`Unit::UpdateSpeed`).
Baseline `--guide` on `631_293_…1796728193`, `631_294_…1796728206` (25N) and `631_357_…1796728696`,
`631_358_…1796728699` (25H), all wipes on `6e62e1cd2`.

**Tactics changed:**

- Kill order skeleton 0, suppresser 1, archmage 2, zombie 3, abomination and worm 4 (`TierOf`).
- Halves (`ValithriaSides.cpp`, `vd.side`): bot tanks and damage dealers split by kind, then class,
  kept once set; each add's half is its first-seen y against hers. The resolver ranks (kind, other
  half, distance to her) and keeps the current pick while its kind and half match the best.
- Tank stands at her ±18 yd in y (`icc valithria tank stand`, `vd.stand`): walked to while holding
  the abomination or idle, once 6 yd off, unless dreaming, kiting or in a hazard. Abominations go
  to a free tank of their half first.
- Raid healer: a discipline priest first in the split; stands 5 yd from her toward the entrance
  (`icc valithria raid stand`), its generic reach heal blocked; it no longer walks to far tanks.
- Portal healers take every wave on heroic too (stack cap removed).
- Zombies: a bot hunter Distracting Shots each zombie chasing a non-hunter (`icc valithria distract`,
  `vd.distract`); `GetVdTankTaunt` no longer taunts zombies.
- Snares cover suppressers still walking in, one unit per bot, Avenger's Shield on suppressers only.
- Amplify Magic on her by the lowest-guid able mage (`icc valithria amplify`).
- Crusader Aura for a paladin dreamer (`icc valithria dream aura`), its other auras and the ICC
  resistance-aura raise held while it dreams.

**Answers replaced:** plan decision 53 (kill order), which had replaced 10's suppresser clause, 25,
31 and 37. Decision 10's one raid healer stays, the guide agreeing.

**Dead code removed:** `HurtTankOutOfReach` and `GetVdTankToReach` (round 8's walk) and the heal
action's walk to a tank; `NightmareStacks` and `VD_NIGHTMARE_STACK_CAP`; `GetVdTankTaunt`'s zombie
branch; `GetVdZombieToSnare` became `GetVdSnareTarget` for both kinds. Coverage over the newest
traces showed no dead node.

**Baseline `--guide` on `6e62e1cd2`** (25N 293, 294; 25H 357, 358):

| Line | 25N | 25H | Threshold |
|---|---|---|---|
| kill order | 68%, 70% | 58%, 66% | 75%+ |
| skeleton life | 10.3, 11.5 s | 9.7, 11.0 s | 20 s or less |
| suppressers on her | 1.36, 1.19 | 1.07, 1.05 | 0.5 or less |
| halves, own half, tank stand, abomination half | n/a | n/a | traced from this round |
| raid healer stand | 21.1, 20.0 yd | 24.2, 20.9 yd | 6 yd or less |
| raid healer reach | 91%, 82% | 85%, 97% | 90%+ |
| raid healer disc | pass | pass | Penance caster |
| stacks kept | 1, 1 lapse (peaks 48, 49) | 0, 1 (peaks 25, 20) | 0 lapses |
| hunters on zombies | 9%, 10%; 8, 5 taunts | 12%, 5%; 4, 5 taunts | 50%+, 0 taunts |
| amplify magic | never | never | by 1:00 |
| dream aura | n/a, 0 of 9 | n/a, 0 of 4 | 80%+ |
| suppressers slowed | 4%, 7% | 5%, 7% | 50%+ |

**Next window's `--guide` should show:** every line at its threshold. Most telling: `halves` PASS
with `own half` 80%+, `tank stand` 8 yd or less, `raid healer stand` 6 yd or less with reach 90%+,
`hunters on zombies` 50%+ with 0 taunts, `amplify magic` PASS, `dream aura` 80%+, `suppressers
slowed` 50%+ and `suppressers on her` down from 1.05-1.36. Deaths to watch against `6e62e1cd2`:
worm melee (173/183), Volley and archmage melee (151+156 / 85+45), zombie melee (91/218), Twisted
Nightmares (63).

**Navprobe before the merge:** west tank stand (4203.65, 2501.89, 364.87), east tank stand (4203.65,
2465.89, 364.87), raid healer stand (4208.65, 2483.89, 364.87).

**Questions for the user:** the hunter pet Beacon trick, in State.

**Shared code:** none in `src`; `docs/raids/icecrown-citadel/README.md` lists the new nodes, `vd.side`
and the hunters' zombie job.

## Round 10 (traces on `f1cd37a61`)

**Read:** window reports `w144-valithria-dreamwalker-25n-job15.md` and `-25h-job16.md`; 25N kill
`631_355_…1796831771` (iccn11 B) and 25H wipe `631_418_…1796832187` (icch2 B) through `--summary`,
`--guide`, `--dream`, `--vigor` and `--nitro`; all 60 traces through scripts on the reader's
functions (`dream_gains`, `clouds_per_dream`, `vigor`, `zombie_takers`, `suppressers`,
`nitro_uses`, `zombie_kill_boots`, the Aura Mastery and Frost Nova casts, `guide_lines`).

**Deaths by mechanic** (25N/25H): zombie melee 70/356, abomination melee 78/272, worm melee 92/141,
Gut Spray 17/65, Twisted Nightmares 0/56, Lay Waste 18/7, Volley 14/10, Flesh Rot 12/13, Acid Burst
8/6, archmage melee 8/6. 25N A 6/8/10, B 6/7/10, C 6/7/10 (clean/kills/pulls); 25H 0/0/10 each.

**Verdict on the guide round, per composition:** worked at 25N in A, B and C alike (0 → 6 clean);
failed at 25H in all three (no kill, 31-33 deaths in A, 30-32 B, 31-32 C). Its tactics' scores are
under State.

**Pick:** the user's set, decisions 82, 115, 116 and 114, the stacks first.

**Root cause, stacks** (`ValithriaDream.cpp` at `aa92b4a82`): a full bot dream collected a median 5
clouds at 25N (A 5.5, B 5, C 5) and 4 at 25H, paladins 6/5, the rest 5/4 (`dream_gains`, 911/625
full dreams). Three causes:

1. Each burst waited out a fixed 1.3 s at the cloud (`CLOUD_POP_MS`, :31, :85) before the group
   moved on: the shared cloud switched a median 0.93 s after the Vigor gain (p25 0.61, p75 1.09;
   883 gains over ten 25H pulls), about 4 s of a 16 s flight.
2. A dreamer flew alone to its nearest cloud until its Vigor outlasted the dream by 19 s
   (`Refreshed`, :45-49, :153), so each dreamer's first burst was its own, and heroic's 9 clouds,
   back only after 25 s, went to those solo pops.
3. Refreshed dreamers then gathered on the moving leader (`GATHER_RANGE` 6, :170-175): non-paladins
   gathered a mean 3.0-3.1 s a dream, paladins 1.1-1.2 s, since Crusader Aura's +20% reaches only
   the paladin's party (2.4 times against 2).

**Root cause, Nitro:** the kite used Nitro Boosts on every leg (`ValithriaActions.cpp:128` at
`aa92b4a82`): 20-23 a pull per design, 11-22% with the zombie within 13 yd; zombie kills found the
victim's boots spent in the 3 min before 53 of 78 times at 25N and 251 of 361 at 25H (25H kills by
class: shaman 90, hunter 68, warlock 42).

**Other evidence:** the generic node cast Aura Mastery 25N 11/8/6 times per design over 10 pulls,
4/3/0 in Dream State, 25H 13/15/15, 7/9/12 inside. Suppressers slowed 19-33% per design, never
novaed. `vd.side` and `vd.healer` were set before the trace opened and never restated, so halves
and stands read n/a in all 60 pulls and the raid healer checks in 17 of 30 at 25N.

**Fix:**

- Dream (82): every bot dreamer but one under 6 s of Vigor flies straight to the cloud nearest the
  group's lowest guid; a cloud counts as burst once a dreamer's Vigor duration rises with it nearest
  within 15 yd (`NoteBursts`), the 1.3 s wait only a fallback; no gather (`UpdateDream`,
  `GetVdFlight`).
- Aura Mastery (115): a paladin bot dreamer with its own Crusader Aura and over 5.5 s of Dream
  State casts it (`icc valithria dream mastery`); the generic one is held for paladin bot healers.
- Frost Nova (116): per half, its lowest-guid free bot mage walks to 28 yd from her on the lead
  suppresser's bearing and novas once the walking ones within 20 yd are inside 9 yd or one inside 9
  is nearer her (`AssignNovas`, `GetVdNova`, `icc valithria nova`, other movement held).
- Nitro (114): only with the chasing zombie within the kiter's running reach plus 5.5 yd and at
  90%+ of its speed (`IsVdNitroDue`).
- Pet (82): while a holy paladin, bot or player, lives, the lowest-guid bot hunter's pet, Tenacity
  first, parks passive on stay 2 yd from her; paladins Holy Light it while their beacon sits on her,
  kept there while a pet hunter is named; the fight's end returns parked pets to follow.
- Review: a mage holds its post until Frost Nova's own cooldown runs (`NovaReady` read the global
  cooldown, so each cast dropped the post and two mages on a half traded it).
- Traces: `vd.side` and `vd.healer` restated per trace generation.
- Reader: `--vigor`, `--nitro`; `--guide` lines stacks per dream (6+), dream mastery, suppressers
  novaed (50%+, counted as slowed), nitro close (75%+), pet beacon (75%+); tests.
- Decision 30: everything runs at every size and difficulty; at 10 no design has a hunter (no
  pet), only A a mage (one post), C no paladin healer (no dream aura or Aura Mastery); the boss doc
  said every design had a hunter at 10, corrected.

**Next window should show:** clouds a full bot dream above 5/4 (`--guide` stacks per dream, 6+),
peak stacks above 44.5/24 and her 25H peak above 65-67.5%; dream mastery passing wherever a paladin
dreams; suppressers novaed 50%+ and channelling under 0.73/0.96 mean; nitro close 75%+ on far fewer
uses, under 70% of zombie kills on spent boots; pet beacon 75%+ (A and C park a Tenacity worm, B a
wolf); halves and stands traced; 25N still 6+ clean per design.

**Navprobe** (none run here; z is her floor): the parked pet at (4205.65, 2483.89, 364.87), 2 yd
from her toward the entrance. Frost Nova posts, 28 yd from her on the door bearings (the post
follows the lead suppresser, so these are the door-line points), a mage on each: NE (4216.58,
2459.06, 364.87), NW (4216.37, 2508.83, 364.87), and at 25 SE (4190.77, 2459.03, 364.87), SW
(4190.90, 2508.82, 364.87). The walk refuses a spot in a column, burst or void, not one off the
floor.

**Shared code:** none.

## Round 11 (traces on `f094c7a60`)

**Read:** window reports `w145-valithria-dreamwalker-25n-job7.md` and `-25h-job8.md`; all 60 traces
through `guide_lines` and scripts on the reader's functions (`zombie_takers`, `chased_by`, `vigor`,
`tank_stands`, `suppressers_novaed`, `nitro_uses`), Distracting Shot casts against taunt windows,
hunters' mana, aspects and `icc.aura` notes.

**Deaths by mechanic** (25N/25H): zombie melee 43/351, abomination melee 24/263, worm melee 78/105,
Twisted Nightmares 0/86, Gut Spray 11/55, Flesh Rot 11/28, Lay Waste 8/16, Acid Burst 6/11.

**Verdict on round 10, per composition:** worked at 25N in A, B and C (clean 6/6/6 → 7/7/9, kills
8/7/7 → 10/8/9); at 25H no kill in any (peak medians 65/60/65% against 65-67.5%), though stacks per
dream (29/30), Aura Mastery, pet beacon and Frost Nova all ran there.

**Picks:** every mechanic missed with a root cause (decision 131): hunters on zombies, stacks kept;
the reader's rules where a pass was out of the bots' hands; suppressers on her as a question.

**Root cause, hunters on zombies** (`ValithriaControl.cpp` `AssignDistracts` at `f094c7a60`): inside
a taunt window the zombie sat on the hunter 97%/92% of samples, outside it 13% at 25N.

1. No chain: taunted zombies were never loose, so nobody recast before the taunt faded.
2. Double casts: 137 of 920 (25N) and 75 of 658 (25H) shots came within 1.5 s of the other
   hunter's on the same zombie (iccn7 0:21.557 and 0:21.896), a cooldown wasted on a shot in flight.
3. Dry hunters: in the four worst pulls (icch2, icch22, icch28, iccn28) most misses with a ready,
   free hunter within 35 yd had it at 0% mana. icch2 Ichcau
   ran dry from 2:14 to the wipe, `icc.aura` nature, never on Viper, its partner dead at 0:30: the
   shared nature pick pins the last eligible hunter in Aspect of the Wild, whose hold blocks Viper.
   25H hunters sat under 5% mana in 7.6% of their samples, 25N 0.6%.

**Root cause, stacks kept:** 44 of 46 lapses were portal healers a zombie chased as their portal
opened: the kite hold outranks the portal walk and `AssignPortals` skipped kiters, so they entered
5-9 s late or missed the wave. iccn11 Icnlaf: open 3:19.775, ring kite 3:20.2-3:23.9, in 3:26.930,
lapse 3:30.409. The other 2 (icch24, icch27) were paladins' Divine Shield in a dream at 13 Twisted
Nightmares stacks, which removes Dream State: a life saved, left alone.

**Reader rules settled:** hunters on zombies 0/60 under ">= 50% of all chase samples", since most
samples had no hunter able to act: now scored on samples on a hunter or with a ready, unchased,
living bot hunter within 35 yd for 1 s, 85%+. Abomination half: 55 of 56 mismatches had their half's
tank holding another, 1 dead: now scored only where that tank was free (60/60). Suppressers novaed:
25H misses were mostly dead mages: now scored on suppressers first seen while their half's bot mage
lived (fails icch11 38%, icch12 17%, icch24 33%, icch2 43%, iccn26 43%).

**Suppressers on her:** damage dealers reach them at 50 yd (`ValithriaTargets.cpp:31`), 4.5 s
after spawn, a half kills them one at a time, most channel with 70-95% health; before the first
tank death still a mean 0.34-0.75 (25N) and 0.25-0.93 (25H) channelling. A plan change: the open
question.

**Fix:**

- Chain: a taunted zombie is loose once its taunt has 1.5 s left (`TauntLeft`), any victim, so the
  free hunter recasts before it fades; a cast stamps the zombie and holds its next election 1.5 s
  (`MarkVdDistractCast`, `distractedMs`).
- Portals: kiting healers claim too (`AssignPortals`); `Kiting` ends once the claimed portal stands
  open within 5 yd, or the straight walk to it stays outside the zombie's running reach with its
  speed edge counted (`EscapesToPortal`, `ClaimedOpenPortal`). Review: the walk to an open portal
  clears the forced hold of the kite leg still in flight (`IccValithriaPortalAction`); on
  `f094c7a60` 100 such walks waited a mean 2.2 s behind one.
- Nature: `IccValithriaResistSchools` wants nature only while a living hunter is off Viper at 30%+.
- Reader and tests: the three rules above.

**Next window should show:** hunters on zombies 85%+ in most pulls at both sizes, 25H hunters dry
well under 7.6%, no second shot within 1.5 s on one zombie; stacks kept with 0 lapses in most pulls
and no `vd.kite` past a reachable open claimed portal, no open-portal walk `wait` behind a kite
leg; 25N clean 7/7/9 or better.

**Shared code:** none.

## Round 12 (traces on `f6aff54e5`)

**Read:** window reports `w147-valithria-dreamwalker-25n-job9.md` and `-25h-job10.md`; all 60 traces
through `guide_lines`, `--vigor`, `--suppressers`, `--nitro` and scripts on the reader's functions
(`zombie_takers`, `chased_by`, `vigor`, `suppressers_snared`, `suppressers_novaed`, `nitro_uses`),
the snapshot casting column of hunters during misses, `vd.kite`, `vd.void` and `vd.portalclaim`
notes around each wave; round 11's traces on `f094c7a60` for the trend.

**Deaths by mechanic** (25N/25H): zombie melee 33/335, abomination melee 13/217, worm melee 59/164,
Twisted Nightmares 0/90, Gut Spray 5/55, Flesh Rot 5/26, Lay Waste 8/10, Acid Burst 1/13,
Frostbolt Volley 0/13, archmage melee 5/8, skeleton melee 0/11.

**Verdict on round 11, per composition:** hunters worked in A, B and C at both sizes: shots within
1.5 s of the other hunter's on one zombie 137/75 → 0/0, 25H hunters under 5% mana 7.6% → 0.06%,
fails 4/5/2 → 1/0/3 (25N) and 8/7/6 → 2/3/3 (25H), the rest the Volley channels below. Stacks kept
worked at 25N (fails 5/7/5 → 0/1/1), partly at 25H (4/6/8 → 5/2/5): chased healers still flap.
Nature resist: no dry hunter left. 25N clean 7/7/9 → 9/8/8.

**Picks:** every mechanic missed with a root cause: suppressers on her (decision 144), stacks kept,
hunters on zombies; the reader's nitro and pet beacon rules, where a fail was the reader's.

**Root cause, stacks kept:** of 17 lapses, 8 fell outside a dream (chased healers missing the wave;
icch1 Ichbab's previous dream cut by Divine Shield) and 8 inside one, 2-3 s after an entry 4.8-7.1
s after the open (icch9 Ichjae +6.8 s). At 25H 28 healer-waves were chased, 9 missed, 5 of them
flapping. icch10 Ichkad 4:58-5:02: `vd.kite` none/ring cw and `vd.void` step toggling every ~130
ms, its walk passing 9.9-10.4 yd from a snared zombie against a reach of about 10.16 (2.5 yd pad,
`ValithriaKite.cpp:59`, `EscapesToPortal` at `:61`), 3 yd/s net progress; the kite carried it 26 yd
from its claim (4189.3, 2459.2) by the close at 5:05.958.

**Root cause, hunters on zombies:** in the 12 failing pulls, samples missed with a ready hunter
within 35 yd had it channelling Volley 534, Auto Shot 506, Steady Shot 166, idle 142.
`ReadyDistract` (`ValithriaControl.cpp:205`) asked `CanCastSpell` (`:215`), which refuses during a
channel (`PlayerbotAI.cpp:3534`) and, through `CheckCast` (`:3620`), on the global cooldown, so the
200 ms election skipped the hunter. iccn21 1:37-1:44: both hunters channelled Volley while a zombie
chased Icnvav 8 s.

**Root cause, suppressers on her:** melee met their half's suppressers a median 13.1 s (25N) and
13.8 s (25H) after first sight, 22 yd from her: the resolver's 50 yd (`ValithriaTargets.cpp:31`,
`:109`) only reaches them on their last stretch, and melee often sit on the far half's abomination
or walk out of a spray dodge (iccn1 Icnbah 2:15.3, 44 yd out). Met before channelling: 348 of 1006
(25N), 280 of 851 (25H).

**Not fixed:** suppressers slowed and novaed (6 of 60): snares go to zombies first by design, and
comps without a prot paladin (icch8 B) carry no Avenger's Shield; re-judged after decision 144.
Stacks per dream (4 at 25H): pull medians unchanged from `f094c7a60` under one reader, first
clouds up to 7.5 s in (icch19), not root-caused.

**Fix:**

- Targets: a melee damage dealer's own-half suppressers count within 80 yd of her (`ResolveTarget`).
- Distract: `ReadyDistract` checks cooldown, cost, control, range and sight itself; the election
  prefers a hunter off the global cooldown; the action waits out the global cooldown and drops a
  channel before casting (`IsVdDistractOnGcd`).
- Portals: `UpdateKites` records the escaping healers (`VdState::escaping`), whose escape test uses
  half the pad (1.25 yd); `AssignPortals` moves a chased claimant whose open portal fails it to the
  nearest unclaimed open portal that passes (`ReachesPortal`).
- Reader: `--suppressers` meets line and `suppresser_meets`; `picks` counts a melee bot's own-half
  suppressers within 80 yd; nitro close at 14 yd, since the kite fires at about 13.2 and 24 of 218
  25H uses sat at 13-14 in the nearest snapshot (4 fails at 13); pet beacon counts Holy Lights only
  while the parked pet lives, since a dead hunter writes no note to end its span. Tests for each.

**Next window should show:** suppressers on her 0.5 or less in most 25N pulls and lower at 25H,
melee meeting them well before 13 s and beyond 22 yd, most met before channelling; hunters on
zombies 85%+ in all pulls, no miss with a hunter channelling Volley in reach; stacks kept with 0
lapses in most 25H pulls, no `vd.kite` flapping beside an open claimed portal, chased entry well
under 3.0 s; 25N clean 8+ in each design.

**Shared code:** none.

## Round 13 (traces on `f12edcb70`)

**Read:** window reports `w148-valithria-dreamwalker-25n-job9.md` and `-25h-job10.md`; all 60 traces
through `guide_lines`, `--suppressers`, `--vigor`, and scripts on the reader's functions
(`suppresser_meets`, `suppressers_novaed`, `holder_spans`, `dream_gains`) over `vd.nova`,
`vd.target`, `vd.healer`, `move` waits, `cast` rows and the snapshot casting column; round 12's
traces on `f6aff54e5` for the trend.

**Deaths by mechanic** (25N/25H): zombie melee 35/287, abomination melee 28/245, worm melee 54/186,
Twisted Nightmares 0/91, Gut Spray 7/53, Flesh Rot 3/16, Acid Burst 0/15, Lay Waste 0/12, skeleton
melee 0/11, Frostbolt Volley 0/11, archmage melee 6/7, Column of Frost 0/4, Mana Void 2/0.

**Verdict on round 12, per composition:** targets worked in A, B and C: melee first target a
half-wave 0.3-0.4 s after first sight, 78 yd out; suppresser kills 25N 12.5/14.9/16.8 →
11.2/13.7/15.5 s, 25H 12.7/15.9/18.0 → 11.5/14.6/16.9 s; channelling mean 25N 0.53 → 0.41 (A 0.39,
B 0.45, C 0.40), 25H 0.95 → 0.87 (A 0.88, B 0.82, C 0.87), to the first tank death 0.70 → 0.56.
While their suppressers channel, a half's melee spend 65-70% on them, 12-15% on skeletons (kill
order), 7-9% retargeting: throughput, not targeting. Hunters worked in all three at both sizes
(fails 1/0/3 and 2/3/3 → 0). Stacks kept worked at 25N (0/1/1 → 0) and at 25H (5/2/5 → 0/2/3).

**Picks:** suppressers novaed and on her, through the Frost Nova misses; the reader's suppressers on
her and stacks kept scopes.

**Root cause, Frost Nova:** novaed suppressers channel later (25H median 10.0 s against 9.2) and
shorter (4.2 s against 6.0). Of 232 heroic half-waves with a living mage 171 were reached (25N 247
of 272). Misses (25H): the mage still walking at +7 s 20, Frost Nova spent by the class rotation
19 (`GenericMageStrategy.cpp:150`, "enemy is close", fired with `vd.nova none` 42/46 times, mostly
on worms: icch14 both mages at 65.3 s, the wave at 70 s), mage dead 10. Walks broke on an
abomination's spray cone covering the 28 yd spot (17 gaps, median 3.7 s, then `none` let Flamestrike
casts in), and a lower-priority move gated the walk (`move` wait 1.4 per missed wave against 0.5
per reached): icch14 Ichoah 4:04 walked 40 yd past her through a cone. The floor on the door
bearings is sampled at 24-44 yd (z 364.6-364.9) by suppressers walking in, so posts out to 40 yd
stand on it.

**Review correction:** `--novas` on the 30 heroic traces gives 61 misses: spent before 23, late 22,
mage died 12, missed 2, never posted 2. The `late` walks are mostly not gated by a lower-priority
move: of 82 refused nova walk moves in late or missed waves, 70 waited on the mage's own forced
`icc valithria dodge`, 2 on a kite, 10 on a combat move. In 20 of the 24 late or missed waves the
mage was dodging spray: the straight walk to a clear post crosses the cone, the dodge steps back
out, and the loop runs until the wave passes (icch12 Ichmah 3:09-3:17, seven spray dodges,
each nova walk refused about 330 ms on the dodge). The ring search and the combat-move clear leave
that loop. In the `missed` example 54648 is a triggered proc (`tr` 1), not a global cooldown:
Evocation (relevance 90 against the nova's 66.3) took the due tick at 4:11.828, the nova cut its
channel at 4:11.991 and failed on Evocation's global cooldown; the review holds Evocation while the
nova is due.

**Root cause, reader:** past the first tank death the adds cascade and every suppresser channels
(25H 0.87 whole pull against 0.56 before); a raid-duty healer's lapse (icch23 Ichyaf, raid healer
from 3:49.99) is no portal miss.

**Not fixed:** stacks kept's Divine Shields (icch26 Icicac 2:45.2, icch15 Ichpba: a life-saving
bubble against a cut dream); expiry after thin dreams (icch30 Icigad, icch9 Ichjae); a chased late
entry (icch15 Ichpad +2.1 s). Stacks per dream: trailing dreamers (mean gap over 6 yd) collect a
median 4-5 clouds against 7 (68 of 516 dreams), a lead not yet root-caused.

**Fix:**

- Post: `NovaSpot` steps out from 28 to 40 yd in 3 yd steps past hazards, preferring a spot it
  stands on; `vd.nova blocked` when none is clear.
- Walk: clears a stale move of combat priority or lower and interrupts the cast.
- Cast: holds the tick while only the global cooldown blocks Frost Nova (`IsVdNovaOnGcd`); review:
  `icc valithria nova evocation hold` keeps Evocation off the due tick (`IsVdNovaDue`).
- `icc valithria frost nova hold` blocks the class `frost nova` for bot mages while she is live.
- Reader: `--novas` per half-wave with its miss reason; suppressers on her averaged to the first
  tank death; a Vigor lapse counts only on portal duty or with no split noted. Tests for each.

**Next window should show:** `--novas` misses `spent before` near zero, `late` lower only by its
combat-move and covered-spot cases (the spray-cone walk loop stays), 25H half-waves reached over
171 of 232, `missed` with Evocation gone; suppressers novaed
passing in most 25H pulls; suppressers on her lower at 25H; bot mage deaths to worms no higher
than 4/20; 25N clean 8+ in each design.

**Shared code:** none.

## Round 14 (traces on `5d8570dba`)

**Read:** window reports `w149-valithria-dreamwalker-25n-job9.md` and `-25h-job10.md`; all 60 traces
through `guide_lines` and `--novas`; the 30 heroic traces by scripts over each Twisted Nightmares
death (`dmg`, `act` and `cast` rows, snapshots, `vd.healer`, Dream State spans): its stacks, in or
out of the dream, and its last 10 s of damage, healing by source and acts.

**Deaths by mechanic** (25N/25H): zombie melee 9/279, abomination melee 4/266, worm melee 43/167,
Twisted Nightmares 0/101, Gut Spray 2/56, Frostbolt Volley 0/20, archmage melee 0/14, Flesh Rot
5/13, Acid Burst 2/13, skeleton melee 0/11, Lay Waste 0/5, Column of Frost 1/2.

**Verdict on round 13, per composition:** Frost Nova worked: 25H suppressers novaed A 10, B 10, C 8
of 10 (21 → 28 of 30), half-waves reached 171/232 → 222/255; misses `spent before` 23 → 0, `late`
22 → 19 (the spray-cone loop, left alone), mage died 12 → 9, missed 2 → 3, never posted 2 → 1,
blocked 1. 25N 30 of 30, 271 of 284 half-waves reached. Suppressers on her 25N 25 → 26 (A 9, B 8,
C 9), 25H 8 → 12 (A 2, B 5, C 5): still failing. Bot mage deaths to worms 4/20 → 0/14. 25N clean
8/8/10 → 10/9/10.

**Pick:** Twisted Nightmares deaths, under plan decision 157. Not suppressers on her: picked rounds
12 and 13, Q1 still open.

**Root cause:** 97 of the 101 heroic Twisted Nightmares deaths were portal healers, at a median 25
stacks; a portal healer died first in 28 of 30 pulls, the first a median 3:19 into the pull against
the first tank's 5:23. In their last 10 s they took 48.75k from it against 24.4k healing (self 51%,
other portal healers 31%, raid healer 16%).

- In the dream (62 deaths, a median 6.8 s after entry): `icc valithria dream` (ACTION_RAID + 9,
  `ValithriaDefinition.cpp`) outranks `icc valithria heal` (+3) and every generic heal, and its
  flight returns true each tick while flying (`ValithriaActions.cpp`, `FlyTo`), so no heal below it
  runs while a bot flies; the flight is these deaths' top act in their last 10 s (145). icch23
  Ichyac, 32 stacks: healthy at 4:09 after a 41k Holy Shock, then only flight acts until it died at
  the dream's end, 4:21.9.
- Outside (35 deaths, a median 7.9 s after leaving): the heal-her gate yields only to someone under
  40% (`ValithriaHealers.cpp`, `HurtInReach`), while 25 stacks take 5k a second. Other portal
  healers cast on her 146 times against 14 on the dying one, the raid healer 43 of 245. icch16
  Ichqab, a portal paladin at 41% under 25 stacks, healed the pet and her.

**Fix:**

- `GetVdHealTarget` returns a low dreamer before her: anyone in Dream State or back from it this
  pull (a human portal taker too), on portal duty or carrying Twisted Nightmares, under 50% or under
  4 s of its DoT, within 40 yd and in sight, not already under another member's heal. Portal
  healers always; the raid healer while the dreamer left Dream State within 10 s, else once the
  raid holds. Probe `vd.lowheal`.
- `icc valithria dream heal` (ACTION_RAID + 9.2) above the flight: in Dream State a bot healer casts
  instants while flying, stops the flight for a cast ending before the descent (off the global
  cooldown, at most once per 2 s), and holds the flight while its heal casts.
- Per-class dreamer heal lists (`CastHeals`), heals over time renewed with 2 s left.
- Reader: `--nightmares`, in `--summary`; guide `dreamers alive` (no bot Twisted Nightmares death
  before the first tank death, `n/a` with none carried). Tests for both.

**Next window should show:** dreamers alive passing in more than 3 of 30 25H pulls; Twisted
Nightmares deaths well under 101, in-dream ones under 62; `vd.lowheal dream` notes in heroic dreams
with a low dreamer; the first portal healer death later than 3:19; her 25H peak no lower than
70/65/65%; 25N clean 8+ in each design.

**Shared code:** none.

## Round 15 (traces on `852104884`)

**Read:** window reports `w150-valithria-dreamwalker-25n-job9.md` and `-25h-job10.md`; all 60 traces
through `--guide`, `--nightmares`, `--suppressers` and `--novas`; the 30 heroic traces by scripts
over each stack lapse (Vigor `aura` stacks, Dream State windows, `vd.lowheal` spans,
`dream_gains`), each portal-healer death (last hit, duty, `vd.kite`), exit-to-entry gaps and first
clouds, in-dream heal casts and healing by spell, health over each descent, and the last seconds of
the out-of-dream Twisted Nightmares deaths (snapshots, `heal`, `cast`).

**Deaths by mechanic** (25N/25H): zombie melee 31/351, abomination melee 47/270, worm melee 49/151,
Gut Spray 17/63, Flesh Rot 5/20, Lay Waste 5/20, Twisted Nightmares 0/20, Frostbolt Volley 4/16,
archmage melee 4/11, skeleton melee 1/9, Fireball 2/5, Acid Burst 3/4. 25N wiped in iccn5, iccn8
(B), iccn24, iccn30 (C) at 85-95%: cascades after a tank death; the early portal-healer deaths
there were worms.

**Verdict on round 14, per composition:** dreamer heals worked on deaths: dreamers alive 25H A 7, B
7, C 8 of 10 (3 of 30 on `5d8570dba`); Twisted Nightmares deaths 101 → 20 (A 8, B 6, C 6), in the
dream 62 → 3; the first portal-healer death 3:19 → 4:08; 25H peak 70/65/65 → 75/70/70%. It
regressed the stacks in all three: stacks kept passing 27 → 7 of 30 (A 1, B 3, C 3), 53 lapses;
stacks per dream 30 → 15 (A 3, B 8, C 4). 25N clean 10/9/10 → 10/8/8, its wipes not the dream heal
(flight-stopping heal time p90 0 s at 25N).

**Picks:** stacks kept and per dream (24 and 15 pulls); suppressers on her (25 pulls), under plan
decision 158; dreamers alive (8 pulls), through the descent.

**Root cause, stacks:** of 53 heroic lapses, 40 fell in Dream State (a median 2.2 s after entry,
at most 9.4) and 13 outside; 43 followed a dream whose last cloud came under 13 s in, 41 a dream
with 5 s or more of `vd.lowheal` `dream` or `hold`. `IccValithriaDreamHealAction` stopped the
flight for a low dreamer from a dream's first second, and from about 30 stacks every dreamer reads
low, so a healer gathered 1-3 clouds and healed: icch2 Ichcba's dream at 4:54.3 got its one cloud
at 3.3 s then 14.1 s of heals, and its 34 stacks lapsed at 5:37.6, two seconds before the next
portal opened; Ichcae entered at 4:54.2 with 7 s of Vigor, healed 12.2 s, got its first cloud 16.1 s
in and lapsed at 5:01.4. Vigor (40 s) carries to the next dream's first cloud only from a cloud
13 s or more into a dream: 33 s past the dream's end (gap p90 28.1 + first cloud 5). Casts gave 14%
of in-dream effective healing; Rejuvenation 16%, Wild Growth 13%, Renew 12%, Riptide 10%.

**Root cause, suppressers on her:** melee alone met them a median 12-13 s after first sample, 22 yd
from her, and 38-45 of 42-48 channelled a pull, at 77-88% health (icch2 40 of 42 at 88%). Mean
channelling to the first tank death 0.50-0.81 in the 20 failing 25H pulls. Decision 158's trigger
holds.

**Root cause, descent:** `GetVdDreamHeal` returned none in the last 3.5 s, so a dreamer without a
heal over time landed untended: icch27 Icidba (paladin, 31 stacks) Holy Lighted itself to 100% at
5:11.5, lost about 24% a second through the descent to 29% at 5:15.2, cast Hand of Freedom and
died at 5:16.3; icch9 Ichjba fell 74% → 21% in it, re-beaconed her at 6:04.1 and died at 6:05.7.
The median descent loss is 0 (HoTs), 2 of 192 heroic dreams at 25-34 stacks left under 30%.

**Not fixed:** paladin dreamers back at low health re-beacon her first (Ichdba, Icigba, Ichjba):
the beacon node (ACTION_RAID + 10) outranks the dreamer heal (+3), but her beacon transfers that
paladin's dreamer heals; a watch item. Portal healers to zombie melee (29 before the first tank
death, mostly kiting): heroic zombie speed, no guide check failing. Frost Nova `late` 21 of 289
heroic half-waves.

**Fix:**

- `GetVdDreamHeal`: `fly` (instants only, flight kept) until the healer's Vigor outlasts Dream State
  by 33 s (`VigorCarries`, `VIGOR_CARRY_MS`), then `dream` as before, `hold` only once carrying; in
  the last 3.5 s `descent`: instants until the landing point, then any heal ending before Dream
  State does (review: 199 of 772 heroic descents on `852104884` began standing still at a median
  23 yd up, where a cast would hold the bot aloft past Dream State into a fall).
- `ResolveTarget`: own-half suppressers within 80 yd for every damage dealer (decision 158).
- Reader: `--lapses`; `--suppressers` meets and `picks` count ranged; `vd.lowheal` `fly` and
  `descent` documented. Tests for each.

**Next window should show:** 25H stacks kept 0 lapses in most pulls, few `--lapses` rows with a last
cloud under 13 s; stacks per dream 6 in most 25H pulls; `vd.lowheal fly` early in heroic dreams,
`dream` after a late cloud, `descent` in the last 3.5 s; dreamers alive at least 22 of 30 and
Twisted Nightmares deaths near 20; suppressers on her passing in most 25H pulls, met by ranged 50-80
yd out and sooner than 12-13 s; no rise in ranged deaths away from her; 25N clean 8+ in each design.

**Shared code:** none.

## Round 16 (traces on `347e9b710`)

**Read:** window reports `w151-valithria-dreamwalker-25n-job9.md` and `-25h-job10.md`; all 60 traces
through `--guide`; the 30 heroic traces through `--nightmares`, `--lapses` and `--suppressers`, and
by scripts against the 30 heroic traces on `852104884`: portal-healer time, Twisted Nightmares
damage, healing and deaths by stack band in and out of the dream (now `--stacks`), each Twisted
Nightmares death's last 5 s and 10 s (damage by source, `vd.kite`, `vd.lowheal`, casts, other
healers' picks; now its `--nightmares` cause), portal-healer deaths before the first tank death,
and ranged targets, positions and `move` rows over three suppresser half-waves of icch25
(`631_255`).

**Deaths by mechanic** (25N/25H): zombie melee 16/350, abomination melee 5/274, worm melee 21/142,
Gut Spray 2/41, Twisted Nightmares 0/38, Frostbolt Volley 0/22, Flesh Rot 3/16, archmage melee
0/15, Lay Waste 0/14, Acid Burst 1/8, skeleton melee 0/6, Column of Frost 0/3. 25N killed all 30
(iccn2 B the one unclean, 6 deaths); 25H wiped all 30 at 29-33 deaths.

**Stop rules:** not polished. `suppressers on her` was picked in rounds 12, 13 and 15 and still
fails 25H 14, 25N 4: **stuck**, so no strategy change (question 1). The reader gains the two views
below, which judge question 2 and the drafted fixes.

**Verdict on round 15, per composition** (25H passes of 10, `852104884` → `347e9b710`):

- Carry gate: stacks kept A 1 → 8, B 3 → 7, C 3 → 7; stacks per dream A 3 → 10, B 8 → 8, C 4 → 8.
  Of the 10 lapses left, 8 fell 0.4-8.5 s into the next dream, 6 of them after a last cloud 13 s or
  more in (the next first cloud late), 2 after one at 10.8 and 11.6 s; 2 fell outside it.
- Ranged on suppressers: on her A 4 → 3, B 1 → 6, C 5 → 7 (25N A 9 → 8, B 9 → 9, C 7 → 9). Ranged
  target their half's suppressers from first sight 78-85 yd out but stand 20-35 yd from her, and
  their `reach spell` walks move them under 1 yd (icch25 1:10-1:14), so they hit them only about
  45 yd out: channelled 86% → 88%, at 83% → 79% health; first meet about 11.5 s on both.
- Dreamers alive A 7 → 5, B 7 → 6, C 8 → 7; Twisted Nightmares deaths 20 → 38 (A 12, B 15, C 11),
  before the first tank death 10 → 18. Not the instant-heal flight: per stack band, in-dream healing
  kept pace with the DoT as before (30-39 stacks 0.98 of its damage on both builds, 40+ 0.90 →
  0.92). The kept stacks are the cause: portal-duty seconds at 30+ stacks 3,585 → 7,366 over the 30
  pulls, at 40+ 63 → 1,912; deaths at 30+ 11 → 29, at a median 36.5 stacks (about 30).
- Descent: deaths within 5 s of leaving the dream 4 → 7, at a median 42 stacks.
- 25N clean 10/8/8 → 10/9/10 (decision 30 holds).

**Twisted Nightmares, not picked** (stuck). By `--nightmares` cause, `852104884` → `347e9b710`: hit
(other damage 40%+ of the last 5 s, mostly worms and zombies) 7 → 8, dream 3 → 8, exit 4 → 7, kite
1 → 8, out 5 → 7. Per 1000 portal-duty seconds outside the dream: 0.2 under 20 stacks, 1.5 at 20-29,
3.8 at 30-39, 8.6 at 40+; inside 0, 0, 0.9, 5.8.

- In the dream and at the exit: in 14 of the 15 the dying bot's own `vd.lowheal` sat on `fly` or
  `descent` (instants only) for 2-10 s of its last 10 s, at a median 43 stacks (8.7k a second at
  40+). `GetVdDreamHeal` (`ValithriaHealers.cpp:471-478`) gives `Fly` to any low dreamer until the
  healer's Vigor carries, however close to death it is. icch7 Ichhab, 48 stacks, died 12.9 s in
  after 10 s of `fly` picks, 63.9k from other portal healers against 101.3k.
- Kiting: `GetVdHealTarget` (`ValithriaHealers.cpp:441-445`) returns none while the bot kites, so a
  kiting portal healer heals nobody, itself included: icch4 Ichead, 51 stacks, kited its last 10 s
  and died to 61k of it in 5 s.
- From 30 stacks, outside the dream, the low-dreamer line (50% or 4 s of the DoT) holds every portal
  healer: 72-82% of their time on `vd.lowheal out`, 14% of their casts on her at 30-39, 4% at 40+.
  Weighted by Vigor's healing at each band's midpoint, their casts on her peak at 20-29 stacks and
  fall about 55% at 30-39 and over 80% at 40+.

**Drafted, not built** (for the waiver):

- `GetVdDreamHeal`: a low dreamer under 2 s of its DoT or 25% health takes `Heal` (a cast that stops
  the flight) even before the healer's Vigor carries: a death drops every stack anyway.
- `GetVdHealTarget`: a kiting bot healer under Twisted Nightmares casts instants on itself
  (`CastHeals` within 0 ms), the kite unchanged.
- Suppressers: find why `reach spell` walks stop short of a target 45-55 yd away before any ranged
  walk-out (a plan change if it needs new positions).

**Questions:**

Answered: question 1 plan decision 193 (yes), question 2 plan decision 194 (option b plus the heal
fixes).

1. Waive the stuck rule for `suppressers on her`, in decision 177's form? Rounds 12 (melee from 80
   yd), 13 (Frost Nova) and 15 (ranged from 80 yd) each held for their own cause (25H passes 8 on
   `f12edcb70`, then 12, 10 and 16 on `347e9b710`), yet it fails in 14 of 30 25H pulls. While
   stuck, no Valithria change ships, the Twisted Nightmares fixes above included. Recommended: yes.
2. Heroic stack ceiling (changes how decision 157 reads, "not by gathering fewer clouds"). Keeping
   every stack doubled portal-healer time at 30+ stacks, where they mostly heal each other and die 3
   times as often as at 20-29 (9 times at 40+). (a) Keep stacks growing and build only the drafted
   heal fixes;
   (b) a heroic dreamer at 25+ stacks keeps clear of the group's bursts and takes one cloud a dream,
   13 s or more in, so its stacks carry, never drop, and grow by about one a wave; (c) skip a wave
   at the ceiling and let the stacks drop (the old 25-stack skip). Recommended: (b), with the heal
   fixes, judged by `--stacks`.

**Reader:** `--nightmares` names each death's cause (`hit`, `dream`, `exit`, `kite`, `out`) and
counts them; `--stacks` bands portal-duty bots' live time, the DoT against healing taken, deaths and
out-of-dream casts on her by stacks. Tests for both.

**Next window should show:** the same strategy as `347e9b710`; `--stacks` and the causes as above
within a window's noise.

**Shared code:** none.

## Round 17 (traces on `ab30657c7`)

**Read:** window reports `w152-valithria-dreamwalker-25n-job9.md` and `-25h-job10.md`; all 60 traces
through `--guide` and `--suppressers`; the 30 heroic traces through `--stacks`, `--nightmares`,
`--lapses` and `--vigor`; by scripts over the 25H pulls, 246 own-half suppresser half-waves up to
the first tank death: bot positions at first sight, first casts, focus, kills and channel; each
`vd.target` suppresser pick against the bot's snapshot target and the `icc valithria target` act
verdicts; `reach spell` `move` rows of icch25.

**Deaths by mechanic** (25N/25H): zombie melee 17/349, abomination melee 1/252, worm melee 28/151,
Twisted Nightmares 0/50, Gut Spray 1/46, Flesh Rot 2/20, archmage melee 0/15, Frostbolt Volley 0/13,
Lay Waste 0/13, skeleton melee 0/12, Acid Burst 0/8, Fireball 0/6. 25N killed all 30 (iccn25 A and
iccn9 C unclean, 6 and 8 deaths); 25H wiped all 30 at 30-33 deaths.

**Verdict on round 16** (readers only, 25H passes of 10, `347e9b710` → `ab30657c7`): suppressers on
her A 3 → 5, B 6 → 4, C 7 → 6; dreamers alive A 5 → 6, B 6 → 5, C 7 → 6; stacks kept A 8 → 8, B 7
→ 10, C 7 → 10; stacks per dream A 10 → 9, B 8 → 8, C 8 → 9; 25N clean 10/9/10 → 9/10/9. Same
strategy, within a window's noise.

**Suppressers on her** (decision 193). On the 246 half-waves, own-half ranged stood a median 19 yd
from her, 80 yd from the wave at first sight; their first cast came 3.9 s after it, the suppresser
52 yd from her (melee 5.4 s); focus held (1.06 suppressers aimed at a sample, 6% split); the three
died 11.5, 14.5 and 16.7 s after sight, channelling from 9-10 s. Round 16's `reach spell` walks
"under 1 yd" are `wait` rows: repeats `IsWaitingForLastMove` refused while the first walk, half the
gap (`MovementActions.cpp:983-984`), ran. The new `--suppressers` line: of bot suppresser picks,
`icc valithria target` FAILED first on 25N ranged 130 of 2,018 and melee 249 of 1,836, 25H 137 of
1,580 and 141 of 1,699; those switched a median 3.1-5.3 s late (pull medians), the rest 0.2 s. For a
resolver pick (alive, in world, not friendly, a valid attack target) `AttackAction::Attack` has one
refusal left, sight (`AttackAction.cpp:149`), so the bot kept its old target, mostly an abomination.
Fix: `IccValithriaTargetAction::Execute` walks (`ReachCombatTo`) toward a suppresser pick out of
sight once `Attack` refused it (`GetVdHiddenSuppresser`, tanks excluded), a ranged bot stopping
once `Attack` takes it; its moves are `move` rows `by icc valithria target`. The rest of the delay
is the walk in: question 1.

**Twisted Nightmares** (decision 194). `--stacks` over the 30: portal-duty time at 30+ stacks 7,621
s, at 40+ 2,016 s; deaths per 1000 s in/out of the dream 0.6/0.8 at 20-29, 1.7/4.0 at 30-39,
11.7/11.2 at 40+; casts on her outside 55/58/49/14/3% by band. 49 portal-healer deaths to it, a
median 39 stacks: dream 16, out 11, kite 9, exit 7, hit 6. Dreams entered at 25+ stacks still took
a median 6 clouds (187 windows; 6 at 1-24, 7 at 0). Fixes:

- Cap: `StacksCapped` (heroic, Vigor 25+); `UpdateDream` leaves capped bots out of the group;
  `CappedFlight` (`ValithriaDream.cpp`) refreshes under 6 s of Vigor, else, while Vigor won't carry,
  waits 12 yd off its nearest unburst cloud from 10 s left (`approach`, the shared cloud last) and
  flies into it from 7 s left (`carry`), else holds 15 yd from her on the shared cloud's bearing, 5
  yd up (`clear`). `VdDreamStillMs` lets a capped healer cast until its refresh or approach.
- Dire: `GetVdDreamHeal` stops the flight for a cast on a Twisted Nightmares carrier under 25% or 2
  s of it before Vigor carries (`vd.lowheal dire`), ending before the descent.
- Kite: `IccValithriaKiteAction` casts instants on itself on each kite tick while it carries
  Twisted Nightmares under 50% or 4 s of it (`GetVdKiteSelfHeal`, `vd.lowheal kite`).

**Not picked:** suppressers slowed (icch20, icch23), novaed (icch9), hunters on zombies and dream
aura (icch23), stacks kept 25N (iccn21): single pulls, not root-caused this round.

**Reader:** `--suppressers` times each suppresser pick's switch, refused picks apart, and counts
sight walks (`suppresser_switches`); `--guide` scores `stack cap` (heroic dreams entered at 25+, a
median 2 clouds or fewer) and leaves those dreams out of `stacks per dream`; `vd.dream` `clear`,
`approach`, `carry`; `--lapses` counts `dire` as a heal. Tests for each.

**Questions:**

1. Ranged positions for suppressers (a plan change). After the sight walk, the delay left is the
   walk in: ranged wait about 19 yd from her and first hit a wave about 52 yd out, 3.9 s after
   sight, while channels start at 9-10 s. (a) Keep the positions and measure the sight walk first;
   (b) each half's ranged wait 30-35 yd out toward their half's doors between waves, inside the raid
   healer's 40 yd, at the cost of zombie and abomination exposure. Recommended: (a), then (b) if
   25H still fails `suppressers on her` in 10 or more pulls.
2. Decision 194 says a capped dreamer takes one cloud a dream; that can't carry the stacks (entry to
   entry 46.5 s against Vigor's 40 s), so round 17 takes two, a refresh under 6 s of Vigor and the
   carrying cloud 13 s or more in, growing about two a wave instead of six. Keep two? Recommended:
   yes.

Answered: question 1 plan decision 201 (option a, then b on 10+ fails), question 2 plan decision
202 (two clouds).

**Next window should show:** 25H `stack cap` passing (dreams entered at 25+ at a median 2 clouds),
`vd.dream` `clear`/`approach`/`carry` on capped bots, stacks kept no worse (28 of 30), `--stacks`
time at 30+ well under 7,621 s and at 40+ under 2,016 s, Twisted Nightmares deaths under 50 with
fewer `kite` and `dream` causes, `vd.lowheal` `dire` and `kite` noted, her peak no lower (median
75/65/70%); `--suppressers` refused picks switching sooner than 3-5 s with sight walks counted, 25H
`suppressers on her` above 15 of 30; 25N clean 8+ in each design (the sight walk runs there too).

**Shared code:** none.

## Round 18 (traces on `eb505e4c1`)

**Read:** window reports `w153-valithria-dreamwalker-25n-job9.md` and `-25h-job10.md`; all 60 traces
through `--guide`, `--suppressers`, `--stacks`, `--nightmares` and `--lapses`, window 152's
(`ab30657c7`) through `--stacks`, `--lapses` and `--suppressers` to compare; by scripts over the 25H
pulls, the flight notes, Vigor and cloud positions around each stack lapse, portal-healer deaths
by mechanic, and the suppresser half-waves against door stands placed by hand.

**Deaths by mechanic** (25N/25H): as in State. 25N killed 29 (iccn20 B wiped with 30 deaths, iccn19
A killed with 6); 25H wiped all 30 at 30-33 deaths.

**Verdict on round 17** (`ab30657c7` → `eb505e4c1`):

- Sight walk (decision 193): held for its cause. Refused suppresser picks switched a pull median of
  2.05 s for ranged and 4.5 for melee at 25N (3.6, 5.3 before), 2.35 and 4.9 at 25H (3.1, 5.1),
  with 665 and 617 sight walks. `suppressers on her` still failed 25H A 5 → 6, B 6 → 6, C 4 → 4,
  25N 1 → 4 (B 3, C 1): decision 201 moves to option (b).
- Stack cap (decisions 194, 202), by `--stacks`: portal-duty time at 30+ stacks 7,618 → 2,902 s, at
  40+ 2,013 → 0; Twisted Nightmares deaths 50 → 30, dreamers alive fails A 4 → 3, B 5 → 4, C 4 → 3;
  stack cap passes 28 of 28. Cost: stacks kept fails 2 → 11 (A 4, B 2, C 5), stacks per dream 4 → 5;
  out-of-dream deaths per 1000 s at 30-39 stacks 4.0 → 6.7.
- Her peak a median 75/65/70% → 75/70-75/70-75%, best 80 → 85%. 25N clean 9/10/9 → 9/9/10.

**Suppressers on her** (decision 201). The new `--suppressers` line, per own-half half-wave at its
first sample (25N/25H, medians of pull medians): ranged (no hunters) 17/20 yd from her, first cast
on it 4.2/4.4 s later with the suppresser 53/52 yd out; melee 23/20 yd, 5.5/5.5 s, 45/46 yd.
Channels start 9-10 s after first sight. Fix: `GetVdRangedStand` (`ValithriaTargets.cpp`), node
`icc valithria ranged stand` at `ACTION_RAID + 4.5`, under the void step and over the target action:
between its half's waves a ranged bot but a hunter walks to a door stand 30-35 yd from her (boss
doc, Ranged door stand), dropped when the spot puts its pick out of spell reach less 3 yd or out of
sight. A hand-placed check over the 25H half-waves put the matching door group's first reach about
1.6 s sooner at least. Hunters stay: question 1.

**Stack lapses** (11 25H pulls, one each). Capped and out of the dream, 3 (icch13 Ichnba, icch25
Icibab, icch30 Icigad): another capped dreamer took the cloud first while this one waited 12 yd off
(`approach`), outside Vigor's 10 yd, then it aimed at farther clouds and reached none before the
descent. Capped in the dream, 2 (icch29, icch9): a late next entry behind a kite, a refresh cloud
taken by another. Uncapped, 6: a trailing group flight (icch24), entries 52-53.6 s apart (icch5,
icch28), a failed refresh (icch22), the group out of clouds (icch27, icch15). Fix, capped only:
`CappedFlight` (`ValithriaDream.cpp`) flies into its approach cloud from 8.5 s left once another
dreamer is within 8 yd of it (`join`), and `CapCarried` counts the Vigor 1.5 s short, so a joined
cloud carries and `VdDreamStillMs` lets the healer cast after it. Uncapped lapses not picked: five
causes, a pull each. Review: join covers icch13 only (Ichnab within 8 yd at 7.7 s left, Ichnba's
carry at 7 s, burst at about 7.3 s); in icch25 and icch30 the capped bot, hovering at its standoff,
started a generic Holy Light (1.4 s, at 8.2 s left) and Chain Heal (1.65 s, at 7.4 s), and a bot
mid-cast runs no triggers, so the burst passed before join or carry could fire. Fix:
`IccValithriaDreamAction` returns true through `approach`, so nothing below the dreamer heals
starts a cast there. The door stand's sight check now reads from the spot (`SeesFrom`), not the
bot.

**Twisted Nightmares** (30 deaths): hit 15, out 5, dream 4, exit 4, kite 3, a median 29 stacks. Not
picked: down 40% and spread.

**Not picked:** suppressers novaed (icch14, icch17, icch21, icch3: six suppressers on a half with
one post, a dead mage, `late`): question 2; slowed (icch14, icch17); hunters on zombies (icch29
75%); stacks per dream (icch8, icch10, icch13, icch22, icch29); portal-healer zombie deaths 46 →
65, not root-caused (they live longer now).

**Reader:** `--suppressers` prints each half-wave's own bot damage dealers' stand and first cast
(`suppresser_waves`, `wave_reach`); `vd.dream` `join`; `vd.stand` `door`. Tests for each.

**Questions:**

1. Decision 201 says each half's ranged wait toward the doors; round 18 keeps hunters near her. From
   a door stand 30-35 yd out, Distracting Shot's 35 yd would miss most of the 25 yd kite ring, which
   two hunters at about 19 yd cover between them. Keep hunters out? Recommended: yes.
2. A third of 25-man waves bring both doors to one half: six suppressers, one Frost Nova post
   (decision 116, each half's mage on its own half), so two or three get rooted. Let the other
   half's mage, idle that wave, post on the second pack? Recommended: yes; it walks across only when
   its own half is empty.

**Next window should show:** `vd.stand` `door` on ranged non-hunters at both sizes; the
`--suppressers` half-wave line with ranged 30-35 yd out at first sample, first cast sooner than 4.2
s at more than 53 yd; 25H `suppressers on her` passing in more than 14 of 30, 25N 26 or more;
`vd.dream` `join` on capped bots, stacks kept back toward 28 of 30 with no capped lapse after a
burst it waited beside, stack cap still passing, `--stacks` time at 30+ no more than about 2,900 s;
zombie and abomination deaths no higher (25H 12.5 and 8.6 a pull); 25N clean 8+ in each design.

**Shared code:** none.

## Round 19 (traces on `72e8bfe59`)

**Read:** window reports `w154-valithria-dreamwalker-25n-job9.md` and `-25h-job10.md`; all 60
traces through `--guide`, `--suppressers`, `--stacks`, `--lapses` and `--vigor`, window 153's
(`eb505e4c1`) to compare; by scripts over all 60, deaths by place and role, Frost Trap casts and
slicks, hunters' yards from her, clouds and refreshes per dream around each lapse, and worm kills
by class.

**Deaths by mechanic** (25N/25H): as in State. 25N wipes iccn19 (A), iccn12 and iccn30 (C), 32-33
deaths each; 25H wipes icch1 and icch16 (A), icch2, icch5 and icch8 (B), icch24 (C), 30-32 each.

**Verdict on round 18** (`eb505e4c1` → `72e8bfe59`):

- Door stand (decision 201 b): held for its cause. Ranged at a half-wave's first sample a median
  25 yd from her (17/20), first cast 3.2-3.3 s after first sight (4.2/4.4) with the suppresser 59-60
  yd out (53/52). `suppressers on her` 25H 16 → 3 (the zone buff confounds), 25N 4 → 6, all six in
  wipes or 6+ deaths. 25N deaths before the first tank death about 50 → 95, worms leading and melee
  worm deaths up; bots on a door stand died 16 of those, so the stand is not the cause on one build.
- Capped join and `approach`: no capped lapse beside a burst it waited for. Lapses 10 in 7 pulls
  (11 in 11): five from clouds run out (icch14 Ichoba and Ichoaf, icch2 Ichcba and Ichcac, icch8
  Ichiba at about 6:25), the rest in the dream after a late next entry or with no next entry.

**Stack lapses, clouds run out** (5). A solo uncapped dreamer's refreshes took 5-7 clouds while 2-3
capped dreamers spent theirs on refreshes; by the carry window no unburst cloud was left. Fix:
`ReserveCarries` (`ValithriaDream.cpp`) holds, per capped dreamer whose Vigor won't carry, by guid
its nearest unburst cloud no other holds, the shared one last, until burst; `CappedFlight`
approaches and carries into it; the shared cloud never takes a held one and `NearestUnburst` takes
one last.

**Stack cap 30** (decision 208, due: 25H zombie and worm deaths 12.5 → 3.7 and 4.9 → 1.7 a pull).
Out of the dream at 30-39 stacks no Twisted Nightmares death in 2,243 s, 0.7 per 1000 s in it, 0.4
out at 20-29; 40+ untested under the buff, so 30, not 35 (`VD_STACK_CAP`).

**Hunters and Frost Trap** (decision 221). No bot Frost Trap and no slick in 60 pulls; hunters stood
a median 24 yd from her (p25 17, p90 31). Fix: `AssignTraps` and `GetVdTrap`
(`ValithriaControl.cpp`), node `icc valithria trap` at `ACTION_RAID + 6.2` under the nova: per
pack whose lead is over 38 yd out, the half's nearest free hunter walks to 28 yd on the lead's
bearing and lays the trap; Distracting Shot (`+14`) outranks it, and from 28 yd covers the ring
within ±82° of the hunter's bearing. Freezing Trap is blocked. Measured on both by `--traps` and
`frost trap` against `hunters on zombies`. Review: the duty follows the pack (half and door), not
the lead, whose latched side died with it.

**Second pack** (decision 222): `PackLeads` splits a half's walking suppressers by door; the other
half's mage takes the second pack once its own half is empty.

**Agreed polish:** `GetVdKiteSlow` (node `icc valithria kite slow`, `ACTION_EMERGENCY + 5.2`): a
kiter Disengages, snares or lays Frost Trap on its own zombie; `GetVdTankTaunt` takes worms off any
non-tank, healers first; `IccValithriaWormDotMultiplier` zeroes a warlock's DoT on a worm off a tank
(35 of 113 worm kills were warlocks); `GetVdHealTarget` keeps portal healers on her. Heroic ranged
rank zombies before archmages (`TierOf`, decision 207).

**Not picked:** dreamers alive (6 deaths, one a pull); suppressers novaed (icch15) and nitro close
(icch20), one pull each; lapses after a late next entry (4).

**Reader:** `STACK_CAP` 30; `stacks per dream` counts only heroic dreams left under the cap (5 → 3
fails on `72e8bfe59`); `kill order` ranks heroic ranged's zombies first; `--traps` and the `frost
trap` guide line; slicked suppressers count as slowed. Tests for each.

**Next window should show:** `vd.trap` `walk` and `cast` on hunters, `frost trap` passing (a slicked
suppresser in half the half-waves) with `hunters on zombies` still 85%+; `vd.kiteslow` on kiters and
25H zombie deaths under 3.7 a pull; no capped lapse from clouds run out, `stacks kept` failing under
7 of 30, `stack cap` passing at 30+ and `--stacks` deaths at 30-39 still near 0; worm deaths under
1.7 a pull, warlocks fewer than 35 of them; `vd.nova` on the idle half's mage in six-suppresser
half-waves; 25N `suppressers on her` failing 4 or fewer and clean 8+ in each design.

**Questions:** none.

**Shared code:** none.

## Round 20 (traces on `50b75b0cb`)

**Read:** window reports `w156-valithria-dreamwalker-25n-job9.md` and `-25h-job10.md`; all 60
traces through `--guide`, `--stacks`, `--vigor`, `--traps` and `--lapses`; by scripts over all 60,
Acid Burst casts with their kicks and ready kickers, hovers per heroic dream, and the four heroic
dreamers' deaths.

**Deaths by mechanic** (25N/25H): as in State; no wipe.

**Verdict on round 19** (`72e8bfe59` → `50b75b0cb`), each fix by its mechanic:

- Frost Trap duty (221): worked; `frost trap` passes 58 of 60, 409 of 573 half-waves slicked (71%),
  none before; `hunters on zombies` still 60/60.
- Kite slows and heroic ranged on zombies first (207): zombie melee deaths 1.3/3.7 → 0.5/1.1 a pull.
- Worms off anyone, no warlock DoTs on loose worms: worm deaths 1.7/1.7 → 0.6/0.8 a pull.
- Held carry cloud and cap 30 (208): no capped lapse from clouds run out; 25H `stacks kept` fails
  7 → 2, `stack cap` passes 30/30; at 30-39 stacks 3 Twisted Nightmares deaths in 9,756 s.
- Second-pack nova (222): `suppressers novaed` fails 0/1 → 1/0 (iccn12, 44%); `suppressers on her`
  6/3 → 1/0.
- Portal healers heal her only: 25N clean 8/9/7 → 10/10/10.

**Acid Burst kicks** (decision 267). No bot kicked one on purpose: 29 of 360 bursts at 25N and 14
of 358 at 25H met a kick by chance; in a sampled pull each burst had 2-5 ready bot mages or shamans
in reach. Acid Burst killed 1/2, among them a 32-stack heroic dreamer (icch12, 18.7k). Fix:
`AssignBurstKicks` (`ValithriaControl.cpp`), in the 200 ms scan, elects per bursting zombie every
bot mage and shaman alive, in control, out of the dream and not in Evocation, with Counterspell or
Wind Shear ready, paid for, in reach and sight, one zombie each, and breaks its cast or channel
(`RequestSpellInterrupt`); `GetVdBurstKick` and node `icc valithria burst kick`
(`ACTION_EMERGENCY + 5.3`, above kite slow and kite, under freedom and dodge) cast it. Everyone in
reach kicks, since the cast lasts 0.75 s. Review: 27 of 718 bursts came within 750 ms of another
zombie's, so a kicker takes the reachable one with the fewest kickers so far, not the first listed.

**Voids past their burn** (265, facts gap 2). The scan kept a void live for the creature's 36 s
against its 30 s burn aura 71085. Fix: `ValithriaTick.cpp` adds a void only while it carries 71085
(`SPELL_VD_MANA_VOID_BURN`), so the step, the hazard spots and the portal wait end with the burn.

**10N Gut Spray** (265, facts gap 3). The dodge used 104° at every size; 10N's cone is 15°
(`spell_cone` 70633). Fix: `SprayArc` (`ValithriaHazards.cpp`) reads the difficulty id's cone, else
104°, widened by 16° to trigger and 36° to clear: 120° and 140° on 104° as before, 31° and 51° at
10N. Untested until the 10N check.

**Stacks kept, clouds run out** (icch22 Ichxba, uncapped at 29 stacks). Once every unburst cloud
was held for capped dreamers' carries the shared cloud went empty; it hovered 7.6 s, its last cloud
came 9.2 s into the dream, and its stacks lapsed. 12 heroic dreams held a hover of 3 s or more. Fix:
flight `wait` (`GetVdFlight`, `ValithriaDream.cpp`): with no shared cloud, an uncapped bot whose
Vigor won't carry waits 9 yd off the nearest held cloud, outside its 5 yd trigger and inside the
10 yd Vigor burst, so the holder's carry refreshes it too.

**Not picked:** dreamers alive (4 composite deaths, the kick answering one); stacks per dream (3,
heroic group pace; `wait` may add a cloud); lapses after a late next entry (icch18, iccn16); frost
trap (2), suppressers on her (iccn29) and novaed (iccn12), one or two pulls each.

**Reader:** `--bursts` and the `acid burst kicked` guide line (75%+ of bursts met by a kick or a
ready kicker in reach); `wait` among the flights; `vd.burstkick` in the banner. Tests for each.

**Next window should show:** `vd.burstkick` notes and `acid burst kicked` passing in most pulls,
Acid Burst deaths (1/2) and hits down; no `vd.void` step 30 s or more after its void's first sample;
`wait` flights in 25H dreams, fewer than 12 hovers of 3 s or more and no uncapped lapse from clouds
run out; `stacks per dream` failing under 3; 25N clean 8+ in each design, 25H B back to 8+.

**Retunes:** none.

**Questions:** none.

**Shared code:** none.

## Round 21 (traces on `414f52d69`)

**Read:** window reports `w198-valithria-dreamwalker-25n-job18.md` and `-25h-job19.md`; an analyst's
pass over their 60 traces and 30 25H ones of 2026-12-20 (`631_1257` to `631_1286`), its figures
checked on single traces; every Acid Burst of 20 pulls, 10 a size, against its kicks; the video study
(`docs/plans/valithria-video-study`). The user ordered its proposals 1, 2, 3, 4b, 5, 6, 7 and 8 in
one round (429), so the failures picked are the study's.

**Deaths by mechanic:** as in State.

**Verdict on round 20** (`50b75b0cb` → `414f52d69`):

- Acid Burst kicks (267): worked; 319 of 368 and 336 of 363 bursts kicked (8% and 4% before),
  `acid burst kicked` fails 60 → 4 of 60, deaths 1/2 → 0/1. Of 49 kicks refused in 20 pulls 42 came
  after another bot's had landed.
- Voids live while burning (265): worked, no step 30 s after a void's first sample.
- `wait` (stacks): in part; 31 flights, but 13 dreams still hover 3 s or more (aim under 12), `stacks
  per dream` fails 4 (aim under 3), uncapped lapses stay (icch23, icch25).
- Aims met: 25N clean 9/9/9. Missed: 25H B 7.

**Causes and fixes** (code in `Jobs/` unless named):

- **1, pet heals.** `PlayerbotAI` cuts a heal on a full-health target, and the parked pet is always
  full. `CastHeals` (`Classes/ValithriaActions.cpp`) marks the cast with `MarkHealAhead()`.
- **2, pillars.** `tank face` turned the abomination sideways at 18 yd. `UpdatePillarTanks`
  latches a tank whose abomination is on him within 8 yd, the pillar place within 35° of outward;
  `GetVdTankStand` walks him to `PillarStand`; `PillarStep` pushes him along the wall; `tank face` is
  blocked, his reach while he waits or holds (`IsVdTankAnchored`). `WatchAbominations` reads each
  spray's time off its aura, and `Sprayed` waits 8.5 s.
- **3, free tank.** `ResolveTarget` gives him only adds within 12 yd of his 18 yd stand. Damage
  dealers now wait until the abomination stood within 8 yd of its tank, not only until it targets
  one: a taunt from 30 yd ends after 3 s, about when it arrives, and their damage would turn it.
- **4b and 5, targets.** Melee rank (other half, kind), ranged (out of reach unless a skeleton,
  kind, other half). `GetVdRangedStand` walks only while the suppresser timer on the Lich King
  controller has 10 s or less left.
- **6, runs.** `CoverBursts` runs the kick election over zombies under 15%; who has 60% health stays
  for a covered burst (the biggest hit seen is 15.2k). In the 20 pulls 6 unkicked bursts had an
  elected kicker that dodged, since the dodge outranked the kick: the kick now runs above it. Kites
  start at 20 yd and end at 22; `Chased` keeps the 45 for the nova and door walks and the Volley's
  freeing. A spray dodge rings its target only if that is in reach. Healers' reach to adds is blocked.
- **7, old worms.** `WatchWorms` times a worm on tanks; after 10 s it ranks behind suppressers.
- **8, portal skip.** `LatchPortalSkip` drops the claims as a wave opens with her at 97% or more.
- **Review.** `ChasingZombie` returned the first zombie in the list, so one 40 yd off hid one in
  melee once kites start at 20 yd: now the nearest. The healer hold blocks `reach spell` and `reach
  melee` by name, since the family also held a druid's walk to a Rebirth. A tank waits until his
  abomination is 43 yd from her, not 50: at 50 on the door line it is 34 yd from his stand, past his
  taunt, so he ran out. The reader took a hunter's reach as 37 yd, the code 32.

**Back-outs** (`--window <report>...`, pooled over 30 pulls; deaths and channelling per kill):

| Change | Figure | 25N | 25H | Taken back at |
|---|---|---|---|---|
| 1 | pet heals finished | 0.6% | 0.6% | under 80% |
| 2 | sprays on others a kill | 7.1 | 7.3 | over 5 |
| 2 | abominations settled over 8 yd from their place | 64% | 65% | over 25% |
| 3 | abomination melee deaths, 30 kills | 4 | 20 | over 12 |
| 4b / 5 | melee / ranged yd a minute | 306 / 172 | 303 / 169 | over 270 / 135 |
| 4b, 5 | `suppressers on her` failed | 1 | 3 | over 3 |
| 4b, 5 | suppresser seconds on her a kill | 106 | 101 | over 125 |
| 4b, 5, 7 | skeletons over 15 s | 8.9% | 12.5% | over 15% |
| 4b, 5 | archmage median life; median kill | 13.0 s; 6:24 | 13.4 s; 6:13 | over 15 s; 6:30 |
| 6 | burst hits a pull; zombie melee deaths, 30 kills | 2.1; 18 | 1.9; 23 | over 6; over 28 |
| 8 | skipped portals with her at 100% within 30 s | - | - | under 80% |

**Reader:** `--backouts` and `--window`; `--abominations` lists where each settled; `pet beacon` counts
heals finished; `tank stand` measures the pillar stand, `kill order` and `own half` the new ranks;
lapses after a skipped portal aside. Checked against the analyst's figures on `631_235`: equal.

**Next window should show:** each limit above held, and `vd.stand` `pillar` on both tanks, `tank
stand` passing (median 5 yd or less), `pet beacon` passing; `vd.portalskip` in some kills; the median
kill under 6:00 once pet heals land (estimate); 25N clean 8+ in each design, 25H B back to 8+. Watch a
tank fidgeting at the pillar: 32.0 and 30.8 yd are the fallback.

**Retunes** (numbers chosen here, each its change's back-out): pick range 12 yd round the tank's stand,
his wait until his abomination is 43 yd from her, dealers from 8 yd, kite 20/22 yd, stay from 60%
health (tank at the pillar 50%), 3 yd more reach for the current pick.

**To navprobe before the merge** (map 631): pillar stands (4203.65, 2516.19, 364.87) and (4203.65,
2452.59, 364.87), both probed by the study; their side steps (4209.15, 2514.89) and (4198.15, 2514.89)
west, (4209.15, 2454.09) and (4198.15, 2454.09) east, unprobed.

**Questions:** none.

**Shared code:** none.
