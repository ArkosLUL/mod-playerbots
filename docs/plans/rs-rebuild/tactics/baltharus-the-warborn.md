# Baltharus the Warborn: tactics

For the interview and the boss lane. Server facts and the audit are in `../facts/baltharus-the-warborn.md`, videos in
`../facts/video-minibosses.md` (keys `pp`, `hu`: 25 heroic; `mt`: 25 normal; `su`: 25-man clip; `ch`: 10-man), guide tags
in `../rs-rebuild.SOURCES.md`, floor and sight in `../facts/probes-minibosses.md` and `../facts/probes-tactics.md`. +x is north, +y is west; a heading of
0° is north, 90° west. Distances run from the boss's centre. Cheats are named by their trace key.

**The fight here.** Heroic equals normal; only 10 against 25 differs. Splits at 50% on 10, at 66% and 33% on 25. 14.5M health on
25: about 90 s at the videos' damage, 62-67 s at the 215-235k a second our own 25-man raids dealt to Festergut
(`docs/raids/icecrown-citadel/festergut.md`, zone buff off). No berserk.

## Tactic table

| # | Mechanic | Guides and videos | What the bots do now | What our server does | Proposed play |
|---|---|---|---|---|---|
| 1 | Where he is tanked | Tank's back against a root, trunk or rock, boss turned away from the raid (all guides, all videos) | Main tank on a fixed spot (3138.7, 381.3), whatever is behind him. `bal.facing` turns the boss north, his back to his tank | The spot is 16.5 yd south-south-east (210°) of his spawn, and the solid starts right behind it: at 18 yd on that line sight and path end. A bot's knockback stops at the first obstacle (`MotionMaster.cpp:636`) | The tank stays where he stands today, (3138.3, 381.0), back to the solid, and stands still. The boss comes 1.5 yd towards him, to about (3151.7, 388.7), and faces away from the raid by himself. **`bal.facing` goes** |
| 2 | Cleave, Blade Tempest | A tank cooldown for each Tempest (`choco, wiwar, wowth`; `mt`, `pp`, `su`); everybody else behind or beside him | No cooldown rule. Non-tanks avoid his whole front half. `bal.tankaura` keeps Pain Suppression on every tank all fight | Tempest at 15 s, then every 24 s: 560% weapon damage over 4 s, in a 60° cone to 15 yd. He can't turn during it. His own chase stops at 15.5 yd and his melee reaches 16.3, so a tank who lets him come stands half a yard outside the cone | Holder keeps his place and never steps closer; that half yard is all the room there is. One cooldown per Tempest through `NextTankDefensive` for as long as traces show him hit. Melee behind him. **`bal.tankaura` goes** |
| 3 | Threat on him | One tank | `bal.threat`, `bal.taunt` | Takes taunts, no diminishing returns | Real threat, Misdirection and Tricks at the pull, a taunt when he leaves the tank. **Both go** |
| 4 | Repelling Wave | Only a wall helps the tank; nobody steps out in any video | Nothing | At each split: 4.2-4.8k, 3 s stun, thrown up to 31 yd, everyone within 20 yd. It also clears his debuffs | Melee take it and walk back. Clone tank, ranged and healers stand more than 20 yd out. No damage stop before a split |
| 5 | The clone | A second tank waits out of the wave, takes it at once and leads it away, facing away from the raid (`typeh, tth, kurn, wiwar`). `pp`, `mt`, `su` put both 25-man clones on one tank | Assist tanks stand on (3113.7, 381.3), out of sight of the main tank's spot, and all fight over the nearest clone | Appears 12 yd to his right with his current health; own pool and threat; brands 4 players on 10, 10 on 25; dies with him | Next free tank waits at (3125.1, 389.5), 28 yd south of the spawn. The clone appears near (3146, 399), 23 yd from him; he taunts it and backs to (3109.1, 389.5), so it faces south near (3124.6, 389.5), 27 yd from the boss and 16 from the main tank. Clone 2 goes to a third tank if the raid has one, else to the same tank |
| 6 | Kill target | The original only (all but `ith`); clones not hit (`pp`, `mt`) | A skull on "Baltharus" found by name, which can be a clone after a split | A killed clone costs up to 66% of extra health on 25 and gains nothing | One resolver, always the original by instance guid. A player's skull wins. Splash may hit a clone |
| 7 | Enervating Brand on the raid | Marked player leaves everyone by 12 yd (all guides). On 25 nobody moves (`pp, hu, mt`). `ch` stands spread in advance | A marked bot walks to a spot 14 yd from everyone; unmarked bots never make room; healers stack within 5 yd | 4 marks per cast on 25, 2 on 10. Each lowers damage and healing of everyone within 12 yd: -2% every 2 s, -10% after 10 s, gone 10 s later; next cast after 26 s | **Question 1** |
| 8 | Brand on the boss (Siphoned Might) | A cooldown while it is up (`wowhead, wispr`). `su` shows +74% | Nothing | Each marked player within about 27 yd of him adds up to 10% to his damage; marked tanks always do | **Question 1**; the tank's next cooldown moves up when the stack is high |
| 9 | Heroism | No guide but `esq`; both 25 heroic kills at the pull | Generic rule: at the pull | - | At the pull (assumption 5) |

## Questions

### Q1. The Brand: who moves away from whom?

Every 26 s Baltharus marks random players for 10 s, 4 of them on 25-man and 2 on 10-man. Over those 10 s a marked player lowers the
damage and healing of everyone within 12 yd step by step to -10%, and it takes 10 more seconds to wear off. If he stands within about
27 yd of the boss, he raises the boss's damage by 10% in the same way. The
guides send him out of the raid. In all three 25-man kills on video nobody moves at all, because the fight is over in 67-77 s. The
clones do the same with more marks: 10 per cast on 25-man.

- **A (recommended): spread in advance, then nobody moves.** Ranged and healers stand 12 yd apart, 28 to 44 yd from the boss, on
  his west and north sides. A mark there hurts only its owner and gives the boss nothing. Marked melee and tanks stay where they are; the
  tank's cooldowns pay for that. It costs no walking and works the same with a real player who ignores the mark. Its limit: on 25-man there
  are 16 such places for about 14 ranged and healers, and only four of them lie within a bot's heal reach (38 yd) of the main tank. That is
  enough for the usual four healers, not for five.
- **B: A, and marked melee also run out for the 10 s.** The boss gets almost nothing from the marks then. For the raid's damage it is
  about even: the marked melee loses some 12 s of his own, and ten melee beside him would have lost about 14 s together. It adds
  walking, and he may be away when a clone appears.
- **C: loose groups, the marked ranged or healer runs out 12 yd.** This is what most guides say. It needs a quick
  reaction from each marked player and stops his casting.
- **D: ignore it, as the 25-man kills do.** Simplest. On 25-man about two marks fall into a group of 14, so it
  loses about 20% of its damage and healing most of the time, and the boss hits up to 40% harder.

May lanes tune the 12 yd and the 28 to 44 yd? Recommended: yes.

## Assumptions

1. **Tank against something solid, boss turned from the raid.** Every guide and every video agrees; the server check says a wall
   stops a thrown bot too.
2. **The clones are never a target**, on any size: they vanish with him.
3. **Tank at the end of the boss's reach.** Standing 15.1 to 16.3 yd out misses Blade Tempest and still holds him. That is plain positioning
   on real numbers, no cheat, and no guide mentions it. If traces show bots drift closer, the cooldowns carry it.
4. **Nobody holds damage before a split.** `choco` advises it if a Tempest is due; no kill does it, and the server delays the split
   until his cast is over anyway.
5. **Heroism here and on neither of the other two.** Both 25 heroic kills use it at the pull. It leaves players unable to take another for 10 min, and
   Halion comes right after Zarithrian.
6. **Packs A and C die before the pull.** A's patrol passes 45 yd from him. C stays 64 yd away, but his wave can throw a
   player to within about 24 yd of its way (`trash.md`).
7. **HoTs and Earth Shield on both tanks before 50% (66%, 33%)**, since healers can't be sure to reach a thrown tank (`witot`).
8. **Defaults for tanks:** main tank on him, first assist tank on clone 1. A real player who tanks keeps what he holds and the bots take the rest.
   With one living tank he holds everything beside the boss.

## Numbers a boss lane may tune

- Spread 12 yd between ranged and healers, 28 to 44 yd from the boss `(lane may tune)`
- Healer places round his spawn: 28 yd at 100°, 125° and 150°, and 41 yd at 145°. All four are 24-38 yd from the main tank, all but the
  first also within 38 yd of the clone tank. A fifth healer gives up the spacing and stands between them `(lane may tune)`
- Ranged: 28 yd at 0°, 25°, 50° and 75°, 41 yd at 0° to 119° every 17° `(lane may tune)`
- Clone tank: waits 28 yd south, holds 44 yd south; clone at least 20 yd from the boss `(lane may tune)`
- The holder's place within 0.5 yd of (3138.3, 381.0) `(lane may tune)`
- Siphoned Might stack that brings the next tank cooldown forward: 15 `(lane may tune)`

## What the probes showed

All of it is in `../facts/probes-tactics.md`; nothing is left to probe.

- **The solid:** on the 210° line the last yard that sees his spawn is 17, (3138.3, 381.0, 87.6). At 19, 22 and 25 yd there is no sight to him or to any
  healer place, and no full path. From 205° to 250° it stands 15 to 19 yd out all along, so the tank has room for a yard or two sideways.
- **Raid places:** every place at 28 and 41 yd from 0° to 135° has floor and sees both his spawn and the main tank.
- **Healers:** within 38 yd of the main tank lie 28 yd at 105° to 135° and 35 yd at 135°. With 12 yd between them and the sector stretched to 150°
  four fit, three of which also reach the clone tank. The floor at 150° is probed at 28, 35 and 44 yd; the exact places at 100°, 125° and 145° lie between probed ones.
- **Clone tank:** the main tank sees his waiting place (16 yd) and his holding place (30 yd). From both he sees (3141.4, 396.6), 5 yd from where
  the clone appears now.
