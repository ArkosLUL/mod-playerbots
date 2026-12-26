# Noth the Plaguebringer: audit of today's strategy

Server facts: [../facts/noth-the-plaguebringer.md](../facts/noth-the-plaguebringer.md). Script: core `boss_noth.cpp` (`script:`).
Code under `src/Ai/Raid/Naxx/` as of `400a49a94`: `A` = `Action/NaxxActions_Noth.cpp`, `H` = `NaxxBossHelper.h`,
`T` = `NaxxTriggers.cpp`, `M` = `NaxxMultipliers.cpp`, `D` = `Definition/NaxxDefinition_Noth.cpp`. The user corrected this fight in his own
raids (August 2026); the play below is the one to keep.

## What the code does

| # | Behaviour | Can it work here | Verdict |
|---|---|---|---|
| 1 | Balcony read off `UNIT_FLAG_NOT_SELECTABLE` (`H:1873`, `:1894`) | Yes, set and cleared with the phase | Keep |
| 2 | Blink window from Cripple's cast (`H:1881`, `:2132-2151`) | **Never.** Cripple has no cast time (29212 / 54814, sheet), so it is never his current spell | Drop. The aura on the raid is readable (45 yd round him) and confirms the window |
| 3 | Blink window from the ground clock: 24.5 to 30 s, every 30 s (`H:1915-1930`) | Yes on 25N, and it carries the whole mechanic. The clock is right only if the first look came at 99%+ health or at a phase change | Keep; anchor it on the encounter's own start and on the balcony flag |
| 4 | Main tank taunts him in the window at +4 (`T:539-554`, `D`) | Yes, he isn't immune to taunts | Keep |
| 5 | Everyone on him stops all damage in the window, heals and redirects allowed (`M:413-466`) | Yes. Costs up to 5.5 s in every 30 | Keep, but end it as soon as he has attacked the tank for 1 s |
| 6 | Curse: decursers split by index, tanks first, then healers, at +5 (`A:330-420`, `H:1939-2003`) | Yes on both ids: matched by dispel type and caster | Keep, repair row 7 |
| 7 | A decurser without a target of his own index takes "the first in range" (`A:379-386`) | With 6 decursers and 3 curses, 3 of them press on the same player; with 10 curses and 4 decursers the second round starts at the front again for all | Change: decurser k takes k, k + n, k + 2n |
| 8 | Add tank picks loose guardian, champion, warrior, then the nearest (`A:127-140`) | Yes | Keep |
| 9 | Ranged kill adds (guardian, champion, warrior, lowest guid), melee stay on him (`A:149-173`) | Yes. Guides cleave warriors down on him instead | Keep: user's own correction |
| 10 | Main tank back on him when the balcony ends, also in the window (`A:73-76`) | Yes, needed | Keep |
| 11 | Champion's victim walks it to the add tank and stops 10 yd short (`A:271-302`) | Yes | Keep |
| 12 | Add tank walks to adds that chase others, stays within 25 yd of a healer, steps 5 yd from other players with warriors (`A:186-268`) | Yes. The last rule moves him each time a melee bot comes near, so the cleaving pack never stands still | Change: one step with a 2 yd band |
| 13 | All moves clamped 60 yd round (2684.94, -3502.53) and in the room (`H:2055-2065`) | Yes: evade is at 80 yd | Keep |
| 14 | Melee walk to balcony adds beyond 10 yd (`A:322-326`) | Yes | Keep |
| 15 | Generic assists off all fight | Yes | Becomes `OwnTargeting` |
| 16 | Burst held on the balcony (`M:710-713`) | Yes | Keep, add the last 15 s before each balcony |
| 17 | Phase state per instance, new after 10 s unwatched | Works across wipes | `RaidInstanceState` |

A player's skull is ignored in row 9's order.

## What the script does that no code answers

- **Cripple** (25N, at each blink, `script:225`): everyone within 45 yd loses 50% speed, half of all stats and all melee speed for 15 s,
  so half of every 30 s. It is **magic, so it can be dispelled**, and nobody does: priests' and paladins' own nodes sit at 40 to 52,
  below every raid row. Guides: Mass Dispel at each blink (30 yd range, 15 yd circle, up to 10 players, 1.5 s cast).
- **Plagued Guardian's Arcane Explosion** (second and third balcony) is a 1.5 s cast, 30 yd, 2.6-3.0k: interruptible, no kick duty.
- **Champion's Shadow Shock** reaches 25 yd (3.0-3.4k on 25N) and Mortal Strike halves the add tank's healing: no distance rule for
  the ranged, no tank button.
- **Berserk** (+900% damage) when he leaves the **third** balcony, about 540 s after the pull. Ground time before it: 330 s, so the raid
  needs about 33k damage per second on him on 25N, without the ranged while warriors live. Enough by estimate, never measured.
- Wrath of the Plaguebringer (missed curse) reaches 15 yd on 10N and 30 yd on 25N round the cursed player. These reaches, Shadow Shock's 25 yd
  and Arcane Explosion's 30 yd are centre to centre (`Spell.cpp:9646-9660`): one yard outside is safe.
- All three adds have the right level and health on both sizes (16984, 16983, 16981 and 29632, 29633, 29634).

## What `naxxramas.md` says that is wrong

| Line | Claim | Fact |
|---|---|---|
| 191 | Cripple "non-triggered", so visible | Non-triggered, but its cast time is 0: no cast bar and no current spell |
| 207-209 | "The blink window comes off Cripple … the hard-cast Cripple" | It comes off the clock alone (row 3). `docs/engine/pitfalls.md` already says so |
| 196 | Berserk "≈540s" | Right: 3 × 110 + 3 × 70 s |
