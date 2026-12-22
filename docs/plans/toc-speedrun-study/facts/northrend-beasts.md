# Northrend Beasts: what eight recorded 25H kills do differently

We kill them every time, so this is about speed and about 1.3 deaths a pull. Research only. Times like `2:47`
are time in the saved video file; times with "stage" count from that beast's engage. **Inference** marks what
the footage or trace doesn't show directly, **Estimate** a figure derived from others or read off the camera.

- **Frames:** `build-toc-wt/_guides/img/video/northrend-beasts/<id>-MMSS.jpg` in the server repo; `-sheet` files
  print the video time on each tile. **Voice:** `build-toc-wt/_guides/text/video/<id>.srt`, quoted only where a frame agrees.
- **Ours:** all 30 25H pulls of the newest build with traces (`bin` 1797766558, 2026-12-20): `649_410` to `649_441`
  `_gormok-the-impaler_17977684xx-85xx`, all kills. Figures are medians unless a range is given.
- **Code** is under `src/Ai/Raid/ToC/NorthrendBeasts/` unless a path says otherwise; "script" is the core's
  `boss_northrend_beasts.cpp`, "instance script" `instance_trial_of_the_crusader.cpp`; "boss doc" is
  `docs/raids/trial-of-the-crusader/northrend-beasts.md`.

## TLDR

1. **On equal health we are already as fast as raids in our gear.** We take 6:44 (404 s, 386-467), not the 6:51 in
   the boss doc. Without the 1.3 health setting that is about 317 s, against 327 s for `navion` (item level 245-247).
   `yep` (233 s) and `staedt` (240 s) win on raw damage first, tactics second.
2. **They carry the last snobolds into the 15 s walk-in; we kill all four with Gormok alive.** 22% of our Gormok
   damage goes into snobolds, and then nobody hits anything for 15 s. Nine of nine kills checked have snobolds alive
   5-11 s before the worms attack. Leaving the last two for the walk-in is worth **about 8-10 s**, the best trade here.
3. **We need two submerges, all eight kills need one or none.** We are 3.8M short at the second. Nothing found
   closes that alone, but walking to the worm's coming spot while it is under ground saves **about 6 s**.
4. **15 of our 40 deaths come after Acidmaw dies**, with the enraged Dreadscale alone for 51 s. The two worms are
   37 yd apart at that point; the raids keep them side by side.
5. **Icehowl is fine.** Crash, dodge, daze and position match the videos, and no charge hit anyone in 30 pulls.
   Bloodlust goes up 3-4 s late in the daze because of a tank check that can't pass there: about 2 s.

## Where the time goes

| Stage (seconds) | Ours | `yep` | `staedt` | `navion` | Ours / 1.3 |
|---|---|---|---|---|---|
| Gormok | 105.6 (99-112) | 52 | 44 | 80 | 81 |
| Walk-in 1 (script) | 15.0 | 16 | 15 | 15 | |
| Worms | 147.0 (131-159) | 81 | 88 | 104 | 113 |
| Walk-in 2 (script) | 11.5 | 11 | 11 | 12 | |
| Icehowl | 125.2 (119-175) | 73 | 82 | 116 | 96 |
| Total | **404** | **233** | **240** | **327** | |

`navion`'s on-screen timer starts 11 s before Gormok can be hit, so its 5:38 is 5:27 of fight.

| Part of the gap | against `yep` | against `staedt` | against `navion` |
|---|---|---|---|
| Boss health × 1.3 (server setting): 13.0M at our 149k/s | 87 s | 87 s | 87 s |
| Four snobolds killed with Gormok up (22.6 s, at equal health) | 17 s | 17 s | 17 s |
| Second submerge | 12 s | 12 s | 12 s |
| Raid damage, cooldowns and walking (what is left) | 55 s | 48 s | **−39 s** |
| Sum | **171 s** | **164 s** | **77 s** |

- Damage on bosses: `yep` 211k/s, `staedt` 204k, `navion` 145k, ours 149k (184k in Gormok's stage with snobolds).
- The snobold row is an upper bound: the raids kill some with Gormok up too, and how many isn't readable.
- **Health (trace `mhp`):** Gormok 15.41M, worms 8.70M each, Icehowl 23.57M, snobold 1.088M, against 11.85M, 6.69M,
  18.13M and 808K in the videos.
- **What the script fixes:** worms come 150 s and Icehowl 340 s after Gormok attacks, or at once on a kill (instance
  script `:501-503`). We are always early, so no wave overlaps, in ours or in the eight videos. The two walk-ins can't be shortened.
- **Nobody hitting anything, ours:** walk-ins 15.0 and 11.5 s, submerges 13.6 and 11.7 s, two crash-to-daze runs of
  14 s at about 40k/s: about 80 of 404 s. `yep`: about 51 of 233 s.

## What the raids do, phase by phase

**Gormok**
- **Snobolds on melee are left alone.** `yep` keeps hitting him with one riding a death knight (`yep-0117`, 48%;
  `yep-0138`, 12%). `ash-tank` does call everyone onto one during Gormok (0:52, 1:16), so early ones do get killed.
- **Clean-up happens in the walk-in, 6 of 6 checked**, under the "Worms" countdown: `yep-0150` (one at 92%, 10 s left),
  `navion-0206` (74% and 6%, 6 s), `seonsu-beasts-0120` (63% and 78%, 8 s), `ash-tank-0144` (34% and 93%, 10 s),
  `sntt-0056` (9 s), `yep-solo-0138` (6%, 5 s). Riders stand on Gormok's corpse so all are cleaved. Voice, `yep` 1:36:
  "Group up these vassals after these guys die".
- **How many fit**, from three kills seen later: two left (`katsa-disc-0207`) and three (`spriest-beasts-0130`) are dead within
  about 3 s of the worms' attack, four (`warmane-tank-0104`, ICC gear) take 15 s more.
- `yep-solo`'s plan (`yep-solo-0104`) lists "Gormok Dummies" for four pairs: target dummies to soak Impale (**Inference**).

**Worms**
- **One tank each, worms mostly side by side (4 of 6 readable).** `seonsu` drags Dreadscale onto Acidmaw within 20 s (`seonsu-beasts-0124-0240-sheet`,
  1:48); same in `yep-0208`, `yep-solo-0200`, `ash-tank-0208`. Melee cleave and stand in Sweep. `staedt-0303` and
  `joardee-rsham-0314` keep them about 20 yd apart (**Estimate**).
- **Dreadscale dies first in 7 of 8, Acidmaw in `ash-tank`.** In `yep-solo`, `navion`, `sntt` and `seonsu` he is dead before
  the first submerge; `yep-solo` kills both before it. `yep` calls ranged on Acidmaw with melee on Dreadscale (1:36, 2:07).
  Reason given (`joardee-rsham` 4:24-5:05): a stationary Dreadscale splashes Burning Bile, while a lone Acidmaw's Toxin
  sits mostly on the tank, who can bubble it. Lone Acidmaw lives only 20-60 s there.
- **Everyone waits together mid-room during the submerge** (`navion-0304`, `joardee-rsham-0304`, `yep-0252`). Melee are on the
  worm about 4-6 s after it is up (`navion-0314`, `yep-0301`).
- **Enrage:** `ash-tank`, our kill order, holds melee out until the first Sweep and debuffs are over (voice only, 2:58-3:11).

**Bloodlust, 8 kills**

| When | Kills |
|---|---|
| Worms, within 12 s of their attack | `yep-solo` (1:49), `navion` (2:18), `sntt` (1:08), `ash-tank` (1:56-2:04), `seonsu` (1:20-1:40) |
| Icehowl | `yep` 3:59, about 8 s before the crash; `joardee-rsham` 4:54, as the daze starts |
| Gormok's pull | `staedt` |

Read off the buff and Sated icons (`*-buffs-sheet`, `ash-tank-0140-0412-debuffs-sheet`). This corrects two entries of the source
index: `yep`'s is on Icehowl, not at 1:57, and `joardee-rsham`'s "?" is the daze.

**Icehowl**
- Tanked by the gate where he comes in, not dragged to the middle (`yep-0328-0444-sheet`, `joardee-rsham-0356-0453-sheet`); after the
  daze he is tanked where he hit the wall (`yep-0440`, `navion-0434-0531-sheet`).
- **Hand of Protection before the crash:** `yep`'s warlock gets it at 4:02 and casts through the stun, 4:09-4:15
  (`yep-0404`, `yep-0403-0431-sheet`). The written plan has "Icehowl BoP/DI" on three warlocks and a death knight.
- The raid runs to the side walls, he hits the wall and is dazed: 7 of 7 kills where it is visible.
- Damage in the first daze: `yep` 58% to 8% (606k/s), `staedt` 61% to 16%, `navion` 69% to 41% (343k/s).

## Video against ours

| Topic | Raids | Ours | Gap |
|---|---|---|---|
| Snobold kill time | Last ones in the walk-in, 6 of 6 | All four with Gormok up in 26 of 30 pulls, 4.35M; melee spend ~50 of 106 s on them. `Gormok/Jobs/GormokSnobolds.cpp:127-172`, picked before Gormok in `Jobs/NorthrendBeastsTargets.cpp:71` | 8-10 s |
| Snobold carrier | Rider stays, or stacks on the corpse | Ranged and healer riders walk into melee (`GormokSnobolds.cpp:175`) | Part of the above |
| During a submerge | Raid gathers mid-room, 4-6 s to first hits | Only the tank walks to the coming spot (`Jormungars/Classes/JormungarsActions.cpp:118`). Melee stand still, a median 24 yd (first) and 43 yd (second) off, and arrive 7-10 s after the emerge | ~6 s |
| Worm distance | Side by side in 4 of 6 readable | Mobile one dragged 36-42 yd out (`Jormungars/Jobs/JormungarsTanks.cpp:48-110`); 37 yd apart when Acidmaw dies | 3-4 s, and exposure |
| Kill order | Dreadscale first, 7 of 8 | Acidmaw first, the user's call | None advised |
| Submerges | 0 or 1 | 2, in 29 of 30 pulls | 12 s, only by damage |
| Bloodlust | Worms in 5 of 8 | First daze (`Classes/NorthrendBeastsMultipliers.cpp:53-67`) | Even, see below |
| Lust and burst in the daze | At its start or before | 3-4.5 s in: `TankHasHeldBoss` finds no victim (`src/Ai/Base/Strategy/BurstWindowStrategy.cpp:98`, dwell 3 s and 5 s) | ~2 s |
| Potions and 3-minute cooldowns | Not readable | All potions on Gormok's pull; one per kill, since the script keeps the raid in combat (instance script `:482`) | ~2 s at most |
| Daze damage | 343k/s in our gear | About 455k/s with lust, 77% to 49% | None |
| Charge | Nobody hit | 0 Trample hits, 2 dazes in 29 of 30 pulls | None |
| First 5 s on each beast | 107k/s (`navion`, Gormok), ~160k (`yep`) | 45k, 19k and 27k: the opener hold (`src/Ai/Raid/RaidOpener.h:27-29`) | ~2 s a beast, not advised |

**Our 40 deaths:** lone Dreadscale 15 (8 tanks; his enraged swings, 40-60k each, with Bile and Spew), both worms up in round 2 10
(all Acidmaw), Icehowl 12, elsewhere 3.

## Proposals

**1. Leave the last two snobolds for the walk-in.** About 8-10 s, **high confidence in the direction, medium in the size**.
- **What:** with Gormok engaged and below about 45%, DPS take a new snobold only if a healer carries it; ranged and melee
  riders keep fighting, and the carrier walk stops for them. As he nears death all riders close in, and everyone kills the rest.
  He is at 37% (32-41) at the third throw and 17% (13-25) at the fourth, so the threshold separates the last two.
- **Arithmetic:** read off each pull's damage curve, he dies at 96.2 s with two killed instead of 105.6 s with four (10.2 s
  saved per pull, median). The two left are 2.18M in a 15 s walk-in where we now deal 0.02M.
- **We already did half of it by chance.** In `649_412`, `_419`, `_425`, `_428` the fourth outlived him: his stage took 100.9 s
  against 105.8, the snobold was dead 7.7-9.1 s into the walk-in, and the worms took 145.8 s against 147.0. Four pulls, so a hint.
- **Risk:** a rider who casts is Battered (5 s lockout) for longer; a snobold still alive at the worms' attack pulls DPS off their
  opener; stands for the worms start later. The staging code already lets a leftover snobold beat a stand
  (`docs/raids/trial-of-the-crusader/README.md`, pre-pull staging). Leaving all four (22.6 s saved with him) can't be cleaned up in 15 s.
- **Code:** `GormokSnobolds.cpp:127-190`. **Not tried before:** the boss doc gives the current priority as guide play and lists its cost as untested (open point 4).
- **Window:** Gormok stage near 96 s, both snobolds dead by 12 s into the walk-in, worm stage not longer. Back it out if a snobold
  reaches the worms in over a fifth of pulls, or healer casts lost to Batter rise.

**2. Walk the DPS to the worm's coming spot while it is under ground.** About 6 s over two emerges (**Estimate**), medium-high confidence.
- **What:** the worm moves once, 2.5 s into the submerge, and stands there about 6 s more. Send melee to a stand near that spot
  and ranged into range, as the tank already does, off pools and the Sweep ring. Hold attacks until the tank has it.
- **Arithmetic:** about 0.5M lost per emerge while melee walk and ranged step in, 1.0M at about 165k/s.
- **Risk:** the submerge wipes threat, so a bot in reach first gets the bite. The opener hold covers a new pull only, so this needs
  its own short hold, unless the worms' threat brake (`JormungarsThreat.cpp`) proves enough. A crowd at the spot also catches the first Spray: spread stands, not a stack.
- **Code:** `Jormungars/Jobs/JormungarsMoves.cpp` (skips a submerged target, `:394`, `:818`). Positions need `navprobe`.
- **Window:** melee in reach within 4 s of each emerge, no rise in deaths within 10 s of one. Back out on either.

**3. Bring the dying Acidmaw to Dreadscale.** About 3-4 s (**Estimate**), low-medium confidence, and fewer late tank deaths.
- **What:** in round 2 Acidmaw is the mobile one and our kill target. Once below about 20%, the drag prefers ground just outside
  Dreadscale's Sweep clearance instead of the wall, if no pool is there.
- **Arithmetic:** after Acidmaw dies our damage falls from 166k/s to 32, 65, 91 and 92k/s in 3 s steps until Dreadscale submerges
  11 s later: about 1M. Shorter walks save perhaps half. Of the 15 lone-phase deaths, 4
  come over 30 s after the last emerge, so a shorter end removes them.
- **Risk:** pools near the last worm, Toxin and Bile closer together. The wall drag was built to avoid exactly that.
- **Code:** `JormungarsTanks.cpp:82-110`. **Window:** distance at Acidmaw's death under 20 yd, damage in the next 9 s over 100k/s.

**4. Skip the tank check while Icehowl is stunned.** About 2 s (**Estimate**), high confidence, low risk.
- He has no victim during the charge, so the 3 s (lust) and 5 s (burst) waits restart inside a 15 s window of doubled damage.
  Threat can't matter while he is stunned. **Code:** the exemptions above `BurstWindowStrategy.cpp:98`.
- `spriest-beasts` casts Bloodlust in the charge, 3 s before the daze: 64 to 41% in 8 s (`spriest-beasts-0402`, `-0406`).
- **Window:** lust within 1 s of the daze in every pull.

Together about 18-20 s, so about 6:25. They overlap a little.

## Not worth copying

- **Bloodlust on the worms.** Our lust in the daze is worth 2.1M, on the worms 1.6M (25% gain assumed, **Estimate**), so moving it costs
  about 2 s. It pays only if it skips the second submerge, 3.8M short (1.9-5.4M), and with proposals 2 and 3 it still brings only
  about 3M. Look again if the shortfall in a later build is under 2M.
- **Dreadscale first.** The user chose Acidmaw first because a lone Acidmaw's Toxin has no cure here (boss doc, "Kill target"). The
  videos live with it because she is alone for 20-60 s; at 1.3 health and our damage it would be longer.
- **Splitting melee and ranged between the worms in round 2.** Both would still be alive at the second submerge (10.1M left at the
  first emerge, 6.4M dealt by then), so it trades the lone phase for more time under both.
- **Stacking the worms from the start.** It buys cleave but puts melee in Sweep and pools, which our stands avoid by design.
- **Hand of Protection for the crash.** It would work here (Massive Crash 67662 is physical, **Inference** from the spell data), but
  four casters for 6.5 s is about 1 s of raid damage and we need one paladin's for Impale.
- **Target dummies, a shorter opener hold, moving potions to the daze:** small gains for new code or new opening deaths.

## Questions for the user

1. **May the last two snobolds ride until Gormok is dead, unless one sits on a healer?** Recommended: yes. It is what the raids do.
2. **May the dying Acidmaw be tanked near Dreadscale instead of at the wall?** Recommended: only after 1, 2 and 4 are tested.

## Boss doc lines that look stale against the core source (not edited)

- "When Gormok dies the seated snobolds despawn": they are ejected, stay passive for 5 s and then fight (script `:359-370`).
- "Nothing is in combat during a walk-in" holds for the beasts only: a combat stalker holds the raid in combat from the gate to the last kill (instance script `:482`).
- Frothing Rage on heroic can be dispelled since core `69ac8258c` (2026-12-03).
- Baseline kill time 6:51 is window 107; the newest build does 6:44.

## Not established

- How many snobolds each raid kills with Gormok up, and their exact Gormok-only damage.
- `seonsu`'s and `joardee-rsham`'s full stage split; their raids are left out of the time table.
- Whether `yep`'s crash protection covers all four players named in the plan; only the recording warlock is visible.
