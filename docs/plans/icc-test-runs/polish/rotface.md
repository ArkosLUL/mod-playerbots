# Polish log: Rotface (25N, 25H)

Trace slug `rotface`, raids `iccn` (25n) and `icch` (25h), DC scenario
`icc-rotface`: the lower spire set done (Marrowgar, Deathwhisper, Gunship,
Saurfang), dropped north of his door at (4445.7, 3095, 360.39); DC engages him
on the main tank; Precious is left alive; the ICC zone buff is off. Comps: 25 2
tanks, 5 healers (decision 61); 10 2 tanks, 2 healers. Tanks: A prot paladin
holds, blood DK kites; B prot warrior holds, bear kites; C prot paladin holds,
bear kites. Reader `tools/botobs/bosses/rotface.py` (`--summary` is
`--births`, `--kiterdeaths` and `--vilegas`; `--grabs` judges r3, `--tanks` r4,
`--kiterdeaths` and `--spread` r5, `--births` `beside`, `--dodges` `stray` and
carrier dodges r6, `--tanks` `taker` r7, `--guide` the guide round, `--guide`
`merge`, `carrier freedom` and `nitro` r8, `--guide` `sacrifice`, `first cure`,
`healers out` and `carrier freedom` r9; r10's `--guide` leaves out infections
the kill removes, r11's carriers confused by Vile Gas and paladins whose Hand
of Freedom is on cooldown; r13's `--guide` `kiter freedom` and `rf.carrier`
`wade`, `first cure` judged on the nearest snapshot, `carrier freedom`'s slow
ending at merge touch; r14's `kiter freedom` only on `kite` or `wade` duty,
`infected defensive` leaving out infections the kill ends inside the 3 s;
r15's `--walks` and `--spread` on places, both also reading older traces),
tests in `tools/botobs/tests/test_rotface.py`.
Mechanics and decisions: `docs/raids/icecrown-citadel/rotface.md`. Older
rounds: `history/rotface.md`.

## State

**Why it is open:** plan decision 418 (the user: too much unneeded walking)
reopens decision 191's done boss for r15 alone: all five of its points, every
size. Other failures are left alone. `merge` and `carrier freedom` are stuck
(three changing rounds each) and stay so (191); the waiver for `first cure`
(177) stands.

**Fight model.** The main tank holds him at his spawn; the kiter (the other
tank) waits at the ooze spot, picks up each Big Ooze and kites it on the 36 yd
ring from the pickup on, counter-clockwise first, which runs the ooze round the
ring (81 degrees in 12 s, median). Mutated Infection every 14 s (6 s by 6:00)
puts a Little Ooze on its victim once cured, lapsed or dead; it never lands on
his victim, so a tank who lost him can get it. Carriers meet the Big Ooze on
its line to its victim and are cured there, and two Little Oozes merging make a
new Big Ooze. That ooze is born on one of the two carriers and swings at once
at the nearest player, 37-64k at 25H: usually the carrier just cured. A Little
Ooze spawned more than 8 yd from the live Big Ooze trails its owner (median 7-8
s); meeting another on the way, it makes an extra Big Ooze, in the raid after a
lapse there. A Big Ooze moves 4 yd/s, so a kiter that stops for a few seconds
is caught. A flood every 25 s covers a quadrant, a third of the outer places
and 100-115 degrees of the kite ring; the kite (about 160 degrees a flood)
outruns it, so a kiter wades 2-4 times a pull (about 1:15-1:20, 1:33, 3:00), on heroic
slowed under 3.5 yd/s by the stacking slow (26 times in 20 of 30 25H pulls on
`852104884`). A flood's ticks name the high stalker that warned; they centre on
the ground stalker nearest it. The north-west high stalker at 152 degrees warns
in every north-west flood but its flood never ticks. A Big Ooze at 5 stacks
explodes: every player and pet is marked, and everyone dodges off the marks and
waits until the last lands, 6-12 s; infections at about 1:59 and 3:17 land
while marks fly, the first with the 2:00 Slime Spray (5 s channel). 25H adds
Vile Gas every ~20 s: Putricide picks among players more than 14.5 yd from
Rotface while 8 stand there, else anyone; the hit set (8 yd round the victim)
is fixed at the cast and lands 3-4 s later; gas and its carriers' pulses
confuse, slow and root (no mechanic, so no freedom lifts them); a confused
player casts nothing of its own, and a confused main tank loses his hold, so
he swings 46-51k at the next on threat. Divine Sacrifice and Hand of Freedom
share the 1.5 s global cooldown a busy tank or healer paladin is often on; Hand
of Freedom's own is 25 s. Abolish Disease ticks for 12 s and cures a
re-infected player wherever it stands; a low-health Divine Shield, Ice Block
or Cloak of Shadows from a class strategy strips it where it stands. The kill
removes every infection with time left 0-0.5 s before the trace's end record.
The move lock holds a bot's new walk of the same priority behind the one under
way, up to 5 s: 25H carrier re-aims waited a median 3.1 s on `347e9b710`.
A ranged deals 14.9k dps standing and 6.9k walking at 25H (10.5k and 4.9k at
25N), and ranged deal 47% of the raid's damage. What kills 25H raids on
`9aed8c1b4`: Big Ooze melee 14 of 33 deaths; Vile Gas 7; his melee 6. At 25N
Big Ooze melee, 17 of 22.

**Compositions** (10 pulls per design, five healers at 25) on `9aed8c1b4`,
round 14's Rotface code: 25N all kills, clean A 10, B 10, C 10, 22 deaths (A
6, B 8, C 8), median 4:15; 25H all kills, clean A 10, B 10, C 9, 33 deaths (A
11, B 3, C 19; icch24 (C) 10), median 3:56. Both sizes meet the done rule.

**Mechanics missed** (decision 131; `--guide` on `9aed8c1b4`, pulls failing of
10, A/B/C): 25H infected defensive 0/0/1 (icch3), carrier freedom 1/0/0
(icch1), sacrifice 0/1/0 (icch29); 25N first cure 1/2/0 (iccn2, iccn22,
iccn23). Lust, healers out, kite, kiter freedom, merge (97% and 99%) and nitro
pass every pull at both sizes.

**Walking** (`--walks` on `9aed8c1b4`, share of living time, 25H / 25N):
ranged 28.7% / 27.8%, healers 27.2% / 22.3%, melee 12.2% / 11.5%, tanks 40.0%
/ 39.7% (kiting 23). Of 25H ranged: back after a dodge 9.4, new place 6.9,
first place 2.8, the dodges 7.8, carrying 1.5.

**Open failures, ranked** (25H deaths over 30 pulls on `9aed8c1b4`, then
`347e9b710`):

1. The walking itself (r15, untested).
2. Big Ooze melee 14 in 11 pulls (41); 25N 17 in 14 (22). Merge misses 25H 9
   of 290 infections ending while a Big Ooze lived (25 of 476), 25N 5 of 346.
   Stuck.
3. Vile Gas 7 (17). His melee 6 in 3 pulls (15); 25N 5 at 0:01 (DC engages
   from 27 yd).
4. Explosion 4 (4), Ooze Flood 1 (0), Radiating Ooze 1 (4).
5. First cure at 25N, 3 pulls (0 on `347e9b710`); not traced.
6. Floods the bots never see flooding (Round 12, history): cause unknown.

**Fixes in place:**

- r1-r7, holding (evidence in history): heroic outer holders out of his pick
  range in dodges (`out`) and walks to a place (r1, partial); healers outer at
  3+ healers (r2); heroic melee and his tank dodge inside his pick range
  (`in`, r2); the merge pair shields (`rf.shield`, r2, partial); no debuffs or
  snare-target taunts on other attackers while he is live (r3); the main tank
  hands the kite back (`ElectKiter`, r4); the kiter kites a Big Ooze on it
  within 15 yd before a pickup and its dodges clear its oozes by 11 yd (r5,
  not in A); an infected carrier keeps 10 yd off a stray (r6, in part); a lone
  bot tank takes him (`rf.taker`, r7). Replaced by r15: the return to a bot's
  own ring (r2), the heroic overflow spots (r5), a healer taking a ranged's
  slot (r10).
- guide: kite from the pickup; first infection cured away from others;
  healers outer at 3+ healers; Heroism 5 s in; Divine Sacrifice
  (`rf.sacrifice`); infected defensive.
- r8: carriers meet a moving Big Ooze on its line to its victim; Nitro Boosts
  for a carrier that can't reach it in time and the kiter in swing reach; Hand
  of Freedom on a slowed carrier (`rf.carrierfreedom`). Holds, partial: merge
  25H 64% to 83% on `f094c7a60`.
- r9: Divine Sacrifice in the cast's last 2.5 s, above the dodge: holds, every
  explosion through `347e9b710` but `852104884`'s wipe.
- r10, holding: priests' Cure Disease first; generic party Hand of Freedom
  blocked; DK runic power kept for Anti-Magic Shell or Icebound Fortitude; the first carrier's ring point from its own
  bearing, 13.5 yd clear, cure 12 yd clear (in part, misses then under marks,
  the spray and spacing).
- r11: a walking carrier ignores a mark more than 2.5 s from landing that its
  straight walk leaves before then; the first carrier's ring point latched;
  others' dodges keep 12 yd off it while they can. Holds: no mark
  back-and-forth among misses since `5d8570dba`.
- r13: the first carrier's point within its reach and with a walk clear of
  the spray, unspaced before the fallback; ring walks wait while they cross
  the spray. Holds on `347e9b710`: first cure 25H 106 of 108, 25N 98 of 98, no
  spray back-and-forth left. A carrier above 50% wades a flood to its Big Ooze
  once waiting would lapse it (decision 164): holds, merge 25H 88% to 95%, 25N
  94% to 98%, `wade` rows in nearly every pull, no Ooze Flood death. A
  near-rooted kiter freed anywhere, a non-tank paladin bot walking to 25 yd of
  it from beyond 30 (decision 178): holds, 25H 4 of 4 freed (7 of 26), Big Ooze
  swings on kiters under a flood slow 22 to 5 (25N 6 to 0), median Hand 5.1 to
  1.8 s after the slow.
- r14: a carrier bound for a ring point turns at once to a new point (its own
  walk's booking lowered a step, like Blood-Queen's walk) and stops once its
  cure duty stands; every dodge try with its walk across no hazard keeps 12 yd
  off a first carrier's point before any try without. Holds: 25H first cure 77
  of 77 (106 of 108); 25N 86 of 89 (98 of 98), its 3 misses untraced.
- r15 (decision 418): places instead of slots, kept until a flood, puddle or
  his range takes them; dodges that end on one (`RotfacePlaces.cpp`,
  `rf.place`). Untested; back-out conditions in Round 15.

**Tried and rejected:**

- Stepping out of the gas after the cast: the hit set is fixed then (321 of
  327 within 8 yd of the victim hit, almost none beyond).
- Any stand against the opening swing: the Big Ooze is born on a carrier, so
  a carrier is 0-2 yd from it whatever the kiter does (kiter 2-16 yd off on
  icch5's five births on `0f8518b8e`).
- Holding a Big Ooze under 3 stacks at the ooze spot (from the rebuild to r7):
  two thirds of the kiter's swings; the video guide kites at once.
- Carriers aimed at the kited ooze's current spot (to r7): a tail chase at 3
  yd/s that lapsed 16 yd short (Round 8).
- The sheet's fixed back-and-forth kite arc (decision 105): floods wet
  100-115 degrees of the kite ring and move on every 25 s, and a turn back
  past the ooze in the 19.5 yd between the outer ring and the wall put the
  kiter 0.3-6.7 yd from it with its aura at 23-30 yd.
- Curing the first carrier only within 2.5 yd of the ooze spot (guide round to
  r8): marks and the spray held carriers 6-10 yd off it until the infection
  lapsed (Round 9).
- The first carrier's ring point near the ooze spot (r9): its walk across the
  room met the 2:00 spray and the first explosion's marks, and the dodges sent
  it back and forth until it lapsed (Round 10).
- The first carrier's ring point picked again each tick from the bearing it
  walked on (r10): the point swung and sent the walk across the room's centre
  (Round 11).
- Fixed slots on two rings (to r14): every dodge cost a walk back, every flood
  a swap, and at 25N each ranged on an inner slot was placed anew each 200 ms
  (Round 15).
- An outer edge of 22 yd for the places (r15's replay): walks 0.3 points more
  than 21.5 and closes to the 13.5 yd a first carrier's point needs.

**User answers in force:** the ICC decisions in `icc-test-runs.PLAN.md`: zone
buff off; the loop runs without asking; 61, two tanks and five healers at 25,
two and two at 10; 62, the video guide is the main tactic source; 16, the two
players of a merge that makes a new Big Ooze take a physical immunity (own,
else a paladin bot's Hand of Protection, else none); 17 replaced by the guide
round: healers with ranged on the outer ring at 3+ healers on every
difficulty; 22, with 2 healers they stay inside; 36 (overflow spots) and 73
(two rings) replaced by 418, the places; 52, once no tank holds him for 2 s,
the other tank takes him and hands the oozes to a DK or paladin damage dealer;
105, the fixed kite arc only if our route is the cause; 106, Hand of Freedom (not
Protection) on a slowed carrier; 114, Nitro Boosts only where the run decides
a death; 131, every mechanic in every pull, so a missed one is fixed even
where the done rule is met; 164, a carrier above 50% health whose infection
would otherwise lapse may wade a flood to merge with a Big Ooze trailing
through it, freed by Hand of Freedom (built r13); 177, the `first cure` stuck
waiver above; 178, the nearest non-tank paladin bot with Hand of Freedom ready
walks to 25 yd of a kiter slowed near to a root, casts and goes back, keyed on
the slow at every difficulty (built r13). Done call: 8 of 10 clean per roster
design at 25N and at 25H, then the 10N and 10H checks; 25N met on every build
from `e01f91cf8` to `9aed8c1b4`; 25H met on `f6aff54e5` (A 9, B 9, C 9),
`5d8570dba` (A 9, B 8, C 10), `347e9b710` (A 8, B 10, C 9) and `9aed8c1b4` (A
10, B 10, C 9), not on `f12edcb70` (A 9, B 7, C 9) or `852104884` (A 8, B 7, C 9).

**Open questions:** none. Whether `merge` and `carrier freedom` get more rounds
was closed by 191, unbuilt; the traced next causes are in Round 14 (history).

## Round 15 (build `9aed8c1b4`)

Decision 418: halve the walking, points (a) to (e), 25N and 25H. `9aed8c1b4`
runs round 14's Rotface code. Read: `w198-rotface-25h-job43.md`,
`w198-rotface-25n-job42.md`, all 60 traces through `--guide` and the new
`--walks`, and a replay of the healers' and ranged's stands over the same
floods, sprays, oozes, marks and gas (scratch).

Deaths by mechanic: 25H Big Ooze melee 14 (11 pulls), Vile Gas 7, his melee 6
(3), explosion 4, Ooze Flood 1, Radiating Ooze 1; not clean icch24 (C) 10.
25N Big Ooze melee 17 (14), his melee 5.

**Verdict on r14:** holds at 25H (first cure 30 of 30 pulls, 77 of 77); 25N
missed one in iccn2, iccn22 and iccn23, not traced, as 418 leaves other
failures alone.

**Causes:**

- (a) After each dodge the stand walked back to its slot: 145 walks a pull at
  25H, 10.9 yd each, 9.4 of the ranged's 28.7 points.
- (b) Outer slots 9.5 yd apart hold 13; every flood sent 4-5 holders to an
  overflow spot and back: 105 of the 151 changes a pull.
- (c) The nearest dry slot is as often ahead of the flood as behind: 657 of
  1461 walks out of a flood at 25H ended in the quarter flooding next.
- (d) First slots: a healer's left the widest gap to the others wherever it
  stood, a ranged's was the nearest of 13 still free, up to 42 yd off (418).
- (e) `AssignSlots`' `settle`: `moves = used[id] || ownRing(member,
  RF_INNER_SLOTS + 1)` is true for anyone whose own ring is the outer, so on
  normal, with no overflow spots, each ranged on an inner slot was unplaced at
  each 200 ms refresh and took the nearest slot anew, stack holders swapping
  with them: 1496 changes a pull at 25N (337 to 2673). Replayed from the code:
  1859.

**Fix** (`RotfacePlaces.cpp` new; `RotfaceStands.cpp`, `RotfaceHazards.cpp`,
`RotfaceState.cpp`, `RotfaceTick.cpp`): one place per healer and ranged,
priced by walk, crowding, the next flood and the healers' cover of the kite
ring; a dodge walks to that place when its walk is clear (`place`) or ends on
a spot it can keep (`stay`). Rules and numbers: the boss doc, Places and
Dodge. The first carrier's point, the kiter's 32.5 yd keep-out and lane, the
cure walks and the main tank are untouched; places end at 22 yd, 14 from the
kite ring.

**Replay** (old rules / new; ranged, healers, without carrying): 25H 24.1%,
21.8% / 12.7%, 12.1%; 25N 29.3%, 19.0% / 10.5%, 9.9%. Place changes with a
walk 147 / 79 and 1859 / 84; flood walks ending ahead 14% and 15%; gas hits a
cast 2.45 / 2.04; kiter out of heal reach 3.9% / 0.4% and 3.7% / 0.1%. The old
rules replay about 10% under the traces.

**Reader:** `--walks` (per role the share of living time spent walking, by
purpose; place changes by reason; flood exits; the kiter's heal cover);
`--spread` lists places.

**Damage uptime:** halving the walk moves about 14% of the ranged's time from
6.9k to 14.9k dps, some 4% more raid damage: kills near 3:47 at 25H (3:56) and
4:04 at 25N (4:15).

**Next window** should show, per `--walks`: ranged and healers about 15% at
25H and 13% at 25N; about 80 place changes a pull; at most 20% of flood walks
ending where it floods next; the kiter without a healer in 40 yd at most 3%;
gas hits a cast at most 2.45 (`--vilegas`); `healers out`, `first cure` and
`merge` holding; the medians above.

**Back out or retune** (`RotfacePlaces.cpp`; `RF_PLACE_OUT` in
`RotfaceCommon.h`): ranged or healers still over 20%: read which purpose,
before any number; gas hits over 2.6 a cast or Vile Gas deaths over 12 at 25H:
`CROWD_COST` 3 to 5; kiter without a healer over 5%: `HEAL_GAP_COST` 3 to 5;
Radiating Ooze deaths over 4 at 25H: `RF_PLACE_OUT` 21.5 to 20; explosion
deaths over 4 at 25N: `SPACING_NORMAL` 5 to 6.5; a clean count under 8 in a
design from ranged or healer deaths: back to the slots (revert r15), keeping
(e)'s cause fixed.
