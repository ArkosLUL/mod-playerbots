# Polish log: Lady Deathwhisper (25N, 25H)

Trace slug `lady-deathwhisper`, raids `iccn` (25n) and `icch` (25h), DC scenario
`icc-deathwhisper`: Marrowgar set done, dropped on the stairs at (-540, 2211,
57.05); DC engages her on the main tank, cutting her intro; her room's
Deathspeakers despawned; the ICC zone buff is off on normal and at 30% on every
member and pet on heroic from `72e8bfe59` (plan decision 205). Comps: 25 3
tanks, 5 healers; 10 2 tanks, 2 healers. Reader
`tools/botobs/bosses/lady_deathwhisper.py` (`--summary` runs `--barrier`,
`--pickup`, `--adds` and `--shades`; `--cleave` reads the Shadow Cleave stand,
`--healers` the healer stand, `--platform` who stays on her platform and what
took them off, `--kicks` the Frostbolt and Deathchill Bolt kicks and class
interrupts wasted on nothing kickable, `--kite` the Deformed kite, its turns
onto non-tanks, tanks left in its reach and each kill, `--control` the Cult
Fanatic stuns, side Misdirections, Hands of Salvation, cap swaps and fanatic
shares, `--guide` the video guide's tactics), tests in
`tools/botobs/tests/test_lady_deathwhisper.py`. Mechanics and decisions:
`docs/raids/icecrown-citadel/lady-deathwhisper.md`. Older rounds:
`history/lady-deathwhisper.md`.

## State

**Fight model.** Phase 1: Mana Barrier keeps her health full out of her mana
(25H 18.2M at the test runs' 1.3 scale, against 33.5M health); phase 2 starts
on the first hit at least her remaining mana, wipes all threat, and on heroic
she can't be taunted. She never swings under the barrier. Berserk at 10:00.
Phase 1 waves of 7 at 25: the low door fanatic-adherent-fanatic, the high door
adherent-fanatic-adherent, 1 at the entrance on the stairs behind the raid;
from 5 s, every 60 s (N) or 45 s (H). Heroic phase 2 adds 3 from one door every
45 s, alternating. 25H Cult Fanatic damage modifier 80.5 (25N 56.3), Deformed
241.5: a swing kills cloth in one or two. Cult Fanatics are stunnable
(immunity mask -202), with stun diminishing returns. Dark Transformation is a
2.5 s cast nobody can kick. The Deformed runs 4 yd/s against a tank's 7-8,
lands swings up to 8.2 yd off while both move, tauntable; a kiting tank builds
no threat on it. Reanimated adds carry twice the 25N health at 25H. Every
fanatic kind casts Shadow Cleave on its victim (104 degree cone, 60 on 10N).
Adherents cast Deathchill Bolt (2 s, kickable); Shroud of the Occult reflects
spells, so only a physical kick lands on a shrouded one. The core switches an
add's victim at 110% of its threat in melee reach, 130% outside. Phase 2: every
12 s 3 shades (25H) each chase the player nearest its spawn bar her victim,
rooted 2 s, then 5.1-5.3 yd/s for 5 s, blasting only its own victim, 20 yd
round it (25N the victim only); a blasted shade is stunned 0.5 s until its
despawn. A bot mid-cast runs no triggers. Her combat reach is 6: Auto Shot
needs 13.8 yd from her. No trace records an aura on a creature.

**Barrier.** 25N breaks at a median 2:43 (2:31-2:58 on `490b0daf0`). 25H with
the zone buff: all 30 broke on `72e8bfe59` (median 3:38) and `490b0daf0`
(2:31-4:31, median 3:06).

**What kills 25H on `490b0daf0`:** 25 kills at 6:53-9:10; 5 wipes, all at her
berserk (10:20-10:31, 5-49% left), 4 of them design C. Deaths: her melee 75,
Frostbolt Volley 45, Cult Fanatic melee 43 in 21 pulls (178, 156, 76 on
`72e8bfe59`), Consecration 15, Holy Shock 10, Death and Decay 10. Before her
berserk dominated players killed 59, 26 dominated players died, NPCs killed 89.

**Status on `490b0daf0`** (R18's code). 25N: A 10/10, B 10/10, C 10/10 clean,
30 kills at 4:00-4:40, 0-2 deaths: done rule met, `--guide` failing in 17 of
30 (18 on `72e8bfe59`). 25H: 25 kills (16), clean A 6, B 7, C 4 (3/4/5),
`--guide` failing in 27 of 30. R19 builds the splash hold, the side stands,
combo-point stuns, the spent-shade skip and a 13 yd pickup reach.

**Open failures, ranked** (`--guide` FAIL pulls on `490b0daf0`, 30 each, per
A/B/C):

1. No dominated player dies: 25H 14 (3/8/3), 25N 10 (1/4/5). R19 (splash).
2. Wave cleared before the push: 25H 13 (5/2/6), 25N 1 (1/0/0): 7 holds ran
   to the 45 s cap, 6 leaked into the break.
3. 25H berserk: 5 wipes, 4 design C, 4 after a capped push hold; phase 2
   damage not root-caused.
4. Reanimated adds die fast: 25H 9 (3/4/2).
5. Divine Sacrifice on blasts: 25H 8 (2/3/3). R19 (spent shade), part.
6. 25H: shades 4 (1/2/1), Deathchill Blast 4 (0/2/2), phase 1 stand 3 (3/0/0,
   R19 side stands), next door's add tank 3 (0/1/2), raid on platform 2
   (0/1/1), takeover cooldowns 2 (0/2/0), pickup 1, two tanks share her 1.
7. 25N: Deathchill Bolts 3 (1/1/1), two tanks share her 3 (3/0/0), Frostbolt
   rotation 2 (0/0/2); takeover, stand, lust, Vampiric Might, push 1 each.
8. Held Cult Fanatics stunned a median 15-20% of held time at 25H, 25-29% at
   25N (aim a third). R19 (combo points).
9. Healers spend about half their phase 1 effective healing on non-tanks
   (generic heal engine, not this boss's code).

Every other `--guide` line passed in every pull it applied to on
`490b0daf0`, both sizes.

**Fixes in place** (verdicts on `490b0daf0`, FAIL A/B/C).

- R1 fanatic cap (`ldw.addcap`), R18 area retune and cap swap: Cult Fanatic
  melee 25H 43 (76), 25N 6 (9); 12-40 cap swaps a 25H pull. Kept.
- R2 shade-cast hold, R11 shade cast break: 25H shades 4, 25N 0.
- R2 entrance owner, Misdirection duty, R8 fewest adds (56): works. R2 door
  stands: the 25H phase 2 add tank only (3).
- R3 tank pick, R4 pickup tank: works (25H pickup 1).
- R3/R4 phase 1 ranged on her (29): heroic only.
- R5 Shadow Cleave stand: kept; 25H Shadow Cleave deaths 4.
- R6 melee fanatics first (42), healer stand (41): works.
- R7 bolt kick duty, R13 class interrupt hold: Bolts 25N 3 (6), 25H 0;
  Blast 25H 4 (11).
- R9 platform, Frost Trap: pass (platform 25H 2).
- R9 Deformed kite (65) to R17, decision 179: kite FAIL 0 at both sizes.
- R9 shade escape, Nitro (66, 114), Aura Mastery, Divine Sacrifice (99):
  Divine Sacrifice 25H 8 (4); R19 skips a spent shade.
- R9 takeover cooldowns (67): 25H 2, 25N 1. R9 spot interrupters, Frostbolt
  rotation (100): 25N 2, 25H 0.
- R11 stand walk release: works.
- R12 `attack enemy player` block: works as a block; dominated deaths 25N 10,
  25H 14 (splash); R19 tightens the splash hold.
- R13 Polymorph block: works. R13 decision 152 `risen`: reanimated 25H 9 (13).
- R13 Vampiric Might reader rule: 25N 1, 25H 0.
- R18 front stand (212): stand line 25H 3, 25N 1; R19 adds the side stands.
- R18 stun rotation (213): stuns land (45 of 47 on a swinging fanatic held
  its swing 3 s), stunned share short of a third; rogue and druid finishers
  failed with no combo points (R19).
- R18 side Misdirection, Hand of Salvation (214): works; 25H duties cast
  35-39 of 39-42 and 97-140 of 110-150 a design.
- R18 fanatic window from 60% (57), spare share, heal first: in place, no
  failing line; shares spread over all three tanks.
- R18 push: 25H 13 (26), her melee within 30 s of the break 26 (34). Kept.
- R19: not run yet.

**Tried and rejected.**

- Decision 29 at normal (R3, `98994c87b`): 25N gained nothing and lost 4 phase
  1 tank deaths against 0; heroic only.
- Nitro Boosts on every shade dodge (R2 to `f1cd37a61`): none left for a
  pickup; gated by decision 114.
- The R9 platform (`f094c7a60`): one ring for every class 3.3 yd behind her,
  generic movers free: flee, reach spell and torch-post clips kept bots off it.
- Decision 148's fallback, 25N platform ranged holding fire (R11,
  `f12edcb70`): the break moved from 2:59 to 7:05, 6 of 30 met her berserk;
  dropped by decision 170.
- R13 melee leave a Deformed only while a tank holds it (`852104884`,
  `347e9b710`): once on a melee no tank held it and every melee picked it.
- R18 all three phase 1 tanks on the trap spot (`490b0daf0`): replaced by the
  navprobed side stands.

**User answers in force.** Three tanks, five healers at 25, two and two at 10
(61). The video guide is the tactics source (62). The loop runs without
asking; plan questions go to the user once per window (12). Every mechanic
botched in any pull is polished until done in every pull it applies to;
polished needs the done rule and every `--guide` line passing (131). 25H pulls
carry the 30% zone buff (205). Phase 1: the raid on her platform; every tank
holds its adds between the torch posts in front of her with the fanatic cap
retuned so area damage still hits there (212), the low tank at (-626.0,
2206.0), the high at (-626.0, 2216.5), the spare on the Frost Trap spot
(-626.0, 2211.4), all navprobed (answer to r18); melee and tanks rotate stuns
on each held Cult Fanatic (213); hunters Misdirect onto the side tanks under
the barrier, one keeping it for the entrance add, and paladins Hand of
Salvation dealers held by the cap (214); the Deformed kited while casters kill
it (65), melee never on it, a tank taunting one off a non-tank (179). A tank
holding a Cult or Deformed Fanatic presses its weakest defensive from 60%, the
others from 35% (57). Agreed polish (R18): the spare's fanatic share, healers
favour the tank holding the most fanatics, a capped melee switches, the push
waits for the wave and the pickup tank. The takeover tank fires its damage
cooldowns (67). Shades outrun (66); Divine Sacrifice in turn for blasts, Aura
Mastery with Frost Resistance Aura for volleys (99); her tank dragging her off
a shade deferred (101). One fixed interrupter per adherent spot, three on her
Frostbolt with backups (100); a heroic melee spot interrupter takes an idle
spot's Reanimated Adherent (152). Nitro Boosts only where the run decides a
death (114). Curse of Torpor kicks and a death knight range tank skipped (98).
Hunters Misdirect the entrance add as it spawns (14) onto the tank holding the
fewest adds (56). Phase 1 ranged stay on her while melee kill the adds, heroic
only (29). 25N platform ranged with no add in reach hit her (148), never
holding fire (170). A change runs at every difficulty unless its mechanic is
heroic only or a window shows normal loses by it (30). Healers within 40 yd of
the tanks (41). Melee kill a Reanimated Adherent, then fanatics, before
adherents in phase 1 (42). mod-dungeon-scale keeps the mana percent on a
rescale (43). Stuck rule waived for the Deformed kite (179) while each round's
fix holds for its own cause. Done call: 25N met on every build from
`e01f91cf8` to `490b0daf0` but `f12edcb70`; no change may cost 25N.

**Open questions.** None.

## Round 19 (on `490b0daf0`)

**Read.** `w155-lady-deathwhisper-25n-job3.md`,
`w155-lady-deathwhisper-25h-job4.md`: 30 traces each; `--guide` and
`--control` over all 60; scratch scripts for damage on dominated players by
spell, casts and holds near a victim, the push hold's caps and leaks, shades
and Divine Sacrifice timing, stun casts and their action results.

**Deaths.** 25N: 30 kills, 0-2 deaths: Cult Fanatic melee 6 in 6 pulls,
Consecration 3, Starfall 3. 25H: in State.

**Stop rules.** 25N meets the done rule (A 10, B 10, C 10), `--guide` fails in
17 of 30. 25H clean 6/7/4. Nothing was picked three rounds running.

**Verdict on R18**, per design A/B/C. 25H: kills 16 to 25, clean 3/4/5 to
6/7/4, berserk wipes 14 to 5; Cult Fanatic melee 76 to 43, her melee 178 to
75. Front stand: holds, stand line 3/0/0. Stuns: cast (25H 214 of 549, 262 of
489, 310 of 629 duties; 25N 99/178, 125/191, 95/156) but held fanatics
stunned a median 15.5/20/17.5% at 25H, 26/29/25.5% at 25N. Side Misdirection
35/39, 39/40, 37/42; Salvation 97/110, 127/150, 140/148. Push: 5/2/6 (9/8/9).
Divine Sacrifice 2/3/3 (1/0/3). 25N: done rule held, dominated 1/4/5 (0/2/3).

**Picked.**

1. Dominated deaths (`IccLadyDeathwhisperMultiplier`,
   `DeathwhisperMultipliers.cpp`). Raid damage on dominated players at 25H:
   Consecration 15%, Starfall 12%, Explosive Trap 10%, Hammer of the Righteous
   9%, Magma Totem 7%, Death and Decay 5%, Living Bomb 5%. Two holes: (a) any
   Cyclone lifted the hold, though the area outlives it: within 15 yd of a
   Cycloned victim during dominations bots cast Consecration 116 times, Seed
   95, Death and Decay 69, Volley 36, Explosive Trap 22; (b) Starfall, Hammer
   of the Righteous, Avenger's Shield and Living Bomb carry no area tag: 0
   vetoes while they went off near a free victim 505 times (260, 115, 86, 44).
2. Stuns (`ReadyStun`, `DeathwhisperStuns.cpp`): the reader's stunned share
   was 0 by construction (creature auras are never traced); off the casts,
   45 of 47 stuns on a swinging fanatic held its swing 3 s. Rogue stun casts
   at 25H failed 420 times against 104 (25N 56/11), druids 152/235: Kidney
   Shot and Maim need combo points on that fanatic.
3. Divine Sacrifice (`LdwBlastCoverDue`): casts landed 283-801 ms after the
   blast (icch24, icch19, icch21), on a shade the core had stunned for its
   despawn.
4. Phase 1 stand: the r18 answer gives the side stands.

**Fixes.**

1. Splash hold: `LdwSplashVictims` (`DeathwhisperDominateMind.cpp`) returns
   each victim with its Cyclone time left; the multiplier holds a Cycloned
   victim unless the Cyclone outlasts cast time plus `AreaLastsMs` (channel,
   persistent area, summon, periodic aura) plus 0.5 s; Starfall, Hammer of the
   Righteous, Avenger's Shield and Living Bomb counted by name, Starfall's
   reach 35 yd.
2. `ReadyStun` skips a finisher with no combo points on the fanatic.
3. `LdwBlastCoverDue` and the shade hazard skip a stunned shade.
4. `LDW_FRONT_SIDE_STANDS`: `LdwDoorStand` sends `low` and `high` to the side
   stands (`ldw.door` `front low`, `front high`), the spare stays `front`;
   `LDW_PICKUP_REACH` 12 to 13 yd, as a side stand is 10.2 yd from her and a
   two-tank raid's pickup tank stands there.
5. Reader: `--control` models stuns from the casts (duration, diminishing
   returns, cut at the next swing); the stand line knows the side stands;
   tested.

Shared code touched: none.

**Next window should show** (A/B/C): `--guide` dominated deaths 25H under 14
(3/8/3), 25N under 10 (1/4/5), with Consecration, Starfall, Explosive Trap
and Hammer of the Righteous damage on dominated players down and the 25H
break not past a median of about 3:20 (25N 2:43); stand line passing at
`front low`/`front high`, Cult Fanatic melee 25H at most 43, push FAIL not
above 13; rogue and druid stun FAILED rows near 0 and the stunned share up
from 15-20% (25H) and 25-29% (25N); Divine Sacrifice under 8 (2/3/3); 25N
done rule held.

**Not picked:** 25H berserk (5 wipes, design C); the push hold's 7 caps
(slow waves) and 6 leaks (area cast from over 12 yd, DoTs, pets), next to
root-cause; reanimated 25H 9; shades and Blast 25H 4 each; next door's add
tank 3; 25N Bolts 3, two tanks share her 3; kills by dominated players (59 at
25H before the berserk), the CC chain.

**Review.** Over the 25H window's 3,730 area hits on dominated players, the
two holes account for about a fifth (casts near a Cycloned victim, the named
four). About two thirds came from areas laid before the Mind landed, outside
every hold (Consecration 604 of 764 ticks, Death and Decay 409 of 519, Magma
Totem 413 of 496), and Wandering Plague procs 342: dominated deaths may fall
less than expected above. A lasting area held for its life ahead of the due
window is next to root-cause and weigh against tank threat.
