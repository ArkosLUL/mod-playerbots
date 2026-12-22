# Razorscale, Ignis, Kologarn, Auriaya: recorded 25-man kills against ours

Research only. Video times like `12:33` are time in the saved file. **Inference** marks what a frame or trace doesn't show directly,
**Estimate** a figure derived from others.

- **Frames:** `build-toc-wt/_guides-uld/img/video/<boss>/<id>-MMSS.jpg` in the server repo, older ones under `video/_index/`.
- **Ours:** 30 pulls of each boss on the newest build, `bin` 1797766558000 (2026-12-20), all 25-man: traces `603_*_razorscale_17977716xx-17xx`,
  `_ignis-the-furnace-master_17977724xx-28xx`, `_kologarn_17977705xx-07xx`, `_auriaya_17977720xx-23xx`. Damage by target comes from the
  Chronicle logs of the same pulls.
- **Health:** ours is 1.3 times theirs, except Ignis (Classic 23.43M, Warmane 19.52M, ours 25.38M). "Scaled" is a video's time times that ratio.
- **Code** paths are under `src/Ai/Raid/Uld/`; "core" is `src/server/scripts/Northrend/Ulduar/Ulduar/` in the server repo.
- `harmony-dk` is the comparison that counts most: 3.3.5 server, Naxxramas and early Ulduar gear. `starkadal`, `fati-enh`, `nota-hpal` are best in slot.

## TLDR

1. **Razorscale is the outlier: 6:31 against 3:54-4:14 for raids in similar gear.** All six recorded raids need her on the ground once. We need
   two landings, three in 3 of 30 pulls, and each extra one costs a 140 s air phase.
2. **The main cause is a bug of ours.** While she is chained, most ranged bots walk back and forth instead of casting and do half their damage:
   their gathering circle lies on top of her, and the generic "too close" step walks them out of it again.
3. **Auriaya: a second bug costs whole pulls.** When the off-tank dies early and one Sentry loses its target, the raid waits for that Sentry
   and does nothing for minutes: the only wipe of the 30 and the slowest kill (5:11 against a median 3:08).
4. **Auriaya: nobody else switches to the Feral Defender.** We do, three times a kill, for about 20 s of lost boss damage.
5. **Kologarn and Ignis are in line with raids in similar gear.** Kologarn has about 14 s in two target choices, Ignis nothing worth building.

## Where the time goes

| Boss | Ours: kills, median (range), deaths in 30 pulls | Similar gear, scaled | Best in slot, scaled |
|---|---|---|---|
| Razorscale | 30/30, **6:31** (6:20-9:35), 11 | fusion 3:54, harmony 4:12, hpal 4:14 | fati 3:42, starkadal 3:46 |
| Ignis | 30/30, **2:41** (2:31-2:56), 7 | fusion 2:31, hpal 2:42, harmony 3:19 | starkadal 2:09, fati 2:15 |
| Kologarn | 30/30, **2:23** (2:13-2:35), 4 | fusion 1:49, hpal 2:07, harmony 2:23 | nota 1:09, starkadal 1:13, fati 1:19 |
| Auriaya | 29/30, **3:08** (2:58-5:11), 1 wipe | fusion 2:43, harmony 2:46, hpal 2:49 | starkadal 1:43, fati 1:54 |

Scaling Razorscale's whole time overstates theirs: her air phase doesn't depend on health.

**Razorscale, phase by phase** (medians; video: `harmony-dk`, `fusion-a`, `hpal-wk1`, `fati-enh`):

| Phase | Ours | Video |
|---|---|---|
| First air phase | 117-134 s | ~113 s |
| Chained, first landing | 46 s, 100% to 68-81% | ~43 s, to 50% or below: **she never flies again** |
| Second air phase | 138-147 s, 1-2% from damage over time | none |
| Second landing | passes 50% after ~35 s, dead after ~80 s | - |
| Third landing (3 of 30: `603_1025`, `1026`, `1030`) | she took off at 50-54%; kills of 9:12-9:35 | - |
| Raid damage while chained | ~100K/s, first 12 s 0.6M | 193-264K/s with Bloodlust, first 12 s ~1.9M |

Against `fati-enh` we lose ~220 s: ~141 the second air phase, ~49 lower damage on the ground, ~19 health, ~9 a later landing (Estimate).

**What decides how often she takes off** (`boss_razorscale.cpp`): the fourth harpoon lands her (`:365`, `:420`), always at (585.40, −173.54)
(`:190`), stunned. Flame Breath comes 30.8 s later (`:433`), Wing Buffet 3.2 s after that (`:614`), and she flies 4 s later (`:631`). Only a hit
that takes her below 50% **while she is chained** keeps her down (`:472`). There is no limit on the number of flights. In the air she is over
65 yd up, so nothing reaches her. The turrets take the engineers a fixed time; no engineer died in the four logs checked.

## What the raids do

### Razorscale

- **One landing, 6 of 6 kills**, Bloodlust as she lands in the 5 that can be read: `fusion-a-1233`, `harmony-dk-8210`, `hpal-wk1-0940`,
  `fati-enh-0714`; `starkadal` at ~6:49. In `nota-hpal` the moment can't be read.
- **They wait at her landing spot.** `hpal-wk1-0916`: every add dead, the raid in one group, "Last turret ready". `harmony-dk-8146`,
  `nota-hpal-0344`, `starkadal-0646`: the adds are held and killed on the spot she lands on. `fusion-a-1230`: melee on her at 99%.
- `harmony-dk`, the weakest raid, takes her from 100% to 50.5% in ~34 s at 193K/s.

### Auriaya

- **The raid stays on Auriaya; the Feral Defender dies to splash**, 3 of 3 kills long enough to show it. `harmony-dk-9448` to `-9512`: 78% to 4% in
  24 s, about 33 s a life, while Auriaya drops 46% to 27%, 134K/s against 131K/s over the whole kill. `hpal-wk1-2058`: Defender 12%, Auriaya
  26%; `-2102`: "down (8 lives remaining)", its only death in that kill. `fusion-b-0524`, `-0541`: 61% then 34%, hitting the recording tank.
- `starkadal` and `fati-enh` kill her 19-25 s after it appears and ignore it.
- **One spot for the whole fight** in `harmony-dk` and `starkadal-2226`; `hpal-wk1` steps aside once, for its only pool.
- Sentinel Blast is interrupted: `fusion-b-0524`, the chat in `hpal-wk1-2058`.

### Kologarn

- **The second Rubble wave is left to a tank and splash**, 3 of 3 readable kills: `fusion-b-0147` (five at 3-45%),
  `harmony-dk-2052`, `nota-hpal-1257` (five at 99%, held by ghouls).
- **The left arm dies seconds before the body** in 2 of 3: `nota-hpal-1257` has it at 9.7% with the body at 28% and 8 s to go, `fusion-b-0147` at
  20%. Its death takes 15% of Classic health off the body. They hit both at once; whether anyone switches to it on purpose isn't visible.

### Ignis

- **Constructs are never destroyed**, 3 of 3 watched: they pile up on the tank who holds Ignis. `fusion-a-0932` four alive at 81-98% and all
  hitting him, `starkadal-0534` three, `harmony-dk-8953` at least two.

## Video against ours

| Topic | Video | Ours | Gap |
|---|---|---|---|
| Razorscale: ranged while she is chained | stand and cast | circle of 12 yd round the arena centre (`Razorscale/Jobs/RazorscaleCommon.h:80`), 2.6 yd from where she lies; `flee` walks out inside 13.5 yd (`src/Ai/Base/Trigger/RangeTriggers.cpp:14`) | 195 of 287 bot-landings move 60%+ of the time: 3.8K dps against 8.1K for those who stand |
| Razorscale: her own landing branch | - | expects (588, −166) within 2 yd (`RazorscaleCommon.h:73`, `RazorscalePositions.cpp:28`); the core lands her 7.9 yd away | the branch never runs |
| Razorscale: Bloodlust | at the first landing | only once she stays down (`Shared/UldSharedMultipliers.cpp:239`) | the deciding 43 s run without it |
| Razorscale: raid at landing | on her spot, adds dead or held there | melee 37 yd away, ranged 33, tanks 37; 4-5 adds alive | ~0.7-1.3M per landing |
| Auriaya: Defender | splash only | everybody on it when no Sentry is left (`Auriaya/Jobs/AuriayaTargets.cpp:28`), melee within 15 yd (`AuriayaCommon.h:48`) | 11 s a life, 3 lives; boss damage 67K/s against 154K/s, ~20 s a kill |
| Auriaya: Sentry without a target | - | all damage dealers wait while one within 30 yd is out of combat and an off-tank lives (`AuriayaTargets.cpp:33`, `:46`) | 1 wipe, 1 kill +120 s |
| Kologarn: Rubble | off-tank and splash | every ranged dealer, both waves (`Kologarn/Jobs/KologarnTargets.cpp:22`) | ~18 s off the body in wave two, ~8 s a kill |
| Kologarn: left arm | finishing blow | never targeted; takes 2.07M of 2.99M from cleave and lives | ~6 s |
| Ignis: constructs | ignored | two tanks run the fire-and-water loop, ranged break them | 0.91M, at most ~6 s |

## Proposals, ranked

1. **Razorscale: ranged stand still while she is chained.** Fix the landing spot to the core's (585.40, −173.54) and use it at every landing, since
   she always comes down there. Slots at least 14.5 yd from her, outside the breath cone, checked with `navprobe`.
   *Evidence:* `603_1007` at 135-146 s, a warlock changes direction every ~0.6 s and casts nothing; 158 of the 195 moving bots are the `flee`
   against `razorscale grounded`, 24 the breath sidestep against it. The boss doc's open points name the breath half and the dead branch.
   *Gain (Estimate):* +31K/s for ~28 s = ~0.88M a landing, ~10-12 s a kill, plus the third landings (3 of 30 × ~165 s = ~16 s on average).
   *Risk:* low; slots behind her must stay in healing range. *Window must show:* ranged moving under 30% of the first landing, over 7K dps
   each, no third landing. *Back out* if ranged deaths to fire or adds rise.
2. **Auriaya: don't let one idle Sentry stop the raid.** Let the wait hold only until the first Sentry is engaged, or for ~10 s after the pull.
   *Evidence:* `603_1077` (the 5:11 kill) and `603_1084` (the wipe): the off-tank dies at 14 s, is revived, and one Sentry stays at full health
   without a target. The raid drops its targets and does nothing at 15-80 s and 100-168 s, in the wipe for most of the first 220 s. There
   nobody interrupts Sentinel Blast at 202 s, and its third tick kills nine. Why the off-tank doesn't taunt the idle Sentry (probe
   `auriaya.sentry` says `none`) is not established.
   *Why he dies:* he is a bear out of form. In both pulls he casts Nature's Grasp (53312) at ~13.1 s, two Sentries hit him for 19-26K each
   within 2 ms at ~14.1 s, and Dire Bear Form (9634) comes at 15-16 s. Of 20 pulls with a bear off-tank, Nature's Grasp came before the shift in 4
   (`603_1077`, `603_1084`, `603_1090`, `603_1094`): his first hits there were 19-26K and he died in two. In the other 16 he shifted first
   (12.3-13.3 s) and his first hit was 12-17K. The shared druid strategy ranks Nature's Grasp at 39 on `being attacked` (`GenericDruidStrategy.cpp`), the shift at 28
   (`BearDruidStrategy.cpp`). His defensives (Barkskin, Survival Instincts) come only after the first hits.
   *The user chose to fix this instead of the wait* (2026-12-23, see the PLAN).
   *Gain:* 1 wipe and 120 s in 30 pulls. *Risk:* low, the wait keeps its job at the pull. *Window must show:* no stretch over 10 s with the raid
   idle. The boss doc's "healed through" for Sentinel Blast is wrong too: three ticks in a row kill (5.8K, 11.6K, 17.5K).
3. **Razorscale: raid on her spot when the fourth harpoon fires.** Bots fire it themselves (`Classes/RazorscaleActions.cpp:311`), so they can hold
   it until the adds are dead or on a tank near the landing spot, for at most ~10 s.
   *Gain (Estimate):* 0.7-1.3M per landing, ~5-9 s, and it is needed for 4. *Risk:* medium, adds keep coming while they wait.
   *Window must show:* median distance to her under 15 yd at landing. *Back out* if the first landing comes over 10 s later.
4. **Razorscale: Bloodlust at the first landing, to keep her down.** Only after 1 and 3 have passed a window.
   *Arithmetic (Estimate):* she must lose 8.16M in ~43 s. First 12 s 1.3-1.9M, then ~31 s at 215K/s (our own rate with Bloodlust is 200-232K/s) =
   6.7M: 8.0-8.6M, so **it can go either way.** If it works, no second air phase: ~3:45 instead of 6:31. If it misses, she lands the second
   time with a few percent to go to 50% and the kill takes about as long as today.
   *Risk:* Flame Buffet runs from the first landing on, without Bloodlust at the end. *Window must show:* she stays down in at least half the
   pulls, no kill over 6:45. *Back out* below that.
5. **Auriaya: nobody switches to the Defender.** Kill order Sentries, then Auriaya. *Gain (Estimate):* ~15-20 s, one or two pools instead of
   three, so fewer tank walks. *Risk:* medium: it lives two to three times as long, and its hits are at their strongest with all lives left (+50% per
   life, `64455`, 8 stacks); it did 142K a pull and one kill in 29. Killing it once only takes +400% to +350%.
   *Window must show:* on-boss share over 80% after the Sentries, Defender deaths under 4 in 30 pulls. *Back out* above that.
6. **Kologarn: ranged ignore the second Rubble wave.** It spawns at ~100 s, the kill is at ~143 s. *Gain (Estimate):* ~10 ranged at 8K for ~18 s =
   1.4M, ~8 s. Keep the first wave, which would otherwise live 100 s. *Risk:* low to medium, Stone Nova on the off-tank, who holds all five.
   *Back out* if off-tank deaths appear (4 deaths in 30 pulls now).
7. **Kologarn: kill the left arm as the last blow**, once the body has no more than the 2.3M its death deals. The arm then has ~1.2M left, so
   it saves ~1.1M, ~6 s (Estimate). *Risk:* with both arms down over 5 s he casts Stone Shout (`boss_kologarn.cpp:293`), so the arm must
   not die early. `docs/raids/ulduar/kologarn.md` lists the left arm as deliberately not focused; the footage adds this one use.

## What we already do right

- Bloodlust at the pull on Kologarn and within 4 s on Ignis; on Auriaya 2-18 s in. Same as the videos.
- Kologarn: right arm first, taunt swap, beam run, ~39 yd out; ranged cast 80-88% of the time.
- Ignis: he is on a tank 92.9% of the time and ranged cast 77-88%. We are faster than `harmony-dk`.
- Auriaya: Sentries dead by 33 s, Sonic Screech shared, and in the 29 kills no Sentinel Blast got past its second tick.
- Razorscale: turrets as fast as in the videos; ground damage with Bloodlust (200-232K/s) matches raids in similar gear.

## Not worth copying

- **Ignoring Ignis' constructs.** At most ~6 s, and every living one makes him hit harder, and he already causes our few deaths.
- **Killing Kologarn's arms in turn** (`harmony-dk`: right, left, right). Our boss-side arms have 1.3 times the health but still give 2.3M, so an
  arm costs 0.7M more than it returns; the kill took the same scaled time as ours.
- **Starting Razorscale while Ignis lives** (`nota-hpal`): needs a split raid.
- **Tanking Auriaya in one spot by plan.** It follows from having one pool, so 5 brings it.

## Questions for the user

1. **Razorscale: may the raid use Bloodlust the first time she is pulled down?** Today it waits until she stays on the ground for good. All
   recorded raids use it at the first pull-down and finish her without a second flight. For us it could save over two and a half minutes, but
   by my figures it works only about half the time. *Recommendation:* yes, after the walking bug is fixed and tested on its own.
2. **Auriaya: may the raid stop attacking the Feral Defender?** The recorded raids stay on Auriaya and let area damage kill the cat. We would gain
   15-20 s, but it would jump on people for longer. *Recommendation:* yes, in one test window, with the limit in proposal 5.
3. **Kologarn: may the raid kill the left arm at the very end?** The boss doc rules out focusing it because losing both arms makes him cast Stone
   Shout. Here its death would be the killing blow. It saves about 6 s. *Recommendation:* skip it for now, and take the Rubble change (~8 s) first.

## Not established

- How long a ready harpoon waits before a bot fires it: the shots don't show in the traces.
- `nota-hpal`: its Bloodlust on Razorscale, and its Ignis and Auriaya kills, where the camera is elsewhere.
- 10-man: not looked at.
