# Yogg-Saron 25 with no Keeper: how recorded raids live through phase 3

Research only, nothing built. Ten kills and one guide, read frame by frame from the start of phase 3. It builds on
[December's speed kill study](../../ulduar-speedrun-study/facts/yogg-saron.md) and corrects three of its statements (marked **Corrects December**).

- Times like `4:56` are time in the saved video; `+100 s` counts from the start of phase 3. **Inference** marks what a frame doesn't show
  directly, **Estimate** a figure derived from others.
- **Frames:** `build-toc-wt/_guides-uld/img/video/yogg-saron/` in the server repo. `fryberg 0727` is `yogg0-fryberg-0727.jpg`; the `nota-hpal`,
  `fati-enh`, `starkadal` and `guide-yogg0` files have no `yogg0-`. Times without backticks were read in the video, no frame is kept.
- **Code** is under `src/Ai/Raid/Uld/YoggSaron/`; "boss doc" is `docs/raids/ulduar/yogg-saron.md`. **Ours** is the 30 pulls of 2026-12-20 (`bin`
  1797763002000, Freya only).

## TLDR

1. **Their tanks don't live longer than ours.** The first tank dies at +93 to +126 s in seven of ten kills (ours about +160 to +200 s). They win
   because Yogg dies 5 to 23 s after that. The rest of the raid is what they keep alive in those seconds.
2. **Nearly every raid takes the healed pile off the raid at the end**, for 8 to 30 s, by one of three means. Six raids and the guide use at least one:
   - **the tank runs away with the whole pile**, to the far wall or round Yogg (`fryberg`, `kamikaze`, `skimmynz`, `celyss`, `horizon`, guide);
   - **Army of the Dead holds it** (`fryberg`, `starkadal`);
   - **an immune druid taunts all of it**: Hand of Protection, then Challenging Roar (`celyss`, guide).
3. **Army of the Dead buys a few seconds on our server, not 40.** In `fryberg` the ghouls hold a pile at 92-99% for the last 11 s after the only tank died.
   Ours have 9,419 health (median of 480, 2026-12-20 pulls) and a Guardian at 70% or more hits a non-tank for 29-43K, so each swing kills one. The 40 s our
   ghouls once held (windows 51 and 52) were against mostly low Guardians, which hit for ~2K.
4. **Hand of Protection plus an area taunt is the best fit for our bots.** We never tried it, and it costs no damage worth naming. It bought 11 s without a hit on a tank. In our 30 pulls 2 or 3 of the 3
   paladins had it ready 25 s before the end, and both damage warriors had Challenging Shout.
5. **Failed beacons are normal in these kills.** In at least six of ten the heal reaches most of the pile. What saves the tank is cover without a gap for the
   next 20 to 40 s: under cover he stays near 100% with 6 to 8 full Guardians on him, and under a full pile he dies within 6 s of its end.
6. **Three healers in every kill whose healers could be read, two of them usually holy paladins.** No kill shows a fourth.

## 1. Timelines

"Guardians" are health percentages read on name plates; a plate can be hidden, so counts are minimums. Bloodlust times come from the buff's or
Sated's timer.

### The ten kills side by side

| Kill | Tanks | Healers | Bloodlust, at Yogg | Heals seen | First tank dead | Kill | After the last heal |
|---|---|---|---|---|---|---|---|
| `nota-hpal` | 1 warrior | holy paladin, discipline, shaman | not read | 45:15 | none | +71 s | 22 s |
| `eternity` (3.3.5, later gear) | warrior, bear | not read | not read | 6:32 | none | +87 s | 31 s |
| `ellev` | 1 paladin | discipline, shaman, holy paladin | 4:12, 26% | 4:48 | 5:26, +93 s | +98 s | 43 s |
| `kamikaze` | 1 paladin | priest, 2 holy paladins | 6:10, 24% | 6:38, 7:24 | none | +107 s | 7 s |
| `fati-enh` | 2 paladins | not read | not read | 52:40, 53:24 | 53:21, +101 s | +114 s | 10 s |
| `fryberg` | 1 paladin | 2 priests, 2 paladins (roles not all read) | 5:58, 25.5% | 6:30, 7:16 | 7:26, +112 s | +123 s | 21 s |
| `starkadal` | 1 paladin | discipline, 2 holy paladins | not read | 48:23, 49:12 | 49:18, +112 s | +127 s | 21 s |
| `skimmynz` | 1 paladin | 2 holy paladins, priest | 6:25, 26% | 6:51, 7:41 | 7:50, +113 s | +128 s | 25 s |
| `celyss` | paladin, death knight | 2 holy paladins, priest | 6:10, 29% | 6:51, 7:38 | 8:01, +126 s | +133 s | 30 s |
| `horizon` | paladin, blood death knight | 2 holy paladins, priest | 6:39, 23% | 6:57, 7:42 | 8:04, +123 s | +146 s | 45 s |

`fryberg` has four names in healer classes; two tank-range paladins and two priests are in the raid list and I could not read who heals.

### `celyss`, 5:55 to 8:08 (filmed by the paladin tank)

| Time | Yogg | Guardians | Tank | What happens |
|---|---|---|---|---|
| 5:56-6:26 | 30-25% | 1, then 3 at 51-89% | 100% | Bloodlust 6:10, roar 6:26 |
| 6:41 | 21% | 5: 54, 53, 8... | 100% | beacon 1 marks three; druid and two hunters take them |
| 7:04-7:12 | 16-14% | 6, three at 90-99% | 100, 57, 53% | unhealed swings 21-26K |
| 7:20-7:28 | 12-11% | 8: 96, 82, 81, 79, 72, 45, 21, 0 | 66-100% | own Divine Sacrifice 7:23, roar and beacon 2 (five marks) 7:28 |
| 7:38-7:44 | ~8% | all ~9 at 99-100% | 26%, then 100% | one Guardian carries all five heals (`0739`): every drag failed. Divine Protection 7:37-7:49 |
| 7:48-7:55 | 7-5% | all on the druid | 100% | Hand of Protection and Challenging Roar on druid Dopameme (`0748`, `0749`), tank runs along the wall (`0753`) |
| 7:57-8:01 | 4% | back on the tank | first hit 7:59, dead 8:01 | roar 7:57 (`0759`) |
| 8:02-8:08 | 3-1.5% | all | Soulstone up 8:02, dead 8:03 | second tank dead 8:04, then hunters, kill |

### `horizon`, 6:01 to 8:27 (filmed by the paladin tank)

| Time | Yogg | Guardians | Tank / second tank | What happens |
|---|---|---|---|---|
| 6:26-6:50 | 26-20% | few | 80-100% | roar 6:31, Bloodlust 6:39, beacon 1 marks 6:47 |
| 7:06-7:22 | 17-12.6% | up to 8 | 67% at 6:52, else 100% | priest's save about 7:23 |
| 7:32-7:42 | 11-9.5% | 86, 58, 43, 19, 8 and zeros | 100 / 100% | beacon 2, five marks taken to five places, Divine Sacrifice from a healer 7:38 |
| 7:46-7:51 | 8-7.5% | whole pile 98-100% | 100 / 26-56% | tank's own Divine Sacrifice 7:46; one raider dead 7:53 |
| 7:52-7:55 | 7.4% | 8 to 10 on **Target Dummies** | 100% | two drops, plates name the dummy (`0753`, `0755`) |
| 7:55-8:02 | ~5% | chase the tank | 100% | he runs to the other side of the room |
| 8:02-8:11 | ~4% | on him (`0802`) | dead 8:04, Soulstone 8:07, dead 8:11 | second dead 8:22, brought back 8:26, kill 8:27 |

### `fryberg`, 5:34 to 7:37 (one paladin tank)

| Time | Yogg | Guardians | Tank | What happens |
|---|---|---|---|---|
| 5:44-6:16 | 29-20% | 1 to 4: 99, 70, then 0s | 100% | Bloodlust 5:58, Infernals and a Fire Elemental on Yogg |
| 6:20-6:34 | 19-15% | 70, 28, 0, 0 | 80-100% | beacon 1, three marks. **He walks the whole pile to the north wall** 6:25-6:31 and is back at 6:34 |
| 6:40-6:48 | 13-11% | 91, 99, 99, 99, 100, then 94, 93, 92, 91, 69, 19 | 100% | every Guardian healed, no drag |
| 6:56-7:05 | 10-8% | 77, 72, 62, 61, 57, 0 | 100% | area damage wears the pile down |
| 7:06-7:08 | 7.6% | 68, 48, 40, 37, 34, 25, 0, 0 (`0708`) | 73% | beacon 2, five marks, roar |
| 7:08-7:14 | 7.6-6.5% | **gone from the raid** (`0712`) | 85-100% | he crosses the room, about 85 yd in 6 s (Estimate): speed boots (Inference) |
| 7:14-7:23 | 6.5-4.7% | on him at the far wall, healed at 7:16 | 90-100% | one more player stands about 40 yd from him. A priest dies about 7:21. Army of the Dead at the raid 7:17-7:20 (`0718`) |
| 7:24-7:26 | 4.4-4.1% | run back | 10%, 30%, dead 7:26 | |
| 7:26-7:37 | 4.1-1.5% | 8 or more at 92-99% **on the ghouls** (`0727`, `0729`, `0734`) | none | tooltip at 7:27: target "Army of the Dead Ghoul". Nobody else dies |

### `kamikaze`, 5:44 to 7:31 (one paladin tank)

| Time | Yogg | Guardians | Tank | What happens |
|---|---|---|---|---|
| 5:53-6:21 | 29-21% | 1 to 3: 90, 41, 12 | 100% | Bloodlust 6:10, every Drain Life kicked |
| 6:28-6:38 | 19-15% | 82, 31, 20, 7 | 75-100% | beacon 1, three marks to three places, 6:34-6:45 |
| 6:42-6:49 | 14-12% | 78, 49, 27, 15, then 90, 74, 42, 36 | 63%, 40% (6:46), 100% | Pain Suppression about 6:50 |
| 6:58-7:10 | 9.5-6% | 7: 82, 62, 54, 42, 39, 18, 16 | 85-100% | roar 7:17 |
| 7:14-7:17 | 6-5% | 98, 46, 27, 15, 0, 0 | 90% | beacon 2, five marks |
| 7:17-7:31 | 5-1.5% | **follow the tank round Yogg** (`0720`, `0728`) | 100% to 7:23, 40% (`0724`), 18% | he runs the long way round, at normal speed to 7:25, then at more than double. Some are back at 7:29, kill 7:31 (`0731`) |

Nobody dies. A warrior, Khelus, also runs off, to the west wall, at full health: with a marked Guardian, probably (Inference). The raid's damage on Yogg doesn't drop: 2.24M to
0.75M from 7:20 to 7:30, 149K/s against 146K/s over the phase.

### `skimmynz`, 5:57 to 8:06 (one paladin tank)

| Time | Yogg | What happens |
|---|---|---|
| 6:16-6:33 | 28-23% | Bloodlust 6:25, four or five Infernals, roar 6:33 |
| 6:41-6:51 | 21-18% | beacon 1; the three marks stand together, away from the pile. Afterwards 98, 66 and 55% are seen |
| 7:07-7:24 | 13-9% | pile at 61-67% (300-330K), roar 7:29 |
| 7:31-7:41 | 7-6% | beacon 2, five marks |
| 7:42-7:49 | 6-4% | tank at ~10% (`0742`), **runs to the south wall** at more than double speed, 100% there 7:45-7:48 (`0744`), 55% at 7:49 (`0749`) |
| 7:50-8:06 | 4-1.5% | tank dead 7:50, pile back 7:52 (`0752`), about 14 raiders dead in 13 s, kill with 6 or 7 alive (`0805`) |

### `starkadal`, 47:26 to 49:33 (one paladin tank; an addon prints each cooldown)

| Time | Yogg | Guardians | Tank and cover |
|---|---|---|---|
| 47:30-48:06 | 30-21% | 90, 0, 0, 0 | 100% |
| 48:13-48:24 | 17-14% | 100, 28, 0, 0, 0 | beacon 1 |
| 48:27-48:35 | 13-12% | six at 100% (`4833`) | Pain Suppression |
| 48:35-48:47 | 12-10% | 99 x4, 43, 0 (`4845`) | Divine Protection; Hand of Sacrifice 48:42 (lasted ~6 s); lowest ~50% |
| 48:46-49:00 | | 60 and lower | Divine Sacrifice from three paladins, one after the other |
| 48:57-49:05 | | 0-26% | second Hand of Sacrifice. Then no cover, 100% to 49:17: melee had worked the pile down |
| 49:02-49:14 | 6-5% | marks | beacon 2, heal about 49:12, Guardians at 98-99% |
| 49:18 | 3.6% | | tank dead, 4 to 6 s after the heal, nothing left to press |
| 49:20-49:29 | 3.2-2% | on melee | one raider dead about every 2 s |
| 49:29-49:33 | 2-1.5% | 8 or more at 74-100%, some on **Army of the Dead**, the rest on two or three raiders (`4930`) | kill |

### `ellev`, 3:53 to 5:31 (one paladin tank) and `nota-hpal`, 44:26 to 45:37 (one warrior tank)

| `ellev` | Yogg | Guardians | Tank and cover |
|---|---|---|---|
| 3:58-4:34 | 30-18% | 1 to 4: 89, 65, 14, 0 | 100%, Bloodlust 4:12 |
| 4:38-4:48 | 16-13% | 5 | beacon 1, heal 4:48 |
| 4:51-5:10 | 12-6% | 7 at 97-100% | own Divine Sacrifice 4:51; an unread 10 s effect 4:58; Divine Protection 5:00-5:12 (`0503`): 100% |
| 5:12-5:20 | 6-3.5% | 8 at 49-89% | Pain Suppression (`0514`): 83-100% |
| 5:20-5:31 | 3.5-1.5% | 8 | no cover: −15K, −26K, −41K, −44K (`0523`), dead 5:26. Hand of Sacrifice came at 5:24, too late |

| `nota-hpal` | Yogg | Guardians on him | Tank and cover |
|---|---|---|---|
| 44:30-45:00 | 28-15% | up to 4 | 100% |
| 45:05-45:15 | 13-9% | 5 | beacon, heal 45:15; Last Stand 45:08-45:28, Divine Sacrifice 45:09 |
| 45:17-45:29 | 8-3.5% | 2-3 during the drag, then 6 at 99-100% (`4520`) | Shield Wall |
| 45:28-45:37 | 3.5-1.5% | 6-7 full | Pain Suppression (`4532`), a second Divine Sacrifice 45:33. Never seen under ~60% |

### `fati-enh`, 51:40 to 53:34, and `eternity`, 5:36 to 7:03

- `fati-enh`: Yogg 27.8% 51:57, 24.0% 52:11, 19.1% 52:26, 14.7% 52:40, 10.7% 52:55, 7.0% 53:10, 4.6% 53:19, 2.8% 53:28. Marks 52:30 and 53:14
  (`5316`), roar 53:17. The first paladin tank dies 53:21 (`5322`), the second is out of range from 53:27 (`5328`); seven others die 53:21-53:32.
- `eternity`: Yogg 24% 5:58, 16% 6:18, 10% 6:34, 6% 6:46, 1% 6:58. Two tanks, each with 1 to 3 Guardians, apart from each other and the raid. Both near
  100% all phase, 54 and 88% at 7:02. Roars 5:58 and 6:58, one beacon at 6:22.

## 2. What keeps the tanks alive

**Cover right after the last heal, without a gap.** A tank under 6 to 8 full Guardians, by what runs on him:

| | Under cover | After it |
|---|---|---|
| `ellev` | 29 s (4:51-5:20), worst single loss −17K | dead 6 s after it ended |
| `nota-hpal` | 28 s (45:08-45:37) | kill first |
| `starkadal` | 38 s (48:27-49:05), lowest ~50% | alive while the pile was low; dead 6 s after the next heal |
| `celyss` | Divine Protection 12 s: swings 8-13K instead of 21-26K | the taunt trick, then dead 2.5 s after the first hit |

- **One tank, one chain.** Six of ten kills have one tank for the whole pile, so every save goes to him in turn. Usual order: own Divine Sacrifice or
  Last Stand, Divine Protection or Shield Wall, Pain Suppression, Hand of Sacrifice from a second paladin.
- **Divine Sacrifice is part of the chain in five kills** (`celyss`, `horizon`, `ellev`, `nota-hpal`, `starkadal`): 20% less damage on the raid for
  6 s through Divine Guardian. Holy, protection and retribution paladins all press it.
- **Healers:** `horizon` gives each tank his own holy paladin, `celyss` heals one tank and Beacon of Light copies about 12K a time to the other; the guide says
  the same. Healing done: 2.0-5.1K/s each, most of it wasted on a full tank. Mana runs out: `nota-hpal`'s holy paladin goes from 40 to 0% in the last 24 s,
  `celyss`'s from 34 to 22% in 11 s.
- **Pile at the first beacon:** low, as ours. `starkadal` 100, 28, 0, 0, 0; `fryberg` 70, 28, 0, 0; `kamikaze` 82, 31, 20, 7; `celyss` 54, 53, 8. At the second:
  `fryberg` 68 to 0, `horizon` 86 to 0, `celyss` 96 to 0.
- **It isn't better than ours.** Our tanks live to +160-200 s and see three or four heals. Theirs see one or two and die after the last.

## 3. The last 30 to 40 seconds

| Trick | Who, when, at Yogg | Time without the pile on a tank or the raid | What it cost |
|---|---|---|---|
| **Run with the pile** | `fryberg` 7:08, 7.6% | 17 s (to 7:25) | a priest, and the tank at the end |
| | `kamikaze` 7:17, 5% | 12 s (to 7:29) | nobody |
| | `skimmynz` 7:42, 6% | 10 s (to 7:52) | the tank, then most of the raid |
| | guide 5:24, 3.5% (`0524`, `0530`) | 9 s, to the kill | nobody |
| | `celyss` 7:49 and `horizon` 7:55 | in the next two rows | tank dead 2 s after the pile caught him |
| **Hand of Protection + Challenging Roar** | `celyss` 7:48, 7% | 11 s with the run after it | a druid's damage for a few seconds; he stays at 100% |
| | guide 5:06, 5.9% (`0510`) | 6 s | same |
| **Target Dummies** | `horizon` 7:52, 7.5% | 10 s with the run after it | - |
| | guide 5:13, 5.0% (`0518`) | 6 s | - |
| **Army of the Dead** | `fryberg` 7:17, used from 7:25, 4.4% | 11 s, to the kill | nobody |
| | `starkadal` 49:28, 2.1% | 4 s, partly | - |
| **Soulstone or battle resurrection on a tank** | `celyss`, `horizon` twice, guide | 1 to 4 s | - |
| **Raid dies while damage goes on** | `skimmynz`, `starkadal`, `fati-enh` | 11 to 16 s | 7 to 14 dead |

- **How the run works.** `fryberg` and `kamikaze` start it within 3 s of a beacon's marks: the marked Guardians go along, so everything heals, but 65 to 85 yd from
  the raid (Estimate, from the minimap). `skimmynz`, `celyss` and `horizon` start it 1 to 13 s after the heal, with a full pile. Two things follow: no Guardian swings at anyone while they run behind him, and Drain Life reaches 40 yd
  (`boss_yoggsaron.cpp:2091`), so the raid is not drained either. The raid turns every damage dealer on Yogg.
- **Speed:** three runners cover 14-18 yd a second for 5 s (Estimate, minimap), which is Nitro Boosts' +150%. In `fryberg`, `skimmynz` and `celyss` one more player
  goes along and stops about 40 yd from the tank: a healer, probably (Inference). Without him the tank gets no heals.
- **The immune taunt, step by step** (`celyss`): at 7:47.8 the plates name the tanks; at 7:48.5 all 9 or 10 name the druid. The taunt lasts 6 s, the
  protection 10 s. The tank leaves in the first second. When the taunt ends the pile goes back to him, now far away, and needs 4 more seconds to arrive.
- **The guide links them:** immune druid 5:06, dummies 5:13, first tank holds 5:20 and dies 5:22, second tank takes the pile at 5:23 and runs to the kill at 5:33. 27 s with
  one tank death, Yogg 5.9% to 1.5%, about ten Guardians.
- The guide also describes the paladin tank's bubble: the pile runs back to the stack, he clicks it off before it arrives. I saw no frame of it.
- Nobody lets a tank die on purpose, and no kill saves a tank by Lay on Hands in the last 30 s; two raids end with two unused.
- **Corrects December:** Target Dummies do take the pile in Classic (`horizon` `0753`); running with the pile is a plan in five kills and the guide; `celyss`'s Lay on Hands was
  still ready at 8:00.

## 4. Where the damage goes

- **Share on Yogg.** `ellev`'s meter shows shares, so its total can be worked out: 23.8M at 3:57, 44.8M at 5:29, 21.0M in 92 s, 73% of it on Yogg (Estimate). Ours
  puts 53% there. The other films show only the top names.
- **Ranged gain most in phase 3.** Damage per second from phase 3's first seconds to the kill (Estimate, from the meters):

| | Best ranged | Melee |
|---|---|---|
| `ellev` | shadow priest 14.9K, warlock 14.3K | death knight 12.6K, both rogues under 9.6K |
| `fryberg` | hunters 14.1K and 11.4K, warlock 10.8K | death knights 9.7K and 10.2K |
| `kamikaze` | hunter 11.8K, warlocks 10.9K and 11.3K | death knight 12.0K, rogue 7.5K, feral 8.1K |

- **By moment.** To the first beacon casters are on Yogg, melee and area damage hit whatever stands at his body. After a failed heal `starkadal`'s melee spend ~30 s
  on the pile (99 to 0-26%). In the last 20 s every raid hits only Yogg; with the pile gone (`fryberg`, `kamikaze`) nothing else is in reach.
- **Area damage** does not transfer to Yogg. The pile stands at his body, so the same Blizzard or Seed hits both (Inference from where they fall).
- **Bloodlust** comes 15 to 38 s into phase 3, at 29-23%, in all six kills where I could read it. None had used it before. We tried early Heroism over 60 pulls and
  12% did better (boss doc, "Phase 3: cooldowns and casts").
- **Infernals** in the first minute in `ellev`, `skimmynz`, `horizon`, `fryberg`; Fire Elementals in `fryberg` and `starkadal`. **Army of the Dead** is kept for the end in
  `fryberg` and `starkadal`. No potion could be read.

## 5. Shadow Beacons

| Kill | First beacon (3 marks) | Second (5 marks) |
|---|---|---|
| `celyss` | druid and two hunters; three Guardians near full afterwards | all five heal the tank's pile: 99-100% |
| `horizon` | not seen well | five places, marks at 0-86%, yet the pile is at 98-100% 9 s later |
| `kamikaze` | three places, works: 78, 49, 27, 15 left | the tank takes everything away |
| `fryberg` | the tank walks the pile to the wall: all five healed | the same, across the room |
| `skimmynz` | the three marks stand together off the pile, mostly works | no drag seen, all healed |
| `ellev` | dragged, seven at 97-100% after it | marks at 5:23, kill first |
| `nota-hpal` | dragged out and back in 5 s, six at 99-100% | - |
| `starkadal` | six at 100% after it | all healed |
| `fati-enh` | two or three pulled off, the pile 60-95% after it | red marks stay in the raid |
| `eternity` | the tank stands alone with his own marked one: only that one heals, 43 to 100% | - |

- **Draggers:** hunters, ferals and death knights in the Classic films, a tank in `eternity`. Places 25 to 45 yd out, one per mark (Estimate).
- **Cost of a failed heal:** the whole pile full within 8 to 10 s. The raid then lives 18 to 45 s more, on cover and the tricks above.
- **We drag better.** In our kills few marks reach the pile, and our pile's median weight stays low to 12% of Yogg. The boss doc has the numbers.

## 6. What the 3.3.5 kill does differently

- **Two tanks who stand apart**, each with few Guardians (1 to 3), warrior at 58-60K and bear at 62K health. Swings on them are 6-8K, 25K only at the end.
- **No pile, no trick, no chain.** Nobody drags to a place: a marked Guardian just stays with a tank who holds it alone.
- **One beacon, 87 s.** Yogg has 44.0M there, the raid wears later gear. Many raiders carry shields the whole phase.
- So it shows that spreading works while there are few Guardians. It says nothing on ten full ones.

## Video against ours

| Topic | Videos | Ours | Gap |
|---|---|---|---|
| Army of the Dead | last 20 s (2 kills) | blocked all phase 3, `YoggSaronDefinition.cpp:245`; both damage death knights spend it in phase 2 | candidate 5 |
| Area taunt under Hand of Protection | 2 (one the guide) | none; the spell is reserved for Squeeze, `YoggSaronDefinition.cpp:254`, `Classes/YoggSaronActions.cpp:2064`. Challenging Shout is used on Algalon, `../Algalon/Classes/AlgalonActions.cpp:98` | **candidate 1** |
| Tank runs with the pile | 5 and the guide | 5 yd leash to the pile spot, `Jobs/YoggSaronTanks.cpp:240` and `:260`, 30 yd at most, `Jobs/YoggSaronCommon.h:329` | candidate 2 |
| Cover after the last heal | one chain, no gap, with Divine Sacrifice | from 13% one save at a time on a tank with two or more at 70%, `Jobs/YoggSaronTankSaves.cpp:96`; Divine Sacrifice not in it, `:62`-`:78` | candidate 3 |
| Healers | 3 | 4, `mod-dungeon-clear/src/TestRun/DcTestDungeonRegistry.cpp:693` | candidate 4, turned down |
| Piles | one, or one per tank | one per tank, 15 yd apart, `Jobs/YoggSaronCommon.cpp:93` | user's choice, keep |
| Ranged target | Yogg | Guardians to 30%, `Jobs/YoggSaronTargets.cpp:229`; Yogg under 12%, `Jobs/YoggSaronPhase3.cpp:304` | user's choice; all on Yogg loses in the model |
| Bloodlust | 23-29% | 12% | user's choice, tested |
| Beacon drags | often fail | rarely fail, `Jobs/YoggSaronBeacon.cpp` | none |
| Immunity on a Guardian's victim | used on purpose, with an area taunt | blocked, `Jobs/YoggSaronBeacon.cpp:820` | right without the taunt; candidate 1 needs an exception |

## Candidate changes, ranked

What there is to win: without Freya the model has the kill at +197 to +221 s against a wall at +160 to +200 s, and halving the tank deaths lifts 62/64/7% wins to 80/80/32%
([ours.md](ours.md)). From 12% to the kill takes our raid about 44 s today, about 48 s without Freya's 10% (Estimate).

The ranks below are after a check on our own traces: the immune taunt first, Army of the Dead last.

### 5. Army of the Dead at the very end

- **Change:** lift the block when Yogg is at about 10% or less, one death knight at a time, the second when the first army ends or the first tank dies. Better: hold both
  armies in phase 2, so both are there at the end. The tanks stay at their spots meanwhile and take nothing back.
- **Evidence:** `fryberg` 7:25-7:37, `starkadal` 49:29. Ours: 11 pulls in windows 51 and 52, ghouls on 7 to 12 Guardians, 0 to 6 left on the tanks (commit `e113ae83e`, boss doc
  "Phase 3: cooldowns and casts").
- **Gain (Estimate):** 3 to 6 s per army against a full pile, about one swing per ghoul (health and hits in TLDR 3). Longer only while the pile is low, when the
  tanks don't need it.
- **Was it tried?** Never at the end. It is blocked by our own finding, not by the user as far as the docs say: the ghouls dropped everything on the tanks right after
  beacon 3, and 5 of 11 pulls lost a tank within 25 s. The fix for that is the timing: 40 s of our damage is about 9% of Yogg.
- **Risk:** full Guardians may kill the ghouls sooner than the low ones did in windows 51 and 52. A pull that is slower than expected gets the old drop back. Tanks with nothing to do walked
  off then (a Sanity Well, a drag). A new Guardian still needs a tank's taunt. In 29 of 30 pulls both armies went out 166 to 188 s before phase 3, so without a hold only the
  one with the ~6 min cooldown is back, at about +175 to +190 s (Inference).
- **Needs with it:** our bot tanks taunt every Guardian whose victim isn't a tank (`Classes/YoggSaronActions.cpp:1772`), and a ghoul isn't one. That rule has to pause
  while the army stands, except for Guardians on raiders. In windows 51 and 52 it was running and the ghouls still held most of the pile.
- **Confidence:** high that ghouls draw the pile on our server, low that it lasts.

### 1. Hand of Protection on a warrior or druid, then Challenging Shout or Roar

- **Change:** a non-tank warrior or druid in the pile gets Hand of Protection, shouts within a second, the tanks walk 30 to 40 yd off. Once per warrior (3 min cooldown), before the tank's cover ends or
  when he drops low.
- **Evidence:** `celyss` 7:47.8 to 7:59, guide 5:06-5:12.
- **Works by our core's rules** (checked twice; the shout's `PreventionType` is 1, silence): a taunting victim is never skipped for being immune (`src/server/game/Combat/ThreatManager.cpp:123`), Guardians do physical damage only, and silence, not the
  protection's pacify, blocks the shout. After the taunt an immune player is skipped and the pile goes to the top of its list, the tank.
- **Gain (Estimate):** 6 s sure, 9 to 11 s if the tank has walked away. Two warriors: 12 to 20 s. Ready in our pulls: 2 or 3 of 3 paladins (a paladin tank counted), both warriors,
  none used in phase 3. A shout reaches 10 yd, so from the melee spot between the two piles it should reach both (Inference).
- **Was it tried?** Not found in the code or the boss doc.
- **Needs with it:** our bot tanks taunt every Guardian whose victim isn't a tank (`Classes/YoggSaronActions.cpp:1772`), so they must leave those on the immune warrior
  alone, except for Guardians on other raiders; and an exception to the Hand of Protection reserve.
- **Risk:** the shout must come after the protection, or the warrior dies to one swing. A missed taunt leaves one Guardian loose. Deafening Roar's silence blocks it for 4 s.
- **Confidence:** medium to high.

### 2. The tank runs with the pile

- **Change:** under about 5% of Yogg, or as the end of candidate 1, a tank leads the pile round Yogg or to the far wall instead of standing.
- **Evidence:** five kills and the guide, 7 to 17 s each.
- **Gain (Estimate):** Guardians run 12 yd/s, so with Nitro Boosts about 7 s without a hit; without them they catch him at once and he only gains the raid's safety. It also keeps the
  last heal off Yogg, since a marked Guardian near him heals him (boss doc, "Shadow Beacon").
- **Was it tried?** No. December called it impossible because of their speed. **The user refused Nitro Boosts for Thorim's gauntlet tanks** (decision 405), and those tanks wear none, so
  this needs a question first.
- **Risk:** he leaves the healers' range; if he dies out there the pile comes back in 5 to 7 s, as in `skimmynz`. The path must avoid the body's knockback ring.
- **Confidence:** medium with the boots, low without.

### 3. Divine Sacrifice as a link of the save chain, and no gap

- **Change:** add Divine Sacrifice from the holy and retribution paladins where neither an own button nor a raid save is ready, and start the next save before the last ends, never after.
- **Evidence:** five kills; `ellev`'s 1.5 s without cover started the loss that killed the tank.
- **Gain (Estimate):** 6 s of 20% less per paladin. Small alone, useful to bridge to candidate 1.
- **Was it tried?** The chain from 13% exists by the user's choice; a chain before 13% kept no tank (boss doc, "The tanks' saves are kept for the end"). Divine Sacrifice in phase 3 comes today only
  from the class rule for a hurt raid.
- **Risk:** the paladin takes 30% of his party's damage; keep the 60% health rule Hand of Sacrifice has. **Confidence:** medium.

### 4. Three healers and a 20th damage dealer

December's proposal 1, unchanged: +5% damage. **The user turned it down on 2026-12-23** (the roster stays). These films support it: no kill shows a fourth healer. But their phase 3 is half as long as ours, and mana was already gone in
`nota-hpal` after 71 s. **Confidence:** low to medium without Freya, who also gives healing.

**Order to test:** candidate 1 alone. It can be tested on today's Freya setup before any 0 light pull.

## Not worth copying

- **Target Dummies.** On our core they add 50 to 350 threat every 3 s within 10 yd and never taunt, so a pile ignores them (creatures 2673, 2674, 12426; `npc_target_dummy` in
  `src/server/scripts/World/npcs_special.cpp:360`). Only a core change would help.
- **Soulstone or Rebirth on a tank at the end:** 1 to 4 s, he stands up with little health in front of the pile.
- **Everybody on Yogg from the start, and early Bloodlust:** the model and our own windows say no.
- **Dying while Yogg falls** (`skimmynz`): 14 s for 14 raiders. It worked from 4%, a plan can't rest on it.

## Not established

- **How long an army really lasts under full Guardians on our server.** The traces of windows 51 and 52 are gone; the 3 to 6 s come from health and hit size only.
- **Who the second player at the far wall is** (`fryberg`, `skimmynz`, `celyss`) and what he casts.
- **What buff makes the runners fast.** Speed boots fit; no frame shows the icon or name.
- **Healers and Bloodlust in `fati-enh` and `eternity`, Bloodlust in `nota-hpal` and `starkadal`**, potions anywhere, tanks' health in `fati-enh` in numbers.
- **Two 10 s effects** in `ellev` (4:58) and `nota-hpal` (45:28), likely trinkets.
- **The paladin bubble trick** the guide explains.
- **Videos that would help, not downloaded:** `jGKWyIp7zcQ` ("tank kiting in phase 3", about 1 min) for the run; a tank's or healer's own view of `fryberg` or `kamikaze`;
  `Z1DR-qSKGCA`, `CztZCq-Ruyg` and `0bkrFjkoKQw` from the source list as more kills.
