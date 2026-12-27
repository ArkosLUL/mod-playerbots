# Halion round 12: mend round 11's lost damage, then proposals 1, 3 and 4 of the second study

Scenario `rs-halion`, 25 heroic first, one code path for every size and difficulty. The tactics are the user's picks (decision 464 in
`docs/plans/icc-test-runs/icc-test-runs.PLAN.md`): build them as written. What you find yourself wins where it contradicts the study, and your report says so.

**Sources, read first:** `docs/plans/halion-breakthrough-study/halion-breakthrough-study.PLAN.md`: § Proposals, § Details for the builder, § What each must
show; its `facts/ours.md` for the measurements. Round 11 and its result table are at the end of `docs/plans/icc-test-runs/polish/halion.md`.

**Part A, first and in commits of its own: give phase one its damage back.** The server's combat logs of the 120 pulls before round 11 and the 60 after it
locate the loss: 1.41M less on Halion by 1:45 (2.4% of his health).

- 0.20M in the first 15 s: `01afa96c7`, the first tank stands until Halion rests. It repaired 3 of 47 pulls. Find a form that costs nothing, or take it out.
- 0.74M from 0:30 to 1:10 and 0.47M from 1:10 to 1:45, round the two waves. The adds take less damage in their first 10 s (Embers 151k against 186k a second,
  Infernos 42k against 68k) and live 5 to 10 s longer, while the raid could be back on Halion. Most likely `964eab1b5`: its hold on every area spell within 30 yd
  of a fresh Inferno and on Starfall from the marker on. It bought nothing: Infernos late on his tank in 20% of waves (17% before). Take the hold out, or shorten
  it to what a replay shows to be free of cost, and keep of that commit what helps (the hunters' shots, the step aside).

Figures: `C:/Users/boss2/AppData/Local/Temp/claude/4e3815b0e3fef148/fd2ca691-4a3e-4009-ba39-dc5273ee9f0c/scratchpad/window256/hc/bins.txt` (thousand damage a
second to Halion, Infernos and Embers in 5 s steps, old and new) and `cmp105.txt` beside it (by class and spell). `rows/<id>` there are the combat logs, gzip, one a
pull; `list.txt` has id, start in UTC and length, `bins.py` shows how to read them.

**Part B: proposals 1, 3 and 4.** 2 (the countdown) is on by default since `b2f0af436`, nothing to build. 5 (Heroism at the pull) is **not** in this round: it
waits until a window shows 75% at about 1:47, and until then 449 stands.

- Proposal 1's trigger rows live in Halion's folder and start the class's own spell by its name; no class code changes (the user asked for exactly this, and 442).
- Part A's mending decides whether proposal 1 works: whatever stays of the hold may not stop the new triggers at the start of a wave.
- Fewer dealers on Embers shifts the balance outside: check round 11's rule (`DealersOnTheDragon`, `UpdateBalance`) against it. It already stops living dealers 54 s
  a pull, with 60 as its limit; proposals 1 and 3 may not push it over.
- The Embers' pile stays over 15 yd from the Inferno.

**What must still hold:** round 11's balance rule, the next inside tank at the portal, the healer carriers' own heals. Rulings 432 c, 439, 442, 449 (until 5), 458 and
"User answers in force" in the polish log. His health stays at 1.3. A real player keeps any job he takes. 25 normal kills 29 of 30 at 4:34 and has to stay there.

**Not in this round:** why one Inferno wave in five still reaches his tank late (41 of 205, with 236 of the 340 dead by Infernos). It is read apart and becomes
round 13. If you see its cause on the way, report it, don't build it.

**For the next window** (60 pulls at 25H, 30 at 25N, countdown on in all): the study's table with its limits, and his health at 1:00, 1:45 and 4:00 against the
pulls before round 11 (86.8, 77.5 and 48.4%; those with the countdown stand about 0.9 points lower). Say for each change which figure is its own, since they come in
one window, and in what order they go out if the sum is worse. Teach the reader what these tables need and it does not print yet.

No new fixed places are expected; list any as floor unchecked.
