# Halion 25H, round 16: what to change

From 240 pulls, 60 each of rounds 12 to 15. *Step* is the corporeality of a dragon: 5 is even, at 6 or more he hits harder.
*Outside* is the physical realm, *inside* the twilight realm.

## 1. Answer

- Today's plan is fast enough. Kills end at a median 7:15, the Berserk comes at 8:00; none of round 15's 19 kills came after 7:42 (`measured`).
- It loses because a tank dies in phase three. 46 of 60 pulls of round 15 lost one there before 8:00, **35 of them outside** (`measured`).
  Outside a tank dies 0.23 times a minute, inside 0.09.
- Two changes, no walking, no new places: the inside slows down as soon as the outside dragon grows, and a warlock weakens Halion.
- Together about a fifth fewer tank deaths a pull, for 6 to 8% less damage in phase three, about 15 to 20 s. Kills perhaps 19 to 22-25 (`guess`).
- 60 pulls cannot prove that. Judge the round by the figures below, not by kills.

### What kills have by 5:30 and wipes do not (round 15, `measured`)

| | 19 kills | 41 wipes |
|---|---|---|
| A tank dead | 2 | 30 |
| Dead, median | 0 | 16 |
| His health | 20.6% | 25.9% |

- **Healers: no clear difference.** At the first tank death both outside were alive in 98 of about 128, all three inside in 25 of 44.
- **One death hardly matters.** With 0, 1, 2, 3 or more dead by 5:30, 46 of 64, 29 of 45, 6 of 19 and 4 of 31 pulls killed him (all rounds).
- **Step matters most.** Outside tank deaths a minute at step 4, 5, 6, 7, 8: 0.02, 0.13, 0.29, 0.69, 2.59.
- **Cooldowns: none left over.** All run at their limits; another order was rejected in round 11.
- **Design:** kills over 240 pulls A 37, B 25, C 23 of 80 each. Outside tank deaths a minute: A 0.11, C 0.23, B 0.37. B's is the warrior.

### Why Cleave killed more (`measured`)

**Round 15's joint exit is not the cause.** Nobody died to Cleave in the first 15 s after 50%. 42 of the 49 dead fell within 12 s after
*a tank died* (27 of 36 in round 14). Halion turns about 100° to a ranged player, the Ember tank
taunts, and the first Cleave 0.1 to 2 s later goes through the clump. B has most (28) because its
outside tank dies most. Of the 18 "on a walk", 11 are the same; 5 are one stroke inside (A), where the living warrior tank swung round.
A clump cannot move in one second, so the mend is that the tank lives.

## 2. The changes

### Change 1: the inside slows down when the outside dragon reaches step 6

**Now.** Every second dealer inside stops when the twilight dragon is at step 2 or lower, which hardly happens: 3 s a pull. Since one more melee
stays inside from 50% on (your answer 471), the outside dragon stands at step 6 or higher 53 to 64% of the time (33 to 35% before) (`measured`).

**Instead.** Phase three only, before the burn:

| Outside step | Inside dealers who stop hitting the dragon |
|---|---|
| 5 or lower | none |
| 6 | one in three |
| 7 or higher | two in three |

Each bot works it out from the step and its place among the living inside dealers. Tank and healers go on. The burn (from 7:20, or
under 4% health) ends every stop, as today. The outside rule at step 4 stays.

**Source** (`sourced`).
- `_guides-rs/text/halion.totemz.md:138`: stop damage in a realm whose corporeality hits 40% until it is back at 50%, "to prevent tank deaths".
- `halion.kurn.md:97-99`; `halion.video.md:78` (tfp 6:02-6:29).
- `rs-rebuild/facts/video-halion-physical.md:191`: a raid leader calls "Slow DPS Inside!" at 60 (3:38, 6:23).
- Against it: `halion.wotlkt.md:52` calls stopping unnecessary, and no filmed kill shows players stopping.

**Arithmetic and replay** (`measured`). The server's rule replayed on our damage gives 95% of 3127 recorded moves. Today replayed: step 6 or higher
52% (recorded 52), step 7 or higher in either realm 11.9% (12.8).

| Replay | Tank deaths a minute | Step 7+ | Outside at 6+ | Damage a second |
|---|---|---|---|---|
| Round 15 today | 0.329 | 11.9% | 52% | 152k |
| Round 15 with it | 0.264 | 3.2% | 40% | 141k |
| Round 14 today, with it | 0.392, 0.298 | 20.3, 9.3% | 61, 49% | 148k, 135k |

Per design, rounds 14 and 15: A -20%, B -26%, C -21%. Per pull it falls in 87 and rises in 2. The longer fight eats a third of the gain.

**Risk.**
- A like rule at step 3 or lower was removed in round 9 for lack of time (129 s of stops a pull). New since: 75% comes 20 s earlier,
  45 s are spare, and 471 moved the balance. Rounds 12 and 13 replayed gain only 6 to 7%.
- Normal and 10 man: gate it as big and heroic. 25N kills 30 of 30 without it.

**Start at** `src/Ai/Raid/RS/Halion/Jobs/HalionThreat.cpp:139` (`EasesOff`), `:237` (`IsSecondDealer`), `:40` (`EASE_STEP`); the numbers beside
`HalionPlan.h:596` with a test next to `halion_plan_test.cpp:1137`.

| Figure (`halion.py --ahead --window`, 60 pulls) | Now | Aim | Out |
|---|---|---|---|
| a dragon at step 7 or higher | 12.8% | 6% | 12% or more |
| dealers stopped, inside | 3 s | about 190 s | over 280 s |
| median kill | 7:15 | 7:35 | over 7:45, or 3 pulls at the Berserk with 20 up |

### Change 2: a warlock keeps Halion weakened

**Now.** Demoralizing Shout, Demoralizing Roar and Vindication come from the tanks alone. In phase three Halion is unweakened 30% of the time outside, 38%
with a paladin tank. A death knight's dragon (inside in C) is never weakened. No warlock ever casts Curse of Weakness, and each design brings three (`measured`).

**Instead.**
- One warlock, affliction first, casts Curse of Weakness on Halion whenever he is in reach and carries none of the four, and leaves out his own curse.
- **Not while a living warrior tank holds that dragon**: the core keeps only the strongest of these, and the curse would hold back his shout.
- He does so in every phase, in the realm he is in. Inside he casts it once more at 52%, so that it runs up to 2 min on after he leaves.

**Source.** `halion-video-study/facts/kills-inside.md:18` and `:155-162`: something weakens the inside dragon in all 8 raids whose debuffs can be read, four with
a death knight tank (`sourced`). They use Vindication or a shout; the curse is our stand-in, named in that study's `facts/ours.md:41-61` and seen in no film.

**Arithmetic** (`measured`). His swings are 12 to 17% smaller while weakened (paladin outside 35.9k to 31.6k, 4,300 swings). The study found 14 to 16%.
The polish log's "3%" disagrees with both, and I found no method for it. The curse takes 478 attack power, Vindication 574,
so count on 10 to 13% (`guess`). The median killing blow outside is only 5.3k too much.

**Replay.** Swings and Cleaves 10% smaller in the gaps, from 1.5 s into each: 33 of 153 outside tanks live through the blow that killed them, 23 of
them in A and C. This is an upper limit; I count half, about 6% of all tank deaths.

**Risk.** Vindication throws the curse off and he must cast again. One lost Agony is under 1% of the raid's damage (`guess`).

**Start at** `Classes/HalionTriggers.cpp:167` (`RsHalionDemoralizeTrigger`) and `HalionDefinition.cpp:79` as the pattern: a row on "curse of weakness" and an
`e.Block` for his "curse of agony" and "curse of doom". Nothing under `src/Ai/Class`.

| Figure | Now | Aim | Out |
|---|---|---|---|
| physical dragon weakened in phase 3, paladin tank | 61% | 85% | under 70% |
| twilight dragon weakened in phase 2, death knight tank | 0% | 80% | under 50% |
| the same, physical, warrior tank | 79% | 79% | under 72% |

The reader books the curse for 120 s; end its span at the next Vindication.

### Both together

| Figure | Now | Aim | Out |
|---|---|---|---|
| pulls losing a tank in phase three before 8:00 | 46 of 60 | 40 | over 48 |
| outside tank deaths a minute held, 20 or more up (new reader line) | 0.28 | 0.21 | over 0.30 |
| Cleave under a tank, dead | 49 | 38 | none, it follows the tank |

## 3. Order of building

Both in one round: separate code, separate figures. Add the new reader line first and run it on round 15.

Held back, too small for a round: the Discipline priest saves Power Word: Shield for the Meteor crossing, where the outside tank dies 0.5 times a minute
instead of 0.2 (`halion.aestu.md:56`). Replay: 27 saved, 14 new deaths before the mark, in 240 pulls.

## 4. For the user

- **471, one melee more inside.** Its cost is the outside dragon's time at step 6 (change 1). The plan keeps it.
- **B's tanks.** Warrior outside and paladin inside lose 0.39 tanks a minute. Other designs' rates for the swap add up to
  about 0.28, over 240 pulls; the log's "wins nothing" rests on round 14 alone. Your choice.
- **Default talents.** All designs bring a retribution paladin inside, and none ever casts Vindication. Filmed raids weaken a
  death knight's dragon that way. Off limits, so only named.
- **Would settle a point:** a 25H log showing damage per realm at 60%.
