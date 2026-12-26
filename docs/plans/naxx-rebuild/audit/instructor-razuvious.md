# Instructor Razuvious: audit of today's strategy

Server facts: [../facts/instructor-razuvious.md](../facts/instructor-razuvious.md). Script: core `boss_razuvious.cpp` (`script:`). Code
paths are under `src/Ai/Raid/Naxx/` as of `400a49a94`: `A` = `Action/NaxxActions_Razuvious.cpp`, `H` = `NaxxBossHelper.h`,
`M` = `NaxxMultipliers.cpp`, `T` = `NaxxTriggers.cpp`, `D` = `Definition/NaxxDefinition_Razuvious.cpp`. "Understudy" is the Death
Knight Understudy (16803, 29941 on 25). "Model" marks a computed figure.

## What the code does

| # | Behaviour | Can it work here | Verdict |
|---|---|---|---|
| 1 | Users: both tanks on 10, **every priest** on 25 (`T:144-160`) | On 25 a 4-healer raid loses all its priest healers, and only two controllers are useful | Change: elect exactly two |
| 2 | 25: walks to `SpellDistance` (28.5 yd, `AiPlayerbot.SpellDistance`) and casts Mind Control from there (`A:138-145`) | **No.** Mind Control 605 has range index 3, 20 yd between the two units' edges. The walk stops about 24 yd from the target's edge, so the cast is out of range every tick. It fires only if an Understudy happens to run closer | **Change, worst defect** |
| 3 | 25: takes the first unit named "death knight understudy" in `attackers` (`A:130`) | Every priest gets the same one. Nothing assigns a second | Change: one Understudy per controller, by guid |
| 4 | 10: main tank uses crystal spawn 128352, every other tank 128353 (`A:102-106`) | Yes, the two crystals exist on 10 only (gameobject 29912, spawnMask 1) | Keep. With a third tank two bots share 128353: elect two |
| 5 | Force Obedience takes the Understudy nearest to the **player** (core `spell_razuvious_force_obedience`, `script:396-414`) | Both tanks can end up wanting the same one, the second click then takes the next nearest free one | Keep, read the charm afterwards instead of assuming which |
| 6 | Controlled Understudy runs to him and taunts from 0.51 yd edge distance (`A:56-71`) | Yes. Taunt 29060: 20 s cooldown, 20 s effect. Bone Barrier 29061: 30 s cooldown, 20 s long, -75% damage | Keep the buttons |
| 7 | Who may taunt: not in the first 0.5 s, always from 0.5 to 5 s, later only while his victim has no Bone Barrier and more than 3 s of control are left (`A:59-69`) | Runs, but both controllers judge alone. When a barrier ends both may taunt in the same tick, and one may take him without a barrier (cooldown 30 s against taunt 20 s) | **Change:** one shared turn in the instance state |
| 8 | Blood Strike 61696 every 4 s (`A:16-19`) | Yes | Keep |
| 9 | Everyone else hits him, tanks hit an Understudy (`A:153-175`) | Works by the bot's own threat list, which he fills at the pull (zone combat) | Keep the split. Healers must not get a target: they walk to it |
| 10 | Threat ignored, `DpsAssist`, `TankAssist` and taunts off (`M:265-279`) | Works. Threat on him is worthless while a taunt runs, but between taunts the top player on threat is the next victim | Replace by `OwnTargeting`; ranged never pass the controllers' last turn |
| 11 | No threat redirect here (`M:612-621`) | Right: no player should hold him | Keep |
| 12 | 40 players: not `IsRaid25Man`, so tanks look for crystal spawns 128352 and 128353, which do not exist there. Understudy there is 351084 | **Nothing happens there today**, silently | Say so in the 40-player note; look up by name and by crystal entry, not by spawn id |

## What the script does that no code answers

- Two spare Understudies on 25 (`script:93-102`) and every released one hit players. They join at the pull
  (`summons.DoZoneInCombat`, `script:250`). Nobody picks them up on purpose.
- **Nobody heals a controlled Understudy:** `PartyMemberToHeal` reads group players and their pets only. Model: with a barrier an
  Understudy loses about 130k in 20 s on 25. It has 404,430 health (526k if the x1.3 for boss summons reaches it).
- Control ends: Force Obedience 90 s, Mind Control 60 s, and Mind Control breaks beyond 22 yd between the edges, about 26 yd centre to centre (`Spell.cpp:3550-3586`). No code renews it
  before it runs out, so he turns to the raid at that moment.
- Unbalancing Strike every 20 s (`script:247,269`): 350% weapon damage and -100 defense for 6 s on whoever holds him.
- Jagged Knife every 10 s on a random player within 45 yd plus 1.5 yd of his own size (`script:276-280`): 5.1-5.9k and 2,000 a
  second for 5 s. No healing rule.
- Disrupting Shout every 15 s: 60 yd exactly, centre to centre. The room is too small to leave it. On 25 it is 7.1-7.9k on everybody.
- Any Understudy that enters combat, or is charmed, pulls him (`script:362-379`): there is no quiet preparation.
- Area damage beside him kills the Understudies. No splash rule.
- No burst rule (`M:647-735`): cooldowns run at the pull, which is right here.

## Creature data

All templates of this fight (16061, 16803, 29940, 29941) match the core's original rows: level 82-83, health as in the facts sheet.

## What `naxxramas.md` says that is wrong

It has no section on him. The facts sheet's sentence that an area spell reaches wider by the units' size is wrong for Disrupting Shout
(`Spell.cpp:9640-9662`), without effect on the play.
