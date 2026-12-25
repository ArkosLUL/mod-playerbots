# Polish log: Lord Marrowgar (25N, 25H)

Trace slug `lord-marrowgar`, raids `iccn` (25n) and `icch` (25h), DC scenario
`icc-marrowgar`: dropped inside his door at (-358, 2211, 42.3); DC engages him
on the main tank; his room's trash despawned; the ICC zone buff is off. Comps:
25 2 tanks, 5 healers (decision 61); 10 2 tanks, 2 healers. Reader
`tools/botobs/bosses/lord_marrowgar.py` (sections in its docstring;
`--summary` prints `--slices`, `--guide` grades the video guide's tactics),
tests in `tools/botobs/tests/test_lord_marrowgar.py`. Mechanics and decisions:
`docs/raids/icecrown-citadel/lord-marrowgar.md`. Older rounds:
`history/lord-marrowgar.md`.

## State

**Done rule:** 8 of 10 clean kills (at most 5 deaths) per roster design at 25n
and at 25h on one build, then the 10n and 10h checks (one pull per pool).
Decision 131 adds: every `--guide` line passes in every pull it applies to.
**Done call:** decision 191, done, no more rounds; decision 435 reopened it for
one round on tactics from a video study: a shorter fight with less walking,
nothing worse.

**Fight model** (`6e1e78f04`, 10-man from `42a171ef9`, engage on `2ecfc013c`
and `347e9b710`, round walks on `852104884`, distances on `9aed8c1b4`):

- Normal phase, then Bone Storm (cast at 45-50 s, then every 90-95 s; 30 s at
  25, 20 s at 10). Bone Slice is every swing from 10 s after the engage and
  10 s after each storm: up to 3 (25) or 2 (10) targets within 5 yd of his
  victim, damage split. A tank alone takes 50-95k at 25h, over its 54-61k
  health. Two tanks split it, 37-39k each a swing at 25h: healing falling
  behind still kills a stacked main tank (icch8 0:31 on `347e9b710`).
- Engage: he walks 15-26 yd toward the main tank at the door; it walks round
  him to the pull point 18 yd past his spot (`pull` from 3.5-5.2 s) and he
  follows back once it is past 22.25 yd, then it walks 4 yd to the tank spot,
  under his plain swings, dealing no threat but its taunt. Paladin main tanks
  (A, C) take him at 0.2-0.8 s and have him on his spot by 9 s; the B warrior
  taunts at 0.5-1.3 s, parks at 9.6-10.4 s, and he is 10-15 yd off as Bone
  Slice opens in 2-3 of 10 25h B engages, on his spot 0.5-4 s later. A Bone
  Spike Graveyard cast (3 s, at 10-15 s) roots him mid-walk (icch20 9 yd). A
  Daze (1604) from behind can let him follow the walk onto the tank spot.
  Paladin main tanks lay Consecration at 1.6-2.6 s.
- Threat: a newcomer in melee range takes him at 110% of his victim's threat,
  out of it at 130% (`ThreatManager::ReselectVictim`). His melee reach is
  22.25 yd.
- Chase: he stands while his victim is within 22.25 yd, walks after it past
  that, and once walking keeps closing on a moving victim until it stands
  still; backs off a victim within 10.9 yd to 11.5 yd from it. A main tank
  dodging Coldflame on the pull point as he arrives drags him on past his
  spot (iccn7 24.8 yd, iccn26 17.3); a pull walk passing him from the side
  drags him along it.
- He settles a median 4.3 yd off his spot (up to 7.8), so a place measured
  round the spot alone is not a distance from him.
- Storms end with him on a soak, 20 yd off his spot since r14 (34 yd before:
  45 yd off it as the storm ended, 6.4 yd 5 s later). From 180 the recentre
  pull walks east and round him; from 70/290 it walks west. Coldflame often
  holds the walk round him or the bear following it (`held`, `short`) until
  Bone Slice resumes. A 180 storm can leave the tanks dodged west of him,
  where the 30° `round` point lies past the floor's edge (x −427).
- Bone Storm ticks fall with √(d − 9) from his centre past 10 yd and can be
  parried from the front (Deterrence, 90 s cooldown against storms 90-95 s
  apart). The first lands with the aura. Coldflame is partly resistible.
- Walk back: the off-tank, beside the main tank's live position relatched
  every 2 yd, makes the walk-back wait stop-and-go (0.1-0.6 s spans).
- Killing Spree ends 6.5 yd behind him, on a Coldflame line's first patch.
- Spikes: 1 (10) or 3 (25), health 39k / 63k / 113k / 113k (10N, 25N, 10H,
  25H); Impaled takes 10% max health a second, ignores immunities and stuns
  (no saves cast on it); heroic spikes go on in storms. 10H, three ranged
  outside then: a bait's spike lived too long (median 11.0 s).
- Threat at 10: a combat rogue outran the walking main tank in 15 of 60
  10-man pulls on `42a171ef9`; his swings at it killed the healers.
- 25h: once a tank dies the swings go to damage dealers and kill 2-3 a swing.

**Compositions on the newest judged build of each size** (clean of valid
pulls):

| | 25n `9aed8c1b4` | 25h `9aed8c1b4` | 10n `42a171ef9` | 10h `42a171ef9` |
|---|---|---|---|---|
| A | 10 of 10 | 10 of 10 | 10 of 10 | 6 of 10 |
| B | 9 of 10 | 10 of 10 | 10 of 10 | 7 of 10 |
| C | 10 of 10 | 10 of 10 | 10 of 10 | 3 of 10 |

The one miss is a reset at 27% (iccn11). Kill medians 25n 3:08, 25h 3:12 (A/B/C
3:17/3:13/3:09). 10h on `f89dd28f9`: 6/6/9 (decision 50).

**Open failures** on `9aed8c1b4`, costliest first:

1. Speed: melee in his reach 32% of a storm at 25h, 23% at 25n. r14.
2. Bots under the floor: 28 falls in 18 25h pulls, 12 in 9 25n pulls; 5 or 6
   of the 14 deaths at 25h. r14.
3. Bone Slice, 8 deaths at 25h, 2 at 25n: lone or thinly shared swings as it
   resumes (stuck, below); non-tank hits beside a tank 0/5/0 at 25h (all
   icch5 B, 5 killed), 0 at 25n.
4. `--guide` FAILs, 25h / 25n pulls: back on spot 20 / 14, nearly all an
   engage settled 8+ yd off as Bone Slice opens, for 5.0 s at most; frost aura
   3 / 1; slice clear 2 / 0; slice shared 1 / 0; covers 1 / 0; Deterrence
   0 / 1; stack inside 5 / 2.
5. Design B has one paladin with Divine Guardian (A and C two): its second
   storm has none for the landing.
6. 10H spikes outlive their victims (waived, decision 50).
7. Not rechecked since `6e1e78f04`: members other than tanks channelling
   Ritual of Souls past the engage.

**Fixes in place:**

- r1: tanks target only him; the off-tank's stand follows the main tank.
  Worked: 25h farther 191 → 15.
- r2: post-storm pull decided as the storm ends. Worked: late starts 22 → 0.
- r3: tank stands walk through Coldflame to the clear point nearest the
  stand. Worked in part (finished by r4).
- r3 (decision 28): a spike holding a healer goes first. Worked: Impaled
  deaths 15 → 6 at 25h.
- r4: clear point over the stand's half facing the tank; a pull ends with him
  within 8 yd; a tank stand walk breaks a pinning cast. Worked: open
  post-storm pulls 18/51 → 5/54.
- r5: a warrior tank duty out of Defensive Stance casts it first. Worked:
  25h B 6 → 8 clean on `71b843665`.
- r6: damage dealer threat brake (`lm.brake`). Not judged alone.
- guide: storm cover rotation, healer paladins' Avenging Wrath, personal
  saves, hunter soaks with Deterrence, Frost Resistance Aura, Heroism after
  the main tank parks. Worked: no heroism, soak, cover or wrath FAIL on
  `347e9b710`.
- r8: Killing Spree held; dodge walk stall cleared; off-tank taunts held
  while the main tank lives; the main tank walks round him (`round`);
  per-bot storm hit; reader skips for Deterrence and personal saves. Worked:
  stack inside 31/60 → 2/39 on `f6aff54e5`.
- r9: Tricks of the Trade held off a non-tank; brake against his victim
  while it is a living tank; persistent ground area spells held until Bone
  Slice opens; his victim's dodge on a tank stand stays within 21.25 yd of
  him; one 8-minute cover a storm (decision 145). Worked: Tricks on a
  non-tank and swings at a non-tank with every tank alive 0/60 since.
- r10: before Bone Slice resumes, the off-tank stands beside the main tank's
  stand while it walks to one clear of Coldflame. Worked in part.
- r11 (+ `2f7785951`): `round` steps of 30°, 60°, 90° on the floor and clear
  of Coldflame. Worked: no 25h `round` walk still 5 s, no fall off the edge.
- r12 (decision 176): from 2 s before Bone Slice resumes, with him within
  8 yd of his spot, the main tank waits (`lm.walk` `wait`) for the off-tank
  beside it. Worked in part: lone swings in Bone Slice's first 4 s with him
  on his spot 36 in 25 pulls → 9 in 8 on `347e9b710`.
- r13 (decision 183): the engage's phase is exempt from the 5 s pull cutoff,
  so an engage leaving him settled off his spot gets another pull. Worked:
  engage phases ending off his spot up to 51 s → 5.2 s at most.
- r13: the main tank's wait ends while the off-tank's walk is `held`;
  `--recentre` cuts `lm.walk` at a death and adds `off`. Worked:
  non-tank hits beside a tank 12 → 5.
- r14 (decision 435): five changes, below. Verdict next pulls.

**Rejected:** a third tank in the Bone Slice stack (user: two tanks for every
ICC boss). Inner bots crossing Coldflame into him after a storm (r4 draft):
lines aimed at the baits still run along the 180 pull walk. Forcing bear form
on druid tanks (r5): they shift by 1.5 s, and it would undo caster form for
Rebirth. Blocking every tank taunt (r8): the main tank's class taunt is how
it takes him back. The off-tank beside the main tank's stand after Bone Slice
resumes (r10): a `round` stand runs 7 yd ahead of the main tank. Checking
"beside" once at the start of the walk back (r12 draft): iccn23's bear fell
from 2.3 to 7.6 yd behind on the walk. Cutting the walk-back wait back to end
as Bone Slice resumes (decision 184, judged r13): 46.0 of the 65.5 s waited
after it resumed started in its first 4 s, where lone swings fell 36 → 9; the
rest is stop-and-go with no Coldflame tick on the waiting tank. Soaks at 60
and 300 inside his reach (r14): his cross passes the raid under dodge reach.
Soaks dodging outward (r14, model): melee reach 98 → 87% of a storm; dodging
east: the cross runs 1.7 yd from the raid. A healer order to fill the raid in
the storm's cast (r14): the raid is full as it lands.

**User answers in force:** two tanks at 10 and 25; five healers at 25, two at
10 (decision 61); the loop runs without asking; a spike holding a healer goes
first (decision 28); a change runs at every difficulty unless its mechanic is
heroic-only or normal loses by it (decision 30); 10H bait spikes (decision
49) unbuilt and 10h waived (decision 50); the video guide is the main tactic
source (decision 62); healers stay inside him, soaks stay a triangle
(decision 63); two baits, the raid inside through the storm (decision 435);
every mechanic in every pull (decisions 127, 131); at most one 8-minute cover
a storm (decision 145); a personal save cast in its window
counts though not offered (decision 150); a `frostWantsMastery` hook only if
`--covers` shows Aura Mastery never dealt (decision 151, dealt, not built);
the main tank walks back beside the off-tank (decision 176, r12); the wait
holds through the normal phase (decision 184, kept r13); an engage leaving him
off his spot gets the main tank moving him onto it at every difficulty, no
door wait (decision 183, r13).

**Stuck, closed by decision 191:** lone Bone Slice as it resumes, picked r1,
r10, r12: 12 swings in its first 4 s on `9aed8c1b4`, 9 with him on his spot.

**Open questions:** none. The post-storm re-pull (r13 question 2) was closed
unbuilt by decision 191.

## Round 14 (on `9aed8c1b4`, decision 435)

**Read:** the study `docs/plans/marrowgar-video-study/`, the plan
`plans/lord-marrowgar-r14-build.md`, and all 60 pulls (30 each) with `--guide`,
`--recentre`, `--slices` and the new `--pace`.

**r13 verdict** (25H A/B/C; 25N A/B/C). Kept, no back-out met.

- Engage still over 8 yd off his spot as Bone Slice opens: 5/9/4; 4/9/1 of 10
  each. Off over 3 s after it in 8 pulls, 5.2 s at worst (51 s before).
- After a storm: off in 3 of 108 phases (7 of 120 before).
- Non-tank hits beside a tank 0/5/0; 0/0/0: 5, under the 7 asked.
- Lone swings in Bone Slice's first 4 s 4/5/3; 4/2/1, with him on his spot
  3/5/1; 1/2/0: 12 where 9 was asked, no figure for a back-out.
- The main tank waited 12.2/7.0/19.9 s; 34.5/27.5/28.2 s per design.

**The five changes, and why anyone walks:**

1. **Outside places round his fixed spot.** They hung on his live position, so
   after a storm on a far soak they lay past the floor's edge and bots sank. A
   place whose ground is over 3 yd off its height is now refused. They slide
   out from 31 to at most 37 yd: he settles 4.3 yd off his spot, which put a
   hunter 26-27 yd from him, under the 28.1 yd it needs to shoot.
2. **No `set behind` for inside bots:** their places are behind him already.
3. **Two baits at every size,** hunters first, on 70 and 290; a third hunter
   still baits, as it can't shoot from inside. A bait keeps its place when
   another dies. Walk: 11 yd in for the storm, 11 yd out after.
4. **The raid stays inside in Bone Storm,** soaks 20 yd round his spot: every
   tank on 180 (6 yd from the tank spot), the two baits on 70 and 290. Melee
   take the 2-4 yd back round his fixed spot to stay in reach; ranged and
   healers stand still and cast. Soaks dodge along the ring, nobody else goes
   over 11 yd from his spot. After it, places stay round the fixed spot until
   he is back.
5. **Divine Sacrifice as the storm lands,** dealt 1.5 s before, another
   paladin's each storm where there is one.

Who soaks when someone is missing: warlock, priest, druid, shaman, mage in
that order, the next living one within a second; a healer only with no ranged
dps. One tank left holds 180 alone; no bot tank: the next ranged does.

**Study claims that did not hold:** bots do not enter the storm at 63% health:
4 of 1,371 non-tanks and no tank were under 80%, so no healer order was built.
Design B has one Divine Guardian paladin, not two. `set behind` is 98 (25H) and
64 (25N) orders a pull, not 40.

**Reader:** `--pace`, one line a change; `--guide` asks for two baits and
soaks on 70/290, names the cover up as a storm lands and grades the gaps
after it.

**Next pulls must show** (each judged alone, `--pace`):

| Change | 25H now → then | 25N now → then | Back out if |
|---|---|---|---|
| Storm inside | melee in reach 32 → 80%; median 3:12 → 3:06 | 23 → 80%; 3:08 → 3:02 | either missed, or over 0.2 deaths a storm (0 now); 5 goes with it. Cross hitting the raid: try 21 yd or 75° first |
| Cover at landing | 0 of 60 → A, C every storm, B its first; few under 35% | same | a Bone Storm death in a window with no cover up (0 now) |
| Outside places | 28 falls → 0 | 12 → 0 | any fall, or a hunter bait parked under 28.1 yd from him |
| Two baits | 8 outside → 2; 2,698 yd between storms → fewer | 8 → 2; 2,193 → fewer | Coldflame ticks on tanks over 4.9 (25H) or 1.5 (25N) a pull |
| `set behind` | 98 → 0 | 64 → 0 | non-tank hits beside a tank over 5 (25H) or 0 (25N) |

Deaths no worse than 14 (25H) and 4 (25N), clean pulls no fewer than 30 and 29.
Spike health differs from those pulls since `3d49bc45e`.

**Places, map 631:** soaks (-421.37, 2211.14, 41.99), (-394.53, 2229.93,
41.99), (-394.53, 2192.35, 41.99) and baits at 31 yd (-390.77, 2240.27),
(-390.77, 2182.01) lie on rings the study checked. To check: baits slid to 37
yd, (-388.72, 2245.91, 41.99) and (-388.72, 2176.37, 41.99).

**Shared code touched:** none. Nothing here has run on a server.
