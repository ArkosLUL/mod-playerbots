# Patchwerk

Slug `patchwerk`, prefix `patchwerk.` ([Naxxramas](../naxxramas.md)). Code: `src/Ai/Raid/Naxx/Patchwerk/`; nodes `patchwerk`
healthstone, frenzy save, tank cooldown, position, spike heal, beacon, shield, heal ahead, heal tank, redirect threat,
choose target. Script `boss_patchwerk.cpp`.

## Mechanics

Boss 16028 (40-player raid 351028), health 5.62M (10) / 16.95M (25), melee reach 8.8 yd. He patrols a strip beside the
slime channel, (3294, -3233) to (3103, -3146), floor 294.06, about 24 yd wide, and stays where his tank stands. Nothing he does
before the berserk hits an area.

| Ability | Script | Bots |
|---|---|---|
| Hateful Strike 28308 / 59192 | About every 1.1 s from 1.5 s on, 20-27k / 79-81k before armor. Candidates: the next players on his threat list after his victim who are in melee reach, pets never. 10: the first of them is hit. 25: the healthier of the first two. Each candidate gets 1,000 threat, a dodged strike included. Nobody in reach: his victim is hit | Two soakers, on 10 one |
| Frenzy 28131 | Once at 5%: +25% damage, +40% attack speed | Buttons and outside saves |
| Berserk 26662 | 6 min | Dead long before |

## Duties

- **Main tank**: the tank who holds him, whoever that is. A soaker who overtakes him changes places with him; nobody
  taunts, but for the main tank while a player who is no tank has him.
- **Soakers**: the next two tanks, on 10 the next one. With one missing on 25, the plate damage dealer with the most health
  stands in and uses his defensives.
- **No soaker left on 10**: every melee dealer goes to the ranged camp, so the strikes go to the main tank, until a tank is raised.
- **Damage starts** (`patchwerk.opened`) when all tanks have him in reach and in combat for 3 s, at the latest after 10 s.
- **Threat brake** (`patchwerk.brake`): a melee dealer stops at 90% of the lower soaker's threat until he is under 80%.
- **Redirects**: main tank for 8 s, then the soaker with less threat, without pause.
- **Cooldowns and Heroism** (`patchwerk.burst`): from 10 s on once nobody is braked, at 20 s in any case.

## Places

Set once he stands on a tank, again only if he moves 3 yd:

- Main tank: where he met him. Soakers: 90° to each side of him, 2 yd inside melee reach. Melee: behind him.
- Ranged and healers: one 3 yd ring, 20 to 24 yd out, of 72 spots the one nearest to where they already stand. A spot counts when the
  straight line to him and the ring are dry, within 1.5 yd of his floor and in sight. None: they stand as they came.

`navprobe` knows no slime; the server is asked for liquid under each point.

## Healing

- **Healers' tanks**: paladins first, then by guid: soaker, soaker, (both again from five healers on 25, three on 10), main tank. Each
  heals his tank below 90%.
- **Beacon of Light** on another tank than the paladin's own.
- **Power Word: Shield** from a discipline priest on every tank without Weakened Soul, soakers first.
- **[Predictive healing](../README.md#predictive-tank-healing-raidpredictivehealingh)** (`patchwerk.ahead`, `patchwerk.spike`):
  his swings and the next three strikes, the first counted 0.5 s ahead. On 25 each strike is dealt to the soaker who would then be the healthier one.

## Soakers' buttons

- From 20 s on, one at a time, first by the one with more left. Below 25% only those with a cooldown of up to 60 s, and the class
  rows are held above 35% health; in the Frenzy everything.
- In the Frenzy one Pain Suppression, Guardian Spirit or Hand of Sacrifice for each soaker.
- Healthstone below 40% health.

## Decisions

| Choice | Why |
|---|---|
| Soakers at his side | They can parry and block there, and he need not turn far for a strike |
| No soaker switch, no walk | Every step costs damage, and nothing in the fight asks for one |
| Main tank follows his threat list | A fixed main tank would need a taunt, and the strikes make a soaker overtaking him harmless |
| Ranged camp by where they stand | He has no cleave; behind him would be a 45 yd walk from the door |

## Tried and dropped

- **No rows at all**: he died in 1:47 to 2:22, but a melee took a strike at 0:05, before both off-tanks had reached him.

## What a trace answers

| Key | Shape | Says |
|---|---|---|
| `patchwerk.holder` | raid | Who he is on |
| `patchwerk.opened`, `patchwerk.burst` | raid | `1` once damage, once cooldowns are free |
| `patchwerk.camp` | raid | The ranged camp, all 0 when none was dry |
| `patchwerk.duty` | per bot | `main tank`, `soaker`, `stand in`, `melee`, `ranged`, `healer`, `stepped back` |
| `patchwerk.brake` | per bot | `1` while the bot holds its threat |
| `patchwerk.defensive` | per bot | The soaker's button |
| `patchwerk.ahead`, `patchwerk.spike` | per healer | Heals ahead and answers to a deadly hit |

`tools/botobs/bosses/patchwerk.py`: `--strikes` (who took them), `--opener` (when each duty reached him, the brake), `--places` (drift,
camp, who stood under his floor), `--buttons`, `--heals`, `--burst`, `--tanks`, `--deaths`, `--summary`.
