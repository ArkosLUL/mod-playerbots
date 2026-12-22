# Assembly of Iron (25, Steelbreaker last): recorded kills against our bots

Frames: `<server root>/build-toc-wt/_guides-uld/img/video/iron-assembly/<id>-MMSS.jpg`, cited as
`id-MMSS`. Traces: the 30 pulls of build `bin 1797766558000` (2026-12-20),
`603_712..747_stormcaller-brundir_17977700xx-02xx`, plus their Chronicle combat logs. Code:
`src/Ai/Raid/Uld/IronAssembly/` (`Stands.cpp` = `Jobs/IronAssemblyStands.cpp`, `Common.h` =
`Jobs/IronAssemblyCommon.h`). Core: `boss_assembly_of_iron.cpp`.

## 1. TLDR, by the deaths and time it costs us

28 of 30 pulls won, all with Steelbreaker last. Both wipes are the same: Steelbreaker alone for over 130 s,
healers out of mana, tanks dying to Fusion Punch, his charges snowballing.

**The whole gap is Rune of Power (+50% damage to anyone in it).** In all five kills looked at, every raider
stands in the rune for almost the whole fight, with all three bosses tanked beside it. Of our 17 damage
dealers, about 5 use it in Brundir's phase, 7 in Molgeim's, none in Steelbreaker's.

1. **Molgeim's last rune outlives him by a median 24 s and nobody uses it**, exactly while Bloodlust and every
   saved cooldown run. ~7-10 s, and it shortens the phase we wipe in (Estimate).
2. **In 9 of 30 pulls a fresh rune is left where Brundir died, unused.** Molgeim's phase then takes 106 s,
   not 88.
3. **Our casters never use the runes in Brundir's phase**, because we keep them out of his Overload. The
   videos stand in the rune and heal through it. ~10 s, risky (Estimate).
4. Runes 14-21 yd from a Rune of Death are refused, though half of each is safe. ~4 s (Estimate).

## 2. Where the time goes

Our three have 13.05M each, 1.3 times Classic's and Warmane's 10.04M. A death restores the others to full
(`RestoreAssemblyHealth`, `:181`; also `egor-iron-0203`, both at 10.0M), so each phase is one health bar.

| Kill | Brundir | Molgeim | Steelbreaker | Total | x1.3 for our health |
|---|---|---|---|---|---|
| **Ours**, median of 28 | 88 s | 94 s | 91 s | **271 s** | 271 s |
| `egor-iron` (3.3.5, week 2 gear) | 61 | 65 | 60 | 186 | **242** |
| `harmony-dk` (3.3.5) | ? | ? | 39 | 185 | 241 |
| `konyg-iron` (Classic, weeks 1-2) | 64 | 70 | 70 | 204 | 265 |
| `fusion-iron`, `suffer-iron`, `hpal-wk1` (first month) | 62-65 | 89-103 | 52-58 | 212-218 | 276-283 |
| `fati-enh`, `starkadal`, `nota-hpal` (later gear) | 50-53 | 41-52 | 35-55 | 137-153 | 178-199 |

So we are level with first-month Classic and ~29 s behind the two 3.3.5 kills. Damage on the focused boss:
149k, 138k and 171k/s by phase; 20k and 11k/s more lands on the others and is undone by the restore.

**Rune use against time (30 pulls; players = average in the rune over Molgeim's phase):**

| Players in the rune | Pulls | Molgeim's phase | Damage on him |
|---|---|---|---|
| under 4 | 11 | 106 s (100-125) | 123k/s |
| 4 to 8 | 6 | 94 s | 139k/s |
| 8 and more | 13 | 88 s (77-99) | 149k/s |

Correlation with damage: 0.86. Steelbreaker's phase: 78 s in the 4 pulls averaging one or more, 92 s in the
18 with almost none.

**Where our runes go** (155 runes): on Brundir 5.0 players, melee only. On Molgeim: 11-22 while no Rune of
Death is up; 2.1 when one lies within 14 yd, 5-6 (melee) at 14-21 yd.

**The two wipes:** `603_718` (alone 134 s, down to 2.8%) and `603_730` (137 s, 11.7%). First healers under
10% mana 39 and 45 s into the phase. 27 of the 28 kills had him dead within 100 s.

## 3. What the raids do

**Brundir (0:00 to ~1:02).** All three tanked in one spot. The first rune lands on Brundir at ~20 s and the
whole raid moves in: `egor-iron-0132`, `konyg-iron-0053`, `fusion-iron-0109`, `suffer-iron-0108`,
`nota-hpal-0953`. Five of five.

**Overload: they stay.** `nota-hpal` (`-1008`, stepped second by second) and `suffer-iron` (`-0114`, `-0120`)
do not move for the 6 s cast. In `suffer-iron`, a first-weeks raid, most raiders lose 11-16k and are full
again about 4 s later, no deaths. In `egor-iron` none came before he died; the other two were not checked.
Chain Lightning is interrupted (`fusion-iron-0127`), as ours do.

**Molgeim (to ~2:20).** At Brundir's death the raid keeps the rune it stands in and Molgeim is fought there:
`egor-iron-0203`, 95% health with the raid still inside. When a Rune of Death falls, everybody runs 15-20 yd
with both bosses, and the next Rune of Power lands there; the two then lie side by side (`egor-iron-0250`,
`konyg-iron-0210`).

**Steelbreaker.** `egor-iron-0332` and `-0352`: the raid stands packed inside Molgeim's last rune, under
Steelbreaker, for over 20 s; stacked to the end, no deaths in the raid frames. `nota-hpal-1130` and
`konyg-iron-0320` also stay stacked on him. Nobody spreads for Static Disruption. One tank takes Overwhelming
Power; the boss dies first or just after (`suffer-iron`). `konyg-iron` shows the price of being late: the tank
explodes and Steelbreaker heals from 3% to 17%.

**Bloodlust:** around Molgeim's death in 6 of the 7 kills where it was found; ours 4 s after it.

## 4. Video against ours

| Topic | Video | Ours | Gap |
|---|---|---|---|
| Kill order, restore | Brundir, Molgeim, Steelbreaker | Same | None |
| Boss places | All three together | Brundir 38 yd from the casters, the melee bosses 11 yd (boss doc) | Runes on Brundir out of reach |
| Who uses the rune | Everybody | Melee; casters only within 25 yd of the opening stack point (`Stands.cpp:389`, `Common.h:93`) | Large |
| Rune left by Brundir's death | Kept, Molgeim fought on it | Ignored: that spot is 33 yd from the stack | 18 s in 9 of 30 pulls |
| Rune left by Molgeim's death | Kept, Steelbreaker fought on it | Switched off: `IsSteelbreakerEmpowered` returns false (`Stands.cpp:417-425`), casters spread on the ring | ~7-10 s |
| Rune near a Rune of Death | Used, side by side | Refused under 21 yd (`Stands.cpp:397`, `Common.h:56`) | ~4 s |
| Overload | Healed through | Casters stay out of reach, melee step out | Trade |
| Static Disruption, last phase | Ignored | Ring of 22 yd | Trade |
| Bloodlust, cooldowns | On Steelbreaker | Same | None |
| Overwhelming Power | One tank, race it | Tanks swap, the carrier walks off and dies alone, 2.7 a kill | Ours is safer |

## 5. Proposals, ranked

**P1. Fight Steelbreaker on Molgeim's last rune until it fades.** When Molgeim dies with a usable rune left,
Steelbreaker's tank stops so that his centre is 6-7 yd from the rune (outside its 5 yd, so he gets no buff;
melee reach is 10.3 yd), and all damage dealers stand in it. When it fades, or 8 s before the first Meltdown,
the casters go to the ring as today.
- *Safe window:* Overwhelming Power comes 8 s into the phase (`:277`) and explodes 35 s later, so not before
  0:43. The rune is gone by 0:36.
- *Gain:* usable time in our 30 pulls averages 11 s at today's 21 yd clearance, 16 s at 17 yd. The raid does
  ~220k/s then, so +50% is 1.2-1.7M: **7-10 s (Estimate)**. It shortens the phase both wipes died in.
- *Risk:* Static Disruption (every 20-40 s, +75% nature damage for 20 s) can hit the stack once. The boss doc
  rules the rune out in this phase for that reason; the footage adds three raids that take it while stacked.
- *Code:* `IronAssemblyOnRuneOfPower`, `DeriveIronAssemblyRaidSpot`, the Steelbreaker tank spot. The rune lies
  a median 24 yd from his spot, so his new places need `navprobe` (holes at 34 yd and 135 degrees).
- *Window must show:* 10+ players in the rune in the first 20 s, phase under 84 s, no more wipes. Back out if
  healers run dry earlier than 40 s in.

**P2. After Brundir's death, use the rune he leaves.** Drop the 25 yd limit once he is dead, and bring Molgeim
to 6-7 yd from it.
- *Gain:* 9 pulls had 32-36 s left on it, and no Rune of Death can come for 35 s (`:452`). 18 s in those pulls,
  **5-6 s on average (Estimate)**, and it removes the slow half of Molgeim's phases.
- *Risk:* low. Brundir's Overload was the only reason to stay away. A walk of ~33 yd for the casters.
- *Window must show:* no Molgeim phase over 100 s (10 of 30 now).

**P3. Accept runes from 17 yd off a Rune of Death, standing on the far side.** 28 rune pairs in 30 pulls lay at
17-21 yd. *Gain:* **~4 s (Estimate)**, plus 5 s of rune in P1. *Risk:* low: bots stay out of the 16 yd danger
circle. *Window must show:* no new Rune of Death deaths.

**P4. Casters in Brundir's rune.** Bring Brundir's tank spot in, or the casters out.
- *Gain:* casters do 51k/s in this phase, so +50% for ~70 of 88 s is ~20k/s: **~10 s (Estimate)** if they stay
  through Overload. Running out twice for ~8 s each eats most of it.
- *Risk:* high. Overload hits for 20,000 before resists (two a pull; 11-19k landed on our tanks). Our casters
  have 21-25k health, so it kills anyone not topped up. It worked for a first-weeks raid with similar health.
- *Only after P1 to P3*, with a raid healing cooldown planned for each Overload (first at 25-40 s).

## 6. Not worth copying

- **One tank for Overwhelming Power:** needs a kill within ~43 s of Molgeim's death. We need 91 s.
- **Earlier Bloodlust:** ours covers the same seconds. **Damage on several bosses:** undone by each death.

## 7. Questions for the user

1. **May the casters stay packed together at the start of Steelbreaker's phase?** They would stand in the damage
   rune for its last 10-20 seconds, then spread out as now. One Static Disruption may hit the whole group.
   *Recommendation:* yes. It is where the fight is won or lost, and three recorded raids do it.
2. **Should casters stand in the rune during Brundir's Overload and be healed through it?** It saves about 10
   seconds and would kill casters who are not at full health. *Recommendation:* not now. First see what the
   three safer changes bring.

## Not established

What the tanks press for Fusion Punch in the videos; healer mana in any video; `harmony-dk`'s first phases.
