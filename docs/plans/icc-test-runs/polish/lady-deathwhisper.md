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
fanatic cap and the fresh hold, `--guide` the video guide's tactics,
`--backouts` one pull's share of the number each round 24 change is backed out
on), tests in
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
kind casts Shadow Cleave on its victim (104 degree cone, 60 on 10N), first
13.9 s or more after its first sighting, then 9.5 s or more apart; it lands with
the next swing, a median 1.1 s and up to 11 s after the cast. Adherents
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

**Barrier.** 25N breaks at a median 2:45 (2:37-3:43 on `9aed8c1b4`). 25H with
the zone buff: 3:03 and 3:08 on `9aed8c1b4` (2:28-4:31), 3:08 on `ba5375e96`,
3:46 on `7f46b4b07` (R20's hold). Her average drain from the pull is 0.44-0.67%
a second at 25H, about 0.6 on the other sizes; with adds still up after the hold
it is 1.5-3 times slower.

**What kills 25H on `9aed8c1b4`** (windows 199 and 198, 30 pulls each): 27 and
23 kills at 6:55-9:41, median pull 7:53 and 8:16; nine of the ten wipes at
9:54-10:25, round her berserk. Deaths: her melee 47 in 19 pulls and 85 in 22;
Frostbolt Volley 35 and 84; Cult Fanatic melee 47 and 65. 22 and 20 of her melee
deaths come in the first 10 s after the break, nearly all on ranged.
Non-tanks killed by Cult Fanatics no tank ever held 18 and 23, lost ones 28 and
42.

**Status.** Done on `407177dd1` (R23's code, before the upstream merge
`2b308c666`): 25N 30 kills clean, 25H 30 kills clean 10/9/8, 10N 30 clean, 10H
28 kills clean 9/9/10. On `9aed8c1b4` (same boss code) 25N 30 kills clean, 25H
clean 9/8/6 and 8/4/5: C short in both, B in one. `--guide` failing in 22 and 23
of 30 at 25H, 13 at 25N. Round 24's build has not run.

**Open failures, ranked** (`--guide` FAIL on `9aed8c1b4`, windows 199/198 of 30
at 25H):

1. Kill length: nine of ten wipes end round her berserk. Round 24 aims at it.
2. Her melee on dealers: 22/20 within 10 s of the break (round 24's 5), 19/20
   spans off a tank she was on under 6 s with 17/33 deaths. Picked R4, R22, R23.
3. Wave cleared before the push 13/11 (round 24's 4 and 11).
4. Cult Fanatics on non-tanks: never held 18/23, lost 28/42 (next round's 7).
5. No dominated player dies 6/5, 25N 5. Decision 290: next fix starts the area
   hold earlier.
6. Reanimated adds 0/8 (268), Divine Sacrifice 2/6: 19 of 28 casts had a shade
   within 12 yd of its victim.
7. Next door's add tank 3/4: in 107 of 373 waves he is still walking there, free
   of adds in all but one. Next round's 2a moves his stand.
8. Shades 3/1, Vampiric Might 2/2, takeover 1/2, Frost Trap 0/3, Blast 0/2,
   pickup 1/0; 25N Bolts 4, Frost Resistance Aura 2, two tanks, lust, Frostbolt
   rotation, Vampiric Might, Blast 1 each.
9. Healers spend about half their phase 1 effective healing on non-tanks
   (generic heal engine, not this boss's code).

**Fixes in place** (verdicts on `9aed8c1b4`, 25H FAIL windows 199/198).

- R1 fanatic cap (`ldw.addcap`), R18 area retune and cap swap, R23 fresh hold
  (`ldw.fresh`): never-held kills 47 to 18/23, Cult Fanatic melee 66 to 47/65.
  Works.
- R2 shade-cast hold, R11 shade cast break, R20 freedom duty and own escapes
  (262): 12 and 5 blasts of 2053 and 2164 shades. Works.
- No failing line: R2 entrance owner, Misdirection duty, R8 fewest adds (56);
  R5 Shadow Cleave stand, R6 melee fanatics first (42), healer stand (41); R9
  platform, Deformed kite (65) to R21 snares and stuns (179, 263, 273), Nitro
  (66, 114), Aura Mastery (99); R11 stand walk release; R13 Polymorph block,
  class interrupt hold; R18 front stand (212), R19 side stands; R18 side
  Misdirection, Hand of Salvation (214), fanatic window from 60% (57), spare
  share, heal first.
- R2 door stands, the 25H phase 2 add tank only: 3/4.
- R3 tank pick, R4 pickup tank, R19 13 yd reach: pickup 1/0.
- R3/R4 phase 1 ranged on her (29): heroic only.
- R7 bolt kick duty: Bolts 0/0, 25N 4. R9 spot interrupters, Frostbolt rotation
  (100): 0/0, 25N 1. R22 shroud kicker (284): Blast 0/2, 25N 1.
- R9 Frost Trap 0/3, Divine Sacrifice (99) 2/6, takeover cooldowns (67) 1/2,
  Vampiric Might purge 2/2.
- R12 `attack enemy player` block, R19 splash hold, R21 splash stop: dominated
  deaths 6/5 (290).
- R13 decision 152 `risen`: reanimated 0/8.
- R18 stun rotation (213), R19 combo points.
- R18 push, R20 attack stop, R21 one hold per pull (291): push 13/11.
- R21 swap taunt off the add tank: two tanks 0/0, 25N 1.
- R22 open hold, R23 5 s plus the 3 s settle (`ldw.open`): spans off a tank under
  6 s 25 to 19/20, their deaths 39 to 17/33; back-outs met on count, left as they
  are for one round (Round 24).
- R24 the study's 1, 3a, 4, 5, 6, 8, 9, 11 (431): not run yet.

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
- R20 push wave lead (it held on for a late wave; R24's rush lets go before
  one), latest-wave cap, two-interval cap (`7f46b4b07`): push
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
(268). mod-dungeon-scale keeps the mana percent on a rescale (43). The video
study's 1 to 11 with 2a, 12 not built (431); 2a, 3b, 7 and 10 go in the next
round together, a wave's group picked by who is nearest the threat stop, never
by guid. The push hold is kept until over 2 25H berserk wipes in a window are
decided by its length (291). Dominated deaths keep polishing (290). Stuck rule
waived for the Deformed kite (179) while each round's fix holds for its own
cause. Done call: every size met it on `407177dd1`; no change may cost 25N.

**Open questions.** None.

## Round 24 (on `9aed8c1b4`)

**Read.** The analyst's report on windows 198 (25H, 25N) and 199 (25H), 30
traces each; the video study's plan and phase 1 sheet, its replays `ldw-p1/r9.py`
and scratch copies of them over both windows' 60 25H pulls and 19 10-man ones;
the core's Shadow Cleave, shade and threat redirect code.

**Verdict on R23.** Fresh hold: never-held fanatics killed 18 and 23 non-tanks
(47; drop at 35 or more), works at 25H; 25N 2. Settle: spans off a tank she was
on under 6 s 19 and 20 (25; lengthen at 15 or more), their deaths 17 and 33
(39); berserk wipes 2 and 7 (over 6), push FAIL 13 and 11 (over 9). So the counts
ask for a 5 s settle and a 5 s fresh hold. Neither was changed: this round's 4,
5, 6 and 11 act on the same seconds, and two causes at once could not be told
apart. Judge both again next window by the same limits.

**Picked.** Proposals 1, 3a, 4, 5, 6, 8, 9 and 11 of
[the study](../../deathwhisper-video-study/deathwhisper-video-study.PLAN.md)
(431), all at every size and difficulty; 1 answers a heroic-only mechanic.

**Fixes.**

1. Bystanders clear a shade's victim only once the shade's root is over
   (`Jobs/DeathwhisperHazards.cpp`); its victim runs from the spawn as before.
2. 3a: ranged over 10.5 yd from her hold fire from 100% of the top tank's threat
   until under 90% (`LDW_FAR_THREAT_*`, `UpdateBrake`); melee, near ranged and
   the fanatic cap keep 90% and 80%.
3. 4: the push hold ends for the next wave (`PushBeatsNextWave` in
   `State/DeathwhisperTick.cpp`, new note `ldw.rush`). Time needed: 0.5 s plus
   her mana at 0.6 of her average drain, and 2 s spare. In the replay a plain
   average drain with 1 s spare won 2 s if adds slowed the drain, this one 7.7 s
   at 0.35, 0.5 and 0.75 of the average, with 4.1 breaks into a fresh wave
   against 7.2. In the rush ranged take her first on normal too.
4. 5: a redirect onto her tank or the pickup tank frees its hunter or rogue from
   the open hold (`LdwRedirectsOntoHerTank`), her before adds when in reach; its
   pet stays held. The tank is taken from the cast, as the core keeps it private,
   and the redirect from its aura, as Vigilance keeps `HasRedirects` true.
5. 6: melee skip an add not yet within 12 yd of a front stand or her, up to 12 s
   after its first sighting (`StillWalkingIn`).
6. 8: on the platform a bot walks back only with its target, for a healer a
   tank, out of reach or sight, or a hunter too near (`WorksFromHere`).
7. 9: bots can see the last cleave: the core calls the cast hook for every
   creature, and 850 cleaves in 30 pulls came 13.9 s or more after the first
   sighting and 9.5 s or more apart. Only a due cone moves a bot (`CleaveDue`); a
   queued cleave counts as due, as it lands up to 11 s after its cast.
8. 11: melee take adherents first in the push hold only; in the rush ranged are
   back on her, so 42's fanatics first holds.
9. Reader: `--backouts`, `ldw.rush` in `--barrier`; tested.

Shared code touched: `Shared/ICCScripts.cpp` registers the new listener
`Jobs/DeathwhisperScripts.cpp`. No new absolute place.

**Back-outs**, per 30 pulls at 25H; now = windows 199/198 (25N). Read with
`--backouts`.

| Change | Back out over | Now |
|---|---|---|
| 1 | 24 blasts, 90 bystander hits or 4 dead | 12/5, 39/4, 1/0 (0) |
| 3a | 8 deaths to her melee from 30 s after the break in kills, or ranged stopped 8% of that time | 4/5, 13.3/14.3% (2.9%) |
| 4 | 5 breaks into a wave under 10 s old, or a median break past 3:10 | 7/6, 3:04/3:09 (0, 2:45) |
| 5 | 17 deaths to her melee in the first 10 s | 22/20 (0) |
| 6 | 1.2 adds alive at the next phase 1 spawn, or tanks dying to fanatics in phase 1 in 2 pulls | 0.38/0.83, 0/0 (0) |
| 8 | ranged damage on her in phase 1 3% down, or more healer walks a pull | 15.5M/16.2M, 22/27 (8.6M, 15) |
| 9 | 13 cleave hits a pull on non-tanks in phase 1 | 9.5/11.1 (2.2) |
| 11 | 24 s median push hold | 20.6/23.5 (0) |

Any of them goes if 25N loses the done rule.

**Next window should show** at 25H: `ldw.rush` in pulls with a late last wave,
breaks into a fresh wave at most 5, median break at most 3:05; redirects in the
open hold mostly used (21 of 49 and 20 of 53, 25N 43 of 53); ranged stopped
under 8%; phase 2 yards about 5,000 down; median pull under 7:50, wipes round
her berserk under 2, clean 8 or more in every design; 25N clean 30.
