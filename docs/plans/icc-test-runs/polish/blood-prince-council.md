# Polish log: Blood Prince Council (25N, 25H)

Trace slug `blood-prince-council`, raids `iccn` (25n) and `icch` (25h), DC
scenario `icc-blood-prince-council`: no boss set done (the council checks none),
dropped at (4590, 2769, 361.16); the intro starts at 100 yd and the princes
stand up about 15 s later, then DC engages an attackable prince on the main
tank, which pulls all three (confirmed on the first pulls); the room's
Darkfallen despawned, the gallery's (z 384.7) not; the ICC zone buff is off.
Comps: 25 2 tanks, 4 healers; 10 2 tanks, 2 healers. Reader
`tools/botobs/bosses/blood_prince_council.py` (`--summary` is `--lances`,
`--climb` and `--landings`), tests in `tools/botobs/tests/test_blood_prince_council.py`.
Mechanics and decisions: `docs/raids/icecrown-citadel/blood-prince-council.md`.
Older rounds: `polish/history/blood-prince-council.md`.

## State

**Fight model.** The Invocation sits on Valanar 0:00-0:45, then moves every
46 s to Keleseth or Taldaram at random, the other, Valanar again. Only the
empowered prince takes damage; damage on the others becomes threat, so a DoT
or cleave on one turns him on its caster. 25-man roster: the main tank holds
Valanar and Taldaram at his spot, the second tank Keleseth (A: blood DK, B and
C: bear druid). What kills raids: once a tank dies or is thrown off his spot,
the princes walk into the raid and their melee (25N 15-31k a swing, 25H
25-35k) takes it apart. A Kinetic Bomb landing throws the tanks within 50 yd
20-60 yd off their spots. Keleseth's empowered Shadow Lance (25N 85-90k
raw) every 2.4 s in his phase needs his owner holding nuclei nobody else
touches. 25H adds Shadow Prison, heavier Inferno Flames, and Valanar's and
Taldaram's swings landing together for 55-65k against the tank's 58-61k. Every
damaging hit lifts a bomb; a pet or bot following one up reaches the gallery's
Darkfallen or the Blood-Queen (z 402), whose engage teleports the raid out.

**Compositions on `3a80eba9f`** (10 pulls per design): 25N clean A 6, B 6,
C 7, wipes A 1, B 1, C 3, no reset; 25H 0 of 30, one kill (C).

**Open failures, ranked** (deaths across the 60 pulls):

1. Prince melee, 637 (25N 131, 25H 506). 25N: about 10 of 17 Valanar and
   Taldaram tank deaths come within 5 s of a landing bomb throwing him; bombs
   land 4.0 a pull (25H 3.0, 2.05 on `6fb528b18`). Fix in r3. 25H: the
   double swing kills that tank by 0:10 on 11 of 30 pulls: Q1.
2. Empowered Shadow Lance, 199 (25N 56, 25H 143): owner at median 3 stacks
   (25H 2); 432 thefts, Felguards 197 of the 25N ones, how unread.
3. Shadow Prison 131 (25H).
4. Flames 98: an Inferno victim tank cannot walk off, so the explosion lands
   on the melee round it.
5. Kinetic Bomb 38 (25H 35), the same landings as 1.
6. A non-empowered prince killing a warlock (DoTs on attackers, 0:17-0:48)
   or a rogue (Blade Flurry, 25H 0:14). Fix in r3.

**Fixes in place:**

- r1: Keleseth's owner grabs nuclei by a damaging spell, not a taunt. Failed
  alone on `6fb528b18`; with r2, median 3 stacks at 25N on `3a80eba9f`.
- r2: hands off (nucleus the owner's, bomb its shooter's and duty pet's in
  the window), owner's room box pick, Starfall and non-tank Death and Decay
  blocked. Verdict on `3a80eba9f`: held for climb (no teleport or reset) and
  ESL (25N B 82→23, C 76→23); thefts not down; bombs land twice as often,
  since only a far duty bot still hits them.
- r3: bomb height over its own target, in-reach shooter first, walk into
  reach before the window, DoTs on attackers and Blade Flurry held. Pending.

**Tried and rejected:**

- Taunting nuclei (pre-r1): a taunt lends one for 3 s, then it drifts to a
  healer.
- Holding Keleseth's tank's area damage (r2 review): a held nucleus loses
  about 2.5% health a second whoever holds it (bear, DK, warlock stand-in,
  thief) against 1% untouched, and no Swipe ever landed on one, so it only
  cost the tank threat.

**User answers in force:** the ICC decisions in `icc-test-runs.PLAN.md`: zone
buff off; 7, two tanks for every boss, no third (closes the old Q1); 8, four
healers at 25 unless a fifth is shown necessary. Done call: 8 of 10 clean
per roster design at 25N and 25H, then the 10N and 10H checks; not reached.

**Open questions:**

- Q1 (r3): at heroic, should Valanar and Taldaram get a tank each, with a
  warlock stand-in on Keleseth and his nuclei (the one-tank path that already
  exists), instead of one tank on both? Their swings land within 0.1 s for
  55-65k, at or above the tank's 58-61k health, and kill him by 0:10 on 11 of
  30 25H pulls, before healers land much. Recommended: yes at heroic, normal
  unchanged.

## Round 3 (build `3a80eba9f`)

Read: `w127-blood-prince-council-25n-job3.md`, `w127-…-25h-job4.md`; all 60
traces `631_<instance>_blood-prince-council_179665…` and, for the landing
trend, the 60 of `6fb528b18` (`_179664…`), by scratch scans; `--landings`
(new) on `631_100` and `631_113`.

Deaths: 25N Taldaram melee 76 (17/30 pulls, median first 1:41), ESL 56,
Valanar melee 55, Flames 49, Shock Vortex 3, Kinetic Bomb 3, Shadow Lance 2;
wipes iccn3, 6, 16, 23, 30. 25H Taldaram melee 272 (median first 0:20),
Valanar melee 234, ESL 143, Shadow Prison 131, Flames 49, Kinetic Bomb 35,
Shadow Lance 34; kill icch3 only.

**r2 verdict, per design.** ESL deaths 25N A 9→10, B 82→23, C 76→23; 25H
A 78→41, B 98→51, C 97→51. Owner stacks per lance: 25N median 3, 3+ on
A 50%, B 51%, C 62%; 25H median 2, 41/32/44%. Thefts 297 at 25N (Felguard
17252 197, shaman pets 28, hunter pets 23, Searing Totem 17, Blade Flurry 15)
and 135 at 25H, against 409 in all 60 before: not down. Climb fixed: no
teleport or reset, peaks over 25 yd on 4 of 303 25N and 9 of 178 25H bombs.
Side effect: landings 121 at 25N (4.0 a pull, 146 tank throws) and 89 at 25H
(3.0, 61) against 123 (64) in 60 pulls before: wands, Starfall and other
Auto Shots no longer keep a bomb up for a far duty bot.

**Picked: prince melee (637).** 25N: the Valanar and Taldaram tank dies within
about 5 s of a landing's knockback (72052) on 9-10 of his 17 deaths: `631_141`
thrown 1:30.4 and 1:37.0, dead 1:41.2; `631_102` 2:17.2/2:20.9; `631_133`
1:41.5/1:45.1; `631_98` 2:57.5/3:00.9; `631_73` 2:12.2/2:17.6; `631_130`
2:12.7/2:16.7. Healers then stand out of range of where he landed.

Why bombs land (`--landings` over all traces): the duty bot out of reach as
its window opened, 66 of 121 25N (median 47 yd, 45 hunters) and 56 of 89
25H. `AssignBombs` ranked hunters first anywhere within 60 yd
(`BloodPrincesBombs.cpp`, the shooter loop), and nothing walked a bot closer
before its window: `BombAway` only let it off its node, and generic reach
moved it once the window opened. `631_71`: hunter at (4643, 2756), bomb at
(4692, 2741) 51 yd off, walked from 2:15.2, exploded 2:17.6. In reach on the
dais, 27 (25H 12): `BombHeight` measured from z 361.17, the dais floor is
364.1, so the window opened 1.5 s late. In reach on the floor, 25 (25H 20):
see Known gaps.

25H also: the double swing, `631_87` 30.7k + 32k at 0:01.7, `631_68` 35k +
25.8k, `631_88` a paladin through Ardent Defender; a plan change, Q1.

**Second (small, independent):** CastDebuffSpellOnAttackerAction (Curse of
Agony, Corruption, Immolate …) and Blade Flurry hit non-empowered princes,
whose damage becomes threat. `631_71`: warlock CoA on Taldaram 0:17.6,
Corruption 0:23.2, Taldaram on it 0:29.2, dead 0:31.2; warlocks also on
iccn1/7/25/4 at 0:26-0:48, icch10 and icch3 at 0:25; the C rogue at 0:14 on
icch9/18/24.

**Fix** (bugs, BPC files only): Scan keeps Kinetic Bomb Target 38458
positions; `BombGround` measures a bomb over its own target (1.5 yd), else the
floor. `AssignBombs` ranks a ranged bot that reaches the bomb from where it
stands as the window opens (`WindowAcross`: 30 yd, hunters 35, less 2, with
the window height) before the class tiers. `BombApproach` replaces `BombAway`:
a ranged duty bot whose node won't reach the bomb (full reach) as the window
opens holds a node-kind stand on the line to the bomb at that reach less 2
(floor from `GetMapHeight`) until the window opens, never in an Empowered
Shock Vortex cast (review: the scatter counts it on its node) or into a
vortex; `bpc.juggle` `walk`. Block `icc bpc second target hold`:
`Family::DebuffOnAttacker` and `blade flurry`, non-tanks. Reader `--landings`
(in `--summary`, at most 2.0 KB on these pulls), tests. Same code at 10/25,
normal/heroic, with or without a player. Shared code: none.

**Next window should show:** `--landings` under 1.5 a 25N pull, `out of reach
as the window opened` near 0, `walked` before most far windows, tanks thrown
far under 146/61; fewer Valanar and Taldaram tank deaths and prince melee at
25N; no warlock or rogue killed by a non-empowered prince in the first
minute; ESL and `--climb` no worse.

Known gaps left: a mid-cast duty bot sees its window only when the cast ends
(`WaitForSpellCast`, `PlayerbotAI.cpp:4525`), then casts a 2 s Fireball plus
flight (`631_100` 0:53.2: window seen at 5.8 yd, casts 0:50.4 and 0:52.5);
Felguard thefts; Searing Totem; priest wand Shoot hits non-empowered princes
(3531 at 25N).
