# Loatheb: audit of today's strategy

Server facts: [../facts/loatheb.md](../facts/loatheb.md). Script: core `boss_loatheb.cpp` (`script:`). Code under
`src/Ai/Raid/Naxx/` as of `400a49a94`: `A` = `Action/NaxxActions_Loatheb.cpp`, `H` = `NaxxBossHelper.h`, `M` = `NaxxMultipliers.cpp`,
`D` = `Definition/NaxxDefinition_Loatheb.cpp`.

## What the code does

| # | Behaviour | Can it work here | Verdict |
|---|---|---|---|
| 1 | The tank with aggro stands at (2910.16, -4010.0) (`A:345-352`, `H:1408`) | Yes: on the mesh, 12.6 yd from the spawn, far inside the 50 yd leash. Loatheb stops 8 yd north of him and faces south | Keep |
| 2 | Melee 4.5 yd behind Loatheb, casters 15 yd behind and 6 yd to the side, healers 22 yd behind (`A:72-105`, `:359-425`) | Works, but every place is taken from his **live facing**. A turn of 30 degrees moves the healers 11 yd, and everybody walks when he turns to a spore runner or a new tank | **Change:** fixed places in the room |
| 3 | Everyone but the tank is in one line north of him; melee and casters are 10 to 12 yd apart | A spore hits at most 5 players within exactly 10 yd (29232). Today a buff lands on whoever is near, with no plan | Change |
| 4 | One ranged damage dealer per side is the "spore runner": lowest GUID among the odd or the even subgroups (`A:35-65`, `:156-169`) | Finds him. A side without ranged leaves its spores to the other side | Replace |
| 5 | **The runner makes the spore his target and shoots it, "to secure aggro"** (`A:475-485`, `:542-578`) | **It works against the fight.** A spore has 1,260 / 3,150 health, so the first shot or two kills it, up to 35 yd from the raid. The 50% critical strike buff goes to the runner alone or to nobody | **Drop, worst defect** |
| 6 | A spore within 10 yd of the tank or a healer is killed there by one caster with one instant (`A:499-540`) | Works, and gives the buff to tank and healers, where it is wasted. On the tank it also removes his threat (row 3 of the next section) | Drop |
| 7 | All ranged take a spore near the tank as target (`A:494-495`) | As row 6, with more shots | Drop |
| 8 | Spores are found by the name "spore" in the attackers (`A:225`, `:391`, `:469`) | Yes, both ids have the name | Change: by entry (16286, 30068) |
| 9 | Healing spells are blocked while the bot has Necrotic Aura for more than 1.5 s, Power Word: Shield allowed (`M:107-129`) | Mostly. 55593 is one id on both sizes. But 1.5 s is a constant: a spell of 2.5 s lands late, an instant too early, and a heal over time is never put up before the window | Change |
| 10 | Assist actions, debuffs on other attackers, flee and formation moves are off (`M:100-106`) | Yes | Keep what still applies |
| 11 | "neglect threat" is set on every read (`M:99`) | Yes, and it has to be the multiplier on every action, because `ThreatMultiplier` clears it | Keep the effect, state it in the definition |
| 12 | Cooldowns wait for the bot's own Fungal Creep or 45 s of fight (`M:694-706`) | Runs. Since most bots never get the buff, it is a plain 45 s delay | Change: with the group's buff |
| 13 | Position and target at the same priority (`D`, both +1) | Works: the position action reports nothing once the bot stands | Two rules of their own |

`rangePos` (`H:1409`) is used nowhere. Nothing reads a real player; a player's skull is ignored. The state is one local pointer and a
timer, both cleared by a wipe.

## What the script does that no code answers

1. **The spore's buff.** The spore's own database script casts Fungal Creep 29232 when it dies (SmartAI 16286 row 0; the 25-player
   spore runs the same script). Up to 5 **players** within exactly 10 yd (`Spell.cpp:9646-9660`): 50% more critical strikes and no
   threat for 90 s. Pets never get it (`SPELL_ATTR3_ONLY_ON_PLAYER`, `Spell.cpp:2190`). A spore comes at 15 s, then every 35 s, on
   both sizes (`script:98`, `:119-122`), about 40 yd out, and walks at 2.0 / 2.8 yd/s.
2. **Who the spore follows.** The script puts it in combat with everyone (`script:74-78`), so it picks by threat like any creature. It
   has no taunt or grip immunity (`flags_extra` 0, `CreatureImmunitiesId` 0). No tank ever collects it today.
3. **The buff removes threat.** If the main tank gets it, he makes no threat for 90 s.
4. **Inevitable Doom** 4,000 / 5,000 to everyone 10 s after the cast: at 2:00, then every 30 s up to 4:30, then **every 15 s**
   (`script:97`, `:134-138`). With one 3 s healing window in 20 s, 25 players take about 25k a minute each after 4:30, which is a
   health bar. So from there the raid has about two minutes left (estimate), long before the berserk at 12 min. No immunity, no shadow
   resistance and no healthstone is planned against it.
5. **Necrotic Aura** at 10 s, then every 20 s, for 17 s: no healing at all, heal-over-time ticks included
   (`Unit::SpellHealingBonusTaken` runs at each tick). The tank has no cooldown plan for the 17 s: about 7k a swing after armour every
   1.25 s on 25 players (20.5k raw), before he dodges or parries.
6. **Healers idle for 17 of 20 s.** Healer damage is switched off on map 533 (`RestrictedHealerDPSMaps`,
   `conf/playerbots.conf.dist:1728`; no override in the server's environment).
7. **Deathbloom** at 5 s, then every 30 s: 200 / 250 a second for 6 s, then 1,200 / 1,500. Nature, whole raid, cannot be dispelled.

## What `naxxramas.md` says that is wrong

| Line | Claim | Fact |
|---|---|---|
| 52-55 | Fungal Creep is referenced nowhere, so only the 45 s timer ever opens the cooldowns | The spore's SmartAI casts it. It lands on nobody useful because of rows 5 and 6 |
| 44 | The gate opens on the spore buff or after 45 s | True, but in practice only the timer |
| 24 | A generic redirect is enough: one tank, no threat reset | True, as long as the tank never gets the spore buff |

`NaxxSpellIds.h:154` and `NaxxMultipliers.h:161` repeat the first claim in comments.
