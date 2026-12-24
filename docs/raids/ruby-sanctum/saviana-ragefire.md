# Saviana Ragefire

Slug `saviana-ragefire`, prefix `sav.` ([README](README.md)). Code: `src/Ai/Raid/RS/Saviana/`; nodes `rs
saviana` run, side step, taunt, tranquilize, tank defensive, cover, stand, yield, resist aura, target, melee
flank. Script `boss_saviana_ragefire.cpp`. +x is north, +y is west; the lake lies west of her, the land east.

## Mechanics

Boss 39747 (25-man 39823). Heroic is the same fight as normal. Combat reach 6.3 yd. Health 5.4M (10) / 18.1M
(25) with this server's x1.3. No berserk, boundary or leash. Takes taunts without diminishing returns, immune
to all other control. She is in no object data list, so the tick finds her by a grid search.

| Ability | Script | Guide | Bots |
|---|---|---|---|
| Flame Breath 74403 / 74404 | 10 s, then every 20-30 s: 2 s cast, 24-32k / 34-43k fire, 30 yd deep, cone 60° on 10-man, 24° on 25-man | Face her away | It goes out over the lake; a button in the cast |
| Enrage 78722 | 15 s, then every 15-20 s, 10 s: +150% attack speed and a Fire Nova every 2 s on everyone within 100 yd, walls or not: 38k / 50k over five | Remove it at once | A hunter's Tranquilizing Shot |
| Flight | 30 s, then every 65 s (50 s, and its own `DelayEvents` adds 15): passive at takeoff, hovers 47 yd out over the lake, lands at (3151.1, 636.4) 16-17 s later on the top of her kept threat list | Prepare for the marks | Phase from her react state |
| Flame Beacon 74453 | 6.5-7.5 s after takeoff, 5 s, on 3 (10) or 6 (25) random players, tanks too, at any range | Stack and the marked run, or spread | The marked run |
| Blast 74456 | As the beacon ends: 8-10k fire within 10 yd and 5 s of confusion; everyone hit deals 2.5k a second to all within 8 yd (74457) | | |

**`IsLevitating()` is no phase flag**: the core rewrites it from her height, and she hovers on the ground too.

## Duties

- **Tank** (`sav.duty` 1): on (3150, 645), the water's edge, so she faces the lake. In the air phase he waits
  there alone, 26 yd from the stack, marked or not. The seat goes to an unmarked, unconfused tank while one
  lives, who taunts her as she lands; the second yields at 90% of the holder's threat until under 80%.
- **Stack** (`sav.place`): round (3152.4, 619.4), 17 yd inland of her landing point, nobody more than 4.4 yd
  from its middle. Ranged and healers stand there all fight, melee and the second tank come at takeoff.
- **Runs** (`sav.run`): seven places 18 yd round the stack, 45° apart, the tank's side left out. Neighbours
  are 13.8 yd apart, so a carrier 1 yd off its place still clears the next. The nearest pair goes first; a
  place beside a marked human comes last.
- **Stepping aside** (`sav.step`): from 2 s on, bots make 11.5 yd of room round a marked player who stands
  still, from 3.5 s on round any still in the stack, and 9.5 yd round a confused one. Only the bots in his
  circle move, never onto a run place.
- **Enrage** (`sav.tranq`): the first hunter with the shot ready fires at once, the next after 1.5 s. The
  generic shot is blocked so that it can't take the reserve's. Without a hunter the raid spends a cooldown on
  the Novas (`sav.cover`).
- **Tank buttons** (`sav.defensive`): Flame Breath's cast, an Enrage up 1.5 s, under 40% health; class nodes
  held until 25%. A human holder gets the same as calls (`sav.humancall`).
- **Fire resistance aura** from one paladin (`sav.resist`), raid cooldowns through `GetRaidCover`.
- **Targets** (`sav.target`): a player's skull, a Charscale that joined, then her. Nobody walks for her in the
  air: from the stack she is out of range, and the lake bed lies 15 yd below the shore.

## Decisions

| Choice | Source | Alternative |
|---|---|---|
| Stack, the marked run out | the user, over spreading out in advance; the guides are split | 28 probed places 13 yd apart |
| Neighbours step away from a marked player who stays | ours: ten confused in one group take 25k a second each | Trust him |
| The tank's own place is outside the stack | she lands on it, and he may be marked | He joins the stack |
| Tank at the water's edge | every filmed kill, and her fixed landing point | Inland, breath over the raid |
| No planned swap, no Heroism | nothing stacks on the tank; Halion comes within the debuff's 10 min | |
| No immunity against the blast | the data allows it, a run does the same for free | |

## Known gaps

- Nothing here was seen in a trace yet.
- A marked human deep in the stack who leaves after 2 s crosses bots that are stepping aside.
- Pets stay near her and can be caught by a blast.
- No bot uses Anesthetic Poison, so a rogue can't remove the Enrage.
- The generic "divine shield" at critical health can still drop her off a paladin tank.

## What a trace answers

| Key | Shape | Says |
|---|---|---|
| `sav.phase`, `sav.holder`, `sav.enrage` | raid | `1` ground, `2` air; who she is on; `1` while Enraged |
| `sav.duty`, `sav.yield` | per tank | `1` has her, `2` second; `1` while off her for threat |
| `sav.place`, `sav.run`, `sav.stand` | per bot | Stack place 1-24; run place 1-7; `held`, `walk`, `none` |
| `sav.mark`, `sav.caught` | per player | `1` with the beacon; `1` confused without having had it |
| `sav.step` | per bot | `1` making room, `stuck` no clear spot |
| `sav.target`, `sav.defensive`, `sav.tranq` | per bot | The resolver's rule; the button; `first` or `reserve` |
| `sav.cover`, `sav.personal`, `sav.resist` | per bot | The shared cover, personal and resistance helpers |
| `sav.humancall` | per call | The button a human tank was told to press |

`tools/botobs/bosses/saviana_ragefire.py`: `--tanks`, `--beacons` (each carrier's run and nearest neighbour at
the blast, who was caught, who made room), `--enrages` (length, shooter, Novas of 5), `--breaths` (whom each
hit, the button), `--places`, `--targets`, `--defensives`, `--deaths`, `--summary`.

First pull, 25N: nobody caught by a blast, every Enrage gone before its first Nova, no breath on a non-tank, a
tank on her within 2 s of each landing.
