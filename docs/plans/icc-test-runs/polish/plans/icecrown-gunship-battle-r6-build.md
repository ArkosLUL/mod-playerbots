# Gunship Battle round 6: proposal 6 of the video study, alone

Scenario `icc-gunship`, 25 heroic first, one code path for every size, difficulty and faction. The tactic is the user's pick (decision 456 in
`docs/plans/icc-test-runs/icc-test-runs.PLAN.md`, the last of its six): build it as written. It is the only one that adds walking, so its yards and its
seconds are reported apart and the user decides by them whether it stays.

**Source, read it first:** `docs/plans/gunship-video-study/gunship-video-study.PLAN.md`: § Proposals, row 6, and the line "6, who and where" in "Details for
the builder"; `facts/kills-home.md` § 4 beside it. The jump as it works today: `docs/raids/icecrown-citadel/icecrown-gunship-battle.md` § Boarding and
§ Movement. Rounds 4 and 5 are in `docs/plans/icc-test-runs/polish/icecrown-gunship-battle.md`.

**The change:** in a freeze the ranged who stay home today (six at 25-man, not the gunners) cross as well and shoot the mage from the near rail of the enemy
ship. One jump, no walk after it, to a place within 30 yd of the mage, at least 12 yd from the captain and out of his front. They go home with the party.

**What must still hold:**

- The gunners stay at their cannons. A thaw finds all four seats taken as fast as today (a median 1.3 s).
- The tank jumps first and the party after his landing (round 4). The ranged land on nobody's spot, in no Burning Pitch and under no marked circle.
- The captain hits the board tank 94% of a freeze today. Nobody who crosses may pull him or stand where Cleave reaches from the tank's target.
- The mortar wave and the boarders on our deck still die while the ranged are away: say who is left with them in each roster and what they do to the home
  deck and its healers. If a wave of boarders is up when the freeze starts, decide from the pulls whether the ranged finish it first.
- At 10-man few or no ranged are left over. Say who crosses there and why.
- Horde and Alliance raids: ship distance and landing side differ (30 yd against 24).
- Decisions 286 (the captain on the near rail), 295 and 297, and 462 (death knights hold only Army of the Dead). A real player keeps any job he takes.

**Baseline:** window 254, 30 pulls at 25H and 30 at 25N on `cd3671c36` (round 5 with 462), all kills. Reports, in
`C:/Users/boss2/AppData/Local/Temp/claude/4e3815b0e3fef148/fd2ca691-4a3e-4009-ba39-dc5273ee9f0c/scratchpad/window254/w254`:
`w254-icecrown-gunship-battle-25h-job3.md` and `w254-icecrown-gunship-battle-25n-job4.md`. `--summary --freezes --walking --guide --jumps` of every pull is
already read, in `../gsb-25h/` and `../gsb-25n/` beside that folder, summed up in `../gsbsum.txt` and `../gk.txt`.

| Median a pull | 25H | 25N |
|---|---|---|
| Kill | 1:42 | 1:16 |
| Killed before a second full freeze | 12 of 30 | 27 of 30 |
| First freeze; second | 15.8 s; 16.1 s | 16.2 s; 17.0 s |
| First hit on the mage after the ice | 4.2 s | 4.4 s |
| Yards by the raid | 2,209 | 1,626 |
| Fourth gunner after the thaw | 1.3 s | 1.3 s |
| Deaths in all pulls | 0 | 1 |

At 25H the kill time is two groups: 1:14 to 1:24 without a second full freeze and 1:41 to 2:04 with one, which comes at about 1:17 to 1:21. So a few seconds
gained before that freeze are worth 25. Work out from these pulls how many would be over before it.

The study's estimate (4 to 5 s a freeze for 200 to 300 yd) was made on the old, slower play. Work out from these pulls what is left to gain before you build,
and give the aims and back-outs of the next window from that, for 25H and 25N, seconds and yards apart. If it is under 1 s a freeze, build nothing and report
the numbers.

A map probe does not see a ship's deck: take landing places where bots stood in recorded pulls, give the count for each, and list them in your report as
unchecked. Teach the reader what the next window needs and does not print yet: seconds from the mage's appearance to each ranged's first cast on the mage,
their yards apart from the party's, damage on the mage by the ranged and by the party, and what the wave on our deck did meanwhile.
