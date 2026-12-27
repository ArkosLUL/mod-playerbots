# Polish log: The Lich King (25N, 25H)

Trace slug `the-lich-king`, raids `iccn` (25n) and `icch` (25h), DC scenario
`icc-lich-king`: every earlier boss set done, dropped at the core's Frozen
Throne landing point (529.3, -2124.49, 840.86), a gameobject floor navprobe
can't see; DC picks Tirion's gossip, his intro (about 60 s) replays every pull
and ends with the Lich King attacking; Tirion respawns 20 s after a wipe; the
ICC zone buff is off at 25n, 30% at 25h (decision 205). Comps: 25 2 tanks, 5
healers; 10 2 tanks, 2 healers.
Reader `tools/botobs/bosses/the_lich_king.py` (sections in its docstring;
`--summary` prints `--shamblings`, `--shockwave`, `--spirits`, `--shriek`
and `--infest`; `--guide` judges the guides' tactics and the user's by plan
decision number; `--ahead` lists 413's and 414's casts, spikes and saves; `--aims`
measures 402, 403, 410, 413, 414, 416, 423, 433, 445, 447, 463, 465 and rounds 48 to 61, then what the heals ahead cost (424); `--window
<report>` sums both over a window),
tests in `tools/botobs/tests/test_the_lich_king.py`.
Mechanics and decisions: `docs/raids/icecrown-citadel/the-lich-king.md`.
Older rounds: `history/the-lich-king.md`.

## State

**Done rule:** 8 of 10 clean kills (at most 5 deaths) per roster design at 25n
and at 25h on one build, then the 10n and 10h checks. No done call yet.

**Polishing** (decision 287): the stuck rule is waived (decision 177's form: rounds go on while each fix
holds for its own cause) for `winter adds`, `308 plague`, `add tank` and `enrage`, and 323's per-difficulty
back-out (332); 405 and 409g have none. Newest results: 30 pulls a size on
`cae373483` (round 58) and 30 at 25h on `cd3671c36` (with 461): no kill, median end 47.0%, best 39%. 59 to 61 have no pulls yet.

**Fight model** (builds `71cd04ca2` to `aeb1f818d`):

- He chases once his victim is past 8.3 yd and stops 7.5 yd from it, at about 12 yd/s; nearer, he stays.
- His swings land 0.21 a second on a tank facing him, 0.36 on one with its back to him; at 25h a median 41-47k, p90 56-63k, 1.7-1.9 s
  apart, in phase two 38k and up to 65k, 0.94 s apart with Soul Reaper's haste, whose delayed hit is 44k, up to 84k.
- Phase one (386, 447): three groups, each stepping for itself. Shamblings spawn in a 15 yd disc 15 yd in front of him,
  summoned at about 0:16, 1:16, 2:16, 3:16, out 5 s later; heal threat sends an
  untaunted one to a healer.
- 25h draws a median 9 Shadow Traps before the first winter, at 3:05; 25n has
  none and gets there at 2:19.
- His 70% phase change waits while he casts (the 1 s Shambling summon, the
  ghoul channel). 75-70% takes a median 24.5 s at 25n, 40 s at 25h. At 70% he
  walks to C and casts the winter 2.5 s later; its aura reaches 45 yd, the
  south edge 46 yd at 165-195°.
- Health: him 79.3M (25n) and 134.1M (25h), a Shambling 5.2M and 7.8M, an Ice
  Sphere 26k and 78k.
- Necrotic Plague: 15 s, a tick every 5 s (100k at 25n, 150k at 25h a
  stack), the first 5 s after landing. A removal jumps it with its stacks
  to the nearest unit in reach: a player 10 yd 3D, an add 10 yd from its
  combat reach in 2D, measured at the removal.
- A stun cancels a Shambling's 1 s Enrage cast. Enraged it hits for 85-95k for 5 s, else 20-30k (25h).
- Winters: Pain and Suffering is a strip 7 yd to each side of the line from him
  through a random target, every 1.25-2.25 s, hitting a median 5-6. Ice Spheres walk to a random player from
  10 yd round him at about 3 yd/s, first shot at a median 5 s before one bursts.
  A Raging Spirit every 20 s, rooted 3 s; its first Soul Shriek
  (17 yd, ±52°, ±30° at 10n, from the spirit at its victim) comes 12-15 s after
  it appears. A spirit stops 5 yd from its tank, a Shambling 3.
- Soul Reaper comes 7-12 s after a heroic Frostmourne return. A taker past 30 yd
  never taunts; Hand of Reckoning and Taunt can miss, with no fallback, and
  Soul Shriek's silence blocks the first.
- The floor: a walk to a target with no floor under it leads down; a bot standing or on a walk laid before stays up. The ring falls at each Quake (floor to 46-50 yd left). The second winter's cast takes the whole floor for 1.5 s.
- Vile Spirits come 20 s after the second Quake, then every 30 s, landing 15 s later; a Soul Reaper 40 s after it,
  then every 30.5 s, so one falls in nearly every landing.
- Phase three at 25n starts at a median 8:19 with 39% left. Harvest Soul comes 14 s after the second Quake, then every 75 s, so the second and fourth 7-9 s after a Vile
  Spirits cast: six ticks of 11.6k on 27k health, then up to 60 s inside. A lost one
  triples his swings for 15 s, 47k to 154k on a tank's 61k: 15.8 deaths a minute, else 2.0, 3.3 with one tank.
- Inside the sword: the warden has 252k, Terenas 315k, healing himself 5k a second. Soul Rip is an 8 s channel, 180k in all,
  first at 12-15 s, then 23-27 s later; dealers win at 35-50 s, priests at a median 55 of the 60. A dealer with a stop
  wins 43 of 43, one without 2 of 11.
- A Vile Spirits wave costs the raid 175k damage, 73k of it the soaker's; a spirit has 260k health, a wave 2.6M. The first is
  there 1.3-2.9 s after the cast; they wake 16.5 s or more after it and burst mostly 22-32 s after it, a fifth after the
  next cast, the last a median 1.0-1.2 s and 90% within 3.4 s after that one. Crossing to the other side takes 8 to 9 s.
- A carrying Val'kyr flies at Z 845-846, a median 57 yd out: ranged reach her
  from 39.5 yd (3D), melee from the edge until she is about 51 yd out. She flies to the drop
  spot nearest the grab. At the edge
  she lets go 64-68 yd out. Killed (normal) or at half (heroic) she lets go nearer in,
  at 49-54 yd over the rim wall. Three grabs 1 s
  apart, each hanging 3-7 s, then 5.6 yd/s, about 3 slowed: an unfreed carry lasts 21 s at 25h. One has
  3.89M there (1.3 modifier) and 1.00M at 25n; 15 dealers on foot do 165-190k a second on the called one. She appears 2.9 s
  before the grab, the first 86-93 s after his 70%, 23.8-26.7 s after the Quake cast. A let-go past 50 yd out kills:
  at Z 845.9, 5 yd up, past the floor's height 0.7 s later.
- A bot walk's booked move refuses a re-aim at the same priority for up to 5 s: `wait` in trace `move` records.

- Shockwaves of one Shambling come 20.1-24.8 s apart. Defile comes 38 s after a Quake, then every 32.5 s, up to 6 s late, moved to 5 s after a Val'kyr wave it
  would meet, and at once after a heroic Frostmourne.

**Compositions on `cae373483`** (30 pulls a size, 10 a design; wipes: sixth death, his health then):

| | 25n kills (clean) | 25n wipes | He dies at | 25h wipes | He would die at |
|---|---|---|---|---|---|
| A | 5 (0) | 9:19, 30% | 13:35 | 6:56, 57% | 15:55 |
| B | 3 (3) | 9:45, 28% | 12:53 | 8:07, 53% | 16:26 |
| C | 4 (1) | 8:34, 39% | 12:36 | 8:15, 53% | 16:49 |

**Open failures** by cost (`cae373483`, 2 on `cd3671c36`):

1. 25h, too slow even with nobody dead (Berserk 15:00). The dealers lack 0.8 to 1.2M a Val'kyr from wave two on.
2. 25h, Val'kyr drops: 12.4 a pull, 8.4 dead of them in waves one to six, whose passengers live 2.46, 1.92, 1.33, 1.12, 0.84 and 0.38 of 3.
   Her health stays (443); r60 answers a third of them.
3. Vile Spirits, 25n: Spirit Burst 7.8 deaths a pull, two or more bursts within 4 s on healthy members; no fix is left, r61 trades for speed.
4. Lost Harvests, 25n: 19 of 86, 7 in the drain, 12 inside, 4 of them restoration druids (r59); a tank dead within 20 s of 12.
5. Infest, 25h phase two: 162 dead, 100 in a carry; no cooldown is ready for more.
6. Raging Spirits, 25n: 2.7 dead a pull, nearly all after the sixth death; Soul Shriek 36 dead (the doc's Known gaps).
7. Shockwaves on the way into the first winter: 25h 10 into the raid, 30 dead on moves (window 256, out over 7); 25n 4 dead (19).
9. Phase one, 25h: 15 dead in 30 pulls. Third Shamblings: 26 of 27 leftover ones die in the winter.
10. Leftover adds in a carry, 25h: 10 dead, 4 of them with the free tank at the camp (455).
11. Guide misses, 25h: `386 ghouls`, `233a frenzy` (the saves answer some, the check wants a button), `413 ahead` (72% of 75%), `323 dps` (87%
    of 90%), `386 front`, mostly with no hit: its 5% line is too tight.

**Fixes in place** (what each does: the boss doc's Duties):

- r1-r48 work, but for the phase two heal hold, loose adds, ghouls on the death knight, `405 valkyr`, 25h's spheres, one line at 25n
  (47%), bursts on three or more and first swings.
- r49 to r54 (the Harvest Soul won inside, a wave kept open until its spirits are born, the crossing at the cast before a Harvest Soul, a Defile target
  breaking its cast, heals ahead in phase three, Val'kyrs shot before the grab, area stuns): work. Missed: lost Harvests, bursts.
- r55 to r57 (447's step a group, the first winter's side, the way out inside healers' and hunters' reach, more classes stopping Soul Rip): work.
- r58, no fire on a Val'kyr past 50 yd, Bloodlust in wave two, leftovers at the camp: work. Its saved cooldowns and its wait for a Shockwave are out (r59).
- r59, no way back into the raid for a Defile's target, a stone for the druid: work (window 256, 16 kills at 25n). Defiles moved by the target's
  own ability 0 and 0; dead in phase two's Infests at 25h 108 (162); no Harvested Soul from a healing druid (4). Healing priests back out of the
  sword 4 of 6 (out under 7 in 10): too few, count again. Killing Sprees not counted yet.
- r60, warlocks, hunters and mages back alone from a drop, hunters 12 yd from him: no pulls yet.
- r61, nobody shoots a Vile Spirit: no pulls yet.

**Ideas tried and rejected** (more in the boss doc's Duties, the older ones at the end of `history/the-lich-king.md`):

- The heal hold for a tank in phase three (reasoned): its stack walk is the side flip away from Vile Spirits.
- Predicted saves in phase three (r52, reasoned): they would spend the externals and buttons kept for Soul Reaper.
- A strong save after a lost Harvest (r49): a tank dead after 14 of 16; after 15 of 18 without it. Every cooldown, the tanks in turn or
  kiting (replayed, r57): 1.6 of 20 kept at best.
- Shields first for a Vile Spirit's target (measured, r54): 34 of 82 dead were one, about 13 saved in 30 pulls.
- Cyclone on Soul Rip (measured, r57): 0 of 6 restoration druids back.
- The free tank waiting out a Shockwave before the way out (measured, r58): he then leaves with the camp, 5 to 19 dead at 25n.
- Raid cooldowns saved for Infests in a carry (measured, r58): none is ready for 84 of 87 uncovered ones, the calm's dead 35 to 62.
- A looser stand against Spirit Bursts (replayed, r59): 0-7% fewer hits. Ranged keeping one Vile Spirit to its death: 3-7%.

**User answers in force:** the ICC decisions in
`docs/plans/icc-test-runs/icc-test-runs.PLAN.md`: zone buff off but 30% on
heroic (205), two tanks only (7), druids Innervate healers (8), Infest shields
(47), five healers at 25 (61), the video guides (62), every difficulty unless
heroic only (30); 86-97, 114, 123, 146, 159, 173, 174, 190, 192, 200, 218, the
animated guide (225, 226-233); 33, 47, 146, 200, 218 lane may tune (234);
279, 289, 304, 305, 307-309, 311, 312, 314, 315, 319, 323, 324, 332, 347, 349,
350, 371, 373. 386's ring walk with 447's step a group and first winter on the side nearest him, its ghouls on a DPS death knight. 390: the holder faces him on every
step, no Distracting Shot. 402: a trap is walked off towards the next place; four ranged on spheres, the rest on the
leftover (lane may tune); the stop at 71% (lane may tune) for Infest. 403: ranged help on a Shambling (lane may
tune), no pet on him or a sphere in a winter. 405: no cheats. 409g: a dropped bot dies as a player does. 410:
three tight winter groups, the spirit tanks in the gaps, the free tank on its Shambling first (radii and bearings
within 5 yd, the split and the guards lane may tune; groups further apart or a fourth asked first). 412: hunters
misdirect a fresh Shambling, then each spirit. 413, 414: predictive healing in phases one and two (floor, lead, return
health lane may tune), a leftover Shambling before any spirit; spheres from 28 yd at 25h (lane may tune). 416: every
damage dealer on one Val'kyr, a healer's first, damage cooldowns kept for the waves (when in one lane may tune).
423: one melee keeps a stun for a Shockwave while the raid runs past. 424: the shared prediction fixed. 433: the
study's picks 1 to 13 and 15 to 17, still open 8, 11, 13, 15 and 12, which changes 402's 90% threat stop and comes in a round of
its own (5 replaces 86, 146 and 173, 7 416's follow for ranged and healers); 25h judged by how far it gets, 25n by kills. 443: the Val'kyrs
keep their 1.3 health modifier; the free tank may taunt Vile Spirits that fly past him (94 still bars Army of the Dead, stuns
and knockbacks on them); heals ahead of the hits on his tank in phase three too (both r52's). 445: everyone alive as the
first Val'kyrs come at 25h, and more speed after the first let-go (r53). 446: area stuns on
all three (r54). 447: phase one's groups step each for itself (r55).
455: the free tank keeps leftover adds at the camp while he is dragged, with healers in reach, never his holder (r58).
460: Bloodlust stays at the second Val'kyr wave. 461: ranged leave siphoners alone until more than 12 are up (stays, its table at the
end of round 58 in `history/the-lich-king.md`). 463: the four Val'kyr study proposals, one round each in its order, the first is round 60.
465: ranged stay on him through the Vile Spirits, out if a wave's Spirit Bursts kill a fifth more (r61).
Every mechanic is polished until bots do it in every pull.

**Open questions:** (150, 8) as the first camp (round 48); the test harness waiting during his outro (round 49); a video of a
healer inside the sword (round 50).

## Round 61 (465: ranged stay on him through the Vile Spirits)

**Read:** `cae373483`, 30 pulls at 25n (round 59's study of them). No verdict on r59 or r60: neither had pulls yet (r59's is in the State).

**Why:** ranged DPS spent 16% of phase three aiming at Vile Spirits, 1.2 s on each, and killed 8 of 1,848. That time on him is worth 9 to
13% more damage in the phase, so he dies 25 to 35 s sooner, about one Vile Spirits wave.

**The change** (every size and difficulty): `ResolveTarget` has no `vile` rule any more, so ranged fall through to him as melee do. The free
tank's soak, taunts and the stun hold stay. A player's skull on a spirit still counts.

**Next pulls must show** (30 at 25n, `--window`; 25h seldom gets there):

| Figure | Before | Aim | Out |
|---|---|---|---|
| Spirit Burst deaths a wave | 1.11 (252 in 227); r59 1.02 (250 in 246) | 1.02 or less | over 1.33, a fifth more (465) |
| Ranged aiming at a spirit | 16% | 0% | over 2%: a class action picks them |
| Damage a second on him with 18 of 25 alive | 70k | 76k | none alone |
| Kills of 30 | 12, r59 16 | 18 | none alone |

**Reader:** the last `phase three` line of `--aims`, and `a wave` in the Vile Spirits line. **Shared code:** none. **Question:** none.

## Round 60 (463's round one: warlocks, hunters and mages save themselves; the hunters' seats)

**Read:** `cd3671c36`, 30 pulls at 25h (round 58 with 461), in its report, its reader output and with the lines this round adds. Round 59 has no
pulls yet, so **no verdict on it**; its aims stand (end of `history/the-lich-king.md`) and are read from the pulls this round plays in too, except
its Killing Spree and stone lines, which need 25n.

**Why:** 252 passengers died by a drop in waves one to six, 8.4 a pull; of the 359 in all waves 115 were warlocks, hunters or mages. None cast anything: the fall
multiplier stops them, and the general knockback answer would land a Disengage level with its start, over the void.

**Do the three spells go through in the fall?** By the core's code yes, all three; no pull has shown it yet.

| Spell | What could stop it | What the code says |
|---|---|---|
| Demonic Circle: Teleport 48020 | needs 62388, given by the circle's 1 s tick | ticks while carried too, up to 40 yd; from the drops at 267 and 295° 36 yd |
| Disengage 781 | `CheckCast` refuses it only while rooted; `EffectLeapBack` throws along the bot's back | `_ExitVehicle` takes the root off. The bots' `SMSG_MOVE_KNOCK_BACK` answer flies 15.6 yd on the level, short of the floor: laid again with the 5 yd it is up, 24 yd, r 40-44 |
| Blink 1953 | without `MOVEMENTFLAG_FALLING` it walks the ground below | with the flag and 20 yd of air below it goes 20 yd level, r 44-48, then falls the 5 yd |

The bot is free 0.2 s after the drop at Z 845.5 and passes the floor's height at 0.7 s: no cast time, no global cooldown running (passengers only
swing). A refused cast is tried again every tick while there is height, the warlock's while the circle is in reach; `lk.back` keeps the first reason.

**The change** (one commit; every size and difficulty; only bots count):

1. `LichKingReturns`: `LeftAlone` marks a Val'kyr whose passenger's spell is known, paid for, ready 1 s before she reaches her drop spot, and ends on floor from
   there, or whose circle lies within 39 yd of it. She is no target, gets no stun, slow, hammer or drag, and holds no area stun back; with only such ones carried everybody
   stays on him at home. Any other answer: called as before.
2. `TryReturn` in the fall casts it for real, facing set, the falling flag on for Blink only; the bot stays off all other actions until it stands, then
   walks by the usual rules.
3. The circle, 30 yd out at 281°, at 125° with the camp at (150, 12): laid on the walk in at the Quake, again in a calm when it is gone, older than 5 min or
   the camp has changed, if there and back fits before the next wave. Nobody sets off from 5 s before a wave is due to 6 s after: she comes
   1.1 to 3.0 s after the clock (224 waves). It was laid at the stack, 58 yd from the drop.
4. Hunters stand on seven seats round (173°, 9) from him, out of his melee reach on the pile's far side: 12 yd from where he
   stands, 81% of samples 10 or more. A seat 4 yd further from the healers; nobody walks more often.

**10-man and normal:** the same code. There she dies instead of siphoning, so one left alone costs no siphoner: she drops the bot and
leaves. A 10-man wave is one Val'kyr, so with one of the three classes on her nobody turns from him.

**Next pulls must show** (30 at 25h, `--window`):

| Figure | Before | Aim | Out |
|---|---|---|---|
| Drops back on the floor, warlocks; hunters; mages | 0 of 47; 34; 35 | 70% each | under 50%: that class out (`ReturnSpellOf`) |
| Deaths by a drop in waves 1-6, a pull | 8.4 | under 6 | over 8 with the classes at 70%: look again |
| Alive at wave six; his health | 18; 51.1% | 20; 49% | none alone |
| Called passengers freed a wave | 1.22 of 2.85 | half of them | under 40%: look again |
| Steady Shots a minute on him with nobody carried | 4.4 (3.1 under 10 yd, 7.1 beyond) | 12 | under 6 with the seats kept: seats out (`farNodes`) |
| Their time under 10 yd of him | 68% | 20% | over 40%: the seats don't hold |
| Warlocks `called circle` | - | under 10% | over 25%: the lay on the walk in fails |

**Doubt:** beyond 10 yd they shoot 7.1 Steady Shots a minute, in phase one 16.7, so distance alone may not bring 12. On a siphoner they
channel Volley and no Steady Shot, which is why the line counts only their time on him.

**Places, floor unchecked:** seats round (495.7, -2130.5), (505.7, -2134.0) and (489.3, -2117.6), each 1 yd, Z 840.86; landings on the ten drop
bearings 15, 53, 80, 106, 125, 241, 267, 295, 320 and 343° at r 40-44 (Disengage) and r 44.2-47.7 (Blink). The bot asks the floor at each landing itself and is
called where it reads none. **Collision unchecked:** the level line at Z 845.5-845.9 from r 64-68 to r 44 on those bearings with the ring broken: a wall there ends a
Blink short (`failed short`).

**Reader:** the lines above in `--aims` and `--window`; `lk.alone` and `lk.back`; a bot back by its spell is no miss of `409 drops`, no drop's
death and no return of `edge casters`; `416 freed` asks only for those called.

**Shared code:** none. **Question:** none.
