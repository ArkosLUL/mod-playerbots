# Polish log: Festergut (25N, 25H)

Trace slug `festergut`, raids `iccn` (25n) and `icch` (25h), DC scenario
`icc-festergut`: the lower spire set done (Marrowgar, Deathwhisper, Gunship,
Saurfang), dropped north of his door at (4267.7, 3095, 360.39); DC engages him
on the main tank; Stinky is left alive; the ICC zone buff is off. Comps: 25 2
tanks, 4 healers; 10 2 tanks, 2 healers. Reader
`tools/botobs/bosses/festergut.py` (`--summary` runs `--race`), tests in
`tools/botobs/tests/test_festergut.py`. Mechanics and decisions:
`docs/raids/icecrown-citadel/festergut.md`. Older rounds:
[history/festergut.md](history/festergut.md).

## State

**Fight model.** Berserk at 5:00 on every difficulty; once it lands his
Gaseous Blight kills the raid within seconds. His health: 25N 52.57M, 25H
67.98M, so 25H needs about 227k raid damage a second from the pull (25N kills
at 3:58-4:30). Inhale Blight every 34 s from 25-30 s; 3 Inhaled Blight from
about 1:38 to the Pungent Blight at 2:08-2:11, and 3:54 to 4:24-4:27. Spore
windows of 12 s every 40-45 s from about 0:20 (7 a pull, a quarter of the
fight). DC engages him from 42 yd, so he walks toward the door and the holder
drags him back. At 25H his swing (42k on plate DPS) kills a damage dealer
outright, and at 3 Inhaled Blight takes a tank from 70% to dead in about 1.2 s.

What kills 25H raids on `fbd076c73`: the berserk (raid 0-28% short of his
health by 5:00), with the drag walking him round the room in a third of the
pulls, tank deaths at 3 Inhaled Blight with no button left handing him to the
raid, and Vile Gas through the melee in C pulls.

**Status on `fbd076c73`** (30 pulls each): 25N clean A 10, B 10, C 10 (meets
the 25-man rule, as on `e01f91cf8`); 25H clean A 3, B 1, C 3 (A 6, B 2, C 6 on
`e01f91cf8`). 25H raid damage a second, median: A 219k, B 207k, C 216k (227k,
215k, 229k on `e01f91cf8`; whole pull, deaths included).

**Open failures**, ranked by 25H deaths:

1. Berserk wipes (Gaseous Blight past 5:00: 400 deaths to 70140, 116 to
   70137; 23 wipes). The drag ping-pong (fixed r2, judge next window) in 11
   pulls, all wipes; then the spore windows' walks (far group halved at 25,
   r2).
2. Tank deaths to his melee (117 melee deaths) at 3 Inhaled Blight, the holder
   with no button left (fixed r2, judge next window). Healing on the tank past
   the buttons is unread.
3. Vile Gas through the melee leg: 32 deaths, 28 in C pulls (icch6 7, icch21
   7, icch18 5, icch30 5, icch12 3, icch24 1), icch13 (A) 4; at 2:11-2:15 in
   icch18, 21, 24, 30; 25N iccn12 (C) lost 5. Unread.
4. A paladin holder keeping Divine Protection for 3 can fall under 25%, where
   its class nodes cast Lay on Hands or Divine Shield; the bubble hands him on.
   Watch for it in `--tanks` round a Divine Shield cast.

**Fixes in place**

- r1: ICC opener on him (hold damage until a tank held him 2 s) and the brake
  extended to damage dealers at 100% of the holder's threat in his melee range,
  120% out, release 10 points under. Verdict (r2): early rips fixed; it costs
  0.1-0.9% of his health by 2:00. Kept.
- r2: the drag's spot latched as it begins, the drag ended only once he has
  stopped within 2.5 yd or stopped, not mid-cast, with the holder parked on
  the spot; a tank down to one ready button keeps it under 3 Inhaled Blight
  and at 3 spends it only under 70% (`fg.defensive` `kept`), the human call
  likewise. Verdict: pending.
- r2 (decisions 15, 19): at 25 the ranged and healers stack as south and
  north halves (slots 4 or 11, 5 or 12); bot hunters and rogues redirect on
  cooldown onto the holder, or the tank taking him over, the generic redirect
  nodes blocked. Verdict: pending.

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

**User answers in force** (`icc-test-runs.PLAN.md` Decisions): two tanks (7),
four healers at 25 unless a fifth is shown necessary (8), the loop runs without
asking (12); 25N and 25H first, the 10-man checks once 25H passes too (4); two
far spore groups at 25 (15, Q1); hunters and rogues spend every Misdirection and
Tricks of the Trade on cooldown on the holder, or the tank taking him over at a
swap, never on a damage dealer (19). No done call yet.

**Open questions:** none.

## Round 2 (build `fbd076c73`)

**Read:** `w128-festergut-25n-job7.md` and `w128-festergut-25h-job8.md` (30
pulls each); every 25H trace of `fbd076c73` and `e01f91cf8` through scratch
scripts (race, brake time, paired damage per pool, drags and his track, tank
buttons per 3-stack stretch, tank health and heals before each tank death);
boss track rows on icch5 and icch1; `--race`, `--tanks`, `--defensives` on
icch1, 5, 6, 17.

**25H deaths by pull, short** (pre-berserk killers; drags from 0:30):

- Clean kills, no drag, him walking 0-13 yd: icch3, 15, 16, 19, 26, 27, 28.
  icch22 killed with 29 dead (tank at 2:06).
- Three or more drags, all wipes: icch5 22 (401 yd, 86.4%, nobody dead before
  5:00), icch1 11 (after a soulstone at 4:04), icch13 11 (72.6%, tank 1:22,
  Vile Gas 4), icch24 9, icch10 8, icch8 7, icch7 6, icch29 6, icch25 6
  (98.3%), icch6 3 (Vile Gas 7), icch20 3.
- First tank death in the first 3-stack stretch: icch6, 7, 9, 13, 17, 26, 29
  with no button cast, icch10 and 22 with one.
- Vile Gas through the C melee: icch6, 12, 18, 21, 30.
- Tanks dead, then his melee through the raid: icch14 (3:27, 27 melee deaths;
  a ranged dead at 0:31, the pull's only death before 1:00), icch23 (3:58,
  20).

Across the 30: Gaseous Blight 400 (70140) and 116 (70137), his melee 117,
Vile Gas 32, Gastric Bloat 18, Blighted Spores 16, Pungent Blight 6, Gastric
Explosion 4.

**r1 verdict.** Early rips fixed: first deaths at 0:01-0:16 in 4 pulls on
`e01f91cf8`, none on `fbd076c73`. The brake held damage dealers about 22
bot-seconds a pull, 13 in the first 30 s (warriors 6.0, death knights 3.8).
Paired damage per pool, new less old: at 0:30 A −0.33M, B −0.60M, C −0.18M;
at 2:00 −0.23M, −0.61M, −0.09M. The fall from 14 to 7 clean is more than that
cost; the drags and tank deaths deciding most wipes ran on both builds. One
window makes no regression call.

**Picked 1: the drag ping-pong** (bug). From 0:30 he walked 66 yd and was
dragged 10.2 s a pull (`e01f91cf8` 71 yd, 10.9 s; 25N 41 yd, 6.3 s). icch5: 22
drags in 81 s, 401 yd, off his spot 43% of the time, 86.4% by 5:00 with no
death. Root cause: `UpdateDrag` ended the drag at 2.5 yd while he still walked,
and the holder's stand flipped back to its tank spot. A moving victim re-paths
a walking chase (`TargetedMovementGenerator.cpp:330`; the 400 ms stop check at
:283-296 halts him only within reach of a victim standing still), so he walked
on past his spawn, stopped 8-10 yd beyond it, and a drag began the other way;
`DesiredStand` re-aimed `DragSpot` every tick from where he stood, flipping
sides mid-walk. Rows on icch5 at 0:31-0:45 and icch1 at 4:04-4:22 show the
drag ending 0.6-2 yd off his spawn as he runs through it at about 11 yd/s, him
stopping 8-11 yd past it (east-west), then dragged the other way. This is the
lesson's "plan one leg on a boss that has stood still"
(`raid-mechanics-lessons.md`).

**Picked 2: tank buttons at 3** (bug against both guides' "major at 3"). On
both builds the holder had no real button in 74 of 119 stretches at 3 Inhaled
Blight; 30 of those ended in a tank death. The 40% rule fired at 1 stack
(0:33-0:50: Last Stand, Divine Protection, Barkskin) and the 2-stack window at
about 1:03 (Shield Wall, Divine Protection), `NextTankDefensive` spending the
weakest first: icch17 Ichraa Last Stand 0:35, Shield Wall 1:03, dead 2:01;
icch6 Ichgaa Divine Protection 0:33, dead 1:53. Deaths fall 0-28 s into the
stretch, from 70% or more to dead in about 1.2 s; reaction median 0.19 s.

**Fix** (r2): `FestergutStands.cpp:142-157` latches `dragSpot` (new in
`FestergutState.h`) when the drag starts and ends it only once
`movespline->Finalized()` and he is within 2.5 yd, or stopped, not mid-cast
(his cast only pauses the chase, so a parked end there restarts every tick),
with the holder parked on the drag stand (`HolderParked`, :53-57);
`DesiredStand` reads the latched spot. `FestergutDefensives.cpp:41-45`
`KeepsLastButton`: with one
ready physical button, none below 3 Inhaled Blight and at 3 only under 70%
(`FG_TANK_LAST_BUTTON_PCT`), noted `kept`; `CallHumanTank`
(`FestergutTanks.cpp:167`) applies it to a human holder. Shared code: none
(`ReadyTankDefensiveCount` read only). Reader: `--race` adds his walk and the
drags from 0:30 (in `--summary`), `--defensives` each 3-stack stretch with the
holder's buttons and tank deaths; tested.

**Next window should show:** at 25H `--race` with him walking about 15 yd or
less and at most one drag from 0:30, no pull with three; `--defensives` with a
button cast in most 3-stack stretches and fewer than the 9 first tank deaths
in the first stretch; `fg.defensive` `kept` at 1-2 stacks on a tank with one
button left; raid damage medians no lower than A 219k, B 207k, C 216k; 25N
still 10/10/10. A drag ended by the parked clause with him over 2.5 yd off
shows in `--stands` as a tank stand while he still stands off; read it if
the walk line stays high.

**Decisions 15 and 19**, answered after the pick, built on it. `--redirects`
over the 30 25H pulls of `fbd076c73`: Misdirection 427 casts of the 646 the
cooldown allowed (one hunter 7-11 a pull, the other 1-9), 55% on the holder,
39% the other tank; Tricks 571, 41% holder, 30% the other tank, 27% a damage
dealer. The generic picks aim at the main tank, not the holder
(`GenericHunterStrategy.cpp:70-74`), Tricks at the top melee after 10 s
(`RogueValues.cpp:15-73`).

**Fix:** `icc festergut redirect` (ACTION_RAID + 3, `IsFgRedirectDue`,
`FestergutTanks.cpp:218`): a bot hunter or rogue casts on `TakingTank` (:97: a
taunt's caster still on him, else the elected taunter, else the holder; tanks
only, a rogue within 20 yd); the three generic nodes are blocked, the brake
passes it. At 25 `SporeGroupOf` (`FestergutState.cpp:41`) halves the far group
by slot onto slots 4 or 11 and 5 or 12; `UpdateDeal` (`FestergutSpores.cpp:142`)
fills close, then each half, from the nearest spare off a group with two. The
longest walk to a far stack falls from 37 yd to 21 (27 from slot 8). Keys
`fg.sporespot2`, `fg.farshift2`, stand `far2`, carrier 3. Shared code: none.
Reader: `--redirects`, `--spores` with both halves; tested.

**Next window should also show:** each hunter and rogue at 9-11 redirects a
5:00 pull, all on the holder or the taker; at 25 three spore stacks a window,
`far` and `far2` about 7 each; spore-window damage a second nearer the rest;
damage dealers braked under 22 s a pull.
