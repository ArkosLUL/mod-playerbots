# Kel'Thuzad: audit of today's play

Paths: `script` = `src/server/scripts/Northrend/Naxxramas/boss_kelthuzad.cpp` in the core; `helper` = `NaxxBossHelper.h`,
`act` = `Action/NaxxActions_Kelthuzad.cpp`, `mult` = `NaxxMultipliers.cpp`, `trig` = `NaxxTriggers.cpp`, all under
`src/Ai/Raid/Naxx/` as they stood before the split into boss folders. Fact sheet: `../facts/kel-thuzad.md`. No pull was ever recorded, so "works" means "nothing in the script
speaks against it".

## What the code does

| # | Behaviour | Can it work here? | Verdict | Why |
|---|---|---|---|---|
| 1 | Phase one: everyone within 20 yd of the middle (3716.19, -5106.58), tanks within 16 (`act:166-213`) | Yes: the nearest parked add stands 55 yd out, wanders 5 yd, and pulls by sight or by a neighbour within 15 yd (`script:171-196`, `297-299`, `535-552`) | Keep | |
| 2 | Parked adds are no target until they move or fight (`act:51`, `helper:210-215`), and nothing beyond 45 yd is (`act:55-59`) | The first half fails: parked adds wander (`script:297-299`), and while they do, "moving" is true. The 45 yd limit alone keeps them out | Change: "fights" only; keep the 45 yd | Former wipe cause |
| 3 | Ranged order: weaver, soldier, abomination (`act:107-114`) | Works, wrong way round: a weaver needs 40 s and more to arrive and has 197k health on 25; a soldier has 5.7k and hits the whole raid for 4.4-5.6k when it reaches anyone | Change: a soldier near a player first | |
| 4 | Melee and tanks take abominations within 20 yd of the middle (`act:116-141`) | Yes | Keep | |
| 5 | Both tanks hold the same point, 12 yd from the middle at heading 0° (`act:168-195`) | Works, no share-out: who has threat has it | Change: one abomination each | Mortal Wound is -10% healing per stack for 15 s |
| 6 | Totems, Shadowfiend, Raise Dead, Feign Death, Invisibility, Vanish and pet attacks are off for 228 s (`mult:393-401`) | Yes, but a totem can't pull: the adds react to players and pets only (`script:523-529`) | Drop totems from the list, keep the pets | Shamans lose their buffs for the whole phase |
| 7 | Pets that stray over 26 yd are called back every tick (`act:164`, `helper:365-409`) | Yes | Keep | Pets do pull the packs |
| 8 | Main tank stands 7.2 yd from the middle at heading 166° (`helper:218`, `act:293-311`) | Yes; Kel'Thuzad then stands 1.6 yd from the middle | Keep | |
| 9 | Ranged ring: 12 places at 24 yd, up to 6 more at 14 yd (`helper:439-468`) | The 14 yd places are 6 to 7 yd from the melee, so Frost Blast jumps between them | Change: one ring | |
| 10 | Melee on a 160° arc behind him, 7 yd out (`helper:474-519`) | About 3 yd between two melee: one Frost Blast freezes six or more | Change: three camps | Frost Blast hits all within 10 yd at once, and from each victim again after 1 s (DBC radius of 27808, `SpellAuraEffects.cpp:6135-6143`) |
| 11 | Run 12 yd away from a Frost Blast victim for as long as the victim is frozen, 5 s (`act:277-290`) | Too late after 1 s: the second jump is over. The run also ends in other players' 10 yd | Drop | Spacing is the answer |
| 12 | Detonate Mana: carrier runs to the widest gap on the 24 yd ring (`act:216-271`); nothing but movement for him (`mult:364-371`) | Yes. For a ranged bot that already has 11 yd around it the run is wasted, and healers stop healing for 5 s | Change: only who has someone within 10.5 yd walks | It hits allies only, for the carrier's whole mana pool (`script:673`) |
| 13 | Shadow Fissure: everyone within 13 yd (16.75 with the reach the test adds) leaves (`trig:327-336`, `act:385-418`, `helper:229`) | **Wrong radius:** Void Blast hits within 4 yd of the fissure, no reach added (DBC 27812, `Spell.cpp:9650-9662`) | Change: 5.5 yd | About half the raid runs, and the row stays on for the fissure's whole 10 s, every 25 s |
| 14 | The same row for a bot in the middle of a cast | **It can't move, and no Naxx code stops a cast.** First blast 2 s after the fissure appears, then every 2 s, 99-141k (`script:375-381`) | Change: another bot's turn asks for the interrupt (`RequestSpellInterrupt`) | The caster under the fissure dies, the ones around it run |
| 15 | Interrupts: x5 on every class interrupt while he casts Frostbolt (`mult:311-323`) | Yes, but all of them fire at the same cast, and none is left for the next, 2 to 10 s later. The list lacks nothing we have a row for; mages have no row for a boss they hit | Change: an order | 29-31k on the tank on 25 (55802) |
| 16 | Chains: one druid casts Cyclone (`act:454-507`, `trig:338-352`) | Covers one of three victims for 6, 3 and 1.5 s of 20 | Change: the duties built for Lady Deathwhisper | |
| 17 | A chained bot stops attacking and may only move (`mult:325-331`) | The script's charm drives it, so mostly nothing | Drop unless a trace shows a use | |
| 18 | Healers may only heal and cure while anyone is frozen or chained (`mult:333-362`) | Yes | Drop | They do that anyway; it also stops Shadowfiend and mana potions in that time |
| 19 | Guardians: any off-tank takes the nearest within 28 yd that isn't on him (`helper:623-727`, `act:326-355`) | With two off-tanks each keeps taking the other's: "not on me" is true for both | Change: one off-tank holds them all | |
| 20 | Ranged finish left-over adds in phase two first (`act:107-110`) | Yes, only adds already fighting stay (`script:504-510`) | Keep, soldiers first | |
| 21 | Hunter's Misdirection to the main tank all fight, with a forced Steady Shot (`act:420-452`) | Yes, but the shared redirect covers the pull of phase two too, and rogues | Drop for the shared redirect | |
| 22 | Cooldowns only under 45% (`mult:671-681`) | Yes. A 2-minute cooldown would fit at the start of phase two and once more before he dies | Change | |
| 23 | Blizzard and Frost Nova are off in phase two (`mult:403-409`) | Yes | Drop: the shared area-damage veto does it | |
| 24 | `GetGuardian`, `GetGuardianForAssistTank` (`helper:729-792`) | Never called | Drop | |

**Worst defects:** 13 and 14 together. Half the raid stops for 10 of every 25 s, breaks the 10 yd spacing while it runs, and
the one bot that really stands in the blast can't leave when it casts.

## What the script does that no code answers

- **No berserk.** Phase two calls `events.Reset()` (`script:347`), which deletes the 15-minute timer of the pull.
- **Frost Blast and Detonate Mana are at full strength from the first Naxx window on.** The user had weakened both (15% instead of 26%
  of max health a second, 40% instead of 100% of the mana pool) and had that undone on 2026-12-25. Today's fact sheet still shows the
  old binding. A frozen raider without a heal dies at the 4th second.
- **On 10 players Frost Blast never picks the tank, on 25 it can** (`script:383`).
- **Guardians** come 20 s after 45% and every 5 s from then on, 2 on 10, 4 on 25, from an alcove 80 yd away, first on his victim
  (`script:426-461`). They take a taunt; no control works. Blood Tap: +15% damage every 15 s (`script:611`). Four of them hit
  one tank for about 13k a second before armour, less than he does alone.
- **Chains come at 90 s and then every 90 s** (`script:361`, `390-399`), never on his victim. At our damage that is one time, near 45%.
- **The adds of phase one count as his summons**, so they get the x1.3 health too.

## What `docs/raids/naxxramas.md` says that is wrong

- "Void Blast radius is 10 yd + target combat reach, so a 10 yd escape is not enough": 4 yd, no reach.
- "Every computed movement destination is additionally vetoed against nearby fissures": right, with the 13 yd circle, so places are refused
  that are safe.
- "Only Frost Bolt has difficulty variants": of his own spells also the volley (28479, 55807; the file lists 55807 as Frost Bolt), and of
  the adds' Dark Blast (28457, 55714) and Wail of Souls (28459, 55765).
- "Parked adds are stationary decoration", told apart "cleanly" by `isMoving()`: they wander 5 yd, see row 2.
- "It only covers about half the MC": it covers one of three victims for half the time.
- `docs/engine/pitfalls.md:104` says Naxxramas already interrupts a cast before a dodge. No file under `Raid/Naxx/` does.
