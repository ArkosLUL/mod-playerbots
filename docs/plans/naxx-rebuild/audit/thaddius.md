# Thaddius: audit of today's play

Paths: `script` = `src/server/scripts/Northrend/Naxxramas/boss_thaddius.cpp` in the core; `helper` = `NaxxBossHelper.h`,
`act` = `Action/NaxxActions_Thaddius.cpp`, `mult` = `NaxxMultipliers.cpp`, `trig` = `NaxxTriggers.cpp`, all under
`src/Ai/Raid/Naxx/` as they stood before the split into boss folders. Fact sheet: `../facts/thaddius.md`. Not one pull has
been recorded, so "works" means "nothing in the script speaks against it".

## What the code does

| # | Behaviour | Can it work here? | Verdict | Why |
|---|---|---|---|---|
| 1 | Pre-pull split: each half waits on the catwalk, 39 and 40 yd from its add (`helper:2388-2389`, `act:17-36`) | Yes for 15929/15930. In the 40-player version the lookup is by entry (`helper:2396-2397`, `2471`), so nobody stages there | Keep, add entries 351001/351002 | The user's tuned play |
| 2 | Follow is switched off while staged (`mult:132-148`) | Yes | Keep | Without it the split and follow pull the bot to and fro |
| 3 | A leader outside the room releases the split (`helper:2498-2505`) | Yes, also without a human: the group leader counts | Keep | |
| 4 | Sides: half the healers, half the damage dealers by index parity, first answer kept for 30 s (`helper:2742-2772`) | Yes. The store is a file-static map behind a mutex that no wipe clears, only the 30 s do | Change the store: per-instance raid state | Same play, but a pull within 30 s of a wipe keeps the old sides |
| 5 | Side by raid icon: skull, cross or square on the adds decide who goes where (`helper:2392-2394`, `2423-2446`, `2631-2662`, `2871-2882`, `2935-2966`) | Works only if someone sets icons | Drop; a player's skull stays the one override | No raid code reads icons any more |
| 6 | Tanks stand still at (3522.9, -3002.6) and (3436.1, -2920.0) (`helper:2349-2350`) | Yes: 20 yd from the add's spawn, the coil breaks at 28 yd (`script:590`) | Keep | Right |
| 7 | After Magnetic Pull each tank takes the add of the platform he stands on (`helper:2952-2968`) | Yes: the script swaps the threat too (`script:574-583`) | Keep | Right |
| 8 | Taunt when a tank has lost his add (+7) | Yes | Keep | Rarely needed, see 7 |
| 9 | Redirects (Misdirection, Tricks) above 95% health, on the adds and again on Thaddius (`trig:168-190`) | Yes: his threat list is new when he wakes | Keep | |
| 10 | Ranged and healers at one point per platform, 23-24 yd from the tank spot (`helper:2351-2352`) | Yes | Keep | |
| 11 | Damage stops on the lower add from 30% on: 5% margin, hold at 5%, free again when both are under 8% (`helper:2896-2933`) | Yes: one add dead for 5 s brings it back and heals the other (`script:436-456`) | Keep | The user's tuned play. On 10 players it has nothing to do, see below |
| 12 | Sprint, "reach spell" and "reach party member to heal" are off in the pet phase (`mult:162-184`) | Yes | Keep | |
| 13 | The pet phase ends when both adds feign death, not when they die (`helper:2549`) | Yes (`script:458-499`) | Keep | |
| 14 | Jump: walk to one of two edge points, jump, walk to his feet (`act:158-201`) | Yes, but it returns true for the whole phase, so nobody heals, drinks or buffs for 14 s | Change: hand the turn back when there is no step to make | |
| 15 | Polarity camps: minus on Stalagg's side of him, plus on Feugen's (the code's "left" and "right") (`act:208-243`) | Partly. Ranged minus (3501.7, -2913.4) and plus (3524.3, -2936.3) are 32 yd apart: 4.6 s of running, and the first charge tick comes 5 s after the shift. A bot in the middle of a cast can't move and no Naxx code stops a cast | Change | Worst defect of the fight, see below |
| 16 | A bot with no charge goes to "center melee" or "center ranged" (`act:236-239`) | Before the first shift: fine. Later (raised, or late on the platform): center melee is 8 and 9 yd from the melee camps, so both charges hit it | Change: center ranged for everyone | Center ranged is 16-24 yd from every camp point |
| 17 | The tank walks to his own camp, but only while he has threat (`act:203-206`) | Yes: he stays in melee range, 8 yd from the boss's middle | Keep | WT parks the tank alone; ours keeps his +110% damage and threat |
| 18 | Cooldowns are held in the pet phase and free the second he wakes (`mult:688-692`) | Yes, but 23 s before the first +10% stacks exist | Change | With 11 others of the same charge a cooldown is worth twice as much after the first shift |
| 19 | `PositiveCharge25`, `NegativeCharge25` (28062, 28085) as auras (`NaxxSpellIds.h:64-67`) | Never auras: they are the damage spells the 5 s tick casts. 28059 and 28084 are the auras in both sizes | Drop | Harmless today, wrong names |
| 20 | Commented-out event code (`mult:186-209`) | - | Drop | Dead |

**Row 15, worst defect.** The tick hits every player within 13 yd who lacks that same charge for 4500 (`script:651-668`,
DBC radius of 28062/28085). A ranged bot that starts its run one second late is still among the opposite camp when the
tick comes: it takes 4500 from each of up to a dozen players at once, and each of those takes 4500 from it.

## What the script does that no code answers

- **Polarity Shift is a 3 s cast** (`script:331-335`), so everyone could see it coming. Nothing looks at it: casters start
  a 2.5 s spell in its last tenth and stand still while the new charge already runs.
- **The stack counts other players with the same charge within 13 yd** (`script:631-648`). Ranged and melee camp of one
  charge are 6.5 and 9.4 yd apart, so they share it. Any new camp point has to keep that.
- **Ball Lightning** (17.5-22.5k) goes to the highest threat only while no player is within 12.8 yd (`script:129-137`,
  `341-345`). Late arrivals after the jump can cause it; a tank who jumps first prevents it.
- **Power Surge** (`script:554`, first at 10 s, every 19 s, 10 s long): no tank or healer cooldown is tied to it.
- **On 10 players the adds have 150 health** (195 with this server's boss factor). `mod-individual-progression`'s
  `vanilla_creatures.sql:22814,22817` puts their level at 63, and the expansion-2 base health of level 63 is 1. The core's
  own rows say level 83 and 836,700 health. One hit kills an add, so on 10 players the pet phase lasts seconds. Read from
  the tables, not seen in game.

## What `docs/raids/naxxramas.md` says that is wrong

- "5-minute enrage race" (`Pre-pull staging`), "He has a 5 minute enrage" (`mult:690`) and the same in the burst table and
  in the definition: the berserk is **6 minutes, counted from the moment he wakes** (`script:310`); wtbc25 says 6 minutes
  too. The pet phase has no timer at all, so staging saves no berserk time. It still gives a clean pull.
- "both adds die within ~5s": right.
- Nothing in the file describes phase two: camps, charges and jump are missing.
- "+ target combat reach" as a general rule for a creature's circles: not true for his charges (13 yd exact, see
  `Spell.cpp:9650-9662`).
