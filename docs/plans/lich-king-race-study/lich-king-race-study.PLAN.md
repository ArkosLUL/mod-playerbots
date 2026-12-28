# The Lich King 25 heroic, fourth study: the race against the Berserk

The user's ask (2026-12-28): "Let's do a new round of research for LK 25 heroic". Research only, no code changed. It builds on the
[whole fight](../lich-king-video-study/lich-king-video-study.PLAN.md), the [Val'kyr phase](../lich-king-valkyr-study/lich-king-valkyr-study.PLAN.md) and the
[third study](../lich-king-endgame-study/lich-king-endgame-study.PLAN.md); words as in the [boss doc](../../raids/icecrown-citadel/the-lich-king.md).

## Status

2026-12-28: the user picked proposals 1 to 7, in this order: 1 (the core fix) first, then 2, 3 and 4 in one round, then 5 and 6 in one round, 7 only once 2
holds. 8 is not picked. AzerothCore has a fix for the bug of 1 in an open pull request (#29058), so none of our own goes there. His health stays at 1.3: the
user was asked and gave no word.

- **1 works** (window 278): the second winter's first spirit came 1.0 to 1.7 s after its cast in 52 of 52 pulls, on the platform; 47 of 49 were late without it.
  The dead of the second windows are not counted yet. The line is uncommitted in the core's working tree, the user is asked whether to commit it.
- **2 to 4 are round 73** (`215921d2f`, window 279) and stay: the first 25 heroic kill, a median 29% left, 39.5% before.
- **5 and 6 are round 74** (`f1305a8f3`), not pulled yet (window 281).
- **7 waits:** 2 just missed its "Works if": a button on 86% of strikes and 82% of landings, and a strike killed in 10%, not under 8%. Judge again on window 281.

Data: 120 pulls at 25 heroic, windows 265, 267, 268 and 271 (newest build `8e31f5fac`, rounds 69 and 70 in, 71 not).
Sheets: [the windows between two trips](facts/windows.md), [phase two](facts/phase-two.md).

Rounds 71 and 72 are not in this data. 71 is out again (`fa6d0178e`). 72 (`0ef28c485`) keeps the Defile at his return off the raid's way, which lets healers
reach his tank sooner; it builds none of the proposals. So judge 2 to 4 against pulls with round 72 in, not against the figures here.

## Result

1. **The best pull was 3% short:** 13.0% left at 14:59 with 24 alive (window 271, pull 71). 12 of its 30 pulls lasted to the Berserk.
2. **A bug in the core ruins the second window.** The second winter's first Raging Spirit falls 841 yd through the missing floor and comes back 168 s later,
   at full health. Windows with it: 14.6 dead, 2.7M off him. Without it: 5.5 dead, 6.9M.
3. **His tank has no button when Soul Reaper lands.** The saves ahead of a blow are switched off in phase three. 89 of 162 strikes hit a bare tank, though the
   raid's own buttons would cover 157.
4. **The free tank chases the Vile Spirits from behind.** Meeting them where they come down cuts the dead of a first landing from 1.6 to 0.6.
5. **At 1.3 health even all of it rarely kills.** He must lose 200k a second in every second he can be hit. The full raid makes 222k, phase two 136k.

## Where 120 pulls end

| Step | Pulls that reach it | With 15 or more alive | Pulls that end in it |
|---|---|---|---|
| Phase one | 120 | 120 | 0 |
| First winter | 120 | 119 | 2 |
| Phase two | 118 | 115 | 35 |
| Second winter to the first return | 83 | 82 | 5 |
| First window | 78 | 58 | 33 |
| Second window | 45 | 36 | 15 |
| Third window | 30 | 16 | 22 |
| Fourth window | 8 | 2 | 8 |

Phase one takes 178 s, the first winter 72 s, phase two 273 to 303 s, the second winter with its Quake 77 s, a trip into the sword 49 s, a window 55 to 57 s.

## The race in numbers

- The Berserk comes 900 s after the pull. In the two winters, the Quake and three trips, 296 s in all, nobody can hurt him. That leaves 604 s for 120.7M: 200k
  a second at 1.3 health, 177k at 1.15, 154k at the original.
- With 18 dealers standing and hitting him the raid makes 222k. Phase one gives 225k, phase two 136k as the Val'kyrs take the rest, a window 71 to 136k.
- After an average phase two 133 s are left for the last 40.2M, that is 302k a second. After the best one (201 s) it is 179k: only a pull with a fast phase
  two can win.

**Model** (`race.py`, `race3.py`): it draws every step from the real pulls and gives back what they did, 39.5% left at the median against 39% and 29.8% in
the best tenth against 24 to 32%. Each row is on top of the one before. All figures **Estimate**.

| | Best tenth, 1.3 health | Kills at 1.3 | at 1.15 | at 1.0 |
|---|---|---|---|---|
| Now | 29.8% | 0 | 0.1% | 0.9% |
| 1 | 27.4% | 0 | | |
| 2, 3, 4 | 25.4% | 0 | 0.6% | 5.6% |
| 5, 6 | 25.0% | 0 | | |
| 7, 8 | 22.3% | 0 | 2.4% | 9.7% |
| and phase two in 240 s, 95% of pulls get through it | 17.7% | 0.8% | 7.2% | 18.1% |

It keeps today's share of pulls lost in phase two, so it is on the careful side: the gains of 2 and 3 in pulls saved early are only partly in it.

## Proposals

### 1. The late Raging Spirit: fix the core (first)

- **Now:** the second winter destroys the platform for 1.5 s (`instance_icecrown_citadel.cpp`, `EVENT_REBUILD_PLATFORM`). He casts the first Raging Spirit 0.4
  s after the winter lands, so the summon (69201, 5 yd/s) finds its landing point on the ground 841 yd below and flies 168.3 s. 37 of 37 late spirits came
  168.2 to 168.5 s after the cast. Upstream's `3617be43d` (#27195) only moves it back up once it has landed.
- **Meanwhile the raid stands idle:** seconds 4 to 28 of the second winter have no target for 72 to 100% of dealers.
- **Change:** the floor stays while the platform is destroyed: `platform->EnableCollision(true);` right after
  `SetDestructibleState(GO_DESTRUCTIBLE_DESTROYED)` in `instance_icecrown_citadel.cpp`, as in #29058. Only that line, not its new timings. Not tested here
  yet. The spirit then comes at second 5, as in the first winter, where the raid shoots it from second 15 on and it is dead by 36. Strategy: nothing new
  known, check that the tank pickup and the targets take a spirit that early on the way out.
- **Worth:** the second window from 2.7M to about 6.9M off him and 9 fewer dead, 1.3M more leftover spirits in the first (**Estimate**). About 2% of him.
- **Corrects the third study,** which advised to leave the bug alone because a fourth spirit in the winter would hurt. It hurts more in the second window.
- **Upstream:** AzerothCore's current code has the bug too, and its open issue #24171 ("1st spirit only, 2nd transition") looks like the same fault. Its open
  pull request #29058 (platform timings) holds the line since 2026-12-26 but does not name the spirit. It is approved, and on hold until its author has
  heroic sniffs for the timings. Once it is merged, our own line goes.
- **Works if** no spirit comes later than 10 s after its cast, and second windows begun with 15 or more alive lose 6 or fewer. **Back out if** the first
  window's dead rise by more than 2 a pull.

### 2. One plan for the tank buttons in phase three (one round with 3 and 4)

- **Now:** a window has two Soul Reapers and one or two landings of Vile Spirits. `PredictsSaves` (`LichKingPredict.cpp`) is true in phases one and two only,
  so in phase three a button follows Soul Reaper's strike instead of meeting it. Half the presses fall in no danger at all.

| 87 windows with 18 or more back | Moments | With a strong button | Dead with, without | Coverable |
|---|---|---|---|---|
| Soul Reaper's strike | 162 | 73 | 13 of 73, 22 of 89 | 157 |
| His haste after it, on the next tank | 136 | 102 | 4 of 102, 4 of 34 | 132 |
| Vile Spirits land on the free tank | 100 | 42 | 3 of 42, 11 of 58 | 100 |

- From half health up a strike kills 2 of 62 with a button and 15 of 78 without. Under half health it kills 18 of 22 either way.
- **Change:** in phase three every strong button is booked ahead for these three moments, in the order they come: a tank's own first, the one that is ready
  again soonest, then an outside one. Pressed about 1 s before. Nothing else may spend one, but for a tank under 25%. Healers bring the holder above half
  before a strike.
- **Coverable** is a replay with the real cooldowns, only living casters in reach. Without Divine Sacrifice 374 of 398, without Guardian Spirit too 342.
- **Worth:** about 20 of the 57 tank deaths on these moments, 0.7 tanks a pull. A dead tank costs up to 4M, so 2 to 3M a pull (**Estimate**, the upper end).
- **Walking:** none.
- **Works if** 85% of strikes and landings have a button and a strike kills in under 8% (now 22%). **Back out if** strikes with a button from half health up
  still kill 1 in 10.

### 3. The free tank meets the Vile Spirits (same round as 2)

- **Now:** he runs to where a spirit is. They fly a straight line from 15.5 yd up at 6.1 yd/s and burst only on the last 18 yd, so he runs behind them at 7
  yd/s and half the bursts hit raiders.
- **Change:** he goes to the point on a spirit's line to its victim where it is 4 yd up, the one that runs out first, and looks again every 0.5 s. Not under
  50% health. Taunts as today. Script in [the sheet](facts/windows.md), "Rule 1 as a script" (`LichKingVile.cpp`, `LandingVile`, `VileWalk`).
- **Worth, replayed:** dead a landing 1.59 to 0.57 (first window), 1.39 to 1.05 and 2.08 to 0.97 (later). 3.6 lives a pull, 1.3M (**Estimate**).
- **Needs 2:** more bursts land on him, without a button he dies in 5 to 14% of landings.
- **Walking:** his 76 yd become 62, nobody else moves.
- **Works if** 65% of the bursts before the next cast hit tanks only (now about half) and Spirit Bursts kill 1.5 or fewer a window (now 3.2). **Back out if**
  he dies in more than 1 of 10 landings.

### 4. The tank with a leftover Raging Spirit crosses first (same round)

- **Now:** he crosses among the raid, and the Soul Shriek hits it: 30 of the 45 shriek deaths in 40 first windows.
- **Change:** at his Vile Spirits cast that tank sets off at once, 14 yd to the side away from the casters (`LichKingStack.cpp`, `LeftoverSpot`;
  `LichKingWalks.cpp`).
- **Worth, replayed over 59 shrieks:** raiders in the cone 2.4 to 0.6. 0.5 lives a pull. **Walking:** his 6 yd more.
- **Works if** 10 or fewer die to shrieks in the crossing in 30 pulls. **Back out if** a spirit is lost on the way in more than 1 of 10 crossings.

### 5. No area spells on him while nobody has to be freed (phase two)

- **Now:** a siphoning Val'kyr hangs 15 to 20 yd off him with 8 yd of reach. Two of them and he count as three targets, so mages, hunters, shadow priests and
  balance druids switch to area spells for 174 caster seconds a pull. Siphoners take 28.9M of the 95M dealt in phase two, though nobody may shoot them (463).
- **Change:** the hold on area channels (`IsLkChannelHeld`, phase one only today) also holds in phase two while no Val'kyr that must be freed is carried or
  coming, with flamestrike, fan of knives and swipe added. **Never during a carry:** there it makes phase two 3.6 s longer.
- **Worth, replayed:** 6.9 s off phase two, better in 82 of 83 pulls. **Walking:** none.
- **Works if** area casts in the calm fall under a fifth of today's. **Back out if** phase two gets longer in the same comparison.

### 6. Leave the last wave when he is 20 s from 40% (same round as 5)

- **Now:** a wave is ignored from 41% on. One grabbed at 40.4 to 41.0% costs 7.6 s and 0.07 dead, one at 41.1 to 42.5% 32 s and 1.2 dead.
- **Change:** ignore it when his health above 40% is worth 20 s or less of the living dealers' damage (10.8k each). Stuns and slows go on (`PUSH_PCT`,
  `LichKingValkyrs.cpp`, `LichKingCooldowns.cpp`).
- **Worth, replayed:** used in 18 of 83 pulls, 13 s each, their dead from there on 0.29 to 0.11. **Walking:** less.
- **Risk:** flights longer than 9 s without anybody shooting are not in the data, so start at 20 s, not more.
- **Works if** an ignored wave costs 0.3 dead or fewer. **Back out if** it costs more than 1.

### 7. Nobody shoots the leftover spirits, the free tank holds them (own round, only once 2 holds)

- **Worth:** 3.4M more off him in the first window, up to 2.5M net, the largest single gain in the windows (**Estimate**).
- **Why not now:** holding two of them he dies in 39% of landings as buttons go today, with a button at every landing in 0 to 3% (model). Shrieks cost about 2
  more dead a pull, healers carry 8 to 14k a second more, neither replayed in full. No filmed raid does it.
- **Works if** the first window takes 9M off him (now 6.3M) with no more dead tanks. **Back out if** the free tank dies in more than 1 of 10 landings.

### 8. A damage potion before he attacks (small)

- **Now:** every dealer drinks its one potion 6 to 10 s into the fight. One drunk before combat does not count towards the one a fight, so the second falls
  away.
- **Change:** one about 1 s before he attacks, the start is known from Tirion's speech, and the second in the second Val'kyr wave with Bloodlust.
- **Worth:** about 0.5% of him each, 2 to 3 s (**Estimate**). The pre-pull countdown already has the step, but he has no countdown.

## Next upstream merge: faster Val'kyrs

AzerothCore merged #29103 on 2026-12-23: a Val'kyr carries at 6.0 yd/s instead of 5.6 on heroic, 3.0 instead of 2.8 when slowed, from sniffs of the Classic
servers. Not on this server yet. Replayed over our grabs: 57 more over the edge in 115 pulls, 0.5 a pull. Whoever merges it changes `CARRY_YD_PER_MS`
(`LichKingReturns.cpp`) and `CARRY_SPEED` (`LichKingValkyrs.cpp`) with it, and judges phase two against new pulls only.

## Ruled out, with numbers

| Idea | Why not |
|---|---|
| The Berserk timer is wrong (the core has a commented delay in both winters) | TrinityCore removed that delay in 2017 as a fix, DBM counts 900 s from the pull, filmed kills had seconds left at 14:37 and 14:58 |
| Fight on after the Berserk (taunts, immunities, running) | he kills one every 0.8 s from his first swing on; 15 pulls took a median 0.4% off him, the best 3.0% in 84 s |
| A faster end of phase one | 14.5 s from 71.6% to his walk, about 6 s of them the wait for Infest (402), which saves lives; the Shamblings must die |
| A faster first winter | dealers hit something in every second of it, 200k a second; 44% of a spirit is left at the Quake, more only with more damage |
| Damage over time spells before the trips | he loses 0.1 to 0.5M in a trip |
| Single target spells during a carry, another calling order, longer stuns, dragging him nearer | see [phase two](facts/phase-two.md), "Looked at and left out" |
| Casters beside the melee, tanking him nearer the middle, crossing before the sword | see [the windows](facts/windows.md), "Ruled out" |
| Melee stay on him 4.5 s into his Vile Spirits cast | only 0.15 to 0.2M a later window, from 8 windows |

## Open

- **His health multiplier.** At 1.3 no set of proposals brings kills in the model, at 1.15 a few, at 1.0 about one pull in ten to one in five. The user has
  kept 1.3 so far; only they change it.
- Why 35 of 120 pulls die in phase two: luck of the grabs first, deaths in the first waves second. Round 71 (warlocks, hunters and mages apart) did not
  help: more of them died to Infest, for no more damage.
- Under half health a strike kills whatever button runs (18 of 22). How the holder gets there is not traced.
- The button plan is a replay on recorded strikes. A tank that lives longer meets more strikes, and Divine Sacrifice needs its own group, which the traces do
  not show.

## Boundaries

- Rulings that stand: 1.3 health of the Val'kyrs (443), nobody shoots siphoners (463) or Vile Spirits (465), no stuns, knockbacks or Army of the Dead on those
  (94), Bloodlust in the second wave (460), no cheats (405), 2 tanks, 5 healers, 18 dealers, default talents, Lay on Hands as it is.
- The core fix of 1 needs a server build, so it goes in between two windows of the loop.

## Files

`D:/OBSRecordings/lich-king-study/replay4/`: `lib4.py` (loader), `led.py` (steps of each pull), `wint.py`, `wone.py` (second and first winter), `late1.py`,
`latecost.py` (the late spirit), `budget.py`, `budget2.py` (tank buttons), `bers.py` (after the Berserk), `p1end.py`, `pots.py`, `race.py`, `race3.py`
(model), `web/` (upstream's script, #29103), `h1/`, `h2/` (the sheets' scripts). Run with `A:/Whisper/venv/Scripts/python.exe`.
