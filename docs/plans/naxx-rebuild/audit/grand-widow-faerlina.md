# Grand Widow Faerlina: audit of today's strategy

Server facts: [../facts/grand-widow-faerlina.md](../facts/grand-widow-faerlina.md). Script: core `boss_faerlina.cpp` (`script:`).
Code under `src/Ai/Raid/Naxx/` as of `400a49a94`: `A` = `Action/NaxxActions_Faerlina.cpp`, `T` = `NaxxTriggers.cpp`,
`D` = `Definition/NaxxDefinition_Faerlina.cpp`.

## What the code does

| # | Behaviour | Can it work here | Verdict |
|---|---|---|---|
| 1 | `avoid aoe` for everyone at +1 (`D`) | Yes: Rain of Fire (28794 / 54099) is a dynamic object. It hits up to 11.5 yd from its centre (10 yd + the player's 1.5), 2.3-2.7k / 3.0-3.4k per 2 s for 6 s | Keep, as a shared dodge that ends outside every other circle |
| 2 | `tranquilizing shot` at +4 on her Frenzy (`D`, `T:378-399`) | **Never**: 28798 / 54100 have no dispel type, so nothing removes them | Drop |
| 3 | First assist tank attacks a worshipper once she is frenzied (`A:20-54`) | 10N: idea right, kill far too slow by one tank. **25N: never.** The trigger reads 28798 only, and there her Frenzy is 54100 (`Unit::HasAura` maps no difficulty ids) | Drop, replace by a duty on a clock |
| 4 | The same action falls back to a Follower (`A:56-135`) | A dead Follower does nothing to her: `SmartAI` 16505 has no death event | Drop |
| 5 | Widow's Embrace read by 28732 (`T:393`, `A:43`) | 10N only; it is 54097 on 25N | Change |
| 6 | Nobody but the first assist tank ever has a job; no target rule, tank place or multiplier | `dps assist` and area damage kill worshippers at the pull | Build |
| 7 | `IsAssistTankOfIndex(bot, 0)` (`A:32`) | Counts dead tanks, so a dead assist tank leaves the job empty | Drop with row 3 |

Nothing in the fight reads a real player, and no state survives a wipe (none exists).

## What the script does that no code answers

- **Frenzy** first at 60 to 80 s, then every 60 s (`script:106-117`): +150% physical damage and +50% / +75% attack speed, for 30
  minutes. 25N: about 28k a hit after armor every 1.1 s against 11k every 2 s. The tank dies to it.
- **Widow's Embrace puts Frenzy off by a full minute whenever it lands** (`script:151`). `bc10` says 30 s if used early; here it
  is 60 s either way, so using it early loses nothing.
- **25N, core defect 1:** the script removes 28798 (`script:152`), but her aura there is 54100. Once she is frenzied on 25N, no
  sacrifice takes it off. Only one **before** Frenzy helps.
- **25N, core defect 2:** the volley and the Frenzy timer ask for 28732 (`script:98`, `:107`), and on 25N the aura is 54097. So the
  Embrace does not stop the Poison Bolt Volley there; on 10N it does, for 30 s.
- **Who can give the Embrace.** 10N: a dying worshipper casts it (`SmartAI` 16506 event 1, 10N flag), 15 yd round itself,
  measured in 2D to her centre. 25N: a dying worshipper does **nothing**. A mind-controlled one casts 54097 (its second spell), and
  the script kills it (`script:154-155`). A charmed one gets her 2.55 yd reach on top: 17.5 yd.
- **Mind Control works on 25N:** 605 rank 1 reaches level 82 at 80 (31 + 1 + 50; `Spell.cpp:7008`), worshippers are 81, and 29274
  lost its charm immunity in the core's `2026_07_26_01.sql`. 3 s cast, 20 yd, 60 s channel. 16506 on 10N stays immune.
- **Four worshippers, on 25N two Followers too, stand 3 to 9 yd from her** (`script:68-81`). Worshippers throw a Fireball at whoever
  holds them and walk to him (cast flags 0, no ranged mode), so a tank can place them.
- **Followers:** Berserker Charge at a random player every 16 to 21 s (5.1-6.9k), and a 10 yd Silence of 6 s every 11 to 15 s.
- **Poison Bolt Volley hits the whole room**, not the nearest 3 or 10 (no target limit in the DBC, none set by the script or
  `SpellInfoCorrections.cpp`): 3.4-4.1k and 1.9-2.1k per 2 s for 8 s on 25N, stacking to 3, every 7 to 15 s. Undispelled that is
  about 12k per player per volley, the largest damage of the fight on 25N. It is poison: class nodes answer it at 51 to 57, below
  `ACTION_RAID`, and nobody drops a Cleansing Totem on purpose.
- She has no berserk.

## Broken data, 10 players only

`modules/mod-individual-progression/data/sql/world/base/vanilla_creatures.sql` sets two adds to level 61 and leaves `exp` at 2, where
level 61 has a base health of 1. The 60-man versions have their own entries now (351080, 351081), so this only hurts the 10-man.

| Entry | Line | Live | Original (core `creature_template.sql`) |
|---|---|---|---|
| 16506 Worshipper | `:23483` | **40 health**, level 61, health x40, damage x35, class 8 | 83,888 health: level 81, health x8, damage x7.5, class 8, `RangeAttackTime` 2000 |
| 16505 Follower | `:23480` | 45 health, level 61, health x45, damage x50, class 8 | 208,528 health: level 81, health x16, damage x7.5, class 1, `RangeAttackTime` 2000. The script never spawns it on 10N |

The first area hit at the pull kills all four worshippers, she gets one Embrace, and Frenzy comes about a minute later with nothing left
to stop it. 25N has its own entries (29273, 29274) and is fine: 419,440 and 209,720 health.

## What `naxxramas.md` says that is wrong

- `:26` calls her redirect unimplemented: right, still true.
- `:139` calls the Tranquilizing Shot row "the Faerlina frenzy precedent": it never worked on her. (Gluth's own is not checked here.)
- The doc has no section on her at all; the facts above should become one.
