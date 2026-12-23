# Sindragosa's last phase: why heroic loses it

Research only (2026-12-23), nothing built. Data: windows 208 and 209, 59 pulls each at 25H and 25N that
reached the last phase (reports in the session scratchpad, traces in `env/dist/logs/botobs/`), read "until the
fall": the first tank death or the sixth death. Real kills: the two 25H videos of
[sindragosa-video.md](sindragosa-video.md), read from their on-screen chat and healing meter. 25N kills 27 of 30
in window 209, 25H 2 of 30.

## TLDR

1. Heroic is lost to healing. She needs about 150 s from 35%; the first tank dies after 66 s (median) and the
   sixth player after 77. Real 25H kills took 138 and 274 s, so our damage is not the problem.
2. Unchained Magic silences our healers 48% of the time. A real raid with five healers lost about 13%: there it
   comes every 80 s in the last phase, not every 30-35, and picks 1-2 of the five healers, not always three.
3. We add to it: heroic carriers stay fully silent (244), though the same bots heal while carrying in the ground
   phase and it pays about tenfold.
4. The holder dies when two or fewer healers can heal it. Ready tank cooldowns of the healers go unused, and its
   healer spends a third of its casts on the raid while the holder is low.

## The core casts Unchained Magic too often

| Source | Gap in the ground phase | Gap in the last phase |
| --- | --- | --- |
| Kamigami's kill (chat timestamps) | - | 51:27, 52:47, 54:08, 55:29: 80, 81, 81 s |
| ensemble's kill (video 353 s, 434 s) | about 30 s | 81 s |
| Deadly Boss Mods, official (`DBM-WotLK`, 2012 to now) | 30 | 80 |
| BigWigs, official (`BigWigs_WrathOfTheLichKing`) | 30 | 80 |
| AzerothCore master, TrinityCore 3.3.5 | 30-35 | 30-35 |
| our traces, 25H and 25N | - | median 32.6 and 33.3 |

Script: `boss_sindragosa.cpp`, `case EVENT_UNCHAINED_MAGIC`, always `30s, 35s`; only Icy Grip checks
`_isThirdPhase`. No AzerothCore or TrinityCore issue names it (searched "Unchained Magic", 2026-12-23).
DBM-Warmane's 32 s comes from a private server.

Two more differences, weaker:

- **Who gets it.** The core picks three healers and three casters by talent tree (`UnchainedMagicTargetSelector`;
  TrinityCore too). ensemble's five healers (Wuzel, Kylesa, Nevaevar, Isinagy, Minami, by its meter) got it
  1, 1, 2, 1, 2, 2, 1, 2 times in eight casts, never three. Kamigami with seven healers: about three of six each
  time. Both fit a random pick among mana users (**inference**, one raid contradicts the fixed three).
- **Tombs come faster on the real server.** Kamigami's 15 gaps: 16-24 s, mean 17.6; both boss mods 16. The core:
  18-22 s. A faithful fix takes both, and this one makes the fight harder.

Icy Grip matches (68-70 s in the video, 65-70 in the core).

## What the silence costs

Healers until the fall, five in every 25H pool:

| | 25H ground | 25H last | 25N ground | 25N last |
| --- | --- | --- | --- | --- |
| Time carrying Unchained Magic | 44% | 48% | 45% | 46% |
| Effective healing, not carrying (raid, a second) | 25.8k | 32.6k | 18.5k | 20.1k |
| Effective healing, carrying (raid, a second) | 9.9k | **2.9k** | 11.9k | 11.5k |
| Healers' Backlash, own + others (a second) | 0.51k + 0.34k | 0.10k + 0.08k | 1.04k | 1.01k |
| A carrier with nobody within 20 yd | 24% | 9% | - | - |
| A carrier with the holder in reach | 70% | 81% | 100% | 100% |

- Backlash is linear, about 1.7k a stack, so what it costs is casts times players hit: 12-18k healed a cast.
  Heroic only needs the carrier 20 yd from the others.
- 25H takes about 60k a second in the last phase. Carriers healing as in the ground phase would add about 7k.
- **Open risk:** a carrier on its balcony place can't hide, so 30 s there are 5 Mystic Buffet stacks (+100% magic
  damage). It has to go behind the tomb in between, without Instability.

## How the holder dies (53 of 59 pulls at 25H, 13 of 59 at 25N)

- By healers able to heal it, deaths per 1000 s: one 44.8, two 13.4, three 3.0, four 0. In the same 20 s time
  bands, two or fewer against three or more is 2.5 times the rate (rough 95% range 1.1-5.8). 30 of the 53 came
  with exactly two able and three silent. Two or fewer are able 67% of the time.
- Last 6 s: about 103k taken (melee 60k, Frost Breath 23k, Frost Aura 12k), 41k healed by one healer (median).
- 34 of 53 had one healer on tank duty. With the holder under 60%, tank healers put 52% of their casts on it,
  about 30% on the raid, and stand 40% of the time without casting.
- A lone able healer gets no duty at all: `RaidHealerCount(1)` is 0 and the loop in `SindragosaHeals.cpp` leaves it
  out (11 deaths in 210 s). A bug.
- In 44 of 53 a Pain Suppression, Guardian Spirit or Hand of Sacrifice was ready, in 38 on a silent healer.
  `AssignCover` only spends one before a breath at 5 Buffet stacks (3 for a warrior or druid without a button),
  never for low health, and skips silent healers.
- About 17 of 53 died at 6 or more Buffet stacks, so after a late swap.

Ruled out: mana (73% left, median), roster (all three pools).

Mystic Buffet on the raid counts after all: 1.5 stacks on average off the tanks add 24% of the damage it takes
(window 212, 25H). It ticks every 6.0 s, only on players in her sight at that instant: decision 407.

## Options

The user (2026-12-23): yes to 2-4, recorded as decision 399 for the next round; 1 not now; 5 only as a fallback.

1. Report the timing to AzerothCore (Unchained Magic 80 s and tombs about 16 s in the last phase; the healer pick
   as a question). Never a local change to suit the bots.
2. Heroic carriers heal in the last phase as in the ground phase: from their places to 2-3 Instability, then let it
   drop. Amends 244.
3. A healer's tank cooldown also on a low holder, from a silent healer too. Amends 246.
4. Bugs: a lone able healer takes the holder; its healers stay on it while it is low; swaps at 6 or more stacks.
5. A sixth healer at 25H for one damage dealer (amends 220): the core silences three however many there are, so
   three stay able instead of two. Only if 2-4 fall short.
