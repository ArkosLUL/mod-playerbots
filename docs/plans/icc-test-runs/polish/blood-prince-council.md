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
so healing threat switches it, and it can pass to a totem or pet. Flames
hits 15 yd round the victim, so a stacked victim must walk, and a mark that
walks toward the ball before the chase brings it into the raid.

**Compositions on `ab30657c7`** (10 pulls per design; 25H split, decision
161): 25N kills 10 each, clean A 10, B 10, C 9, under the done rule (also
met on `347e9b710`, `852104884`, `5d8570dba`, `f12edcb70`, `4f95646ef`,
`ba0a7ffd7`, `f1cd37a61`). 25H kills A 2, B 0, C 1, clean A 2 (1, 2, 1 on
`347e9b710`; 1, 0, 3 on `852104884` with one tank on Valanar and Taldaram;
4, 4, 5 on `f1cd37a61` under decision 18's split); closest B 7%. 25N clean
over the builds, oldest first: A 7, 8, 9, 7, 10, 7, 7, 8, 10, 10, 9, 10;
B 6, 9, 7, 9, 10, 6, 9, 10, 9, 10, 9, 10; C 6, 10, 8, 10, 8, 9, 7, 10, 10,
10, 10, 9.

**Open failures, ranked by pulls missed** (decision 131; `--guide` FAIL of
30, 25N/25H, on `ab30657c7`; deaths a pull 25N/25H):

1. `vortex spread` 30/30: capacity. Melee runners sharing 391 of 733 (25N),
   240 of 549 (25H); decisions 162 and 185 built, one node short even so.
2. `kinetic bombs` 29/30; Kinetic Bomb -/2.7.
3. `inferno away` 20/27, `inferno soak` 0/5; Flames -/2.2.
4. `aura mastery` 22/25.
5. `vortex dodge` 23/22; Shock Vortex -/0.6, Empowered Shock Vortex
   0.03/0.47.
6. `lance externals` 16/23, `keleseth heals` 3/19, `nucleus thefts` 6/20,
   `nucleus stacks` 7/14; Empowered Shadow Lance 0.13/7.2 (25H 217, 270 on
   `347e9b710`), Shadow Lance 0.03/1.3: the 25H stand-in holds Keleseth on
   Dark Command alone (decision 195, built r17).
7. `shadow prison` -/29; deaths -/3.6.
8. Prince holds at 25H: `prince holds` 0/19 and `tank jobs` 0/17, each on
   Keleseth (his stand-in at 17-81%); pairs killed a tank in 4 of 30 25H
   pulls (7 on `347e9b710`). Taldaram melee 0.17/5.1, Valanar melee
   0.07/4.6.
9. `hymn on landing` 16/7, `stair-top tanks` 4/12.
10. `stacks` 1/5, `divine guardian` 0/2.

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
  Prison moves. `divine guardian` held (60 of 60 on `852104884` and
  `347e9b710`); the rest still fail in a third to most pulls (list above).
- r10: stacks, stair-top tanks, opening spots, Keleseth heal focus, Divine
  Hymn after landings, Nitro Boosts.
- r11: Taldaram on Valanar's tank at normal: held (`tank jobs` 30/30 25N).
  Stair-top tank at a vortex's edge and reader rules: held. Hymn stops a
  moving priest: partial.
- r12: Misdirection and Tricks of the Trade blocked: held. Inferno
  keep-out and wait: held (25N Flames deaths 108 to 14). A ball victim
  moves only for its ball: `inferno away` unchanged. `lead`: partial.
- r13: heroic Shadow Prison rest for non-owners: held (25H Prison deaths
  272 to 96; 138 on `347e9b710`). Melee dodge into melee range, `rejoin`:
  partial. Idle princes taunted first: not enough.
- r14: taunts by the spell's reach and waiting, Righteous Defense: partial.
  Heroic stand-in stays (decision 154): held for Prison, but it lands no
  threat on Keleseth (Q17).
- r15: 161 (25H split): held for its cause (`tank jobs` 25H fails 25 to 14,
  Valanar and Taldaram melee deaths 548 to 246), Empowered Shadow Lance
  deaths 98 to 270. 162 (stage nodes 48-49): taken, sharing barely down.
  163 (owners rest): owner Prison deaths 30 to 26. Reader `tank jobs`
  counts Keleseth's stand-in.
- r16: owners build threat before their first spot walk (`bpc.lead`):
  held (`opening` 0/30 both, 25H Taldaram off a tank 1.2 s at most).
  Decision 185 (ranged 20-28 yd off Valanar in his phase): built as meant,
  sharing partial (25N up, 25H down).
- r17: decision 195, the 25H melee stand-in's walk into Keleseth's melee
  reach once per hold in his phase (`bpc.walkin`). Pending.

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

**User answers in force:** the ICC decisions in `icc-test-runs.PLAN.md`: zone
buff off; 7, two tanks for every boss but Deathwhisper (no lane proposes a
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

**Open questions:** none (Q17 answered by decision 195, built r17).

## Round 17 (build `ab30657c7`)

Read: window reports `w152-blood-prince-council-25n-job3.md` and
`-25h-job4.md` (60 pulls); every trace through `--guide`, `--opening`,
`--scatter`, `--standins`, `--flicks`, `--swings`; scratch scans of the
stand-in in Keleseth's phases (hold share, distance to him, walks by
action) and of ranged nodes' distance off Valanar at each Empowered Shock
Vortex landing.

**Deaths a pull** (25N/25H): Empowered Shadow Lance 0.13/7.2, Taldaram
melee 0.17/5.1, Valanar melee 0.07/4.6, Shadow Prison -/3.6, Kinetic Bomb
-/2.7, Flames -/2.2, Shadow Lance 0.03/1.3, Shock Vortex -/0.6, Empowered
Shock Vortex 0.03/0.47, Glittering Sparks -/0.43. 25N: no wipe, iccn6 (C)
a kill with 7 (Keleseth's tank to Empowered Shadow Lance at 3:43). 25H: 27
wipes at 29-33 deaths; kills icch4 4, icch7 5 (A), icch27 7 (C); icch11 (B)
wiped at 7%.

**Verdict on r16:**

- `bpc.lead` held: `opening` failed 0 of 30 at 25N and 25H (3 and 10 on
  `347e9b710`); 25H Taldaram off a tank 0-1.2 s in the first 15 s (3.1-5.3
  s in 10 pulls), no death in the first 15 s. Keleseth still leaves the 25H
  stand-in for a healer about 4 s between its taunts there, no deaths.
- 185 built as meant: no ranged runner on a node under 20 yd off Valanar;
  ranged on held nodes at the landings 20-28 yd off him 649 of 766 (25N),
  614 of 837 (25H; 46 under 18 yd with Valanar dragged off his spot since
  the deal); ranged on stage nodes 325 and 274 times. Melee runners sharing
  336 of 711 to 391 of 733 (25N), 290 of 584 to 240 of 549 (25H): partial;
  `vortex spread` 30/30 both.

**Stuck check:** `vortex spread` was picked in r15 (162) and r16 (185),
both plan decisions, not this round. Empowered Shadow Lance: waived (51).

**Picked: decision 195.** On `ab30657c7` (54 Keleseth phases at 25H)
Keleseth sat on a stand-in 76% of his phase, a median 13.2 yd off it, within
5 yd 10% of that (per pull a median 6%; the 25N tank 53%); 153 flicks, 134
onto braked bots; `tank jobs` and `prince holds` failed 17 and 19 of 30,
each on Keleseth. The stand-in's walks in his phase: nucleus 451, dodge 92,
stand 87. Cause: `icc bpc stand-in stay` holds its reach and charge, so it
casts Icy Touch and Death Coil from where his chase stops; his
`AttackStartCaster(who, 10.0f)` chase has no minimum range, so he never
backs off a victim that closes in.

Change (`Jobs/BloodPrincesStands.cpp` `KelesethWalkIn`,
`State/BloodPrincesState.h`): while Keleseth is empowered and on a heroic
melee stand-in (DK, paladin) that has not stood in his melee reach since he
turned on it, its stand is the point at its melee range less 1.5 yd off him
on its side, at the floor's height there, held while a Shock Vortex covers
it; reaching melee range ends the walk for that hold (`bpc.walkin` `walk`,
`wait`, `in`, `none`), and a new hold or phase starts it again. The walk
back into healer reach keeps precedence, and the walk-in counts as staying
for its 36/38 yd hysteresis. A ranged stand-in keeps staying: its damage is
full from range. Nucleus walks outrank the stand (priority 7 against 4), so
a cut walk-in resumes; once in, a nucleus walk leaves it 13 yd off until the
next hold (once per hold, as decided). Heroic only: 154's stay is, and the
normal stand-in already fights in melee. Reader: `--flicks` adds the
owner's melee share in his phase, `--standins` `walked in N of M`, tests.

Not root-caused: `kinetic bombs`, `inferno away`, `aura mastery`, `vortex
dodge`, `lance externals`, `keleseth heals`, `hymn on landing`, nucleus
thefts and stacks, `stair-top tanks`, `stacks`, `shadow prison`, 25H
Keleseth on healers in the opening.

**Next window should show:** `--standins` `walked in` for most walks the
25H DK stand-in starts; `--flicks` it within 5 yd of him well over 6% of
his phase per pull, under 153 flicks; 25H Empowered Shadow Lance deaths
under 217, `tank jobs` and `prince holds` failing under 17 and 19; no rise
in stand-in Prison deaths (`--prison`). If nucleus walks keep it off him
most of his phase, the next question is a walk-in after each grab. 25N at
the done rule (its path unchanged).

Shared code: none.
