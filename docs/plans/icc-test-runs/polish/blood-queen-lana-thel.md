# Polish log: Blood-Queen Lana'thel (25N, 25H)

Trace slug `blood-queen-lana-thel`, raids `iccn` (25n) and `icch` (25h), DC
scenario `icc-blood-queen`: the lower spire and the council set done, the
princes and the intro NPC despawned (an evading prince would undo the council's
kill); dropped in her bowl at (4575, 2769, 400.14); DC engages her on the main
tank; she respawns 20 s after a wipe; the ICC zone buff is off but at 25H,
where from `72e8bfe59` every member and pet carries 30% (decision 205). Comps:
25 2 tanks, 5 healers (decision 61); 10 2 tanks, 2 healers. Reader
`tools/botobs/bosses/blood_queen_lana_thel.py` (`--summary` is `--pace`,
`--mirror` and `--whirl`; `--guide` the video guide's tactics), tests in
`tools/botobs/tests/test_blood_queen_lana_thel.py`. Mechanics and decisions:
`docs/raids/icecrown-citadel/blood-queen-lana-thel.md`.

## State

**Fight model.** Her melee hits a tank for about 20k from the front at 25N
(25k at 25H), 25-35k from behind. Every 2.5 s from 2.5 s while she has a
victim, Blood Mirror links it to the nearest other living player (70838),
who takes each hit again after the victim's mitigation (70821): the bot
mirror (A blood DK, B and C bear) must be that player, so a walker passing
nearer her victim than the mirror takes it, at a landing too while the mirror
walks back; at 25H one mirrored hit takes 40-50% of a bear's health. Main
tanks: A and C protection paladin, B warrior. She stops at the room centre
about 4 s in; the main tank drags her 35 yd east to the tank spot by 8 s. An
immune victim loses her. Shroud of Sorrow ticks the raid every 2 s (25H
4889, about 30% resisted); healers run dry at 2:10-4:50. Air phase at 2:07,
then 100 s after she reaches the centre (her walk 2.6-3.7 s, Incite Terror at
its end, Bloodbolt Whirl about 7 s later: 3 ticks 2 s apart, each bolt landing
850 ms after its tick, the last up to 2.5 s after the channel; she lands 11.8
s after the cast on her top threat). Whirls at 25 at 2:17 and 3:59-4:00
(under the 2 min cooldown of Aura Mastery, Divine Sacrifice and Anti-Magic
Zone), at 10 at 2:14 and 4:17; a third after Berserk. Pacts at 0:20, then
every 30 s, 2:34 after the first landing. On 25-man the last Swarming
Shadows warning (about 2 s) comes 7.9-9.9 s before the first fear and
1.6-3.1 s before the second; shadows 38163 live 80 s, so a lane's near arc
stays fouled, the 2:00 trail can end boxed between the 1:30 trail and the
wall 0.1-1.9 s before the fear with its carrier in its last shadow, and a
3:50 trail from a dais node can pass 4.7-5.7 yd from the tank spot. A trail
between a bot and its node can leave no 16 yd detour: walking on, the bot
took turns with its dodge for the trail's life. Incite Terror's flee runs a
victim within 28 yd of her outward, one 28-43 yd off a random 9-18 yd. Each
air phase stalls her health about 20 s (~4%). Before her first bite at 15 s
she latches at x 4621.6-4625.7, at times stepping off it; melee group spots
hang off that latch. The bite takes her top threat but her victim and
vampires (the mirror can be bitten), and charges her to that player; out of the
main tank's reach she walks back to 9.2 yd short of it. A bite 4.0-8.7 yd toward
the centre from her, or a hunter's at 17, ends her on the ramp spot; one off
that line leaves her on a dais side, melee groups short of spots. A planned
ranged walks 40-45 yd from the drop to the vampire spot from 8 to 14 s. The
brakes hold casts, not DoTs or shots under way, a running Misdirection
(35079), Bladestorm's 6 s or Killing Spree's 2 s. The first-vampire hunter
Misdirects at 8.1-10.7 s, its 4 s transfer ending 12.6-15.7 s; its shots can
burst 29k in 0.4 s. Bot bites go to the most damage done, pets and an opener
redirect counted. Essence lasts 60 s at 25 (75 s at 10), Frenzy 10 s (15 s):
the 1:15 pair's next Frenzy falls in the first air spread, too short to wait
it out. Berserk at 5:30. Boss health ×1.3 here. Twilight Bloodbolt (4 at 25,
2 at 10) splashes 6 yd, never its target. A hunter's shots fail within 15 yd
of her centre. Force of Nature's treants appear at her: with her 3 yd east of
the tank spot one fell to the Crimson Hall floor. The movement gate refuses
an equal-priority move until the last one's time runs out; a walk ends past
a reach checked between AI ticks.

**Why 25N meets Berserk.** Median 25N kill 5:17-5:32 from `041dcf02a`, 5:20
on `490b0daf0`: five healers for four (decision 61), about 5%; the ground
bite hold, about 2% (dropped r15); core fixes (decision 136), 1-2%; stand and
dodge turns (r20), a mean 74 bot-seconds a 25N pull of cut casts.

**Compositions on `490b0daf0`** (r19 code): 25N clean A 7, B 9, C 9, 26 kills
of 30; misses iccn1 A, iccn4 A, iccn27 C wipes at Berserk at 0.8%, 1.2% and
0.4%, iccn26 B a wipe at 11% (a splash death 2:20, a healer's shadows death
4:00, then Shroud), iccn7 A a 5:36 kill with 24 deaths. Her 25N 5:00 health
(means) A 14.0%, B 12.6, C 11.5 (13.4, 12.1, 11.6 on `72e8bfe59`). 25H 29
kills of 30, all clean, 10/9/10; the wipe icch14 B to Crimson Hall trash a
treant pulled at 0:15. No 10-man jobs: 10N passed on `42a171ef9`; 10H 0 of
30 on `6e62e1cd2` (no buff).

**Open failures, ranked** by pulls missed (deaths on `490b0daf0`, 25N /
25H; 10H on `6e62e1cd2`); every other `--guide` line passed 60 of 60:

1. Stand and dodge turns: 51 of 60 pulls (52 on `72e8bfe59`), 25N mean 74
   bot-seconds, 25H 50, 81% blocked by a trail (`--loops`). Fixed r20.
2. Damage: 25N wipes at Berserk (3), iccn7's 5:36 kill; Shroud 128 / 3 (10H
   130) after it. Picked r1, r6, r8, r10-r13, r15. Stuck.
3. `--guide` first vampire 3 of 60: planned mages walking 40 yd, passed by
   the Misdirecting hunter (iccn1 A) and a healer (icch8 B), question 1; a
   Killing Spree (icch14 B), fixed r20. Waived (decision 198).
4. Crimson Hall trash: a treant below the dais edge (icch14 B, the 25H
   wipe; 1 of 159 casts). Question 2.
5. Blood Mirror 6 / 3, her melee 5 / 2, at Berserk or in the trash wipe but
   iccn19 A's two landing links (a node walk 3.3 yd from the main tank, the
   mirror 7-19 yd off; one death). Fixed r20.
6. Swarming Shadows 4 / 2: iccn26's healer at 4:00, icch3's ward keeper at
   3:54 (both priests feared). Picked r2, r4, r5, r12. Stuck.
7. Bloodbolt Splash at the first Whirl 1 / 1: bite pairs in the first
   spread (decision 160), icch24's beside a bot taking turns. The
   second-Whirl clusters of `72e8bfe59` (19-34 hits) are gone (8 at most).

**Fixes in place:**

- r1-r9, decisions 21, 27, 34, 35, 44-46, 55: opening hold (`bql.hold`),
  mirror beside the tank spot, tank stance, Innervate on the driest healer;
  carrier fear guards, Mass Dispel on a feared carrier first, air nodes held
  3 s past the Whirl, Fear Ward keeper, Tremor per shaman party, class `fear
  ward on main tank` blocked, ground-only dodge keeps; five melee groups,
  Whirl covers held (`bql.coversave`), the main tank's Divine Shield
  blocked, bites to the most damage done, heal spread (partial), redirects
  on the main tank, mirror healer and beacon. Work, the keeper partial at
  25H.
- guide and r10-r13, decisions 81, 89, 114: air bite hold, no bite on an
  immune player, lust after the last Whirl, Whirl personals, saved buttons,
  shadow detours; Pact cover, Nitro Boosts, first-vampire Misdirection
  (hunter by readiness, opener redirect blocked), Wrath and save holds,
  Charge blocked aloft, lane bookings cleared at a trail's end, stand walks
  re-aimed past 3 yd. Work.
- r14-r17, decisions 156, 160, 189: bite targets pause (`bql.bitewait`);
  lane entries weigh every clear point and trailing past her; no ground
  bite hold; carrier casts broken from the warning; `bql.groupspot`; the
  planned first vampire behind her toward the centre, holding its threat
  drops; the tank stand off shadows (`bql.tankstand`). Work.
- r14-r15, decision 155: the first vampire planned on threat, the others
  braked under it. Partial: 57 of 60 on `490b0daf0`.
- r18 and reader: healer nodes off the main tank's held stand; the vampire
  spot kept while she stands off her latch; bite walks aimed past a target
  by her victim; `--mirrorheal` reach, `nitro`, `saved buttons`. Work.
- r18-r19: the Misdirecting hunter braked on the planned player's share
  while 34477 or 35079 is up, then held from its 35079's end. Works: bitten
  once (iccn1), behind a walking mage.
- r19: no Bladestorm before the first bite. Works: none in 60 (39 before).
- r19: walks detour 3 yd round her victim. Works with the mirror on the
  main tank; short at a landing (iccn19). Reader `--firstbite`. Works.
- r20, decision 224: first-vampire brake at 85%, release 80%. Pending.
- r20: `icc bql opening burst hold`, Killing Spree too. Pending.
- r20: victim ring the mirror's distance plus 1 yd. Pending; finds no via
  for iccn19's walks (review replay).
- r20: nodes dealt for a shadow-clear walk; a stand walk a shadow blocks
  stops, tanks excepted. Pending.
- r20 reader: `--loops`; `--firstbite` bursts.

**Tried and rejected:**

- Ice Block or Will of the Forsaken as a carrier guard (roots it on its
  trail; 100 ms immunity); a keeper ward with no trail margin (carriers with
  0.04-0.11 s left spent the second fear's ward).
- A healer hold on topped-up targets for 25H mana: loses more than it saves.
- Both tanks together over the air phase (each takes the other's splash); a
  Beacon of Light per tank (no design has two holy paladins).
- The video sheet's spread rings, Pact marker, class bite order and
  clock-timed cover stagger: held by the lattice, Pact spot, damage ranking
  and predicted hit.
- Lane entries barred when their trail passes her (58-67 yd walks across the
  centre), or weighed without the cost for trailing past her (79 walks
  within 8 yd of her, from 56; r14 replays).
- The ground bite hold: about 2% of her health by Berserk for fewer
  bite-pair splashes at the first Whirl (decision 160).
- For the boxed 2:00 carrier (r18 replay of icch30): a dodge refusing paths
  through shadows (every other exit lay in the wall); Mass Dispel ranking a
  feared player in shadows (both priests 37-41 yd off).
- Timing the first-vampire Misdirection to cover the bite: its hunter idles
  as long before it, and the planned player's lead comes later.
- The mirror healer breaking a cast to walk into reach: its seconds out of
  reach are urgent heals on the mirror that land.

**User answers in force** (`icc-test-runs.PLAN.md`): zone buff off; 7, two
tanks; 61, five healers at 25, two at 10; 8, druids Innervate healers; 21,
34, one priest's Fear Ward kept for the first unwarded carrier; 27, Tremor
per shaman party; 30, every difficulty unless heroic-only or a window shows
normal loses; 35, five melee groups; 40, 25H 8 kills of 10 per design,
deaths not counted; 44, bites to the most damage done in reach; 45, heal
spread here only; 46, 89, redirects on the main tank, one hunter's first on
the planned first vampire; 55, one healer puts the mirror first; 62, the
video guide; 81, Pact covers; 114, Nitro Boosts where the run decides a
death; 135, the enchant fix; 136, core fixes are normal; 155, the first
vampire is the eligible damage dealer with the most threat at 8 s; 156, a
bite target over 3 yd off pauses its stand walk; 160, no ground bite hold,
the air hold kept; 189, the planned first vampire behind her toward the
centre from 8 s, at 10-man too; 198, the stuck rule waived for `first
vampire` and `walk back` while each round's fix holds for its own cause
(177's form); 205, 25H with the 30% zone buff; 224, damage dealers braked at
85% of the planned first vampire's threat, released at 80%; every mechanic
polished until bots do it in every pull. Done call: 25N 8 of 10 clean per
design (met on 10 builds from `98994c87b`, last `72e8bfe59`; missed on 6,
last `490b0daf0`), 25H 8 kills of 10 per design (met on `72e8bfe59` and
`490b0daf0`), then the 10N (passed on `42a171ef9`) and 10H checks.

**Open questions:**

1. Plan the first vampire among melee damage dealers only, a ranged one only
   when no melee is eligible (amends decision 155)? A planned ranged walks
   40-45 yd from the drop to the vampire spot from 8 to 14 s, dealing +9-44k
   by the bite against a melee's +60-140k: planned ranged missed 2 of 6 on
   `490b0daf0` and 2 of 4 on `72e8bfe59`, planned melee 1 of 54 and 3 of
   56. Cost: a ranged with more threat at 8 s is passed over; Essence on a
   melee is worth as much. Recommended: yes, at every size.
2. May the orchestrator navprobe the dais floor east of the tank spot (x
   4628-4640, y 2760-2780)? A Force of Nature treant summoned at her there
   fell below the dais and pulled Crimson Hall trash (icch14 B, the 25H
   wipe); agents run no Docker, and the hold needs the real edge.
   Recommended: yes, then hold Force of Nature while she stands past it.

## Round 20 (build `490b0daf0`)

Read: window reports `w155-blood-queen-lana-thel-25n-job5.md` and
`w155-blood-queen-lana-thel-25h-job6.md`; all 60 traces through `--guide`,
`--firstbite`, `--pace`, `--landings`, `--whirl`, `--fear`, `--loops` (and
the 60 of `72e8bfe59`); damage dealt, threat, positions and casts from 7 to
15 s in the 3 misses and every planned player; burst casts before the bite;
every Force of Nature cast and its treants; the stand and dodge moves with
`bql.detour` in all 120.

**Deaths by mechanic.** 25N: Shroud 128 (iccn1, iccn4, iccn27 at Berserk
from 5:31; iccn26 from 4:07; iccn7 from 5:31; iccn15 one at 3:55), Blood
Mirror 6 (5 at Berserk, iccn19 4:14), her melee 5, Swarming Shadows 4
(iccn26 4:00, iccn7 two and iccn27 one at Berserk), Vampiric Bite 2,
Twilight Bloodbolt 2 (iccn19 2:21, iccn27), Bloodbolt Splash 1 (iccn26
2:20). 25H: icch14 B 32 from 0:50, Crimson Hall trash 20 then the raid;
icch3 C Swarming Shadows 1 (ward keeper, 3:54); icch24 C Bloodbolt Splash 1
(2:22).

**Picked:** decision 224; the Killing Spree; iccn19's landing links; the
stand and dodge turns (new, found here). Not fixed: the ranged plan
(question 1), the treant (question 2), Shroud and Swarming Shadows (stuck).

**Root causes:**

- iccn1 A: planned arcane mage Icnbag (9.8k dealt at 8 s) walked 39.7 yd
  from x 4575 to the vampire spot 8.05-14.26 s, dealing nothing; the
  Misdirecting hunter Icnbaj (26.9k own before its redirect) was held from
  13.35 s, but Explosive Shot ticks landed at 13.53 and 14.48: bitten.
  icch8 B: planned mage Ichiah walked 43.3 yd 9.5-14.3 s, stuck at 33.3k;
  the Misdirection came late (10.67 s, transfer 11.70-15.65); priest Ichiaf
  (186.7k healing, about 93k threat) was bitten.
- icch14 B: combat rogue Ichoag's Tricks ended 12.74 s; its Killing Spree
  from 12.58 s ran to 14.58 (59k to 166k dealt), braked only at 14.65,
  bitten at 14.98; the planned warrior Ichoax had walked 19.2 yd (25.3k).
  Killing Spree came before the bite in 55 of 60 pulls.
- icch14 B wipe: druid Ichoas cast Force of Nature at 14.62 s on her at
  (4633.7, 2769.4); a treant appeared at (4635.4, 2770.1, z 361.2), on the
  hall floor, and its first target was trash at 14.66 s. Of 159 casts in
  120 pulls, 3 had her east of x 4628 (1 fell), 156 west of it (none).
- iccn19 A: at both landings (2:30.9, 4:13.7) a caster re-dealt node 29 to
  28 (29 shadow-fouled) walked x 4627.46 past the main tank at 3.25-3.4 yd,
  outside the 3 yd ring, while the mirror DK came back 7-19 yd off: Blood
  Mirror linked it, the second time to death (Icntau, 27.9k). Only pull of
  120 with a landing link.
- Stand and dodge turns: `AssignSlots` and `AssignAirSlots`
  (`BloodQueenStands.cpp`) dealt the nearest node by straight distance; a
  trail between bot and node left `GetBqlWalkVia` (`BloodQueenShadows.cpp`)
  no via in 16 yd and +8 yd, so `IccBqlStandAction` walked straight
  (`blocked`), the dodge (forced) stepped it out, and the two took turns
  until the node changed or the trail ended. Seen: iccn13 warlock Icnnav
  at 0:36, 177 turns toward node 15 32 yd behind a trail, its damage rate
  about halved; icch24 Ichzaj looped beside Ichzam after a bite and died to
  its splash at the first Whirl. Turns cut casts in 51 of 60 pulls.
- Holds' damage cost (the brief's ask): her 25N health at 15 s A 98.49%
  (98.47 on `72e8bfe59`), at 60 s A 85.67, B 85.16, C 85.10 (85.57, 85.13,
  85.03), at 5:00 A 14.0, B 12.6, C 11.5 (13.4, 12.1, 11.6): none seen.

**Fix** (Blood-Queen files only, the same at 10/25, normal/heroic, with or
without a player; no shared code touched):

- `BloodQueenTargets.cpp`: `FIRST_VAMPIRE_CAP` 0.85, release 0.8 (224).
- `BloodQueenDefinition.cpp`: `icc bql opening burst hold` blocks
  `bladestorm` and `killing spree` until a vampire exists.
- `GetBqlWalkVia`: the victim ring is the mirror tank's distance from her
  victim plus 1 yd, at least 3, at most the walk's nearer end less 0.5 yd,
  none under 3; `MirrorTank` moved to `BloodQueenState`. A `blocked` out
  flag says a shadow lies across the straight walk.
- `IccBqlStandAction`: a Node, Air, Group or Tremor stand walk blocked by a
  shadow stops (an in-flight walk stopped) and lets the bot cast.
- `AssignSlots`, `AssignAirSlots` (`WalkOpen`): a node whose straight walk
  crosses no shadow's 4.5 yd goes before a nearer one (air: after the
  Tremor reach); a held node whose walk a shadow cuts is traded for such a
  node no other bot holds as ground or air node (review: a replay put half
  the trades on a held node), frozen or not, else kept.
- Reader: `--loops` (runs of 5 or more stand and dodge turns, each within
  0.7 s, with `bql.detour`; bot-seconds by value); `--firstbite` lists
  Bladestorm and Killing Spree; docstring brake 85/80; tests.

**Next window should show:** `--loops` few runs, none `blocked` (51 of 60
pulls, 25N mean 74 s, 25H 50 s here); `--firstbite` no Bladestorm or
Killing Spree before the bite; `--targets` more `brake` from 8 s with her
25N health at 15 s and 60 s within noise of A 98.5% and 85.7%; `--guide`
first vampire PASS but a planned ranged's walk (57 of 60 here); `--landings`
no link off the mirror tank (2 in iccn19; review replay of iccn19's walks: the
ring left no via within 8 yd extra until 6 yd from the main tank, so they still
walk straight, and a clean landing proves nothing); her 25N 5:00 health
lower; 25N 8 of 10 clean per design, 25H 8 kills of 10.

**Previous verdict** (r19, per composition): the hunter's hold from its
35079's end: held to the bite in A, B, C wherever the transfer ended first;
bitten once (iccn1 A) behind a walking mage, another cause: works. No
Bladestorm before the bite in A, B, C 20 of 20 (39 of 60 before): works;
Killing Spree still ran (icch14 B). The 3 yd victim ring: no ground link off
the mirror while it stood on the main tank in A, B, C: works for its cause;
iccn19 A's landing links passed outside it with the mirror away: partial.
Reader `--firstbite`: works. The holds cost no 25N health at 15 s, 60 s or
5:00 in any composition.
