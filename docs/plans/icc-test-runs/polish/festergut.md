# Polish log: Festergut (25N, 25H, 10N, 10H)

Trace slug `festergut`, raids `iccn` (25N, 10N) and `icch` (25H, 10H), DC
scenario `icc-festergut`: the lower spire set done (Marrowgar, Deathwhisper,
Gunship, Saurfang), dropped north of his door at (4267.7, 3095, 360.39); DC
engages him on the main tank; Stinky is left alive; the ICC zone buff is off.
Comps: 25 2 tanks, 4 healers; 10 2 tanks, 2 healers. Reader
`tools/botobs/bosses/festergut.py` (`--summary` runs `--race`, `--vilegas`
and `--bursts`; `--healers` for heal gaps), tests in
`tools/botobs/tests/test_festergut.py`. Mechanics and decisions:
`docs/raids/icecrown-citadel/festergut.md`. Older rounds:
[history/festergut.md](history/festergut.md).

## State

**Fight model.** Berserk at 5:00 on every difficulty; once it lands his
Gaseous Blight kills the raid within seconds. His health: 25N 52.57M, 25H
67.98M, so 25H needs about 227k raid damage a second from the pull (25N kills
at 3:51-4:34). Inhale Blight every 34 s from 25-30 s; 3 Inhaled Blight from
about 1:38 to the Pungent Blight at 2:08-2:11, and 3:54 to 4:24-4:27. Spore
windows of 12 s every 40-45 s from about 0:20 (7 a pull, a quarter of the
fight). DC engages him from 42 yd, so he walks toward the door and the holder
drags him back. At 25H his swing (42k on plate DPS) kills a damage dealer
outright, and at 3 Inhaled Blight takes a tank from 70% to dead in about 1.2 s.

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
once 8 (25) or 3 (10) stand there, else anyone; the slots sit at 18 yd (1-7)
and 28.5 yd (8-18). His chase starts once the holder is past both reaches plus
0.5 (10 yd, 14.8 at 3 stacks); he runs 11 yd/s to a tank's 7, so he gains 0.57
yd for each yard the holder walks past that, and stops only at a 400 ms
recheck that finds the holder still.

What kills 25H raids on `f89dd28f9`: a tank dead to his melee, most often in
the 8 s after a spore burst, then his melee through the raid or the berserk;
B loses a tank before 4:30 in 6 or 7 of 10 pulls on every build since
`0f8518b8e`. In A, the berserk. 10H on `f89dd28f9` loses little: tanks at 3
stacks at 4:10-4:13 in two kills, one wipe after an opening hit on a healer.

**Status** (30 pulls each):

- 25N on `f89dd28f9`: clean A 10, B 10, C 10 (as on `0f8518b8e` and
  `98994c87b`).
- 25H on `f89dd28f9`: clean A 8, B 6, C 10 (A 10, B 8, C 8 on `98994c87b`;
  A 10, B 4, C 8 on `0f8518b8e`). Raid damage a second, median, A 236k, B
  230k, C 239k.
- 10N on `f89dd28f9`: clean A 10, B 10, C 10, no death (as on `42a171ef9`).
- 10H on `f89dd28f9`: clean A 10, B 9, C 10 (A 7, B 8, C 8 on `42a171ef9`).

Not polished: no build passed all four. `98994c87b` passed 25N and 25H, but
10H failed on `42a171ef9`, whose Festergut code is the same.

**Open failures**, ranked by deaths:

1. 25H tank deaths after a spore burst: over `0f8518b8e`, `98994c87b` and
   `f89dd28f9`, the first tank death of 32 of the 47 pulls with one fell
   within 8 s of a burst (A 7 of 12, B 12 of 19, C 13 of 16). On `f89dd28f9`
   B's wipes icch17, 11, 20 and 2, and A's icch1. Picked r5; plan change, Q1.
2. 25H A at the berserk: icch19 wiped at 5:00 with no death before, icch1 at
   98.1% after its DK died at 2:54.
3. 10H tanks dead at 3 Inhaled Blight: icch11 4:13, icch13 4:10, both kills.
4. Early hits: 10H icch17 B lost a healer to his melee at 0:01 and its tank at
   0:45, wiped 1:47 (unread). A Killing Spree started before the brake rips
   him (icch20 10H on `42a171ef9`); the brake can't stop a spree under way.
5. 25N iccn2 B: Vile Gas at 3 stacks with 7 past on a melee, 14 hit, five
   ranged dead at 2:15 (r3 left 2 of 51 25H casts at 3 stacks inside).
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
- A fifth 25H healer for the tank deaths (decision 8): a damage dealer less is
  about 4% of raid damage in a race lost by 1-28%.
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

**User answers in force** (`icc-test-runs.PLAN.md` Decisions): two tanks (7),
four healers at 25 unless a fifth is shown necessary (8), the loop runs without
asking (12); 25N and 25H first, the 10-man checks once 25H passes too (4); two
far spore groups at 25 (15, Q1); hunters and rogues spend every Misdirection and
Tricks of the Trade on cooldown on the holder, or the tank taking him over at a
swap, never on a damage dealer (19). No done call yet.

**Open questions:** Q1 (r5), below.

## Round 5 (build `f89dd28f9`)

**Read:** `w141-festergut-10n-job7.md`, `-10h-job8.md`, `-25n-job9.md`,
`-25h-job10.md` (30 pulls each) with their reader summaries; every 25H trace
of `0f8518b8e`, `98994c87b` and `f89dd28f9` (90) and every 10H trace of
`42a171ef9` and `f89dd28f9` (60) through the reader and scratch scripts: tank
deaths by holder, cycle and stacks; buttons, heals landed and healer walks
round each; far anchors per spore window; his hits on the tank against the
melee in front of him.

**Deaths by pull, short:**

- 25N: 30 kills at 3:56-4:34; iccn2 B lost five ranged to one Vile Gas at
  2:15; two single deaths.
- 25H A: icch19 wiped at the berserk with no death before; icch1 lost its DK
  at 2:54, berserk at 98.1%; the rest killed at 4:37-4:50.
- 25H B (raised tanks die again): icch17 bear to a Gastric Bloat hit at 2:58,
  both tanks at 3:29-3:32 after the 3:26 burst, wiped 4:33; icch11 tank 3:32
  (2 stacks), wiped 4:30; icch20 warrior 1:22.8 at 2 stacks holding Shield
  Wall (Last Stand spent at 0:40.8 under 40%), again 1:51, berserk; icch2 lost
  five to Blighted Spores at 2:50, tanks from 4:12, berserk.
- 25H C: 10 kills, at most 3 deaths.
- 10N: 30 kills, no death. 10H: icch17 B a healer to his melee at 0:01, tank
  0:45, wiped 1:47; icch11 and icch13 tanks at 3 stacks, 4:10-4:13, killed.

Across the 30 25H: his melee 98, Gaseous Blight 83 (past the berserk),
Pungent Blight 6, Blighted Spores 5, Gastric Bloat 4. 10H: his melee 13 (38 on
`42a171ef9`), Gaseous Blight 0 (32).

**r4 verdict.** 10H: worked. Windows by far spot went from 1: 40, 2: 94,
1->2: 21, 2->1: 35 on `42a171ef9` to 1: 108, 1->2: 51, 2: 17, 2->1: 3,
2->1->2: 1; both healers walking at once 11.4 to 5.8 s a pull, each 26.0 to
16.2; no tank death at 2 Inhaled Blight. 25H: not the cause of B's 6. Between `98994c87b` (B 8)
and `f89dd28f9` Festergut's code differs only in `FestergutGoo.cpp`, and no
shared code changed. B lost a tank before 4:30 in 7, 6, 6 pulls on
`0f8518b8e`, `98994c87b`, `f89dd28f9`; the failing pools repeat (icch2, 11,
17, 20 failed on `0f8518b8e` too); the tank fell under 40% in 68%, 63%, 67% of
B's windows. What moved is whether the raid outlived the tank. r4's one 25H
cost: on the home anchors a healer walks 2.20 s a window against 1.95 flipped
(slot 8 to slot 5 is 27 yd, to 12 is 20; B's holy priest 34.8 to 41.7 s a
pull).

**Picked: 25H tank deaths after a spore burst.** `--bursts` over the 90 25H
pulls: 103 tank deaths before the berserk (a raised tank counts again), 63
within 8 s of a burst, in 17% of the time. Counting each pull's first: 47
pulls lost a tank, 32 of them first within 8 s of a burst (A 7 of 12, B 12 of
19, C 13 of 16). B's warrior dies in the first cycle in 12 of 30 pulls; second
holders die A 8, B 11, C 13; first-cycle paladins A 3, C 5.

Root cause: three loads meet in those 8 s and nothing puts the tank first. The
holder takes Blighted Spores in the close stack (about 24k over 6 s) on top of
his swings; everyone stacked takes it too, so the bot healers land 37k a
second against 27k elsewhere; and the far stacks walk back, a walking healer
casting nothing (`FestergutActions.cpp:214-216`): 5.0 s summed in a burst with a
tank death against 4.0 without, B 5.0-5.3 against A 3.5 and C 3.7. The heal
pick (`PartyMemberToHeal.cpp:84-104`) takes the lowest health plus distance /
10, with no weight for the tank he is on, so the holder gets 25-28% of the
healing in a burst whether it dies or not, and at 3 stacks his swings take it
from 70% to dead in 1.2 s. The stacks don't explain it: a tank dies 0.92 times
a minute in those 8 s at 2 Inhaled Blight against 0.14 elsewhere at 2, and
1.63 against 0.32 at 3. The bug levers checked hold nothing (Ideas
rejected, r5).

**Classified:** a plan change (a healer assignment), so Q1, no strategy change.
Reader `--bursts` (each burst's stacks, the holder at its lowest, the bot
healers' healing on it of all, their walking, tank deaths; in `--summary`,
2.0 KB at most over the 150 heroic pulls); `--healers` and `--bursts` share
`healer_frames`; tested. Shared code: none.

**Q1 (r5).** Should bot healers heal the tank he is on first for the 8 s
after each spore burst, and while he has 2-3 Inhaled Blight with that tank
under 50%? Recommended: yes, two healers (the holy
paladin and disc priest where there are, else the first two) on the holder in
those windows, the rest on the raid; a Festergut-only weight in the heal pick,
like the Warsong carrier's −15 there. That weight is shared code
(`PartyMemberToHeal.cpp`, every boss's healers), which decision 45 kept
unchanged at Blood-Queen. Alternatives: B's bear first (the
warrior dies in cycle 1 in 12 of 30 pulls), or a fifth healer (decision 8).

**Next window should show:** on the same Festergut code, 25H A, B, C at 8 or
more with 25N, 10N and 10H held, which polishes him; else `--bursts` with
most pulls' first tank death after a burst again. Once Q1 is built:
`--bursts` with the holder's share of healing well over 28% and few first
tank deaths after a burst, B at 8 or more.
