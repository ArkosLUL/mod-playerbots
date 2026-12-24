# Ruby Sanctum trash: tactics

For the interview and the lane that rebuilds `Trash/`. Server facts, packs A to H and the audit are in `../facts/trash.md`,
videos in `../facts/video-minibosses.md` (keys `pp`: 25 heroic; `mt`: 25 normal; `su`: 25-man clip; `ch`: 10-man), guide
tags in `../rs-rebuild.SOURCES.md`. +x is north, +y is west. Cheats are named by their trace key.

**The fight here.** Heroic equals normal. No boss's script needs a pack dead. Packs come back after 14 days.

## Tactic table

| # | Mechanic | Guides and videos | What the bots do now | What our server does | Proposed play |
|---|---|---|---|---|---|
| 1 | Which packs to clear | What blocks the next boss (`kurn, wiwar, typeh`; `pp`, `mt`); the rest is passed by | Nothing: the player or test runner who pulls decides | A patrols to 45 yd from Baltharus, D to 40 yd from Saviana. C comes to 64 yd from Baltharus: a player thrown by his wave can land about 24 yd from its way, aggro range 22. G stands in the lane that leads into Zarithrian's platform without waking him | A and C before Baltharus, D before Saviana, G before Zarithrian, in the test rows and the raid doc. Bots fight what is pulled |
| 2 | Commander's Rallying Shout (packs A, B) | Drag him out of the pack (`choco, wiwar, kurn, snip`) or put him to sleep (`subtle, ith, medpri, kurn`) | One tank takes the Commander and one Invoker, the other tank the rest, 20 yd apart. `rs.trashthreat` | First shout 5-8 s after the pull, then every 50 s: every mob within 20 yd of him gets +25% damage per ally within 8 yd, for 50 s. Killing him doesn't end a running shout. **He is immune to sleep** and every other hard control | A second tank taunts him at the pull and backs off at once until he is more than 20 yd from the pack, before the first shout |
| 3 | Kill order | Commander first (`choco`); last (`su`, `subtle`); Invoker, Commander, Elite, Assaulter (`snip`) | Skull: Commander, Invokers, Assaulters | Health on 25: Commander 3.8M, Assaulter 2.4M, Invoker 1.9M | **Question 1** |
| 4 | Splitting the rest | A second tank holds the other Invoker 10 yd out (`snip`) | As row 2 | A mob counts only allies within 8 yd | Not needed once the Commander is out in time. If his shout did land: the tanks pull the marked mobs more than 8 yd apart |
| 5 | Scorch (Invoker) | Kick isn't worth it (`subtle`); interrupted in `su` | Generic kicks at best | 1 s cast, 12-13k on 25, every 8-12 s. A kick works | Kicks, one per Invoker in turn |
| 6 | Flame Wave (Invoker) | Interrupt every one (all) | Nothing | 2.5 s cast at 9-14 s, only with someone within 10 yd: 9-10k, thrown back, slowed. **A kick does nothing**, a silence effect stops it | Silence, Strangulate and Silencing Shot are kept for it; without one, melee step 10 yd out and come back. Ranged stay past 10 yd |
| 7 | Cleave and Shockwave (Assaulter) | Face them away (`choco, subtle, kurn, ith`) | `rs.trashfacing` turns each mob away from the ranged | Shockwave every 13-16 s: 16-20k on 25 and a 2 s stun, 15 yd, cone 90° (10) or 24° (25) | The tank stands on the far side of the pack, so it faces away from the raid. Melee behind. **`rs.trashfacing` goes** |
| 8 | Tank threat | Strongest tank on the big group (`choco`) | `rs.trashthreat`: a million threat and a fixate, each tick, on every mob within 100 yd | They take taunts | Normal pick-up: Misdirection and Tricks on the main tank, area threat, taunts on loose mobs. Damage starts a few seconds later. **`rs.trashthreat` goes** |
| 9 | Elites (packs G, H) | One tank can hold a pair; they can be disarmed (`subtle`); `mt` pulls the east pair on one tank before he walks in to Zarithrian | As any trash | Swing every 1.25 s, Skull Crack stuns the tank for 2 s. Disarm works | One Elite per tank when two tanks live, else both on one with cooldowns in turn. Warriors and rogues disarm |
| 10 | Crowd control | Hibernate, Freezing Trap, Wyvern Sting, Repentance, Sap (`kurn`); Invokers asleep (`wirx`) | None | **Immune to sleep, sap, stun, fear, polymorph and knockout.** Root, slow, silence, disarm and Death Grip work; so should Freezing Trap, by its data only | None planned. Death Grip or a root brings a straying mob back to its tank |
| 11 | When trash play runs | - | Whenever a Charscale lives within 40 yd, engaged or not; since the rebuild's first lane not during a boss fight | - | Only for mobs that are fighting this raid |

## Questions

### Q1. A Commander pack: when does the Commander die?

Two of the packs have five mobs: a Commander, two Invokers and two Assaulters. The Commander's shout makes each mob hit 25% harder for every ally
close to it, so up to twice as hard. The guides offer two ways. One puts him to sleep and kills him last, but on our server he is immune
to sleep. The other has a tank drag him away. In every option below the second tank does that before his first shout, 5 to 8 s after the
pull. Away from the pack his shout reaches nobody, so the question is only what the damage dealers kill first.

- **A (recommended): the pack first, the Commander last.** The four others stand together on the main tank and die to area damage, the
  Invokers first. They are the dangerous part: fire bolts, knock-backs and stuns. The Commander alone hits only his tank. He has the most
  health, and nothing else is near him to share area damage.
- **B: the Commander first,** as the retail 10-man video does, then Invokers, then Assaulters. The second tank is free sooner, and a failed drag hurts
  less later. But the main tank holds four mobs for 15 to 20 s longer on 25-man.
- **C: no drag, all five on one tank, the Commander killed first.** The simplest, and the least good: every mob hits twice as hard for the first
  50 s, because his death doesn't end a running shout.

## Assumptions

1. **Sleep, sap and stuns from the guides are dropped**: the server makes every mob of this trash immune.
2. **Nobody chooses a route.** Bots follow the player or the test runner; a bot never pulls a pack by itself.
3. **Pack D counts as part of Saviana's pull**: it joined her in both 25-man views that show the start.
4. **Elite pair G dies before Zarithrian, pair H can stay.** G stands in the lane that takes the raid onto his platform without waking him
   (`general-zarithrian.md`, "The way in and the pull"); `mt` does the same. Once he is pulled, neither pair matters: they are 57 yd or more from
   where his adds stop.
5. **A player's skull wins** over the kill order, and a real tank keeps the group he took.
6. **Heroism never on trash**: the shamans' generic rule already allows it on bosses only (`ShamanTriggers.cpp`, `ShamanBoostTrigger`).

## Numbers a boss lane may tune

- Commander at least 25 yd from the nearest pack mob, shout reach 20 yd `(lane may tune)`
- Area damage starts 3 s after the main tank has the pack `(lane may tune)`
- Ranged and healers 25 yd from the mobs, not from the tank `(lane may tune)`
- Melee step out of Flame Wave to 12 yd `(lane may tune)`

## What the probes showed

Nothing is left to probe: pack A moves, so the Commander's tank has to choose his way at run time from the walkable floor. From the probes, 22 yd round each
standing place: at A (3066, 421) headings 180° to 240° (south) have no floor, at B (3100, 578) 150° to 210° (south). Both leave room to the
north, east and west.
