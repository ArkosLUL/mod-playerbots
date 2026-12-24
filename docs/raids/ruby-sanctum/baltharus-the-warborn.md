# Baltharus the Warborn

Slug `baltharus-the-warborn`, prefix `bal.` ([README](README.md)). Code: `src/Ai/Raid/RS/Baltharus/`; nodes
`rs baltharus` taunt, tank defensive, run, stand, yield, tank hot, target, melee flank. Script
`boss_baltharus_the_warborn.cpp`. Distances run from centre to centre; +x is north, +y is west, a heading of
0° is north and 90° west.

## Mechanics

Boss 39751, clone 39899 (25-man 39920, 39922; `GetEntry()` returns the 10-man id on every size). Heroic is the
same fight as normal. Combat reach 13.5 yd, so his melee reaches 16.3 and his own chase stops at 15.5. Health
4.5M (10) / 14.5M (25) with this server's x1.3. No berserk, boundary or leash. Boss and clones take taunts
without diminishing returns and are immune to all other control.

| Ability | Script | Guide | Bots |
|---|---|---|---|
| Cleave 40504 | 11 s, then 24 s: 110% weapon damage on the victim and two more in his front half within 10 yd of him | Behind him | Melee flank |
| Blade Tempest 75125 | 15 s, then 24 s: 4 s, a hit of 75126 every 0.5 s in a 60° cone 15 yd deep, 560% weapon damage in all. He neither turns nor chases meanwhile | A tank cooldown each time | The holder stands on the edge of his reach, outside the cone; a button when he is inside |
| Enervating Brand 74502 | 13 s, then 26 s: 10 s on random players within 60 yd, tanks too, 2 (10) or 4 (25) of them. Each carrier puts 74505 on everyone within 12 yd every 2 s: −2% damage and healing done, 10 s, its own stack per carrier | The marked leave the raid | Marked ranged and healers run; marked melee and tanks stay |
| Siphoned Might 74507 | A brand carrier within 27 yd of the unit that branded him gives it +2% damage every 2 s, one shared stack, 10 s | A cooldown while it is high | Runs end 27.5 yd from him and every clone; a button from 15 stacks |
| Split | At 50% (10), 66% and 33% (25), after his running cast: Repelling Wave 74509 hits everyone within 20 yd for 4-5k, stuns 3 s and throws 31 yd, and he sheds his debuffs. 1 s later a clone steps out 12 yd to his right | A second tank takes it at once | A tank waits for it 28 yd out, past the wave |
| Clone | His health at that moment, own pool and threat, passive for 2 s, then his abilities with 4 (10) or 10 (25) brands. **Every clone vanishes when he dies** | Clone never hit | Never a target |

## Duties

- **Holder** (`bal.duty` 1): stands still on (3138.3, 381.0), solid rock behind him that stops the wave's
  throw. A step further out, at 18 yd on that line, he is out of sight of the raid.
- **Clone tank** (2, 3): waits on (3125.1, 389.5), taunts the clone and holds it on (3109.1, 389.5), 27 yd
  from the boss. On 25-man a free third tank takes the second clone, else the same tank holds both.
- **Second tanks yield** at 90% of the holder's threat until under 80%.
- **Groups** (`bal.place`): three clumps 28 yd from his spawn, seven places 3.5 yd apart in each. Healers at
  125°, in reach of both tanks (places 1-7), ranged at 75° (8-14) and 28° (15-21). Held while he stands within
  15 yd of his spawn.
- **Runs** (`bal.run`): 17 fixed places 35 to 44 yd out. A carrier takes the nearest one 12.5 yd from every
  other player's place and 27.5 yd from boss and clones, picks again when one of them comes nearer, and
  returns with the mark gone. `255`: none free, so it stays.
- **Tank buttons** (`bal.defensive`): inside a Tempest, from 15 Siphoned Might, under 40% health; class nodes
  held until 25%. A human holder gets the same as calls (`bal.humancall`).
- **HoTs** on every tank from 4% above a split (`bal.hot`), since a thrown tank can be out of heal range.
- **Targets** (`bal.target`): a player's skull, a Charscale that joined (until he is at 10%), then always the
  original, found through the instance script: a search by name can return a clone.
- **Heroism** at the pull, by the generic rule.

## Decisions

| Choice | Source | Alternative |
|---|---|---|
| Loose groups, marked ranged and healers run | the user, over a standing spread; the guides | Nobody moves, as in three filmed 25-man kills |
| Marked melee and tanks stay | the user: a melee loses 12 s, ten melee beside him 14 s together | Everybody runs |
| Tank on the edge of his reach | script: melee 16.3 yd, Tempest 15 yd | A cooldown for every Tempest |
| Clones ignored | they vanish with him; a kill costs up to 66% of his health in damage | |
| Heroism here, on neither of the next two | two filmed 25 heroic kills; the debuff would last into Halion | |
| No damage stop before a split | the script waits for his cast anyway | |

## Known gaps

- Nothing here was seen in a trace yet. Whether a bot tank settles 15.1-16.3 yd out decides how many Tempests
  hit him.
- On 25-man with two clones up to 24 marks are out: some carriers find no free run and stay in their group.
- A marked human who stands still costs his neighbours 10% damage and healing; bots don't step away from him.
- The generic "divine shield" at critical health can still drop the boss off a paladin tank.

## What a trace answers

| Key | Shape | Says |
|---|---|---|
| `bal.phase` | raid | Health band: 1, 2, 3 |
| `bal.holder` | raid | Who Baltharus is on; a clone's victim is in no probe |
| `bal.siphon` | raid | Siphoned Might stacks on Baltharus |
| `bal.duty` | per tank | `1` boss, `2` clone, `3` waits for one, `4` free |
| `bal.place`, `bal.run` | per bot | Group place 1-21; run place 1-17, `255` none free |
| `bal.stand` | per bot | `held`, `walk`, `none` |
| `bal.yield` | per tank | `1` while off the boss for threat |
| `bal.target` | per bot | `boss`, `clone`, `stray`, `skull`, `none` |
| `bal.defensive`, `bal.hot` | per bot | The button; the tank a HoT went on |
| `bal.humancall` | per call | The button a human tank was told to press |

`tools/botobs/bosses/baltharus_the_warborn.py`: `--tanks`, `--clones` (whom each was on, nearest yards to
him), `--brands` (per wave each carrier's run and nearest neighbour 6 s in, the worst debuff, Siphoned Might),
`--tempests` (whom each hit, the button), `--places`, `--targets`, `--defensives`, `--deaths`, `--summary`.

First pull, 25N: no Tempest hits a non-tank, every ranged and healer carrier 12 yd clear by 6 s, each clone on
a tank within 5 s and 20 yd or more from him, nobody on a clone.
