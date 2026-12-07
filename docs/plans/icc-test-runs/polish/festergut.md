# Polish log: Festergut (25N, 25H)

Trace slug `festergut`, raids `iccn` (25n) and `icch` (25h), DC scenario
`icc-festergut`: the lower spire set done (Marrowgar, Deathwhisper, Gunship,
Saurfang), dropped north of his door at (4267.7, 3095, 360.39); DC engages him
on the main tank; Stinky is left alive; the ICC zone buff is off. Comps: 25 2
tanks, 4 healers; 10 2 tanks, 2 healers. Reader
`tools/botobs/bosses/festergut.py` (`--summary` runs `--race`), tests in
`tools/botobs/tests/test_festergut.py`. Mechanics and decisions:
`docs/raids/icecrown-citadel/festergut.md`.

## State

**Fight model.** Berserk at 5:00 on every difficulty; once it lands his
Gaseous Blight kills the raid within seconds. His health: 25N 52.57M, 25H
67.98M, so 25H needs about 227k raid damage a second from the pull (25N kills
at 3:58-4:30). Inhale Blight every 34 s from 25-30 s, Pungent Blight on the
fourth (about 2:10 and 4:26); spore windows of 12 s every 40-45 s from about
0:20 (7 a pull, a quarter of the fight). DC engages him from 42 yd, so he walks
toward the door and the holder drags him back; tank damage stalls from 3 to 8 s.
At 25H his swing (42k on plate DPS) kills a damage dealer outright.

What kills 25H raids, `e01f91cf8`: the berserk (raid short of his health by
5:00), helped along by damage dealers dead early (his swing after a rip) and by
tank deaths at 2-3 Inhaled Blight that hand him to the raid.

**Status on `e01f91cf8`** (30 pulls each): 25N clean A 10, B 10, C 10 (meets
the 25-man rule); 25H clean A 6, B 2, C 6. 25H raid damage a second, median: A
227k, B 215k, C 229k.

**Open failures**, ranked by 25H deaths:

1. Berserk wipes (Gaseous Blight past 5:00: 336 deaths, 13 wipes plus a late
   kill). Damage short by 0-5% in pulls with no early deaths, B most. Spore
   windows cost the most in sight: ranged move 33-39% of each window (13%
   otherwise), raid damage a second up to 11% lower in them (Q1).
2. Tank deaths to his melee (119 melee deaths, tanks first in about 20 of 30
   25H pulls) at 1:20-2:10 and 3:30-4:25, i.e. 2-3 Inhaled Blight. Seen:
   icch13 Ichnaa (prot pally) spent Divine Protection at 0:33 under 40% and died
   at 1:22 with nothing left; icch11 Ichlaa (prot warrior) spent Last Stand at
   0:47 and Shield Wall at 1:05 (two-stack window) and died at 1:19 at 2 stacks
   to 7 swings (171k in about 10 s). Healing on the tank not read yet.
3. Early rips (fixed r1, judge next window): he swung at a non-tank in the first
   30 s of 28 25H pulls; 7 damage dealers died of it in 4 pulls (icch2, 9, 14,
   30), all wipes.
4. Vile Gas through the melee leg: icch8 and icch17 (B) lost 6-7 melee at
   2:12-2:13, each hit by several Vile Gas 73174 at once. Unread.

**Fixes in place**

- r1: ICC opener on him (hold damage until a tank held him 2 s) and the brake
  extended to damage dealers at 100% of the holder's threat in his melee range,
  120% out, release 10 points under; a braked bot's Auto Shot or wand on him
  stops, its follow and random moves blocked. Verdict: pending.

**Ideas rejected**

- Putricide's 90/80% brake for damage dealers: warriors run near the tank's
  threat (they passed 110% at 4-23 s on 25H), so a 90% cap throttles them all
  fight in a race decided by 0-3%.
- A fixed threat headroom on the brake for the opening: damage dealers would
  idle until the tank's slow opening threat (it drags him 3-8 s) cleared it,
  about 1-2% of the fight's damage, more than the early deaths cost on average.
- A generic threat strategy: bots never get `threat` (`AiFactory.cpp:516,585`
  only remove it); changing that is shared code for every raid.

**User answers in force** (`icc-test-runs.PLAN.md` Decisions): two tanks (7),
four healers at 25 unless a fifth is shown necessary (8), the loop runs without
asking (12); 25N and 25H first, the 10-man checks once 25H passes too (4). No
done call yet.

**Open questions**

- Q1 (r1): two ranged spore groups at 25 instead of one (see round 1).

## Round 1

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
