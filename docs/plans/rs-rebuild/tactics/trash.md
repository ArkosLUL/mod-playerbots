# Ruby Sanctum trash: settled play

The play as the user settled it and lane `b-minibosses` built it. Lasting facts, packs A to H, duties and probes are in
`docs/raids/ruby-sanctum/trash.md`. Server facts: `../facts/trash.md`. Videos: `../facts/video-minibosses.md` (`pp` 25
heroic; `mt` 25 normal; `su` 25-man clip; `ch` 10-man). Guide tags: `../rs-rebuild.SOURCES.md`. +x is north, +y is west.

**The fight here.** Heroic equals normal. No boss's script needs a pack dead. Packs come back after 14 days.

| # | Mechanic | Guides and videos | What our server does | Settled play |
|---|---|---|---|---|
| 1 | Which packs to clear | What blocks the next boss (`kurn, wiwar, typeh`; `pp`, `mt`); the rest is passed by | A patrols to 45 yd from Baltharus, D to 40 yd from Saviana, C to 64 yd from Baltharus, near where his wave throws players. G stands in the lane onto Zarithrian's platform | A and C before Baltharus, D before Saviana, G before Zarithrian, by whoever pulls. Bots fight what is pulled |
| 2 | Commander's Rallying Shout (packs A, B) | Drag him out of the pack (`choco, wiwar, kurn, snip`) or put him to sleep (`subtle, ith, medpri, kurn`) | First shout 5-8 s after the pull, then every 50 s: every mob within 20 yd of him gets +25% damage per ally within 8 yd, for 50 s. His death doesn't end it. **He is immune to sleep** | **Decision 9:** the second tank taunts him at once and holds him at least 25 yd from the pack |
| 3 | Kill order | Commander first (`choco`); last (`su`, `subtle`); Invoker, Commander, Elite, Assaulter (`snip`) | Health on 25: Commander 3.8M, Assaulter 2.4M, Invoker 1.9M | **Decision 9:** Invokers, Assaulters, the Commander last. A player's skull wins |
| 4 | Splitting the rest | A second tank holds the other Invoker 10 yd out (`snip`) | A mob counts only allies within 8 yd | Only when a shout landed on two or more mobs for another 8 s: the second tank then takes every second one |
| 5 | Scorch (Invoker) | Kick isn't worth it (`subtle`); interrupted in `su` | 1 s cast, 12-13k on 25, every 8-12 s. A kick works | One elected kick per cast |
| 6 | Flame Wave (Invoker) | Interrupt every one (all) | 2.5 s cast at 9-14 s, only with someone within 10 yd: 9-10k, thrown back, slowed. **A kick does nothing**, a silence effect stops it | Silences are kept for it; after 0.7 s without one, those inside step out to 13 yd. Ranged stay past 17 yd |
| 7 | Cleave and Shockwave (Assaulter) | Face them away (`choco, subtle, kurn, ith`) | Shockwave every 13-16 s: 16-20k on 25 and a 2 s stun, 15 yd, cone 90° (10) or 24° (25) | The pack's tank stands 6 yd behind the pack, seen from the raid. Melee on the mobs' flank |
| 8 | Tank threat | Strongest tank on the big group (`choco`) | They take taunts | Taunts on loose mobs; Misdirection and Tricks while one is loose; area damage from 3 s after every mob is on a tank, 9 s at most |
| 9 | Elites (packs G, H) | One tank can hold a pair; they can be disarmed (`subtle`) | Swing every 1.25 s, Skull Crack stuns the tank for 2 s. Disarm works | One Elite per tank when two tanks live, else both on one. Warriors and rogues disarm in turn |
| 10 | Crowd control | Hibernate, Freezing Trap, Wyvern Sting, Repentance, Sap (`kurn`); Invokers asleep (`wirx`) | **Immune to sleep, sap, stun, fear, polymorph and knockout** | None |
| 11 | When trash play runs | - | - | Only for mobs that fight this raid, and only while no boss is in progress |

## Kept assumptions

1. **Nobody chooses a route**, and a bot never pulls a pack by itself.
2. **Pack D counts as part of Saviana's pull**: it joined her in both 25-man views that show the start.
3. **Pair G dies before Zarithrian, pair H can stay.**
4. **A real tank keeps the mobs he took.**
5. **Heroism never on trash.**

## Built otherwise than the table said

- **No Death Grip and no root on a straying mob.** A taunt brings it back. Both abilities work here, so they are open to
  a polish lane if traces show mobs that stay loose.
- **Generic interrupts are blocked while an Invoker lives.** They spend a kick on Flame Wave, which does nothing to it.

## Numbers a polish lane may tune

- The Commander's place: 33 yd from the pack's, to the side of the raid, found at the pull from walkable floor with a
  straight path, 30 yd from sleeping mobs, 35 from a boss's spawn.
- Area damage 3 s after the last mob is held, 9 s after the pull at the latest.
- Ranged and healers step back at 17 yd to 22 yd or more.
- Step out of Flame Wave: inside 12.5 yd, to 13 yd.
