# Halion 25 heroic, second study: from first kills to steady kills

The user's ask (2026-12-27): "Let's do the same research for Halion 25 heroic, recently we got first kills but I think we need to brainstorm more to get a
breakthrough". Research only: no code changes, the user picks what gets built, and only the picks go to the progression loop.

**Status:** research finished 2026-12-27: 150 of our pulls (rounds 9, 10 and 11; 22 kills) and 26 filmed raids. **All five picked the same day:** 1 to 4
in one round, 5 when a window shows that 1 and 2 work. The countdown (2) is on by default since then. The user gave no word on his health, so it stays at 1.3.

The first study ([plan](../halion-video-study/halion-video-study.PLAN.md)) asked what keeps the tanks alive. All its picks are built. This one asked **where
the clock goes and what still ends a raid**.

## Results

1. **Our whole raid turns away from Halion for every wave of adds; theirs does not.** Our melee have an Ember as target 80 to 85% of a wave's life. In all
   seven raids filmed by a melee player that player stays on Halion, and area spells burn the Embers beside them. He keeps 50% of the raid's pace with us,
   about 80% with them ([ours](facts/ours.md), [phase one on video](facts/videos-start.md)).
2. **So we reach 75% 14 s after the third meteor's mark; 18 of 18 filmed raids are before it.** The third wave then slows the way in.
3. **An Ember is weak on a tank and only dangerous 120 s after it appears.** Those of the last two waves never have to die, yet our "burn" from 7:20 on still
   feeds them. On video only the last wave is left, by 6 raids of 11; leaving two rests on our own figures.
4. **No raid, filmed or ours, recovers from a dead tank** (0 filmed, 3 of 86 ours). No reserve plan helps much: the way to more kills is a shorter fight.
5. **The clock alone gets us from about 21 to about 30% kills** (replay). The rest is his health, 1.3 times the original: at the original the same raids would
   win about 60%.
6. **Round 11 made it worse:** 3 kills in 60 against 19 in 90, 75% 16 s later. Its waves live longer.

## Proposals

In building order. "Points" are percent of his health.

| | Now | Change | Worth (replay) | Walking | Decisions |
|---|---|---|---|---|---|
| 1 | Melee switch to Embers | **Melee stay on Halion.** Embers stand in the ball beside them and die from area damage | 75% 8 s sooner, 16 s on round 11's pulls | less | none |
| 2 | The pre-pull countdown was built but switched off | **Every heroic pull of Halion with it** | about 0.9 points, 4 s | none | 458; the setting covers every raid boss, on by the user's word |
| 3 | Embers are hit until 7:20, by area spells to the end | **Embers that appear from 6:35 on are left to their tank**, by area spells too. One melee from outside goes inside then | 7 s; 23 instead of 15 of 28 whole raids are done before 8:00 | one player, one portal | none |
| 4 | Judgement of Light on the outside dragon only | **One retribution paladin inside judges Light** in phase three | about 3k healing a second inside, a tenth more | none | none |
| 5 | Heroism in phase three | **Heroism at the pull, once 1 and 2 bring 75% to about 1:47** | 88% of pulls before the third meteor; 7 s more | none | replaces 449 once its condition is met |

**1 to 4 in one round; 5 only when a window shows 1 and 2 work.** Together about 19 s with 1 to 3: 29% kills instead of 21% on rounds 9 and 10, 10 instead of
5% on round 11. So round 11's add rules should be mended or taken back first, by the loop's own limits.

**The numbers on his health** (the user's standing answer: come back with them if clean pulls run out of time; they do, 16 raids of 150 reached 8:00 with 20
or more up and had 0.8 to 7.5% left):

| | x1.3 (now) | x1.2 | x1.1 | x1.0 (original) |
|---|---|---|---|---|
| Rounds 9 and 10 as played | 21% | 36% | 44% | 59% |
| with 19 s saved | 29% | 40% | 53% | 64% |

**Not proposed, with the numbers** in [ours](facts/ours.md#7-tried-in-a-replay-and-turned-down): saving the tank's buttons for the worst moment (more tanks
die), a paladin with Divine Shield between two tanks, anything after the Berserk (he can't be taunted), healers' mana, holding early Embers on purpose,
leaving all Embers alone.

## Details for the builder

- **1:** `PickAdd` in `HalionAdds.cpp`: a melee damage dealer gets no Ember. The Ember tank, `PickStrayEmber` and Death Grip stay. In phase three it touches
  only the one or two melee outside; there the balance rule (`DealersOnTheDragon`) goes first.
- **1, the trap:** the change above alone switches most area spells off. `AoeTrigger` counts enemies within 8 yards of the middle of the bot's **target**, and
  the Embers stand 11.8 yards from Halion's. So add a trigger in Halion's folder, 3 or more living Embers within 8 yards of the bot itself, that starts the
  class's own spell round the caster: Fan of Knives, Swipe, Divine Storm and Consecration, Whirlwind. Death and Decay lands on the target's middle, so check
  where it goes; the shaman's totems need nothing. Without the trigger an Ember lives up to 2.2 times as long (Estimate).
- **1, where the trigger goes** (the user asked): only in Halion's strategy, no class code. A boss row can start a class's own spell by its name, as
  `RsHalionDemoralizeTrigger` does with "demoralizing shout" (`HalionDefinition.cpp`): one row a spell, each trigger checks class, role and Embers.
- **1 and round 11's hold:** `RsHalionInfernoMultiplier` (`964eab1b5`) stops every area spell within 30 yards of a fresh Inferno, which covers the pile. It is
  also the loop's first suspect for round 11's lost damage. Mend that first, or the new trigger is held for the start of every wave.
- **1, what gets longer:** an Ember lives about 1.3 times as long. The pile must stay over 15 yards from the Inferno, or it gains 30% health every 2 s.
- **2:** `Playerbots.RaidPrePull` ([plan](../raid-pre-pull/raid-pre-pull.PLAN.md)). Its Halion steps are built and were tested in windows 250 and 251.
- **3:** a cut by the time an Ember appears, 395 s, beside `BURN_FROM_MS` in `HalionBurn.cpp`; waves come every 40 s, so take the wave nearest to it. From
  then on no Ember as target, and a multiplier in Halion's folder stops spells that only pay with several targets (Seed of Corruption, Blizzard, Hurricane,
  Mind Sear, Volley, Fan of Knives) while the only other targets are such Embers. `HasEnoughAoeTargets` already leaves out what a strategy excludes for area
  spells (`TargetValueExclusionType::Aoe`). Older Embers are still burnt: they go Berserk 120 s after they appear.
- **3, balance:** without Embers the outside is ahead. One melee, the cat or a rogue, goes in at the first gap between beams; round 11's `UpdateBalance`
  does the rest, so if that round is taken back, keep this step of it.
- **3, the Inferno** is killed as today, also in the burn.
- **4:** only in phase three and only in Halion's strategy. With two retribution paladins inside, one keeps Wisdom.
- **5:** `hal.lust`; rounds 7 and 8 tried it when 75% came at 2:05, so it fell on the third meteor. Phase three then has none.

## What each must show

At 25H against the build before it, 60 pulls.

| | Must show | Back out if |
|---|---|---|
| 1 | melee with Halion as target 80% of a wave's life or more (10% now), their area damage on Embers not lower than now; 75% at 1:52 or sooner | an Ember lives over 35 s in phase one, or over 8 are alive at 75% |
| 2 | health at 0:20 under 95% | he turns on a healer or a damage dealer in the first 10 s more often than now |
| 3 | on Halion from 7:20 on 10% more than from 6:00 to 6:40 (the same now) | the Ember tank dies in more than 1 pull in 10 after 6:35 |
| 4 | Judgement of Light on the inside dragon 90% of phase three | none |
| 5 | 75% before the third mark in 8 of 10 pulls | in fewer than 6 of 10: back to phase three |

## Questions the videos were read for

A. The pull to phase two: how fast the damage starts, whether the second wave is hit at once, where the Embers stand, what is alive at 75%.
B. Phase three and the end: when Embers are left alone, who holds them, what happens after a tank's death and at the Berserk, debuffs inside, sides.

Rules as in the first study's [rules for every sheet](../halion-video-study/halion-video-study.PLAN.md#rules-for-every-sheet), and its decisions stand.

## Files

- Videos: `D:/OBSRecordings/halion-study/<id>/<id>.mp4` (48), frames in `frames2/` there.
- Our pulls: `D:/OBSRecordings/halion-study/replay2/`: `grab.py` copies traces, `extract.py` parses them (`TR=tr11 PK=pk11` for round 11), one script a
  finding. Run from that folder with `A:/Whisper/venv/Scripts/python.exe`, without `-I` (they import each other).

## Sheets

| Sheet | Holds |
|---|---|
| [ours](facts/ours.md) | where the time goes, what ends our raids, replays, ideas turned down |
| [phase one on video](facts/videos-start.md) | 18 raids from the pull to 75% |
| [phase three on video](facts/videos-end.md) | 18 raids: adds, deaths, the Berserk, debuffs |
