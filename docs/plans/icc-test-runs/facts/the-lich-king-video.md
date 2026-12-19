# The Lich King: what two real 25H kills do differently

We have never killed the Lich King, so this compares two recorded 25-man heroic kills with our
strategy on the baseline, build `69c58383e`, window 185 (30 pulls each). Lich King r31 (`56e84e0b1`)
merged after that window. This is research only. Timestamps are video time. **Inference** marks
what the footage doesn't show directly. **Estimate** marks a polar spot `(θ°, r yd)` from `LK_CENTER`
read off the camera; navprobe it before anything is built (`LichKingCommon.cpp:109` `PolarSpot`,
θ from +x north toward +y west).

Frames are in `build-icc-wt/_guides/img/video/the-lich-king-kill/`, named by source and video time:
`jd-MMSS` for A, `zr1-MMSS` and `zr2-MMSS` for B parts 1 and 2. The videos themselves are in
`build-icc-wt/_guides/video-raw/`.

## TLDR

1. **Nobody damages a Shambling in phase one; the plague kills them.** Shamblings sit at 96-99%
   while the raid hits him, and phase one takes 2:13-2:22. We kill each held Shambling with DPS and
   hold him at 72%, so 25H phase one runs 3-6 min, 3-6 Shamblings spawn instead of 2-3, and they
   cause most of our deaths: Shambling melee 183, Shockwave 168.
2. **The raid stands in one group, about 10 yd from the add pile and from him.** A plague carrier
   steps over to the pile, one healer dispels it 3-4 s after it lands, and the stacks reach 10-12.
   Our trap squares are 23-39 yd from the pile, and the plague reached the pile in only 18 of 225
   cases (w175/w178).
3. **The add tank stands with its back to an ice shard and the raid off to the side**, so Shockwave
   goes into the shard. This backs decision 321.
4. **They push through 70% with Shamblings alive.** The add tank keeps holding them at the platform
   edge through the first winter.
5. **The leftover spirit in phase two is tanked right beside him and the stacked raid cleaves it
   down**, from 54.7% to 4.8% in 16 s. We hold it 16 yd north, away from the stack. At 25N, spirit
   melee (162) and Soul Shriek (158) are our second and third killers, with their first deaths
   (median 4:35 and 5:06) early in phase two.

## Sources

| Id | Video | Length, quality | Difficulty, view |
|---|---|---|---|
| A | [HEROIC LICH KING KILL - ICECROWN CITADEL](https://www.youtube.com/watch?v=T-DvQn1b65E) (Joardee, 2023-10-19) | 19:57, 1080p60, 838 MB | 25H, a private server (him 103.15M, Shambling 6.0M, spirit 4.2M health). Healer's view. Pull 0:53, first winter 3:15, phase two 4:21-8:15, second winter 8:16, phase three 9:28, kill 16:00 |
| B | [Zephyr - Lich King 25 Heroic US #44 Raid Leader PoV (1/2)](https://www.youtube.com/watch?v=lpL5aeTrw-c) and [(2/2)](https://www.youtube.com/watch?v=cN_zGH_KvQE) (2010-06-23) | 7:37 + 8:24, 720p30, 119 + 116 MB | 25H, retail, 20% buff. Holy paladin raid leader's view until 2:24 of part 1, then a balance druid's. Pull 0:17, first winter about 2:30. The chat shows every call with a timestamp |

Our server: him 134.1M at 25H and 79.3M at 25N, a Shambling 7.8M at 25H and 5.2M at 25N, and one
25H plague tick does 150k per stack every 5 s. Our push rates: about 10-11 s per percent at 25H and
7.5 s at 25N.

## What the raid does, phase by phase

**Before the pull and the engage.** The raid waits at the edge of the centre ring, well away from
the stairs (`jd-0050`). He stops at the foot of the throne stairs beside a large ice shard, and the
main tank picks him up there with the raid 5-15 yd off toward the centre (`jd-0055`). B's chat
(`zr1-0036`): a Misdirection onto the main tank before the pull, the main tank's taunt 2 s after
his yell, then a Hand of Sacrifice on the main tank and Heroism at the pull.

**Phase one.**

- An add tank (A: Abaron) holds every ghoul and Shambling against the ice shard beside him, about
  10-15 yd from him (estimate). The raid stands in one loose group between him and the pile, within
  about 10 yd of both (`jd-0148`, `jd-0251`).
- Shamblings are never damaged by the raid: 99.1% with him at 89.9% (`jd-0133`), 97.5% at 86.9%
  (`jd-0148`), two at 96.7% with him at 74.9% (`jd-0251`). In B, one is at 6% from the plague and
  the next at 99% with him at 72% (`zr1-0224`).
- The plague does the killing. One healer dispels each plague 3-4 s after it lands, timed on a
  cleanse bar, and the chat names the Shambling that receives it (`zr1-0140`). B: "Shambling Horror
  is plagued", 10 stacks, with Shield Wall on the add tank (`zr1-0221`). A: a Shambling carrying a
  12-stack plague drops from 37.6% to 9.2% in 3 s with him at 70.7% (`jd-0313`, `jd-0316`).
- Ghouls in the pile die slowly to the plague (2.8-60% in `jd-0251`). The ghouls near him are left
  alone at 77-83%. Nobody targets ghouls.
- The add tank stands between the adds and the shard, with the raid to the side, so the Shamblings
  face the shard (`jd-0313`).
- A Shadow Trap target steps out of the group, and the rest stay together; traps land right beside
  them (`jd-0251`).
- They push through 70% with two Shamblings alive (`jd-0313`).

**First winter.**

- The add tank keeps holding the leftover Shambling and the ghouls at the platform edge. It casts
  Shockwave at 95.5% and is at 54.5% by `jd-0342` (`jd-0322`).
- The raid stands in loose groups on the outer ring (`jd-0330`, `zr1-0248`).
- Raging Spirits are tanked where the melee stand, with healers 10-15 yd away (`jd-0330`, `jd-0357`).
  B's two tanks take turns taunting each new spirit, each with a Misdirection (`zr1-0338`), and the
  Soul Shriek silence on the tank is dispelled. Spirits live long in A as well (82% at `jd-0357`).

**Phase two.**

- The leftover spirit is tanked right beside him by the add tank and dies in the raid's cleave:
  54.7% with him at 69% (`jd-0430`), 4.8% 16 s later.
- The raid stacks tight behind him in the centre ring (`jd-0446`, `jd-0515`). The Defile target
  runs out to the edge (`jd-0501`). The raid stays stacked when the Val'kyr come.
- B never swaps Soul Reaper. The main tank takes every one, each covered by its own Vampiric Blood,
  Guardian Spirit or Pain Suppression (`zr1-0624`, `zr1-0720`). B's off-tank taunts the heroic
  siphoning Val'kyr and uses Righteous Defense to pull them off players.

**Second winter and phase three** (A only, a coarse look). The raid stands on the spurs during the
second winter (`zr2-0030` in B). Quake comes at about 9:16. In phase three he is tanked at the
platform edge, Defile is dropped away from the raid, and the kill comes at 16:00. B's chat shows
Divine Sacrifice and Divine Hymn at the second winter (wall clock 20:39:47-49). No frame from this
part explains our 38-39% wipes at 25N.

## Video vs our strategy

Code paths are under `src/Ai/Raid/ICC/LichKing/`. Decisions are in `../icc-test-runs.PLAN.md`.

| Topic | Video | Ours | Gap |
|---|---|---|---|
| Shamblings in phase one | never damaged; the plague kills them (`jd-0251`, `jd-0313`) | DPS switch to each held Shambling, from the pull on normal and from 75% on heroic (`Jobs/LichKingTanks.cpp:41`, `:623-648`; `Jobs/LichKingTargets.cpp:279-285`; decisions 277, 288) | Q2 |
| 72% hold | push through 70% with Shamblings alive (`jd-0313`) | hold him at 72% while a Shambling lives, released on heroic with one held Shambling (`Jobs/LichKingTanks.cpp:42`, `:636-644`; decision 310) | Q2 |
| Raid spot in phase one | one group about 10 yd from the pile and from him (`jd-0148`) | four trap squares, `(181.5, 34.9)`, `(213, 18.5)`, `(195.6, 28.3)`, `(213, 35.5)`, 23-39 yd from the pile (`Jobs/LichKingStands.cpp:45`; decision 229) | Q1 |
| Plague to the pile | the carrier steps over; one healer dispels it on a timer; stacks reach 10-12 (`zr1-0140`, `zr1-0221`) | every plague to the pile (decision 308); carriers walk 23-30 yd, and traps strand 54 of 67 missed 25H deliveries (`Jobs/LichKingPlague.cpp:95`, `:204`, `:220`) | Q1 |
| Add pile | against an ice shard beside him (`jd-0148`) | `ADD_TANK_SPOT (140, 30)`, about 19 yd from him (`Jobs/LichKingCommon.h:119`) | close enough; the shard side is an input to Q1 |
| Shambling facing | the add tank's back to the shard, the raid to the side (`jd-0313`) | the add tank stands outward from the centre on the adds' centroid (`Jobs/LichKingStands.cpp:167-197`); 141 of 168 25H Shockwave deaths stood within 45° of the add's front | lane: a2 |
| Ghouls | left to the plague and the add tank (`jd-0251`) | DPS never pick a ghoul, only the stand-in does (`Jobs/LichKingTargets.cpp:239-258`); the boss doc still says "Ghouls are cleaved" | lane: a1 |
| Shadow Trap | the target steps out of the group (`jd-0251`) | players in a trapped square move to a free one (decision 229) | goes with Q1 |
| His spot in phase one | stays near his stop at the stairs (`jd-0055`); later frames can't confirm | the holder brings him in to `(180, 12)`, and he ends up near `(179, 19.5)` (`Jobs/LichKingStands.cpp:36-37`, `:359`) | unclear from the footage; no change proposed |
| Engage | Misdirection, a taunt 2 s after the yell, Hand of Sacrifice, Heroism (`zr1-0036`) | engage seat rework in r31, after w185 (`Jobs/LichKingStands.cpp:50-52`, `:113-120`); lust allowed in phase one (`Jobs/LichKingCommon.cpp:489-490`) | watch the next window; his melee killed 195 (25H) and 197 (25N), first death median 0:00 |
| Winter spirits | tanked where the melee stand; tanks take turns taunting, each with a Misdirection (`jd-0357`, `zr1-0338`) | spirit spots `(-7, 62)`, `(7, 62)` beside the tank group (`Jobs/LichKingSpirits.cpp:23`); a redirect onto each spirit's tank (`:204`; decision 228); DPS wait 3 s for it to settle (`State/LichKingTick.cpp:70`) | about the same; no change proposed |
| Leftover spirit, phase two | tanked beside him and cleaved, 54.7% to 4.8% in 16 s (`jd-0430`) | held 16 yd north of the free tank's spot, away from the stack (`Jobs/LichKingStack.cpp:40`, `:101-107`, `:191`; decision 33) | Q3 |
| Phase two stack | tight behind him (`jd-0515`) | holder `(0, 3)`, free tank `(20, 4)`, stack `(180, 5)` from him (`Jobs/LichKingStack.cpp:33-35`) | same |
| Soul Reaper | no swap; the main tank takes each with its own external (`zr1-0624`, `zr1-0720`) | swap: the free tank taunts at once (`Jobs/LichKingTanks.cpp:332-336`, `:490-491`), with an external on the taker (`:560`) | different, but Soul Reaper killed only 16 at 25N; no change proposed |

## Gaps

### (a) A polish lane can do these alone

- **a1. Stale ghoul line in the boss doc.** `docs/raids/icecrown-citadel/the-lich-king.md:253` still
  says "Ghouls are cleaved". Decision 226 replaced the ghoul cleave (decision 91), and the code
  never targets a ghoul for DPS. Delete the line.
- **a2. Shambling facing (decision 321), built from the video's layout.** The add tank stands
  between its adds and the nearest ice shard, with the raid to the side of the adds, so Shockwave
  goes into the shard (`jd-0313`). Today `AddTankStand` (`Jobs/LichKingStands.cpp:167-197`) turns
  the adds outward from the centre, and at the `(140, 30)` pile that front points at where healers
  and ranged stand. If Q1 b is chosen, the facing follows the new raid spot.

### (b) Tactic questions

All three questions are about 25H phase one and 25N phase two, where our pulls end. Q2 depends on
Q1: if the plague can't reach the pile, stopping DPS on Shamblings leaves them alive and stacking.

**Q1. Where should the raid stand in phase one?**
Today the raid spreads over four trap squares 23-39 yd from the add pile. A plague carrier then has
to walk 23-30 yd to the pile before the first tick (150k per stack at 25H), and Shadow Traps often
block the way: the plague reached the pile in only 18 of 225 cases (w175/w178), and traps caused
54 of 67 missed 25H deliveries. Both kills keep the raid in one group about 10 yd from the pile.

- a) Keep the four trap squares (decision 229).
- b) One group between him and the pile, about 10 yd from the pile and 12 yd from him, at about
  `(160, 28)` **estimate**. The add tank stands on the shard side of its adds, about `(138, 36)`
  **estimate**, so Shockwave goes into the shard. A Shadow Trap target steps out of the group and
  back. Navprobe both spots first.
- c) Keep the squares and move the pile next to them.

Recommendation: **b**. It is what both kills do, and it cuts the plague walk from 23-30 yd to about
10 yd. The risk is a packed group near Shockwave and traps, so a2's facing has to work first.

**Q2. Who kills the Shamblings in phase one at 25H?**
Today DPS switch to each held Shambling from 75%, and he is held at 72% while one lives. In both
kills nobody damages a Shambling: the plague does it while every DPS stays on him, and they push
through 70% with Shamblings alive.

- a) Keep the DPS focus and the 72% hold (decisions 277, 288 and 310).
- b) DPS stay on him the whole of phase one. The plague on the pile kills the Shamblings, the
  heroic Frenzy kill stays (`Jobs/LichKingTargets.cpp:270-277`), there is no 72% hold, and the free
  tank keeps any leftover Shambling through the winter.
- c) As b, but DPS still kill a Shambling while two or more are alive.

Recommendation: **b**, but only after Q1 b works. **Inference:** at 25H, 3-6 Shamblings at 7.8M
each come to 23-47M of health, about as much as the 40M he loses from 100% to 70%. Putting all of
it on him should shorten phase one a lot, so fewer Shamblings spawn. Normal (25N) clears phase one
already, so this is heroic only.

**Q3. Where should a Raging Spirit still alive in phase two be tanked?**
Today the free tank holds it 16 yd north of its spot, away from the stack (decision 33), so the
melee don't hit it. At 25N its melee (162 deaths) and Soul Shriek (158) are our second and third
killers, with the first deaths early in phase two. In kill A the add tank holds it right beside
him, and the stacked raid's cleave takes it from 54.7% to 4.8% in 16 s (`jd-0430`).

- a) Keep it north (decision 33).
- b) The free tank holds it beside him, turned so the Soul Shriek cone (15 yd) points away from the
  stack, and the stack cleaves it.

Recommendation: **b**. It matches the kill and kills the spirit in seconds instead of minutes. The
lane must check the cone points away from the stack, as with Shockwave.
