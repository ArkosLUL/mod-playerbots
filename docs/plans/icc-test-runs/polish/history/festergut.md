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
