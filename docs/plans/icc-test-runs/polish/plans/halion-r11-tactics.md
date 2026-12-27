# Halion 25 heroic, round 11: plan

Data: 60 pulls (window 250: 8 kills, 251: 3). "Outside" is the physical realm, "inside" the twilight realm, "full raid"
20 or more alive. Every line is `measured` on these pulls unless marked `sourced` or `guess`. Code paths are under
`src/Ai/Raid/RS/Halion/`, guides under `_guides-rs/text/`.

## 1. Answer

- Today's plan wins 11 of 60. A raid that loses nobody kills him at 7:46 (setup A), 8:02 (B) or 8:03 (C), median of 13-15
  pulls each, range 7:11-8:44. The Berserk is at 8:00: 22 of 42 make it.
- Raids fall in one chain in phase three. Of 49, about 18 start with the inside tank, 10 with the outside tank, 10 with
  a loose Inferno. Survival comes first, time second.
- Half of the tank deaths come while a dragon hits at corporeality step 7 or higher, 15% of the time.
- The changes should save about 16 raids; at 22 of 42 in time, 8 more kills: 19 of 60 (`guess`).

**Round 10's table**

| Change | 250 / 251 | Verdict |
|---|---|---|
| 1 clump | Cleave deaths 19 / 18 (37 before); beam hits 0.04 / 0.12 a minute (out 0.07) | stays: half of 251's hits are pull 724_98; without it 0.06 |
| 2 Expose Armor | 81,73 / 80,72% (aim 85) | stays |
| 3 stop for corporeality | stopped 13 / 26 s (out 20) | outside: change 1 replaces it; inside: stays. 26 s of one dealer is 1.5 s of the raid, so the limit was too strict |
| 4 externals held back | tanks dead 80 / 91 (out 80) | stays: replay 23-24 deaths with it, 26 without. It cost no tank and saved none |
| 5 Sacrifice from 90% | 3 of 67 / 3 of 70 healers dead | stays: no outside tank died because of the 90% |
| 6 carriers | 5 / 6% dead | stays, change 4 adds to it |

**The 20 s before a tank dies** (53 deaths, full raid): from 85% health to dead in 4.4 s outside, 1.8 s inside. 48 had no
own cooldown left, 2 an external ready. Healers were in range (95%), rarely walking or out of mana. The next tank has the
dragon after 0.5 s outside, 8.7 s inside; within 20 s 6 others die in either realm.

| Tank deaths per 100 s | step 5 | 6 | 7 | 8 |
|---|---|---|---|---|
| outside | 0.16 | 0.20 | 1.73 | 2.33 |
| inside | 0.11 | 0.28 | 1.19 | 5.9 |

## 2. The changes

### 1. Outside dealers balance the dragons by what they shoot

**Now:** they pick targets without looking at corporeality; at step 2 or lower every second one stops. Before the outside
dragon reaches 7, 4.4 of 11 shoot Embers, 2.1 the Inferno, 1.7 Halion. The inside dragon reaches 7 in lulls, when 8.9 shoot
Halion.

**Instead,** in phase three, not in the burn:
- Outside dragon at step 6 or higher: whoever would take an Ember takes Halion. At 7, also every second one on the Inferno.
- Outside dragon at step 4 or lower: no more outside dealers on Halion than living dealers inside. The rest take an Ember in
  reach, else stop: at most 6, at step 3 or lower 4.
- Inside, the stop at step 2 stays.

**Source** (`sourced`): `halion.aestu.md:62,69` (stay near balance, switch between Inferno, Halion and Embers),
`halion.totemz.md:138` (prevents tank deaths), `halion.video.md:78,83` (a caller slows the side ahead). Bots have no
caller: each reads the step and its own rank.

**Replay,** 60 pulls; the script's rule matches 862 of 901 recorded moves. Time at step 7+, today's plan: 7.0% outside, 8.4%
inside (recorded 7.9, 7.2). With the change, obeyed 80% of the time: 0.8 and 3.2%. Damage on Halion +4%, stops cost 3.5 s. With
hits scaled to step 6, 9 of 17 first tank deaths at 7+ survive the burst; at step 5, 16. So 8-10 of 40 first tank deaths fewer.

**Risk:** Embers live longer. Normal has none, so there only the stop acts.

**Start:** `Jobs/HalionAdds.cpp:240`, `Jobs/HalionThreat.cpp:125`. **Must move:** time at step 7+ 15% to 5%. **Out:** over 10%,
or over 60 s of dealer time stopped a pull.

### 2. Nothing touches an Inferno before Halion's tank has held it for 2 s

**Now:** "wait until held" binds only the chosen target; area spells and damage over time hit it first (a warlock's in 206 of 210
waves). It cannot be taunted. 35 waves reached the tank late (after 4.2 s) and hold 217 of the 288 Inferno deaths. In nine
waves hunters shot fewer than 3 times, too close or out of range: all late, 95 deaths.

**Instead,** from the landing:
- Outside dealers use no area spell that reaches it and no damage over time on it until he has held it 2 s (today's 14 s
  limit stays). They shoot Halion or single Embers.
- Afterwards the 90% threat brake stops those spells too.
- Hunters keep shooting distance and shoot it under Misdirection. New places, if needed, are the `raid-positions` agent's job.

**Source** (`sourced`): `halion.aestu.md:89` (area damage only after the tank has it), `:36,77`; `halion.wowhead.md:60`. The same
veto works for the Ember tank since round 7.

**Arithmetic:** late waves kill 6.2 each, prompt ones 0.4. From 35 late to 12: about 130 deaths and 6 raids (`guess`) fewer. Cost: 36k
area damage on Embers a wave. **No replay:** the trace does not hold threat.

**Risk:** the brake was rejected before for an Inferno out of the tank's reach; it stays off there.

**Start:** `Classes/HalionMultipliers.cpp:85`, `Jobs/HalionAdds.cpp:85,94,311`. **Must move:** late waves 35 of 210 to 12; waves
killing three or more 27 to 10. **Out:** Infernos held under 85%.

### 3. The next inside tank waits at the portal

**Now:** if beams run or start within his walk plus 4 s, he stays about 33 yd from the portal and sets off when they end.

**Instead,** in phase three he walks there at once and crosses at the first moment with 4 calm seconds.

**Source:** our pulls. **Replay,** 26 cases: he crosses after 5.1 s (median; recorded 8.5), 7.7 s on average (10.4). 71 instead of 58
of the 144 deaths inside then come after his arrival. It saves players, seldom a raid.

**Risk:** the Embers lose their tank sooner. **Start:** `Jobs/HalionPortals.cpp:195,212`. **Must move:** 8.5 to 5.5 s. **Out:** 3
tanks dead within 5 s of arriving.

### 4. A healer with Consumption heals himself while he waits

**Now:** 22 of 146 such healers died in phase three (dealers 3%), 11 still waiting for the 90% dispel. They take 4.4k a second,
get 4.2k, and cast 0.7 of 2.9 spells on themselves.

**Instead:** below 90% his fast heals, shield and heals over time go on himself first; Freedom comes once he stands at his
slot. The 90% gate stays (70% was rejected in round 6).

**Source** (`sourced`): `halion.feral.md:36`, `halion.typeh.md:79`, `halion.wt25.md:129-131`.

**Arithmetic:** one more own heal in the 2.3 s wait lifts him about a quarter (`guess`): some 10 healers fewer dead. With one
healer short the outside tank dies 8 times as often. **No replay:** heals never cast are not recorded.

**Risk:** 2 s without his heals on the tank. **Start:** `Jobs/HalionHeals.cpp:32,99`, `Jobs/HalionCarriers.cpp:379`. **Must
move:** 15% to 7%. **Out:** over 15%, or held over 8 s in more than 12%.

### 5. Three countdown faults

The main tank stands from his taunt until Halion rests (3 of 47 pulls ran on); other tanks leave Halion alone until then (3
of 28); the wait for the first lead lasts its 3 s. No kills or deaths change. **Start:** `Jobs/HalionWalks.cpp:68`. **Out:** 50%
later than 3:57.

## 3. Order of building

One round, separate commits, 2 before 1 (both touch `HalionAdds.cpp`); each has its own figure.

| 60 pulls | Now | Aim | Goes back out |
|---|---|---|---|
| kills | 11 | 19 | no verdict from kills alone: up to 13 more can be chance |
| first tank deaths at step 7+ | 17 | 5 | over 12 |
| raid deaths a minute, phase three | 2.4-2.8 | 1.7 | over 2.8 |
| 25 normal | 59 kills, 4:30 | same | under 57, or after 4:40 |

## 4. For the user

- **The clock:** a raid that loses nobody misses 8:00 in 4 of 13 pulls (A), 8 of 15 (B), 8 of 14 (C). Health at 1.25 instead of
  1.3 would let about 8 of 10 make it (`guess`, simple scaling). The plan keeps 1.3.
- **No source:** the Ember tank inside as a hot spare; the Embers would have no tank.
- **Dropped:** another order of cooldowns, or saving them for a burst: 23-29 deaths each way (the replay finds 23 of 40 real
  deaths, so only a hint). One healer fewer in a realm: 4-8 times the tank deaths.
- **The lost normal pull (724_62):** the 8 ranged stood right, 96-123° off his mouth. Halion turned on a warlock for one Cleave
  while the tank lived. Most likely threat (`guess`): eight threat stops in the 18 s before. One of 60: no change.
