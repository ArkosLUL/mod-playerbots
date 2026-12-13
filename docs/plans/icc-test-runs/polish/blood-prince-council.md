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
throws the tanks within 50 yd 34-36 yd, out of healer reach, and knocks the
stack; every damaging hit lifts a bomb, and a pet or bot following one up
reaches the Blood-Queen (z 402), whose engage teleports the raid out. A Ball
of Flame spawns over Taldaram as the cast starts, marks a player outside
10 yd of him and chases 3 s later by 1000 threat on the mark, which a live
Misdirection or Tricks of the Trade passes on; after that it follows threat,
so healing threat switches it (106 of 134 25H Infernos on `72e8bfe59`,
nearly all to a healer), and it can pass to a totem or pet. Flames hits
15 yd round the victim, so a stacked victim must walk, and a mark that walks
toward the ball before the chase brings it into the raid. Each Empowered
Flare hit on a member takes one of an Inferno's 25 stacks (4800 each at
25H): three soakers on the path bring it to the plain 12k.

**Compositions on `72e8bfe59`** (10 pulls per design; 25H split, decision
161, first run with decision 205's buff, so 25H is not like-for-like): 25N
kills 10, 10, 10, clean 10, 10, 10, at the done rule (also met on
`eb505e4c1`, `ab30657c7`, `347e9b710`, `852104884`, `5d8570dba`,
`f12edcb70`, `4f95646ef`, `ba0a7ffd7`, `f1cd37a61`). 25H kills A 9, B 10,
C 9, clean A 7, B 8, C 5 (`eb505e4c1` unbuffed: kills 3, 4, 0, clean B 3);
B meets the rule. 25N clean over the builds, oldest first: A 7, 8, 9, 7, 10,
7, 7, 8, 10, 10, 9, 10, 9, 10; B 6, 9, 7, 9, 10, 6, 9, 10, 9, 10, 9, 10,
10, 10; C 6, 10, 8, 10, 8, 9, 7, 10, 10, 10, 10, 9, 8, 10.

**Open failures, ranked by pulls missed** (decision 131; `--guide` FAIL of
30, 25N/25H, on `72e8bfe59`; deaths a pull 25N/25H):

1. `vortex spread` 30/30: capacity; decisions 162 and 185 built, one node
   short even so. Empowered Shock Vortex -/0.43.
2. `kinetic bombs` 28/29 (no bomb deaths). On `eb505e4c1` 61 of 151 25H
   landings had the duty bot out of reach as the window opened.
3. `inferno away` 14/19, `aura mastery` 1/4; Flames -/1.23 (37 in 4
   pulls): soakers that could not reach the path (picked r19).
4. `lance externals` 17/11, `nucleus thefts` 6/17, `nucleus stacks` 5/11,
   `keleseth heals` 0/9; Empowered Shadow Lance 0.03/2.57 (77 in 16 pulls).
5. `hymn on landing` 13/15: every fail is a pull with no Divine Hymn cast
   at all (cooldowns reset between pulls).
6. `vortex dodge` 10/7 (26/25): r18 held; the rest picked r19.
7. `stair-top tanks` 3/7; `shadow prison` -/9, deaths -/0.63.
8. Prince holds at 25H: `prince holds` 0/3, `tank jobs` 0/2. Taldaram
   melee 0.1/0.33, Valanar melee 0.07/0.1.
9. `stacks`, `opening`, `divine guardian`, `inferno soak`, `sparks
   dispels`, `nitro boosts` pass every pull.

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
  clear (`wait`); melee rejoin also for a line through a vortex, via the
  detour; soakers dealt only from bots that reach the path, again on a
  victim switch. Reader `--vhits`, `--infernos` soak columns. Pending.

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
for melee stand-ins).
Done call: 8 of 10 clean per roster design at 25N and 25H, then the 10N and
10H checks.

**Open questions:** none.

## Round 19 (build `72e8bfe59`)

Read: window reports `w154-blood-prince-council-25n-job3.md` and
`-25h-job4.md` (60 pulls); every trace through `--guide`; scratch scans
(now the reader's `--vhits` and `--infernos` soak columns) of each Shock
Vortex hit's way in, of each Inferno ball's soakers, Flare hits and stacks
left, of dealt soakers' reach to the path, of `blocked` detour spans, and of
Divine Hymn casts after landings.

**Deaths a pull** (25N/25H): Empowered Shadow Lance 0.03/2.57, Flames
-/1.23, Shadow Prison -/0.63, Empowered Shock Vortex -/0.43, Taldaram melee
0.1/0.33, Valanar melee 0.07/0.1, Glittering Sparks -/0.1. 25N: 30 kills,
all clean. 25H: wipes icch10 (A, one Inferno killing 12 at 2:11, then the
raid) and icch27 (C, Empowered Shadow Lances from 0:51); kills over 5 deaths icch19, 25
(A), icch11, 23 (B), icch9, 12, 18, 24 (C); icch18 lost 15 to one Inferno,
icch12 8 to three.

**Verdict on r18 (stand walk detours):** held. `vortex dodge` passing per
composition, 25N A 9, B 4, C 7 of 10, 25H A 9, B 6, C 8 (4 and 5 of 30 on
`eb505e4c1`); Shock Vortex hits on members 637 to 199 (25N), 508 to 234
(25H); no hit left on an `around` or `hop` walk. 25N held the done rule.

**Stuck check:** `vortex dodge` picked r18 and r19; Empowered Shadow Lance
waived (51); nothing picked three rounds running.

**Picked: `vortex dodge`'s rest.** `--vhits` (25N/25H): a stand walk in 51/64,
46/36 on a `blocked` detour (5/28 on `none`); melee reach walking in 59/38,
80 of the 97 with the prince over 17.5 yd off the vortex, so the line, not
the end, crossed it (Taldaram 39, Keleseth 36, Valanar 16); knocked in by
a bomb 37/50, an empowered vortex 15/25, a vortex 6/24; nucleus walks in
10/9; dodges 10/9. `blocked` spans: 225, median 0.66 s, 193 with two
vortices up, 142 with the bot clear of every vortex, 5 scattering. Causes:
`FindBpcVortexDetour` (`Jobs/BloodPrincesVortex.cpp:276`) walks straight on
`blocked` (305); nucleus walks never asked it; `NearVortex` (58) held melee
only for a prince near a vortex, so reach took the straight line past one.

Change: `FindBpcVortexDetour` returns `Straight`, `Via` or `Wait`; with no
detour, a bot 12.5 yd clear of every vortex outside a scatter stops
(`IccBpcWalkAction::HoldForVortex`, `bpc.detour` `wait`), else walks
straight (`blocked`). `IccBpcNucleusAction` detours and waits too.
`NearVortex` also holds a melee bot whose line to its prince cuts deeper
into a vortex; `RejoinSpot` takes the nearest clear spot in range straight,
else via the detour (`PlanDetour`, shared with the stand walk).

**Picked: Flames (25H).** `--infernos`: 134 explosions, 106 switched
victim; of 117 balls with 3 of 3 soakers hit, one left stacks (icch10:
Taldaram dragged within 16.9 yd of the stacked victim, 5 Flares, 20 left, 12
dead); of 16 with fewer, 7 did, 24 deaths (icch18 4:26: 1 of 3, 7 Flares,
18 left, 15 dead, two soakers about 22 yd off the path with no soak point in
reach; icch12: 0, 2 and 1 of 3, 14, 10 and 13 left). Cause: `AssignSoak`
(`Jobs/BloodPrincesFlames.cpp:118`) ranked bots by distance to the line
(142) whether or not any soak point was in reach, and dealt once per ball
(129), never on its victim switch.

Change: `AssignSoak` deals only bots `PlaceOnPath` finds on the path or able
to reach a point in time, by walk, melee first, and deals again when the
ball's victim changes (`BpcState::soakVictim`). Stack distance (27 yd off
Taldaram's spot, about 10 yd of soak path) not asked: 116 of 117 fully
soaked balls left no stacks.

Every mode: Shock Vortex and Inferno balls are in all four. Reader:
`--vhits` (new section), `--infernos` soakers hit, Flares, stacks left;
tests.

Not root-caused: `vortex spread` (capacity), `kinetic bombs`, `inferno
away`, the lance and nucleus checks, `hymn on landing` (the hymn's
conditions met, no cast), `stair-top tanks`, `shadow prison`, the 28 25H
stand walks in on `none`.

**Next window should show:** `--vhits` no stand walk in on `blocked`
(46/36), `bpc.detour` `wait` rows, melee walking in far under 59/38,
nucleus walks in under 10/9; `vortex dodge` passing over 20 and 23 of 30;
`--infernos` 3 of 3 soakers hit on nearly every ball, under 8 left with
stacks, 25H Flames deaths under 37; no rise in Shadow Prison or prince
melee deaths. 25N at the done rule.

Shared code: none.
