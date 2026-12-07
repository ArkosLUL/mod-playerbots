# Polish log: Blood Prince Council (25N, 25H)

Trace slug `blood-prince-council`, raids `iccn` (25n) and `icch` (25h), DC
scenario `icc-blood-prince-council`: no boss set done (the council checks none),
dropped at (4590, 2769, 361.16); the intro starts at 100 yd and the princes
stand up about 15 s later, then DC engages an attackable prince on the main
tank, which pulls all three (confirmed on the first pulls); the room's
Darkfallen despawned, the gallery's (z 384.7) not; the ICC zone buff is off.
Comps: 25 2 tanks, 4 healers; 10 2 tanks, 2 healers. Reader
`tools/botobs/bosses/blood_prince_council.py` (`--summary` is `--swings`,
`--lances`, `--climb` and `--landings`), tests in
`tools/botobs/tests/test_blood_prince_council.py`.
Mechanics and decisions: `docs/raids/icecrown-citadel/blood-prince-council.md`.
Older rounds: `polish/history/blood-prince-council.md`.

## State

**Fight model.** The Invocation sits on Valanar 0:00-0:45, then moves every
46 s to Keleseth or Taldaram at random, the other, Valanar again. Only the
empowered prince takes damage; damage on the others becomes threat, so a DoT
or cleave on one turns him on its caster. 25N roster: the main tank holds
Valanar and Taldaram at his spot, the second tank Keleseth (A: blood DK, B and
C: bear druid). 25H (decisions 18, 32): the main tank Valanar, the second tank
Taldaram at his own spot 13.5 yd west, a stand-in Keleseth and his nuclei: a
DK DPS (34-36k health), else a paladin DPS (32-35k), else a warlock (26-31k),
else other ranged. The same order fills in at 25N once a tank dies (the
roster counts living tanks). Keleseth casts from 10 yd, so he stops about
13 yd off his victim; a melee owner fights him only once let go off its spot.
His Empowered Shadow Lance (95-100k raw, 65% kept per Shadow Resonance stack,
every 2.4 s) one-shots any non-owner it turns on: braked bots whose DoTs and
procs pass a slow owner's threat, healers by healing threat once the owner is
gone. A nucleus spawns every 10-15 s, 35-60 yd from him, and a held one lives
about 40 s, so an owner holds at most 3 at his first phase (0:46 when he is
first); at 4-5 stacks a warlock outlasted up to 30 lances. Heroic Shadow
Prison ticks only on a moving player and grows each moving second (2-23k on
the warlock stand-in), gone after 10 s still. At 25N, once a tank dies or is
thrown off his spot, the princes walk into the raid and their melee takes it
apart; a Kinetic Bomb landing throws the tanks within 50 yd 34-36 yd, out of
healer reach. Every damaging hit lifts a bomb; a pet or bot following one up
reaches the gallery's Darkfallen or the Blood-Queen (z 402), whose engage
teleports the raid out. A Ball of Flame chases its victim by threat, which can
pass to a totem or pet.

**Compositions on `ba0a7ffd7`** (10 pulls per design): 25N clean A 8, B 9,
C 10, kills 8, 10, 10 (wipes iccn4, iccn25 A; iccn20 B a kill with 19); 25H
0 of 30, one kill (icch22 A, 6 deaths), median 2:38. 25N clean over the four
builds up to `ba0a7ffd7`: A 8, 8, 7, 8; B 5, 8, 6, 9; C 10, 10, 6, 10.

**Open failures, ranked** (deaths across the 60 pulls on `ba0a7ffd7`):

1. Empowered Shadow Lance 369 (25N 13 on 4 of 30, 25H 356 on 28 of 30). At
   25H the warlock stand-in died holding him on all 30 pulls: 16 to his
   lance, 9 before 0:46 to plain lances and Empowered Shock Vortex, 4 to
   Shadow Prison, 1 to Shadow Resonance; all 10 that met his phase at 0:46
   died within 14 s at 0-3 stacks. Then 296 of 605 empowered lances land on
   others (`--flicks` 206, 132 braked; owner within 5 yd 11% of his hold).
   r7 puts a DK there (decision 32).
2. Prince melee 252 (25N 44 on 9 pulls, 25H 208).
3. Shadow Prison 175 (25H on 29 of 30).
4. Flames 79 (25N 40 on 4 pulls: the two A wipes, iccn20 13, iccn28 four
   melee at 2:01; 25H 39): an Inferno victim within 15 yd of the melee round
   Valanar's spot takes them with it, a tank victim cannot walk off.
5. Shadow Lance 59 (25H 58).
6. Kinetic Bomb 41 (25H 40).

**Fixes in place:**

- r1: Keleseth's owner grabs nuclei by a damaging spell, not a taunt. Failed
  alone on `6fb528b18`; with r2, median 3 stacks at 25N on `3a80eba9f`.
- r2: hands off (nucleus the owner's, bomb its shooter's and duty pet's in
  the window), owner's room box pick, Starfall and non-tank Death and Decay
  blocked. Verdict on `3a80eba9f`: held for climb and ESL (25N B 82→23,
  C 76→23); thefts not down; bombs landed twice as often.
- r3: bomb height over its own target, in-reach shooter first, walk into
  reach before the window, DoTs on attackers and Blade Flurry held. Verdict
  on `d98c29b4a`: held at 25N (landings 4.0→2.4 a pull), flat at 25H.
- r4: heroic split (decision 18). Verdict on `4f95646ef`: held at 25H A, B,
  C: one killing double swing in 30 pulls against 18 on 14; Valanar and
  Taldaram on their owners median 90% and 90% against 73-79%; 25H prince
  melee 501→193.
- r5: a stand-in with a nucleus in reach neither walks to it nor back to its
  spot until its hit lands. Verdict on `a0320f695`: held at 25H A, B, C
  (flips before 0:46 13.6→2.6, 9.5→2.3, 6.5→2.2 a pull; first stand-in
  deaths to Shadow Prison 10→2, plain lances 11→5). Decision 23 healer walk
  on normal: flat (spans with no healer in reach 24 of 71→36 of 86).
- r6: Keleseth's melee owner let go at 15 yd off his spot, not 12, dragged
  back past 19; a ball on a bot's totem or minion chases that bot. Verdict on
  `ba0a7ffd7`: held at 25N A, B, C (flicks 16, 19, 20→4, 1, 0; owner within
  5 yd 42, 45, 36%→56, 65, 66%; ESL deaths 68→13); ball fix untested (no
  ball on a totem or minion in 60 pulls).
- r7: Keleseth's stand-in a DK DPS, then paladin DPS, then warlock, then other
  ranged (decision 32). Pending.

**Tried and rejected:**

- Taunting nuclei (pre-r1): a taunt lends one for 3 s, then it drifts to a
  healer.
- Holding Keleseth's tank's area damage (r2 review): a held nucleus loses
  about 2.5% health a second whoever holds it (bear, DK, warlock stand-in,
  thief) against 1% untouched, and no Swipe ever landed on one, so it only
  cost the tank threat.

**User answers in force:** the ICC decisions in `icc-test-runs.PLAN.md`: zone
buff off; 7, two tanks for every boss, no third; 8, four healers at 25 unless
a fifth is shown necessary; 18, heroic splits Valanar and Taldaram over the
two tanks with a stand-in on Keleseth, normal keeps one tank on both; 23, on
normal, while that tank is over 20 yd off his spot, the healers at his spot
walk to within 36 yd of him; 32, the stand-in is a DK DPS, then a paladin
DPS, then a warlock (closes r5's Q3). Done call: 8 of 10 clean per roster
design at 25N and 25H, then the 10N and 10H checks; 25N meets it on
`ba0a7ffd7` (and met it on `4f95646ef`); 25H not.

**Open questions:** none.

## Round 7 (build `ba0a7ffd7`)

Read: `w137-blood-prince-council-25n-job3.md`, `w137-…-25h-job4.md` (r6);
all 60 traces `631_<61-121>_blood-prince-council_179668…` by `--flicks`,
`--lances`, `--tanks`, `--nucleus`, `--balls` and the new `--standins`;
`bpc.ball` notes across the 60; scratch scans of the Keleseth owners'
movement by mover on four 25N pulls (`631_120`, `631_97`, `631_89`,
`631_79`) and of max health by class at 25H.

Deaths: 25N Flames 40 (4 pulls), Taldaram melee 24, Valanar melee 20, ESL 13
(4 pulls), Empowered Shock Vortex 1, Kinetic Bomb 1, Shadow Lance 1; wipes
iccn4, iccn25 (A). 25H ESL 356, Shadow Prison 175, Taldaram melee 114,
Valanar melee 94, Shadow Lance 58, Kinetic Bomb 40, Flames 39, Empowered
Shock Vortex 15, Shock Vortex 10, Empowered Flare 7, Sparks 4; one kill.

Stop rules: 25N meets the done rule (clean A 8, B 9, C 10), 25H 0 of 30, so
not polished. Not stuck: r5 and r6 lance fixes held for what they targeted
(the stand-in's walk loop, 25N flicks); this round builds decision 32.

**r6 verdict.** Fix 1 (melee owner let go at 15 yd), by `--flicks` and
`--lances` at 25N: held at A, B and C. Flicks 16→4, 19→1, 20→0 (braked
3, 1, 0); owner within 5 yd of Keleseth 42→56%, 45→65%, 36→66% of his hold;
ESL deaths 68→13, 10 of 619 lances on others. 25H as expected (ranged
stand-in): ESL 12.3→11.9 a pull. Fix 2 (ball on a totem or minion):
untested, no `bpc.ball` `minion` in the 60 pulls; 25N Flames 42 on 6 pulls
→ 40 on 4.

**Picked: 25H Empowered Shadow Lance (356), decision 32.** The first
stand-in was a warlock on all 30 25H pulls (lowest guid of three), 26-31k
health against 34-36k for the DK DPS and 32-35k for the ret on the same
pulls. `--standins`: it died holding him on all 30, 16 to his empowered
lance, 5 to plain lances (0:16-0:43), 4 to Empowered Shock Vortex
(0:19-0:22), 4 to Shadow Prison, 1 to Shadow Resonance. The 10 that met his
phase at 0:46 died within 14 s at 0-3 stacks (`631_82` Ichral: lances at 3
then 2 stacks, 18.3k then 29.0k, dead at 0:51.155); one that reached 4-5
stacks before his phase held up to 30 lances (`631_74`). Then he flicks: 206
flicks, 132 onto braked bots, 168 killed; owner within 5 yd 11% of his hold;
296 of 605 lances on others. The 35 later DK and paladin holds took him
mid-fight, mostly inside his phase with no stacks, so they say little of a
DK from the pull.

**Change:** `StandInTier` (`BloodPrincesTanks.cpp`): DK DPS 0, paladin DPS
1, warlock 2, other ranged 3 (was warlock 0, DK and paladin 1, ranged 2);
the holder still keeps him while it lives. The rest of the path already
serves a DK: nuclei by Death Coil or Icy Touch (`GrabsBySpell`), Dark Command
to take him back (`GetBpcPrinceToTaunt`), Anti-Magic Shell then Icebound
Fortitude on a lance that would leave it under 25% (`GetBpcLanceHit`,
`NextMagicDefensive`), let go to melee him once he parks within 15 yd (r6),
area damage held near him while he is not empowered. Same code at 10 and 25
and with a player (a human never stands in). 25N: a stand-in exists only
after a tank dies; on `ba0a7ffd7` 8 of 30 pulls had one (warlocks, a hunter,
mages, a shaman, 0.3-18 s each), now a DK. Shared code: none.

Risk: a spell-grabbing owner loops between nucleus and spot walks (Known
gaps). The 25N A DK tank moved 75-149 s of 176-287 s on 8 of 10 pulls,
nucleus walks the largest share (`631_89` 57.6 of 103.8 s); on heroic each
moving second stacks Shadow Prison. If the DK dies to Shadow Prison, hold a
heroic stand-in's nucleus walks next.

Reader: `--standins` (new): per non-tank holding Keleseth, its class, from
when and how long, empowered lances on it with its stacks as each landed, its
death while holding him; with tests, not in `--summary`.

**Next window should show:** 25H `--standins` a DK first on every pull,
alive at 0:46 on more than the warlock's 21 of 30, and where his phase opens
at 0:46 alive past 14 s; `--flicks` far under 206 with Dark Command taking
him back, owner within 5 yd far over 11%; lances on others far under 296 of
605; ESL deaths under 356; the DK's `--nucleus` prison peak not above the
warlock's 2-23k. 25N clean A 8, B 9, C 10 kept.
