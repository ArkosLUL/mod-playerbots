# General Vezax, Saronite Animus killed: seven recorded 25-man kills against ours

Research only. Times like `4:42` are time in the saved video file; "fight" times count from the engage. **Inference** marks what
a frame or trace doesn't show directly, **Estimate** a figure derived from others.

- **Frames:** `build-toc-wt/_guides-uld/img/video/vezax/<id>-MMSS.jpg` in the server repo.
- **Ours:** all 30 pulls of the newest build that has him, `bin` 1797766558000 (2026-12-20), traces `603_511` to `603_567`
  `_general-vezax_17977689xx-92xx`. "Older pulls": 35 of 2026-12-04 to 12-06, `603_*_general-vezax_17964xxxxx-17965xxxxx`.
- **Code** is under `src/Ai/Raid/Uld/Vezax/`; "boss doc" is `docs/raids/ulduar/vezax.md`; "core" is `boss_general_vezax.cpp`.

## TLDR

1. **We kill him as fast as the best raids once health is evened out. What we lose is pulls:** 26 kills of 30, median 5:09. All
   four wipes come in the Animus phase. The 35 older pulls had none, at the same damage, so part of it may be luck.
2. **Two wipes: the shadow priest takes the Animus off a warrior tank 17-18 s after it spawns.** We open on it after 2 s of tank
   lead, with Bloodlust at once. The raids whose threat meter we can read give the tank 7-14 s.
3. **Two wipes: the death knight main tank dies 48 and 62 s into the Animus**, leeched by marks on melee. Vezax stands between
   the tank and the camp in 27 of our 30 pulls. The one kill with a clear wide view has the tank on the camp's side.
4. **Every raid has Vezax at 1-10% when the Animus spawns; we stop at 15%.** Lowering our line gains about 4 s a kill on
   average, up to 20 s for the strongest rosters.
5. Interrupts, crash dodging, vapours left alone and saving Bloodlust are as good as in the videos or better.

## Where the time goes

Health: ours 29.91M + Animus 12.24M; Classic 30.68M + 12.55M; Warmane (`egor`) 23.05M + 9.4M. "Rate" is both health bars over the
whole fight. On Classic the Animus comes about 70 s later (4:14-4:20 into the fight against 3:08), so raw times don't compare.

| Kill | Duration | Rate | Vezax at the spawn | Animus lives | Vezax when it dies | Rest |
|---|---|---|---|---|---|---|
| `nota-hpal` (best gear) | 4:59 | 145K/s | **0.8%** | 38 s | 0.9% | 2 s |
| `starkadal` | 5:29 | 131K/s | 3.7% | ~52 s | ~7% | 17 s |
| `fati-enh` | 5:44 | 126K/s | 3.5% | ~54 s | 11.8% | 29 s |
| `fusion-vezax` | 5:51 | 123K/s | 4% | ~68 s | 12% | 30 s |
| `hpal-wk1-vezax` | 5:55 | 122K/s | 7.5% | 76 s | 10.1% | 20 s |
| `suffer-vezax` | 5:55 | 122K/s | 4.2% | ~75 s | 5.9% | 21 s |
| `egor-vezax` (3.3.5, early gear) | 4:37 | 117K/s | 10% | 53 s | 16% | 25 s |
| **ours, median of 26 kills** | **5:09** | **136K/s** | **15.7%** (13.2-23.3) | **70 s** (62-80) | **22.8%** | **49 s** |

**Against `egor`, the only 3.3.5 kill (32 s faster):** Animus health +17 s (12.24M against 9.4M, both at about 175K/s), the rest
of Vezax +24 s (6.8M against 3.7M, of which 10 s is his extra health and 14 s the higher share left), earlier spawn -8 s.
With 1.3 times the health its 4:37 would be about 5:20 (**Estimate**: only the part after the spawn scales freely).

## Our four wipes

| Trace | What broke | Animus left |
|---|---|---|
| `603_511` | Shadow priest takes the Animus from the warrior at +18.4 s with 76% left; two warlocks after him. It died, but too few lived to finish Vezax at 20.9% | 0% |
| `603_546` | The same at +18.1 s with 74% left; four ranged dead by +32 s | 9.6% |
| `603_547` | Death knight tank dead at +48 s: a Shadow Crash (29.5K) and the leech of a mark on a melee land together | 28.2% |
| `603_552` | Death knight tank dead at +62 s: 25K of his last 111K damage is leech, both marks of the phase on melee | 6.4% |

- The priest had dealt 242K and 302K in those 17 s, the warrior 28K and 33K. In two kills with the same line-up the warrior had
  dealt 39K and 42K by then. Both wipes are among the 10 pulls with a warrior main tank (none of 11 older ones);
  none of the 20 with a death knight lost the Animus before he died.
- The cap stops a bot at 90% of the tank's threat (`Classes/VezaxMultipliers.cpp:104`), but DoTs already on it keep ticking. The boss
  doc records the same case with the same spec.
- A mark during the Animus heals Vezax 4-5% at the median (up to 12.4%) against 1.5-1.9% before it, since Profound Darkness raises
  the leech too. In all, 7% regained: about 15 s a kill.

## What the raids do

- **No mana regeneration:** nobody kills a vapour in any of the seven. Casters stand in the Shadow Crash field and step out and back.
  `egor`'s warlock had the field's buff in 71 of 105 samples 2 s apart (**68%**); the camp is one clump on one spot (`egor-vezax-0144`,
  `-0422`). In `hpal-wk1` five healers still have 39-50% mana at 4:42 of the fight (index frame `hpal-wk1-vezax-0500`).
- **Holding him low:** the raids burn him early, then nearly stop. `nota` has him at 1.6% 3:30 into the fight and holds 0.8-1.3% for 40 s
  (`nota-hpal-4004`, `-4020`); `starkadal` holds 3-5% for 85 s (`starkadal-3920`, `-4035`); `fati` 1.4-5.4% for 95 s
  (`fati-enh-4250`, `-4425`); `fusion` 4-5% (`fusion-vezax-0405`); `suffer` 9.8% down to 2.8% (`suffer-vezax-0440`); `hpal-wk1` 7.7%
  to 6.0% (`hpal-wk1-vezax-0435`); `egor` 7.2% at 2:34 (`egor-vezax-0350`), healed back to 10% by the spawn.
- **Opening on the Animus:** in `egor` the tank has 83.6K threat and the next player 19K at +7 s (`egor-vezax-0442`), 222K against 62K at
  +13 s (`-0448`). Bloodlust comes at +8 s, and the recording warlock's first damage at +13 to +16 s. In `suffer` the tank has 145K
  and nobody over 32K at about +9 s (`suffer-vezax-0500`). In `starkadal` the next player is at 37% at about +16 s (index frame `-4100`).
- **Where the tank stands:** in `egor` between Vezax and the camp, Vezax facing the camp and the melee behind him; the camp doesn't
  move when the Animus spawns and still reads 25-30 yd to it (`egor-vezax-0422`, `-0448`). The other views are too close to tell.
- **Marks:** the marked player walks out as ours does. One mark in the Animus phase put `egor`'s Vezax from 10.0% to 16.0%
  (`egor-vezax-0514`, `-0518`), so ours are no worse.

## Video against ours

| Topic | Videos | Ours | Gap |
|---|---|---|---|
| Stop line | 1-10% | 15% for damage dealers, 2% for tanks: `Jobs/VezaxCommon.h:62-63` | 14 of 30 pulls reached it, 0-22 s before the spawn |
| Tank lead on the Animus | 7-14 s | 2 s, at most 6 s: `Jobs/VezaxCommon.h:56-57`, `Jobs/VezaxAnimus.cpp:190-199` | two wipes |
| Bloodlust | +8 s in `egor`, at the spawn elsewhere | +0.0 s | with the line above |
| Main tank's spot | camp side of Vezax in `egor` | on his spawn point, `Jobs/VezaxCommon.cpp:56`, so he ends 9-14 yd nearer the camp in 27 of 30 pulls | reach, marks on melee |
| Field uptime, ranged | 68%, one player | 56% before the spawn, 60% after (231 bots, 26 kills) | about 12 points |
| Searing Flames | interrupted | none of 627 casts landed in the 26 kills | none |
| Shadow Crash | dodged, not counted | 2 hits in the 26 kills, about 27 crashes each | none |

## Proposals

1. **Give the tank a longer lead on the Animus before the ranged and Bloodlust join.** Raise the lead from 2 to about 6 s and the cap from
   6 to 10 s; or, narrower, count a bot's running DoTs in its own threat.
   *Evidence:* three kills' threat meters; both our lost pulls. *Gain:* up to 2 of 30 pulls. *Cost:* 4 s of ranged and melee damage on
   the Animus, about 0.5M or 3 s a kill, plus two more Profound Darkness stacks (**Estimate**). *Confidence:* high on the cause,
   medium on the size. *Risk:* the Animus is a race; weak rosters already need 78-80 s. *Test must show:* no Animus on a damage dealer
   for more than 2 s, Animus phase still under 80 s. *Back out* if its median passes 75 s.
2. **Stand the main tank about 10 yd toward the camp from where he stands now**, so he meets Vezax coming in and Vezax stays on the far side.
   *Evidence:* `egor`; our own three pulls that began that way (`603_513`, `_541`, `_567`): 3.9-4.0 of 4 healers in reach of him,
   never under 2, against down to 1.5 and under 2 for up to 51% of the time in the far settles. In `603_541` no ranged bot was ever out of the
   Animus's reach and none had to cross the Mark floor. *Gain:* the other 2 of 30 wipes at best; no time gain seen (5:01, 5:10, 5:19).
   *Confidence:* medium: three pulls and one video, and two deaths. *Risk:* the camp follows Vezax, so its slots move about 10 yd south
   and may meet the navmesh hole at (1861, 114). `navprobe` first. *Code:* `ULDUAR_VEZAX_ANCHOR` also gates the anchor hold
   (`VezaxAnimusOffAnchor`), so the tank needs a point of his own. *Test must show:* Vezax south of the tank in 9 of 10 pulls, no
   Animus-phase mark on a melee. *Back out* on any bot under the floor or a camp split.
3. **Lower the stop line from 15% to 5%.** *Evidence:* all seven kills. *Gain:* the 14 pulls that hit it waited 119 s in all: 4 s a
   pull on average, about 20 s for the best (`603_559`) (**Estimate**, 133K/s before against 139K/s after). *Confidence:* high.
   *Risk:* he dies before the sixth vapour and the hard mode is lost; DoTs ran him 1-2 points past the line, so 5% keeps a margin.
   *Test must show:* no kill without the Animus. *Back out* on the first one.
4. **Longer term: one camp clump instead of two groups strafing 15 yd apart.** *Evidence:* `egor`'s field uptime, one player.
   *Gain:* 56% to 68% uptime is a fifth more ranged damage, a tenth of the raid's, about 20 s, and only with proposal 3 (**Estimate**).
   *Confidence:* low. *Risk:* high: it replaces a dodge that takes no hits. Not before 1-3 are settled.

## Not worth copying

- **Bloodlust or burst before the spawn.** No raid does it, and the user already chose the burst hold.
- **The whole raid in one pile under Vezax for the Animus** (`nota-hpal-4020`). It works at 328K/s in 38 s; at our 173K/s the crashes and
  marks land in the pile for twice as long.
- **Holding him at 1%.** Classic has 70 s more before the Animus. We would need about 18% more damage on him to get there.

## Questions for the user

1. **When the Saronite Animus appears, may the damage dealers wait about 6 seconds, instead of 2, so the tank gets a safe lead?**
   Two of our 30 newest pulls died because a shadow priest took it off a warrior tank. It costs about 3 seconds a kill.
   *Recommendation: yes.*
2. **May the main tank stand on the raid's side of Vezax?** Healers then always reach him, and ranged no longer have to step closer to Vezax for
   the Animus, a step you approved earlier. *Recommendation: yes, after checking the floor there.*
3. **May the raid bring Vezax down to 5% before the Animus, instead of stopping at 15%?** All seven videos do. *Recommendation: yes.*

## Not established

- Why the newest build wiped 4 of 30 times and the older ones 0 of 35: damage, spawn health and code for this boss are the same. By
  chance alone that split comes up about 1 time in 25.
- Where the tank stands in the six other videos, and who interrupts or kites by name.
- Whether the tank has to move Vezax during Surge of Darkness: no view shows a kite, and ours holds him in place with cooldowns.
