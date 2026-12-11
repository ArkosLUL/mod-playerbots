# Polish log: Professor Putricide (25N, 25H)

Trace slug `professor-putricide`, raids `iccn` (25n) and `icch` (25h), DC
scenario `icc-putricide`: the lower spire, Festergut and Rotface set done,
Festergut and Rotface despawned (a pull of theirs sends him to watch), his state
set back to not started so he resets attackable; dropped in his lab at (4356.6,
3185, 389.4); DC engages him on the main tank once he is attackable; the ICC
zone buff is off. Comps: 25 2 tanks, 5 healers; 10 2 tanks, 2 healers. Reader
`tools/botobs/bosses/professor_putricide.py` (sections in its docstring,
`--wear` and `--bursts` are the `--summary`), tests in
`tools/botobs/tests/test_professor_putricide.py`. Mechanics and decisions:
`docs/raids/icecrown-citadel/professor-putricide.md`. Older rounds:
`history/professor-putricide.md`.

## State

### Fight model

- P1 (100-80%): an Unstable Experiment every 35-40 s, a Volatile Ooze and a
  Gas Cloud in turn; a puddle pair every 35 s from 10 s; the off-tank drives
  the abomination. On `6e62e1cd2` each of the 3 newest pulls (25N, 25H)
  that reached 80% did so with a cloud up (`--guide`). P2 (80-35%) adds goo
  and gas bombs. The normal transition
  stuns raid and adds with Tear Gas, which also drops a cloud's bloat, and he
  resumes 18-29 s after 80%; the heroic one casts two more experiments (an
  ooze and a cloud, beside any P1 add still alive), no puddle falls in it, and
  he resumes 40-51 s after 80% (`--transition`), which 25H reaches 14-54 s
  after 85%. P3: Mutated Plague tank swaps, abomination gone, live adds stay.
- Ooze: 9 yd/s, erupts within 5 yd of its rooted victim a median 2.0 s
  (p25 1.0, p75 2.9) after the adhesive lands; it stops where it erupts and
  its next adhesive lands 4.0 s later (1 s, then the 3 s cast). The
  eruption (25N 165.75k, 25H 243.75k) is shared within 10 yd of the ooze.
  A stacker's distance as the adhesive lands decides whether it shares
  (`--reach`, `3a80eba9f`): within 10 yd 96-99% hit, 10-15 yd 84-88%, 15-20
  yd 71-72%, 20-25 yd 45-55%, past 25 yd 16-20%. The adhesive's target is
  picked at the end of its 3 s cast, so nobody can move early.
- Cloud: 8.05 yd/s against the kiter's 7, and it reaches its kiter at 9.4 yd
  (77 catches on `d98c29b4a`). A pure-pursuit sim of the 36 yd kite disk
  catches any leg rule in a median 7.4 s (9.6 s with 5 s of Nitro Boosts);
  real unslowed catches come at 7-10 s. Only Regurgitated Ooze (20 s, -50%)
  saves a chase. Caught at s stacks, Expunged Gas hits the whole raid for
  the per-stack amount (25N 1.5k) times s(s+1)/2: on 25N a catch at 6
  stacks killed about 7, at 7 about 13, at 5 or fewer almost none. On 25H
  the bloat's own ticks (1.9k a stack) kill most kiters: a worn kiter dies
  on the first tick at 10 stacks, and the cloud re-picks.
- Mutated Transformation (70402, an area spell on the abomination's allies)
  hits all but the driver every 2 s while the abomination lives (25N 2.9k,
  25H 4.4k). Its uptime up to the first death: 90%/72% (25N/25H) driving all
  of P1-P2 (`3a80eba9f`), 44%/40% gated on puddles (`d98c29b4a`), 62-68%/
  59-65% gated with the spit held (`b377e9b0b`).
- The abomination moves at 16 yd/s; a spit costs 45 energy, 12 eats; an exit
  dismisses it and a new one starts at 0. The spit is a 20 yd/s missile
  slowing 20 s; the bloat loses a stack every 2 s. The first ride starts at
  0:23, peaks at 88-100 by 0:50, spits the first ooze at about 0:52 (from 90)
  and the first cloud at about 1:20 (through `6e62e1cd2`).
- Healers: never under 20% mana alive, casting 93-100% of their time alive
  (`6fb528b18`), mostly group heals (`a0320f695`). With the raid's mean
  health under 80% they move 54-61% (25N) and 48-57% (25H) of the time on
  `6e62e1cd2` (70-72% before the stay), healing about half as much a second
  moving. The heal pick (`PartyMemberToHeal.cpp:85-92`) ranks a member past
  `HealDistance` 38.5 yd 30 points healthier, so a healer that far from the
  tank leaves him to the others until he is nearly dead.
- Wipe shape on `6e62e1cd2`: 25N reaches P2 at 1:15-1:39 in every pull and
  P3 in 7 (14 on `b377e9b0b`); the first tank death is to his melee in P2 in
  21 pulls (11), all four healers dead before it in 12; 5 pulls lose 83 to
  Expunged Gas in the minute after the normal transition. 25H: 22 of 30 reach
  the heroic transition at 1:18-1:54 with 0-10 dead and lose a median 25 in
  its first 50 s (Expunged Gas 246, Eruption 166, Bloat 59); the other 8 wipe
  in P1, 10 of 30 pulls losing a tank to his melee in P1.

### Status on the newest build (`6e62e1cd2`)

Median duration, wipe deaths, four healers. The round 9 and guide builds
are not pulled yet.

| Design | 25N | 25H |
|---|---|---|
| A | 0/10 clean, 5:36, 28-34 | 0/10 clean, 2:32, 30-32 |
| B | 0/10 clean, 5:44, 30-31 | 0/10 clean, 2:20, 28-30 |
| C | 0/10 clean, 6:06, 28-32 | 0/10 clean, 2:28, 29-32 |

Deaths by the blow, 25N: Eruption 208, Expunged Gas 200, his melee 191,
Transformation 100, Mutated Slime 79, Bloat 70, Malleable Goo 23, Mutated
Plague 22, Choking Gas 21. 25H: Expunged Gas 319, Eruption 274, Bloat 107,
his melee 86, Transformation 73, Unbound Plague 22, Slime Puddle 16,
Adhesive 13.

### Open failures, ranked

1. **Expunged Gas** (519; 25N 200, 25H 319): picked in rounds 4, 5, 8 and 9,
   the stuck rule waived by decision 54. 25H: 246 in the heroic
   transition's first 50 s. 25N: 83 in the minute after the normal
   transition in 5 pulls; 61 within a minute of the first tank death (134
   on `b377e9b0b`). Round guide's full ride and transition gate answer both.
2. **Ooze Eruption** (482; 25N 208, 25H 274): stuck (rounds 1-3, 7). 25N up
   from 102 on one build, healers' 15 to 48, mostly while staying (watch
   round 8's clamp); 25H 166 in the transition's first 50 s.
3. **His melee** (277): the first tank death in P2 in 21 of 30 25N pulls,
   mostly after the healers; in P1 in 10 of 30 25H pulls.
4. **Gaseous Bloat** (177; 25H 107): 25H kiters die to their own ticks.
5. **Mutated Transformation** (173; 25N 100, from 56).
6. **25N hazards and puddles** (Mutated Slime 79, Goo 23, Choking Gas 21);
   25H Slime Puddle 16.
7. **25H Unbound Plague** (22).
8. **Eruption reach**: stackers hit 62-69%, 25-33% starting past 25 yd.

### Fixes

| Round | Fix | Verdict |
|---|---|---|
| 1 | Stack, plague and kite walks take over a same-priority booking | holds: 3-6% of stack walks held up, every composition |
| 1 | Spit only on a cloud chasing above 2 stacks, never under Tear Gas | holds: spat chases on 25N caught 4 of 120 against 15 of 62 unslowed (`3a80eba9f`) |
| 2 | One loose ranged group behind him, hunters behind it at 22 yd | holds on reach (starts past 15 yd 62-64% to 39-40%, hit 62% to 73-74%) |
| 3 | Drive only while a puddle crowds the spot, exit once none is left | held on the wear (uptime 90/72% to 44/40%, Transformation deaths 391 to 311), cost the spit: Expunged Gas 308 to 614; replaced in round guide |
| 3 | With no spot clear, move the spot only for 2 yd more clearance | holds: no A-B-A flip within 3 s (50 in 3 pulls before) |
| 5 | A rider holding 45 energy stays mounted until every live cloud's slow covers its chase above 2 stacks (decision 24); an ooze spit from 45 only then; no exit while a spit flies | held on 25N (Expunged Gas 412 to 143, first deaths about 50 s later); 25H 202 to 128, first deaths unmoved; cost the raid hit's uptime (to 61-64%) and eruption deaths (411 to 620); the mount rule replaced in round guide, the ooze spit rule kept |
| 7 | Stackers, and a victim with their role, stay where they stand until the ooze dies instead of walking back to their slots (decision 38, `pp.stay`) | holds on 25N: eruption deaths A 89 to 44, B 51 to 25, C 101 to 33, first deaths 30-100 s later, two kills; 25H A 153 to 104, B 108 to 105, C 118 to 127, first deaths unmoved; costs reach (hit 76-83% to 64-73%) and healers' reach to the tank (round 8) |
| 8 | A staying healer past 34.5 yd of the player he hits stays at that range on the line to him (`StaySpot`) | holds on its measure: healers past 38.5 yd of him up to the first tank death 25N 10-12% to 5.5-6.2%, 25H 10-13% to 3.4-7.1%, 57-93% of it still staying; tank deaths to his melee not down; watch 25N eruption deaths (102 to 208, one build) |
| 9 | On heroic the rider stays mounted from his 85% until P2 resumes and spits no ooze in P1 (decision 54) | replaced in round guide before a window pulled it |
| guide | The video guide (decision 62): transition gate, ride all of P1-P2, smallest puddle first, table-side stack, green-side spot, P3 counterclockwise route, ranged and healer receivers first, Hand of Protection on sharers, Feign Death off an ooze | pending |

### Rejected

- Waiting a booking out: 448 of 476 refused stack walks held 1-3 s on
  `71cd04ca2`, as long as the ooze takes.
- Spitting on any cloud once up: the slow lapsed before the chase began.
- Snares on the adds (immunity set -362); Hand of Freedom on the kiter
  (nothing slows it).
- Rings round the spot at 12 and 22 yd: a victim on one side sits 20-44 yd
  from the far side, past the ooze's 2 s (replaced in round 2).
- Stacking during the adhesive's 3 s cast: its target is only picked when
  the cast ends (`Spell::_cast` target selection), so there is no victim to
  walk to.
- A smarter kite leg: at the cloud's 9.4 yd reach a farthest-endpoint rule
  is caught as fast as the current one in the sim (round 4).
- Releasing a far staying healer to its slot: the clamp walks it only as far
  as heal reach needs (round 8).
- Fury warriors and ferals as sharers (the guide's Shield Wall and
  Challenging Roar): taunts need Defensive Stance or Bear Form (round
  guide).
- Delaying stacks by tanking him far from his table: Mutated Plague's 10 s
  cast lands at any range (round guide).
- Dotting the green ooze at a transition before the Variables: on 25H they
  land 5 s before the oozes spawn, and normal has none (round guide).

### The user's answers in force

- ICC zone buff off in every row (icc-test-runs plan, decision 1).
- 25n and 25h first, the 10n and 10h checks after.
- Two tanks and five healers at 25, two and two at 10 (decisions 7, 61).
- One loose ranged group on one side, hunters behind (decision 9, question
  a; built in round 2); its side faces the room's middle since round guide.
- The loop runs without asking (decision 12).
- The players stacked on the ooze's target stay there until the ooze dies,
  at every difficulty (decision 38, round 6's question; built in round 7),
  kept despite the lower `--reach` hit (round 8 question b).
- The video guide's tactics replace the strategy's (decision 62, built in
  round guide), replacing decisions 24, 54 and 60: the abomination is ridden
  all of P1-P2 at every difficulty.
- One window for kill data after round guide, no polish rounds after it
  until the user says (decision 62).
- No done call.

### Open questions

None. Round guide's three were answered (decisions 74-76, to build): raid
covers in Putricide's own strategy, a soulstone plague option behind a
setting, Mutated Plague holders healed first.

Done: 8 of 10 clean kills (at most 5 deaths) per roster design on one
build at 25n and at 25h, every pool with a valid pull; then the 10n and 10h
checks.

## Round guide (build `6e62e1cd2`)

**Read:** `professor-putricide.video.md` with its two sheet maps, the review's
section and "Outside the guides" lines; the 4 newest traces (25N
`631_216`, `631_215`; 25H `631_330`, `631_327`) through the new `--guide`.

**Tactics changed** (decision 62; same code at 10 and 25, normal and
heroic, with or without a human):

- Transition gate (`pp.gate`, `UpdateGate`): from 82% (P1) and 37% (P2)
  damage dealers hold off him while an ooze or cloud lives or an Unstable
  Experiment is landing (8.5 s) or due within 10 s, else push; 45 s cap.
  Held through `pp.brake`; the abomination slashes no boss meanwhile.
- The abomination is ridden all of P1-P2 (replaces decisions 24, 54, 60):
  no puddle gating, no no-puddle exit; the pickup exit stays; both adds
  slowed, a cloud first, an ooze from 90 or with no spit held.
- Eat the smallest (newest) puddle first, latched until gone.
- Stackers stand 1.5 yd off the ooze victim toward his table, so the
  eruption throws them toward the ranged.
- P1-P2 spot 18, 16 yd east (green side), back to it once clear; the group
  faces the room's middle. P3 starts on spot 13 (top left) and steps
  counterclockwise round the 16 yd ring, the group outward.
- Unbound Plague receivers: healers and ranged first, then melee, tanks.
- Hand of Protection (`icc putricide hand`): a paladin bot within 30 yd
  hands the elected DPS sharer, which then passes the share model, skips
  its button and taunts only once handed.
- Feign Death (`icc putricide feign`): a hunter rooted by an ooze within
  12 yd feigns; the ooze re-picks off a feigning victim.

**Dead code removed:** `HeroicRideHeld`, `HEROIC_HOLD_PCT`,
`PASSIVE_GRACE_MS`, `PuddleCrowds`, `CROWD_REACH`, `cloudsOnly`, the
no-puddle exit and the crowd-ranked eating pick (`PutricideAbomination.cpp`),
the old centre-first `UpdateSpot` (`PutricideStands.cpp`). No shared code.

**`--guide` baseline** (`6e62e1cd2`; 216, 215, 330, 327): transition FAIL,
cloud up at 80% in 216, 215, 327 (330 never reached 80%); ride FAIL 56%,
69%, 73%, 51%, first rides at 0:23; smallest puddle 25/27, 22/24, 6/6,
7/7; table side FAIL, median 114, 74, 96, 98 deg; green side FAIL 39%,
16%, 36%, 16%; P3 route n/a (no P3); Hand of Protection n/a (no share
taunt); Feign Death FAIL in 216 and 215, one rooted hunter each erupted on
without feigning; receivers pass 4/4 and 6/6 ranged on 25H.

**Next window should show:** `--guide` pass on every line a pull reaches:
no add or experiment at 80%/35% and `pp.gate` holding for seconds, not 45;
the first ride by 0:30, then 90%+ of P1-P2; every eat on the newest
puddle; table side under 45 deg; 50%+ of P1-P2 east of the middle; P3
starting on 13 and moving counterclockwise; no share taunt bare while a
paladin bot's hand was free; no eruption on a hunter with Feign Death
free. Against the four-healer baseline: Expunged Gas (519) and
eruption deaths (482) down, Transformation deaths (173) watched with the
ride up all of P1-P2 and a fifth healer.

**Questions.** (a) Raid covers: the guide's Divine Sacrifice on eruptions
and the P3 Divine Sacrifice and Aura Mastery (Shadow) rotation. Today only
the holy paladin's generic low-group trigger casts both at once.
`RaidDefensive` counts every member as hit, while an eruption hits only the
stack within 10 yd, so a correct eruption cover needs an additive "who is
hit" filter there (shared code: every boss using it is pulled again).
Recommended: add the filter and a P3 stagger in one shared-code lane after
this window, judged on eruption and P3 deaths. (b) The sheet's P3 order (a
Shield Wall fury warrior first, then tanks): taunts need Defensive Stance
and taunt DR makes a share cost two taunts. Recommended: keep tank holds of
2 with Hand-backed DPS shares between. (c) Healing Mutated Plague holders
first: needs a Putricide heal pick like Blood-Queen's mirror tank (decision
55), since decisions 45 and 58 keep the shared pick unchanged. Recommended:
build it only if the window shows tank deaths in P3.
