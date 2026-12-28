# The Lich King 25 heroic, third study: the clock, and the fight after 40%

The user's ask (2026-12-27): "Let's the same research for Lich King 25 heroic, now pulls progress further but we still need to brainstorm more". Research
only, no code changed. It builds on the [whole fight](../lich-king-video-study/lich-king-video-study.PLAN.md) (2026-12-25) and the [Val'kyr
phase](../lich-king-valkyr-study/lich-king-valkyr-study.PLAN.md) (2026-12-27); words as in the [boss doc](../../raids/icecrown-citadel/the-lich-king.md).

## Status

2026-12-28: all five proposals picked by the user ("Pass all five to the loop in that order") and sent to the raid progression loop: 1 and 2 in one round, 3
and 4 in the next, then 5. The user was shown the kill rates at a lower health multiplier and gave no word, so it stays at 1.3.

Built in round 66: 1. For 2 round 64's waits (1.5 s the free tank, 2.5 s the holder) stay: replayed over 51 shrieks they hit 8 raiders, 1.5 s for both 29. The
outer ring goes 6.5 s after the cast begins, 5 s after the Quake lands. Its verdict: the [polish log](../icc-test-runs/polish/the-lich-king.md).

Built in round 67: 3 and 4. Two sphere shooters, not one, as one lets half the spheres burst. Casters wait beside the ring's middle and pass it by 16 yd: in the
middle itself twice as many are hit by Spirit Bursts. One crossing holds for the first window only: in later ones the first cast's spirits burst before the
sword, so that cast still has its own.

Built in round 68: 5. The second one goes 15 to 22 s after the first return past 10:05; what happens when it comes due elsewhere: the polish log.

Sheets: [our pulls after 40%](facts/ours-late.md), [real raids after 40%](facts/videos.md).

## Result

1. **Two in three trips into the sword still end the pull.** 10 of 29 trips entered with 15 or more alive bring everybody back alive. One member dead at the
   return is enough: 20 back, 3 alive 25 s later. Replayed fixes make 26 of 29 trips clean.
2. **Between two trips our dealers hit as hard as real ones, but not him.** 10.7k a second each against 11.2k in the best filmed raid, but 59% of it lands on
   him against 78%, and 98% in their second window. A leftover Raging Spirit and the walks take the rest.
3. **At his 1.3 health the clock is not won by tactics alone.** All five proposals leave him at about 21% at the Berserk (18% in the best tenth), now 31%. The
   kill comes at 10%. With real raids' damage on top: 18.5%, best tenth 14.8%.

## Where the pulls get to: 90 pulls of windows 257, 260 and 261

| Step | Pulls that reach it | Time, median | His health | Alive |
|---|---|---|---|---|
| First winter | 90 | 2:59 | 70% | 25 |
| Phase two | 89 | 4:11 | 69.6% | 25 |
| Second winter | 45 | 9:15 (8:56 to 9:56, best 7:52) | 40% | 22 |
| Second Quake | 41 | 10:21 | 39.6% | 20 |
| First trip into his sword | 41 | 10:28 | 39.5% | 20 |

- A cycle is 107 s: 49 s in the sword, 53 to 60 s with him. With 40% at 9:15 two such windows fit before the Berserk at 15:00, with 40% by about 8:10 three.
- Between two trips he loses 80 to 100k a second, in phase one 224k. Best pull: 39.1, 35.1, 31.1% at three trips with 22 alive, then the Berserk.

## Lost souls: the rule that ends most good pulls

Whoever went into the sword and is dead at the moment of the return gives him Harvested Soul (74320 at 25 heroic): +500% damage for 15 s, and the stacks add
up. It does not matter when they died during the trip. Somebody raised inside before the return does not count, nor does somebody who died in the 6 s of the
cast. Code: `npc_strangulate_vehicle::DoAction` in the core's `boss_the_lich_king.cpp`, about line 2990. The boss doc only says "each death inside" and
"nobody dies in the last 15 s", so it needs this correction whatever the user picks.

| Dead inside at the return, 12 or more back | Returns | Alive at the return, +15 s, +25 s | He loses until the next trip |
|---|---|---|---|
| 0 | 10 | 21, 21, 21 | 4.1M |
| 1 | 3 | 20, 13, 3 | 0.6M |
| 2 | 5 | 15, 10, 2 | 0.6M |
| 3 or more | 5 | 13, 1, 1 | 0.1M |

## The clock

28 pulls of windows 260 and 261 reached 40%, phase two took 243 to 419 s. Its length follows the seconds spent on carries (correlation 0.98) and the living
dealers (-0.86). Each Val'kyr wave by the dealers alive as it lands:

| Dealers alive | Waves | Carry, s | Dead in the wave | Damage a second on him, during the carry | After it |
|---|---|---|---|---|---|
| 18 | 139 | 20.6 | 0.42 | 92k | 196k |
| 16 | 93 | 22.8 | 0.96 | 78k | 150k |
| 14 | 65 | 24.5 | 1.28 | 60k | 106k |
| 12 | 42 | 25.3 | 1.57 | 46k | 67k |

**What is left of him at the 15:00 Berserk**, from a model of the phases that gives back the recorded pulls (40% at 9:12, best 31%). Each row is on top of the
one before, the kill comes at 10%, and every trip counts as clean: the pulls a lost soul ends are not in it.

| Change | Median | Best tenth |
|---|---|---|
| Now | 31.4% | 28.7% |
| Nobody shoots siphoners (round 64) | 30.6% | 28.7% |
| Proposals 1 and 2, 5% dead in each window and in the second winter | 29.5% | 27.7% |
| Proposal 3, 8.5k a second a dealer on him between trips (now 5.6k to 6k) | 25.5% | 23.0% |
| Proposal 4, 9.6k a second a dealer | 23.8% | 20.9% |
| Proposal 5, two Bloodlusts | 21.5% | 18.2% |
| Real raids' 11.2k a second a dealer | 18.5% | 14.8% |
| Nobody dead at all | 13.3% | 13.3% |

- The rates for 3 and 4 are guesses between ours and the filmed raids', not replays.
- **What a kill takes at 1.3 health:** 14k a second a dealer on him between trips and both Bloodlusts, 22% of runs; 16k, 52%. The best filmed raid does 11.2k.
- **His health multiplier,** all five proposals and 11.2k a dealer: 1.3 no kill, 1.2 kills in 5% of runs, 1.15 in 16%, 1.1 in 44%, 1.0 in 90%.

## Proposals

### 1. Nobody dead at the return (one round, first)

- **Now:** 3.9 members lie dead at the return of an average trip. The group dodges bombs only within 20 yd of the room's middle, runs out of clear floor and
  takes a bomb together. It arrives at 59 to 77% health, and healers cast 5 times a minute inside because the walk takes every tick.
- **Change:** a) the bomb dodge may use 28 yd (`FM_SPOT_RANGE`, `FM_SPOT_RADIUS`); b) healers cast their instant heals on the walk, and one raid heal goes out
  about 9 s after the cast and one at about 24 s; c) every ready druid raises inside, the bear first, while more than 6 s are left, the raised one is healed
  first, and one Rebirth is kept for each trip; d) everybody is healed to full before the Harvest Souls cast.
- **Worth:** 26 of 29 trips clean instead of 10, 28 with the kept Rebirth (replayed, all four together, the upper end: today half of the raised die again). a)
  alone cuts bombs on the whole group from 0.79 to 0.07 a trip.
- **Walking:** 14 yd less a trip.
- **Floor:** the server has no floor for this room at all: `navprobe` finds none in the middle either, so it can't answer. Bots there keep their height, and
  in the pulls nobody ever stood past 20 yd. The core's own limit for the room is 40 yd. So look at the edge once in the client, or watch the first recording.
- **Works if** 8 of 10 trips entered with 15 or more end with nobody dead. **Back out of a) if** anybody sinks under Z 1049 or stands outside the room on a
  recording.

### 2. Spirit tanks leave earlier at the second Quake (same round as 1)

- **Now:** the tanks walk in ahead of their Raging Spirits and turn the Soul Shriek onto the raid. 1.7 members die a pull.
- **Change:** they start 1.5 s after his Quake cast begins (`LichKingWalks.cpp`, `UpdateQuakeWalk`).
- **Worth:** 181 members hit become 15 (replayed; the model hits more than really happened, so only the ratio counts). About 1.5 more alive for the rest of
  the pull.
- **Walking:** the same. **Works if** under 0.5 die a pull to it. **Back out if** a tank falls with the outer ring (it goes 5 s after the cast begins).

### 3. Second winter: one pile of spirits, and a short end for the leftover

- **Now:** the raid deals 94k a second there, filmed raids 180 to 235k. A dealer does 6.8k against 9.4k. 22% of the aim goes to him, for almost nothing, and
  24% to Ice Spheres. About 5M goes into spirits by the Quake, 9.7M in the best filmed raid. The leftover spirits then take 44% of all damage between the
  trips.
- **Change:** all spirits are held on one spot at the outer end and all melee stand on them; ranged shoot the spirits, only the hunters take spheres, nobody
  shoots him. After the return the free tank brings the leftover spirit beside him at once, all dealers kill it, then everybody turns to him.
- **Worth:** the spirit is dead 17 to 21 s after the return, not after 35 s and more. About 4 to 5% of his health by the Berserk.
- **Changes 410 in part:** the ranged keep their three groups, only the spirits' tanks no longer stand between them. Turn the spirits away from every group.
- **Walking:** less. **Works if** 8M or more goes into spirits by the Quake and at most one spirit under 60% comes back from the sword.
  **Back out if** Soul Shriek kills more than now (53 dead in 28 pulls, most of them at the Quake).

### 4. One crossing between two trips instead of two

- **Now:** the raid's middle moves 26 to 54 yd at 10 to 20 s after the return and again 30 to 41 yd at 44 to 50 s. The first costs 0.8M a window, the second
  0.5M: in it 60 to 74% of the dealers walk and the raid's damage falls from 129k to 75k a second.
- **Change:** a) no crossing for the second Vile Spirits cast, the sword takes the raid before they land. They wake 6.5 s after the next return, so there the
  raid starts its one crossing at the return and not at 10 s; b) from the return on, ranged and healers wait in the middle of the ring and he is pulled past
  them.
- **Worth:** a) about 0.5M a window (measured cost of the walk); b) in filmed raids the crossing costs no damage. Together about 2% of his health by the
  Berserk.
- **Risk:** in the second and later windows the first cast's spirits still burst at 52 to 56 s after the return, so there the raid may have to step away from
  them.
- **Walking:** one crossing less. **Works if** dealers walk under 30% of the window, melee now 48%, ranged 34%.
  **Back out if** Spirit Bursts kill more than now (20 dead in nine clean windows).

### 5. Two Bloodlusts: at the pull, and after the first return past 10:05

- **Now:** one at about 5:15, in the second Val'kyr wave. The next would be ready at 15:15, after the Berserk, so one of two is wasted.
- **Change:** one at the pull, one in the first window after 10:05, about 20 s after the return when the spirit is dead. Long damage cooldowns wait for the
  same moment.
- **Worth:** 2% of his health by the Berserk. Four filmed raids use theirs 1 to 7 s after the second return.
- **Price:** the second wave loses its Bloodlust: 0.3 dead in it now, 0.57 and 0.76 in the waves without. **Changes 460.**
- **Walking:** none. Only after 1 and 2: without clean trips the second one is lost with the pull. **Works if** he loses clearly more in that later window
  than in the same window without it. **Back out if** fewer pulls reach 40% with 20 alive.

**Order:** 1 and 2 in one round, then 3 and 4 in one round, then 5.

### Question for the user, no proposal

His own 1.3 health multiplier (443 settled the Val'kyrs' only). Recommended: leave it until 1 to 4 are measured, then decide with real numbers.

## Ruled out

- **Living through the 15 s after a lost soul.** Each swing kills any tank, 6 or 7 fall in the time. He runs 12 yd/s, so he catches a kiting tank. Repeated
  taunts wear off on him (100, 65, 42, 27%, then nothing), so even a paladin in Divine Shield, whom he keeps hitting while taunted, holds him about 7 s. Army
  of the Dead's taunt skips world bosses (`spell_dk.cpp:313`). The two trips that lived were luck.
- **Nobody shoots the leftover spirit at all:** about 155k a second on him, but no filmed raid does it, the closest one has the worst window, and what a
  spirit does when left alone for a whole window is not replayed. Keep it as the fallback if 3 fails.
- Killing all spirits by better aim alone: three need 12.45M, 6M are missing by the Quake.
- Leaving whole Val'kyr waves alone for damage on him: a dropped member costs about what the wave saves.
- Skipping the second winter by damage: his phases change at a share of health, nothing pushes past it.
- Hunters on him through the winters: no filmed raid does it, and their shots are worth more in the spirits.
- Armor debuffs: Sunder Armor, or Acid Spit from a hunter's worm, is there in every raid setup.

## Open

- **The first spirit of the second winter comes late or never.** Cast at 4 to 6 s, it was missing in 26 of 26 pulls: in 5 it came 168 s after the cast, with
  full health, about 46 s after the return, in 4 it never came because its target had died, 17 pulls ended before. Its targets stood 8 to 47 yd from C. From
  48 yd out a spirit came at once in 78 of 79 casts. Cause not found. A fix in the core would put a fourth spirit into the winter, so it needs the user's
  word. Recommended: leave it for now.
- What cooldowns held for the window bring, and a rule against the Ice Bursts right after the second Quake (29 dead in winter and Quake phase).
- Window 263 (2026-12-27, 23:41), 30 more pulls at 25 heroic on the code of round 63: a fourth sample for the clock, not used yet. Its report is
  `window263/w263/w263-the-lich-king.md` in the scratchpad of the raid progression loop.

## Boundaries

- Rounds 64 and 65 of the loop run already: nobody shoots siphoners, the early deaths of windows 260 and 261, and warlocks, hunters and mages standing apart.
  Not this study's work.
- Rulings that stand: the Val'kyrs' 1.3 health (443), no cheats (405), 30% zone buff on heroic, 2 tanks, 5 healers, 18 dealers, default talents, Lay on Hands.
- The user tends to turn down: gains from gear, more walking, tactics too fine to script, roster changes, time wasted before the pull.
- Rules for every sheet and for this machine: section "Rules for every sheet" of the whole fight study.

## Files

- `D:/OBSRecordings/lich-king-study/replay3/`: `pulls.tsv` (the 90 pulls), `tr/` (copies of the traces), `pk/` (parsed), `lib3.py` (loader), `souls.py`,
  `waves.py`, `clock3.py` to `clock5.py` (the model), `spawns.py` (when each spirit comes), `late/` (the scripts behind the sheet of our pulls), `frames/`,
  `o_*.txt` (output). Run with `A:/Whisper/venv/Scripts/python.exe`.
- Videos: `D:/OBSRecordings/lich-king-study/<id>/`.
