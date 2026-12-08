# Polish log: Festergut (25N, 25H, 10N, 10H)

Trace slug `festergut`, raids `iccn` (25N, 10N) and `icch` (25H, 10H), DC
scenario `icc-festergut`: the lower spire set done (Marrowgar, Deathwhisper,
Gunship, Saurfang), dropped north of his door at (4267.7, 3095, 360.39); DC
engages him on the main tank; Stinky is left alive; the ICC zone buff is off.
Comps: 25 2 tanks, 4 healers; 10 2 tanks, 2 healers. Reader
`tools/botobs/bosses/festergut.py` (`--summary` runs `--race` and
`--vilegas`; `--healers` for heal gaps), tests in
`tools/botobs/tests/test_festergut.py`. Mechanics and decisions:
`docs/raids/icecrown-citadel/festergut.md`. Older rounds:
[history/festergut.md](history/festergut.md).

## State

**Fight model.** Berserk at 5:00 on every difficulty; once it lands his
Gaseous Blight kills the raid within seconds. His health: 25N 52.57M, 25H
67.98M, so 25H needs about 227k raid damage a second from the pull (25N kills
at 3:51-4:07). Inhale Blight every 34 s from 25-30 s; 3 Inhaled Blight from
about 1:38 to the Pungent Blight at 2:08-2:11, and 3:54 to 4:24-4:27. Spore
windows of 12 s every 40-45 s from about 0:20 (7 a pull, a quarter of the
fight). DC engages him from 42 yd, so he walks toward the door and the holder
drags him back. At 25H his swing (42k on plate DPS) kills a damage dealer
outright, and at 3 Inhaled Blight takes a tank from 70% to dead in about 1.2 s.

At 10 his health is 12.24M (10N, kills at 3:05-3:38) and 17.77M (10H, about
59k raid damage a second; kills at 4:29-5:04). The swap at 9 Gastric Bloat
lands at about 2:20-2:30, so the second tank holds him through the second
cycle (2 Inhaled Blight about 3:18, 3 about 3:55). At 2 stacks his swing takes
17-26k off a 51-62k tank every 1.3 s: 3-5 s without a heal kills it. Spore
windows at about 0:21, 1:05, 1:50, 2:33, 3:16, 3:58; both healers stand in the
one far stack, and a bot walking to its stand or out of goo casts nothing.

His reach grows 20% a stack, and two things scale with it. Vile Gas takes a
random player past 14.5, 16.1, 17.7, 19.3 yd from his centre at 0-3 stacks
once 8 (25) or 3 (10) stand there, else anyone; the slots sit at 18 yd (1-7)
and 28.5 yd (8-18). His chase starts once the holder is past both reaches plus
0.5 (10 yd, 14.8 at 3 stacks); he runs 11 yd/s to a tank's 7, so he gains 0.57
yd for each yard the holder walks past that, and stops only at a 400 ms
recheck that finds the holder still.

What kills 25H raids on `0f8518b8e`: in B, a tank death at or before the first
3-stack stretch hands him to the raid and the drags chain, else the raid ends
1-3% short at the berserk; in C, Vile Gas through the melee leg at 3 stacks,
then the berserk. What kills 10H raids on `42a171ef9`: the second tank dead at
2 Inhaled Blight (3:29-3:33), then his melee through the raid; in A, the
berserk.

**Status** (30 pulls each):

- 25N on `0f8518b8e`: clean A 10, B 10, C 10 (meets the 25-man rule, as on
  `e01f91cf8` and `fbd076c73`).
- 25H on `0f8518b8e`: clean A 10, B 4, C 8 (A 3, B 1, C 3 on `fbd076c73`);
  raid damage a second, median, A 235k, B 221k, C 237k. r3's verdict waits for
  a 25H window.
- 10N on `42a171ef9`: clean A 10, B 10, C 10, no death; passes the 10-man
  check. Median A 57.6k, B 61.1k, C 63.1k.
- 10H on `42a171ef9`: clean A 7, B 8, C 8. Median A 59.1k, B 63.0k, C 63.9k.

**Open failures**, ranked by deaths:

1. 10H second tank dead at 2 Inhaled Blight, 3:29-3:33 (icch15, 1, 3, all
   wipes; also icch14 4:15, icch26 1:25): two while both healers walked, three
   of the five holding a button the last-button rule kept for 3. Heal gaps
   fixed r4; the keep at 2 under 40% unread.
2. 10H A at the berserk: icch19, 4, 22 killed at 5:02-5:04 with Gaseous Blight
   deaths, icch13 wiped there; A's median sits on the 59k needed.
3. 25H B wipes, 6 of 10 (Gaseous Blight 131 deaths across the 30, his melee
   94): a tank dead at 1:20-2:00 (icch17, 20, 8), then 7-16 drags from 0:30 and
   his melee or Gastric Explosion through the raid; icch5 lost three melee to
   Vile Gas at 2:14 and hit the berserk at 208k; icch11 and icch2 ran 1-3%
   short. Drag aim fixed r3; the early B tank deaths are unread.
4. 25H tank deaths to his melee at 3 Inhaled Blight: 15 of 60 stretches, 3 in
   the first, the rest 3:32-4:28; B tanks (warrior and bear) die earliest.
5. Vile Gas through the melee leg at 3 stacks, 2:12-2:15: 14 deaths at 25H, 8
   at 25N in 5 pulls. Fixed r3.
6. Early rips: icch24 25H (two melee at 0:13.5-0:14); icch20 10H, a Killing
   Spree started before the brake (cast 0:13.38, brake 0:13.94, rip 0:15.68)
   and its rogue died to one swing. The brake can't stop a spree under way.
7. A paladin holder keeping Divine Protection for 3 can fall under 25%, where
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
  70%. Partly: a button in 48 of 60 25H stretches; three 10H tanks died at 2
  stacks holding it.
- r2 (decisions 15, 19): spore halves at 25; hunter and rogue redirects on the
  holder or the taker. Worked: 1166 of 1220 casts, three stacks a window.
- r3: drag spot short of his chase stop by his overshoot, (0.57 d + 2) / 1.57,
  at least 1.5 yd past his chase range, never short of his spawn. 25H pending;
  at 10 untested (one drag from 0:30 in 30 pulls at each).
- r3: ranged take slots 11-18 first, then 4-7. 25H pending; at 10 a Vile Gas
  on a player inside 1 of 124 casts at 10N, 8 of 184 at 10H.
- r4: far anchors back on their first spot between waves when clear. Pending.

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
  about 4% of raid damage in a race lost by 1-28%, and the deaths sit where
  the holder had no button left; buttons first.
- The drag to his full chase stop, waiting for him to settle (r2): he walks on
  0.57 d + 2 yd past his spawn and the next drag starts the other way.
- Ranged on 4 and 5 first for the nearer spore anchors: at 3 stacks only 7
  then stand past Vile Gas's range.
- Healers healing on the walk, deferred (r4): a stand walk that yields lets
  "set facing" (relevance 37) take the tick before any heal, and the healthstone
  use stops a moving bot; both need blocking for a walking healer first.

**User answers in force** (`icc-test-runs.PLAN.md` Decisions): two tanks (7),
four healers at 25 unless a fifth is shown necessary (8), the loop runs without
asking (12); 25N and 25H first, the 10-man checks once 25H passes too (4); two
far spore groups at 25 (15, Q1); hunters and rogues spend every Misdirection and
Tricks of the Trade on cooldown on the holder, or the tank taking him over at a
swap, never on a damage dealer (19). No done call yet.

**Open questions:** none.

## Round 4 (build `42a171ef9`)

**Read:** `w139-festergut-10n-job15.md` and `w139-festergut-10h-job16.md` (30
pulls each) with their reader summaries; every 10N and 10H trace through
scratch scripts (the 10 s before each tank death: his swings, heals landed,
each healer's casts and walks, the action holding each walking healer; the far
anchor per spore window against healer walks and the tank's lowest health;
Vile Gas casts, drags, raid damage per composition).

**Deaths by pull, short:**

- 10N: 30 kills at 3:05-3:38, no death.
- 10H A: icch1 wiped 3:57 (tank 3:33, then his melee and Gastric Explosion);
  icch13 wiped at the berserk; icch19, 4, 22 killed at 5:02-5:04 with 7, 2, 5
  dead; the rest clean at 4:43-4:58.
- 10H B: icch20 wiped at the berserk after a Killing Spree rip at 0:15 (rogue
  dead 0:16); icch26 wiped 5:05 (a ranged to Blighted Spores 0:40, tank 1:25);
  icch14 lost its tank at 4:15 and killed; the rest clean at 4:34-4:49.
- 10H C: icch15 wiped 3:57 (tank 3:29), icch3 wiped 4:04 (tank 3:32); the rest
  clean at 4:29-4:50.

Across the 30 10H: his melee 38, Gaseous Blight 32, Gastric Explosion 7,
Blighted Spores 4, own blow 3, Gastric Bloat 3, Pungent Blight 1.

**r3 verdicts at 10.** Drag aim: untested, one drag from 0:30 in 30 pulls at
each, ending 0.4 and 1.7 yd from his spawn. Ranged slots: hold, a Vile Gas on a
player inside 1 of 124 casts at 10N, 8 of 184 at 10H (2 past the berserk, 3 in
icch26 with 2 past its range), 2 of 43 at 3 stacks. Both 25H verdicts wait. r1
brake: one rip, icch20's spree cast 0:13.38, before the brake came on (0:13.94).

**Picked: the 10H tank dying at 2 Inhaled Blight** (three wipes). icch3: no
heal landed on the bear 3:20-3:26, 100 to 37%, the priest silent 3.6 s while
its goo dodge and stand walk crossed the goo. icch15: both healers walking
back 3:25-3:30, the bear 100 to 0 in 3.6 s. icch26 and icch14: the window
before ran on far spot 2.

Root cause: a walking bot heals nothing, and the far anchor stuck on the spot
that makes healers walk most. `IccFestergutStandAction` and
`IccFestergutDodgeGooAction` return true while their walk is in flight
(`FestergutActions.cpp:78-81`, `214-216`); `Engine::DoNextAction` stops at the
first action that returns true, so the stand walk (61) and the dodge (96) shut
out every heal (20-36). Over the 30 10H pulls each bot healer walked 26 s with
no heal cast, both at once 11 s (10N 7 and 2); of the both-held time, stand
walks 218 s, dodges 54 s. `Flip` (`FestergutGoo.cpp:27`) moved a far anchor
off a fouled spot and never back, so at 10 it sat on slot 5 (spot 2) for 129
of 190 spore windows. There each healer walked 4.1 s a window against 1.9 on
spot 1, both at once 2.0 s against 0.5, and the tank fell under 40% in 73 of
127 windows against 22 of 61. The first window always opens on spot 1 and
early; from the second on it is 4.1 s against 2.2, 2.1 against 0.7, and 70 of
121 against 17 of 37 (review): the walk holds, the tank-health gap shrinks.

**Fix:** `Flip` (`FestergutGoo.cpp:27-35`) takes a home flag; `UpdateFlips`
sets it for the far anchors while no spore wave is out, so between waves each
goes back to its first spot (1 at 10; 4 and 5 at 25) whenever that is clear,
else flips as before. Legs unchanged. Reader `--healers`: seconds each bot
healer walked without a heal cast, per pull and per spore window with its spot
and the tank's lowest health; tested. Shared code: none.

**Next window should show:** 10H `--spores` with most windows on spot 1,
`--healers` with both at once well under 11 s a pull, no tank death at 2
Inhaled Blight while both healers walk; B and C at 8 or more, A up from 7; 10N
still clean. A tank still dying at 2 stacks with a healer free points at the
last-button keep (a button held under 40%), then at heals on the walk (blocks
on "set facing" and the healthstone). At 25: far halves mostly on 4 and 5,
plus the r3 25H checks (drags, Vile Gas).
