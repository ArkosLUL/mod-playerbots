# Malygos speed kill, round 7: bring the third spark at once

Goal: decision 441, a shorter kill with `Playerbots.MalygosSpeedKill` on, 25-man normal. Everything is **measured** on the 30 pulls of
window 230 (`eda8d51cc`); what a change will bring is a replay or arithmetic on them. Times are seconds after he lands. Scripts:
`malygos-r7/` in the session's scratchpad.

## Answer

Today's plan always wins, median 4:38, average 5:05. The loss is not the burn but the Death Grips before it: in 12 pulls the third
spark is fetched 7 to 45 s late, so no grip is ready for the fourth, and 8 of those 12 burn only after the third Vortex. Three faults
in our code cause most slow pulls. With all three fixed the replay gives a median of 4:21 and an average of 4:27; if each repair worked
only half the time, 4:27 and 4:46.

## Where the time goes

| Part | Now | Can it shrink? |
|---|---|---|
| Landing to release, burn before Vortex 3 | 145-166 s | To about 150: the fourth spark appears at 130 to 149 s and walks 11. |
| The same, burn after Vortex 3 (11 pulls) | 192-239 s | **Yes** |
| Release to 50%, then to untouchable | 7 + 23 s | Hardly |
| Adds, then the script | 40 + 25 s | Little (below) |
| Phase three without 1 health (6 pulls) | 45-133 s | Yes, by having all four pools |

The wait at 55% ("raid stopped", 22%) is the fourth spark's timer: 10-15 s, then 20-30 s each, 25 s more per Vortex
(`boss_malygos.cpp:407`, `:440`, `:460`). More damage before it helps only where 55% comes after 145 s (change 3).

## The changes

All only with the setting on.

### 1. Bring a held spark as soon as the grips are ready (average 5:05 to about 4:30)

**Now.** The third spark comes just before the second Vortex (105 s) and is often banished on its way, 19 to 48 yd from him. After the
landing (119 s) both Death Knights have their grip. Only the warlock who holds the spark can end his Banish, by casting it again from 30 yd.
If he happens to stand near enough, the spark is fetched at 119-123 s. If not (29 to 56 yd off), nobody moves until the Banish has under
10 s left: the fetch comes at 127-138 s, once at 165, and the grips return at 162-173 s. The release closes at 166.5 s, 12 s before
Vortex 3.

| Third spark fetched | Pulls | Burn after Vortex 3 |
|---|---|---|
| By 123 s, or already on the spot | 18 | 3 |
| 127 s or later | 12 | 8 |

**Instead:**

1. After a Vortex landing, a held spark that is off the pool spot is treated like one whose Banish is about to end, if the
   grips it needs are ready and the next Vortex is over 10 s away: its warlock steps to within 28.5 yd, the Death Knight to his place,
   the Banish ends early, the grip follows. Same steps and places as today, 7 to 15 s sooner.
2. A spark from the tank's side further than about 31 yd from him has no route today (`FetchRoute` stops at 34 yd from the side place):
   in three pulls no Death Knight set out. He goes to the side place first, then the Banish ends and he grips when the spark walks into
   reach.
3. **No grip for a spark already on the pool spot** between the second Vortex's landing and the release, unless it is under 14 yd from the
   centre (now 16). Four pulls spent one at 128-134 s on a spark 15.6 to 16.0 yd out; it was missing for the fourth.
4. When a spark flies to a side place, the warlock who will banish it steps into reach. In eoe26 all stood 31 yd off and the
   fourth spark was lost: 6:13.

**Source:** our own pulls (most fetch at the landing already) and the boss script. **Arithmetic:** a fetch at 120-127 s has the grips
back at 155-162 s, which saves 30 to 80 s of waiting, and up to 120 s of phase three where a pool was missing.

**Replay** on all 30 pulls: recorded spark spawns, sides, grip cooldowns, and the real walks from where each stood. Its model of
today is within 2 s of the recorded release in 15 of the 19 early burns, and puts 6 of the 8 late ones past 166.5 s.

| | Median | Average | Pulls over 4:50 |
|---|---|---|---|
| Recorded | 4:38 | 5:05 | 14 |
| Changes 1 to 3 | 4:21 | 4:27 | 3 |
| Each repair works half the time | 4:27 | 4:46 | |

By design: A 4:34 to 4:26, B 4:48 to 4:15, C 4:46 to 4:24. The biggest: eoe13 8:04 to 4:29, eoe27 8:01 to 4:33. A fetch
3 s later than planned leaves two more pulls late.

**Risk.** The spark is loose for a second or two, as at every fetch now; eoe29 makes it by under 1 s. eoe11 and eoe15 stay late: they
lost an early spark at the second Vortex.

**Start at** `EoESpeedKillSparks.cpp`, `PlanHeld` (`nearEnd`, and the reach check before `EndEarly`), `FetchRoute`, `PlanWalking`
(the `grippedAt` branch); `EoEData.h:164`.

**Must move:** third spark fetched by 128 s in 27 of 30 pulls (20); burns before Vortex 3 in 25 of 30 (19). **Back out** at 19 or
fewer, or if a spark freed at a landing reaches him in more than 2 of 30 pulls.

### 2. No pet stuns a spark in a Death Grip (about 80 s in 2 to 4 of 30 pulls)

**Now** the Felguard's Intercept, the ghoul's Gnaw or a hunter pet's Charge stops the gripped spark in the air.

| Stun or root within 0.8 s of the grip | Grips | Missed |
|---|---|---|
| Yes | 7 | 7 |
| No | 195 | 1 |

At the release 5 of 20 grips missed. That cost eoe2 (5:57) and eoe14 (5:29) their fourth pool. Change 1 brings more grips at
the release, so it needs this one.

**Instead:** bots' pets have those three abilities off autocast from the pull until the burn, the end of the fight or a fall back to the
normal strategy. Real players' pets are never touched. Pets still attack, and go on the Lords.

**Source:** our traces; precedent `HoldFgPetBuffs`, `FestergutTargets.cpp:101`. A guardian (temporary ghoul) keeps its autocast elsewhere,
`PetsAction.cpp:112`. **No replay:** the table is the test. **Risk:** low, sparks are chained anyway.
**Start at** `TickMalygosSpeedKill`, `EoEEncounter_SpeedKill.cpp:633`. **Must move:** missed grips to 2 or fewer in 30 pulls (8).
**Back out** if they stay at 6 or more.

### 3. Melee reach him wherever he parks (4 to 22 s in 3 of 30 pulls)

**Now** he parks 11.6 to 12.9 yd from the centre after the first Vortex in 7 of 30 pulls, up to 7.3 in the others. Melee leave the pool spot
by 7 yd at most, so in those 7 they stand 25 yd from him, beyond their 22.8, and **deal almost nothing until the second Vortex**: rogues
and warriors under 100 a second, not 7,900. He is then at 66-72%, not 54-63%, and in eoe5, eoe8 and eoe18 the raid waits for 55%, not for
the spark.

**Instead** the slide until 55% may be up to 14 yd, still ending 19 yd from him and still behind him. The burn's 4 yd stay.

**Source:** our pulls. **Arithmetic:** eoe5 4:40 to 4:18, eoe8 4:16 to 4:04, eoe18 about 4 s; eoe29 and eoe25 reach 55% before the
fourth spark, without which no warlock swaps for it. **Risk:** 14 yd back to the spot at 55%,
2 s; the threat brake works as in the other 23 pulls.
**Start at** `EoEData.h:137`, used in `EoEEncounter_SpeedKill.cpp:716`. **Must move:** 63% or less at the second Vortex in 28 of 30 pulls
(23). **Back out** if the breath hits melee, or the damage dealers' threat cap fails in more pulls than now.

## Attacked and dropped

- **Spread the ranged over the Scions.** From 20 s into phase two 84-98% shoot the same one, often with two in reach. The replay (last add
  at 40.9 s, 39.6 recorded) wins only 0.2 to 3 s, too small to see in 30 pulls.
- **Release when the fourth spark appears** (10 s sooner): about 8 s with three pools cost 5% health, and half the burns
  reach 1 health with a second or less to spare.
- **A longer melee slide in the burn:** he is 10 yd or more off in 8 burns, which then need 4.1-5.1 s to 50%, not 2.4. But 7 yd would
  reach him in few of them and leaves the pools.

## Order of building

All three in one window, setting on, 25 only, 30 pulls: each has its own figure, and change 1 needs change 2. Add to `malygos.py --speed`:
the fetch of the third spark after the second landing, stuns within 0.8 s of a grip, his health at the second Vortex and his distance from
the centre before it. Update "Holding sparks" and "Places" in `eye-of-eternity.md`.

**Places** (map 616, height 266.1): only the melee's is new, on the line from the pool spot to him, 6.7 to 7.4 yd from the centre
(754.395, 1301.27). Bots on foot stood on all 36 bearings from 6 to 18 yd out in these pulls. The rest are today's.

## For the user

- No ruling is in the way. The guide caches hold nothing on him.
- **The moment of the pull:** he lands after 3 to 6 s when it comes while he flies (under 90 yd out, 12 pulls), after 13 to 19 s when he
  is at one of his side points (18 pulls). Pulling only in flight saves about 10 s in those 18. But the test tool
  (`mod-dungeon-clear`) clicks the Focusing Iris, not this strategy, and the fight itself stays as long. Should it wait?
- Parking him nearer the centre would help change 3 and those 8 burns: for `raid-positions`, not needed now.
