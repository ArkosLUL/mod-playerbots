# Polish log: Blood Prince Council (25N, 25H)

Trace slug `blood-prince-council`, raids `iccn` (25n) and `icch` (25h), DC
scenario `icc-blood-prince-council`: no boss set done (the council checks none),
dropped at (4590, 2769, 361.16); the intro starts at 100 yd and the princes
stand up about 15 s later, then DC engages an attackable prince on the main
tank, which pulls all three (confirmed on the first pulls); the room's
Darkfallen despawned, the gallery's (z 384.7) not; the ICC zone buff is off.
Comps: 25 2 tanks, 4 healers; 10 2 tanks, 2 healers. Reader
`tools/botobs/bosses/blood_prince_council.py` (`--summary` is `--lances` and
`--climb`), tests in `tools/botobs/tests/test_blood_prince_council.py`.
Mechanics and decisions: `docs/raids/icecrown-citadel/blood-prince-council.md`.
Older rounds: `polish/history/blood-prince-council.md`.

## State

**Fight model.** The Invocation sits on Valanar 0:00-0:45, then moves every
46 s to Keleseth or Taldaram at random, the other, Valanar again. Only the
empowered prince takes damage; damage on the others becomes threat. 25-man
roster: the main tank holds Valanar and Taldaram at his spot, the second tank
Keleseth (A: blood DK, B and C: bear druid). What kills raids: Keleseth's
empowered Shadow Lance (25N 85-90k raw, 40-55k landed on a tank with no Shadow
Resonance) every 2.4 s in his phase, which needs his owner holding nuclei
nobody else touches; once a tank dies the princes walk into the raid and
their melee (24-31k a swing) takes it apart. 25H adds Shadow Prison and
heavier Inferno Flames. Every damaging hit lifts a Kinetic Bomb; a pet or bot
following one up reaches the gallery's Darkfallen or the Blood-Queen (z 402),
whose engage teleports the raid out (a reset).

**Compositions on `6fb528b18`** (10 pulls per design): 25N clean A 7, B 2,
C 3, six resets (A 1, B 3, C 2); 25H 0 of 30, every pull a wipe (29-34
deaths).

**Open failures, ranked** (deaths across the 60 pulls):

1. Empowered Shadow Lance, 440 (25N 167, 25H 273): the owner sat at median 0
   stacks for every lance in every design. Others took nuclei off it 409
   times, 30% spawned past its pick circle. Fix in r2, unjudged.
2. Prince melee, 555 (25N 104, 25H 451): mostly a cascade after a tank
   death, but on 25H the Valanar+Taldaram tank dies at 0:02-0:04 on about 10
   of 30 pulls, and ranged die to Taldaram's melee at 0:15-0:47 (median first
   Taldaram death 0:30). Next pick if r2 holds.
3. Bomb climb, six 25N resets: four Light's Hammer Teleports after a flying
   pet followed a bomb up, two gallery pulls after a shooter's reach to z 400.
   Fix in r2, unjudged.
4. Shadow Prison 116 (25H), largely bots moving in the cascade.
5. Flames 60: an Inferno victim tank cannot walk off, so the explosion lands
   on the melee round it.
6. Kinetic Bomb 19 (25H): bombs landing.

**Fixes in place:**

- r1: Keleseth's owner grabs nuclei by a damaging spell, not a taunt; no pet
  on a nucleus. Verdict on `6fb528b18`: failed, owner at 0 stacks median; the
  grab fires (671 owner grabs) but others take them; cause fixed in r2.
- r2: hands-off rule (nucleus only the owner's, bomb only its shooter's and
  that bot's duty pet inside the window, by multiplier and stop node), the
  owner's room box pick, non-tank Death and Decay and all Starfall blocked,
  bomb height from the floor z. Verdict pending.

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

**Open questions:** none.

## Round 2 (build `6fb528b18`)

Read: `w125-blood-prince-council-25n-job3.md`, `w125-…-25h-job4.md`; all 60
traces `631_<instance>_blood-prince-council_179664*` by scratch scans, then
`--climb`/`--thefts` (new) on `631_140` (25N A kill), `631_100`, `631_118`
(resets), `631_62` (25H A).

Deaths by mechanic: 25N ESL 167 (19/30 pulls, median first 1:44), Taldaram
melee 65, Valanar melee 39, Flames 35, Shadow Lance 11; resets iccn2, 12, 16,
17, 23, 30. 25H ESL 273 (29/30, 1:17), Taldaram melee 244 (30/30, 0:30),
Valanar melee 207, Prison 116, Shadow Lance 25, Flames 25, Kinetic Bomb 19.
ESL per design: 25N A 9, B 82, C 76; 25H A 78, B 98, C 97. Lances landed on
the owner at median 0 stacks (3+ on at most 4% of them) in every design.

**Picked: Empowered Shadow Lance (440), r1 verdict failed.** Snapshot victim
column on every nucleus (38369): 671 changes to the owner, 409 off it to
someone else (`--thefts`). Thieves by class over a scan that counts any
one-time owner (454), with their casts at a nucleus in the 1.5 s before:
healer priests 158 (wand Shoot 5019 on 127), warlocks 61 (Immolate 47811 on
58) and their pets 61, DPS DKs 51 (Death and Decay 52212 on 48), shamans 32,
Shadowfiends 24, paladins 25 (Judgements, Consecration), rogues 8 (Blade
Flurry). Causes: the
resolver's pick never covered a bot's current target, wand or pet that stayed
on a nucleus, and DnD ticks are direct hits. Second, nuclei held only by the
owner lived a median 38-45 s (DK tank 39.5, bear 40.4) against 75 s untouched;
the review found that is any holder's rate, not the owner's own hits (see
Tried and rejected), and dropped the owner's area hold. Third,
`NearestLooseNucleus` kept a 55 yd circle round the room (`BloodPrincesNuclei.cpp`): 227 of 746 nuclei
spawned past it, all inside x > 4585, y 2716-2822.

**Bomb climb** (asked this round): 25N peaks median 39 yd, max 77; 2236 of
5927 casts at a bomb landed above the 10 yd window (25H 608 of 3831 over
15 yd). Hitters above 15 yd: priest wands 341, hunters 337 (Auto Shot), druid
Starfall 212, warlocks 202 (Corruption), pets. Causes: `GetBpcPetTarget`
returned the duty bomb at any height; shooters kept the bomb as target after
`ShotFor` dropped it; healer wands and Starfall hit any bomb.
`631_100`: Shadowfiend 38.7 yd up at 2:24, 25 units teleported at 2:32.
`631_118`: a ranged bot 23.5 yd up (gallery) at 1:28, then the wipe.

**Fix** (bugs, BPC files only): `IccBpcHandsOffMultiplier` (Spell, Attack,
Reach, PetAttack) zeroes any action whose target is a bomb that isn't the
bot's `ShotFor` or a nucleus for a non-owner; `IccBpcHandsOff` node
(ACTION_RAID + 2) clears victim, current target and Auto Shot/wand off one
and moves minions on one to the pet pick or the empowered prince, else stops
them (totems skipped). Pets hit their duty bomb only within the 5 s window
(`PetShotFor`) and never a bomb pick. `BombHeight` measures from z 361.17.
`InNucleusRoom` replaces the circle. Blocks: Starfall all, Death and Decay
for non-tanks. Reader: `--thefts`, `--climb` (bomb peaks, casts above the
window, units over 20 yd, teleports), tests. Same code at 10/25,
normal/heroic, with or without a player. Shared code: none.

**Next window should show:** `--thefts` near zero; `--lances` owner at 3+
stacks for most lances; `--climb` peaks near 20 yd, nobody over 20 yd, no
teleport, no resets; ESL deaths well down in B and C. Then pick prince melee (25H V+T tank at 0:02-0:04).

Known gaps left: bear glyphed Maul and DK Heart Strike still hit a nucleus by
Keleseth; Blade Flurry and Consecration not held; Searing Totem not steered;
a DK owner walks to a nucleus only with 40 runic power.
