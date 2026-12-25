# Ours: phase two, second winter, phase three (25H first)

**TLDR**

1. **25H never leaves phase two, and it breaks at three moments.** Of 35 pulls that enter it with 20 or more alive, 16 break in the first 20 s (what the
   winter left), 10 at 20 to 62 s (first Val'kyr wave, second Infest, a leftover spirit still up in 8), 7 later (his hasted swings on a tank, or an Infest in
   mid carry). Two broke only after the clean stretch.
2. **Every second Infest kills, because it lands in the middle of a carry.** Infest comes every 22.5 s, Val'kyrs every 45 s: numbers 2, 4, 6 land 13 s after
   the grab. They kill 1.8 and 1.3 players, the ones between 0.5 (at 25N 0.05 and 0.33 against 0.10). Number 6 never gets a raid cooldown, number 3 nearly
   always does.
3. **A wave can't be saved whole by this raid.** It needs 5.6M in 22 s, the raid deals 5.2M to everything and 2.8M to the carriers. Order, splits, stuns,
   single target spells and another camp were replayed: none frees more. Only more living, standing dealers do.
4. **The Defile spread is not needed.** Replayed without it, a Defile catches 0.4 to 0.8 others against 0.65 now, as long as its target runs. It costs 33 to
   45 yards a member and about 8% of the raid's damage (**Estimate**), and it runs just as Infest 2 lands.
5. **He gets 40k a second, siphoning Val'kyrs get as much.** Ranged have a siphoner as target 27% of phase two and him 6%, and still kill only 21 of 154. Each
   does 0.7k a second.
6. **25N: a Defile laid beside the second winter's places kills the raid** in 4 of 16 (59 of 119 deaths there); phase three dies to Spirit Bursts on a stacked
   raid. His berserk is in reach at 25N only at 100k a second on him all through phase three (37k now), at 25H not at all: phase two alone would take 1,000 s.

## What was measured

- Round 45, pulls without a freeze over 2 s in the stretch used: 25H 58 (32 on a fast server, 26 on a slow one), 25N 43; second winter 16, phase three 12,
  both 25N only. Damage by spell and target comes from combat logs of 16 of the 25H pulls. Traces are named by their raid id: 145 is
  `631_145_the-lich-king_*`.
- Seconds count from the moment he turns aggressive (`lk.phase two`), 6.8 s after the Quake cast. "Full" = 18 or more alive at 25H, 20 or more at 25N.
- **Not checked yet on window 217** (round 42, `9bf26f496`): it was not parsed when this was written.
- Both 25H overhead recordings (2026-12-24 23:37, 2026-12-25 12:01) lose most of the raid in the first 20 s of phase two, so no picture shows a later moment.

## The clock of phase two at 25H

| Seconds | Event |
|---|---|
| 9, 32, 54, 77, 100, 122 | Infest lands (cast 2 s earlier) |
| 13, 58, 103, 148 | three Val'kyrs; grabs 4.4 to 6.4 s later; carries end about 24 to 30 s after the summon |
| 34, 66, 108, 141 | Defile cast; the spread starts 3.9 s before it |
| 36, 69, 100, 131 | Soul Reaper; its hit 5 s later, then 5 s of doubled swing speed |

So Infest 2 lands 13 s into the first carry and 2 s before the first Defile, with the raid already running apart.

## 1. How each phase two breaks

"Break" = his holder dies, or four die within 5 s. 35 pulls with 20 or more alive at the start.

| When | Pulls | By what | In the 10 s before | Rule |
|---|---|---|---|---|
| 0 to 20 s | 16 | his melee on the holder 7, Shriek 4, Ice Burst 2, Infest 2, Shockwave 1 | walking in, one or two spirits up, a Shambling in 7 | carried over: `ours-early.md` |
| 20 to 62 s | 10 | Infest 4 (11, 25, 150a, 22), his melee 4 (146, 20, 144a, 7), Shriek 2 (21, 23) | 9 to 43% of member time walking; 8 with a spirit up | Infest rules in 4, spirit below |
| after 62 s | 7 | his melee 3 (133 and 145 at 1:51, 136 at 2:21), Soul Reaper 1 (17 at 1:42), Infest 3 (12, 132, 4) | no adds left; 2 to 12 already lost to falls, Infests and Shrieks | saves in 4 (section 5), Infest in 3 |
| no break | 2 | 139 (5:05), 160 (3:17) lose one or two a wave | | |

- All deaths of phase two (1,320 in 58 pulls): Infest 387, Shriek 259, his melee 241, spirit melee 189, dropped off the edge 55, Shockwave 54, Shambling melee
  44, Ice Burst 32. Defile 5.
- **Leftover spirits** live a median 26 s if they die, and 30 of 51 never do; at 25N 18 s, and 40 of 42 die. They start at 83% health (25N 64%). A spirit is
  up in 71% of pulls at 40 s and shrieks at 0, 14, 28 and 42 s. On a tank she faces away from the raid (148° off) and a cast kills 0.7; the 9 casts at a
  non-tank killed 2.3 each. At 25H two of them need as much damage as a whole wave, so they and the first wave can't both be dealt with.

## 2. Where the damage goes

Health lost a second (k/s) by unit over a 45 s cycle at 25H, raid full, 0 = the summon:

| Seconds | before the first | 0 | 6 | 9 | 12 | 15 | 18 | 24 | 30 | 36 | 42 |
|---|---|---|---|---|---|---|---|---|---|---|---|
| Dealers on foot of 17 | 15.9 | 15.6 | 13.9 | 13.9 | 14.0 | 14.0 | 13.9 | 14.6 | 14.7 | 14.6 | 14.7 |
| Dealt | 89 | 213 | 325 | 351 | 250 | 213 | 180 | 151 | 149 | 158 | 180 |
| Him | 17 | 55 | 57 | 59 | 44 | 37 | 30 | 32 | 44 | 59 | 75 |
| Val'kyrs, released ones too | 0 | 70 | 226 | 242 | 196 | 158 | 136 | 106 | 85 | 81 | 83 |
| Leftover spirits | 56 | 75 | 39 | 32 | 19 | 13 | 12 | 9 | 10 | 7 | 5 |

Mean: him 40, Val'kyrs 102, spirits 31, Shamblings 5. At 25N him 70, Val'kyrs 48, spirits 7; between waves he takes 95 to 133 there.

**A wave** (47 waves, 2.6 carriers each; a carrier must lose 2.15M before r 47, a median 21.5 s after her grab):

| In the first 22 s | M | |
|---|---|---|
| Needed | 5.63 | 6.46 when all three carry |
| Dealt to everything | 5.19 | 6.1 with 23 to 25 alive, 3.3 with 18 or 19 |
| Dealt to carriers | 2.84 | 1.08 freed with 23 to 25 alive, 0.43 with 18 or 19 |
| Lost: lands on him, spirits, released and empty Val'kyrs | 2.35 | mostly area spells and damage over time already running, see below |
| Lost: 3.1 dealers dead, 1.6 carried | about 0.95 | **Estimate**, at 16.7k each and the same share landing |
| Lost: walking in the carry | about 0.3 | **Estimate**: ranged do 17.3k standing in reach, 6.0k walking; melee 21.5k and 10.7k out of reach |

- **Cooldowns are not lost:** output peaks 8 to 12 s after the summon, on the grab. It falls by half in 10 s because they run out and the walks start.
- **Area spells look like the waste and are not.** In the logs a ranged area cast does 3.9k a second to the called carrier and 4.8k to another one, a single
  target cast 7.9k and 1.8k: 8.7k against 9.7k. Dropping them would move damage onto the called one and take the same from the next.
- **The raid is short of damage, not of focus:** on him in phase one, without Heroism, a dealer does 9.1k a second, so 17 do 155k. A wave asks for 260k to
  290k.

## 3. Val'kyrs

- **Grab:** 5.5 s after the summon, 5 to 8 yd from C. She flies to the drop trigger nearest the grab (`boss_the_lich_king.cpp`, `EVENT_CHARGE`). The ten
  triggers stand 64 to 68 yd out, none between 125° and 241°. Two thirds fly to about 125° or 265° (62 of 69 at 25H to 125, 241 or 267).
- **The flight can't be made longer:** from our camp the nearest trigger is 62.5 yd away, from C 64. Every other place on the floor is nearer to one.
- **Speed:** 2 to 4 yd/s for 55% of a carry, stopped 26 to 35%, unslowed 6 to 10%. A carry to the edge lasts 27 s in the first wave, 20 to 25 later.
- **Stops:** 5.3 s a carrier. Hammer of Justice 1.8 s, Shadowfury 1.2, Holy Wrath 0.7, Bash 0.4, all others under 0.25. A Holy Wrath at the grab stops her 0.7
  s and halves the Hammer after it (median 2.8 s instead of 6). 24 of 56 Holy Wraths and 23 of 38 Infernos gave no stop of their own. Best case with the kit
  is about 10 s.
- **Fate at 25H** (184 carriers, 15 or more alive): freed 41, over the edge 77, **died in her arms 60** (Infest 42, Shriek 14), other 6. A healer is freed in
  17 of 47, a dealer in 24 of 137, so the healer first rule works. At 25N 337 of 619 freed, 223 over the edge.
- **Where she lets go:** inside r 47 nobody falls (0 of 24; 25N 0 of 291). At 47 to 52 9 of 28 fall, past 52 32 of 35.
- 23 of 116 on the fast server never grab anybody (25N 99 of 789) and fly off empty or hang; cause not found. They still take 0.3M a wave, 1.0M with older
  siphoners in later waves.

**Replay** of the 47 waves with their real damage and real deadlines. It gives 0.87 freed a wave, as many as were really freed:

| Change | Freed a wave |
|---|---|
| one after another, in the order of the grabs / best order in hindsight | 0.85 / 0.87 |
| split evenly / melee on one, ranged on the next | 0.06 / 0.23 |
| every carrier stopped 8 or 10 s / slowed all the way | 0.94 / 0.89 |
| damage on carriers +8% / +15% / +25% / +40% / double | 0.96 / 1.06 / 1.30 / 1.45 / 2.00 |
| 70% of all damage on carriers, and stopped 10 s | 1.43 |
| all the raid deals on carriers | 1.81 |

So 416 (one at a time) is right, and its aims (one freed in 90% of first waves, two in half) need about 25 and 60% more damage on carriers.

**He is moved along** (`LichKingStack.cpp:200`): 44 yd a wave, to r 30. It gives him about 11k a second from melee during a carry, 0.2% of his health a wave.
The price is the whole camp walking after him. Standing where they were at the grab, ranged keep the called carrier in reach for 100, 99, 92 and 67% of the
first four 5 s blocks, then 17%.

**Siphoners** (released or done with the edge): she starts with 80% health, regains 0.2M, and lives 77 s if she dies at all. 3 or more are up in 46% of the
time. All together they do 1.8k a second, 4% of what the raid takes. The raid spends 39k a second on them. Rule: ranged take every siphoner before him
(`LichKingTargets.cpp`, `Resolve`, rule `siphon`).

## 4. Infest and healing

| 25H, 15 or more alive, 3 or more healers on foot | 1 | 2 | 3, 5, 7 | 4, 6, 8 |
|---|---|---|---|---|
| Under 90% before it lands | 48% | 46% | 23% | 14% |
| Hit after absorbs / absorbed | 7.5k / 5.3k | 9.0k / 3.3k | 6.9k / 5.5k | 8.4k / 4.5k |
| Others within 15 yd of a member | 12.8 | 8.5 | 14.0 | 10.2 |
| Still infested after 1.5 / 3 / 5 / 8 s | 11 / 9 / 6 / 4 | 15 / 12 / 9 / 7 | 9 / 4 / 3 / 2 | 12 / 8 / 6 / 3 |
| Healing needed to lift all over 90% at once | 154k | 145k | 70k | 95k |
| Deaths by it | 0.60 | 1.79 | 0.54 | 1.33 |

**The healers, second by second** (k/s landed on the raid; share of healers walking):

| Second from the hit | -4 | -3 | -2 | 0 | 1 | 2 | 3 | 4 | 6 | 8 |
|---|---|---|---|---|---|---|---|---|---|---|
| Calm (3, 5, 7): heals / walking | 20 / 27% | 21 / 34 | 19 / 44 | 42 / 17 | 56 / 8 | 50 / 8 | 37 / 9 | 37 / 9 | 32 / 23 | 26 / 30 |
| In a carry (4, 6, 8) | 17 / 23% | 14 / 26 | 14 / 33 | 26 / 19 | 45 / 17 | 49 / 27 | 27 / 34 | 30 / 29 | 39 / 29 | 18 / 45 |
| Infest 2 | 16 / 64% | 12 / 62 | 16 / 33 | 30 / 18 | 29 / 10 | 45 / 28 | 24 / 44 | 25 / 39 | 22 / 24 | 29 / 13 |

- On top of that, 14 to 17% of the healers are carried in a carry, and as much healing again (20 to 30k a second) goes to the tanks.
- **What decides it** (least squares over 136 Infests at 25H, 463 at 25N; both agree on four): fewer healers on foot, the raid low before it lands, healers
  walking, a larger share of the healing on the tanks. A raid standing apart counts at 25H only. Mana does little: 45% at the start, 37 to 41% through the
  first 150 s.
- **What clearing takes:** 16 members under 90% ticking for about 2k a second each, growing 15% a tick (**Estimate**, 32k a second at first, 56k after 5 s).
  Infest 2 is met by 25 to 45k a second, so it grows; a calm one gets 50k and is over in 3 s.
- **Raid cooldowns go to the wrong ones.** Dealt one an Infest in turn (`LichKingInfest.cpp:267`): 91% of number 3 have one, 64% of number 4, none of number
  6. Dead by one Infest at 25H with 15 or more alive, with a cooldown against without: number 2 1.1 (21 casts) and 4.8 (4), number 4 0.9 (7) and 1.2 (5), 6
  and 8 0.7 (3) and 3.0 (10), odd ones from 3 on 0.1 (22) and 1.3 (13, but only 3 of those 13 killed anybody). Small numbers, all pointing one way, with as
  many alive and healing on both sides. 25N shows no difference (even from 4 on 0.39 and 0.32, odd 0.10 and 0.10): there a cooldown is not needed.
- **Carried members get no rule of ours:** Infested first, the shields and the group heals skip anyone in a vehicle (`LichKingHealers.cpp:65`, `:186`, `:288`,
  `LichKingInfest.cpp:410`). They get 1.3k a second from smart heals. 42 of 184 carried members died of Infest in her arms.
- **Heals ahead on against off** (19 against 16 pulls, 15 or more alive): tanks take 49 against 42% of the healing, tank deaths 0.95 against 0.75 a minute,
  Infest deaths 5.2 against 3.2. By number of Infest: even 1.82 against 1.52, odd 1.13 against 0.10. With the other causes held equal the switch itself is not
  significant. The planned comparison (424) must decide.

## 5. His tank

- A swing 38k after 7k absorbed, on 76 to 94k health. Damage on tanks 17k a second, healing on them 20 to 30k, 43% of what healers cast is overhealing.
- **The hasted 5 s after Soul Reaper kill him.** 70 such windows with 12 or more alive: 3 swings, 82k in the median and 131k in the worst quarter, on whoever
  taunted. He dies in 12.

| Up in the window, 25H | Windows | Holder dead | A swing | Sum of the swings |
|---|---|---|---|---|
| his own strong button (Shield Wall, Icebound Fortitude, Divine Protection) | 10 | 0 | 21k | 65k |
| Pain Suppression or Guardian Spirit | 7 | 1 | 32k | 80k |
| only Hand of Sacrifice | 7 | 1 | 30k | 32k |
| only a small one (Barkskin, Last Stand, Survival Instincts, Frenzied Regeneration, Ardent Defender) | 29 | 9 | 40k | 112k |
| none | 17 | 1 | 40k | 79k |

- 25N the same: strong 0 of 59, small 6 of 58, none 2 of 200. Windows with none were milder ones (fewer swings), so compare strong with small.
- **Hand of Sacrifice costs paladins:** 13 died by it in phase two at 25H, for 52 cast.
- Of the 16 holders who died after 20 s with 15 or more alive, 7 died in that window: 146 at 0:44 (Barkskin), 180 at 0:46, 133 at 1:51 (Barkskin), 145 at 1:51
  (Shield Block), 4 at 2:19 and 136 at 2:21 (Last Stand), 136 again at 3:22 (Barkskin). Three to five hits of 25 to 59k, one second apart.
- Rule: a save goes only when the forecast is short (`LichKingSaves.cpp:150`), and the first button that covers that shortfall is taken, the smaller ones too
  (`:225`). So a Barkskin covers the next swing, and `IsSaved` then blocks a second save while it runs (`:299`, `:325`).
- 63 of 70 swaps worked. Other holders: two swings in 2 s from full (25 at 1:32), three in 4 s (147 at 0:26), or his swing with a Shriek or a spirit beside it
  (144a, 7, 20).

## 6. Defile

68 Defiles at 25H, 289 at 25N with 15 or more alive; those without a server gap replayed (51, 264). The target starts 0.1 to 0.2 s after the cast and runs a
median 13 yd; under 6 yd in 4 and 8%.

| Others inside 10 yd as it lands, a Defile | 25H | 25N |
|---|---|---|
| Now | 0.65 (none in 76%) | 0.54 (75%) |
| Same landing, everybody still where he stood before the spread | 0.73 (80%) | 0.73 (83%) |
| Same landing, spread half as far | 0.63 (82%) | 0.74 (82%) |
| Nobody spreads, the target runs 12 yd from his old place | 0.37 (78%) | 0.36 (76%) |
| Nobody spreads, the target runs as far as he did | 0.80 (69%) | 1.65 (70%) |
| Nobody spreads, the target never runs | 14.7 | 14.3 |

- Those inside 11 yd in the replays need 1 to 5 yd, and have the 2 s cast and the 1 s to the first tick. The rule for that exists (`DEFILE_CLEAR` 13,
  `LichKingDefile.cpp:38`, `:456`).
- Walked now, out and back: melee 45 yd a Defile, ranged 39, healers 33, tanks 37; 37 to 50% of 13 s moving.
- Raid damage round the cast: 283k ten seconds before, 160k two seconds before, 178 to 194k after. Part of that is the end of the wave. **Estimate** for
  standing: +0.5M a Defile, +8% in all.
- **The one case the spread covers** is a target that never runs (a person, a stunned bot): all have to clear 10 yd in 3 s.
- Puddle hits: 2.4 a Defile at 25H, half in the first 3 s, one puddle in 68 with 6 or more. 25N 4.4, 34 of 289 with 6 or more.

## 7. Second winter and phase three (25N)

- **Defile in the second winter:** the three groups always go north, to 0° and 25.5° either side (`LichKingStands.cpp:73`), and no winter rule looks at
  puddles. In 21, 22, 37 and 274 the last Defile of phase two lay 9 to 17 yd from one of those places; it was fed by 73 to 127 hits and killed 17, 13, 11 and
  18, all but three within 20 s. In the other 12 pulls the nearest puddle was 20 yd or more away, and Defile killed nobody.
- How it gets there: in three of the four, from 43% he is held at r 34 north for the edge (`LichKingStack.cpp:49`), the Defile target may only run away from
  the camp (`LichKingDefile.cpp:98`), so outward, to r 40.
- Others there: Shriek 23, spirit melee 17, Pain and Suffering 9, dropped 6. Him 5k a second, spirits 46k. 1 to 3 spirits are left at its end, one of them
  fresh.
- **Phase three** (12): 7 to 55 s in the 7 that enter with 19 or fewer alive, 101 to 151 s in the five that enter with 21 or more. Best 39.3 to 30.4% in 116 s
  (249). In the three best (7, 20, 249) the raid does 77 to 165k a second in the first 75 s; he gets 4 to 53k of it in the first 30 s, 54 to 151k after that.
- Deaths: his melee 78, Spirit Burst 56, spirit melee 54, Shriek 35, Harvest Soul 11 (the first victim dies in 8 of 12). 3 paladins die by Hand of Sacrifice,
  each time together with the tank who had it (19, 20, 249).
- **Vile Spirits:** a set reaches the raid 40 to 75 s in. 68 of 87 bursts hit one or two. The 19 that hit 3 to 10 went off in a stack, every victim within 4
  yd of their middle: 9 dead in half a second in 20 (1:16), 10 in 7 (1:41 to 1:46), 10 in 272 (0:41 to 0:46). One soaker takes one to four of ten. There is no
  Infest in phase three, so nothing asks for a tight stack.
- **Berserk at 15:00:** 25N reaches 40% at 7:29 to 9:55 with the raid up and needs 23.8M more. At 100k a second that ends at 12:40 to 15:05. The five longest
  phase threes gave him 37k a second over their whole length, which would take 640 s: so in reach only if the raid stays whole and the leftover spirits die
  early. 25H: 40.2M for phase two at 40k a second is 1,000 s. With 561 s for both late phases it needs more than three times that, and Frostmourne takes about
  half of phase three away.

**What heroic adds after 40%** (script; never seen by our bots): Harvest Souls 14 s after the second Quake, then every 100 to 110 s, takes the whole raid to
Frostmourne for about 48 s, where every death gives him +500% damage; a Defile at once on the return, a Soul Reaper 7 to 12 s after it; Vile Spirits put off
52.5 s, a burst 35 to 37k (25N 24 to 26k), so one kills most. Val'kyrs siphon. Shadow Traps are phase one only.

## 8. Walks

Yards a minute alive in phase two, by order (25H; 25N in brackets where it differs by much):

| | Melee | Ranged | Healers | Tanks |
|---|---|---|---|---|
| All | 180 (169) | 138 (130) | 119 (110) | 169 (153) |
| Way in, first 15 s | 58 (16) | 50 (12) | 38 (9) | 48 (12) |
| Defile: out, and back to the stack | 23 + 14 | 26 + 17 | 20 + 17 | 8 + 22 |
| Following him in a carry, and back within 12 s | 16 + 21 | 17 + 18 | 22 + 11 | 54 + 23 |
| `reach melee` | 31 | | | 6 |

- **Changed nothing:** the Defile spread and its way back, 33 to 45 yd a Defile (section 6), ordered by `icc lich king defile` (`prespread`, 3 s ahead,
  `LichKingDefile.cpp:56`) and `icc lich king stack`.
- **Changed little:** ranged and healers following him. Replayed as "walk only when the called carrier (ranged) or he (healers) leaves 38 yd": ranged 18 yd a
  wave instead of 43, healers 0 instead of 44.
- **Needed:** melee to the carrier, the tank with him if he is to be cleaved, the target's run, the way in.
- Phase three: 165 to 232 yards a minute, 57 to 79 of it side flips between two puddles or Vile sets, 62 to 71 the way in.

## 9. Candidate changes

Order = my guess at worth for 25H. "Walking" is a minute alive.

| # | Now | Change | Expected | Walking | User decision |
|---|---|---|---|---|---|
| 1 | all but tanks run apart 3 s before each Defile, up to 24 yd | nobody spreads ahead; the target runs, those within 13 yd step off | 0.4 to 0.8 others caught against 0.65; +8% raid damage (**Estimate**); healers stand as Infest 2 lands | -33 to -45 yd a Defile | 86, 146, 173 say spread |
| 2 | one raid cooldown an Infest, in turn; 6 gets none | 2, 4, 6, 8 are served first, 3, 5, 7 get what is left | even ones from 4 on kill 2.1 without one, 0.8 with (18 and 13 casts); an odd one without may kill more | none | 227 touches shields only |
| 3 | save when the next hits would kill, the smallest that covers it | at every hasted 5 s a strong save: his own button, else Pain Suppression or Guardian Spirit, Hand of Sacrifice last; a Barkskin running doesn't stop it | holder dead in 2 of 24 windows against 9 of 29 with a small one | none | 414; 174 and 190 were turned off, see below |
| 4 | ranged and healers follow him after the carrier | they stand; a ranged walks once she is past 38 yd; tank and melee as now | about +13k a second in a carry; healers cast through Infest 4, 6, 8 | ranged -35, healers -33 at most | 416 (follow from 27 yd, lane may tune) |
| 5 | ranged shoot every siphoner before him | him first; siphoners only while more than 6 are up, or under 10% | +20 to 39k a second on him (now 40k); up to 6 x 0.7k more damage on the raid | none | none found; guides say kill them |
| 6 | carried members are skipped by our heals and shields | treat them like any other while in reach, the called one first | up to 42 of 184 fewer dead in her arms; about a third of them can be freed | none | none |
| 7 | five healers, half their healing on tanks as an Infest ticks | for 4 s after the hit one healer stays on the tanks | share on tanks is one of the four things that decide an Infest | none | 413, 414, 424 |
| 8 | second winter: always north; the target runs outward at 43 to 40% | in the edge stage he runs towards C; at C, the south places when a puddle lies within 18 yd of a north one | 4 of 16 winters | none (run turned round) | 232, 410 |
| 9 | phase three: stack of 4 yd radius | stand 6 yd apart while Vile Spirits are awake | a burst hits 1 or 2, not up to 10; 25H bursts kill in one | a little, once a set | none found |

- **Why 3 would go differently than 174 and 190:** those put a save on every Soul Reaper hit, which mostly can't kill. What kills is the five seconds after
  it, on the other tank, and 39 of 70 such windows take more than his full health. Whether the strong buttons are enough for one window every 31 s was not
  worked out; Hand of Sacrifice fills the gaps at the price of a paladin now and then.
- **1 and 4 together** would leave ranged and healers with the way in, the puddles and about 20 yards a wave. Watch for two things: a target that can't run,
  and puddles nearer the camp, since he starts from its middle (landing now a median 23 yd from the old camp, about 13 without the spread), so the camp shifts
  more often.
- **5 has a limit:** siphoner hits (3.4 to 4.2k) hold members under 90%, which keeps Infest on. Hence the cap.

**Replayed and closed:** any other order or split of the carriers, a camp further from the edge, more or better ordered stuns (0.07 freed a wave), single
target spells on the carrier, holding him at C during a carry (saves tanks 77 yards a minute, costs 11k a second on him: only if walking matters more).

## Not settled

- Window 217 against these figures; the switch for heals ahead (window 219).
- Why a fifth of the Val'kyrs never grab anybody.
- Leftover spirits against the first wave: killing them first would cost its one freed member and save about 1.3 to 2.7 Shriek deaths a pull (**Estimate**).
  The cure is in the first winter.
- Whether real raids spread for Defile, hold siphoners or let them live, and stack or spread for Vile Spirits: the `kills-*` sheets.
