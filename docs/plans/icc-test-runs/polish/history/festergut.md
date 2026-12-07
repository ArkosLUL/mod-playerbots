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
