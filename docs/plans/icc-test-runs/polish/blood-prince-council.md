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
or cleave on one turns him on its caster. Roster (decisions 79-80): the
second tank (A: blood DK, B and C: bear druid) on Keleseth at the stair
foot, the main tank on Valanar on top of the stairs, Taldaram there on the
main tank at normal (80's back-out, r11) and on a DPS warrior at heroic (79,
until Q11 is answered). A stand-in takes Keleseth only
with one living tank: DK DPS, paladin DPS, warlock, other ranged. Taldaram's
swings reach 45-49k, a non-tank's whole health. Keleseth casts from 10 yd, so he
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
of Flame chases its victim by threat, which can pass to a totem or pet;
Flames hits 15 yd round the victim, so a stacked victim must walk.

**Compositions on `f094c7a60`** (10 pulls per design, a DPS warrior on
Taldaram): 25N kills A 10, B 7, C 9, clean A 7, B 6, C 9, under the done rule
(met on `4f95646ef`, `ba0a7ffd7`, `f1cd37a61`); 25H no kill (A 4, B 4, C 5
on `f1cd37a61`), median 32 deaths, wipes at a median 2:02. 25N clean over the
builds, oldest first: A 7, 8, 9, 7, 10, 7; B 6, 9, 7, 9, 10, 6; C 6, 10, 8,
10, 8, 9.

**Open failures, ranked by pulls missed** (decision 131; `--guide` FAIL of
30, 25N/25H, on `f094c7a60`; deaths a pull 25N/25H):

1. `vortex spread` 30/30: 9-31 knockbacks a cast, runners sharing nodes.
2. `kinetic bombs` 29/30; Kinetic Bomb deaths -/2.0.
3. `tank jobs` 30/30, `opening` 29/29: the DPS warrior (backed out at
   normal r11; heroic waits on Q11).
   Taldaram melee 5.6/10.2, Valanar melee 1.5/4.4.
4. `stair-top tanks` 30/30, `stacks` 29/25: mostly reader rules (fixed
   r11; corrected 10/19 and 1/11), plus a vortex leaving the stair-top tank
   no stand (fixed r11).
5. `shadow prison` -/28; Shadow Prison deaths -/7.9.
6. `prince holds` 12/26, `vortex dodge` 22/17, `aura mastery` 23/15 (an
   instant cast: cause unknown, needs a probe), `inferno away` 18/17,
   `lance externals` 15/21, `hymn on landing` 15/17 (fixed r11).
7. `keleseth heals` 3/10, `nucleus thefts` 7/6, `nucleus stacks` 3/9,
   `inferno soak` 1/5; Empowered Shadow Lance -/3.3 (6.1 on `f1cd37a61`).
8. Flames 2.0/2.4: at 25N four pulls lost 8-19 at once to an Inferno ball
   in the stack, once just after a landing knocked the stack together.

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
- r7: stand-in order DK, paladin, warlock (decision 32). Since r10 only
  with one living tank.
- r8: grab casts face the nucleus; no Hand of Protection on an owner; pet
  splash autocasts held within 12 yd of a nucleus.
- r9: Keleseth's owner walks for nuclei in his phase too. Held on
  `f1cd37a61`.
- guide: lance externals, Aura Mastery at Inferno balls, Divine Sacrifice
  at Empowered Shock Vortex, other tanks' area hits held near nuclei, the
  Inferno victim's straight step away, a heroic button on lethal Shadow
  Prison moves. `divine guardian` held (59 of 60 on `f094c7a60`); the rest
  still fail in a third to most pulls (list above).
- r10: stacks, stair-top tanks, opening spots, Keleseth heal focus, Divine
  Hymn after landings, Nitro Boosts held or partial (Round 11); the DPS
  warrior on Taldaram failed, backed out at normal.
- r11: Taldaram back on Valanar's tank at normal; the stair-top tank at a
  vortex's edge; Divine Hymn stops its priest's walk (never a knockback, a
  ball victim's or a soaker's); reader rules for `tank jobs`, `stair-top
  tanks`, `stacks`. Pending.

**Tried and rejected:**

- Taunting nuclei (pre-r1): a taunt lends one for 3 s, then it drifts to a
  healer.
- Holding Keleseth's tank's area damage (r2 review): a held nucleus loses
  about 2.5% health a second whoever holds it against 1% untouched, and no
  Swipe landed on one on `6fb528b18`, so it only cost the tank threat.
- A DPS warrior on Taldaram (r10, decision 79): one swing of his out-hits
  its health; it died in all 60 pulls on `f094c7a60`. Rejected at normal
  only (decision 80); heroic keeps it until Q11.

**User answers in force:** the ICC decisions in `icc-test-runs.PLAN.md`: zone
buff off; 7, two tanks for every boss but Deathwhisper; 61, five healers at
25, two tanks and two healers at 10; 23, on normal, while the tank holding
Valanar and Taldaram is over 20 yd off his spot, the healers at his spot walk
to within 36 yd of him; 30, a change runs at every difficulty unless its
mechanic is heroic-only or normal loses by it; 32, the stand-in order (now
only with one living tank); 51, the stuck rule waived for 25H Keleseth's
Empowered Shadow Lance while each round's fix holds for its own cause; 77,
healers and ranged stack in Keleseth's and Taldaram's phases; 78, Valanar
and Taldaram tanked on top of the stairs; 79, a tank on Keleseth (the blood
DK where a design has one), the other on Valanar, a fury warrior on Taldaram
(in force at heroic: Q10 was never answered; Q11 asks again); 80, 79 at
normal too, backed out at 25N if a window puts it under its done rule
(done in r11, 25N under it on `f094c7a60`); 111, opening spots before the
pull; 112, healers focus Keleseth's tank early; 113, a priest's Divine
Hymn after a bomb landing; 114, Nitro Boosts only where the run decides a
death; 131, every mechanic in every pull: polished only when the done rule
holds and every `--guide` check passes in every pull it applies to (a wrong
check is fixed in the reader).
Done call: 8 of 10 clean per roster design at 25N and 25H, then the 10N and
10H checks.

**Open questions:** Q9 (round 9), the heroic stand-in's walks, now only
with one living tank. Q11 answered (plan decision 137): heroic drops the DPS
warrior; Valanar's tank holds Taldaram too, for one window.

## Round 11 (build `f094c7a60`)

Read: window reports `w145-blood-prince-council-25n-job11.md` and
`-25h-job12.md` (60 pulls), every trace through `--guide`, `--tanks` and
`--swings`; Taldaram's swings on his holder; Shock Vortex 38422 spawns
against the stack and tank spots; Divine Hymn priests' movement round each
landing; the Flames mass deaths.

**Deaths** (25N/25H, 30 pulls each): Taldaram melee 167/306 (every pull),
Shadow Prison -/236, Valanar melee 44/133, Empowered Shadow Lance -/99,
Flames 60 (7 pulls)/73, Kinetic Bomb -/61.

**Verdict on r10** (per composition): failed. 25N clean A 10→7, B 10→6,
C 8→9; 25H kills A 4→0, B 4→0, C 5→0. `tank jobs` failed in all 60 pulls:
the DPS warrior held Taldaram 1-13% of the time.

**Picked:**

1. Tank jobs and opening (30/30, 29/29). Taldaram one-shots the DPS
   warrior: 45.8k at 1.7 s (25N, 12k overkill), 48.6k at 5.2 s (25H),
   against 35-37k. A revived warrior is dealt him again. Loose, he one-shots
   healers (54-74k): all four 25N wipes start with 2-3 healers dead by 0:14.
   Fix: backed out to Valanar's tank at normal (decision 80). Heroic keeps
   decision 79's warrior until the user answers Q11 (the review reverted a
   heroic back-out resting on Q10's unanswered recommendation). Paired
   swings that killed on `f094c7a60`: 4 of 145 at 25N, 10 of 76 at 25H.
2. Stair-top tanks. A vortex on Valanar's spot left his tank no stand: on
   iccn20 one 1.9 yd off it (51-82 s) matched 56-89 s off the spot, up to
   37 yd; on iccn27 two such vortices matched 17 s and 7 s off-spot spans.
   Fix: `TankStandClear` stands a Valanar or Taldaram owner 14.75 yd from
   the covering vortex, toward the spot, else toward itself. The reader
   also measured Taldaram against his own spot while Valanar's tank holds
   him at Valanar's, and counted samples with the prince off its owner.
3. Divine Hymn after landings (32 pulls). A landing knocks the stacked
   priests, who walk back; `CanCastSpell` refuses a channel while moving.
   At 74 of 142 priest-landings with Hymn ready the priest moved through
   80% of the 4 s window; Hymn followed 27 of 104 landings. Fix: the trigger
   counts a moving priest and the action stops it before the channel. Left
   out (review): a priest still in a knockback's flight (a stop cuts the
   spline mid-air) and a ball victim or soaker (stopped, it stays in the
   ball's way, and its next ball walk cuts the channel, wasting the cooldown).
4. Stacks (reader). A Shock Vortex lands on a random player, so on the
   stack (15 of 25 there), and lives 30 s: the stack node sat under one for
   28-66% of phases and the bots rightly took the next node. The check now
   measures them against their median while a vortex covers the spot.

Not root-caused this round: `vortex spread` (failed 7-14 knockbacks a cast
already on `6e62e1cd2`), `kinetic bombs`, `aura mastery`, the Flames stack
deaths (one loose Taldaram, one after a landing).

**Changed** (`src/Ai/Raid/ICC/BloodPrinces/`, nothing shared):
`BloodPrincesTanks.cpp` and `BloodPrincesTick.cpp` (warrior pick heroic
only), `BloodPrincesStands.cpp` (`TankStandClear`),
`BloodPrincesDefensives.cpp` and `BloodPrincesActions.cpp` (Hymn while
moving). Reader: `tank jobs` each prince on a tank (Taldaram on a DPS
warrior on heroic), `stair-top tanks` per owner, `stacks` vortex-aware, with
tests. Corrected rules on `f094c7a60` (pass 25N/25H): `stair-top tanks`
20/11, `stacks` 29/19, `tank jobs` 24/0.

**Next window should show:** 25N back at 8 of 10 clean per design;
Taldaram melee at 25N near `f1cd37a61`'s 6; `--guide` passing `tank jobs`
and `opening` every 25N pull, `stair-top tanks` and `stacks` most, `hymn on
landing` every pull with a landing; `--swings` killing pairs at 25N near 0.
25H stays on the warrior until Q11.

**Questions** (each keeps the current tactic until answered):

- Q11: heroic still puts a DPS warrior on Taldaram (decision 79). It died
  to his melee in all 30 25H pulls on `f094c7a60`, one swing (45.8-48.6k)
  out-hitting its 35-37k, then Taldaram one-shot healers: 25H kills went
  from 13 to 0. Back it out at heroic too, and who holds Taldaram then? (a)
  Valanar's tank holds both, as normal now does; (b) decision 18's split
  back, a tank each on Valanar and Taldaram and a DK DPS stand-in on
  Keleseth (13 kills on `f1cd37a61`, but 182 Empowered Shadow Lance
  deaths); (c) Keleseth's tank also takes Taldaram. Recommend (a) for one
  window, judged by `--swings`: ask again with (b) if paired swings kill
  the tank in over a quarter of 25H pulls (18 in 14 of 30 on `d98c29b4a`).
