# Kel'Thuzad

Slug `kel-thuzad`, prefix `kel.` ([Naxxramas](README.md)). Code: `src/Ai/Raid/Naxx/Kelthuzad/`; nodes `kel'thuzad`
interrupt, shield in fissure, flee shadow fissure, control chained, reach chained, heal frost blast, tank cooldown, raid save,
step from weaver, recall pets, position, choose target. Script `boss_kelthuzad.cpp`; the 40-player raid has `boss_kelthuzad_40.cpp` in
`mod-individual-progression`, with the Chains commented out.

## Mechanics

Boss 15990 (40-player raid 351019), 6.8M (10) / 19.0M (25) health, combat reach 6 yd: melee hits him from 8.8 yd. No berserk:
phase two deletes its timer. The middle of the room is (3716.19, -5106.58).

**Phase one**, 228 s. He stands 34 yd from the middle at 347°, can't be attacked (`UNIT_FLAG_NON_ATTACKABLE`) and is on nobody.
Packs parked 55 yd out join whoever comes near them; pets count, totems don't. Those that never fought despawn when he wakes.

| Add | Comes | Does |
|---|---|---|
| Soldier 16427 | Every 3.1 s, slow, 5.7k health (25) | Dies on its first touch: 3.5k / 5k to everyone |
| Soul Weaver 16429 | Every 30 s, slower still, 197k | Each swing knocks back all in a 71° cone of 30 yd in front of it, 5k / 7.5k |
| Unstoppable Abomination 16428 | Every 18.5 s, 270k | Mortal Wound every 15 s: 10% less healing, stacks to 8 |

**Phase two.** He walks to his victim and stops 4-5 yd short of it.

| Ability | Script | Bots |
|---|---|---|
| Frostbolt 28478 / 55802 | Every 2-10 s on his victim, 2 s cast, 11k / 30k | One interrupt per cast |
| Frostbolt volley 28479 / 55807 | Every 15-30 s, instant, 5k / 8k to everyone | - |
| Detonate Mana 27819 | Every 30 s on anyone with mana, tanks too: after 5 s the whole mana pool as damage (27820) to allies within 10 yd | The carrier steps out |
| Shadow Fissure 27810, creature 16129 | From 25 s every 25 s under a random player: 99-141k (27812) within 4 yd after 2 s, then every 2 s for 10 s | Step out |
| Frost Blast 27808 | Every 45 s: freezes a random player and all within 10 yd, after 1 s again from each of them. 26% of maximum health a second for 5 s. On 10 never the tank | Spacing, one healer per victim |
| Chains 28410 | 25 only, every 90 s: three players for 20 s, never his victim, triple damage done and six times healing taken | Control |
| Guardians 16441 | From 45% + 20 s, one every 5 s, 2 / 4, 80 yd out, on his victim first. 8.2M health, tauntable, no control works, +15% damage every 15 s | One off-tank |

Only the two Frostbolts, the soldiers' Dark Blast (28457, 55714) and the weavers' Wail of Souls (28459, 55765) have an id per size.

## Phase one

- **Healers** on a circle of 5 yd round the middle, **ranged** on 9 and 14 yd, evenly over all sides.
- **Ranged** take a soldier within 15 yd of a player first, the nearest one; then a weaver, other soldiers, abominations. They and
  healers step to 12 yd from a weaver within 9.
- **Tanks**: each abomination is dealt to the tank with the fewest. **Melee** take the one with the least health, within 20 yd of
  the middle, and wait in the middle without one.
- **Pets** go for targets within 22 yd of the middle and come back beyond 26. Shadowfiend, Raise Dead, Army of the Dead, Feign Death,
  Invisibility and Vanish are off; damage cooldowns wait.

## Phase two

| Who | Place |
|---|---|
| Boss tank | (3709.19, -5104.86), 7.2 yd from the middle |
| Melee, three camps | 8.2 yd from him at 104°, 256° and 180° from his tank: (3714.1, -5114.3), (3718.0, -5098.9), (3722.1, -5108.1). 10.1 yd apart, 10.6 yd to the tank |
| Other tanks | The rear camp |
| Guardian tank, from the first Guardian on | (3725.5, -5122.0), 18 yd from the middle |
| Ranged and healers | One ring: 12 places on 24 yd for up to 10 of them, 16 on 28 yd, 20 on 33.5 yd with the small ring inside for more. Healers' places come first and are spread. A place belongs to its player for the whole fight, dead or alive |

The camps hang on the spot where he stands still with his tank in place, so they follow a real tank who holds him elsewhere.
On the ring of 12 two places stay empty: 5 behind the Guardians, 8 beside the spot of a melee with Detonate Mana. The floor
rises from 141.3 to 142.0 between 15 and 20 yd from the middle. All places are checked with `navprobe`.

- **Frostbolt**: `kel.interrupter` names one bot per cast: melee, then ranged, then tanks, within each the shortest cooldown. The
  next is asked 0.7 s later if the cast still runs, or when the first is frozen. The class's own interrupts are off.
- **Shadow Fissure**: who stands within 5.5 yd stops its cast and steps to 6.25 yd: ranged never outwards, melee and tanks within his
  reach, away from others. Everybody else goes on. Nobody walks to a place or across a fissure while it stands.
  Who is frozen on one casts Divine Shield, Ice Block or Dispersion; anybody without them dies. A tank drops the shield once he is
  out, or he loses his targets. About 230 s into phase two both spells come within 0.5 s (5 x 45 s, 9 x 25 s).
- **Detonate Mana**: a ranged carrier steps 3 yd outwards only with somebody within 11.5 yd of its place and goes on casting. A melee
  one steps between two camps, 16.5 yd from him. The boss tank and the Guardian tank stay: nobody is near them.
- **Frost Blast**: every victim who would die gets its own healer, whose cast on somebody else ends. Nobody runs from a victim.
- **Chains**: one controller per victim (`kel.control`) out of Cyclone, Hammer of Justice, Hex, Polymorph, Repentance, Fear and
  Blind, the least worn off first; the next one is named 1.5 s before control ends, so Cyclone's 6, 3 and 1.5 s are followed by
  another spell. Area damage and strikes that jump to further targets, by a talent too (Hammer of the Righteous, Revenge with Improved
  Revenge), stop within 15 yd of a chained friend, area damage also beforehand if it would still run when the Chains are due.
  A chained bot casts and attacks nothing of its own: it would break out of a stun or strengthen itself.
- **Guardians**: the first tank after the boss tank taunts each one within 30 yd and holds them at his place; if he dies or is
  chained, the next one does. One on a player who is no tank comes first, even before those on ghouls. If that one is more than
  30 yd from his place, he steps to 28 yd from it once his taunt is ready. Nobody else hits them, and area spells are off while
  they stand: four of them drew 35 in 50 s that belonged on him. A real tank who holds one has the job.
- **Damage cooldowns** of 2 minutes and less run from phase two on; longer ones, Heroism and the potion wait for 45%.
- **Tank buttons**: the boss tank when nobody is left to interrupt a cast, the Guardian tank from his third Guardian on.
- **Raid cooldowns**: Divine Hymn or Tranquility at the second volley under 45%; Divine Sacrifice first with three or more frozen or under
  40% health. 15 s or more apart. Only a cast answers the volley: who has not cast after 3 s, is frozen, chained or dead is replaced.
  A healer with a frozen patient gives Divine Sacrifice at most, never a channel.

## Decisions

| Choice | Why |
|---|---|
| Three melee camps | On an arc 3 yd apart one Frost Blast froze four or five of the melee and tanks; here it takes one camp |
| The camp behind him 8.2 yd from him, not at a fixed point | With his tank in place he stands 2 yd nearer to it than the middle: a fixed point behind the middle is out of reach |
| One row walks a bot, none but the fissure step cuts a cast | Three rows took the melee in turn: 28% of phase two on foot in the first 25-player kill |
| Guardian tank 18 yd out | Farther from the ring and the camps than Frost Blast jumps |
| Soldiers before weavers | A weaver needs 40 s to arrive, a soldier's touch hits everyone |

## Traps

- **A chained raider can't be found through `rti cc target`, `cc target` or `possible targets`**: `AttackersValue::IsPossibleTarget` drops
  unflagged group members. Walk the group.
- **`CanCastSpell` is no range check** ([action-selection.md](../../engine/action-selection.md#casting)) and refuses every
  spell on a cycloned or immune friend and by a stunned caster, so the follow-up, the shields of the frozen and heals on them are
  cast without it.
- **No immunity ends Frost Blast**, Every Man for Himself neither: stun and damage ignore them, so a shielded player still needs heals.
- **Adds count only once they fight and within 45 yd of the middle**: parked ones wander, so "moves" is no sign.

## Tried and dropped

- **Two rings, 24 and 14 yd**: the inner places were 6 yd from the melee.
- **Running from a Frost Blast victim**: the second jump comes after 1 s; the run only broke the spacing.
- **13 yd round a fissure**: half the raid ran for 10 of every 25 s.
- **Cyclone alone**: covers one of three victims for half the time; in the first pulls no druid cast it, and a chained shaman's
  Windfury killed a friend.

## What a trace answers

| Key | Shape | Says |
|---|---|---|
| `kel.phase`, `kel.holder` | raid | `1` adds, `2` fight, `3` under 45%; who he is on |
| `kel.bursthold` | raid | `2` all damage cooldowns wait, `1` the long ones, `0` none |
| `kel.bolts`, `kel.interrupter`, `kel.boltopen` | raid | Frostbolts so far; who is asked; `1` when nobody is left |
| `kel.control`, `kel.rescue` | per bot | The chained player it controls, the frozen one it heals; `0` when done |
| `kel.guardiantank`, `kel.raidsaver` | raid | Who takes the Guardians, who gives a raid cooldown |
| `kel.duty`, `kel.target` | per bot | `boss`, `guardians`, `offtank`, `melee`, `ranged`, `healer`, `step`, `detonate`, `control`, `frozen`, `chained`; the resolver's pick |
| `kel.defensive` | per tank | The button pressed |

`tools/botobs/bosses/kel_thuzad.py`: `--adds`, `--interrupts` (each Frostbolt that landed and who was asked), `--blasts` (first
heal per victim), `--detonate`, `--fissures`, `--chains` (time to the first control, share held), `--guardians` (time to
their tank, area spells cast meanwhile), `--support`, `--moving` (share of phase two on foot, by role), `--tanks`, `--deaths`, `--summary`.
