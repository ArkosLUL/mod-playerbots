# Polish log: Lady Deathwhisper (25N, 25H)

Trace slug `lady-deathwhisper`, raids `iccn` (25n) and `icch` (25h), DC scenario
`icc-deathwhisper`: Marrowgar set done, dropped on the stairs at (-540, 2211,
57.05); DC engages her on the main tank, cutting her intro; her room's
Deathspeakers despawned; the ICC zone buff is off on normal and at 30% on every
member and pet on heroic from `72e8bfe59` (plan decision 205). Comps: 25 3
tanks, 5 healers; 10 2 tanks, 2 healers. Reader
`tools/botobs/bosses/lady_deathwhisper.py` (`--summary` runs `--barrier` (with
the push holds), `--pickup`, `--adds` and `--shades` (with the freedom duty and
own escapes); `--cleave` reads the Shadow Cleave stand, `--healers` the healer
stand, `--platform` who stays on her platform and what took them off, `--kicks`
the Frostbolt and Deathchill Bolt kicks and class interrupts wasted on nothing
kickable, `--kite` the Deformed kite, its turns onto non-tanks, tanks left in
its reach, each kill, its snare duty and the snares and stuns on it,
`--control` the Cult Fanatic stuns, side Misdirections, Hands of Salvation, cap
swaps and fanatic shares, `--guide` the video guide's tactics), tests in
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
cast Deathchill Bolt (2 s, kickable); Shroud of the Occult reflects spells, so
only a physical kick lands on a shrouded one. The core switches an add's victim
at 110% of its threat in melee reach, 130% outside. Phase 2: every 12 s 3
shades (25H) each chase the player nearest its spawn bar her victim, rooted
2 s, then 5.1-5.3 yd/s for 5 s, blasting only its own victim, 20 yd round it
(25N the victim only); a blasted shade is stunned 0.5 s until its despawn. No
player spell reaches a shade; it despawns without a blast once its victim
leaves its threat list after the root (Feign Death, Vanish, Divine Shield, Ice
Block, death, Dominate Mind). Frostbolt Volley's 4 s slow is Magic. A bot
mid-cast runs no triggers. Her combat reach is 6: Auto Shot needs 13.8 yd from
her. No trace records an aura on a creature.

**Barrier.** 25N breaks at a median 2:45 (2:15-2:54 on `50b75b0cb`). 25H with
the zone buff: all 30 broke on `490b0daf0` (median 3:06) and `50b75b0cb`
(2:31-3:51, median 3:08).

**What kills 25H on `50b75b0cb`:** 28 kills at 7:02-9:39; 2 wipes, icch19 at
her berserk (10:15, 7% left), icch11 at 55%. Deaths: Cult Fanatic melee 57 in
24 pulls (43 on `490b0daf0`), her melee 33 (75), Frostbolt Volley 23 in 5
pulls (45), Consecration 9, Holy Shock 8. 25N: Cult Fanatic melee 5.

**Status on `50b75b0cb`** (R19's code). 25N: A 10/10, B 10/10, C 10/10 clean,
30 kills at 4:01-4:27: done rule met, `--guide` failing in 16 of 30 (17 on
`490b0daf0`). 25H: 28 kills (25), clean A 8, B 7, C 7 (6/7/4), `--guide`
failing in 22 of 30 (27). R20 builds decisions 262 (freedom duty, own escapes)
and 263 (Deformed snares and stuns) and the push's wave lead, cap anchor and
attack stop.

**Open failures, ranked** (`--guide` FAIL pulls on `50b75b0cb`, 30 each, per
A/B/C):

1. Wave cleared before the push: 25H 13 (5/4/4), 25N 2 (1/0/1). R20.
2. No dominated player dies: 25H 7 (2/5/0), 25N 5 (0/3/2). Areas laid before
   the Mind lands, next to root-cause.
3. 25H Cult Fanatic melee deaths 57 in 24 pulls (43 in 21): not root-caused.
4. Reanimated adds die fast: 25H 5 (1/4/0); decision 268 keeps the orders.
5. 25H: next door's add tank 4 (1/3/0), Frost Trap 3 (0/1/2), Deformed kite
   2 (1/0/1, R20 snares), Divine Sacrifice 2 (1/1/0), raid on platform, pickup,
   takeover cooldowns and shades 1 each (shades R20).
6. 25N: two tanks share her 4 (3/0/1), Deathchill Bolts 4 (0/2/2), Frostbolt
   rotation 2 (0/1/1); lust, Blast, Vampiric Might, reanimated, Aura Mastery and
   shades 1 each.
7. Held Cult Fanatics stunned a median 15/22/20% of held time at 25H, 27/27/29%
   at 25N (aim a third).
8. Healers spend about half their phase 1 effective healing on non-tanks
   (generic heal engine, not this boss's code).

Every other `--guide` line passed in every pull it applied to on
`50b75b0cb`, both sizes.

**Fixes in place** (verdicts on `50b75b0cb`, FAIL A/B/C).

- R1 fanatic cap (`ldw.addcap`), R18 area retune and cap swap: Cult Fanatic
  melee 25H 57 (43), 25N 5 (6). Kept.
- R2 shade-cast hold, R11 shade cast break: shades 25H 1, 25N 1.
- R2 entrance owner, Misdirection duty, R8 fewest adds (56): works. R2 door
  stands: the 25H phase 2 add tank only (4).
- R3 tank pick, R4 pickup tank, R19 13 yd reach: 25H pickup 1.
- R3/R4 phase 1 ranged on her (29): heroic only.
- R5 Shadow Cleave stand, R6 melee fanatics first (42), healer stand (41): no
  failing line.
- R7 bolt kick duty, R13 class interrupt hold: Bolts 25N 4 (3), 25H 0; Blast
  25N 1, 25H 0 (4).
- R9 platform, Frost Trap: platform 25H 1, Frost Trap 25H 3.
- R9 Deformed kite (65) to R17, decision 179: kite 25H 2; R20 snares and stuns
  (263).
- R9 shade escape, Nitro (66, 114), Aura Mastery, Divine Sacrifice (99), R19
  spent-shade skip: Divine Sacrifice 25H 2 (8); R20 freedom and own escapes
  (262).
- R9 takeover cooldowns (67): 25H 1. R9 spot interrupters, Frostbolt rotation
  (100): 25N 2.
- R11 stand walk release: works.
- R12 `attack enemy player` block, R19 splash hold: dominated deaths 25H 7
  (14), 25N 5 (10). Kept.
- R13 Polymorph block: works. R13 decision 152 `risen`: reanimated 25H 5 (9).
- R13 Vampiric Might reader rule: 25N 1.
- R18 front stand (212), R19 side stands: stand line 0 at both sizes.
- R18 stun rotation (213), R19 combo points: stunned share unchanged.
- R18 side Misdirection, Hand of Salvation (214), fanatic window from 60% (57),
  spare share, heal first: works, no failing line.
- R18 push: 25H 13 (13); R20 wave lead, cap anchor, attack stop.
- R20: not run yet.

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
on each held Cult Fanatic (213), the Deformed included, and ranged snare a
Deformed chasing its kiter, the hops kept (263); hunters Misdirect onto the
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
`e01f91cf8` to `50b75b0cb` but `f12edcb70`; no change may cost 25N.

**Open questions.**

1. Ranged stuns on the Deformed Fanatic: melee and tank stuns rarely reach a
   kited one (non-tank melee walk out 6 yd past its reach; Hammer of Justice
   reaches 10 yd, its kiter hops at about 11; 2 stuns on it in 30 25H pulls).
   Let Shadowfury (destruction warlock, every design) and Intimidation (beast
   mastery hunter, designs A and C) join its stun rotation? Recommended: yes,
   for the Deformed only.

## Round 20 (on `50b75b0cb`)

**Read.** `w156-lady-deathwhisper-25n-job13.md`,
`w156-lady-deathwhisper-25h-job14.md`: 30 traces each; `--guide` over all 60;
scratch scripts for the push hold's drain by time in the hold and by who was on
her, push starts against the next wave, each shade's distance to its victim
after the unroot, and the new `--barrier`, `--shades` and `--kite` views as
baselines.

**Deaths.** 25N: 30 kills, Cult Fanatic melee 5. 25H: in State.

**Stop rules.** 25N meets the done rule (A 10, B 10, C 10), `--guide` fails in
16 of 30. 25H clean 8/7/7. Nothing was picked three rounds running (the push
in R18 and R20).

**Verdict on R19**, per design A/B/C. 25H: kills 25 to 28, clean 6/7/4 to
8/7/7, berserk wipes 5 to 1. Splash hold: dominated deaths 25H 3/8/3 to 2/5/0,
25N 1/4/5 to 0/3/2: works, halved. Spent-shade skip: Divine Sacrifice 2/3/3 to
1/1/0: works. Side stands: stand line 3/0/0 to 0/0/0: works. Combo points:
stunned share 25H 15.5/20/17.5% to 14.8/21.6/19.5%, 25N 26/29/25.5% to
27.3/27.2/28.6%: no gain. Pickup reach 13 yd: pickup 1 (1). Cult Fanatic melee
deaths rose 43 to 57.

**Picked.**

1. Push (25H 13, 25N 2). In the 13 25H: 4 pushes began within about 5 s of
   the next wave (icch15, 19, 26, 27; waves at 2:22, 3:07, 3:52), which spawned
   mid-push; 3 holds ran out at the 45 s cap with the 3:07 wave alive (icch1,
   4, 8); 6 leaked. Her mana fell 0.31%/s in a hold's first 5 s, 0.15 at 5-10,
   0.09 at 10-15, then 0.03-0.06 (DoTs, spells in flight); melee swinging within
   7 yd took it to 0.36-0.47%/s against 0.12 with none, pets on her to
   0.23-0.39 (icch25 many melee, icch11 a bear on her 77% of the hold, icch21
   pets 45%). Under the hold `LdwTarget` returns none, so the targeting rule's
   predicate let dps and tank assist pick her, and nothing stopped a running
   swing or pet.
2. Decision 262: 242 of 2041 25H shades' victims (42 of 381 25N) carried the
   volley slow at the unroot; shades 25H 1, 25N 1.
3. Decision 263: Deformed kite 25H 2; on `50b75b0cb` 25H the Deformed took 62
   snares (Mind Flay 43, Frostbolt 19) and 2 stuns, none on a duty.

**Fixes.**

1. Push (`DeathwhisperTick.cpp` `TrackFight`, `DeathwhisperBrake.cpp`,
   `DeathwhisperDefinition.cpp`, `DeathwhisperMultipliers.cpp`):
   - wave lead: `CountWave` stamps each wave's start; from 5% mana the hold also
     runs while the next wave (start plus 45/60 s, up to 3 s late) is due
     before mana / `LDW_PUSH_RATE_PCT` (0.5%/s) plus `LDW_PUSH_MARGIN_MS` (2 s),
     `ldw.pushwave`;
   - cap anchor: one wave interval from the later of the hold's start and the
     latest wave's, on while the wave lead holds (review: else the hold dropped
     for a scan when the next wave spawned a moment past the interval), at most
     `LDW_PUSH_CAP_WAVES` (2) from the hold's start;
   - stop: `icc lady deathwhisper push stop` (`ACTION_RAID + 7.1`) stops a bot's
     swing, shot, wand or channel on her and sends its pets to its pick, else
     stops them (`ldw.pushstop`); the targeting rule holds through the hold;
     the brake zeroes `pet attack` on her.
2. Decision 262 (`Jobs/DeathwhisperShadeEscape.cpp`): `ldw.free`, every 100 ms,
   1.5 s timeout: Hand of Freedom, Cleanse, Dispel Magic, the victim itself
   first, then non-tanks, spell order, nearest (`ACTION_EMERGENCY + 6.5`).
   `ldw.escape` (`ACTION_EMERGENCY + 7`): a non-tank within `LDW_ESCAPE_REACH`
   9 yd of its unrooted shade casts Divine Shield, Ice Block, Feign Death or
   Vanish; the tick cancels that Ice Block once no live shade has the mage.
   Review: while rooted 1342 of 2041 25H shades on `50b75b0cb` stood within
   9 yd of their victims (247 paladins' and mages'), so Divine Shield and Ice
   Block on a rooted shade would have spent each on its first shade.
3. Decision 263: `ldw.snare` (`DeathwhisperKite.cpp`), every 200 ms, 2 s
   timeout: Concussive Shot, Curse of Exhaustion, Frost Shock, Mind Flay,
   Frostbolt, a ranged non-healer under 80% of the kiter's threat on it
   (`ACTION_RAID + 3.8`). The stun rotation (`DeathwhisperStuns.cpp`) takes a
   held Deformed, its kiter included.
4. Reader: `--barrier` push holds, `--shades` freedom and escapes, `--kite`
   snares and stuns; tested.

Shared code touched: none.

**Retunes and back-outs.**

- Wave lead (0.5%/s plus 2 s), cap anchor, two-interval cap: back out if the
  25H median break passes 3:30 (3:08), more than 2 of 30 25H pulls meet her
  berserk (1), or 25N loses the done rule.
- Escape reach 9 yd: shrink if escapes fire on more than 5% of 25H shades
  (about 100 of 2041); widen if 25H blasts stay at 8 or more.

**Next window should show** (A/B/C): push FAIL 25H under 13 (5/4/4), 25N
under 2 (1/0/1), `ldw.pushstop` notes in holds and a hold drain past 5 s under
0.1%/s; `ldw.free` duties cast, volley-slowed victims at the unroot under 242
of 2041 (25H) and 42 of 381 (25N); `ldw.escape` mostly with no blast after;
25H blasts under 8, shades FAIL at most 1; `ldw.snare` duties cast, Deformed
kite FAIL at most 2 (1/0/1); 25N done rule held.

**Not picked:** dominated deaths (areas laid before the Mind lands, about two
thirds of R19's hits); Cult Fanatic melee 43 to 57 (not root-caused);
reanimated 25H 5 (decision 268 keeps the orders); next door's add tank 4;
Frost Trap 3; 25N two tanks share her 4, Bolts 4.
