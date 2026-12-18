# Polish log: Lady Deathwhisper (25N, 25H)

Trace slug `lady-deathwhisper`, raids `iccn` (25n) and `icch` (25h), DC scenario
`icc-deathwhisper`: Marrowgar set done, dropped on the stairs at (-540, 2211,
57.05); DC engages her on the main tank, cutting her intro; her room's
Deathspeakers despawned; the ICC zone buff is off on normal and at 30% on every
member and pet on heroic from `72e8bfe59` (plan decision 205). Comps: 25 3
tanks, 5 healers; 10 2 tanks, 2 healers. Reader
`tools/botobs/bosses/lady_deathwhisper.py` (`--summary` runs `--barrier` (with
the push holds), `--pickup` (with the open holds), `--adds` and `--shades`
(with the freedom duty and own escapes); `--cc` the Dominate Mind CC chain and
splash stops, `--cleave` the Shadow Cleave stand, `--healers` the healer stand,
`--platform` who stays on her platform and what took them off, `--kicks` the
Frostbolt, Deathchill Bolt and Blast kicks and class interrupts wasted on
nothing kickable, `--kite` the Deformed kite, its turns onto non-tanks, tanks
left in its reach, each kill, its snare duty and the snares and stuns on it,
`--control` the fanatic stuns, side Misdirections, Hands of Salvation, cap
swaps and fanatic shares, `--guide` the video guide's tactics), tests in
`tools/botobs/tests/test_lady_deathwhisper.py`. Mechanics and decisions:
`docs/raids/icecrown-citadel/lady-deathwhisper.md`. Older rounds:
`history/lady-deathwhisper.md`.

## State

**Fight model.** Phase 1: Mana Barrier keeps her health full out of her mana
(25H 18.2M at the test runs' 1.3 scale, against 33.5M health); phase 2 starts
on the first hit at least her remaining mana and wipes all threat, the hit's
remainder giving its maker hers; on heroic she can't be taunted. She never
swings under the barrier. Berserk at 10:00. Phase 1 waves of 7 at 25: the low
door fanatic-adherent-fanatic, the high door adherent-fanatic-adherent, 1 at
the entrance on the stairs behind the raid; from 5 s, every 60 s (N) or 45 s
(H). Heroic phase 2 adds 3 from one door every 45 s, alternating. 25H Cult
Fanatic damage modifier 80.5 (25N 56.3), Deformed 241.5: a swing kills cloth
in one or two. Cult and Deformed Fanatics take stuns and slows, never roots
(immunity masks -202, -204), with stun diminishing returns. Dark Transformation
is a 2.5 s cast nobody can kick. The Deformed runs 4 yd/s against a tank's
7-8, lands swings up to 8.2 yd off while both move, tauntable; a kiting tank
builds no threat on it. Reanimated adds carry twice the 25N health at 25H and
swing for about a tenth. Every fanatic kind casts Shadow Cleave on its victim
(104 degree cone, 60 on 10N). Adherents cast Deathchill Bolt (2 s, kickable),
an Empowered one Deathchill Blast every 9-13 s; Shroud of the Occult (any
adherent, from 32-39 s, then every 27-32 s) reflects spells, so only a
physical kick (Kick, Pummel, Shield Bash) lands on a shrouded one. The core
switches an add's victim at 110% of its threat in melee reach, 130% outside.
Phase 2: every 12 s 3 shades (25H) each chase the player nearest its spawn bar
her victim, rooted 2 s, then 5.1-5.3 yd/s for 5 s, blasting only its own
victim, 20 yd round it (25N the victim only); a blasted shade is stunned 0.5 s
until its despawn. No player spell reaches a shade; it despawns without a
blast once its victim leaves its threat list after the root (Feign Death,
Vanish, Divine Shield, Ice Block, death, Dominate Mind). Frostbolt Volley's 4 s
slow is Magic. A bot mid-cast runs no triggers. Her combat reach is 6: Auto
Shot needs 13.8 yd from her. No trace records an aura on a creature. The Touch
of Insignificance swap taunt runs on normal only: heroic can't taunt her.

**Barrier.** 25N breaks at a median 2:43 (2:36-5:03 on `7f46b4b07`). 25H with
the zone buff: 3:08 on `50b75b0cb` (2:31-3:51), 3:46 on `7f46b4b07` (R20's
push hold), 3:08 on `8a026e2a0` (2:47-4:31, R21's one hold).

**What kills 25H on `8a026e2a0`:** 26 kills at 6:47-9:52, median pull 8:00;
4 wipes at her berserk, all C (icch9 21%, icch12 43%, icch15 7%, icch24 21%
left). Deaths: her melee 75 in 20 pulls (74), 28 of them within 15 s of the
break in 17 pulls; Frostbolt Volley 51 in 5 (53, mostly the berserk wipes);
Cult Fanatic melee 43 in 20 (59); Consecration 8, Death and Decay 8, Holy
Shock 7, Cult Adherent melee 5. 25N: Cult Fanatic melee 4, Wandering Plague 2,
the rest single.

**Status on `8a026e2a0`** (R21's code). 25N: A 10/10, B 10/10, C 10/10 clean,
30 kills, median 4:14: done rule met, `--guide` failing in 12 of 30 (10). 25H:
26 kills (26), clean A 8, B 5, C 5 (5/6/7), `--guide` failing in 20 of 30
(18). R22 builds decision 284 (the shroud kicker) and holds bot dealers off
her while she is on no tank after the break.

**Open failures, ranked** (`--guide` FAIL pulls on `8a026e2a0`, 30 each, per
A/B/C):

1. Her melee after the break: 28 deaths within 15 s of it in 17 25H pulls, 2-4
   in 7; 4 C berserk wipes. R22 open hold.
2. Wave cleared before the push: 25H 10 (1/3/6), 25N 1 (1/0/0). R21's one hold
   kept, question 2.
3. No dominated player dies: 25H 7 (2/4/1), 25N 7 (2/4/1). Stuck, question 1.
4. Deathchill Blast kicked: 25H 3 (0/0/3), one shrouded (icch24). R22 shroud
   kicker.
5. 25H next door's add tank 5 (0/2/3); reanimated 25H 4 (0/0/4), 25N 2 (0/2/0)
   (decision 268); shades 25H 3 (0/2/1), 25N 1.
6. Deathchill Bolts 25H 2 (0/0/2), 25N 2 (0/1/1); 25H Frost Trap 2 (1/0/1),
   pickup 1 (icch10 32.6 s), Divine Sacrifice 1; 25N takeover cooldowns 2
   (0/2/0), two tanks share her 1, Vampiric Might 1.
7. 25H Cult Fanatic melee deaths 43 in 20 pulls (59): not root-caused.
8. Held Cult Fanatics stunned a median 16.5/20/18.5% of held time at 25H,
   25/34.5/31.5% at 25N (aim a third).
9. Healers spend about half their phase 1 effective healing on non-tanks
   (generic heal engine, not this boss's code).

Every other `--guide` line passed in every pull it applied to on `8a026e2a0`,
both sizes.

**Fixes in place** (verdicts on `8a026e2a0`, FAIL A/B/C).

- R1 fanatic cap (`ldw.addcap`), R18 area retune and cap swap: Cult Fanatic
  melee 25H 43 (59), 25N 4 (8). Kept.
- R2 shade-cast hold, R11 shade cast break, R20 freedom duty and own escapes
  (262): shades 25H 3 (2), 25N 1 (0). Works.
- R2 entrance owner, Misdirection duty, R8 fewest adds (56): works. R2 door
  stands: the 25H phase 2 add tank only (5).
- R3 tank pick, R4 pickup tank, R19 13 yd reach: pickup 25H 1 (0).
- R3/R4 phase 1 ranged on her (29): heroic only.
- R5 Shadow Cleave stand, R6 melee fanatics first (42), healer stand (41): no
  failing line.
- R7 bolt kick duty, R13 class interrupt hold: Bolts 25N 2 (3), 25H 2 (0);
  Blast 25H 3 (4). R22 shroud kicker (284).
- R9 platform, Frost Trap: 25H 2 (0), 25N 0.
- R9 Deformed kite (65) to R17, decision 179, R20 snares and stuns (263), R21
  Shadowfury and Intimidation (273): kite 0 at both sizes, no Deformed kill;
  25H snare duties 45, 43 cast; on the Deformed 19 Shadowfuries, 11 Hammers of
  Justice, no Intimidation.
- R9 shade escape, Nitro (66, 114), Aura Mastery, Divine Sacrifice (99), R19
  spent-shade skip: Divine Sacrifice 25H 1 (1).
- R9 takeover cooldowns (67): 25H 0 (2), 25N 2 (1). R9 spot interrupters,
  Frostbolt rotation (100): 0.
- R11 stand walk release: works.
- R12 `attack enemy player` block, R19 splash hold, R21 splash stop: dominated
  deaths 25H 7 (5), 25N 7 (2); 211 `ldw.splashstop` (Magma Totem 191, Blade
  Flurry 20), no death to either. Stuck.
- R13 Polymorph block: works. R13 decision 152 `risen`: reanimated 25H 4 (2),
  25N 2 (0).
- R18 front stand (212), R19 side stands: stand line 0 at both sizes.
- R18 stun rotation (213), R19 combo points: stunned share 25H 16.5/20/18.5%
  (17/19/20), 25N 25/34.5/31.5% (23.5/31.5/27.5).
- R18 side Misdirection, Hand of Salvation (214), fanatic window from 60% (57),
  spare share, heal first: works, no failing line.
- R18 push, R20 attack stop, R21 one hold per pull: push 25H 10 (8), 25N 1
  (0), median break 3:08; 4 berserk wipes (question 2).
- R21 swap taunt off the add tank: two tanks share her 25N 1 (5). Works.
- R22: not run yet.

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
- R20 push wave lead, latest-wave cap, two-interval cap (`7f46b4b07`): push
  FAIL 25H 13 to 8, but holds up to 114 s moved the median break 3:08 to 3:46
  and 4 25H pulls into her berserk. Backed out in R21.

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
Reanimated Adherent (152); a shrouded Empowered Adherent draws the nearest free
rogue or warrior, which walks to it and keeps its kick for the Blast, every
difficulty (284). Nitro Boosts only where the run decides a death (114). Curse
of Torpor kicks and a death knight range tank skipped (98). Hunters Misdirect
the entrance add as it spawns (14) onto the tank holding the fewest adds (56).
Phase 1 ranged stay on her while melee kill the adds, heroic only (29). 25N
platform ranged with no add in reach hit her (148), never holding fire (170).
A change runs at every difficulty unless its mechanic is heroic only or a
window shows normal loses by it (30). Healers within 40 yd of the tanks (41,
the user's: 258). Melee kill a Reanimated Adherent, then fanatics, before
adherents in phase 1 (42); the reanimated pickup and kill orders stay as built
(268). mod-dungeon-scale keeps the mana percent on a rescale (43). Stuck rule
waived for the Deformed kite (179) while each round's fix holds for its own
cause. Done call: 25N met on every build from `e01f91cf8` to `8a026e2a0` but
`f12edcb70`; no change may cost 25N.

**Open questions.**

1. Dominated deaths are stuck (R12, R19, R21; 25H 14, 7, 5, now 7; 25N 7).
   R21's splash stop held for its cause (211 stops, no death to Blade Flurry
   or a Magma Totem); what kills now: ground effects laid before the Mind
   (mostly Consecration), channels begun before the hold (Volley, Hurricane,
   Blizzard at 25N's 0:30 Mind), Seed of Corruption, Maul. Waive the rule as
   179 did for the kite? Recommended: yes; next fix starts the area hold
   earlier by the lasting spell's length (Consecration 8 s, a channel's).
2. The push hold's back-out count (over 2 25H berserk wipes) is met: 4, all C.
   Kept: icch12 and icch15 broke at 3:09-3:10 after 13 and 4.7 s held, wiping
   at 43% and 7%; icch9 and icch24 held 45 s, and those 45 s back would still
   leave about 11-12%. The slow phase 2 decides them (R22's open hold). With a
   25 s cap the push line failed 26 of 30 (`72e8bfe59`). Keep it, backing out
   only on a wipe the hold's length decided? Recommended: yes.

## Round 22 (on `8a026e2a0`)

**Read.** `w161-lady-deathwhisper-25n-job1.md`,
`w161-lady-deathwhisper-25h-job2.md`: 30 traces each; `--guide` over all 60;
scratch scripts for each Deathchill Blast with its adherent's last shroud and
the nearest physical kicker, each break with its push hold, her victim spans
after the break with the non-tank deaths to her melee, the damage on each
dominated death, and the stunned shares.

**Deaths.** 25N: 30 kills, median 4:14, Cult Fanatic melee 4, Wandering Plague
2, the rest single. 25H: in State.

**Stop rules.** 25N meets the done rule (A 10, B 10, C 10), `--guide` fails in
12 of 30. 25H clean 8/5/5. Dominated deaths had their third pick in R21 and
still fail (25H 7, 25N 7): stuck, not picked, question 1. The push was picked
in R18 and R20 (R21 was R20's back-out): not picked.

**Verdict on R21**, per design A/B/C.

- One push hold per pull: 25H median break 3:08 (2:47-4:31), in R21's 3:05-3:15
  aim; push FAIL 2/2/4 to 1/3/6, 25N 0/0/0 to 1/0/0 (iccn13, 27.4 s held, 2
  adds up). Berserk wipes 1 to 4, all C: icch9 21% left (break 3:26 after 45 s
  held), icch12 43% (3:10, 13.2 s), icch15 7% (3:09, 4.7 s), icch24 21% (4:31,
  45 s). Its back-out count is met; kept, question 2.
- Splash stop: 211 `ldw.splashstop` notes (Magma Totem 191, Blade Flurry 20),
  no dominated death to either; dominated FAIL 25H 3/1/1 to 2/4/1, 25N 1/1/0
  to 2/4/1, to what no stop reaches (question 1).
- Swap taunt off the add tank: 25N two tanks share her 2/1/2 to 0/1/0 (iccn29,
  12% on the add tank). Works.
- Decision 273: 19 Shadowfuries and no Intimidation on the Deformed over 25H,
  11 Hammers of Justice; kite 0 at both sizes, no Deformed kill.

**Picked.**

1. Decision 284, the user's answer to R21's question 1: icch24 C lost a Blast
   cast 3.7 s after its adherent shrouded, the nearest physical kicker 15 yd
   off.
2. Her melee right after the break: 28 deaths within 15 s of it in 17 of 30
   25H pulls, 2-4 in 7 (icch3, 9, 10, 15, 18, 24, 26), three of the 4 berserk
   wipes among those 7. The break wipes all threat; the brake holds a dealer
   at 90% of the top tank's threat only while some tank has any, so nothing
   held the dealers on her while the pickup tank closed in, and she turned on
   them.

**Fixes.**

1. Shroud kicker (`Jobs/DeathwhisperInterrupts.cpp` `UpdateShroudKicks`,
   `LdwShroudKickDuty`; `State/DeathwhisperState.h` `shroudKick`;
   `Jobs/DeathwhisperTargets.cpp` `ResolveTarget`;
   `Jobs/DeathwhisperStuns.cpp`): every difficulty, each live Empowered
   Adherent with Shroud of the Occult goes to the nearest free bot rogue or
   warrior (no tank, Kick, Pummel or Shield Bash castable in its form and
   gear, no other duty, no shade near), `ldw.shroudkick`. It targets the
   adherent (`ldw.target` `shroud`, ahead of its spot), which walks it into
   reach, takes that adherent's Blast kick first and no other kick, Frostbolt
   slot or stun; kept while the adherent stays shrouded or casts the Blast.
2. Open hold (`State/DeathwhisperTick.cpp` `TrackFight`, `ldw.open`;
   `Jobs/DeathwhisperBrake.cpp` `LdwOpenHeld`; `Jobs/DeathwhisperTargets.cpp`
   `DpsPick`; `DeathwhisperDefinition.cpp` `LdwOwnsTargeting`;
   `Classes/DeathwhisperMultipliers.cpp`): phase 2, every difficulty, while she
   is on no tank and a tank lives undominated, up to `LDW_OPEN_HOLD_MS` (10 s)
   from the break or from her leaving a tank: the brake holds every bot dealer
   on her, the push stop ends swings and pets on her (`ldw.openstop`), and a
   dealer with no add to take reads `open`.
3. Reader: `--kicks` lists each Deathchill Blast with its adherent's last
   shroud, the kick and the `ldw.shroudkick` holder's yards; `--pickup` the
   `ldw.open` holds and `ldw.openstop` notes; tested.

Shared code touched: none.

**Retunes and back-outs.**

- Open hold 10 s: shorten to 5 s if 25H berserk wipes rise above 4 or the
  median 25H pull passes 8:15 (8:00); drop it if 25N loses the done rule.
  Lengthen to 15 s if her melee still kills over 14 within 15 s of the break
  with `ldw.open` ending before a tank takes her.
- One push hold kept past its back-out count (question 2); drop it if the 25H
  median break passes 3:30 or 25N loses the done rule.

**Next window should show** (A/B/C): `ldw.shroudkick` duties on shrouded
Empowered Adherents in 25H, Blast FAIL under 3 (0/0/3), no shrouded Blast lost
with a kicker on duty; `ldw.open` at each break with `ldw.openstop` notes, her
melee deaths within 15 s of the break well under 28 (17 pulls), berserk wipes
under 4, 25H clean above 8/5/5; push FAIL at most 10; 25N done rule held.

**Not picked:** push 25H 10 (5-7 adds up at the break in 9: a wave spawning
after the hold ended, or the 45 s cap); dominated deaths (stuck, question 1);
next door's add tank 25H 5; reanimated 25H 4, 25N 2 (decision 268); shades 25H
3; Bolts 25H 2, 25N 2; Frost Trap 2; 25N takeover cooldowns 2; pickup 1
(icch10 32.6 s); Vampiric Might 1; Divine Sacrifice 1; Cult Fanatic melee 43
(not root-caused); unshrouded Blasts lost to a duty dropped out of reach
(icch21, Known gaps).
