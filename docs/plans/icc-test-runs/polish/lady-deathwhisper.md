# Polish log: Lady Deathwhisper (25N, 25H)

Trace slug `lady-deathwhisper`, raids `iccn` (25n) and `icch` (25h), DC scenario
`icc-deathwhisper`: Marrowgar set done, dropped on the stairs at (-540, 2211,
57.05); DC engages her on the main tank, cutting her intro; her room's
Deathspeakers despawned; the ICC zone buff is off. Comps: 25 3 tanks, 5 healers;
10 2 tanks, 2 healers. Reader `tools/botobs/bosses/lady_deathwhisper.py`
(`--summary` runs `--barrier`, `--pickup`, `--adds` and `--shades`; `--cleave`
reads the Shadow Cleave stand, `--healers` the healer stand, `--kicks` the
Frostbolt and Deathchill Bolt kicks, `--guide` the video guide's tactics),
tests in `tools/botobs/tests/test_lady_deathwhisper.py`. Mechanics and
decisions: `docs/raids/icecrown-citadel/lady-deathwhisper.md`. Older rounds:
`history/lady-deathwhisper.md`.

## State

**Fight model.** Phase 1: Mana Barrier keeps her health full out of her mana
(25N x1200, 25H x1500 mana modifier; 25H 6.4M mana against 33.5M health);
phase 2 starts on the first hit at least her remaining mana, wipes all threat,
and on heroic she can't be taunted. Phase 1 waves of 7 at 25, the same every
wave: the low door fanatic-adherent-fanatic, the high door
adherent-fanatic-adherent, 1 at the entrance at x -524 on the stairs behind
the raid; from 5 s, every 60 s (N) or 45 s (H). Heroic phase 2 adds 3 from one
door every 45 s, alternating. 25H Cult Fanatic damage modifier 80.5 (25N 56.3),
Deformed 241.5: a swing kills cloth in one or two hits. Every fanatic kind
casts Shadow Cleave on its victim, first at 14-16 s, then every 9.5-11 s: a
104 degree cone (60 on 10N), 8 yd plus the target's 1.5 yd reach, and anyone
within 2 yd of the fanatic. Adherents melee their victim and cast Deathchill
Bolt on it (2 s, every 9-13 s, kickable); Shroud of the Occult reflects
spells, so only a physical kick lands on a shrouded one (a Reanimated one only
takes no magic damage, 71234, so any kick lands).
Adds open on a random player and go to healers on heal threat; between waves
the tanks wait at their door stands. Phase 2: every 12 s 3 shades (25H) each
chase the player nearest its spawn bar her victim, rooted 2 s, then 5.1-5.3
yd/s for 5 s; the first swing lands at about 7 yd and blasts 20 yd round the
victim for ~23k (25H; 25N hits the victim only), on a raid Frostbolt Volley
keeps low. A bot mid-cast runs no triggers, so it can't dodge.

The barrier no longer breaks early: mod-dungeon-scale's local commit `1092464`
(decision 43) keeps a creature's mana percent on a rescale, in every build from
`42a171ef9`. 25N phase 1 drains to a break at 2:41-4:19 (median 2:50). 25H
drains a median 0.27-0.35% a second per composition, needing about 5 min of
phase 1: 25H pulls got there in 16 of 30 on `b377e9b0b` (3:50-5:26), 13 on
`6e62e1cd2` (3:44-5:21).

What kills 25H on `6e62e1cd2`: all 30 wipe at 2:00-10:01 (median 4:47; A
4:35-8:54, B 3:08-7:40, C 2:00-10:01). The first tank dies at 0:19-9:17
(median about 3:32), 21 of 30 in phase 1, the high door's tank first in 15 of
those 21. Fanatic melee led the dying tank's last 10 s in 17 of the 21. Its
health falls fast: of the 17 seen under 35%, the median lived 3.6 s more
(0.3-12.0), and 4 more died with no snapshot under 35%. Over its last 20 s
the defensive ladder pressed Barkskin 6 times, Frenzied Regeneration 3,
Divine Protection 2, 5 others once, and found none ready 3. Up to the first
tank death the high door's tank held 2.05 adherents and 0.80 fanatics on
average, the low's 1.17 and 0.78.

**Status on `6e62e1cd2`.** 25N: A 10/10, B 10/10, C 10/10 clean (kills
3:52-5:38, median 4:14, 0-5 deaths): done rule met. 25H: A 0/10, B 0/10,
C 0/10, all wipes, 28-34 deaths.

**Open failures, 25H, ranked** (30 pulls, `6e62e1cd2`):

1. The first tank dies in phase 1 in 21 of 30, fanatic melee leading; the
   35% defensive valve fires a median 3.6 s before death. Decision 57
   answers it; not built yet.
2. The high door's tank holds more adherents: the high door spawns two a
   wave, and the nearer-tank rule gave the high tank 115 of 174 entrance
   adds, 52 of them while it held more adds than the low. R8 (decision 56).
3. Phase 2 (reached in 13 of 30): her melee 64 deaths, Frostbolt Volley 50.
   The guide round's third-tank pickup, frost aura and volley cover aim here.
4. The cascade after the first tank death: fanatic melee 323 deaths, adherent
   melee 137, Shadow Cleave 85, Necrotic Strike 33.
5. Healers spend about half their phase 1 effective healing on non-tanks
   (generic heal engine, not this boss's code); at the open, in 2 pulls the
   high door's tank died by 0:23 with at most 1 healer in 40 yd.

**Fixes in place.**

- R1 fanatic threat cap (`ldw.addcap`): partial, kept; misses DoTs, splash and
  spells in flight (49 of 110 25H takers capped in the 6 s before, on
  `98994c87b`).
- R2 shade-cast hold and no Dominate Mind duty while chased: works; mid-cast
  victims 58 of 96 blasts to 1 of 59, Vengeful Blast deaths 131 to 74.
- R2 door stands (`ldw.door`), entrance owner (`ldw.entrance`), Misdirection
  duty (`ldw.md`): works; 6 of 233 25H phase 1 adds never held before the first
  tank death, wave first-hold median 3.3 s.
- R3 tank pick (`TankPick` `threat` tier): works; 25H fanatic losses 2.6 to
  1.2 a pull-minute, on a loose-add pick 216 of 297 to 34 of 110.
- R3/R4 phase 1 ranged on her (decision 29, `DpsPick` `onBarrier`): heroic
  only; 25H ranged on her 60-99% of phase 1, drain a median 0.27-0.35%/s per
  composition. Guide round: casters also take a Deformed Fanatic, hunters a
  Reanimated Adherent, all ranged the adds under the push hold; verdict due.
- R4 pickup tank (`ldw.pickup`, `TankPick` `pickup`, redirects onto it):
  works in every composition (Round 5 verdict). Guide round: the third bot
  tank at 25; verdict due.
- R5 Shadow Cleave stand (`ldw.cleave`, `DeathwhisperCleave.cpp`): partial,
  kept; 25H Shadow Cleave deaths 201 on `42a171ef9`, 96 on `b377e9b0b`.
- R6 melee fanatics first while the barrier holds (decision 42): works; melee
  phase 1 picks fanatic 68-89%, adherent 1-20% (64-68% adherent before);
  fanatic melee deaths 18.6 to 11.8 a pull, Shadow Cleave 6.7 to 3.2; first
  tank death median 1:18 to about 3:22. Guide round: a Reanimated Adherent
  first; verdict due.
- R6 healer stand (`ldw.heal`, decision 41): works; a tank holding adds had no
  healer in 40 yd 0-15% of the time (10-22% before), one pull 44%.
- R7 Deathchill Bolt kick duty (`ldw.kick`, `DeathwhisperInterrupts.cpp`):
  works; 25H bolts before the first tank death kicked 10% to 69%, landed 85%
  to 29%, Deathchill Bolt deaths 59 to 43; the first tank death didn't move.
  Guide round: Deathchill Blasts too; verdict due.
- R8 entrance add to the tank holding the fewest adds (decision 56,
  `EntranceTankPick` in `DeathwhisperTanks.cpp`): verdict due.
- Guide round, verdicts due (`--guide` lines in brackets): tank roles
  (`ldw.role`; two tanks share her), her tank holds her at the room's middle
  (`ldw.center`; tanked at the center), 25H phase 2 add tank at the next
  wave's door (add tank at the next door), push hold (`ldw.push`; wave
  cleared before the push), area damage held for Dominate Mind (`ldw.dmdue`),
  purge duty (`ldw.purge`; Vampiric Might purged), each school's Reanimated
  add first (reanimated adds die fast), Frost Resistance Aura from the break
  and the volley cover (Frost Resistance Aura, Aura Mastery on volleys), lust
  only with her on a tank (lust in phase 2).

**Tried and rejected.**

- Decision 29 at normal (R3, run on `98994c87b`): 25N gained nothing (the
  early break still ended 26 of 30 phase 1s) and lost 4 phase 1 tank deaths
  against 0, 30 deaths against 16; heroic only, per the decision.

**User answers in force.** Three tanks, five healers at 25, two and two at 10
(decision 61). The video guide is the tactics source; after its window, no
polish round until the user says (decision 62). The
loop runs without asking; plan questions go to the user once per window
(decision 12). Phase 1 tanks wait 24 yd in front of their side's middle door
before each wave, not on her (decision 13, amended on Custom `b9db6b426`);
hunters Misdirect the entrance add as it spawns (decision 14) onto the tank
holding the fewest adds, the nearer on a tie (decision 56). Phase 1 ranged
damage dealers stay on her while melee kill the adds, heroic only since normal
lost by it on `98994c87b` (decision 29; the guide round adds the Deformed and
Reanimated picks). A change runs at every difficulty
unless its mechanic is heroic only or a window shows normal loses by it
(decision 30). Healers stay within 40 yd of the tanks (decision 41). Melee kill
fanatics before adherents in phase 1, at every difficulty (decision 42; a
Reanimated Adherent first since the guide round).
mod-dungeon-scale keeps the mana percent on a rescale (decision 43, module
commit `1092464`). A tank holding a Cult or Deformed Fanatic presses its
weakest defensive from 60%, the others from 35% (decision 57, not built yet).
Done call: 25N met on `e01f91cf8` (30 of 30),
`fbd076c73` (A 9, B 10, C 10), `0f8518b8e` (30 of 30), `98994c87b` (A 10, B 9,
C 10), `6e1e78f04` (A 10, B 10, C 10), `42a171ef9`, `b377e9b0b` and
`6e62e1cd2` (30 of 30 each); no change may cost 25N.

**Open questions.**

- G1 (would replace decision 13): the video guide stands the raid on her
  platform between the pillars and has each side's tank bring its adds up the
  steps to the platform corners, a Frost Trap between them. Ours wait at the
  door stands, where 6 of 233 25H phase 1 adds went unheld. The guide's spot
  puts fanatic cleaves and Martyrdom blasts beside the raid's clump.
  Recommended: keep the door stands.
- G2: the guide kites a Deformed Fanatic while casters finish it; ours is
  face-tanked on a defensive, and heroic phase 1 casters now take it off her.
  A kite at 4 yd/s drags it through the raid. Recommended: keep the
  face-tank.
- G3: in phase 2 the guide spreads ranged and healers over four corner spots
  of 3-4, so a shade blast reaches few; ours clear each shade's victim as it
  comes. Spots would stretch healer reach to the add tank. Recommended: not
  before the guide window's `--shades` shows hits per blast with her centred.
- G4: the guide's taking-over tank fires its damage cooldowns at once. Bot
  tanks carry few, and the brake already holds damage dealers under the tank.
  Recommended: no, unless `--guide` shows her on non-tanks after swaps.

## Round guide (on `af3983128`)

**Read.** `build-icc-wt/_guides/text/lady-deathwhisper.video.md` (video,
sheet maps, "On our server"); baseline `--guide` over 25N `631_187`,
`631_164` and 25H `631_90`, `631_89` (old build, 2 tanks, 4 healers).

**Tactics changed** (every difficulty unless named; 10-man and a 25-man tank
down keep the two-tank rules):

- Tank roles at 25 (decision 61's third tank): phase 1 low, high, spare;
  phase 2 the first and third on her, the second on the adds; the third
  picks her up at the break; the normal swap taunt and the heroic threat
  race stay between the two on her.
- Her tank walks her to the room's middle (-598.0, 2211.13, 50.01, derived
  halfway between the door stands, not navprobed) and holds her there.
- 25H phase 2: the add tank waits at the next wave's door stand; the tick
  counts waves, and the core alternates from the first phase 1 wave.
- Push hold: from 5% of her mana while an add is up, no damage on her, area
  within 12 yd of her too, until no add is up, at most 25 s.
- Area damage holds from 1 s before each Dominate Mind is due to 2.5 s after
  (not 10N, which has none).
- Purge duty on Vampiric Might: Purge, Spellsteal, Dispel Magic or
  Tranquilizing Shot, nearest damage dealer first.
- Deathchill Blast on the kick duty.
- Kill order: a Reanimated Adherent first for physical and for melee under
  the barrier; heroic phase 1 casters take a Reanimated or Deformed Fanatic,
  hunters a Reanimated Adherent; everyone on the adds under the push hold.
- Frost Resistance Aura from the break, held by the Aura Mastery paladin when
  it can; the cover planner gets each Frostbolt Volley (20 s after the
  break, then 14 s after the last).
- Lust only once she is on a tank in phase 2.

**Answers replaced.** Decision 42 amended (a Reanimated Adherent before the
fanatics), decision 29 amended (Deformed and Reanimated picks, the push
hold). Boss doc rows: "No door stand in phase 2", "No phase 2 drag" replaced;
the pickup tank and lust rows amended. Decision 13 stays (question G1).

**Skipped.** Divine Sacrifice in turn (phase 1 and shades), Aura Mastery on
Shadow Resistance Aura for the shades: no hit to predict, Martyrdom and shades
are dodged. Curse of Torpor kicks: kicks stay on bolts,
decurse covers it. Fixed interrupters per spawn and a 3-player Frostbolt
rotation: the kick duty and the elected interrupter do the same. Death knight
range-tanking her: there is a third tank. Darnavan: no weekly quest in the
scenario. Moving her off a shade: the guide leaves it to the melee.

**Dead code removed.** None: every identifier still has a caller and every
`ldw` node fired on the newest traces; rules the guide changed were edited in
place.

**Shared code.** `ICCSeams.h`/`.cpp`: `IccEncounterHooks::frostWantsMastery`
and `IccResistFrostWantsMastery` in `ICC_RESIST_AURA`, null for every other
boss.

**`--guide` baseline** (25N `631_187`, `631_164`; 25H `631_90`, `631_89`):

| Line | 25N | 25H |
|---|---|---|
| phase 2 pickup | 1.4, 2.3 s | 8.9, 7.6 s |
| two tanks share her | n/a (2 tanks) | n/a |
| tanked at the center | 23, 13 yd | 44, 27 yd |
| add tank at the next door | n/a | 58, 47 yd |
| wave cleared before the push | 0, 0 up | 5, 13 up |
| lust in phase 2 | pass, pass | pass, none cast |
| Vampiric Might purged | 3/3, 1/1 | 4/19, 6/21 |
| Deathchill Blast kicked | none cast | 2/2, 8/10 landed |
| reanimated adds die fast | 2/2, none | 0/7, 0/5 (adherents 69, 174 s) |
| area damage held for Mind | no probe | no probe |
| no dominated player dies | 0, 0 | 3, 0 |
| Frost Resistance Aura | 0%, 0% | 0%, 100% |
| Aura Mastery on volleys | 2/2, 0/2 | none cast |

**Next window should show** every line passing in most pulls: her picked up
within 10 s and the add tank under 10% of her; median under 8 yd off the
middle; 25H the add tank under 10 yd from the wave's stand; no add up at the
break; Vampiric Might 80% purged; no Blast landing; 80% of reanimated adds
dead in 20 s; 80% of Dominate Minds inside `ldw.dmdue`; no dominated death;
Frost Resistance Aura 90% of phase 2; each Aura Mastery on a volley. 25N
stays clean.
