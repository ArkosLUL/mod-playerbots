# The Lich King 25 heroic, round 53: tactics

Read off window 236: 30 pulls on `94dc0dac7`, ten each of designs A, B and C. Rounds 51 and 52 are not judged.
"Let go" means a Val'kyr dropping her player at half health.

## Answer

- Today's plan cannot win, even with nobody dead: at the pace since the pull he dies at 15:59 to 17:03, the Berserk
  comes at 15:00 (measured).
- First wave: 51 of 79 carried players lived (measured). Changes 1 and 3 should make it 59 to 64 (replay). The aim of
  70 is not reached.
- Before the first wave: 25 deaths in 13 of 30 pulls (measured). Change 2 should leave 17 to 19 (guess from the
  counts). The aim of 8 is not reached.
- Damage after the first let-go stays near 4.7% of one's health a second. I found nothing that lifts it to 6.5%: area
  damage and cooldowns end then; walking and switching cost little.

## Where the damage goes (22 full first waves, measured)

The three take 333-352k a second 4 to 10 s after the grab and 199k at 20 s. Stacked, one that is not called still takes
74-77k from area spells; past 16 yd 11-34k. The first lets go a median 12.4 s after the grab. The others are then 25 yd
out with 80-83% health; a let-go beyond about 50 yd kills the player.

## Changes

### 1. Ranged shoot the Val'kyrs from the moment they appear

**Now:** a target is called only once somebody is carried. She appears about 2.9 s before the grab, and no dealer aims
at her until 3.0 s after she appears; 78-80% do at 4.5 to 5 s (measured).

**Instead, phase two only:** call one of the three as soon as she is seen, attackable and in combat. Ranged dealers
switch at once and shoot from where they stand, without a step. Melee follow once she is in reach. At the
grab today's rule picks (one with a healer first, decision 416) and everybody goes to that one.

**Source:** our own pulls. 86 of 138 carriers in waves 1 to 3 lost health before the grab, up to 198k (measured).
Ranged stand a median 18-20 yd from her then, 27-37 at most.

**Arithmetic:** 8 ranged x 17.5k x 2.3 s = 0.32M, 8% of one's health (3.89M).

**Replay** (22 and 21 pulls; today's plan replays 35 alive against 40 recorded, and 23 against 26):

| | first wave, of 66 | waves 2 and 3, of 72 |
|---|---|---|
| today | 35 | 23 |
| change 1 | 43 (41 to 44 at 0.8 to 1.5 times their usual damage) | 28 |
| changes 1 and 3, stuns of 6 s | 44 | 28 |
| A / B / C, today | 16 of 30 / 8 of 18 / 11 of 18 | 4 of 15 / 8 of 27 / 11 of 30 |
| A / B / C, changes 1 and 3 | 18 / 13 / 13 | 7 / 9 / 12 |

9 of 22 first waves got better, none worse. The replay cannot show harm outside the wave.

**Risk:** the core script marks her not attackable until 1 s after the carry starts, yet she loses health earlier; I
did not find out why. Ask `IsValidAttackTarget` and never go round it: if it says no, nothing changes. In the first
wave ranged leave a leftover Raging Spirit 2.3 s sooner. Cooldowns start with the target: hold them until the grab, as
now.

**Start:** `src/Ai/Raid/ICC/LichKing/Jobs/LichKingValkyrs.cpp:294`, `:111`, `:289`;
`Jobs/LichKingTargets.cpp:500`, `:560`; `Jobs/LichKingCooldowns.cpp:83`. Leave `Jobs/LichKingStack.cpp:67` keyed on
the carrier, so he is not dragged early.

**Must move:** ranged aiming at a Val'kyr 1.5 s after she appears, 0% to 70%; carried players alive after the first
wave, 51 of 79 (65%) to 75%. **Out** at 65% or less, or if 25 normal frees fewer than now.

### 2. The free tank keeps a fresh add until it has hit it

**Now:** he taunts a Shambling 1 to 1.5 s before it stands up. The taunt lasts 3 s, its cooldown is 8 s. Once the new
one is up, his target rule returns to the lower, old Shambling. The taunt fades with the new one 12-27 yd away and
unhit; it runs to a damage dealer and kills in one swing.

**Measured:**

- Shamblings hit before the taunt faded: 0 of 56 lost. Not hit: 8 of 35. In 32 of those 35 he was aiming at another.
- By tank: druids 7 of 27, paladins 0 of 60, warriors 1 of 4. By design, within 16 s: A 0 of 30, B 8 of 31, C 1 of 30.
- Raging Spirits hit in time: 4 of 71 lost. Not hit: 4 of 12.
- Half the druids that were too late had just used Faerie Fire, their throw, on another target.

**Instead:**

- *Phase one:* a Shambling that has not settled on him ranks above the lowest one, until it settles. He throws at it
  as he already does at a spirit (Faerie Fire, Heroic Throw, Icy Touch, Judgement, Avenger's Shield).
- *Phase one and winter:* he throws at nothing else in the 6 s before a Shambling or a spirit of his is due, nor while
  one is unsettled.

**Source:** `docs/raids/icecrown-citadel/the-lich-king.md:347`: spirits taunted with no hit behind it, 26 of 194 lost;
with one, 1 of 120.

**Arithmetic:** 6 of the 25 deaths are a fresh Shambling's, 8 a loose spirit's. Expected: 0 or 1, and about 6 (guess).

**Replay:** none, threat is not in the traces; the split above stands in for it.

**Risk:** about 3 s of threat off the old Shambling, which could turn on somebody. If it is not firmly his, it keeps
its place.

**Start:** `Jobs/LichKingTargets.cpp:267`; `Jobs/LichKingTanks.cpp:1019`, `:116`; `settled` in
`State/LichKingTick.cpp:146`, `:191`.

**Must move:** fresh Shamblings lost within 16 s, 9 of 91 to 2 or fewer; spirits, 9 of 83 to 6 or fewer; deaths before
the first wave, 25 to 19 or fewer. **Out** at 9 or more Shamblings, or if old Shamblings get loose more often.

### 3. One Hammer of Justice for each Val'kyr before any second one

**Now:** stuns are dealt by internal id, whatever their length. 68 of 138 carriers got no hammer in their first 9 s.
Those stood still 3.4 s, the others 5 to 6 (measured).

**Instead, phase two:** each carrier is owed one hammer, and those are dealt first, one paladin each, once her 1 s hover
is over. The short stuns follow. With too few hammers ready, the ones not called come first and the rest goes as now.

**Source:** `build-icc-wt/_guides/text/the-lich-king.techno-video.md:144-157` and `the-lich-king.video.md:58`, `:97`: a
hammer on each, then area stuns.

**Arithmetic:** 2 s more standing is 10 yd less flight. Three paladins had it ready in 20 of 22 first waves, later
usually one.

**Replay:** alone, stuns of at least 6 s: 40 of 66 against 35, and 23 of 72 as today.

**Risk:** the called one gets fewer stuns. With none at all, waves 2 and 3 replayed worse (16 against 23), so she is
owed one too.

**Start:** `Jobs/LichKingValkyrs.cpp:143`; `Jobs/LichKingControl.cpp:178`.

**Must move:** first-wave carriers without a hammer in 9 s, to 1 in 10 or fewer; seconds standing, 5-6 to 6 or more.
**Out** if standing time falls.

### Reader fix, same round

`tools/botobs/bosses/the_lich_king.py:542`, `:3098`. The last snapshot before a let-go reads 50.9 to 52.2%, so
`health < 51` misses many. Use the lowest health from that snapshot to 1.5 s after the let-go, and count 50.5% or less:
216 of 576 carries against 170 now (measured). Also print let-gos within 50 yd of the centre, which is who lives.
Recount window 236 with it first. Tests: `tools/botobs/tests/test_the_lich_king.py`.

### 4. Cheap Shot on the last Val'kyr, on its own later

A rogue keeps energy, vanishes and uses Cheap Shot on the last one. Source: the same guide text, `:144-157`; Cheap Shot
has its own diminishing returns (`src/server/game/Spells/SpellMgr.cpp:174-291`). Replay on top of 1 and 3: 47 of 66
against 44, and 30 of 72 against 28. Both actions exist (`src/Ai/Class/Rogue/RogueAiObjectContext.cpp:164`, `:178`);
that a bot manages the sequence is a guess. Out if it replaces a stun without more let-gos.

## Order of building

- **Together:** 1, 2, 3 and the reader fix.
- **Alone, after that:** 4.

## Tried here and dropped

- Another order of targets (farthest, nearest, lowest, last grabbed): 34 to 37 of 66 against 35. Spread evenly: 19.
- Cooldowns after the first let-go: they gain more while area spells hit all three (guess, not replayed).
- No area spells near an unsettled spirit. Spirits that three or more dealers had hit were lost less often (2 of 35)
  than the others (7 of 48), and it would hold about 11 area casts a spirit, just before the first wave.

## For the user

- No ruling is in the way; nobody gets a new place.
- Eleven of the 25 early deaths have other causes: Shockwave (2, one pull), an add tank dead with two Shamblings on him
  (3, one pull), plague in a winter (2, one pull), Infest (1), his tank at the start of phase two (3, two pulls). Too
  few of each to plan on.
- Video picks 11 and 13 are not needed here.
