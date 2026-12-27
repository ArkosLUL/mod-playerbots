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
`--backouts` one pull's share of the number each change of 431 is backed out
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

**Barrier.** On `3d49bc45e` 25H with the zone buff breaks at a median 2:59, 25N
2:45 on `9aed8c1b4`; 25H 3:03 and 3:08 there, 3:46 on `7f46b4b07` (R20's hold).
Her average drain from the pull is 0.44-0.67% a second at 25H, about 0.6 on the
other sizes; with adds still up after the hold it is 1.5-3 times slower.

**What costs 25H on `3d49bc45e`** (window 223, 30 pulls): 74 deaths, 34 to her,
17 to fanatics. Her melee killed 15 non-tanks in the first 10 s after the break
(10 warlocks, 5 mages) and 10 later than 30 s after it; fanatics 12 non-tanks in
phase 2. Phase 2 is a median 219 s of a 6:38 kill (204-294): in it the raid runs
to a wave every 45 s and back, and ranged stand at the threat stop 10%.

**Status.** Every design clean in every pull on `3d49bc45e` (R24): 25H 30 clean
kills at a median 6:38, 25N 30 at 4:15. `--guide` fails a line in 17 of 30 at
25H. 10-man last on `407177dd1`: 10N 30 clean, 10H 28 kills clean 9/9/10. R25's
build has not run.

**Open failures, ranked** (`--guide` FAIL on `3d49bc45e`, of 30 at 25H):

1. Phase 2 length and her melee on dealers (R25's 2a, 3b, 10).
2. Wave cleared before the push 11 (13/11 on `9aed8c1b4`): 1 of them into a wave
   under 10 s old, so mostly adds a hold gave up on.
3. The second fanatic of a phase 2 wave: a median 6.4 s to a tank, never in 8 of
   69 waves (R25's 7).
4. No dominated player dies 5. Decision 290: next fix starts the area hold
   earlier.
5. Reanimated adds 2 (268), two tanks share her 2, shades 2, Blast 2, Bolts 1,
   the add tank's stand 1.
6. Healers spend about half their phase 1 effective healing on non-tanks
   (generic heal engine, not this boss's code).

**Fixes in place** (verdicts on `9aed8c1b4`, 25H FAIL windows 199/198, unless
named).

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
- R2 door stands, the 25H phase 2 add tank only: 3/4, 1 on `3d49bc45e`; replaced
  by R25.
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
- R24 the study's 1, 3a, 4, 5, 6, 8, 9, 11 (431): median 25H kill 8:07 to 6:38 on
  `3d49bc45e`. All work; 3a met its back-outs and stays, see Round 25.
- R25 the study's 10, 3b, 7, 2a (431): windows 225 and 231, 25H 30 kills each (27 and 28 clean), median 6:01 and
  6:07. All four stay (the plan's window 225).
- `bffe98533`, no round of its own: a hunter's Intimidation stuns the Deformed Fanatic through the pet. The check asked with the hunter
  as target, the spell takes a beast only, so it never fired. Window 247, 25H, 30 kills (29 clean), 6:06: it now goes off, never on a Deformed; one raider died to a Deformed in
  30 pulls, so no round for it.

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

- 2c in place of 2a, only a small group on each wave (replay, window 223): 208 s
  against 188 s. 4 shooters instead of 3: 190 s.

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
study's 1 to 11 with 2a, 12 not built (431); a wave's group is picked by who is
nearest the threat stop, never by guid; 10 replaces 212 from the push hold on,
2a replaces 13 in phase 2. The push hold is kept until over 2 25H berserk wipes in a window are
decided by its length (291). Dominated deaths keep polishing (290). Stuck rule
waived for the Deformed kite (179) while each round's fix holds for its own
cause. Done call: every size met it on `407177dd1`; no change may cost 25N.

**Open questions.** None.

## Round 25 (on `3d49bc45e`)

**Read.** Window 223's 30 25H traces, its 25N figures from the plan
[lady-deathwhisper-r25-build](plans/lady-deathwhisper-r25-build.md), window
199's 30 25H for comparison; the study's phase 2 replays, refitted to window 223
(add health, 100/90% stop, real phase 2 219 s, model 222 s).

**Verdict on R24.** Works in every design: 25H 30 clean kills, median 8:07 to
6:38, 25N 30 clean. No change goes.

- 1, 4, 5, 6, 9, 11: inside their limits (2 blasts, 1 break into a fresh wave,
  15 early deaths, 0.38 adds left, 9.0 cleaves, 23.6 s hold).
- 8: ranged damage on her in phase 1 is lower only because the phase is shorter:
  85.5k a second to the break against 83.8k in window 199. Stays.
- 3a: over both lines, 10 late deaths (8) and ranged stopped 10.1% (8%). It
  contributes, it is not the cause alone: the 10 come from 6 turns off a live
  tank 37-184 s after the break. In 3 or 4 of them a ranged at 90-100% of the
  tank's threat had come within about 10 yd of her, where the core turns her at
  110%, and 5 of 6 came as a wave spawned and `reach spell` walked ranged past
  her; window 199, at 90%, had 3 such turns. 3b drops exactly those dealers and
  2a ends most of the walks, so 3a stays with 3b beside it.

**Replay of 2a, asked for first.** Phase 2 at 25H: today 222 s, 3b alone 216, 2a
alone 212, 2a with 3b 188 (190 with half the splash, 194 with none; 4 shooters
190); waves cleared in 30-34 s, 0 adds at the next spawn. Over the 10 s bar, so
it is built.

**Changes**, all from the plan, in its order.

1. **10** (`Jobs/DeathwhisperPlatform.cpp`): from the push hold on, ranged stand
   on the floor, casters 26-29 yd from her place on the platform, hunters 35;
   every size and difficulty. They walk once, for the break: ranged stood a
   median 10 yd from her at it, and all 15 early deaths were ranged.
2. **3b** (`Jobs/DeathwhisperThreatDrop.cpp`, `ldw.drop`;
   `DeathwhisperSalvation.cpp`): from 90% of the tank's threat, before a
   ranged's stop at 100%, as the turns came from 90-100%. Salvation from 90% of
   the own stop, nearest first, skipping who has a drop ready.
3. **7** (`Jobs/DeathwhisperWaves.cpp`, `DeathwhisperTanks.cpp`, `ldw.taunt2`):
   a second taunt by class, the hunter's Misdirection on the other fanatic, one
   hunter keeping it for two-fanatic waves, the death knight's grip.
4. **2a** (`Jobs/DeathwhisperWaves.cpp`, `ldw.wavegroup`, `ldw.wavehelp`,
   `ldw.pack`), 25H only, the one mode with waves in phase 2. The three shooters
   walk because adherents stop 35 yd out; the add tank walks to gather and turn
   the fanatics; everybody else stands and casts. Ranged whose walk passes her
   are picked last, for the turns above. The add tank is the second bot tank, or
   another free one while that one is dead, dominated or has her, else the raid
   would run to the wave again: window 223 had fewer than three free bot tanks
   in 412 s of 6831 s of phase 2, in 23 of 30 pulls, and her on the second one in
   another 255 s. This also keeps 2a and 7 with a player as a tank.
5. Reader: `--backouts` lines for the four; `--guide` takes the new stand and
   leaves ranged off the platform out from the push hold; tested.

No shared code touched.

**New places**, map 631, z 49.5: waiting (-598, 2199.13), (-598, 2223.13);
casters (-613, 2197.13), (-613, 2225.13), (-609, 2197.13), (-609, 2225.13);
hunters (-603, 2197.13), (-603, 2225.13), (-605.5, 2192.63), (-605.5, 2229.63).
Players stood within 1.5 yd of each 850 times or more in window 223, at z
49.4-49.9. Sight from them to her at (-634.7, 2211.4, 52) past the torch posts
is not checked; without it a bot walks into sight as before.

**Back-outs**, per 30 pulls at 25H, by `--backouts`:

| Change | Back out over | Now |
|---|---|---|
| 10 | not under 15 deaths to her melee in the first 10 s, or a median push hold over 24 s | 15, 23.6 s |
| 3b | 8 deaths to her melee from 30 s after the break, or ranged stopped 8% of that time | 10, 10.1% |
| 7 | 12 non-tanks killed by fanatics in phase 2, or a median second fanatic past 6 s | 12, 6.4 s (never in 8 of 69) |
| 2a | a median phase 2 over 189 s, 5 cleave hits a pull on melee, adds left at a spawn in 5 waves, or 12 non-tanks killed by adds in phase 2 | 219 s, 0.7, 0 of 132, 12 |

Any goes if a design falls under 8 clean of 10, or a median kill passes 6:38 at
25H or 4:15 at 25N. Where window 223 is already better than the study's line,
its figure is the line.

**Next pulls should show** at 25H: phase 2 at most 189 s, kills near 6:10; 6 or
fewer early and 4 or fewer late deaths to her melee; ranged stopped about 5%;
the second fanatic on a tank by 4 s. At 25N only 10 and 3b act: phase 2 at most
96 s.
