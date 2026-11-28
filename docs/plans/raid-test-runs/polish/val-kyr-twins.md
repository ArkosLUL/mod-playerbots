# Polish log: Twin Val'kyr (25H)

Trace slug `val-kyr-twins`, raid `toc`, scenario `totc-twins` (Barrett 35770 gossip, `preDone` {0,1,2},
60 s first-pull wait, DC engages Fjola on slot 0 once she turns attackable). Reader
`tools/botobs/bosses/val_kyr_twins.py` (`--summary` is the banner, `--deaths` and `--specials`; also
`--stack`, `--essence`, `--touch`, `--pact`, `--orbs`, `--cover`, `--tanks`, `--targets`), tests in
`tools/botobs/tests/test_val_kyr_twins.py`, soak planner test `tools/nativetest/twin_valkyr_soak_test.cpp`.
Older rounds and the door plan's record: `history/val-kyr-twins.md`.

## State

**Fight model.** One shared health pool; each twin's Surge hits every holder of the other colour
every 2 s (25H 4.5k, ~33k/s raid-wide). A special every 45 s from 45 s, the four kinds (Light Vortex,
Dark Vortex, Fjola's Pact, Eydis's Pact) once each per cycle: a Vortex (6 s cast heroic, 5 s channel)
is lethal to the wrong colour, a Pact shield (1.2M on 25H, 300k on 10H) must break inside 15 s for
the kick, else the twins heal 50%. Heroic Touch: 60k over 20 s on one player of the other colour.
Orbs: 16 of each colour roam at 7 yd/s on chords between 88 rim stalkers (9 in the entrance tunnel
since core `36aa5ea3b`), bursts of 11-15 Light on 25-man; one meeting a player within 3 yd blasts
everyone within 6 yd for 15k on 25H unless they hold its colour. Berserk at 6 min heroic. What kills
raids on the stack plan: a healed Pact (a shield that outlasts its 15 s), then berserk or a slow
collapse, and harmful orbs on the stack, whose healer deaths turn every Surge lethal.

**Plan in force.** The guides' stack (round 2): the raid on one point beside a portal of the colour
it doesn't hold (Light camp by Light 2 when Dark, Dark camp by Dark 1 when Light), soakers (ranged
DPS, hunters first; 4 on 25-man, 2 on 10-man) of the other colour ringing it, camp moves after a raid
swap, Pact swaps by Wowhead's cycle rule, no Touch swaps. Round 3: soak staging by Light 1, the orb
cover (Aura Mastery + Divine Sacrifice), tank stance or form first. Round 4: a heroic Pact of the
raid's own twin swaps unless lust is at hand (Q4); the last soaker stands on a wall slot behind the
tanks and catches tank-side orbs on 14-24 yd rings (Q5). Detail:
`docs/raids/trial-of-the-crusader/twin-valkyr.md` § Strategy.

**Compositions** (build of `8b01793b7`, r3): 25H (window 66) A 10 of 10 clean, B 9 (toc8 wipe 31),
C 9 (toc18 wipe 32); 10H (window 66b) A 10, B 9 (toc8 wipe 12 at berserk), C 10. Both pass the done
rule; r4 builds the user's Q4 and Q5 anyway, and the next window rechecks 25H and 10H.

**Open failures, ranked** (window 66: 73 deaths in 30 25H pulls, 63 of them in the two wipes; 66b: 13
in 30 valid 10H pulls, 12 in toc8):

1. Healed Pacts. 25H toc8: a lust-less brute on Eydis at 3:45 (+40%), collapse from 4:16; toc18: a
   lust-backed brute at 1:30 held (+30%) and the 4:30 swap held too (+40%), berserk at 6:14. Q4 (r4)
   ends lust-less brutes. Lust-backed brutes that held: 2 of 13, both Eydis's at 1:30 after Fjola's
   easy 0:45 Pact (649_44, 649_45); cause unread. 10H toc8 (649_200): Fjola's easy Pacts at 0:45 and
   4:30 held (+19%, +50%), berserk at 6:00; 649_201 (toc10, a 5:30 kill) held its 0:45 one too.
2. Harmful orbs on the stack: 22 Unleashed deaths on 25H (toc1 lost 5 to one Dark orb from behind
   the stack at 1:56). `--orbs` sides: of 65 soak-colour blasts on the stack, 47 came from behind the
   stack (25H), 13 of 20 on 10H. Q5 (r4).

**Fixes in place.**

- r1: the harness pulls (DC lane P, `0498f87`): works.
- r2: the stack plan: works.
- r3: soak staging, orb cover, tank stance or form first: works (verdict in round 4).
- r4: Q4's lust-gated brute, Q5's wall slot and wall catches: verdict on the next window.

**Tried and rejected.**

- The door plan: core `36aa5ea3b` put 9 orb stalkers among its stands (orbs within 3 yd of a stand
  13-15 a minute, 0 before): 46 Unleashed Light deaths in 3 pulls.
- The 2026-10 centre stack, no soakers: 56 Unleashed hits in one 25H kill.
- A normal raid hold through a Light Vortex under Aura Mastery: went with the door, the stack swaps in
  place.
- Touch swaps: the Touch hurts only the touched since core `512343e24`, a swap at the Light camp
  strands a stack bot Light 40 yd from a Dark portal.
- An opener taunt on a twin already on her tank (r3 draft, dropped in review): `Spell::EffectTaunt`
  matches no threat then, so it only moves the flip to the 3 s lock's end with the taunt on cooldown.

**User answers in force** (2026-11-28).

- Replace the door plan with the guides' non-door plan (Wowhead "The Parse Strategy", Warcraft Tavern
  25-man).
- Q1: soakers stay ranged DPS only.
- Q2: Warcraft Tavern's Divine Sacrifice plus Aura Mastery on the orbs' resistance aura (Fire for
  Light, Shadow for Dark) whenever orbs may reach the stack while the soakers are away for a Vortex or
  the raid swaps colour.
- Q3: soakers wait before the pull on their own spots in click reach of Light 1, on its Light camp
  side, with margin outside 42 yd of both idle twins, take Light there and walk to the Light camp
  with the raid at the pull.
- Q4: on a Pact shield of the raid's own twin where the cycle rule says brute, brute only with lust
  up or ready, else swap.
- Q5 (after the guide pictures): soakers ring the whole group like Wowhead's goalies, tanks and twins
  included: one soak slot outside the tanks on the wall side, catches there while the blast stays
  7 yd off the tank not holding the soak colour; one soaker per orb, each back to its own spot.

**Open questions.** None.

## Round 4 (2026-11-28, windows 66 and 66b on `8b01793b7`: r3's build, Q4 and Q5 built)

**Data.** `scratchpad/window66/window66/window66-val-kyr-twins.md` (25H, 30 valid pulls, traces
`649_{31..60}_val-kyr-twins_17958935*`) and `scratchpad/window66b/window66b/window66b-val-kyr-twins.md`
(10H, 30 valid plus toc21's void first, `649_{194..224}_val-kyr-twins_179589{67,68,71}*`). Read:
`--pact` on all 61, `--cover` on the 25H ones, `--tanks` 649_31. Scratch replays: each soak-colour
orb's last leg into 8 yd of the stack against candidate soak layouts; players within 1.5 yd of the
candidate slots over 660 arena traces.

**Stop rule.** Both sizes pass on this build (25H A 10, B 9, C 9; 10H A 10, B 9, C 10). The
orchestrator asked for the user's Q4 and Q5 regardless; nothing else changed.

**Deaths by mechanic.** 25H (73): Light Surge 19, melee Eydis 12, Unleashed Dark 12, Dark Surge 12,
Unleashed Light 10, melee Fjola 4, Touch of Light 3, Twin Spike 1; 23 pulls deathless. toc8 (B): one
Unleashed Light at 3:42, the lust-less brute healed at 3:45, Unleashed Light ×2 at 4:16, then Light
Surge on the stack, wipe 5:11. toc18 (C): a healer and a ranged bot to Unleashed Light at 1:10, the
healed 1:30 and 4:30 shields, berserk 6:14. toc1 (A, kill 5): one Dark orb from behind the stack
killed 4 stack bots at 1:56. 10H (13): 12 in toc8's berserk at 6:01-6:07 after two healed easy
Pacts, 1 to Eydis on toc9's camp move.

**Verdict on r3.** Works in every composition. Stance first: B's tanks in Defensive Stance and Dire
Bear Form 0.15 s after the engage (649_31; window 65: 6.7-10.5 s), no twin melee death in the first
10 s (window 65: 10, 9 in B). Cover: of 27 harmful stack blasts inside `tv.cover` windows, 24 under
Aura Mastery on the orbs' aura and 17 with Divine Guardian on a stack bot (window 65: 30 blasts, no
cover); 59 more fell outside windows. Staging: no soaker death before 10 s.

**Q4 built** (failure 1). 25H brutes: 13 lust-backed, 11 broke in 7.8-14.1 s, 2 held; 6 lust-less, 3
broke in 9.5-10.3 s, 1 held (toc8), 2 ran into the kill. 10H: 15 lust-backed, 3 lust-less, all broke.
`StartSpecial` (`State/TwinValkyrTick.cpp`) now swaps on heroic unless `TwinValkyrLustAtHand`
(`Jobs/TwinValkyrLust.cpp`): Bloodlust or Heroism with 10+ s left on most living members, or a living
un-Sated shaman with it off cooldown and most members un-Sated. The Sated test matters: toc8's second
shaman cast Heroism at 4:24 onto a raid Sated since 2:15, so a shaman off cooldown alone is no lust.
Normal keeps its `brute`, which spends nothing on the shield. The 1:30 lust brutes that held are not
touched: lust was ready there.

**Q5 built** (failure 2). Where the stack's soak-colour blasts came from (25H, frame u toward
`ARENA_CENTER`, w across): the worst lane leaves the Light camp's stalker at (592, 184), stack frame
(−24, +11), and passes 3.5 yd from Fjola's tank into the stack (8 blasts, 17-19 stack bots in most);
others run between the tanks from (−26, −3) or past the far tank from (−23, −16). No 10-12 yd catch on
them clears the tank not holding the soak colour (`ClearOfBlockers`). Replay (soakers free and on
their slots, catches as the planner now plans them): a grid of wall slots 14-26 yd behind the stack
and 9+ yd off that tank; (−18, +10) toward that tank won at both sizes. Reachable catches on the 64
replayed 25H stack blasts: 56 (old four-slot ring 43); on 10H's 20: 14 (old 12). Three ring slots
caught as many as four with no wall slot (43). Floor: the Light camp slot (589.0, 179.1) stood on in
98 of 660 arena traces, the Dark one (589.0, 100.6) in 18, z 395.2; the new ring slots in 121-130 of
165.

Code: `SoakSlot` (`Jobs/TwinValkyrCamp.cpp`) puts the last soaker of two or more on the wall slot
(−14u from the portal, ±10w toward the tank not holding the soak colour) and spreads the rest over the
240° arc (25-man −80°, 0°, 80°; 10-man 0°). `CatchesOf` (`TwinValkyrSoakPlanner.h`) adds the 14-24 yd
rings in 2 yd steps after 12 and 10, only behind the stack (`Field::wall`, set in `PlanSoaks` from
`ARENA_CENTER`), the same 7 yd blocker test. One soaker per orb and the stand walk home are as they
were. Native tests: a wall orb past the tank caught at 22 yd, an inward orb with blocked rings gets
no outer catch.

**Reader.** `--orbs` splits the soak-colour orbs near the stack by side (`wall`: behind the stack
where they last stood 14+ yd off it), `--stack` counts the wall slot's soaker's jobs apart; tests in
`CampPull`. Baseline (window 66, 25H): wall side on stack 47, soaked 95, none 50; inward on stack 18,
soaked 34. 10H: wall on stack 13, soaked 74; inward on stack 7, soaked 31.

**Next window should show.** Q4: in `--pact` every `brute` row carries a lust cast, every other Pact
of the raid's own twin reads `swap`, and no Pact heals after a lust-less brute; the swaps add a camp
move each (25H window 66 had 6 lust-less brutes, 10H 3). Q5: `--orbs` wall-side `on stack` well under
47 (25H) and 13 (10H), inward `on stack` not far above 18 and 7, `--stack` shows the wall slot's
soaker catching, Unleashed deaths under 22 on 25H, and `--essence` no Vortex ticks on the wall
soaker (its walk is ~50 yd).

**Questions for the user.** None.

**Shared code.** None changed.
