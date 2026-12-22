# Freya with all three Elders alive: seven recorded 25-man kills against ours

Research only. Times like `4:42` are time in the saved video file; "fight" times count from the engage. **Inference** marks what
a frame or trace doesn't show directly, **Estimate** a figure derived from others.

- **Frames:** `build-toc-wt/_guides-uld/img/video/freya/<id>-MMSS.jpg` in the server repo.
- **Ours:** all 30 pulls of the newest build that has her, `bin` 1797766558000 (2026-12-20), traces `603_321` to `603_351`
  `_elder-stonebark_*` (no 324), plus the chronicle combat log of each pull. All 30 read "3 of 3 Elders".
- **Code** is under `src/Ai/Raid/Uld/Freya/`; "boss doc" is `docs/raids/ulduar/freya.md`; "core" is `boss_freya.cpp`.

## TLDR

1. **30 kills of 30, median 6:17, one death a pull.** With health evened out that is about 5:33 (Estimate), level with the best
   early-gear kill (`hpal-wk1`, 5:26). Only raids in late gear are clearly faster.
2. **Three guilds don't kill the last wave first: they burn Freya while an Ancient Conservator is still alive on top of her.**
   One of them (`fati-enh`) does less damage than we do. For us it pays with **one wave left (25 stacks)**: about 35 s in a pull
   whose sixth wave is a Conservator (12 of our 30), so ~14 s on average.
3. **Stopping earlier doesn't pay for us.** It breaks even near 75-80 stacks, but below that two waves would live at once, which
   no video shows. At 100 stacks (`starkadal`) we would need about 200 s; that raid does ~240K/s, ours 134K/s.
4. **Lasher waves are our weakest part:** 43 s each and 27 of our 51 deaths. The videos kill all ten together from one pile and
   walk off before they blow, in 16-28 s. Up to ~20 s a pull, but it touches choices the user already made.
5. Trio, gaps between waves, Gifts, Iron Roots, Ground Tremor, Unstable Energy: nothing to copy, ours is as good or better.

## Where the time goes

**Health.** Growth of Nature (62716) gives +20% per living Elder to Freya and every add. The trace's max health and the boss doc's
per-stack figures miss it. Real health here: Freya **8.70M**, Conservator 4.93M, ten lashers 5.22M, trio 5.08M. Classic: Freya 7.95M,
Snaplasher 1.86M against our 2.18M (`fusion-freya` at 7:00, 875K = 47%), so adds ×1.17. Warmane: Freya ~6.4M.

| Seconds | opening | lashers ×2 | trio ×2 | Conservator ×2 | gaps | last phase | total |
|---|---|---|---|---|---|---|---|
| `starkadal` (late gear) | 10 | ~16 (one) | ~24 (one) | never killed | | burn 28:34-29:24 | 129 |
| `nota-hpal` (best gear) | ~8 | ~16 + ~23 | ~20 + 17 | ~24 + ~20 | ~50 | 18 | 198 |
| `hpal-wk1-freya` (early gear) | ~11 | ~26 + 28 | ~37 + 33 | ~39 + 35 | ~47 | 69 | 326 |
| **ours, median of 30** | **10** | **43.3 each** | **35.6 each** | **41.5 each** | **46.5** | **78** | **377** |

`fati-enh` 281, `konyg-freya` 348, `harmony-dk` ~394, `fusion-freya` 412, `egor-freya` 504 (the 3.3.5 kills are `harmony-dk` and
`egor`: we beat both). Medians don't add up exactly.

- **Health-adjusted (Estimate):** our waves and last phase carry 39.2M, a Classic kill ~34M. 319 s × 34/39.2 + 56 s = **5:33**.
- **Our rate:** 141K/s on trios, 123K/s on lashers, 119K/s on Conservators (134K/s once settled), 122K/s in the last phase.
- **Last phase, health removed per second:** ours 112K, `hpal-wk1` 115K, `konyg` ~82K (4:40-6:11), `fusion` ~79K (7:24-8:48).
- **Our slow pulls:** `603_335` (477 s, three lasher deaths in wave two), `603_337` (477 s, a trio took 84 s with a revive),
  `603_339` (450 s), `603_321` (426 s, two Gifts lived).
- **Our 51 deaths:** lasher waves 27, trio 9, last phase 8, Conservator 7. Causes: Flame Lash 14, lasher melee 12, Nature Bomb 8.

## What the raids do

**Burning her with stacks up.** Always with a Conservator as the living wave, standing on Freya, one pile, spores beside it.
- `fati-enh`: five waves cleared, sixth is the Conservator. Stack icon reads 25 throughout (`-3215`, `-3300`, `-3330`), Freya 99.9% at
  32:02 and dead at 33:33: **~91 s**. Tooltips show 19 raiders on Freya and one or two on the Conservator, which dies slowly to cleave
  (2.1M left at 32:40, 0.58M at 33:20). Bloodlust 31:52-32:04, at the start of the burn.
- `starkadal`: two waves cleared, then the third (Conservator) ignored. 100 stacks for the whole burn, 7.57M to 0.1M in 47 s (`-2842`,
  `-2904`, `-2923`). Raid ~240K/s under Bloodlust (Estimate: net loss plus the script's heal).
- `nota-hpal`: six waves cleared, the sixth (Conservator, ~26:27) **on top of Freya**: it falls from 99% to 8% in 18 s while she goes
  from 85% to 60% (`-2632`, `-2645`). Dead at 27:05 (`-2700`). *This corrects SOURCES, which says it never cleared the stacks.*
- `hpal-wk1`, `konyg`, `fusion`, `egor` clear all six. **Count: 3 of 7 kills, three guilds.**

**Lashers.** `nota-hpal` 24:00-24:13: whole raid on the pack, a "Lowest Lasher" bar on screen; at 14% everyone walks off, novas hold the
pack, ranged area damage finishes it (`-2406`, `-2408`, `-2410`, `-2412`); again at 26:09 (`-2613`, `-2616`). All ten die within 8 s.
`hpal-wk1` 4:22-4:37 the same (`-0422`, `-0428`, `-0431`, `-0437`; same guild). `starkadal` stands off a held pack (`-2738`, `-2741`).
`egor` keeps the pack on Freya, ~28 s (`-0130` to `-0142`). **Count: 4 kills, three guilds.**

**Conservator and trio.** Both are fought on top of Freya, so every cleave also hits her (`nota-hpal-2445`, `-2508`, `-2552`, `starkadal-2806`).

**Last phase.** `hpal-wk1` stands in one group, so the bombs land together and one step clears them (`-0530`, `-0532`, `-0536`, `-0540`). `fusion`
and `konyg` have a loose group beside her (`fusion-freya-0848`, `konyg-freya-0606`).

**Ground Tremor.** `nota-hpal` has a list on screen giving each Tremor a paladin cooldown (`-2412`). `hpal-wk1` loses two raiders to it (0:28, 3:29).

## Video against ours

| Topic | Video | Ours | Gap |
|---|---|---|---|
| Sixth wave Conservator | Freya burned from its spawn (3 of 7) | Killed first; sixth spawn to kill 124 s (97-191) | ~35 s |
| Bloodlust | At the start of the burn, stacks up | Only when the stacks are gone or she is at 25% (`Shared/UldSharedMultipliers.cpp:262-268`) | Blocks the burn |
| Conservator's place | On Freya | Median 18.9 yd from her, on its nearest spore (`Classes/FreyaActions.cpp:611`, `Jobs/FreyaSpores.cpp:25`) | No shared cleave |
| Lasher kill | One pile, all ten within ~8 s | First dies at +15 s, last at +43.6 s; ranged 26 yd back | ~10 s a wave |
| Leaving the blast | Whole raid at ~14% | Each bot alone, near a lasher under 15% (`Classes/FreyaActions.cpp:1103`, `Jobs/FreyaCommon.h:157`) | Pack never ripe together |
| Trio | Revive caught | First to last death median 2.2 s, max 8.7 s of 11; 59 of 60 waves | None |
| Between waves | 5 s, 16 s after a trio | 5.2 s, 16.3 s: the script's minimum | None |
| Eonar's Gift | Dies; `egor` missed one (Inference) | 6.75 s median, 234 of 246 killed | 12 lived |
| Damage on Freya during waves | Cleave | 20% of wave damage, all cleave and running DoTs, no direct casts | None |
| Healing cut on Freya | Not readable | Mortal Strike or Aimed Shot and Shadow Embrace in all 30 | None |

## Can we burn her with stacks up?

- **Script:** nothing stops her dying at any stack count (core `:300`). Touch of Eonar heals 24,000 a second, +8% per stack (`:505-506`):
  72K/s at 25 stacks, 216K/s at 100. Our healing cuts bring that to ×0.46. Checked against the ticks in our logs.
- **Our core differs from Classic, in our favour:** 60 s after the sixth wave spawns the script removes the stacks even if that wave lives
  (`:614-622`), and bombs start 5 s later. In `fati-enh` the 25 stacks stay for over 90 s.
- **Estimate**, from 134K/s, 168K/s for 40 s of Bloodlust, healing ×0.46, 100% to dead:

| Stacks left | 25 | 50 | 75 | 100 | 125+ |
|---|---|---|---|---|---|
| Burn | 72 s | 91 s | 125 s | 200 s | never |
| Clearing the rest instead | 128 s | 178 s | 228 s | 278 s | |

Read alone, the table says "stop earlier". It isn't usable below 25: the next wave comes after 60 s at the latest, so from 50 stacks up a second
wave joins the first, and with 20% less damage 75 stacks takes over 200 s. No video raid with our damage burns above 25.

## Proposals, ranked

**1. When the sixth wave is a Conservator, burn Freya from its spawn.** Bloodlust and cooldowns go then. The add tank and main tank bring
both onto one spore; single target on Freya, cleave on both; Gifts stay first.
- **Evidence:** three guilds, and `fati-enh` at 126K/s on Vezax against our 136K/s.
- **Gain (Estimate):** `fati-enh`'s 91 s on our health and damage is ~88 s, against 124 s now: **~35 s** (25-50), in 40% of our pulls (one in three
  in the long run), so ~14 s on average. Leaving the wave alive costs at most 1.3M of healing; killing it costs 4.93M of damage.
- **Confidence:** medium-high for the Conservator, low for lashers or a trio (no footage), so leave those alone for now.
- **Risk:** its Grip silences and pacifies all who aren't within 6 yd of a spore; spores last 22 s and land 20 yd from it, so both bosses must
  move to a new one two or three times. A Gift that lives heals her by 60% or more. The Conservator lives twice as long.
- **Code:** the Bloodlust gate, `ParkConservator`, the main tank's anchor and leash, the target order in `Jobs/FreyaTargets.cpp`. If moving her
  proves hard, ranged on Freya and melee on the Conservator is a smaller first step. Any fixed spot needs `navprobe`.
- **A window must show:** Freya under ~45% when the stacks go, and sixth spawn to kill at least 20 s shorter. Back out if not, or if deaths rise.

**2. Lasher waves in one pile, then the whole raid walks 20-25 yd off when the lowest reaches ~15%.** Novas and Frost Traps hold the pack,
ranged area damage finishes it.
- **Gain (Estimate):** 5.22M at 160K/s is 33 s against 43 s: ~10 s a wave, **~20 s a pull**, and part of the 27 deaths. **Confidence:** medium-low.
- **Risk:** bots reach each other slowly, and lashers drop threat every 10 s. A raid still in the pile takes ten blasts of ~6.4K.
- **Boss doc:** spreading past the blast was tried and dropped, and so was walking the back line off a submerged pack (the user's choice). This is a third
  move, but it pulls the ranged into the pack, so it needs the user's go. "Nothing intercepts a fresh pack" is listed there as open.
- **A window must show:** last lasher dead by ~+34 s and fewer lasher deaths. Back out if first-wave deaths rise.

**3. Fewer Gifts that live.** 12 of 246, in 10 pulls, eight in or just before a lasher wave; five still had 45-92% health. Each costs 15-25 s in its pull,
**~5-8 s on average** (Estimate). Low risk; the cause of each late start still has to be read from the traces.

**4. One group in the last phase.** Seen in one kill, which loses no more health per second than we do (115K against 112K, without Bloodlust). Low confidence.

## Not worth copying

- **`starkadal`'s burn at 100 stacks:** about 200 s for us, and never if damage drops by a fifth.
- **Fighting trio and lashers on Freya for the cleave:** before the last phase all of it is healed; she is at 99.9% (median) when the stacks go.
- **Bloodlust during the waves** (`hpal-wk1`, `fusion`, `egor`; read in SOURCES): the three burns keep it for Freya, and so do we.

## Questions for the user

1. **May the bots start the final burn while the last add wave is still alive?** Today they kill all six waves, then use Bloodlust on Freya. When the
   last wave is the single big tree (the Ancient Conservator), three recorded guilds leave it standing next to her and kill her first. It should save about
   35 s in those pulls. The price is a longer time under the tree's silence, so bots must stay close to the healing mushrooms.
   *Recommendation: yes, for the tree only.*
2. **May the whole raid stand on the pack of ten Detonating Lashers and walk away together just before they explode?** Today ranged bots stay about 26 yd
   back and each bot dodges on its own. You earlier dropped a version where the back line walked away from the pack as it spawned; this is the opposite order: in
   first, out at about 15% health. *Recommendation: yes, but in its own test window after question 1.*

## Not established

- Burning with a trio or lashers alive; how our raid copes with a Conservator alive for 60-90 s.
- How the raids stay sheltered from the Grip: spores are next to the pile in all three burns (Inference that they walk to them).
- `harmony-dk` wasn't studied beyond SOURCES; `konyg` and `fusion` only for the last phase; earlier waves of `fati-enh` and `starkadal` are roughly timed.
- Distances in videos are read off cameras, not measured.
