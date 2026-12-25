# Polish history: Festergut

Older rounds of [the polish log](../festergut.md), oldest first.

## Round 1 (build `e01f91cf8`)

Read: `w126-festergut-25n-job7.md` (25N, 30 pulls, all clean kills) and
`w126-festergut-25h-job8.md` (25H, 30 pulls); every 25H trace through a scratch
race script, now `--race`; `--tanks`, `--defensives`, `--goo`, `--stands`,
postmortem `--death`, `--track`, `--vetoes`, `--idle` on icch1, 2, 11, 13, 24.

**25H deaths by pull, short.** Berserk with nothing before: icch1, 19 (A),
icch23 (B). Tank deaths then berserk: icch5, 11, 20 (B), icch22 (A), icch24 (C);
icch6 (C) killed at 5:04 with 26 dead. Tank deaths then his melee through the
raid: icch13 (A, wipe 4:22). Early damage dealer deaths then berserk: icch2
(0:01, 0:20), icch14 (0:04, B), icch9 (0:16, 0:19), icch30 (0:04, 0:18, C).
Vile Gas through the melee at 2:12-2:13 then berserk: icch8, 17 (B). Kills at
4:44-5:03 with 0-3 deaths, mostly a tank at about 4:00.

**Picked: the berserk race**, and in it the one bug in sight, the early rips.
Root cause, two parts:

1. No opener: Festergut's hook row passed `nullptr` for opener bosses
   (`ICCSeams.cpp:30`), where Marrowgar, Putricide and the rest have one. DC's
   `EngageWithTarget(tank)` gives the tank zero threat, so the first hit wins:
   icch2 imp Firebolt 0.05 s, warrior Charge 0.62, Intercept 0.75, tank's first
   cast (Heroic Throw) 0.90, boss on Ichcay 0.996, Ichcay dead at 1.31 to one
   42k swing. Same pattern on icch13, 14 (Intercept 0.85-0.92), icch24, 16
   (Death and Decay 0.84-0.91).
2. Damage dealers had no brake (`FestergutTanks.cpp:108` braked tanks only), and
   bots carry no generic threat cap. Tank damage stalls 3-8 s while he is
   dragged (icch13 holder 6.6k from 3 to 8 s, top warrior 25.9k to 94k), so arms
   and fury warriors pass 110%: icch9 Ichjay 13.55 and 16.48 s, Ichjax 18.07 s
   (Heroic Strike, Deep Wounds, Overpower), both dead by 0:19.

Cost check: the race is decided by 0-3% (icch1 dealt 99.1% by 5:00, icch19
98.2%), so the brake stops near where he turns rather than at Putricide's 90%.

**Fix** (r1): `GetFgOpenerBosses` in the Festergut hook row; `UpdateBrake`
brakes every duty bot but healers, damage dealers at 1.0 of the holder's threat
in his melee range and 1.2 out (core turns at 1.1 and 1.3), released 0.1 under;
the resolver gives any braked bot nothing; `icc festergut brake hold` blocks
pickers, follow and random moves for any role (targetless, a braked bot drops to
the non-combat engine); `icc festergut brake` also stops Auto Shot or a wand on
him, which `AttackStop` leaves running. Shared code: `ICCSeams.cpp` (Festergut's
row only). Reader: `--race` (in `--summary`, pets counted apart), tested.

**Next window should show:** `--race` with no non-tank hit before a tank died
in most pulls and no damage dealer dead in the first 30 s; damage dealers braked
seconds per pull, not tens; raid damage by 5:00 and the per-composition medians
no lower than above (A 227k, B 215k, C 229k); 25N still 10/10/10. If damage
dealers sit braked for long stretches, raise the caps before anything else.

**Q1 for the user:** at 25H the raid falls 0-5% short of his health by the 5:00
berserk. Each spore wave, every ranged and healer walks to one far stack, up to
36 yd from the far slots and back after: ranged spend 33-39% of a spore window
moving (13% otherwise), and raid damage a second drops up to 11% in the
windows, which fill a quarter of the fight. Choice: let the ranged and healers
form two spore groups at 25 (east and west halves, each stacking on the spore
nearest it, which the third 25-man spore allows) instead of one far group.
Halving the walk should be worth about 1-2% of raid damage, about what A misses
by. Cost: a far half with no spore still walks to the other (as now), and 10-man
keeps two groups. Recommended: yes.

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

## Round 3 (build `0f8518b8e`)

**Read:** `w130-festergut-25n-job7.md` and `w130-festergut-25h-job8.md` (30
pulls each); every 25N and 25H trace through scratch scripts (each drag's
start, end and where it left him against his and the holder's tracks, a fit of
that overshoot, Vile Gas casts against his stacks and who stood past its
range, tank buttons per 3-stack stretch); `--drags`, `--vilegas`, `--race`,
`--tanks` on icch20, 27, 24 and the B wipes.

**25H deaths by pull, short:**

- A: 10 clean, tank deaths only (icch13 2:00, icch4 4:00, 16 4:05, 10 4:14,
  7 4:22).
- B wipes: icch8 (tank 2:00, 12 drags from 0:30, his melee through the raid
  from 4:12, 195.8k), icch20 (tank 1:52, 16 drags, both tanks dead by 2:57,
  wiped 3:58), icch17 (tank 1:20, 7 drags, Gastric Explosion ×11 at 4:27),
  icch5 (Vile Gas ×3 at 2:14, 9 drags, berserk at 208k), icch11 (tank 4:13,
  berserk at 220.7k); icch2 killed at 5:07 with 29 dead to the berserk.
  B clean: icch23 (tank 1:19), 14, 29, 26.
- C: icch27 and icch12 lost the melee leg to Vile Gas at 2:12-2:13, then the
  berserk; icch6 clean with 5 (tank 3:35); icch24's only death a melee at
  0:13; the rest one death or none.
- 25N: 30 clean kills at 3:51-4:07; Vile Gas 8 deaths at 2:13-2:15 in 5
  pulls, his melee 1.

Across the 30 25H: Gaseous Blight 131, his melee 94, Vile Gas 14, Gastric
Explosion 11, Pungent Blight 8, Gastric Bloat 3, Blighted Spores 2, own blow
2, Malleable Goo 1.

**r2 verdicts.** Drag latch: failed. From 0:30 nine pulls had three drags or
more (eleven on `fbd076c73`); 12 of 117 drags ended within 2.5 yd of his
spawn. Last button: partly, a button in 48 of 60 stretches at 3 Inhaled
Blight (45 of 119 on the two builds before), first-stretch tank deaths 3 (9 on
`fbd076c73`), but a tank still died in 15 stretches, mostly the second.
Redirects: worked, 1166 of 1220, all on the holder or the taker. Spore halves:
worked, three stacks a window, `far` and `far2` 6-8 each, damage a second in
spore windows equal to the rest. r1 brake: one rip (icch24 0:13).

**Picked 1: drags chaining past his spawn** (bug, r2's own target). icch20
`--drags` from 2:13: five drags in 17 s, each with the holder parked on the
spot 10 yd past his spawn, each leaving him 4.7-7.9 yd past it on the far side
(`past` 6.7, 4.7, 5.7, 7.9, 5.9), the next starting 0.21-0.27 s later the
other way. Root cause: `DragSpot` (`FestergutStands.cpp:28`) put the holder at
his full chase stop beyond the spawn. The chase
(`TargetedMovementGenerator.cpp`, `pitfalls.md` "A chase doesn't settle") starts once the holder is past both
reaches plus 0.5 and heads for its near point at 11 yd/s to its 7 until a
400 ms recheck finds it still, so he gains 0.57 yd for each yard the holder
walks past that range and arrives with way on. Over the drags from 0:30 that
began 3.4-10.5 yd off, least squares gives `past` = 0.43 d + 2.0; at the
chase's own 0.57 the residual has median 1.9, 80% within about 7.5 yd where
he moved (`--drags` reads where he stopped, the first sample from a drag's
end). With d 3.5-10 that leaves him 4-8 yd past, over the 3.5 yd trigger,
and the next drag starts.

**Fix 1:** `DragSpot` (`FestergutStands.cpp:36-40`) leads the spot past his
spawn by reach − (0.57 d + 2) / 1.57, which centres the fitted landing on his
spawn (the least-squares fit lands him within 2 yd of it), at least reach + 1.5 − d so the holder stands 1.5 yd past his chase
range (else he never moves; `FG_DRAG_PULL` asserted over `FG_STAND_PARK`),
never short of his spawn. d 6 at no stack: 6.6 yd past the spawn instead of 10.
Constants `FG_DRAG_CATCH_UP`, `FG_DRAG_OVERSHOOT`, `FG_DRAG_PULL` in
`FestergutCommon.h`. Latch and end unchanged.

**Picked 2: Vile Gas through the melee at 3 Inhaled Blight** (bug).
`boss_festergut.cpp:224-236` takes players past combat range 5 (his reach plus
6.5 from his centre: 14.5, 16.1, 17.7, 19.3 yd at 0-3 stacks), anyone when
fewer than 8 (25) or 3 (10) stand there. At 3 stacks the 18 yd ring falls
inside, and the ranged took 4, 5, 11-14, 6, 7, 15, 16: ten ranged put six on
the outer ring, with slot 8's healer 7 out, one short. Over the 60 pulls
every cast with the quota met (292) went out; at 3 stacks 41 of 72 casts were
short of it, and 37 of those landed inside. icch27 2:08: "3 stack(s), 19.3 yd: 7 past; on Icidag (melee)
IN, 12 hit"; 4:19 the same with 6 hit.

**Fix 2:** `RANGED_SLOTS` (`FestergutTick.cpp:40`) takes 11-18 first, then
4-7: at 25 the ranged fill all eight outer slots, so 9 stand past 19.3 yd with
slot 8's healer (C's nine ranged too); at 10 they take 11-13. Healer and melee
fill orders unchanged; the two moved to 17 and 18 walk 18 yd to their spore
anchor instead of 10. Shared code: none. Reader: `--drags`, `--vilegas` (in
`--summary`); tested.

**Next window should show:** 25H `--drags` with most drags from 0:30 ending
within 3.5 yd of his spawn, `past` around 0 either side, few followed by
another within 1 s, and `--race` at most two drags from 0:30 in most pulls;
if `past` runs below −3, lower `FG_DRAG_OVERSHOOT`. `--vilegas` with 8 past
at every 25-man cast and none on a player inside at 3 stacks. 25N 10/10/10,
25H A 10 and C 8 held, B up from 4. Then read the B tank deaths at 1:19-2:00:
the holder's health, buttons and heals in the 5 s before.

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

## Round 7 (build `f094c7a60`, plan decision 131)

**Read:** `w145-festergut-25n-job19.md` (29 of 30 valid) and
`w145-festergut-25h-job20.md` (30); `--guide` on all 62 traces with the r6 and
r7 readers; scratch scans of first targets, tank paths, paladin rosters, Hand
gaps and every shared Vile Gas cast's auras and hits; DBC 69240, 71218,
69248, 71288, 73174, 355, 6795, 6940; `ConfusedMovementGenerator.cpp:28-41`,
`boss_festergut.cpp:224-236`, `BurstCooldowns.cpp:91-122`.

**Deaths:** 25N: his melee 7 in 6 pulls, about 0:04 (iccn14 Icnoad at 4.7 s).
25H: 20 wipes, all at the berserk 0.5-9.1% short; Gaseous Blight 578, his
melee 49, Blighted Spores 14, Gastric Bloat 14, Pungent Blight 2, goo 2.

**Verdict on r6** by composition: 25N A 10, B 10, C 9 clean (10 each before),
the early melee deaths new. 25H clean A 1, B 1, C 5, kills 1, 1, 7 (2, 1, 8 and
5, 2, 8 on `f1cd37a61`), on a build with an upstream merge another lane
studies: no regression call. Opening spots held, but their pets took him
first; Hand of Sacrifice in 36 of 62 pulls, none in the rest; Nitro used in
every pull, its fails the reader's.

**Failures picked**, all by pulls missed:

1. Opening spots (61). In about 50 pulls a pet held him first: owners on the
   spots pick him on their first tick (8-13 ms), `CommandPetAttack` sends the
   pet and it hits at about 0.07 s, while DC's tank has 0 threat. In 11 a
   healer's proc threat at 0.2 s turned him, the tank taunting him off by
   1.2 s with no hit landed: the reader's rule, not a miss.
2. Lust (19) and B's early melee deaths. In warrior-and-druid pulls the
   tanks enter in battle stance and caster form, the stand walk (RAID + 1)
   claims every pass for its 7 s walk, Taunt 355 needs Defensive Stance and
   Growl 6795 bear form, so `TauntUsable` (ICCSharedHelpers.cpp:354) fails
   and he stays on pets, melee and healers until about 7.5 s (iccn14 Icnoan
   hit 31.7k at 2.6 s). The lust waits for a tank held 3 s, so Heroism lands
   at 10.6-12.9 s in all 19.
3. Vile Gas spread (20). 69248 disorients the victim at half speed (aura 5,
   33); `ConfusedMovementGenerator` wanders it within a 4 yd box. Its
   71288/73174 pulse (8 yd, every 2 s) hit a neighbour 9.2-10.7 yd from its
   landing spot on the third pulse in 15 of 23 shared casts, at 7.2-7.7 yd by
   then (iccn14 1:27: the victim 2.8 yd off its spot, Icnoaf at 7.7). 3 more
   landed on two within 8 yd (icch14 4:15, icch7 4:20, icch17 2:09), 5 on a
   spore stack.
4. Nitro (15) and Inoculated (11), the reader's: the end of a 5 s walk counted
   a walk back or one cut by the pull's end or a death; Inoculated missed
   stacks landing during the 3 s cast and counted a Pungent Blight the kill
   cut off.
5. Hand of Sacrifice (27): all or nothing per pool, with the same paladins,
   health, range and mana either way and the last Hand 500-2200 s back. Not
   root-caused.

**Fix:**

- Pet hold (`FestergutTick.cpp` `UpdatePetHold`, `fg.petsfree`; node `icc
  festergut pet hold`, RAID + 12.5, on `EncounterHelpers`'
  `SetMinionStancesForHold`): passive from the engage until a tank holds him
  2 s, at most 5 s; the target pick then sends them.
- Tank stance (`GetFgTankStance`, node RAID + 13, like BQL's): Defensive
  Stance, else bear form, at once in the fight.
- Vile Gas step (`FestergutStands.cpp` `UpdateGasClouds`, `UpdateGasStep`,
  stand `gas`): each victim's spot as its gas lands; a non-tank bot within 12
  yd (8, the wander, a yard) steps to the nearest spot within 8 yd clear of all,
  until the gas ends.
- Hand probe: `fg.handwhy` per non-holder paladin (`ExternalBlocker`, split
  from `ReadyExternal`).

**Reader:** opening passes on a tank holding him with no non-tank hit and no
pet his target before it (hits on pets go untraced), with when pets went loose;
Nitro takes the farthest point within 5 s and skips cut walks; Inoculated
counts stacks landing before the cast does and skips a cut cast; a stretch
without a Hand names each paladin's blocker. On the same traces the opening
misses 59 of 62 (a healer's momentary turn now passes), Nitro 1. Tested.

**Shared code:** none changed. Read only: `EncounterHelpers` pet-hold and
hazard-sweep helpers, `ICCSharedHelpers` `TauntUsable`, `BurstCooldowns.cpp`.
The gas step walks at most 8 yd from a slot inside the probed 2-44 yd rings.

**Next window should show:** `--guide` opening passing in every pull with its
slots reached, pets loose by about 3 s; no 25N death in the first 10 s; lust
passing; Vile Gas spread failing only on a two-player landing or a stack, with
`gas` stands in `--stands`; Nitro and 25N Inoculated passing; every stretch
without a Hand naming its blockers; 25H damage by 1:00 at least
`f094c7a60`'s.

## Round 8 (build `f6aff54e5`, before the enchant fix)

**Read:** `w147-festergut-25n-job19.md` and `w147-festergut-25h-job20.md`,
leaving out the pulls the 14:00 instance reset cut (DC "Left the dungeon": 11
at 25N, 2 at 25H), 47 left; `--guide` on all 47 with the r7 and r8 readers;
scratch scans of cover records, the externals cast per stretch, holder auras,
pet casts and hold acts at the engage, Vile Gas casts against spore waves,
stack-point carriers, Inoculated records; `PetAI.cpp:248-326`,
`Spell.cpp:5849-5894` (`HandleThreatSpells`), `SpellIdValue.cpp`,
`PlayerbotAI::CanCastSpell`.

**Deaths:** 25N none. 25H: 10 wipes, all at the berserk; Gaseous Blight 414,
his melee 25, Blighted Spores 14, Gastric Bloat 6, Pungent Blight 1 (icch27);
one tank before it (icch5, 1:50).

**Verdict on r7** by composition: 25N A, B, C all clean (19 pulls), no early
melee death (7 in 6 pulls before). 25H clean A 1, B 6, C 7, kills 3, 7, 8,
against 1, 1, 5 and 1, 1, 7 on `f094c7a60`: up, no regression. Lust passed
47 of 47 (19 misses); Nitro 1 (15). Opening: B clean, C but icch21's slots,
A failed 8 of 14, each a Wolf first. No Vile Gas neighbour hit by the wander.
The Hand probe read `ready` through stretches with no Hand: that led to the
cause below.

**Failures picked**, by pulls missed:

1. Hand of Sacrifice (21), tank buttons (18), externals (9), all the same
   pulls. A holy priest holds Pain Suppression in its inactive spec: `spell
   id` resolves it, so `ExternalBlocker` passed and `UpdateExternal` ranked
   it first (index 0) for good. Its own trigger's `CanCastSpell` refused
   Pain Suppression and cast Guardian Spirit, or nothing once that was on
   cooldown, and no paladin was ever picked: their `icc festergut tank
   external` trigger checked about 1100 times, fired 0. Failing pulls open on
   Guardian Spirit (9 of 21, 0 of 26 passing), passing ones on Pain
   Suppression then Hands.
2. Vile Gas spread (14). 12 of 18 shared casts landed 0.3 s before a spore
   wave (about 2:31, 4:16, 4:45-4:50); the gas step is off inside a wave, so
   the stack formed on or round the victim, often the planted healer (icch3:
   gas 2:32.9, wave 2:33.18 to 2:45.16). 3 landed on two within 8 yd, goo
   `spread` leftovers 2.6 yd and more off their slots (icch5 0:42, icch16
   0:44, icch1 3:35) and icch4 4:16 6.5 yd off with no goo; 1 between the
   tanks (iccn13 4:17).
3. Opening spots (9). In A the hunter's Wolf turns him at 0.23-0.35 s: its
   Rabid, Furious Howl, Call of the Wild or Dash land 21-143 ms in, and a
   positive spell's threat goes to every enemy fighting its target
   (`HandleThreatSpells`). B and C pass on a druid tank's bear form at 24 ms.
   icch21 (C) reached none of 9 slots, untraced.
4. Stack points (6): `SpareCarrier` gave the planted healer, seated on its
   group's anchor, to an empty group for the whole wave (icch3, 4, 8, 11, 15,
   17); goo dodges add 1-1.6 s.
5. Inoculated (6): 2 the reader's: Pungent Blight's removal is recorded 10 ms
   before cast + 3 s (icch16 and icch20 read 0 of 25). The other 4 miss one
   burst for a group (icch11's north half the first wave), untraced.
6. Covers (4): Divine Sacrifice dealt (`icc.cover` 2) but not cast. iccn9's
   tank paladin ran `icc festergut cast pungent cover` 1.4 s before the
   landing, verdict FAILED; iccn17's holy paladin never fired, casting Holy
   Light. Shared `RaidDefensive`, left open.

**Fix:**

- `ExternalBlocker` (`FestergutDefensives.cpp`) returns `spell` unless the
  caster `HasSpell` it, so the pick ranks only castable externals.
- Pet buff hold (`HoldFgPetBuffs`, `IsFgPetBuffing` in `FestergutTargets.cpp`;
  the pet hold node): while held, the pet's positive autocasts go off, and
  come back as the stance does (`fg.petbuffs`).
- Gas step in a wave (`UpdateGasClouds`, `UpdateGasStep`; `gasStepsOpen`):
  steps also inside a spore wave while the longest gas ends 3 s
  (`GAS_REJOIN_MS`) before the first Gas Spore does.
- `SpareCarrier` (`FestergutSpores.cpp`) ranks a carrier seated on its own
  group's anchor last, and so does the pick across groups (review: with a
  human carrier beside it, the planted healer was a group's only spare);
  `SeatedOn` moved to `FestergutState`.

**Reader:** Inoculated skips removals inside the cast (fails 6 to 4); stack
points leave out `gas` stand time; docs for `fg.petbuffs`. Tested.

**Shared code:** none changed. Read only: `EncounterHelpers` pet hold,
`RaidDefensive` covers, `SpellIdValue`, core `PetAI` and `Spell`.

**Next window should show:** `--guide` Hand of Sacrifice, tank buttons and
externals passing in every pull, Pain Suppression or a Hand first; A's
opening with no pet first, `fg.petbuffs` `held` then `free`; Vile Gas spread
only on two-player landings, `gas` stands inside waves, Inoculated not worse;
stack points passing; 25H damage by 1:00 up on `f6aff54e5` with the enchant
fix.

## Round 9 (build `2ecfc013c`, the enchant fix in)

**Read:** `w148b-festergut-25n-job3.md` and `w148b-festergut-25h-job4.md`, 60
valid pulls; `--guide` on all 60 with the r8 and r9 readers; `--defensives` on
icch13; scratch scans of `icc festergut stand` move refusals, ritual channels
and their helpers, the cover holders' actions, each multi-hit Vile Gas's
victims and stands at cast and hit.

**Deaths:** 25N iccn19 a healer to his melee at 0:01. 25H: wipes icch1, 4, 13,
14, 19, 20, 29 at the berserk 0.3-1.4% short; Gaseous Blight 263 in 13 pulls
at 5:01-5:03, his melee 18, Gastric Bloat 8, Blighted Spores 7.

**r8 verdict:** worked in A, B and C (see Fixes in place); Vile Gas spread 14
to 9, its stack cases now at the seventh wave; Inoculated 4 to 7, covers 4 to
6, by causes below.

**Failures:**

1. Opening (11 of 12): the slot-13 warlock channelled Ritual of Souls from
   about -28 s to +8.5 s off its slot. `join ritual of souls` and `use
   soulwell` are movement actions, held by `icc festergut opening still` and
   `stand hold` once `openingReady` flips, so no helper clicked, and `WalkTo`
   refuses while casting. Passing pulls: two helpers clicked at -29.7 and
   -29.4 s, before the opening. Casts at -16, -11 and -7 s came inside it.
2. Vile Gas (9): icch11 4:48.8 on Ichlao (slot 14), stand at the hit `far2`, 6
   hit; icch22 4:51.5 5, icch30 4:46.6 6, icch28 4:44.6 4, icch19 4:49.6 5,
   icch25 4:51.5 3: the victim on its slot at the cast, in its stack 3.5 s
   later (69248 and the pulses go round where it stands at the landing). icch3
   0:43, icch14 4:16, icch25 0:44: the slot-5 healer 3.3-6.5 yd from a
   slot-12 or slot-7 victim, waiting where a goo dodge left it
   (`GetFgStandWalk` false while its stand is under goo). icch27 4:14.8, 10
   on the leg: the quota short while far players walked back (3).
3. Inoculated (7): icch27 wave 4, the close carrier rogue Killing Spree'd 8.9
   yd off at 2:38.9 and its walk back was refused `dup` (`IsDuplicateMove`, 5
   s) to the 2:42.74 burst; 6 close members missed it. `WalkTo` stamped
   `walkIssuedMs` on refused moves, so its 500 ms stall clear never fired.
   Icidaq walked to the wrong anchor after a burst: a one-tick re-deal as the
   spores expired one by one (`UpdateDeal`), then the right walk refused
   `wait` (`IsWaitingForLastMove`, same priority inside the first walk's
   delay) about 4.5 s; every engage's holder drag is refused about 4.5 s too.
4. Covers (6): iccn18 Icnsaa Hammer of the Righteous 2:12.777, the cover
   FAILED 2:12.965 on the global cooldown, landing 2:14.41, next tick 2:14.44;
   icch19 Ichtaa the same at 4:29.3-4:31.0; all 6 a spell within 0.25 s before
   the 1.5 s window. Aura Mastery is off the cooldown, cast in all.
5. Tank buttons (2): icch13's death knight cast Icebound Fortitude at 3:25 on
   its health, leaving Vampiric Blood for the 3:53 stretch.

**Fix:**

- `UpdateOpeningReady` waits up to 10 s (`FG_RITUAL_WAIT_MS`) while a group
  warlock's portal stands; `icc festergut ritual hold` blocks `ritual of souls`
  once the opening is ready (`IsFgOpeningReady`); `WalkTo` breaks a Ritual of
  Souls channel pinning it.
- `icc festergut pungent cover gcd` blocks `Family::Spell` for a bot holding
  an uncast global cooldown cover (`IsFgPungentCoverPending`, shared
  `RaidCoverDealt`).
- `WalkTo` stamps only issued moves, and clears the last movement on a stall
  or a new spot mid-walk.
- `UpdateDeal` keeps the deal while carriers only drop out under the same
  holder at the burst, the rest within 1 s of theirs (`OnlyCarriersLeft`,
  `SporesRunningOut`); a death before it deals again.
- `icc festergut stack spree` holds `killing spree` on a spore stand
  (`IsFgInSporeStack`).
- `FestergutScripts.cpp` hooks the Vile Gas cast (`NoteFgVileGasCast`);
  `UpdateGasClouds` adds its victim at its cast spot for 2.5 s; `DesiredStand`
  gives a gassed bot that carries no spore its slot, not a spore stand.
- `GetFgGooWait`: a ranged bot whose stand is under goo, standing within 8 yd
  of a member or held stand, walks to the spread dodge spot, which now keeps
  8.5 yd from held stands too (`SpreadFrom`).

**Reader:** Inoculated's three due drop by one per burst under 6 s before the
landing (iccn9 read 0 of 25, now 24 of 25 at 2); tested.

**Shared code:** `RaidDefensive` (`RaidCoverDealt`, a read), `ICCScripts.cpp`
(registers `AddSC_IccFestergutBotScripts`). Read only: `MovementAction` gates,
`RitualOfSouls*`, core `boss_festergut.cpp` and `spell_paladin.cpp`.

**Next window should show:** opening spots in every pull, no ritual channel
past the engage; Divine Sacrifice at every Pungent Blight; Vile Gas on one
player but on a carrier or between tanks; Inoculated at both Pungent Blights;
few `icc festergut stand` refusals of 1 s or more; 25H A and B at 8 clean.

## Round 10 (build `5d8570dba`, round 9's fixes)

**Read:** `w149-festergut-25n-job19.md` and `w149-festergut-25h-job20.md`;
103 traces (56 25N, 47 25H, voided pulls included): `--guide` on all with
the r9 reader; scratch scans of the pre-roll snapshots (the nearest player or
pet to his spawn, moving or not), the opening walks' paths, DC's run start to
engage, each multi-hit Vile Gas's victims and goo dodges, the Inoculated
misses' stacks and anchor flips, Nitro walks; `w148b` (`2ecfc013c`) pre-rolls
for comparison.

**Deaths:** 25N none. 25H: Gaseous Blight 70140 603 in 27 of 47 pulls
(median 5:03), 70137 87 in 4, his melee 56 in 25, Gastric Bloat 12 in 12,
Blighted Spores 8 in 3; tanks before the berserk icch8 3:35, icch1 2:50 and
2:56, icch16 2:50.

**r9 verdict:** covers worked in A, B and C (6 to 0). The redirect broke the
opening (below). Inoculated 7 of 30 to 8 of 47 and Vile Gas 9 of 30 to 8 of
47, by new causes; the seventh-wave stack case fell from 6 to 2, the slot-5
goo wait case to 0. Ritual hold not judged: the regression hid the opening.

**Failures:**

1. Engaged before DC's start step (85 of 103; 2 of 62 on `2ecfc013c`): in
   every one the raid was mid opening walk (begun about 4.6
   s before the engage, 10-28 s after DC's run start) and a hunter's Worm or a
   mage's Water Elemental, trailing on its owner's inner side, stood at
   22.6-23.3 yd in the last pre-roll snapshot (22.3-22.7 in the first in the
   pull) while its owner walked a tangent at 26.0-26.4 yd (drop, toward slot
   12, re-aimed at slot 16 as soon as `PathClear` passed at 26, then 18).
   Valid pulls had the walk done (pets parked at 25.0-25.7) or not begun. r9's
   `WalkTo` takes a new spot at once, so the walk re-aims every tick and
   converges on his 26 yd edge; before it the late re-aim passed via ring
   slots (chords 26.6 yd or more) and pets stayed at 23.0-23.3. Core: the boss
   aggroes a pet at `GetAggroRange(pet)` (23 at level 80), 3D, no radii; a
   following pet sits `GetCombatReach() + PET_FOLLOW_DIST` off its owner at
   `PET_FOLLOW_ANGLE` (left), all parked pets measured 3.50 yd.
2. Opening not begun by DC's start (7 valid): the opening waits on paladin
   blessings and rituals; DC started right after (iccn23 held 1 s, icch19 30
   s). DC-side timing, left open.
3. Vile Gas (8): icch20 1:26, icch25 1:28, icch21 2:49, 8-10 hit: the victim
   a healer on slot 7 (4285.62, 3140.54); a melee on leg 2 (15.2 yd off) took
   a goo dodge `spread` to (4278.53, 3137.97), 7.2 yd from it, and the pulse
   spread. `GetFgGooDodge` never looked at gas: a close role's `spread` is the
   goo alone. icch9 4:50 and icch21 4:47 (6 hit): the seventh-wave cast on a
   coming carrier. icch30 2:56 a healer walking back from a burst past a
   victim; icch15 4:14 and icch30 landings co-hitting at 12.6 yd; icch10 a
   melee carrier walking; icch9 a ranged at 9.9 yd.
4. Inoculated (8): sub-stacks of 3-6 missing one burst. icch25 3:14 wave: goo
   at 3:25.0 flipped the far anchor 1 to 2, 1.5 s before the 3:26.5 burst,
   moving the far stack about 14 yd off its carrier. Not fixed: a flip near
   the burst should shift locally; needs its own round.
5. Nitro (3): boost, then the stand changed within 0.2-0.3 s (goo out, leg,
   close at the wave; a carrier deal flicker; far to slot), so the boosted walk
   ended at 4-12 yd. Minor, left.
6. Tank buttons (5): not traced this round.

**Fix:**

- `OpeningStand` checks paths with `OpeningPathClearance`: the bot's own 26
  yd, or per living non-totem combat minion in `m_Controlled` its aggro range
  plus `m_CombatDistance`, its combat reach, `PET_FOLLOW_DIST` and
  `FG_OPENING_PET_MARGIN` (1 yd), 27.5 for a 1.5 yd pet; the slot itself still
  on the bot's 26. A simulation of the re-aiming walk from the drop over
  w149's slots reaches every slot at 27.5 (closest 27.55); past 28 yd the
  walk stops at the first ring slot.
- `GetFgGooDodge` adds every other victim's gas spot at `FG_GAS_KEEPOUT` (12,
  moved to `FestergutCommon.h`) to the goo; `spread`, then `tight`, then the
  goo alone (`fg.goo` `goo`). Review: only while `gasStepsOpen`, so inside a
  wave a dodger isn't sent off a gassed carrier's burst the gas step keeps it
  on; all three 25H pulls on `5d8570dba` whose goo dodges ran bots into a gas
  (icch20's 1:30 among them) dodged between waves.

**Reader:** `--guide` opening spots names the non-tank bot or pet nearest his
spawn before the engage and fails one inside 23 yd (`preroll_nearest`);
`fg.goo` documents `goo`. Tested.

**Shared code:** none changed. Read only: `m_Controlled`, core
`Creature::CanStartAttack` and `GetAggroRange`,
`FollowMovementGenerator`, `PetDefines.h`.

**Next window should show:** no pull engaged before DC's start step; the
opening line's nearest before the engage 23.5 yd or more wherever the walk ran
and every slot held where it ran to the end; `fg.goo` `goo` rare and no Vile
Gas shared through a goo dodge; covers still 0 misses; 25H A and B at 8 clean.

## Round 11 (build `852104884`, round 10's fixes)

**Read:** `w150-festergut-25n-job19.md` and `w150-festergut-25h-job20.md`;
60 traces, all valid: `--guide` on all (r10 and r11 reader), `--flips` on
all, `--race` and `--tanks` where deaths fell; scratch scans of his melee
hits before the pets went loose with each victim's actions before them, the
pre-roll nearest units, every far anchor flip and shift against its burst's
Blighted Spores (30 25H pulls), Nitro walks, Vile Gas aura and damage lag
after the cast record (304 casts).

**Deaths:** 25N: iccn7 Icnhac (priest) at 1.323 s, iccn19 Icntad (shaman)
1.333 s, iccn22 Icnwad (shaman) 1.340 s, all A, to his melee. 25H: Gaseous
Blight 70140 224 in 11 pulls, 70137 46 in 2, his melee 18 in 9, Blighted
Spores 9, Gastric Bloat 8, Pungent Blight 3 (icch1 2:11, icch10 4:28, icch16
4:29: each a player a late flip left out of a burst), Malleable Goo 1. Not
clean: A icch1, 4, 13, 16, 19, 22 wiped at the berserk 0.3-1.7% short, icch25
killed with 23 dead; B icch20, 23 wiped, icch29 killed with 25; C icch24.

**r10 verdict:** worked. Engaged before DC's start step 0 of 60 (85 of 103),
nearest non-tank unit before the engage 23.7-25.0 yd, every opening slot
held. Goo dodges: `spread` 1102, `stand` 1868, `tight` 14, `goo` 0; no Vile
Gas shared through a dodge. Covers' 2 misses (iccn25 A, iccn26 B) are a
second Pungent Blight cast at 4:24-4:25 that the kill at 4:25.7-4:26.8 cut
off: a reader rule, fixed. 25H A 3, B 7 clean: not yet 8.

**Failures:**

1. Healers hit in the opening (3 deaths, 12 more pulls with a healer his
   first victim at 0.17-0.34 s). Slot 1-7 healers wait at the drop and walk
   at the engage along his path to the main tank. At about 1.25 s he is 10
   yd off his spawn, `DesiredStand` (`FestergutStands.cpp`) drops the slot
   stands, nothing owns the healers' attack family, and generic `dps assist`
   fires (1295-1302 ms); the healer swings in his reach (an Improved Leader
   of the Pack heal at 1304-1316 ms shows the crit), he turns and kills it
   20-30 ms later, under the 300 ms snapshot. The early first victims each
   followed that healer's `dps assist` at 75-266 ms. `RaidOpener.cpp` holds
   only `IsRaidDpsBot`, `UpdateBrake` (`FestergutTanks.cpp:131`) skips
   healers, `ResolveTarget` returns nothing for them.
2. Inoculated (7 25H pulls): 5 follow a far anchor flip late in the wave
   (icch28 4:11 1.3 s before the burst, 5 of 9 missed; icch1 1:17 2.8 s;
   icch12 2:45 2.2 s; icch10 4:07 1.0 s; icch16 2:43 2.5 s and 4:10 2.0 s).
   `UpdateFlips` (`FestergutGoo.cpp:56`) flips any time in the wave; the
   stack walks 14.4 yd and its members arrive after the burst. Over 30 pulls:
   flips 1-3 s before the burst 18, 11 with a miss (5/9, 5/8, 3/7, 2/16,
   2/8, 2/7); from 3.4 s on no miss of more than one. 2 follow a close shift
   (icch3 2:01 1.0 s before, 3 melee 7.3-7.9 yd off the tank carrier; icch7
   4:11 0.65 s, 2 melee 11.6-11.9 yd off): left open.
3. Nitro (3): icch6 3:24.9 a late flip then the burst (12.3 yd); icch1
   4:50.3 a gas step 0.76 s after the boost (12.4); icch7 0:26.5 a deal
   flicker sending the bot back 183 ms later (3.2 yd). Left open.
4. Vile Gas (1): icch12 2:53.4 on a slot-14 ranged; a slot-5 healer walking
   back from a goo-wait spread spot passed 1.2 yd from it at the cast, the
   gas step began 0.74 s after, the aura landed on both at +1.57 s. Left
   open (Known gaps).

**Fix:**

- `IsFgBraked` (`FestergutTanks.cpp`) is also true for a duty bot healer
  until `fg.petsfree`: the brake block holds its `dps assist` and pickers,
  the multiplier zeroes all but heals on him, the brake stop ends a swing.
  Healers stay out of `fg.brake`, so `--race` brake time is unchanged.
- `UpdateFlips` takes the soonest Gas Spore's time left (`SporeLeftMs`, now
  shared with `UpdateGasClouds`) and leaves both far anchors alone inside a
  wave under `FG_FLIP_CUTOFF_MS` (4000); `UpdateShifts` then moves the stack
  at most 7.5 yd off one impact. The leg flip is unchanged.

**Reader:** `--guide` opening counts non-tank melee hits until the pets go
loose (or a tank took him, if later): it now fails iccn7, iccn19, iccn22.
Covers and raid heal skip a Pungent Blight cast that lands after the pull's
end: iccn25 and iccn26 pass. New `--flips`: each far flip and shift inside a
window against its burst, the stack's living bots and those its Blighted
Spores missed. Tested.

**Shared code:** none changed. Read only: `RaidOpener.cpp`, `ICCSeams.cpp`,
core `ThreatManager` (victim switch 110%/130%) and `Unit::EngageWithTarget`.

**Next window should show:** no healer hit by his melee before the pets go
loose (`--guide` opening passing in every pull); `--flips` with no far flip
under 4 s before its burst and far shifts there keeping their stacks whole;
Inoculated failing only on a late close shift; covers and raid heal passing
everywhere; 25H A and B at 8 clean.

## Round 12 (build `347e9b710`, round 11's fixes)

**Read:** `w151-festergut-25n-job19.md` and `w151-festergut-25h-job20.md`;
60 traces, all valid: `--guide` on all, `--flips`, `--goo` and `--vilegas`
where they failed; scratch scans of his target and melee before the pets
went loose against each healer's casts and yards, Vile Gas casts against
each player's spot, stand walks against the bot's last action, goo flight
times against the hits (icch10: within 0.10-0.15 s).

**Deaths:** 25N: iccn19 Icntad (shaman, A) to his melee at 0:01. 25H:
Gaseous Blight 70140 246 in 11 pulls, 70137 44 in 2, his melee 27 in 14 (6
healers at 0:01: icch1, 4, 16, 28 A, icch18, 24 C), Blighted Spores 11,
Gastric Bloat 4, Pungent Blight 2 (icch21 2:14, icch19 4:27), Vile Gas 1.
Not clean: A icch1, 4, 19, 22, 25, 28 wiped at the berserk 0.1-2.7% short,
icch7 killed with 23 dead; B icch20, 23, 29 wiped, icch5 killed with 17; C
icch9 wiped.

**r11 verdict:** the healer brake failed: `dps assist` no longer fires, yet
opening misses rose from 3 to 7 (25N A 1, 25H A 4, C 2). The flip cutoff
worked: Inoculated misses 7 to 2, no far flip under 4 s before a burst.

**Failures:**

1. Opening (7). Every victim is the restoration shaman on slot 6. At
   1.18-1.40 s his drift past 10 yd drops the slot stands; in that tick the
   shaman, walking in about 11-14 yd from him, casts Riptide (Ancestral
   Awakening and Echoes of Light with it); he turns to it 2 ms later and
   hits 30-100 ms after: icch28 Riptide 1.263, hit 1.295 (39k); icch1
   1.404/1.472, 10.1 yd off and walking; icch18 1.183/1.234; icch24
   1.232/1.331. He also turns to healers 12-15 yd off at 1.15-1.29 s without
   a hit (icch13, 22, 25). His zone-wide combat puts every healer on his
   threat list, and the tank's threat is low that early. Slot 6 lies about
   24 yd from his drifted spot, 4 and 5 about 18, so the stand drop is
   needless there.
2. Vile Gas spread (3). iccn9: warlock Icnjal channelled Drain Soul from
   3:23.73 through the wave's end at 3:27.37 and walked only at 3:34.24,
   passing 4.9 yd from the planted Icnjba (slot 4) at the 3:35.287 cast;
   the aura landed on both. icch5: warlock Ichfal, pinned by Drain Soul from
   4:10.21 on a spore ring by slot 11, stood 7.85 yd from Ichfau (slot 9) at
   the 4:19.495 cast. `WalkTo` broke only Ritual of Souls; across 60 pulls a
   scan found stand walks 1.5 s or more late after Mind Flay 119 times
   (1.5-2.2 s) and Drain Soul 92 (up to 10 s). icch18: victim Ichsad (slot
   6) took a `spread` goo dodge 0.7 s after the 3:31.223 cast, to 8.8 yd
   from tank Ichsaa, wandered to 8.0, and 73174 hit the tank at 3:36.3 and
   3:38.3: the spread keepout is 8.5 yd and off inside a wave.
3. Inoculated (2). icch10: goo thrown 0:35.871 on the close stack, landing
   0:41.74; the burst came 0:36.71, but two members dodged and the close
   shift fired at once, so they missed it (22/25 at 2:14). icch3: goo thrown
   0:35.064 on the north far anchor (slot 5), landing 0:40.2, burst 0:36.27,
   3 missed (22/25 at 2:12). The hazard counted from the throw. The two
   late close shifts left open in r11 (`852104884` icch3 2:01, icch7 4:11)
   were the same: goo landing 4.1 and 4.8 s past the burst.
4. Nitro (2). iccn8: spare far carrier Icniar's spore burst at 0:33.397;
   `UpdateDeal` erased it from `fg.carrier` while the wave ran on, its stand
   flipped to close, it boosted at 0:33.454, and the wave cleared at 0:33.603
   (11.8 yd). icch20: mage Ichvah boosted at the wave's start 1:05.869; a
   goo flipped `fg.sporespot` at 1:06.439 and its own `fg.goo` `stand` turned
   it back (8.3 yd), which no boost can foresee.

**Fix:**

- `DesiredStand` (`FestergutStands.cpp`) keeps a slot stand through his
  drift until `fg.petsfree` when `InFgReach` says the slot is out of his
  reach: his melee range for the bot, the 2.66 yd leeway and
  `FG_OPENING_MARGIN` (16.5 yd).
- `IsFgHealHeld` (`FestergutTanks.cpp`): a duty bot healer inside that reach
  before `fg.petsfree` holds every spell; the brake multiplier zeroes
  `CastSpellAction`, heals included, before its heal exemption.
- `WalkTo` (`FestergutActions.cpp`) breaks any harmful channel as well as
  Ritual of Souls; a positive one (Hymn of Hope, Divine Hymn) still pins.
- `GetFgGooDodge`: a Vile Gas victim's dodge keeps `FG_GAS_KEEPOUT` (12 yd)
  off every member and held stand, in or out of a wave.
- `LiveGoo` (`FestergutGoo.cpp`) is every Festergut goo read, past an
  `ActiveGooPositions` check as Putricide's (a has-state read never creates
  the state): inside a wave it skips an impact whose landing
  (`ICC_FG_GOO_SOURCE` at `FG_GOO_SPEED`) is past the latest spore's time
  left by more than `FG_GOO_BURST_LEAD_MS` (2500), so no dodge, shift or
  flip moves a stack before its burst; the tick stores that burst time.
- `UpdateDeal` keeps burst carriers in `fg.carrier` until the wave clears.

**Reader:** `--opening` (each bot healer's slot, nearest yards to him,
untriggered casts within 16.5 yd and his melee on it before the pets go
loose, his non-tank targets), `--pins` (stand walks begun 1.5 s or more after
their stand, a flip, shift or own goo dodge restarting the clock, with the
bot's last spell cast), `--goo` lists each impact's landing against its
window's burst, and the Nitro line skips a walk the bot's own goo dodge
turned. Tested.

**Shared code:** none changed. Read only: `IcecrownHelpers::IccState` goo list, core `Unit::GetMeleeRange`
and `LEEWAY_BONUS_RANGE`, `ThreatManager` switch rules.

**Next window should show:** `--guide` opening passing in every pull, and
`--opening` with no cast within 16.5 yd before the pets go loose and no tank
death in the first 5 s; Vile Gas spread passing but on a carrier or between
tanks, `--pins` without Drain Soul or Mind Flay walks late; Inoculated
passing everywhere, `--goo` landings past the burst with no flip or shift
before it; Nitro passing; 25H A and B at 8 clean.

## Round 13 (build `ab30657c7`, round 12's fixes)

**Read:** `w152-festergut-25n-job19.md` and `w152-festergut-25h-job20.md`;
60 traces, all valid: `--guide`, `--opening`, `--pins` and `--bursts` on
all; scratch scans of Vile Gas casts against the Gas Spore casts and each
player's track, the pre-pull walks, the 10H traces' opening swings.

**Deaths:** 25N none. 25H: Gaseous Blight 70140 255 in 12 pulls, 70137 45
in 2, his melee 16 in 11, Gastric Bloat 5, Blighted Spores 5, Pungent Blight
2 (icch18 2:13, icch11 4:28), Malleable Goo 1; all but Pungent Blight at the
berserk. Not clean: A icch1, 7, 19, 22 wiped 0.4-1.6% short, icch4, 13, 16
killed with 22-28 dead after the berserk; B icch5, 8, 23 wiped; C icch9
wiped, icch24 killed with 22 dead.

**r12 verdict**, the same in every comp: the opening heal hold worked (no
healer hit or dead at 0:01, against 7 pulls and 6 deaths; one Renew within
16.5 yd at 2.2 s drew no turn). The channel break worked: no late walk after
Drain Soul or Mind Flay (92 and 119); of 28 late walks 21 waited out goo on
their stand, the rest followed Evocation (2.1-4.0 s), Divine Hymn or casts
(1.5-1.8 s). Goo landing waits worked: Inoculated 2 pulls to 0. No gas
shared through a dodge; no carrier deal flicker.

**Failures:**

1. Opening (2). icch28 (A): hunter Icieau's `pet acid spit` at 0.31 s (Kill
   Command 0.19 s) inside the pet hold: `CastPetAcidSpitAction` has the pet
   cast on the owner's target past its passive state. He turned to the
   hunter at 0.26 s, Icieax 1.31, the Worm 1.52, the tank 2.05; the paladin
   tank 41 yd off had threat only from Misdirection (1.70) and its taunt
   (1.79). No damage. iccn27 (C): the raid never left the drop in its 30 s
   pre-pull window (elsewhere walks began 7.8-30 s before), all 25 there and
   alive at 80-95% mana, DC's prep 67.5 s against about 34; no pre-pull note
   reaches a trace, so the gate is unknown.
2. Vile Gas spread (2), both the slot-5 healer, third cycle, 8 s past the
   burst. icch13 (A) 2:08.7: goo on slot 5 sent it to a goo wait spot east
   of slots 14 and 16, 9.1-9.9 yd from them; as the goo aged out it walked
   back between them from 2:06.9, and the cast came mid-walk 3.9 and 7.7 yd
   from them: 4 hit. icch12 (C) 2:05.3: cast on it alone at the spread
   spot; it then walked to slot 5, and Ichman, stepping off the cast spot,
   stepped toward it: 69248 disoriented 3 at the landing, two pulses hit
   Ichman 6 yd off.
3. Tank buttons (1). icch10 (A): paladin holder Ichkaa at 23% after the
   1:17 burst at 2 stacks cast Divine Protection at 1:21.1 (decision 71),
   nothing at 3 stacks 1:38-2:08. Over 30 25H pulls, 189 bursts: the holder
   under 50% in 67, under 25% in 8, no tank death before the berserk, the
   holder getting 16-28% of bot healing.
4. Nitro (1). icch10: melee Ichkan boosted at 0.43 s on its opening walk
   while his target 0.30-0.49 s (zone threat noise); the rule is about the
   tank he is on.

**Fix:**

- `UpdateGasDue` (`FestergutTick.cpp`) latches each burst's time; `fg.gasdue`
  is 1 from 5.5 to 11.5 s past it (`FG_VILE_GAS_AFTER_BURST_MS` less
  `FG_VILE_GAS_LEAD_MS`, plus `FG_VILE_GAS_LATE_MS`) until a Vile Gas cast.
  `IsFgGasHeld` (`FestergutGoo.cpp`): a ranged or healer bot outside a wave
  with no member or held stand within `FG_SPREAD_KEEPOUT` (8.5 yd) starts no
  stand walk (`fg.gashold`).
- `DesiredStand`: a ranged or healer Vile Gas victim, no carrier, holds its
  cloud spot (stand `gassed`) while the gas lasts; tanks and melee as before.
- `FestergutDefinition.cpp` blocks `pet acid spit` while `IsFgPetHeld`.
- Decision 58: `GetFgHolderHeal` (`FestergutDefensives.cpp`) and `icc
  festergut holder heal` at `ACTION_RAID + 0.5`, below the stand walk: a
  holy paladin or discipline priest bot, once the pets are loose, within 8 s
  of a burst at 2-3 stacks, heals the tank he is on under 50% with
  `CastRaidThroughputHeal`, not while a Pungent cover is pending
  (`fg.holderheal`).
- `fg.openwait` (`UpdateOpeningReady`): the opening gate, re-written every
  fight tick so it reaches the trace; `5` (review) when it never ran before
  the engage, which `0` would have passed off as ready.

**10-man check (review):** `HEALER_SLOTS_10` starts on slots 1-3, 18 yd out
inside his aggro range, so neither healer has an opening spot; both walk in
at the engage and his drift can bring both into `InFgReach`, holding both
until `fg.petsfree`. On 10H traces his 0-stack swing is 15-21k at about 1.7
and 4.1 s, the tank's worst 73% at 5.9 s: two or three unhealed swings on a
full tank. No change; the boss doc's Known gaps names it.

**Reader:** `--pins` restarts on the bot's own `fg.gashold` and at the end
of a goo throw's 8.5 s within 7.5 yd of the walk's spot (28 late walks to 7
on `ab30657c7`); the Nitro line counts only a tank as his; the opening line
names `fg.openwait` when a bot was off its slot. Tested.

**Shared code:** none changed. Read only: `CastRaidThroughputHeal`
(`RaidCombatHelpers.cpp`); the hunter's `pet acid spit`, blocked by name.

**Next window should show:** `--guide` opening passing in every pull, no
pet on him before a tank, its line naming the gate if a raid stays at the
drop; Vile Gas spread passing but on a carrier or between tanks, with
`fg.gashold` `hold` notes 5.5-11.5 s after bursts; tank buttons and Nitro
passing; `fg.holderheal` `due` only after bursts, `--bursts` holder share
up, `--healers` walking no longer; 25H A and B at 8 clean.

## Round 14 (build `eb505e4c1`, round 13's fixes)

**Read:** `w153-festergut-25n-job19.md` and `w153-festergut-25h-job20.md`;
60 traces, all valid: `--guide`, `--opening`, `--pins`, `--flips` and
`--bursts` on all; scratch scans of each pull's first victims and their
walks, the holder heal against `ab30657c7`, the cover deals and Hand of
Sacrifice transfers before each Pungent Blight.

**Deaths:** 25N none. 25H: Gaseous Blight 70140 230 in 11 pulls, 70137 44
in 2, his melee 20 in 12, Gastric Bloat 7, Blighted Spores 5; all at the
berserk but a healer at 0:01 (icch20). Not clean: A icch1, 19, 22, 28 wiped
0.4-2.7% short, icch4, 16 killed with 26-27 dead after the berserk; B icch8,
20, 23 wiped, icch26 killed with 24 dead; C icch27 killed with 25 dead.

**r13 verdict**, the same in every comp: the Vile Gas hold and the victim's
cast spot worked (spread 2 pulls to 0; 105 `hold` and 191 `gassed` notes at
25H). `pet acid spit` held: no pet first on him (was 1). `fg.openwait`
reached every trace. Decision 58's holder heal fired (136 `due` notes, 64
casts at 25H) but moved nothing: the holder's share of bot healing in the
8 s after a burst 26.0% to 26.9% at 2 stacks, 31.7% to 34.4% at 3; the
holder under 50% after 41 bursts at 2 stacks (36), under 25% after 8 (5).

**Failures:**

1. Opening (2). icch20 (B): resto shaman Ichvae, slot 6, walking in from
   the drop with Nitro Boosts, was his first victim at about 0.25 s and
   kept walking, 40.8 to 15.7 yd from him by 1.27 s; his swing hit 49.6k at
   1.396 s and killed it at 0:01 with no tank taunt yet (the tanks' ticks
   ran 100-370 ms late: their stand walk at 0.648 s, 0.275 in icch26). In
   15 of 60 pulls the first victim was such a walking healer, 17-25 yd off
   when a tank took him at 0.95-1.24 s. Cause: `DesiredStand`
   (`FestergutStands.cpp`) gives a non-tank victim no stand, so its slot
   walk in flight runs on; its threat source isn't in the trace (Nitro
   Boosts has none, its heals start from 1.2 s). iccn14 (B): 4 of 10 off
   their slots, the ranged setting out 3.66 s before the engage against
   23.7 s and more elsewhere; `fg.openwait` 0 at the engage, so the gate
   went ready late for a reason no pre-pull note shows.
2. Tank buttons (2), stuck. icch7 and icch22 (A), paladin holders: at 1:21
   a 33.5k swing at 97% and Gastric Bloat 9.5k left 24%, under
   `FG_TANK_LAST_RESORT_PCT`, so class nodes spent Divine Protection; the
   stretch at 3 then had Pain Suppression and two cut Hands of Sacrifice:
   68% and 69%. Picked r2, r8, r13: no change; question 1.
3. Pungent Blight covers (1). icch11 (B) 4:23: holy paladin Ichlac (Divine
   Guardian) put Hand of Sacrifice on the holder at 4:17.5; a transfer of
   15.3k left it at 46.7% at 4:23.37, 0.12 s before the cast. The deal at
   4:23.49 gave Aura Mastery and Divine Hymn and skipped it under
   `SACRIFICE_MIN_PCT` (50%); healed to full by 4:23.89, it was never
   re-dealt: `Deal` (`RaidDefensive.cpp`) ran once per hit. In several pulls
   the holy paladin's Hand ended within 12 s of the cast at 68-72%.

Minor, not picked: `--pins` 6 late walks after Evocation, Hymn of Hope or a
cast; `--flips` 3 changes leaving a member out of the spores, Inoculated
passing everywhere.

**Fix:**

- `DesiredStand`: a non-tank duty bot he is on before `fg.petsfree` gets
  stand `victim`, latched where it stood; `IsFgVictimHalt` has the stand
  action stop it while it moves (`StopMoving`, last movement cleared), and
  it walks back only past `FG_STAND_UNPARK`. Nitro already skips his
  victim. Once a tank takes him its slot comes back.
- `UpdateOpeningReady` keeps the time the gate went ready and its last
  wait; each fight tick writes `fg.openlead` (ms ready before the engage)
  and `fg.openheld`.
- Shared `RaidDefensive.cpp`: `GetRaidCover` calls `Deal` again, every
  250 ms, while a cover slot is open and the hit hasn't landed; `Deal` fills
  only the open slots with bots holding none, the floor count only on its
  first pass. Blood-Queen Lana'thel, Deathwhisper and Jaraxxus deal through
  it too: a cover nobody could take at the first read (cooldown, mana, form,
  health, aura) can now be dealt before the landing. Stinky and Precious
  deal through it as well, but their Decimate hit starts at the stun
  (`DogsDefensives.cpp`), never ahead, so it never refills there.

**10-man check:** not run; 25H isn't passing.

**Reader:** the guide's opening line adds the gate's lead and last wait;
`--opening` marks a victim that stopped; `victim` stands don't count as
walks for `--pins`. Tested.

**Shared code:** `src/Ai/Raid/RaidDefensive.cpp` (`Deal`, `GetRaidCover`).

**Next window should show:** `--guide` opening passing in every pull, a
non-tank first victim noting stand `victim` and `--opening` marking it
`(stopped)`, no healer hit at 0:01; where a raid walks out late, the line
naming the gate's lead and wait; Pungent Blight covers passing with a
Divine Sacrifice after a Hand at under 50%; tank buttons still failing
where a paladin holder drops under 25% at 2 stacks (question 1); Vile Gas
spread and the rest passing as on `eb505e4c1`.
