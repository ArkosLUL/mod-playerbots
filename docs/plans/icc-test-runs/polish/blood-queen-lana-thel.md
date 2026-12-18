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
4889, about 30% resisted), raised by her damage done (Presence; Berserk at
5:30 ×6); healers run dry at 2:10-4:50. Air phase at 2:07, then 100 s after
she reaches the centre (her walk 2.6-3.7 s, Incite Terror at its end,
Bloodbolt Whirl about 7 s later: 3 ticks 2 s apart, each bolt landing 850 ms
after its tick, the last up to 2.5 s after the channel; she lands 11.8 s
after the cast on her top threat). Whirl bolts are shadow and arcane, resist
on the lower (arcane, so Aura Mastery does nothing) and skip her damage
done. Whirls at 25 at 2:17 and 3:59-4:00 (under the 2 min cooldown of
Divine Sacrifice and Anti-Magic Zone), at 10 at 2:14 and 4:17. Pacts at
0:20, then every 30 s, 2:34 after the first landing. On 25-man the last
Swarming Shadows warning (about 2 s) comes 7.9-9.9 s before the first fear
and 1.6-3.1 s before the second; shadows 38163 live 80 s, so a lane's near
arc stays fouled, and the 2:00 trail can end boxed between the 1:30 trail
and the wall 0.1-1.9 s before the fear with its carrier in its last shadow.
Incite Terror's flee runs a victim within 28 yd of her outward, one 28-43 yd
off a random 9-18 yd. Each air phase stalls her health about 20 s (~4%).
Before her first bite at 15 s she latches at x 4621.6-4625.7; melee group
spots hang off that latch. The bite takes her top threat but her victim and
vampires (the mirror can be bitten), and charges her to that player; out of
the main tank's reach she walks back to 9.2 yd short of it. A bite 4.0-8.7
yd toward the centre from her ends her on the ramp spot. The brakes hold
casts, not DoTs or shots under way, a running Misdirection (35079),
Bladestorm's 6 s or Killing Spree's 2 s. Bot bites go to the most damage
done. Essence lasts 60 s at 25 (75 s at 10), Frenzy 10 s (15 s), its pacify
(72649, 72650) a magic debuff friendly dispels lift, freeing little but the
bite. Boss health ×1.3 here. Twilight Bloodbolt (4 at 25, 2 at 10) splashes
6 yd, never its target; the first volley after a landing (4.9-5.8 s on)
splashes about twice another's, melee on their spots. Force of Nature's
treants appear within 5 yd of the druid's target; the floor ends 38.4-39.3
yd from the centre on the dais (37-39 round the room but the entrance), and
one fell to the Crimson Hall floor with her 38 yd out. The movement gate
refuses an equal-priority move until the last one's time runs out.

**Why 25N meets Berserk.** Median 25N kill 5:17-5:32 from `041dcf02a`, 5:19
on `50b75b0cb`: five healers for four (decision 61), about 5%; the ground
bite hold, about 2% (dropped r15); core fixes (decision 136), 1-2%.

**Compositions on `50b75b0cb`** (r20 code): 25N clean A 9, B 10, C 10, 29
kills of 30; the miss iccn4 A a wipe at Berserk with her at 1.6% and 25
alive. Her 25N 5:00 health (means) A 11.4%, B 11.5, C 10.3 (14.0, 12.6, 11.5
on `490b0daf0`). 25H 30 clean kills of 30. Every `--guide` line passed in
all 60. No 10-man jobs: 10N passed on `42a171ef9`; 10H 0 of 30 on
`6e62e1cd2` (no buff).

**Open failures, ranked** by pulls missed (deaths on `50b75b0cb`, 25N /
25H; 10H on `6e62e1cd2`):

1. Frenzy dispels: 9-28 on frenzied players in every pull, 808 of 1314
   dispels (`--dispels`). Fixed r21 (decision 265).
2. Aura Mastery dealt at a Whirl in every pull, where it does nothing.
   Fixed r21 (decision 261).
3. Whirl estimate: bolts raised by Presence and resisted as shadow. Fixed
   r21 (decision 265).
4. Swarming Shadows at the second fear: 4 pulls (iccn22 A, icch1 A, icch19
   A, icch14 B), 1 / 1 and 25H Shroud 2 after it. Picked r2, r4, r5, r12.
   Stuck.
5. Damage: iccn4 A's wipe at Berserk; Shroud 21 / 0 (10H 130) after it.
   Picked r1, r6, r8, r10-r13, r15. Stuck.
6. Treants: none fell in 78 casts (her 23.9-30.9 yd out); one fell on
   `490b0daf0`. Hold r21 (decision 259).
7. Landing volley splash (facts): every landing, no death. Not picked.

**Fixes in place:**

- r1-r9, decisions 21, 27, 34, 35, 44-46, 55: opening hold, mirror beside
  the tank spot, tank stance, Innervate on healers; carrier fear guards,
  Mass Dispel on a feared carrier first, air nodes held 3 s past the Whirl,
  Fear Ward keeper, Tremor per shaman party; five melee groups, Whirl covers
  held (`bql.coversave`), bites to the most damage done, heal spread,
  redirects on the main tank, mirror healer and beacon. Work, the keeper
  partial at 25H.
- guide and r10-r13, decisions 81, 89, 114: air bite hold, no bite on an
  immune player, lust after the last Whirl, Whirl personals, saved buttons,
  shadow detours; Pact cover, Nitro Boosts, first-vampire Misdirection,
  Wrath and save holds, Charge blocked aloft. Work.
- r14-r17, decisions 156, 160, 189: bite targets pause; lane entries weigh
  every clear point and trailing past her; no ground bite hold; carrier
  casts broken from the warning; the planned first vampire behind her toward
  the centre; the tank stand off shadows. Work.
- r14-r15, r18-r20, decisions 155, 224: the first vampire planned on threat,
  the others braked at 85% of it, released at 80%; the Misdirecting hunter
  held from its 35079's end; no Bladestorm or Killing Spree before the bite.
  Works: 60 of 60 on `50b75b0cb` (57 before), no 25N health cost.
- r18: healer nodes off the main tank's held stand; bite walks aimed past a
  target by her victim. Work.
- r19-r20: walks detour round her victim, the ring the mirror's distance
  plus 1 yd. Works: no landing link in 121 landings (2 before).
- r20: nodes dealt for a shadow-clear walk; a stand walk a shadow blocks
  stops. Works: no `--loops` run in 60 (51 of 60 pulls before).
- r21: Aura Mastery off the Whirl cover (single-school `ResistAuraOf`); the
  Whirl hit as bolts at base plus Shroud times her damage done; Frenzy
  pacify on `dispel_whitelist`; `icc bql treant hold` past 32 yd; reader
  `--dispels`, `--treants`, `pact cover` failing on Aura Mastery at a Whirl
  and wanting Divine Sacrifice at the last one only in a pull casting any.
  Pending.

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
- Melee held off the first volley after a landing (r21): no death from it,
  and the hold costs about 5 s of melee damage a landing.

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
vampire` and `walk back` while each round's fix holds for its own cause;
205, 25H with the 30% zone buff; 224, damage dealers braked at 85% of the
planned first vampire's threat, released at 80%; 255, keep polishing past
the done rule, the first-vampire question closed; 259, druids hold Force of
Nature while she stands past the probed dais edge; 260, decisions 155, 189,
156, 224, 114, 35 and 40 lane may tune; 261, Aura Mastery covers the Pacts
only, the Whirls keep their other raid cooldowns; 265, fix the Whirl
estimate and the Frenzy dispels; every mechanic polished until bots do it in
every pull. Done call: 25N 8 of 10 clean per design (met on 11 builds from
`98994c87b`, last `50b75b0cb`; missed on 6, last `490b0daf0`), 25H 8 kills
of 10 per design (met on `72e8bfe59`, `490b0daf0` and `50b75b0cb`), then the
10N (passed on `42a171ef9`) and 10H checks.

**Open questions:** none.

## Round 21 (build `50b75b0cb`)

Read: window reports `w156-blood-queen-lana-thel-25n-job17.md` and
`w156-blood-queen-lana-thel-25h-job18.md`; facts file Gaps 1-6; all 60
traces through `--guide`, `--loops`, `--firstbite`, `--landings`, `--pace`,
`--covers`, `--dispels` and `--treants`; the first volley after each landing
in 8 pulls; the orchestrator's dais probe.

**Deaths by mechanic.** 25N: iccn4 A 31 at Berserk (Shroud 21 from 5:31,
her melee 5, Twilight Bloodbolt 2, Blood Mirror, Vampiric Bite and a
vampire's melee 1 each); iccn22 A healer Icnwba Swarming Shadows 3:54. 25H:
icch1 A Ichbas Shroud 3:56 (feared into shadows), icch19 A Ichtaq Shroud
3:58, icch14 B Ichoau Swarming Shadows 3:56.

**Picked:** Frenzy dispels, Aura Mastery at a Whirl, the Whirl estimate
(all 60 pulls), the treant hold (decision 259). Not fixed: second-fear
shadows and Shroud at Berserk (stuck), the landing volley (cost).

**Root causes:**

- Dispels: 72649/72650 is MOD_PACIFY_SILENCE, dispel magic, harmful, and
  `PlayerbotAI::dispel_whitelist` (`PlayerbotAI.cpp`:83) lacked it. 25N 415
  of 653 dispels on a frenzied player, 403 lifting the pacify, 232 by
  healers; 25H 393 of 661, 378, 241; Cleanse 420, Dispel Magic 388.
- Aura Mastery: `ResistAuraOf` (`RaidDefensive.cpp`:173) took any shadow
  bit, and `GetBqlWhirlHit` (`BloodQueenDefensives.cpp`:328) marked the hit
  shadow, so the deal handed Aura Mastery to every Whirl (`--covers`: 1-2
  Whirls a pull, `bql.coversave` holding it at the first); the bolts are
  shadow|arcane and `Unit::GetResistance(mask)` takes the lowest.
- Estimate: `GetBqlWhirlHit` raised bolt and Shroud by 5% a Presence stack;
  the bolts carry IGNORE_CASTER_MODIFIERS, Shroud takes Presence and
  Berserk. Second Whirl per player: 25H about 31k to 29.4k, 25N 21.1k to
  22.9k (resisted on arcane).
- Treant: `PlayerbotAI.cpp`:3892 aims Force of Nature at the target's
  position; the core summons each treant within 5 yd of it. On `490b0daf0`
  the fall had her 38.0 yd out; on `50b75b0cb` 78 casts had her 23.9-30.9
  yd out, none fell.
- Landing volley (facts Gap 6): 4.9-5.8 s after touchdown, her on the ramp
  spot 25.9 yd out, splashing melee on `own` spots or walking in at 9-12 yd;
  no death in the 8 pulls; a hold costs about 5 s of melee a landing.

**Fix** (the same at 10/25, normal/heroic, with or without a player):

- `BloodQueenDefensives.cpp`: the Whirl hit is bolts at base plus Shroud
  times `GetTotalAuraMultiplierByMiscMask(MOD_DAMAGE_PERCENT_DONE)`, in the
  bolt's school mask; `KeepsWhirlCover` passes Aura Mastery and counts every
  Divine Guardian paladin for Divine Sacrifice; `AnotherReady`'s Aura
  Mastery branch and `SPELL_BQL_PRESENCE` dropped.
- `BloodQueenCommon.cpp`, `BloodQueenDefinition.cpp`: `icc bql treant hold`
  blocks `force of nature` while she or the bot's target stands over 32 yd
  from the room centre (37 yd rim less the 5 yd spread).
- Shared: `RaidDefensive.cpp` `ResistAuraOf` matches a single fire, frost or
  shadow mask only (every other `GetRaidCover` caller passes one school:
  only this Whirl changes); `PlayerbotAI.cpp` `dispel_whitelist` gains
  `frenzied bloodthirst` (only 70877, 71474, 72151, 72648, 72649 and 72650
  carry the name).
- Reader: `--dispels`, `--treants`; `pact cover` fails on Aura Mastery at a
  Whirl, and wants Divine Sacrifice at the last Whirl before Berserk only in
  a pull casting any (review: of the newest 40 10H pulls, 20 cast none, 13
  of them passing the last Whirl on Aura Mastery alone); tests.

Retune: the 32 yd treant hold; lower it to 30 if a treant lands under z 395,
look again if it holds Force of Nature in over 20% of casts.

**Next window should show:** `--dispels` none on a frenzied player (808
here); `--covers` no Aura Mastery at a Whirl, each holder's on about 3 Pacts
a pull, the other Whirl cooldowns as here; `--guide` `pact cover` PASS;
`--treants` no `FELL`, holds only past 32 yd; `--loops`, `--firstbite`,
`--landings` still clean; second-Whirl deaths not up (25H 3 here); 25N 8 of
10 clean per design, 25H 8 kills.

**Previous verdict** (r20, per composition): stand walks stopping and
shadow-clear nodes: no `--loops` run in A, B, C (51 of 60 pulls before):
works. Killing Spree held: no burst before the bite in A, B, C, the planned
player bitten 60 of 60: works. Brake at 85/80: 25N 60 s health A 85.25%, B
85.0, C 84.98 (85.67, 85.16, 85.10), 5:00 A 11.4, B 11.5, C 10.3 (14.0,
12.6, 11.5): no cost. Scaled victim ring: no link off the mirror in 121
landings in A, B, C: works.
