# Professor Putricide: what two real 25H kills do differently

This compares two recorded 25-man heroic kills with our strategy on build `55efd424b`, window 189
(30 pulls per difficulty). Putricide r33 (`31f80dc48`) merged after that window and is untested.
This is research only. Timestamps are video time. **Inference** marks what the footage doesn't
show directly. **Estimate** marks a polar spot `(θ°, r yd)` from `ICC_PP_CENTER`
(`Jobs/PutricideCommon.h:56`), θ counterclockwise from east with his table north at 90°, as
`SpotPos` uses (`Jobs/PutricideStands.cpp:125-140`). Estimates come from A's minimap, which keeps
his table to the left, the green vessel's tint at the top and the orange's at the bottom
(`inv-0030` shows the same layout). Navprobe any estimate before building on it.

Frames are in `build-icc-wt/_guides/img/video/professor-putricide-kill/`, named by source and
video time: `inv-MMSS` for A, `par-MMSS` for B. The videos are in
`build-icc-wt/_guides/video-raw/pp-kill-<video id>/`.

Our w189 results. 25N: 15 kills of 30, kills a median 8:54 against an 8:30 target, deaths per pull
led by his melee (4.8), Mutated Plague (4.3) and Expunged Gas (3.2). 25H: 2 kills of 30, both
pool A; pools B and C wipe at a median 73-74%, most of them between 3:35 and 5:10. Deaths per
25H pull: Expunged Gas 13.9 (first death median 3:33), his melee 3.5, Gaseous Bloat 3.3.

## TLDR

1. **The 80% transition's cloud dies within about 40 s and never catches anyone.** It is slowed for
   its whole life. Its first bloat burns out without a catch, and it dies 9 s into its second
   bloat, inside the raid (`inv-0146` to `inv-0219`). Our 25H transition cloud lives 46-110 s.
   Its second chase (after it picks a new target) ran unslowed 67 times in 19 pulls. That is
   where Expunged Gas, our top 25H killer, does its damage.
2. **The abomination spits four times in the 52 s after 80%**: the cloud (1:45), the ooze
   (1:46), the cloud again (2:03) and the first phase-two cloud (2:27). No new puddle lands until
   2:22. It eats big puddles left from phase one (`inv-0134`, `inv-0140`, `inv-0212`,
   `inv-0230`). Ours eats every puddle as it lands (decision 252), so it reaches 80% with at most
   100 energy (median 90.5) and nothing left to eat. That is two spits at most, and often one.
3. **The raid does not follow him to his table in the transition.** It stays where it fought
   phase one, on the north-east edge of the central disc, about `(60-90°, 10-16 yd)`
   **estimate**. That is roughly 30-38 yd from both add spawn points, also an estimate
   (`inv-0201`, `inv-0212`). Our pre-stack sits 12 yd south of his table, 48-49 yd from both
   spawn points, and ranged bots only attack an add within 30 yd.
4. **They stop damaging him only while an add lives, and finish the push the moment it dies.**
   - A's phase-one ooze dies at 82.0%; he crosses 80% about 6 s later, 6 s before the next
     experiment (`inv-0128`, `inv-0134`).
   - At 35%, A's ooze dies at 35.8% and he crosses 3 s later (`inv-0550`, `inv-0554`).
   - 84% to 80% takes 27 s (A) and 42 s (B). From 37-38% to 35% takes 27-32 s.
   - Ours takes about 95 s for each, because every hold runs to its 45 s cap. That adds about
     two minutes of the abomination's raid-wide damage, which is 60-70% of all damage our raid
     takes.
5. **Phase three matches ours, so 25N's phase-three wipes come from arriving late.** **Inference.**
   - They tank him by his table and pass Mutated Plague between three holders, one of them a top
     damage dealer. Each holder keeps him about 25-30 s, which is 2-3 applications
     (`inv-0652` to `inv-0758`).
   - Phase three lasts 1:44 (A) and about 1:50 (B), and starts at fight time 5:55 and 7:06.
   - Our 25N wipes in phase three near berserk. The 39% hold costs about 60 s before it
     (finding 4).

## Sources

| Id | Video | Length, quality | Difficulty, view |
|---|---|---|---|
| A | [Invisus vs Professor Putricide 25HC 0% - Realm First - Demo PoV](https://www.youtube.com/watch?v=CF_a0W-VUO8) | 8:15, 1080p60, 364 MB | 25H, Warmane (private server), no buff. Him 52.7M, Volatile Ooze 2.32M, Gas Cloud about 2.26M. Demonology warlock's view with DBM bars and a raid-warning addon that calls every Unbound Plague, adhesive, bloat and puddle. Pull about 0:31 (DBM pull timer, `inv-0030`), 80% 1:35, he resumes about 2:14, 35% 5:56, phase three 6:27, kill about 8:12 |
| B | [Professor Putricide Hardmode 25 By Paragon](https://www.youtube.com/watch?v=jv93ko3WeK8) (world first, 2010-02-12) | 9:32, 720p30, 152 MB | 25H, retail, no buff. Him 50.2M, both adds 1.98M. Combat rogue and holy paladin views, cut to music. Pull about 0:19, 80% about 1:57, 35% about 6:52, phase three about 7:25, kill about 9:13 |

Downloaded but not viewed: Immersion's first kill, `ZlBZaSdftFs` (25H, 5% buff, 9:07, 1080p25).

Our server: him about 65.3M at 25H (1.3× the 50.2M template). The adds' health is unchecked
(a2). Our push rate is about 0.2% a second.

## What the raid does, phase by phase

**Before the pull.** He stands at his table; the raid waits on the north edge of the central
disc, the green vessel to the east (`inv-0030`).

**Phase one.**

- He is tanked where the raid waited. All 25 players stand in one tight clump on him: melee,
  ranged and healers together, on the north-east edge of the central disc, about
  `(60-90°, 10-16 yd)` **estimate** (`inv-0048`, `inv-0134`, A's minimap 1:00-1:56). B tanks him
  on the same edge of the disc, with the green vessel close by (`par-0115`, `par-0155`).
- A's ooze spawns about 1:05. The abomination spits on it at about 1:12 (DBM slow bar,
  `inv-0114`). The ooze casts its first adhesive beside him, inside the clump, at 94.8%
  (`inv-0114`). It is at 10% at 1:28 (`inv-0128`) and dead at about 1:29, about 16 s of raid
  damage. B's first ooze goes from 84% at 0:55 to 12% at 1:05.
- Meanwhile he bleeds slowly: 84.1% at 1:08, 83.2% at 1:14, 82.0% at 1:28. Once the ooze dies,
  the raid pushes 82% to 80% in about 6 s. DBM shows the next experiment 13.2 s away at 1:28
  (`inv-0128`) and 7.2 s away at 1:34 (`inv-0134`), so A met 80% with one add in phase one.
- B kills its ooze and keeps hitting him (about 86% at 1:00, 84.3% at 1:15, 82.2% at 1:30). It
  holds at about 82% while its cloud lives (82.2% to 81.8%, 1:30-1:45), and crosses 80% about
  10 s after the cloud dies (80.7% at 1:55, `par-0155`).
- Puddles: the pairs from about 0:42 and 1:16 stay on the floor and grow. At 80% two big puddles
  lie beside the clump, and the abomination stands on one (`inv-0134`, `inv-0140`).
- Unbound Plague is not passed along a line. It bounces freely through the clump, several
  carriers a second, with Plague Sickness stacks of 1-4. A WeakAura lists who has no sickness
  (`inv-0134`, `inv-0140`; B the same, `par-0115`).

**The 80% transition (heroic).**

- **Damage on him:**
  - It continues while he walks to his table (80.6% at 1:34, 77.2% at 1:46).
  - It nearly stops while both adds live (76.2% at 2:01, 76.1% at 2:12).
  - Each half of the raid fights its own add: A's player has Ooze Variable and stays on the
    ooze (`inv-0140`, `inv-0146`).
- **Where the raid stands:** on the disc where it fought phase one, while he drinks at his table
  (`inv-0201`, `inv-0212`: the player stands on the disc's pattern, and his cast bar shows
  Create Concoction and Guzzle Potions). A's minimap shows the clump on the disc's north edge
  from 1:36 to 1:56.
- **Spits:**
  - The cloud at about 1:45 (DBM slow bar 19.4 s at 1:46, `inv-0146`).
  - The ooze at about 1:46.
  - The cloud again at about 2:03, as the first slow ends (bars at 2:01, 2:12 and 2:19,
    `inv-0201`, `inv-0212`, `inv-0219`).
  - No new puddle lands until about 2:22: the raid-warning chat calls the next "Slime Puddle" at
    11:04:16 (`inv-0230`).
  - **Inference:** to pay for the third spit (and the fourth, below), the abomination ate during
    the transition, from the phase-one puddles it stood on. Its energy bar isn't on screen.
- **Cloud:**
  - Bloat on Homerjay at about 1:47. That bloat runs its full 20 s and ends without a catch.
  - New target Rubinart at about 2:11 (`inv-0212`).
  - At 109k (about 5%) inside the clump at 2:19 (`inv-0219`), dead at about 2:20.
  - Alive by 1:44 and dead at about 2:20, so under 40 s, slowed the whole time.
- **Ooze:** adhesives on Bot (about 1:50), Enuma (about 2:03) and Zombat (about 2:13). The clump
  stacks on each victim (`inv-0201`, `inv-0212`). The ooze dies at about 2:14, about 30 s after
  it was spat.
- **He resumes** at about 2:14 and casts an Unstable Experiment at once. That cloud bloats Clade
  at about 2:25 and is spat at about 2:27 (slow bar 17.1 s at 2:30, `inv-0230`). That is four
  spits in the 52 s after 80%.

**Phase two.**

- **Spot:** the clump stays on him around the north edge of the disc.
- **Spits:** the abomination spits every add, oozes included: oozes at about 2:59, 4:18 and
  5:34, clouds at about 3:39 and 4:55 (DBM slow bars).
- **Goo and bombs:** the addon calls every Malleable Goo and Choking Gas Bomb. The warlock's
  camera doesn't show the dodges well enough to compare with ours.
- **Damage rate:** about 0.24% a second (76.0% at 2:12, 40.0% at 5:08).

**The 35% approach.**

- **A:** he is at 38.1% with "Unstable Experiment soon" up at 5:24 (`inv-0524`). The raid
  leader's "Phase 3 soon" and the cast follow at 11:07:19, about 5:25 (chat in `inv-0540`).
  - The ooze is spat at about 5:34. It is at 71.9% with him at 36.4% at 5:40 (`inv-0540`), and
    at 10.9% with him at 35.8% at 5:50 (`inv-0550`).
  - By 5:54 everyone is back on him at 35.5% (`inv-0554`), and he crosses at 5:56. DBM showed
    the next experiment 13 s away at 5:50.
  - So 38.1% to 35% took 32 s, and 39.3% (5:16) to 35% took 40 s.
- **B:** 38.1% at 6:20, 37.1% at 6:25. It holds at about 36.5% while the cloud dies
  (76.3% at 6:35, `par-0635`), then pushes to 35% at about 6:52 (35.6% at 6:50, `par-0650`).

**The 35% transition (heroic).** Gas Variable is on a player in A. Both adds are spat at about
6:05-6:09, and the abomination slashes the cloud ("Mutated Slash: Gas Cloud" debuff, `inv-0625`).
Damage on him continues: 34.8% to 31.9% by 6:25. The transition ooze is still alive (34%) when he
finishes Guzzle Potions (`inv-0625`).

**Phase three.**

- **Spot:** he is tanked by his table (`inv-0652`, `inv-0658`; B `par-0740`, `par-0830`).
  Puddles fill the room.
- **Mutated Plague holders** (A, read off his target frame and the threat list):
  - Idontdie (a tank) to about 6:55.
  - Kyzi, the raid's top damage dealer, about 6:57-7:20. Kyzi's class isn't visible.
  - Methlol about 7:26-7:55.
  - Kyzi again to the kill.
  - Holds last about 25-30 s, 2-3 applications at the 10 s timer (DBM "Mutated Plague CD",
    `inv-0652`, `inv-0658`, `inv-0758`). The stack counts aren't visible.
- **Unbound Plague** keeps bouncing through the pack: six carriers in five seconds at 7:58
  (`inv-0758`).
- **Healing and buffs:**
  - Divine Hymn at phase three's start and again at about 7:58 (`inv-0758`). B's chat calls
    Divine Sacrifices.
  - Lust: the player's party gets Heroism at about 6:11, in the 35% transition. **Inference**
    from the timers, as the icons are too small to name: a 40 s buff with 31 s left at 6:20
    (21 s at 6:30) and a 10-minute debuff with 9:51 left, and no 10-minute debuff from 0:28 to
    1:12 (buff-bar crops, not saved). Heroism covers only its own party in this version.
- **Length:** A 6:27-8:12 (1:44); B about 7:25-9:13.

## Video vs our strategy

| Topic | Video | Ours | Gap |
|---|---|---|---|
| Phase-one and phase-two spot | north-east edge of the central disc, `(60-90°, 10-16 yd)` **estimate** (`inv-0048`, `inv-0134`, `par-0155`) | spot 22 at `(90°, 31 yd)`, 20 yd south of his table, about 43 yd from both spawn points (`Jobs/PutricideStands.cpp:133-134`; boss doc row 288, decision 236) | Q1 c |
| Raid around him | one tight clump, melee and ranged together (`inv-0048`, `inv-0134`) | casters and healers in a lattice 3-12 yd off the spot, hunters at 18 yd (`Jobs/PutricideStands.cpp:32-34`, `:44`) | close; no change proposed |
| Phase-one ooze | spat, held beside him in the clump, dead in 12-16 s (`inv-0114`, `inv-0128`) | no ooze spit in heroic phase one (`Jobs/PutricideAbomination.cpp:427-432`; decision 296); adds live a median 24-28 s | Q1 c, Q2 |
| Heroic 80% hold | he bleeds to about 82% while the add lives; the push follows its death, 6 s before the next experiment (`inv-0128`, `inv-0134`) | gate from 84%: holds while an add lives, while an experiment is due within the push time, and while the abomination has under 90 energy; 45 s cap (`Jobs/PutricideTargets.cpp:34`, `:38-39`, `:203-228`; row 305) | Q3 |
| Transition stand | stays on the disc, about 30-38 yd from both spawn points, while he drinks (`inv-0201`, `inv-0212`) | pre-stack `ICC_PP_TRANSITION_STACK`, 12 yd south of his table, 48-49 yd from both spawn points (`Jobs/PutricideCommon.h:59`; `Jobs/PutricideStack.cpp:56`, `:99`; row 313); ranged attack an add only within 30 yd (`Jobs/PutricideTargets.cpp:30`, `:134-139`) | Q1 b |
| Transition spits | cloud, ooze, cloud, then the first phase-two cloud: four in 52 s (`inv-0146`, `inv-0212`, `inv-0230`) | the cloud first; the ooze not until he is back in melee reach (`Jobs/PutricideAbomination.cpp:427-432`; row 325, decisions 296, 303) | Q2 |
| Puddles into the transition | left to grow in phase one; the abomination stands on them (`inv-0134`, `inv-0140`) | each pair eaten whole as it lands; above 96 energy only the newest pair (`Jobs/PutricideAbomination.cpp:48-56`, `:462-466`; rows 287, 359) | Q2 |
| Transition cloud | slowed all its life, no catch, dead within about 40 s (`inv-0146` to `inv-0219`) | lives 46-110 s; its second chase ran unslowed 67 times in 19 pulls | Q1 b, Q2, a1 |
| Transition ooze | about 31 s and three picks, the clump on each victim (`inv-0201`, `inv-0212`) | stackers on each victim (`pp.stack`) | same |
| Damage on him in a transition | keeps going on his walk, nearly stops while the adds live (`inv-0140`, `inv-0212`) | a bot whose add is out of reach falls back to him (`Jobs/PutricideTargets.cpp:141-152`) | same |
| 35% approach | slow from about 37-38%; cross 3-7 s after the add dies (`inv-0524` to `inv-0554`, `par-0635`, `par-0650`) | gate from 39% at every difficulty (`Jobs/PutricideTargets.cpp:35`); median 95 s to 35%, 31 s from 37% | Q3 |
| Unbound Plague | free bounce through the clump in every phase (`inv-0134`, `inv-0758`) | pass line in phases one and two, bounce in phase three (`Jobs/PutricidePlague.cpp:36`; row 302, decision 238) | different, but it killed only 12 in 30 25H pulls; no change proposed |
| Phase-three spot | by his table (`inv-0652`, `par-0830`) | spot 34, his table (row 289, decision 239) | same |
| Mutated Plague swaps | three holders including a top damage dealer, 2-3 applications each (`inv-0652` to `inv-0758`) | holds of 2 applications, 3 at most; Death Knight and Retribution sharers (`Jobs/PutricideTanks.cpp:39-40`; row 329) | same |
| Lust | Heroism in the 35% transition, none in phase one (buff bar 6:20, 6:30) | heroic at phase three's start, which is the 35% crossing (`Jobs/PutricideCommon.cpp:113-120`; row 353) | same |

## Gaps

### (a) A polish lane can do these alone

- **a1. Measure the 25H transition cloud.** Per pull, from the traces:
  - how long it lives and when each spit lands;
  - how many Gas Variable bots stand within 30 yd of it, and what share of its damage they deal;
  - where the kite runs relative to the stack.

  Compare with the video's under 40 s and four spits. This is the yardstick for Q1 and Q2. Add it to
  `tools/botobs/bosses/professor_putricide.py` if the reader lacks it.
- **a2. Check our 25H add health.** Read the Volatile Ooze's and the Gas Cloud's maximum health
  from a 25H trace and compare with the videos (A: 2.32M and about 2.26M; B: 1.98M). If our adds
  carry the boss's 1.3× scaling, the kill-time comparisons here shift by that much.
- **a3. Spot numbering in the boss doc.** `docs/raids/icecrown-citadel/professor-putricide.md:48`
  reads "2-9 at 8 yd, 10-17 at 16 yd from 22.5 degrees". But `SpotPos` puts 2-9 at 0° and every
  45° after it, and only 10-17 start at 22.5° (`Jobs/PutricideStands.cpp:136-139`). Reword the
  line.

### (b) Tactic questions

Q1 and Q2 target 25H's Expunged Gas deaths. Q3 targets both difficulties. Q3 c depends on Q1:
faster add kills are what leave time for an early push.

**Q1. Where should the raid wait out the heroic 80% transition?**

Today almost every bot stacks 12 yd south of his table (`ICC_PP_TRANSITION_STACK`). That point is
48-49 yd from both add spawn points, and a ranged bot attacks an add only within 30 yd. In kill A
the raid stays where it fought phase one, on the north-east edge of the central disc, about
30-38 yd from both spawn points (estimate). The transition cloud dies there within about 40 s.
Ours lives 46-110 s.

- a) Keep the pre-stack by his table (decision 237).
- b) Pre-stack on the north-east edge of the disc, about `(67.5°, 12 yd)` **estimate**, between
  spots 4 `(90°, 8 yd)` and 11 `(67.5°, 16 yd)`. Spot 22 stays for phases one and two, so the
  raid walks about 20 yd south as he walks north to his table. The rings 6-45 yd round the centre
  were probed on 2026-10-30; navprobe the point itself first.
- c) As b, and also tank him there through phases one and two instead of on spot 22, as both
  kills do. Puddles would then land round the disc (decision 271), and decision 236 would change.

Recommendation: **b**. It is the smallest change aimed at our top 25H killer, and a1 shows
whether it worked. Go to **c** if phase-one adds still live 24-28 s afterwards.

**Q2. Should the abomination save a puddle to eat during the heroic 80% transition?**

Today it eats every puddle as it lands (decision 252). It reaches 80% with at most 100 energy
(median 90.5, 11 drivers under 80), and no new puddle lands for 49 s. That buys two spits at most,
both for the cloud. A spit costs 45, so in about half the pulls the second one is missing and the
cloud's second chase runs unslowed. This is open failure 1 in the round log. In kill A the
abomination stands on puddles left from phase one and spits four times in 52 s.

- a) Keep eating every puddle as it lands.
- b) On heroic, once the 84% gate opens, leave the next pair uneaten until 80%. The abomination
  eats it during the transition and spits the cloud, then the cloud's second chase, then the ooze
  and the next cloud as energy allows. The pair keeps growing until then: left 35 s it reaches
  about 17.5 yd (boss doc row 287). Decision 235 kept a pair this way until `fffd5c2d1`, and
  row 359 shows uneaten pairs fouling the pre-stack.

Recommendation: **b, together with Q1 b**. The extra spits answer open failure 1 directly. With
the stack on the disc, the pre-stack no longer sits by spot 22, where that pair lands. Once
eating starts, each bite takes 3 stacks against 0.67 a second of growth, so the pair shrinks fast
in the transition. The risk is its growth before 80%, which is what retired decision 235. a1
shows whether the extra spits keep the cloud slowed.

**Q3. When should the gate let damage through?** This is also the round log's open question 1.

Today the gate holds from 39% at every difficulty, and on heroic from 84%. It holds while an add
lives, while an experiment is due within the push time, and on heroic while the abomination has
under 90 energy. Every hold reaches its 45 s cap: 84% to 80% and 39% to 35% each take about 95 s.
In both kills they slow down only from about 37-38%, cross 3-7 s after the add dies, and take
27-32 s from 37-38% to 35% (ours: 31 s from 37%). At 80% they cross 6-10 s after the add dies,
27-42 s after 84%.

- a) Keep 39% and 84% as they are.
- b) The round log's option A: hold from 37% at every difficulty instead of 39%; leave 84% alone.
- c) b, and on heroic phase one hold only while an add lives: no wait for the next experiment and
  no energy wait.

Recommendation: **b** now. It matches both kills, and our own 31 s from 37% shows the timing
fits. It also gives 25N's phase three about a minute more before berserk (**inference**). Choose
**c** only after Q1 shortens phase-one add life. Today the add dies 7-16 s before the next
experiment, and the push takes about 15 s, so c would reach 80% with the next add up. When the
gate pushed at its cap whatever was due (`eb505e4c1`), five 25H pulls wiped that way in the
transition with three adds up (row 305).
