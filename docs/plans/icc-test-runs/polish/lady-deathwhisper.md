# Polish log: Lady Deathwhisper (25N, 25H)

Trace slug `lady-deathwhisper`, raids `iccn` (25n) and `icch` (25h), DC scenario
`icc-deathwhisper`: Marrowgar set done, dropped on the stairs at (-540, 2211,
57.05); DC engages her on the main tank, cutting her intro; her room's
Deathspeakers despawned; the ICC zone buff is off on normal and at 30% on every
member and pet on heroic from `72e8bfe59` (plan decision 205). Comps: 25 3
tanks, 5 healers; 10 2 tanks, 2 healers. Reader
`tools/botobs/bosses/lady_deathwhisper.py` (`--summary` runs `--barrier` (with
the push holds), `--pickup`, `--adds` and `--shades` (with the freedom duty and
own escapes); `--cc` the Dominate Mind CC chain and splash stops, `--cleave`
the Shadow Cleave stand, `--healers` the healer stand, `--platform` who stays
on her platform and what took them off, `--kicks` the Frostbolt and Deathchill
Bolt kicks and class interrupts wasted on nothing kickable, `--kite` the
Deformed kite, its turns onto non-tanks, tanks left in its reach, each kill,
its snare duty and the snares and stuns on it, `--control` the fanatic stuns,
side Misdirections, Hands of Salvation, cap swaps and fanatic shares, `--guide`
the video guide's tactics), tests in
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
241.5: a swing kills cloth in one or two. Cult and Deformed Fanatics take stuns
and slows, never roots (immunity masks -202, -204), with stun diminishing
returns. Dark Transformation is a 2.5 s cast nobody can kick. The
Deformed runs 4 yd/s against a tank's 7-8, lands swings up to 8.2 yd off while
both move, tauntable; a kiting tank builds no threat on it. Reanimated adds
carry twice the 25N health at 25H and swing for about a tenth. Every fanatic
kind casts Shadow Cleave on its victim (104 degree cone, 60 on 10N). Adherents
cast Deathchill Bolt (2 s, kickable), an Empowered one Deathchill Blast; Shroud
of the Occult reflects spells, so only a physical kick (Kick, Pummel, Shield
Bash) lands on a shrouded one. The core switches an add's victim at 110% of
its threat in melee reach, 130% outside. Phase 2: every 12 s 3 shades (25H)
each chase the player nearest its spawn bar her victim, rooted 2 s, then
5.1-5.3 yd/s for 5 s, blasting only its own victim, 20 yd round it (25N the
victim only); a blasted shade is stunned 0.5 s until its despawn. No player
spell reaches a shade; it despawns without a blast once its victim leaves its
threat list after the root (Feign Death, Vanish, Divine Shield, Ice Block,
death, Dominate Mind). Frostbolt Volley's 4 s slow is Magic. A bot mid-cast
runs no triggers. Her combat reach is 6: Auto Shot needs 13.8 yd from her. No
trace records an aura on a creature. The Touch of Insignificance swap taunt
runs on normal only: heroic can't taunt her.

**Barrier.** 25N breaks at a median 2:43 (2:36-5:03 on `7f46b4b07`). 25H with
the zone buff: 3:06 on `490b0daf0`, 3:08 on `50b75b0cb` (2:31-3:51), 3:46 on
`7f46b4b07` (2:56-4:51, R20's push hold).

**What kills 25H on `7f46b4b07`:** 26 kills at 6:44-10:11; 4 wipes at her
berserk (icch5 B 10%, icch12 C 28%, icch23 B 7%, icch26 B 2% left). Deaths:
her melee 74 in 19 pulls (33 on `50b75b0cb`), Cult Fanatic melee 59 in 25 (57),
Frostbolt Volley 53 in 5 (23, mostly the berserk wipes), Holy Shock 11, Death
and Decay 9, Consecration 8, Necrotic Strike 6, Shadow Cleave 5. 25N: Cult
Fanatic melee 8, her melee 2.

**Status on `7f46b4b07`** (R20's code). 25N: A 10/10, B 10/10, C 10/10 clean,
30 kills at 4:04-6:39: done rule met, `--guide` failing in 10 of 30 (16 on
`50b75b0cb`). 25H: 26 kills (28), clean A 5, B 6, C 7 (8/7/7), `--guide`
failing in 18 of 30 (22). R21 backs out R20's push wave lead and cap (its
back-out condition: 4 berserk wipes, over 2), holds once per pull, builds
decision 273 and the splash stop, and fixes the 25N swap taunt off the add
tank.

**Open failures, ranked** (`--guide` FAIL pulls on `7f46b4b07`, 30 each, per
A/B/C):

1. Wave cleared before the push: 25H 8 (2/2/4), 25N 0. R21 one hold.
2. No dominated player dies: 25H 5 (3/1/1), 25N 2 (1/1/0). R21 splash stop,
   third pick (R12, R19, R21).
3. Two tanks share her: 25N 5 (2/1/2). R21 swap off the add tank.
4. Deathchill Blast kicked: 25H 4 (1/0/3); Deathchill Bolts 25N 3 (0/1/2).
   Question 1.
5. 25H Cult Fanatic melee deaths 59 in 25 pulls (57): not root-caused.
6. 25H: next door's add tank 3 (0/2/1), takeover cooldowns 2 (0/2/0, 25N 1),
   shades 2 (2/0/0), reanimated 2 (0/1/1, decision 268), Vampiric Might 1,
   Divine Sacrifice 1.
7. Held Cult Fanatics stunned a median 17/19/20% of held time at 25H,
   23.5/31.5/27.5% at 25N (aim a third).
8. Healers spend about half their phase 1 effective healing on non-tanks
   (generic heal engine, not this boss's code).

Every other `--guide` line passed in every pull it applied to on
`7f46b4b07`, both sizes.

**Fixes in place** (verdicts on `7f46b4b07`, FAIL A/B/C).

- R1 fanatic cap (`ldw.addcap`), R18 area retune and cap swap: Cult Fanatic
  melee 25H 59 (57), 25N 8 (5). Kept.
- R2 shade-cast hold, R11 shade cast break, R20 freedom duty and own escapes
  (262): shades 25H 2 (1), 25N 0 (1); volley-slowed victims at the unroot 25H
  19 of 1983 (242 of 2041), 25N 5 of 368 (42 of 381). Works.
- R2 entrance owner, Misdirection duty, R8 fewest adds (56): works. R2 door
  stands: the 25H phase 2 add tank only (3).
- R3 tank pick, R4 pickup tank, R19 13 yd reach: pickup 0.
- R3/R4 phase 1 ranged on her (29): heroic only.
- R5 Shadow Cleave stand, R6 melee fanatics first (42), healer stand (41): no
  failing line.
- R7 bolt kick duty, R13 class interrupt hold: Bolts 25N 3 (4), 25H 0; Blast
  25H 4 (0), shrouded adherents (question 1).
- R9 platform, Frost Trap: 0 at both sizes (25H 1 and 3).
- R9 Deformed kite (65) to R17, decision 179, R20 snares and stuns (263): kite
  25H 0 (2), no Deformed kill; 25H snare duties 62, 61 cast; 18 Hammers of
  Justice on 55 Deformed (2 in 30 pulls). R21 Shadowfury and Intimidation
  (273).
- R9 shade escape, Nitro (66, 114), Aura Mastery, Divine Sacrifice (99), R19
  spent-shade skip: Divine Sacrifice 25H 1 (2).
- R9 takeover cooldowns (67): 25H 2, 25N 1. R9 spot interrupters, Frostbolt
  rotation (100): 0 (25N 2).
- R11 stand walk release: works.
- R12 `attack enemy player` block, R19 splash hold: dominated deaths 25H 5 (7),
  25N 2 (5). R21 splash stop.
- R13 Polymorph block: works. R13 decision 152 `risen`: reanimated 25H 2 (5).
- R18 front stand (212), R19 side stands: stand line 0 at both sizes.
- R18 stun rotation (213), R19 combo points: stunned share 25H 17/19/20%
  (15/22/20), 25N 23.5/31.5/27.5% (27/27/29).
- R18 side Misdirection, Hand of Salvation (214), fanatic window from 60% (57),
  spare share, heal first: works, no failing line.
- R18 push, R20 attack stop: kept. R21 one hold per pull.
- R21: not run yet.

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
- R20 push wave lead (0.5%/s plus 2 s), cap from the latest wave, two-interval
  cap (`7f46b4b07`): push FAIL 25H 13 to 8, but holds of up to 114 s moved the
  median break 3:08 to 3:46 and 4 of 30 25H pulls into her berserk. Backed out
  in R21.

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
on each held Cult Fanatic (213), the Deformed included, and ranged snare a
Deformed chasing its kiter, the hops kept (263); warlocks' Shadowfury and
hunters' Intimidation stun the Deformed too (273); hunters Misdirect onto the
side tanks under the barrier, one keeping it for the entrance add, and paladins
Hand of Salvation dealers held by the cap (214); the Deformed kited while
casters kill it (65), melee never on it, a tank taunting one off a non-tank
(179). A tank holding a Cult or Deformed Fanatic presses its weakest defensive
from 60%, the others from 35% (57, lane may tune: 258). Agreed polish (R18):
the spare's fanatic share, healers favour the tank holding the most fanatics, a
capped melee switches, the push waits for the wave and the pickup tank. The
takeover tank fires its damage cooldowns (67). Shades outrun (66); a
volley-slowed shade victim first for Hand of Freedom and Magic dispels, and the
victim's own Feign Death, Vanish, Divine Shield or Ice Block as the shade nears,
reach lane may tune (262); Divine Sacrifice in turn for blasts, Aura Mastery
with Frost Resistance Aura for volleys (99); her tank dragging her off a shade
deferred (101). One fixed interrupter per adherent spot, three on her Frostbolt
with backups (100); a heroic melee spot interrupter takes an idle spot's
Reanimated Adherent (152). Nitro Boosts only where the run decides a death
(114). Curse of Torpor kicks and a death knight range tank skipped (98).
Hunters Misdirect the entrance add as it spawns (14) onto the tank holding the
fewest adds (56). Phase 1 ranged stay on her while melee kill the adds, heroic
only (29). 25N platform ranged with no add in reach hit her (148), never
holding fire (170). A change runs at every difficulty unless its mechanic is
heroic only or a window shows normal loses by it (30). Healers within 40 yd of
the tanks (41, the user's: 258). Melee kill a Reanimated Adherent, then
fanatics, before adherents in phase 1 (42); the reanimated pickup and kill
orders stay as built (268). mod-dungeon-scale keeps the mana percent on a
rescale (43). Stuck rule waived for the Deformed kite (179) while each round's
fix holds for its own cause. Done call: 25N met on every build from
`e01f91cf8` to `7f46b4b07` but `f12edcb70`; no change may cost 25N.

**Open questions.**

1. Deathchill Blast on a shrouded Empowered Adherent: Shroud of the Occult
   reflects spells, so only Kick, Pummel or Shield Bash stop the Blast, and the
   kick duty goes only to a kicker already in reach. On `7f46b4b07` 4 25H
   pulls failed the Blast line (icch4, 12, 15, 18): the shrouded adherent
   stood at about (-630, 2227) or (-618, 2177) while every rogue and warrior
   was 21-40 yd off, so no `ldw.kick` duty went out (icch18's one Mind Freeze
   didn't stop it). Add a job: when an Empowered Adherent shrouds, the nearest
   free rogue or warrior walks to it and holds its kick for the next Blast?
   Recommended: yes, every difficulty, rogue or warrior only, the walk taking
   it off its fanatic pick until the Blast is kicked.

## Round 21 (on `7f46b4b07`)

**Read.** `w159-lady-deathwhisper-25n-job11.md`,
`w159-lady-deathwhisper-25h-job12.md`: 30 traces each; `--guide`, `--barrier`,
`--control` over all 60; scratch scripts for R18's cap with R20's stop replayed
on these traces, the damage on each dominated death, each blast victim's
escapes, the Blast and Bolt kick coverage, and her victim spans in 25N phase 2.

**Deaths.** 25N: 30 kills, Cult Fanatic melee 8, her melee 2. 25H: in State.

**Stop rules.** 25N meets the done rule (A 10, B 10, C 10), `--guide` fails in
10 of 30. 25H clean 5/6/7. The push was picked in R18 and R20 and its FAIL
fell each time (26, 13, 8); R21's change is R20's back-out, not a new pick.
Dominated deaths were picked in R12 and R19, falling 14 to 7 to 5 (25H): R21
is their third pick, so a FAIL next window makes them stuck.

**Verdict on R20**, per design A/B/C. Push: 25H FAIL 5/4/4 to 2/2/4, 25N 1/0/1
to 0/0/0, with `ldw.pushstop` notes in the holds; but the 25H median break went
3:08 to 3:46 and berserk wipes 1 to 4 (B 3, C 1): its back-out condition (over
2 wipes, past 3:30) is met, backed out below. iccn13 broke at 5:03 after 3
holds of 120.8 s: the hold restarts after each clear. Decision 262: works
(numbers in State); `ldw.escape` fired 3 times (Feign Death 1, Vanish 2); 25H
blasts 15 (1 death), 25N 0; shades 25H 2/0/0 (icch16 3 blasts, icch4 2).
Decision 263: kite 25H 1/0/1 to 0/0/0, no Deformed kill; snares 62 duties, 61
cast; stuns on the Deformed 18 Hammers of Justice in 25H, about 11 (Hammer,
Bash) in 25N.

**Picked.**

1. The push back-out. Replaying R18's 45/60 s cap with R20's stop on these
   traces, the holds end at the clear (2:54-3:06) or the cap (3:17-3:55), a
   break near 3:05-3:10; but R18 restarts the hold once the adds clear, and
   with the stop a wave spawning in the drain would hold again in about 14 of
   30 25H pulls (iccn13 shows it).
2. Dominated deaths, 25H 5, 25N 2. The killing damage per pull: Blade Flurry
   (icch1 A, icch9 C, icch25 A), Magma Totem (another shaman's in icch8 B and
   iccn26 B, the victim's own in icch9 and icch25), Consecration laid before
   the Mind (icch8, icch25, iccn26, iccn13), Wandering Plague, Explosive Trap
   (icch10 A at 0:36, iccn13 A), Revenge and Maul (iccn26), the victim's own
   fire elemental (iccn13). Blind broke on that damage in icch8. Blade Flurry
   and a running Magma Totem pass every hold: neither is a new cast.
3. Two tanks share her, 25N 5 (iccn10, 13, 20, 21, 30). `LdwSwapTaunt`
   returned early when she was on the add tank under 3 Touch stacks, and its
   takers needed 0 stacks: she stayed on the add tank 20 s in iccn20
   (2:47-3:07) and 16 s in iccn30 (3:20-3:36) with its adds still up.
4. Decision 273, the user's answer to R20's question 1.

**Fixes.**

1. Push (`State/DeathwhisperTick.cpp` `TrackFight`, `DeathwhisperState.h`,
   `Jobs/DeathwhisperCommon.h`): wave lead, `ldw.pushwave`, the wave start
   stamp, the cap anchor and the two-interval cap removed; from 5% mana with
   an add up or the pickup tank over 13 yd, one hold of at most 45/60 s from
   its start, and `pushDone` keeps it off for the rest of the pull once the
   adds clear. The push stop (`ACTION_RAID + 7.1`) and the targeting hold
   stay.
2. Splash stop (`Jobs/DeathwhisperDominateMind.cpp` `LdwSplashStopDue`,
   `LdwStopSplash`; trigger and action in `Classes/`, `ACTION_RAID + 7.15`):
   an undominated bot within 8 yd of a dominated player with at most 1 s of
   Cyclone left cancels Blade Flurry; a shaman whose own Magma Totem stands
   within 10.5 yd of one despawns it; each writes `ldw.splashstop`. The splash
   hold already keeps either from being recast near a victim or in the due
   window: the shared area list (`RaidSplash.cpp`) names both.
3. Swap taunt (`Jobs/DeathwhisperTanks.cpp` `LdwSwapTaunt`): off the add tank
   at any stack count, by a tank under 3 stacks; off a tank at 3 stacks by one
   free of stacks; off a non-tank by any; fewest stacks first, then lowest
   guid; the add tank never takes.
4. Decision 273 (`Jobs/DeathwhisperStuns.cpp`, the stun and target nodes in
   `Classes/`): Shadowfury and Intimidation join the rotation for a Deformed
   Fanatic only; a ranged non-healer may take that duty. Intimidation needs the hunter's pet in melee reach of the add, its
   24394 stun landing, and sends the pet onto it before the cast; the target
   node leaves a pet carrying Intimidation on a Deformed there, since the stun
   procs on the pet's next hit, whatever its victim. Shadowfury waits while her
   Dominate Mind is due or a victim with at most 0.5 s of Cyclone stands within
   15 yd of the add. A bot on a snare duty takes no stun duty.
5. Reader: `--barrier` prints the `ldw.pushwave` share only where written;
   `--cc` counts `ldw.splashstop`; `--control` and `--kite` credit a
   Shadowfury or Intimidation (logged without the add) to its caster's
   `ldw.stun` add, and `--control` counts a stun duty done on a Deformed too;
   tested.

Shared code touched: none.

**Retunes and back-outs.**

- One hold per pull at 45/60 s: back out to a hold after each clear if 25H push
  FAIL rises above 13 (R18's level) while the median break stays under 3:15.
  Back out the whole hold if the 25H median break passes 3:30, more than 2 of
  30 25H pulls meet her berserk, or 25N loses the done rule.
- Splash stop reach 8 yd (Blade Flurry) and 10.5 yd (Magma Totem): widen by
  2 yd if either still hits a dominated player who dies; drop it if 25H
  dominated deaths rise above 7.
- Escape reach 9 yd kept, although 25H blasts were 15 (rule: widen at 8 or
  more): 14 of the 15 blast victims had no escape spell (druid tanks 3, frost
  death knights 3, shadow priests 2, warlocks 2, two shamans, a restoration
  and a cat druid; the 15th a rogue), so a wider reach changes nothing.

**Next window should show** (A/B/C): 25H median break 3:05-3:15, at most 2
berserk wipes, push FAIL at most 13 and `ldw.push` holding once per pull;
`ldw.splashstop` notes in 25H, no dominated death to Blade Flurry or another
bot's Magma Totem, dominated FAIL under 5 (3/1/1) and 25N under 2; 25N two
tanks share her under 5 (2/1/2), aim 0; Shadowfury and Intimidation casts on
the Deformed under `ldw.stun` in `--kite`; 25N done rule held.

**Not picked:** Deathchill Blast 25H 4 and Bolts 25N 3 (no kicker in reach;
question 1); Cult Fanatic melee 59 (not root-caused); next door's add tank 3;
takeover cooldowns 3; reanimated 2 (decision 268); Vampiric Might 1; Divine
Sacrifice 1; dominated deaths to Consecration, Wandering Plague and traps laid
before the Mind (no hold reaches them).
