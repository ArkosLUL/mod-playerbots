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

**Compositions on `347e9b710`** (10 pulls per design; 25H split, decision
161): 25N kills A 10, B 9, C 10, clean A 9, B 9, C 10, under the done rule
(also met on `852104884`, `5d8570dba`, `f12edcb70`, `4f95646ef`,
`ba0a7ffd7`, `f1cd37a61`). 25H kills A 1, B 2, C 1, clean B 1, C 1 (1, 0, 3
on `852104884` with one tank on Valanar and Taldaram; 4, 4, 5 on
`f1cd37a61` under decision 18's split). 25N clean over the builds, oldest
first: A 7, 8, 9, 7, 10, 7, 7, 8, 10, 10, 9; B 6, 9, 7, 9, 10, 6, 9, 10, 9,
10, 9; C 6, 10, 8, 10, 8, 9, 7, 10, 10, 10, 10.

**Open failures, ranked by pulls missed** (decision 131; `--guide` FAIL of
30, 25N/25H, on `347e9b710`; deaths a pull 25N/25H):

1. `vortex spread` 30/30: capacity. Melee runners sharing 336 of 711 (25N),
   290 of 584 (25H); decision 185 built r16, one node short even so.
2. `kinetic bombs` 26/30; Kinetic Bomb 0.07/1.8.
3. `aura mastery` 25/24.
4. `vortex dodge` 24/22; Shock Vortex -/0.5, Empowered Shock Vortex
   0.1/0.7.
5. `inferno away` 17/23, `inferno soak` 0/2; Flames 0.47/1.8.
6. `lance externals` 10/30, `keleseth heals` 2/19, `nucleus thefts` 6/19,
   `nucleus stacks` 6/16; Empowered Shadow Lance 0.07/9.0 (25H 270, 98 on
   `852104884`), Shadow Lance 0.03/1.3: the 25H stand-in holds Keleseth on
   Dark Command alone (Q17).
7. `shadow prison` -/27; deaths -/4.6, owners 26 of 138.
8. `hymn on landing` 9/8, `stair-top tanks` 3/12.
9. Prince melee at 25H: `tank jobs` and `prince holds` 0/14 (A 4, B 7,
   C 3), each Keleseth's stand-in at 41-80%; pairs killed a tank in 7 of 30
   25H pulls, each after the other tank fell. Taldaram melee 0.53/5.0,
   Valanar melee 0.53/3.2.
10. `opening` 3/10 (25H B 2, C 8: the owner's walk off its taunt, r16),
    `stacks` 1/4.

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
- r16: owners build threat before their first spot walk (`bpc.lead`);
  decision 185 (ranged 20-28 yd off Valanar in his phase). Pending.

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
off him (built r16); 186, 10H keeps one tank on Valanar and Taldaram.
Done call: 8 of 10 clean per roster design at 25N and 25H, then the 10N and
10H checks.

**Open questions:**

Answered: Q17 plan decision 195 (option a).

- Q17: at 25H Keleseth's DK stand-in stays where its last grab left it
  (154) while he casts from 13 yd, so it lands one or two Icy Touches a
  phase (median about 50k dealt) and holds him on Dark Command alone; each
  time a taunt's 3 s ends, braked DoTs and pets pass it (193 flicks on
  `347e9b710`). Empowered Shadow Lance killed 270 there: 71 stand-ins, 80
  others while a stand-in lived, 103 others within 15 s of one dying; the
  first DK stand-in died to it in about 19 of 30 pulls, to Prison in 6.
  (a) In his phase the stand-in walks into his melee reach once per hold
  and fights him there (154 kept outside his phase), (b) it fights from
  its spot in Frost Presence (threat +45%, damage taken -10%), little
  damage to multiply, or (c) leave it. Recommend (a): its full damage is
  threat no braked bot passes, for one walk of about 10 yd.

## Round 16 (build `347e9b710`)

Read: window reports `w151-blood-prince-council-25n-job3.md` and
`-25h-job4.md` (60 pulls); every trace through `--guide`, `--standins`,
`--scatter`; `--opening` and `--flicks` on the 25H pulls and on iccn12,
iccn16; scratch scans of the first 15 s (prince victims, owner hits and
walks), Empowered Shadow Lance deaths against stand-in lives, stand-in
damage dealt, flicks by class, Prison deaths by role, node distances from
Valanar's spot.

**Deaths a pull** (25N/25H): Empowered Shadow Lance 0.07/9.0, Taldaram
melee 0.53/5.0, Shadow Prison -/4.6, Valanar melee 0.53/3.2, Flames
0.47/1.8, Kinetic Bomb 0.07/1.8, Shadow Lance 0.03/1.3, Empowered Shock
Vortex 0.1/0.7, Shock Vortex -/0.5. 25N: one wipe (iccn23, B). 25H: 26
wipes at 29-34 deaths; kills icch2 and icch6 clean, icch25 10, icch26 13.

**Verdict on r15** (25H, A/B/C):

- 161 held for its cause: `tank jobs` and `prince holds` failed 4/7/3
  (25 and 20 of 30 on `852104884`), each Keleseth's stand-in at 41-80%;
  pairs killed a tank in 7 of 30 (14), each after the other fell;
  Taldaram melee deaths 287 to 149, Valanar's 261 to 97. Kills 1/2/1 (4
  again). Empowered Shadow Lance deaths 98 to 270: Q17.
- 162 partial: node 48 taken by 39 (25N) and 20 (25H) runners, 49 by 30
  and 15; melee runners sharing 367 of 698 to 336 of 711 (25N), 338 of 607
  to 290 of 584 (25H); `vortex spread` 30/30 both.
- 163 partial: owner Prison deaths 30 to 26; 25H Prison deaths 107 to 138
  (healers 50, ranged 45, melee 17, owners 26), pulls longer (median 3:40
  to 4:29).

**Stuck check:** `opening` was stuck after r12-r14 on Valanar's tank dying
under both princes. At 25H it now fails 10 of 30 (3 on `852104884`) from a
cause 161 brought: the second tank taunts Taldaram and walks to node 5.
Fixed as part of 161, not a fourth try at the old causes. Empowered Shadow
Lance: stuck rule waived (51); its cause is plan-level (Q17).

**Picked:**

1. The owner's first walk. 25H Taldaram turned on healers at 4.0-5.0 s for
   3.1-5.3 s in 10 pulls (B 3, C 7), a healer dead in 9: the bear Growled
   him at about 1.3 s, walked for node 5 landing one Maul, and the lend
   ran out with healing threat ahead; design A's DK Icy Touched on the way
   (2.3 s at most). 25N iccn12 (Taldaram after Righteous Defense) and
   iccn16 (Keleseth) the same. Cause: `UpdateStand` walks an owner to its
   spot as soon as every prince it owns is on it, a taunt's lend included.
   Fix: `LeadsOwnPrinces` (`Jobs/BloodPrincesTanks.cpp`, `ThreatLead` 1.5
   on an idle prince, 1.1 on the empowered one, as a melee bot needs 110% to
   take him); until an owner first parks on its spot with its current set, it
   walks only on that lead or 6 s after it got them all, and fights where
   it stands short of that (`Stand::arrived`, `holdingMs`, probe
   `bpc.lead`). Every difficulty (decision 30). Review: the 25H stand-in
   never waits (`StandInStays`): its stand is the walk back into healer
   reach, which mostly ends short of its spot, so each flick would restart
   the hold; `--opening` lists a `go` only after a `wait`.
2. Decision 185. `AssignSlots`: in Valanar's phase a ranged bot takes the
   nearest node 20-28 yd (hunters 32) off him and keeps one down to 18;
   stage nodes cost 1000, so a ranged bot takes one only with no other
   free. `UpdateScatter`: a ranged runner takes no node under 20 yd off
   him. Capacity: the band holds 4, 13, 21 (23.4 yd) and 20, 22, 42 (27 yd)
   off the stage against 10 ranged (A, B) or 9 (C), so 3-4 take stage
   nodes 43, 46, 47 (23.4 yd) or 48, 49 (27 yd); 5, 8, 14, 15, 44 and 45
   are then the runners'. Node 47 lies about 54 yd from healer node 3.

Not root-caused: `kinetic bombs`, `aura mastery`, `vortex dodge`, `inferno
away`, `lance externals`, `hymn on landing`, nucleus thefts and stacks,
`stair-top tanks`, 25H `stacks`.

**Changed** (`src/Ai/Raid/ICC/BloodPrinces/`, nothing shared):
`Jobs/BloodPrincesTanks.cpp`/`.h`, `Jobs/BloodPrincesStands.cpp`,
`State/BloodPrincesState.h`. Reader: `--opening` lists `bpc.lead` changes,
with a test. No new fixed coordinates.

**Next window should show:** `--opening` `bpc.lead` `wait` on owners from
their taunt, then `go` within 6 s; 25H Taldaram off a tank about 1 s at
most and `opening` failing well under 10; no healer dead to a prince in the
first 15 s. `--scatter` no ranged runner under 20 yd off Valanar, fewer
melee runners sharing than 336 of 711 and 290 of 584; ranged on stage
nodes only as overflow, no ranged deaths out of healer reach there. 25N at
the done rule.

**Question:** Q17 (State).
