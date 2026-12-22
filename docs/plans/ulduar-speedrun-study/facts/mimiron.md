# Mimiron (25-man Firefighter): what eight recorded kills do differently

We win most pulls and play the first two phases faster than raids of our gear, so this is about the storm that kills
the raid in phase 2, and about seconds in phases 3 and 4. Research only. Times like `4:41` are time in the saved video
file. **Inference** marks what the footage or a trace doesn't show directly, **Estimate** a figure worked out from others.

- **Frames:** `build-toc-wt/_guides-uld/img/video/mimiron/<id>-MMSS.jpg` in the server repo. Studied closely:
  `harmony-dk` (private 3.3.5 server, first Ulduar night: the fairest comparison), `mim-ahlaundoh`, `mim-overclock`,
  `mim-kamikaze`, `mim-celyss`. Single points only: `mim-sntt`, `nota-hpal`, `starkadal`. `guide-mim` is a test realm guide.
- **Ours:** all 60 hard mode pulls of `bin` 1797766558000 (2026-12-20): traces `603_171` to `603_206`
  (`_mimiron_17977673xx-75xx`) and `603_1197` to `603_1226` (`_17977756xx-759xx`). The boss's code hasn't changed since
  2026-12-06. Damage by spell: Chronicle combat logs of `603_171` and `603_1226` (filed there under "Thorim").
- **Code** is under `src/Ai/Raid/Uld/Mimiron/`; "boss doc" is `docs/raids/ulduar/mimiron.md`; "core" is
  `boss_mimiron.cpp`. "The unit" is the Aerial Command Unit, "the pair" is Leviathan Mk II and VX-001 in phase 4.

## Baseline correction

The 27 of 30 is the first of two sets on the same build. The second won **25 of 30**, so the rate is **52 of 60**. Median
kill **8:47** from the self-destruct timer to the end (8:03 to 9:57), 3 deaths, 9 kills without any.

**Health is not in the trace as it is in the fight.** Emergency Mode adds 25% (core 500, 581, 630), so Mk II and VX-001
have 11.33M here and the unit 7.55M. `harmony-dk` shows 8.71M and 5.81M: ours is exactly **1.30** times that. Classic shows
9.06M and 6.04M: **1.25** times. The boss doc's "8,276,398 each, 33M, 69k a second" is out of date.

## TLDR

1. **The 30 seconds after the first Laser Barrage decide the pull.** 95 of our 119 phase 2 deaths fall 50 to 80 s into
   that phase. Pulls with at most one death there: 42 of 44 won. With two or more: 10 of 16, and 6 of our 8 wipes. Our
   paladins' Divine Sacrifice comes in only 22 of 60 pulls, usually at 61 to 75 s, when bots are already dying.
2. **In phase 3 our ranged leave the unit to kill Assault Bots.** `harmony-dk` leaves those to its tank and melee. Its unit
   is at 30% after the first Magnetic Core, ours at 54%. With an earlier second core: **11 to 16 s** a kill (Estimate).
3. **In phase 4 our hunters, mages and shadow priest cast area spells all phase.** They do less damage than in phase 1, and
   two thirds of the area damage hits the pair. The unit is last in all 47 kills measured, the raid waits: **8-10 s** (Estimate).
4. **Phases 1 and 2 and the handovers are fine**: ours are as fast as or faster than raids of the same gear.

## Where the time goes

| Kill | Mk II | VX-001 | Unit | Phase 4 | Active | Handovers | Bloodlust |
|---|---|---|---|---|---|---|---|
| **ours**, median | 81 | 84 | 120 | 124 | 409 | 48 / 24 / 32 | phase 4, 17 s in |
| ours / 1.30, against `harmony-dk` | 62 | 65 | 92 | 95 | **315** | | |
| `harmony-dk` | 77 | 79 | 90 | 87 | **333** | 51 / 29 / 33 | **none**: Exhaustion until 51:50 (Inference, icon) |
| ours / 1.25, against Classic | 65 | 67 | 96 | 99 | **327** | | |
| `mim-ahlaundoh` | 69 | 72 | 86 | 81 | **308** | 52 / 33 / 36 | phase 4, 5 s in |
| `mim-overclock` | 77 | 73 | 106 | 82 | **338** | 37 / 36 / 35 | phase 4, ~3 s in |
| `mim-kamikaze` | 86 | 74 | 104 | 148 | 412 | 48 / 32 / 38 | at the pull |
| `mim-celyss` | 85 | 76 | 131 | 136 | 428 | 51 / 47 / 40 | phase 2 |

Seconds, read off health bars to about 2 s (`mim-overclock`, `mim-celyss`: 5 s). The index has the unit dying 15-20 s too late.

- **Health setting:** about 82-94 s of our 409 s. No tactic changes that.
- **Phase 4 is the real gap.** `harmony-dk` does 133k/s there against 113k/s in phase 1, without Bloodlust. We do 121k/s
  against 139k/s, with it. The three fastest raids speed up when three targets stand together; we slow down.
- **Phase 3:** equal to `harmony-dk` on adjusted time, 10 s behind `mim-ahlaundoh`.

## What the raids do, phase by phase

**Leviathan Mk II.** Held in the room centre at first (`mim-ahlaundoh-0040`, `mim-celyss-0044`), ranged in a wide ring, 6 yd
apart. `mim-ahlaundoh`'s note gives each compass point a pair and puts melee on the left or right leg. The tank of
`mim-celyss` walks the boss off the mines and fire after each Shock Blast (`-0102`) and uses a defensive per Plasma Blast (`-0044`).

**VX-001.** Melee stand under it, ranged spread in a ring. `mim-overclock` calls "Raid Sac" by name: at 2:21, about 12 s in,
and at **3:01, on the first Heat Wave after the barrage**, about 52 s in (`-0221`, `-0301`). The frames I read of the others show no sign.

**The unit.**

- **Ranged stay on it, melee and a tank kill the Assault Bots.** `harmony-dk`'s threat list shows only the top seven names. On
  the Assault Bot at 49:25 they are the paladin tank and six melee (`-4925`); at 48:35 one is a warlock (`-4835`). On the unit
  they are mostly warlocks, hunters and a paladin (`-4850`, `-4910`). `mim-ahlaundoh`: the casters finish the unit with an Assault
  Bot and Junk Bots alive beside it (`-0512`). The guide agrees (`guide-mim-0804`). In `mim-overclock` some casters help.
- **Who holds it:** a warlock in `mim-ahlaundoh` (`-0441`), `mim-overclock` and the guide; a paladin in `harmony-dk`.
- **Cores:** two landings in `harmony-dk`, `mim-kamikaze`, `mim-overclock`, `mim-celyss`, `starkadal`; one in `mim-ahlaundoh`,
  `mim-sntt`, `nota-hpal`. First landing 33 to 47 s in, like ours. `harmony-dk` used the second within 3 s of looting it
  (`-4929`, unit at 16%). `mim-kamikaze` held its second for about 14 s (`-0540`).
- **A landing is worth the same as ours in damage:** `harmony-dk` 80% to 30%, 2.9M; ours 38 points of a bigger unit, 2.9M.
  Before the first landing the unit loses 29k/s there and 25 to 53k/s on Classic, against our 23k/s.
- **Leftover robots die in the handover**, not before (`harmony-dk-4949`, `mim-ahlaundoh-0530`).

**All three.** In `harmony-dk` the three stay within about 7 points, within 2.5 at the end, and all are under 1.5% together: 50 /
41-40-35 / 27-27-21 / 12-12-10 / 4-2-3% (`-5020`, `-5050`, `-5130`). In `mim-ahlaundoh` and `mim-celyss` the unit runs **ahead**
(21% against ~30% at 6:37), then everyone finishes the pair; `mim-celyss` ended with 12 s between the first and last part
(`-0942`). In `mim-kamikaze` the unit runs behind (`-0728`, `-0840`): it has the slowest phase 4. `mim-overclock` calls "Raid
Sac" at 6:26 and again at the second Frost Bomb, 6:50 (`-0626`, `-0650`).

**The handovers.** Nobody shortens them: they are scripted, and ours total 105 s against 108 to 138 s. What raids do in them:

1. Mk II to VX-001: the raid stands in one corner until the flames drop there, then runs to clean floor at VX-001
   (`harmony-dk-4548`, `mim-ahlaundoh-0155`, `nota-hpal-2901`: 3 of 3 checked). Our pocket is the same idea.
2. VX-001 to the unit: healing up, Healthstones, a group on clean floor.
3. The unit to phase 4: leftover robots die, then the raid waits at the wall for the flames. `mim-overclock` has its Army of
   the Dead out just before phase 4 (`-0620`).

**The fire.** Kept to one side that way. `nota-hpal` fights the unit and phase 4 away from it (`-3102`, `-3219`); our west camp
and moving phase 4 tank spot do the same.

## Video against ours

| Topic | Raids | Ours | Gap |
|---|---|---|---|
| Raid cooldown after the barrage | called at the first Heat Wave, ~52 s in (1 kill) | held until 6 members are at 45% or less: `MimironDefinition.cpp:116-121`, `:349-350` | 12 s late, absent in 38 of 60 pulls |
| Ranged target in phase 3 | the unit | Bomb Bot, Assault Bot, Junk Bot, then the unit: `Jobs/MimironTargets.cpp:155-157` | airborne, ranged aim at it only 18% of the time |
| Second core | at once at 16% | waits for the next Assault Bot unless the unit is at 25% or less: `Classes/MimironActions.cpp:1604-1614`, `Jobs/MimironCommon.h:155` | looted at ~77 s, used at 94 s |
| Ranged spells in phase 4 | not readable | "medium aoe" picks Volley, Blizzard, Mind Sear: `GenericHunterStrategy.cpp:115`, `GenericMageStrategy.cpp:232-260`, `ShadowPriestStrategy.cpp:133` | 22k/s of area damage, two thirds of it on the pair |
| Phase 4 order | unit level or ahead in 3 of 4 readable kills | pair waits 4 points under the unit: `Jobs/MimironTargets.cpp:409-422` | unit last in 47 of 47 |
| Bloodlust | 3 to 5 s into phase 4 in the two fastest week-1 kills | 15 s: `Jobs/MimironCommon.h:178`, `UldSharedMultipliers.cpp:252` | our 15-20 s cooldowns start at 2 to 9 s |
| Healers | 5 in `harmony-dk` (its healing meter), 6 in the guide | 4 | see "Not worth copying" |

## Proposals, best first

### 1. Divine Sacrifice when the beams stop

- **Bots would:** when the first barrage of phase 2 ends, one paladin with Divine Guardian uses Divine Sacrifice, the second
  about 6 s later. The same after the first barrage of phase 4. Divine Hymn joins when the raid drops, as today.
- **Evidence:** the timing table above, `mim-overclock-0301`, and the script: Heat Wave, Rocket Strike and Frost Bomb pile up
  during the 14.5 s cast and land together (core 1488). Phase 4 shows it too: in our 8 wipes 28 bots died 50 to 60 s in.
- **Gain (Estimate):** the boss doc gives 600-690k damage against 430-490k healing in those 15 s. Twelve seconds at 20% less
  is about 100k, half the shortfall. Halving the storm's deaths should move the win rate from 87% to about 91% and save about
  3 s a kill (6.5 s per storm death over 52 kills, 0.96 deaths each). A link, not a proof: weak pulls also lose more bots.
- **Risk:** low. The cooldown is 2 minutes and phase 4 starts about 3.5 minutes after the storm, so nothing is given up there.
- **Touches:** the hold above, plus one new job. Algalon already picks a paladin this way: `AlgalonExplosions.cpp:425-436`.
- **Boss doc:** the 45% rule once made the storm "kill nobody". That no longer holds; no user decision covers it.
- **A window must show:** a sacrifice 45 to 55 s into phase 2 in 8 of 10 pulls, and storm deaths under 0.8 a pull (now 1.6).
  **Back out** if Hand Pulse deaths in phase 4 rise above 0.7 a kill, today's rate.

### 2. Phase 3: ranged stay on the unit, second core sooner

- **Bots would:** at 25-man, ranged damage dealers take Bomb Bots in reach, then the unit, never the Assault or Junk Bot while
  the unit is alive. Melee kill the Assault Bot. The second core goes down at once when the unit is at 45% or less.
- **Evidence:** above. In both logs ranged put 14.5 to 15.3k/s into Assault Bots between landings, 15 points of the unit.
  Pets can't reach it, so 10 to 12 points move over. The first core waits for the next Assault Bot until 41 s anyway, so a
  slower first kill (25 s now, 38 to 40 s by melee alone) costs nothing.
- **Gain (Estimate, replayed on 50 kills):** both together **-16 s**, or **-11 s** if the second Assault Bot dies 8 s later.
  Ranged alone -9 s. The 45% alone only -2 to -4 s and a quarter of kills get slower, so don't ship it by itself. A landing
  now takes 38 points, not the 25 the constant was set for.
- **Risk:** medium. If melee need past 94 s for the second Assault Bot, half the gain goes. More robots stay alive longer.
- **Can't be copied:** on `mim-kamikaze` Assault Bots 2 and 3 came 32 s apart (`-0513`, `-0545`); our core delays the next
  by 23 s per landing (core 1658), so ours come 54 s apart. A third landing is therefore expensive here.
- **Touches:** `Jobs/MimironTargets.cpp:155-157`, `Jobs/MimironCommon.h:155`. 10-man keeps today's rule: it has few melee.
- **A window must show:** the unit at 35% or less at the second use (now about 45%), a third landing in under 15% of kills
  (now 19 of 50), phase 3 at 108 s or less. **Back out** if phase 3 deaths double from 17 per 52 kills.

### 3. Phase 4: no area spells for ranged

- **Bots would:** in hard mode phase 4, ranged damage dealers skip Volley, Blizzard, Flamestrike, Mind Sear and Hurricane and
  use their normal rotation on the unit. Warlocks keep their damage-over-time spells on all three. The existing floor rule
  already sends ranged to the pair once the unit is 4 points ahead.
- **Evidence:** damage per bot, phase 1 to phase 4: hunters 6.4 to 5.8-6.3k, mages 7.1 to 5.6k and 5.8 to 4.0k, shadow priest
  6.3 to 5.4k and 7.2 to 6.9k, although phase 4 has Heroism. Warlocks, who hardly cast area spells, go up: 7.0-7.2 to 8.3-8.8k.
- **Gain (Estimate):** once the pair reaches 7% the raid falls from 134k/s to 94k/s, 6 s a kill. The four classes at their
  phase 1 rate add 4 to 5k/s, another 4 s. The unit would lose about 48k/s instead of 32k/s.
- **Risk:** low to medium. The pair loses about 15k/s of splash, so melee must carry it.
- **Touches:** one multiplier shaped like `MimironFireBotAoeGuardMultiplier` (`Classes/MimironMultipliers.cpp:69`).
- **A window must show:** the unit last in under half the kills, phase 4 at 115 s or less. **Back out** if the raid does under
  130k/s between 10 and 90 s of the phase.

### 4. Heroism 5 s into phase 4 instead of 15

One constant. It would overlap the cooldowns our bots use at 2 to 9 s. About 1 to 2 s (Estimate). Risk: the opening Frost Bomb
run wastes some of it, which is why the boss doc chose 15. Test it last.

## What the footage confirms we already do right

The corner for the flames; a defensive for each Plasma Blast; the first core used at about 41 s; everyone on the unit during a
landing; leftover robots killed in the handover; Bloodlust in phase 4 (81 and 82 s with it there, 136 and 148 s in the two
kills that used it earlier); a phase 4 fought away from the fire.

## Not worth copying

- **Mk II in the room centre.** Ours stands 53 yd west, keeps the centre clean for VX-001, and phase 1 is already faster.
- **Killing Emergency Fire Bots** (guide, 9:36). The user chose to keep them, and they cost us 13 deaths in 52 kills.
- **A core saved for phase 4.** None in the frames I read, and the user ruled it out.
- **A warlock tank for the unit.** `harmony-dk` holds it with a paladin. The off-tank in phase 4 is the user's choice.
- **Two cores back to back** (guide, 10:01). Our carrier is built for it, but it happened in 5 of 52 kills.
- **Five or six healers.** A fifth costs a damage dealer, about 5% of the raid or 20 s a kill. Try proposal 1 first.
- **Raid icons on the kill target** (`harmony-dk`). The user doesn't want them.

## Questions for the user

1. **May ranged ignore Assault Bots in 25-man phase 3?** Today everyone kills them, because they drop the Magnetic Core. The
   `harmony-dk` raid, in our gear, leaves them to a tank and the melee. Recommendation: yes, 25-man only, together with the
   earlier second core.
2. **May a paladin use Divine Sacrifice at a fixed moment, right after the first Laser Barrage, even if the raid still looks
   healthy?** Today it waits until six members are at 45% health, which is often too late. Recommendation: yes.

## The eight wipes

The storm started four (`1201`, `1213`, `1218`, `1220`). `200` lost six melee by the end of phase 2 and hit the ten-minute limit
with the parts at 3-5%. `1198` and `195` collapsed under Hand Pulse. `179` downed the three parts 22.6 s apart, over the 15 s
allowed, and they stood up again. Five of the eight ran out of time, so the seconds from proposals 2 and 3 also help there.

## Not established

- Whether players cast area spells in phase 4: no video shows a ranged damage meter by spell.
- Why our bots move 40% (melee) and 34% (ranged) of phase 4, half of it walking back to their formation place. No video could
  be measured for the same thing.
- Why `mim-ahlaundoh` lost two players, how many `harmony-dk` lost, and any raid's item level: "our gear" for `harmony-dk`
  rests on it being that guild's first Ulduar night.
- The phase 3 replay leaves out `180` (one landing) and `1225` (its phase 3 is recorded in two pieces).
- Boss doc text that is out of date: the damage check in "Phase 3 is the DPS check", the 25 s event delay (now 23 s), "the
  storm after barrage 1 then killed nobody", and "no bot tank has taken a Plasma Blast".
