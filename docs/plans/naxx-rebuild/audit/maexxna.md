# Maexxna: audit of today's strategy

Server facts: [../facts/maexxna.md](../facts/maexxna.md). Script: core `boss_maexxna.cpp` (`script:`). Code under
`src/Ai/Raid/Naxx/` as of `400a49a94`: `A` = `Action/NaxxActions_Maexxna.cpp`, `T` = `NaxxTriggers.cpp`,
`D` = `Definition/NaxxDefinition_Maexxna.cpp`; `Mv` = `src/Ai/Base/Actions/MovementActions.cpp`.

## What the code does

| # | Behaviour | Can it work here | Verdict |
|---|---|---|---|
| 1 | Ranged damage dealers attack the nearest cocoon at +5 while a member has 28622 or a cocoon is in reach (`T:411-455`, `A:21-51`) | Finds the cocoon (entry 16486 on both sizes, looked up without sight). But the action returns false once the cocoon is his target (`A:47`), so `dps assist` (50) sees another "best" target and takes him back, and the row fires again: the target flips from tick to tick and casts get lost | Change: one target rule for the fight with `OwnTargeting` |
| 2 | The trigger fires on the stun, 4 s before the cocoon exists (`T:436`) | Harmless, the action finds nothing | Use the time: walk into range of the wall |
| 3 | Only assist tanks attack spiderlings, at +2 (`T:457-478`, `A:53-90`) | On 10N the second tank does it alone; 8 of them at 6,300 / 12,600 health in 10 s is not one tank's work | Change: the whole raid's area damage |
| 4 | `rear flank` for every non-tank at +1 (`D`, `Mv:2461-2500`) | Harmful. It works on the **current target**, not on her, and stands at half melee range. With her as target it pulls ranged and healers 11 yd beside her, into the spiderlings' path. With a cocoon as target it sends the ranged to the foot of the wall, with a spiderling round the spiderling. It also refuses the place right behind her, although she has no tail attack | **Drop, worst defect** |
| 5 | `avoid aoe` for every non-tank at +1 (`D`) | Nothing in this fight leaves a circle on the floor | Drop |
| 6 | Rows 4 and 5 share one priority | The order is only the order of insertion | Drop with them |
| 7 | No tank place, no targeting rule, no movement rule, no cooldown plan | - | Build |

No state exists, so nothing survives a wipe. No branch reads a real player, and a player's skull is ignored.

## What the script does that no code answers

- **Web Spray** at 40 s, then every 40 s (`script:213-217`): the whole room, the tank too, stunned for 4 s (10N) or 6 s (25N), 1.75-2.25k /
  5.2-5.8k. A stunned tank neither dodges nor parries. 25N: 3 to 4 swings of about 10k after armor, 34k with no heal possible.
  Nothing prepares him: no button, no shield, no healing over time.
- **Spiderlings** at 30 s, then every 40 s (`script:226-233`): eight at her centre, each at a random player, exactly **10 s before each
  spray**. Alive in the spray they bite stunned players with Necrotic Poison (every 6 to 9 s).
- **Necrotic Poison** on her victim at 5 s, then every 30 s (`script:222-225`): healing taken -75% (10N) / -90% (25N) for 30 s, a poison. The
  cast at 35 s lands 5 s before the first spray. Only the class nodes answer it (24 to 57), below every raid row.
- **Frenzy** once under 30% (`script:234-241`): damage +50% / +75%, speed +50%. On 25N a spray in Frenzy is about 5 swings of 18k, 90k in 6 s:
  no tank lives through that without a big button.
- **Web Wrap** at 20 s, then every 40 s (`script:142-197`, `:242-256`): 1 / 2 random players but never her victim. Healers and the off tank can be
  taken. Wall points lie 60 to 87 yd from her spawn, 20 yd above the floor. 2.9-3.6k
  per 2 s, so a free player with 25k health lives about 14 s. The cocoon has 5,040 / 12,600 health.
- **Poison Shock** every 10 s: 90° cone, 31.5 yd to a player's centre (the guides say 15), 4.6-5.9k on 25N. Within 2 yd of her centre the
  core skips the angle, so nobody may stand inside her. Today nothing keeps anyone out of it but row 4.
- She evades beyond 100 yd from (3486.6, -3890.6, 291.8) (`script:107-115`).
- Her adds have the right health on both sizes (17055 / 29279: 6,300 / 12,600; 16486 / 30183: 5,040 / 12,600).
- Burst has no branch for her: cooldowns go at the pull, and nothing keeps any for the last 30%.

## What `naxxramas.md` says that is wrong

Nothing: the doc has no section on her. Line 26 calls her threat redirect unimplemented, which is true; with a single tank on her it is
not needed. For the new section: the floor of her room is a bowl, z 293.6 in the middle, 299.4 at her spawn, 302.6 behind it. A
place behind her given with z 300 settles at z 158, far below the room (navprobe), so every place needs its own z.
