# Yogg-Saron 25 with no Keeper ("0 light")

The user's ask (2026-12-24): study YouTube videos of 0 light kills, so the hard mode strategy, which wins today with Freya as the only Keeper, can also win with none.
**The research is done. The user picked proposals 1 to 4 (2026-12-24), and the raid polish loop session builds them** for every Keeper count: decision 419 in
[icc-test-runs](../icc-test-runs/icc-test-runs.PLAN.md). **Played on 2026-12-25: 13 kills of 30 with no Keeper, 24 of 30 with Freya.** 1, 2 and 4 work; 3 never fired (a bug,
fixed in round 3). It wouldn't be enough alone, so round 3 built 5 too. Verdicts and what the next pulls must show: [the polish log](../icc-test-runs/polish/yogg-saron.md).

| Sheet | Holds |
|---|---|
| [facts/ours.md](facts/ours.md) | what losing Freya does to our own pulls: Sanity, the gaze, the phase 3 race |
| [facts/skulls-gaze-portals.md](facts/skulls-gaze-portals.md) | by the raid polish loop session: skulls, the ranged place beside Yogg, the fourth portal wave, a second race model |
| [facts/phases-1-2-and-sanity.md](facts/phases-1-2-and-sanity.md) | eight filmed 0 light kills: phases 1 and 2, the Sanity of all raiders |
| [facts/phase-3.md](facts/phase-3.md) | ten filmed kills: tanks, healers, the last 40 seconds, damage |

Earlier work: [December's speed kill study](../ulduar-speedrun-study/facts/yogg-saron.md), [our strategy](../../raids/ulduar/yogg-saron.md). Footage:
`G:/DevStuff/GitHub/azerothcore-wotlk-pb/build-toc-wt/_guides-uld/video-raw/`. Psychosis never hits a bot in the brain room (0 of 982 hits in 30 pulls).

## Result

- **Sanity is solvable.** Without wells and with the fourth portal wave we'd need, about 7 raiders a pull go insane as we play now (replay). Proposals 1, 2 and 4 bring that near 0.
- **Phase 3 decides.** The filmed raids win because he dies sooner; their tanks die earlier than ours (+93 to +126 s against +160 to +200 s). What we can copy is how they keep
  the healed Guardians off tanks and raid for the last seconds.
- **The race model** (wins, optimistic / middle / pessimistic fit). It ranks ideas and is no forecast; the no-Keeper rows take 10% damage for Freya, 4% for early turns and 25% more
  tank deaths for the lost healing, a guess:

| Case | Wins |
|---|---|
| Freya, as today (real: 44 of 60 pulls, 73%) | 86 / 73 / 52% |
| Freya, with proposal 3 twice a pull | 86 / 84 / 74% |
| No Keeper, today's tactic with proposal 1 | 68 / 33 / 0% |
| + proposal 3 twice | 70 / 50 / 1% |
| + proposal 4 | 59 / 60 / 7% |
| + tank deaths down 25%, if healing ahead of the hits gives that | 70 / 70 / 14% |

## Proposals, ranked

1. **A bot short of Sanity turns away before the gaze.** Now: everybody but healers turns once the gaze is up, and 83% of the hits land in its first instant. Change: a damage
   dealer under **17 Sanity, with no well up**, faces away from 13 s after the last gaze (the core never gazes sooner) until the next one ends, hitting a Guardian on that side if there is
   one. It replaces the rule that benches a bot for good at 15 Sanity. Filmed: a rogue lived through six gazes on 6 Sanity. Gain: insane raiders 4.4 → 0.1 a pull in the replay with
   three waves, for ~3.5% of damage dealer time. Needed for 0 light. Risk low. The fixed limit replaces the first idea, 4 Sanity per gaze still to come (+5): same result, fewer turns, no
   guess at the fight's end ([ours.md](facts/ours.md)). Tanks stay out of it: turned away from a Guardian they can't block or parry, and it saves them only 0.05 insane a pull.
2. **Walk past the skulls sideways.** Now: the skull turn gives up while a bot walks, and 139 of ~175 skull hits a pull land then. Change: same path, same speed, body turned.
   Gain: 78% of those hits, insane 7.3 → 4.0 on its own; with Freya less time in the wells. Not seen on film, only two recorders were followed below. Risk low.
3. **An immune warrior or druid taunts the whole pile near the end.** Now: from 12% of Yogg the healed Guardians stay on the tanks until they die. Change: a paladin casts Hand
   of Protection on a damage warrior, who uses Challenging Shout; Guardians only do physical damage, so for 6 s nobody is hit, 9-11 s if the tanks step away meanwhile. Once
   per warrior, when a pile gets deadly. Bot tanks must leave those Guardians alone while it runs. Filmed in `celyss` (11 s, nine full Guardians on a druid at full
   health) and in the guide. Gain: the model above, with Freya too. Risk medium: shouting before the protection lands kills the warrior.
4. **Ranged stand beside Yogg in phase 3.** Now: 39 yd off, with the Guardians between them and him, so shooting a Guardian means facing the gaze. All eight filmed raids stand against him.
   Change: a place ~16 yd from him. Gain: fewer gaze hits, ~4% damage. Risk medium: hunters are too close to shoot about half the time. The loop session checked the
   floor with `navprobe`: rings 15.5, 17, 19 and 21 yd round him, from -120° to 120° (0 is east), are all floor, in his sight and walkable from today's ranged spot.
5. **Army of the Dead kept for the last seconds.** Gain 3-6 s an army, since a full Guardian kills a ghoul a swing on our server. Only if 3 isn't enough: two area taunts add
   ~12 s, and 14 of the 17 wipes with no Keeper were short of more.

**Already being built** by the raid polish loop: healing Yogg's tanks before a hit lands (decision 415, `rt/predict-r2`), first pulls in its test window 218.

**Not proposed:** three healers (turned down 2026-12-23), a tank running off with the pile (needs Nitro Boosts, refused for Thorim's tanks, decision 405), Target Dummies (don't taunt on
our core), everybody on Yogg from the start (0-7% wins), an earlier Bloodlust (tested, worse).

## Next

The polish log's round 3 table judges 3 and 5 on the next pulls of both setups. Its open question, Heroism in the third brain trip when the Brain is behind, waits for the user.
