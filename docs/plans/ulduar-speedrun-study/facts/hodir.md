# Hodir inside three minutes (Rare Cache): recorded 25-man kills against ours

Research only. Times like `2:28` are time in the saved video file; "+20 s" counts from the engage. **Inference** marks what a frame
or trace doesn't show directly, **Estimate** a figure derived from others.

- **Frames:** `build-toc-wt/_guides-uld/img/video/hodir/<id>-MMSS.jpg` in the server repo.
- **Ours:** all 34 pulls of the newest build that has him, `bin` 1797766558000 (2026-12-20), traces `603_442` to `603_512`
  `_hodir_17977685xx-89xx`. Figures are medians of the 34 unless a trace is named.
- **Code** is under `src/Ai/Raid/Uld/Hodir/`; "boss doc" is `docs/raids/ulduar/hodir.md`; "core" is `boss_hodir.cpp`.
- **Studied closely:** `egor-hodir` (3.3.5, wide view), `suffer-hodir`, `fusion-hodir` (tanks), `hpal-wk1` (healer, wide view).

## TLDR

1. **34 kills of 34, median 2:46, the Rare Cache kept in 29.** The five misses died at 3:02 to 3:24. No wipes, median 0 deaths. With the
   videos' health (32.45M against 42.22M) our 2:46 would be about 2:08 (**Estimate**), against 1:44 to 2:02 in the four studied.
2. **Hodir's buffs lift the raids' damage more than ours.** Against their own rate on Vezax, the videos deal 2.2-2.7 times as much here, we 1.9.
3. **Storm Power is the biggest gap.** Our damage dealers hold it 50% of the time. Raids stand close enough for a cloud to reach most of
   them; a healer had it in 55% of samples, ours have it 16%. If every cloud reached every damage dealer we would hold it 83%.
4. **The opening is the second.** Raids put everyone on the ice, and all eight helpers are free by +10 to +14 s. Our melee never touch it, so
   our druids come free at about +21 and +30 s and the first Starlight lands at +37 s, when Bloodlust is almost half over.
5. Bloodlust timing, the shelter run, tank swaps and the fire's timing already match.

## Where the time goes

Damage a second on Hodir only, ice left out. "Freeze" is his Flash Freeze: 9 s cast, then everything outside a shelter is iced.

| Part of the fight | `suffer` | `fusion` | `egor` | **ours** |
|---|---|---|---|---|
| Pull to the first fire | 85K, 17 s | 124K, 18 s | 61K, 18 s | **62K, 20 s** |
| First fire to the first freeze cast, Bloodlust in it | 285K | 345K | 352K | **292K** |
| During the first freeze cast | 367K | 533K | 333K | **332K** |
| First 15 s after the freeze lands | **360K** | **413K** | 253K, two dead | **220K** (second freeze 212K) |
| From there to the next cast | 359K | 286K | 265K | **294K** (then 303K) |
| Whole fight | 292K | 312K | 266K | **254K** |

- **The five misses** (`603_443`, `_447`, `_460`, `_462`, `_468`) hold Storm Power 40% of the time against 50%, their ranged do 12.4K a second on
  him against 15.9K and spend 410 bot-seconds on ice against 359. Up to +60 s they are level with the others.
- **After a landing** all ranged shoot ice, 109 and 113 bot-seconds a wave at 7.0K a second, against 16K on Hodir: about 1M a wave, 65K a
  second over those 15 s, most of our gap there (**Estimate**).
- **Script-fixed:** Flash Freeze every 48-49 s; the first at +48 s on Classic and here, at about +61 s on Warmane, which gives `egor` 12 s more
  of its first burn. A freed mage's fire comes about 9 s after its block breaks, a shaman's cloud 3-4 s after.

## What the raids do

- **Everyone breaks ice at the pull, area spells included.** `egor`: all eight blocks are at 93-99% at +1 s, five are dead by +11 s, the last
  at +13.5 s (`egor-hodir-0110`, `-0118`, `-0121`), first fire at +18 s (`-0126`). `suffer`: done by about +11 s, fire at +16 s
  (`suffer-hodir-0029`, `-0038`, `-0044`). `fusion`: done by about +10 s (`fusion-hodir-0144`, `-0152`). `hpal-wk1`: about +12 to +15 s
  (`hpal-wk1-2147`, `-2158`). They wait right beside the blocks before the tank pulls.
- **They then stand close to him.** `egor`: the whole raid in one pile; the recording warlock reads 0-8 yd to him from +35 s on
  (`egor-hodir-0146`, `-0152`, `-0158`). `suffer` and `fusion`: melee on him, ranged in one group about 10-15 yd out beside a fire
  (`suffer-hodir-0105`, `fusion-hodir-0228`; distance judged by eye).
- **Storm Cloud goes to whoever lacks it.** In `hpal-wk1` the healer gets one; players without Storm Power show "GIVE BUFF", and his counter runs
  5, 4, 2, 1 in 8 s (`hpal-wk1-2247`, `-2255`).
- **Buffs on two recording players** (samples every 1.5 and 3 s): `egor`'s warlock from +20 to +64 s had Starlight in 28 of 30, a fire in 14 and
  Storm Power in 19 (**63%**). `hpal-wk1`'s healer from +18 to +114 s had Storm Power in 18 of 33 (**55%**).
- **Bloodlust waits for Singed to build:** +39 s in `egor`, +31-41 in `suffer`, +30-36 in `fusion`, about +42 in `hpal-wk1` (SOURCES).
- **After a freeze most of the raid stays on Hodir.** In `fusion` two far blocks, a mage's and a shaman's, are still up at +12 to +14 s after the landing
  (`fusion-hodir-0255`), the shaman's still at +23 s (`-0305`). In `egor` three of the five blocks left are dead by +7 s, one
  is never touched (`egor-hodir-0218`, `-0224`, `-0230`). A block beside Hodir dies to splash in 8-10 s (`suffer-hodir-0100`, `-0105`).

## Video against ours

| Topic | Videos | Ours | Gap |
|---|---|---|---|
| Helpers free, first wave | all 8 by +10 to +14 s | mage +9.6 s, shamans +16 and +21, druids +21 and +30, last +33 | 8-17 s for the druids |
| Who breaks | everyone | ranged only: `Jobs/HodirTargets.cpp:163-169`; melee 99.6% on him in the first 20 s | about half the raid |
| Area spells on ice | yes, visible in all four | held back: `Classes/HodirMultipliers.cpp:21` | first wave |
| Raid damage by +13 s | 1.35-1.56M, ice included | 0.79M; only 0.06M by +5 s, as we run in from 46 yd | test setup, see below |
| Storm Power | 55% and 63%, two players | dealers 50%, healers 16% | biggest |
| Starlight in the Bloodlust window | 93%, one warlock | ranged **12%** | druids free too late |
| Distance | whole raid within 8-15 yd | ranged 15-35 yd: `Jobs/HodirCommon.h:99`, `:139`; 46% of dealers within 12 yd | spread |
| First fire | +16 to +18 s | +19.9 s | 2-4 s |
| Bloodlust | +30 to +42 s | +20 s, first fire: `Jobs/HodirBuffs.cpp:19` | no gain, see below |
| Flash Freeze | not counted | no shelter walk came after a landing in any pull | none |

## Proposals

1. **Stand the ranged as one group just outside his melee range, next to the melee, so one Storm Cloud pulse can reach all of them.** Ranged stands
   would prefer the fire or Starlight nearest to him from about 13 yd instead of spreading over 15-35, and a cloud would collect every damage
   dealer who lacks it, not just those within 15 yd.
   *Evidence:* all four kills; the last pulse of a cloud buffs everyone in it, so 19 takers from 6 charges is possible (boss doc, Traps).
   *Gain:* today's clouds would give 61% if each reached only its own group and 83% if each reached everyone. At 70%: 630 more bot-seconds at
   about 7K each, 4.4M, **about 17 s** (**Estimate**); the boss doc's older sizing for a 20 yd reach comes to about 10 s.
   *Confidence:* high that it is the main gap, medium on the size. *Risk:* more icicle hits (the boss doc measured 177K to 222K damage for a tighter raid) and
   ranged inside 12 yd pull him at 110% threat. *Code:* `HodirStands.cpp`, `HodirStorm.cpp:165-250`, `HodirCommon.h:80-81`.
   *Test must show:* Storm Power on dealers 65% or more, no more than one extra death in 10 pulls. *Back out* if ranged deaths to him or to icicles rise.
   **The user kept 15 yd over 20 for this reach**, with the raid spread as now, so it needs their go.
2. **First wave only: melee and area spells on the ice too, in the order mage, shaman, druid, then everyone back.** No buff is up yet, so damage
   on him is worth least then (7-8K a bot-second against 16K later).
   *Evidence:* all four kills. *Gain:* our raid deals 0.79M by +13 s and six blocks need 0.66M, so mages, shamans and druids could be free by about
   +12 s. Costs about 0.45M on him; gives back about 70 ranged bot-seconds on ice (1.1M), Storm Power 6 s and Starlight 14 s earlier, the
   fire 2 s earlier (about 1M): net 1.5M, **5-7 s** (**Estimate**). *Confidence:* medium-high.
   *Risk:* melee run back to him, but the blocks stand between the door and him. *Code:* `HodirTargets.cpp:133-262`, the area hold above.
   *Test must show:* druids free by +15 s, first Starlight by +26 s, health at 1:00 below 64% (now 67.5%).
   *Back out* if health at 1:00 is not lower. The boss doc keeps melee off ice because of a 21 yd round trip, measured mid-fight, not at the pull.
3. **After a freeze, leave blocks far from the raid to the freed mage.** *Evidence:* `fusion`, `egor`. *Gain:* small and unsure: a shaman's cloud and a
   first mage's fire repay their ice about three times over, so only far druid and second mage blocks are candidates, 1-3 s
   (**Estimate**). *Confidence:* low. Only after 1, which also brings the blocks closer (now a median 18.5 yd from him).

With 1 at its lower size and 2, a typical kill is about 2:30, and four of the five misses would have kept the cache (they missed by 2, 4, 6, 14 and 24 s).

## Not worth copying

- **Bloodlust at +30 to +42 s.** Moved from +20 to +30 s it would run past our landing at +58 s; the gain comes to about 0.5 s (**Estimate**).
- **The whole raid at his feet, as in `egor`.** It worked there with two deaths, both warlocks (`egor-hodir-0224`), but inside about 10 yd our ranged pull
  him at 110% of the tank's threat instead of 130%, and three warlocks died that way in earlier test pulls (boss doc, Still open).
- **A carrier who runs to each player.** Ours stands still and the raid comes; an earlier lap did worse (boss doc, Traps).

## Questions for the user

1. **May the ranged stand together close to Hodir, about 13 yards out, instead of spreading between 15 and 35 yards?** Then one Storm Cloud, the
   buff that more than doubles critical damage, can reach the whole raid. Today half the damage dealers have it at any moment. You once
   kept the pick-up distance at 15 yards rather than 20; that was with the raid spread out. The price is some more icicle damage.
   *Recommendation: yes.* It is the largest gain found here, roughly 10 to 17 seconds.
2. **May the melee help break the ice blocks in the first 12 seconds?** Every raid studied does it. Our Bloodlust would then run with
   Starlight up. It costs a little damage on Hodir at the pull. *Recommendation: yes, only for the first eight blocks.*

## Not established

- Storm Power across a whole video raid: only two players' buffs can be read. Deaths in `suffer`, `fusion` and `hpal-wk1` were not counted.
- The five faster kills (`fati-enh`, `starkadal`, `nota-hpal` and others) were used for times only.
- Our test pulls start 46 yd from the ice, so the raid deals nothing for 5 s. The user kept that start on purpose. In a real raid, bots
  waiting beside the blocks would gain about 4 s without any change.
- Side finding: in `603_453` two melee and a tank never moved or got a target and died to Biting Cold at 0:28-0:32. That looks like a fault
  in the test start, not in the tactics.
