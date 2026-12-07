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
