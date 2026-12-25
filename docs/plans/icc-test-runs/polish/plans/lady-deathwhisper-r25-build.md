# Lady Deathwhisper, round 25: phase two waves come to her

The second half of what the user picked (decision 431 in `docs/plans/icc-test-runs/icc-test-runs.PLAN.md`): 2a with 3b
and 7, and 10, numbered as in `docs/plans/deathwhisper-video-study/deathwhisper-video-study.PLAN.md` § Proposals.
Evidence, code lines and replays: that folder's `facts/ours-phase1.md` and `facts/ours-phase2.md`. The code lines there
are older than round 24.

**Where she stands.** Round 24 (1, 3a, 4, 5, 6, 8, 9, 11) on `3d49bc45e`, window 223, 30 pulls a size: 25H 30 clean kills
at a median 6:38 (8:07 before, target 6:35), 25N 30 clean at 4:15. Phase two took a median 219 s (204 to 294) at 25H, 96 s at 25N. The
study's replays started from 292 s and expected about 260 s from 1 and 3a and 204 to 220 s with 2a, so most of what they promised for 2a may be in
already.

## Changes, in the order to build them

1. **10, ranged off her platform before the break.** At the push hold the ranged walk to the places in the room's middle
   they take in phase two anyway, and shoot the last adds from there. Replaces decision 212 for that part.
2. **3b, threat drops at the stop.** A warlock at the threat stop uses Soulshatter, a hunter Feign Death, a rogue Vanish; a
   paladin's Hand of Salvation goes to whoever is nearest the stop (decision 214).
3. **7, both fanatics on one tank at once.** The add tank stands ready before the spawn and takes both fanatics of a
   two-fanatic wave; a hunter's Misdirection goes on the second. A death knight tank who has her may Death Grip it to the
   pack. Decision 61 stays.
4. **2a, only with 2 and 3 above.** In phase two the add tank waits 12 yd from the room's middle on the next wave's side, brings
   the fanatics to her side and faces them away from the raid. The 3 ranged nearest their threat stop, picked anew each
   wave by threat and never by name, shoot the adherents, who stop 35 yd from the middle whoever holds them (268). All others stay on
   her. Interrupts and stuns keep their duties, and everybody helps while two fanatics are loose. Decision 13 changes for phase two.
   **Replay it on window 223's pulls first.** If it no longer shortens phase two by 10 s or more, leave it out, build the
   rest, and report the figures as a question.

12 is not built (the user).

## Judge first

Round 24's back-outs on window 223 at 25H; 25N met none:

| Change | Back out over | Now |
|---|---|---|
| 1 | 24 blasts, 90 bystander hits, 4 dead | 2, 4, 0 |
| 3a | 8 deaths to her melee from 30 s after the break in the kills, or ranged stopped 8% of that time | **10, and 10.1%** |
| 4 | 5 breaks into a wave under 10 s old, or a median break past 3:10 | 1, 2:59 |
| 5 | 17 deaths to her melee in the first 10 s | 15 |
| 6 | 1.2 adds alive at the next phase one spawn, tank deaths to fanatics there in 2 pulls | 0.38, 0 |
| 8 | ranged damage on her in phase one 3% down, or more healer walks | 14.6M (15.5 and 16.2M), 22.5 a pull (22 and 27) |
| 9 | 13 cleave hits a pull on non-tanks in phase one | 9.0 |
| 11 | 24 s median push hold | 23.6 |

3a is over its line in both halves, with all 30 pulls clean. Settle whether 3a causes those deaths, and whether 3b answers them, before you
keep it or take it back. 8's damage falls with a shorter phase one too: compare it per second.

## Next pulls must show

30 pulls a size, against the figures above and the study's back-out table, which holds for 2a, 3b, 7 and 10 where its line is
stricter than what window 223 already shows. 25H stays at 8 clean of 10 or better in every design, 25N too, and no
kill is slower than now. The reader (`tools/botobs/bosses/lady_deathwhisper.py --backouts`) gets a line for each of the four.

Adds that are summoned have their own level again since `3d49bc45e`'s build, so add health differs from every older window.
