# Polish log: Festergut (25N, 25H, 10N, 10H)

Trace slug `festergut`, raids `iccn` (25N, 10N) and `icch` (25H, 10H), DC
scenario `icc-festergut`: the lower spire set done (Marrowgar, Deathwhisper,
Gunship, Saurfang), dropped north of his door at (4267.7, 3095, 360.39); DC
engages him on the main tank; Stinky is left alive; the ICC zone buff is off.
Comps: 25 2 tanks, 5 healers; 10 2 tanks, 2 healers. Reader
`tools/botobs/bosses/festergut.py` (`--summary` runs `--race`, `--vilegas`
and `--bursts`; `--healers` for heal gaps, `--guide` for the video guide's
tactics), tests in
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
   B's wipes icch17, 11, 20 and 2, and A's icch1. Picked r5; its answer,
   decision 58, is not built yet.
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
- guide (decision 62): healers planted on the far anchors' first spots at 25,
  ranged on 9, 10, 8 before 4-7, a priest's Pain Suppression or Guardian
  Spirit on the holder at 3 Inhaled Blight, Pungent Blight's cover on the raw
  hit every cast with a shadow Aura Mastery paladin, cover class nodes held
  all fight. Untested.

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
- The guide's Aura Mastery on spore bursts too, paladins in rotation (guide):
  every design has one holy paladin, and its 2 min cooldown fits only the two
  Pungent Blights, 2:16 apart.

**User answers in force** (`icc-test-runs.PLAN.md` Decisions): two tanks (7),
five healers at 25 (61), the loop runs without asking (12); 25N and 25H first,
the 10-man checks once 25H passes too (4); two far spore groups at 25 (15);
hunters and rogues spend every Misdirection and Tricks of the Trade on
cooldown on the holder, or the tank taking him over at a swap, never on a
damage dealer (19); the holy paladin and discipline priest heal the holder
first for 8 s after each burst and at 2-3 Inhaled Blight under 50% (58, not
built); the video guide folded in, then one window for kill data and no polish
round after it until the user says (62). No done call yet.

**Open questions:** none; G1-G3 (guide, below) answered in decisions 71-72:
build G1 with healers' HoTs on the paladin, keep G2 and G3.

## Round guide (build `f89dd28f9`, video guide)

**Read:** `_guides/text/festergut.video.md` with its sheet maps, the
`festergut.video.md` section of `review/video-guides-review.md`; `--guide` on
the newest two 25N (`631_300`, `631_301`) and two 25H (`631_285`, `631_286`)
traces of `f89dd28f9`; node coverage over 120 traces. No window read.

**Tactics changed** (each holds at 10 and 25, normal and heroic):

- Stack-point healers: healers take slots by stand-still rank (holy paladin,
  holy priest, shaman, discipline priest, the rest), at 25 4, 5, 6, 2, 7, 3, 1,
  8, 9, 10, so the first two sit on the far anchors' first spots (the sheet's
  H1 and H4, both holy paladins; every design has one, so a holy priest stands
  in); at 10 1, 2, 3, 8, 9, 10 as before. A bot whose slot is the spore anchor
  stands on it, the rest ring round (`SporeStand`).
- Ranged after 11-18 take 9, 10, 8 before 4-7 (review): with the healers on
  the 18 yd ring at 25, 10 (A, B) or 9 (C) still stand past Vile Gas at three
  Inhaled Blight, against 9 and 8 with 4-7 first (10 before this round).
- Externals at 3 Inhaled Blight: one bot priest healer casts Pain Suppression,
  else Guardian Spirit, on the tank he is on while it carries neither nor Hand
  of Sacrifice, nearest first (`icc festergut tank external`, `fg.external`).
- Pungent Blight's cover: dealt on the raw hit every cast (it was cut by the
  lowest Inoculated stack on the map and dealt on 2 of the 6 baseline casts);
  the shadow aura goes to a paladin knowing Aura Mastery (`shadowWantsMastery`);
  the cover's class nodes are held all fight, so Aura Mastery and Divine
  Sacrifice keep for the casts. The personal button still reads the bot's own
  stacks.
- Lust on the pull: already so (Heroism at 0:04 in all four); no change.

**Answers replaced:** none. Decisions 15 and 19 match the guide; 7, 30 and 61
are not tactics; 58 is outside the guide and still unbuilt.

**Dead code removed:** `IsFgPungentCoverHeld` (the lead-in hold, replaced by
the all-fight hold) and the min-over-members Inoculated loop in
`GetFgPungentHit`. Every node fired in the 120 traces or handles a real
mechanic (bloat clear, pungent defensive, goo on heroic).

**Shared code:** `RaidResistAura.h/.cpp` (`shadowWantsMastery`, null for
every other config), `ICCSeams.h/.cpp` (the hook, its forwarder, the config,
Festergut's row). No new coordinate: the stands are existing slots.

**Reader:** `--guide`, one line per tactic with its rule, tested. Baseline
(`f89dd28f9`; pass/FAIL per pull 25N 300, 301, 25H 285, 286):

| Line | Rule | Baseline |
|---|---|---|
| lust on the pull | by 0:10 | pass all (0:03.9-0:04.1) |
| stack points planted | a healer on 4 and 5, off it under 1 s a window | FAIL all: a ranged on 4, a ranged or nobody on 5; off 5.4-9.5 s |
| Inoculated at Pungent Blight | 90% of the living at 3 | pass, pass, pass, FAIL (22/25 at 4:25) |
| swap before 10 Gastric Bloat | peak 9, no explosion | pass all |
| tank buttons at 3 Inhaled | 75% of each stretch | FAIL all (0-54%, one 96%) |
| externals at 3 Inhaled | one on the holder each stretch | FAIL all (one Guardian Spirit in 8 stretches) |
| Pungent Blight covers | shadow Aura Mastery and Divine Sacrifice each cast | FAIL all (both on 2 of 6 casts) |
| raid heal after Pungent | Divine Hymn or Tranquility in 8 s | pass, pass, FAIL, FAIL |
| Vile Gas spread | one player a cast | FAIL, FAIL, FAIL, pass (one cast of 5-6 hit two) |

**Next window's `--guide` should show:** at 25 stack points, externals,
covers and the raid heal passing; tank buttons higher with the externals
counted; lust, swap and Inoculated passing as before; Vile Gas unchanged. At
10 the stack point is slot 1 with the first healer.

**G1.** Should a paladin also cast Hand of Sacrifice on the tank at 3 Inhaled
Blight, as the guide says? It moves 30% of his hits onto the paladin until the
paladin's own health is spent, about 4 s at 25H, so it can kill a healer.
Recommended: no; the two priest externals cover about 18 s of the 30 s
stretch.

**G2.** Should a paladin tank bubble Gastric Bloat off on purpose instead of
waiting for the swap at 9? Recommended: no, keep the swap at 9 and the bubble
only when nobody can take him: the cancelled bubble leaves him on the next
player of his threat list for a swing.

**G3.** Should every damage dealer spend a personal at every Pungent Blight, as
the guide says? Recommended: no, keep it to a bot the hit would leave under
25%: with three Inoculated and the cover the hit leaves most well above that,
and an immunity costs damage in a 5 min race.
