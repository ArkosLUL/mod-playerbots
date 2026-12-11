# Polish log: Festergut (25N, 25H, 10N, 10H)

Trace slug `festergut`, raids `iccn` (25N, 10N) and `icch` (25H, 10H), DC
scenario `icc-festergut`: the lower spire set done (Marrowgar, Deathwhisper,
Gunship, Saurfang), dropped north of his door at (4267.7, 3095, 360.39); DC
engages him on the main tank; Stinky is left alive; the ICC zone buff is off.
Comps: 25 2 tanks, 5 healers; 10 2 tanks, 2 healers. Reader
`tools/botobs/bosses/festergut.py` (`--summary` runs `--race`, `--vilegas`
and `--bursts`; `--healers` for heal gaps, `--guide` for the guide's and the
plan's tactics), tests in
`tools/botobs/tests/test_festergut.py`. Mechanics and decisions:
`docs/raids/icecrown-citadel/festergut.md`. Older rounds:
[history/festergut.md](history/festergut.md).

## State

**Fight model.** Berserk at 5:00 on every difficulty; once it lands his
Gaseous Blight kills the raid within seconds. His health: 25N 52.57M, 25H
67.98M, so 25H needs about 227k raid damage a second from the pull (25N kills
at a median 4:15). Inhale Blight every 34 s from 25-30 s; 3 Inhaled Blight
from about 1:38 to the Pungent Blight at 2:08-2:12, and 3:54 to 4:24-4:28.
Spore windows of 12 s every 40-45 s from about 0:20 (7 a pull, a quarter of
the fight). DC engages him from 42 yd, so he walks toward the door and the
holder drags him back. At 25H his swing (42k on plate DPS) kills a damage
dealer outright, and at 3 Inhaled Blight takes a tank from 70% to dead in
about 1.2 s. He aggroes a level 80 within 23 yd: slots 1-7 (18 yd) lie
inside, 8-18 (28.5 yd) outside.

Each window ends in a burst: everyone stacked with a carrier, the holder in
the close stack included, takes Blighted Spores for 6 s (about 24k at 25H),
while the far stacks walk back to their slots, healing nothing. The 8 s after
a burst are 17% of a 25H pull; the bot healers land about 37k a second there
against 27k elsewhere. Vile Gas waits only 20 s from the spore cast
(`boss_festergut.cpp:222`), so it can come 8 s after the burst.

At 10 his health is 12.24M (10N, kills at 3:05-3:38) and 17.77M (10H, about
59k raid damage a second; kills at 4:13-5:04). The swap at 9 Gastric Bloat
lands at about 2:20-2:30, so the second tank holds him through the second
cycle (2 Inhaled Blight about 3:18, 3 about 3:55). At 2 stacks his swing takes
17-26k off a 51-62k tank every 1.3 s: 3-5 s without a heal kills it. Both 10
healers stand in the one far stack.

His reach grows 20% a stack, and two things scale with it. Vile Gas takes a
random player past 14.5, 16.1, 17.7, 19.3 yd from his centre at 0-3 stacks
once 8 (25) or 3 (10) stand there, else anyone. His chase starts once the
holder is past both reaches plus 0.5 (10 yd, 14.8 at 3 stacks); he runs 11
yd/s to a tank's 7, so he gains 0.57 yd for each yard the holder walks past
that, and stops only at a 400 ms recheck that finds the holder still.

What kills 25H raids on `f1cd37a61`: the berserk. With a fifth healer for a
damage dealer at 25 (DC `f291be0`, decision 61) A and B fall 0.1-5.9% of his
health short at 5:00; a tank dies before it in 1 of 30 pulls. 10H on
`f89dd28f9` loses little: tanks at 3 stacks at 4:10-4:13 in two kills, one
wipe after an opening hit on a healer.

**Status** (30 pulls each):

- 25N on `f1cd37a61`: clean A 10, B 10, C 10 (so on every build since
  `0f8518b8e`), median 4:15 against 4:02 on `f89dd28f9`.
- 25H on `f1cd37a61`: clean A 2, B 1, C 8; kills A 5, B 2, C 8 (A 8, B 6,
  C 10 on `f89dd28f9`, raid damage a second median A 236k, B 230k, C 239k;
  A 10, B 8, C 8 on `98994c87b`).
- 10N on `f89dd28f9`: clean A 10, B 10, C 10, no death (as on `42a171ef9`).
- 10H on `f89dd28f9`: clean A 10, B 9, C 10 (A 7, B 8, C 8 on `42a171ef9`).

Not polished: no build passed all four. `98994c87b` passed 25N and 25H, but
10H failed on `42a171ef9`, whose Festergut code is the same.

**Open failures**, ranked by deaths:

1. 25H A and B at the berserk (`f1cd37a61`): 473 Gaseous Blight and 37
   melee deaths, all at a median 5:01-5:03. The raid dealt 0.4-1.1M less by
   1:00 than on `f89dd28f9`, the melee 11-13k a second less. Picked r6.
2. 25H tank deaths after a spore burst: 32 of 47 pulls losing a tank over
   `0f8518b8e`, `98994c87b`, `f89dd28f9` lost the first within 8 s of a
   burst; on `f1cd37a61` one tank died before the berserk (icch23 1:57).
   Picked r5; its answer, decision 58, is not built yet.
3. 10H tanks dead at 3 Inhaled Blight: icch11 4:13, icch13 4:10, both kills.
4. Early hits: 10H icch17 B lost a healer to his melee at 0:01 and its tank at
   0:45, wiped 1:47 (unread). A Killing Spree started before the brake rips
   him (icch20 10H on `42a171ef9`); the brake can't stop a spree under way.
5. 25N iccn2 B on `f89dd28f9`: Vile Gas at 3 stacks with 7 past on a melee,
   14 hit, five ranged dead at 2:15 (r3 left 2 of 51 25H casts at 3 stacks
   inside).
6. A paladin holder keeping Divine Protection for 3 can fall under 25%, where
   its class nodes cast Lay on Hands or Divine Shield; the bubble hands him on.
   Watch `--tanks` round a Divine Shield cast.

**Fixes in place**

- r1: ICC opener on him (damage held until a tank held him 2 s), brake for
  damage dealers at 100% of the holder's threat in his melee range, 120% out,
  release 10 under. Kept: one rip in 30 25H pulls on `0f8518b8e`, one at 10H
  on `42a171ef9` (a spree already running).
- r2: drag spot latched as it begins, ended once he stops within 2.5 yd or
  stops. Latch and end kept; the aim replaced r3.
- r2: a tank's last ready button kept for 3 Inhaled Blight, spent there under
  70%. Partly: a button in 48 of 60 25H stretches on `0f8518b8e`; at 2 stacks
  under 40% it saves about as many tanks as it loses (r5).
- r2 (decisions 15, 19): spore halves at 25; hunter and rogue redirects on the
  holder or the taker. Worked: 1166 of 1220 casts, three stacks a window.
- r3: drag spot short of his chase stop by his overshoot, (0.57 d + 2) / 1.57,
  at least 1.5 yd past his chase range, never short of his spawn. Worked at
  25H: drags from 0:30 82 on `0f8518b8e`, 17 on `98994c87b`, 16 on
  `f89dd28f9`; pulls with three or more 9, 1, 2. At 10 untested (one drag).
- r3: ranged take slots 11-18 first, then 4-7. Worked: 25H Vile Gas on a
  player inside at 3 stacks 22 of 53, then 0 of 50, 2 of 51 (both in wipes,
  the raid dying).
- r4: far anchors back on their first spot between waves when clear. Worked at
  10H (clean 7, 8, 8 to 10, 9, 10; no tank death at 2 stacks). At 25H
  neutral: B's tank deaths unchanged.
- guide (decision 62): healers planted on the far anchors' first spots at 25,
  ranged on 9, 10, 8 before 4-7, a priest's Pain Suppression or Guardian
  Spirit on the holder at 3 Inhaled Blight, Pungent Blight's cover on the raw
  hit every cast with a shadow Aura Mastery paladin, cover class nodes held
  all fight. Worked on its mechanics
  (`f1cd37a61`): stack points, covers and raid heal pass, tank deaths after
  bursts nearly gone; the second stretch gets no external in half the pulls.
- r6 (decisions 72, 104, 114): opening spots before the pull, Hand of
  Sacrifice in the external chain with HoTs on its paladin, Nitro Boosts on
  fight stand walks past 15 yd. Untested.

**Ideas rejected**

- Putricide's 90/80% brake for damage dealers: warriors run near the tank's
  threat (they passed 110% at 4-23 s on 25H), so a 90% cap throttles them all
  fight in a race decided by 0-3%.
- A fixed threat headroom on the brake for the opening: damage dealers would
  idle until the tank's slow opening threat (it drags him 3-8 s) cleared it,
  about 1-2% of the fight's damage, more than the early deaths cost on average.
- A generic threat strategy: bots never get `threat` (`AiFactory.cpp:516,585`
  only remove it); changing that is shared code for every raid.
- Loosening the r1 brake to win its 0.1-0.9% back: the rips it stopped killed
  7 damage dealers in 4 of 30 pulls.
- The drag to his full chase stop, waiting for him to settle (r2): he walks on
  0.57 d + 2 yd past his spawn and the next drag starts the other way.
- Ranged on 4 and 5 first for the nearer spore anchors: at 3 stacks only 7
  then stand past Vile Gas's range.
- Healers healing on the walk, deferred (r4): a stand walk that yields lets
  "set facing" (relevance 37) take the tick before any heal, and the healthstone
  use stops a moving bot; both need blocking for a walking healer first.
- Spending the last button at 2 stacks under 40% (r5): of B's warrior holders
  keeping it there, 7 died at 2; of the 25 that reached 3, 7 died there.
- Beacon, Earth Shield and Sacred Shield on the holder (r5): they follow the
  group's main tank flag, yet the second holder gets about the first's bot
  healing a second (8.3-9.4k at both).
- Parry haste from melee in front (r5): his hits on the tank come 0.383 a
  second with 0-1 melee in front, 0.394 with 7 or more.
- A tank button timed to each burst (r5): at 3 stacks 11 of 50 holders with
  one up died against 18 of 129 without; at 2, 4 of 54 against 14 of 126.
- Far stacks staying put after the burst (r5): Vile Gas can come 8 s later.
- r4's home anchors at 10 only (r5): at 25 they cost a healer 0.25 s a window
  (2.20 against 1.95 flipped), with B's tank deaths unchanged.
- The guide's Aura Mastery on spore bursts too, paladins in rotation (guide,
  decision 98): every design has one holy paladin, and its 2 min cooldown fits
  only the two Pungent Blights, 2:16 apart.
- Nitro Boosts on the holder's drag (r6): the drag's aim assumes a 7 yd/s
  tank.

**User answers in force** (`icc-test-runs.PLAN.md` Decisions): two tanks (7),
five healers at 25 (61), the loop runs without asking (12); 25N and 25H first,
the 10-man checks once 25H passes too (4); every difficulty and size unless the
mechanic is heroic only (30); two far spore groups at 25 (15); hunters and
rogues spend every Misdirection and Tricks of the Trade on cooldown on the
holder or the tank taking him over, never on a damage dealer (19); the holy
paladin and discipline priest heal the holder first for 8 s after each burst
and at 2-3 Inhaled Blight under 50% (58, not built); the video guide folded in,
then one window for kill data and no polish round after it until the user says
(62); the swap at 9 and personals only under 25% kept (71); a paladin's Hand of
Sacrifice at 3 Inhaled Blight with HoTs on it (72); opening spots outside his
aggro range before the pull (104); Nitro Boosts where a run decides a death
(114). No done call yet.

**Open questions:** none.

## Round 6 (build `f1cd37a61`, plan decisions 72, 104, 114)

**Read:** window reports `w144-festergut-25n-job5.md` and
`w144-festergut-25h-job6.md` (30 pulls each); `--guide` on `631_151`-`156`,
`631_201` (icch3 C), `631_207` (icch19 A); the opening seconds and roster
headers of `631_201` against `631_263` (`f89dd28f9`); Hand of Sacrifice casts
over 25H traces; aggro in `Creature::GetAggroRange` and `CanStartAttack`
(`Creature.cpp:1948, 3346`) with his `creature_template` rows.

**Deaths:** 25N none in 30. 25H: every wipe and every dirty kill at the
berserk (median first death 5:01-5:03): A wipes icch4, 7, 13, 16, 19 (27-30
each), kills icch1, 22, 28 with 21-27; B wipes icch2, 5, 8, 17, 20, 23, 26, 29
(25-30), kill icch11 with 20; C wipes icch9, 27 (30-31). Gaseous Blight 473,
his melee 37, Blighted Spores 11, Gastric Bloat 4. One earlier death: icch23's
tank at 1:57.

**Verdict on the guide round** by its mechanics, all compositions: tank deaths
after bursts nearly stopped (1 tank before the berserk in 30 pulls, against 32
of 47 pulls over three builds); stack points, covers, raid heal, lust and swap
pass in the eight pulls read; externals land in the first stretch always, in
the second in 3 of 6 (Pain Suppression and Guardian Spirit both 3 min, the
stretches 2:16 apart); tank buttons 47-89%. The fall in clean pulls (A 8 to 2,
B 6 to 1, C 10 to 8) is damage, not the round: headers show 4 healers, 10
melee, 9 ranged on `631_263` and 5, 9, 9 on `631_201` (DC `f291be0`); by 1:00
A dealt 14.2M against 15.0, B 14.1 against 14.5, C 13.9 against 15.0, the
melee 11-13k a second less, the ranged flat. One build, so no regression call.

**Failure picked:** the 25H berserk race, with the change set the user fixed.
In `631_201` every bot stood at the drop at the engage; he walked 24 yd toward
the tank, stopped at (4266.7, 3113.3) at 2.5 s and was back by 6.2 s; the
ranged first hit him at 0.8-9.3 s and dealt 0.19-0.25M each in the first 10 s.

**Fix:**

- Opening spots (104): his aggro range plus 3 yd is 26 yd at level 80, so
  slots 8-18 qualify. Straight from the drop the walks pass him at 28.5 (8-12),
  27.6 (13, 14), 24.7 (15, 16) and 20.4-20.6 yd (17, 18), so 15-18 go by 13 or
  14 (`OpeningStand`: the clear slot nearest the target, one at a time, read
  off his position and `GetAggroRange` live). They wait until no bot paladin's
  `PaladinBlessingPlanner::Plan()` has a cast, everyone lives and is past
  login's buff grace: a greater blessing needs a class member within 40 yd and
  15-18 lie 48-57 yd from the drop, where DC would wait 60 s. While the leader
  is in the room, else the hold would strand bots (Saurfang's doc). Other duty
  bots keep only follow until the pull: a 30 yd buff walked from the drop to
  slot 17 stops 23.0 yd from him. Tick, stand node, stand hold and spell-mover
  block now run between pulls within 60 yd of his spawn (`InFgRoom`).
- Hand of Sacrifice (72): the external chain is Pain Suppression, Hand of
  Sacrifice, Guardian Spirit, one at a time; the Hand from a non-tank paladin
  at 70% or more, retribution first (every design has one), so its 2 min
  cooldown fills the empty second stretch. The generic `hand of sacrifice on
  party` is held all fight: `631_158` spent it at 3:35. Priest, druid and
  shaman healers keep Renew, Rejuvenation or Riptide on the paladin while its
  Hand is on him (`icc festergut sacrifice heal`, RAID + 8.5).
- Nitro Boosts (114): none spent at Festergut on `f1cd37a61`. A bot other
  than his holder boots on a fight stand walk past 15 yd: the walk-ins after
  his opening walk-out and spore walks like slot 9 to 4 (20.6 yd), 17 to 4
  (18.1), 8 to 5 (27.1), where healers heal nothing and damage dealers deal
  nothing. Not on the drag or before the pull.

**Reader:** `--guide` lines `opening spots`, `Sacrifice at 3 Inhaled` and
`Nitro Boosts on long walks`, tested. Baseline on `631_151`-`156`: FAIL all
(0 of 9-10 on their slot at the engage; no Hand of Sacrifice; none used).

**Shared code:** none changed. Read only: `PaladinBlessingPlanner::Plan()`,
`ai::buff::IsWithinPostLoginBuffGrace`, the `EncounterHelpers` Nitro helpers.
No new coordinate; the new walks run from the drop to slots 8-14 and from 13
and 14 to 15-18.

**Next window should show:** 25H A and B killing before 5:00, damage by 1:00
above `f1cd37a61`'s; `--guide` passing the opening spots, Sacrifice in both
stretches, externals in both, Nitro used; DC's blessing wait no longer; no
pre-pull pull (his first target a tank); the rest of `--guide` as before; 25N
clean as before.
