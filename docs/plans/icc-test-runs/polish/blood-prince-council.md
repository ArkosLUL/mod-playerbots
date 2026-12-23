# Polish log: Blood Prince Council (25N, 25H)

Trace slug `blood-prince-council`, raids `iccn` (25n) and `icch` (25h), DC
scenario `icc-blood-prince-council`: no boss set done (the council checks none),
dropped at (4590, 2769, 361.16); the intro starts at 100 yd and the princes
stand up about 15 s later, then DC engages an attackable prince on the main
tank, which pulls all three (confirmed on the first pulls); the room's
Darkfallen despawned, the gallery's (z 384.7) not; the ICC zone buff off at
25N, 30% on every member and pet at 25H (decision 205, from `72e8bfe59`).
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
or cleave on one turns him on its caster, and an owner that never hits an
idle prince holds him on taunts alone against healing threat split over all
three. A taunt lends a prince for 3 s; then threat decides (110% of the
victim's to take him in melee range, 130% at range). Roster at normal
(decisions 79, 80): the second tank (A: blood DK, B and C: bear druid) on
Keleseth at the stair foot, the main tank on Valanar and Taldaram on top of
the stairs. At 25H (decision 161, r15) the main tank on Valanar, the second
on Taldaram at node 5, a stand-in on Keleseth. The stand-in (also with one
living tank): DK DPS, paladin DPS, warlock, other ranged. Taldaram's swings
reach 45-49k, a non-tank's whole health. Keleseth casts from 10 yd, so he
stops about 13 yd off his victim. His Empowered Shadow Lance (95-100k raw,
65% kept per Shadow Resonance stack, every 2.4 s) one-shots any non-owner it
turns on, and the owner at 2 stacks or under 75% health at 3. A nucleus
spawns every 10-15 s, 35-60 yd from him, lives 75 s and takes whoever last
hit it directly, a cleave or Swipe off Keleseth included. An immunity to
melee drops Keleseth and the nuclei off their victim. Heroic Shadow Prison
ticks only on a moving player and grows each moving second, gone after 10 s
still. A Shock Vortex lands on a random player, so often on the stack or a
tank spot, and knocks back within 12 yd for 30 s. A Kinetic Bomb landing
throws the tanks within 50 yd 34-36 yd (heroic 42), out of healer reach, and
knocks the stack; every damaging hit lifts a bomb, and a pet or bot following
one up reaches the Blood-Queen (z 402), whose engage teleports the raid out. A
Ball of Flame spawns over Taldaram as the cast starts, marks a player outside
10 yd of him and chases 3 s later by 1000 threat on the mark, which a live
Misdirection or Tricks of the Trade passes on; after that it follows threat,
so healing threat switches it (106 of 134 25H Infernos on `72e8bfe59`,
nearly all to a healer), and it can pass to a totem or pet. Flames hits
15 yd round the victim, so a stacked victim must walk, and a mark that walks
toward the ball before the chase brings it into the raid. Each Empowered
Flare hit on a member takes one of an Inferno's 25 stacks (4800 each at
25H): three soakers on the path bring it to the plain 12k.

**Compositions on `50b75b0cb`** (10 pulls per design; 25H split, decision
161, with decision 205's buff since `72e8bfe59`): 25N kills 9, 10, 10,
clean 9, 10, 10, at the done rule (also met on `490b0daf0`, `72e8bfe59`,
`eb505e4c1`, `ab30657c7`, `347e9b710`, `852104884`, `5d8570dba`,
`f12edcb70`, `4f95646ef`, `ba0a7ffd7`, `f1cd37a61`). 25H kills A 10, B 10,
C 10, clean A 5, B 10, C 10 (`490b0daf0`: kills 7, 9, 8, clean 7, 6, 7);
B and C meet the rule, A does not. 25N clean over the builds, oldest first:
A 7, 8, 9, 7, 10, 7, 7, 8, 10, 10, 9, 10, 9, 10, 9, 9; B 6, 9, 7, 9, 10,
6, 9, 10, 9, 10, 9, 10, 10, 10, 8, 10; C 6, 10, 8, 10, 8, 9, 7, 10, 10,
10, 10, 9, 8, 10, 9, 10. 25H Empowered Shadow Lance a pull from
`ab30657c7`: 7.2, 7.4, 2.6, 3.5, 1.6. No multi-build regression.

**Open failures, ranked by pulls missed** (decision 131; `--guide` FAIL of
30, 25N/25H, on `50b75b0cb`; deaths 25N/25H):

1. `idle princes` (new in r21, decision 265): a median 113 casts a pull on
   an idle prince by non-owners at both, mostly healers' wands and pets
   (picked r21).
2. `vortex spread` 30/30: capacity; decisions 162 and 185 built, one node
   short even so. Empowered Shock Vortex -/6 (6 pulls).
3. `kinetic bombs` 30/28.
4. `hymn on landing` 19/16: dealt on 15 of 71 and 15 of 81 landings
   hitting 3 or more (picked r20, r21).
5. `nucleus thefts` 9/22, `nucleus stacks` 7/13, `lance externals` 12/9,
   `keleseth heals` 5/6; Empowered Shadow Lance 5 (2)/48 (14), 12 of the
   25H on turns off a stand-in 44-61 yd away (decision 256, built r21).
6. `inferno away` 12/11, `aura mastery` 1/1, `inferno soak` 1/0; Flames
   21 (1)/6 (2).
7. `stair-top tanks` 3/10; `shadow prison` 0/5, deaths -/7 (5).
8. `vortex dodge` 5/7.
9. `prince holds` 0/1, `tank jobs` 0/1, `stacks` 0/2; Taldaram melee 4/2,
   Valanar melee 2/0. `divine guardian`, `sparks dispels`, `nitro boosts`,
   `opening` pass every pull; `heroism` n/a in 32 of 60 (Q r21).

**Fixes in place** (each held unless said):

- r1-r2: nuclei grabbed by a damaging spell; hands off (nucleus the
  owner's, bomb its shooter's and duty pet's in the window), room box pick,
  Starfall and non-tank Death and Decay blocked. Thefts not down then.
- r3: bomb height over its own target, in-reach shooter first, walk into
  reach before the window, DoTs on attackers and Blade Flurry held.
- r4: heroic split (decision 18). Replaced in r10 by decisions 79-80; back
  at 25H in r15 (161).
- r5: a stand-in with a nucleus in reach holds still for its hit.
- r6: Keleseth's melee owner let go at 15 yd; a ball on a bot's totem or
  minion chases that bot.
- r7: stand-in order DK, paladin, warlock (decision 32).
- r8: grab casts face the nucleus; no Hand of Protection on an owner; pet
  splash autocasts held within 12 yd of a nucleus.
- r9: Keleseth's owner walks for nuclei in his phase too.
- guide: lance externals, Aura Mastery at Inferno balls, Divine Sacrifice
  at Empowered Shock Vortex, other tanks' area hits held near nuclei, the
  Inferno victim's straight step away, a heroic button on lethal Shadow
  Prison moves. `divine guardian` held; the rest still fail (list above).
- r10: stacks, stair-top tanks, opening spots, Keleseth heal focus, Divine
  Hymn after landings, Nitro Boosts.
- r11: Taldaram on Valanar's tank at normal: held. Stair-top tank at a
  vortex's edge and reader rules: held. Hymn stops a moving priest: partial.
- r12: Misdirection and Tricks of the Trade blocked: held. Inferno
  keep-out and wait: held (25N Flames deaths 108 to 14). A ball victim
  moves only for its ball: `inferno away` unchanged. `lead`: partial.
- r13: heroic Shadow Prison rest for non-owners: held. Melee dodge into
  melee range, `rejoin`: partial. Idle princes taunted first: not enough.
- r14: taunts by the spell's reach and waiting, Righteous Defense: partial.
  Heroic stand-in stays (decision 154): held for Prison (Q17).
- r15: 161 (25H split): held for its cause. 162 (stage nodes 48-49):
  taken, sharing barely down. 163 (owners rest): owner Prison deaths 30 to
  26. Reader `tank jobs` counts Keleseth's stand-in.
- r16: owners build threat before their first spot walk (`bpc.lead`):
  held. Decision 185: built as meant, sharing partial.
- r17: decision 195, the 25H melee stand-in's walk-in (`bpc.walkin`): held
  for its cause; the stand-in still dies of low stacks.
- r18: stand walks round a live Shock Vortex, hopping where no one point
  clears both legs (`bpc.detour`): held (`vortex dodge` fails 26/25 to
  10/7, Shock Vortex hits on members 637/508 to 199/234, none left on an
  `around` or `hop` walk). Reader `aura mastery`, `inferno away`: held.
- r19: a stand or nucleus walk no detour clears waits while its bot is
  clear (`wait`); melee rejoin for a line through a vortex; soakers dealt
  only from bots that reach the path. Vortex part held (stand walks in on
  `blocked` 46/36 to 1/0); soak part partial, its refused walks fixed r20.
- r20: Divine Hymn dealt per landing in the duty tick (`bpc.hymn`,
  `bpc.hymncast`), the priest's cast broken; a ball or soak walk turning
  over 45 degrees clears the movement lock. Walk part held (turned
  refusals 154/226 ball, 3/62 soak to 0/0; Flames 27/35 to 21/6); Hymn
  part partial: a dealt priest casts, but landings went unseen (r21).
- r21: landing also read off a bomb dead or gone under 6 yd over its
  target; decision 256 (`bpc.regain`), 266 (`bpc.massdispel`), 265 (hands
  off idle princes, pets too; a skull on one ignored). Reader `--idle`,
  `--guide` `idle princes`, `--standins` regain walks, `--dispels` Mass
  Dispels. Pending.
- 2026-12-23, outside the rounds (user): the Inferno victim takes a
  healthstone on a lethal catch with no button (`bpc.flame`
  `healthstone`). Pending.

**Tried and rejected:**

- Taunting nuclei (pre-r1): a taunt lends one for 3 s, then it drifts to a
  healer.
- Holding Keleseth's tank's area damage (r2 review): a held nucleus loses
  about 2.5% health a second whoever holds it against 1% untouched, and no
  Swipe landed on one on `6fb528b18`, so it only cost the tank threat.
- A warlock as the first 25H stand-in (r5-r7): 26-31k health, it died
  holding Keleseth on all 30 pulls on `4f95646ef` and `ba0a7ffd7`; decision
  32 put the DK first.
- A DPS warrior on Taldaram (r10, decision 79): one swing of his out-hits
  its health; it died in all 60 pulls on `f094c7a60`. Backed out at normal
  (80, r11) and heroic (137, r12).
- One tank on Valanar and Taldaram at 25H (137, r12-r14): paired swings
  killed it in 14 of 30 pulls on `f12edcb70` and on `852104884`.
- `opening` (r12 `lead`, r13 order, r14 reach and Righteous Defense):
  stuck on its old causes, Valanar's tank dead under both princes at
  0:03-0:04 and a taunt-cooldown gap; split away at 25H by 161.

**User answers in force:** the ICC decisions in `icc-test-runs.PLAN.md`: 1,
zone buff off at normal; 205, 25H with the 30% zone buff on every member and
pet; 7, two tanks for every boss but Deathwhisper (no lane proposes a
third); 61, five healers at 25, two tanks and two healers at 10; 23, on
normal, while the tank holding Valanar and Taldaram is over 20 yd off his
spot, the healers at his spot walk to within 36 yd of him; 30, a change runs
at every difficulty unless its mechanic is heroic-only or normal loses by
it; 32, the stand-in order; 51, the stuck rule waived for 25H Keleseth's
Empowered Shadow Lance while each round's fix holds for its own cause; 77,
healers and ranged stack in Keleseth's and Taldaram's phases; 78, Valanar
and Taldaram tanked on top of the stairs; 79, a tank on Keleseth (the blood
DK where a design has one), the other on Valanar; 80, Taldaram on Valanar's
tank at normal; 111, opening spots before the pull; 112, healers focus
Keleseth's tank early; 113, a priest's Divine Hymn after a bomb landing;
114, Nitro Boosts only where the run decides a death; 131, every mechanic in
every pull: polished only when the done rule holds and every `--guide` check
passes in every pull it applies to (a wrong check is fixed in the reader);
153, the Inferno keep-out stays; 154, the heroic stand-in stays where its
last grab left it, walking only for nuclei and back into healer reach; 161,
25H split (a tank each on Valanar and Taldaram, a DK DPS stand-in on
Keleseth); 162, more stage nodes within reach, navprobed before the merge;
163, an owner rests at 6 Prison stacks outside Keleseth's phase, nucleus
walks included (all three built r15); 185, while Valanar is empowered,
ranged leave nodes 5, 8, 14 and 15 to melee runners and take nodes 20-28 yd
off him (built r16); 186, 10H keeps one tank on Valanar and Taldaram; 195,
in his phase Keleseth's heroic stand-in walks into his melee reach once per
hold and fights him there, 154 still holding outside his phase (built r17
for melee stand-ins); 256, the stand-in walks back into taunt range once
Keleseth has been off it 5 s (lane may tune), once per loss; 257,
decisions 23, 153, 161, 163 and 185 lane may tune; 265, casts on idle
princes fixed as botched; 266, a priest Mass Dispels Glittering Sparks
once 3 or more carry it (lane may tune), single dispels for fewer (256,
265, 266 built r21).
Done call: 8 of 10 clean per roster design at 25N and 25H, then the 10N and
10H checks.

**Open questions:**

- Q (r21): reset spell cooldowns and Sated before each council pull? The
  pools run Putricide just before, so Divine Hymn (8 min) was on cooldown
  at 20 25N and 16 25H landings with no deal on `50b75b0cb`, and `--guide`
  `heroism` read n/a (none cast) in 32 of 60 pulls. A real raid reaches
  the council well past both. Recommendation: yes, in the scenario setup
  for every boss, not in the strategy.

## Round 21 (build `50b75b0cb`)

Read: window reports `w156-blood-prince-council-25n-job3.md` and
`-25h-job4.md` (60 pulls); every trace through `--guide`, `--hymns`,
`--refused`, `--standins`, `--idle` (new); `--flicks` and `--infernos` on
the wipes and lance pulls; scratch scans of each landing's bomb life
against its deal, of Hymn cooldowns at landings, of casts on idle princes.

**Deaths** (25N/25H, pulls): Flames 21 (1)/6 (2), Empowered Shadow Lance
5 (2)/48 (14), Taldaram melee 4/2 (1), Valanar melee 2/0; 25H also Shadow
Prison 7 (5), Empowered Shock Vortex 6 (6), Shadow Lance 1. iccn1 wipe:
two Inferno balls (3:06.9, 3:21.9) with no soaker dealt, 23 stacks left,
21 dead. 25H A not clean in icch4 (6), 16 (8), 19 (14), 22 (14), 28 (7).

**Verdict on r20**, per composition: walk part held at both: `--refused`
turned ball refusals 154/226 to 0/0, turned soak 3/62 to 0/0; Flames
27 (3)/35 (8) to 21 (1)/6 (2). Hymn part partial at both: `hymn on
landing` 17/16 to 19/16. A dealt priest casts (`bpc.hymncast` `due`), but
only 15 of 71 and 15 of 81 landings hitting 3 or more got a deal.

**Stuck check:** `hymn on landing` picked r20 and r21, a new cause each
time; nothing three rounds running.

**Picked: `hymn on landing` (19/16).** Bombs whose snapshots ran about
5 s past the blast were dealt 9 of 9 (25H) and 7 of 10 (25N); bombs gone
at the blast 5 of 68 and 3 of 39, those 5 from a neighbouring landing
(icch4 1:08.75 vanished, no deal until the 1:13.5 bomb that lived). Cause:
`Scan` (`State/BloodPrincesTick.cpp`) read a landing only off an alive
bomb going `UNIT_FLAG_NOT_SELECTABLE`, 1 s after the blast; the blast
strips the absorb, shots kill the bomb, and `collect` drops the dead.
Second cause, not the lane's: Hymn on cooldown from the pool's Putricide
pull at 20/16 of the no-deal landings (iccn29: both priests at Putricide
2:12; Q r21).

Change: `Scan` keeps each live bomb's height over its target
(`BombRise`); one missing from the next scan, last seen under 6 yd, counts
as landed. Also opens Nitro's `thrown` window at the blast.

**Picked: Empowered Shadow Lance at 25H, stand-in far off (decision
256).** `--flicks`: icch19 DK Ichtal 54-59 yd off Keleseth, 10 killed;
icch16 Ichqal 44-58 yd, 6; icch22 paladin Ichxan, 4. `UpdateStand` gave
the heroic stand-in no stand once he left it, and reach is blocked
(`icc bpc stand-in stay`). Change: `KelesethRegain`
(`Jobs/BloodPrincesStands.cpp`): 5 s after he leaves it, a Tank stand
25 yd off him on its side until its taunt reaches him in sight (30 yd
without one), once per loss, waiting while a vortex covers the point
(`bpc.regain`). Heroic only, as 154 is. icch28 (stand-in 13-20 yd off,
flicks onto braked ranged) is the r17 walk-in gap, not this.

**Picked: `idle princes` (decision 265).** `--idle`: a median 113 casts a
pull at both (54-304), Shoot by healers most, then pets (Claw, Shadow
Bite, Fire Blast, Mirror Image Frostbolt), executes. Cause: `HandsOff`
(`Jobs/BloodPrincesTargets.cpp`) covered bombs and nuclei only. Change:
a prince without his Invocation is hands off to all but his owners, to
every minion; an owner's pet pick is the empowered prince; a skull counts
only on the empowered prince.

**Built: decision 266.** `AssignMassDispel` (`Jobs/BloodPrincesDispels.cpp`):
one priest, not on Hymn, soak, scatter, ball or bomb, covering 3 or more
carriers within 15 yd of one it reaches, kept while it does; it stops its
walk and casts; covered carriers get no single dispel.

Every mode for all but the regain walk. Reader: `--idle` and `--guide`
`idle princes` (at most 10 a pull, 1.5 s grace after a `bpc.phase` step),
`--standins` regain walks, `--dispels` Mass Dispels; tests and the
synthetic pull carry `bpc.regain` and `bpc.massdispel`.

Retunes: none. New numbers: 25 yd regain point (5 yd inside a 30 yd
taunt; back out to 22 yd if `--standins` shows under half its regain
walks reaching taunt reach), 6 yd landing height (the reader's).

Not root-caused: `vortex spread` (capacity), `kinetic bombs`, nucleus
checks, `inferno away`, iccn1's unsoaked balls, `stair-top tanks`.

**Next window should show:** `--hymns` a deal on nearly every landing
hitting 3 or more with a priest's Hymn ready, `hymn on landing` far under
19/16; `idle princes` passing nearly every pull; `--standins` `back in
taunt reach` on 25H stand-ins, 25H Empowered Shadow Lance under 48 and A
clean 8 or more; `--dispels` Mass Dispels cast, `sparks dispels` passing;
`--refused` no turned refusal; no rise in kill time, Flames, Shadow
Prison or prince melee deaths. 25N at the done rule.

Shared code: none.

**Review.** `Scan` skips a bomb gone 59 s after it was first seen: an
unexploded bomb despawns at 60 s with no blast, under 6 yd in 7 of the 60
pulls, which read as a landing. `--idle` and `idle princes` count Searing
Totem attacks apart (the totem takes the nearest enemy itself; hands off
leaves totems out): alone over 10 in 27 of the 60 pulls.
