# Polish log: Blood Prince Council (25N, 25H)

Trace slug `blood-prince-council`, raids `iccn` (25n) and `icch` (25h), DC
scenario `icc-blood-prince-council`: no boss set done (the council checks none),
dropped at (4590, 2769, 361.16); the intro starts at 100 yd and the princes
stand up about 15 s later, then DC engages an attackable prince on the main
tank, which pulls all three (confirmed on the first pulls); the room's
Darkfallen despawned, the gallery's (z 384.7) not; the ICC zone buff is off.
Comps (decision 61): 25 2 tanks, 5 healers; 10 2 tanks, 2 healers. Reader
`tools/botobs/bosses/blood_prince_council.py` (`--summary` is `--swings`,
`--lances`, `--climb` and `--landings`; `--guide` checks the video guide's
and the sheet's tactics), tests in
`tools/botobs/tests/test_blood_prince_council.py`. Mechanics and decisions:
`docs/raids/icecrown-citadel/blood-prince-council.md`. Older rounds:
`polish/history/blood-prince-council.md`.

## State

**Fight model.** The Invocation sits on Valanar 0:00-0:45, then moves every
46 s to Keleseth or Taldaram at random, the other, Valanar again. Only the
empowered prince takes damage; damage on the others becomes threat, so a DoT
or cleave on one turns him on its caster. Roster from round 10 (decisions
79-80, every difficulty): the second tank (A: blood DK, B and C: bear druid)
on Keleseth at the stair foot, the main tank on Valanar on top of the stairs,
a DPS warrior on Taldaram 13.5 yd south of him (each 25 design's arms
warrior: the pools' fury drops out of the 25; the 10s have none, so their
main tank holds both). A stand-in takes Keleseth only with one living tank:
DK DPS, paladin DPS, warlock, other ranged. Keleseth casts from 10 yd, so he
stops about 13 yd off his victim. His Empowered Shadow Lance (95-100k raw,
65% kept per Shadow Resonance stack, every 2.4 s) one-shots any non-owner it
turns on, and the owner at 2 stacks or under 75% health at 3. A nucleus
spawns every 10-15 s, 35-60 yd from him, lives 75 s and takes whoever last
hit it directly, a cleave or Swipe off Keleseth included. An immunity to
melee drops Keleseth and the nuclei off their victim. Heroic Shadow Prison
ticks only on a moving player and grows each moving second, gone after 10 s
still. A Kinetic Bomb landing throws the tanks within 50 yd 34-36 yd, out of
healer reach; every damaging hit lifts a bomb, and a pet or bot following
one up reaches the Blood-Queen (z 402), whose engage teleports the raid out.
A Ball of Flame chases its victim by threat, which can pass to a totem or
pet; Flames hits 15 yd round the victim, so a stacked victim must walk.

**Compositions on `f1cd37a61`** (10 pulls per design, the old jobs: 25H
split with a DK stand-in): 25N kills 30 of 30, clean A 10, B 10, C 8 (done
rule met, also on `4f95646ef` and `ba0a7ffd7`); 25H kills A 4, B 4, C 5,
clean A 3, B 2, C 4, median 29.5 deaths a pull. 25N clean over the builds
up to `f1cd37a61`, oldest first: A 7, 8, 9, 7, 10; B 6, 9, 7, 9, 10; C 6,
10, 8, 10, 8.

**Open failures, ranked** (deaths on `f1cd37a61`):

1. Empowered Shadow Lance 182 (25H, 20 of 30 pulls; 25N none). Owner
   stacks age out (r9 cut it), healers rarely had the owner topped under 3
   stacks (8 of 30 pulls, r10), walks stack Shadow Prison (Q9).
2. Shadow Prison 175 (25H, 26 of 30), mostly after the owners fell.
3. Prince melee 121 (25H Taldaram 59, Valanar 49; 25N 13), mostly after an
   owner fell. Round 10 puts an arms warrior on Taldaram (Q10).
4. Flames 55 (25H 44, 25N 11 on one pull): an Inferno victim near the
   melee takes them with it; a tank victim cannot walk off.
5. Shadow Lance 42, Kinetic Bomb 28 (25H, 16 of 30 pulls).

**Fixes in place** (each held unless said):

- r1-r2: nuclei grabbed by a damaging spell; hands off (nucleus the
  owner's, bomb its shooter's and duty pet's in the window), room box pick,
  Starfall and non-tank Death and Decay blocked. Thefts not down then.
- r3: bomb height over its own target, in-reach shooter first, walk into
  reach before the window, DoTs on attackers and Blade Flurry held.
- r4: heroic split (decision 18): one killing double swing in 30 pulls
  against 18 on 14. Replaced in r10 by decisions 79-80.
- r5: a stand-in with a nucleus in reach holds still for its hit.
- r6: Keleseth's melee owner let go at 15 yd; a ball on a bot's totem or
  minion chases that bot.
- r7: stand-in order DK, paladin, warlock (decision 32). Partial; since r10
  only with one living tank.
- r8: grab casts face the nucleus; no Hand of Protection on an owner; pet
  splash autocasts held within 12 yd of a nucleus.
- r9: Keleseth's owner walks for nuclei in his phase too. Verdict on
  `f1cd37a61`: held. Owners took 116 of 195 nuclei spawned in his phase at
  25H (21 of 172), 91 of 125 at 25N (19 of 130); aged-out beams 109 of 315
  lost at 25H (70 of 123); 25H ESL deaths 236→182.
- guide: lance externals, Aura Mastery at Inferno balls, Divine Sacrifice
  at Empowered Shock Vortex, other tanks' area hits held near nuclei, the
  Inferno victim's straight step away, a heroic button on lethal Shadow
  Prison moves. Verdict on `f1cd37a61` (`--guide` pass counts of 10, A B
  C): `divine guardian` held, 10 10 10 at both sizes (was 0 of 4 pulls);
  `aura mastery` partial, 25N 6 6 4, 25H 1 2 1; `lance externals` failed,
  25H 1 1 4; `inferno away` failed, 25N 3 2 1, 25H 5 3 1; `nucleus
  thefts` failed at 25H, 3 1 4; `shadow prison` flat, 25H deaths a pull
  median about 5 with buttons above 0.
- r10: stacks, stair-top tanks, sheet tank jobs, opening spots, Keleseth
  heal focus, Divine Hymn after landings, Nitro Boosts. Pending.

**Tried and rejected:**

- Taunting nuclei (pre-r1): a taunt lends one for 3 s, then it drifts to a
  healer.
- Holding Keleseth's tank's area damage (r2 review): a held nucleus loses
  about 2.5% health a second whoever holds it against 1% untouched, and no
  Swipe landed on one on `6fb528b18`, so it only cost the tank threat.

**User answers in force:** the ICC decisions in `icc-test-runs.PLAN.md`: zone
buff off; 7, two tanks for every boss but Deathwhisper; 61, five healers at
25, two tanks and two healers at 10; 23, on normal, while the tank holding
Valanar and Taldaram is over 20 yd off his spot, the healers at his spot walk
to within 36 yd of him; 30, a change runs at every difficulty unless its
mechanic is heroic-only or normal loses by it; 32, the stand-in order (now
only with one living tank); 51, the stuck rule waived for 25H Keleseth's
Empowered Shadow Lance while each round's fix holds for its own cause; 62,
after round guide one window for kill data, then no polish round until the
user says; 77, healers and ranged stack in Keleseth's and Taldaram's
phases; 78, Valanar and Taldaram tanked on top of the stairs; 79, a tank on
Keleseth (the blood DK where a design has one), the other on Valanar, a fury
warrior on Taldaram, replacing 18's heroic split and 32's stand-in on a
two-tank raid; 80, 79 at normal too, backed out at 25N if a window puts it
under its done rule; 111, opening spots before the pull; 112, healers focus
Keleseth's tank early; 113, a priest's Divine Hymn after a bomb landing;
114, Nitro Boosts only where the run decides a death. Done call: 8 of 10
clean per roster design at 25N and 25H, then the 10N and 10H checks; 25N
met it on `4f95646ef`, `ba0a7ffd7` and `f1cd37a61`; 25H not.

**Open questions:** Q9 (round 9), the heroic stand-in's walks, now only
with one living tank. Q10 (round 10), a DPS warrior on Taldaram.

## Round 10 (build `f1cd37a61`)

Read: window reports `w144-blood-prince-council-25n-job11.md` and
`-25h-job12.md` (60 pulls), every trace in them through `--guide` and
`--beams`, the pools' rosters (`dc_roster_iccn*`, `icch*`), snapshots of the
princes' and the raid's positions on the stairs and stage, prince melee
hits by victim role, and Nitro Boosts auras (54861).

**Deaths by mechanic a pull** (25H, 30 pulls): Empowered Shadow Lance 6.1
(20 pulls), Shadow Prison 5.8 (26), Taldaram melee 2.0, Valanar melee 1.6,
Flames 1.5, Shadow Lance 1.4, Kinetic Bomb 0.9 (16). 25N: 0.9 a pull, Flames
11 on one pull, Valanar melee 7, Taldaram melee 6, Empowered Shock Vortex 2.

**Picked:** the user's change set, decisions 77-80 and 111-114, all built
at every difficulty and size. Findings before building:

- 111: the boss doc's "pre-pull stands would catch bots walking through"
  came from the r9 rebuild plan without a trace behind it; it means a stand
  opened before the engage would walk bots inside the princes' 23 yd aggro
  (detection 20 plus three levels) and pull them. Built as Festergut's:
  only nodes, and straight walks, 26 yd (aggro, combat distance, 3 yd) off
  every idle prince. Of the 28 yd ranged nodes round the new Valanar spot
  only 13, 20 and 42 clear, so most open where the raid stood.
- 79/80: no 25 design brings a fury warrior (the pools carry arms and fury;
  the 25 drop the fury) and no 10 design a DPS warrior. Built per decision
  30: the arms warrior takes the job; none, Valanar's tank holds both.
  Risk, the source of Q10: prince melee hit non-tanks for a median 37.7k
  (Taldaram) and 44.6k (Valanar) at 25N against a DPS warrior's 35.3k
  health (36.8k at 25H); at 25H a DPS warrior took 45.8k and 58.6k single
  swings; on tanks the medians are 20.5k (25N) and 29-31k (25H).
- 114: at 25H 45 of 137 landings found the duty bot out of reach as its
  window opened (median walk 32 yd), tanks were thrown 202 times, Valanar's
  tank was 125 spans over 20 yd off his spot, 127 s with no healer near,
  dying in 18. No Nitro was spent in the council.

**Changed** (`src/Ai/Raid/ICC/BloodPrinces/`, nothing shared):

- Stacks (77): in Keleseth's and Taldaram's phases healers and ranged take
  the node nearest their stack; ball victims search 22 yd, crowd node 28.
- Stair-top tanks (78): Valanar's spot is node 9, Taldaram's node 5; the
  melee field is the stage behind them (new nodes 43-47); the old Valanar
  spot stays as node 42.
- Tank jobs (79/80): `AssignTanks` as the State roster; a warrior taunts
  only in Defensive Stance.
- Opening (111): `TickBpcOpening` deals tanks and Valanar-phase slots
  before the pull; stands open once the group is alive, past its buff grace
  and blessed, on clear nodes only; `icc bpc opening still` holds the rest.
- Keleseth heals (112): `icc bpc keleseth heal` (`bpc.kheal`).
- Divine Hymn (113): the priest raid cover after a bomb goes unselectable.
- Nitro (114): `icc bpc nitro` on a thrown owner walking back and a far
  bomb walk (`bpc.nitro`).
- Reader: seven `--guide` lines, `tank jobs`, `stair-top tanks`, `stacks`,
  `opening`, `keleseth heals`, `hymn on landing`, `nitro boosts`, with
  tests. Baselines on `f1cd37a61`: the first three fail everywhere;
  `opening` 25N 30, 25H 10 6 10; `keleseth heals` 25H 2 3 3; `hymn on
  landing` 25H 1 6 0; `nitro boosts` n/a.

**New coordinates** (not navprobed here): Valanar's spot (4678.38,
2762.50, 364.086) and Taldaram's (4678.38, 2749.00, 363.798), lattice nodes
9 and 5; stacks (4666.69, 2782.75, 362.267) node 21 and (4655.00, 2762.50,
361.189) node 13; node 42 (4655.00, 2749.00, 361.187), the old Valanar spot;
stage nodes 43-46 (4690.07, 2742.25 / 2755.75 / 2769.25 / 2782.75,
364.086) and 47 (4701.76, 2762.50, 364.086), from trace positions there.

**Next window should show:** 25N still at 8 of 10 clean per design (else
decision 80 backs out); `--guide` passing `tank jobs`, `stair-top tanks`,
`stacks`, `opening` everywhere, `keleseth heals` on most 25H pulls, `hymn
on landing` on most pulls with a landing, `nitro boosts` with every use
`thrown` or `bomb`; 25H ESL deaths under 182 and Kinetic Bomb under 28;
`--offspot` shorter spans; the arms warrior's deaths to Taldaram's melee
(Q10).

**Questions** (each keeps the current tactic until answered):

- Q10: Taldaram on the arms warrior or back on Valanar's tank? His melee
  out-hits a DPS warrior's health on non-tanks (above), so the warrior may
  die in the first seconds he holds Taldaram, and Taldaram then walks into
  the raid. Recommend: keep it for one window and back it out to Valanar's
  tank at both sizes if the warrior dies to Taldaram's melee in most pulls;
  the split's point, no double swing on one tank, comes back only with a
  second real tank.
