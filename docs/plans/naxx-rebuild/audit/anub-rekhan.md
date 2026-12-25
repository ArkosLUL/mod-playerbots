# Anub'Rekhan: audit of today's strategy

Server facts: [../facts/anub-rekhan.md](../facts/anub-rekhan.md). Script: core `boss_anubrekhan.cpp` (`script:`). Code paths
are under `src/Ai/Raid/Naxx/` as of `400a49a94`: `A` = `Action/NaxxActions_Anubrekhan.cpp`, `H` = `NaxxBossHelper.h`,
`M` = `NaxxMultipliers.cpp`, `D` = `Definition/NaxxDefinition_Anubrekhan.cpp`. Room centre C = (3272.49, -3476.27).
"Model" marks a figure computed from speeds and radii, never measured in a pull.

## What the code does

| # | Behaviour | Can it work here | Verdict |
|---|---|---|---|
| 1 | Swarm seen by the aura on him, 28785 or 54021 (`H:1654-1662`) | Yes on both sizes, but 3 s late: the swarm is a normal 3 s cast (`script:133`, sheet), readable as his current spell | Change: start on the cast |
| 2 | Later swarms warned 3 s ahead by a 90 s clock from the first aura (`H:1665-1678`) | Yes: `script:131-138` repeats every 90 s. The clock starts at the aura, 3 s after the cast, so the warning is the cast itself | Drop once row 1 reads the cast |
| 3 | Main tank tanks normally, and walks 32 points on a 45 yd circle round C during the swarm (`A:212-219`, `H:1570`) | Runs, but he stays inside the swarm. He does 7.0 yd/s, the slowed boss 6.0 on both sizes, so he never gets 25 / 30 yd away. Model: 8 of 8 pulses hit him on 10N, 10 of 10 on 25N, about 75k nature damage because the debuff stacks (99), plus silence and pacify | **Change, worst defect** |
| 4 | The circle itself | Floor on all 32 points, but at 45 yd it runs on the slope to the slime (settled Z down to 284.4 against 287.08) and 4 points don't see C. At 43 yd all 32 see C, lowest Z 286.26; at 40 yd flat | Change: 43 to 45 yd, see the tactic file |
| 5 | Assist tank holds the guards 15 yd beyond the boss, away from C (`A:221-241`) | Fine outside the swarm. **No swarm branch** (`A:174-177` returns before `swarm` is asked), so he and the guard walk along with the boss inside 25 / 30 yd: silenced, pacified and stacked with him | **Change** |
| 6 | Everyone else on a 5 yd ring on C for the swarm (`A:198-210`) | Works while the boss stays 35+ yd out, which he does as long as the tank is slow (model: nearest 36 yd). A tank who gets ahead cuts his circle to about 31 yd on 25N, and the ring then stands in the swarm | Keep C, tighten the ring to 2 yd on 25N |
| 7 | Melee stop fighting for the whole swarm (`A:178-182`, `M:495-507`) | Works, costs 16 / 20 s each. A new guard appears at every swarm +3 s (`script:135`), and killing it is what the guides use the window for | Change: melee kill the guard at the far wall |
| 8 | Ranged and healers latch a slot on a 240° ring 20 to 28 yd round him (`A:243-282`) | Works. The arc spaces neighbours, but Impale is a **29° cone from him, 45 yd long (46.5 with the player's own size)**, so only the bearing counts: 17 people on 240° stand 14° apart, and a cone always takes 2 | Keep; space by bearing, distance is free |
| 9 | 8 yd drift band, 3 yd tolerance, latch dropped by a swarm (`A:271-280`, `H:1579`) | Works | Keep |
| 10 | Melee walk back to their target after a swarm (`A:189-194`) | Needed: a raid action has to restore the chase | Keep as a shared "back to target" |
| 11 | Targets: main tank boss; assist tank newest guard no tank holds; everyone guards by lowest guid, then scarabs on healers, on others, any, then boss (`A:68-153`) | Works; guard entry is 16573 on both sizes, so 25N is found. No skull is read | Keep the order, add the player's skull |
| 12 | Scarabs one by one | Works, slow on 25N: 10 scarabs of 25,200 health per guard | Change: splash picks and one Frost Nova |
| 13 | Misdirection and Tricks from the boss to whoever tanks him (`A:314-328`, `D` row +3) | Works. Nothing sends a new guard to the assist tank | Keep; add the guard once it is up |
| 14 | `CombatFormationMoveAction` off for all but melee outside the swarm; `FleeAction`, `MeleeAction`, `ReachTargetAction` off in it (`M:468-510`) | Works | Replace by `OwnMovement` on the same windows |
| 15 | Per-bot slots reset when the helper loses the boss (`H:1755-1765`) | The static map keeps one entry per bot for the life of the server, and `Reset` clears only the asking bot | Replace by `RaidInstanceState` |
| 16 | Reposition at most once a second (`H:1585`) | Works | Drop with the latch of the shared walk |

## What the script does that no code answers

- The 3 s cast bar of the swarm, on both sizes (row 1).
- 25N starts with two guards at (3299.7, -3502.5) and (3299.1, -3450.9); 10N gets its first at +17.5 s. Both get one at
  (3331.2, -3476.6), **east behind his spawn**, 3 s after each swarm cast.
- Guard Acid Spit stacks on its tank (500 / 600 per 2 s, new stack every 4 to 7 s), and Frenzy under 30%: no defensive,
  no priority.
- Guards are immune to stuns, roots and snares (the page `naxxramas.wtbc10` says they can be stunned; here they can't).
- Scarabs come out of every **dead player** too (5 each, `script:107`), at that player's place.
- Impale throws people up (interrupts casts) at a random player every 20 s from 15 s on.
- Burst: `NaxxBurstWindowMultiplier` has no branch for him (`M:654-722`), so cooldowns run into a swarm nobody fights in.

- **Broken data on 10N:** Corpse Scarab 16698 has 2 health. `mod-individual-progression` (`vanilla_creatures.sql:23534`) sets level 60
  and `HealthModifier` 2 on `exp` 2. Original: level 80, `HealthModifier` 1, `DamageModifier` 1, `RangeAttackTime` 2000, so 12,600 health.
  Crypt Guard 16573 is right (level 81, 234,594), so are both 25N entries. Whether to repair it: `../tactics/thaddius.md`.

## What `naxxramas.md` says that is wrong

| Line | Claim | Fact |
|---|---|---|
| 62 | Impale damages an area round the victim | 29° cone from the boss, 45 yd (sheet; effect 2 `UNIT_CONE_ENEMY_24`) |
| 64 | Swarm about 15 yd | 25 yd on 10N, 30 yd on 25N, centre to centre: a creature's area spell adds no target size (`Spell.cpp:9646-9660`) |
| 64 | About 20 s, zero warning | 16 s on 10N, 20 s on 25N, with a 3 s cast bar |
| 64 | He is not slowed | -40% on 10N, -25% on 25N: 6.0 yd/s on both |
| 93 | He is a fixed 45 yd from C for the window | Model: he starts at his tank spot (36 yd out at spawn) and cuts the corner |
| 102-104 | The kiting tank is not being hit | He is inside 25 / 30 yd for the whole swarm unless something speeds him up (row 3) |
| 26 | Threat redirect unimplemented | `AnubrekhanRedirectThreatAction` is wired at +3, for the boss; the add redirect is still missing |
| code `H`, `NaxxSpellIds.h:143` | 28786 is never cast | It is the pulse 28785 triggers; 54022 on 25N |

Still right and binding: predicting Impale (`:85`) and a stack that trails the boss (`:91`) stay reverted.
