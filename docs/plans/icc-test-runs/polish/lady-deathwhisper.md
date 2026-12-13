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
(25N x1200, 25H x1500 mana modifier; 25H 18.2M mana, 13.99M times the test
runs' 1.3 scale, against 33.5M health); phase 2 starts on the first hit at
least her remaining mana, wipes all threat, and on heroic she can't be taunted.
She never swings under the barrier (the core returns before
`DoMeleeAttackIfReady` while it holds). Berserk at 10:00 (core
`EVENT_BERSERK`). Phase 1 waves of 7 at 25, the same every wave: the low door
fanatic-adherent-fanatic, the high door adherent-fanatic-adherent, 1 at the
entrance at x -524 on the stairs behind the raid; from 5 s, every 60 s (N) or
45 s (H), phase-bound. Heroic phase 2 adds 3 from one door every 45 s,
alternating. 25H Cult Fanatic damage modifier 80.5 (25N 56.3), Deformed 241.5:
a swing kills cloth in one or two hits. Cult Fanatic immunity mask -202 has no
stun; stun diminishing returns apply to them. Dark Transformation is a 2.5 s
cast nobody can kick; the fanatic swings as the Deformed the moment it ends.
The Deformed runs 4 yd/s against a tank's 7-8, but lands swings up to 8.2 yd
off while both move; tauntable. A kiting tank builds no threat on it, so a bot
with threat on it passes the tank and draws it. Reanimated adds carry twice the
25N health at 25H. Every fanatic kind casts Shadow Cleave on its victim (a 104
degree cone, 60 on 10N, 8 yd plus the target's reach). Adherents cast
Deathchill Bolt (2 s, kickable); Shroud of the Occult reflects spells, so only
a physical kick lands on a shrouded one. Kickable: her Frostbolt, Deathchill
Bolt and Blast; not her Shadow Bolt. The core switches an add's victim at 110%
of its threat in melee reach, 130% outside. Phase 2: every 12 s 3 shades (25H)
each chase the player nearest its spawn bar her victim, rooted 2 s, then
5.1-5.3 yd/s for 5 s; it blasts only on its own victim, 20 yd round it for ~23k
(25H; 25N the victim only). A bot mid-cast runs no triggers. Blink and
Disengage aim off the caster's target. Her combat reach is 6: Auto Shot needs
13.8 yd from her. Reach melee and the stand walks share `MOVEMENT_COMBAT`.

The barrier no longer breaks early (mod-dungeon-scale `1092464`, decision 43).
25N breaks at a median 2:56 (2:36-3:42 on `72e8bfe59`). 25H without the zone
buff broke in 0-20 of 30 a build; with it, on `72e8bfe59`, all 30 at 3:02-4:24
(median 3:38).

What kills 25H on `72e8bfe59` (zone buff, not like-for-like with earlier
builds): 16 kills at 7:00-9:53; 14 wipes, all at her berserk (10:06-10:29, 2-49%
left). Deaths: her melee 178 (133 at berserk, 34 within 30 s of the break, 31
of them ranged, 11 between), Frostbolt Volley 156 (median 10:01), Cult Fanatic
melee 76 (27 pulls), Death and Decay 13, Consecration 9, Holy Shock 8, Necrotic
Strike 8, Shadow Cleave 5. First tank death in 15 pulls, median 10:01, 2 in
phase 1.

**Status on `72e8bfe59`** (R17's code). 25N: A 10/10, B 10/10, C 10/10 clean,
30 kills at 4:13-5:44: done rule met, `--guide` failing in 18 of 30 (19 on
`eb505e4c1`). 25H: 16 kills, clean A 3, B 4, C 5 (0 on `eb505e4c1`, no buff).
R18 builds decisions 212, 213, 214 and 57 and the agreed polish.

**Open failures, ranked** (`--guide` FAIL pulls on `72e8bfe59`, 25H then 25N,
30 each, per A/B/C):

1. Wave cleared before the push: 25H 26 (9/8/9), 25N 2 (0/1/1). R18.
2. 25H berserk: 14 wipes at 10:06-10:29, Volley 156 and her melee 133 there.
   Phase 2 damage is short; not root-caused.
3. Reanimated adds die fast: 25H 13 (6/2/5), 25N 0.
4. No dominated player dies: 25H 13 (5/5/3), 25N 5 (0/2/3). Splash, a boss doc
   known gap.
5. Deathchill Blast kicked: 25H 11 (4/2/5), 25N 0.
6. Deathchill Bolts: 25N 6 (0/6/0, all design B), 25H 5 (0/2/3).
7. 25H: add tank at the next door 6 (3/1/2), Divine Sacrifice 4 (1/0/3),
   shades 3 (1/2/0).
8. 25N: two tanks share her 5 (2/0/3); shades, lust, area damage held for Mind,
   Frostbolt rotation, takeover, Frost Resistance Aura, Vampiric Might 1 each.
9. Healers spend about half their phase 1 effective healing on non-tanks
   (generic heal engine, not this boss's code); R18's heal first answers part.

Every other `--guide` line passed in every pull it applied to on
`72e8bfe59`, both sizes.

**Fixes in place** (verdicts on `72e8bfe59`, FAIL A/B/C).

- R1 fanatic threat cap (`ldw.addcap`): partial, kept; R18 retunes its area
  hold and adds the cap swap.
- R2 shade-cast hold, R11 shade cast break: 25H shades 3, 25N 1.
- R2 entrance owner (`ldw.entrance`), Misdirection duty (`ldw.md`), R8 fewest
  adds (56): works. R2 door stands: the 25H phase 2 add tank only (6).
- R3 tank pick (`threat` tier), R4 pickup tank (`ldw.pickup`): works.
- R3/R4 phase 1 ranged on her (decision 29): heroic only.
- R5 Shadow Cleave stand (`ldw.cleave`): kept; 25H Shadow Cleave deaths 5.
- R6 melee fanatics first under the barrier (42), healer stand (41): works.
- R7 bolt kick duty (`ldw.kick`), R13 class interrupt hold: bolts 25N 6
  (0/6/0), 25H 5; Blast 25H 11.
- R9 corners (64), R11 spare front stand (143): replaced by R18's front stand
  (212). R10 platform, R9 Frost Trap: pass.
- R9 Deformed kite (65) to R17: holds (below).
- R9 shade escape, Nitro gating (66, 114), Aura Mastery, Divine Sacrifice
  (99): Divine Sacrifice 25H 4.
- R9 takeover cooldowns (67): 25N 1, 25H 0.
- R9 spot interrupters, Frostbolt rotation (100): 25N 1, 25H 0.
- R11 stand walk release, R12 hold reverted: works; 25N done rule met on every
  build since.
- R12 `attack enemy player` block: works as a block; dominated deaths 25N 5,
  25H 13 (splash, pets, procs).
- R13 Polymorph block: works. R13 decision 152 `risen`: reanimated 25H 13.
- R13 Vampiric Might reader rule: 25N 1, 25H 0.
- R15 decision 179, R16 kite spots: hold; kite spot not found 25H 4, 25N 1.
- R17 tanks dodge every Deformed they don't kite, `TankPick` skips one on a
  non-tank while the taunt cools, her phase 1 tank kites, kite spots off her
  platform, no casts while kiting: holds for its cause at both sizes; kite FAIL
  0/0/0 at both (25H 4/3/3 on `eb505e4c1`).
- R18 (Round 18): not run yet.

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

**User answers in force.** Three tanks, five healers at 25, two and two at 10
(decision 61). The video guide is the tactics source (decision 62). The loop
runs without asking; plan questions go to the user once per window (decision
12). Every mechanic the bots skip or botch in any pull is polished until they
do it in every pull it applies to; polished needs the done rule and every
`--guide` line passing (decision 131). 25H pulls carry the 30% zone buff (205).
Phase 1: the raid on her platform; every tank holds its adds between the torch
posts in front of her, at the Frost Trap spot, with the fanatic cap retuned so
area damage still hits there (212, replacing 64's corners; 143's spare stand
folds into it); melee and tanks rotate stuns on each held Cult Fanatic (213);
hunters Misdirect onto the side tanks whenever ready under the barrier, one
keeping it for the entrance add, and paladins Hand of Salvation dealers held
by the threat cap (214); the Deformed Fanatic kited while casters kill it
(65), melee never on it, non-tanks out of its reach, a tank taunting one off a
non-tank (179). A tank holding a Cult or Deformed Fanatic presses its weakest
defensive from 60%, the others from 35% (57, built R18). Agreed polish (R18):
the spare takes a fanatic share, healers favour the tank holding the most
fanatics, a capped melee switches to an uncapped add, the push waits for the
wave and the pickup tank. The takeover tank fires its damage cooldowns (67).
Shades outrun (66); Divine Sacrifice in turn for blasts, Aura Mastery with
Frost Resistance Aura in turn for volleys (99); her tank dragging her off a
shade deferred (101). One fixed interrupter per adherent spawn spot, three on
her Frostbolt with backups (100); on heroic a melee spot interrupter leaves an
idle spot adherent for a Reanimated Adherent (152). Nitro Boosts only where
the run decides a death (114). Curse of Torpor kicks and a death knight range
tank skipped (98). Hunters Misdirect the entrance add as it spawns (14) onto
the tank holding the fewest adds (56). Phase 1 ranged stay on her while melee
kill the adds, heroic only (29). 25N platform ranged with no add in reach hit
her (148), never holding fire (170). A change runs at every difficulty unless
its mechanic is heroic only or a window shows normal loses by it (30). Healers
within 40 yd of the tanks (41). Melee kill a Reanimated Adherent, then
fanatics, before adherents in phase 1 (42). mod-dungeon-scale keeps the mana
percent on a rescale (43). Stuck rule waived for the Deformed kite (179) while
each round's fix holds for its own cause. Done call: 25N met on every build
from `e01f91cf8` to `72e8bfe59` but `f12edcb70`; no change may cost 25N.

**Open questions.**

- (r18) Side stands between the posts, pending navprobe: the low tank at
  (-626.0, 2206.0) and the high at (-626.0, 2216.5), the spare on the Frost
  Trap spot (-626.0, 2211.4), the posts near (-625.0, 2201.7) and (-625.0,
  2221.1). Recommendation: navprobe both points (floor, sight to her and to the
  platform ring) and use them if clear, so three tanks' fanatics don't cleave
  into one pile; until then all three share the trap spot.

## Round 18 (on `72e8bfe59`)

**Read.** `w154-lady-deathwhisper-25n-job13.md`,
`w154-lady-deathwhisper-25h-job14.md`: 30 traces each; `--guide`, `--kite`,
`--defensives`, `--brake` over all 60; scratch scripts for the push hold
(adds up at its start, at the cap, until the wave died), capped melee swing
spans and their `act` rows, her melee deaths by time from the break, breaks
and first tank deaths, and stuns on held Cult Fanatics (now `--control`).

**Deaths.** 25N: 30 kills, Cult Fanatic melee 9 in 8 pulls. 25H: in State.

**Stop rules.** 25N meets the done rule (A 10, B 10, C 10), `--guide` fails in
18 of 30. The Deformed kite runs under decision 179 and R17 held for its
cause; nothing else was picked three rounds running.

**Verdict on R17** (first window; 25H now with the zone buff, so its pull
outcomes are not like-for-like, but these figures count per Deformed: 132 at
25H, 42 at 25N). Holds for its cause at both sizes. 25H: kite FAIL 0 (A 0, B
0, C 0; 4/3/3 before); Deformed kills 0 before and 0 after the first tank
death (14 in 10 pulls); a tank within 9 yd of one on another unit 9 times in 7
pulls (95 in 26); spans on a tank not holding `ldw.kite` 0 (41); platform
hops 12 of 338 (100 of 471); casts while kiting 2 (5); charges 0; on a
non-tank 25 times, back on a tank in 22; kite spot not found 4. 25N: FAIL 0;
within 9 yd 9 in 4 pulls (14 in 9); not holding 1; hops 1 of 63 (25 of 71);
casts while kiting 1; on a non-tank 12, back in 11; spot not found 1.

**Picked.** The user's decisions 212, 213, 214 and the never-built 57, with
the agreed polish, each against what the traces show:

1. Push (decision 62, `TrackFight` in `DeathwhisperTick.cpp`): 25H FAIL 26.
   The hold began with 1-10 adds up (median about 7); its 25 s cap ran out
   with 4-10 still up in most pulls; the wave died a median 48 s after the
   hold began (5-113 s, within 45 s in 13 of 30), and her melee killed 34
   within 30 s of the break, 31 of them ranged, before the pickup tank
   arrived.
2. Capped melee kept swinging: the cap moves only the resolver's pick, and an
   auto attack already running stays on (boss doc known gap). In 36 of 156
   cap spans over the first 8 25H pulls the melee kept its swing on the
   capped fanatic 3 s or more, its `icc lady deathwhisper target` rows FAILED.
3. Fanatics never stunned: 0 stuns on held Cult Fanatics over 19,881 s held
   at 25H (4,446 s at 25N); Cult Fanatic melee killed 76 at 25H.
4. Decision 57: `IncomingFor` (`DeathwhisperDefensives.cpp`) opened windows
   only for a Deformed in melee, a Frostbolt and 35%.
5. Mana: the log's 6.4M was wrong; 25H holds 18.2M (13.99M x 1.3).

**Fixes.**

1. Front stand (212): `LdwDoorStand` sends all three phase 1 tanks to
   `LDW_FROST_TRAP_SPOT` (`ldw.door` `front`); the corners stay only as kite
   anchors (`LDW_KITE_ANCHORS`, the spare taking the nearer).
2. Area cap (212): `LdwCappedAddNear` holds area damage from 100% of the
   tank's threat in the fanatic's melee reach, 120% outside.
3. Stun rotation (213): `DeathwhisperStuns.{h,cpp}`, `ldw.stun`, node at
   `ACTION_RAID + 3.9`.
4. Side Misdirection (214): `UpdateSideMisdirects` in `DeathwhisperTanks.cpp`,
   `ldw.mdside`, `ldw.target` `misdirect`; at 25 the lowest-guid hunter stays
   the entrance reserve.
5. Hand of Salvation (214): `DeathwhisperSalvation.{h,cpp}`, `ldw.salv`,
   `ACTION_RAID + 4.4`.
6. Fanatic window from 60% (57) in `IncomingFor`, with the human tank call.
7. Spare share: `LdwUpdateFanaticShare`, `ldw.share`, read by `TankPick`.
8. Heal first: `LdwHealFirst` (`DeathwhisperHealers.cpp`), `ACTION_RAID + 3.2`.
9. Cap swap: `IccLadyDeathwhisperCapSwapAction`, `ACTION_RAID + 7.2`,
   `ldw.capswap`.
10. Push: holds while an add is up or `LdwPickupCandidate` stands over 12 yd
    from her, capped at one wave interval (45 s heroic, 60 s normal).
11. Reader: `--control`; the corner guide line reads the phase 1 stand; `held
    until` names `ldw.role`; tested.

Shared code touched: none, all in the boss folder and its reader.

**Review.** The pickup reach went from 10 to 12 yd: the front stand is 8.7 yd
from her and a tank counts as arrived 2 yd off it (one `72e8bfe59` 25H spare
idled at 9.7 yd), so 10 could hold the push to its cap with no add up. A
Deformed in melee keeps the physical-only defensives under 60% (the fanatic
window had let Anti-Magic Shell go first against it). Hand of Salvation also
goes to a player's capped dealer.

**Next window should show** (per composition A/B/C): `--control` held Cult
Fanatics stunned a third or more of their held time (0%) with most stun duties
cast; side Misdirection duties cast and entrance adds still Misdirected
(`--adds`); Hands of Salvation landing on capped dealers; `ldw.capswap` swaps
where 36 of 156 spans held; Cult Fanatic melee deaths 25H well under 76
(25N under 9); `--guide` stand line passing at the front stand, Frost Trap
still passing; push FAIL 25H well under 26 and her melee deaths within 30 s of
the break under 34, with the 25H break not past a median of about 4:10 and
berserk wipes not above 14; area damage held for Mind and dominated deaths not
worse from the retuned cap; R17's kite figures held with the stack in front of
her (platform hops near 12 of 338); 25N done rule met with the break near
2:56.

**Not picked**, not root-caused this round: 25H berserk (14 wipes, phase 2
damage); reanimated 25H 13; dominated 25H 13, 25N 5 (splash); Blast 25H 11;
Bolts 25N 6 (all design B); two tanks share her 25N 5.
