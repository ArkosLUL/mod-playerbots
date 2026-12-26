# The Lich King, 25 normal, round 49: tactics

From window 229's 30 pulls (designs A, B, C, ten each). **M** measured, **S** sourced, **G** guess. Code is under `src/Ai/Raid/ICC/LichKing/`.
"Harvest" is Harvest Soul: he drains one non-tank for 6 s, who then fights inside his sword.

## 1. Answer

- **Damage is enough, survival is not.** Phase three starts at a median 8:11 with 39% left. Reaching 10% before the 15:00 Berserk needs 57k damage a
  second; 20 or more alive do 65k, so 10% at about 14:06. But 20 stay alive for 67 s of the 355 needed (M).
- **The cause is the failed Harvest:** 27 of 44 with 18 or more alive. It triples his damage for 15 s: 15.8 deaths a minute, against 2.0 otherwise
  with both tanks up and 3.3 with one (M).
- **One pull was won and booked as a wipe:** 233 reached 10% at 14:30 with 13 alive (M, section 3).
- **Together** the changes should lift Harvests won from 39% to about 70%, and pulls reaching 10% from 1 to perhaps 3 to 8 of 30 (G).

## 2. The changes

### 1. Win the fight inside the sword

**Now.** 12 to 15 s in, the Spirit Warden channels Soul Rip on Terenas, 180k over 8 s. Damage dealers only kick, healers only dispel. Healers
heal Terenas to 80%, then stand idle.

| 15 or more alive, 22 pulls (M) | Came back |
|---|---|
| Damage dealer who stopped the Rip | 11 of 13 |
| Damage dealer who did not | 8 of 21 |
| Healer | 0 of 8, five at the 60 s limit |

**Instead,** in phase three:

1. *Arms warrior* (0 of 3): Berserker Stance on arrival, kept inside; Pummel fails in Battle Stance.
2. *No kick ready:* a stun once the Rip runs: Hammer of Justice, Holy Wrath, Bash (bear form first), Shadowfury, War Stomp.
3. *Healers:* break their own cast to dispel. Restoration shaman: Wind Shear; druid: Bash.
4. *Healers:* Terenas to full, then damage on the warden, back to him under 80%.

**Source.** The Rip "must be interrupted or dispelled", healers keep Terenas alive, his damage grows with his health (S,
`build-icc-wt/_guides/text/the-lich-king.wowhead.md:150-153`). The warden is immune to fear and horror, not stuns (S,
`docs/plans/icc-test-runs/facts/the-lich-king.md:1146`). Healers hitting it is our own step (G): three who dispelled both Rips still ran out of time (M).

**Arithmetic.** Lost inside: 8 healers, 9 damage dealers with an unused stop, 4 demonology warlocks without one, 2 others. At 50% and 85%, 11 more
come back (G).

**Replay.** The table. By design A 2 of 9, B 15 of 23, C 2 of 10: B has more kicks. None for healer damage, which was never tried.

**Risk.** Hammer of Justice may be on cooldown. Heroic has no warden; 10 normal is the same.

**Start.** `Jobs/LichKingFrostmourne.cpp:36`, `:163`; `ReadyStun`, `Jobs/LichKingControl.cpp:178`.

**Must move.** Back of those who entered, 18 or more alive: 17 of 32; aim 3 in 4. **Out** at half or less over 20.

### 2. Bring the victim through the drain

**Now.** Six ticks of about 11.6k on 27k health, and no code knows the victim. Survivors got 51k healing from four healers, the dead 13k from
two; nobody got an outside cooldown (M).

**Instead,** on normal (Harvest comes 14 s after the second Quake, then every 75 s):

1. Priests shield non-tanks in the 8 s before, as on heroic.
2. From the cast two raid healers (one at 10) heal only the victim, even at full health.
3. One Hand of Sacrifice or Pain Suppression, if another outside cooldown stays ready for the next Soul Reaper.

**Source.** Shields before Harvest: real raids' habit (S, `docs/plans/lich-king-video-study/facts/kills-phase3.md:234`). The rest is
arithmetic (G).

**Replay,** 53 drains, deaths; today's plan gives 19 for 16 recorded:

| | A, 10 | B, 26 | C, 17 | All |
|---|---|---|---|---|
| Recorded | 1 | 7 | 8 | 16 |
| Shield | 1 | 8 | 8 | 17 |
| and survivors' healing | 0 | 6 | 3 | 9 |
| and a 30% cut | 0 | 0 | 0 | 0 |

With a third less healing the last line is 4. A cooldown was ready in at most 37 of 53 (M).

**Risk.** Two healers off the raid for 6 s. Tank healers stay.

**Start.** `Jobs/LichKingInfest.cpp:229` (false on normal; its 100 s is 75 there); `Jobs/LichKingHealers.cpp:247`; `Jobs/LichKingSaves.cpp:351`.

**Must move.** Dead in the drain: 12 of 44; aim under 1 in 10. **Out** at 1 in 4, or his tank dead in over 1 in 5 covered Reapers (7 of 63 now).

### 3. Save his tank after a failed Harvest

**Now.** His swings go from a median 27k to 77k before mitigation. A tank dies within 20 s in 21 of 27 failures; 32 of 67 had no save running (M).

**Instead,** while he has Harvested Soul (72679, 74318, 74319, 74320) or the victim has just died: his tank presses its strongest button at
once, the best outside cooldown follows as it ends. Pick 9 of 433 (a strong save in the 5 s after a Soul Reaper) rides along.

**Source.** "Will likely one-shot your tank" (S, same guide, line 153). Tanks take an outside cooldown on top of their own (S, `kills-phase3.md:145`).

**Replay,** 28 failures, first tank dead in 27 with today's plan: with 40% less damage from the first second, 6 (A 1 of 8, B 2 of 7, C 3 of
13). An upper limit: it stops at the recorded death, and saves aren't always ready.

**Risk.** Nothing left for the next Reaper. Ruling 414 holds: these hits kill. Heroic the same.

**Start.** `Jobs/LichKingSaves.cpp:138`, `:150`, `:351`.

**Must move.** Tank dead within 20 s: 21 of 27; aim under half. **Out** at 3 in 4, or the Reaper limit above.

### 4. A second winter side the raid can reach

**Now.** The side is chosen by the ways out from *him*, and again during the first second. In 222 and 224 (both A) it turned to 270° and the raid ran
through a puddle: 32 dead (M).

**Instead,** measure from the raid's middle, and leave the first choice only if its way is fouled. No new places.

**Source.** The side furthest from any puddle (S, `kills-phase3.md:232`).

**Replay,** 29 winters: the way passed 2 and 3 yd from a puddle's centre in those two, 11 yd or more in the rest. From the raid, the best side had 10 and
12 there. Just keeping the first choice would have fouled 182.

**Risk.** Small; both difficulties.

**Start.** `Jobs/LichKingStands.cpp:126`, `:742`; `State/LichKingTick.cpp:268`.

**Must move.** Dead in a winter's first 12 s: 36 in 29; aim under 5. **Out** if a puddle on the way kills five again.

### 5. Looser under Vile Spirits: for `raid-positions`, not this round

The free tank takes 6.6 of 9.7 bursts a wave; the rest hit a 4 yd stack, up to 13 at once. Real raids stand tight only behind a player who takes them, else loose
under shields (S, `kills-phase3.md:221`). Replay, 200 bursts: 430 hits for 459 recorded, 274 at 6 yd, nearly all of the gain in B. But today's 6 yd
layout reaches the soaker's place.

A wave costs 175k damage, 73k on the soaker; killing one takes 2.6M (M). The unsoaked waves had no living second tank: changes 1 to 3 mend that.

## 3. For the lane to carry over

- **Kills:** `tools/botobs/bosses/the_lich_king.py` needs `pull_outcome` (as `freya.py:278`): his outro reached is a kill, and Fury of Frostmourne's
  deaths don't count.
- **Val'kyr drops:** the board is right (32 falls, 23 in A), the window reader's 9 wrong: `carry_rows:2858` leaves out passengers of a Val'kyr killed
  past the edge. Count `valkyr_drops:4355` rows with `past`.

**Round 48: nothing goes out.**

| 25N (before) | Now | Aim |
|---|---|---|
| second winter deaths (8.1) | 2.9 | met |
| a puddle's (150) | 29 | missed: change 4 |
| his strip's (22) | 4 | met |
| sixth death after it | 24 of 30 | met |
| bursts on three or more (95 of 445) | 96 of 1032 | missed |
| Spirit Burst deaths a pull (7.3) | 7.7 | missed |
| free tank dead in a wave | about 1 in 10 | in bounds |
| killed by a spirit (29) | 45, 32 in three broken raids | missed |
| Soul Shriek (46 in 22) | 29 in 28 | missed |
| first swings (10) | 17 of 180 | missed |
| 25H: freed a wave; over the edge (0.64; 16.3) | 0.74; 15.7 | just missed |

## 4. Order

Changes 1 to 4 and both counting faults in one round: each has its own figure. Change 5 alone, later. On heroic only 3 and 4 act.

## 5. For the user

- **Rulings in the way:** none. Pick 12 (70% reached 6 to 15 s sooner) meets "the 90% threat brake stays" and is left out.
- **The test harness ends a won pull:** a wipe once all are dead for 15 s (`mod-dungeon-clear/src/TestRun/DcTestRunVerdict.h:61`), while the script
  raises the raid after about 2:40. May it wait during his outro?
- **Demonology:** no source names its stop for Soul Rip.
- **A video** of a healer inside the sword on normal would settle change 1's step 4.
