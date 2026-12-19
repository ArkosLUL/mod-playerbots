# Polish log: Lady Deathwhisper (25N, 25H)

Trace slug `lady-deathwhisper`, raids `iccn` (25n) and `icch` (25h), DC scenario
`icc-deathwhisper`: Marrowgar set done, dropped on the stairs at (-540, 2211,
57.05); DC engages her on the main tank, cutting her intro; her room's
Deathspeakers despawned; the ICC zone buff is off on normal and at 30% on every
member and pet on heroic from `72e8bfe59` (plan decision 205). Comps: 25 3
tanks, 5 healers; 10 2 tanks, 2 healers. Reader
`tools/botobs/bosses/lady_deathwhisper.py` (`--summary` runs `--barrier` (with
the push holds), `--pickup` (with the open holds and the tank she came off),
`--adds` and `--shades` (with the freedom duty and own escapes); `--cc` the
Dominate Mind CC chain and splash stops, `--cleave` the Shadow Cleave stand,
`--healers` the healer stand, `--platform` who stays on her platform and what
took them off, `--kicks` the Frostbolt, Deathchill Bolt and Blast kicks and
class interrupts wasted on nothing kickable, `--kite` the Deformed kite, its
turns onto non-tanks, tanks left in its reach, each kill, its snare duty and the
snares and stuns on it, `--control` the fanatic stuns, side Misdirections,
Hands of Salvation, cap swaps and fanatic shares, `--brake` the brake, the
fanatic cap and the fresh hold, `--guide` the video guide's tactics), tests in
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
(H). Heroic phase 2 adds 3 from one door every 45 s, alternating. A new add
attacks a random player. 25H Cult Fanatic damage modifier 80.5 (25N 56.3),
Deformed 241.5: a swing kills cloth in one or two. Cult and Deformed Fanatics
take stuns and slows, never roots (immunity masks -202, -204), with stun
diminishing returns. Dark Transformation is a 2.5 s cast nobody can kick. The
Deformed runs 4 yd/s against a tank's 7-8, lands swings up to 8.2 yd off while
both move, tauntable; a kiting tank builds no threat on it. Reanimated adds
carry twice the 25N health at 25H and swing for about a tenth. Every fanatic
kind casts Shadow Cleave on its victim (104 degree cone, 60 on 10N). Adherents
cast Deathchill Bolt (2 s, kickable), an Empowered one Deathchill Blast every
9-13 s; Shroud of the Occult (any adherent, from 32-39 s, then every 27-32 s)
reflects spells, so only a physical kick (Kick, Pummel, Shield Bash) lands on a
shrouded one. The core switches a victim at 110% of its threat in melee reach,
130% outside. Phase 2: every 12 s 3 shades (25H) each chase the player nearest
its spawn bar her victim, rooted 2 s, then 5.1-5.3 yd/s for 5 s, blasting only
its own victim, 20 yd round it (25N the victim only); a blasted shade is
stunned 0.5 s until its despawn. No player spell reaches a shade; it despawns
without a blast once its victim leaves its threat list after the root (Feign
Death, Vanish, Divine Shield, Ice Block, death, Dominate Mind). Frostbolt
Volley's 4 s slow is Magic. A bot mid-cast runs no triggers. Her combat reach
is 6: Auto Shot needs 13.8 yd from her. No trace records an aura on a creature.
The Touch of Insignificance swap taunt runs on normal only.

**Barrier.** 25N breaks at a median 2:45 (2:06-3:01 on `ba5375e96`). 25H with
the zone buff: 3:08 on `50b75b0cb` (2:31-3:51), 3:46 on `7f46b4b07` (R20's
hold), 3:08 on `8a026e2a0` (2:47-4:31, R21's one hold) and on
`ba5375e96` (2:50-4:05).

**What kills 25H on `ba5375e96`:** 23 kills at 6:47-9:54, median pull 8:24;
6 wipes at her berserk (icch10 A 3%, icch13 A 22%, icch16 A 11%, icch12 C
65%, icch15 C 27%, icch18 C 2% left), icch1 A at 8:37 (34%). Deaths: her melee
94 in 24 pulls (75); Frostbolt Volley 90 in 14 (51; 72 after her berserk);
Cult Fanatic melee 66 in 23 (43); Necrotic Strike 15, Holy Shock 14,
Consecration 11. `--pickup`: 44 spans off a tank (46) with 59 non-tank deaths
to her melee (51): 12 from the break with 8 (19 with 12), 25 off a tank she
was on under 6 s with 39 (24 with 36). `--adds`, before the first tank death:
Cult Fanatics no tank ever held killed 47 non-tanks (25), lost ones 34 (24).

**Status on `ba5375e96`** (R22's code). 25N: A 10/10, B 10/10, C 10/10 clean,
30 kills, median 4:14: done rule met, `--guide` failing in 8 of 30 (12). 25H:
23 kills (26), clean A 4, B 5, C 3 (8/5/5), `--guide` failing in 23 of 30
(20).

**Open failures, ranked** (`--guide` FAIL pulls on `ba5375e96`, 30 each, per
A/B/C):

1. Her melee on dealers once she reaches a tank: 39 25H deaths in 25 spans off
   a tank she was on under 6 s; 6 berserk wipes (3/0/3). Picked R4, R22, R23.
2. Cult Fanatics on non-tanks no tank held yet: 47 25H deaths (25); Cult
   Fanatic melee 66 (43). R23 fresh hold.
3. Wave cleared before the push: 25H 9 (2/2/5), 25N 1. R21's one hold kept,
   question 2.
4. 25H next door's add tank 9 (2/2/5; 5): not root-caused.
5. No dominated player dies: 25H 3 (1/1/1), 25N 4 (2/1/1). Stuck, question 1.
6. 25H reanimated adds 6 (3/1/2; 4) (decision 268), shades 2, Divine
   Sacrifice 2; Deathchill Blast 25H 1, 25N 3 (0/0/3), all unshrouded (Known
   gaps); 1 each: 25H Bolts, Frost Trap, Aura Mastery, Vampiric Might,
   takeover, two tanks; 25N takeover, two tanks.
7. Held Cult Fanatics stunned a median 14.5/21/20% of held time at 25H,
   26.5/30/30% at 25N (aim a third).
8. Healers spend about half their phase 1 effective healing on non-tanks
   (generic heal engine, not this boss's code).

Every other `--guide` line passed, both sizes.

**Fixes in place** (verdicts on `ba5375e96`, FAIL A/B/C).

- R1 fanatic cap (`ldw.addcap`), R18 area retune and cap swap: Cult Fanatic
  melee 25H 66 (43), 25N 8 (4). R23 fresh hold (`ldw.fresh`): not run yet.
- R2 shade-cast hold, R11 shade cast break, R20 freedom duty and own escapes
  (262): shades 25H 2 (3), 25N 0 (1). Works.
- No failing line: R2 entrance owner, Misdirection duty, R8 fewest adds (56);
  R5 Shadow Cleave stand, R6 melee fanatics first (42), healer stand (41); R9
  spot interrupters, Frostbolt rotation (100); R11 stand walk release; R13
  Polymorph block; R18 front stand (212), R19 side stands; R18 side
  Misdirection, Hand of Salvation (214), fanatic window from 60% (57), spare
  share, heal first.
- R2 door stands: the 25H phase 2 add tank only, 9 (5).
- R3 tank pick, R4 pickup tank, R19 13 yd reach: pickup 0 (1).
- R3/R4 phase 1 ranged on her (29): heroic only.
- R7 bolt kick duty, R13 class interrupt hold: Bolts 25H 1 (2), 25N 0 (2);
  Blast 25H 1 (3), 25N 3 (0). R22 shroud kicker (284): no shrouded Blast
  landed, 34 `ldw.shroudkick` records at 25H. Works.
- R9 platform, Frost Trap: 25H 1 (2), 25N 0.
- R9 Deformed kite (65) to R17, decision 179, R20 snares and stuns (263), R21
  Shadowfury and Intimidation (273): kite 0 at both sizes.
- R9 shade escape, Nitro (66, 114), Aura Mastery, Divine Sacrifice (99), R19
  spent-shade skip: Divine Sacrifice 25H 2 (1), Aura Mastery 25H 1 (0).
- R9 takeover cooldowns (67): 25H 1 (0), 25N 1 (2). Vampiric Might purge:
  25H 1 (0), 25N 0 (1).
- R12 `attack enemy player` block, R19 splash hold, R21 splash stop: dominated
  deaths 25H 3 (7), 25N 4 (7). Stuck.
- R13 decision 152 `risen`: reanimated 25H 6 (4), 25N 0 (2).
- R18 stun rotation (213), R19 combo points: stunned share 25H 14.5/21/20%
  (16.5/20/18.5), 25N 26.5/30/30% (25/34.5/31.5).
- R18 push, R20 attack stop, R21 one hold per pull: push 25H 9 (10), 25N 1
  (1), median break 3:08; 6 berserk wipes, 2 within the hold's length
  (question 2).
- R21 swap taunt off the add tank: two tanks share her 25N 1 (1), 25H 1 (0).
  Works.
- R22 open hold 10 s (`ldw.open`): back-out met (6 berserk wipes, median pull
  8:24); R23 5 s plus the 3 s settle.

**Tried and rejected.**

- Decision 29 at normal (R3, `98994c87b`): 25N gained nothing and lost 4 phase
  1 tank deaths against 0; heroic only.
- Nitro Boosts on every shade dodge (R2 to `f1cd37a61`): none left for a
  pickup; gated by decision 114.
- The R9 platform (`f094c7a60`), one ring for every class, generic movers
  free: flee, reach spell and torch-post clips kept bots off it.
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
cause. Done call: 25N met on every build from `e01f91cf8` to `ba5375e96` but
`f12edcb70`; no change may cost 25N.

**Open questions.**

1. Dominated deaths are stuck (R12, R19, R21; 25H 14, 7, 5, 7, now 3; 25N 7,
   now 4). R21's splash stop held for its cause (no death to Blade Flurry or a
   Magma Totem); what kills now: ground effects laid before the Mind (mostly
   Consecration), channels begun before the hold (Volley, Hurricane, Blizzard
   at 25N's 0:30 Mind), Seed of Corruption, Maul. Waive the rule as 179 did
   for the kite? Recommended: yes; next fix starts the area hold earlier by
   the lasting spell's length (Consecration 8 s, a channel's).
2. The push hold's back-out count (over 2 25H berserk wipes) is met again: 4
   on `8a026e2a0`, 6 on `ba5375e96`. Two of the 6 wiped within the hold's
   length: icch10 at 3% left after 26.8 s held, icch18 at 2% after 45.1 s
   (her phase 2 fell about 0.24% a second); the other four were 11-65% short
   or held 2-3 s. The slow phase 2 decides most (R23's fixes). With a 25 s cap
   the push line failed 26 of 30 (`72e8bfe59`). Keep it, backing out only once
   the hold's length decides over 2 25H wipes in a window? Recommended: yes.

## Round 23 (on `ba5375e96`)

**Read.** `w163-lady-deathwhisper-25n-job7.md`,
`w163-lady-deathwhisper-25h-job8.md`: 30 traces each; `--guide` and
`--summary` over all 60; scratch scripts, against `8a026e2a0`'s 60, for her
victim spans off a tank and the deaths in them, her turns from a tank onto a
dealer with the victim's `ldw.brake`, the pickup tank's damage in its first
6 s, the non-tank deaths to Cult Fanatics by phase, pick and first tank hold,
the dealer deaths before her berserk by phase and blow, and each wipe's push
and open holds.

**Deaths.** 25N: 30 kills at 3:39-4:36, median 4:14; Cult Fanatic melee 8,
her melee 2, the rest single. 25H: in State.

**Stop rules.** 25N meets the done rule (A 10, B 10, C 10), `--guide` fails in
8 of 30. 25H clean 4/5/3. Dominated deaths, stuck since R21, still fail (25H
3, 25N 4): not picked, question 1. Her melee was picked in R4 and R22; this is
its third pick, so a next window still showing it makes it stuck. The push was
picked in R18 and R20 (R21 its back-out): not picked.

**Verdict on R22**, per design A/B/C.

- Open hold 10 s: `ldw.open` held at every 25H break, with `ldw.openstop`
  notes. Her spans from the break 19 to 12, her melee deaths in them 12 to 8;
  within 15 s of the break 27 (28). But 39 died in the 25 spans off a tank she
  was on under 6 s (36 in 24): she turned from a tank onto a dealer 30 times
  (25), 23 within 6 s of landing, the victim's `ldw.brake` already 1 in 17
  (DoTs, spells in flight, bursts released once a tank engaged). The pickup
  tank deals a median 1.5-2.3k a second in its first 6 s, and the hold ended
  as she landed. Berserk wipes 4 to 6 (3/0/3), median pull 8:00 to 8:24: its
  shorten back-out is met. Its lengthen back-out is not: 8 of the 27 deaths
  came while she was on no tank.
- Cult Fanatic deaths rose with it: melee 43 to 66, never-held fanatics' kills
  before the first tank death 25 to 47, dealers held off her taking fanatics
  no tank held yet.
- Shroud kicker: no shrouded Blast landed; Blast FAIL 25H 0/0/3 to 0/0/1
  (icch24, unshrouded, no kicker in reach), 25N 0/0/0 to 0/0/3 (iccn3,
  iccn12, iccn30, all unshrouded, no shroud duty near). Works; the losses are
  the Known gaps' dropped duty.
- Push hold kept: median break 3:08 (2:50-4:05), FAIL 25H 1/3/6 to 2/2/5, 25N
  1 (1); question 2.

**Picked.**

1. Her melee on dealers within seconds of landing on a tank: 39 25H deaths in
   25 spans, plus R22's back-out to 5 s.
2. Cult Fanatics killing non-tanks before any tank held them: 47 25H deaths
   (25), casters on their kill order's fanatics in phase 2 (mage 17, warlock
   16, shaman 8 of all phase 2 non-tank deaths to fanatics), melee in phase 1.
   The fanatic cap measures a dealer against the holding tank's threat, so a
   fanatic no tank holds has none: the zero-threat gap R22 found on her. A tank
   first held a Cult Fanatic a median 3.4 s after its first sighting, 90%
   within 10 s.

**Fixes.**

1. Open hold 5 s and settle (`Jobs/DeathwhisperCommon.h` `LDW_OPEN_HOLD_MS`
   5000, `LDW_OPEN_SETTLE_MS` 3000; `State/DeathwhisperState.h` `settling`,
   `tankUp`; `State/DeathwhisperTick.cpp` `TrackFight`): while a tank lives
   undominated, `ldw.open` holds up to 5 s with her on no tank and her first
   3 s on a tank she reached from no tank or the barrier.
2. Fresh hold (`LDW_FRESH_HOLD_MS` 10000; state `addsSeen` keeps first-seen
   ms, `addsHeld` filled in `Scan`; `Jobs/DeathwhisperBrake.cpp`
   `LdwFreshFanatic`; `Jobs/DeathwhisperTargets.cpp` `DpsPick`,
   `LdwSwingCapped`; `Classes/DeathwhisperMultipliers.cpp` brake multiplier):
   every difficulty, while a tank other than hers lives undominated, a damage
   dealer skips a Cult Fanatic no tank has held at a scan, for up to 10 s from
   its first sighting (`ldw.fresh`); damage aimed at it holds and a melee swing
   on it leaves, as under the cap. A hunter whose Misdirection duty is on it
   still shoots it (review fix: the hold had blocked the shot that fires the
   entrance Misdirection).
3. Reader: `--pickup` names the tank she came off with her time on it and
   counts the spans off a tank she was on under 6 s; `--brake` adds
   `ldw.fresh`; tested.

Shared code touched: none.

**Retunes and back-outs.**

- Open hold 5 s (R22's back-out). Settle 3 s: lengthen to 5 s if 25H spans off
  a tank she was on under 6 s stay at 15 or more (25); drop it if berserk wipes
  rise above 6 or the median 25H pull passes 8:24 with those spans and their
  deaths (39) not falling; drop the hold if 25N loses the done rule.
- Fresh hold 10 s: drop it if 25H non-tank deaths to never-held Cult Fanatics
  stay at 35 or more (47) or 25N loses the done rule; shorten to 5 s if
  berserk wipes rise above 6 or push FAIL above 9.
- Push hold kept (median break 3:08, under 3:30; question 2).

**Next window should show** (A/B/C): `ldw.open` 1 for 3 s after each landing
from no tank; 25H spans off a tank she was on under 6 s well under 25 and
their deaths well under 39; `ldw.fresh` holds in `--brake`; 25H never-held
Cult Fanatic deaths well under 47 and Cult Fanatic melee under 66; berserk
wipes at most 4, median 25H pull at most 8:15, clean above 4/5/3; push FAIL at
most 9; 25N done rule held.

**Not picked:** push 25H 9 (question 2); dominated deaths (stuck, question 1);
next door's add tank 25H 9 (5, not root-caused); reanimated 25H 6 (decision
268); shades 25H 2; Divine Sacrifice 2; Blast 25H 1, 25N 3 (unshrouded, Known
gaps); Bolts, Frost Trap, Aura Mastery, Vampiric Might, takeover, two tanks
share her 25H 1 each; 25N takeover, two tanks, push 1 each; Frostbolt Volley
90 (72 after her berserk).
