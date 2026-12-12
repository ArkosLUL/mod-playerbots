# Polish log: Lady Deathwhisper (25N, 25H)

Trace slug `lady-deathwhisper`, raids `iccn` (25n) and `icch` (25h), DC scenario
`icc-deathwhisper`: Marrowgar set done, dropped on the stairs at (-540, 2211,
57.05); DC engages her on the main tank, cutting her intro; her room's
Deathspeakers despawned; the ICC zone buff is off. Comps: 25 3 tanks, 5 healers;
10 2 tanks, 2 healers. Reader `tools/botobs/bosses/lady_deathwhisper.py`
(`--summary` runs `--barrier`, `--pickup`, `--adds` and `--shades`; `--cleave`
reads the Shadow Cleave stand, `--healers` the healer stand, `--platform` who
stays on her platform and what took them off, `--kicks` the Frostbolt and
Deathchill Bolt kicks, `--guide` the video guide's tactics), tests in
`tools/botobs/tests/test_lady_deathwhisper.py`. Mechanics and decisions:
`docs/raids/icecrown-citadel/lady-deathwhisper.md`. Older rounds:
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
Adds open on a random player and go to healers on heal threat. Phase 2: every
12 s 3 shades (25H) each chase the player nearest its spawn bar her victim,
rooted 2 s, then 5.1-5.3 yd/s for 5 s; it blasts only on its own victim, its
first swing (71494 procs on its melee hit), 20 yd round the victim for ~23k
(25H; 25N hits the victim only); touching anyone else does nothing. A bot
mid-cast runs no triggers, so it can't dodge. Her combat reach is 6 (model
30893): Auto Shot needs 13.8 yd from her, and the generic flee moves a caster
targeting her inside 9.5 yd.

The barrier no longer breaks early: mod-dungeon-scale's local commit `1092464`
(decision 43) keeps a creature's mana percent on a rescale, in every build from
`42a171ef9`. 25N phase 1 drains to a break at 2:41-4:19 (median 2:50). 25H
needs about 5 min of phase 1: the break came in 16 of 30 on `b377e9b0b`, 13 on
`6e62e1cd2`, 20 on `f1cd37a61`, none on `f094c7a60` (4-80% mana left, median
58%).

What kills 25H on `f094c7a60`: all 30 wipe in phase 1 at 2:17-5:54 (median
3:08; 7:13 on `f1cd37a61`), 29-34 deaths: fanatic melee 530 (17.7 a pull
against 10.3), Shadow Cleave 127, adherent melee 115, Necrotic Strike 60,
Shadow Bolt 27, Death and Decay 14, Deathchill Blast 13, Deathchill Bolt 10.

**Status on `f094c7a60`.** 25N: A 9/10, B 10/10, C 10/10 clean (kills
4:34-6:46, median 5:27 against 4:22): done rule met, not polished (decision
131) while the `--guide` lines below fail. 25H: A 0/10, B 0/10, C 0/10.

**Open failures, ranked** (`--guide` FAIL pulls of 30 on `f094c7a60`, 25H then
25N, A/B/C where it matters):

1. Raid on her platform: 14 (6/2/6), 12 (4/6/2) under the reader's new rule
   (30, 30 under the old). On it: 25H ranged 85%, healers 42%; 25N 71%, 76%.
   Round 10 rebuilt it. 25H healers follow the `spare` tank, over 35 yd off
   30% of phase 1 (question 1).
2. Reanimated adds die fast: 25H 29 (9/10/10), median life 11-48 s; 25N 0.
3. Deformed Fanatic kited: 25H 21 of 24 (8/5/8), mostly on no bot tank
   (`ldw.kite` held 0 s in 6); 25N 3 of 17.
4. Deathchill Bolts kicked: 25H 19 (6/4/9), 134 of 739 bolts landed with no
   duty holder in reach; 25N 7 (0/3/4).
5. Deathchill Blast kicked: 25H 17 of 23; 25N 2 of 18.
6. No dominated player dies: 25N 12 (4/7/1); 25H 2.
7. 25N: Vampiric Might purged 7 (25H 4), shades outrun 7, takeover cooldowns
   7 of 29, tanked at the center 6, wave cleared before the push 6, two tanks
   share her 5, Frostbolt rotation 3, lust 3.
8. 25H phase 1 collapse: fanatic melee 17.7 a pull, no break; not traced yet.
9. Healers spend about half their phase 1 effective healing on non-tanks
   (generic heal engine, not this boss's code).

Pass in every pull they apply to: corners 25N (25H 28), Frost Trap, area
damage held for Mind, Aura Mastery, Frost Resistance Aura, pickup, Nitro,
Divine Sacrifice, reanimated adds 25N. 25H reached no phase 2.

**Fixes in place** (verdicts on `f094c7a60`, pass/FAIL).

- R1 fanatic threat cap (`ldw.addcap`): partial, kept; misses DoTs, splash and
  spells in flight.
- R2 shade-cast hold and no Dominate Mind duty while chased: works.
- R2 entrance owner (`ldw.entrance`), Misdirection duty (`ldw.md`): works.
  R2 door stands: the 25H phase 2 add tank only.
- R3 tank pick (`TankPick` `threat` tier): works.
- R3/R4 phase 1 ranged on her (decision 29, `DpsPick` `onBarrier`): heroic
  only.
- R4 pickup tank (`ldw.pickup`): works; 25N 30/0 (25H 15/5 on `f1cd37a61`).
- R5 Shadow Cleave stand (`ldw.cleave`): partial, kept; 25H Shadow Cleave
  deaths 97 on `f1cd37a61`, 127.
- R6 melee fanatics first under the barrier (decision 42): works.
- R6 healer stand (`ldw.heal`, decision 41): works; pulls 25H healers off the
  platform after far tanks (question 1).
- R7 Deathchill Bolt kick duty (`ldw.kick`): works where a holder is in reach.
- R8 entrance add to the tank holding the fewest adds (decision 56): works.
- Guide round lines, 25N: two tanks share her 25/5, center 24/6, lust 27/3,
  Vampiric Might 23/7 (25H 26/4), area damage held 30/0 both, Frost
  Resistance Aura 30/0, dominated deaths 18/12 (25H 28/2), push 24/6,
  Deathchill Blast 16/2 (25H 6/17), reanimated adds 26/0 (25H 1/29).
- R9 corners (decision 64): works; 25H 9/1, 9/1, 10/0, 25N 30/0.
- R9 Frost Trap (64): works, 60/0.
- R9 platform (64): failed 0/30 both; rebuilt in Round 10.
- R9 Deformed kite (65): fails at 25H 1/8, 1/5, 1/8; 25N 14/3.
- R9 shade escape, Nitro gating (66, 114): 25N shades 23/7, Nitro 27/0; 25H
  unseen.
- R9 takeover cooldowns (67): 25N 22/7.
- R9 Aura Mastery, Divine Sacrifice (99): 25N 30/0, 2/0.
- R9 spot interrupters, Frostbolt rotation (100): 25N bolts 23/7, rotation
  27/3; 25H bolts 11/19.
- R10 platform hold, hunter line, straight walk, platform picks: verdict due.

**Tried and rejected.**

- Decision 29 at normal (R3, run on `98994c87b`): 25N gained nothing (the
  early break still ended 26 of 30 phase 1s) and lost 4 phase 1 tank deaths
  against 0, 30 deaths against 16; heroic only, per the decision.
- Nitro Boosts on every shade dodge (R2 to `f1cd37a61`): 25H 266 a window,
  25N 214, none left for a pickup; gated by decision 114 in Round 9.
- The R9 platform (`f094c7a60`): one ring for every class 3.3 yd behind her,
  an 8 yd return band with the generic movers free, the walk floor-checked
  from the bot: flee, reach spell and torch-post clips kept bots off it.

**User answers in force.** Three tanks, five healers at 25, two and two at 10
(decision 61). The video guide is the tactics source (decision 62). The loop
runs without asking; plan questions go to the user once per window (decision
12). Every mechanic the bots skip or botch in any pull is polished until they
do it in every pull it applies to, passed bosses too; polished needs the done
rule and every `--guide` line passing (decision 131). Phase 1: the raid on her
platform, each side's tank bringing its adds to the platform corners, a Frost
Trap between them (decision 64, replacing 13); the Deformed Fanatic kited
while casters kill it (65); the takeover tank fires its damage cooldowns (67).
Shades: outrun, after the check that one blasts only on its victim (66);
Divine Sacrifice in turn for their blasts, Aura Mastery with Frost Resistance
Aura in turn for Frostbolt Volley (99); her tank dragging her off a shade
deferred (101). One fixed interrupter per adherent spawn spot, three players
taking turns on her Frostbolt, each with a backup (100). Nitro Boosts only
where the run decides a death (114). Curse of Torpor kicks and a death knight
range tank skipped (98). Hunters Misdirect the entrance add as it spawns
(decision 14) onto the tank holding the fewest adds (56). Phase 1 ranged stay
on her while melee kill the adds, heroic only (decision 29, with the Deformed
and Reanimated picks). A change runs at every difficulty unless its mechanic
is heroic only or a window shows normal loses by it (decision 30). Healers
within 40 yd of the tanks (41). Melee kill a Reanimated Adherent, then
fanatics, before adherents in phase 1 (42). mod-dungeon-scale keeps the mana
percent on a rescale (43, module commit `1092464`). A tank holding a Cult or
Deformed Fanatic presses its weakest defensive from 60%, the others from 35%
(57, not built yet). Done call: 25N met on `e01f91cf8`, `fbd076c73` (A 9, B
10, C 10), `0f8518b8e`, `98994c87b` (A 10, B 9, C 10), `6e1e78f04`,
`42a171ef9`, `b377e9b0b`, `6e62e1cd2`, `f1cd37a61` (30 of 30 where not given)
and `f094c7a60` (A 9, B 10, C 10); no change may cost 25N.

**Open questions.**

1. The `spare` tank's phase 1 stand at 25. It owns no side and holds the adds
   it takes where it took them: at 25H over 35 yd from the platform 30% of
   phase 1, and the healer stand (decision 41) walks the healers after it,
   off the platform decision 64 puts them on (25H healers on it 42%, ranged
   85%). Recommended: in phase 1 the spare tank brings any add it holds to the
   platform front, the Frost Trap spot (-626.0, 2211.4) between the corners,
   so every tank stays in reach of the platform. Other answer: healers stay on
   the platform and leave a tank over 35 yd to the rest.
2. 25N ranged with no add in reach of their platform spot hit her (Round 10's
   `DpsPick`), where decision 29 keeps normal ranged on the adds. On
   `f094c7a60` positions a ring spot had no add in reach at least 29% of the
   phase 1 time an add was up, mostly while a wave walks in. Recommended: keep
   it while 25N shows no earlier break or phase 1 tank deaths (decision 30;
   the push hold stops damage on her near the break with adds up). Other
   answer: at normal, hold fire until an add comes in reach.

## Round 10 (on `f094c7a60`)

**Read.** `w145-lady-deathwhisper-25n-job13.md`,
`w145-lady-deathwhisper-25h-job14.md`; `--guide` over all 60 traces under the
old and new platform rule; scratch scripts (now `--platform`) for ranged and
healer positions, the `move` behind each bot off the platform, clipped walks,
platform floor heights, tanks out of reach, bolt outcomes; her model's combat
reach, `Spell::CheckRange`.

**Deaths.** 25N: 30 kills, 0-6 deaths: fanatic melee 19 (14 pulls),
Consecration 5, her melee 3, the rest player spells. 25H: 30 wipes in phase 1,
29-34 deaths: fanatic melee 530, Shadow Cleave 127, adherent melee 115,
Necrotic Strike 60, Shadow Bolt 27, Death and Decay 14, Deathchill Blast 13,
Deathchill Bolt 10.

**Picked.** The platform: failed in all 60 pulls, every ranged and healer.

- Ring in her reach: centre (-638.0, 2211.4) (`DeathwhisperCommon.h:62` on
  `f094c7a60`), 3.3 yd behind her (-634.7, 2211.4), radius 3.5. With her
  combat reach 6, `enemy too close for spell` flees a caster on her inside
  9.5 yd (2 + 6 + 1.5), and `Spell::CheckRange` adds her melee range to Auto
  Shot's 5 yd minimum: hunters on the ring couldn't shoot her.
- Generic movers free: the walk ran only past 8 yd
  (`DeathwhisperPlatform.cpp:26`), and reach spell took 25N ranged off for
  10.6% of their phase 1 snapshots (25H 3.6%), flee 0.7-1.9%.
- Torch-post clips: the walk aimed at `EncounterHelpers::ValidateFloorPoint`
  (`DeathwhisperActions.cpp:283`), a raycast from the bot that stops at the
  posts: 4185 of 11215 25N platform walks clipped; the platform walk was the
  last move of 25N ranged off it 11.6% of their snapshots (25H 3.9%).
- Healers: the walk gives way while a tank is over 35 yd off; 25H `spare`
  30% of phase 1, `low` 22%, `high` 16% (25N 8-13%). The healer stand took
  25H healers off 19% of their snapshots, the cleave stand 14%; 63-73% of
  healer snapshots off it had a tank out of reach. Plan question 1.
- Reader: it counted from the pull start (the walk from the stairs takes about
  14 s) within 10 yd of the ring, not the floor between the pillars (z 51.5
  for x -652 to -634, y 2198-2225). From 15 s on x -625 or less: FAIL 25H 14,
  25N 12.

Bolts at 25N: 30 of 349 read `stopped, unknown`, a felhunter's Spell Lock
(19244, 19647) not counted as a kick. Counted: 25N bolts FAIL 12 to 7,
Frostbolt rotation 12 to 3. 25H: 134 of 739 landed with no holder in reach,
open.

**Fix.** Every difficulty and size; Deathwhisper files only.

- Ring centre to (-641.5, 2211.4, 51.55); hunters on a line at x -650, 3 yd
  apart by guid (y 2206.9-2215.9), 15 yd from her.
- `platform hold`: while a bot owns its spot (barrier up, platform duty, no
  shade, trap or Misdirection duty; a damage dealer with no target or one
  within 30 yd of the spot, a healer with every tank within 35 yd), only this
  boss's movers, attacks, reach heal and battle res move it; Blink and
  Disengage wait.
- The walk returns past 2.5 yd, straight to the spot, still on a
  hazard-clear path.
- `DpsPick`: a damage dealer on platform duty picks only adds within 30 yd of
  its spot (a hunter 35, its shot range) and in sight of it, outside the push
  hold, else her. Review fix: hunters had 30, so the line at x -650 had an add
  in reach 34% of 25N add-up time on `f094c7a60` positions (35 yd: 67%, the
  ring 71%).
- Reader: the platform rule above, Spell Lock as a kick, `--platform`; 4
  tests. Shared code: none.

**Next window should show** (baseline `f094c7a60`, 25H then 25N): the
platform line passing in every 25N pull and for 25H ranged (FAIL 14, 12;
`--platform` ranged 85%, 71%, healers 42%, 76%); nobody off it by `reach
spell`, `flee` or the platform walk (25N ranged 10.6%, 0.7%, 11.6% of
snapshots); adds dying no slower (25N kill median 5:27); 25N clean. 25H
healers stay tied to the far tanks until question 1 is answered.

**Previous fix verdict (Round 9)**, pass/FAIL A, B, C: corners work (25H 9/1,
9/1, 10/0; 25N 30/0); Frost Trap works (60/0); the platform failed (0/10 in
all six), rebuilt; the Deformed kite fails at 25H (1/8, 1/5, 1/8; 25N 5/2,
3/1, 6/0); shades 25N 7/3, 7/3, 9/1; Nitro 25N 27/0; takeover 25N 6/3, 8/2,
8/2; Aura Mastery 25N 30/0, Divine Sacrifice 2/0; bolts 25N 10/0, 7/3, 6/4
with Spell Lock (25H 4/6, 6/4, 1/9). 25H fell: median 7:13 to 3:08, the
break 20 of 30 to 0, fanatic melee 10.3 to 17.7 a pull; one build, no
regression call.
