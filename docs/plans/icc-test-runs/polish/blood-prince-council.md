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

**Compositions on `490b0daf0`** (10 pulls per design; 25H split, decision
161, with decision 205's buff since `72e8bfe59`): 25N kills 10, 9, 10,
clean 9, 8, 9, at the done rule (also met on `72e8bfe59`, `eb505e4c1`,
`ab30657c7`, `347e9b710`, `852104884`, `5d8570dba`, `f12edcb70`,
`4f95646ef`, `ba0a7ffd7`, `f1cd37a61`). 25H kills A 7, B 9, C 8, clean
A 7, B 6, C 7 (`72e8bfe59`: kills 9, 10, 9, clean 7, 8, 5); none meets the
rule. 25N clean over the builds, oldest first: A 7, 8, 9, 7, 10, 7, 7, 8,
10, 10, 9, 10, 9, 10, 9; B 6, 9, 7, 9, 10, 6, 9, 10, 9, 10, 9, 10, 10, 10,
8; C 6, 10, 8, 10, 8, 9, 7, 10, 10, 10, 10, 9, 8, 10, 9. The 25N drop is
the profile of `eb505e4c1` (Flames 0.9, Taldaram melee 0.7 a pull) and 25H
Empowered Shadow Lance runs 7.2, 7.4, 2.6, 3.5 a pull from `ab30657c7`: no
multi-build regression.

**Open failures, ranked by pulls missed** (decision 131; `--guide` FAIL of
30, 25N/25H, on `490b0daf0`; deaths a pull 25N/25H):

1. `vortex spread` 30/30: capacity; decisions 162 and 185 built, one node
   short even so. Empowered Shock Vortex -/0.43.
2. `kinetic bombs` 30/30; Kinetic Bomb -/0.37 (11 in 4 pulls).
3. `hymn on landing` 17/16: a Hymn after 20 of 94 and 21 of 129 landings
   hitting 3 or more (picked r20).
4. Flames 0.9/1.17 (27 in 3 pulls, 35 in 8), `inferno away` 9/13, `aura
   mastery` 1/7, `inferno soak` 2/3: paths no soaker reaches, a victim
   walking through its ball, soak walks refused by the lock (picked r20).
5. `lance externals` 14/13, `nucleus thefts` 7/16, `nucleus stacks` 5/11,
   `keleseth heals` 3/8; Empowered Shadow Lance 0.33/3.5 (105 in 12 pulls).
6. `shadow prison` -/12, deaths -/1.1; `stair-top tanks` 6/10.
7. `vortex dodge` 9/3 (r18-r19 held).
8. Prince holds: `prince holds` 0/3, `tank jobs` 0/3. Taldaram melee
   0.67/0.67, Valanar melee 0.23/0.47.
9. `stacks` 0/2, `opening` 1/0; `divine guardian`, `sparks dispels`,
   `nitro boosts` pass every pull.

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
  victim switch. Reader `--vhits`, `--infernos` soak columns. Vortex part
  held (stand walks in on `blocked` 46/36 to 1/0, melee walking in 59/38
  to 12/0); soak part partial: dealt soakers hit, but melee-first dealing
  put soakers on reach walks whose lock refused the soak walk (refused
  1/40 to 31/118).
- r20: Divine Hymn dealt per landing in the duty tick (`bpc.hymn`), the
  priest's cast broken once Hymn is off its global cooldown; a ball or
  soak walk turning over 45 degrees off the walk in flight clears the
  movement lock. Reader `--hymns`, `--refused`. Review: the dealt priest
  needs Hymn's mana, a player's Hymn channel counts, `bpc.hymncast` names
  what holds the dealt priest. Pending.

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

**Open questions:**

- Q (r20): may the 25H stand-in walk into taunt range of Keleseth when he
  sits on someone else outside his phase? Decision 154 lets it walk only
  for nuclei and healer reach; on `490b0daf0` one wipe had him on healers
  from 0:06 with the stand-in parked 44-59 yd off, never back.
  Recommendation: yes, only after he has been off it 5 s, as one walk
  per loss.

## Round 20 (build `490b0daf0`)

Read: window reports `w155-blood-prince-council-25n-job1.md` and
`-25h-job2.md` (60 pulls), `w154` for `72e8bfe59`; every trace through
`--guide`, `--vhits`, `--infernos`, `--standins`; scratch scans (now the
reader's `--hymns` and `--refused`) of each landing's priests, casts and
actions, of soak and ball walks the movement lock refused, of stacked
balls' soakers and victims, of tank deaths after a `bpc.detour` `wait`.

**Deaths** (25N/25H, pulls): Flames 27 (3)/35 (8), Taldaram melee 20
(7)/20 (6), Empowered Shadow Lance 10 (4)/105 (12), Valanar melee 7
(3)/14 (6); 25H also Shadow Prison 33 (12), Shadow Lance 19 (7),
Empowered Shock Vortex 13 (9), Kinetic Bomb 11 (4). 25N: kills 29, clean
26; iccn5 wipe (one Inferno switched to a healer 14.7 yd off, 14 dead,
then the raid), iccn25 10 to one Inferno whose victim walked through it
on the phase stand walk (birth 14.3 yd, chase 4.0). 25H wipes icch16, 19,
20, 27, 28, 30 (icch30: Keleseth on healers from 0:06, stand-in 44-59 yd
off, 13 lance deaths from 1:33).

**Verdict on r19:** vortex part held, per composition: `--vhits` stand
walks in on `blocked` 46/36 to 1/0 (266/98 `wait` notes), melee reach
walking in 59/38 to 12/0, nucleus walks in 10/9 to 3/2, `vortex dodge`
fails 10/7 to 9/3. Waits did not kill tanks: 1 of 12 25N and 0 of 21 25H
tank deaths had a `wait` before them; 25N's are Valanar and Taldaram
swings on the normal main tank (iccn17 1:40, 23.4k + 25.5k from 80%).
Soak part partial: dealt soakers hit nearly always (hit under dealt 1/11
balls), but balls with nobody dealt 12 of 104 and 19 of 135 (0/88, 1/132),
with stacks left 5/104 and 14/135 (1/88, 9/132). The stacked ones had no
bot that could reach the path (iccn5 3:28.987, icch30 3:07.555, icch2
2:03.108) or the victim within 16.5 yd of the ball at the chase (iccn25,
17, 19), so reach-dealing lost none; melee-first dealing did put soakers
on reach walks the lock refused (below).

**Stuck check:** Flames picked r19 and r20; nothing three rounds running.

**Picked: `hymn on landing` (17/16).** `--hymns` on the scan: a Hymn
after 20 of 94 (25N) and 21 of 129 (25H) landings hitting 3 or more.
Every pull has two heal priests. icch4 0:52.240: Icheba in a Prayer of
Healing 0:55.0-0:57.2, Icheac walking with about the same hurt count,
no `icc bpc cast raid cover` from either. Cause: `HymnCoverDue`
(`Jobs/BloodPrincesDefensives.cpp:237` on `fca4e5815`) let each priest
defer to another free one with more hurt or a lower guid, which a priest
mid-cast never answers: `UpdateAI` returns while a cast is preparing
(`src/Bot/PlayerbotAI.cpp:342`), so no trigger runs until it ends.

Change: `AssignHymn` in the duty tick (`State/BloodPrincesTick.cpp`) deals
the landing's Hymn to one priest (`bpc.hymn`, same pick: free, most hurt
in 40 yd, at least 3, lower guid), kept while it stays free, released
when the 4 s window closes; `BreakHealForHymn` requests a spell interrupt
on that priest's preparing cast once Hymn is off its global cooldown;
`HymnCoverDue` fires only for the dealt priest.

**Picked: soak and ball walks refused (Flames).** `--refused` (25N/25H):
soak walks refused while turning over 45 degrees 3/62 (0/21 on
`72e8bfe59`), under reach melee 28 and stand walks 25 at 25H; soak moves
ok to refused 5/31 and 33/118 (10/1, 27/40). Ball-victim walks refused
turning 154/226 (139/250), under stand walks 83/119, ball 38/66, dodges
19/25: icch2 2:07 victim Ichcas got `fewest`, then `away` refused (`r`
`wait`), 7 dead. Cause: ball and soak walks go at `MOVEMENT_COMBAT`
(`Classes/BloodPrincesActions.cpp:266`, `345`), as stand walks and reach,
and `IsWaitingForLastMove` (`src/Ai/Base/Actions/MovementActions.cpp:1061`)
refuses a move not above the last one's priority while it runs.

Change: `IccBpcWalkAction::ClaimWalk` clears the last movement before a
ball or soak walk unless the walk in flight heads within 45 degrees of
the new point.

Every mode: landings and Inferno balls are in all four. Reader: `--hymns`,
`--refused` (sections, tests); the synthetic pull carries `bpc.hymn`.

Not root-caused: `vortex spread` (capacity), `kinetic bombs`, `inferno
away`, the keep-out reading only a walk's end (iccn25), the lance and
nucleus checks (`lance externals` fails mostly on flicked non-owners at
0 stacks and owner lances at 2 stacks and full health, which the
strategy skips by its 25% floor: a reader rule to check next),
`stair-top tanks`, `shadow prison`, icch30 (question).

**Next window should show:** `--hymns` a dealt priest on nearly every
landing and a Hymn after most, `hymn on landing` failing far under 17/16;
`--refused` turned ball walks far under 154/226 and turned soak walks
next to none, soak moves mostly ok; 25H Flames under 35, 25N none or near;
no rise in vortex hits (193/146), Shadow Prison or prince melee deaths.
25N at the done rule.

Shared code: none.

**Review.** The Hymn cause holds for few misses. icch4 0:52: Icheac and
Icheba stood 0.4 yd apart with equal hurt counts (6 to 14) all window, so
the old pick was Icheac (lower guid), not casting; Icheba's Prayer of
Healing doesn't explain it. Over `490b0daf0`, of 113 landings with a
priest's Hymn ready and 3 hurt in reach, that priest was mid-cast in 5;
iccn3 1:44 and 3:23 had it walking or idle on many trigger checks (953
checks, 0 fires all pull). So most misses sit in another gate the deal
keeps (window, knockback, cast check): `bpc.hymncast` (`knocked`, `cast`,
`channel`, `due`) on the dealt priest says which. icch2 2:07 (Ichcas):
the pick flips `fewest`/`away`/`fewest` within 0.5 s, so `ClaimWalk`
follows it back east as before; 4 of 104 refusals turning off the bot's
own ball walk flipped back so within 1.5 s (watch `bpc.ball` flips).
Review fixes: `HymnReady` checks Hymn's mana (an OOM dealt priest kept the
deal and had every heal broken for 4 s); `HymnChanneling` reads any
member's channel, a player's Hymn included.
